// native_save.h - Pure C++20 native PC/macOS JSON save system (<user_data_root>/saves/profile.json).
// Replaces legacy PS2 Memory Card / icon.sys / HSCM binary saves with a human-editable JSON profile
// (for mods, cheats, tuning, and backup/sharing) while keeping exact bit-accurate round-trip for all
// non-Pant EE save sections (OPTs, Idnt, Chmp, Rep0, Feat, MVid, Crer, CCar).
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace native_save {

constexpr int kSchemaVersion = 1;
constexpr uint32_t kSaveMagic = 0x4D435348u;  // "HSCM"
constexpr uint32_t kSaveVersion = 3u;
constexpr size_t kSaveHeaderSize = 0x90;
constexpr uint32_t kTagOpt = 0x4F505473u;   // 'OPTs'
constexpr uint32_t kTagIdnt = 0x49646E74u;  // 'Idnt'
constexpr uint32_t kTagRep0 = 0x52657030u;  // 'Rep0'
constexpr uint32_t kTagCrer = 0x43726572u;  // 'Crer'
constexpr uint32_t kTagPant = 0x50616E74u;  // 'Pant' (retired PS2 256x256 paint atlas; liveries/ replaces it)

struct SaveSection {
    uint32_t tag = 0;      // 4CC packed big-endian into uint32_t (matches game table, e.g. 'Crer' = 0x43726572)
    uint32_t version = 0;  // section format version from game table / HSCM header
    std::vector<uint8_t> data;
};

struct OptionEdit {
    std::string name;
    std::string value;
};

struct GarageSlotSummary {
    int slot = 0;             // 0..3 native CDBupgr slot
    uint32_t vehicle_id = 0;  // raw CDBGarageSlot::vehicle_id (0..129 for career dealer cars; 800..929 also accepted on load)
    uint32_t flags = 0;
    float condition = 1.0f;
    std::string label;        // informational human-readable vehicle name
};

struct ExtendedGarageEntry {
    int slot = 4;             // 4..15 extended garage slot
    uint32_t vehicle_id = 0;
    uint32_t flags = 0;
    float condition = 1.0f;
    float power_mult = 1.0f;
    float torque_mult = 1.0f;
    float redline_mult = 1.0f;
    float f_grip_mult = 1.0f;
    float r_grip_mult = 1.0f;
    float brake_mult = 1.0f;
    float damage_mult = 1.0f;
    std::vector<uint8_t> raw_slot;  // exact 0x300-byte CDBGarageSlot for lossless round-trip
};

struct ExtendedGarageData {
    uint32_t active_car_idx = 0;
    std::vector<ExtendedGarageEntry> slots;
    std::vector<uint8_t> raw_parts;  // exact ext_parts[60] (240 bytes) for lossless round-trip
};

struct ProfileData {
    int schema_version = kSchemaVersion;

    // Human-editable top-level fields (override binary raw_sections on load)
    bool has_career = false;
    int32_t money = 0;
    uint32_t total_earned = 0;
    int32_t rank = 0;
    uint32_t active_car_idx = 0;

    bool has_reputation = false;
    int32_t rep_a = 0;
    int32_t rep_b = 0;
    int32_t rep_points = 0;

    std::string player_name;
    std::vector<GarageSlotSummary> garage_slots;
    // Validated vehicle:slot -> design references. Image files stay in liveries/.
    std::string paint_bindings_json;
    ExtendedGarageData extended_garage;
    std::vector<OptionEdit> options;

    // Bit-accurate non-Pant EE save sections
    std::vector<SaveSection> sections;
};

// Path helpers (matches Studio::user_data_root() so saves/ lives alongside liveries/).
void set_user_data_root_override(const std::string &utf8_root);
std::string user_data_root();
std::string profile_path();
std::string legacy_save_path();  // <mc_port_dir(0)>/BASLUS-20910DRIVEN/BASLUS-20910DRIVEN (empty when EOD_NATIVE_SAVE_HOST_ONLY)

// 4CC and Base64 helpers
std::string tag_to_fourcc(uint32_t tag);
uint32_t fourcc_to_tag(const std::string &fourcc);
std::string base64_encode(const uint8_t *data, size_t len);
bool base64_decode(const std::string &b64, std::vector<uint8_t> &out);

// Extract human-editable fields from raw section buffers into top-level ProfileData fields.
void extract_human_fields(ProfileData &profile);

// Apply human-edited top-level fields (money, total_earned, rank, active_car_idx,
// reputation, player_name, garage_slots, options) back onto profile.sections.
void apply_human_overrides(ProfileData &profile);

// Serialize / deserialize profile.json (always omits Pant section on serialize).
std::string serialize_json(const ProfileData &profile, std::string &err);
bool deserialize_json(const std::string &json_text, ProfileData &out, std::string &err);

// Atomic file write via .tmp rename (cross-platform UTF-8 via host_file.h).
bool write_profile_file(const std::string &path, const ProfileData &profile, std::string &err);

// Read & parse profile.json. Corrupt/unparseable JSON is atomically quarantined to
// <path>.corrupt.<timestamp>.bak and quarantined is set to true.
bool read_profile_file(const std::string &path, ProfileData &out, bool &quarantined,
                       std::string &quarantine_path, std::string &err);

// Import a legacy HSCM v3 binary save file (ignores icon.sys; validates magic, header,
// payload length, and eodsave_checksum; omits Pant section).
bool import_legacy_hscm(const std::string &hscm_path, ProfileData &out, std::string &err);

// Import a legacy companion eod_garage_ext.dat (if present beside the HSCM file).
bool import_legacy_extended_garage(const std::string &save_dir, ExtendedGarageData &out);

// Load profile_file if it exists (quarantining if corrupt). If missing and legacy_file
// exists and is valid HSCM+CRC, migrate it once into profile_file.
bool load_or_migrate_profile(const std::string &profile_file, const std::string &legacy_file,
                             ProfileData &out, bool &migrated, bool &quarantined, std::string &err);

// Runtime EE save/load entry points (stubs returning false when EOD_NATIVE_SAVE_HOST_ONLY is defined).
bool has_valid_save();
bool load_into_ee();
bool save_from_ee();
// Why the player's save was not loaded, in plain words; empty when all is well. Said once.
std::string take_load_problem();

}  // namespace native_save
