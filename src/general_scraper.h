#pragma once
#include <atomic>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <vector>

struct GeneralWork {
    std::string url;
    size_t      row_index = 0;
};

struct GeneralResult {
    std::string input_url;
    std::string final_url;
    std::string page_title;
    std::string emails;           // semicolon-separated
    std::string meta_description;
    long        http_status = 0;
    std::string error;
    size_t      row_index = 0;
};

using GeneralResultCallback = std::function<void(GeneralResult)>;

class GeneralScraper {
public:
    struct Options {
        int  concurrency         = 3;
        long delay_ms            = 1000;
        long connect_timeout_ms  = 15000;
        long transfer_timeout_ms = 30000;
        int  max_retries         = 1;
        long retry_backoff_ms    = 2000;
        std::string proxy;
        bool try_contact_page    = false; // also fetch /contact if homepage has no emails
    };

    GeneralScraper(GeneralResultCallback on_result, Options opts = {});
    ~GeneralScraper();

    void submit(GeneralWork work);
    void drain_and_shutdown();

    int64_t submitted_count() const { return submitted_.load(); }
    int64_t completed_count() const { return completed_.load(); }

private:
    Options                  opts_;
    GeneralResultCallback    on_result_;
    std::mutex               mutex_;
    std::condition_variable  cv_;
    std::queue<GeneralWork>  queue_;
    std::atomic<bool>        shutdown_{false};
    std::atomic<int64_t>     submitted_{0};
    std::atomic<int64_t>     completed_{0};
    std::vector<std::thread> workers_;

    void          worker_loop();
    GeneralResult do_scrape(const GeneralWork& work, void* curl_handle);

    std::string   fetch_html(const std::string& url, void* curl_handle,
                             std::string& error, long& http_status_out,
                             std::string& final_url_out);

    static std::string extract_title(const std::string& html);
    static std::string extract_meta_description(const std::string& html);
};
