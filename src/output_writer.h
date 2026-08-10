#pragma once
#include <atomic>
#include <fstream>
#include <mutex>
#include <string>
#include <vector>

class OutputWriter {
public:
    // Clutch mode: fixed 5-column header
    explicit OutputWriter(const std::string& path);
    // Universal mode: custom headers
    OutputWriter(const std::string& path, const std::vector<std::string>& headers);
    // Resumable mode: when append==true and the file already exists with content,
    // opens in append mode and does NOT re-write the header (for checkpoint/resume).
    OutputWriter(const std::string& path, const std::vector<std::string>& headers,
                 bool append);
    ~OutputWriter();

    // Thread-safe. Clutch-mode: fixed 5-column write.
    void write(const std::string& name,
               const std::string& clutch_url,
               const std::string& website_url,
               const std::string& website_emails,
               const std::string& error);

    // Thread-safe. Generic row write (any number of columns).
    void write_row(const std::vector<std::string>& fields);

    uint64_t rows_written() const { return rows_written_.load(); }

private:
    std::ofstream         file_;
    std::mutex            mutex_;
    std::atomic<uint64_t> rows_written_{0};

    static std::string escape(const std::string& field);
};
