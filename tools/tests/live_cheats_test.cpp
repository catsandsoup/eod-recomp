// tools/tests/live_cheats_test.cpp - Verification for live controller cheat combos,
// feats unlocking out of the box, and Battle Mode Eve contest injection.
#include <atomic>
#include "../../tests/test_env.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "core/config.h"
#include "core/cpu.h"
#include "core/log.h"
#include "gs/modern_scene.h"
#include "battle_layout.h"
#include "netplay_hooks.h"
#include "platform/platform.h"
#include "platform/presentation.h"

EEState g_ee{};
uint8_t *g_ram = nullptr;

extern "C" uint32_t ee_read32_slow(uint32_t) { std::abort(); }
extern "C" void ee_write32_slow(uint32_t, uint32_t) { std::abort(); }
extern "C" uint8_t ee_read8_slow(uint32_t a) { return a < EE_RAM_SIZE ? g_ram[a] : 0; }
extern "C" void ee_write8_slow(uint32_t a, uint8_t v) { if (a < EE_RAM_SIZE) g_ram[a] = v; }
extern "C" void *ee_ptr(uint32_t a) { return a < EE_RAM_SIZE ? (g_ram + a) : nullptr; }
extern "C" void ee_call(uint32_t) { g_ee.r[2].ud[0] = 1; }

std::atomic<bool> g_movie_playing{false};
std::string g_game_root;
namespace feats { static uint32_t done = 0; uint32_t mask() { return done; } void record(uint32_t bits) { done |= bits; } }  // the real ones keep a file
bool g_log_enabled[LOG_CAT_COUNT] = {};
void log_write(LogCat, const char *, ...) {}
bool platform_find_file(const char *, const char *, char *, size_t) { return false; }

namespace race_results { void tick() {} }
namespace netplay_car { bool is_human(uint32_t) { return false; } }

namespace modern {
int input_toggles = 0;
bool look_switch_available() { return true; }
void toggle_from_input(const char *) { ++input_toggles; }
}

// Mock native functions
extern "C" void f_001244A8();
extern "C" void f_001244A8_orig() {}
extern "C" void port_001384C0(void) {}
extern "C" void f_00165E10_orig() { std::abort(); }
extern "C" void eod_online_sim_00165E10() { f_00165E10_orig(); }
extern "C" void car_setup_damage_and_panels() { std::abort(); }
extern "C" void f_0018AD20();
extern "C" void f_0018CA98();
extern "C" void f_001B5840();
static uint32_t native_update_cheats = 0;
static int native_update_calls = 0;
extern "C" void f_001B5840_orig() {
    ++native_update_calls;
    native_update_cheats = MEM_LW(0x003C4190);
    MEM_SW(0x003C4190, native_update_cheats | 0x10000);
}
extern "C" void eod_physics_001B5840() { f_001B5840_orig(); }
static int native_damage_calls = 0;
static int native_collision_damage_calls = 0;
extern "C" void f_0018AD20_orig() { ++native_damage_calls; }
extern "C" void decomp_car_set_damage() { f_0018AD20_orig(); }
extern "C" void f_0018CA98_orig() { ++native_collision_damage_calls; }
extern "C" void car_apply_collision_damage() { f_0018CA98_orig(); }
extern "C" void f_0017DA58_orig() {}
extern "C" void f_0017E000_orig() {}
extern "C" void f_0017E4D8();
// Native reload start: writes state and a 3 s deadline only while the weapon cheat is on.
extern "C" void f_0017E4D8_orig() {
    const uint32_t body = g_ee.r[4].uw[0];
    if ((MEM_LW(0x003C4190) & 0x9) != 0x9) return;
    float t; uint32_t bits = MEM_LW(0x003CDACC); std::memcpy(&t, &bits, 4); t += 3.0f; std::memcpy(&bits, &t, 4);
    MEM_SW(body + 0x1E0, 0); MEM_SW(body + 0x1E4, bits);
}
extern "C" void chicken_explosion_blast_native() { f_0017DA58_orig(); }
extern "C" void chicken_launch_native() { f_0017E000_orig(); }
extern "C" void chicken_reload_start_native() { f_0017E4D8_orig(); }
static int native_driver_calls = 0;
static uint32_t last_driver_cheats = 0;
static int last_driver_turbo = -2;
extern "C" void f_0018F2A8();
extern "C" void f_0018F2A8_orig() {
    ++native_driver_calls;
    const uint32_t ctrl = g_ee.r[4].uw[0];
    const uint32_t car = MEM_LW(ctrl + 0x38);
    last_driver_cheats = MEM_LW(0x003C4190);
    MEM_SW(car + 0x1B6C, 0); // native neutral steering and throttle
    MEM_SW(car + 0x1B70, 0);
}
extern "C" void decomp_human_driver_update(int turbo) { last_driver_turbo = turbo; f_0018F2A8_orig(); }
extern "C" void f_001A2D20_orig() {}
extern "C" void port_001B7560() {}
extern "C" void port_001BB680() {}
extern "C" void port_001D97B0() {}
extern "C" void eod_battle_001A2D20(void) { f_001A2D20_orig(); }
extern "C" void f_001671E8() {}
bool battle_bots_is_ai_slot(uint32_t) { return false; }
extern "C" void f_0017DFA8() { g_ee.r[2].ud[0] = 0; }
extern "C" void f_0034D328();
extern "C" void port_0034D328() {
    const uint32_t mode = g_ee.r[4].uw[0];
    MEM_SW(0x3dd660, mode);
    MEM_SW(0x3dd658, mode ? 0x3f400000 : 0x3f800000);
    MEM_SW(0x3dd65c, mode == 2 ? 0x3f400000 : 0x3f800000);
    MEM_SW(0x3dd64c, mode == 1);
    MEM_SW(0x3dd650, mode == 2);
}
extern "C" void f_00179A08() {}
extern "C" void f_0018AA50() {}
extern "C" void f_0018AA80() {}
extern "C" void f_0018AA70() {}
extern "C" void f_0018AA68() {}
extern "C" void f_0017DE78() {}
extern "C" void f_0017E5C8() {}

void game_patches_vblank();

// Mock platform hooks
static HostPadState s_mock_pad{};
static int s_mock_port = 0;   // whose controller s_mock_pad is
void platform_get_pad(int port, HostPadState *out) { *out = port == s_mock_port ? s_mock_pad : HostPadState{}; }
void platform_get_controller(int, HostPadState *out) { *out = s_mock_pad; }
static int s_vibration_calls = 0;
void platform_set_vibration(int, uint8_t, uint8_t) { s_vibration_calls++; }
static int s_haptic_pulse_calls = 0;
void platform_haptic_pulse(int, int, uint8_t, uint8_t) { s_haptic_pulse_calls++; }
static int s_audio_feedback_calls = 0;
void platform_audio_feedback(bool) { s_audio_feedback_calls++; }
static std::string s_last_status;
void platform_set_status(const char *text) { s_last_status = text ? text : ""; }
static std::string s_last_hud_banner;
void platform_show_hud_banner(const char *text, int) { s_last_hud_banner = text ? text : ""; }
static bool s_mod_overlay_visible = false;
void platform_set_mod_overlay(bool visible) { s_mod_overlay_visible = visible; }
void platform_set_aspect(int aspect) { presentation::requested.store(aspect); }

static void check(bool cond, const char *msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

int main() {
    std::vector<uint8_t> ram(EE_RAM_SIZE, 0);
    g_ram = ram.data();

    {
        const auto xscale = [] {
            uint32_t bits = MEM_LW(0x3dd658); float x;
            std::memcpy(&x, &bits, sizeof x);
            return x;
        };
        for (const char *setting : {"display", "16:10", "16:9", "4:3"}) {
            g_config.aspect = setting;
            presentation::set_drawable_size(3024,1964);
            const int aspect = display_aspect(setting, drawable_aspect(3024,1964));
            g_ee.r[4].ud[0] = 2;
            f_0034D328();
            check(MEM_LW(0x3dd660) == uint32_t(aspect != 0) && MEM_LW(0x3dd650) == 0 &&
                  xscale() == projection_x_scale(aspect) && MEM_LW(0x3dd65c) == 0x3f800000,
                  "native setter uses the requested camera geometry");
            game_patches_vblank();
            check(presentation::requested.load() == aspect, "vblank composes the same geometry as the camera");
            MEM_SW(0x3dd658, 0x3f000000);
            game_patches_vblank();
            check(xscale() == 0.5f, "steady vblank preserves temporary offscreen projection");
            g_movie_playing = true;
            game_patches_vblank();
            check(presentation::requested.load() == 0, "movie retains original 4:3 composition");
            g_movie_playing = false;
            game_patches_vblank();
            check(xscale() == projection_x_scale(aspect), "movie exit restores the host ratio");
        }
        g_config.aspect = "display";
        presentation::set_drawable_size(3840,1600);
        game_patches_vblank();
        check(xscale() == projection_x_scale(drawable_aspect(3840,1600)), "new drawable updates the native projection");
        presentation::set_drawable_size(0,0);
        game_patches_vblank();
        check(presentation::requested.load() == drawable_aspect(3840,1600), "minimizing keeps the last valid ratio");
        g_config.aspect = "auto";
        g_ee.r[4].ud[0] = 2;
        f_0034D328();
        game_patches_vblank();
        check(MEM_LW(0x3dd660) == 2 && presentation::requested.load() == 0, "retail letterbox remains available");
    }
    // Disabling via environment must never enable the cheat merely because
    // the variable exists. Config parsing is the sole launch-option authority.
    setenv("EOD_INVINCIBLE", "0", 1);
    g_config = Config{};
    const uint32_t protected_car = 0x10000;
    MEM_SW(protected_car + 0x1E0, 0x50); // native human driver identity, independent of slot
    MEM_SW(protected_car + 7148, 0x3F000000); // 50% accumulated damage
    MEM_SW(protected_car + 0x10C, 0x12345678); // unrelated physics sentinel
    g_ee.r[4].ud[0] = protected_car;
    f_0018AD20();
    check(native_damage_calls == 1, "Invincibility off delegates damage to native");
    f_0018CA98();
    check(native_collision_damage_calls == 1, "Invincibility off delegates collision damage to native");
    check(MEM_LW(protected_car + 7148) == 0x3F000000,
          "EOD_INVINCIBLE=0 does not overwrite health");
    MEM_SW(0x0048522C, 1);
    MEM_SW(0x00447458, protected_car);
    game_patches_vblank();
    check(MEM_LW(protected_car + 7148) == 0x3F000000,
          "Disabled vblank preserves accumulated damage");
    unsetenv("EOD_INVINCIBLE");
    g_config.cheat_invincible = true;
    f_0018AD20();
    f_0018CA98();
    check(native_damage_calls == 1 && native_collision_damage_calls == 1,
          "Invincibility blocks scalar and collision damage callbacks");
    check(MEM_LW(protected_car + 7148) == 0x3F000000,
          "Invincibility does not invent repairs for pre-existing damage");
    check(MEM_LW(protected_car + 0x10C) == 0x12345678,
          "Invincibility preserves unrelated car physics state");
    for (int player=0;player<4;player++) {
        const uint32_t car = 0x20000 + player * 0x4000;
        MEM_SW(car + 0x1E0, 0x50);
        g_ee.r[4].ud[0] = car;
        f_0018AD20(); f_0018CA98();
    }
    check(native_damage_calls == 1 && native_collision_damage_calls == 1,
          "Invincibility protects all four humans without assuming a world slot");
    const uint32_t ai_car = 0x40000;
    MEM_SW(ai_car + 0x1E0, 0x56);
    g_ee.r[4].ud[0] = ai_car;
    f_0018AD20(); f_0018CA98();
    check(native_damage_calls == 2 && native_collision_damage_calls == 2,
          "Invincibility leaves native AI scalar and collision damage active");
    for (uint32_t car : {0u, 3u, uint32_t(EE_RAM_SIZE-4)}) {
        g_ee.r[4].ud[0] = car;
        f_0018AD20(); f_0018CA98();
    }
    check(native_damage_calls == 5 && native_collision_damage_calls == 5,
          "Invalid or unknown car pointers are never classified as protected humans");
    std::memset(g_ram, 0, EE_RAM_SIZE);

    // Native timed-damage cheat writes health inline in the world update.
    // Suppress that bit only during the update, retain all other work/flags.
    MEM_SW(0x003C4190, 0x49);
    MEM_SW(0x00485280, 0);
    MEM_SW(0x0048522C, 1);
    MEM_SW(battle_layout::kDriverTable, 0x20000);
    MEM_SW(0x20000 + 4, protected_car);
    MEM_SW(protected_car + 0x1E0, 0x50);
    g_config.cheat_invincible = true;
    f_001B5840();
    check(native_update_calls == 1 && native_update_cheats == 9,
          "Invincibility disables timed-damage bit during native update only");
    check(MEM_LW(0x003C4190) == 0x10049,
          "Timed-damage suppression restores its bit and retains native flag changes");
    MEM_SW(protected_car + 0x1E0, 0x56);
    MEM_SW(0x003C4190, 0x49);
    f_001B5840();
    check(native_update_calls == 2 && native_update_cheats == 0x49,
          "Timed damage remains active for a selected AI car while invincibility is enabled");
    g_config.cheat_invincible = false;
    MEM_SW(0x003C4190, 0x49);
    f_001B5840();
    check(native_update_calls == 3 && native_update_cheats == 0x49,
          "Disabled invincibility preserves timed native damage gate");
    std::memset(g_ram, 0, EE_RAM_SIZE);

    // Regression: Battle P2 must retain its native human controller.
    // The old wrapper classified every car except slot zero as a bot.
    g_config.sp_battle_mode = true;
    MEM_SW(0x003CF19C, 0x18000224);
    MEM_SW(0x003C41AC, 2);
    MEM_SW(0x0048522C, 4);
    MEM_SW(0x00447458, 0x14000);
    MEM_SW(0x0044745C, 0x10000);
    MEM_SW(0x20000 + 0x38, 0x14000);
    MEM_SW(0x20000 + 0x3C, 0x24000);
    MEM_SW(0x24000 + 0x34, 1); // Local pad 2, regardless of starting grid slot
    MEM_SW(0x20000 + 0x40, 1);
    setenv("EOD_AI_AUTODRIVE", "1", 1);
    g_ee.r[4].ud[0] = 0x20000;
    f_0018F2A8();
    check(native_driver_calls == 1, "Battle player 2 keeps native human input");
    check(MEM_LW(0x14000 + 0x1B70) == 0, "Auto-Drive leaves player 2 input alone");

    // Active oval ILIN, with a forward-right waypoint two nodes ahead of player 1.
    constexpr uint32_t line = 0x28000, nodes = line + 48;
    MEM_SW(0x003CD190, line);
    MEM_SW(0x003CD194, 0x101);
    MEM_SW(0x003CD198, 1);
    MEM_SW(0x003CD1B4, 1);
    MEM_SW(line, 0x104F128B);
    MEM_SW(line + 4, 48);
    MEM_SW(line + 8, 60);
    MEM_SW(line + 28, 3 << 16);
    MEM_SW(line + 32, nodes);
    MEM_SW(nodes + 60 + 4, 0x41200000); // 10 m forward
    MEM_SW(nodes + 120, 0x41A00000);    // 20 m right
    MEM_SW(nodes + 124, 0x41F00000);    // 30 m forward
    MEM_SW(0x10000 + 0x64, 0x3F800000); // Car right and forward basis
    MEM_SW(0x10000 + 0x84, 0x3F800000);
    MEM_SW(0x20000 + 0x38, 0x10000);
    MEM_SW(0x24000 + 0x34, 0); // Local pad 1 starts behind another car
    f_0018F2A8();
    check(native_driver_calls == 2, "Auto-Drive preserves the native HumanDriver update");
    check(MEM_LW(0x10000 + 0x1B6C) > 0 && MEM_LW(0x10000 + 0x1B70) == 0x3F800000,
          "Auto-Drive installs ILIN steering and throttle after native HumanDriver overwrites input");
    MEM_SW(0x0044744C, 1);
    f_0018F2A8();
    check(MEM_LW(0x10000 + 0x1B70) == 0, "Auto-Drive observes the native stopped state");
    unsetenv("EOD_AI_AUTODRIVE");
    std::memset(g_ram, 0, EE_RAM_SIZE);

    g_config = Config{};
    g_config.unlock_all = false;
    g_config.career_cheats = false;
    g_config.sp_battle_mode = false;
    MEM_SW(0x003CF19C, 0x18000224);
    MEM_SW(0x003C4190, 9); // Native Battle enables its own weapon.
    for (uint32_t i = 0; i < 7; ++i) MEM_SB(0x004A8AF8 + i, 0x12 + i);
    MEM_SW(0x003D8180, 0x12345678);
    MEM_SW(0x003CBF48, 2); // Native points-unlock roster, independent of prizes.
    MEM_SW(0x003CBF58, 0x12345678);
    MEM_SW(0x003CBF68, 0x87654321);
    game_patches_vblank();
    check(MEM_LW(0x003D8180) == 0x12345678, "UnlockAll off preserves event progression override");
    check(MEM_LW(0x003CBF58) == 0x12345678 && MEM_LW(0x003CBF68) == 0x87654321,
          "UnlockAll off preserves native points-unlock roster flags");
    for (uint32_t i = 0; i < 7; ++i)
        check(MEM_LB(0x004A8AF8 + i) == 0x12 + i, "UnlockAll off preserves every native prize mask");
    check(MEM_LW(0x003C4190) == 9, "Disabled mods preserve native Battle weapon");
    check(MEM_LW(0x003D18E0) == 0 && MEM_LW(0x003D18E4) == 0,
          "UnlockAll off preserves original progression");
    std::memset(g_ram, 0, EE_RAM_SIZE);

    g_config = Config{};
    g_config.cheat_turbo = true;
    MEM_SW(0x20000 + 0x38, 0x10000);
    MEM_SW(0x20000 + 0x3C, 0x30000);
    MEM_SW(0x30000, 0x31000);
    MEM_SW(0x30000 + 0x08, 0x0044B0A0); // the input object's packet, never a controller number (0x18E4A8)
    MEM_SW(0x30000 + 0x34, 0);          // player 1
    MEM_SW(0x31000 + 0x2C, 0x123456);
    MEM_SW(0x10000 + 0x84, 0x3F800000); // forward Z=1
    MEM_SW(0x003C4190, 2); // turbo flag without master
    s_mock_pad = {};
    s_mock_pad.connected = true;
    s_mock_pad.turbo = true;
    g_ee.r[4].ud[0] = 0x20000;
    f_0018F2A8();
    check(MEM_LW(0x10000 + 0x10C) == 0, "Turbo scale respects native master gate");

    // BUG-02: In Chaos Mode (0x0B = Master + Turbo + Shoot Chicken), Shoot Chicken NEVER triggers Turbo
    // and Turbo NEVER triggers Shoot Chicken.
    g_config.cheat_chickens = true;
    MEM_SW(0x003C4190, 0x0B);
    s_mock_pad.turbo = false;
    s_mock_pad.buttons = PAD_L2;
    MEM_SW(0x10000 + 0x10C, 0);
    f_0018F2A8();
    check(last_driver_turbo == 0 && (last_driver_cheats & 0x09u) == 0x09u, "the chicken button leaves turbo alone");
    check(MEM_LW(0x10000 + 0x10C) == 0, "the chicken button never pushes the car");
    s_mock_pad.buttons = 0;
    s_mock_pad.turbo = true;
    f_0018F2A8();
    check(last_driver_turbo == 1 && (last_driver_cheats & 0x0Bu) == 0x0Bu, "turbo reaches the driver and the launcher stays armed");
    check(MEM_LW(0x10000 + 0x10C) != 0, "turbo pushes the car while held");
    // Player 2 holds turbo: player 1's car is not pushed, player 2's is.
    s_mock_port = 1;
    MEM_SW(0x10000 + 0x10C, 0);
    f_0018F2A8();
    check(last_driver_turbo == 0 && MEM_LW(0x10000 + 0x10C) == 0, "another player's turbo does nothing here");
    MEM_SW(0x30000 + 0x34, 1);
    f_0018F2A8();
    check(last_driver_turbo == 1 && MEM_LW(0x10000 + 0x10C) != 0, "player 2's turbo pushes player 2");
    MEM_SW(0x30000 + 0x34, 0);
    s_mock_port = 0;
    check(MEM_LW(0x003C4190) == 0x0B, "Chaos cheat word restored cleanly after separated dispatch");

    s_mock_pad = {};
    std::memset(g_ram, 0, EE_RAM_SIZE);

    // ------------------------------------------------------------ 1. Out of the box config
    Config cfg_default;
    check(!cfg_default.unlock_all, "unlock_all is off out of the box");
    check(!cfg_default.career_cheats, "career_cheats is off out of the box");
    check(cfg_default.sp_battle_mode == true, "sp_battle_mode is true out of the box");
    check(cfg_default.turbo_scale > 1.0f, "turbo_scale is enhanced out of the box");
    check(cfg_default.chicken_force_scale == 1.0f, "default chicken blast force preserves native behavior");
    check(cfg_default.chicken_radius_scale == 1.0f, "default chicken blast radius preserves native behavior");

    // ------------------------------------------------------------ 2. Nothing opens by itself; "Unlock everything" opens all
    g_config = cfg_default;
    MEM_SW(0x003CBF48, 2);
    game_patches_vblank();
    check(MEM_LW(0x003CBF58) == 0 && MEM_LW(0x003CBF68) == 0 && MEM_LW(0x003D18E0) == 0 && MEM_LW(0x003D18E4) == 0,
          "Tracks, vehicles and feats stay locked by default");
    g_config.unlock_all = g_config.career_cheats = true;
    MEM_SW(0x003CBF48, 2);
    MEM_SW(0x003CBF4C, 0x11111111); // type
    MEM_SW(0x003CBF50, 0x22222222); // name
    MEM_SW(0x003CBF54, 70000);      // points threshold
    MEM_SW(0x003CBF58, 0);          // unlocked flag (native 12CAB8)
    MEM_SW(0x003CBF68, 0);
    MEM_SW(0x003CBF78, 0xAABBCCDD); // first unused row's flag
    MEM_SB(0x004A8AF7, 0x5A);
    MEM_SB(0x004A8AFF, 0xA5);
    MEM_SW(0x003D817C, 0x12345678);
    MEM_SW(0x003D8184, 0x87654321);
    game_patches_vblank();
    check(MEM_LW(0x003CBF58) == 1 && MEM_LW(0x003CBF68) == 1,
          "UnlockAll opens native points-gated tracks and vehicles");
    check(MEM_LW(0x003CBF4C) == 0x11111111 && MEM_LW(0x003CBF50) == 0x22222222 &&
          MEM_LW(0x003CBF54) == 70000 && MEM_LW(0x003CBF78) == 0xAABBCCDD,
          "UnlockAll preserves native type/name/threshold and unused rows");
    check(MEM_LW(0x003D18E0) == 0xFFFFFFFF, "0x003D18E0 feats bitmask unlocked");
    check(MEM_LW(0x003D18E4) == 0xFFFFFFFF, "0x003D18E4 feat cheats bitmask unlocked");

    check(((MEM_LW(0x003D18E0) | MEM_LW(0x003D18E4)) & (1u << 7)) != 0,
          "Native Home until_career_done visibility feat is available");
    for (uint32_t i = 0; i < 7; ++i)
        check(MEM_LB(0x004A8AF8 + i) == 0xFF, "Native seven-byte prize masks unlocked");
    check(MEM_LB(0x004A8AF7) == 0x5A && MEM_LB(0x004A8AFF) == 0xA5,
          "Unlocking preserves both bytes adjacent to native prize masks");
    check(MEM_LW(0x003D8180) == 1, "Native event selection override enabled");
    check(MEM_LW(0x003D817C) == 0x12345678 && MEM_LW(0x003D8184) == 0x87654321,
          "Unlocking preserves adjacent event menu state");
    // Native menu/profile initialization may clear these after boot. Reapply
    // at the next vblank, rather than latching a once-only unlock at startup.
    MEM_SW(0x003CBF58, 0);
    MEM_SW(0x003D18E4, 0);
    MEM_SB(0x004A8AFE, 0);
    MEM_SW(0x003D8180, 0);
    game_patches_vblank();
    check(MEM_LW(0x003D18E4) == 0xFFFFFFFF && MEM_LB(0x004A8AFE) == 0xFF &&
          MEM_LW(0x003D8180) == 1, "Unlocks restored after native initialization resets");

    check(MEM_LW(0x003CBF58) == 1, "Points unlock flags restored after native profile reset");
    MEM_SW(0x003CBF48, 33);
    MEM_SW(0x003CBF58, 0x55667788);
    game_patches_vblank();
    check(MEM_LW(0x003CBF58) == 0x55667788, "Invalid points roster count cannot write flags");
    MEM_SW(0x003CBF48, 0);

    // ------------------------------------------------------------ 4. Live Controller Combos
    s_mock_pad.connected = true;

    s_mock_pad.buttons = PAD_L1 | PAD_R1;
    game_patches_vblank();
    check(modern::input_toggles == 0, "Both shoulders alone leave graphics unchanged");
    s_mock_pad.buttons |= PAD_R3;
    game_patches_vblank();
    check(modern::input_toggles == 1, "L1 + R1 + R3 switches the live graphics look");
    check((game_patches_suppressed_buttons() & PAD_R3) != 0, "The graphics chord consumes R3");
    game_patches_vblank();
    check(modern::input_toggles == 1, "Holding R3 does not repeat the toggle");
    s_mock_pad.buttons &= ~PAD_R3;
    game_patches_vblank();
    s_mock_pad.buttons |= PAD_R3;
    game_patches_vblank();
    check(modern::input_toggles == 2, "R3 release and press switches back");
    s_mock_pad.buttons &= ~PAD_R3;
    game_patches_vblank();
    netplay_hooks::event_active = [] { return true; };
    s_mock_pad.buttons |= PAD_R3;
    game_patches_vblank();
    check(modern::input_toggles == 2 && (game_patches_suppressed_buttons() & PAD_R3) == 0,
          "Online events preserve the existing controller inputs");
    netplay_hooks::event_active = nullptr;

    // Combo 1: L1 + R1 + D-Pad UP -> Toggle Chicken Fight
    g_config.cheat_chickens = false;
    s_mock_pad.buttons = PAD_L1 | PAD_R1 | PAD_UP;
    game_patches_vblank();
    check(g_config.cheat_chickens == true, "L1 + R1 + D-Pad Up toggles Chicken Fight ON");
    check((MEM_LW(0x003C4190) & 0x99) == 0x09, "Chicken Fight uses native straight shot, not mortar/rain");
    check(!s_last_hud_banner.empty(), "HUD banner displayed on chicken toggle");
    check(s_mod_overlay_visible == true, "Mod overlay visible while L1+R1 held");
    check(s_haptic_pulse_calls > 0, "Haptic pulse triggered on toggle");
    check(s_audio_feedback_calls > 0, "Audio feedback triggered on toggle");
    check((game_patches_suppressed_buttons() & (PAD_L1 | PAD_R1 | PAD_UP)) == (PAD_L1 | PAD_R1 | PAD_UP),
          "Chord buttons suppressed during L1+R1 hold to prevent car steering / pause menu jump");

    // Release buttons then press L1 + R1 + D-Pad UP again -> Toggle Chicken Fight OFF
    s_mock_pad.buttons = 0;
    game_patches_vblank();
    check(game_patches_suppressed_buttons() == 0, "Suppressed buttons cleared on combo release");
    s_mock_pad.buttons = PAD_L1 | PAD_R1 | PAD_UP;
    game_patches_vblank();
    check(g_config.cheat_chickens == false, "L1 + R1 + D-Pad Up toggles Chicken Fight OFF");
    check((MEM_LW(0x003C4190) & 0x10) == 0, "0x003C4190 bit 4 cleared");

    // Combo 2: L1 + R1 + D-Pad RIGHT -> Toggle Turbo Boost
    s_mock_pad.buttons = 0;
    game_patches_vblank();
    s_mock_pad.buttons = PAD_L1 | PAD_R1 | PAD_RIGHT;
    game_patches_vblank();
    check(g_config.cheat_turbo == true, "L1 + R1 + D-Pad Right toggles Turbo Boost ON");
    check((MEM_LW(0x003C4190) & 0x03) == 0x03, "0x003C4190 has bits 0 and 1 set (Master + Turbo Boost)");

    // Combo 3: L1 + R1 + D-Pad DOWN -> Toggle Raining Chickens
    s_mock_pad.buttons = 0;
    game_patches_vblank();
    s_mock_pad.buttons = PAD_L1 | PAD_R1 | PAD_DOWN;
    game_patches_vblank();
    check((MEM_LW(0x003C4190) & 0x89) == 0x89, "0x003C4190 has bits 0, 3, 7 set (Raining Chickens)");

    // Combo 4: L1 + R1 + D-Pad LEFT -> Toggle AI Vengeance & Hardcore
    s_mock_pad.buttons = 0;
    game_patches_vblank();
    s_mock_pad.buttons = PAD_L1 | PAD_R1 | PAD_LEFT;
    game_patches_vblank();
    check((MEM_LW(0x003C4190) & 0x25) == 0x25, "0x003C4190 has bits 0, 2, 5 set (AI Vengeance & Hardcore)");

    // Combo 5: L1 + R1 + Triangle -> Chaos Mode (Both Chickens + Turbo simultaneously!)
    s_mock_pad.buttons = 0;
    game_patches_vblank();
    s_mock_pad.buttons = PAD_L1 | PAD_R1 | PAD_TRIANGLE;
    game_patches_vblank();
    check(g_config.cheat_chickens == true, "Chaos Mode sets cheat_chickens ON");
    check(g_config.cheat_turbo == true, "Chaos Mode sets cheat_turbo ON");
    check((MEM_LW(0x003C4190) & 0x1B) == 0x0B, "Chaos uses Master + Turbo + straight Weapon");

    // Combo 6: L1 + R1 + Select -> Quick toggle Chicken Fight
    s_mock_pad.buttons = 0;
    game_patches_vblank();
    s_mock_pad.buttons = PAD_L1 | PAD_R1 | PAD_SELECT;
    game_patches_vblank();
    check(g_config.cheat_chickens == false, "L1 + R1 + Select toggles Chicken Fight OFF");

    // Shortcut: L3 + R3 (both sticks click) -> Instant toggle Chicken Fight
    s_mock_pad.buttons = 0;
    game_patches_vblank();
    s_mock_pad.buttons = PAD_L3 | PAD_R3;
    game_patches_vblank();
    check(g_config.cheat_chickens == true, "L3 + R3 toggles Chicken Fight ON");
    check((game_patches_suppressed_buttons() & (PAD_L3 | PAD_R3)) == (PAD_L3 | PAD_R3),
          "Stick clicks suppressed from game on chord to avoid unwanted horn honk");

    // Shortcut: Holding Select alone for 30 frames (500ms)
    s_mock_pad.buttons = 0;
    game_patches_vblank();
    s_mock_pad.buttons = PAD_SELECT;
    for (int frame = 0; frame < 29; frame++) {
        game_patches_vblank();
        check(g_config.cheat_chickens == true, "Chickens unchanged before 30 frames of Select hold");
        check((game_patches_suppressed_buttons() & PAD_SELECT) == 0,
              "Select not suppressed before 30 frames so tap recovery works");
    }
    // On frame 30: toggle triggers!
    game_patches_vblank();
    check(g_config.cheat_chickens == false, "Holding Select for 30 frames toggles Chicken Fight OFF");
    check((game_patches_suppressed_buttons() & PAD_SELECT) == PAD_SELECT,
          "Select suppressed once hold threshold reached to prevent accidental car reset on release");

    // Release Select
    s_mock_pad.buttons = 0;
    game_patches_vblank();
    check((game_patches_suppressed_buttons() & PAD_SELECT) == 0, "Select unsuppressed after release");

    // Invincibility is a live, edge-triggered chord and cannot leak Square
    // into normal gameplay while the modifier is held.
    s_mock_pad.buttons = PAD_L1 | PAD_R1 | PAD_SQUARE;
    g_config.cheat_invincible = false;
    game_patches_vblank();
    check(g_config.cheat_invincible, "L1+R1+Square enables invincibility");
    check((game_patches_suppressed_buttons() & PAD_SQUARE) != 0,
          "Invincibility chord suppresses Square");
    game_patches_vblank();
    check(g_config.cheat_invincible, "Holding chord does not retrigger");
    s_mock_pad.buttons = 0;
    game_patches_vblank();
    s_mock_pad.buttons = PAD_L1 | PAD_R1 | PAD_SQUARE;
    game_patches_vblank();
    check(!g_config.cheat_invincible, "Second chord disables invincibility");

    // ------------------------------------------------------------ 5. Config Persistence Roundtrip
    Config test_cfg;
    test_cfg.unlock_all = true;
    test_cfg.sp_battle_mode = true;
    test_cfg.battle_bots = false;
    test_cfg.cheat_chickens = true;
    test_cfg.cheat_turbo = true;
    test_cfg.cheat_invincible = true;
    test_cfg.turbo_scale = 2.25f;
    test_cfg.chicken_force_scale = 3.0f;
    test_cfg.chicken_radius_scale = 2.5f;

    const char *test_ini = "test_live_cheats.ini";
    check(config_save(test_ini, test_cfg), "config_save writes ini");
    Config loaded_cfg;
    check(config_load(test_ini, loaded_cfg), "config_load reads ini");
    check(loaded_cfg.unlock_all == true, "persisted unlock_all");
    check(loaded_cfg.sp_battle_mode == true, "persisted sp_battle_mode");
    check(!loaded_cfg.battle_bots, "persisted BattleBots off overrides default");
    check(loaded_cfg.cheat_chickens == true, "persisted cheat_chickens");
    check(loaded_cfg.cheat_turbo == true, "persisted cheat_turbo");
    check(loaded_cfg.cheat_invincible, "persisted invincibility");
    setenv("EOD_INVINCIBLE", "0", 1);
    check(config_load(test_ini, loaded_cfg) && loaded_cfg.cheat_invincible,
          "Settings come from the UI: the environment does not override saved invincibility");
    unsetenv("EOD_INVINCIBLE");
    check(loaded_cfg.turbo_scale == 2.25f, "persisted turbo_scale");
    check(loaded_cfg.chicken_force_scale == 3.0f, "persisted chicken_force_scale");
    check(loaded_cfg.chicken_radius_scale == 2.5f, "persisted chicken_radius_scale");
    setenv("EOD_INVINCIBLE", "1", 1);
    Config no_ini;
    check(!config_load("missing-gameplay-config.ini", no_ini) && !no_ini.cheat_invincible,
          "The environment does not switch invincibility on without an ini");
    unsetenv("EOD_INVINCIBLE");
    std::remove(test_ini);

    {   // A launcher built while Chicken Fight is off is still initialised, so it can be switched on mid-race;
        // the reload time is the player's setting (3 s = the native value, written by the native code itself).
        g_config = Config{};
        const uint32_t body = 0x20000;
        auto deadline = [&] { float f; uint32_t bits = MEM_LW(body + 0x1E4); std::memcpy(&f, &bits, 4); return f; };
        float now = 100.0f; uint32_t bits; std::memcpy(&bits, &now, 4); MEM_SW(0x003CDACC, bits);
        MEM_SW(0x003C4190, 0x1);                                    // cheat off at construction
        MEM_SW(body + 0x1E0, 0xE3E3E3E3); MEM_SW(body + 0x1E4, 0xE3E3E3E3);
        g_ee.r[4].ud[0] = body; f_0017E4D8();
        check(MEM_LW(body + 0x1E0) == 0 && deadline() == 103.0f, "launcher initialised with the weapon cheat off");
        MEM_SW(0x003C4190, 0x9);
        g_config.chicken_reload = 0.5f;
        g_ee.r[4].ud[0] = body; f_0017E4D8();
        check(MEM_LW(body + 0x1E0) == 0 && deadline() == 100.5f, "reload time follows the ChickenReload setting");
        g_config.chicken_reload = 3.0f;
        MEM_SW(body + 0x1E4, 0);
        g_ee.r[4].ud[0] = body; f_0017E4D8();
        check(deadline() == 103.0f, "native 3 s reload is the native write");
        MEM_SW(0x003C4190, 0);
    }

    std::puts("PASS: Live cheats, controller combo triggers, and Battle mode verification succeeded.");
    return 0;
}
