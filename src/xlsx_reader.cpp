#include "xlsx_reader.h"
#include <zlib.h>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <fstream>
#include <stdexcept>

// ── Minimal ZIP reader ─────────────────────────────────────────────────────

namespace {

inline uint16_t u16(const uint8_t* p) {
    return uint16_t(p[0]) | (uint16_t(p[1]) << 8);
}
inline uint32_t u32(const uint8_t* p) {
    return uint32_t(p[0]) | (uint32_t(p[1]) << 8) |
           (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

struct ZEntry { uint16_t method; uint32_t csize, usize, data_off; };

std::vector<uint8_t> slurp(const std::string& path) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) throw std::runtime_error("Cannot open: " + path);
    auto sz = (size_t)f.tellg();
    f.seekg(0);
    std::vector<uint8_t> b(sz);
    f.read(reinterpret_cast<char*>(b.data()), sz);
    return b;
}

std::unordered_map<std::string, ZEntry> zip_entries(const std::vector<uint8_t>& b) {
    if (b.size() < 22) throw std::runtime_error("File too small to be a ZIP");

    // Find End-of-Central-Directory (search backwards for PK\x05\x06)
    size_t eocd = size_t(-1);
    for (size_t i = b.size() - 22; i != size_t(-1); --i) {
        if (u32(&b[i]) == 0x06054b50) { eocd = i; break; }
    }
    if (eocd == size_t(-1))
        throw std::runtime_error("Not a valid ZIP/XLSX file");

    uint32_t cd_off = u32(&b[eocd + 16]);
    uint16_t n      = u16(&b[eocd + 10]);

    std::unordered_map<std::string, ZEntry> out;
    size_t p = cd_off;
    for (uint16_t i = 0; i < n && p + 46 <= b.size(); ++i) {
        if (u32(&b[p]) != 0x02014b50) break;
        ZEntry z;
        z.method  = u16(&b[p + 10]);
        z.csize   = u32(&b[p + 20]);
        z.usize   = u32(&b[p + 24]);
        uint16_t nlen = u16(&b[p + 28]);
        uint16_t xlen = u16(&b[p + 30]);
        uint16_t clen = u16(&b[p + 32]);
        uint32_t loff = u32(&b[p + 42]);
        std::string name(reinterpret_cast<const char*>(&b[p + 46]), nlen);
        // Skip local file header fixed fields + name + extra to reach data
        uint16_t ln = u16(&b[loff + 26]);
        uint16_t lx = u16(&b[loff + 28]);
        z.data_off = loff + 30 + ln + lx;
        out[name] = z;
        p += 46 + nlen + xlen + clen;
    }
    return out;
}

std::string zip_read(const std::vector<uint8_t>& b, const ZEntry& z) {
    if (z.method == 0)
        return std::string(reinterpret_cast<const char*>(&b[z.data_off]), z.csize);
    if (z.method != 8)
        throw std::runtime_error("Unsupported ZIP compression: " + std::to_string(z.method));

    std::string out(z.usize, '\0');
    z_stream s{};
    s.next_in  = const_cast<Bytef*>(&b[z.data_off]); s.avail_in  = z.csize;
    s.next_out = reinterpret_cast<Bytef*>(&out[0]);   s.avail_out = z.usize;
    if (inflateInit2(&s, -15) != Z_OK)
        throw std::runtime_error("inflateInit2 failed");
    inflate(&s, Z_FINISH);
    inflateEnd(&s);
    return out;
}

// ── XLSX XML helpers ───────────────────────────────────────────────────────

// Get attribute value from a tag string (between < and >)
std::string xattr(const std::string& tag, const std::string& name) {
    std::string key = name + "=\"";
    auto p = tag.find(key);
    if (p == std::string::npos) return {};
    p += key.size();
    auto e = tag.find('"', p);
    return e == std::string::npos ? std::string{} : tag.substr(p, e - p);
}

// Parse xl/sharedStrings.xml → vector of strings (index = shared-string id)
std::vector<std::string> parse_sst(const std::string& xml) {
    std::vector<std::string> ss;
    size_t pos = 0;
    while (true) {
        auto si = xml.find("<si", pos);
        if (si == std::string::npos) break;
        auto si_end = xml.find("</si>", si);
        if (si_end == std::string::npos) break;

        // Collect all <t>…</t> inside this <si> (handles rich text runs)
        std::string val;
        size_t tp = si;
        while (tp < si_end) {
            auto t_open = xml.find("<t", tp);
            if (t_open == std::string::npos || t_open >= si_end) break;
            auto t_gt = xml.find('>', t_open);
            if (t_gt == std::string::npos || t_gt >= si_end) break;
            if (xml[t_gt - 1] == '/') { tp = t_gt + 1; continue; } // empty <t/>
            auto t_close = xml.find("</t>", t_gt);
            if (t_close == std::string::npos || t_close >= si_end) break;
            val += xml.substr(t_gt + 1, t_close - t_gt - 1);
            tp = t_close + 4;
        }
        ss.push_back(val);
        pos = si_end + 5;
    }
    return ss;
}

// Column reference "A", "B", "Z", "AA" … → 0-based index
int col_num(const std::string& ref) {
    int n = 0;
    for (char c : ref) {
        if (!isalpha(static_cast<unsigned char>(c))) break;
        n = n * 26 + (toupper(static_cast<unsigned char>(c)) - 'A' + 1);
    }
    return n - 1;
}

// Parse xl/worksheets/sheet1.xml → rows of string values
std::vector<std::vector<std::string>>
parse_sheet(const std::string& xml, const std::vector<std::string>& ss) {
    std::vector<std::vector<std::string>> rows;

    auto sd     = xml.find("<sheetData");
    if (sd == std::string::npos) return rows;
    auto sd_end = xml.find("</sheetData", sd);
    if (sd_end == std::string::npos) sd_end = xml.size();
    size_t pos  = xml.find('>', sd) + 1;

    while (pos < sd_end) {
        auto row_s = xml.find("<row", pos);
        if (row_s == std::string::npos || row_s >= sd_end) break;
        auto row_gt = xml.find('>', row_s);
        if (row_gt == std::string::npos) break;
        if (xml[row_gt - 1] == '/') { pos = row_gt + 1; continue; }
        auto row_e = xml.find("</row>", row_gt);
        if (row_e == std::string::npos) row_e = sd_end;

        std::vector<std::pair<int, std::string>> cells;
        size_t cp = row_gt + 1;

        while (cp < row_e) {
            auto c_s = xml.find("<c ", cp);
            if (c_s == std::string::npos || c_s >= row_e) break;
            auto c_gt = xml.find('>', c_s);
            if (c_gt == std::string::npos || c_gt >= row_e) break;

            std::string c_tag = xml.substr(c_s, c_gt - c_s + 1);
            std::string r_val = xattr(c_tag, "r");
            std::string t_val = xattr(c_tag, "t");
            int ci = r_val.empty() ? (int)cells.size() : col_num(r_val);

            std::string value;
            if (xml[c_gt - 1] == '/') {
                cp = c_gt + 1;
            } else {
                auto c_e = xml.find("</c>", c_gt);
                if (c_e == std::string::npos || c_e >= row_e) break;
                std::string content = xml.substr(c_gt + 1, c_e - c_gt - 1);

                auto get_v = [&]() -> std::string {
                    auto vs = content.find("<v"); if (vs == std::string::npos) return {};
                    auto vg = content.find('>', vs); if (vg == std::string::npos) return {};
                    auto ve = content.find("</v>", vg); if (ve == std::string::npos) return {};
                    return content.substr(vg + 1, ve - vg - 1);
                };

                if (t_val == "s") {
                    std::string idx_s = get_v();
                    if (!idx_s.empty()) {
                        int idx = std::stoi(idx_s);
                        if (idx >= 0 && idx < (int)ss.size()) value = ss[idx];
                    }
                } else if (t_val == "inlineStr") {
                    auto ts = content.find("<t"); auto tg = content.find('>', ts);
                    auto te = content.find("</t>", tg != std::string::npos ? tg : 0);
                    if (ts != std::string::npos && tg != std::string::npos && te != std::string::npos)
                        value = content.substr(tg + 1, te - tg - 1);
                } else {
                    value = get_v(); // number / date as string
                }
                cp = c_e + 4;
            }
            cells.push_back({ci, value});
        }

        if (!cells.empty()) {
            int max_c = 0;
            for (auto& [c, v] : cells) max_c = std::max(max_c, c);
            std::vector<std::string> row(max_c + 1);
            for (auto& [c, v] : cells)
                if (c >= 0 && c <= max_c) row[c] = v;
            rows.push_back(std::move(row));
        }
        pos = row_e + 6;
    }
    return rows;
}

} // anonymous namespace

// ── XlsxReader ─────────────────────────────────────────────────────────────

XlsxReader::XlsxReader(const std::string& path) { load(path); }

void XlsxReader::load(const std::string& path) {
    auto raw     = slurp(path);
    auto entries = zip_entries(raw);

    // Shared strings (optional)
    std::vector<std::string> ss;
    auto sst_it = entries.find("xl/sharedStrings.xml");
    if (sst_it != entries.end())
        ss = parse_sst(zip_read(raw, sst_it->second));

    // First worksheet
    std::string sheet_xml;
    for (auto& name : {"xl/worksheets/sheet1.xml", "xl/worksheets/Sheet1.xml"}) {
        auto it = entries.find(name);
        if (it != entries.end()) { sheet_xml = zip_read(raw, it->second); break; }
    }
    if (sheet_xml.empty()) {
        for (auto& [name, e] : entries) {
            if (name.find("xl/worksheets/sheet") != std::string::npos) {
                sheet_xml = zip_read(raw, e); break;
            }
        }
    }
    if (sheet_xml.empty()) throw std::runtime_error("No worksheet found in XLSX");

    rows_ = parse_sheet(sheet_xml, ss);
    if (!rows_.empty()) {
        headers_ = rows_.front();
        for (int i = 0; i < (int)headers_.size(); ++i)
            header_map_[headers_[i]] = i;
    }
}

int XlsxReader::column_index(const std::string& name) const {
    auto it = header_map_.find(name);
    return it != header_map_.end() ? it->second : -1;
}

void XlsxReader::stream_rows(RowCallback cb) {
    for (size_t i = 1; i < rows_.size(); ++i)
        if (!cb(rows_[i], i)) break;
}

// ── FileReader ─────────────────────────────────────────────────────────────

static bool ends_xlsx(const std::string& path) {
    if (path.size() < 5) return false;
    std::string ext = path.substr(path.size() - 5);
    for (char& c : ext) c = (char)tolower((unsigned char)c);
    return ext == ".xlsx";
}

FileReader::FileReader(const std::string& path) : xlsx_(ends_xlsx(path)) {
    if (xlsx_) xlsx_r_ = std::make_unique<XlsxReader>(path);
    else        csv_   = std::make_unique<CsvReader>(path);
}

const std::vector<std::string>& FileReader::headers() const {
    return xlsx_ ? xlsx_r_->headers() : csv_->headers();
}

int FileReader::column_index(const std::string& name) const {
    return xlsx_ ? xlsx_r_->column_index(name) : csv_->column_index(name);
}

void FileReader::stream_rows(RowCallback cb) {
    if (xlsx_) xlsx_r_->stream_rows(cb);
    else        csv_->stream_rows(cb);
}

std::vector<std::string> FileReader::read_headers(const std::string& path) {
    if (ends_xlsx(path)) return XlsxReader(path).headers();
    // CSV: read just the first row
    CsvReader r(path);
    r.stream_rows([](const std::vector<std::string>&, uint64_t) { return false; });
    return r.headers();
}
