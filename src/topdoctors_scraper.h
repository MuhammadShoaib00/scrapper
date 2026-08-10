#pragma once
//
// TopDoctors scraper — all country sites share one platform (a Cloudflare-
// protected Nuxt SSR directory): /<segment>/ listing paginated with ?page=N,
// /<segment>/<slug>/ profiles, one JSON-LD @graph per profile. The path
// segment is "doctor" everywhere except Italy ("dottor"). Per country only
// the registration identifier propertyID and the CV section headings differ.
// Supported sites are listed in known_sites().
//
// The site is a Cloudflare-protected Nuxt SSR directory. All HTML is fetched
// through FlareSolverr (the same bypass Clutch mode uses). Extraction is done
// primarily from the single <script type="application/ld+json"> @graph block
// present on every profile page; a few fields (biography, CV, LinkedIn) are
// only in the rendered HTML and are parsed with targeted string scanning.
//
// The crawl is two-phase and resumable:
//   Phase 1  discover profile URLs from listing pages  /doctor/?page=1..N
//   Phase 2  fetch + parse each /doctor/<slug>/ profile
//
// Everything here is Qt-free so it can run under the GUI thread OR headless
// (see the --td-* CLI branches in main.cpp).
//
#include <functional>
#include <string>
#include <vector>

namespace topdoctors {

// One supported TopDoctors country site.
struct Site {
    const char* host;     // e.g. "https://www.topdoctors.com.co" (no trailing /)
    const char* segment;  // listing/profile path segment: "doctor" or "dottor"
    const char* country;  // human-readable, written to the CSV `country` column
    const char* code;     // short CLI/site code: uk, es, it, mx, co, cl, ar, ie
};
// All supported sites (stable order: uk, es, it, mx, co, cl, ar, ie).
const std::vector<Site>& known_sites();
// Look up a site by short code ("es"), host URL, or any URL on that host.
// Returns nullptr if no known site matches.
const Site* find_site(const std::string& code_host_or_url);

// One doctor -> one CSV row. Field order matches headers().
struct DoctorRecord {
    std::string provider_id;
    std::string profile_url;
    std::string country;            // from the profile URL's site (e.g. "Mexico")
    std::string source_site;        // e.g. "topdoctors.mx"
    std::string name_full;
    std::string honorific_prefix;
    std::string given_name;
    std::string family_name;
    std::string gender;
    std::string specialty;
    std::string gmc_registration;   // national registration no. (GMC / colegiado / albo / cédula ...)
    std::string rating;
    std::string review_count;
    std::string description_seo;
    std::string biography;
    std::string telephone;
    std::string clinic_1_name;
    std::string clinic_1_address;
    std::string clinic_1_postcode;
    std::string clinic_1_lat;
    std::string clinic_1_lng;
    std::string clinic_2_name;
    std::string clinic_2_address;
    std::string image_url;
    std::string professional_memberships;
    std::string conditions_treated;
    // CV / credentials — one column per section of the profile's CV tab
    std::string cv_experience;
    std::string cv_subspecialties;
    std::string cv_memberships;
    std::string cv_education;
    std::string cv_teaching;
    std::string cv_positions;
    std::string cv_publications;
    std::string cv_awards;
    std::string cv_languages;
    std::string linkedin_url;
    std::string personal_website;
    std::string pubmed_url;
    std::string reviews;            // patient reviews: "rating by author (date): body || ..."
    std::string error;

    std::vector<std::string>        to_row() const;
    static std::vector<std::string> headers();
};

struct CrawlOptions {
    std::string flaresolverr_url;         // required, e.g. http://localhost:8191
    std::string output_csv;               // required
    std::string host = "https://www.topdoctors.co.uk";  // site to crawl — any
                                          // known_sites() host (uk/es/it/mx/co/cl/ar/ie)
    std::string checkpoint_tag;           // set by run_crawl_all_sites: discovery
                                          // checkpoints become <csv>.<tag>.urls.*
                                          // so each site tracks its own discovery
    int         concurrency      = 1;     // FlareSolverr solves ONE Cloudflare challenge at a
                                          // time on a single browser — concurrent solves time
                                          // out, so 1 is the reliable default.
    long        delay_ms         = 1500;  // polite pause between requests per worker
    long        fs_max_timeout_ms = 120000;// FlareSolverr maxTimeout (cold challenge solve is slow)
    int         max_retries      = 2;
    long        retry_backoff_ms = 4000;
    int         max_pages        = 0;     // 0 = all (auto-detect from page 1). >0 caps for testing
    int         max_profiles     = 0;     // 0 = all. >0 caps for testing
    bool        resume           = true;  // skip profiles already in the .done checkpoint
    int         log_chunk        = 25;    // write a chunk summary to <csv>.log every N records

    // If non-empty, scrape EXACTLY these profile URLs (from an input file) and
    // skip site-wide discovery entirely. Values are normalized/validated.
    std::vector<std::string> seed_urls;
};

// completed/total may be approximate during discovery; phase is a human string.
using ProgressFn = std::function<void(int completed, int total, const std::string& phase)>;
using RecordFn   = std::function<void(const DoctorRecord&)>;
using StopFn     = std::function<bool()>;               // return true to stop

struct CrawlResult {
    int discovered = 0;
    int written    = 0;
    int failed     = 0;
    std::string error;                                  // fatal error, if any
};

// ── Pure parsers (no network) — exposed for unit/self-test ──────────────────
// Highest ?page=N found on a listing page (the last page). 0 if none.
int                       parse_max_page(const std::string& listing_html);
// Absolute /doctor/<slug>/ profile URLs from a listing page's JSON-LD ItemList
// (with an HTML regex fallback). Deduplicated, order-preserving. `host` is the
// site the listing came from (relative hrefs resolve against it).
std::vector<std::string>  parse_listing_profile_urls(const std::string& listing_html,
                                                     const std::string& host =
                                                         "https://www.topdoctors.co.uk");
// Parse one profile page's HTML into a record. Never throws.
DoctorRecord              parse_profile(const std::string& profile_html,
                                        const std::string& profile_url);

// ── Low-level fetch (exposed for self-test) ─────────────────────────────────
// Fetch `url` through FlareSolverr using the supplied curl handle. Returns the
// solved HTML, or "" with `error` set. `curl_handle` is a CURL* (void* to keep
// curl out of this header).
std::string fetch_via_flaresolverr(void* curl_handle, const std::string& fs_url,
                                    const std::string& url, long max_timeout_ms,
                                    std::string& error);

// ── Full orchestration (Qt-free, resumable) ─────────────────────────────────
// Runs discovery + extraction against opts.host, writing rows to
// opts.output_csv as it goes and invoking the callbacks (any may be null).
// Honors should_stop() cooperatively.
CrawlResult run_crawl(const CrawlOptions& opts,
                      ProgressFn on_progress,
                      RecordFn   on_record,
                      StopFn     should_stop);

// Crawl EVERY known_sites() country site sequentially into ONE CSV (the
// `country`/`source_site` columns say where each row came from). Ignores
// opts.host; per-site discovery checkpoints + the shared <csv>.done make the
// whole multi-site run resumable. Progress phases are prefixed "[Country] ".
// Aborts early if FlareSolverr itself is unreachable.
CrawlResult run_crawl_all_sites(const CrawlOptions& opts,
                                ProgressFn on_progress,
                                RecordFn   on_record,
                                StopFn     should_stop);

}  // namespace topdoctors
