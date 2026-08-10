#include "csv_reader.h"
#include <cstdio>
#include <stdexcept>
#include <vector>

CsvReader::CsvReader(const std::string& path, char delimiter, bool has_header)
    : path_(path), delimiter_(delimiter), has_header_(has_header) {}

int CsvReader::column_index(const std::string& name) const {
    auto it = header_map_.find(name);
    return it != header_map_.end() ? it->second : -1;
}

std::vector<std::string> CsvReader::parse_line(const char* buf, size_t len) {
    std::vector<std::string> fields;
    std::string field;
    bool in_quotes = false;

    for (size_t i = 0; i < len; ++i) {
        char c = buf[i];
        if (c == '\r') continue;

        if (in_quotes) {
            if (c == '"') {
                if (i + 1 < len && buf[i + 1] == '"') {
                    field += '"';
                    ++i;
                } else {
                    in_quotes = false;
                }
            } else {
                field += c;
            }
        } else {
            if (c == '"') {
                in_quotes = true;
            } else if (c == delimiter_) {
                fields.push_back(std::move(field));
                field.clear();
            } else if (c == '\n') {
                break;
            } else {
                field += c;
            }
        }
    }
    fields.push_back(std::move(field));
    return fields;
}

void CsvReader::stream_rows(RowCallback cb) {
    FILE* fp = fopen(path_.c_str(), "rb");
    if (!fp)
        throw std::runtime_error("Cannot open input file: " + path_);

    const size_t BUFSZ = 1 << 20; // 1 MB
    std::vector<char> buf(BUFSZ);
    std::string carry;
    uint64_t row_idx = 0;
    bool header_done = !has_header_;

    auto process_line = [&](const char* line, size_t len) -> bool {
        // Strip UTF-8 BOM on the very first line
        if (row_idx == 0 && len >= 3 &&
            (unsigned char)line[0] == 0xEF &&
            (unsigned char)line[1] == 0xBB &&
            (unsigned char)line[2] == 0xBF) {
            line += 3;
            len  -= 3;
        }
        if (len == 0) return true;

        auto fields = parse_line(line, len);

        if (!header_done) {
            headers_ = fields;
            for (int i = 0; i < (int)fields.size(); ++i)
                header_map_[fields[i]] = i;
            header_done = true;
            ++row_idx;
            return true;
        }

        bool cont = cb(fields, row_idx++);
        return cont;
    };

    size_t n;
    while ((n = fread(buf.data(), 1, BUFSZ, fp)) > 0) {
        size_t start = 0;
        for (size_t i = 0; i < n; ++i) {
            if (buf[i] == '\n') {
                if (carry.empty()) {
                    if (!process_line(buf.data() + start, i - start)) {
                        fclose(fp);
                        return;
                    }
                } else {
                    carry.append(buf.data() + start, i - start);
                    if (!process_line(carry.c_str(), carry.size())) {
                        fclose(fp);
                        return;
                    }
                    carry.clear();
                }
                start = i + 1;
            }
        }
        // Carry partial line to next buffer
        if (start < n)
            carry.append(buf.data() + start, n - start);
    }

    // Handle last line without trailing newline
    if (!carry.empty())
        process_line(carry.c_str(), carry.size());

    fclose(fp);
}
