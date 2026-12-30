// hle_movie.cpp - MoviePlay(name): plays data\video\<name>.pss with the
// ezmpegstr player (libmpeg + IPU).  With EOD_SKIP_MOVIES=1 movies are
// skipped the same way the game skips them when it is short of memory.
#include "../runtime/core/original_menus.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include "core/config.h"
#include "platform/pad_script.h"
#include "core/cpu.h"
#include "core/eod_tracy.h"
#include "core/frame_pacing.h"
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

namespace {
// The film player (0x367440) shows a picture for two display ticks and asks 0x368068 for data in between. The original
// waited there for ever: a film cut short, a damaged one or a disc that stopped answering froze the game without a word.
constexpr uint32_t kGiveUp = 0x004D9158;                               // the player's own "stop now"
constexpr uint32_t kChunk = 0x004D9200, kChunkSize = 0x4000, kLeft = kChunk + kChunkSize, kReader = 0x004D91C4;
constexpr uint32_t kFilmAt = 0x004DD22C, kFilmSize = 0x003E59F8;       // bytes given out, bytes in the file
constexpr uint64_t kNoData_us = 3000000, kNoPicture_us = 5000000;

struct Film {
    uint32_t pictures = 0, late = 0;       // late: more than 50 ms after the one before
    uint64_t start = 0, last = 0, worst = 0;
    uint64_t last_tick = 0;
    uint64_t stuck = 0, seen = 0;          // us the player has asked for data since the last picture; the last time it asked
    uint32_t uneven = 0;                   // not two display ticks
    std::vector<uint32_t> gaps;            // us
    const char *why = nullptr;
} g_film;

// Time counts only while the player keeps asking: a pause, a window out of focus or a sleeping computer is no fault of the film.
uint64_t asks() {
    const uint64_t now = platform_time_us(), step = std::min<uint64_t>(now - g_film.seen, 100000);
    g_film.seen = now;
    return g_film.stuck += step;
}

void give_up(const char *why) {
    if (!g_film.why) { g_film.why = why; WARN("film skipped after %u pictures: %s", g_film.pictures, why); }
    ee_w32(kGiveUp, 1);
}

// The decoder looks for the next start code and does not take "no data" for an answer: it gets "end of the film", over
// and over, enough for one of its transfers. The ring holds the picture data between the reader and the decoder.
constexpr uint32_t kRingBase = 0x004DD208, kRingSize = 0x004DD20C, kRingWrite = 0x004DD210;
void write_the_end() {
    const uint32_t base = ee_r32(kRingBase), size = ee_r32(kRingSize);
    uint32_t at = ee_r32(kRingWrite);
    static constexpr uint8_t kEnd[4] = {0, 0, 1, 0xB7};
    for (uint32_t i = 0; i < 4096 + 64; ++i) {
        ee_w8(at, kEnd[i & 3]);
        if (++at >= base + size) at = base;
    }
    ee_w32(kRingWrite, at);
}

bool starts_the_game(const std::string &name) {  // the makers' names, the ten short trailers behind them, the menu's trailer
    const auto ends = [&](const char *s) { const std::string e = std::string(s) + ".pss"; return name.size() >= e.size() && name.compare(name.size() - e.size(), e.size(), e) == 0; };
    return ends("logos") || ends("attract") || ends("siz") || ends("basz") || ends("stsz");
}
}  // namespace

void movie_picture_shown() {
    const uint64_t now = platform_time_us(), tick = kernel_vblank_count();
    if (g_film.pictures) {
        const uint64_t gap = now - g_film.last;
        g_film.gaps.push_back(uint32_t(gap));
        g_film.worst = std::max(g_film.worst, gap);
        g_film.late += gap > 50000;
        g_film.uneven += tick - g_film.last_tick != 2;
    }
    ++g_film.pictures;
    g_film.stuck = 0;
    g_film.seen = now;
    g_film.last = now;
    g_film.last_tick = tick;
}
void movie_picture_damaged() { give_up("a picture could not be read"); }

extern "C" {

void f_0039AFB0_orig(void);
void f_00393748(void);  // gives the decoder a piece of the film: how much it took
void f_0039AFB0(void) {
    if (!movie_bits_advance_fast()) f_0039AFB0_orig();
}

// FilmFeed(decoder, wait): how many bytes the decoder took; 0 = no data.
void f_00368068(void) {
    const EEState caller = g_ee;
    const auto leave = [&](int32_t v) { g_ee = caller; g_ee.r[2].sd[0] = v; };
    const uint32_t decoder = caller.r[4].uw[0];
    const bool wait = caller.r[5].uw[0] != 0;
    const uint64_t began = asks();
    const auto stop = [&](const char *why) {
        give_up(why);
        const bool decoder_waits = caller.r[31].uw[0] == 0x00367C74;
        if (decoder_waits) write_the_end();
        leave(decoder_waits);
    };
    if (wait && g_film.why) return stop(g_film.why);
    while (!ee_r32(kLeft)) {
        const uint32_t reader = ee_r32(kReader);
        g_ee.r[4].sd[0] = int32_t(kChunk);
        g_ee.r[5].sd[0] = kChunkSize;
        g_ee.r[31].ud[0] = 0x003680C4;
        ee_call(reader);
        const uint32_t got = g_ee.r[2].uw[0], at = ee_r32(kFilmAt), size = ee_r32(kFilmSize);
        if (got && at - got < size) { ee_w32(kLeft, got); break; }
        if (!wait) return leave(0);
        if (got || at >= size) return stop("the file ends early");
        if (asks() - began > kNoData_us) return stop("no data for 3 seconds");
        IRQ_CHECK();
    }
    if (wait && g_film.stuck > kNoPicture_us) return stop("no picture for 5 seconds");
    const uint32_t left = ee_r32(kLeft);
    g_ee.r[4].sd[0] = int32_t(decoder);
    g_ee.r[5].sd[0] = int32_t(kLeft - left);
    g_ee.r[6].sd[0] = int32_t(left);
    g_ee.r[31].ud[0] = 0x003680EC;
    f_00393748();
    const uint32_t took = g_ee.r[2].uw[0];
    ee_w32(kLeft, left - took);
    leave(int32_t(took));
}

void f_003670C8(void) {
    EOD_ZONE_SCOPED_N("movie.play");
    const uint64_t prof_t0 = eod_profile::enabled() ? eod_profile::now_ns() : 0;
    char text[256];
    ee_read_string(arg_u32(0), text, sizeof text);
    const std::string name = text;
    const char *env_skip = getenv("EOD_SKIP_MOVIES");
    bool skip = false;
    if (env_skip && env_skip[0] != '\0') {
        skip = atoi(env_skip) != 0;
    } else if (editor_test_startup::state().enabled()) {
        skip = true;
    } else if (!pad_script_frame_exact() && !original_menus_for_test()) {
        // "Skip intros" is for the start of the game. The films a Career awards are shown.
        skip = g_config.fast_boot && g_config.skip_intros && !g_movie_asked && starts_the_game(name);
    }
    if (skip) {
        LOG(LOG_CORE, "skipping movie %s", text);
        g_ee.r[2].sd[0] = 0;
        if (prof_t0) eod_profile::record_movie(true, eod_profile::now_ns() - prof_t0);
        return;
    }
    LOG(LOG_CORE, "playing movie %s", text);
    g_film = {};
    g_film.start = g_film.last = g_film.seen = platform_time_us();
    {
        struct Shown {  // also when the game is taken back to the hub in the middle of the film
            Shown() { set(true); }
            ~Shown() { set(false); }
            static void set(bool on) { g_movie_playing = on; g_film_on = on; frame_pacing::apply_config(); }
        } shown;
        f_003670C8_orig();
    }
    auto &g = g_film.gaps;
    std::sort(g.begin(), g.end());
    LOG(LOG_CORE, "movie %s ended after %.1f s: %u pictures, median %.1f ms, 99 of 100 under %.1f, longest %.1f, over 50 ms %u, not two ticks %u%s%s",
        text, (platform_time_us() - g_film.start) / 1e6, g_film.pictures, g.empty() ? 0 : g[g.size() / 2] / 1e3, g.empty() ? 0 : g[g.size() * 99 / 100] / 1e3,
        g_film.worst / 1e3, g_film.late, g_film.uneven, g_film.why ? ", skipped: " : "", g_film.why ? g_film.why : "");
    if (prof_t0) eod_profile::record_movie(false, eod_profile::now_ns() - prof_t0);
}

// SLUS_209.10: 113FF8 dispatches ALL session UI states (including loading).
// State zero's callback is 106338, read directly from ELF table 3C3CF8+0x0C.
// That callback draws the actual gameplay viewport world/HUD via 101618/101C00.
// Do not publish readiness until the later race-loop FrameWait has completed.
static editor_test_startup::NativeFrameGate g_editor_native_frame;
void port_00113FF8(void);
void f_00113FF8(void) {
    const bool enabled = editor_test_startup::state().enabled();
    if (enabled) g_editor_native_frame.begin_draw(g_ee.r[31].uw[0] == 0x001140E0);
    port_00113FF8();
    if (enabled) g_editor_native_frame.end_draw();
}

// The dial: its own units flag (+0x6C, 0 MPH) was only ever set by a debug menu, so Settings > Game answers here.
void port_00127050(void);
void f_00127050(void) {
    ee_w32(g_ee.r[4].uw[0] + 0x6C, g_config.kph);
    // Its names go from R (-1) to 8TH. The box of a car driven on another computer can hold anything else: read past them,
    // the dial says "(null) GEAR" or worse. The record it reads: 0x3C3A6C, the drive line at +48, the gear there at +72.
    const uint32_t shown = ee_r32(0x003C3A6C), drive = shown && shown < EE_RAM_SIZE - 64 ? ee_r32(shown + 48) : 0;
    const uint32_t gear = drive && !(drive & 3) && drive < EE_RAM_SIZE - 128 ? drive + 72 : 0;
    const int32_t was = gear ? int32_t(ee_r32(gear)) : 0;
    if (was < -1 || was > 8) { ee_w32(gear, 3); }
    port_00127050();
    if (was < -1 || was > 8) ee_w32(gear, uint32_t(was));
}

void port_00106338(void);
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
    port_00106338();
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
