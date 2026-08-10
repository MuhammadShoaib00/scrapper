#pragma once
#include <atomic>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <vector>

struct ScrapeWork {
    std::string name;
    std::string clutch_url;
    size_t      row_index = 0;
};

struct ScrapeResult {
    std::string name;
    std::string clutch_url;
    std::string website_url;
    std::string website_emails;
    std::string error;
    size_t      row_index = 0;
};

using ResultCallback = std::function<void(ScrapeResult)>;

class ClutchScraper {
public:
    struct Options {
        int  concurrency              = 3;
        long delay_ms                 = 2000;
        long connect_timeout_ms       = 15000;
        long transfer_timeout_ms      = 60000;
        int  max_retries              = 2;
        long retry_backoff_ms         = 3000;
        std::string proxy;
        std::string flaresolverr_url;
        std::string scraperapi_key;
    };

    ClutchScraper(ResultCallback on_result, Options opts = {});
    ~ClutchScraper();

    void submit(ScrapeWork work);
    void drain_and_shutdown();

    int64_t submitted_count() const { return submitted_.load(); }
    int64_t completed_count() const { return completed_.load(); }

private:
    Options        opts_;
    ResultCallback on_result_;

    std::mutex               mutex_;
    std::condition_variable  cv_;
    std::queue<ScrapeWork>   queue_;
    std::atomic<bool>        shutdown_{false};
    std::atomic<int64_t>     submitted_{0};
    std::atomic<int64_t>     completed_{0};
    std::vector<std::thread> workers_;

    void         worker_loop();
    ScrapeResult do_scrape(const ScrapeWork& work, void* curl_handle);

    std::string fetch_html(const std::string& url, void* curl_handle,
                           std::string& error);
    std::string fetch_website_emails(const std::string& website_url,
                                     void* curl_handle);
    std::string fetch_via_flaresolverr(const std::string& url, void* curl_handle,
                                        std::string& error);
    std::string fetch_via_scraperapi(const std::string& url, void* curl_handle,
                                      std::string& error);
    static std::string url_encode(const std::string& s);
    std::string extract_website(const std::string& html, void* curl_handle);
};
