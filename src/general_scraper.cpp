#include "general_scraper.h"
#include <curl/curl.h>
#include <cctype>
#include <chrono>
#include <cstring>
#include <regex>
#include <set>
#include <thread>

// ── curl write callback ────────────────────────────────────────────────────
static size_t gen_write_cb(char* ptr, size_t size, size_t nmemb, void* userdata) {
    auto* s = static_cast<std::string*>(userdata);
    s->append(ptr, size * nmemb);
    return size * nmemb;
}

// ── Junk email filter (same logic as clutch_scraper.cpp) ──────────────────
static bool gen_is_junk_email(const std::string& e) {
    static const char* bad_tlds[] = {
        ".png",".jpg",".jpeg",".gif",".svg",".ico",".webp",".avif",
        ".js",".ts",".css",".scss",".html",".htm",".php",".json",
        ".xml",".txt",".csv",".woff",".woff2",".ttf",".eot",".otf",
        ".map",".min",".env",".zip",".tar",".gz",".pdf",
        nullptr
    };
    std::string lower(e.size(), 0);
    for (size_t i = 0; i < e.size(); ++i)
        lower[i] = (char)tolower((unsigned char)e[i]);

    for (int i = 0; bad_tlds[i]; ++i) {
        size_t tl = strlen(bad_tlds[i]);
        if (lower.size() >= tl &&
            lower.compare(lower.size() - tl, tl, bad_tlds[i]) == 0)
            return true;
    }

    static const char* skip_pats[] = {
        "example","yourname","youremail","name@","test@",
        "user@","email@email","info@example","@domain",
        "noreply@example", nullptr
    };
    for (int i = 0; skip_pats[i]; ++i) {
        if (lower.find(skip_pats[i]) != std::string::npos) return true;
    }

    auto at = lower.find('@');
    if (at == std::string::npos) return true;
    if (lower.find('.', at) == std::string::npos) return true;

    return false;
}

static void gen_extract_emails(const std::string& html,
                                std::set<std::string>& out,
                                size_t max_emails = 10) {
    if (out.size() >= max_emails) return;

    static const std::regex mailto_pat(
        R"rx(mailto:([a-zA-Z0-9._%+\-]+@[a-zA-Z0-9.\-]+\.[a-zA-Z]{2,10}))rx",
        std::regex::optimize);
    static const std::regex email_pat(
        R"rx(\b([a-zA-Z0-9._%+\-]{1,64}@[a-zA-Z0-9.\-]{1,253}\.[a-zA-Z]{2,10})\b)rx",
        std::regex::optimize);

    auto collect = [&](const std::string& email) {
        if (out.size() < max_emails && !gen_is_junk_email(email))
            out.insert(email);
    };

    std::sregex_iterator end;
    std::sregex_iterator it(html.begin(), html.end(), mailto_pat);
    for (; it != end && out.size() < max_emails; ++it)
        collect((*it)[1].str());

    std::sregex_iterator it2(html.begin(), html.end(), email_pat);
    for (; it2 != end && out.size() < max_emails; ++it2)
        collect((*it2)[1].str());
}

// ── Constructor / Destructor ───────────────────────────────────────────────
GeneralScraper::GeneralScraper(GeneralResultCallback on_result, Options opts)
    : opts_(opts), on_result_(std::move(on_result))
{
    for (int i = 0; i < opts_.concurrency; ++i)
        workers_.emplace_back([this] { worker_loop(); });
}

GeneralScraper::~GeneralScraper() {
    if (!shutdown_.load()) {
        shutdown_ = true;
        cv_.notify_all();
    }
    for (auto& t : workers_)
        if (t.joinable()) t.join();
}

void GeneralScraper::submit(GeneralWork work) {
    {
        std::lock_guard lk(mutex_);
        queue_.push(std::move(work));
        ++submitted_;
    }
    cv_.notify_one();
}

void GeneralScraper::drain_and_shutdown() {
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
void GeneralScraper::worker_loop() {
    CURL* curl = curl_easy_init();
    if (!curl) return;

    curl_easy_setopt(curl, CURLOPT_USERAGENT,
        "Mozilla/5.0 (Windows NT 10.0; Win64; x64) "
        "AppleWebKit/537.36 (KHTML, like Gecko) "
        "Chrome/124.0.0.0 Safari/537.36");
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION,    1L);
    curl_easy_setopt(curl, CURLOPT_MAXREDIRS,         20L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, (long)opts_.connect_timeout_ms);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS,        (long)opts_.transfer_timeout_ms);
    curl_easy_setopt(curl, CURLOPT_ENCODING,          "");  // auto-decompress
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER,    0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST,    0L);
    curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE,     1L);

    if (!opts_.proxy.empty())
        curl_easy_setopt(curl, CURLOPT_PROXY, opts_.proxy.c_str());

    while (true) {
        GeneralWork work;
        {
            std::unique_lock lk(mutex_);
            cv_.wait(lk, [this] {
                return !queue_.empty() || shutdown_.load();
            });
            if (queue_.empty()) break;
            work = std::move(queue_.front());
            queue_.pop();
        }

        auto result = do_scrape(work, curl);
        on_result_(std::move(result));
        ++completed_;

        std::this_thread::sleep_for(std::chrono::milliseconds(opts_.delay_ms));
    }

    curl_easy_cleanup(curl);
}

// ── Scrape one URL ─────────────────────────────────────────────────────────
GeneralResult GeneralScraper::do_scrape(const GeneralWork& work,
                                          void* curl_handle) {
    GeneralResult result;
    result.input_url  = work.url;
    result.row_index  = work.row_index;

    std::string error;
    long        status = 0;
    std::string final_url;

    std::string html;
    for (int attempt = 0; attempt <= opts_.max_retries; ++attempt) {
        if (attempt > 0)
            std::this_thread::sleep_for(
                std::chrono::milliseconds(opts_.retry_backoff_ms * attempt));
        html = fetch_html(work.url, curl_handle, error, status, final_url);
        if (!html.empty()) break;
    }

    result.http_status = status;
    result.final_url   = final_url.empty() ? work.url : final_url;

    if (html.empty()) {
        result.error = error.empty() ? "Empty response" : error;
        return result;
    }

    result.page_title       = extract_title(html);
    result.meta_description = extract_meta_description(html);

    std::set<std::string> emails;
    gen_extract_emails(html, emails);

    // If no emails on the given page, try the /contact page
    if (emails.empty() && opts_.try_contact_page) {
        // Build origin (strip any path from the final URL)
        std::string origin = result.final_url;
        auto scheme_end = origin.find("://");
        if (scheme_end != std::string::npos) {
            auto slash = origin.find('/', scheme_end + 3);
            if (slash != std::string::npos)
                origin = origin.substr(0, slash);
        }
        if (!origin.empty()) {
            std::string contact_error;
            long contact_status = 0;
            std::string contact_final;
            std::string contact_html = fetch_html(
                origin + "/contact", curl_handle,
                contact_error, contact_status, contact_final);
            if (!contact_html.empty())
                gen_extract_emails(contact_html, emails);
        }
    }

    std::string email_str;
    for (const auto& e : emails) {
        if (!email_str.empty()) email_str += "; ";
        email_str += e;
    }
    result.emails = email_str;

    return result;
}

// ── HTTP fetch ─────────────────────────────────────────────────────────────
std::string GeneralScraper::fetch_html(const std::string& url,
                                        void* curl_handle,
                                        std::string& error,
                                        long& http_status_out,
                                        std::string& final_url_out) {
    CURL* curl = static_cast<CURL*>(curl_handle);
    std::string body;

    curl_easy_setopt(curl, CURLOPT_URL,           url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, gen_write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA,     &body);
    curl_easy_setopt(curl, CURLOPT_HTTPGET,       1L);

    CURLcode rc = curl_easy_perform(curl);
    if (rc != CURLE_OK) {
        error = curl_easy_strerror(rc);
        return {};
    }

    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_status_out);

    char* eff = nullptr;
    curl_easy_getinfo(curl, CURLINFO_EFFECTIVE_URL, &eff);
    if (eff) final_url_out = eff;

    if (http_status_out < 200 || http_status_out >= 400) {
        error = "HTTP " + std::to_string(http_status_out);
        return {};
    }
    return body;
}

// ── HTML extraction ────────────────────────────────────────────────────────
std::string GeneralScraper::extract_title(const std::string& html) {
    static const std::regex pat(
        R"rx(<title[^>]*>([\s\S]*?)<\/title>)rx",
        std::regex::icase | std::regex::optimize);
    std::smatch m;
    if (!std::regex_search(html, m, pat)) return {};

    std::string t = m[1].str();
    std::string out;
    bool last_space = true;
    for (unsigned char c : t) {
        if (std::isspace(c)) {
            if (!last_space) { out += ' '; last_space = true; }
        } else {
            out += (char)c;
            last_space = false;
        }
    }
    while (!out.empty() && out.back() == ' ') out.pop_back();
    return out;
}

std::string GeneralScraper::extract_meta_description(const std::string& html) {
    // name="description" before content="..."
    static const std::regex pat1(
        R"rx(<meta[^>]+name\s*=\s*["']description["'][^>]+content\s*=\s*["']([^"']*))rx",
        std::regex::icase | std::regex::optimize);
    // content="..." before name="description"
    static const std::regex pat2(
        R"rx(<meta[^>]+content\s*=\s*["']([^"']*)[^>]+name\s*=\s*["']description["'])rx",
        std::regex::icase | std::regex::optimize);
    std::smatch m;
    if (std::regex_search(html, m, pat1)) return m[1].str();
    if (std::regex_search(html, m, pat2)) return m[1].str();
    return {};
}
