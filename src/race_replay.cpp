// race_replay.cpp - plays the recording of the race that just ended, for "Watch the replay" on the results page.
// The loop of 0x10C8D8 without its buttons, its labels and its fades: the menu draws those and sends commands
// (unified_results::Replay). Runs on the game thread at the post-race point 0x10BBA0, while the race is still loaded.
#include "ee.h"
#include "core/memory.h"
#include "ui/results_screen.h"

#include <algorithm>
#include <cstring>

extern "C" {
void f_0013D460(void); void f_0013D3C8(void); void f_00335288(void);  // who listens
void f_00211230(void); void f_0020F798(void);                          // the car being watched: get, set
void f_00177248(void); void f_00177268(void);                          // enter and leave playback
void f_00175600(void); void f_00175890(void);                          // start and end it
void f_00106998(void); void f_002114E0(void);
void f_001766E8(void); void f_00176710(void); void f_001766F8(void); void f_002110C8(void);  // running?, from the start, hold, go on
void f_002393A8(void); void f_002393B8(void);                          // sound held, sound on
void f_0033C4E8(void); void f_0033C4F8(void);                          // waiting key events
void f_0020F780(void); void f_0020F768(void);                          // next car, car before
void f_0034D8A0(void); void f_0034D988(void); void f_0034D5C0(void); void f_0020EEC0(void); void f_001D41B0(void);
void f_0020F168(void); void f_00297A88(void); void f_0034D7D0(void); void f_0034E530(void); void f_0034DFE0(void);
void f_0034DEC0(void); void f_0034E8D0(void); void f_00210FB8(void); void f_0034E120(void); void f_0034E198(void);
void f_0034F670(void); void f_0034FC78(void); void f_0026A9D0(void); void f_00335198(void); void f_0033EC78(void);
}

namespace {
constexpr uint32_t kCamera = 0x00437AA0;    // 9 trackside, 10..13 the others
constexpr uint32_t kFrame = 0x003CDA8C, kFrames = 0x00482560;
constexpr uint32_t kWatching = 0x003C3C5C, kLeave = 0x003C3C58;
constexpr uint32_t kWidth = 0x003DC978, kHeight = 0x003DC97C;

int32_t result() { return g_ee.r[2].sw[0]; }
int32_t call(void (*fn)(), int32_t a0 = 0, int32_t a1 = 0, int32_t a2 = 0, int32_t a3 = 0, int32_t a4 = 0) {
    const int32_t a[] = {a0, a1, a2, a3, a4};
    for (int i = 0; i < 5; ++i) g_ee.r[4 + i].sd[0] = a[i];
    g_ee.r[31].ud[0] = 0;
    fn();
    return result();
}
}  // namespace

void race_replay_run() {
    using namespace unified_results;
    const EEState saved = g_ee;
    g_ee.r[29].sd[0] = int32_t((saved.r[29].uw[0] - 0xE0) & ~0xFu);
    const int32_t view = g_ee.r[29].sw[0];
    const auto fl = [](int r, float v) { FPR[r].f = v; };

    const int32_t listener = call(f_0013D460) == 1 ? call(f_0013D3C8) : -1;
    call(f_00335288, listener);
    const int32_t watched = call(f_00211230, 0);
    int camera = 0;
    ee_w32(kCamera, 9);
    ee_w32(kWatching, 1);
    ee_w32(kLeave, 0);
    call(f_00177248);
    call(f_00175600);
    call(f_00106998);
    call(f_002114E0);

    bool running = true, cut = false, stop = false;
    replay_begin();
    while (!stop) {
        const bool ended = int32_t(ee_r32(kFrame)) + 1 >= int32_t(ee_r32(kFrames));
        for (Replay::Command c; (c = replay_take()) != Replay::Command::None;) switch (c) {
            case Replay::Command::PlayPause:
                if (ended) { call(f_00176710); call(f_00175600); }
                else if (call(f_001766E8)) { call(f_002110C8); call(f_001766F8); }
                else call(f_00176710);
                break;
            case Replay::Command::Restart: call(f_00176710); call(f_00175600); break;
            case Replay::Command::NextCar: call(f_0020F780); break;
            case Replay::Command::CarBefore: call(f_0020F768); break;
            case Replay::Command::Camera: camera = (camera + 1) % 5; ee_w32(kCamera, uint32_t(9 + camera)); cut = true; break;
            case Replay::Command::Stop: stop = true; break;
            case Replay::Command::None: break;
        }
        if (ee_r32(kLeave)) stop = true;
        const bool now = call(f_001766E8) != 0;
        if (now != running) call(now ? f_002393B8 : f_002393A8);
        running = now;
        if (call(f_0033C4E8)) call(f_0033C4F8);  // key events are not for the replay: the menu has them

        const int32_t w = int32_t(ee_r32(kWidth)), h = int32_t(ee_r32(kHeight));
        call(f_0034D8A0, 0, 0, w, h);
        call(f_0034D988, 2);
        call(f_0034D5C0);
        call(f_0020EEC0);
        call(f_001D41B0, int32_t(ee_r32(kCamera)), 0, cut);
        cut = false;
        call(f_0020F168, 1, 0);
        call(f_0034D8A0, 0, 0, w, h);
        call(f_0034D988, 2);
        call(f_00297A88, view);
        call(f_0034D7D0, view);
        fl(12, 1.0f); fl(13, 1000.0f); fl(14, 1.4398968f);
        call(f_0034E530);
        for (int s : {8, 4}) call(f_0034DFE0, s);
        for (int s : {4, 8}) call(f_0034DEC0, s);
        call(f_0034E8D0, 0);
        if (const int32_t cover = call(f_00210FB8)) {
            call(f_0034E120);
            call(f_0034E198, 0, 0, w, h, int32_t(uint32_t(cover) << 24));
            call(f_0034F670);
        }
        call(f_0034FC78);
        call(f_0026A9D0);
        call(f_00335198);
        call(f_0033EC78);
        const int32_t total = std::max(1, int32_t(ee_r32(kFrames)));
        replay_say({.on = true, .playing = running && !ended, .camera = camera, .slot = call(f_00211230, 0),
                    .at = std::clamp(float(ee_r32(kFrame)) / float(total), 0.0f, 1.0f)});
    }
    call(f_00175890);
    call(f_002393B8);
    call(f_00177268);
    call(f_0020F798, watched, 0);
    ee_w32(kWatching, 0);
    g_ee = saved;
    replay_end();
}
