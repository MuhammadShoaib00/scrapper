#pragma once
#include <QThread>
#include <QString>
#include <atomic>
#include "clutch_scraper.h"
#include "general_scraper.h"
#include "xlsx_reader.h"

// One completed result row sent to the GUI.
struct ScraperResultRow {
    int     row_index  = 0;
    QString col0;        // Name (Clutch) | Input URL (General)
    QString col1;        // Clutch URL    | Final URL
    QString col2;        // Website URL   | Page Title
    QString col3;        // Emails        | Emails
    QString col4;        // Error         | HTTP Status
    bool    has_error  = false;
};
Q_DECLARE_METATYPE(ScraperResultRow)

enum class ScraperMode { Clutch, General, Email, TopDoctors };

struct ScraperConfig {
    ScraperMode mode                = ScraperMode::Clutch;
    QString     input_csv;
    QString     output_csv;
    int         concurrency         = 3;
    long        delay_ms            = 2000;
    long        connect_timeout_ms  = 15000;
    long        transfer_timeout_ms = 60000;
    int         max_retries         = 2;
    long        retry_backoff_ms    = 3000;
    QString     proxy;
    QString     flaresolverr_url;         // Clutch mode only
    QString     scraperapi_key;           // Clutch mode only
    QString     name_column = "Name";     // Clutch mode: which col is the company name
    QString     url_column  = "URL";      // General/Email/Clutch: which col has the URL
};

class ScraperThread : public QThread {
    Q_OBJECT
public:
    explicit ScraperThread(ScraperConfig config, QObject* parent = nullptr);

    // Sets stop flag; no new URLs are submitted, in-flight items finish normally.
    void requestStop();

signals:
    void resultReady(ScraperResultRow row);
    void progressUpdate(int completed, int total);
    void statusMessage(QString msg);
    void scraperFinished(int completed, int total, QString output_path);
    void errorOccurred(QString message);

protected:
    void run() override;

private:
    ScraperConfig     config_;
    std::atomic<bool> stop_requested_{false};

    void run_clutch();
    void run_general();
    void run_email();
    void run_topdoctors();
};
