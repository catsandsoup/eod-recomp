#include "special_events.h"

#include "battle_events.h"
#include "battle_layout.h"
#include "cooker/retail_writer.h"
#include "core/config.h"
#include "core/cpu.h"
#include "core/memory.h"
#include "mutator_schema.h"
#include "native_save.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <mutex>
#include <string_view>
#include <utility>

extern "C" {
void f_00123B98(void);       // reads one Eve section of an event list into an Eve record and its contest records
void f_00205388_orig(void);  // the eight feat tests; returns the newly passed ones
void f_00205230_orig(void);  // marks a feat as done
void f_002DE250(void);       // a Career is running
void f_002040E0(void);       // *a0 = hits counted for Crowd Pleaser in this Eve
void f_002E0C80(void);       // Career wrecks before this event ...
void f_002E03C8(void);
void f_00201728(void);       // ... and in it
}

namespace {
constexpr uint32_t kMode = 0x003C4C04, kEveCount = 0x003C4CF4, kEves = 0x003C4D08, kEveStride = 0x84, kEveCapacity = 40;
constexpr uint32_t kRoots = 0x003C4C70, kRootCount = 0x003C4CF0;
constexpr uint32_t kDareMode = 0x133, kActionMode = 0x12F, kSplitMode = 0x131;
constexpr uint32_t kFeatsDone = 0x003D18E0, kFeatsUnlocked = 0x003D18E4;

bool ieq(std::string_view a, std::string_view b) {
    return a.size() == b.size() && std::equal(a.begin(), a.end(), b.begin(), [](unsigned char x, unsigned char y) { return std::tolower(x) == std::tolower(y); });
}
uint32_t call(void (*fn)(), uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0) {
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = a0;
    g_ee.r[5].ud[0] = a1;
    g_ee.r[6].ud[0] = a2;
    fn();
    const uint32_t result = g_ee.r[2].uw[0];
    g_ee = saved;
    return result;
}
}  // namespace

// ---- the dares ------------------------------------------------------------------------------------------------------
namespace dares {
namespace {
// Circuit, order, name, track, car and settings as the disc's event lists have them (champion_page, display_order,
// player_driver, max_cars, laps). A list without max_cars means 14. Laps are what is raced: the original runs a tenth
// of the listed count (0x10A2F8 with the default race length), except in the Gauntlets.
constexpr std::array<Dare, kCount> kDares{{
    {1, 0, 0, "Suicide Surprise", "Dundas", "Hurricane", 199, 14, 4, "Half the cars drive the wrong way. Finish first to win."},
    {2, 0, 1, "Demolition Derby", "Eagan", "Durand", 68, 14, 0, "Wreck the other cars to score. Most points wins."},
    {3, 0, 2, "Figure 8 Jump Race", "Baxter", "Empire", 232, 14, 4, "A crossing and a jump on every lap. Finish first to win."},
    {4, 0, 3, "No Rules Race", "Ashland", "Gladiator", 13, 8, 3, "A race with full contact. Finish first to win."},
    {5, 1, 10, "Whip Around Race", "Anoka", "Hurricane", 311, 12, 4, "Drive out, turn around and race back. Finish first to win."},
    {6, 1, 11, "Shortcut Race", "Eagan", "Limo", 378, 14, 4, "Shortcuts save time but are risky. Finish first to win."},
    {7, 1, 12, "Figure 8 Jump Race", "Dundas", "Gladiator", 211, 14, 5, "A crossing and a jump on every lap. Finish first to win."},
    {8, 1, 13, "No Rules Race", "Woodly", "Mongoose", 53, 8, 3, "A race with full contact. Finish first to win."},
    {9, 1, 14, "Suicide Race", "Hampton", "Durand", 186, 14, 4, "Half the cars drive the wrong way. Finish first to win."},
    {10, 1, 15, "Flagpole Race", "Gilroy", "Venom", 156, 8, 4, "Drive around the flagpole every lap. Finish first to win."},
    {11, 2, 20, "Push Off", "Baxter", "Limo", 76, 14, 0, "Push the other cars out of the ring. Most points wins."},
    {12, 2, 21, "Chain Race", "Woodly", "Outlaw", 193, 14, 3, "Two cars are chained together. Finish first to win."},
    {13, 2, 22, "Red Rover", "Ashland", "Arrow", 299, 8, 0, "Drive across the field without getting wrecked. Most points wins."},
    {14, 2, 23, "Point to Point", "Dennison", "Rocket", 80, 14, 0, "One drive from start to end, no laps. Finish first to win."},
    {15, 2, 24, "Trailer Derby", "Mankato", "Outlaw", 11, 8, 3, "Every car pulls a trailer. Finish first to win."},
    {16, 2, 25, "Demolition Derby", "Woodly", "Cannon", 22, 14, 0, "Wreck the other cars to score. Most points wins."},
    {17, 3, 30, "School Bus Race", "Kenyon", "Bus", 790, 6, 4, "Everyone drives a bus. Finish first to win."},
    {18, 3, 31, "Shortcut Race", "Mankato", "Hearse", 502, 14, 4, "Shortcuts save time but are risky. Finish first to win."},
    {19, 3, 32, "Flagpole Race", "Dennison", "Copcar", 504, 14, 3, "Drive around the flagpole every lap. Finish first to win."},
    {20, 3, 33, "Red Rover", "Woodly", "Postal", 503, 14, 0, "Drive across the field without getting wrecked. Most points wins."},
    {21, 3, 34, "Push Off", "Anoka", "Ambulance", 601, 14, 0, "Push the other cars out of the ring. Most points wins."},
    {22, 3, 35, "Figure 8 Bus Race", "Dundas", "Bus", 791, 14, 4, "Everyone drives a bus on a track that crosses itself. Finish first to win."},
    {23, 4, 40, "Figure 8 Jump Race", "Gilroy", "Postal", 503, 14, 4, "A crossing and a jump on every lap. Finish first to win."},
    {24, 4, 41, "Trailer Derby", "Gilroy", "Ambulance", 601, 8, 3, "Every car pulls a trailer. Finish first to win."},
    {25, 4, 42, "Flagpole Race", "Gilroy", "Bus", 620, 8, 4, "Drive around the flagpole every lap. Finish first to win."},
    {26, 4, 43, "The Gauntlet", "Gilroy", "Hearse", 502, 12, 5, "You drive the hearse and everyone tries to wreck you. Finish first to win."},
    {27, 5, 50, "The Gauntlet 2", "Gilroy", "Hearse", 502, 12, 5, "You drive the hearse and everyone tries even harder to wreck you. Finish first to win."},
    {28, 5, 51, "Detention", "Baxter", "Bus", 790, 11, 6, "You drive the school bus and everyone tries to wreck you. Finish first to win."},
    {29, 5, 52, "Soccer", "Hampton", "Ambulance", 601, 6, 0, "Hit the giant ball into the other goal. Most goals wins."},
    {30, 5, 53, "Wrangling", "Hampton", "Outlaw", 133, 2, 0, "Catch the runaway car before time runs out."},
}};
constexpr const char *kCircuitNames[kCircuits] = {"A Crash Course", "The Technical Circuit", "The Destruction Circuit", "The Specialty Circuit", "Good Luck Out There!", "Lost Dares"};
constexpr uint32_t kMainMask = (1u << kMain) - 1;

// The record: bit id-1 per dare won, bit n per feat done. The menu reads it from its own thread.
std::atomic<uint32_t> g_won{0}, g_feats{0};
std::once_flag g_loaded;
std::mutex g_mutex;  // the outcome, and the file
Outcome g_outcome;
const Dare *g_playing = nullptr;
std::string g_easier;
int g_drivers = 0, g_played = 0;

std::filesystem::path record_path() {
    const std::string root = native_save::user_data_root();
    return std::filesystem::path(std::u8string(root.begin(), root.end())) / "saves" / "dares.json";
}
// {"dares":[1,2],"feats":[0]}
uint32_t numbers_after(const std::string &text, const char *key, int first, int count) {
    uint32_t mask = 0;
    size_t at = text.find(key);
    if (at == std::string::npos || (at = text.find('[', at)) == std::string::npos) return 0;
    for (const char *p = text.c_str() + at + 1; *p && *p != ']';) {
        if (!std::isdigit((unsigned char)*p)) { ++p; continue; }
        char *end = nullptr;
        const long v = std::strtol(p, &end, 10) - first;
        if (v >= 0 && v < count) mask |= 1u << v;
        p = end;
    }
    return mask;
}
void load() {
    std::call_once(g_loaded, [] {
        std::ifstream in(record_path(), std::ios::binary);
        const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        g_won = numbers_after(text, "\"dares\"", 1, kCount);
        g_feats = numbers_after(text, "\"feats\"", 0, feats::kCount);
    });
}
void save() {
    const std::lock_guard lock(g_mutex);
    const auto list = [](uint32_t mask, int first) {
        std::string out;
        for (int i = 0; i < 32; ++i) if (mask >> i & 1) out += (out.empty() ? "" : ",") + std::to_string(i + first);
        return out;
    };
    const auto path = record_path();
    auto fresh = path;
    fresh += ".new";
    std::error_code ec;
    std::filesystem::create_directories(path.parent_path(), ec);
    {
        std::ofstream out(fresh, std::ios::binary | std::ios::trunc);
        out << "{\"dares\":[" << list(g_won, 1) << "],\"feats\":[" << list(g_feats, 0) << "]}\n";
        if (!out.flush()) { std::fprintf(stderr, "[DARES] progress could not be saved\n"); return; }
    }
    std::filesystem::rename(fresh, path, ec);
    if (ec) std::fprintf(stderr, "[DARES] progress could not be saved: %s\n", ec.message().c_str());
}
bool circuit_done(int circuit, uint32_t won) {
    for (const Dare &d : kDares) if (d.circuit == circuit && !(won >> (d.id - 1) & 1)) return false;
    return true;
}
bool circuit_open_with(int circuit, uint32_t won) {
    if (circuit == 0) return true;
    if (circuit < 4) return circuit_done(0, won);
    if (circuit == 4) return circuit_done(1, won) && circuit_done(2, won) && circuit_done(3, won);
    return circuit_done(4, won);
}
}  // namespace

const std::array<Dare, kCount> &all() { return kDares; }
const char *circuit_name(int circuit) { return kCircuitNames[std::clamp(circuit, 0, kCircuits - 1)]; }
std::string event_name(const Dare &d) { return "Dare " + std::to_string(d.id) + ": " + d.name; }
const Dare *find(const std::string &event) {
    if (event.size() < 8 || !ieq(std::string_view(event).substr(0, 5), "Dare ")) return nullptr;
    for (const Dare &d : kDares) if (ieq(event, event_name(d))) return &d;
    return nullptr;
}

std::string easier_because(const Dare &d, const Setup &s) {
    for (const auto &car : s.cars) if (!car.empty() && !ieq(car, d.car)) return s.humans > 1 ? "someone picked another car" : "you picked your own car";
    if (s.ai >= 0 && s.ai + s.humans < d.cars) return "there are fewer cars";
    if (s.laps > 0 && s.laps < d.laps) return "it is shorter";
    if (s.drivers < 0) return "the drivers are easier";
    if (s.cheats) return "a cheat is on";
    return "";
}
void set_drivers(int drivers) { g_drivers = drivers; }

void begin(const std::string &event, const Setup &s) {
    const std::lock_guard lock(g_mutex);
    g_playing = find(event);
    g_easier = g_playing ? easier_because(*g_playing, s) : "";
    g_outcome = {};
    g_played = g_playing ? g_playing->id : 0;
    if (g_playing) std::fprintf(stderr, "[DARES] %s, %d players%s%s\n", event.c_str(), s.humans, g_easier.empty() ? ", a win counts" : ", a win does not count: ", g_easier.c_str());
}
void finish(const Finish &f) {
    const bool local_win = f.place == 1;
    load();
    uint32_t was = 0, now = 0;
    {
        const std::lock_guard lock(g_mutex);
        if (!g_playing) return;
        if (f.online && g_easier.empty() && f.cars < g_playing->cars) g_easier = "there are fewer cars";
        if (f.online && g_easier.empty() && f.cheats) g_easier = "a cheat is on";
        Outcome o{.ready = true, .id = g_playing->id, .place = f.place, .cars = f.cars, .winner = local_win ? f.player : 0, .online = f.online, .won = local_win, .easier = g_easier};
        was = now = g_won;
        if (local_win && g_easier.empty()) now |= 1u << (o.id - 1);
        o.first = now != was;
        for (int c = 1; c < kCircuits; ++c) if (circuit_open_with(c, now) && !circuit_open_with(c, was)) o.opened.push_back(c);
        o.finished_all = (now & kMainMask) == kMainMask && (was & kMainMask) != kMainMask;
        g_won = now;
        g_outcome = o;
        g_playing = nullptr;
        std::fprintf(stderr, "[DARES] dare %d %s%s\n", o.id, local_win ? "won" : "not won", o.first ? " for the first time" : "");
    }
    if (now != was) save();
    if ((now & kMainMask) == kMainMask) feats::record(1);
}
Outcome outcome() { const std::lock_guard lock(g_mutex); return g_outcome; }
int take_played() { const std::lock_guard lock(g_mutex); return std::exchange(g_played, 0); }
Outcome take_outcome() { const std::lock_guard lock(g_mutex); return std::exchange(g_outcome, {}); }

bool won(int id) { load(); return id >= 1 && id <= kCount && (g_won >> (id - 1) & 1); }
int won_count() { load(); int n = 0; for (int i = 1; i <= kMain; ++i) n += won(i); return n; }
bool circuit_open(int circuit) { load(); return g_config.unlock_all || circuit_open_with(circuit, g_won); }
bool open(int id) {
    if (id < 1 || id > kCount) return false;
    if (g_config.unlock_all || won(id)) return true;
    const Dare &d = kDares[size_t(id - 1)];
    if (!circuit_open(d.circuit)) return false;
    for (const Dare &before : kDares) if (before.circuit == d.circuit && before.id < id && !won(before.id)) return false;
    return true;
}
const Dare *next() {
    for (const Dare &d : kDares) if (open(d.id) && !won(d.id)) return &d;
    return nullptr;
}
}  // namespace dares

// ---- the feats ------------------------------------------------------------------------------------------------------
namespace feats {
namespace {
constexpr std::array<Feat, kCount> kFeats{{
    {"Dare Champion", "Win all 26 dares.", "Turbo Boost", "A burst of extra speed.", "dares", mutator::FB_TURBO},
    {"Clean Sweep", "Wreck every other car in a Point-To-Point Race.", "Deadly Ambition", "The car in first place slowly loses health.", "race", mutator::FB_DEADLY_AMBITION},
    {"Crowd Pleaser", "Max out the Hits meter 15 times in one Career Eve.", "Buh-Kwawk", "Chickens rain from the sky.", "career", mutator::FB_RAIN_CHICKENS},
    {"Quick Exit", "Destroy your own car within 55 seconds, outside Career.", "Chicken Fight", "Your car fires exploding chickens.", "race", mutator::FB_CHICKEN_STRAIGHT},
    {"Fast Lasso", "Wrangle a car in 9 seconds.", "Hardcore Mode", "Everything is harder.", "race", mutator::FB_HARDCORE},
    {"Not a Scratch", "Win a Figure-8 Jump Race with 10% damage or less.", "Fast Forward", "The game runs faster.", "race", mutator::FB_FAST_FORWARD},
    {"Hundred Wrecks", "Wreck 100 cars in Career.", "Olde Tyme Racyng", "The game looks like an old film.", "career", mutator::FB_SEPIA},
    {"Number One", "Become the top driver in Career.", "AI Vengeance", "Computer drivers attack you more.", "career", mutator::FB_AI_VENGEANCE},
}};
std::atomic<int> g_hits{-1}, g_wrecks{-1};
}  // namespace

const std::array<Feat, kCount> &all() { return kFeats; }
uint32_t mask() { dares::load(); return dares::g_feats; }
bool done(int feat) { return feat >= 0 && feat < kCount && (mask() >> feat & 1); }
int done_count() { int n = 0; for (int i = 0; i < kCount; ++i) n += done(i); return n; }
void record(uint32_t bits) {
    dares::load();
    bits &= (1u << kCount) - 1;
    const uint32_t was = dares::g_feats.fetch_or(bits);
    if ((was | bits) == was) return;
    for (int i = 0; i < kCount; ++i) if ((bits & ~was) >> i & 1) std::fprintf(stderr, "[FEATS] %s\n", kFeats[size_t(i)].name);
    dares::save();
}
Progress progress(int feat) {
    if (feat == 0) return {dares::won_count(), dares::kMain};
    if (feat == 2 && g_hits >= 0) return {std::min<int>(g_hits, 15), 15};
    if (feat == 6 && g_wrecks >= 0) return {std::min<int>(g_wrecks, 100), 100};
    return {};
}
// The game's own test skips every feat that is unlocked, and Unlock All unlocks them all: show it the honest record.
void check() {
    const uint32_t shown = ee_r32(kFeatsDone), unlocked = ee_r32(kFeatsUnlocked);
    ee_w32(kFeatsDone, mask());
    ee_w32(kFeatsUnlocked, 0);
    call(f_00205388_orig);
    record(ee_r32(kFeatsDone));
    ee_w32(kFeatsDone, shown | mask());
    ee_w32(kFeatsUnlocked, unlocked);
    if (call(f_002DE250)) {
        const uint32_t out = (g_ee.r[29].uw[0] - 0x100) & ~15u, sp = g_ee.r[29].uw[0];
        g_ee.r[29].ud[0] = out - 0x40;
        ee_w32(out, 0);
        call(f_002040E0, out);
        g_hits = std::max<int>(g_hits, int(ee_r32(out)));
        const uint32_t before = call(f_002E0C80), here = call(f_00201728, call(f_002E03C8));
        g_ee.r[29].ud[0] = sp;
        g_wrecks = int(before + here);
    }
}
}  // namespace feats

extern "C" void f_00205388(void) {
    feats::check();
    ret_s32(0);
}
extern "C" void f_00205230(void) {
    if (arg_u32(0) == 7) feats::record(1u << 7);  // the Career is won
    f_00205230_orig();
}

// ---- events ---------------------------------------------------------------------------------------------------------
namespace special_events {
namespace {
struct Cut {
    Restored shown;
    const char *tracks;    // the Eve names whose track has the course, separated by spaces
    const char *settings;  // what the event's list entry would have held
};
// The code and courses of these are on the disc; only their entries in the event lists were removed. The race
// settings are those of the closest event the disc does list.
constexpr const char *kEverywhere = "Anoka Ashland Baxter Dennison Dundas Eagan Gilroy Hampton Hastings Kenyon Mankato Welch Woodly";
constexpr const char *kAllButWelch = "Anoka Ashland Baxter Dennison Dundas Eagan Gilroy Hampton Hastings Kenyon Mankato Woodly";  // Welch has no trailer or figure-8 layout
constexpr uint32_t kEverythingRace = 0x00142928;
constexpr Cut kCut[] = {
    {{"Stunt Man", "stuntman", 0x0C00011B, "Take every jump and ring before time runs out."}, "Ashland Baxter Dennison Eagan Hampton Hastings Kenyon Mankato Woodly",
     "time_limit=120;max_cars=1;laps=1;draw_helper_arrow=yes"},
    {{"Jump Race, Old Course", "jump_race", 0x210E, "The first version of the jump course. Finish first to win."}, "Anoka Hastings", "external_table=c_jump_race;laps=30;max_cars=8"},
    {{"Backward Race", "bwd_race", 0x02002109, "Drive the whole race in reverse. Finish first to win."}, "Ashland Dennison", "external_table=c_backwards_race;laps=40;max_cars=10"},
    {{"Reverse Race", "reverse_race", 0x0020210D, "Race the track the other way around. Finish first to win."}, kEverywhere, "external_table=c_normal_race;laps=40;max_cars=14"},
    {{"Figure-8 Trailer Race", "figure8_trailer_race", 0x01002906, "Pull a trailer around a track that crosses itself. Finish first to win."}, kAllButWelch, "external_table=c_figure8_race;laps=50;max_cars=8"},
    // The disc lists it for split-screen only, with two cars and a start of its own on every track.
    {{"Capture the Flag", "capture", 0x18006222, "Find the flag, grab it and get away with it. Most points wins."}, kAllButWelch, "external_table=c_capture;max_cars=8"},
    // Not from the disc: its trailer, whip-around and shortcut flags in one type, on the jump course.
    {{"Everything Race", "everything_race", kEverythingRace, "Trailers, jumps and the shortcut, and you turn around every lap. Finish first to win."}, kAllButWelch, "external_table=c_jump_race;laps=30;max_cars=8"},
};

// Where the flag starts, and the surface where the disc asks for one, as the disc's split-screen lists have them.
struct FlagStart { const char *track, *settings; };
constexpr FlagStart kFlagStarts[] = {
    {"Anoka", "start_point=+0.0, +0.0"}, {"Ashland", "start_point=-303.3, -14.3"}, {"Baxter", "start_point=+0.0, 70.0;opt_terrain=2"},
    {"Dennison", "start_point=+49.0, +0.0;opt_terrain=6"}, {"Dundas", "start_point=-60.0, +0.0"}, {"Eagan", "start_point=-68.1, -15.6;opt_terrain=2"},
    {"Gilroy", "start_point=-64.3, +0.0"}, {"Hampton", "start_point=+54.0, -18.0"}, {"Hastings", "start_point=+9.5, +26.5"},
    {"Kenyon", "start_point=-5.7, -59.1;opt_terrain=6"}, {"Mankato", "start_point=-55.4, +10.2"}, {"Woodly", "start_point=-66.5, +0.0"},
};

const Cut *cut(const std::string &event) {
    for (const Cut &c : kCut) if (ieq(event, c.shown.name)) return &c;
    return nullptr;
}

const dares::Dare *g_dare = nullptr;
const Cut *g_cut = nullptr;
std::string g_track;
int g_loaded_drivers = 0;
uint32_t g_section = 0;  // the selected Eve's section, once loaded

void put_text(uint32_t at, const std::string &s) { for (size_t i = 0; i <= s.size(); ++i) ee_w8(at + uint32_t(i), i < s.size() ? uint8_t(s[i]) : 0); }

// A section of the event lists the game has loaded, by the values it must have. The lists hold every mode's Eves.
uint32_t listed_eve(std::initializer_list<std::pair<const char *, std::string>> want) {
    const uint32_t roots = std::min(ee_r32(kRootCount), 32u);
    for (uint32_t r = 0; r < roots; ++r) {
        uint32_t count = 0;
        const uint32_t sections = battle_events_sections(ee_r32(kRoots + r * 4), count);
        for (uint32_t i = 0; i < count; ++i) {
            const uint32_t s = sections + i * 0x1C;
            if (std::all_of(want.begin(), want.end(), [&](const auto &w) { return ieq(battle_events_value(s, w.first), w.second); })) return s;
        }
    }
    return 0;
}

// Harder or easier drivers change the one number the dare's own list has for them. The list stays loaded, so the
// original value goes back first.
void set_driver_speed(uint32_t eve_section) {
    static uint32_t changed = 0, original = 0;
    constexpr uint32_t at = battle_layout::kSpecialEvent + battle_layout::kSpecialEventSize - 16;
    if (changed && ee_r32(changed) == at) ee_w32(changed, original);  // unless its list is already gone
    changed = 0;
    if (!g_loaded_drivers) return;
    const uint32_t contest = battle_events_child(eve_section, "@contest");
    const uint32_t slot = contest ? battle_events_value_slot(contest, "speed_factor") : 0;
    if (!slot) return;
    char text[16];
    std::snprintf(text, sizeof text, "%.2f", std::atof(battle_events_value(contest, "speed_factor").c_str()) + 0.12 * g_loaded_drivers);
    put_text(at, text);
    changed = slot;
    original = ee_r32(slot);
    ee_w32(slot, at);
}

// The list entry of a cut event, written the way the disc's lists are.
uint32_t write_cut_eve() {
    std::string stem, time = "12:00", terrain, league = "Dirt";
    const uint32_t eves = std::min(ee_r32(kEveCount), kEveCapacity);
    for (uint32_t i = 0; i < eves; ++i) {
        const uint32_t e = kEves + i * kEveStride, section = ee_r32(e + 0x80);
        char name[40]{};
        ee_read_string(e + 0x28, name, sizeof name);
        if (!ieq(name, g_track)) continue;
        stem = battle_events_value(section, "track");
        if (const auto t = battle_events_value(section, "time"); !t.empty()) time = t;
        terrain = battle_events_value(section, "terrain_mask");
        break;
    }
    if (stem.empty()) return 0;
    eod::cooker::KeyValueSection eve{"eve", "", {{"@contest", "$0000$contest"}, {"car_class", "midsize"}, {"date", "8/2"}, {"league", league}, {"mode", "challenge"}, {"name", g_track}}};
    if (!terrain.empty()) eve.pairs.emplace_back("terrain_mask", terrain);
    eve.pairs.emplace_back("time", time);
    eve.pairs.emplace_back("track", stem);
    eod::cooker::KeyValueSection contest{"$0000$contest", "", {{"event_type", g_cut->shown.type}, {"skill_range", ".15"}, {"speed_factor", ".80"}}};
    std::string settings = g_cut->settings;
    if (g_cut->shown.type_id == 0x18006222)
        for (const FlagStart &f : kFlagStarts) if (ieq(g_track, f.track)) settings += std::string(";") + f.settings;
    for (size_t at = 0; at < settings.size();) {
        const size_t end = std::min(settings.find(';', at), settings.size()), eq = settings.find('=', at);
        contest.pairs.emplace_back(settings.substr(at, eq - at), settings.substr(eq + 1, end - eq - 1));
        at = end + 1;
    }
    std::sort(contest.pairs.begin(), contest.pairs.end());
    const auto bytes = eod::cooker::writer::write_table({eve, contest}, 1);
    if (bytes.size() > battle_layout::kSpecialEventSize) return 0;
    const uint32_t base = battle_layout::kSpecialEvent;
    for (size_t i = 0; i < bytes.size(); ++i) ee_w8(base + uint32_t(i), bytes[i]);
    if (!battle_events_relocate_table(base, uint32_t(bytes.size()))) return 0;
    uint32_t count = 0;
    return battle_events_sections(base, count);
}

// Stunt Man sits just past the end of the list of event types, among the ones the disc's makers dropped. Taking the
// place of the end mark puts it, and nothing after it, back in the list every lookup reads.
void list_stunt_man() {
    constexpr uint32_t kEnd = 0x003C3BFC, kStuntMan = 0x003C3C08;  // {type, name, shown name}
    if (ee_r32(kEnd)) return;
    for (uint32_t i = 0; i < 12; i += 4) ee_w32(kEnd + i, ee_r32(kStuntMan + i));
    // After it, over the ones that stay dropped: the types that are ours.
    const uint32_t text = kStuntMan + 24;
    static constexpr char kName[] = "everything_race", kShown[] = "Everything Race";
    put_text(text, kName);
    put_text(text + 16, kShown);
    ee_w32(kStuntMan, kEverythingRace);
    ee_w32(kStuntMan + 4, text);
    ee_w32(kStuntMan + 8, text + 16);
    ee_w32(kStuntMan + 12, 0);
}

void load_selected() {
    g_section = 0;
    if (g_cut) list_stunt_man();
    if (!g_dare && !g_cut) { set_driver_speed(0); return; }
    const uint32_t mode = ee_r32(kMode), index = ee_r32(kEveCount);
    if ((mode != kActionMode && mode != kSplitMode) || index >= kEveCapacity) return;
    const uint32_t section = g_cut ? write_cut_eve()
                                   : listed_eve({{"mode", "challenge"}, {"champion_page", std::to_string(g_dare->circuit)}, {"display_order", std::to_string(g_dare->order)}});
    if (!section) { std::fprintf(stderr, "[SESSION] the event list has no %s\n", g_cut ? g_cut->shown.name : dares::event_name(*g_dare).c_str()); return; }
    set_driver_speed(g_dare ? section : 0);
    // The reader wants a race first in every other mode's Eves.
    ee_w32(kMode, kDareMode);
    call(f_00123B98, kEves + index * kEveStride, index, section);
    ee_w32(kMode, mode);
    ee_w32(kEveCount, index + 1);
    g_section = section;
}
const bool g_registered = [] { battle_events_add_loader(&load_selected); return true; }();
}  // namespace

bool known(const std::string &event) { return dares::find(event) || cut(event); }
std::string plain_name(const std::string &event) {
    if (!dares::find(event)) return event;
    std::string n = event.substr(event.find(": ") + 2);
    static constexpr const char *kPlain[][2] = {{"Suicide Surprise", "Suicide Race"}, {"No Rules Race", "Jump Race"}, {"Figure 8 Jump Race", "Figure-8 Jump Race"}, {"Push Off", "Push-Off"},
        {"Point to Point", "Point-To-Point Race"}, {"Trailer Derby", "Trailer Race"}, {"Figure 8 Bus Race", "Figure-8"}, {"The Gauntlet", "Gauntlet"}, {"The Gauntlet 2", "Gauntlet"}, {"Soccer", "Soccer Match"}};
    for (const auto &p : kPlain) if (n == p[0]) return p[1];
    return n;
}
bool select(const std::string &event, const std::string &track) {
    const dares::Dare *dare = dares::find(event);
    const Cut *c = dare ? nullptr : cut(event);
    const int drivers = dare ? dares::g_drivers : 0;
    dares::g_drivers = 0;
    if (dare == g_dare && c == g_cut && drivers == g_loaded_drivers && (!c || ieq(track, g_track))) return false;
    g_loaded_drivers = 0;
    set_driver_speed(0);  // while the list it changed is still there
    g_dare = dare;
    g_cut = c;
    g_track = track;
    g_loaded_drivers = drivers;
    return true;
}
int eve() {
    if (!g_section) return -1;
    const uint32_t n = std::min(ee_r32(kEveCount), kEveCapacity);
    for (uint32_t i = 0; i < n; ++i) if (ee_r32(kEves + i * kEveStride + 0x80) == g_section) return int(i);
    return -1;
}
std::vector<const Restored *> restored_on(const std::string &track) {
    std::vector<const Restored *> out;
    for (const Cut &c : kCut) if ((" " + std::string(c.tracks) + " ").find(" " + track + " ") != std::string::npos) out.push_back(&c.shown);
    return out;
}
const Restored *restored(const std::string &event) { const Cut *c = cut(event); return c ? &c->shown : nullptr; }
const std::vector<const Restored *> &all_restored() {
    static const std::vector<const Restored *> all = [] { std::vector<const Restored *> v; for (const Cut &c : kCut) v.push_back(&c.shown); return v; }();
    return all;
}
std::vector<std::string> tracks_of(const std::string &event) {
    std::vector<std::string> out;
    const Cut *c = cut(event);
    for (const char *p = c ? c->tracks : ""; *p;) { const char *end = std::strchr(p, ' '); out.emplace_back(p, end ? size_t(end - p) : std::strlen(p)); p += out.back().size() + (end ? 1 : 0); }
    return out;
}
}  // namespace special_events
