#include "native_kit/otsr_index.hpp"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace eod::native_kit {
namespace {

uint32_t read_u32_le(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

std::string read_cstr(const uint8_t* p, size_t max_len) {
    size_t n = 0;
    while (n < max_len && p[n] != 0) {
        ++n;
    }
    return std::string(reinterpret_cast<const char*>(p), n);
}

std::string read_reversed_fourcc(const uint8_t* p) {
    char buf[4] = {
        static_cast<char>(p[3]),
        static_cast<char>(p[2]),
        static_cast<char>(p[1]),
        static_cast<char>(p[0]),
    };
    return std::string(buf, 4);
}

std::string json_escape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (unsigned char c : s) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char hex[8];
                    std::snprintf(hex, sizeof(hex), "\\u%04x", static_cast<unsigned>(c));
                    out += hex;
                } else {
                    out.push_back(static_cast<char>(c));
                }
                break;
        }
    }
    return out;
}

bool has_trk_extension(const std::filesystem::path& p) {
    std::string ext = p.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return ext == ".trk";
}

bool parse_v2_dir(const uint8_t* dir, uint32_t entry_count, OtsrCatalogEntry& out) {
    out.members.clear();
    out.members.reserve(entry_count);
    for (uint32_t i = 0; i < entry_count; ++i) {
        const uint8_t* e = dir + static_cast<size_t>(i) * 0x38;
        OtsrMember m;
        m.name = read_cstr(e, 36);
        m.type = read_reversed_fourcc(e + 0x24);
        m.version = read_u32_le(e + 0x28);
        m.size = read_u32_le(e + 0x2C);
        m.offset = 0;
        m.crc = 0;
        out.members.push_back(std::move(m));
    }
    return true;
}

bool parse_v6_dir(const uint8_t* dir, uint32_t entry_count, OtsrCatalogEntry& out) {
    out.members.clear();
    out.members.reserve(entry_count);
    for (uint32_t i = 0; i < entry_count; ++i) {
        const uint8_t* e = dir + static_cast<size_t>(i) * 0x44;
        OtsrMember m;
        m.name = read_cstr(e, 32);
        m.type = read_reversed_fourcc(e + 0x20);
        m.version = read_u32_le(e + 0x24);
        m.size = read_u32_le(e + 0x28);
        m.offset = read_u32_le(e + 0x2C);
        m.crc = read_u32_le(e + 0x30);
        out.members.push_back(std::move(m));
    }
    return true;
}

}  // namespace

bool parse_otsr_bytes(const uint8_t* data, size_t len, OtsrCatalogEntry& out, std::string& error) {
    if (!data || len < 8) {
        error = "Truncated 0TSR header";
        return false;
    }
    if (std::memcmp(data, "0TSR", 4) != 0) {
        error = "Invalid 0TSR magic";
        return false;
    }

    const uint32_t first_u32 = read_u32_le(data + 4);
    if (first_u32 == 2) {
        if (len < 0x18) {
            error = "Truncated 0TSR v2 header";
            return false;
        }
        out.archive_version = 2;
        out.total_size = read_u32_le(data + 12);
        out.build_time = read_u32_le(data + 16);
        const uint32_t entry_count = read_u32_le(data + 20);
        const size_t dir_offset = 0x18;
        const size_t dir_bytes = static_cast<size_t>(entry_count) * 0x38;
        if (dir_offset + dir_bytes > len) {
            error = "Truncated 0TSR v2 directory";
            return false;
        }
        return parse_v2_dir(data + dir_offset, entry_count, out);
    }

    if (len < 0x28) {
        error = "Truncated 0TSR v6 header";
        return false;
    }
    const uint32_t version = read_u32_le(data + 8);
    if (version != 6) {
        error = "Unsupported 0TSR version: " + std::to_string(version);
        return false;
    }
    out.archive_version = version;
    out.total_size = read_u32_le(data + 12);
    out.build_time = read_u32_le(data + 16);
    const uint32_t dir_offset = read_u32_le(data + 20);
    const uint32_t entry_count = read_u32_le(data + 24);
    const size_t dir_bytes = static_cast<size_t>(entry_count) * 0x44;
    if (static_cast<size_t>(dir_offset) + dir_bytes > len) {
        error = "Truncated 0TSR v6 directory";
        return false;
    }
    return parse_v6_dir(data + dir_offset, entry_count, out);
}

bool parse_otsr_file(const std::filesystem::path& path, OtsrCatalogEntry& out, std::string& error) {
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        error = "Failed to open file: " + path.string();
        return false;
    }

    f.seekg(0, std::ios::end);
    const std::streamoff file_size_off = f.tellg();
    if (file_size_off < 8) {
        error = "File too small for 0TSR header: " + path.string();
        return false;
    }
    const size_t file_size = static_cast<size_t>(file_size_off);
    f.seekg(0, std::ios::beg);

    uint8_t hdr[0x28]{};
    const size_t hdr_to_read = std::min<size_t>(file_size, sizeof(hdr));
    if (!f.read(reinterpret_cast<char*>(hdr), static_cast<std::streamsize>(hdr_to_read))) {
        error = "Failed to read 0TSR header: " + path.string();
        return false;
    }
    if (std::memcmp(hdr, "0TSR", 4) != 0) {
        error = "Invalid 0TSR magic in: " + path.string();
        return false;
    }

    out = OtsrCatalogEntry{};
    out.track_name = path.stem().string();
    out.file_path = path.generic_string();

    const uint32_t first_u32 = read_u32_le(hdr + 4);
    if (first_u32 == 2) {
        if (hdr_to_read < 0x18) {
            error = "Truncated 0TSR v2 header: " + path.string();
            return false;
        }
        out.archive_version = 2;
        out.total_size = read_u32_le(hdr + 12);
        out.build_time = read_u32_le(hdr + 16);
        const uint32_t entry_count = read_u32_le(hdr + 20);
        const size_t dir_offset = 0x18;
        const size_t dir_bytes = static_cast<size_t>(entry_count) * 0x38;
        if (dir_offset + dir_bytes > file_size) {
            error = "Truncated 0TSR v2 directory: " + path.string();
            return false;
        }
        std::vector<uint8_t> dir(dir_bytes);
        f.seekg(static_cast<std::streamoff>(dir_offset), std::ios::beg);
        if (dir_bytes > 0 && !f.read(reinterpret_cast<char*>(dir.data()),
                                     static_cast<std::streamsize>(dir_bytes))) {
            error = "Failed to read 0TSR v2 directory: " + path.string();
            return false;
        }
        return parse_v2_dir(dir.data(), entry_count, out);
    }

    if (hdr_to_read < 0x28) {
        error = "Truncated 0TSR v6 header: " + path.string();
        return false;
    }
    const uint32_t version = read_u32_le(hdr + 8);
    if (version != 6) {
        error = "Unsupported 0TSR version " + std::to_string(version) + " in: " + path.string();
        return false;
    }
    out.archive_version = version;
    out.total_size = read_u32_le(hdr + 12);
    out.build_time = read_u32_le(hdr + 16);
    const uint32_t dir_offset = read_u32_le(hdr + 20);
    const uint32_t entry_count = read_u32_le(hdr + 24);
    const size_t dir_bytes = static_cast<size_t>(entry_count) * 0x44;
    if (static_cast<size_t>(dir_offset) + dir_bytes > file_size) {
        error = "Truncated 0TSR v6 directory: " + path.string();
        return false;
    }
    std::vector<uint8_t> dir(dir_bytes);
    f.seekg(static_cast<std::streamoff>(dir_offset), std::ios::beg);
    if (dir_bytes > 0 && !f.read(reinterpret_cast<char*>(dir.data()),
                                 static_cast<std::streamsize>(dir_bytes))) {
        error = "Failed to read 0TSR v6 directory: " + path.string();
        return false;
    }
    return parse_v6_dir(dir.data(), entry_count, out);
}

std::vector<OtsrCatalogEntry> scan_trk_directory(const std::filesystem::path& dir,
                                                 std::vector<std::string>* errors) {
    std::vector<std::filesystem::path> trk_files;
    std::error_code ec;
    if (!std::filesystem::exists(dir, ec) || !std::filesystem::is_directory(dir, ec)) {
        if (errors) {
            errors->push_back("Directory does not exist: " + dir.string());
        }
        return {};
    }

    for (const auto& entry : std::filesystem::directory_iterator(dir, ec)) {
        if (entry.is_regular_file(ec) && has_trk_extension(entry.path())) {
            trk_files.push_back(entry.path());
        }
    }
    std::sort(trk_files.begin(), trk_files.end());

    std::vector<OtsrCatalogEntry> catalog;
    catalog.reserve(trk_files.size());
    for (const auto& path : trk_files) {
        OtsrCatalogEntry item;
        std::string err;
        if (parse_otsr_file(path, item, err)) {
            catalog.push_back(std::move(item));
        } else if (errors) {
            errors->push_back(std::move(err));
        }
    }
    return catalog;
}

std::string catalog_to_json(const std::vector<OtsrCatalogEntry>& entries, double elapsed_ms) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(3);
    oss << "{\"track_count\":" << entries.size() << ",\"elapsed_ms\":" << elapsed_ms
        << ",\"tracks\":[";
    for (size_t i = 0; i < entries.size(); ++i) {
        const auto& t = entries[i];
        if (i > 0) oss << ',';
        oss << "{\"track_name\":\"" << json_escape(t.track_name) << "\""
            << ",\"file_path\":\"" << json_escape(t.file_path) << "\""
            << ",\"archive_version\":" << t.archive_version
            << ",\"member_count\":" << t.members.size()
            << ",\"members\":[";
        for (size_t j = 0; j < t.members.size(); ++j) {
            const auto& m = t.members[j];
            if (j > 0) oss << ',';
            oss << "{\"name\":\"" << json_escape(m.name) << "\""
                << ",\"type\":\"" << json_escape(m.type) << "\""
                << ",\"size\":" << m.size
                << ",\"offset\":" << m.offset
                << ",\"version\":" << m.version << "}";
        }
        oss << "]}";
    }
    oss << "]}";
    return oss.str();
}

}  // namespace eod::native_kit
