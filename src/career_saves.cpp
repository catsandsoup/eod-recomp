// career_saves.cpp - see career_saves.h.
#include "career_saves.h"
#include "core/config.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>

#include "../tools/editor/third_party/nlohmann/json.hpp"
#include "core/host_file.h"
#include "native_save.h"
#include "online_career_state.h"
#ifndef EOD_NATIVE_SAVE_HOST_ONLY
#include "career_trace.h"
#include "career_upgrades.h"
#include "core/log.h"
#include "core/memory.h"
#include "hle_career.h"
#include "mutator_hooks.h"
#include "platform/pad_script.h"
#include "session_start.h"
#endif

namespace career_saves {
namespace {

using Json = nlohmann::json;
namespace fs = std::filesystem;

constexpr uint32_t kCustomCars = 0x43436172u;  // 'CCar'
constexpr size_t kEveResults = 0xCE8 + 0x118, kEves = 40, kMost = 32;

std::vector<Save> g_list;
fs::file_time_type g_stamp{};
bool g_read = false;

fs::path folder() { return host_path(native_save::user_data_root()) / "saves" / "careers"; }
std::string file_of(const std::string &id) { return host_path_utf8(folder() / (id + ".json")); }
std::string path_of(const Save &s) { return s.current ? native_save::profile_path() : file_of(s.id); }

fs::file_time_type stamp_of(const std::string &path) {
    std::error_code ec;
    const auto t = fs::last_write_time(host_path(path), ec);
    return ec ? fs::file_time_type{} : t;
}

bool read_profile(const std::string &path, native_save::ProfileData &out, std::string &why) {
    std::ifstream in(host_path(path), std::ios::binary);
    if (!in) { why = "That save could not be opened"; return false; }
    const std::string text((std::istreambuf_iterator<char>(in)), {});
    std::string err;
    if (!native_save::deserialize_json(text, out, err)) {
        why = "That save is damaged";
#ifndef EOD_NATIVE_SAVE_HOST_ONLY
        LOG(LOG_CORE, "[SAVE] %s: %s", path.c_str(), err.c_str());
#endif
        return false;
    }
    return true;
}
bool write_profile(const std::string &path, const native_save::ProfileData &p, std::string &why) {
    std::string err;
    if (native_save::write_profile_file(path, p, err)) return true;
    why = "The save could not be written. Is the disk full?";
#ifndef EOD_NATIVE_SAVE_HOST_ONLY
    LOG(LOG_CORE, "[SAVE] %s: %s", path.c_str(), err.c_str());
#endif
    return false;
}

const native_save::SaveSection *section(const native_save::ProfileData &p, uint32_t tag) {
    for (const auto &s : p.sections) if (s.tag == tag) return &s;
    return nullptr;
}
void describe(Save &s) {
    s.fresh = true;
    s.rank = 100;
    s.money = s.cars = s.eves = 0;
    s.played = 0;
    native_save::ProfileData p;
    std::string why;
    if (!read_profile(path_of(s), p, why)) return;
    const auto *career = section(p, native_save::kTagCrer);
    if (!career || !p.has_career || (!p.money && !p.total_earned && p.garage_slots.empty())) return;
    s.fresh = false;
    s.rank = p.rank + 1;
    s.money = p.money;
    s.cars = int(p.garage_slots.size() + p.extended_garage.slots.size());
    for (size_t i = 0; i < kEves && kEveResults + i < career->data.size(); ++i) s.eves += career->data[kEveResults + i] != 0xFF;
    const auto when = stamp_of(path_of(s));
    s.played = std::chrono::duration_cast<std::chrono::seconds>((std::chrono::system_clock::now() + (when - fs::file_time_type::clock::now())).time_since_epoch()).count();
}

bool write_index(const std::vector<Save> &saves, std::string &why) {
    if (online_career::is_active()) {
        why = "Offline Career saves cannot be modified while Online Career is active";
        return false;
    }
    Json doc{{"careers", Json::array()}};
    for (const auto &s : saves) doc["careers"].push_back({{"id", s.id}, {"name", s.name}, {"current", s.current}});
    std::error_code ec;
    fs::create_directories(folder(), ec);
    const auto path = folder() / "index.json", part = folder() / "index.json.tmp";
    {
        std::ofstream out(part, std::ios::binary | std::ios::trunc);
        out << doc.dump(2);
        if (!out.flush()) { why = "The save could not be written. Is the disk full?"; return false; }
    }
    fs::rename(part, path, ec);
    if (ec) { why = "The save could not be written"; return false; }
    return true;
}

void read_all() {
    std::vector<Save> saves;
    std::ifstream in(folder() / "index.json", std::ios::binary);
    const Json doc = in ? Json::parse(in, nullptr, false) : Json();
    if (doc.is_object() && doc.contains("careers") && doc["careers"].is_array()) for (const auto &c : doc["careers"]) {
        if (!c.is_object()) continue;
        Save s;
        s.id = c.value("id", "");
        s.name = c.value("name", "");
        if (s.id.empty() || s.id.find_first_not_of("0123456789") != std::string::npos) continue;
        s.current = c.value("current", false) && std::none_of(saves.begin(), saves.end(), [](const Save &o) { return o.current; });
        saves.push_back(s);
    }
    else {  // the list is damaged or missing: the Careers themselves are still there
        std::error_code ec;
        for (const auto &e : fs::directory_iterator(folder(), ec)) {
            const std::string id = host_path_utf8(e.path().stem());
            if (e.path().extension() == ".json" && !id.empty() && id.find_first_not_of("0123456789") == std::string::npos) saves.push_back({.id = id, .name = "Career " + id});
        }
        std::sort(saves.begin(), saves.end(), [](const Save &a, const Save &b) { return std::atoi(a.id.c_str()) < std::atoi(b.id.c_str()); });
    }
    if (std::none_of(saves.begin(), saves.end(), [](const Save &s) { return s.current; })) {
        int n = 1;
        for (const auto &s : saves) n = std::max(n, std::atoi(s.id.c_str()) + 1);
        saves.insert(saves.begin(), {.id = std::to_string(n), .name = "Career " + std::to_string(n), .current = true});
    }
    for (auto &s : saves) describe(s);
    g_list = std::move(saves);
    g_stamp = stamp_of(native_save::profile_path());
    g_read = true;
}

Save *find(const std::string &id) {
    list();
    for (auto &s : g_list) if (s.id == id) return &s;
    return nullptr;
}
std::string free_id() {
    int n = 0;
    for (const auto &s : g_list) n = std::max(n, std::atoi(s.id.c_str()));
    return std::to_string(n + 1);
}
std::string free_name(const std::string &want) {
    std::string name = want;
    for (int n = 2; std::any_of(g_list.begin(), g_list.end(), [&](const Save &s) { return s.name == name; }); ++n) name = want + " " + std::to_string(n);
    return name;
}

// Puts `next` (null: an empty Career) into the profile being played and its memory. The old one is on disk before
// anything is replaced.
bool put_in(const native_save::ProfileData *next, const std::vector<Save> &after, std::string &why) {
    if (online_career::is_active()) {
        why = "Offline Career saves cannot be modified while Online Career is active";
        return false;
    }
    const std::string profile = native_save::profile_path();
    native_save::ProfileData now;
    std::error_code ec;
    const bool had = fs::exists(host_path(profile), ec);
    if (had) {
        if (!read_profile(profile, now, why) || !write_profile(file_of(current().id), now, why)) return false;
    }
    native_save::ProfileData to = now;
    const auto career = [](const native_save::SaveSection &s) { return s.tag == native_save::kTagCrer || s.tag == kCustomCars; };
    std::erase_if(to.sections, career);
    to.extended_garage = {};
    to.paint_bindings_json = "{}";
    if (next) {
        std::copy_if(next->sections.begin(), next->sections.end(), std::back_inserter(to.sections), career);
        to.extended_garage = next->extended_garage;
        to.paint_bindings_json = next->paint_bindings_json.empty() ? "{}" : next->paint_bindings_json;
    }
    native_save::extract_human_fields(to);
    if (had || next) if (!write_profile(profile, to, why)) return false;
    if (!write_index(after, why)) {
        std::string again;
        if (had) write_profile(profile, now, again);
        return false;
    }
#ifndef EOD_NATIVE_SAVE_HOST_ONLY
    if (had || next) native_save::load_into_ee();
    // Without cars past the fourth, loading leaves those of the Career before in place.
    if (to.extended_garage.slots.empty()) eod::Garage_LoadExtendedSlots(host_path_utf8(host_path(profile).parent_path()));
#endif
    g_read = false;
    return true;
}

#ifndef EOD_NATIVE_SAVE_HOST_ONLY
// What the player would miss after closing the window: money, cars, parts, rank and Eves. Wear is left out, it changes with every bump.
uint64_t career_owned() {
    const uint32_t garage = ee_r32(0x003D9398), results = ee_r32(0x003D9394);  // the live blocks, decomp/layout/career_save.h
    uint64_t h = 0xCBF29CE484222325ull;
    const auto add = [&h](uint32_t v) { h = (h ^ v) * 0x100000001B3ull; };
    for (uint32_t at = 4; at < 0x68; at += 4) add(ee_r32(garage + at));                                      // money to parts
    for (int slot = 0; slot < 4; ++slot) add(ee_r32(garage + 0x68 + uint32_t(slot) * 0x300));  // which cars
    add(ee_r32(results));                                                                                    // rank
    for (uint32_t at = 0x118; at < 0x170; at += 4) add(ee_r32(results + at));                                // Eves and challenges
    return h;
}
#endif

}  // namespace

const std::vector<Save> &list() {
    if (!g_read || stamp_of(native_save::profile_path()) != g_stamp) read_all();
    return g_list;
}
const Save &current() {
    for (const auto &s : list()) if (s.current) return s;
    return g_list.front();
}

int money() {
#ifdef EOD_NATIVE_SAVE_HOST_ONLY
    return current().money;
#else
    const uint32_t bank = g_ram ? ee_r32(0x3D9398) : 0;  // {?, money} of the Career in memory
    return bank && !(bank & 3) && bank < EE_RAM_SIZE - 8 ? int(ee_r32(bank + 4)) : current().money;
#endif
}

int shown_rank(const Save &save) {
    return (g_config.career_rank && !online_career::cheats_suppressed()) && save.rank == 2 ? 1 : save.rank;
}  // the Top rank cheat (hle_career.cpp)

int rank() {
#ifdef EOD_NATIVE_SAVE_HOST_ONLY
    const int r = current().rank;
#else
    const uint32_t at = g_ram ? ee_r32(0x3D9394) : 0;
    const int r = at && !(at & 3) && at < EE_RAM_SIZE - 8 ? int(ee_r32(at)) + 1 : current().rank;
#endif
    return shown_rank({.rank = r});
}

bool load(const std::string &id, std::string &why) {
    if (online_career::is_active()) { why = "Offline Career saves cannot be loaded while Online Career is active"; return false; }
    const Save *s = find(id);
    if (!s) { why = "That save is gone"; return false; }
    if (s->current) return true;
    native_save::ProfileData next;
    std::error_code ec;
    const bool there = fs::exists(host_path(file_of(id)), ec);
    if (there && !read_profile(file_of(id), next, why)) return false;
    auto after = g_list;
    for (auto &o : after) o.current = o.id == id;
    return put_in(there ? &next : nullptr, after, why);
}

bool start_new(std::string &why) {
    if (online_career::is_active()) { why = "Offline Career saves cannot be created while Online Career is active"; return false; }
    if (list().size() >= kMost) { why = "There is room for 32 Careers. Delete one first"; return false; }
    if (current().fresh) return true;  // an untouched one is waiting already
    auto after = g_list;
    for (auto &o : after) o.current = false;
    const std::string id = free_id();
    after.push_back({.id = id, .name = free_name("Career " + id), .current = true});
    return put_in(nullptr, after, why);
}

bool copy(const std::string &id, std::string &why) {
    if (online_career::is_active()) { why = "Offline Career saves cannot be copied while Online Career is active"; return false; }
    const Save *s = find(id);
    if (!s || s->fresh) { why = "There is nothing in it to copy yet"; return false; }
    if (g_list.size() >= kMost) { why = "There is room for 32 Careers. Delete one first"; return false; }
    native_save::ProfileData p;
    Save made{.id = free_id(), .name = free_name(s->name.substr(0, 14) + " copy")};
    if (!read_profile(path_of(*s), p, why) || !write_profile(file_of(made.id), p, why)) return false;
    auto after = g_list;
    after.push_back(made);
    g_read = false;
    return write_index(after, why);
}

bool rename(const std::string &id, const std::string &name, std::string &why) {
    if (online_career::is_active()) { why = "Offline Career saves cannot be renamed while Online Career is active"; return false; }
    if (!find(id) || name.empty()) return false;
    auto after = g_list;
    for (auto &s : after) if (s.id == id) s.name = name.substr(0, 24);
    g_read = false;
    return write_index(after, why);
}

bool remove(const std::string &id, std::string &why) {
    if (online_career::is_active()) { why = "Offline Career saves cannot be deleted while Online Career is active"; return false; }
    const Save *s = find(id);
    if (!s) return false;
    if (g_list.size() < 2) { why = "This is your only Career. Start a new one first"; return false; }
    if (s->current) { why = "This one is being played. Load another one first"; return false; }
    auto after = g_list;
    std::erase_if(after, [&](const Save &o) { return o.id == id; });
    g_read = false;
    if (!write_index(after, why)) return false;
    std::error_code ec;
    fs::remove(host_path(file_of(id)), ec);
    return true;
}

void autosave_tick() {
#ifdef EOD_NATIVE_SAVE_HOST_ONLY
    return;
#else
    if (online_career::is_active()) return;
    static uint64_t saved = 0, seen = 0;
    static int still = 0;
    static bool known = false;
    const EEStateKind st = session_ee_state();
    if (!g_ram || !ee_r32(0x003D9384) || !ee_r32(0x003D9398) || !ee_r32(0x003D9394) || st == EEStateKind::MainMenu || st == EEStateKind::Boot) { known = false; return; }  // a bet race counts as part of it
    if (st != EEStateKind::CareerRoam || pad_script_frame_exact()) { still = 0; return; }
    const uint64_t now = career_owned();
    if (!known) {
        known = true;
        saved = seen = now;
        if (current().fresh) ++saved;  // a new Career has no file yet
    }
    still = now == seen ? still + 1 : 0;
    seen = now;
    if (now == saved || still < 90) return;
    saved = now;
    career_trace::log_ee("career_saves::autosave_tick", 0x00000000u,
                         "trigger=autosave_tick owned_hash=0x%llX",
                         static_cast<unsigned long long>(now));
    std::string message;
    if (!career_save_now(message)) mutator_hooks::queue_banner("YOUR CAREER COULD NOT BE SAVED. IS THE DISK FULL?", 6000);
#endif
}

}  // namespace career_saves
