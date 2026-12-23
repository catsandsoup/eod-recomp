#include "mod_tracks.h"

#include "battle_events.h"
#include "battle_layout.h"
#include "cooker/retail_formats.h"
#include "core/cpu.h"
#include "core/memory.h"
#include "iop/iop.h"
#include "mods/mod_library.h"
#include "mods/mod_package.h"
#include "mods/mod_worker.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <memory>

extern "C" void f_001244A8(void);
extern "C" void f_001B1358_orig(void);

namespace mod_tracks {
namespace {
using Sections = std::vector<eod::cooker::KeyValueSection>;

// Lists are never freed: readers on other threads keep plain references. One list per library change.
std::vector<std::unique_ptr<const std::vector<Track>>> g_lists;
std::atomic<const std::vector<Track> *> g_list{nullptr};
uint64_t g_revision = 0;
std::string g_selected, g_selected_key;  // stem, archive hash
std::vector<uint8_t> g_selected_eves;   // its mod_track.val

bool ieq(const std::string &a, const std::string &b) {
    return a.size() == b.size() && std::equal(a.begin(), a.end(), b.begin(), [](unsigned char x, unsigned char y) {
        return std::tolower(x) == std::tolower(y);
    });
}

const std::string &text(const eod::cooker::KeyValueSection &s, const char *key) {
    static const std::string none;
    for (const auto &kv : s.pairs) if (kv.first == key) return kv.second;
    return none;
}

bool read_events(const std::filesystem::path &trk, std::vector<uint8_t> &raw, std::string &err) {
    eod::cooker::Archive a;
    if (!a.open(trk, err)) return false;
    if (a.read_member("mod_track.val", raw)) return true;
    err = "it has no event list";
    return false;
}

bool describe(const std::filesystem::path &trk, Track &t, std::string &err) {
    std::vector<uint8_t> raw;
    Sections secs;
    if (!read_events(trk, raw, err)) return false;
    if (raw.size() > battle_layout::kModTrackEvesSize || !eod::cooker::parse_key_value_table(raw.data(), raw.size(), secs, err)) {
        if (err.empty()) err = "its event list is too large";
        return false;
    }
    for (const auto &s : secs) {
        if (s.name == "track_info") {
            t.title = text(s, "name") + " " + text(s, "longname");
            char miles[48];
            std::snprintf(miles, sizeof miles, "%.2f mile ", std::atof(text(s, "length").c_str()) / 1609.344);
            t.note = miles + text(s, "surface") + " " + text(s, "layout");
            if (!text(s, "location").empty()) t.note += ", " + text(s, "location");
        }
        if (s.name != "eve" || !t.name.empty()) continue;
        t.name = text(s, "name");
        if (!ieq(text(s, "track"), t.stem)) { err = "its event list names another track"; return false; }
        for (const auto &kv : s.pairs) {
            if (kv.first != "@contest") continue;
            for (const auto &c : secs) if (c.name == kv.second) t.event_types.push_back(text(c, "event_type"));
        }
    }
    if (t.name.empty() || t.name.size() > 39 || t.stem.size() > 8 || t.event_types.empty()) {
        err = "its event list is incomplete";
        return false;
    }
    return true;
}

// The guest resolves a track's names by its id in the table built from tracks.val: {id[64]*, count} at 0x4347F0 and
// three more 64-byte string arrays. The disc lists tracks it does not ship ("Cedar"); that row holds the selected
// added track, so no per-track table grows.
void name_track_row(const Track &t) {
    constexpr uint32_t kIds = 0x004347F0, kColumns[] = {0x00434800, 0x00434810, 0x00434820}, kText = 64;
    static uint32_t row = UINT32_MAX;
    static std::string was[3];
    const uint32_t ids = ee_r32(kIds), count = ee_r32(kIds + 4);
    auto read = [](uint32_t at) { std::string s; for (uint32_t i = 0; i < kText - 1 && ee_r8(at + i); ++i) s.push_back(char(ee_r8(at + i))); return s; };
    auto write = [](uint32_t at, const std::string &s) { for (uint32_t i = 0; i < kText; ++i) ee_w8(at + i, i < s.size() && i < kText - 1 ? uint8_t(s[i]) : 0); };
    if (!ids || count > 256) return;
    if (row == UINT32_MAX)
        for (uint32_t i = 0; i < count; ++i)
            if (read(ids + i * kText) == "Cedar") {
                row = i;
                for (int c = 0; c < 3; ++c) if (const uint32_t col = ee_r32(kColumns[c])) was[c] = read(col + i * kText);
            }
    if (row >= count) { std::fprintf(stderr, "[mods] no free row in the track name table\n"); return; }
    write(ids + row * kText, t.stem);
    const std::string base = t.name.substr(0, t.name.find(" ("));
    for (int c = 0; c < 3; ++c) {
        const uint32_t col = ee_r32(kColumns[c]);
        if (!col || was[c].empty()) continue;  // the legal line is empty for every disc track
        const bool name = was[c] == "Cedar Lake";
        write(col + row * kText, name ? base : t.title.size() > base.size() ? t.title.substr(base.size() + 1) : "");
    }
}

// Runs once the native Eves of the current mode are in the tables (battle_events.cpp).
void load_selected_eve() {
    if (g_selected_eves.empty()) return;
    const Track *t = find(g_selected);
    if (!t) return;
    name_track_row(*t);
    const uint32_t base = battle_layout::kModTrackEves;
    for (size_t i = 0; i < g_selected_eves.size(); ++i) ee_w8(base + uint32_t(i), g_selected_eves[i]);
    if (!battle_events_relocate_table(base, uint32_t(g_selected_eves.size()))) {
        std::fprintf(stderr, "[mods] %s: the event list is damaged\n", t->name.c_str());
        return;
    }
    const uint32_t records = battle_layout::kModTrackRecords;
    for (uint32_t i = 0; i < battle_layout::kModTrackRecordsSize; i += 4) ee_w32(records + i, 0);
    ee_w32(records, battle_layout::kModTrackRecordsSize);
    ee_w32(records + 4, 9);
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = base;
    f_001244A8();
    g_ee = saved;
}
const bool g_registered = [] { battle_events_after_native_eves = &load_selected_eve; return true; }();
}  // namespace

const std::vector<Track> &list() {
    static const std::vector<Track> none;
    const auto *l = g_list.load(std::memory_order_acquire);
    return l ? *l : none;
}

const Track *find(const std::string &name) {
    for (const Track &t : list()) if (ieq(t.name, name)) return &t;
    for (const Track &t : list()) if (ieq(t.stem, name)) return &t;
    return nullptr;
}

bool sync() {
    using namespace eod::mods;
    Library &lib = global_library();
    if (!lib.is_open()) return false;
    global_worker().install_dropped();
    const uint64_t revision = lib.revision();
    if (revision == g_revision) return false;
    g_revision = revision;
    refresh_local_mounts();
    auto next = std::make_unique<std::vector<Track>>();
    for (const auto &m : lib.list()) {
        if (!m.enabled || m.m.kind != Kind::Track || !adds_only_tracks(m.m)) continue;
        for (const auto &f : m.m.files) {
            Track t;
            t.archive = m.dir / "content" / f.path;
            t.stem = t.archive.stem().string();
            t.mod_id = m.m.id;
            t.mod_title = m.m.title;
            t.key = f.sha256;
            if (m.m.has_preview) t.picture = m.dir / "preview.png";
            const auto same = std::find_if(list().begin(), list().end(), [&](const Track &o) { return o.key == t.key && o.archive == t.archive; });
            std::string err;
            if (same != list().end()) t = *same;
            else if (!describe(t.archive, t, err)) {
                std::fprintf(stderr, "[mods] track in \"%s\" is not usable: %s\n", m.m.title.c_str(), err.c_str());
                continue;
            }
            const bool taken = std::any_of(next->begin(), next->end(), [&](const Track &o) { return ieq(o.stem, t.stem) || ieq(o.name, t.name); });
            if (taken) std::fprintf(stderr, "[mods] \"%s\": another mod already adds %s\n", m.m.title.c_str(), t.name.c_str());
            else next->push_back(std::move(t));
        }
    }
    std::sort(next->begin(), next->end(), [](const Track &a, const Track &b) { return a.name < b.name; });
    std::fprintf(stderr, "[mods] %zu added tracks\n", next->size());
    g_list.store(next.get(), std::memory_order_release);
    g_lists.push_back(std::move(next));
    return true;
}

bool select(const std::string &name) {
    const Track *t = find(name);
    const std::string key = t ? t->key : std::string();
    if (key == g_selected_key) return false;
    g_selected_key = key;
    g_selected.clear();
    g_selected_eves.clear();
    if (!t) return true;
    std::string err;
    if (!read_events(t->archive, g_selected_eves, err)) {
        std::fprintf(stderr, "[mods] %s cannot be opened: %s\n", t->name.c_str(), err.c_str());
        return true;
    }
    g_selected = t->stem;
    return true;
}

int disc_row(const std::string &disc_path) {
    static constexpr std::string_view kDir = "data\\tracks\\", kExt = ".trk";
    std::string p = disc_path;
    for (char &c : p) c = c == '/' ? '\\' : char(tolower((unsigned char)c));
    if (!p.starts_with(kDir) || !p.ends_with(kExt) || p.size() <= kDir.size() + kExt.size()) return -1;
    const std::string stem = disc_path.substr(kDir.size(), p.size() - kDir.size() - kExt.size());
    const Track *t = find(stem);
    if (!t) return -1;
    std::ifstream in(t->archive, std::ios::binary);
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(in)), {});
    return iop_stream_set_added_file(t->stem + ".TRK", std::move(bytes));
}

std::filesystem::path session_package(const std::string &name, std::string &err) {
    namespace fs = std::filesystem;
    using namespace eod::mods;
    err.clear();
    const Track *t = find(name);
    if (!t) return {};
    Library &lib = global_library();
    for (const auto &m : lib.list()) {
        if (m.m.id != t->mod_id) continue;
        // Packing is byte-for-byte repeatable, so this is the package the mod was installed from.
        const fs::path dir = lib.root() / ".cache" / "session", file = dir / (m.m.id + "-" + m.package_sha256.substr(0, 16) + ".eodmod");
        std::error_code ec;
        if (fs::is_regular_file(file, ec)) return file;
        fs::remove_all(dir, ec);  // one track is hosted at a time
        fs::create_directories(dir, ec);
        return write_package(m.dir / "content", m.m, file, err, m.dir / "preview.png") ? file : fs::path();
    }
    err = t->name + " is no longer installed";
    return {};
}

bool has_session_package(const std::string &sha) {
    using namespace eod::mods;
    Library &lib = global_library();
    for (const auto &m : lib.list()) {
        if (m.package_sha256 != sha) continue;
        if (!m.enabled) lib.set_enabled(m.m.id, true);
        return true;
    }
    return false;
}

bool install_session_package(const std::filesystem::path &package, std::string &err) {
    using namespace eod::mods;
    Manifest m;
    if (!read_manifest(package, m, err)) return false;
    if (m.kind != Kind::Track || !adds_only_tracks(m)) { err = "it changes more than adding a track"; return false; }
    Library &lib = global_library();
    auto files = [](const Manifest &x) { std::vector<std::string> v; for (const auto &f : x.files) v.push_back(f.path + "|" + f.sha256); std::sort(v.begin(), v.end()); return v; };
    for (const auto &have : lib.list()) {
        // The same track packed with another picture or description is the same track.
        if (have.m.id != m.id || files(have.m) != files(m)) continue;
        if (!have.enabled) lib.set_enabled(m.id, true);
        return true;
    }
    if (!lib.install(package, err)) return false;
    lib.set_enabled(m.id, true);
    return true;
}

const Track *selected() { return g_selected.empty() ? nullptr : find(g_selected); }
}  // namespace mod_tracks

// Lap records of a track by id ($a0) -> handle {record*}. The save has rows for the disc's tracks only and an unknown
// id is a fatal error, so an added track gets a handle to its own record.
extern "C" void f_001B1358(void) {
    const auto *t = mod_tracks::selected();
    std::string id;
    for (uint32_t at = g_ee.r[4].uw[0]; at && at < EE_RAM_SIZE && id.size() < 32 && ee_r8(at); ++at) id.push_back(char(ee_r8(at)));
    if (!t || id != t->stem) { f_001B1358_orig(); return; }
    g_ee.r[4].ud[0] = ee_r32(0x004347F0);  // any disc track: the original allocates the handle
    f_001B1358_orig();
    ee_w32(g_ee.r[2].uw[0], battle_layout::kModTrackRecords);
}
