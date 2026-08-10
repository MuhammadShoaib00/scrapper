#include <QApplication>
#include <curl/curl.h>
#include "main_window.h"
#include "scraper_thread.h"
#include "topdoctors_scraper.h"
#include "xlsx_reader.h"

#include <cstdlib>
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>

// ── Headless helpers (this is a WIN32 GUI app, so results go to files) ───────
static std::string read_file(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

// --td-selftest <profile.html> <listing.html> <out.txt> [host]
// Pure-parse verification against saved HTML — no network. Optional host
// (e.g. https://www.topdoctors.es) for listing-URL resolution; default UK.
static int run_td_selftest(int argc, char* argv[]) {
    if (argc < 5) return 2;
    std::string profileHtml = read_file(argv[2]);
    std::string listingHtml = read_file(argv[3]);
    std::string host = (argc >= 6) ? argv[5] : "https://www.topdoctors.co.uk";
    std::ofstream out(argv[4], std::ios::trunc);

    out << "=== LISTING ===\n";
    out << "max_page: " << topdoctors::parse_max_page(listingHtml) << "\n";
    auto urls = topdoctors::parse_listing_profile_urls(listingHtml, host);
    out << "profile_urls: " << urls.size() << "\n";
    for (size_t i = 0; i < urls.size() && i < 12; ++i) out << "  " << urls[i] << "\n";

    out << "\n=== PROFILE ===\n";
    const topdoctors::Site* site = topdoctors::find_site(host);
    auto rec = topdoctors::parse_profile(
        profileHtml,
        host + "/" + (site ? site->segment : "doctor") + "/self-test-profile/");
    auto headers = topdoctors::DoctorRecord::headers();
    auto row = rec.to_row();
    for (size_t i = 0; i < headers.size() && i < row.size(); ++i) {
        std::string v = row[i];
        if (v.size() > 200) v = v.substr(0, 200) + "...(" + std::to_string(row[i].size()) + " chars)";
        out << headers[i] << ": " << v << "\n";
    }
    out.flush();
    return 0;
}

// --td-crawl [site] <flaresolverr_url> <output.csv> [max_pages] [max_profiles] [chunk_size]
// `site` is optional: a short code (uk|es|it|mx|co|cl|ar|ie) or a full site
// host URL restricts the crawl to that one site; omitted (or "all") crawls
// EVERY country site sequentially into the one CSV. `--td-crawl-es` is kept
// as an alias of `--td-crawl es`. The core crawl writes the CSV, the
// chunk-wise <output.csv>.log, and the resumable checkpoints itself — this
// wrapper just parses args and invokes it.
static int run_td_crawl(int argc, char* argv[], const char* forced_host) {
    int i = 2;
    const topdoctors::Site* site = nullptr;
    if (forced_host) {
        site = topdoctors::find_site(forced_host);
    } else if (i < argc) {
        if (std::string(argv[i]) == "all") ++i;
        else if ((site = topdoctors::find_site(argv[i])) != nullptr) ++i;
    }
    if (argc < i + 2) return 2;
    topdoctors::CrawlOptions opts;
    opts.flaresolverr_url = argv[i];
    opts.output_csv       = argv[i + 1];
    opts.max_pages    = (argc >= i + 3) ? std::atoi(argv[i + 2]) : 0;
    opts.max_profiles = (argc >= i + 4) ? std::atoi(argv[i + 3]) : 0;
    if (argc >= i + 5) { int cs = std::atoi(argv[i + 4]); if (cs > 0) opts.log_chunk = cs; }

    auto never = []() { return false; };
    if (site) {
        opts.host = site->host;
        topdoctors::run_crawl(opts, nullptr, nullptr, never);
    } else {
        topdoctors::run_crawl_all_sites(opts, nullptr, nullptr, never);
    }
    return 0;
}

// --td-list <flaresolverr_url> <input_file> <output.csv> [chunk_size]
// Scrape EXACTLY the TopDoctors profile URLs found in <input_file> (CSV or XLSX,
// any column). Mirrors the GUI's input-file mode.
static int run_td_list(int argc, char* argv[]) {
    if (argc < 5) return 2;
    topdoctors::CrawlOptions opts;
    opts.flaresolverr_url = argv[2];
    opts.output_csv       = argv[4];
    if (argc >= 6) { int cs = std::atoi(argv[5]); if (cs > 0) opts.log_chunk = cs; }

    try {
        FileReader reader(argv[3]);
        std::vector<std::string> seeds;
        reader.stream_rows([&](const std::vector<std::string>& row, uint64_t) -> bool {
            for (const auto& cell : row)
                if (cell.find("topdoctors.") != std::string::npos &&
                    (cell.find("/doctor/") != std::string::npos ||
                     cell.find("/dottor/") != std::string::npos))
                    seeds.push_back(cell);
            return true;
        });
        opts.seed_urls = seeds;
    } catch (...) { return 3; }

    topdoctors::run_crawl(opts, nullptr, nullptr, []() { return false; });
    return 0;
}

int main(int argc, char* argv[]) {
    // curl global init must happen before any threads are created
    curl_global_init(CURL_GLOBAL_ALL);

    // Headless CLI paths (verification / batch use) — handled before the GUI.
    if (argc >= 2) {
        std::string arg1 = argv[1];
        if (arg1 == "--td-selftest") { int rc = run_td_selftest(argc, argv); curl_global_cleanup(); return rc; }
        if (arg1 == "--td-crawl")    { int rc = run_td_crawl(argc, argv, nullptr); curl_global_cleanup(); return rc; }
        if (arg1 == "--td-crawl-es") { int rc = run_td_crawl(argc, argv, "https://www.topdoctors.es"); curl_global_cleanup(); return rc; }  // alias of --td-crawl es
        if (arg1 == "--td-list")     { int rc = run_td_list(argc, argv);     curl_global_cleanup(); return rc; }
    }

    QApplication app(argc, argv);
    app.setApplicationName("Scrapper");
    app.setApplicationVersion("2.0");
    app.setOrganizationName("ConsultancyOutfit");

    // Register custom type for cross-thread signal/slot delivery
    qRegisterMetaType<ScraperResultRow>("ScraperResultRow");

    // Use native Windows Vista/11 style
    app.setStyle("windowsvista");

    MainWindow window;
    window.show();

    int result = app.exec();

    curl_global_cleanup();
    return result;
}
