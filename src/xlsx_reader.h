#pragma once
#include "csv_reader.h"
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

// Reads a single-sheet XLSX file using only zlib (no external XML library).
class XlsxReader {
public:
    explicit XlsxReader(const std::string& path);

    const std::vector<std::string>& headers() const { return headers_; }
    int column_index(const std::string& name) const;
    void stream_rows(RowCallback cb);

private:
    std::vector<std::string>              headers_;
    std::unordered_map<std::string, int>  header_map_;
    std::vector<std::vector<std::string>> rows_;
    void load(const std::string& path);
};

// Unified reader: picks CsvReader or XlsxReader based on file extension.
// Same interface as CsvReader so callers don't need to branch.
class FileReader {
public:
    explicit FileReader(const std::string& path);

    const std::vector<std::string>& headers() const;
    int column_index(const std::string& name) const;
    void stream_rows(RowCallback cb);

    // Fast helper: read just the header row from any supported file.
    static std::vector<std::string> read_headers(const std::string& path);

private:
    bool xlsx_;
    std::unique_ptr<CsvReader>  csv_;
    std::unique_ptr<XlsxReader> xlsx_r_;
};
