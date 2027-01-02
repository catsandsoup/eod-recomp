// native_save.cpp - Pure C++20 native PC/macOS JSON save system implementation.
#include "native_save.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <thread>
#include <unordered_map>
#include <utility>
#if defined(_WIN32)
#include <io.h>
#else
#include <unistd.h>
#endif

#include "../tools/editor/third_party/nlohmann/json.hpp"
#include "career_upgrades.h"
#include "core/eodsave.h"
#include "core/host_file.h"
#include "online_career_state.h"

#ifndef EOD_NATIVE_SAVE_HOST_ONLY
#include "core/cpu.h"
#include "core/log.h"
#include "core/memory.h"
std::string mc_port_dir(int port);  // runtime/iop/mc.cpp
#endif

using Json = nlohmann::json;
namespace fs = std::filesystem;

namespace native_save {
namespace {

#ifndef EOD_NATIVE_SAVE_HOST_ONLY
const char *const kLegacySaveName = "BASLUS-20910DRIVEN";
#endif
const size_t kOptRecordSize = 56;
const size_t kCrerSize = 0xE7C;
const size_t kCrerMoneyOff = 0x84;
const size_t kCrerEarnedOff = 0x88;
const size_t kCrerCarCountOff = 0x8C;
const size_t kCrerPartCountOff = 0x90;
const size_t kCrerActiveCarOff = 0x94;
const size_t kCrerPartsOff = 0x98;
const size_t kCrerSlotsOff = 0xE8;
const size_t kSlotSize = 0x300;
const size_t kCrerRankOff = 0xCE8;
const size_t kSlotFlagsOff = 0x04;
const size_t kSlotTuningOff = 0x08;
const size_t kTuningCondOff = 0x48;

const uint32_t kExtMagic = 0x47415258u;  // "GARX"
const uint32_t kExtVersion = 1u;

#ifndef EOD_NATIVE_SAVE_HOST_ONLY
constexpr uint32_t kSections = 0x004B2620u;
constexpr uint32_t kSectionCount = 0x003DC870u;
constexpr uint32_t kSectionStride = 0x14u;
constexpr uint32_t kSaveMaxSections = (0x90u - 0x18u) / 0xCu;
#endif

std::string g_user_data_root_override;
std::string g_load_problem;
bool g_unread = false;  // a save is there that the game could not read: it must not be written over

inline void log_save(const char *msg) {
#ifndef EOD_NATIVE_SAVE_HOST_ONLY
    LOG(LOG_CORE, "%s", msg);
#else
    std::fprintf(stderr, "%s\n", msg);
#endif
}

int32_t rd_i32(const std::vector<uint8_t> &buf, size_t off) {
    int32_t v = 0;
    if (off + 4 <= buf.size()) std::memcpy(&v, buf.data() + off, 4);
    return v;
}

uint32_t rd_u32(const std::vector<uint8_t> &buf, size_t off) {
    uint32_t v = 0;
    if (off + 4 <= buf.size()) std::memcpy(&v, buf.data() + off, 4);
    return v;
}

float rd_f32(const std::vector<uint8_t> &buf, size_t off) {
    float v = 0.0f;
    if (off + 4 <= buf.size()) std::memcpy(&v, buf.data() + off, 4);
    return v;
}

void wr_i32(std::vector<uint8_t> &buf, size_t off, int32_t v) {
    if (off + 4 <= buf.size()) std::memcpy(buf.data() + off, &v, 4);
}

void wr_u32(std::vector<uint8_t> &buf, size_t off, uint32_t v) {
    if (off + 4 <= buf.size()) std::memcpy(buf.data() + off, &v, 4);
}

void wr_f32(std::vector<uint8_t> &buf, size_t off, float v) {
    if (off + 4 <= buf.size()) std::memcpy(buf.data() + off, &v, 4);
}

std::string lower_ascii(std::string s) {
    for (char &c : s) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return s;
}

bool parse_number(const std::string &s, double &v) {
    if (s.empty()) return false;
    char *end = nullptr;
    v = std::strtod(s.c_str(), &end);
    return end && *end == '\0' && std::isfinite(v);
}

SaveSection *find_section(ProfileData &p, uint32_t tag) {
    for (SaveSection &s : p.sections) {
        if (s.tag == tag) return &s;
    }
    return nullptr;
}

std::string make_timestamp() {
    const std::time_t now = std::time(nullptr);
    std::tm tm_utc{};
#if defined(_WIN32)
    gmtime_s(&tm_utc, &now);
#else
    gmtime_r(&now, &tm_utc);
#endif
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%04d%02d%02d_%02d%02d%02d",
                  tm_utc.tm_year + 1900, tm_utc.tm_mon + 1, tm_utc.tm_mday,
                  tm_utc.tm_hour, tm_utc.tm_min, tm_utc.tm_sec);
    return buf;
}

bool read_all_bytes(const std::string &path, std::vector<uint8_t> &out, std::string &err) {
    FILE *f = host_fopen(path.c_str(), "rb");
    if (!f) {
        err = "cannot open " + path;
        return false;
    }
    if (std::fseek(f, 0, SEEK_END) != 0) {
        std::fclose(f);
        err = "cannot seek " + path;
        return false;
    }
    const long sz = std::ftell(f);
    if (sz < 0 || sz > (32L << 20)) {
        std::fclose(f);
        err = "unexpected file size for " + path;
        return false;
    }
    std::fseek(f, 0, SEEK_SET);
    out.resize(static_cast<size_t>(sz));
    const size_t got = sz > 0 ? std::fread(out.data(), 1, static_cast<size_t>(sz), f) : 0;
    std::fclose(f);
    if (got != out.size()) {
        err = "short read on " + path;
        return false;
    }
    return true;
}

bool write_atomic_bytes(const std::string &path, const void *data, size_t size, std::string &err) {
    const fs::path target = host_path(path);
    std::error_code ec;
    if (target.has_parent_path()) {
        fs::create_directories(target.parent_path(), ec);
        if (ec) {
            err = "cannot create directory for " + path;
            return false;
        }
    }
    const std::string tmp_path = path + ".tmp";
    FILE *f = host_fopen(tmp_path.c_str(), "wb");
    if (!f) {
        err = "cannot write " + tmp_path;
        return false;
    }
    bool ok = (size == 0) || (std::fwrite(data, 1, size, f) == size);
    if (std::fflush(f) != 0) ok = false;
#if defined(_WIN32)
    if (_commit(_fileno(f)) != 0) ok = false;
#else
    if (fsync(fileno(f)) != 0) ok = false;  // on the disk before it replaces the old one: a power cut leaves one whole save
#endif
    if (std::fclose(f) != 0) ok = false;
    if (!ok) {
        fs::remove(host_path(tmp_path), ec);
        err = "failed writing " + tmp_path;
        return false;
    }
    // Never delete the target to make room: if the second try failed too, both the old and the new save would be gone.
    // A virus scanner can hold the old file for a moment on Windows, so try a few times.
    for (int tries = 0; tries < 10; ++tries) {
        fs::rename(host_path(tmp_path), target, ec);
        if (!ec) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    if (ec) {
        std::error_code rm_ec;
        fs::remove(host_path(tmp_path), rm_ec);
        err = "cannot rename " + tmp_path + " to " + path;
        return false;
    }
    return true;
}

bool quarantine_corrupt_file(const std::string &path, std::string &quarantine_path) {
    const std::string ts = make_timestamp();
    std::error_code ec;
    for (int i = 0; i < 100; ++i) {
        const std::string suffix = (i == 0) ? ts : (ts + "_" + std::to_string(i));
        const std::string cand = path + ".corrupt." + suffix + ".bak";
        if (!fs::exists(host_path(cand), ec)) {
            ec.clear();
            fs::rename(host_path(path), host_path(cand), ec);
            if (!ec) {
                quarantine_path = cand;
                return true;
            }
            return false;
        }
    }
    return false;
}

std::string json_scalar_to_string(const Json &v) {
    if (v.is_string()) return v.get<std::string>();
    if (v.is_boolean()) return v.get<bool>() ? "yes" : "no";
    if (v.is_number_integer()) return std::to_string(v.get<int64_t>());
    if (v.is_number_unsigned()) return std::to_string(v.get<uint64_t>());
    if (v.is_number_float()) {
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%f", v.get<double>());
        return buf;
    }
    return {};
}

void apply_option_value(std::vector<uint8_t> &opts, size_t rec_off, const std::string &text_in) {
    const int32_t type = rd_i32(opts, rec_off);
    std::string text = text_in;
    const std::string l = lower_ascii(text_in);
    double v = 0.0;
    const bool yes = (l == "yes" || l == "true" || l == "on");
    const bool no = (l == "no" || l == "false" || l == "off");

    switch (type) {
    case 1:  // yes/no
        if (!yes && !no && !(parse_number(text, v) && (v == 0.0 || v == 1.0))) return;
        if (yes || no) v = yes ? 1.0 : 0.0;
        text = v != 0.0 ? "yes" : "no";
        break;
    case 2:  // integer
        if (!parse_number(text, v) || v != static_cast<double>(static_cast<int32_t>(v))) return;
        text = std::to_string(static_cast<int32_t>(v));
        break;
    case 4: {  // decimal
        if (!parse_number(text, v)) return;
        char b[32];
        std::snprintf(b, sizeof(b), "%f", static_cast<double>(static_cast<float>(v)));
        text = b;
        break;
    }
    case 3:  // text (bindings)
        v = 0.0;
        break;
    default:
        if (yes || no) {
            v = yes ? 1.0 : 0.0;
            text = yes ? "yes" : "no";
        } else if (!parse_number(text, v)) {
            v = 0.0;
        }
        break;
    }
    if (text.size() > 15) text.resize(15);
    const float fv = static_cast<float>(v);
    wr_i32(opts, rec_off + 8, fv != 0.0f ? 1 : 0);
    wr_i32(opts, rec_off + 12, static_cast<int32_t>(fv));
    wr_f32(opts, rec_off + 16, fv);
    std::memset(opts.data() + rec_off + 20, 0, 16);
    std::memcpy(opts.data() + rec_off + 20, text.data(), text.size());
}

void decode_ext_struct(const eod::CDBGarageExtSave &ext, ExtendedGarageData &out) {
    out = ExtendedGarageData{};
    out.active_car_idx = ext.active_car_idx;
    const uint32_t count = std::min<uint32_t>(ext.extended_count, 12u);
    out.raw_parts.resize(sizeof(ext.ext_parts));
    std::memcpy(out.raw_parts.data(), ext.ext_parts, sizeof(ext.ext_parts));
    for (uint32_t i = 0; i < count; ++i) {
        const eod::CDBGarageSlot &s = ext.ext_cars[i];
        ExtendedGarageEntry e;
        e.slot = static_cast<int>(4u + i);
        e.vehicle_id = s.vehicle_id;
        e.flags = s.flags;
        e.condition = s.tuning.condition;
        e.power_mult = s.tuning.power_mult;
        e.torque_mult = s.tuning.torque_mult;
        e.redline_mult = s.tuning.redline_mult;
        e.f_grip_mult = s.tuning.f_grip_mult;
        e.r_grip_mult = s.tuning.r_grip_mult;
        e.brake_mult = s.tuning.brake_mult;
        e.damage_mult = s.tuning.damage_mult;
        e.raw_slot.resize(sizeof(eod::CDBGarageSlot));
        std::memcpy(e.raw_slot.data(), &s, sizeof(eod::CDBGarageSlot));
        out.slots.push_back(std::move(e));
    }
}

#ifndef EOD_NATIVE_SAVE_HOST_ONLY
void encode_ext_struct(const ExtendedGarageData &in, eod::CDBGarageExtSave &ext) {
    std::memset(&ext, 0, sizeof(ext));
    ext.magic = kExtMagic;
    ext.version = kExtVersion;
    ext.active_car_idx = in.active_car_idx;
    if (!in.raw_parts.empty()) {
        const size_t n = std::min(in.raw_parts.size(), sizeof(ext.ext_parts));
        std::memcpy(ext.ext_parts, in.raw_parts.data(), n);
    }
    uint32_t count = 0;
    for (const ExtendedGarageEntry &e : in.slots) {
        if (e.slot < 4 || e.slot >= 16) continue;
        const size_t idx = static_cast<size_t>(e.slot - 4);
        eod::CDBGarageSlot &dst = ext.ext_cars[idx];
        if (e.raw_slot.size() == sizeof(eod::CDBGarageSlot)) {
            std::memcpy(&dst, e.raw_slot.data(), sizeof(eod::CDBGarageSlot));
        } else {
            std::memset(&dst, 0, sizeof(dst));
            dst.tuning.active = 1.0f;
            dst.tuning.unk_3C = 1.0f;
            dst.tuning.unk_40 = 1.0f;
            dst.tuning.unk_44 = 1.0f;
        }
        if (eod::DamageIsBlank(dst.damage.vertex_deformation))
            eod::DamageReset(reinterpret_cast<uint8_t *>(&dst.damage));
        dst.vehicle_id = e.vehicle_id;
        dst.flags = e.flags;
        dst.tuning.condition = e.condition;
        dst.tuning.power_mult = e.power_mult;
        dst.tuning.torque_mult = e.torque_mult;
        dst.tuning.redline_mult = e.redline_mult;
        dst.tuning.f_grip_mult = e.f_grip_mult;
        dst.tuning.r_grip_mult = e.r_grip_mult;
        dst.tuning.brake_mult = e.brake_mult;
        dst.tuning.damage_mult = e.damage_mult;
        if (idx + 1 > count) count = static_cast<uint32_t>(idx + 1);
    }
    ext.extended_count = count;
}

void section_callback(uint32_t fn, uint32_t phase) {
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = phase;
    g_ee.r[31].ud[0] = 0;
    ee_call(fn);
    g_ee = saved;
}
#endif

}  // namespace

void set_user_data_root_override(const std::string &utf8_root) {
    g_user_data_root_override = utf8_root;
}

std::string user_data_root() {
    if (!g_user_data_root_override.empty()) return g_user_data_root_override;
    if (const char *env = std::getenv("EOD_USER_DATA_DIR"); env && *env) return env;
#if defined(_WIN32)
    if (const char *local_app = std::getenv("LOCALAPPDATA"); local_app && *local_app) {
        return host_path_utf8(host_path(local_app) / "EveOfDestruction");
    }
#elif defined(__APPLE__)
    if (const char *home = std::getenv("HOME"); home && *home) {
        return host_path_utf8(host_path(home) / "Library" / "Application Support" / "EveOfDestruction");
    }
#else
    if (const char *xdg = std::getenv("XDG_DATA_HOME"); xdg && *xdg) {
        return host_path_utf8(host_path(xdg) / "EveOfDestruction");
    }
    if (const char *home = std::getenv("HOME"); home && *home) {
        return host_path_utf8(host_path(home) / ".local" / "share" / "EveOfDestruction");
    }
#endif
    std::error_code ec;
    return host_path_utf8(fs::current_path(ec));
}

std::string profile_path() {
    return host_path_utf8(host_path(user_data_root()) / "saves" / "profile.json");
}

std::string legacy_save_path() {
#ifndef EOD_NATIVE_SAVE_HOST_ONLY
    const std::string port0 = mc_port_dir(0);
    if (port0.empty()) return {};
    return port0 + "/" + kLegacySaveName + "/" + kLegacySaveName;
#else
    return {};
#endif
}

std::string tag_to_fourcc(uint32_t tag) {
    char s[5] = {
        static_cast<char>((tag >> 24) & 0xFFu),
        static_cast<char>((tag >> 16) & 0xFFu),
        static_cast<char>((tag >> 8) & 0xFFu),
        static_cast<char>(tag & 0xFFu),
        '\0',
    };
    return std::string(s, 4);
}

uint32_t fourcc_to_tag(const std::string &fourcc) {
    if (fourcc.size() != 4) return 0;
    return (static_cast<uint32_t>(static_cast<uint8_t>(fourcc[0])) << 24) |
           (static_cast<uint32_t>(static_cast<uint8_t>(fourcc[1])) << 16) |
           (static_cast<uint32_t>(static_cast<uint8_t>(fourcc[2])) << 8) |
           static_cast<uint32_t>(static_cast<uint8_t>(fourcc[3]));
}

std::string base64_encode(const uint8_t *data, size_t len) {
    static const char kTable[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    if (!data || len == 0) return {};
    std::string out;
    out.reserve(((len + 2) / 3) * 4);
    for (size_t i = 0; i < len; i += 3) {
        const uint32_t a = data[i];
        const uint32_t b = (i + 1 < len) ? data[i + 1] : 0;
        const uint32_t c = (i + 2 < len) ? data[i + 2] : 0;
        const uint32_t triple = (a << 16) | (b << 8) | c;
        out.push_back(kTable[(triple >> 18) & 0x3Fu]);
        out.push_back(kTable[(triple >> 12) & 0x3Fu]);
        out.push_back((i + 1 < len) ? kTable[(triple >> 6) & 0x3Fu] : '=');
        out.push_back((i + 2 < len) ? kTable[triple & 0x3Fu] : '=');
    }
    return out;
}

bool base64_decode(const std::string &b64, std::vector<uint8_t> &out) {
    out.clear();
    if (b64.empty()) return true;
    auto val = [](unsigned char c) -> int {
        if (c >= 'A' && c <= 'Z') return c - 'A';
        if (c >= 'a' && c <= 'z') return c - 'a' + 26;
        if (c >= '0' && c <= '9') return c - '0' + 52;
        if (c == '+') return 62;
        if (c == '/') return 63;
        return -1;
    };
    std::string clean;
    clean.reserve(b64.size());
    for (unsigned char c : b64) {
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;
        clean.push_back(static_cast<char>(c));
    }
    if (clean.empty()) return true;
    if ((clean.size() & 3u) != 0) return false;
    out.reserve((clean.size() / 4) * 3);
    for (size_t i = 0; i < clean.size(); i += 4) {
        const char c0 = clean[i], c1 = clean[i + 1], c2 = clean[i + 2], c3 = clean[i + 3];
        const int v0 = val(static_cast<unsigned char>(c0));
        const int v1 = val(static_cast<unsigned char>(c1));
        if (v0 < 0 || v1 < 0) return false;
        const bool p2 = (c2 == '=');
        const bool p3 = (c3 == '=');
        if (p2 && !p3) return false;
        if ((p2 || p3) && i + 4 != clean.size()) return false;
        const int v2 = p2 ? 0 : val(static_cast<unsigned char>(c2));
        const int v3 = p3 ? 0 : val(static_cast<unsigned char>(c3));
        if (v2 < 0 || v3 < 0) return false;
        const uint32_t triple = (static_cast<uint32_t>(v0) << 18) |
                                (static_cast<uint32_t>(v1) << 12) |
                                (static_cast<uint32_t>(v2) << 6) |
                                static_cast<uint32_t>(v3);
        out.push_back(static_cast<uint8_t>((triple >> 16) & 0xFFu));
        if (!p2) out.push_back(static_cast<uint8_t>((triple >> 8) & 0xFFu));
        if (!p3) out.push_back(static_cast<uint8_t>(triple & 0xFFu));
    }
    return true;
}

void extract_human_fields(ProfileData &profile) {
    profile.has_career = false;
    profile.has_reputation = false;
    profile.garage_slots.clear();
    profile.options.clear();
    profile.player_name.clear();

    if (const SaveSection *idnt = find_section(profile, kTagIdnt); idnt && idnt->data.size() >= 22) {
        char name[19] = {};
        std::memcpy(name, idnt->data.data() + 4, 18);
        profile.player_name = name;
    }

    if (const SaveSection *rep = find_section(profile, kTagRep0); rep && rep->data.size() >= 12) {
        profile.has_reputation = true;
        profile.rep_a = rd_i32(rep->data, 0);
        profile.rep_b = rd_i32(rep->data, 4);
        profile.rep_points = rd_i32(rep->data, 8);
    }

    if (const SaveSection *crer = find_section(profile, kTagCrer); crer && crer->data.size() >= kCrerSize) {
        profile.has_career = true;
        profile.money = rd_i32(crer->data, kCrerMoneyOff);
        profile.total_earned = rd_u32(crer->data, kCrerEarnedOff);
        profile.active_car_idx = rd_u32(crer->data, kCrerActiveCarOff);
        profile.rank = rd_i32(crer->data, kCrerRankOff);
        const uint32_t car_count = std::min<uint32_t>(rd_u32(crer->data, kCrerCarCountOff), 4u);
        for (uint32_t s = 0; s < car_count; ++s) {
            const size_t so = kCrerSlotsOff + s * kSlotSize;
            GarageSlotSummary gs;
            gs.slot = static_cast<int>(s);
            gs.vehicle_id = rd_u32(crer->data, so);
            gs.flags = rd_u32(crer->data, so + kSlotFlagsOff);
            gs.condition = rd_f32(crer->data, so + kSlotTuningOff + kTuningCondOff);
            const int display_id = gs.vehicle_id < 200u ? static_cast<int>(800u + gs.vehicle_id) : static_cast<int>(gs.vehicle_id);
            gs.label = eodsave_vehicle_label(display_id);
            profile.garage_slots.push_back(std::move(gs));
        }
    }

    if (const SaveSection *opts = find_section(profile, kTagOpt); opts && opts->data.size() >= 8) {
        const size_t count = static_cast<size_t>(rd_u32(opts->data, 4));
        if (count <= (opts->data.size() - 8) / kOptRecordSize) {
            for (size_t i = 0; i < count; ++i) {
                const size_t r = 8 + i * kOptRecordSize;
                char text[17] = {}, name[21] = {};
                std::memcpy(text, opts->data.data() + r + 20, 16);
                std::memcpy(name, opts->data.data() + r + 36, 20);
                if (name[0] != '\0') {
                    profile.options.push_back({name, text});
                }
            }
        }
    }
}

void apply_human_overrides(ProfileData &profile) {
    if (SaveSection *idnt = find_section(profile, kTagIdnt);
        idnt && idnt->data.size() >= 22 && !profile.player_name.empty()) {
        std::memset(idnt->data.data() + 4, 0, 18);  // preserve player2 starting at +22
        const size_t n = std::min<size_t>(profile.player_name.size(), 17u);
        std::memcpy(idnt->data.data() + 4, profile.player_name.data(), n);
    }

    if (SaveSection *rep = find_section(profile, kTagRep0);
        rep && rep->data.size() >= 12 && profile.has_reputation) {
        wr_i32(rep->data, 0, profile.rep_a);
        wr_i32(rep->data, 4, profile.rep_b);
        wr_i32(rep->data, 8, profile.rep_points);
    }

    if (SaveSection *crer = find_section(profile, kTagCrer);
        crer && crer->data.size() >= kCrerSize && profile.has_career) {
        wr_i32(crer->data, kCrerMoneyOff, profile.money);
        wr_u32(crer->data, kCrerEarnedOff, profile.total_earned);
        wr_u32(crer->data, kCrerActiveCarOff, profile.active_car_idx);
        wr_i32(crer->data, kCrerRankOff, profile.rank);

        uint32_t car_count = std::min<uint32_t>(rd_u32(crer->data, kCrerCarCountOff), 4u);
        const uint32_t part_count = std::min<uint32_t>(rd_u32(crer->data, kCrerPartCountOff), 20u);

        // Apply slot edits atomically (track old->new vehicle id remap for installed parts).
        std::vector<std::pair<uint32_t, uint32_t>> id_remaps;
        for (const GarageSlotSummary &gs : profile.garage_slots) {
            if (gs.slot < 0 || gs.slot >= 4) continue;
            const size_t so = kCrerSlotsOff + static_cast<size_t>(gs.slot) * kSlotSize;
            const uint32_t old_id = rd_u32(crer->data, so);
            const uint32_t new_id = (gs.vehicle_id >= 800u && gs.vehicle_id <= 929u)
                                        ? (gs.vehicle_id - 800u)
                                        : gs.vehicle_id;
            if (old_id != new_id && static_cast<uint32_t>(gs.slot) < car_count) {
                id_remaps.push_back({old_id, new_id});
            }
            wr_u32(crer->data, so, new_id);
            wr_u32(crer->data, so + kSlotFlagsOff, gs.flags);
            wr_f32(crer->data, so + kSlotTuningOff + kTuningCondOff, gs.condition);
            if (static_cast<uint32_t>(gs.slot) + 1u > car_count) {
                car_count = static_cast<uint32_t>(gs.slot) + 1u;
            }
        }
        // Saves written before career_save_now skipped blank live records hold all-zero dents: repair them.
        for (uint32_t i = 0; i < car_count; ++i) {
            uint8_t *damage = crer->data.data() + kCrerSlotsOff + i * kSlotSize + offsetof(eod::CDBGarageSlot, damage);
            if (eod::DamageIsBlank(damage)) eod::DamageReset(damage);
        }
        if (!id_remaps.empty()) {
            for (uint32_t i = 0; i < part_count; ++i) {
                const size_t eo = kCrerPartsOff + i * 4u;
                if (eo + 4u > kCrerSlotsOff) break;
                const uint8_t cur_car = crer->data[eo + 1];
                for (const auto &rm : id_remaps) {
                    if (cur_car == static_cast<uint8_t>(rm.first)) {
                        crer->data[eo + 1] = static_cast<uint8_t>(rm.second);
                        break;
                    }
                }
            }
        }
        wr_u32(crer->data, kCrerCarCountOff, car_count);
    }

    if (SaveSection *opts = find_section(profile, kTagOpt);
        opts && opts->data.size() >= 8 && !profile.options.empty()) {
        std::unordered_map<std::string, std::string> edit_map;
        edit_map.reserve(profile.options.size());
        for (const OptionEdit &o : profile.options) {
            if (!o.name.empty()) edit_map[o.name] = o.value;
        }
        const size_t count = static_cast<size_t>(rd_u32(opts->data, 4));
        if (count <= (opts->data.size() - 8) / kOptRecordSize) {
            for (size_t i = 0; i < count; ++i) {
                const size_t r = 8 + i * kOptRecordSize;
                char name[21] = {};
                std::memcpy(name, opts->data.data() + r + 36, 20);
                auto it = edit_map.find(name);
                if (it != edit_map.end()) {
                    apply_option_value(opts->data, r, it->second);
                }
            }
        }
    }
}

std::string serialize_json(const ProfileData &profile, std::string &err) {
    err.clear();
    Json root;
    root["schema_version"] = kSchemaVersion;

    Json career;
    career["money"] = profile.money;
    career["total_earned"] = profile.total_earned;
    career["rank"] = profile.rank;
    career["active_car_idx"] = profile.active_car_idx;
    career["reputation"] = {
        {"a", profile.rep_a},
        {"b", profile.rep_b},
        {"points", profile.rep_points},
        {"total", EodSave::reputation_total(profile.rep_a, profile.rep_b, profile.rep_points)},
    };
    career["player_name"] = profile.player_name;

    Json gslots = Json::array();
    for (const GarageSlotSummary &gs : profile.garage_slots) {
        gslots.push_back({
            {"slot", gs.slot},
            {"vehicle_id", gs.vehicle_id},
            {"flags", gs.flags},
            {"condition", gs.condition},
            {"label", gs.label},
        });
    }
    career["garage_slots"] = std::move(gslots);
    if (!profile.paint_bindings_json.empty()) {
        auto bindings=Json::parse(profile.paint_bindings_json,nullptr,false);
        if (bindings.is_object()) career["paint_bindings"]=std::move(bindings);
    }

    Json ext_obj;
    ext_obj["active_car_idx"] = profile.extended_garage.active_car_idx;
    Json ext_slots = Json::array();
    for (const ExtendedGarageEntry &e : profile.extended_garage.slots) {
        Json item = {
            {"slot", e.slot},
            {"vehicle_id", e.vehicle_id},
            {"flags", e.flags},
            {"condition", e.condition},
            {"power_mult", e.power_mult},
            {"torque_mult", e.torque_mult},
            {"redline_mult", e.redline_mult},
            {"f_grip_mult", e.f_grip_mult},
            {"r_grip_mult", e.r_grip_mult},
            {"brake_mult", e.brake_mult},
            {"damage_mult", e.damage_mult},
        };
        if (!e.raw_slot.empty()) {
            item["raw_b64"] = base64_encode(e.raw_slot.data(), e.raw_slot.size());
        }
        ext_slots.push_back(std::move(item));
    }
    ext_obj["slots"] = std::move(ext_slots);
    if (!profile.extended_garage.raw_parts.empty()) {
        ext_obj["parts_b64"] = base64_encode(profile.extended_garage.raw_parts.data(),
                                             profile.extended_garage.raw_parts.size());
    }
    career["extended_garage"] = std::move(ext_obj);
    root["career"] = std::move(career);

    Json options = Json::object();
    for (const OptionEdit &o : profile.options) {
        if (!o.name.empty()) options[o.name] = o.value;
    }
    root["options"] = std::move(options);

    Json raw_sections = Json::object();
    Json section_versions = Json::object();
    for (const SaveSection &s : profile.sections) {
        if (s.tag == kTagPant) continue;  // Retired PS2 256x256 paint atlas
        const std::string fourcc = tag_to_fourcc(s.tag);
        raw_sections[fourcc] = base64_encode(s.data.data(), s.data.size());
        section_versions[fourcc] = s.version;
    }
    root["raw_sections"] = std::move(raw_sections);
    root["section_versions"] = std::move(section_versions);

    try {
        return root.dump(2) + "\n";
    } catch (const std::exception &ex) {
        err = ex.what();
        return {};
    }
}

bool deserialize_json(const std::string &json_text, ProfileData &out, std::string &err) {
    out = ProfileData{};
    err.clear();
    Json root;
    try {
        root = Json::parse(json_text);
    } catch (const std::exception &ex) {
        err = std::string("JSON parse error: ") + ex.what();
        return false;
    }
    if (!root.is_object()) {
        err = "profile.json root must be a JSON object";
        return false;
    }
    out.schema_version = root.value("schema_version", kSchemaVersion);
    if (out.schema_version != kSchemaVersion) {
        err = "unsupported schema_version: " + std::to_string(out.schema_version);
        return false;
    }

    // Parse raw_sections first (always skip Pant if someone manually injected it).
    Json sec_vers = Json::object();
    if (root.contains("section_versions") && root["section_versions"].is_object()) {
        sec_vers = root["section_versions"];
    }
    if (root.contains("raw_sections")) {
        if (!root["raw_sections"].is_object()) {
            err = "raw_sections must be a JSON object";
            return false;
        }
        for (auto it = root["raw_sections"].begin(); it != root["raw_sections"].end(); ++it) {
            const std::string key = it.key();
            if (key.size() != 4) {
                err = "invalid section tag: " + key;
                return false;
            }
            const uint32_t tag = fourcc_to_tag(key);
            if (tag == kTagPant) continue;
            if (!it.value().is_string()) {
                err = "section " + key + " must be a base64 string";
                return false;
            }
            std::vector<uint8_t> bytes;
            if (!base64_decode(it.value().get<std::string>(), bytes)) {
                err = "invalid base64 in section " + key;
                return false;
            }
            SaveSection sec;
            sec.tag = tag;
            sec.version = sec_vers.value(key, 0u);
            sec.data = std::move(bytes);
            out.sections.push_back(std::move(sec));
        }
    }

    // Baseline human fields from raw_sections, then overlay top-level human-edited fields.
    extract_human_fields(out);

    if (root.contains("career") && root["career"].is_object()) {
        const Json &c = root["career"];
        if (c.contains("money") && c["money"].is_number()) {
            out.has_career = true;
            out.money = c["money"].get<int32_t>();
        }
        if (c.contains("total_earned") && c["total_earned"].is_number()) {
            out.has_career = true;
            out.total_earned = c["total_earned"].get<uint32_t>();
        }
        if (c.contains("rank") && c["rank"].is_number()) {
            out.has_career = true;
            out.rank = c["rank"].get<int32_t>();
        }
        if (c.contains("active_car_idx") && c["active_car_idx"].is_number()) {
            out.has_career = true;
            out.active_car_idx = c["active_car_idx"].get<uint32_t>();
        }
        if (c.contains("reputation") && c["reputation"].is_object()) {
            const Json &r = c["reputation"];
            out.has_reputation = true;
            if (r.contains("a") && r["a"].is_number()) out.rep_a = r["a"].get<int32_t>();
            if (r.contains("b") && r["b"].is_number()) out.rep_b = r["b"].get<int32_t>();
            if (r.contains("points") && r["points"].is_number()) out.rep_points = r["points"].get<int32_t>();
        }
        if (c.contains("player_name") && c["player_name"].is_string()) {
            out.player_name = c["player_name"].get<std::string>();
        }
        if (c.contains("paint_bindings") && c["paint_bindings"].is_object())
            out.paint_bindings_json=c["paint_bindings"].dump();
        if (c.contains("garage_slots") && c["garage_slots"].is_array()) {
            out.has_career = true;
            out.garage_slots.clear();
            for (const Json &item : c["garage_slots"]) {
                if (!item.is_object()) continue;
                GarageSlotSummary gs;
                gs.slot = item.value("slot", static_cast<int>(out.garage_slots.size()));
                gs.vehicle_id = item.value("vehicle_id", 0u);
                gs.flags = item.value("flags", 0u);
                gs.condition = item.value("condition", 1.0f);
                gs.label = item.value("label", std::string());
                out.garage_slots.push_back(std::move(gs));
            }
        }
        if (c.contains("extended_garage")) {
            const Json &eg = c["extended_garage"];
            auto parse_ext_array = [&](const Json &arr) {
                out.extended_garage.slots.clear();
                for (const Json &item : arr) {
                    if (!item.is_object()) continue;
                    ExtendedGarageEntry e;
                    e.slot = item.value("slot", static_cast<int>(4 + out.extended_garage.slots.size()));
                    e.vehicle_id = item.value("vehicle_id", 0u);
                    e.flags = item.value("flags", 0u);
                    e.condition = item.value("condition", 1.0f);
                    e.power_mult = item.value("power_mult", 1.0f);
                    e.torque_mult = item.value("torque_mult", 1.0f);
                    e.redline_mult = item.value("redline_mult", 1.0f);
                    e.f_grip_mult = item.value("f_grip_mult", 1.0f);
                    e.r_grip_mult = item.value("r_grip_mult", 1.0f);
                    e.brake_mult = item.value("brake_mult", 1.0f);
                    e.damage_mult = item.value("damage_mult", 1.0f);
                    if (item.contains("raw_b64") && item["raw_b64"].is_string()) {
                        std::vector<uint8_t> raw;
                        if (base64_decode(item["raw_b64"].get<std::string>(), raw)) {
                            e.raw_slot = std::move(raw);
                        }
                    }
                    out.extended_garage.slots.push_back(std::move(e));
                }
            };
            if (eg.is_object()) {
                out.extended_garage.active_car_idx = eg.value("active_car_idx", 0u);
                if (eg.contains("slots") && eg["slots"].is_array()) {
                    parse_ext_array(eg["slots"]);
                }
                if (eg.contains("parts_b64") && eg["parts_b64"].is_string()) {
                    std::vector<uint8_t> parts;
                    if (base64_decode(eg["parts_b64"].get<std::string>(), parts)) {
                        out.extended_garage.raw_parts = std::move(parts);
                    }
                }
            } else if (eg.is_array()) {
                parse_ext_array(eg);
            }
        }
    }

    if (root.contains("options") && root["options"].is_object()) {
        out.options.clear();
        for (auto it = root["options"].begin(); it != root["options"].end(); ++it) {
            out.options.push_back({it.key(), json_scalar_to_string(it.value())});
        }
    }

    return true;
}

bool write_profile_file(const std::string &path, const ProfileData &profile, std::string &err) {
    if (online_career::is_active()) {
        std::error_code ec1, ec2;
        fs::path target = fs::weakly_canonical(host_path(path), ec1);
        if (ec1) target = fs::absolute(host_path(path), ec1).lexically_normal();
        else target = target.lexically_normal();
        fs::path saves_root = fs::weakly_canonical(host_path(user_data_root()) / "saves", ec2);
        if (ec2) saves_root = fs::absolute(host_path(user_data_root()) / "saves", ec2).lexically_normal();
        else saves_root = saves_root.lexically_normal();

        const std::string t_str = host_path_utf8(target);
        std::string s_str = host_path_utf8(saves_root);
        while (s_str.size() > 1 && (s_str.back() == '/' || s_str.back() == '\\')) {
            s_str.pop_back();
        }
        if (!s_str.empty() &&
            (t_str == s_str ||
             (t_str.size() > s_str.size() && t_str.rfind(s_str, 0) == 0 &&
              (t_str[s_str.size()] == '/' || t_str[s_str.size()] == '\\')))) {
            err = "Offline save writes blocked while Online Career is active.";
            return false;
        }
    }
    const std::string text = serialize_json(profile, err);
    if (text.empty()) return false;
    return write_atomic_bytes(path, text.data(), text.size(), err);
}

bool read_profile_file(const std::string &path, ProfileData &out, bool &quarantined,
                       std::string &quarantine_path, std::string &err) {
    quarantined = false;
    quarantine_path.clear();
    err.clear();
    std::vector<uint8_t> raw;
    if (!read_all_bytes(path, raw, err)) return false;
    const std::string text(reinterpret_cast<const char *>(raw.data()), raw.size());
    if (!deserialize_json(text, out, err)) {
        if (quarantine_corrupt_file(path, quarantine_path)) {
            quarantined = true;
            log_save("[SAVE] quarantined corrupt profile.json");
        }
        return false;
    }
    return true;
}

bool import_legacy_hscm(const std::string &hscm_path, ProfileData &out, std::string &err) {
    out = ProfileData{};
    err.clear();
    std::vector<uint8_t> raw;
    if (!read_all_bytes(hscm_path, raw, err)) return false;
    if (raw.size() < kSaveHeaderSize) {
        err = "legacy save too small";
        return false;
    }
    const uint32_t magic = rd_u32(raw, 0x00);
    const uint32_t ver = rd_u32(raw, 0x04);
    const uint32_t hdr = rd_u32(raw, 0x08);
    const uint32_t pay = rd_u32(raw, 0x0C);
    const uint32_t crc = rd_u32(raw, 0x10);
    const uint32_t cnt = rd_u32(raw, 0x14);
    if (magic != kSaveMagic || ver != kSaveVersion || hdr != kSaveHeaderSize ||
        pay != raw.size() - kSaveHeaderSize) {
        err = "invalid HSCM header";
        return false;
    }
    if (eodsave_checksum(raw.data() + kSaveHeaderSize, raw.size() - kSaveHeaderSize) != crc) {
        err = "HSCM checksum mismatch";
        return false;
    }
    if (cnt > 10 || 0x18 + static_cast<size_t>(cnt) * 12u > kSaveHeaderSize) {
        err = "invalid HSCM section table";
        return false;
    }
    size_t off = kSaveHeaderSize;
    for (uint32_t i = 0; i < cnt; ++i) {
        const size_t eo = 0x18 + static_cast<size_t>(i) * 12u;
        const uint32_t tag = rd_u32(raw, eo);
        const uint32_t sver = rd_u32(raw, eo + 4);
        const uint32_t ssz = rd_u32(raw, eo + 8);
        if (ssz > raw.size() - off) {
            err = "HSCM section truncated";
            return false;
        }
        if (tag != kTagPant) {
            SaveSection sec;
            sec.tag = tag;
            sec.version = sver;
            sec.data.assign(raw.begin() + static_cast<std::ptrdiff_t>(off),
                            raw.begin() + static_cast<std::ptrdiff_t>(off + ssz));
            out.sections.push_back(std::move(sec));
        }
        off += ssz;
    }
    extract_human_fields(out);
    const fs::path parent = host_path(hscm_path).parent_path();
    if (!parent.empty()) {
        import_legacy_extended_garage(host_path_utf8(parent), out.extended_garage);
    }
    return true;
}

bool import_legacy_extended_garage(const std::string &save_dir, ExtendedGarageData &out) {
    const std::string ext_path = host_path_utf8(host_path(save_dir) / "eod_garage_ext.dat");
    std::string err;
    std::vector<uint8_t> raw;
    if (!read_all_bytes(ext_path, raw, err)) return false;
    if (raw.size() != sizeof(eod::CDBGarageExtSave)) return false;
    eod::CDBGarageExtSave ext{};
    std::memcpy(&ext, raw.data(), sizeof(ext));
    if (ext.magic != kExtMagic || ext.version != kExtVersion) return false;
    decode_ext_struct(ext, out);
    return true;
}

bool load_or_migrate_profile(const std::string &profile_file, const std::string &legacy_file,
                             ProfileData &out, bool &migrated, bool &quarantined, std::string &err) {
    migrated = false;
    quarantined = false;
    err.clear();
    std::error_code ec;
    if (fs::exists(host_path(profile_file), ec) && !ec) {
        std::string qpath;
        return read_profile_file(profile_file, out, quarantined, qpath, err);
    }
    if (!legacy_file.empty() && fs::exists(host_path(legacy_file), ec) && !ec) {
        if (!import_legacy_hscm(legacy_file, out, err)) {
            return false;
        }
        std::string werr;
        if (write_profile_file(profile_file, out, werr)) {
            migrated = true;
            log_save("[SAVE] migrated legacy save to saves/profile.json");
        } else {
            err = "migrated in memory but failed writing profile.json: " + werr;
        }
        return true;
    }
    err = "no save file found";
    return false;
}

std::string take_load_problem() { return std::exchange(g_load_problem, {}); }

bool has_valid_save() {
#ifdef EOD_NATIVE_SAVE_HOST_ONLY
    return false;
#else
    const std::string ppath = profile_path();
    std::error_code ec;
    if (fs::exists(host_path(ppath), ec) && !ec) {
        std::vector<uint8_t> raw;
        std::string err;
        if (!read_all_bytes(ppath, raw, err)) return false;
        ProfileData tmp;
        const std::string text(reinterpret_cast<const char *>(raw.data()), raw.size());
        return deserialize_json(text, tmp, err);
    }
    const std::string lpath = legacy_save_path();
    if (!lpath.empty() && fs::exists(host_path(lpath), ec) && !ec) {
        ProfileData tmp;
        std::string err;
        return import_legacy_hscm(lpath, tmp, err);
    }
    return false;
#endif
}

#ifndef EOD_NATIVE_SAVE_HOST_ONLY
// Career owns only the positive garage slots. Preserve independent race,
// split-screen and online selections when restoring a Career profile.
static std::string binding_path() {
    return host_path_utf8(host_path(user_data_root())/"liveries"/"garage_bindings.json");
}
static Json read_bindings() {
    std::vector<uint8_t> bytes;
    std::string error;
    if (!read_all_bytes(binding_path(),bytes,error)) return Json::object();
    auto doc=Json::parse(bytes.begin(),bytes.end(),nullptr,false);
    if (doc.is_object() && doc.contains("bindings") && doc["bindings"].is_object()) return doc["bindings"];
    return Json::object();
}
static bool career_binding(const std::string& key) {
    auto pos=key.find(':');
    if (!pos || pos==std::string::npos || pos+1>=key.size() || key.size()-pos>3) return false;
    if (key.substr(0,pos).find_first_not_of("0123456789")!=std::string::npos ||
        key.find_first_not_of("0123456789",pos+1)!=std::string::npos) return false;
    return key.size()-pos==2 || key.substr(pos+1)<="15";
}
#endif

bool load_into_ee() {
#ifdef EOD_NATIVE_SAVE_HOST_ONLY
    return false;
#else
    if (online_career::is_active()) {
        return false;
    }
    const uint32_t count = ee_r32(kSectionCount);
    if (count == 0 || count > kSaveMaxSections) return false;

    ProfileData profile;
    bool migrated = false;
    bool quarantined = false;
    std::string err;
    if (!load_or_migrate_profile(profile_path(), legacy_save_path(), profile, migrated, quarantined, err)) {
        std::error_code ec;
        g_unread = !quarantined && fs::exists(host_path(profile_path()), ec);
        if (quarantined) g_load_problem = "It was damaged, so the game starts without it. The damaged file was kept in the saves folder.";
        else if (g_unread) g_load_problem = "The game was not allowed to read it, so it starts without it. The file will be kept.";
        if (!quarantined) {
            LOG(LOG_CORE, "[SAVE] no valid profile loaded (%s)", err.c_str());
        }
        return false;
    }

    g_unread = false;

    // Apply human-edited top-level fields onto decoded section buffers BEFORE copying to EE RAM.
    apply_human_overrides(profile);

    std::vector<uint8_t> loaded(count, 0);
    for (const SaveSection &sec : profile.sections) {
        if (sec.tag == kTagPant) continue;
        for (uint32_t i = 0; i < count; ++i) {
            const uint32_t s = kSections + i * kSectionStride;
            const uint32_t tag = ee_r32(s);
            const uint32_t data = ee_r32(s + 8);
            const uint32_t size = ee_r32(s + 12);
            const uint32_t cb = ee_r32(s + 16);
            if (tag != sec.tag) continue;
            if (sec.data.size() != size) {
                LOG(LOG_CORE, "[SAVE] section %s size mismatch (json=%zu ee=%u)",
                    tag_to_fourcc(tag).c_str(), sec.data.size(), size);
                break;
            }
            if (!data || size > EE_RAM_SIZE || data > EE_RAM_SIZE - size) break;
            if (cb) section_callback(cb, 0);
            std::memcpy(g_ram + data, sec.data.data(), size);
            if (cb) section_callback(cb, 1);
            loaded[i] = 1;
            break;
        }
    }
    for (uint32_t i = 0; i < count; ++i) {
        if (loaded[i]) continue;
        const uint32_t s = kSections + i * kSectionStride;
        const uint32_t cb = ee_r32(s + 16);
        if (cb) section_callback(cb, 2);
    }

    // Restore extended garage slots via career_upgrades companion loader using a temporary bridge file.
    if (!online_career::is_active() && !profile.extended_garage.slots.empty()) {
        eod::CDBGarageExtSave ext{};
        encode_ext_struct(profile.extended_garage, ext);
        const std::string saves_dir = host_path_utf8(host_path(profile_path()).parent_path());
        const std::string bridge_path = host_path_utf8(host_path(saves_dir) / "eod_garage_ext.dat");
        std::string werr;
        if (write_atomic_bytes(bridge_path, &ext, sizeof(ext), werr)) {
            eod::Garage_LoadExtendedSlots(saves_dir);
            std::error_code rm_ec;
            fs::remove(host_path(bridge_path), rm_ec);
        }
    }

    if (!online_career::is_active() && !profile.paint_bindings_json.empty()) {
        auto saved=Json::parse(profile.paint_bindings_json,nullptr,false);
        auto bindings=read_bindings();
        if (saved.is_object()) {
            for (auto it=bindings.begin();it!=bindings.end();) {
                if (career_binding(it.key())) it=bindings.erase(it);
                else ++it;
            }
            for (auto it=saved.begin();it!=saved.end();++it) {
                if (career_binding(it.key()) && it.value().is_object()) bindings[it.key()]=it.value();
            }
            const auto text=Json{{"schema_version",1},{"bindings",bindings}}.dump(2);
            if (!write_atomic_bytes(binding_path(),text.data(),text.size(),err))
                LOG(LOG_CORE,"[SAVE] Could not restore paint bindings: %s",err.c_str());
        }
    }
    LOG(LOG_CORE, "[SAVE] loaded profile.json (money=%d, %zu sections, migrated=%d)",
        profile.money, profile.sections.size(), migrated ? 1 : 0);
    return true;
#endif
}

bool save_from_ee() {
#ifdef EOD_NATIVE_SAVE_HOST_ONLY
    return false;
#else
    if (online_career::is_active()) {
        return false;
    }
    const uint32_t count = ee_r32(kSectionCount);
    if (count == 0 || count > kSaveMaxSections) return false;

    ProfileData profile;
    profile.schema_version = kSchemaVersion;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t s = kSections + i * kSectionStride;
        const uint32_t tag = ee_r32(s);
        const uint32_t ver = ee_r32(s + 4);
        const uint32_t data = ee_r32(s + 8);
        const uint32_t size = ee_r32(s + 12);
        const uint32_t cb = ee_r32(s + 16);
        if (tag == kTagPant) continue;  // Skip retired PS2 256x256 paint atlas
        if (!data || size > EE_RAM_SIZE || data > EE_RAM_SIZE - size) return false;
        SaveSection sec;
        sec.tag = tag;
        sec.version = ver;
        sec.data.resize(size);
        if (cb) section_callback(cb, 3);
        std::memcpy(sec.data.data(), g_ram + data, size);
        if (cb) section_callback(cb, 4);
        profile.sections.push_back(std::move(sec));
    }

    extract_human_fields(profile);

    // Capture extended garage slots (4..15) and extra parts via temporary bridge file.
    const std::string saves_dir = host_path_utf8(host_path(profile_path()).parent_path());
    std::error_code ec;
    fs::create_directories(host_path(saves_dir), ec);
    const std::string bridge_path = host_path_utf8(host_path(saves_dir) / "eod_garage_ext.dat");
    if (eod::Garage_SaveExtendedSlots(saves_dir)) {
        import_legacy_extended_garage(saves_dir, profile.extended_garage);
        std::error_code rm_ec;
        fs::remove(host_path(bridge_path), rm_ec);
    }

    std::string err;
    auto bindings=read_bindings();
    Json owned=Json::object();
    for (auto it=bindings.begin();it!=bindings.end();++it)
        if (career_binding(it.key()) && it.value().is_object()) owned[it.key()]=it.value();
    profile.paint_bindings_json=owned.dump();
    std::string kept;
    if (g_unread && fs::exists(host_path(profile_path()), ec) && !quarantine_corrupt_file(profile_path(), kept)) {
        LOG(LOG_CORE, "[SAVE] not saved: the save that is there could be neither read nor put aside");
        return false;
    }
    g_unread = false;
    if (!write_profile_file(profile_path(), profile, err)) {
        LOG(LOG_CORE, "[SAVE] failed to write profile.json: %s", err.c_str());
        return false;
    }
    LOG(LOG_CORE, "[SAVE] saved profile.json (%zu sections, money=%d, ext_cars=%zu)",
        profile.sections.size(), profile.money, profile.extended_garage.slots.size());
    return true;
#endif
}

}  // namespace native_save
