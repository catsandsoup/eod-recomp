// native_save_test.cpp - Unit tests for native PC/macOS JSON save system (src/native_save.h/.cpp).
// Tests:
//   1. JSON serialize/deserialize round-trip omits retired Pant section & preserves all other sections bit-for-bit.
//   2. Human edit career.money=999999 (and reputation, player_name, garage_slots, options) overrides binary sections on load.
//   3. Corrupt JSON file is atomically quarantined to profile.json.corrupt.*.bak and returns false cleanly.
//   4. Valid legacy HSCM v3 save without icon.sys auto-migrates once into profile.json (omitting Pant).
//   5. Extended garage entries round-trip cleanly through JSON.
#include "native_save.h"

#undef NDEBUG  // the checks are asserts; a release build would drop them
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "core/eodsave.h"
#include "core/host_file.h"

namespace fs = std::filesystem;

namespace {

constexpr uint32_t kTagChmp = 0x43686D70u;  // 'Chmp'
constexpr uint32_t kTagFeat = 0x46656174u;  // 'Feat'
constexpr uint32_t kTagMVid = 0x4D566964u;  // 'MVid'
constexpr uint32_t kTagCCar = 0x43436172u;  // 'CCar'

void wr_i32(std::vector<uint8_t> &b, size_t off, int32_t v) {
    assert(off + 4 <= b.size());
    std::memcpy(b.data() + off, &v, 4);
}
void wr_u32(std::vector<uint8_t> &b, size_t off, uint32_t v) {
    assert(off + 4 <= b.size());
    std::memcpy(b.data() + off, &v, 4);
}
void wr_f32(std::vector<uint8_t> &b, size_t off, float v) {
    assert(off + 4 <= b.size());
    std::memcpy(b.data() + off, &v, 4);
}
int32_t rd_i32(const std::vector<uint8_t> &b, size_t off) {
    int32_t v = 0;
    assert(off + 4 <= b.size());
    std::memcpy(&v, b.data() + off, 4);
    return v;
}
uint32_t rd_u32(const std::vector<uint8_t> &b, size_t off) {
    uint32_t v = 0;
    assert(off + 4 <= b.size());
    std::memcpy(&v, b.data() + off, 4);
    return v;
}

const native_save::SaveSection *get_sec(const native_save::ProfileData &p, uint32_t tag) {
    for (const auto &s : p.sections) {
        if (s.tag == tag) return &s;
    }
    return nullptr;
}

native_save::SaveSection make_opts_section() {
    native_save::SaveSection s;
    s.tag = native_save::kTagOpt;
    s.version = 5;
    s.data.assign(8 + 2 * 56, 0);
    wr_u32(s.data, 0, 1);  // header
    wr_u32(s.data, 4, 2);  // 2 options
    // Option 0: yes/no "Subtitles" = "no"
    size_t r0 = 8;
    wr_i32(s.data, r0 + 0, 1);
    std::memcpy(s.data.data() + r0 + 20, "no", 2);
    std::memcpy(s.data.data() + r0 + 36, "Subtitles", 9);
    // Option 1: int "MusicVol" = "50"
    size_t r1 = 8 + 56;
    wr_i32(s.data, r1 + 0, 2);
    wr_i32(s.data, r1 + 8, 1);
    wr_i32(s.data, r1 + 12, 50);
    wr_f32(s.data, r1 + 16, 50.0f);
    std::memcpy(s.data.data() + r1 + 20, "50", 2);
    std::memcpy(s.data.data() + r1 + 36, "MusicVol", 8);
    return s;
}

native_save::SaveSection make_idnt_section(const char *p1, const char *p2) {
    native_save::SaveSection s;
    s.tag = native_save::kTagIdnt;
    s.version = 1;
    s.data.assign(92, 0);
    std::memcpy(s.data.data() + 4, p1, std::strlen(p1));
    std::memcpy(s.data.data() + 22, p2, std::strlen(p2));
    return s;
}

native_save::SaveSection make_rep0_section(int32_t a, int32_t b, int32_t pts) {
    native_save::SaveSection s;
    s.tag = native_save::kTagRep0;
    s.version = 0;
    s.data.assign(12, 0);
    wr_i32(s.data, 0, a);
    wr_i32(s.data, 4, b);
    wr_i32(s.data, 8, pts);
    return s;
}

native_save::SaveSection make_crer_section(int32_t money, uint32_t car0_id, int32_t rank) {
    native_save::SaveSection s;
    s.tag = native_save::kTagCrer;
    s.version = 2;
    s.data.assign(0xE7C, 0);
    wr_u32(s.data, 0x00, native_save::kTagCrer);
    wr_u32(s.data, 0x80, 3);  // CDBupgr version
    wr_i32(s.data, 0x84, money);
    wr_u32(s.data, 0x8C, 1);  // car_count
    wr_u32(s.data, 0x90, 1);  // part_count
    wr_u32(s.data, 0x94, 0);  // active_car_idx
    // Installed part on car0_id
    s.data[0x98 + 0] = 7;
    s.data[0x98 + 1] = static_cast<uint8_t>(car0_id);
    s.data[0x98 + 2] = 100;
    s.data[0x98 + 3] = 0;
    // Slot 0
    wr_u32(s.data, 0xE8 + 0, car0_id);
    wr_u32(s.data, 0xE8 + 4, 1);
    wr_f32(s.data, 0xE8 + 8 + 0x48, 0.95f);
    // Rank
    wr_i32(s.data, 0xCE8, rank);
    return s;
}

native_save::ProfileData make_sample_profile(bool include_pant) {
    native_save::ProfileData p;
    p.sections.push_back(make_opts_section());
    p.sections.push_back(make_idnt_section("player1", "player2"));
    p.sections.push_back({kTagChmp, 1, {1, 2, 3, 4, 5, 6, 7}});
    p.sections.push_back(make_rep0_section(2, 3, 40));
    p.sections.push_back({kTagFeat, 1, {0xAA, 0xBB, 0xCC, 0xDD}});
    p.sections.push_back({kTagMVid, 0, {0x01, 0x00, 0x00, 0x00}});
    p.sections.push_back(make_crer_section(10000, 65, 50));
    p.sections.push_back({kTagCCar, 1, {9, 8, 7, 6, 5, 4, 3, 2, 1, 0, 11, 12, 13, 14, 15, 16}});
    if (include_pant) {
        p.sections.push_back({native_save::kTagPant, 1, std::vector<uint8_t>(266260, 0x5A)});
    }
    native_save::extract_human_fields(p);
    native_save::ExtendedGarageEntry ext;
    ext.slot = 4;
    ext.vehicle_id = 845;
    ext.flags = 1;
    ext.condition = 0.85f;
    ext.power_mult = 1.25f;
    p.extended_garage.active_car_idx = 4;
    p.extended_garage.slots.push_back(ext);
    return p;
}

void write_legacy_hscm(const fs::path &path, const native_save::ProfileData &p) {
    std::vector<uint8_t> buf(native_save::kSaveHeaderSize, 0);
    wr_u32(buf, 0x00, native_save::kSaveMagic);
    wr_u32(buf, 0x04, native_save::kSaveVersion);
    wr_u32(buf, 0x08, static_cast<uint32_t>(native_save::kSaveHeaderSize));
    wr_u32(buf, 0x14, static_cast<uint32_t>(p.sections.size()));
    for (size_t i = 0; i < p.sections.size(); ++i) {
        const auto &s = p.sections[i];
        wr_u32(buf, 0x18 + i * 12 + 0, s.tag);
        wr_u32(buf, 0x18 + i * 12 + 4, s.version);
        wr_u32(buf, 0x18 + i * 12 + 8, static_cast<uint32_t>(s.data.size()));
        buf.insert(buf.end(), s.data.begin(), s.data.end());
    }
    const size_t payload_len = buf.size() - native_save::kSaveHeaderSize;
    wr_u32(buf, 0x0C, static_cast<uint32_t>(payload_len));
    wr_u32(buf, 0x10, eodsave_checksum(buf.data() + native_save::kSaveHeaderSize, payload_len));

    fs::create_directories(path.parent_path());
    std::ofstream f(path, std::ios::binary);
    assert(f.good());
    f.write(reinterpret_cast<const char *>(buf.data()), static_cast<std::streamsize>(buf.size()));
    f.close();
}

void test_json_round_trip_omits_pant() {
    auto src = make_sample_profile(/*include_pant=*/true);
    src.paint_bindings_json = R"({"65:0":{"car_stem":"top","design_id":"design_123"}})";
    std::string err;
    const std::string json = native_save::serialize_json(src, err);
    assert(err.empty() && !json.empty());
    assert(json.find("\"Pant\"") == std::string::npos);
    assert(json.find("\"Crer\"") != std::string::npos);

    native_save::ProfileData dst;
    assert(native_save::deserialize_json(json, dst, err));
    assert(dst.schema_version == native_save::kSchemaVersion);
    assert(dst.paint_bindings_json == src.paint_bindings_json);
    assert(dst.sections.size() == 8);  // 9 minus Pant
    assert(get_sec(dst, native_save::kTagPant) == nullptr);
    assert(dst.money == 10000);
    assert(dst.rank == 50);
    assert(dst.rep_a == 2 && dst.rep_b == 3 && dst.rep_points == 40);
    assert(dst.player_name == "player1");
    assert(dst.garage_slots.size() == 1 && dst.garage_slots[0].vehicle_id == 65);
    assert(dst.extended_garage.slots.size() == 1 && dst.extended_garage.slots[0].vehicle_id == 845);
    assert(dst.extended_garage.slots[0].power_mult == 1.25f);
    for (const auto &s : src.sections) {
        if (s.tag == native_save::kTagPant) continue;
        const auto *d = get_sec(dst, s.tag);
        assert(d != nullptr && d->data == s.data && d->version == s.version);
    }
    std::cout << "PASS: test_json_round_trip_omits_pant\n";
}

void test_human_edit_overrides_binary() {
    const auto src = make_sample_profile(/*include_pant=*/false);
    std::string err;
    std::string json = native_save::serialize_json(src, err);
    assert(err.empty());

    // Simulate player editing profile.json in a text editor
    auto replace_once = [&](const std::string &from, const std::string &to) {
        const size_t pos = json.find(from);
        assert(pos != std::string::npos);
        json.replace(pos, from.size(), to);
    };
    replace_once("\"money\": 10000", "\"money\": 999999");
    replace_once("\"rank\": 50", "\"rank\": 1");
    replace_once("\"points\": 40", "\"points\": 77");
    replace_once("\"player_name\": \"player1\"", "\"player_name\": \"AceDriver\"");
    replace_once("\"Subtitles\": \"no\"", "\"Subtitles\": \"yes\"");
    replace_once("\"MusicVol\": \"50\"", "\"MusicVol\": \"80\"");
    replace_once("\"vehicle_id\": 65", "\"vehicle_id\": 812");  // full dealer ID -> raw 12

    native_save::ProfileData dst;
    assert(native_save::deserialize_json(json, dst, err));
    native_save::apply_human_overrides(dst);

    const auto *crer = get_sec(dst, native_save::kTagCrer);
    assert(crer && rd_i32(crer->data, 0x84) == 999999);
    assert(rd_i32(crer->data, 0xCE8) == 1);
    assert(rd_u32(crer->data, 0xE8) == 12u);
    assert(crer->data[0x98 + 1] == 12u);  // installed part remapped from 65 -> 12

    const auto *rep = get_sec(dst, native_save::kTagRep0);
    assert(rep && rd_i32(rep->data, 8) == 77);

    const auto *idnt = get_sec(dst, native_save::kTagIdnt);
    assert(idnt);
    assert(std::strcmp(reinterpret_cast<const char *>(idnt->data.data() + 4), "AceDriver") == 0);
    assert(std::strcmp(reinterpret_cast<const char *>(idnt->data.data() + 22), "player2") == 0);  // untouched!

    const auto *opts = get_sec(dst, native_save::kTagOpt);
    assert(opts);
    assert(std::strcmp(reinterpret_cast<const char *>(opts->data.data() + 8 + 20), "yes") == 0);
    assert(rd_i32(opts->data, 8 + 8) == 1);
    assert(rd_i32(opts->data, 8 + 56 + 12) == 80);

    std::cout << "PASS: test_human_edit_overrides_binary\n";
}

void test_corrupt_json_quarantine(const fs::path &tmp) {
    const fs::path profile = tmp / "corrupt" / "saves" / "profile.json";
    fs::create_directories(profile.parent_path());
    {
        std::ofstream f(profile, std::ios::binary);
        f << "{not valid json!!!";
    }
    native_save::ProfileData out;
    bool quarantined = false;
    std::string qpath, err;
    const bool ok = native_save::read_profile_file(host_path_utf8(profile), out, quarantined, qpath, err);
    assert(!ok);
    assert(quarantined);
    assert(!fs::exists(profile));
    assert(!qpath.empty() && fs::exists(host_path(qpath)));
    assert(qpath.find(".corrupt.") != std::string::npos && qpath.ends_with(".bak"));
    std::cout << "PASS: test_corrupt_json_quarantine\n";
}

void test_legacy_hscm_auto_migrate_without_iconsys(const fs::path &tmp) {
    const fs::path legacy = tmp / "legacy" / "BASLUS-20910DRIVEN" / "BASLUS-20910DRIVEN";
    const fs::path profile = tmp / "migrated" / "saves" / "profile.json";
    const auto src = make_sample_profile(/*include_pant=*/true);
    write_legacy_hscm(legacy, src);
    assert(!fs::exists(legacy.parent_path() / "icon.sys"));  // deliberately missing icon.sys!

    native_save::ProfileData out;
    bool migrated = false, quarantined = false;
    std::string err;
    const bool ok = native_save::load_or_migrate_profile(
        host_path_utf8(profile), host_path_utf8(legacy), out, migrated, quarantined, err);
    assert(ok && migrated && !quarantined);
    assert(fs::exists(profile));
    assert(out.money == 10000);
    assert(out.sections.size() == 8);
    assert(get_sec(out, native_save::kTagPant) == nullptr);

    // Second load reads profile.json directly (migrated == false).
    native_save::ProfileData out2;
    bool migrated2 = false, quarantined2 = false;
    const bool ok2 = native_save::load_or_migrate_profile(
        host_path_utf8(profile), host_path_utf8(legacy), out2, migrated2, quarantined2, err);
    assert(ok2 && !migrated2 && !quarantined2);
    assert(out2.money == 10000);
    std::cout << "PASS: test_legacy_hscm_auto_migrate_without_iconsys\n";
}

// A save that cannot be put in place leaves what was there alone. An empty folder in the way refuses the rename on every system.
void test_refused_replace_keeps_what_was_there(const fs::path &tmp) {
    const fs::path profile = tmp / "refused" / "saves" / "profile.json";
    fs::create_directories(profile);
    std::string err;
    assert(!native_save::write_profile_file(host_path_utf8(profile), native_save::ProfileData{}, err));
    assert(!err.empty() && fs::exists(profile));
    std::cout << "PASS: test_refused_replace_keeps_what_was_there\n";
}

// Half a file (power cut) and an empty one are put aside, never read as a new Career and never deleted.
void test_cut_off_profile_is_put_aside(const fs::path &tmp) {
    const fs::path profile = tmp / "cut" / "saves" / "profile.json";
    std::string err;
    native_save::ProfileData good;
    good.has_career = true;
    good.money = 4321;
    const std::string text = native_save::serialize_json(good, err);
    for (const size_t size : {text.size() / 2, size_t{0}}) {
        fs::create_directories(profile.parent_path());
        std::ofstream(profile, std::ios::binary) << text.substr(0, size);
        native_save::ProfileData out;
        bool quarantined = false;
        std::string aside;
        assert(!native_save::read_profile_file(host_path_utf8(profile), out, quarantined, aside, err));
        assert(quarantined && fs::file_size(host_path(aside)) == size);
    }
    std::cout << "PASS: test_cut_off_profile_is_put_aside\n";
}

}  // namespace

int main() {
    const fs::path tmp = fs::temp_directory_path() / "eod_native_save_test";
    std::error_code ec;
    fs::remove_all(tmp, ec);
    fs::create_directories(tmp, ec);

    test_json_round_trip_omits_pant();
    test_human_edit_overrides_binary();
    test_corrupt_json_quarantine(tmp);
    test_legacy_hscm_auto_migrate_without_iconsys(tmp);

    test_refused_replace_keeps_what_was_there(tmp);
    test_cut_off_profile_is_put_aside(tmp);

    fs::remove_all(tmp, ec);
    std::cout << "ALL NativeSave tests PASSED\n";
    return 0;
}
