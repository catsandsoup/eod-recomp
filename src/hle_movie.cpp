// hle_movie.cpp - MoviePlay(name): plays data\video\<name>.pss with the
// ezmpegstr player (libmpeg + IPU).  With EOD_SKIP_MOVIES=1 movies are
// skipped the same way the game skips them when it is short of memory.
#include "../runtime/core/original_menus.h"
#include <atomic>
#include <cstdio>
#include <cstdlib>

#include "core/config.h"
#include "platform/pad_script.h"
#include "core/cpu.h"
#include "core/eod_tracy.h"
#include "core/log.h"
#include "core/memory.h"
#include "platform/platform.h"
#include "kernel/kernel.h"
#include "funcs.h"
#include "movie_bits.h"
#include "netplay_session.h"
#include "gs/gs.h"
#include "platform/editor_test_startup.h"

// set while a movie plays (shown in 4:3 whatever the game's aspect setting)
std::atomic<bool> g_movie_playing{false};
bool g_movie_asked = false;  // Settings > Extras plays this one (extras.cpp)

extern "C" {

void f_0039AFB0_orig(void);
void f_0039AFB0(void) {
    if (!movie_bits_advance_fast()) f_0039AFB0_orig();
}

void f_003670C8(void) {
    EOD_ZONE_SCOPED_N("movie.play");
    const uint64_t prof_t0 = eod_profile::enabled() ? eod_profile::now_ns() : 0;
    const char *env_skip = getenv("EOD_SKIP_MOVIES");
    bool skip = false;
    if (env_skip && env_skip[0] != '\0') {
        skip = atoi(env_skip) != 0;
    } else if (editor_test_startup::state().enabled()) {
        skip = true;
    } else if (!pad_script_frame_exact() && !original_menus_for_test()) {
        skip = g_config.fast_boot && g_config.skip_intros && !g_movie_asked;
    }
    char name[256];
    ee_read_string(arg_u32(0), name, sizeof name);
    if (skip) {
        LOG(LOG_CORE, "skipping movie %s", name);
        g_ee.r[2].sd[0] = 0;
        if (prof_t0) eod_profile::record_movie(true, eod_profile::now_ns() - prof_t0);
        return;
    }
    LOG(LOG_CORE, "playing movie %s", name);
    g_movie_playing = true;
    uint64_t t0 = platform_time_us();
    f_003670C8_orig();
    g_movie_playing = false;
    LOG(LOG_CORE, "movie %s ended after %.1f s", name, (platform_time_us() - t0) / 1e6);
    if (prof_t0) eod_profile::record_movie(false, eod_profile::now_ns() - prof_t0);
}

// SLUS_209.10: 113FF8 dispatches ALL session UI states (including loading).
// State zero's callback is 106338, read directly from ELF table 3C3CF8+0x0C.
// That callback draws the actual gameplay viewport world/HUD via 101618/101C00.
// Do not publish readiness until the later race-loop FrameWait has completed.
static editor_test_startup::NativeFrameGate g_editor_native_frame;
void f_00113FF8_orig(void);
void f_00113FF8(void) {
    const bool enabled = editor_test_startup::state().enabled();
    if (enabled) g_editor_native_frame.begin_draw(g_ee.r[31].uw[0] == 0x001140E0);
    f_00113FF8_orig();
    if (enabled) g_editor_native_frame.end_draw();
}

// The dial: its own units flag (+0x6C, 0 MPH) was only ever set by a debug menu, so Settings > Game answers here.
void f_00127050_orig(void);
void f_00127050(void) {
    ee_w32(g_ee.r[4].uw[0] + 0x6C, g_config.kph);
    // Its names go from R (-1) to 8TH. The box of a car driven on another computer can hold anything else: read past them,
    // the dial says "(null) GEAR" or worse. The record it reads: 0x3C3A6C, the drive line at +48, the gear there at +72.
    const uint32_t shown = ee_r32(0x003C3A6C), drive = shown && shown < EE_RAM_SIZE - 64 ? ee_r32(shown + 48) : 0;
    const uint32_t gear = drive && !(drive & 3) && drive < EE_RAM_SIZE - 128 ? drive + 72 : 0;
    const int32_t was = gear ? int32_t(ee_r32(gear)) : 0;
    if (was < -1 || was > 8) { ee_w32(gear, 3); }
    f_00127050_orig();
    if (was < -1 || was > 8) ee_w32(gear, uint32_t(was));
}

void f_00106338_orig(void);
void f_00106338(void) {
    const bool enabled = editor_test_startup::state().enabled();
    const bool prof = eod_profile::enabled();
    const bool inspect = enabled || prof;
    const uint32_t views = inspect ? ee_r32(0x003D1A74) : 0;
    const bool gameplay = inspect && views >= 1 && views <= 4 && ee_r32(0x003C3CE8) == 0;
    const uint32_t world = inspect ? ee_r32(0x00495C48) : 0;
    const bool valid_world = world && !(world & 3) && world <= EE_RAM_SIZE - 0x1968;
    // 175960 stores FadeGetAlpha(176278) at world+1964; 210FB8 reads it.
    // 113EE8 draws a full-screen rectangle with that alpha when it is nonzero.
    // Zero is the native loading transition's cleared overlay, not a delay.
    const uint32_t fade_alpha = valid_world ? ee_r32(world + 0x1964) : 255;
    // Settings > Game: MPH or KPH. The options record (0x3D745C) + 0x78, written by 0x2A0B00 / 0x2A0B38 from the old menu.
    if (const uint32_t options = ee_r32(0x003D745C); options && !(options & 3) && options < EE_RAM_SIZE - 0x100) ee_w32(options + 0x78, g_config.kph);
    f_00106338_orig();
    if (prof && gameplay) {
        eod_profile::mark_first_gameplay_frame(fade_alpha == 0);
    }
    if (enabled) {
        g_editor_native_frame.gameplay_drawn(gameplay, fade_alpha);
        static bool logged = false;
        if (gameplay && fade_alpha == 0 && !logged) {
            logged = true;
            std::fprintf(stderr, "[editor-test] native gameplay world/HUD draw completed: callback=00106338 views=%u state=0 world=%08x fade_alpha=0\n", views, world);
        }
    }
}

// Bounded native-state evidence for startup investigation; never used as a gate.
static void editor_trace_native_publication(unsigned call, const char *where) {
    const uint32_t world = ee_r32(0x00495C48);
    const bool valid_world = world && !(world & 3) && world <= EE_RAM_SIZE - 0x196C;
    const uint32_t master = ee_r32(0x003CF194);
    const bool valid_master = master && !(master & 3) && master <= EE_RAM_SIZE - 16;
    std::fprintf(stderr, "[editor-trace] call=%u where=%s vblank=%llu scene=%u simframe=%d clock=%08x phase=%u world=%08x fade_alpha=%u history=%08x renderstate=%u target=%x blend=%u published=%u vif=%08x gif=%08x event=%08x master=%08x masterwords=%08x/%08x/%08x/%08x\n",
        call, where, (unsigned long long)kernel_vblank_count(), ee_r32(0x003C3CE8),
        (int32_t)ee_r32(0x003CDA8C), ee_r32(0x003CDACC), ee_r32(0x003CDAE8), world,
        valid_world ? ee_r32(world + 0x1964) : 0, valid_world ? ee_r32(world + 0x1968) : 0,
        ee_r32(0x003E57F0), ee_r32(0x003E57F8), ee_r32(0x003E57FC), ee_r32(0x003E5798),
        ee_r32(0x004D8C3C), ee_r32(0x004D8C40), ee_r32(0x003CF19C), master,
        valid_master ? ee_r32(master) : 0, valid_master ? ee_r32(master + 4) : 0,
        valid_master ? ee_r32(master + 8) : 0, valid_master ? ee_r32(master + 12) : 0);
}

void port_0033EC78(void);
void f_0033EC78(void) {
    EOD_ZONE_SCOPED_N("ee.frame_wait");
    const bool race_loop = g_ee.r[31].uw[0] == 0x0011412C;
    static const bool trace = editor_test_startup::state().enabled() && std::getenv("EOD_EDITOR_TRACE");
    static unsigned traced_calls = 0;
    const unsigned trace_call = trace && race_loop ? ++traced_calls : 0;
    if (trace_call && trace_call <= 160) editor_trace_native_publication(trace_call, "before");
    port_0033EC78(); // includes 35C3F8: FrameWaitVblank/DrawDone and display publication
    if (race_loop) netplay::session().race_frame();
    if (trace_call && trace_call <= 160) editor_trace_native_publication(trace_call, "after");
    if (editor_test_startup::state().enabled() && g_editor_native_frame.frame_published(race_loop)) {
        std::fputs("[editor-test] native gameplay frame publication completed: caller=0011412c\n", stderr);
        gs_editor_race_frame_submitted(); // queued after draw AND native display work
    }
}

}
