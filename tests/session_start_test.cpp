#include <cstdlib>
// Parser tests for the EOD_DIRECT_START developer hook (no guest memory needed).
#include "session_start.h"
#include "core/cpu.h"
#include "core/memory.h"
#include "platform/keyboard_input.h"
#include <cstdio>
#include <cstring>
#include "eve_tracker.h"
#include "mutator_engine.h"
#include "mutator_hooks.h"
#include "race_results.h"
#include "mod_tracks.h"
namespace mod_tracks {  // no added tracks
bool sync() { return false; }
const std::vector<Track> &list() { static const std::vector<Track> none; return none; }
const Track *find(const std::string &) { return nullptr; }
bool select(const std::string &) { return false; }
}
#include "vfs/custom_map.h"
std::filesystem::path g_mounted_map;   // the last map the game asked for
bool g_map_mounts = true;
std::string overlay_platform_mods_root() { return "mods_root"; }
namespace eod::vfs {
bool mount_map(const std::filesystem::path &archive, Layer layer, std::string &error, const std::string &) {
    if (layer != Layer::EphemeralPie) std::abort();
    g_mounted_map = archive;
    if (!g_map_mounts) error = "It is damaged.";
    return g_map_mounts;
}
}
#include "special_events.h"
namespace special_events {  // no dares or restored events
bool known(const std::string &) { return false; }
std::string plain_name(const std::string &event) { return event; }
bool select(const std::string &, const std::string &) { return false; }
int eve() { return -1; }
std::vector<const Restored *> restored_on(const std::string &) { return {}; }
const Restored *restored(const std::string &) { return nullptr; }
}
namespace dares {
void set_drivers(int) {}
void begin(const std::string &, const Setup &) {}
void finish(const Finish &) {}
const Dare *find(const std::string &) { return nullptr; }
}
namespace feats { void check() {} }
#include "mod_cars.h"
namespace mod_cars {  // no added cars
bool sync() { return false; }
void apply() {}
const Series *series_of(uint32_t) { return nullptr; }
}
namespace native_garage { void request_paint_after_menu() {} }
namespace mutator {
static int g_stub_reset_match_calls = 0;
static Engine g_stub_mutator_engine;
Engine &engine() { return g_stub_mutator_engine; }
void Engine::reset_match() { ++g_stub_reset_match_calls; mutator_hooks::reset(); }
}  // namespace mutator
// Career Eve / results routing (src/eve_tracker.cpp, src/race_results.cpp): not exercised by the parser tests.
namespace eve_tracker {
uint32_t active() { return 0; }
Progress progress(uint32_t) { return {}; }
int next_event(uint32_t) { return -1; }
int overall(uint32_t, Row *, int) { return 0; }
int slot_driver(int) { return 0; }
int slot_place(int) { return 0; }
void quit_eve(uint32_t) {}
}  // namespace eve_tracker
namespace race_results {
unified_results::RaceResults collect(uint32_t, bool, const std::string &, const std::string &) { return {}; }
void log(const unified_results::RaceResults &) {}
}  // namespace race_results
bool battle_bots_human_special(uint32_t, uint32_t) { return false; }
int g_contest_run_depth = 0;
int battle_events_begin_blank_map(uint32_t) { return -1; }
void battle_events_end_blank_map() {}
EEState g_ee{};
uint8_t *g_ram = nullptr;
[[noreturn]] void fatal(const char *, ...) { std::abort(); }  // developer EOD_FATAL_TEST path; never reached here
static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)
void gs_overlay_redraw() {}
void overlay_ask_pause() {}
void race_replay_run() {}
namespace extras { void at_home() {} }
extern "C" {
uint32_t ee_read32_slow(uint32_t) { return 0; }
uint8_t ee_read8_slow(uint32_t) { std::abort(); }
void ee_write32_slow(uint32_t, uint32_t) {}
void ee_write8_slow(uint32_t, uint8_t) { std::abort(); }
// Hook entry points / minimal H2H test stubs.
static int g_stub_selected_pos = -1;
static uint32_t g_stub_join_next = 0x00500000;
static uint32_t g_stub_contest_names[4] = {};
void f_002A3220() { std::abort(); }
void port_0013D448() {} void port_001039B0() {} void port_0010BBA0() {} void f_001147C8() {} void f_00175648() {} void f_001766F8() {}
void eod_eve_0011F640() {}
void f_002031F8() {} void f_002DE1F8() {} void f_0035C3F8() {} void f_0038FF40() {}

void f_002B9858() { g_ee.r[2].ud[0] = g_stub_join_next; g_stub_join_next += 0x40; }
void f_002E66B8() { g_ee.r[2].ud[0] = g_ee.r[4].uw[0]; }
void f_002E66D8() { g_ee.r[2].ud[0] = 0x00501000; }
void f_002E66F8() { g_ee.r[2].ud[0] = 4; }
void f_00335110() { g_ee.r[2].ud[0] = 0; }
void f_003356D0() { uint32_t p = g_ee.r[4].uw[0]; g_ee.r[2].ud[0] = (p == 0 || p == 4) ? 1u : 0u; }
void f_00114358_orig() {}
void f_00335518_orig(void) {}
void *ee_ptr(uint32_t a) { return g_ram + a; }
void eod_race_00114358(void) { f_00114358_orig(); }
void port_002A1298(void) {} void port_002BEC08(void) {} void port_002A75E0(void) {}
void port_002C7340(void) {} void port_00270C10(void) {} void port_0015EA98(void) {} void eod_menu_00270C10(void) { port_00270C10(); } void port_00120650(void) {} void f_00120FB8_orig(void) {} void eod_race_00120FB8(void) { f_00120FB8_orig(); } void f_002A2C98(void) {}
void f_00119428(void) {} void f_00128CB0(void) {} void f_002C1338(void) {} void f_00116558_orig(void) {}
void f_00120BE8(void) { g_stub_selected_pos = (int)g_ee.r[4].uw[0]; }
void f_001252C0(void) { uint32_t c = g_ee.r[4].uw[0]; g_ee.r[2].ud[0] = c < 4 ? g_stub_contest_names[c] : 0; }
void f_00123958(void) {}
void f_001255A0(void) {}
void f_0012CC40() { std::abort(); }
void f_002E06A0() { std::abort(); }
void f_002E0AF8() { std::abort(); }
void f_002E0098() { std::abort(); }
EEFunc ee_lookup_func(uint32_t) { std::abort(); }
}
uint64_t kernel_vblank_count() { return 0; }
void arcade_mod_badges_run_menu(uint32_t, void (*run_menu)()) { run_menu(); }
extern "C" {
}
extern "C" {
void f_00270C10(void);
void f_00120650(void);
}
int main() {
    using session_catalog::is_online_driver_choice;
    CHECK(is_online_driver_choice({14, "Moth", 0}));
    CHECK(is_online_driver_choice({505, "Bus", 0}));
    CHECK(is_online_driver_choice({600, "Custom Hatchback", 0}));
    CHECK(!is_online_driver_choice({0, "", 0}));
    for (uint32_t id = 400; id <= 413; ++id)
        CHECK(!is_online_driver_choice({id, "Renamed attachment", 0}));
    CHECK(!is_online_driver_choice({701, "Trailer", 0}));
    CHECK(!is_online_driver_choice({701, "trailer6", 0}));
    CHECK(is_online_driver_choice({702, "Trailer Rally", 0}));
    CHECK(!is_online_driver_choice({702, "Towable Camper", 0, true}));
    SessionRequest r; std::string e;
    CHECK(session_parse("mode=action;track=Anoka;event=Battle (8 AI);car=Phantom;paint=0;humans=1", r, e));
    CHECK(r.track == "Anoka" && r.event == "Battle (8 AI)" && r.car == "Phantom" && r.paint == 0 && r.laps == -1);
    CHECK(session_event_name(r) == "Battle (8 AI)");
    CHECK(session_parse("track=Anoka;event=battle;ai=4;car=12", r, e) && session_event_name(r) == "Battle (4 AI)");
    CHECK(session_parse("track=Anoka;event=No-Rules Race;car=Phantom;laps=1", r, e) && r.laps == 1);
    CHECK(session_parse("track=Anoka;event=No-Rules Race;car=Phantom;laps=50", r, e) && r.laps == 50);
    CHECK(!session_parse("track=Anoka;event=No-Rules Race;car=Phantom;laps=0", r, e));
    CHECK(!session_parse("track=Anoka;event=No-Rules Race;car=Phantom;laps=51", r, e));
    CHECK(!session_parse("track=Anoka;event=No-Rules Race;car=Phantom;laps=1.5", r, e));
    CHECK(!session_parse("mode=career;laps=5", r, e));
    CHECK(session_parse("track=Anoka;event=No-Rules Race;car=Phantom;humans=2;laps=5", r, e) && r.humans == 2 && r.laps == 5);
    CHECK(!session_parse("track=Anoka;event=x;car=y;bogus=1", r, e));
    CHECK(!session_parse("mode=career;track=a;event=b;car=c", r, e));
    CHECK(session_parse("mode=career", r, e) && r.mode == "career" && r.place == "home" && r.eve == -1);
    CHECK(session_parse("mode=career;place=dealer", r, e) && career_place_index(r.place) == 3);
    CHECK(session_parse("mode=career;place=TJ's;eve=2", r, e) && career_place_index(r.place) == 1 && r.eve == 2);
    CHECK(session_parse("mode=career;place=here", r, e));
    CHECK(career_place_index("troy's place") == 7 && career_place_index("garage") == 4 && career_place_index("gate 2") == 6 && career_place_index("5") == 5);
    CHECK(!session_parse("mode=career;place=moon", r, e));
    CHECK(!session_parse("mode=career;eve=99", r, e));
    CHECK(!session_parse("track=a;event=b;car=c;place=home", r, e));
    CHECK(session_parse("track=a;event=b;car=c;humans=2", r, e) && r.humans == 2);
    CHECK(session_parse("track=a;event=b;car=c;humans=2;ai=4", r, e) && r.humans == 2 && r.ai == 4);
    CHECK(!session_parse("track=a;event=b;car=c;humans=5", r, e));
    CHECK(!session_parse("track=a;event=b", r, e));

    // PendingOfflineMatch lifecycle & session_ai_override
    PendingOfflineMatch off;
    off.track = "Anoka";
    off.event = "Battle";
    off.humans = 4;
    off.ai_bots = 8;
    off.laps = 5;
    off.gametype_preset = 2;
    session_set_pending_offline(off);
    CHECK(session_pending_offline().active);
    CHECK(session_ai_override() == 8);
    session_clear_pending_offline();
    CHECK(!session_pending_offline().active);
    CHECK(session_ai_override() == -1);

    // Resettable PendingCareerWarp lifecycle
    career_warp_arm(3, 5, 10);
    CHECK(career_warp_state().active && career_warp_state().target_place == 3 && career_warp_state().target_eve == 5);
    career_warp_clear();
    CHECK(!career_warp_state().active && career_warp_state().target_place == -1);

    // Mock Career & Action state unwind -> MainMenu (0x002A1298)
    std::vector<uint8_t> ram(EE_RAM_SIZE, 0);
    g_ram = ram.data();
    ee_w32(0x003C4C04, 0x130); // Career mode
    ee_w32(0x003CDA04, 0x10000); // HomeDriver active (CareerRoam)
    ee_w32(0x003D937C, 1); // New Career flag
    CHECK(session_ee_state() == EEStateKind::CareerRoam);

    SessionTransition tr;
    tr.target = TransitionTarget::Hub;
    unified_results::eve_pick_open({.title = "CHOOSE AN EVE", .options = {{.id = 0, .name = "Eve 0"}}});
    session_request_transition(tr);
    CHECK(session_unwind_active());
    CHECK(ee_r32(0x003D93A8) == 1);
    CHECK(ee_r32(0x003D81C4) == 0xFFFFFFFFu);
    CHECK(ee_r32(0x003D937C) == 0); // Cleared for clean exit
    CHECK(ee_r32(0x004A1AC0) == 1);
    CHECK(!unified_results::eve_pick_active());
    CHECK(mutator::g_stub_reset_match_calls > 0);
    {
        int pick_id = 0;
        CHECK(unified_results::eve_pick_take(pick_id) && pick_id == -2);
    }

    // Arbitrary Career callers during unwind must immediately cancel (-1) and assert 0x4A1AC0=1
    ee_w32(0x004A1AC0, 0);
    g_ee.r[31].ud[0] = 0x00370000;
    f_00270C10();
    CHECK(g_ee.r[2].sw[0] == -1 && ee_r32(0x004A1AC0) == 1);
    ee_w32(0x004A1AC0, 0);
    g_ee.r[31].ud[0] = 0x003861B4;
    f_00270C10();
    CHECK(g_ee.r[2].sw[0] == -1 && ee_r32(0x004A1AC0) == 1);

    // Career Hub MenuRun (0x0036AB8C) must return 7 (Exit Career)
    g_ee.r[31].ud[0] = 0x0036AB8C;
    f_00270C10();
    CHECK(g_ee.r[2].sw[0] == 7);

    // Career Exit confirm dialog (0x00272030) must return -2 (Yes)
    g_ee.r[31].ud[0] = 0x00272030;
    f_00270C10();
    CHECK(g_ee.r[2].sw[0] == -2);

    // Head-to-head join screen (0x002B8120) must return 1 (back)
    g_ee.r[31].ud[0] = 0x002B8120;
    f_00270C10();
    CHECK(g_ee.r[2].sw[0] == 1);

    // Unwind watchdog (>180 frames) re-asserts unwind flags and closes eve_pick/results
    ee_w32(0x004A1AC0, 0);
    ee_w32(0x003D93A8, 0);
    ee_w32(0x003D81C4, 0);
    ee_w32(0x003D937C, 1);
    unified_results::eve_pick_open({.title = "WHICH CAR?", .cars = true, .options = {{.id = 0, .name = "Algar"}}});
    unified_results::show({});
    for (int f = 0; f < 180; ++f) session_unwind_watchdog_tick();
    CHECK(ee_r32(0x004A1AC0) == 0 && unified_results::eve_pick_active() && unified_results::active());
    session_unwind_watchdog_tick(); // frame 181 triggers re-assertion
    CHECK(ee_r32(0x004A1AC0) == 1 && ee_r32(0x003D93A8) == 1 &&
          ee_r32(0x003D81C4) == 0xFFFFFFFFu && ee_r32(0x003D937C) == 0);
    CHECK(!unified_results::eve_pick_active() && !unified_results::active());

    // EveHasMoreEvents (0x00120FB8) must return 0 during unwind
    f_00120FB8();
    CHECK(g_ee.r[2].sw[0] == 0);

    // Simulate CareerRun teardown clearing HomeDriver (0x003CDA04) and restoring kMode=0x12F
    ee_w32(0x003CDA04, 0);
    ee_w32(0x003C4C04, 0x12F);
    // Reaching f_002A1298 clears unwind flags
    f_002A1298();
    CHECK(!session_unwind_active());
    CHECK(session_ee_state() == EEStateKind::MainMenu);

    // Synchronous Main Menu Career transition returns 15 without pulsing CROSS
    SessionTransition go_career;
    go_career.target = TransitionTarget::Career;
    ee_w32(0x003D937C, 1);
    ee_w32(0x003D93A8, 1);
    session_request_transition(go_career);
    g_ee.r[31].ud[0] = 0x002A16D8;
    f_00270C10();
    CHECK(g_ee.r[2].sw[0] == 15);
    CHECK(ee_r32(0x003D937C) == 0 && ee_r32(0x003D93A8) == 0);

    // New Career sets 0x3D937C=1 so f_002DDFB8 initializes a fresh Career
    SessionTransition go_new_career;
    go_new_career.target = TransitionTarget::Career;
    go_new_career.new_career = true;
    ee_w32(0x003D93A8, 1);
    ee_w32(0x003D93A4, 1);
    ee_w32(0x004AAFCC, 1);
    session_request_transition(go_new_career);
    g_ee.r[31].ud[0] = 0x002A16D8;
    f_00270C10();
    CHECK(g_ee.r[2].sw[0] == 15);
    CHECK(ee_r32(0x003D937C) == 1 && ee_r32(0x003D93A8) == 0 && ee_r32(0x003D93A4) == 0 && ee_r32(0x004AAFCC) == 0);
    session_cancel_transition();

    // g_in_career_eve & 0x3D93A4/0x3D93A8 -> CareerEve even when 0x437BB8 == 0
    ee_w32(0x003CDA04, 0);
    ee_w32(0x003C4C04, 0x130);
    ee_w32(0x00437BB8, 0);
    ee_w32(0x003D93A4, 0);
    ee_w32(0x003D93A8, 0);
    CHECK(session_ee_state() == EEStateKind::CareerHub);
    session_set_in_career_eve(true);
    CHECK(session_ee_state() == EEStateKind::CareerEve);
    session_set_in_career_eve(false);
    CHECK(session_ee_state() == EEStateKind::CareerHub);
    ee_w32(0x003D93A4, 1);
    CHECK(session_ee_state() == EEStateKind::CareerEve);

    // session_force_reset_to_hub() asserts unwind flags, clears eve/warp/results, fires hub handler
    {
        static int hub_calls = 0;
        hub_calls = 0;
        session_set_hub_arrival_handler([] { ++hub_calls; });
        career_warp_arm(2, 4, 10);
        unified_results::eve_pick_open({.title = "CHOOSE AN EVE", .options = {{.id = 0, .name = "Eve 0"}}});
        unified_results::show({});
        ee_w32(0x004A1AC0, 0);
        ee_w32(0x003D93A8, 0);
        ee_w32(0x003D81C4, 0);
        ee_w32(0x003D937C, 1);
        session_force_reset_to_hub();
        CHECK(session_unwind_active() && !session_in_career_eve() && !career_warp_state().active);
        CHECK(ee_r32(0x004A1AC0) == 1 && ee_r32(0x003D93A8) == 1 &&
              ee_r32(0x003D81C4) == 0xFFFFFFFFu && ee_r32(0x003D937C) == 0 &&
              ee_r32(0x003D93A4) == 0 && ee_r32(0x004AAFCC) == 0);
        CHECK(!unified_results::eve_pick_active() && !unified_results::active() && hub_calls == 1);
        session_set_hub_arrival_handler(nullptr);
        session_cancel_transition();
        ee_w32(0x003CDA04, 0);
        ee_w32(0x003C4C04, 0x12F);
        f_002A1298();
    }

    // Populate minimal Action Eve #0 ("Anoka") + Contest #0 for offline Solo/SplitScreen tests
    ee_w32(0x003C4C04, 0x12F); // kActionMode
    ee_w32(0x003C4CF4, 1);     // kEveCount
    ee_w32(0x003C4CF8, 1);     // kContestCount
    std::memcpy(ram.data() + 0x003C4D08 + 0x28, "Anoka", 6);

    // Offline SplitScreen (humans=2..4): 0x002A16D8 -> 16, 0x002C1108 -> 0, 0x002C0DC8 -> 4 (never 0),
    // and second call to 0x002C0DC8 / 0x002C1108 returns -1 (no menu bounce loop).
    for (int humans = 2; humans <= 4; ++humans) {
        SessionTransition go_split;
        go_split.target = TransitionTarget::SplitScreen;
        go_split.offline.active = true;
        go_split.offline.track = "Anoka";
        go_split.offline.event = "Demolition Derby";
        go_split.offline.humans = humans;
        go_split.offline.seat_vehicles[0] = 1;
        session_request_transition(go_split);

        g_ee.r[31].ud[0] = 0x002A16D8;
        f_00270C10();
        CHECK(g_ee.r[2].sw[0] == 16);
        CHECK(session_pending_offline().active);

        // Arcade menu (0x002C1108): 0 = Race on first entry
        g_ee.r[31].ud[0] = 0x002C1108;
        f_00270C10();
        CHECK(g_ee.r[2].sw[0] == 0);

        // Single/Multi prompt (0x002C0DC8): 4 = Multi (Head-to-Head), never 0
        g_ee.r[31].ud[0] = 0x002C0DC8;
        f_00270C10();
        CHECK(g_ee.r[2].sw[0] == 4);
        CHECK(g_ee.r[2].sw[0] != 0);

        // Second call (return from Head-to-Head or modal): must return -1 (no bounce loop)
        g_ee.r[31].ud[0] = 0x002C0DC8;
        f_00270C10();
        CHECK(g_ee.r[2].sw[0] == -1);

        // Arcade menu return: must return -1 (exit back to MainMenu)
        g_ee.r[31].ud[0] = 0x002C1108;
        f_00270C10();
        CHECK(g_ee.r[2].sw[0] == -1);

        // Arrival at MainMenu (f_002A1298) must clear stale g_pending_offline even when only mode_answered was set
        f_002A1298();
        CHECK(!session_pending_offline().active);
    }

    // The player's own map is loaded before the race; one that can not be loaded, or lies elsewhere, starts nothing
    for (const char *id : {"MY_TOWN.eodmap", "BROKEN.eodmap", "../MY_TOWN.eodmap"}) {
        g_map_mounts = std::string(id) == "MY_TOWN.eodmap";
        g_mounted_map.clear();
        SessionTransition own;
        own.target = TransitionTarget::Solo;
        own.offline.active = true;
        own.offline.track = "Anoka";
        own.offline.event = "#0";
        own.offline.custom_map_id = id;
        own.offline.seat_vehicles[0] = 1;
        static int refused;
        refused = 0;
        session_set_hub_arrival_handler([] {   // back at the menu the player picks an ordinary race
            ++refused;
            SessionTransition plain;
            plain.target = TransitionTarget::Solo;
            plain.offline.active = true;
            plain.offline.track = "Anoka";
            plain.offline.event = "#0";
            plain.offline.seat_vehicles[0] = 1;
            session_request_transition(plain);
        });
        session_request_transition(own);
        g_ee.r[31].ud[0] = 0x002A16D8;
        f_00270C10();
        CHECK(g_ee.r[2].sw[0] == 16);
        CHECK(refused == (g_map_mounts ? 0 : 1));
        session_set_hub_arrival_handler(nullptr);
        CHECK(g_mounted_map == (id[0] == '.' ? std::filesystem::path() : std::filesystem::path("mods_root") / "maps" / id));
        f_002A1298();
    }
    g_map_mounts = true;

    // Offline Solo (humans=1): 0x002C0DC8 returns 1 (Single, never 0), then -1 on return
    {
        SessionTransition go_solo;
        go_solo.target = TransitionTarget::Solo;
        go_solo.offline.active = true;
        go_solo.offline.track = "Anoka";
        go_solo.offline.event = "#0";
        go_solo.offline.humans = 1;
        go_solo.offline.seat_vehicles[0] = 1;
        session_request_transition(go_solo);

        g_ee.r[31].ud[0] = 0x002A16D8;
        f_00270C10();
        CHECK(g_ee.r[2].sw[0] == 16);

        g_ee.r[31].ud[0] = 0x002C1108;
        f_00270C10();
        CHECK(g_ee.r[2].sw[0] == 0);

        g_ee.r[31].ud[0] = 0x002C0DC8;
        f_00270C10();
        CHECK(g_ee.r[2].sw[0] == 1);
        CHECK(g_ee.r[2].sw[0] != 0);

        g_ee.r[31].ud[0] = 0x002C0DC8;
        f_00270C10();
        CHECK(g_ee.r[2].sw[0] == -1);

        g_ee.r[31].ud[0] = 0x002C1108;
        f_00270C10();
        CHECK(g_ee.r[2].sw[0] == -1);

        f_002A1298();
        CHECK(!session_pending_offline().active);
    }

    // Head-to-Head Battle fallback: Unified Play Hub preset/Battle with ai_bots=0 produces
    // wanted="Battle (0 AI)"; f_00120650 must resolve to tracker's "Battle (8 AI)" instead of
    // dropping to native event lobby, and preserve session_ai_override()==0.
    {
        std::memcpy(ram.data() + 0x00501000, "Player", 7);
        std::memcpy(ram.data() + 0x00501100, "Demolition Derby", 17);
        std::memcpy(ram.data() + 0x00501140, "Battle (8 AI)", 14);
        g_stub_contest_names[0] = 0x00501100;
        g_stub_contest_names[1] = 0x00501140;
        // Minimal vehicle table with 2 vehicles (1 and 145)
        ee_w32(0x003CBEE4, 0x00502000);
        ee_w32(0x00439704, 2);
        ee_w32(0x00502000 + 0, 0); ee_w32(0x00502000 + 4, 1);
        ee_w32(0x00502000 + 0x54 + 0, 1); ee_w32(0x00502000 + 0x54 + 4, 145);
        // Minimal EveTracker at 0x00504000 with 2 contests: [0]="Demolition Derby", [1]="Battle (8 AI)"
        ee_w32(0x003C4BF8, 0x00504000);
        ee_w32(0x00504000 + 0xC, 2);
        ee_w32(0x00504000 + 0x1798 + 0, 0);
        ee_w32(0x00504000 + 0x1798 + 4, 1);

        SessionTransition go_h2h_battle;
        go_h2h_battle.target = TransitionTarget::SplitScreen;
        go_h2h_battle.offline.active = true;
        go_h2h_battle.offline.track = "Anoka";
        go_h2h_battle.offline.event = "Battle";
        go_h2h_battle.offline.humans = 2;
        go_h2h_battle.offline.ai_bots = 0;
        go_h2h_battle.offline.seat_vehicles[0] = 1;
        go_h2h_battle.offline.seat_vehicles[1] = 145;
        session_request_transition(go_h2h_battle);

        g_ee.r[31].ud[0] = 0x002A16D8; f_00270C10(); CHECK(g_ee.r[2].sw[0] == 16);
        g_ee.r[31].ud[0] = 0x002C1108; f_00270C10(); CHECK(g_ee.r[2].sw[0] == 0);
        g_ee.r[31].ud[0] = 0x002C0DC8; f_00270C10(); CHECK(g_ee.r[2].sw[0] == 4);
        // Head-to-head join screen (0x002B8120): joins 2 seats and returns 0 (play)
        g_stub_join_next = 0x00500000;
        g_ee.r[31].ud[0] = 0x002B8120; f_00270C10(); CHECK(g_ee.r[2].sw[0] == 0);
        // Event setup (f_00120650): resolves "Battle (0 AI)" -> tracker pos 1 ("Battle (8 AI)")
        g_stub_selected_pos = -1;
        g_ee.r[4].ud[0] = 0;
        f_00120650();
        CHECK(g_stub_selected_pos == 1);
        CHECK(session_ai_override() == 0);
        // Second call to 0x002B8120 unwinds back to front end (returns 1)
        g_ee.r[31].ud[0] = 0x002B8120; f_00270C10(); CHECK(g_ee.r[2].sw[0] == 1);
        f_002A1298();
        CHECK(!session_pending_offline().active);
    }

    // Win32 controller-first keyboard-on-P2 ownership logic
    using keyboard_input::port_uses_keyboard;
    // 0 controllers: keyboard owns P1 (port 0) only -> 1 player
    CHECK(port_uses_keyboard(0, false, false));
    CHECK(!port_uses_keyboard(1, false, false));
    CHECK(!port_uses_keyboard(2, false, false));
    CHECK(!port_uses_keyboard(3, false, false));
    // 1 controller on P1 (XInput0 connected, XInput1 disconnected): keyboard moves to P2 (port 1) -> 2 players
    CHECK(!port_uses_keyboard(0, true, true));
    CHECK(port_uses_keyboard(1, false, true));
    CHECK(!port_uses_keyboard(2, false, true));
    CHECK(!port_uses_keyboard(3, false, true));
    // 1 controller on P2 (XInput0 disconnected, XInput1 connected): keyboard stays on P1 -> 2 players
    CHECK(port_uses_keyboard(0, false, false));
    CHECK(!port_uses_keyboard(1, true, false));
    // 2 controllers (XInput0 + XInput1 connected): neither port uses keyboard -> 2 players
    CHECK(!port_uses_keyboard(0, true, true));
    CHECK(!port_uses_keyboard(1, true, true));

    g_ram = nullptr;
    return failures ? 1 : 0;
}
