// Music during a race: which song, when it changes, how loud.
// Settings: race_music_enabled, music_volume, spotter_volume. It asks voices whether speech is still to come before it changes.
// Names it looks up (settings, widgets, parts): race_music_enabled, music_volume, spotter_volume.
// State: 0x3D7300, 0x3D72E0, 0x3D72E8, 0x3D72E4, 0x3D72EC, 0x3D72D4, 0x3D7304, 0x3D72DC, 0x3D72F4, 0x3D72F0.
// Called by: flyover, widgets, race_session, voices, race_loop, career_results, widgets_events, career_run.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/music.h"

extern "C" {
void f_00119290(void), f_0012ED48(void), f_0012EDC0(void), f_0012EF50(void), f_00137750(void), f_00137940(void), f_002688F0(void);
void f_002688F8(void), f_00268A40(void), f_00274C80(void), f_0027A318(void), f_0027A360(void), f_00331DF0(void), f_00331E48(void);
void f_00337718(void), f_003A3CC8(void);
}

using namespace decomp_lang;

// RaceMusicBegin
static void decomp_00268B08(void) {
    Frame frame(0x70);
    Num r76;
    Num r87;
    int32_t v11 = call(f_00337718, 0x268B34);
    int32_t v15 = i32(0x4A15E0);
    i32(0x4A15E0) = v15 + 0x16898;
    int32_t v23 = call(f_00337718, 0x268B5C);
    call(f_0012EF50, 0x268B78, 6, modulo(v11 + v15, 0x7530), modulo(v23 + i32(0x4A15E0), 0x7530));
    call(f_00137750, 0x268B90, 4, 0x40F730 /* "race_music_enabled" */, 0x3D72D8);
    call(f_00137940, 0x268BA4, 4, 0x40F748 /* "music_volume" */, 0x3D72DC);
    f32(frame.sp) = 0.0f;
    call(f_00137940, 0x268BBC, 4, 0x40F758 /* "spotter_volume" */, frame.sp);
    int32_t v63 = 0;
    if (abs(f32(frame.sp)) <= 1.1920929e-07f) v63 = 1;
    int32_t v67 = v63 ^ 1;
    f32(0x3D72F0) = -999.0f;
    i32(0x3D72D0) = v67;
    if (v67 == 0) {
        r76 = 0.0f;
    } else {
        r76 = call_f(f_0012EDC0, 0x268C18, 0);
    }
    int32_t v81 = 1;
    if (!(0.1f < r76)) v81 = 0;
    race_music::speech_was_left() = v81;
    Num r83 = race_music::loudness();
    if (race_music::speech_was_left() == 0) {
        r87 = r83 * 0.83f;
    } else {
        r87 = r83 * 0.35f;
    }
    race_music::fade_to() = r87;
    race_music::fade_from() = race_music::volume();
    race_music::fade_began() = f32(kRaceClock);
    race_music::state() = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(00268B08, kDiffNoResult)

// RaceMusicUpdate
static void decomp_00268CD0(void) {
    Frame frame(0xA0);
    uint64_t v68;
    int32_t v9;
    uint64_t v73;
    Num r24;
    int32_t v28;
    int32_t v157;
    int32_t v102;
    int32_t v106;
    Num r174;
    Num r175;
    Num r116;
    Num r117;
    Num r55;
    Num r57;
    v9 = i32(0x3D72D8);
    f32(0x3D7308) = f32(kRaceClock);
    if (v9 != 0) {
        if (i32(0x3D72D0) == 0) {
            r24 = 0.0f;
        } else {
            r24 = call_f(f_0012EDC0, 0x268D34, 0);
        }
        v28 = 1;
        if (!(0.5f < r24)) v28 = 0;
        if ((uint32_t)race_music::state() < (uint32_t)2) {
            if (race_music::speech_was_left() == v28) {
                r55 = f32(0x3D72F0);
                r57 = f32(0x3D7308);
                if (0.0f <= r55) {
                    if (!(1.8f < r57 - r55) && !(r57 < r55)) {
                        race_music::speech_was_left() = v28;
                        goto L268EC4;
                    }
                    if (v28 == 1) {
                        v68 = call_wide(f_003A3CC8, 0x268E48, r55);
                        v73 = call_wide(f_003A3CC8, 0x268E54, Num(f32(0x3D7308)));
                        call(f_00331E48, 0x268E6C, 0x40F768 /* "rmusic: speech_is_remaining=%d, speech_was_remaining=%d, end" */, 1, race_music::speech_was_left(), v68, v73);
                    }
                    race_music::fade_from() = race_music::volume();
                    race_music::fade_to() = race_music::loudness() * 0.83f;
                    race_music::fade_began() = f32(kRaceClock);
                    f32(0x3D72F0) = -999.0f;
                }
            } else if (v28 == 0) {
                f32(0x3D72F0) = f32(0x3D7308);
            } else {
                race_music::fade_to() = race_music::loudness() * 0.35f;
                race_music::fade_from() = race_music::volume();
                race_music::fade_began() = f32(kRaceClock);
                f32(0x3D72F0) = -999.0f;
            }
        }
        race_music::speech_was_left() = v28;
L268EC4:
        call(f_00268A40, 0x268ECC);
        v102 = race_music::state();
        if (v102 != 1) {
            if (v102 >= 2) {
                if (v102 == 2) {
                    v9 = 0x3D0000;
                    if (!(race_music::volume() < 0.03f)) return ret(v9);
                    call(f_002688F0, 0x269048);
                } else {
                    v106 = race_music::state();
                    if (v102 != 3) return tail(frame, f_00331DF0, 0x40F7C8 /* "rmusic: I don't know music state %d!" */, v106);
                }
                v9 = 0x3D0000;
                race_music::state() = race_music::asked();
                return ret(v9);
            }
            v106 = race_music::state();
            if (v102 == 0) {
                v9 = 0x3D0000;
                if (!(call_f(f_0012EDC0, 0x268F10, 1) < 0.1f)) return ret(v9);
                r116 = f32(0x3D7308);
                r117 = f32(v9 + 0x730C);
                if (!(1.0f < r116 - r117) && !(r116 < r117)) return ret(v9);
                v9 = call(f_002688F8, 0x268F6C);
                race_music::state() = 1;
                i32(0x3D72F4) = v9;
                return ret(v9);
            }
            return tail(frame, f_00331DF0, 0x40F7C8 /* "rmusic: I don't know music state %d!" */, v106);
        }
        v157 = i32(0x3D72F4);
        if (i32(0x3D72D8) != 0) {
            call(f_00331E48, 0x268FA0, 0x40F6F0 /* "RaceMusic: Queuing up %u!" */, v157);
            call(f_0012ED48, 0x268FAC, v157, 1);
            f32(0x3D730C) = f32(kRaceClock);
        }
        if (v28 == 0) {
            r174 = 0.83f;
            r175 = race_music::loudness();
        } else {
            r174 = 0.35f;
            r175 = race_music::loudness();
        }
        race_music::fade_from() = race_music::volume();
        race_music::fade_to() = r175 * r174;
        race_music::fade_began() = f32(kRaceClock);
        v9 = 0x1453;
        race_music::state() = 0;
        i32(0x3D72F4) = 0x1453;
    }
    return ret(v9);
}
DECOMP_PORT(00268CD0, kDiffNoResult)

// RaceMusicStaticInit
static void decomp_002690C0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2690D4, 0x4A15E8));
}
DECOMP_PORT(002690C0, 0)

// RaceMusicFadeOut
static void decomp_002690E0(void) {
    race_music::fade_from() = race_music::volume();
    race_music::fade_began() = f32(kRaceClock);
    race_music::state() = 2;
    race_music::asked() = 3;
    i32(0x3D72E8) = 0;
    return ret(3);
}
DECOMP_PORT(002690E0, kDiffNoResult)

// RaceMusicNext
static void decomp_00269128(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_002688F8, 0x269138);
    i32(0x3D72F4) = v3;
    race_music::asked() = 1;
    return ret(v3);
}
DECOMP_PORT(00269128, kDiffNoResult)

// RaceMusicAsk
static void decomp_00269158(void) {
    const int32_t self = arg(0);
    i32(0x3D72F4) = self;
    race_music::asked() = 1;
    return ret(0x3D0000);
}
DECOMP_PORT(00269158, kDiffNoResult)

// RaceMusicStart
static void decomp_00269170(void) {
    Frame frame(0x30);
    Num r17;
    Num r28;
    Num r29;
    f32(0x3D72F0) = -999.0f;
    if (i32(0x3D72D0) == 0) {
        r17 = 0.0f;
    } else {
        r17 = call_f(f_0012EDC0, 0x2691B0, 0);
    }
    int32_t v22 = 1;
    if (!(0.1f < r17)) v22 = 0;
    race_music::speech_was_left() = v22;
    if (race_music::speech_was_left() == 0) {
        r28 = 0.83f;
        r29 = race_music::loudness();
    } else {
        r28 = 0.35f;
        r29 = race_music::loudness();
    }
    race_music::fade_to() = r29 * r28;
    race_music::fade_from() = race_music::volume();
    race_music::fade_began() = f32(kRaceClock);
    return ret(0x3D0000);
}
DECOMP_PORT(00269170, kDiffNoResult)

// RaceMusicEnd
static void decomp_00269258(void) {
    race_music::fade_from() = race_music::volume();
    race_music::fade_began() = f32(kRaceClock);
    race_music::state() = 2;
    race_music::asked() = 3;
    i32(0x3D72E8) = 0;
    return ret(3);
}
DECOMP_PORT(00269258, kDiffNoResult)

// SwapWords2
static void decomp_002692A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(b);
    int32_t v3 = i32(self);
    i32(self) = v1;
    i32(b) = v3;
    return ret(v1);
}
DECOMP_PORT(002692A0, 0)

// RaceMusicAskAgain
static void decomp_002692B8(void) {
    const int32_t self = arg(0);
    i32(0x3D72F4) = self;
    race_music::asked() = 1;
    return ret(0x3D0000);
}
DECOMP_PORT(002692B8, 0)

// RaceMusicStop
static void decomp_002692D0(void) {
    Num r4 = f32(kRaceClock);
    race_music::fade_from() = race_music::volume();
    race_music::fade_began() = r4;
    race_music::state() = 2;
    race_music::asked() = 3;
    i32(0x3D72E8) = 0;
    return ret_f(r4, 3);
}
DECOMP_PORT(002692D0, kDiffFloatRet)

// RaceMusicNextAgain
static void decomp_00269318(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_002688F8, 0x269328);
    i32(0x3D72F4) = v3;
    race_music::asked() = 1;
    return ret(v3);
}
DECOMP_PORT(00269318, 0)

// RaceMusicFadeTo
static void decomp_00269348(void) {
    const Num x0 = arg_f(0);
    Num r4 = f32(kRaceClock);
    race_music::fade_to() = x0;
    race_music::fade_from() = race_music::volume();
    race_music::fade_began() = r4;
    return ret_f(r4, 0x3D0000);
}
DECOMP_PORT(00269348, kDiffFloatRet)

// RaceMusicQueue
static void decomp_00269378(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v4 = i32(0x3D72D8);
    if (v4 != 0) {
        call(f_00331E48, 0x2693A4, 0x40F6F0 /* "RaceMusic: Queuing up %u!" */, self);
        call(f_0012ED48, 0x2693B0, self, 1);
        v4 = 0x3D0000;
        f32(0x3D730C) = f32(kRaceClock);
    }
    return ret(v4);
}
DECOMP_PORT(00269378, 0)

// RaceMusicSecondsLeft
static void decomp_002693D0(void) {
    Frame frame(0x10);
    int32_t v4;
    Num r6;
    call(f_0012EDC0, 0x2693E0, 1);
    v4 = result();
    r6 = result_f();
    return ret_f(r6, v4);
}
DECOMP_PORT(002693D0, kDiffFloatRet)

// RaceMusicSpeechLeft
static void decomp_002693F0(void) {
    Frame frame(0x10);
    Num r7;
    int32_t v0 = 0x3D0000;
    if (i32(0x3D72D0) == 0) {
        r7 = 0.0f;
    } else {
        call(f_0012EDC0, 0x26940C, 0);
        v0 = result();
        r7 = result_f();
    }
    return ret_f(r7, v0);
}
DECOMP_PORT(002693F0, kDiffFloatRet)

// RaceMusicNothing1
static void decomp_00269428(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00269428, kDiffNoResult)

// RaceMusicNothing2
static void decomp_00269430(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00269430, kDiffNoResult)

// RaceMusicNothing3
static void decomp_00269438(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00269438, kDiffNoResult)

// RaceMusicNothing4
static void decomp_00269440(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00269440, kDiffNoResult)

// RaceMusicNothing5
static void decomp_00269448(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00269448, kDiffNoResult)

// UiClampInt
static void decomp_00269450(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    int32_t v10 = call(f_0027A360, 0x26947C, i32(frame.sp + 4), i32(frame.sp));
    return ret(call(f_0027A318, 0x26948C, i32(frame.sp + 8), v10));
}
DECOMP_PORT(00269450, 0)

// UiStyleByKindJump
static void decomp_002694B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    return ret(call(f_00274C80, 0x2694E0, i32(frame.sp), i32(frame.sp + 4)));
}
DECOMP_PORT(002694B8, 0)
