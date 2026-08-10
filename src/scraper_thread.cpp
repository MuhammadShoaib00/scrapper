#include "scraper_thread.h"
#include "xlsx_reader.h"
#include "output_writer.h"
#include "topdoctors_scraper.h"
#include <QMetaObject>
#include <atomic>
#include <stdexcept>
#include <string>

ScraperThread::ScraperThread(ScraperConfig config, QObject* parent)
    : QThread(parent), config_(std::move(config))
{}

void ScraperThread::requestStop() {
    stop_requested_ = true;
}

void ScraperThread::run() {
    try {
        if (config_.mode == ScraperMode::Clutch)
            run_clutch();
        else if (config_.mode == ScraperMode::General)
            run_general();
        else if (config_.mode == ScraperMode::TopDoctors)
            run_topdoctors();
        else
            run_email();
    } catch (const std::exception& e) {
        QString msg = QString("Fatal error: %1").arg(e.what());
        QMetaObject::invokeMethod(this, [this, msg]() {
            emit errorOccurred(msg);
        }, Qt::QueuedConnection);
    } catch (...) {
        QMetaObject::invokeMethod(this, [this]() {
            emit errorOccurred("Fatal error: unknown exception in scraper thread");
        }, Qt::QueuedConnection);
    }
}

static std::string trim_slash(std::string s) {
    while (!s.empty() && s.back() == '/') s.pop_back();
    return s;
}

// ── Clutch mode ────────────────────────────────────────────────────────────
void ScraperThread::run_clutch() {
    QMetaObject::invokeMethod(this, [this]() {
        emit statusMessage("Opening files...");
    }, Qt::QueuedConnection);

    ClutchScraper::Options opts;
    opts.concurrency         = config_.concurrency;
    opts.delay_ms            = config_.delay_ms;
    opts.connect_timeout_ms  = config_.connect_timeout_ms;
    opts.transfer_timeout_ms = config_.transfer_timeout_ms;
    opts.max_retries         = config_.max_retries;
    opts.retry_backoff_ms    = config_.retry_backoff_ms;
    opts.proxy               = config_.proxy.toStdString();
    opts.flaresolverr_url    = trim_slash(config_.flaresolverr_url.toStdString());
    opts.scraperapi_key      = config_.scraperapi_key.toStdString();

    OutputWriter writer(config_.output_csv.toStdString());

    std::atomic<int> submitted{0};
    std::atomic<int> completed{0};

    ClutchScraper scraper(
        [&](ScrapeResult r) {
            try {
                writer.write(r.name, r.clutch_url, r.website_url,
                             r.website_emails, r.error);
            } catch (...) {}
            ++completed;

            ScraperResultRow row;
            row.row_index = (int)r.row_index;
            row.col0      = QString::fromStdString(r.name);
            row.col1      = QString::fromStdString(r.clutch_url);
            row.col2      = QString::fromStdString(r.website_url);
            row.col3      = QString::fromStdString(r.website_emails);
            row.col4      = QString::fromStdString(r.error);
            row.has_error = !r.error.empty();

            int c = completed.load();
            int s = submitted.load();

            QMetaObject::invokeMethod(this, [this, row, c, s]() {
                emit resultReady(row);
                emit progressUpdate(c, s);
                emit statusMessage(QString("Processing %1 / %2…").arg(c).arg(s));
            }, Qt::QueuedConnection);
        },
        opts
    );

    FileReader reader(config_.input_csv.toStdString());

    int name_col = reader.column_index(config_.name_column.toStdString());
    int url_col  = reader.column_index(config_.url_column.toStdString());
    if (name_col < 0) name_col = 0;
    if (url_col  < 0) url_col  = 1;

    reader.stream_rows([&](const std::vector<std::string>& row, uint64_t idx) -> bool {
        if (stop_requested_.load()) return false;
        if ((int)row.size() <= url_col) return true;

        std::string name = (name_col < (int)row.size()) ? row[name_col] : "";
        std::string url  = row[url_col];
        if (url.empty() || url.find("http") == std::string::npos) return true;

        scraper.submit({name, url, (size_t)idx});
        ++submitted;

        int s = submitted.load();
        int c = completed.load();
        QMetaObject::invokeMethod(this, [this, c, s]() {
            emit progressUpdate(c, s);
        }, Qt::QueuedConnection);
        return true;
    });

    if (submitted.load() == 0) {
        QMetaObject::invokeMethod(this, [this]() {
            emit errorOccurred("No valid URLs found in the input CSV.\n\n"
                               "Make sure the file has a 'Clutch Link' column "
                               "with https:// URLs.");
        }, Qt::QueuedConnection);
        return;
    }

    int s = submitted.load();
    QMetaObject::invokeMethod(this, [this, s]() {
        emit statusMessage(QString("Submitted %1 URLs — waiting for workers...").arg(s));
    }, Qt::QueuedConnection);

    scraper.drain_and_shutdown();

    int c = completed.load();
    QString outPath = config_.output_csv;
    QMetaObject::invokeMethod(this, [this, c, s, outPath]() {
        emit scraperFinished(c, s, outPath);
    }, Qt::QueuedConnection);
}

// ── General mode ───────────────────────────────────────────────────────────
void ScraperThread::run_general() {
    QMetaObject::invokeMethod(this, [this]() {
        emit statusMessage("Opening files...");
    }, Qt::QueuedConnection);

    GeneralScraper::Options opts;
    opts.concurrency         = config_.concurrency;
    opts.delay_ms            = config_.delay_ms;
    opts.connect_timeout_ms  = config_.connect_timeout_ms;
    opts.transfer_timeout_ms = config_.transfer_timeout_ms;
    opts.max_retries         = config_.max_retries;
    opts.retry_backoff_ms    = config_.retry_backoff_ms;
    opts.proxy               = config_.proxy.toStdString();

    OutputWriter writer(config_.output_csv.toStdString(),
        {"Input URL", "Final URL", "Page Title", "Emails", "HTTP Status", "Error"});

    std::atomic<int> submitted{0};
    std::atomic<int> completed{0};

    GeneralScraper scraper(
        [&](GeneralResult r) {
            try {
                writer.write_row({
                    r.input_url, r.final_url, r.page_title,
                    r.emails, std::to_string(r.http_status), r.error
                });
            } catch (...) {}
            ++completed;

            ScraperResultRow row;
            row.row_index = (int)r.row_index;
            row.col0      = QString::fromStdString(r.input_url);
            row.col1      = QString::fromStdString(r.final_url);
            row.col2      = QString::fromStdString(r.page_title);
            row.col3      = QString::fromStdString(r.emails);
            row.col4      = r.error.empty()
                                ? QString::number(r.http_status)
                                : QString::fromStdString(r.error);
            row.has_error = !r.error.empty();

            int c = completed.load();
            int s = submitted.load();

            QMetaObject::invokeMethod(this, [this, row, c, s]() {
                emit resultReady(row);
                emit progressUpdate(c, s);
                emit statusMessage(QString("Processing %1 / %2…").arg(c).arg(s));
            }, Qt::QueuedConnection);
        },
        opts
    );

    FileReader reader(config_.input_csv.toStdString());

    int url_col = reader.column_index(config_.url_column.toStdString());
    if (url_col < 0) url_col = 0;

    reader.stream_rows([&](const std::vector<std::string>& row, uint64_t idx) -> bool {
        if (stop_requested_.load()) return false;
        if ((int)row.size() <= url_col) return true;

        std::string url = row[url_col];
        if (url.empty() || url.find("http") == std::string::npos) return true;

        scraper.submit({url, (size_t)idx});
        ++submitted;

        int s = submitted.load();
        int c = completed.load();
        QMetaObject::invokeMethod(this, [this, c, s]() {
            emit progressUpdate(c, s);
        }, Qt::QueuedConnection);
        return true;
    });

    if (submitted.load() == 0) {
        QMetaObject::invokeMethod(this, [this]() {
            emit errorOccurred("No valid URLs found in the selected column.\n\n"
                               "Check the URL Column name matches your file header.");
        }, Qt::QueuedConnection);
        return;
    }

    int s = submitted.load();
    QMetaObject::invokeMethod(this, [this, s]() {
        emit statusMessage(QString("Submitted %1 URLs — waiting for workers...").arg(s));
    }, Qt::QueuedConnection);

    scraper.drain_and_shutdown();

    int c = completed.load();
    QString outPath = config_.output_csv;
    QMetaObject::invokeMethod(this, [this, c, s, outPath]() {
        emit scraperFinished(c, s, outPath);
    }, Qt::QueuedConnection);
}

// ── TopDoctors mode ─────────────────────────────────────────────────────────
void ScraperThread::run_topdoctors() {
    QMetaObject::invokeMethod(this, [this]() {
        emit statusMessage("Starting TopDoctors crawl (via FlareSolverr)...");
    }, Qt::QueuedConnection);

    topdoctors::CrawlOptions opts;
    opts.flaresolverr_url = config_.flaresolverr_url.toStdString();
    opts.output_csv       = config_.output_csv.toStdString();
    opts.concurrency      = config_.concurrency;
    opts.delay_ms         = config_.delay_ms;
    opts.max_retries      = config_.max_retries;
    opts.retry_backoff_ms = config_.retry_backoff_ms;
    opts.resume           = true;   // full crawl is resumable via checkpoints

    if (opts.flaresolverr_url.empty()) {
        QMetaObject::invokeMethod(this, [this]() {
            emit errorOccurred("TopDoctors mode needs a FlareSolverr URL "
                               "(e.g. http://localhost:8191) to get past Cloudflare.");
        }, Qt::QueuedConnection);
        return;
    }

    // If an input file is provided, scrape EXACTLY the doctor profile URLs it
    // contains (skip full-site discovery). We scan every cell for TopDoctors
    // doctor links, so it works whatever column they're in, header or not.
    if (!config_.input_csv.isEmpty()) {
        QMetaObject::invokeMethod(this, [this]() {
            emit statusMessage("Reading doctor URLs from input file...");
        }, Qt::QueuedConnection);
        try {
            FileReader reader(config_.input_csv.toStdString());
            std::vector<std::string> seeds;
            reader.stream_rows([&](const std::vector<std::string>& row, uint64_t) -> bool {
                if (stop_requested_.load()) return false;
                for (const auto& cell : row)
                    if (cell.find("topdoctors.") != std::string::npos &&
                        (cell.find("/doctor/") != std::string::npos ||
                         cell.find("/dottor/") != std::string::npos))
                        seeds.push_back(cell);
                return true;
            });
            if (seeds.empty()) {
                QMetaObject::invokeMethod(this, [this]() {
                    emit errorOccurred(
                        "No TopDoctors profile URLs found in the input file.\n\n"
                        "Expected links like https://www.topdoctors.co.uk/doctor/<name>/ "
                        "(any TopDoctors country site: .co.uk, .es, .it, .mx, .com.co, "
                        ".cl, .com.ar, .ie) in one of the columns.");
                }, Qt::QueuedConnection);
                return;
            }
            opts.seed_urls = seeds;
        } catch (const std::exception& e) {
            QString msg = QString::fromStdString(e.what());
            QMetaObject::invokeMethod(this, [this, msg]() {
                emit errorOccurred("Could not read input file: " + msg);
            }, Qt::QueuedConnection);
            return;
        }
    }

    auto on_progress = [this](int c, int t, const std::string& phase) {
        QString ph = QString::fromStdString(phase);
        QMetaObject::invokeMethod(this, [this, c, t, ph]() {
            emit progressUpdate(c, t);
            emit statusMessage(ph);
        }, Qt::QueuedConnection);
    };

    auto on_record = [this](const topdoctors::DoctorRecord& r) {
        ScraperResultRow row;
        row.col0      = QString::fromStdString(r.name_full);
        row.col1      = QString::fromStdString(r.specialty);
        row.col2      = QString::fromStdString(r.clinic_1_name);
        row.col3      = QString::fromStdString(r.country);
        row.col4      = r.error.empty() ? QString::fromStdString(r.linkedin_url)
                                        : QString::fromStdString(r.error);
        row.has_error = !r.error.empty();
        QMetaObject::invokeMethod(this, [this, row]() {
            emit resultReady(row);
        }, Qt::QueuedConnection);
    };

    auto should_stop = [this]() { return stop_requested_.load(); };

    // Input file given -> scrape exactly those URLs (site auto-detected per
    // link). No input file -> full crawl of ALL country sites into one CSV.
    topdoctors::CrawlResult res = opts.seed_urls.empty()
        ? topdoctors::run_crawl_all_sites(opts, on_progress, on_record, should_stop)
        : topdoctors::run_crawl(opts, on_progress, on_record, should_stop);

    if (!res.error.empty() && res.written == 0) {
        QString e = QString::fromStdString(res.error);
        QMetaObject::invokeMethod(this, [this, e]() {
            emit errorOccurred("TopDoctors: " + e);
        }, Qt::QueuedConnection);
        return;
    }

    int written = res.written;
    int total   = res.discovered > 0 ? res.discovered : res.written;
    QString outPath = config_.output_csv;
    QMetaObject::invokeMethod(this, [this, written, total, outPath]() {
        emit scraperFinished(written, total, outPath);
    }, Qt::QueuedConnection);
}

// ── Email-only mode ────────────────────────────────────────────────────────
void ScraperThread::run_email() {
    QMetaObject::invokeMethod(this, [this]() {
        emit statusMessage("Opening files...");
    }, Qt::QueuedConnection);

    GeneralScraper::Options opts;
    opts.concurrency         = config_.concurrency;
    opts.delay_ms            = config_.delay_ms;
    opts.connect_timeout_ms  = config_.connect_timeout_ms;
    opts.transfer_timeout_ms = config_.transfer_timeout_ms;
    opts.max_retries         = config_.max_retries;
    opts.retry_backoff_ms    = config_.retry_backoff_ms;
    opts.proxy               = config_.proxy.toStdString();
    opts.try_contact_page    = true;  // check /contact when homepage has no emails

    OutputWriter writer(config_.output_csv.toStdString(),
        {"Website URL", "Emails", "Error"});

    std::atomic<int> submitted{0};
    std::atomic<int> completed{0};

    GeneralScraper scraper(
        [&](GeneralResult r) {
            try {
                writer.write_row({r.input_url, r.emails, r.error});
            } catch (...) {}
            ++completed;

            ScraperResultRow row;
            row.row_index = (int)r.row_index;
            row.col0      = QString::fromStdString(r.input_url);
            row.col1      = QString::fromStdString(r.emails);
            row.col2      = QString::fromStdString(r.error);
            row.has_error = !r.error.empty();

            int c = completed.load();
            int s = submitted.load();
            QMetaObject::invokeMethod(this, [this, row, c, s]() {
                emit resultReady(row);
                emit progressUpdate(c, s);
                emit statusMessage(QString("Processing %1 / %2…").arg(c).arg(s));
            }, Qt::QueuedConnection);
        },
        opts
    );

    FileReader reader(config_.input_csv.toStdString());

    int url_col = reader.column_index(config_.url_column.toStdString());
    if (url_col < 0) url_col = 0;

    reader.stream_rows([&](const std::vector<std::string>& row, uint64_t idx) -> bool {
        if (stop_requested_.load()) return false;
        if ((int)row.size() <= url_col) return true;

        std::string url = row[url_col];
        if (url.empty() || url.find("http") == std::string::npos) return true;

        scraper.submit({url, (size_t)idx});
        ++submitted;

        int s = submitted.load();
        int c = completed.load();
        QMetaObject::invokeMethod(this, [this, c, s]() {
            emit progressUpdate(c, s);
        }, Qt::QueuedConnection);
        return true;
    });

    if (submitted.load() == 0) {
        QMetaObject::invokeMethod(this, [this]() {
            emit errorOccurred("No valid URLs found in the selected column.\n\n"
                               "Check the URL Column name matches your file header.");
        }, Qt::QueuedConnection);
        return;
    }

    int s = submitted.load();
    QMetaObject::invokeMethod(this, [this, s]() {
        emit statusMessage(
            QString("Submitted %1 URLs — waiting for workers...").arg(s));
    }, Qt::QueuedConnection);

    scraper.drain_and_shutdown();

    int c = completed.load();
    QString outPath = config_.output_csv;
    QMetaObject::invokeMethod(this, [this, c, s, outPath]() {
        emit scraperFinished(c, s, outPath);
    }, Qt::QueuedConnection);
}
