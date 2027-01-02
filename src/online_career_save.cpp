#include "online_career_save.h"

#include "../runtime/mods/mod_package.h"
#include "../tools/editor/third_party/nlohmann/json.hpp"
#include "core/host_file.h"
#include "native_save.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <sstream>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>
#pragma comment(lib, "bcrypt.lib")
#elif defined(__APPLE__)
#include <fcntl.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace online_career {
namespace {

using Json = nlohmann::json;
namespace fs = std::filesystem;

constexpr char kHexChars[] = "0123456789abcdef";

std::string bytes_to_hex(const uint8_t *data, size_t len) {
    std::string out;
    out.resize(len * 2);
    for (size_t i = 0; i < len; ++i) {
        out[i * 2]     = kHexChars[(data[i] >> 4) & 0x0Fu];
        out[i * 2 + 1] = kHexChars[data[i] & 0x0Fu];
    }
    return out;
}

bool hex_to_bytes32(std::string_view hex, std::array<uint8_t, 32> &out) noexcept {
    if (hex.size() != 64) return false;
    auto nibble = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
        if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
        return -1;
    };
    for (size_t i = 0; i < 32; ++i) {
        const int hi = nibble(hex[i * 2]);
        const int lo = nibble(hex[i * 2 + 1]);
        if (hi < 0 || lo < 0) return false;
        out[i] = static_cast<uint8_t>((hi << 4) | lo);
    }
    return true;
}

bool os_random_bytes(uint8_t *dst, size_t len, std::string &err) {
#if defined(_WIN32)
    if (BCryptGenRandom(nullptr, dst, static_cast<ULONG>(len), BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0) {
        err = "BCryptGenRandom failed";
        return false;
    }
    return true;
#elif defined(__APPLE__)
    arc4random_buf(dst, len);
    return true;
#else
    std::ifstream urandom("/dev/urandom", std::ios::binary);
    if (!urandom) {
        err = "Could not open /dev/urandom";
        return false;
    }
    urandom.read(reinterpret_cast<char *>(dst), static_cast<std::streamsize>(len));
    if (static_cast<size_t>(urandom.gcount()) != len) {
        err = "Short read from /dev/urandom";
        return false;
    }
    return true;
#endif
}

bool write_atomic_text(const std::string &path, std::string_view text, std::string &err,
                       bool mode_0600 = false) {
    err.clear();
    std::error_code ec;
    const fs::path dst = host_path(path);
    if (dst.has_parent_path()) {
        fs::create_directories(dst.parent_path(), ec);
        if (ec) {
            err = "Could not create directory: " + ec.message();
            return false;
        }
    }
    const fs::path tmp = dst.string() + ".tmp";
#if !defined(_WIN32)
    if (mode_0600) {
        const std::string tmp_str = tmp.string();
        const int fd = ::open(tmp_str.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0600);
        if (fd < 0) {
            err = "Could not open temporary secret file for writing";
            return false;
        }
        ::fchmod(fd, 0600);
        size_t written = 0;
        while (written < text.size()) {
            const ssize_t n = ::write(fd, text.data() + written, text.size() - written);
            if (n < 0) {
                if (errno == EINTR) continue;
                ::close(fd);
                fs::remove(tmp, ec);
                err = "Failed writing secret file";
                return false;
            }
            written += static_cast<size_t>(n);
        }
        ::fsync(fd);
        if (::close(fd) != 0) {
            fs::remove(tmp, ec);
            err = "Failed closing secret file";
            return false;
        }
    } else
#else
    (void)mode_0600;
#endif
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) {
            err = "Could not open temporary file for writing";
            return false;
        }
        out.write(text.data(), static_cast<std::streamsize>(text.size()));
        out.flush();
        if (!out) {
            err = "Failed writing file";
            return false;
        }
    }
    fs::rename(tmp, dst, ec);
    if (ec) {
        fs::remove(tmp, ec);
        err = "Atomic rename failed";
        return false;
    }
    return true;
}

bool is_path_inside_dir(const fs::path &candidate, const fs::path &dir) {
    std::error_code ec1, ec2;
    fs::path norm_cand = fs::weakly_canonical(candidate, ec1);
    if (ec1) norm_cand = fs::absolute(candidate, ec1).lexically_normal();
    else norm_cand = norm_cand.lexically_normal();

    fs::path norm_dir = fs::weakly_canonical(dir, ec2);
    if (ec2) norm_dir = fs::absolute(dir, ec2).lexically_normal();
    else norm_dir = norm_dir.lexically_normal();

    std::string c_str = host_path_utf8(norm_cand);
    std::string d_str = host_path_utf8(norm_dir);
    while (d_str.size() > 1 && (d_str.back() == '/' || d_str.back() == '\\')) {
        d_str.pop_back();
    }
    if (d_str.empty()) return false;
    if (c_str == d_str) return true;
    return c_str.size() > d_str.size() &&
           c_str.rfind(d_str, 0) == 0 &&
           (c_str[d_str.size()] == '/' || c_str[d_str.size()] == '\\');
}

bool is_valid_campaign_id(std::string_view cid) noexcept {
    if (cid.empty() || cid.size() > 128) return false;
    if (cid.find("..") != std::string_view::npos) return false;
    for (char c : cid) {
        const unsigned char uc = static_cast<unsigned char>(c);
        if (uc < 0x20 || uc == 0x7F || c == '/' || c == '\\') return false;
    }
    return true;
}

bool read_all_text(const std::string &path, std::string &out, std::string &err) {
    err.clear();
    std::ifstream in(host_path(path), std::ios::binary);
    if (!in) {
        err = "File not found";
        return false;
    }
    out.assign((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    return true;
}

Json profile_to_canonical_json(const NativeCareerProfile &p) {
    Json cars = Json::array();
    for (const auto &c : p.garage) {
        Json stages = Json::array();
        for (uint8_t st : c.upgrade_stages) stages.push_back(st);
        cars.push_back(Json{
            {"arcade_skin_id", c.arcade_skin_id},
            {"cosmetic_flags", c.cosmetic_flags},
            {"damage", c.damage},
            {"paint_sha256", bytes_to_hex(c.paint_sha256.data(), c.paint_sha256.size())},
            {"parts_mask", c.parts_mask},
            {"stable_id", c.stable_id},
            {"upgrade_stages", std::move(stages)},
            {"vehicle_id", normalize_career_vehicle_id(c.vehicle_id)},
        });
    }
    return Json{
        {"active_car_id", p.active_car_id},
        {"cash", p.cash},
        {"gamertag", p.gamertag},
        {"garage", std::move(cars)},
        {"homes_beaten", p.homes_beaten},
        {"player_id", p.player_id},
        {"rank", p.rank},
        {"rep_points", p.rep_points},
        {"save_seq", p.save_seq},
        {"save_version", p.save_version},
        {"unlocked_cosmetics_mask", p.unlocked_cosmetics_mask},
        {"unlocked_skins_mask", p.unlocked_skins_mask},
    };
}

bool profile_from_json(const Json &j, NativeCareerProfile &out, std::string &err) {
    try {
        if (!j.is_object()) {
            err = "Profile must be a JSON object";
            return false;
        }
        if (!j.contains("player_id") || !j["player_id"].is_string() ||
            !j.contains("cash") || !j["cash"].is_number_integer() ||
            !j.contains("rank") || !j["rank"].is_number_integer() ||
            !j.contains("garage") || !j["garage"].is_array()) {
            err = "Missing required profile fields";
            return false;
        }
        if (j["cash"].is_number_unsigned() &&
            j["cash"].get<uint64_t>() > static_cast<uint64_t>(std::numeric_limits<int64_t>::max())) {
            err = "Profile cash exceeds INT64_MAX";
            return false;
        }
        if (j["rank"].is_number_unsigned() &&
            j["rank"].get<uint64_t>() > static_cast<uint64_t>(std::numeric_limits<int32_t>::max())) {
            err = "Profile rank exceeds INT32_MAX";
            return false;
        }
        out = NativeCareerProfile{};
        out.player_id = j["player_id"].get<std::string>();
        out.gamertag = j.value("gamertag", std::string());
        out.save_version = j.value("save_version", kOnlineSaveVersion);
        out.save_seq = j.value("save_seq", static_cast<uint64_t>(0));
        out.cash = j["cash"].get<int64_t>();  // Signed: negative mid-Eve balances permitted.
        out.rank = j["rank"].get<int32_t>();
        out.rep_points = j.value("rep_points", 0);
        out.homes_beaten = j.value("homes_beaten", 0u);
        out.active_car_id = j.value("active_car_id", static_cast<uint64_t>(0));
        out.unlocked_cosmetics_mask = j.value("unlocked_cosmetics_mask", static_cast<uint64_t>(0));
        out.unlocked_skins_mask = j.value("unlocked_skins_mask", static_cast<uint64_t>(0));

        for (const auto &cj : j["garage"]) {
            if (!cj.is_object()) {
                err = "Garage entry must be an object";
                return false;
            }
            NativeOwnedCar car{};
            car.stable_id = cj.value("stable_id", static_cast<uint64_t>(0));
            car.vehicle_id = normalize_career_vehicle_id(cj.value("vehicle_id", 0u));
            car.parts_mask = cj.value("parts_mask", 0u);
            car.damage = cj.value("damage", 0.0f);
            car.cosmetic_flags = cj.value("cosmetic_flags", 0u);
            car.arcade_skin_id = static_cast<uint16_t>(cj.value("arcade_skin_id", 0u));
            if (cj.contains("upgrade_stages")) {
                if (!cj["upgrade_stages"].is_array()) {
                    err = "upgrade_stages must be an array";
                    return false;
                }
                const auto &arr = cj["upgrade_stages"];
                for (size_t i = 0; i < std::min<size_t>(arr.size(), 8); ++i) {
                    if (!arr[i].is_number_integer()) {
                        err = "upgrade_stages entry must be an integer";
                        return false;
                    }
                    car.upgrade_stages[i] = static_cast<uint8_t>(std::clamp(arr[i].get<int>(), 0, 255));
                }
            }
            if (cj.contains("paint_sha256")) {
                if (!cj["paint_sha256"].is_string()) {
                    err = "paint_sha256 must be a string";
                    return false;
                }
                const std::string hex = cj["paint_sha256"].get<std::string>();
                if (!hex.empty() && !hex_to_bytes32(hex, car.paint_sha256)) {
                    err = "Invalid car paint_sha256";
                    return false;
                }
            }
            out.garage.push_back(car);
        }
        return true;
    } catch (const std::exception &ex) {
        out = NativeCareerProfile{};
        err = std::string("Invalid profile JSON: ") + ex.what();
        return false;
    }
}

}  // namespace

std::string player_secret_path(const std::string &user_data_root) {
    return host_path_utf8(host_path(user_data_root) / "online_player_secret.key");
}

std::string retry_queue_dir(const std::string &user_data_root) {
    return host_path_utf8(host_path(user_data_root) / "online_save_queue");
}

std::string backup_export_dir(const std::string &user_data_root) {
    return host_path_utf8(host_path(user_data_root) / "online_save_backups");
}

std::string sanitize_filename_token(std::string_view token, std::string_view fallback) {
    std::string out;
    out.reserve(token.size());
    bool has_alnum = false;
    for (char c : token) {
        const unsigned char uc = static_cast<unsigned char>(c);
        if (std::isalnum(uc)) {
            out.push_back(c);
            has_alnum = true;
        } else if (c == '-' || c == '_') {
            out.push_back(c);
        } else {
            out.push_back('_');
        }
    }
    if (out.empty() || !has_alnum) {
        out = fallback.empty() ? std::string("campaign") : std::string(fallback);
    }
    if (out.size() > 64) out.resize(64);
    return out;
}

std::string default_backup_path(const std::string &user_data_root,
                                const std::string &campaign_id,
                                uint64_t save_seq) {
    const std::string safe_campaign = sanitize_filename_token(campaign_id, "campaign");
    const std::string filename = "online_career_" + safe_campaign + "_seq" + std::to_string(save_seq) + ".json";
    return host_path_utf8(host_path(backup_export_dir(user_data_root)) / filename);
}

bool is_valid_hex64(std::string_view s) noexcept {
    if (s.size() != 64) return false;
    for (char c : s) {
        const bool ok = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
        if (!ok) return false;
    }
    return true;
}

bool ensure_player_secret(const std::string &user_data_root, std::string &out_secret_hex, std::string &err) {
    out_secret_hex.clear();
    err.clear();
    const std::string path = player_secret_path(user_data_root);
    std::string existing;
    std::string read_err;
    if (read_all_text(path, existing, read_err)) {
        while (!existing.empty() && (existing.back() == '\n' || existing.back() == '\r' || existing.back() == ' ')) {
            existing.pop_back();
        }
        if (is_valid_hex64(existing)) {
            out_secret_hex = std::move(existing);
            return true;
        }
    }

    uint8_t raw[32] = {};
    if (!os_random_bytes(raw, sizeof(raw), err)) return false;
    const std::string hex = bytes_to_hex(raw, sizeof(raw));
    if (!write_atomic_text(path, hex + "\n", err, /*mode_0600=*/true)) return false;
    out_secret_hex = hex;
    return true;
}

std::string player_secret_sha256_hex(std::string_view secret_hex) {
    return eod::mods::sha256_hex(secret_hex);
}

bool serialize_online_save(const OnlineSaveEnvelope &env, std::string &out_json, std::string &out_sha256, std::string &err) {
    out_json.clear();
    out_sha256.clear();
    err.clear();
    if (env.save_version == 0) {
        err = "Invalid save_version";
        return false;
    }
    if (env.campaign_id.empty() || env.player_id.empty()) {
        err = "campaign_id and player_id are required";
        return false;
    }

    NativeCareerProfile canonical_profile = env.profile;
    canonical_profile.save_version = env.save_version;
    canonical_profile.save_seq = env.save_seq;
    if (canonical_profile.player_id.empty()) canonical_profile.player_id = env.player_id;

    const Json prof_json = profile_to_canonical_json(canonical_profile);
    const std::string prof_canonical = prof_json.dump();  // nlohmann::json uses std::map -> sorted keys
    out_sha256 = eod::mods::sha256_hex(prof_canonical);

    Json root{
        {"campaign_id", env.campaign_id},
        {"player_id", env.player_id},
        {"profile", prof_json},
        {"save_seq", env.save_seq},
        {"save_version", env.save_version},
        {"sha256", out_sha256},
        {"updated_utc", env.updated_utc},
    };
    try {
        out_json = root.dump(2) + "\n";
    } catch (const std::exception &ex) {
        err = ex.what();
        return false;
    }
    return true;
}

bool deserialize_online_save(std::string_view json_text, OnlineSaveEnvelope &out, std::string &err) {
    out = OnlineSaveEnvelope{};
    err.clear();
    try {
        const Json root = Json::parse(json_text.begin(), json_text.end());
        if (!root.is_object()) {
            err = "Online save root must be a JSON object";
            return false;
        }
        if (!root.contains("save_version") || !root["save_version"].is_number_unsigned() ||
            !root.contains("campaign_id") || !root["campaign_id"].is_string() ||
            !root.contains("player_id") || !root["player_id"].is_string() ||
            !root.contains("save_seq") || !root["save_seq"].is_number_unsigned() ||
            !root.contains("profile") || !root["profile"].is_object() ||
            !root.contains("sha256") || !root["sha256"].is_string()) {
            err = "Online save missing required envelope fields";
            return false;
        }

        const uint32_t ver = root["save_version"].get<uint32_t>();
        if (ver == 0 || ver > kOnlineSaveVersion) {
            err = "Unsupported online save_version";
            return false;
        }
        const std::string expected_sha = root["sha256"].get<std::string>();
        if (!is_valid_hex64(expected_sha)) {
            err = "Invalid online save sha256 format";
            return false;
        }

        NativeCareerProfile parsed_profile;
        if (!profile_from_json(root["profile"], parsed_profile, err)) {
            return false;
        }

        // Verify canonical SHA-256 over the profile JSON object.
        const std::string canonical_prof = root["profile"].dump();
        const std::string actual_sha = eod::mods::sha256_hex(canonical_prof);
        if (actual_sha != expected_sha) {
            err = "Online save SHA-256 mismatch";
            return false;
        }

        const std::string campaign_id = root["campaign_id"].get<std::string>();
        const std::string player_id = root["player_id"].get<std::string>();
        const uint64_t save_seq = root["save_seq"].get<uint64_t>();
        const std::string updated_utc = root.value("updated_utc", std::string());

        if (!is_valid_campaign_id(campaign_id)) {
            err = "Invalid or empty campaign_id";
            return false;
        }
        if (player_id.empty()) {
            err = "Empty player_id";
            return false;
        }
        if (save_seq != parsed_profile.save_seq || player_id != parsed_profile.player_id) {
            err = "Online save envelope/profile mismatch";
            return false;
        }

        out.save_version = ver;
        out.campaign_id = campaign_id;
        out.player_id = player_id;
        out.save_seq = save_seq;
        out.updated_utc = updated_utc;
        out.profile = std::move(parsed_profile);
        out.sha256 = expected_sha;
        return true;
    } catch (const std::exception &ex) {
        out = OnlineSaveEnvelope{};
        err = std::string("Corrupt online save JSON: ") + ex.what();
        return false;
    }
}

bool export_online_save_backup(const OnlineSaveEnvelope &env, const std::string &export_path,
                               std::string &out_sha256, std::string &err) {
    out_sha256.clear();
    err.clear();
    if (export_path.empty()) {
        err = "Export path is empty";
        return false;
    }
    if (online_career::is_active()) {
        const fs::path saves_root = host_path(native_save::user_data_root()) / "saves";
        if (is_path_inside_dir(host_path(export_path), saves_root)) {
            err = "Online save backup cannot target offline saves/ directory while Online Career is active";
            return false;
        }
    }
    std::string payload;
    if (!serialize_online_save(env, payload, out_sha256, err)) return false;
    if (!write_atomic_text(export_path, payload, err)) return false;

    // Read back and verify SHA-256 integrity before reporting success.
    std::string verify_text;
    if (!read_all_text(export_path, verify_text, err)) return false;
    OnlineSaveEnvelope roundtrip;
    if (!deserialize_online_save(verify_text, roundtrip, err)) return false;
    if (roundtrip.sha256 != out_sha256) {
        err = "Backup verification SHA-256 mismatch";
        return false;
    }
    return true;
}

bool import_online_save_to_new_offline_slot(const std::string &backup_path, const std::string &user_data_root,
                                            std::string &out_new_slot_id, std::string &out_new_slot_path,
                                            std::string &err) {
    out_new_slot_id.clear();
    out_new_slot_path.clear();
    err.clear();

    std::string text;
    if (!read_all_text(backup_path, text, err)) return false;
    OnlineSaveEnvelope env;
    if (!deserialize_online_save(text, env, err)) return false;

    // Allocate a brand-new slot ID in <user_data_root>/saves/careers/ without touching
    // saves/profile.json or any existing saves/careers/*.json.
    const fs::path careers_dir = host_path(user_data_root) / "saves" / "careers";
    std::error_code ec;
    fs::create_directories(careers_dir, ec);
    if (ec) {
        err = "Could not create careers directory";
        return false;
    }

    const fs::path index_path = careers_dir / "index.json";
    Json index_doc{{"careers", Json::array()}};
    int max_id = 0;
    {
        std::ifstream in(index_path, std::ios::binary);
        if (in) {
            Json parsed = Json::parse(in, nullptr, false);
            if (parsed.is_object() && parsed.contains("careers") && parsed["careers"].is_array()) {
                index_doc = std::move(parsed);
                for (const auto &c : index_doc["careers"]) {
                    if (c.is_object() && c.contains("id") && c["id"].is_string()) {
                        max_id = std::max(max_id, std::atoi(c["id"].get<std::string>().c_str()));
                    }
                }
            }
        }
    }
    for (const auto &entry : fs::directory_iterator(careers_dir, ec)) {
        if (entry.path().extension() == ".json") {
            const std::string stem = host_path_utf8(entry.path().stem());
            if (!stem.empty() && stem.find_first_not_of("0123456789") == std::string::npos) {
                max_id = std::max(max_id, std::atoi(stem.c_str()));
            }
        }
    }

    const std::string new_id = std::to_string(max_id + 1);
    const std::string slot_path = host_path_utf8(careers_dir / (new_id + ".json"));

    const int32_t clamped_money = static_cast<int32_t>(std::clamp<int64_t>(env.profile.cash, INT32_MIN, INT32_MAX));
    Json gslots = Json::array();
    for (size_t i = 0; i < env.profile.garage.size() && i < 4; ++i) {
        gslots.push_back(Json{
            {"slot", static_cast<int>(i)},
            {"vehicle_id", env.profile.garage[i].vehicle_id},
            {"flags", 0u},
            {"condition", std::clamp(1.0f - env.profile.garage[i].damage, 0.0f, 1.0f)},
            {"label", ""},
        });
    }
    Json offline_doc{
        {"schema_version", 1},
        {"career", {
            {"money", clamped_money},
            {"total_earned", clamped_money > 0 ? static_cast<uint32_t>(clamped_money) : 0u},
            {"rank", env.profile.rank},
            {"active_car_idx", 0u},
            {"reputation", {
                {"a", 0},
                {"b", 0},
                {"points", env.profile.rep_points},
                {"total", env.profile.rep_points},
            }},
            {"player_name", env.profile.gamertag.empty() ? "Online Import" : env.profile.gamertag},
            {"garage_slots", std::move(gslots)},
            {"extended_garage", {{"active_car_idx", 0u}, {"slots", Json::array()}}},
        }},
        {"options", Json::object()},
        {"raw_sections", Json::object()},
        {"section_versions", Json::object()},
    };
    const std::string serialized = offline_doc.dump(2) + "\n";
    if (!write_atomic_text(slot_path, serialized, err)) return false;

    const std::string slot_name = env.profile.gamertag.empty()
                                      ? ("Online " + new_id)
                                      : (env.profile.gamertag.substr(0, 16) + " #" + new_id);
    index_doc["careers"].push_back(Json{{"id", new_id}, {"name", slot_name}, {"current", false}});
    if (!write_atomic_text(host_path_utf8(index_path), index_doc.dump(2) + "\n", err)) return false;

    out_new_slot_id = new_id;
    out_new_slot_path = slot_path;
    return true;
}

// ---------------------------------------------------------------------------- InMemoryServerSaveStore

void InMemoryServerSaveStore::register_player_secret_hash(const std::string &player_id,
                                                          const std::string &secret_sha256_hex) {
    auth_hashes_[player_id] = secret_sha256_hex;
}

ServerSaveRpcResult InMemoryServerSaveStore::upsert(const std::string &secret_sha256_hex,
                                                    std::string_view payload_json) {
    ServerSaveRpcResult res{};
    OnlineSaveEnvelope env;
    if (!deserialize_online_save(payload_json, env, res.error)) {
        return res;
    }
    const auto auth_it = auth_hashes_.find(env.player_id);
    if (auth_it == auth_hashes_.end() || auth_it->second != secret_sha256_hex) {
        res.auth_failed = true;
        res.error = "Invalid PlayerSecret hash";
        return res;
    }

    const std::string key = env.campaign_id + ":" + env.player_id;
    const auto rec_it = records_.find(key);
    if (rec_it != records_.end() && env.save_seq <= rec_it->second.save_seq) {
        res.conflict_stale_seq = true;
        res.stored_seq = rec_it->second.save_seq;
        res.error = "Rejected stale save_seq";
        return res;
    }

    records_[key] = StoredRecord{env.save_seq, std::string(payload_json)};
    res.ok = true;
    res.stored_seq = env.save_seq;
    return res;
}

bool InMemoryServerSaveStore::fetch(const std::string &secret_sha256_hex, const std::string &campaign_id,
                                    const std::string &player_id, std::string &out_payload_json,
                                    std::string &err) const {
    out_payload_json.clear();
    err.clear();
    const auto auth_it = auth_hashes_.find(player_id);
    if (auth_it == auth_hashes_.end() || auth_it->second != secret_sha256_hex) {
        err = "Invalid PlayerSecret hash";
        return false;
    }
    const std::string key = campaign_id + ":" + player_id;
    const auto rec_it = records_.find(key);
    if (rec_it == records_.end()) {
        err = "Save not found";
        return false;
    }
    out_payload_json = rec_it->second.payload_json;
    return true;
}

uint64_t InMemoryServerSaveStore::stored_seq(const std::string &campaign_id, const std::string &player_id) const {
    const auto it = records_.find(campaign_id + ":" + player_id);
    return it == records_.end() ? 0u : it->second.save_seq;
}

// ---------------------------------------------------------------------------- OnlineSaveClient

OnlineSaveClient::OnlineSaveClient(std::string user_data_root, UploadFn upload_fn)
    : user_data_root_(std::move(user_data_root)), upload_fn_(std::move(upload_fn)) {}

bool OnlineSaveClient::init_secret(std::string &err) {
    std::string raw_secret;
    if (!ensure_player_secret(user_data_root_, raw_secret, err)) return false;
    secret_sha256_hex_ = player_secret_sha256_hex(raw_secret);
    return true;
}

bool OnlineSaveClient::enqueue_pending(const OnlineSaveEnvelope &env, const std::string &payload_json, std::string &err) {
    const fs::path qdir = host_path(retry_queue_dir(user_data_root_));
    const std::string fname = sanitize_filename_token(env.campaign_id) + "_" +
                              sanitize_filename_token(env.player_id) + ".pending.json";
    const std::string full = host_path_utf8(qdir / fname);

    // Do not clobber a newer queued save_seq with an older one.
    std::string existing_text, rerr;
    if (read_all_text(full, existing_text, rerr)) {
        OnlineSaveEnvelope existing_env;
        if (deserialize_online_save(existing_text, existing_env, rerr) &&
            existing_env.save_seq >= env.save_seq) {
            return true;
        }
    }
    return write_atomic_text(full, payload_json, err);
}

ServerSaveRpcResult OnlineSaveClient::save_or_queue(const OnlineSaveEnvelope &env, uint32_t timeout_ms) {
    ServerSaveRpcResult res{};
    std::string payload, sha, serr;
    if (!serialize_online_save(env, payload, sha, serr)) {
        res.error = serr;
        return res;
    }
    if (secret_sha256_hex_.empty()) {
        std::string init_err;
        if (!init_secret(init_err)) {
            res.error = init_err;
            return res;
        }
    }
    if (upload_fn_) {
        res = upload_fn_(secret_sha256_hex_, payload, timeout_ms);
    } else {
        res.timed_out = true;
        res.error = "No upload transport configured";
    }
    if (!res.ok && !res.conflict_stale_seq && !res.auth_failed) {
        std::string qerr;
        enqueue_pending(env, payload, qerr);
    }
    return res;
}

size_t OnlineSaveClient::drain_retry_queue() {
    if (!upload_fn_) return 0;
    if (secret_sha256_hex_.empty()) {
        std::string init_err;
        if (!init_secret(init_err)) return 0;
    }
    const fs::path qdir = host_path(retry_queue_dir(user_data_root_));
    std::error_code ec;
    if (!fs::exists(qdir, ec)) return 0;

    size_t drained = 0;
    std::vector<fs::path> files;
    for (const auto &entry : fs::directory_iterator(qdir, ec)) {
        if (entry.is_regular_file() && entry.path().extension() == ".json") {
            files.push_back(entry.path());
        }
    }
    std::sort(files.begin(), files.end());

    for (const auto &p : files) {
        std::string text, rerr;
        if (!read_all_text(host_path_utf8(p), text, rerr)) continue;
        OnlineSaveEnvelope env;
        if (!deserialize_online_save(text, env, rerr)) {
            // Corrupt queued item: remove safely.
            fs::remove(p, ec);
            continue;
        }
        const ServerSaveRpcResult res = upload_fn_(secret_sha256_hex_, text, kServerSaveTimeoutMs);
        if (res.ok || res.conflict_stale_seq) {
            // Uploaded cleanly OR server already has >= save_seq (never clobber higher seq).
            fs::remove(p, ec);
            ++drained;
        }
    }
    return drained;
}

size_t OnlineSaveClient::pending_queue_count() const {
    const fs::path qdir = host_path(retry_queue_dir(user_data_root_));
    std::error_code ec;
    if (!fs::exists(qdir, ec)) return 0;
    size_t count = 0;
    for (const auto &entry : fs::directory_iterator(qdir, ec)) {
        if (entry.is_regular_file() && entry.path().extension() == ".json") ++count;
    }
    return count;
}

}  // namespace online_career
