#include "clutch_scraper.h"
#include <curl/curl.h>
#include <cctype>
#include <chrono>
#include <cstring>
#include <regex>
#include <set>
#include <thread>

// ── curl write callback ────────────────────────────────────────────────────
static size_t write_cb(char* ptr, size_t size, size_t nmemb, void* userdata) {
    auto* s = static_cast<std::string*>(userdata);
    s->append(ptr, size * nmemb);
    return size * nmemb;
}

// ── Browser-like headers used for every request ────────────────────────────
static curl_slist* make_headers() {
    curl_slist* h = nullptr;
    h = curl_slist_append(h, "Accept: text/html,application/xhtml+xml,application/xml;q=0.9,image/avif,image/webp,image/apng,*/*;q=0.8,application/signed-exchange;v=b3;q=0.7");
    h = curl_slist_append(h, "Accept-Language: en-US,en;q=0.9");
    h = curl_slist_append(h, "Accept-Encoding: gzip, deflate, br");
    h = curl_slist_append(h, "Cache-Control: max-age=0");
    h = curl_slist_append(h, "Sec-Ch-Ua: \"Google Chrome\";v=\"124\", \"Chromium\";v=\"124\", \"Not-A.Brand\";v=\"99\"");
    h = curl_slist_append(h, "Sec-Ch-Ua-Mobile: ?0");
    h = curl_slist_append(h, "Sec-Ch-Ua-Platform: \"Windows\"");
    h = curl_slist_append(h, "Sec-Fetch-Dest: document");
    h = curl_slist_append(h, "Sec-Fetch-Mode: navigate");
    h = curl_slist_append(h, "Sec-Fetch-Site: none");
    h = curl_slist_append(h, "Sec-Fetch-User: ?1");
    h = curl_slist_append(h, "Upgrade-Insecure-Requests: 1");
    return h;
}

// ── Constructor / Destructor ───────────────────────────────────────────────
ClutchScraper::ClutchScraper(ResultCallback on_result, Options opts)
    : opts_(opts), on_result_(std::move(on_result))
{
    for (int i = 0; i < opts_.concurrency; ++i)
        workers_.emplace_back([this] { worker_loop(); });
}

ClutchScraper::~ClutchScraper() {
    if (!shutdown_.load()) {
        shutdown_ = true;
        cv_.notify_all();
    }
    for (auto& t : workers_)
        if (t.joinable()) t.join();
}

// ── Public API ─────────────────────────────────────────────────────────────
void ClutchScraper::submit(ScrapeWork work) {
    {
        std::lock_guard lk(mutex_);
        queue_.push(std::move(work));
        ++submitted_;
    }
    cv_.notify_one();
}

void ClutchScraper::drain_and_shutdown() {
    while (completed_.load() < submitted_.load())
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    {
        std::lock_guard lk(mutex_);
        shutdown_ = true;
    }
    cv_.notify_all();
    for (auto& t : workers_)
        if (t.joinable()) t.join();
    workers_.clear();
}

// ── Worker thread ──────────────────────────────────────────────────────────
void ClutchScraper::worker_loop() {
    CURL* curl = curl_easy_init();
    if (!curl) return;

    curl_slist* headers = make_headers();

    curl_easy_setopt(curl, CURLOPT_HTTPHEADER,       headers);
    curl_easy_setopt(curl, CURLOPT_USERAGENT,
        "Mozilla/5.0 (Windows NT 10.0; Win64; x64) "
        "AppleWebKit/537.36 (KHTML, like Gecko) "
        "Chrome/124.0.0.0 Safari/537.36");
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION,    1L);
    curl_easy_setopt(curl, CURLOPT_MAXREDIRS,         10L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, (long)opts_.connect_timeout_ms);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS,        (long)opts_.transfer_timeout_ms);
    curl_easy_setopt(curl, CURLOPT_ENCODING,          "");
    curl_easy_setopt(curl, CURLOPT_COOKIEFILE,        "");
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER,    0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST,    0L);
    curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE,     1L);
    curl_easy_setopt(curl, CURLOPT_HTTP_VERSION,      CURL_HTTP_VERSION_2TLS);

    if (!opts_.proxy.empty()) {
        curl_easy_setopt(curl, CURLOPT_PROXY,        opts_.proxy.c_str());
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    }

    // Warmup only needed for direct-curl mode; FlareSolverr handles CF itself
    if (opts_.flaresolverr_url.empty() && opts_.scraperapi_key.empty()) {
        std::string warmup_body;
        curl_easy_setopt(curl, CURLOPT_URL,           "https://clutch.co/");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA,     &warmup_body);
        curl_easy_perform(curl);
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    while (true) {
        ScrapeWork work;
        {
            std::unique_lock lk(mutex_);
            cv_.wait(lk, [this] { return !queue_.empty() || shutdown_.load(); });
            if (queue_.empty()) break;
            work = std::move(queue_.front());
            queue_.pop();
        }

        auto result = do_scrape(work, curl);
        // Restore browser headers — fetch_via_flaresolverr clears them
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        on_result_(std::move(result));
        ++completed_;

        // Skip delay when queue is empty — avoids stalling after the last item
        { std::lock_guard lk(mutex_); if (queue_.empty()) continue; }
        std::this_thread::sleep_for(std::chrono::milliseconds(opts_.delay_ms));
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
}

// ── Scrape one profile ─────────────────────────────────────────────────────
ScrapeResult ClutchScraper::do_scrape(const ScrapeWork& work, void* curl_handle) {
    ScrapeResult result;
    result.name       = work.name;
    result.clutch_url = work.clutch_url;
    result.row_index  = work.row_index;

    std::string html, error;

    for (int attempt = 0; attempt <= opts_.max_retries; ++attempt) {
        if (attempt > 0)
            std::this_thread::sleep_for(
                std::chrono::milliseconds(opts_.retry_backoff_ms * attempt));

        if (!opts_.flaresolverr_url.empty())
            html = fetch_via_flaresolverr(work.clutch_url, curl_handle, error);
        else if (!opts_.scraperapi_key.empty())
            html = fetch_via_scraperapi(work.clutch_url, curl_handle, error);
        else
            html = fetch_html(work.clutch_url, curl_handle, error);

        if (!html.empty()) break;
    }

    if (html.empty()) {
        result.error = error.empty() ? "Empty response" : error;
        return result;
    }

    result.website_url = extract_website(html, curl_handle);
    if (result.website_url.empty()) {
        result.error = "Website not found on profile";
    } else {
        result.website_emails = fetch_website_emails(result.website_url, curl_handle);
    }

    return result;
}

// ── HTTP fetch ─────────────────────────────────────────────────────────────
std::string ClutchScraper::fetch_html(const std::string& url, void* curl_handle,
                                       std::string& error) {
    CURL* curl = static_cast<CURL*>(curl_handle);
    std::string body;

    curl_easy_setopt(curl, CURLOPT_URL,           url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA,     &body);
    curl_easy_setopt(curl, CURLOPT_HTTPGET,       1L);

    CURLcode rc = curl_easy_perform(curl);
    if (rc != CURLE_OK) {
        error = curl_easy_strerror(rc);
        return {};
    }

    long status = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);

    if (status == 429 || status == 503) {
        error = "Rate-limited (HTTP " + std::to_string(status) + ")";
        return {};
    }
    if (status == 403) {
        error = "Blocked (HTTP 403)";
        return {};
    }
    if (status < 200 || status >= 400) {
        error = "HTTP " + std::to_string(status);
        return {};
    }

    return body;
}

// ── URL percent-decode ────────────────────────────────────────────────────
static std::string url_decode(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '%' && i + 2 < s.size()) {
            char hi = s[i+1], lo = s[i+2];
            auto hex = [](char c) -> int {
                if (c >= '0' && c <= '9') return c - '0';
                if (c >= 'a' && c <= 'f') return c - 'a' + 10;
                if (c >= 'A' && c <= 'F') return c - 'A' + 10;
                return -1;
            };
            int h = hex(hi), l = hex(lo);
            if (h >= 0 && l >= 0) {
                out += (char)((h << 4) | l);
                i += 2;
                continue;
            }
        }
        out += s[i];
    }
    return out;
}

// ── Website URL extraction ─────────────────────────────────────────────────
//
// Clutch's server-rendered HTML (Drupal-based, NOT Next.js) has two
// reliable sources for the company website URL:
//
//   A) Analytics params in a <script> block:
//      "provider_website":"es.cheerfy.com"   (bare domain, no scheme)
//
//   B) The visit-website redirect link:
//      href="https://r.clutch.co/redirect?...&u=https%3A%2F%2Fwww.es.cheerfy.com%2F"
//      The u= query parameter is the company URL, percent-encoded.
//
// Strategy B gives the full canonical URL (with scheme + www).
// Strategy A is the fallback.
//
std::string ClutchScraper::extract_website(const std::string& html,
                                            void* curl_handle) {
    // ── Strategy 1: u= parameter in r.clutch.co/redirect link ──────────────
    // Matches: &u=https%3A%2F%2F...  or  &amp;u=https%3A%2F%2F...
    // stopping at " or &
    {
        static const std::regex pat(
            R"rx([&?](?:amp;)?u=(https%3A%2F%2F[^"&<>\s]+))rx",
            std::regex::optimize);
        std::sregex_iterator it(html.begin(), html.end(), pat);
        std::sregex_iterator end;
        for (; it != end; ++it) {
            std::string encoded = (*it)[1].str();
            std::string decoded = url_decode(encoded);
            // Trim trailing HTML entities or punctuation
            while (!decoded.empty() && (decoded.back() == '/' ||
                    decoded.back() == '"' || decoded.back() == '\''))
                ; // keep trailing slash — it's valid
            if (decoded.find("clutch.co") == std::string::npos &&
                decoded.find("r.clutch.co") == std::string::npos &&
                decoded.size() > 10)
                return decoded;
        }
    }

    // ── Strategy 2: "provider_website" in analytics JSON params ─────────────
    // e.g. "provider_website":"es.cheerfy.com"
    {
        static const std::regex pat(
            R"rx("provider_website"\s*:\s*"([^"]+)")rx",
            std::regex::optimize);
        std::smatch m;
        if (std::regex_search(html, m, pat)) {
            std::string domain = m[1].str();
            if (!domain.empty() && domain.find("clutch") == std::string::npos) {
                // Add scheme if missing
                if (domain.find("http") != 0)
                    return "https://" + domain;
                return domain;
            }
        }
    }

    // ── Strategy 3: provider_website= URL parameter (inside redirect href) ──
    {
        static const std::regex pat(
            R"rx([&?](?:amp;)?provider_website=([^&"<>\s]+))rx",
            std::regex::optimize);
        std::smatch m;
        if (std::regex_search(html, m, pat)) {
            std::string domain = url_decode(m[1].str());
            if (!domain.empty() && domain.find("clutch") == std::string::npos) {
                if (domain.find("http") != 0)
                    return "https://" + domain;
                return domain;
            }
        }
    }

    (void)curl_handle;  // reserved for future follow-redirect use
    return {};
}


// ── Email extraction ──────────────────────────────────────────────────────

static bool is_junk_email(const std::string& e) {
    // Reject emails whose TLD is actually a file extension or other non-TLD
    static const char* bad_tlds[] = {
        ".png",".jpg",".jpeg",".gif",".svg",".ico",".webp",".avif",
        ".js",".ts",".css",".scss",".html",".htm",".php",".json",
        ".xml",".txt",".csv",".woff",".woff2",".ttf",".eot",".otf",
        ".map",".min",".env",".zip",".tar",".gz",".pdf",
        nullptr
    };
    std::string lower(e.size(), 0);
    for (size_t i = 0; i < e.size(); ++i) lower[i] = (char)tolower((unsigned char)e[i]);

    for (int i = 0; bad_tlds[i]; ++i) {
        size_t tl = strlen(bad_tlds[i]);
        if (lower.size() >= tl && lower.compare(lower.size() - tl, tl, bad_tlds[i]) == 0)
            return true;
    }
    // Skip obvious placeholder/dummy addresses
    static const char* skip_pats[] = {
        "example","yourname","youremail","name@","test@",
        "user@","email@email","info@example","@domain",
        "noreply@example", nullptr
    };
    for (int i = 0; skip_pats[i]; ++i) {
        if (lower.find(skip_pats[i]) != std::string::npos) return true;
    }
    // Must have at least one dot in domain part
    auto at = lower.find('@');
    if (at == std::string::npos) return true;
    if (lower.find('.', at) == std::string::npos) return true;

    return false;
}

static void extract_emails_from_html(const std::string& html,
                                      std::set<std::string>& out,
                                      size_t max_emails = 10) {
    if (out.size() >= max_emails) return;

    // mailto: links are the most reliable source
    static const std::regex mailto_pat(
        R"rx(mailto:([a-zA-Z0-9._%+\-]+@[a-zA-Z0-9.\-]+\.[a-zA-Z]{2,10}))rx",
        std::regex::optimize);

    // General email pattern (also catches obfuscated plain-text emails)
    static const std::regex email_pat(
        R"rx(\b([a-zA-Z0-9._%+\-]{1,64}@[a-zA-Z0-9.\-]{1,253}\.[a-zA-Z]{2,10})\b)rx",
        std::regex::optimize);

    auto collect = [&](const std::string& email) {
        if (out.size() < max_emails && !is_junk_email(email))
            out.insert(email);
    };

    std::sregex_iterator it(html.begin(), html.end(), mailto_pat), end;
    for (; it != end && out.size() < max_emails; ++it)
        collect((*it)[1].str());

    std::sregex_iterator it2(html.begin(), html.end(), email_pat);
    for (; it2 != end && out.size() < max_emails; ++it2)
        collect((*it2)[1].str());
}

// Fetch the company website and return semicolon-separated unique emails.
// Tries homepage first, then /contact and /contact-us as fallbacks.
std::string ClutchScraper::fetch_website_emails(const std::string& website_url,
                                                  void* curl_handle) {
    if (website_url.empty()) return {};

    // Short timeout for company websites — don't block the main pipeline long
    CURL* curl = static_cast<CURL*>(curl_handle);
    long prev_timeout = 0;
    curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME, &prev_timeout);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 8000L);

    std::set<std::string> emails;
    std::string error;

    // Build a clean base URL (strip trailing slash)
    std::string base = website_url;
    while (!base.empty() && base.back() == '/') base.pop_back();

    // Try homepage then /contact only — most emails are on these two
    const char* paths[] = { "", "/contact", nullptr };

    for (int i = 0; paths[i] != nullptr; ++i) {
        std::string url = base + paths[i];
        std::string html = fetch_html(url, curl_handle, error);
        if (!html.empty()) {
            extract_emails_from_html(html, emails);
            if (!emails.empty()) break;
        }
    }

    // Restore original timeout
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, (long)opts_.transfer_timeout_ms);

    // Join with semicolons
    std::string result;
    for (const auto& e : emails) {
        if (!result.empty()) result += "; ";
        result += e;
    }
    return result;
}

// ── URL encode ────────────────────────────────────────────────────────────
std::string ClutchScraper::url_encode(const std::string& s) {
    std::string out;
    out.reserve(s.size() * 3);
    for (unsigned char c : s) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            out += (char)c;
        } else {
            char buf[4];
            snprintf(buf, sizeof(buf), "%%%02X", c);
            out += buf;
        }
    }
    return out;
}

// ── JSON string unescape (minimal: handles \", \\, \n, \r, \t, \uXXXX) ──
static std::string json_unescape(const char* p, const char* end) {
    std::string out;
    out.reserve(static_cast<size_t>(end - p));
    while (p < end) {
        if (*p == '\\' && p + 1 < end) {
            ++p;
            switch (*p) {
            case '"':  out += '"';  break;
            case '\\': out += '\\'; break;
            case '/':  out += '/';  break;
            case 'n':  out += '\n'; break;
            case 'r':  out += '\r'; break;
            case 't':  out += '\t'; break;
            case 'u':
                if (p + 4 < end) {
                    unsigned cp = 0;
                    for (int i = 1; i <= 4; ++i) {
                        cp <<= 4;
                        char x = p[i];
                        if (x >= '0' && x <= '9') cp |= x - '0';
                        else if (x >= 'a' && x <= 'f') cp |= x - 'a' + 10;
                        else if (x >= 'A' && x <= 'F') cp |= x - 'A' + 10;
                    }
                    // Encode as UTF-8
                    if (cp < 0x80) {
                        out += (char)cp;
                    } else if (cp < 0x800) {
                        out += (char)(0xC0 | (cp >> 6));
                        out += (char)(0x80 | (cp & 0x3F));
                    } else {
                        out += (char)(0xE0 | (cp >> 12));
                        out += (char)(0x80 | ((cp >> 6) & 0x3F));
                        out += (char)(0x80 | (cp & 0x3F));
                    }
                    p += 4;
                }
                break;
            default: out += *p; break;
            }
        } else {
            out += *p;
        }
        ++p;
    }
    return out;
}

// ── FlareSolverr fetch ────────────────────────────────────────────────────
// Requires FlareSolverr running locally:
//   docker run -d -p 8191:8191 ghcr.io/flaresolverr/flaresolverr:latest
//
std::string ClutchScraper::fetch_via_flaresolverr(const std::string& url,
                                                    void* curl_handle,
                                                    std::string& error) {
    CURL* curl = static_cast<CURL*>(curl_handle);

    std::string body = "{\"cmd\":\"request.get\",\"url\":\"" + url + "\",\"maxTimeout\":30000}";
    std::string response;

    struct curl_slist* h = nullptr;
    h = curl_slist_append(h, "Content-Type: application/json");

    std::string endpoint = opts_.flaresolverr_url + "/v1";
    curl_easy_setopt(curl, CURLOPT_URL,           endpoint.c_str());
    curl_easy_setopt(curl, CURLOPT_POST,           1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS,     body.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER,     h);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION,  write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA,      &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS,     35000L);

    CURLcode rc = curl_easy_perform(curl);
    curl_slist_free_all(h);

    // Clear the POST header pointer so curl doesn't hold a dangling reference.
    // worker_loop re-applies the long-lived browser headers after do_scrape returns.
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, (struct curl_slist*)nullptr);
    curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);

    if (rc != CURLE_OK) {
        error = std::string("FlareSolverr: ") + curl_easy_strerror(rc);
        return {};
    }

    // Check status field first
    if (response.find("\"status\":\"ok\"") == std::string::npos &&
        response.find("\"status\": \"ok\"") == std::string::npos) {
        // Extract message field for a useful error
        std::string msg;
        const char* msg_keys[] = {"\"message\":\"", "\"message\": \"", nullptr};
        for (int mk_i = 0; msg_keys[mk_i]; ++mk_i) {
            const char* mk = msg_keys[mk_i];
            auto mp = response.find(mk);
            if (mp != std::string::npos) {
                mp += strlen(mk);
                auto me = response.find('"', mp);
                if (me != std::string::npos)
                    msg = response.substr(mp, me - mp);
                break;
            }
        }
        error = "FlareSolverr error: " + (msg.empty() ? response.substr(0, 200) : msg);
        return {};
    }

    // Find "response": "<html>..." — allow optional space after colon
    // Search for the key inside the "solution" object
    size_t pos = std::string::npos;
    const char* resp_keys[] = {"\"response\":\"", "\"response\": \"", nullptr};
    for (int k = 0; resp_keys[k]; ++k) {
        pos = response.find(resp_keys[k]);
        if (pos != std::string::npos) {
            pos += strlen(resp_keys[k]);
            break;
        }
    }

    if (pos == std::string::npos) {
        // Dump first 400 chars to help diagnose
        std::string snippet = response.substr(0, 400);
        error = "FlareSolverr: response field not found. Reply: " + snippet;
        return {};
    }

    // Scan to end of the JSON string value
    const char* start = response.c_str() + pos;
    const char* p = start;
    while (*p) {
        if (*p == '\\') { ++p; if (*p) ++p; continue; }
        if (*p == '"') break;
        ++p;
    }

    std::string html = json_unescape(start, p);
    if (html.empty()) {
        error = "FlareSolverr: empty HTML in response";
        return {};
    }
    return html;
}

// ── ScraperAPI fetch ──────────────────────────────────────────────────────
// Sign up at https://www.scraperapi.com/ (5000 free requests/month)
// Pass your key with --scraperapi YOUR_KEY
//
std::string ClutchScraper::fetch_via_scraperapi(const std::string& url,
                                                  void* curl_handle,
                                                  std::string& error) {
    std::string api_url =
        "http://api.scraperapi.com?api_key=" + opts_.scraperapi_key +
        "&url=" + url_encode(url) +
        "&render=false";

    return fetch_html(api_url, curl_handle, error);
}
