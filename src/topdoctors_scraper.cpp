#include "topdoctors_scraper.h"
#include "output_writer.h"

#include <curl/curl.h>
#include <nlohmann/json.hpp>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <fstream>
#include <initializer_list>
#include <map>
#include <mutex>
#include <regex>
#include <set>
#include <thread>

using json = nlohmann::json;

namespace topdoctors {

static const char* kDefaultHost = "https://www.topdoctors.co.uk";

// TopDoctors country sites this scraper understands. Input-list mode accepts
// profile URLs from any of them (the parser is domain-agnostic).
const std::vector<Site>& known_sites() {
    static const std::vector<Site> sites = {
        {"https://www.topdoctors.co.uk",  "doctor", "United Kingdom", "uk"},
        {"https://www.topdoctors.es",     "doctor", "Spain",          "es"},
        {"https://www.topdoctors.it",     "dottor", "Italy",          "it"},
        {"https://www.topdoctors.mx",     "doctor", "Mexico",         "mx"},
        {"https://www.topdoctors.com.co", "doctor", "Colombia",       "co"},
        {"https://www.topdoctors.cl",     "doctor", "Chile",          "cl"},
        {"https://www.topdoctors.com.ar", "doctor", "Argentina",      "ar"},
        {"https://www.topdoctors.ie",     "doctor", "Ireland",        "ie"},
    };
    return sites;
}

const Site* find_site(const std::string& code_host_or_url) {
    for (const auto& s : known_sites()) {
        if (code_host_or_url == s.code) return &s;
        // host itself, or any URL on that host ("<host>/...")
        const std::string h = s.host;
        if (code_host_or_url == h ||
            code_host_or_url.compare(0, h.size() + 1, h + "/") == 0)
            return &s;
    }
    return nullptr;
}

// Path segment for a host ("doctor" everywhere except Italy's "dottor").
static std::string segment_for_host(const std::string& host) {
    const Site* s = find_site(host);
    return s ? s->segment : "doctor";
}

// ── curl write callback ─────────────────────────────────────────────────────
static size_t write_cb(char* ptr, size_t size, size_t nmemb, void* userdata) {
    auto* s = static_cast<std::string*>(userdata);
    s->append(ptr, size * nmemb);
    return size * nmemb;
}

// ── string helpers ──────────────────────────────────────────────────────────
static std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n\xC2\xA0");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n\xC2\xA0");
    return s.substr(a, b - a + 1);
}

static std::string trim_trailing_slash(std::string s) {
    while (!s.empty() && s.back() == '/') s.pop_back();
    return s;
}

static void append_utf8(std::string& out, unsigned cp) {
    if (cp < 0x80) out += (char)cp;
    else if (cp < 0x800) {
        out += (char)(0xC0 | (cp >> 6));
        out += (char)(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        out += (char)(0xE0 | (cp >> 12));
        out += (char)(0x80 | ((cp >> 6) & 0x3F));
        out += (char)(0x80 | (cp & 0x3F));
    } else {
        out += (char)(0xF0 | (cp >> 18));
        out += (char)(0x80 | ((cp >> 12) & 0x3F));
        out += (char)(0x80 | ((cp >> 6) & 0x3F));
        out += (char)(0x80 | (cp & 0x3F));
    }
}

// Decode the common HTML entities found on the site.
static std::string decode_entities(const std::string& in) {
    std::string s;
    s.reserve(in.size());
    for (size_t i = 0; i < in.size();) {
        if (in[i] == '&') {
            size_t semi = in.find(';', i);
            if (semi != std::string::npos && semi - i <= 10) {
                std::string ent = in.substr(i + 1, semi - i - 1);
                if      (ent == "amp")  { s += '&'; i = semi + 1; continue; }
                else if (ent == "lt")   { s += '<'; i = semi + 1; continue; }
                else if (ent == "gt")   { s += '>'; i = semi + 1; continue; }
                else if (ent == "quot") { s += '"'; i = semi + 1; continue; }
                else if (ent == "apos") { s += '\''; i = semi + 1; continue; }
                else if (ent == "nbsp") { s += ' '; i = semi + 1; continue; }
                else if (!ent.empty() && ent[0] == '#') {
                    unsigned cp = 0;
                    bool ok = false;
                    if (ent.size() > 2 && (ent[1] == 'x' || ent[1] == 'X')) {
                        ok = true;
                        for (size_t k = 2; k < ent.size(); ++k) {
                            char c = ent[k]; cp <<= 4;
                            if (c >= '0' && c <= '9') cp |= c - '0';
                            else if (c >= 'a' && c <= 'f') cp |= c - 'a' + 10;
                            else if (c >= 'A' && c <= 'F') cp |= c - 'A' + 10;
                            else { ok = false; break; }
                        }
                    } else {
                        ok = ent.size() > 1;
                        for (size_t k = 1; k < ent.size(); ++k) {
                            if (ent[k] < '0' || ent[k] > '9') { ok = false; break; }
                            cp = cp * 10 + (ent[k] - '0');
                        }
                    }
                    if (ok) { append_utf8(s, cp); i = semi + 1; continue; }
                }
            }
        }
        s += in[i++];
    }
    return s;
}

// Collapse all runs of whitespace to a single space and trim.
static std::string collapse_ws(const std::string& in) {
    std::string out;
    out.reserve(in.size());
    bool sp = true;
    for (unsigned char c : in) {
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            if (!sp) { out += ' '; sp = true; }
        } else { out += (char)c; sp = false; }
    }
    while (!out.empty() && out.back() == ' ') out.pop_back();
    return out;
}

// Strip HTML markup -> plain text (block tags become spaces).
static std::string html_to_text(const std::string& html) {
    static const std::regex br(R"(<br\s*/?>)", std::regex::icase);
    static const std::regex block(R"(</(p|div|li|ul|ol|h[1-6]|tr|td|section|span)>)",
                                  std::regex::icase);
    static const std::regex tag(R"(<[^>]+>)");
    std::string t = std::regex_replace(html, br, " ");
    t = std::regex_replace(t, block, " ");
    t = std::regex_replace(t, tag, "");
    t = decode_entities(t);
    return collapse_ws(t);
}

static std::string join(const std::vector<std::string>& v, const std::string& sep) {
    std::string out;
    for (const auto& s : v) {
        if (s.empty()) continue;
        if (!out.empty()) out += sep;
        out += s;
    }
    return out;
}

static std::string clean_url(std::string u) {
    u = decode_entities(u);   // e.g. &amp; -> & in query strings
    while (!u.empty()) {
        char c = u.back();
        if (c == '\\' || c == '"' || c == '\'' || c == ')' || c == ',' ||
            c == ';' || c == '.' || c == '>' || c == '<')
            u.pop_back();
        else break;
    }
    return u;
}

// Return the first absolute URL in `html` that contains `needle`.
static std::string find_url_containing(const std::string& html, const std::string& needle) {
    size_t p = html.find(needle);
    if (p == std::string::npos) return "";
    size_t ws = p > 80 ? p - 80 : 0;
    std::string win = html.substr(ws, 500);
    static const std::regex rx(R"(https?://[^\s"'<>\\)]+)");
    for (std::sregex_iterator it(win.begin(), win.end(), rx), e; it != e; ++it) {
        std::string u = it->str();
        if (u.find(needle) != std::string::npos) return clean_url(u);
    }
    return "";
}

// ── JSON helpers ────────────────────────────────────────────────────────────
static bool type_is(const json& n, const char* t) {
    if (!n.is_object() || !n.contains("@type")) return false;
    const auto& v = n["@type"];
    if (v.is_string()) return v.get<std::string>() == t;
    if (v.is_array())
        for (const auto& e : v)
            if (e.is_string() && e.get<std::string>() == t) return true;
    return false;
}

static std::string jstr(const json& n, const char* key) {
    if (!n.is_object() || !n.contains(key) || n[key].is_null()) return "";
    const auto& v = n[key];
    if (v.is_string())  return v.get<std::string>();
    if (v.is_number())  return v.dump();
    if (v.is_boolean()) return v.get<bool>() ? "true" : "false";
    return "";
}

// ── FlareSolverr fetch ──────────────────────────────────────────────────────
std::string fetch_via_flaresolverr(void* curl_handle, const std::string& fs_url,
                                    const std::string& url, long max_timeout_ms,
                                    std::string& error) {
    CURL* curl = static_cast<CURL*>(curl_handle);
    if (!curl) { error = "no curl handle"; return {}; }

    json body = {{"cmd", "request.get"}, {"url", url}, {"maxTimeout", max_timeout_ms}};
    std::string payload = body.dump();
    std::string endpoint = trim_trailing_slash(fs_url) + "/v1";
    std::string resp;

    curl_slist* h = nullptr;
    h = curl_slist_append(h, "Content-Type: application/json");

    curl_easy_reset(curl);
    curl_easy_setopt(curl, CURLOPT_URL,            endpoint.c_str());
    curl_easy_setopt(curl, CURLOPT_POST,           1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS,     payload.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE,  (long)payload.size());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER,     h);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION,  write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA,      &resp);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, 15000L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS,     max_timeout_ms + 20000);

    CURLcode rc = curl_easy_perform(curl);
    curl_slist_free_all(h);

    if (rc != CURLE_OK) {
        error = std::string("FlareSolverr connection: ") + curl_easy_strerror(rc);
        return {};
    }

    json j = json::parse(resp, nullptr, false);
    if (j.is_discarded()) { error = "FlareSolverr: invalid JSON response"; return {}; }

    if (j.value("status", std::string()) != "ok") {
        error = "FlareSolverr: " + j.value("message", j.value("status", std::string("error")));
        return {};
    }
    if (!j.contains("solution")) { error = "FlareSolverr: no solution field"; return {}; }

    const auto& sol = j["solution"];
    long httpStatus = sol.value("status", 0L);
    std::string html = sol.value("response", std::string());

    if (html.empty()) {
        error = "FlareSolverr: empty HTML (http " + std::to_string(httpStatus) + ")";
        return {};
    }
    if (html.size() < 20000 && html.find("Just a moment") != std::string::npos) {
        error = "Cloudflare challenge not solved";
        return {};
    }
    return html;
}

// ── ld+json block extraction (fast, non-regex) ──────────────────────────────
static std::vector<std::string> extract_ldjson_blocks(const std::string& html) {
    std::vector<std::string> out;
    size_t pos = 0;
    while (true) {
        size_t s = html.find("application/ld+json", pos);
        if (s == std::string::npos) break;
        size_t gt = html.find('>', s);
        if (gt == std::string::npos) break;
        size_t end = html.find("</script>", gt);
        if (end == std::string::npos) break;
        out.push_back(html.substr(gt + 1, end - (gt + 1)));
        pos = end + 9;
    }
    return out;
}

// Return the @graph array from a profile page, or a null json.
static json find_graph(const std::string& html) {
    for (const auto& block : extract_ldjson_blocks(html)) {
        json j = json::parse(block, nullptr, false);
        if (j.is_discarded()) continue;
        if (j.is_object() && j.contains("@graph") && j["@graph"].is_array())
            return j["@graph"];
    }
    return json();
}

// ── HTML-only field extraction ──────────────────────────────────────────────
// Balanced-<div> extraction of the "Professional statement" biography.
static std::string extract_biography(const std::string& html) {
    size_t p = html.find("itemprop=\"description\"");
    if (p == std::string::npos) return "";
    size_t gt = html.find('>', p);
    if (gt == std::string::npos) return "";
    size_t contentStart = gt + 1, i = contentStart;
    int depth = 1;
    while (i < html.size() && depth > 0) {
        size_t open  = html.find("<div", i);
        size_t close = html.find("</div", i);
        if (close == std::string::npos) break;
        if (open != std::string::npos && open < close) { ++depth; i = open + 4; }
        else {
            --depth;
            if (depth == 0) return html_to_text(html.substr(contentStart, close - contentStart));
            i = close + 5;
        }
    }
    return "";
}

// CV credentials from section#tab-cv, returned as { section-heading -> "a | b" }.
static std::map<std::string, std::string> extract_cv(const std::string& html) {
    std::map<std::string, std::string> out;
    size_t start = html.find("id=\"tab-cv\"");
    if (start == std::string::npos) return out;
    size_t next = html.find("id=\"tab-", start + 8);
    std::string slice = html.substr(start, (next == std::string::npos ? std::string::npos
                                                                       : next - start));

    static const std::regex h3(R"(<h3[^>]*profile-title-3[^>]*>([\s\S]*?)</h3>)", std::regex::icase);
    static const std::regex li(R"(<li[^>]*>([\s\S]*?)</li>)", std::regex::icase);

    std::sregex_iterator it(slice.begin(), slice.end(), h3), end;
    for (; it != end; ++it) {
        std::string heading = collapse_ws(html_to_text(it->str(1)));
        if (heading.empty()) continue;

        size_t segStart = it->position() + it->length();
        auto nxt = it; ++nxt;
        size_t segEnd = (nxt != end) ? (size_t)nxt->position() : slice.size();
        std::string seg = slice.substr(segStart, segEnd - segStart);

        std::vector<std::string> items;
        for (std::sregex_iterator li_it(seg.begin(), seg.end(), li), li_end; li_it != li_end; ++li_it) {
            std::string item = collapse_ws(html_to_text(li_it->str(1)));
            if (!item.empty()) items.push_back(item);
        }
        if (!items.empty()) out[heading] = join(items, " | ");
    }
    return out;
}

// ── build address string from a PostalAddress node ──────────────────────────
static std::string build_address(const json& addr) {
    if (!addr.is_object()) return "";
    std::vector<std::string> parts = {
        jstr(addr, "streetAddress"), jstr(addr, "addressLocality"),
        jstr(addr, "addressRegion"), jstr(addr, "postalCode")};
    return join(parts, ", ");
}

static std::string normalize_phone(std::string t) {
    const std::string pre = "+44 0";
    if (t.rfind(pre, 0) == 0) t = "+44 " + t.substr(pre.size());
    return t;
}

// Best-effort postcode from a free-text address (used when the JSON-LD
// PostalAddress has no explicit postalCode field). Tries a UK-format
// postcode first, then a Spanish 5-digit código postal.
static std::string extract_postcode(const std::string& s) {
    static const std::regex uk(R"([A-Z]{1,2}\d[A-Z\d]?\s*\d[A-Z]{2})", std::regex::icase);
    static const std::regex es(R"((^|[^\d])(\d{5})($|[^\d]))");
    std::smatch m;
    if (std::regex_search(s, m, uk)) return m.str();
    if (std::regex_search(s, m, es)) return m[2].str();
    return "";
}

// ── Profile parse ────────────────────────────────────────────────────────────
DoctorRecord parse_profile(const std::string& html, const std::string& profile_url) {
    DoctorRecord r;
    r.profile_url = profile_url;
    if (const Site* site = find_site(profile_url)) {
        r.country = site->country;
        r.source_site = site->host;
        const std::string strip = "https://www.";
        if (r.source_site.rfind(strip, 0) == 0) r.source_site = r.source_site.substr(strip.size());
    }

    json graph = find_graph(html);
    if (graph.is_array()) {
        // Physician / Person node
        for (const auto& n : graph) {
            if (!type_is(n, "Physician")) continue;
            r.honorific_prefix = jstr(n, "honorificPrefix");
            r.given_name       = jstr(n, "givenName");
            r.family_name      = jstr(n, "familyName");
            r.gender           = jstr(n, "gender");
            r.description_seo  = jstr(n, "description");

            std::string nm = jstr(n, "name");
            if (nm.empty()) nm = trim(r.given_name + " " + r.family_name);
            r.name_full = nm;
            if (!r.honorific_prefix.empty() && nm.rfind(r.honorific_prefix, 0) != 0)
                r.name_full = r.honorific_prefix + " " + nm;

            // National registration number — the propertyID varies per country
            // (GMC on .co.uk, numeroColegiado on .es, ordineMedici on .it,
            // cedulaProfesional on .mx/.com.co/.com.ar/.ie ...). Take the GMC
            // value when present; otherwise join all identifier values (Mexican
            // doctors often list two cédulas). All land in gmc_registration.
            if (n.contains("identifier") && n["identifier"].is_array()) {
                std::vector<std::string> ids;
                for (const auto& id : n["identifier"]) {
                    std::string val = jstr(id, "value");
                    if (val.empty()) continue;
                    if (jstr(id, "propertyID") == "GMC") { ids = {val}; break; }
                    ids.push_back(val);
                }
                r.gmc_registration = join(ids, "; ");
            }

            if (n.contains("aggregateRating")) {
                r.rating       = jstr(n["aggregateRating"], "ratingValue");
                r.review_count = jstr(n["aggregateRating"], "reviewCount");
            }
            if (n.contains("memberOf") && n["memberOf"].is_array()) {
                std::vector<std::string> m;
                for (const auto& o : n["memberOf"]) m.push_back(jstr(o, "name"));
                r.professional_memberships = join(m, "; ");
            }
            if (n.contains("availableService") && n["availableService"].is_array()) {
                std::vector<std::string> s;
                for (const auto& o : n["availableService"]) s.push_back(trim(jstr(o, "name")));
                r.conditions_treated = join(s, "; ");
            }
            if (n.contains("review") && n["review"].is_array()) {
                std::vector<std::string> revs;
                for (const auto& rv : n["review"]) {
                    std::string author;
                    if (rv.contains("author")) {
                        if (rv["author"].is_object())      author = jstr(rv["author"], "name");
                        else if (rv["author"].is_string()) author = rv["author"].get<std::string>();
                    }
                    std::string rating = rv.contains("reviewRating")
                                             ? jstr(rv["reviewRating"], "ratingValue") : "";
                    std::string date = jstr(rv, "datePublished");
                    std::string body = jstr(rv, "reviewBody");
                    std::string one;
                    if (!rating.empty()) one += rating + "/5 ";
                    if (!author.empty()) one += "by " + author + " ";
                    if (!date.empty())   one += "(" + date + ") ";
                    if (!body.empty())   one += ": " + body;
                    one = trim(one);
                    if (!one.empty()) revs.push_back(one);
                }
                r.reviews = join(revs, " || ");
            }
            break;
        }

        // MedicalClinic nodes (first -> clinic_1, second -> clinic_2)
        int clinic = 0;
        for (const auto& n : graph) {
            if (!type_is(n, "MedicalClinic")) continue;
            ++clinic;
            std::string name = jstr(n, "name");
            std::string addr = n.contains("address") ? build_address(n["address"]) : "";
            std::string post = n.contains("address") ? jstr(n["address"], "postalCode") : "";
            std::string tel  = normalize_phone(jstr(n, "telephone"));
            if (post.empty()) post = extract_postcode(addr);
            if (clinic == 1) {
                r.clinic_1_name = name;
                r.clinic_1_address = addr;
                r.clinic_1_postcode = post;
                r.telephone = tel;
                if (n.contains("geo")) {
                    r.clinic_1_lat = jstr(n["geo"], "latitude");
                    r.clinic_1_lng = jstr(n["geo"], "longitude");
                }
            } else if (clinic == 2) {
                r.clinic_2_name = name;
                r.clinic_2_address = addr;
                if (r.telephone.empty()) r.telephone = tel;
            }
        }

        // Specialty = breadcrumb position 3
        for (const auto& n : graph) {
            if (!type_is(n, "BreadcrumbList") || !n.contains("itemListElement")) continue;
            for (const auto& el : n["itemListElement"]) {
                if (el.value("position", 0) == 3) {
                    r.specialty = jstr(el, "name");
                    if (r.specialty.empty() && el.contains("item"))
                        r.specialty = jstr(el["item"], "name");
                }
            }
            break;
        }

        // Image (prefer the #mainimage node)
        for (const auto& n : graph) {
            if (!type_is(n, "ImageObject")) continue;
            std::string cu = jstr(n, "contentUrl");
            std::string id = jstr(n, "@id");
            if (r.image_url.empty() || id.find("#mainimage") != std::string::npos)
                r.image_url = cu;
        }
    } else {
        r.error = "no JSON-LD @graph found";
    }

    // provider_id from the image CDN path .../provider/<id>/...
    {
        std::smatch m;
        static const std::regex pid(R"(/provider/(\d+)/)");
        if (std::regex_search(r.image_url, m, pid)) r.provider_id = m[1].str();
    }

    // HTML-only fields
    r.biography = extract_biography(html);
    {
        auto cv = extract_cv(html);
        // Section headings differ per country site — English (.co.uk/.ie),
        // Spanish (.es/.mx/.com.co/.cl/.com.ar), Italian (.it). First candidate
        // found wins.
        auto get = [&](std::initializer_list<const char*> names) {
            for (const char* h : names) {
                auto i = cv.find(h);
                if (i != cv.end()) return i->second;
            }
            return std::string();
        };
        r.cv_experience     = get({"Professional experience", "Experiencia profesional",
                                   "Esperienza professionale"});
        r.cv_subspecialties = get({"Subspecialties", "Subespecialización",
                                   "Subspecializzazione", "Specializzazione"});
        r.cv_memberships    = get({"Professional memberships",
                                   "Miembro de asociaciones médicas privadas",
                                   "Membro di società scientifiche"});
        r.cv_education      = get({"Education", "Logros académicos destacados",
                                   "Risultati accademici salienti",
                                   "Formación académica", "Formación"});
        r.cv_teaching       = get({"Teaching posts", "Docencia", "Docenze"});
        r.cv_positions      = get({"Positions in organisations",
                                   "Cargos en organizaciones", "Cargos"});
        r.cv_publications   = get({"Publications and conferences",
                                   "Publicaciones y conferencias",
                                   "Pubblicazioni e conferenze"});
        r.cv_awards         = get({"Prizes and awards", "Premios y reconocimientos",
                                   "Premi e riconoscimenti"});
        r.cv_languages      = get({"Languages spoken", "Idiomas", "Lingue"});
    }
    r.linkedin_url   = find_url_containing(html, "linkedin.com/in/");
    r.pubmed_url     = find_url_containing(html, "ncbi.nlm.nih.gov/pubmed");
    if (r.pubmed_url.empty()) r.pubmed_url = find_url_containing(html, "pubmed.ncbi");
    // personal_website: no reliable site-wide hook — left blank (usually absent).

    if (r.error.empty() && r.name_full.empty()) r.error = "no doctor data parsed";
    return r;
}

// ── Listing parse ───────────────────────────────────────────────────────────
int parse_max_page(const std::string& listing_html) {
    int mx = 0;
    // segment is "doctor" on all sites except Italy's "dottor"
    static const std::regex rx(R"(/(?:doctor|dottor)/\?page=(\d+))");
    for (std::sregex_iterator it(listing_html.begin(), listing_html.end(), rx), e; it != e; ++it)
        mx = std::max(mx, std::stoi((*it)[1].str()));
    return mx;
}

static std::string normalize_profile_url(std::string u, const std::string& host) {
    // strip fragment / query
    auto hash = u.find('#'); if (hash != std::string::npos) u = u.substr(0, hash);
    auto q    = u.find('?'); if (q != std::string::npos) u = u.substr(0, q);
    if (u.rfind("http", 0) != 0) {
        if (!u.empty() && u[0] != '/') u = "/" + u;
        u = host + u;
    }
    if (!u.empty() && u.back() != '/') u += '/';
    return u;
}

// True when `u` is exactly <host>/<segment>/<slug>/ with a non-empty
// [a-z0-9-] slug (case-insensitive).
static bool is_profile_url(const std::string& u, const std::string& host,
                           const std::string& segment) {
    const std::string prefix = host + "/" + segment + "/";
    if (u.size() <= prefix.size() + 1 || u.compare(0, prefix.size(), prefix) != 0)
        return false;
    if (u.back() != '/') return false;
    for (size_t i = prefix.size(); i + 1 < u.size(); ++i) {
        char c = (char)std::tolower((unsigned char)u[i]);
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-'))
            return false;
    }
    return true;
}

// True when `u` is a profile URL on ANY known TopDoctors country site.
static bool is_known_profile_url(const std::string& u) {
    for (const auto& s : known_sites())
        if (is_profile_url(u, s.host, s.segment)) return true;
    return false;
}

std::vector<std::string> parse_listing_profile_urls(const std::string& listing_html,
                                                    const std::string& host) {
    const std::string segment = segment_for_host(host);
    std::vector<std::string> urls;
    std::set<std::string> seen;
    auto add = [&](const std::string& raw) {
        std::string u = normalize_profile_url(raw, host);
        if (!is_profile_url(u, host, segment)) return;
        if (seen.insert(u).second) urls.push_back(u);
    };

    // Primary: JSON-LD ItemList
    for (const auto& block : extract_ldjson_blocks(listing_html)) {
        json j = json::parse(block, nullptr, false);
        if (j.is_discarded() || !j.is_object()) continue;
        if (!j.contains("itemListElement") || !j["itemListElement"].is_array()) continue;
        for (const auto& el : j["itemListElement"]) {
            std::string u = jstr(el, "url");
            if (u.empty() && el.contains("item")) u = jstr(el["item"], "url");
            if (!u.empty()) add(u);
        }
    }

    // Fallback / supplement: raw hrefs
    static const std::regex href(R"(href=["'](/(?:doctor|dottor)/[a-z0-9\-]+/?)["'])",
                                 std::regex::icase);
    for (std::sregex_iterator it(listing_html.begin(), listing_html.end(), href), e; it != e; ++it)
        add((*it)[1].str());

    return urls;
}

// ── DoctorRecord row mapping ─────────────────────────────────────────────────
std::vector<std::string> DoctorRecord::headers() {
    return {"provider_id", "profile_url", "country", "source_site",
            "name_full", "honorific_prefix",
            "given_name", "family_name", "gender", "specialty", "gmc_registration",
            "rating", "review_count", "description_seo", "biography", "telephone",
            "clinic_1_name", "clinic_1_address", "clinic_1_postcode", "clinic_1_lat",
            "clinic_1_lng", "clinic_2_name", "clinic_2_address", "image_url",
            "professional_memberships", "conditions_treated",
            "cv_experience", "cv_subspecialties", "cv_memberships", "cv_education",
            "cv_teaching", "cv_positions", "cv_publications", "cv_awards", "cv_languages",
            "linkedin_url", "personal_website", "pubmed_url", "reviews", "error"};
}

std::vector<std::string> DoctorRecord::to_row() const {
    return {provider_id, profile_url, country, source_site,
            name_full, honorific_prefix, given_name,
            family_name, gender, specialty, gmc_registration, rating, review_count,
            description_seo, biography, telephone, clinic_1_name, clinic_1_address,
            clinic_1_postcode, clinic_1_lat, clinic_1_lng, clinic_2_name,
            clinic_2_address, image_url, professional_memberships, conditions_treated,
            cv_experience, cv_subspecialties, cv_memberships, cv_education,
            cv_teaching, cv_positions, cv_publications, cv_awards, cv_languages,
            linkedin_url, personal_website, pubmed_url, reviews, error};
}

static void sleep_ms(long ms) {
    if (ms > 0) std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

// Fetch with retries/backoff.
static std::string fetch_retry(void* c, const std::string& fs, const std::string& url,
                               const CrawlOptions& o, std::string& err) {
    std::string html;
    for (int a = 0; a <= o.max_retries; ++a) {
        if (a > 0) sleep_ms(o.retry_backoff_ms * a);
        html = fetch_via_flaresolverr(c, fs, url, o.fs_max_timeout_ms, err);
        if (!html.empty()) break;
    }
    return html;
}

// ── Orchestration (interleaved discovery + extraction, resumable) ────────────
//
// A single pool of `concurrency` workers pulls tasks from one queue. A task is
// either DISCOVER (fetch a listing page → enqueue the doctor URLs it finds plus
// the next page) or SCRAPE (fetch + parse one doctor). Because page 1's doctors
// are enqueued immediately, rows start landing within seconds instead of after
// all ~562 listing pages are walked. Rows are written to the CSV, a chunk-wise
// .log, and the .done checkpoint as they arrive — so the output file fills live.
//
CrawlResult run_crawl(const CrawlOptions& opts, ProgressFn on_progress,
                      RecordFn on_record, StopFn should_stop) {
    CrawlResult res;
    if (opts.flaresolverr_url.empty()) { res.error = "FlareSolverr URL is required"; return res; }
    if (opts.output_csv.empty())       { res.error = "Output CSV path is required"; return res; }

    const std::string fs        = trim_trailing_slash(opts.flaresolverr_url);
    const std::string host      = trim_trailing_slash(opts.host.empty() ? kDefaultHost
                                                                        : opts.host);
    const std::string listing   = host + "/" + segment_for_host(host) + "/";
    const std::string tag       = opts.checkpoint_tag.empty() ? "" : "." + opts.checkpoint_tag;
    const std::string urls_path = opts.output_csv + tag + ".urls.tsv";
    const std::string urls_done = opts.output_csv + tag + ".urls.done";
    const std::string done_path = opts.output_csv + ".done";
    const std::string log_path  = opts.output_csv + ".log";

    auto progress = [&](int c, int t, const std::string& ph) { if (on_progress) on_progress(c, t, ph); };
    auto stopped  = [&]() { return should_stop && should_stop(); };

    // ── resume state ─────────────────────────────────────────────────────────
    std::set<std::string> done;
    if (opts.resume) {
        std::ifstream in(done_path);
        std::string line;
        while (std::getline(in, line)) { line = trim(line); if (!line.empty()) done.insert(line); }
    }
    bool already_discovered = false;
    std::vector<std::string> preloaded;
    {
        std::ifstream dm(urls_done), ui(urls_path);
        if (opts.resume && dm.good() && ui.good()) {
            std::string line;
            while (std::getline(ui, line)) { line = trim(line); if (!line.empty()) preloaded.push_back(line); }
            already_discovered = !preloaded.empty();
        }
    }

    // ── outputs (append when resuming) ────────────────────────────────────────
    OutputWriter writer(opts.output_csv, DoctorRecord::headers(), /*append=*/opts.resume);
    std::ofstream donef(done_path, std::ios::app);
    std::ofstream logf(log_path, opts.resume ? std::ios::app : std::ios::trunc);
    std::ofstream urlsf(urls_path,
                        (opts.resume && already_discovered) ? std::ios::app : std::ios::trunc);
    std::mutex wm;   // guards ALL file writes (CSV, .done, .log, .urls.tsv)

    logf << "==== TopDoctors crawl "
         << ((already_discovered || !done.empty()) ? "(resume)" : "(fresh)")
         << " host=" << host
         << " out=" << opts.output_csv << " concurrency=" << opts.concurrency << " ====\n";
    logf.flush();

    // chunk-log state (touched only under wm)
    int recv = 0, ok = 0, bad = 0;
    const int chunk = opts.log_chunk > 0 ? opts.log_chunk : 25;
    const auto headers = DoctorRecord::headers();
    auto log_record = [&](const DoctorRecord& r) {              // call under wm
        ++recv;
        if (r.error.empty()) ++ok; else ++bad;
        auto row = r.to_row();
        logf << "\n----- record #" << recv << (r.error.empty() ? "  [OK]" : "  [ERROR]") << " -----\n";
        for (size_t i = 0; i < headers.size() && i < row.size(); ++i) {
            std::string v = row[i];
            if (v.empty()) continue;
            if (v.size() > 160) v = v.substr(0, 160) + "... (" + std::to_string(row[i].size()) + " chars)";
            logf << "    " << headers[i] << ": " << v << "\n";
        }
        if (recv % chunk == 0)
            logf << "======== CHUNK: " << recv << " received  (" << ok << " ok / " << bad
                 << " failed) ========\n";
        logf.flush();
    };

    // ── shared task queue ─────────────────────────────────────────────────────
    enum class Kind { Discover, Scrape };
    struct Task { Kind kind; int page; std::string url; };

    std::mutex m;
    std::condition_variable cv;
    std::deque<Task> q;
    long pending = 0;
    std::set<std::string> seen;      // profile URLs already queued
    std::set<int> pages_seen;        // listing pages already queued
    int N = -1;                      // total pages (known after page 1)
    std::atomic<int> discovered{0}, completed{0}, failed{0};
    std::string disc_error;

    // input-list mode: caller supplied explicit profile URLs → skip discovery.
    // URLs from ANY known TopDoctors country site are accepted (mixed lists work;
    // the profile parser is domain-agnostic).
    std::vector<std::string> seeds_norm;
    if (!opts.seed_urls.empty()) {
        std::set<std::string> uniq;
        for (const auto& raw : opts.seed_urls) {
            std::string u = normalize_profile_url(trim(raw), host);
            if (is_known_profile_url(u) && uniq.insert(u).second) seeds_norm.push_back(u);
        }
    }

    // seed the queue
    if (!seeds_norm.empty()) {
        std::lock_guard<std::mutex> lk(m);
        for (const auto& u : seeds_norm) {
            if (done.count(u) || !seen.insert(u).second) continue;
            if (opts.max_profiles > 0 && discovered.load() >= opts.max_profiles) break;
            q.push_back({Kind::Scrape, 0, u});
            ++pending; discovered.fetch_add(1);
        }
        progress(0, discovered.load(),
                 "Loaded " + std::to_string(discovered.load()) + " profile URLs from input file");
    } else if (already_discovered) {
        std::lock_guard<std::mutex> lk(m);
        for (const auto& u : preloaded) {
            if (done.count(u) || !seen.insert(u).second) continue;
            if (opts.max_profiles > 0 && discovered.load() >= opts.max_profiles) break;
            q.push_back({Kind::Scrape, 0, u});
            ++pending; discovered.fetch_add(1);
        }
        progress(0, discovered.load(), "Resuming: " + std::to_string(discovered.load()) + " profiles queued");
    } else {
        std::lock_guard<std::mutex> lk(m);
        pages_seen.insert(1);
        q.push_back({Kind::Discover, 1, ""});
        ++pending;
        progress(0, 0, "Discovering: fetching listing page 1...");
    }

    // ── worker ────────────────────────────────────────────────────────────────
    auto worker = [&]() {
        CURL* c = curl_easy_init();
        if (!c) return;
        while (true) {
            Task t;
            {
                std::unique_lock<std::mutex> lk(m);
                cv.wait(lk, [&] { return !q.empty() || pending == 0 || stopped(); });
                if (stopped()) break;
                if (q.empty()) { if (pending == 0) { cv.notify_all(); break; } continue; }
                t = std::move(q.front());
                q.pop_front();
            }

            if (t.kind == Kind::Discover) {
                std::string err;
                std::string url = (t.page == 1) ? listing
                                     : listing + "?page=" + std::to_string(t.page);
                std::string html = fetch_retry(c, fs, url, opts, err);
                std::vector<std::string> found;
                if (!html.empty()) found = parse_listing_profile_urls(html, host);
                else if (t.page == 1) disc_error = err;

                std::vector<std::string> fresh;
                bool last_page = false;
                {
                    std::lock_guard<std::mutex> lk(m);
                    if (t.page == 1) {
                        N = parse_max_page(html);
                        if (N <= 0) N = 1;
                        if (opts.max_pages > 0) N = std::min(N, opts.max_pages);
                    }
                    for (const auto& u : found) {
                        if (opts.max_profiles > 0 && discovered.load() >= opts.max_profiles) break;
                        if (done.count(u) || !seen.insert(u).second) continue;
                        q.push_back({Kind::Scrape, 0, u});
                        ++pending; discovered.fetch_add(1);
                        fresh.push_back(u);
                    }
                    bool cap_hit = opts.max_profiles > 0 && discovered.load() >= opts.max_profiles;
                    last_page = (t.page >= N) || cap_hit;
                    if (!last_page && pages_seen.insert(t.page + 1).second) {
                        q.push_back({Kind::Discover, t.page + 1, ""});
                        ++pending;
                    }
                    cv.notify_all();
                }
                {
                    std::lock_guard<std::mutex> lk(wm);
                    for (const auto& u : fresh) urlsf << u << "\n";
                    urlsf.flush();
                    if (last_page) { std::ofstream(urls_done) << discovered.load() << "\n"; }
                }
                progress(completed.load(), discovered.load(),
                         "Discovering page " + std::to_string(t.page) +
                         (N > 0 ? "/" + std::to_string(N) : "") +
                         " (+" + std::to_string(fresh.size()) + " doctors queued)");
            } else {  // Scrape
                std::string err;
                std::string html = fetch_retry(c, fs, t.url, opts, err);
                DoctorRecord rec;
                if (html.empty()) {
                    rec.profile_url = t.url;
                    rec.error = err.empty() ? "fetch failed" : err;
                    failed.fetch_add(1);
                } else {
                    rec = parse_profile(html, t.url);
                    if (!rec.error.empty()) failed.fetch_add(1);
                }
                {
                    std::lock_guard<std::mutex> lk(wm);
                    writer.write_row(rec.to_row());
                    donef << t.url << "\n"; donef.flush();
                    log_record(rec);
                }
                int c2 = completed.fetch_add(1) + 1;
                if (on_record) on_record(rec);
                progress(c2, discovered.load(), "Scraping profiles");
            }

            { std::lock_guard<std::mutex> lk(m); --pending; if (pending == 0) cv.notify_all(); }
            sleep_ms(opts.delay_ms);
        }
        curl_easy_cleanup(c);
    };

    std::vector<std::thread> workers;
    int nn = std::max(1, opts.concurrency);
    for (int k = 0; k < nn; ++k) workers.emplace_back(worker);
    for (auto& t : workers) t.join();

    res.discovered = discovered.load();
    res.written    = completed.load();
    res.failed     = failed.load();
    if (res.written == 0 && res.discovered == 0)
        res.error = disc_error.empty() ? "no profiles discovered"
                                       : ("page 1 fetch failed: " + disc_error);

    logf << "\n==== FINAL discovered=" << res.discovered << " received=" << recv
         << " ok=" << ok << " failed=" << bad << (stopped() ? " (stopped)" : "") << " ====\n";
    logf.flush();
    return res;
}

// ── All-sites orchestration ──────────────────────────────────────────────────
// One site after another into the same CSV. Site N+1 must append (never
// truncate) whatever site N wrote, so resume is forced on from the second
// site onward; per-site checkpoint_tags keep each site's discovery separate
// while the shared <csv>.done skips already-scraped profiles on re-runs.
CrawlResult run_crawl_all_sites(const CrawlOptions& opts, ProgressFn on_progress,
                                RecordFn on_record, StopFn should_stop) {
    CrawlResult total;
    bool first = true;
    for (const auto& s : known_sites()) {
        if (should_stop && should_stop()) break;

        CrawlOptions o = opts;
        o.host           = s.host;
        o.checkpoint_tag = s.code;
        o.resume         = opts.resume || !first;
        first = false;

        std::string prefix = std::string("[") + s.country + "] ";
        ProgressFn pf = on_progress
            ? ProgressFn([&, prefix](int c, int t, const std::string& ph) {
                  on_progress(c, t, prefix + ph);
              })
            : ProgressFn();

        CrawlResult r = run_crawl(o, pf, on_record, should_stop);
        total.discovered += r.discovered;
        total.written    += r.written;
        total.failed     += r.failed;
        if (!r.error.empty()) {
            if (!total.error.empty()) total.error += " | ";
            total.error += std::string(s.code) + ": " + r.error;
            // FlareSolverr itself unreachable -> every remaining site would
            // fail the same slow way; stop the whole run.
            if (r.error.find("FlareSolverr connection") != std::string::npos) break;
        }
    }
    return total;
}

}  // namespace topdoctors
