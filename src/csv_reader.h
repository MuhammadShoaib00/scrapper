#pragma once
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>
#include <cstdint>

// Called for each parsed row. Return false to stop early.
using RowCallback = std::function<bool(const std::vector<std::string>&, uint64_t)>;

class CsvReader {
public:
    CsvReader(const std::string& path, char delimiter = ',', bool has_header = true);

    void stream_rows(RowCallback cb);
    const std::vector<std::string>& headers() const { return headers_; }
    int column_index(const std::string& name) const;

private:
    std::string path_;
    char        delimiter_;
    bool        has_header_;

    std::vector<std::string>            headers_;
    std::unordered_map<std::string,int> header_map_;

    std::vector<std::string> parse_line(const char* buf, size_t len);
};
