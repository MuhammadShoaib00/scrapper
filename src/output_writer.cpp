#include "output_writer.h"
#include <stdexcept>
#include <sys/stat.h>

// Returns true if the file exists and has non-zero size.
static bool file_has_content(const std::string& path) {
    struct stat st;
    return ::stat(path.c_str(), &st) == 0 && st.st_size > 0;
}

OutputWriter::OutputWriter(const std::string& path)
    : file_(path, std::ios::out | std::ios::trunc | std::ios::binary)
{
    if (!file_.is_open())
        throw std::runtime_error("Cannot open output file: " + path);
    file_ << "Name,Clutch Link,Website URL,Website Emails,Error\r\n";
}

OutputWriter::OutputWriter(const std::string& path,
                            const std::vector<std::string>& headers)
    : file_(path, std::ios::out | std::ios::trunc | std::ios::binary)
{
    if (!file_.is_open())
        throw std::runtime_error("Cannot open output file: " + path);
    for (size_t i = 0; i < headers.size(); ++i) {
        if (i > 0) file_ << ',';
        file_ << escape(headers[i]);
    }
    file_ << "\r\n";
}

OutputWriter::OutputWriter(const std::string& path,
                            const std::vector<std::string>& headers,
                            bool append)
{
    const bool resume = append && file_has_content(path);
    if (resume) {
        file_.open(path, std::ios::out | std::ios::app | std::ios::binary);
        if (!file_.is_open())
            throw std::runtime_error("Cannot open output file for append: " + path);
        // File already has a header row — do not write it again.
        return;
    }
    file_.open(path, std::ios::out | std::ios::trunc | std::ios::binary);
    if (!file_.is_open())
        throw std::runtime_error("Cannot open output file: " + path);
    for (size_t i = 0; i < headers.size(); ++i) {
        if (i > 0) file_ << ',';
        file_ << escape(headers[i]);
    }
    file_ << "\r\n";
}

OutputWriter::~OutputWriter() {
    if (file_.is_open()) file_.flush();
}

// Wrap field in double-quotes if it contains comma, quote, or newline.
std::string OutputWriter::escape(const std::string& field) {
    bool needs = field.find_first_of(",\"\r\n") != std::string::npos;
    if (!needs) return field;

    std::string out;
    out.reserve(field.size() + 2);
    out += '"';
    for (char c : field) {
        if (c == '"') out += '"';
        out += c;
    }
    out += '"';
    return out;
}

void OutputWriter::write(const std::string& name,
                         const std::string& clutch_url,
                         const std::string& website_url,
                         const std::string& website_emails,
                         const std::string& error)
{
    std::lock_guard lk(mutex_);
    file_ << escape(name)           << ','
          << escape(clutch_url)     << ','
          << escape(website_url)    << ','
          << escape(website_emails) << ','
          << escape(error)          << "\r\n";
    ++rows_written_;
    file_.flush();
}

void OutputWriter::write_row(const std::vector<std::string>& fields)
{
    std::lock_guard lk(mutex_);
    for (size_t i = 0; i < fields.size(); ++i) {
        if (i > 0) file_ << ',';
        file_ << escape(fields[i]);
    }
    file_ << "\r\n";
    ++rows_written_;
    file_.flush();
}
