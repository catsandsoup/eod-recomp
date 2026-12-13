#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace eod::native_kit {

struct OtsrMember {
    std::string name;
    std::string type;  // 4CC e.g. GRAF, SCOL, ILIN, LAYT, MODL, TXTR, EVSE
    uint32_t version = 0;
    uint32_t size = 0;
    uint32_t offset = 0;
    uint32_t crc = 0;
};

struct OtsrCatalogEntry {
    std::string track_name;
    std::string file_path;
    uint32_t archive_version = 0;
    uint32_t build_time = 0;
    uint32_t total_size = 0;
    std::vector<OtsrMember> members;
};

// Parse 0TSR v2 or v6 header + directory table from raw bytes.
bool parse_otsr_bytes(const uint8_t* data, size_t len, OtsrCatalogEntry& out, std::string& error);

// Fast header+directory-only reader for a single .TRK / 0TSR file on disk.
bool parse_otsr_file(const std::filesystem::path& path, OtsrCatalogEntry& out, std::string& error);

// Scan a directory (non-recursively) for *.TRK / *.trk files and index them.
std::vector<OtsrCatalogEntry> scan_trk_directory(const std::filesystem::path& dir,
                                                 std::vector<std::string>* errors = nullptr);

// Serialize catalog entries to deterministic JSON.
std::string catalog_to_json(const std::vector<OtsrCatalogEntry>& entries, double elapsed_ms = 0.0);

}  // namespace eod::native_kit
