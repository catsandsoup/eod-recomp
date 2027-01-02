// Direct session start. See session_start.h and docs RACE_SETUP_MAP.md.
//
// Guest facts used (SLUS_209.10):
//   0x2BEC08  title screen (start.lyt); returns 1 when passed
//   0x2A1298  main menu (main.lyt: Single Race/Career/Multiplayer/...), called by the main loop 0x2A2720
//   0x2A2C98  GameDoSingle: Action single player session driver
//   0x2A75E0  GameDoSingle car-select screen: (u32 *car_number, 0) -> nonzero = proceed
//   0x2C7340  GameDoSingle track-select screen: (i32 *eve, i32 *aux, Options *) -> nonzero = proceed
//   0x2A3220  GameDoHeadToHead: multiplayer session driver (MenuDoRace 'multi', 0x2C0E10)
//   0x2B7710  GameDoHeadToHead join/car screen: (i32 *players, i32 cars[]) -> 1 = back, else play;
//             then 0x2A30B0 runs the same track screen (0x2C7340) and event setup (0x120650)
//   0x120650  per-event setup (EveTracker at 0x3C4BF8 -> contest -> roster -> session description)
//   0x120BE8  SelectEvent(pos): tracker vtable +0x14 (0x121850: pending = pos) then 0x3C4BE8 = 1, the flag the in-world event list sets
#include "play_stats.h"
#include "extras.h"
#include "added_car_files.h"
#include "mod_cars.h"
#include "mod_tracks.h"
#include "special_events.h"
#include "vfs/custom_map.h"
#include "core/engine.h"  // src/core: cooked track for the session
#include "session_start.h"
#include "native_garage.h"
#include "career_upgrades.h"
#include "battle_bots.h"
#include "field_plan.h"
#include "special_chassis.h"
#include "battle_layout.h"
#include "battle_events.h"
#include "netplay_hooks.h"
#include "netplay_impact_fixture.h"
#include "decomp_hud_audio_cam.h"
#include "match_hooks.h"
#include "match_rules.h"
#include "mutator_engine.h"
#include "mutator_hooks.h"
#include "race_results.h"
#include "eve_tracker.h"
#include "decomp_session_eve.h"
#include "online_career_eve.h"

#include "core/host_file.h"
#include "ui/overlay.h"  // overlay_platform_mods_root
#include "core/config.h"
#include "platform/pad_script.h"
#include "core/cpu.h"
#include "core/eod_tracy.h"
#include "core/log.h"
#include "core/memory.h"

#include <cctype>
#include <cstdio>
#include <algorithm>
#include <map>
#include <memory>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include "../runtime/core/original_menus.h"
#include <vector>

void race_replay_run();    // src/race_replay.cpp
void gs_overlay_redraw();  // runtime/gs/gs.cpp: the menu over the last picture
void overlay_ask_pause();  // runtime/ui/overlay.h

extern "C" {
void port_002A1298(void);
void port_002BEC08(void);
void port_00270C10(void);
void port_002C7340(void);
void port_002A75E0(void);
void f_00116558_orig(void);
}
extern uint64_t kernel_vblank_count();
void arcade_mod_badges_run_menu(uint32_t caller, void (*run_menu)());
extern "C" {
void port_00120650(void);
void f_00120FB8_orig(void);
void port_0010BBA0(void);
void port_001039B0(void);
void f_001766F8(void);
void f_002031F8(void);
void f_002DE1F8(void);
void f_00175648(void);
void f_001147C8(void);
void f_0035C3F8(void);  // FrameWaitVblank (vblank / draw completion)
void f_0038FF40(void);  // PadRead(port, slot, out)
void f_002A2C98(void);
void port_0013D448(void);
void f_002A3220(void);
void f_002B9858(void);
void f_002E66B8(void);
void f_002E66D8(void);
void f_002E66F8(void);
void f_00335110(void);
void f_003356D0(void);
void f_00119428(void);
void f_00128CB0(void);
void f_002C1338(void);
void f_00120BE8(void);
void f_001252C0(void);
void f_00123958(void);
void f_001255A0(void);
void f_0012CC40(void);
void f_002E06A0(void);
void f_002E0AF8(void);
void f_002E0098(void);
}
static void (*g_paint_sync_hook)(void) = nullptr;
extern "C" void session_set_paint_sync_hook(void (*fn)(void)) {
    g_paint_sync_hook = fn;
}

namespace {
constexpr uint32_t kMode = 0x003C4C04, kEveCount = 0x003C4CF4, kContestCount = 0x003C4CF8;
constexpr uint32_t kEves = 0x003C4D08, kEveStride = 0x84;
constexpr uint32_t kVehicleTable = 0x003CBEE4, kVehicleCount = 0x00439704, kVehicleStride = 0x54;
constexpr uint32_t kTrackerPtr = 0x003C4BF8, kTrackerCount = 0xC, kTrackerList = 0x1798;
constexpr uint32_t kFlags = 0x003C4190;  // bit 0 is held set for the duration of a single player session
constexpr uint32_t kActionMode = 0x12F;
constexpr uint32_t kHeadToHeadMode = 0x131;
constexpr uint32_t kSessionEventType = battle_layout::setup_off(0x9A4), kSessionLaps = battle_layout::setup_off(0x9B0),
                   kSessionContest = battle_layout::setup_off(0x9D0);
constexpr uint32_t kLapRaceFlag = 0x100;
// World initialization copies session+0x990 to 0x495BE0. The retail AI
// strength lookup at 0x15F4D8 reads offset 0x28 and accepts levels 0..4.
constexpr uint32_t kSessionAIStrength = battle_layout::setup_off(0x990) + 0x28;
constexpr uint32_t kHardAIStrength = 4;

bool ieq(const std::string &a, const std::string &b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i)
        if (std::tolower((unsigned char)a[i]) != std::tolower((unsigned char)b[i])) return false;
    return true;
}
std::string trim(std::string s) {
    size_t b = 0, e = s.size();
    while (b < e && std::isspace((unsigned char)s[b])) ++b;
    while (e > b && std::isspace((unsigned char)s[e - 1])) --e;
    return s.substr(b, e - b);
}
std::string lower(std::string s) { for (char &c : s) c = (char)std::tolower((unsigned char)c); return s; }
std::string guest_text(uint32_t a, size_t limit = 40) {
    std::string out;
    while (a && a < EE_RAM_SIZE && out.size() < limit) { char c = (char)ee_r8(a++); if (!c) break; out.push_back(c); }
    return out;
}
std::string eve_track_name(uint32_t eve) {
    if (!g_ram || eve >= ee_r32(kEveCount)) return {};
    const uint32_t rec = kEves + eve * kEveStride;
    std::string stem = guest_text(rec + 8, 32);
    return !stem.empty() ? stem : guest_text(rec + 0x28, 40);
}
bool number(const std::string &s, long &v) {
    if (s.empty()) return false;
    char *end; v = std::strtol(s.c_str(), &end, 0);
    return *end == 0;
}

// Calls a generated guest function with up to four integer arguments and returns $v0,
// leaving the caller's register file as it was (the same pattern battle_bots.cpp uses).
uint32_t native(void (*fn)(void), std::initializer_list<uint32_t> args = {}) {
    const EEState saved = g_ee;
    int r = 4;
    for (uint32_t a : args) g_ee.r[r++].ud[0] = a;
    fn();
    const uint32_t v0 = g_ee.r[2].uw[0];
    g_ee = saved;
    return v0;
}

struct Plan {
    bool requested = false, armed = false;
    SessionRequest req;
    uint32_t eve = 0, contest = 0xFFFFFFFFu, car = 0;
    bool car_done = false, track_done = false, event_done = false;
    bool players_done = false;  // humans > 1: the head-to-head join/car screen was answered
    bool mode_answered = false;   // online: the Arcade single/multi prompt was answered once
    bool net = false;   // online event (lobby START)
    std::string net_track;
    bool direct = false; // online event with track, event and car chosen in the lobby: every native screen is auto-answered
    // mode=career: the main menu answers Career once; the Career's opening screens are answered until the hub
    // has said Drive Around (then src/career_warp.cpp takes over in free roam).
    bool career = false, career_entered = false, career_driving = false;
} P;

PendingOfflineMatch g_pending_offline{};
// Offline party-preset/custom-mode layer (storm circle, banners, per-slot roles; mutator_native_bridge.cpp
// builds it at world construct 0x20FD48): stop it the moment an offline match is quit or restarted, so no
// overlay outlives the race world. Online matches are torn down by the netplay session.
void end_offline_match_layers() {
    if (netplay_hooks::event_active && netplay_hooks::event_active()) return;
    mutator_hooks::on_world_tick = nullptr;
    mutator::engine().reset_match();
    match_rules::set_active({});
}

PendingCareerWarp g_career_warp{};
unified_results::RaceResults g_finished_results;  // standings of the offline match that just ended (0x10BBA0)
bool g_finished_results_ready = false;
SessionTransition g_pending_transition{};
bool g_unwind_active = false;
bool g_unwind_career = false;
bool g_in_career_eve = false;
int g_unwind_watchdog_frames = 0;
uint32_t g_active_menu_caller = 0u;
bool g_leave_hub_menu = false;
inline bool paint_shop_jump_pending() {
    if (!g_ram || g_unwind_career || g_unwind_active || ee_r32(0x003D93A8u) == 0u) return false;
    const uint32_t requested = ee_r32(0x003D81C4u);
    if (requested == 0xFFFFFFFFu) return false;
    // The original PaintShopRun asks CDBupgr for a vehicle tuning block by
    // vehicle ID, never by slot index. Reject stale IDs before interrupting
    // Homebase; the retail loader asserts when no matching owned car exists.
    const uint32_t cdb_addr = ee_r32(0x003D9398u);
    if (requested != 0 && cdb_addr >= 0x100000u && (cdb_addr & 3u) == 0u &&
        cdb_addr <= EE_RAM_SIZE - sizeof(eod::CDBupgr)) {
        const auto* cdb = reinterpret_cast<const eod::CDBupgr*>(ee_ptr(cdb_addr));
        const uint32_t native_count = std::min(cdb->car_count, 4u);
        for (uint32_t slot = 0; slot < native_count; ++slot) {
            if (cdb->cars[slot].vehicle_id == requested) return true;
        }
    }
    std::fprintf(stderr, "[PAINT_STUDIO] ignoring invalid retail Paint Shop vehicle ID %u\n", requested);
    ee_w32(0x003D81C4u, 0xFFFFFFFFu);
    ee_w32(0x003D93A8u, 0u);
    return false;
}
bool g_eve_quit = false;
unified_results::RaceResults g_eve_results;
bool g_eve_results_ready = false;
EEStateKind g_ee_state = EEStateKind::Boot;
void (*g_online_transition_handler)(const SessionTransition &) = nullptr;
void (*g_hub_arrival_handler)() = nullptr;
std::string g_launch_error;  // why the last offline launch could not start, for the hub
void arm_offline_match_plan(const PendingOfflineMatch &m);

void log(const char *fmt, uint32_t a = 0, uint32_t b = 0, uint32_t c = 0) {
    std::fprintf(stderr, "[SESSION] ");
    std::fprintf(stderr, fmt, a, b, c);
    std::fprintf(stderr, "\n");
}

// Eve (track meet) by track: display name first (it is what the player sees), then the
// internal id; this keeps "Welch" on the real Welch Eve rather than "test: Welch Dirt".
int find_eve(const std::string &track) {
    std::string t = trim(track);
    if (const auto *added = mod_tracks::find(t)) t = added->stem;
    const size_t slash = t.find_last_of("/\\");
    if (slash != std::string::npos) t = t.substr(slash + 1);
    if (t.size() > 4 && ieq(t.substr(t.size() - 4), ".trk")) t = t.substr(0, t.size() - 4);
    static const struct { const char *alias; const char *canonical; } kTrackAliases[] = {
        {"afton", "Woodly"}, {"woodly", "Woodly"},
        {"emptyt_1", "EmptyTrack"}, {"emptytrack", "EmptyTrack"},
        {"homeba_1", "HomeBase"}, {"homebase", "HomeBase"},
        {"spring_1", "Springfield"}, {"springfield", "Springfield"},
        {"dennis_1", "Dennison"}, {"dennison", "Dennison"},
        {"hastin_1", "Hastings"}, {"hastings", "Hastings"},
        {"mankat_1", "Mankato"}, {"mankato", "Mankato"},
        {"bemidj_1", "Bemidji"}, {"bemidji", "Bemidji"},
    };
    std::string canonical = t;
    for (const auto &a : kTrackAliases) {
        if (ieq(t, a.alias)) { canonical = a.canonical; break; }
    }
    const uint32_t n = ee_r32(kEveCount);
    for (const std::string & query : {canonical, t}) {
        for (int pass = 0; pass < 2; ++pass)
            for (uint32_t i = 0; i < n && i < 64; ++i) {
                const uint32_t e = kEves + i * kEveStride;
                if (ieq(guest_text(e + (pass ? 8 : 0x28), 63), query)) return (int)i;
            }
    }
    return -1;
}

// The world, and for a track added by a mod its Eve, for the next session. Guest thread.
void request_world(const std::string &track) {
    if (const auto map = eod::vfs::active_map(); map && !map->visual_track.empty()) return eod::engine::request_world_track(map->visual_track);
    if (const auto *t = mod_tracks::find(trim(track))) eod::engine::request_added_track(t->stem, t->archive, t->key);
    else eod::engine::request_track(track);
}
// The game's own order: let go of the lists it holds (0x1255A0), then read them again. It notes every list it opens in a
// table of 32 with the Eve count right behind it, so reading again without letting go ends in "Too many eves".
void reload_action_eves() {
    if (ee_r32(0x003C4CF0)) native(f_001255A0);
    native(f_00123958);
}
void load_action_eves(const std::string &track, const std::string &event) {
    const bool added = mod_tracks::select(trim(track)), special = special_events::select(event, trim(track));
    if (added || special || ee_r32(kEveCount) == 0 || ee_r32(kMode) != kActionMode) reload_action_eves();
}
// The Eve that holds an event: its own for a dare or a cut event (src/special_events.h), else the track's.
int find_event_eve(const std::string &track, const std::string &event) {
    return special_events::known(event) ? special_events::eve() : find_eve(track);
}

// EmptyTrack is a hidden developer Eve. Its sole retail contest is a 100-lap
// normal race. Only a creator map mounted on this physical arena may offer it.
bool blank_creator_eve(int eve) {
    if (eve < 0 || !ieq(guest_text(kEves + eve*kEveStride + 8, 32), "EmptyTrack")) return false;
    const auto map = eod::vfs::active_map();
    return map && map->replace_retail_spawns && find_eve(map->base_arena) == eve;
}

bool has_active_contest(uint32_t eve) {
    // The first contest lookup after the picker (0x1252F0) requires an
    // enabled record for this Eve, even when the event is chosen manually.
    const uint32_t n = std::min(ee_r32(kContestCount), battle_layout::kContestCapacity);
    for (uint32_t i = 0; i < n; ++i) {
        const uint32_t record = battle_layout::kContestTable + i * battle_layout::kContestStride;
        if (ee_r32(record + 4) == eve && ee_r32(record + 36)) return true;
    }
    return false;
}

bool head_to_head_track_visible(uint32_t eve_record) {
    // The retail list builder (0x2C71B0) reads the Eve's "hidden" attribute
    // through the section vtable before the picker tests the profile lock.
    constexpr uint32_t kHiddenKey = 0x0041A660;
    const uint32_t section = ee_r32(eve_record + 0x80);
    if (!section) return false;
    const uint32_t vtable = ee_r32(section);
    const EEFunc get_string = ee_lookup_func(ee_r32(vtable + 0x18));
    if (!get_string) return false;
    const std::string hidden = guest_text(native(get_string, {section, kHiddenKey, 0}));
    if (ieq(hidden, "yes")) return false;
    if (!ieq(hidden, "until_career_done")) return true;
    native(f_002E06A0);
    const bool career_done = native(f_002E0AF8) != 0;
    native(f_002E0098);
    return career_done;
}

const char *head_to_head_track_unavailable(int eve) {
    if (ee_r32(kMode) != kHeadToHeadMode) return "head-to-head catalog is inactive";
    if (eve < 0) return "absent from head-to-head catalog";
    if (!has_active_contest((uint32_t)eve)) return "no active contest";
    const uint32_t record = kEves + (uint32_t)eve * kEveStride;
    if (!head_to_head_track_visible(record)) return "hidden in native picker";
    if (!native(f_0012CC40, {record + 0x28})) return "locked in native picker";
    return nullptr;
}

std::string canonical_contest_alias(const std::string &name) {
    const std::string n = lower(trim(name));
    static const struct { const char *alias; const char *canonical; } kAliases[] = {
        {"normal", "No-Rules Race"},
        {"normal_race", "No-Rules Race"},
        {"c_normal_race", "No-Rules Race"},
        {"no rules race", "No-Rules Race"},
        {"no-rules race", "No-Rules Race"},
        {"fig8jump", "Figure-8 Jump Race"},
        {"figure8_jump_race", "Figure-8 Jump Race"},
        {"c_figure8_jump_race", "Figure-8 Jump Race"},
        {"figure 8 jump race", "Figure-8 Jump Race"},
        {"figure-8 jump race", "Figure-8 Jump Race"},
        {"fig8", "Figure-8"},
        {"figure8_race", "Figure-8"},
        {"c_figure8_race", "Figure-8"},
        {"figure 8", "Figure-8"},
        {"figure-8", "Figure-8"},
        {"figure 8 race", "Figure-8"},
        {"figure-8 race", "Figure-8"},
        {"road_race", "Jump Race"},
        {"jump_race", "Jump Race"},
        {"c_road_race", "Jump Race"},
        {"c_jump_race", "Jump Race"},
        {"jump race", "Jump Race"},
        {"demo_derby_contest", "Demolition Derby"},
        {"demo_derby", "Demolition Derby"},
        {"kill_derby", "Demolition Derby"},
        {"c_kill_derby", "Demolition Derby"},
        {"demolition derby", "Demolition Derby"},
        {"knockout_contest", "Knockout"},
        {"kill_knock", "Knockout"},
        {"c_kill_knock", "Knockout"},
        {"knockout", "Knockout"},
        {"pushoff_contest", "Push-Off"},
        {"kill_push", "Push-Off"},
        {"pushoff", "Push-Off"},
        {"c_pushoff", "Push-Off"},
        {"push-off", "Push-Off"},
        {"save_ring", "Suicide Race"},
        {"c_save_ring", "Suicide Race"},
        {"suicide", "Suicide Race"},
        {"suicide_race", "Suicide Race"},
        {"c_suicide_race", "Suicide Race"},
        {"suicide race", "Suicide Race"},
        {"stop_and_go", "Stop-and-Go"},
        {"stop_and_go_race", "Stop-and-Go"},
        {"c_stop_and_go_race", "Stop-and-Go"},
        {"stop and go", "Stop-and-Go"},
        {"stop-and-go", "Stop-and-Go"},
        {"stop & go", "Stop-and-Go"},
        {"shortcut", "Shortcut Race"},
        {"shortcut_race", "Shortcut Race"},
        {"c_shortcut_race", "Shortcut Race"},
        {"shortcut race", "Shortcut Race"},
        {"flag_pole", "Flagpole Race"},
        {"flagpole_race", "Flagpole Race"},
        {"c_flagpole_race", "Flagpole Race"},
        {"flagpole race", "Flagpole Race"},
        {"flag pole", "Flagpole Race"},
        {"whip", "Whip-Around"},
        {"whip_around_race", "Whip-Around"},
        {"c_whip_around_race", "Whip-Around"},
        {"whip-around", "Whip-Around"},
        {"whip around", "Whip-Around"},
        {"chain_race", "Chain Race"},
        {"chain race", "Chain Race"},
        {"fwd_bwd_race", "Forward-Backward"},
        {"c_fwd_bwd_race", "Forward-Backward"},
        {"forward-backward", "Forward-Backward"},
        {"forward backward", "Forward-Backward"},
        {"last_man_race", "Last Man"},
        {"c_last_man_race", "Last Man"},
        {"last man", "Last Man"},
        {"last man race", "Last Man"},
        {"school_bus", "School Bus"},
        {"c_school_bus", "School Bus"},
        {"school bus", "School Bus"},
        {"school bus race", "School Bus"},
        {"trailer_race", "Trailer Race"},
        {"c_trailer_race", "Trailer Race"},
        {"trailer race", "Trailer Race"},
        {"pointtopoint", "Point-to-Point"},
        {"c_pointtopoint", "Point-to-Point"},
        {"point-to-point", "Point-to-Point"},
        {"point to point", "Point-to-Point"},
        {"detention", "Detention"},
        {"c_detention", "Detention"},
        {"gauntlet", "Gauntlet"},
        {"c_gauntlet", "Gauntlet"},
        {"red_rover", "Red Rover"},
        {"c_red_rover", "Red Rover"},
        {"red rover", "Red Rover"},
        {"wrangle", "Wrangler"},
        {"c_wrangle", "Wrangler"},
        {"wrangler", "Wrangler"},
        {"capture", "Downtown"},
        {"c_capture", "Downtown"},
        {"downtown", "Downtown"},
        {"stuntman", "Daredevil"},
        {"c_stuntman", "Daredevil"},
        {"daredevil", "Daredevil"},
        {"battle", "Battle"},
        {"c_battle", "Battle"},
        {"battle (free roam)", "Battle"},
        {"free roam (battle solo)", "Battle"},
        {"free roam", "Battle"},
    };
    for (const auto &a : kAliases) {
        if (n == a.alias) return a.canonical;
    }
    return name;
}

bool is_battle_request_name(const std::string &name) {
    const std::string n = lower(trim(name));
    return n == "battle" || n == "c_battle" || n == "free roam" ||
           n.rfind("battle (", 0) == 0 || n.rfind("free roam", 0) == 0;
}

// Contest (event) of an Eve by name or "#<position>"; position is the order of the Eve's
// contests in the contest table, which is the EveTracker list order.
int find_contest(uint32_t eve, const std::string &name) {
    const uint32_t n = ee_r32(kContestCount);
    if (special_events::known(name)) {  // the only one of its Eve
        for (uint32_t c = 0; c < n && c < battle_layout::kContestCapacity; ++c)
            if (ee_r32(battle_layout::kContestTable + c * battle_layout::kContestStride + 4) == eve) return (int)c;
        return -1;
    }
    long want = -1;
    if (!name.empty() && name[0] == '#') number(name.substr(1), want);
    const std::string canonical = canonical_contest_alias(name);
    long pos = 0;
    int first_battle = -1;
    int battle_8 = -1;
    int battle_4 = -1;
    int first_contest = -1;
    for (uint32_t c = 0; c < n && c < battle_layout::kContestCapacity; ++c) {
        const uint32_t cp = battle_layout::kContestTable + c * battle_layout::kContestStride;
        if (ee_r32(cp + 4) != eve) continue;
        if (first_contest < 0) first_contest = (int)c;
        if (want >= 0) { if (pos++ == want) return (int)c; continue; }
        const std::string have = guest_text(native(f_001252C0, {c}), 40);
        if (ieq(have, name) || ieq(have, canonical)) return (int)c;
        if (ieq(have, "Battle (8 AI)")) battle_8 = (int)c;
        else if (ieq(have, "Battle (4 AI)")) battle_4 = (int)c;
        else if (ieq(have, "Battle") && first_battle < 0) first_battle = (int)c;
        ++pos;
    }
    if (is_battle_request_name(name) || is_battle_request_name(canonical)) {
        if (battle_8 >= 0) return battle_8;
        if (battle_4 >= 0) return battle_4;
        if (first_battle >= 0) return first_battle;
    }
    return -1;
}

// Vehicle number for "car" (model name or number) and 0-based paint among that model's records.
long find_car(const std::string &car, int paint) {
    const uint32_t table = ee_r32(kVehicleTable), n = ee_r32(kVehicleCount);
    if (!table || n == 0 || n > 4096) return -1;
    std::string c = trim(car);
    if (c.size() > 4 && ieq(c.substr(c.size() - 4), ".car")) c = c.substr(0, c.size() - 4);
    static const struct { const char *alias; const char *canonical; } kCarAliases[] = {
        {"ambula", "Ambulance"}, {"ambula_1", "Ambulance"},
        {"bulldo", "Bulldog"},   {"bulldo_1", "Bulldog"},
        {"carrer", "Carrere"},   {"carrer_1", "Carrere"},
        {"fillmo", "Fillmore"},  {"fillmo_1", "Fillmore"},
        {"gladia", "Gladiator"}, {"gladia_1", "Gladiator"},
        {"gueril", "Guerilla"},  {"gueril_1", "Guerilla"},
        {"hurric", "Hurricane"}, {"hurric_1", "Hurricane"},
        {"mongoo", "Mongoose"},  {"mongoo_1", "Mongoose"},
        {"orbita", "Orbital"},   {"orbita_1", "Orbital"},
        {"school bus", "Bus"},   {"police", "Copcar"},
    };
    for (const auto &a : kCarAliases) {
        if (ieq(c, a.alias)) { c = a.canonical; break; }
    }
    long want = -1;
    if (number(c, want)) {
        for (uint32_t i = 0; i < n; ++i)
            if ((long)ee_r32(table + i * kVehicleStride + 4) == want) return want;
        return -1;
    }
    int seen = 0;
    long first_match = -1;
    for (uint32_t i = 0; i < n; ++i) {
        const uint32_t v = table + i * kVehicleStride;
        const std::string vname = guest_text(v + 8, 32);
        if (ieq(vname, c) || ieq(vname, car)) {
            if (first_match < 0) first_match = (long)ee_r32(v + 4);
            if (seen++ == paint) return (long)ee_r32(v + 4);
        }
    }
    return first_match;
}

std::vector<uint32_t> split_vehicle_numbers(uint32_t selected, size_t seats) {
    const uint32_t table = ee_r32(kVehicleTable), count = ee_r32(kVehicleCount);
    if (!table || !count || count > 4096) return {};

    std::string model;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t record = table + i * kVehicleStride;
        if (ee_r32(record + 4) != selected) continue;
        model = guest_text(record + 8, 32);
        break;
    }
    if (model.empty()) return {};

    std::vector<uint32_t> cars = {selected};
    for (uint32_t i = 0; i < count && cars.size() < seats; ++i) {
        const uint32_t record = table + i * kVehicleStride;
        const uint32_t number = ee_r32(record + 4);
        if (guest_text(record + 8, 32) == model &&
            std::find(cars.begin(), cars.end(), number) == cars.end())
            cars.push_back(number);
    }
    return cars;
}

}  // namespace
namespace session_catalog {
namespace {
std::vector<Track> g_disc_tracks;
bool g_ready = false;
// Disc tracks, then the ones added by mods. The UI thread reads while the guest thread publishes, so a published
// list is never changed or freed (one per mod library change).
std::vector<std::unique_ptr<const std::vector<Track>>> g_published;
std::atomic<const std::vector<Track> *> g_tracks{nullptr};
std::vector<std::unique_ptr<const std::vector<Vehicle>>> g_published_vehicles;
std::atomic<const std::vector<Vehicle> *> g_vehicles{nullptr};

void publish_vehicles() {
    const uint32_t table = ee_r32(kVehicleTable), nv = ee_r32(kVehicleCount);
    auto all = std::make_unique<std::vector<Vehicle>>();
    for (uint32_t i = 0; table && i < nv && nv <= 4096; ++i) {
        const uint32_t v = table + i * kVehicleStride;
        Vehicle e; e.number = ee_r32(v + 4); e.name = guest_text(v + 8, 32); e.record = v;
        // 111C78 asks 12A2F0 for vehicles with bit 0 set when appending trailers.
        e.is_trailer = (ee_r32(v + 0x44) & 1u) != 0 || (e.number >= 400 && e.number <= 413) ||
                       ieq(e.name.substr(0, std::min<size_t>(7, e.name.size())), "trailer") ||
                       ieq(e.name.substr(0, std::min<size_t>(6, e.name.size())), "camper") ||
                       ieq(e.name.substr(0, std::min<size_t>(7, e.name.size())), "caravan");
        e.car_class = ee_r32(v + 0x40);
        e.is_modded = !e.is_trailer && ((e.car_class >= 4) || (e.number >= 775 && e.number <= 789) || (e.number >= 800));
        if (const auto *s = mod_cars::series_of(e.number)) { e.series = s->name; e.title = added_car::label(e.number); }
        if (!e.name.empty()) all->push_back(std::move(e));
    }
    g_vehicles.store(all.get(), std::memory_order_release);
    g_published_vehicles.push_back(std::move(all));
}

void publish() {
    auto all = std::make_unique<std::vector<Track>>(g_disc_tracks);
    for (Track &t : *all)
        for (const auto *cut : special_events::restored_on(t.name)) {
            t.events.push_back(cut->name);
            t.event_types.push_back(cut->type_id);
        }
    for (const auto &added : mod_tracks::list()) {
        Track t;
        t.eve = -1;  // its Eve is loaded when it is picked (load_action_eves)
        t.name = added.name;
        t.note = added.note;
        for (const std::string &type : added.event_types) {
            // Names and type codes come from the disc track that has the event.
            static const std::map<std::string, std::string> kShown = {  // where the alias is not the name on the disc's list
                {"school_bus", "School Bus Race"}, {"stop_and_go_race", "Stop-and-Go Race"},
                {"last_man_race", "Last Man Race"}, {"fwd_bwd_race", "Forward-Backward Race"},
                {"detention", "Detention"}, {"kill_derby", "Demolition Derby"},
                {"wrangle", "Wrangling"}};
            const auto shown = kShown.find(type);
            const std::string event = shown != kShown.end() ? shown->second : canonical_contest_alias(type);
            const bool battle = event == "Battle";
            bool found = false;
            for (const Track &d : g_disc_tracks) {
                for (size_t i = 0; i < d.events.size() && (battle || !found); ++i) {
                    if (battle ? d.event_types[i] != 0x18000224u : !ieq(d.events[i], event)) continue;
                    t.events.push_back(d.events[i]);
                    t.event_types.push_back(d.event_types[i]);
                    if (battle) t.human_battle_contest = d.human_battle_contest;
                    found = true;
                }
                if (found) break;
            }
            if (!found) std::fprintf(stderr, "[SESSION] %s: unknown event '%s'\n", t.name.c_str(), type.c_str());
        }
        if (!t.events.empty()) all->push_back(std::move(t));
    }
    g_tracks.store(all.get(), std::memory_order_release);
    g_published.push_back(std::move(all));
}
}
bool ready() { return g_ready; }
const std::vector<Track> &tracks() {
    static const std::vector<Track> none;
    const auto *t = g_tracks.load(std::memory_order_acquire);
    return t ? *t : none;
}
void sync_added() {
    if (!g_ready) return;
    if (mod_tracks::sync()) publish();
    if (mod_cars::sync()) { mod_cars::apply(); publish_vehicles(); }
}
const Track *track_for_arena(const std::string &arena) {
    const int eve = find_eve(arena);
    // By name: Eve indices move when a mod's Eve is loaded.
    if (const auto *added = mod_tracks::find(arena)) {
        for (const auto &track : tracks()) if (track.name == added->name) return &track;
    }
    if (eve < 0) return nullptr;
    const std::string shown = guest_text(kEves + eve * kEveStride + 0x28, 40);
    for (const auto &track : tracks()) if (track.name == shown) return &track;
    if (blank_creator_eve(eve)) {
        static thread_local Track blank;
        blank = {eve, guest_text(kEves + eve*kEveStride + 0x28, 40), "Battle",
                 {kHumanBattle, "Battle"}, {0x18000224, 0x18000224}};
        return &blank;
    }
    return nullptr;
}
const std::vector<Vehicle> &vehicles() {
    static const std::vector<Vehicle> none;
    const auto *v = g_vehicles.load(std::memory_order_acquire);
    return v ? *v : none;
}
bool refresh() {
    if (g_ready) return true;
    if (ee_r32(kEveCount) == 0 || ee_r32(kMode) != kActionMode) reload_action_eves();
    const uint32_t n = ee_r32(kEveCount), contests = ee_r32(kContestCount);
    const uint32_t table = ee_r32(kVehicleTable), nv = ee_r32(kVehicleCount);
    if (n == 0 || n > 64 || !table || nv == 0 || nv > 4096) return false;
    g_disc_tracks.clear();
    for (uint32_t i = 0; i < n; ++i) {
        Track t; t.eve = (int)i; t.name = guest_text(kEves + i * kEveStride + 0x28, 40);
        if (t.name.empty() || ieq(t.name.substr(0, 5), "test:") || ieq(t.name, "test")) continue;   // developer test tracks
        for (uint32_t c = 0; c < contests && c < battle_layout::kContestCapacity; ++c) {
            const uint32_t cp = battle_layout::kContestTable + c * battle_layout::kContestStride;
            if (ee_r32(cp + 4) != i) continue;
            const std::string name = guest_text(native(f_001252C0, {c}), 40);
            if (!name.empty()) {
                constexpr uint32_t kBattle = 0x18000224;
                if (ee_r32(cp + 8) == kBattle) {
                    // Offer the human-only roster on any map with a Battle template.
                    // Prefer the stock contest and present it under its online name.
                    if (t.human_battle_contest.empty()) {
                        t.human_battle_contest = name;
                        t.events.push_back(kHumanBattle);
                        t.event_types.push_back(kBattle);
                    }
                    if (ieq(name, "Battle")) {
                        t.human_battle_contest = name;
                        continue;
                    }
                }
                t.events.push_back(name);
                t.event_types.push_back(ee_r32(cp + 8));
            }
        }
        if (!t.events.empty()) g_disc_tracks.push_back(t);
    }
    const bool ok = !g_disc_tracks.empty();
    if (ok) {
        mod_tracks::sync();
        publish();
        mod_cars::sync();
        mod_cars::apply();
        publish_vehicles();
        std::fprintf(stderr, "[SESSION] catalog: %zu tracks, %zu vehicles\n", tracks().size(), vehicles().size());
    }
    g_ready = ok;
    return g_ready;
}
bool is_online_driver_choice(const Vehicle &vehicle) {
    if (!vehicle.number || vehicle.name.empty() || vehicle.is_trailer ||
        (vehicle.number >= 400 && vehicle.number <= 413)) return false;
    constexpr size_t prefix_length = 7;
    const auto &name = vehicle.name;
    return !ieq(name.substr(0, prefix_length), "trailer") ||
           !std::all_of(name.begin() + prefix_length, name.end(),
                        [](char c) { return c >= '0' && c <= '9'; });
}

bool online_vehicle_is_drivable(uint32_t number) {
    const auto it = std::find_if(vehicles().begin(), vehicles().end(),
                                 [number](const Vehicle &vehicle) { return vehicle.number == number; });
    return it != vehicles().end() && is_online_driver_choice(*it);
}

std::vector<std::string> models() {
    std::vector<std::string> m;
    for (const auto &v : vehicles())
        if (is_online_driver_choice(v) && std::find(m.begin(), m.end(), v.name) == m.end())
            m.push_back(v.name);
    return m;
}
std::vector<uint32_t> paints(const std::string &model) {
    std::vector<uint32_t> p;
    for (const auto &v : vehicles())
        if (v.name == model && is_online_driver_choice(v)) p.push_back(v.number);
    return p;
}
void dump() {
    for (auto &t : tracks()) { std::fprintf(stderr, "[CATALOG] track %d '%s':", t.eve, t.name.c_str()); for (auto &e : t.events) std::fprintf(stderr, " [%s]", e.c_str()); std::fprintf(stderr, "\n"); }
    int k = 0;
    for (auto &v : vehicles()) {
        if (k++ > 40) break;
        std::fprintf(stderr, "[CATALOG] veh #%u '%s' raw:", v.number, v.name.c_str());
        for (uint32_t o = 0; o < 0x54; o += 4) std::fprintf(stderr, " %08x", ee_r32(v.record + o));
        std::fprintf(stderr, "\n");
    }
    std::fprintf(stderr, "[CATALOG] vehicles:");
    for (auto &v : vehicles()) std::fprintf(stderr, " #%u '%s'", v.number, v.name.c_str());
    std::fprintf(stderr, "\n");
    std::fprintf(stderr, "[CATALOG] %zu models\n", models().size());
}
}  // namespace session_catalog
namespace {
std::string vehicle_model(uint32_t number) {
    for (const auto &v : session_catalog::vehicles()) if (v.number == number) return v.name;
    return {};
}
// Offline the player's own switches, online the lobby's rules.
bool cheats_on() {
    using netplay_hooks::rule;
    return rule(netplay_hooks::Turbo, g_config.cheat_turbo) || rule(netplay_hooks::Chickens, g_config.cheat_chickens) || rule(netplay_hooks::Invincible, g_config.cheat_invincible) ||
           mutator::engine().has_config();
}
// Notes what is about to be played, so that the end of the race knows whether a dare was won fairly.
void begin_dare(int drivers = 0) {
    dares::Setup s;
    s.humans = std::max(1, P.req.humans);
    s.ai = P.req.ai;
    s.laps = P.req.laps;
    s.drivers = drivers;
    s.cars.push_back(vehicle_model(P.car));
    for (int i = 1; i < s.humans && i < 4; ++i)
        s.cars.push_back(!P.req.seat_cars[i].empty() ? P.req.seat_cars[i] : P.req.seat_vehicles[i] ? vehicle_model(P.req.seat_vehicles[i]) : s.cars[0]);
    s.cheats = cheats_on();
    dares::begin(P.req.event, s);
}

void start() {
    const char *text = std::getenv("EOD_DIRECT_START");
    auto map = eod::vfs::active_map();
    if (!map && (!text || !*text)) return;
    std::string err;
    if (text && *text && !session_parse(text, P.req, err)) {
        std::fprintf(stderr, "[SESSION] %s\n", err.c_str());
        return;
    }
    if (map) {
        P.req.mode = "action";
        P.req.track = map->base_arena;
        P.req.event = "Battle";
        P.req.ai = 0;
        if (P.req.car.empty()) P.req.car = "Rocket";
    }
    P.requested = true;
    match_rules::set_active(P.req.rules);
    if (P.req.mode == "career") {
        P.career = true;
        eod::engine::request_track("HomeBase");
        std::fprintf(stderr, "[SESSION] career start (the Career on the memory card, or a new one), then %s%s\n",
                     lower(P.req.place) == "here" ? "where it was saved" : career_place_name(career_place_index(P.req.place)),
                     P.req.eve >= 0 ? (", then Eve " + std::to_string(P.req.eve)).c_str() : "");
        return;
    }
    request_world(P.req.track);
    eod::engine::set_active_event(session_event_name(P.req));
    load_action_eves(P.req.track, P.req.event);
    // GameDoHeadToHead loads its own catalog (mode 0x131), which is only available
    // after the join screen has registered the players.
    const bool split = P.req.humans > 1;
    const int eve = split ? -1 : find_event_eve(P.req.track, P.req.event);
    if (!split && eve < 0) { std::fprintf(stderr, "[SESSION] unknown track '%s'\n", P.req.track.c_str()); return; }
    const std::string event = session_event_name(P.req);
    if (blank_creator_eve(eve)) battle_events_begin_blank_map(static_cast<uint32_t>(eve));
    const int contest = split ? -1 : find_contest((uint32_t)eve, event);
    if (!split && contest < 0) {
        std::string offered;
        for (uint32_t c = 0; c < ee_r32(kContestCount) && c < battle_layout::kContestCapacity; ++c)
            if (ee_r32(battle_layout::kContestTable + c * battle_layout::kContestStride + 4) == uint32_t(eve))
                offered += (offered.empty() ? "" : ", ") + guest_text(native(f_001252C0, {c}), 40);
        std::fprintf(stderr, "[SESSION] Eve %d has no event '%s'. It has: %s\n", eve, event.c_str(), offered.c_str());
        return;
    }
    const long car = find_car(P.req.car, P.req.paint);
    if (car < 0) { std::fprintf(stderr, "[SESSION] no vehicle '%s' paint %d\n", P.req.car.c_str(), P.req.paint); return; }
    P.car = (uint32_t)car;
    for (const auto &[model, field] : {std::pair{&P.req.hunted_model, &match_rules::Rules::hunted_car}, {&P.req.other_model, &match_rules::Rules::other_car}}) {
        if (model->empty()) continue;
        const long number = find_car(*model, 0);
        if (number < 0) { std::fprintf(stderr, "[SESSION] no vehicle '%s'\n", model->c_str()); return; }
        P.req.rules.*field = static_cast<int>(number);
        match_rules::set_active(P.req.rules);
    }
    if (split)
        std::fprintf(stderr, "[SESSION] head-to-head request: track '%s' event '%s' vehicle %ld humans %d\n",
                     P.req.track.c_str(), event.c_str(), car, P.req.humans);
    else {
        P.eve = (uint32_t)eve;
        P.contest = (uint32_t)contest;
        const std::string track = guest_text(kEves + P.eve * kEveStride + 0x28, 40);
        std::fprintf(stderr, "[SESSION] start: Eve %d '%s' contest %d '%s' vehicle %ld humans %d\n",
                     eve, track.c_str(), contest, event.c_str(), car, P.req.humans);
    }
    P.armed = true;
    begin_dare();
    // Developer: EOD_DIRECT_HUB=1 marks the start as a unified-hub offline launch (g_pending_offline),
    // so hub-only paths (car/track/Eve unwind, f_00120FB8) run without driving the hub UI.
    if (const char *hub = std::getenv("EOD_DIRECT_HUB"); hub && *hub == '1') {
        PendingOfflineMatch m;
        m.track = P.req.track; m.event = event; m.humans = P.req.humans; m.ai_bots = P.req.ai; m.laps = P.req.laps; m.rules = P.req.rules;
        session_set_pending_offline(m);
    }
    // MenuDoRace's "single" branch (0x2C0E4C-0x2C0E74), minus the menu: bit 0 of the global
    // flags is held while the session runs, the profile name goes to human 0, then the
    // single player driver (which sets the human count and pad map itself).
    const uint32_t old = ee_r32(kFlags) & 1;
    ee_w32(kFlags, ee_r32(kFlags) | 1);
    if (split) {
        // MenuDoRace's "multi" branch (0x2C0DF4-0x2C0E18) minus the menu and its pad-count prompt: the
        // head-to-head driver, whose join/car screen (0x2B7710 below) sets the human count and cars.
        native(f_002A3220);
    } else {
        const uint32_t profile = native(f_00119428, {0});
        native(f_00128CB0, {profile, 0});
        native(f_002C1338);
        native(f_002A2C98);
    }
    ee_w32(kFlags, (ee_r32(kFlags) & ~1u) | old);
    P.armed = false;
    match_rules::set_active({});
    std::fprintf(stderr, "[SESSION] session returned to the front end\n");
}
// Online event (lobby START): the next GameDoSingle (reached through the native main menu's
// ACTION item) runs with car, track and event answered from the lobby's choices. The remote players
// are puppet cars (src/netplay_session.cpp).
void arm_net(const netplay_hooks::StartInfo &info) {
    P = Plan{};
    P.net = true;
    P.net_track = trim(info.track);
    P.req.rules = info.rules;
    if (info.rules.laps > 0) P.req.laps = info.rules.laps;
    match_rules::set_active(info.rules);
    P.req.event = info.event;
    if (info.event == session_catalog::kHumanBattle) {
        for (const auto &track : session_catalog::tracks())
            if (track.name == info.track) P.req.event = track.human_battle_contest;
        P.req.ai = 0;
    } else if (netplay_impact_fixture::enabled()) {
        P.req.ai = 0;
    }
    if (session_test_native_lap()) { P.req.laps = 1; P.req.ai = 0; }
    P.requested = true;
    P.armed = true;
    if (!info.track.empty()) {
        dares::set_drivers(info.rules.drivers);
        load_action_eves(info.track, P.req.event);
        const int eve = find_event_eve(info.track, P.req.event);
        if (blank_creator_eve(eve)) battle_events_begin_blank_map(static_cast<uint32_t>(eve));
        const int contest = eve < 0 ? -1 : find_contest((uint32_t)eve, P.req.event);
        if (eve >= 0 && contest >= 0) {
            P.direct = true; P.eve = (uint32_t)eve; P.contest = (uint32_t)contest; P.car = info.car;
        } else {
            std::fprintf(stderr, "[SESSION] online race impossible (track '%s' event '%s')\n", info.track.c_str(), info.event.c_str());
        }
    }
    if (!P.direct) {  // every screen answers Back, and the game is at the lobby again
        g_launch_error = info.track + " does not have " + info.event + ".";
        P.mode_answered = P.car_done = P.track_done = P.event_done = true;
    }
    if (P.direct) {
        dares::Setup s;
        s.laps = P.req.laps;
        s.drivers = info.rules.drivers;
        s.cars = {vehicle_model(P.car)};
        dares::begin(P.req.event, s);
    }
    request_world(info.track);
    std::fprintf(stderr, "[SESSION] online event %u: %s on %s, vehicle %u (%s, %s)\n", info.event_id, info.event.c_str(), info.track.c_str(), info.car,
                 info.host ? "host" : "guest", P.direct ? "ready" : "not possible");
}
const bool g_arm_registered = [] { netplay_hooks::arm = &arm_net; return true; }();

void arm_offline_match_plan(const PendingOfflineMatch &m) {
    P = Plan{};
    P.requested = true;
    P.req.mode = "action";
    P.req.track = m.track;
    P.req.event = m.event;
    P.req.humans = std::clamp(m.humans, 1, 4);
    P.req.ai = m.ai_bots;
    P.req.laps = m.laps;
    P.req.rules = m.rules;
    match_rules::set_active(m.rules);
    P.req.seat_vehicles = m.seat_vehicles;
    P.req.seat_paints = m.seat_paints;
    P.req.seat_cars = m.seat_cars;
    P.req.local_human_mask = m.local_human_mask ? m.local_human_mask : static_cast<uint16_t>((1u << P.req.humans) - 1u);
    if (!m.seat_cars[0].empty()) P.req.car = m.seat_cars[0];
    else if (m.seat_vehicles[0] != 0) P.req.car = std::to_string(m.seat_vehicles[0]);
    P.req.paint = m.seat_paints[0];
    request_world(m.track);
    eod::engine::set_active_event(m.event);

    dares::set_drivers(m.dare_drivers);
    load_action_eves(m.track, m.event);
    const bool split = P.req.humans > 1;
    const int eve = split ? -1 : find_event_eve(P.req.track, P.req.event);
    if (!split && eve < 0) {
        std::fprintf(stderr, "[SESSION] offline launch: unknown track '%s'\n", P.req.track.c_str());
        g_launch_error = P.req.track + " could not be found.";
        P = Plan{};
        match_rules::set_active({});
        return;
    }
    const std::string event = session_event_name(P.req);
    const int creator_eve = split ? find_event_eve(P.req.track, P.req.event) : eve;
    if (blank_creator_eve(creator_eve)) battle_events_begin_blank_map(static_cast<uint32_t>(creator_eve));
    const int contest = split ? -1 : find_contest(static_cast<uint32_t>(eve), event);
    if (!split && contest < 0) {
        std::fprintf(stderr, "[SESSION] offline launch: track '%s' has no event '%s'\n", P.req.track.c_str(), event.c_str());
        g_launch_error = P.req.track + " does not have " + P.req.event + ".";
        P = Plan{};
        match_rules::set_active({});
        return;
    }
    long car = -1;
    if (m.seat_vehicles[0] != 0) {
        const uint32_t v = ee_r32(kVehicleTable), n = ee_r32(kVehicleCount);
        if (!v || n == 0) {
            car = static_cast<long>(m.seat_vehicles[0]);
        } else {
            const bool check_model = !P.req.car.empty();
            for (uint32_t i = 0; i < n && i < 4096; ++i) {
                const uint32_t rec = v + i * kVehicleStride;
                if (ee_r32(rec + 4) == m.seat_vehicles[0]) {
                    if (!check_model || ieq(guest_text(rec + 8, 32), P.req.car))
                        car = static_cast<long>(m.seat_vehicles[0]);
                    break;
                }
            }
        }
    }
    if (car < 0) car = find_car(P.req.car, P.req.paint);
    if (car < 0) {
        const auto &vehs = session_catalog::vehicles();
        for (const auto &v : vehs) {
            if (session_catalog::is_online_driver_choice(v)) { car = static_cast<long>(v.number); break; }
        }
    }
    if (car < 0) {
        std::fprintf(stderr, "[SESSION] offline launch: no valid vehicle found\n");
        g_launch_error = "That car could not be loaded.";
        P = Plan{};
        match_rules::set_active({});
        return;
    }
    P.car = static_cast<uint32_t>(car);
    if (!split) {
        P.eve = static_cast<uint32_t>(eve);
        P.contest = static_cast<uint32_t>(contest);
    }
    P.armed = true;
    begin_dare(m.dare_drivers);
}
// The player's own map picked for a single-player or split-screen race. It lies over its base arena until the game is
// back at the main menu; online maps have their own layer (src/netplay_lobby_maps.h).
bool mount_own_map(const std::string &id) {
    if (id.empty()) return true;
    std::string why = "The map's name is not valid.";
    const auto file = host_path(id);
    if (file.filename() == file && file.extension() == ".eodmap" &&
        eod::vfs::mount_map(host_path(overlay_platform_mods_root()) / "maps" / file, eod::vfs::Layer::EphemeralPie, why)) {
        std::fprintf(stderr, "[SESSION] own map %s is loaded\n", id.c_str());
        return true;
    }
    std::fprintf(stderr, "[SESSION] own map '%s' could not be loaded: %s\n", id.c_str(), why.c_str());
    g_launch_error = "Your map could not be loaded. " + why;
    return false;
}
int consume_main_menu_transition() {
    if (g_pending_transition.target == TransitionTarget::None) return 0;
    const SessionTransition tr = g_pending_transition;
    g_pending_transition = SessionTransition{};
    battle_events_end_blank_map();
    eod::vfs::global_vfs().unmount(eod::vfs::Layer::EphemeralPie);
    if (ee_r32(kMode) != kActionMode) reload_action_eves();
    switch (tr.target) {
    case TransitionTarget::Career:
        P = Plan{};
        match_rules::set_active({});
        P.career = true;
        P.career_entered = true;
        g_in_career_eve = false;
        if (tr.new_career && g_ram) {
            ee_w32(0x003D937C, 1);  // f_002DDFB8 skips loaded career and initializes a fresh Career
            ee_w32(0x003D93A8, 0);
            ee_w32(0x003D93A4, 0);
            ee_w32(0x004AAFCC, 0);
            log("transition -> NEW CAREER (15, 0x3D937C=1)");
        } else {
            if (g_ram) {
                ee_w32(0x003D937C, 0);
                ee_w32(0x003D93A8, 0);
            }
            log("transition -> CAREER (15)");
        }
        eod::engine::request_track("HomeBase");
        if (tr.career_warp.active || tr.career_warp.target_eve >= 0) {
            career_warp_arm(tr.career_warp.target_place, tr.career_warp.target_eve, tr.career_warp.delay_frames);
        } else {
            career_warp_clear();
        }
        return 15;
    case TransitionTarget::Solo:
    case TransitionTarget::SplitScreen:
        session_set_pending_offline(tr.offline);
        P = Plan{};
        if (mount_own_map(tr.offline.custom_map_id)) arm_offline_match_plan(tr.offline);
        if (P.armed) {
            log("transition -> ACTION (16), humans=%u", (uint32_t)P.req.humans);
            return 16;
        }
        session_clear_pending_offline();
        if (g_hub_arrival_handler) g_hub_arrival_handler();  // back to the hub, which says why
        return 0;
    case TransitionTarget::OnlineHost:
    case TransitionTarget::OnlineJoinCode:
    case TransitionTarget::OnlineJoinAddress:
    case TransitionTarget::OnlineJoinCrew:
        if (netplay_hooks::menu_enter) netplay_hooks::menu_enter();
        if (g_online_transition_handler) g_online_transition_handler(tr);
        return 0;
    case TransitionTarget::Hub:
        match_rules::set_active({});
        if (g_hub_arrival_handler) g_hub_arrival_handler();
        return 0;
    case TransitionTarget::None:
    default:
        return 0;
    }
}
} // namespace

bool session_parse(const char *text, SessionRequest &out, std::string &err) {
    SessionRequest r;
    std::string s = text ? text : "";
    size_t at = 0;
    while (at <= s.size()) {
        size_t end = s.find(';', at);
        if (end == std::string::npos) end = s.size();
        const std::string item = trim(s.substr(at, end - at));
        at = end + 1;
        if (item.empty()) continue;
        const size_t eq = item.find('=');
        if (eq == std::string::npos) { err = "missing '=' in '" + item + "'"; return false; }
        const std::string key = lower(trim(item.substr(0, eq))), val = trim(item.substr(eq + 1));
        long v = 0;
        if (key == "mode") r.mode = lower(val);
        else if (key == "track") r.track = val;
        else if (key == "event") r.event = val;
        else if (key == "car") r.car = val;
        else if (key == "paint") { if (!number(val, v) || v < 0 || v > 63) { err = "bad paint '" + val + "'"; return false; } r.paint = (int)v; }
        else if (key == "humans") { if (!number(val, v) || v < 1 || v > 4) { err = "bad humans '" + val + "'"; return false; } r.humans = (int)v; }
        else if (key == "ai") { if (!number(val, v) || v < 0 || v > 127) { err = "bad ai '" + val + "'"; return false; } r.ai = (int)v; }
        else if (key == "laps") { if (!number(val, v) || v < 1 || v > 50) { err = "bad laps '" + val + "'"; return false; } r.laps = (int)v; }
        else if (key == "kills") { if (!number(val, v) || v < 0 || v > match_rules::kMaxKills) { err = "bad kills '" + val + "'"; return false; } r.rules.kills = (int)v; }
        else if (key == "time") { if (!number(val, v) || (v != 0 && (v < match_rules::kMinTime || v > match_rules::kMaxTime))) { err = "bad time '" + val + "'"; return false; } r.rules.time_limit_s = (int)v; }
        else if (key == "flags") { if (!number(val, v) || v < 0 || v > match_rules::kMaxFlags) { err = "bad flags '" + val + "'"; return false; } r.rules.flags = (int)v; }
        else if (key == "difficulty") { if (!number(val, v) || v < 0 || v > 5) { err = "bad difficulty '" + val + "'"; return false; } r.rules.difficulty = (int)v; }
        else if (key == "hunt") { if (!number(val, v) || v < 0 || v > 1) { err = "bad hunt '" + val + "'"; return false; } r.rules.hunt = (int)v; }
        else if (key == "role") { if (!number(val, v) || v < 0 || v > 2) { err = "bad role '" + val + "'"; return false; } r.rules.role = (int)v; }
        else if (key == "hunted_car") { if (!number(val, v)) r.hunted_model = val; else if (v >= 0 && v <= match_rules::kMaxVehicle) r.rules.hunted_car = (int)v; else { err = "bad hunted_car '" + val + "'"; return false; } }
        else if (key == "other_car") { if (!number(val, v)) r.other_model = val; else if (v >= 0 && v <= match_rules::kMaxVehicle) r.rules.other_car = (int)v; else { err = "bad other_car '" + val + "'"; return false; } }
        else if (key == "targets") { if (!number(val, v) || v < match_rules::kTargetsAllVs1 || v > match_rules::kMaxTargets) { err = "bad targets '" + val + "'"; return false; } r.rules.targets = (int)v; }
        else if (key == "place") r.place = val;
        else if (key == "eve") { if (!number(val, v) || v < 0 || v > 63) { err = "bad eve '" + val + "'"; return false; } r.eve = (int)v; }
        else { err = "unknown key '" + key + "'"; return false; }
    }
    if (r.laps >= 0 && r.mode != "action") { err = "laps= requires Action mode"; return false; }
    if (r.mode == "career") {
        if (!r.track.empty() || !r.event.empty() || r.ai >= 0)
            { err = "career takes place= and eve= (and optional car=), not track/event/ai"; return false; }
        if (r.place.empty()) r.place = "home";
        if (lower(r.place) != "here" && career_place_index(r.place) < 0) {
            err = "unknown place '" + r.place + "' (here, home, malt, next_eve, dealer, paintshop, gate1, gate2, petes)";
            return false;
        }
        out = r;
        return true;
    }
    if (r.mode != "action") { err = "mode '" + r.mode + "' is not implemented (action or career)"; return false; }
    if (!r.place.empty() || r.eve >= 0) { err = "place= and eve= are career keys (mode=career)"; return false; }
    if (r.track.empty() || r.event.empty() || r.car.empty()) { err = "track, event and car are required"; return false; }
    out = r;
    return true;
}

namespace {
// teleport.lyt items in order (0x386DE8 builds them with codes 0..7; the code is the Home area index).
struct PlaceName { const char *id; const char *alias[3]; const char *plain; };
const PlaceName kPlaces[kCareerPlaces] = {
    {"home", {"hub", "trailer", "your home"}, "home (Career hub)"},
    {"malt", {"maltshop", "tj's", "tjs"}, "TJ's Diner (Malt Shop)"},
    {"next_eve", {"eve", "next eve", "choose eve"}, "Choose Eve"},
    {"junkyard", {"dealer", "scrapyard", "sweeny's"}, "dealer (Sweeny's Scrapyard)"},
    {"paintshop", {"garage", "upgrades", "paint"}, "Garage (Upgrades and Paint)"},
    {"gate1", {"gate 1", "time challenge 1", "time1"}, "Time Challenge (Gate 1)"},
    {"gate2", {"gate 2", "time challenge 2", "time2"}, "Time Challenge (Gate 2)"},
    {"petes", {"troy", "troy's", "troy's place"}, "Troy's Place (challengers)"},
};
}  // namespace

int career_place_index(const std::string &name) {
    const std::string n = lower(trim(name));
    for (int i = 0; i < kCareerPlaces; ++i) {
        if (n == kPlaces[i].id) return i;
        for (const char *a : kPlaces[i].alias) if (a && n == a) return i;
    }
    long v = 0;
    if (number(n, v) && v >= 0 && v < kCareerPlaces) return (int)v;
    return -1;
}
const char *career_place_name(int index) { return index >= 0 && index < kCareerPlaces ? kPlaces[index].plain : "?"; }

const SessionRequest *career_warp_request() { return P.career ? &P.req : nullptr; }

void career_warp_arm(int place, int eve, int delay_frames) {
    g_career_warp.active = (place >= 0 && place < kCareerPlaces);
    g_career_warp.target_place = g_career_warp.active ? place : -1;
    g_career_warp.target_eve = eve;
    g_career_warp.delay_frames = std::max(0, delay_frames);
    g_career_warp.frames_elapsed = 0;
}

void career_warp_clear() {
    g_career_warp = PendingCareerWarp{};
}

bool career_hub_menu_open() { return g_active_menu_caller == 0x0036AB8Cu; }
void career_leave_hub_menu() { g_leave_hub_menu = career_hub_menu_open(); }

PendingCareerWarp &career_warp_state() { return g_career_warp; }

void session_set_pending_offline(const PendingOfflineMatch &m) {
    g_pending_offline = m;
    g_pending_offline.active = true;
}

const PendingOfflineMatch &session_pending_offline() { return g_pending_offline; }

void session_clear_pending_offline() { g_pending_offline = PendingOfflineMatch{}; match_rules::set_active({}); }

void session_set_online_transition_handler(void (*fn)(const SessionTransition &)) {
    g_online_transition_handler = fn;
}

void session_set_hub_arrival_handler(void (*fn)()) {
    g_hub_arrival_handler = fn;
}

bool session_transition_pending() { return g_pending_transition.target != TransitionTarget::None; }

bool session_unwind_active() { return g_unwind_active || g_unwind_career; }

void session_set_in_career_eve(bool in_eve) { g_in_career_eve = in_eve; }

bool session_in_career_eve() { return g_in_career_eve; }

bool session_unified_match() { return P.armed && !P.career; }

EEStateKind session_ee_state() {
    if (!g_ram) return g_ee_state;
    if (ee_r32(0x003CDA04) != 0) return EEStateKind::CareerRoam;
    if (ee_r32(0x003C4C04) == 0x130) {
        if (g_in_career_eve || ee_r32(0x00437BB8) != 0 ||
            (ee_r32(0x003D93A4) != 0 && ee_r32(0x003D93A8) == 0))
            return EEStateKind::CareerEve;
        return EEStateKind::CareerHub;
    }
    if (P.net && P.armed) return EEStateKind::OnlineMatch;
    if (ee_r32(0x003C4C04) == kHeadToHeadMode) return EEStateKind::SplitScreen;
    if (ee_r32(0x00437BB8) != 0) return EEStateKind::SoloAction;
    return g_ee_state;
}

std::string session_take_launch_error() { return std::exchange(g_launch_error, {}); }

bool session_main_menu_idle() {
    return netplay_hooks::main_selection_active && !P.armed && !P.career && g_pending_transition.target == TransitionTarget::None;
}

void session_return_to_hub() { if (g_hub_arrival_handler) g_hub_arrival_handler(); }

void session_cancel_transition() {
    g_pending_transition = SessionTransition{};
    g_unwind_active = false;
    g_unwind_career = false;
    g_in_career_eve = false;
    g_unwind_watchdog_frames = 0;
}

void session_request_transition(const SessionTransition &t) {
    g_pending_transition = t;
    const EEStateKind st = session_ee_state();
    if (st != EEStateKind::MainMenu && st != EEStateKind::Boot) {
        g_unwind_active = true;
        g_unwind_watchdog_frames = 0;
        if (st == EEStateKind::CareerHub || st == EEStateKind::CareerRoam || st == EEStateKind::CareerEve) {
            g_unwind_career = true;
            if (g_ram) {
                ee_w32(0x003D93A8, 1);
                ee_w32(0x003D81C4, 0xFFFFFFFFu);
                ee_w32(0x003D937C, 0);
                ee_w32(0x004A1AC0, 1);
            }
            if (unified_results::eve_pick_active()) unified_results::eve_pick_answer(-2);
        }
        session_abort_event();
    }
}

void session_unwind_watchdog_tick() {
    if (g_paint_sync_hook) g_paint_sync_hook();
    if (online_career::ui_layout_abort_flag().load(std::memory_order_acquire) && g_ram) {
        ee_w32(0x004A1AC0u, 1u); // kMenuDone: exit blocking MenuRunModalLoop (f_002789B8) on next frame (~16 ms)
    }
    if ((g_leave_hub_menu || paint_shop_jump_pending()) && g_active_menu_caller == 0x0036AB8Cu) {
        // Esc -> PAINT SHOP clicked while Homebase Main Menu is blocked inside MenuRunModalLoop;
        // signal kMenuDone so MenuRun exits immediately and f_00270C10 overrides its result to 4.
        ee_w32(0x004A1AC0u, 1u);
    }
    if (!g_unwind_active && !g_unwind_career) {
        g_unwind_watchdog_frames = 0;
        return;
    }
    ++g_unwind_watchdog_frames;
    if (g_unwind_watchdog_frames > 180) {
        if (g_unwind_watchdog_frames == 181 || (g_unwind_watchdog_frames % 60) == 0) {
            std::fprintf(stderr,
                         "[SESSION] WARN unwind_watchdog frames=%d unwind_active=%d unwind_career=%d ee_state=%d mode=0x%X home=0x%X loop=0x%X -> re-asserting unwind flags\n",
                         g_unwind_watchdog_frames, g_unwind_active ? 1 : 0, g_unwind_career ? 1 : 0,
                         static_cast<int>(session_ee_state()),
                         g_ram ? ee_r32(kMode) : 0u,
                         g_ram ? ee_r32(0x003CDA04) : 0u,
                         g_ram ? ee_r32(0x00437BB8) : 0u);
        }
        if (g_ram) {
            ee_w32(0x004A1AC0, 1);
            if (g_unwind_career || ee_r32(kMode) == 0x130) {
                ee_w32(0x003D93A8, 1);
                ee_w32(0x003D81C4, 0xFFFFFFFFu);
                ee_w32(0x003D937C, 0);
            }
        }
        session_abort_event();
        if (unified_results::eve_pick_active()) unified_results::eve_pick_answer(-2);
        if (unified_results::active()) unified_results::hide();
    }
}

void session_force_reset_to_hub() {
    std::fprintf(stderr, "[SESSION] WARN force_reset_to_hub invoked (ee_state=%d unwind_active=%d unwind_career=%d)\n",
                 static_cast<int>(session_ee_state()), g_unwind_active ? 1 : 0, g_unwind_career ? 1 : 0);
    g_unwind_active = true;
    g_unwind_career = true;
    g_unwind_watchdog_frames = 0;
    g_in_career_eve = false;
    g_eve_quit = true;
    g_finished_results_ready = false;
    g_eve_results_ready = false;
    g_pending_transition = SessionTransition{};
    g_pending_transition.target = TransitionTarget::Hub;
    career_warp_clear();
    session_clear_pending_offline();
    battle_events_end_blank_map();
    eod::vfs::global_vfs().unmount(eod::vfs::Layer::EphemeralPie);
    if (g_ram) {
        ee_w32(0x004A1AC0, 1);
        ee_w32(0x003D93A8, 1);
        ee_w32(0x003D81C4, 0xFFFFFFFFu);
        ee_w32(0x003D937C, 0);
        ee_w32(0x003D93A4, 0);
        ee_w32(0x004AAFCC, 0);
    }
    session_abort_event();
    if (unified_results::eve_pick_active()) unified_results::eve_pick_answer(-2);
    if (unified_results::active()) unified_results::hide();
    if (g_hub_arrival_handler) g_hub_arrival_handler();
}

int session_ai_override() {
    if (netplay_hooks::online_ai_override) {
        const int ov = netplay_hooks::online_ai_override();
        if (ov >= 0) return ov;
    }
    if (g_pending_offline.active && g_pending_offline.ai_bots >= 0) {
        return g_pending_offline.ai_bots;
    }
    return (P.requested && P.req.mode == "action") ? P.req.ai : -1;
}

uint32_t session_single_event_contest() {
    if (P.armed && !P.event_done && P.contest != 0xFFFFFFFFu &&
        (P.net || g_pending_offline.active || P.req.mode == "action")) {
        return P.contest;
    }
    return 0xFFFFFFFFu;
}

bool session_test_auto_drive() {
    static const bool enabled = [] {
        const char *fixture = std::getenv("EOD_NETPLAY_TEST_NATIVE_LAP");
        return netplay_impact_fixture::test_session() && fixture && (*fixture == '1' || *fixture == '2');
    }();
    return enabled;
}

bool session_test_native_lap() {
    static const bool enabled = [] {
        const char *fixture = std::getenv("EOD_NETPLAY_TEST_NATIVE_LAP");
        return netplay_impact_fixture::test_session() && fixture && !std::strcmp(fixture, "1");
    }();
    return enabled;
}

std::string session_event_name(const SessionRequest &r) {
    if (r.ai >= 0 && ieq(r.event, "battle")) return r.ai == 1 ? "Battle (1v1)" : "Battle (" + std::to_string(r.ai) + " AI)";
    return r.event;
}

// A menu screen answered here instead of by MenuRun (0x270C10) returns code with MenuRun's exit
// state: 0x270CE4 clears kGlobalMenuAuxState, or every later menu (career hub, dealer, garage)
// clears the world to black (src/decomp_hud_audio_cam.h).
static void menu_answered(int32_t code) {
    ee_w32(kGlobalMenuAuxState, 0);
    ret_s32(code);
}

// Title screen ("press the START button", start.lyt): returns 1 once the player passed it.
// A direct start or FastBoot (default ON in eod.ini) jumps straight to the Main Menu.
extern "C" void f_002BEC08(void) {
    // Developer: EOD_FATAL_TEST=1 raises a game panic at the title screen, to check the in-game
    // error screen and crash.log (a windowed run; headless runs just log and abort).
    if (std::getenv("EOD_FATAL_TEST")) fatal("developer panic test (EOD_FATAL_TEST)");
    const char *text = std::getenv("EOD_DIRECT_START");
    if ((text && *text) || eod::vfs::active_map()) {
        std::fprintf(stderr, "[SESSION] title screen skipped (EOD_DIRECT_START)\n");
        ret_s32(1);
        return;
    }
    if (!pad_script_frame_exact() && !original_menus_for_test()) {  // Home is the first screen; the opening films have run by now
        std::fprintf(stderr, "[BOOT] title screen skipped\n");
        ret_s32(1);
        return;
    }
    netplay_hooks::title_screen = true;
    port_002BEC08();
    netplay_hooks::title_screen = false;
}

extern "C" void f_002A1298(void) {
    eod_profile::mark_main_menu();
    g_ee_state = EEStateKind::MainMenu;
    // Unconditional first-entry warmup while kMode == 0x12F (Action), BEFORE any
    // EOD_DIRECT_START="mode=career" or Career transition switches kMode to 0x130.
    if (!session_catalog::ready()) {
        session_catalog::refresh();
    }
    session_catalog::sync_added();
    static bool tried = false;
    if (!tried) {
        tried = true;
        start();
        battle_events_end_blank_map();
        eod::vfs::global_vfs().unmount(eod::vfs::Layer::EphemeralPie);
        if (std::getenv("EOD_CATALOG_DUMP") && session_catalog::refresh()) session_catalog::dump();
    }
    if (original_menus_for_test()) { port_002A1298(); return; }
    // Clear unwind flags and previous launch-scoped offline match on arrival at MainMenu.
    if (g_unwind_active || g_unwind_career || (P.armed && P.event_done)) end_offline_match_layers();
    if (g_unwind_active || g_unwind_career) {
        g_unwind_active = false;
        g_unwind_career = false;
        g_in_career_eve = false;
        g_unwind_watchdog_frames = 0;
        battle_events_end_blank_map();
        eod::vfs::global_vfs().unmount(eod::vfs::Layer::EphemeralPie);
        if (ee_r32(kMode) != kActionMode) reload_action_eves();
        match_rules::set_active({});
        P = Plan{};
    }
    g_in_career_eve = false;
    if ((P.armed && !P.net && (P.mode_answered || P.car_done || P.players_done || P.event_done)) ||
        (!P.armed && g_pending_offline.active)) {
        battle_events_end_blank_map();
        session_clear_pending_offline();
        P = Plan{};
    }
    if (P.career && P.career_entered) {
        P.career = false;
        P.career_entered = false;
        P.career_driving = false;
    }
    // Consume any queued SessionTransition cleanly from MainMenu (kMode == 0x12F).
    if (const int code = consume_main_menu_transition()) {
        menu_answered(code);
        return;
    }
    if (P.career && !P.career_entered) {
        // MainMenuUpdate's result 15 is CAREER: the dispatcher (0x2A2720, table 0x414460) runs the Career driver
        // 0x112298 exactly as when the player picks it. Nothing of the main menu has been built yet.
        P.career_entered = true;
        log("main menu answered CAREER (15)");
        menu_answered(15);
        return;
    }
    if (P.net) {   // the online event that was running has returned to the main menu
        battle_events_end_blank_map();
        match_rules::set_active({});
        P = Plan{};
        if (netplay_hooks::event_ended) netplay_hooks::event_ended();
    }
    if (netplay_hooks::menu_enter) netplay_hooks::menu_enter();
    if (g_finished_results_ready) {  // the finished match's results first; Continue opens the hub, Restart reruns it
        g_finished_results_ready = false;
        log("main menu reached -> Unified UI results");
        unified_results::show(g_finished_results);
    } else if (g_hub_arrival_handler) {
        log("main menu reached -> Unified UI hub");
        g_hub_arrival_handler();
    }
    port_002A1298();
    if (netplay_hooks::menu_leave) netplay_hooks::menu_leave();
}

// MenuRun runs every native menu screen. The only one answered here is the Arcade "single player or
// multiplayer?" prompt (s_and_m.lyt, the call at 0x2C0DC0 in ArcadeSingleOrMultiPromptScreen 0x2C0BB8):
// online, every game has exactly one local human and the others are puppets, so the answer is always
// "single" (1). When that single-player session returns the prompt loops; answering "back" (-1) leaves
// the Arcade menu for the main menu, where the lobby reopens.
bool head_to_head_menu();  // below: answers the head-to-head join screen

namespace {
uint32_t find_vehicle_record(uint32_t veh_number, uint32_t *out_table_idx = nullptr) {
    const uint32_t table = ee_r32(kVehicleTable), count = ee_r32(kVehicleCount);
    if (!table || !count || count > 4096) return 0;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t v = table + i * kVehicleStride;
        if (ee_r32(v + 4) == veh_number) {
            if (out_table_idx) *out_table_idx = ee_r32(v);
            return v;
        }
    }
    return 0;
}

// 0x0012A0B8 searches kDriverTable (0x003CBEE0) to set human_slot[0].vehicle_index (0x00439708+0x4C).
// Vehicles without a kDriverTable entry (Trailer..Trailer5, BuyCar*, custom cars) miss 0x0012A0B8 and
// fall back to index 0. Explicitly bind human_slot[0].vehicle_index from kVehicleTable.
uint32_t apply_human_vehicle_override(uint32_t veh_number) {
    uint32_t table_idx = 0;
    const uint32_t v = find_vehicle_record(veh_number, &table_idx);
    if (v) {
        ee_w32(0x00439708 + 0x4C, table_idx);
    }
    return v;
}

// Exiting Event 1 in a multi-event Eve leaves the global fader (0x003CDAA8) in state 3 (HELD BLACK).
// Entering RaceDayDo (0x0011F640) in Action mode calls RaceModeSwitch(0x1200, 0) (0x00175648), where
// bit 0x1000 skips f_00176630 fade-in, causing 0x0036E568 to draw a solid black quad over the 3D
// track behind Event 2 of 5 (tuevent_mp.lyt). Clear the held black fader on inter-event menus.
void clear_held_black_fader_for_menu() {
    if (ee_r32(0x003CDAB4) >= 2) {
        ee_w32(0x003CDAB4, 0);
        ee_w8(0x003CDABC, 0xFF);
        const uint32_t world = ee_r32(0x00495C48);
        if (world && !(world & 3) && world <= EE_RAM_SIZE - 0x1968) {
            ee_w32(world + 0x1964, 0);
        }
    }
}
}  // namespace

// The answer that leaves Sweeny's shop (tab loop 0x37ECB8), 0 for any other menu. "Cancelled" only opens its next
// tab, forever, and an answer of 0 or more on the Upgrades tab buys that part.
static int32_t shop_leave_answer(uint32_t caller) {
    if (caller == 0x0037FCA4) return -48;                          // Upgrades: over to the Drive tab
    return caller == 0x0038046C || caller == 0x003805F0 ? -47 : 0;  // Drive, Paint: leave the shop
}

// The original main menu never runs. The Unified UI stands here instead, until something is to be driven: 16 = Arcade
// (an offline match or the lobby's race), 15 = Career, for the main dispatcher 0x2A2720.
static int wait_at_home() {
    netplay_hooks::main_selection_active = true;
    const EEState saved = g_ee;
    int code = 0;
    while (!code) {
        gs_overlay_redraw();
        g_ee.r[4].ud[0] = g_ee.r[5].ud[0] = 0;  // the pad read is where a race the lobby started is taken (netplay_trace.cpp)
        g_ee.r[6].ud[0] = (saved.r[29].uw[0] - 0x100) & ~0x3Fu;
        g_ee.r[29].ud[0] = g_ee.r[6].uw[0] - 0x100;
        g_ee.r[31].ud[0] = 0;
        f_0038FF40();
        g_ee = saved;
        g_ee.r[31].ud[0] = 0;
        f_0035C3F8();
        g_ee = saved;
        extras::at_home();
        code = P.armed && P.net ? 16 : consume_main_menu_transition();
    }
    netplay_hooks::main_selection_active = false;
    return code;
}

// Outside Career nobody may see a menu of the original game: only its loading screens still run. A race that would
// need one (its track, event or car is not there) goes back to the new menus instead, which say why.
static void race_not_started(const std::string &why) {
    std::fprintf(stderr, "[SESSION] the race did not start: %s\n", why.c_str());
    if (g_launch_error.empty()) g_launch_error = why;
    if (P.net) {  // every screen answers Back; the main menu then tells the lobby that the race is over
        P.mode_answered = P.car_done = P.track_done = P.event_done = true;
        return;
    }
    P.armed = false;
    g_unwind_active = true;
    g_unwind_watchdog_frames = 0;
}
bool original_pause_refused() {
    if (original_menus_for_test()) return false;
    std::fprintf(stderr, "[SESSION] original pause menu refused\n");
    overlay_ask_pause();
    return true;
}
// Every original menu over a race (Resume, Restart, Quit; also "reconnect the controller") is shown by this call.
extern "C" void f_00116558(void) { if (!original_pause_refused()) f_00116558_orig(); }
static bool original_menu_allowed(uint32_t caller) {
    if (P.career || ee_r32(kMode) == 0x130 || pad_script_frame_exact()) return true;
    switch (caller) {
    case 0x002C1A0C: case 0x002C2018: case 0x002C2178: case 0x002C26F4: case 0x002C6118: return true;  // loading, notice
    default: return false;
    }
}

extern "C" void f_00270C10(void) {
    const uint32_t caller = g_ee.r[31].uw[0];
    if (original_menus_for_test()) {
        std::fprintf(stderr, "[MENU_RUN] opens caller=%08x\n", caller);
        eod_menu_00270C10();
        std::fprintf(stderr, "[MENU_RUN] caller=%08x result=%d vblank=%llu\n", caller, g_ee.r[2].sw[0], (unsigned long long)kernel_vblank_count());
        return;
    }
    if (ee_r32(0x004A1AD8) == 0x0036E568 || (caller >= 0x00376000 && caller < 0x0037B000)) {
        clear_held_black_fader_for_menu();
    }
    // FastBoot (default ON): bypass artificial 1-second pre-load transition cards
    // (f_002C18B8 / 0x2C1A0C, 0x2C2018, f_002C2058 / 0x2C2178, f_002C2420 / 0x2C26F4)
    // and the 4-second boot memory card notice (f_002C6068 / 0x2C6118).
    {
        const char *slow = std::getenv("EOD_SLOW_LOAD");
        const bool fast = g_config.fast_boot && !(slow && slow[0] == '1') && !pad_script_frame_exact();
        if (fast && (caller == 0x002C1A0C || caller == 0x002C2018 || caller == 0x002C2178 || caller == 0x002C26F4)) {
            menu_answered(-2);
            return;
        }
        if (fast && g_config.skip_memcard && caller == 0x002C6118) {
            menu_answered(-2);
            return;
        }
    }
    if (caller == 0x002A16D8) {
        // Synchronous transition dispatch from MainMenu without waiting on native input.
        if (const int code = consume_main_menu_transition()) {
            menu_answered(code);
            return;
        }
        menu_answered(wait_at_home());
        return;
    }
    if (g_unwind_career || g_unwind_active) {
        if (g_ram) ee_w32(0x004A1AC0, 1);
        if (caller == 0x0036AB8C) {
            if (g_ram) ee_w32(0x003D937C, 0); // Clear New Career flag read by f_002DE1A0
            log("career unwind: hub answered Exit Career (7)");
            menu_answered(7);
            return;
        }
        if (caller == 0x00272030) {
            log("career unwind: auto-confirmed Exit dialog (-2)");
            menu_answered(-2);
            return;
        }
        if (caller == 0x002B8120) {
            log("unwind: head-to-head join screen answered back (1)");
            menu_answered(1);
            return;
        }
        const int32_t leave = shop_leave_answer(caller);
        log("unwind: caller %08x answered %d", caller, leave ? leave : -1);
        menu_answered(leave ? leave : -1);
        return;
    }
    if (caller == 0x002C1108) {
        if (P.armed && (P.net || g_pending_offline.active || P.event_done)) {
            menu_answered(P.mode_answered || P.event_done ? -1 : 0); // Arcade: Race on entry, Back on return.
            return;
        }
    }
    if (caller == 0x002C0DC8) {
        if (P.armed && P.net) {
            if (!P.mode_answered) { P.mode_answered = true; menu_answered(1); log("online: single/multi prompt answered 'single'"); }
            else menu_answered(-1);
            return;
        }
        if (P.armed && (g_pending_offline.active || P.event_done)) {
            if (!P.mode_answered && !P.event_done) {
                P.mode_answered = true;
                menu_answered(P.req.humans > 1 ? 4 : 1); // 1 = Single, 4 = Multi (Head-to-Head; gen/rec_074.c:5467)
                log("offline: single/multi prompt answered %u", P.req.humans > 1 ? 4u : 1u);
            } else {
                menu_answered(-1);
            }
            return;
        }
    }
    if (caller == 0x002B8120) {
        if (P.armed && !P.net && P.req.humans > 1 && head_to_head_menu()) return;
    }
    if (P.career && P.career_entered && !P.career_driving) {
        // A fresh Career's opening screens (callers from EOD_MENU_RUN_TRACE): the tutorial note (0x3861B4) and the
        // "select Drive Around" note (0x383C94) close with -2; the Career hub (0x36AB8C) answers Drive Around (4).
        // The loading screens (0x2C1A0C) run natively.
        if (caller == 0x003861B4 || caller == 0x00383C94) { log("career: note %08x closed", caller); menu_answered(-2); return; }
        if (caller == 0x0036AB8C) {
            if (g_ram) ee_w32(0x003D937C, 0); // Clear New Career stomp flag once free roam starts
            P.career_driving = true;
            log("career: hub answered Drive Around (4)");
            menu_answered(4);
            return;
        }
    }
    if (caller == 0x0036AB8Cu && paint_shop_jump_pending()) {
        log("career: hub jumped immediately to Paint Shop (4)");
        menu_answered(4);
        return;
    }
    if (netplay_hooks::race_running && netplay_hooks::race_running()) {
        // The race goes on for everybody: none of the original game's menus (pause, lost controller) opens over it.
        log("online: menu from %08x refused during the race", caller);
        menu_answered(-1);
        return;
    }
    if (!original_menu_allowed(caller)) {
        static uint32_t again = 0;
        static uint64_t seen = 0;
        const uint64_t now = kernel_vblank_count();
        again = now - seen < 120 ? again + 1 : 1;
        seen = now;
        std::fprintf(stderr, "[SESSION] original menu %08x refused\n", caller);
        if (again >= 3) race_not_started("The game asked for something that is not there.");  // it keeps asking: leave
        menu_answered(-1);
        return;
    }
    struct ActiveMenuCallerGuard {
        uint32_t prev;
        explicit ActiveMenuCallerGuard(uint32_t c) : prev(g_active_menu_caller) { g_active_menu_caller = c; }
        ~ActiveMenuCallerGuard() { g_active_menu_caller = prev; }
    } caller_guard(caller);
    arcade_mod_badges_run_menu(caller, eod_menu_00270C10);
    if (const int32_t leave = session_unwind_active() ? shop_leave_answer(caller) : 0) {
        ret_s32(leave);
        return;
    }
    // Sweeny's returns -46 for Paint and -47 for Back. Consume only the
    // Paint result before CareerRun can unload the actual driven vehicle.
    // Returning Back lets the shop menu release its widgets normally.
    if (caller==0x003805F0u && g_ee.r[2].sw[0]==-46) {
        native_garage::request_paint_after_menu();
        ret_s32(-47);
        return;
    }
    if (caller == 0x0036AB8Cu && g_leave_hub_menu) {
        g_leave_hub_menu = false;
        log("career: hub left for a jump (4)");
        ret_s32(4);
        return;
    }
    if (caller == 0x0036AB8Cu && paint_shop_jump_pending()) {
        // MenuRunModalLoop overwrites kMenuResult with -1 during fade-out on external cancel.
        log("career: hub interrupted to Paint Shop (4)");
        ret_s32(4);
        return;
    }
    // Developer (EOD_MENU_RUN_TRACE=1): every native menu screen's caller and the answer it returned, the map
    // a direct start needs to answer a screen without showing it.
    static const bool trace = std::getenv("EOD_MENU_RUN_TRACE") != nullptr;
    if (trace) std::fprintf(stderr, "[MENU_RUN] caller=%08x result=%d vblank=%llu\n", caller, g_ee.r[2].sw[0],
                            (unsigned long long)kernel_vblank_count());
}

// Connected controllers. The Unified UI has already seated every player, and the game's own pad detection has not
// run while the hub held it: counting too early opened the retail "Insert controller" box.
extern "C" void f_00335518_orig(void);
extern "C" void f_00335518(void) {
    f_00335518_orig();
    if (P.armed && g_pending_offline.active && P.req.humans > 1 && g_ee.r[2].sw[0] < P.req.humans) ret_s32(P.req.humans);
}

// GameDoSingle opens the car screen first. The answer is the human's vehicle number, which
// the loop body hands to 0x12A0B8 (Garage: set human driver); nonzero return = proceed.
// When the online event finishes and unwinds back to the outer loop, P.car_done is already
// true, so returning 0 exits GameDoSingle back to ArcadeSingleOrMultiPromptScreen (0x2C0BB8).
extern "C" void f_002A75E0(void) {
    if (g_unwind_active || (P.armed && (P.net || g_pending_offline.active || P.event_done) && P.car_done)) {
        log("car screen unwind -> leave GameDoSingle");
        ret_s32(0);
        return;
    }
    if (P.armed && P.net && P.direct) {
        P.car_done = true;
        ee_w32(arg_u32(0), P.car);
        if (netplay_hooks::car_chosen) netplay_hooks::car_chosen(P.car);
        log("online: car screen answered, vehicle %u", P.car);
        ret_s32(1);
        return;
    }
    if (P.armed && !P.car_done) {
        P.car_done = true;
        ee_w32(arg_u32(0), P.car);
        apply_human_vehicle_override(P.car);
        log("car select answered: vehicle %u", P.car);
        ret_s32(1);
        return;
    }
    if (original_menus_for_test()) { port_002A75E0(); return; }
    race_not_started("No car was chosen.");
    ret_s32(0);
}

// Head-to-head join/car screen: (i32 *players, i32 cars[]). Answered once with the requested human count.
// The screen's play branch sorts active join records by pad and registers the pad,
// vehicle, name and profile through the same path as the retail menu.
bool head_to_head_menu() {
    if (P.players_done) { log("head-to-head: back to the front end"); ret_s32(1); return true; }
    const bool multitap = native(f_00335110) != 0 || P.req.humans > 2;
    const int capacity = multitap ? 4 : 2;
    uint32_t pads[4];
    int connected = 0;
    for (int seat = 0; seat < capacity; ++seat) {
        // Lobby conversion 0x2BAA78 maps panels to game pad IDs 0,4 or 0,1,2,3.
        const uint32_t pad = multitap ? (uint32_t)seat : (uint32_t)seat * 4;
        if (native(f_003356D0, {pad})) pads[connected++] = pad;
    }
    // Same reason as 0x335518: seats are filled in order whether or not the game has detected their pads yet.
    if (connected < P.req.humans)
        for (connected = 0; connected < P.req.humans && connected < capacity; ++connected) pads[connected] = multitap ? connected : connected * 4;
    if (connected < P.req.humans || native(f_002E66F8) < (uint32_t)P.req.humans) {
        log("head-to-head: %u seats available for %u requested, not enough",
            (uint32_t)connected, (uint32_t)P.req.humans);
        race_not_started("There are not enough controllers.");
        ret_s32(1);
        return true;
    }
    // Resolve per-seat vehicles (seat_vehicles[i] / seat_cars[i] + seat_paints[i]),
    // keeping vehicle numbers unique across seats (native roster keys humans by vehicle number).
    const auto fallback_cars = split_vehicle_numbers(P.car, (size_t)P.req.humans);
    std::vector<uint32_t> cars;
    cars.reserve((size_t)P.req.humans);
    for (int i = 0; i < P.req.humans; ++i) {
        long chosen = -1;
        if (P.req.seat_vehicles[i] != 0) {
            const uint32_t table = ee_r32(kVehicleTable), count = ee_r32(kVehicleCount);
            const bool check_model = !P.req.seat_cars[i].empty();
            for (uint32_t k = 0; table && k < count && k < 4096; ++k) {
                const uint32_t rec = table + k * kVehicleStride;
                if (ee_r32(rec + 4) == P.req.seat_vehicles[i]) {
                    if (!check_model || ieq(guest_text(rec + 8, 32), P.req.seat_cars[i]))
                        chosen = static_cast<long>(P.req.seat_vehicles[i]);
                    break;
                }
            }
        }
        if (chosen < 0 && !P.req.seat_cars[i].empty()) {
            chosen = find_car(P.req.seat_cars[i], P.req.seat_paints[i]);
        }
        if (chosen > 0 && std::find(cars.begin(), cars.end(), static_cast<uint32_t>(chosen)) == cars.end()) {
            cars.push_back(static_cast<uint32_t>(chosen));
            continue;
        }
        bool added = false;
        for (uint32_t fb : fallback_cars) {
            if (std::find(cars.begin(), cars.end(), fb) == cars.end()) {
                cars.push_back(fb);
                added = true;
                break;
            }
        }
        if (!added) {
            // Fall back to any remaining drivable vehicle from kVehicleTable
            const uint32_t table = ee_r32(kVehicleTable), count = ee_r32(kVehicleCount);
            for (uint32_t k = 0; k < count && k < 4096; ++k) {
                const uint32_t num = ee_r32(table + k * kVehicleStride + 4);
                if (num && std::find(cars.begin(), cars.end(), num) == cars.end()) {
                    cars.push_back(num);
                    added = true;
                    break;
                }
            }
        }
    }
    if (cars.size() < (size_t)P.req.humans) {
        log("head-to-head: could not resolve %u distinct vehicles",
            (uint32_t)P.req.humans);
        race_not_started("Those cars could not be loaded.");
        ret_s32(1);
        return true;
    }
    P.req.local_human_mask = static_cast<uint16_t>((1u << P.req.humans) - 1u);
    P.players_done = true;
    for (uint32_t i = 0; i < (uint32_t)P.req.humans; ++i) {
        const uint32_t join = native(f_002B9858); // Sets active and increments the join count.
        ee_w32(join, pads[i]);
        ee_w32(join + 0x04, cars[i]);
        const uint32_t name = native(f_002E66D8, {i});
        char display_name[18]{};
        ee_read_string(name, display_name, sizeof(display_name));
        for (uint32_t k = 0; k < sizeof(display_name); ++k)
            ee_w8(join + 0x08 + k, (uint8_t)display_name[k]);
        ee_w32(join + 0x1C, native(f_002E66B8, {i}));
        log("head-to-head: seat %u joined on pad %u, vehicle %u", i + 1, pads[i], cars[i]);
    }
    ret_s32(0);
    return true;
}

// How strong the computer drivers are: (out {skill range, speed factor}, session). Races with easy, medium and hard
// numbers blend them by the session's level 0..4. Events with a single number (dares, Career Eves, most mod tracks)
// ignore the level, so the chosen difficulty moves their speed by the usual distance between two levels.
extern "C" void port_0015EA98(void);
extern "C" void f_0015EA98(void) {
    const int level = match_rules::active().difficulty - 1;
    if (level < 0) { port_0015EA98(); return; }
    const uint32_t out = arg_u32(0), session = arg_u32(1), back = g_ee.r[31].uw[0];
    const auto at = [&](int l) {
        g_ee.r[4].ud[0] = out; g_ee.r[5].ud[0] = session; g_ee.r[31].ud[0] = back;
        ee_w32(session + 0x28, uint32_t(l));
        port_0015EA98();
        return std::pair{ee_r32(out), ee_r32(out + 4)};
    };
    const auto pro = at(1), now = level == 1 ? pro : at(level);
    float speed;
    std::memcpy(&speed, &now.second, 4);
    if (level != 1 && now == pro) {
        speed = std::max(0.3f, speed + 0.06f * float(level - 1));
        uint32_t bits;
        std::memcpy(&bits, &speed, 4);
        ee_w32(out + 4, bits);
    }
    std::fprintf(stderr, "[SESSION] computer drivers: %s, speed %.3f\n", match_rules::kDifficulty[level], double(speed));
}

// Track screen: *eve = chosen Eve, *aux = 5 (its initial value), options+0x28 = 1 (both
// written by the native screen before it opens); nonzero return = play.
// When the online event finishes and unwinds back to the middle loop, P.track_done is already
// true, so returning 0 exits the middle loop back to the outer loop (f_002A75E0).
extern "C" void f_002C7340(void) {
    if (g_unwind_active || (P.armed && (P.net || g_pending_offline.active || P.event_done) && P.track_done)) {
        log("track screen unwind -> outer loop");
        ret_s32(0);
        return;
    }
    if (P.armed && P.net && P.direct) {
        // The menus let go of the Eve list now and then (0x1255A0), also after the lobby armed this race: the game would
        // then look for a track without a name and stop. Read the list again; if the Eve is really gone, say so.
        const auto named = [] { return !guest_text(kEves + P.eve * kEveStride + 0x28, 40).empty(); };
        if (ee_r32(kEveCount) <= P.eve || !named()) {
            std::fprintf(stderr, "[SESSION] online: Eve list gone before the track screen (count %u), reading it again\n", ee_r32(kEveCount));
            mod_tracks::select(P.net_track); special_events::select(P.req.event, P.net_track);
            reload_action_eves();
            const int eve = find_event_eve(P.net_track, P.req.event);
            const int contest = eve < 0 ? -1 : find_contest(uint32_t(eve), P.req.event);
            if (eve >= 0 && contest >= 0) { P.eve = uint32_t(eve); P.contest = uint32_t(contest); }
            if (eve < 0 || contest < 0 || !named()) {
                race_not_started(P.net_track + " could not be loaded.");
                ret_s32(0);
                return;
            }
        }
        P.track_done = true;
        ee_w32(arg_u32(0), P.eve); ee_w32(arg_u32(1), 5); ee_w32(arg_u32(2) + 0x28, 1);
        if (netplay_hooks::track_chosen) netplay_hooks::track_chosen(special_events::known(P.req.event) ? P.req.track : guest_text(kEves + P.eve * kEveStride + 0x28, 40));
        log("online: track screen answered, Eve %u", P.eve);
        ret_s32(1);
        return;
    }
    if (P.armed && !P.track_done) {
        if (P.players_done) {
            const int eve = find_event_eve(P.req.track, P.req.event);
            if (const char *reason = eve >= 0 && special_events::known(P.req.event) ? nullptr : head_to_head_track_unavailable(eve)) {
                std::fprintf(stderr, "[SESSION] head-to-head: track '%s' %s\n", P.req.track.c_str(), reason);
                race_not_started(P.req.track + " does not have " + P.req.event + " in split-screen.");
                ret_s32(0);
                return;
            }
            P.eve = (uint32_t)eve;
            const std::string track = guest_text(kEves + P.eve * kEveStride + 0x28, 40);
            std::fprintf(stderr, "[SESSION] head-to-head: live track Eve %u '%s'\n", P.eve, track.c_str());
        }
        P.track_done = true;
        ee_w32(arg_u32(0), P.eve);
        ee_w32(arg_u32(1), 5);
        ee_w32(arg_u32(2) + 0x28, 1);
        log("track select answered: Eve %u", P.eve);
        ret_s32(1);
        return;
    }
    if (original_menus_for_test()) { port_002C7340(); return; }
    race_not_started("No track was chosen.");
    ret_s32(0);
}

// First event setup of the session: put the chosen event in the native tracker's pending slot
// so 0x120650 starts it instead of the Eve's opening lobby event.
extern "C" void f_00120650(void) {
    const uint32_t session = g_ee.r[4].uw[0];
    int laps = -1;
    uint32_t selected_contest = 0;
    if (!P.armed) {
        if (ee_r32(kMode) == 0x130) g_in_career_eve = true;
        const uint32_t tracker = ee_r32(kTrackerPtr);
        const uint32_t count = tracker ? ee_r32(tracker + kTrackerCount) : 0;
        std::string track_name;
        if (count > 0) {
            const uint32_t contest0 = ee_r32(tracker + kTrackerList);
            if (contest0 < battle_layout::kContestCapacity) {
                const uint32_t eve = ee_r32(battle_layout::kContestTable + contest0 * battle_layout::kContestStride + 4);
                track_name = eve_track_name(eve);
            }
        }
        if (track_name.empty() && ee_r32(0x004AAFCC) != 0) {
            track_name = eve_track_name(ee_r32(0x004AAFC8));
        }
        if (!track_name.empty()) request_world(track_name);
    }
    if (P.event_done) {
        clear_held_black_fader_for_menu();
    }
    long override_car = -1;
    if (P.armed && P.req.humans <= 1) {
        override_car = (long)P.car;
    } else if (P.career && !P.req.car.empty()) {
        override_car = find_car(P.req.car, P.req.paint);
    }
    if (override_car >= 0) {
        apply_human_vehicle_override((uint32_t)override_car);
    }
    if (P.armed && !P.event_done && P.players_done) {
        P.event_done = true;
        const uint32_t tracker = ee_r32(kTrackerPtr);
        const uint32_t count = tracker ? ee_r32(tracker + kTrackerCount) : 0;
        const std::string wanted = session_event_name(P.req);
        int pos = special_events::known(wanted) && count ? 0 : -1;  // alone in its Eve
        long requested_pos = -1;
        if (!wanted.empty() && wanted[0] == '#') {
            if (number(wanted.substr(1), requested_pos) && requested_pos >= 0 &&
                static_cast<unsigned long>(requested_pos) < count)
                pos = (int)requested_pos;
        } else if (pos < 0) {
            const std::string canonical = canonical_contest_alias(wanted);
            int battle_8 = -1, battle_4 = -1, first_battle = -1;
            for (uint32_t i = 0; i < count && i < 64; ++i) {
                const uint32_t contest = ee_r32(tracker + kTrackerList + 4 * i);
                const std::string name = guest_text(native(f_001252C0, {contest}), 40);
                if (ieq(name, wanted)) { pos = (int)i; break; }
                if (pos < 0 && ieq(canonical_contest_alias(name), canonical)) pos = (int)i;
                if (ieq(name, "Battle (8 AI)")) battle_8 = (int)i;
                else if (ieq(name, "Battle (4 AI)")) battle_4 = (int)i;
                else if (ieq(name, "Battle") && first_battle < 0) first_battle = (int)i;
            }
            if (pos < 0 && (is_battle_request_name(wanted) || is_battle_request_name(canonical))) {
                if (battle_8 >= 0) pos = battle_8;
                else if (battle_4 >= 0) pos = battle_4;
                else if (first_battle >= 0) pos = first_battle;
            }
        }
        if (pos >= 0) {
            // Native EventSetupSelectInitial below builds the selected event's roster
            // before GameDoHeadToHead can enter the race.
            const uint32_t contest = ee_r32(tracker + kTrackerList + 4 * (uint32_t)pos);
            selected_contest = contest;
            laps = P.req.laps;
            native(f_00120BE8, {(uint32_t)pos});
            log("head-to-head: selected tracker position %u (contest %u)", (uint32_t)pos, contest);
        } else {
            std::fprintf(stderr, "[SESSION] head-to-head: event '%s' unavailable\n", wanted.c_str());
            race_not_started(P.req.track + " does not have " + P.req.event + " in split-screen.");
        }
    }
    if (P.armed && !P.event_done) {
        P.event_done = true;
        const uint32_t tracker = ee_r32(kTrackerPtr);
        const uint32_t count = tracker ? ee_r32(tracker + kTrackerCount) : 0;
        int pos = -1;
        for (uint32_t i = 0; i < count && i < 64; ++i)
            if (ee_r32(tracker + kTrackerList + 4 * i) == P.contest) pos = (int)i;
        // Match by name if the catalog ID does not appear in the active tracker.
        const std::string wanted = P.net ? P.req.event : session_event_name(P.req);
        for (uint32_t i = 0; pos < 0 && i < count && i < 64; ++i)
            if (ieq(guest_text(native(f_001252C0, {ee_r32(tracker + kTrackerList + 4 * i)}), 40), wanted)) pos = (int)i;
        if (pos < 0) {
            std::fprintf(stderr, "[SESSION] events in this list:");
            for (uint32_t i = 0; i < count && i < 64; ++i)
                std::fprintf(stderr, " [%s]", guest_text(native(f_001252C0, {ee_r32(tracker + kTrackerList + 4 * i)}), 40).c_str());
            std::fprintf(stderr, "\n");
        }
        if (pos >= 0) {
            selected_contest = ee_r32(tracker + kTrackerList + 4 * (uint32_t)pos);
            native(f_00120BE8, {(uint32_t)pos});
            laps = P.req.laps;
            log("event pre-selected: tracker position %u (contest %u)", (uint32_t)pos, P.contest);
        } else {
            race_not_started(P.req.track + " does not have " + P.req.event + ".");
        }
    }
    // Developer (EOD_CAREER_EVE + EOD_CAREER_LAST=1, src/hle_dev_career.cpp): a Career Eve starts
    // its LAST listed event (an added Career Battle) instead of the opening lobby event.
    static bool career_last_done = false;
    if (!P.armed && !career_last_done && std::getenv("EOD_CAREER_EVE") && std::getenv("EOD_CAREER_LAST")) {
        career_last_done = true;
        const uint32_t tracker = ee_r32(kTrackerPtr);
        const uint32_t count = tracker ? ee_r32(tracker + kTrackerCount) : 0;
        if (count) {
            std::fprintf(stderr, "[CAREER_EVE] event list (%u):", count);
            for (uint32_t i = 0; i < count && i < 64; ++i) std::fprintf(stderr, " %u", ee_r32(tracker + kTrackerList + 4 * i));
            std::fprintf(stderr, "; starting position %u\n", count - 1);
            native(f_00120BE8, {count - 1});
        }
    }
    port_00120650();
    if (override_car >= 0) {
        const uint32_t v = apply_human_vehicle_override((uint32_t)override_car);
        if (v && session && !(session & 3) && session <= EE_RAM_SIZE - battle_layout::setup_off(0x9A8)) {
            const uint32_t pcount = ee_r32(session + battle_layout::setup_off(0x98C));
            const uint32_t event_type = ee_r32(session + battle_layout::setup_off(0x9A4));
            for (uint32_t i = 0; i < pcount && i < battle_layout::kCapacity; ++i) {
                const uint32_t rec = session + 0x2C + i * 0x78;
                // The roster put this human in the event's own chassis (Gauntlet hearse, Detention bus): keep it.
                if (ee_r32(rec) == 0x50 && (field_plan::chosen() ? field_plan::hunted(int(i)) : special_chassis::drives(event_type, ee_r32(rec + 0x6C)))) continue;
                if (ee_r32(rec) == 0x50 && (ee_r8(rec + 0x70) & 3) == 0) {
                    if (ee_r32(rec + 0x6C) != (uint32_t)override_car) {
                        ee_w32(rec + 0x6C, (uint32_t)override_car);
                        ee_w32(rec + 0x74, ee_r32(v + 0x48));
                        for (uint32_t k = 0; k < 32; ++k) ee_w8(rec + 0x44 + k, ee_r8(v + 8 + k));
                        if (P.career) ee_w8(rec + 0x70, ee_r8(rec + 0x70) & ~4u);
                        log("human slot 0 vehicle record bound to %u", (uint32_t)override_car);
                    }
                    break;
                }
            }
        }
    }
    if (laps < 0 || ee_r32(session + kSessionContest) != selected_contest) return;
    // Gauntlet and Detention also run on the lap count (0x48501C: Hearse / bus laps).
    const uint32_t event_code = ee_r32(session + kSessionEventType);
    const events::Referee referee = events::of(event_code).referee;
    if (!(event_code & kLapRaceFlag) && referee != events::Referee::Gauntlet && referee != events::Referee::Detention) {
        log("laps= ignored for contest %u (no lap race)", selected_contest);
        return;
    }
    // Native setup scales the catalog lap count by the profile race length, then copies it here.
    // 0x114860 uses this session descriptor to initialize the race. Override the final count
    // for this race while keeping the catalog and profile available for later native events.
    if (session_test_native_lap() && P.net)
        ee_w32(session + kSessionAIStrength, kHardAIStrength);
    const uint32_t previous = ee_r32(session + kSessionLaps);
    ee_w32(session + kSessionLaps, (uint32_t)laps);
    log("race lap count set to %u (was %u, contest %u)", (uint32_t)laps, previous, selected_contest);
}

// EveHasMoreEvents (0x120FB8) is checked before each contest in GameDoSingle's inner loop
// (0x2A2FC4). Online: once the single event has run (P.event_done), returning 0 leaves the Eve
// (f_00114358 below also sets 0x437BA8, so ContestRun 0x114860 ends before RaceDayDo 0x11F640).
// Offline hub launches (g_pending_offline) defer to the native answer; a Career Eve's RaceDayDo
// (native, below) picks the next event, which returns to this loop and runs 0x120650 -> 0x114860.
#include "decomp_race_lifecycle.h"

// Career Eve (CareerDoEve 0x2DDC08 -> ContestRun 0x114860, outside a session match): the race-over panel 0x1039B0,
// the post-race screen 0x10BBA0 and the Race Day wheel (RaceDayDo 0x11F640) never run. After each recorded event
// the Unified UI shows its results (every car) with the Eve standings (src/eve_tracker.cpp) and holds the game
// (overlay_paused) until NEXT EVENT / CONTINUE or QUIT EVE. QUIT EVE: RaceDayDo answers 0 without picking an event
// (ContestRun ends; Career trackers also get the retail quit record 0x121578) and EveHasMoreEvents answers 0 once,
// so CareerDoEve leaves through its own teardown (0x11FEE8), awards, unlock and rank checks, as the wheel's Exit.
namespace {
// Owner override (docs/128_CAR_ACCEPTANCE.md + 2026-12-26): offline Career runs retail Eve flow natively
// (starting sprint 0x1C02, Race Day Wheel turaceday.lyt, Change Car tucar.lyt, Repair turepair.lyt,
// RaceOverPanel 0x1039B0 hits/linger, PostRaceScreen 0x10BBA0 replay).
bool career_eve_contest() { return false; }

// After RunRaceContest recorded the event: its results (every car) with the Eve standings, held until the player answers.
void show_eve_event_results() {
    const uint32_t t = eve_tracker::active();
    if (!g_eve_results_ready || !t) return;
    g_eve_results_ready = false;
    unified_results::RaceResults r = g_eve_results;
    const eve_tracker::Progress p = eve_tracker::progress(t);
    std::vector<eve_tracker::Row> rows(battle_layout::kMaxCars);
    const int n = eve_tracker::overall(t, rows.data(), (int)rows.size());
    // The Eve scored the places of the results struct RunRaceContest recorded (master vtable +116); show those.
    for (auto &e : r.entries)
        if (const int place = eve_tracker::slot_place(e.slot); place > 0) e.place = place;
    std::stable_sort(r.entries.begin(), r.entries.end(), [](const auto &a, const auto &b) { return a.place < b.place; });
    for (auto &e : r.entries) {
        const int id = eve_tracker::slot_driver(e.slot);
        for (int i = 0; i < n; ++i)
            if (rows[i].id == id) { e.eve_place = rows[i].place; e.eve_points = rows[i].points; break; }
    }
    r.eve_final = p.complete;
    r.eve_events = std::max(1, p.total);
    r.eve_event = std::clamp(p.done, 1, r.eve_events);
    log(p.complete ? "career eve: event %u of %u results (%u cars), eve complete" : "career eve: event %u of %u results (%u cars)",
        (uint32_t)r.eve_event, (uint32_t)r.eve_events, (uint32_t)r.entries.size());
    {  // the Eve's field is drawn once with unique names (src/battle_bots.cpp name_repeated_drivers)
        std::vector<std::string> names;
        for (const auto &e : r.entries) names.push_back(e.driver);
        std::sort(names.begin(), names.end());
        for (size_t i = 1; i < names.size(); ++i)
            if (names[i] == names[i - 1]) std::fprintf(stderr, "[SESSION] career eve: two entrants named '%s'\n", names[i].c_str());
    }
    for (const auto &e : r.entries)
        if (e.local)
            std::fprintf(stderr, "[SESSION] career eve: player slot %d finished %d, Eve place %d with %d points (leader %d points, %d drivers)\n",
                         e.slot, e.place, e.eve_place, e.eve_points, n ? rows[0].points : 0, n);
    unified_results::show(r);
    while (unified_results::active()) {
        g_ee.r[31].ud[0] = 0;
        f_0035C3F8();  // the vblank holds the game (overlay_paused) until the player answers
    }
    const unified_results::Choice c = unified_results::take_choice();
    if (!p.complete && c == unified_results::Choice::Restart) {
        log("career eve: QUIT EVE");
        g_eve_quit = true;
    }
}
}  // namespace

// RaceDayDo (0x11F640, ContestRun's per-event step; a0 = ContestRun's "score this event" flag): the retail Race Day
// wheel (0x36E6F0) never opens. Its Event pick (0x36E340) is reproduced:
//  - first pass of a ContestRun (0x4394E0 == 4, set by 0x11F9C0): run the event already set up and score it; the
//    race starts through ContestRun's own pre-picked-event start (0x2DE1F8 ? 0x1147C8 : state 0x1102).
//  - after a race: select the Eve's next event (SelectEvent 0x120BE8; ContestRun ends, CareerDoEve sets it up and
//    ContestRun races it on its pre-picked path 0x120EE0), or none once the Eve is complete / quit (HasMore -> 0).
// Kept state side effects of the retail RaceDayDo: 0x120EB8 (0x3C4BEC set: the race state 0x4394E0 becomes 2, so a
// pre-picked event is never raced twice), RequestPhysicsUnpause (0x1766F8),
// game input back on (0x2031F8(1); RunRaceContest turned it off before its post-race screen 0x10BBA0).
extern "C" void f_0011F640(void) {
    // Offline Career runs retail RaceDayDo natively (Starting Sprint 0x1C02, Race Day Wheel turaceday.lyt,
    // Change Car tucar.lyt, Repair turepair.lyt, Standings tustand.lyt).
    if (!session_unified_match()) g_in_career_eve = true;
    eod_eve_0011F640();
}

extern "C" void f_00120FB8(void) {
    if (g_eve_quit) {
        g_eve_quit = false;
        g_in_career_eve = false;
        log("career eve quit -> leave Eve inner loop");
        ret_s32(0);
        return;
    }
    if (g_unwind_active || (session_unified_match() && P.event_done)) {
        g_in_career_eve = false;
        log("event finished / unwind -> leave Eve inner loop");
        ret_s32(0);
        return;
    }
    eod_race_00120FB8();
    if (g_ee.r[2].uw[0] == 0) g_in_career_eve = false;
}

void session_abort_event() {
    if (!g_ram) return;
    end_offline_match_layers();
    // 0x00437BB8: race frame loop active flag (f_00114020)
    // 0x00437BAC: race quit flag (prevents retry and skips post-race scoring in f_00114358)
    // 0x00437BA8: contest loop exit flag (exits f_00114860 back to GameDoSingle)
    if (ee_r32(0x00437BB8) != 0) {
        ee_w32(0x00437BAC, 1);
        ee_w32(0x00437BA8, 1);
        ee_w32(0x00437BB8, 0);
        log("aborted active race loop -> unwinding to main menu");
    }
}

static std::atomic<bool> g_offline_restart_requested{false};

bool session_restart_offline_race() {
    if (!g_ram || P.net) return false;
    // Active race frame loop (0x00437BB8): works for Career Eves, Troy's Place, infield/side
    // challenges, Solo, and Split-Screen without leaving Career or touching offline saves.
    if (ee_r32(0x00437BB8) == 0) return false;
    g_offline_restart_requested.store(true, std::memory_order_release);
    ee_w32(0x00437BAC, 0);  // clear quit flag so RunRaceContest (0x114358) retries in place
    ee_w32(0x00437BB8, 0);  // exit current frame loop cleanly
    log("offline restart race requested -> retrying current heat/race");
    return true;
}

bool session_take_offline_restart_request() {
    return g_offline_restart_requested.exchange(false, std::memory_order_acq_rel);
}

bool session_career_exit_event() {
    if (session_ee_state() != EEStateKind::CareerEve) return false;
    g_offline_restart_requested.store(false, std::memory_order_release);
    g_eve_quit = true;
    g_in_career_eve = false;
    if (uint32_t t = eve_tracker::active()) eve_tracker::quit_eve(t);
    session_abort_event();
    log("career exit event -> returning to Home Base");
    return true;
}

// Hook 0x13D448: player a1 drives with pad a0. Every caller passes the pad of the last pad event, once the Start press in
// an old menu. In a session that can be an empty port, and the race then stops to wait for it. One player is always on pad 1.
extern "C" void f_0013D448() {
    if (P.armed && P.req.humans <= 1 && g_ee.r[5].uw[0] == 0) g_ee.r[4].ud[0] = 0;
    port_0013D448();
}

// The native contest clears the exit flag during teardown. Its caller ContestRun (0x114860, loop at
// 0x114B48) checks it right after return: clear -> RaceDayDo 0x11F640 (native below: Career Eves pick their
// next event; the retail "Standings / Event / Exit" wheel never opens). A session match (finished, quit or restarted) sets it,
// so ContestRun returns to GameDoSingle, EveHasMoreEvents (f_00120FB8) answers 0 and the session unwinds to
// the main menu (f_002A1298), where the Unified UI opens: the results view of a finished offline match
// (collected at 0x114620 below), else the hub, or a queued transition starts the next match.
static bool g_net_finish_done = false;  // this online race's local finish was reported (the panel asks every frame)

extern "C" void f_00114358() {
    g_net_finish_done = false;
    const bool session_match = session_unified_match() && g_ee.r[31].uw[0] == 0x00114BA0;
    const bool career = career_eve_contest();
    if (career) g_in_career_eve = true;
    eod_race_00114358();
    if (career && !original_menus_for_test()) show_eve_event_results();
    if (!session_match) return;
    ee_w32(0x00437BA8, 1);
}

// Race-over panel 0x1039B0 ("You Finished Nth In The Event" / Event Pts / Continue / View Replay): the race HUD
// 0x102690 draws it every frame once a local player is done, and the race loop 0x114020 keeps running until its
// Continue (0x1132C8) clears the frame-loop flag 0x437BB8. A session match never shows it: the first frame it
// would draw, the final standings (live race director / master, every car) are kept for the Unified UI results
// view and the loop flag is cleared exactly as Continue does, so the contest ends and unwinds to the main menu.
static bool g_finish_recorded = false;  // this local race's result was kept
static void record_finish() {
    const auto results = race_results::collect(0, false);
    race_results::log(results);
    dares::Finish end{.cars = int(results.entries.size()), .online = P.net, .cheats = cheats_on()};
    for (const auto &e : results.entries) if (e.local && (!end.place || e.place < end.place)) {
        end.place = e.place;  // the players sit at the end of the grid, in order
        end.player = 1 + int(std::count_if(results.entries.begin(), results.entries.end(), [&](const auto &o) { return o.local && o.slot < e.slot; }));
    }
    dares::finish(end);
    g_finish_recorded = true;
    if (!P.net) play_stats::count(P.req.humans > 1 ? "done:split" : "done:solo");
    if (!P.net && !dares::find(P.req.event)) {  // a dare has its own result page
        g_finished_results = results;
        g_finished_results_ready = true;
    }
}

extern "C" void f_001039B0(void) {
    const bool career = career_eve_contest();
    if (original_menus_for_test()) {
        static bool ready = false;
        const bool now = ee_r32(arg_u32(0) + 0x280) != 0;  // it takes Accept once every line is counted up
        if (now && !ready) std::fprintf(stderr, "[MENU_RUN] opens caller=001039b0\n");
        ready = now;
    }
    if (original_menus_for_test() || (!session_unified_match() && !career)) { port_001039B0(); return; }
    if (ee_r32(0x00437BB8) == 0) return;
    if (!career && !P.net && !g_unwind_active && match_hooks::goes_on && match_hooks::goes_on()) return;
    const bool finished = !g_unwind_active && ee_r32(0x00437BAC) == 0;
    if (finished) feats::check();
    if (career) {
        if (ee_r32(0x00437BAC) == 0) {
            g_eve_results = race_results::collect(0, false);
            g_eve_results_ready = true;
            play_stats::count("done:career");
            race_results::log(g_eve_results);
        }
        log("career eve race over -> Unified UI results");
        ee_w32(0x00437BB8, 0);
        return;
    }
    if (finished && !g_net_finish_done && (!P.net || dares::find(P.req.event))) {
        g_net_finish_done = P.net;
        // Online others still race: only a crossed finish line is final. A wrecked car, or an arena, waits for the shared results.
        bool final = !P.net;
        if (P.net) {
            const auto now = race_results::collect(0, false);
            for (const auto &e : now.entries) final |= e.local && now.kind == unified_results::Kind::Race && e.status == unified_results::Status::Finished;
        }
        if (final) record_finish();
    }
    // Online the race goes on for the others: the shared countdown and results end it (Session::event_frame).
    if (P.net) return;
    log("race over -> leave the race for the Unified UI");
    ee_w32(0x00437BB8, 0);
}

// Around the race loop 0x114020 (RunRaceContest). Split-screen never draws the panel above and skips the post-race
// screen below, so its finish is kept here, while the drivers and cars still exist.
void session_race_loop_begins() { g_finish_recorded = false; play_stats::race_begins(); }
void session_race_loop_ended() {
    play_stats::race_ended();
    if (!session_unified_match() || P.net || P.req.humans < 2 || g_finish_recorded || g_unwind_active || ee_r32(0x00437BAC) != 0) return;
    feats::check();
    record_finish();
}
// Online the shared results end the event. An arena event has drawn no panel by then, so its dare is kept here.
void session_online_event_over() {
    if (P.net && !g_finish_recorded && dares::find(P.req.event)) record_finish();
}
bool session_split_results_ready() { return session_unified_match() && !P.net && P.req.humans > 1 && g_finished_results_ready; }

// Post-race screen 0x10BBA0 (RunRaceContest 0x114620, after the race loop): never for a session match.
extern "C" void f_0010BBA0(void) {
    if (original_menus_for_test()) std::fprintf(stderr, "[MENU_RUN] opens caller=0010bba0\n");
    if (original_menus_for_test() || (!session_unified_match() && !career_eve_contest())) { port_0010BBA0(); return; }
    if (!g_finished_results_ready || P.net) { log("post-race screen 0x10BBA0 skipped"); return; }
    // Our own results page, with the race still loaded behind it: that is what the replay needs.
    g_finished_results_ready = false;
    const auto results = g_finished_results;
    log("race over -> Unified UI results");
    unified_results::allow_replay(P.req.humans < 2 && ee_r32(0x00482560) > 60);  // frames recorded
    do {
        unified_results::show(results);
        while (unified_results::active() && !g_unwind_active) {
            g_ee.r[31].ud[0] = 0;
            f_0035C3F8();  // the vblank holds the game (overlay_paused) until the player answers
        }
        if (unified_results::take_choice() != unified_results::Choice::Replay) break;
        race_replay_run();
    } while (!g_unwind_active);
    unified_results::allow_replay(false);
}
