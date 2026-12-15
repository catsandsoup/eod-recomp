// mod_types.h - Mod manifest (mod.json, schema 2): the data model shared by packages, the library and the UI.
// Invariants (enforced by parse_manifest/validate_manifest, mod_package.cpp):
//   id = 32 lowercase hex, permanent across versions; version >= 1; files[].path is relative, forward slashes,
//   no "..", no absolute/drive/colon/backslash/control chars, unique case-insensitively; sha256 = 64 lowercase hex;
//   <= kMaxFiles files and <= kMaxTotalBytes in total. files excludes mod.json and preview.png.
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace eod::mods {

enum class Kind : uint8_t { Track, Car, Skin, Mode, Gameplay, Texture, Music, Audio, Interface };

// Cosmetic kinds still mount when "Allow gameplay mods" is off.
constexpr bool is_cosmetic(Kind k) {
    return k == Kind::Skin || k == Kind::Texture || k == Kind::Music || k == Kind::Audio || k == Kind::Interface;
}
const char *kind_name(Kind k);                        // "track", "car", ... (the mod.json spelling)
std::optional<Kind> parse_kind(std::string_view s);   // exact mod.json spelling only

constexpr int kManifestSchema = 2;
constexpr uint64_t kMaxTotalBytes = 8ull << 30;       // 8 GiB per package
constexpr size_t kMaxFiles = 100000;

struct FileEntry {
    std::string path;    // relative to the package's content/ folder
    std::string sha256;  // lowercase hex
    uint64_t size = 0;
};

struct Manifest {
    int schema = kManifestSchema;
    std::string id;
    uint32_t version = 1;
    Kind kind = Kind::Gameplay;
    std::string title, author, description;
    std::vector<std::string> tags;
    std::string game_min;                  // "1.1.0"; empty = any
    std::vector<std::string> depends;      // other mod ids
    std::vector<std::string> retail_refs;  // sha256 of retail files it needs (never bundled)
    std::vector<FileEntry> files;
    bool has_preview = false;
};

bool parse_manifest(std::string_view json, Manifest &out, std::string &err);
std::string serialize_manifest(const Manifest &m);
bool validate_manifest(const Manifest &m, std::string &err);
bool is_mod_id(std::string_view s);              // 32 lowercase hex
bool is_safe_content_path(std::string_view p);   // see invariants above

}  // namespace eod::mods
