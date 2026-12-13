#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace nk {

// Exact SLUS_209.10 f_00135FC8 MSB-first CRC32 (poly 0x04C11DB7).
uint32_t eod_crc32(const uint8_t *data, size_t len);

struct ArchiveEntry {
    std::string name;
    std::string fourcc;
    uint32_t version = 0;
    uint32_t size = 0;
    uint32_t rel_offset = 0; // relative to dir_offset
    uint32_t abs_offset = 0; // dir_offset + rel_offset
    uint32_t crc = 0;
};

class Archive0TSR {
public:
    bool open(const std::filesystem::path &path, std::string &error, bool verify_crc = false);

    uint32_t version() const { return version_; }
    const std::vector<ArchiveEntry> &entries() const { return entries_; }
    const std::vector<uint8_t> &bytes() const { return bytes_; }

    const ArchiveEntry *find(const std::string &name) const;
    bool read_member(const std::string &name, std::vector<uint8_t> &out) const;
    const uint8_t *member_ptr(const ArchiveEntry &entry) const;

private:
    uint32_t version_ = 0;
    uint32_t dir_offset_ = 0;
    std::vector<uint8_t> bytes_;
    std::vector<ArchiveEntry> entries_;
};

} // namespace nk
