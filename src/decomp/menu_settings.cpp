// Settings: screen and sound.
// Files: s_adjust.lyt, display.lyt, opdisplay.lyt, imgtest.lyt, opsound.lyt, sound.lyt.
// Names it looks up (settings, widgets, parts): ctr_adjust_x, ctr_adjust_y, audio, adjust, display, StringMulti, music_enabled, music_volume,
// fidelity, spotter_volume, effects_volume, quality, tire_volume, video_volume, race_music_enabled, SOUND, sfx_volume, announcer_volume, default,
// Low, mixer, back, race_music, mixer_name, circle_list.
// State: 0x3D74B4, 0x4A80B0, 0x4A8060, 0x4A8068, 0x4A8058, 0x4A80B4, 0x4A8098, 0x4A80A0, 0x4A8090, 0x4A807C.
// Called by: menu_main.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/page.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_00136218(void), f_001376A8(void);
void f_00137750(void), f_001377C0(void), f_00137838(void), f_001378A8(void), f_00137940(void), f_002393E0(void), f_0023BFD0(void);
void f_0023BFF0(void), f_0023C010(void), f_0023C110(void), f_0023C120(void), f_0023C130(void), f_0023C148(void), f_0023CFF0(void);
void f_00270C10(void), f_00271420(void), f_00271808(void), f_00273790(void), f_00273890(void), f_00273988(void), f_00279648(void);
void f_0028D640(void), f_0028D6E8(void), f_002A0AF0(void), f_002A0B00(void), f_002A3960(void), f_002A3B40(void), f_002A3FE8(void);
void f_002A4038(void), f_002A41F8(void), f_002A4340(void), f_002A4CE8(void), f_002A4E48(void), f_002A59E0(void), f_002C9930(void);
void f_002DE250(void), f_0034FCA8(void), f_0035E1C8(void), f_0035E1E8(void), f_003A5FD0(void), f_003A778C(void);
}

using namespace decomp_lang;

// ScreenAdjustMove
static void decomp_002A3A20(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v23;
    int32_t v28;
    int32_t v32;
    int32_t v34;
    int32_t v40;
    int32_t v41;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    call(f_0035E1C8, 0x2A3A44, frame.sp, frame.sp + 4);
    v13 = i32(frame.sp);
    if (self == -1) {
        i32(frame.sp) = v13 - 4;
    } else {
        if (self >= 0) {
            if (self == 1) {
                i32(frame.sp) = i32(frame.sp) + 4;
                goto L2A3AB0;
            }
            v23 = i32(frame.sp + 4);
            if (self != 0xA) {
                v18 = i32(frame.sp);
                goto L2A3AB4;
            }
            v19 = v23 + 1;
        } else {
            v17 = i32(frame.sp + 4);
            if (self != -10) {
                v18 = i32(frame.sp);
                goto L2A3AB4;
            }
            v19 = v17 - 1;
        }
        i32(frame.sp + 4) = v19;
    }
L2A3AB0:
    v18 = i32(frame.sp);
L2A3AB4:
    v28 = i32(frame.sp + 4);
    v32 = -150 < v18 ? v18 : -150;
    v34 = -50 < v28 ? v28 : -50;
    v40 = 0x31 >= v34 ? v34 : 0x32;
    v41 = 0x95 >= v32 ? v32 : 0x96;
    i32(frame.sp) = v41;
    i32(frame.sp + 4) = v40;
    call(f_0035E1E8, 0x2A3B04, v41, v40);
    call(f_001377C0, 0x2A3B18, 1, 0x4146B0 /* "ctr_adjust_x" */, i32(frame.sp));
    call(f_001377C0, 0x2A3B2C, 1, 0x4146C0 /* "ctr_adjust_y" */, i32(frame.sp + 4));
    return ret(0);
}
DECOMP_PORT(002A3A20, 0)

// MenuDoScreenAdjust
static void decomp_002A3B40(void) {
    Frame frame(0x100);
    i32(frame.sp + 0x10) = 0x1B;
    i32(frame.sp + 8) = 0x2A4110;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 0xC) = -1;
    i32(frame.sp + 0x18) = 6;
    i32(frame.sp + 0x1C) = 0x2A3A20;
    i32(frame.sp + 0x24) = 0x126;
    i32(frame.sp + 0x20) = -10;
    i32(frame.sp + 0x2C) = 6;
    i32(frame.sp + 0x30) = 0x2A3A20;
    i32(frame.sp + 0x38) = 0x128;
    i32(frame.sp + 0x34) = 0xA;
    i32(frame.sp + 0x40) = 6;
    i32(frame.sp + 0x44) = 0x2A3A20;
    i32(frame.sp + 0x4C) = 0x125;
    i32(frame.sp + 0x48) = -1;
    i32(frame.sp + 0x78) = 0x414698;
    i32(frame.sp + 0x54) = 6;
    i32(frame.sp + 0x58) = 0x2A3A20;
    i32(frame.sp + 0x60) = 0x127;
    i32(frame.sp + 0x5C) = 1;
    i32(frame.sp) = 0x414698;
    i32(frame.sp + 0x6C) = 0x29FB78;
    i32(frame.sp + 0x68) = 8;
    i32(frame.sp + 0x70) = 2;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x14) = 0x414698;
    i32(frame.sp + 0x7C) = 8;
    i32(frame.sp + 0x80) = 0x2A3930;
    i32(frame.sp + 0x28) = 0x414698;
    i32(frame.sp + 0x3C) = 0x414698;
    i32(frame.sp + 0x50) = 0x414698;
    i32(frame.sp + 0x64) = 0x414698;
    i32(frame.sp + 0x84) = 0;
    i32(frame.sp + 0x88) = 0;
    uint64_t v38 = u64(0x4A8060);
    int32_t v39 = i32(0x4A8068);
    u64(frame.sp + 0x8C) = u64(0x4A8058);
    u64(frame.sp + 0x94) = v38;
    i32(frame.sp + 0x9C) = v39;
    call(f_003A5FD0, 0x2A3C8C, frame.sp + 0xC0, 0, 0x14);
    i32(frame.sp + 0xC4) = frame.sp;
    i32(frame.sp + 0xC0) = 0x4146D0 /* "s_adjust.lyt" */;
    u64(frame.sp + 0xA0) = u64(frame.sp + 0xC0);
    u64(frame.sp + 0xA8) = u64(frame.sp + 0xC8);
    i32(frame.sp + 0xB0) = i32(frame.sp + 0xD0);
    call(f_002A0AF0, 0x2A3CCC);
    return ret(call(f_00270C10, 0x2A3CE0, frame.sp + 0xA0, -999, -999, 1));
}
DECOMP_PORT(002A3B40, kDiffNoResult)

// MenuDoDisplay
static void decomp_002A3CF0(void) {
    Frame frame(0x150);
    int32_t v91;
    i32(0x4A807C) = 0;
    i32(0x4A8084) = 0;
    i32(0x4A807C) = call(f_0034FCA8, 0x2A3D2C);
    call(f_002A4038, 0x2A3D50, frame.sp, 0x4A807C, 0x4146E0 /* "Standard (4:3)" */, 0x4146F0 /* "Widescreen (16:9)" */, 0);
    int32_t v29 = call(f_0023BFD0, 0x2A3D58);
    i32(0x4A8080) = v29;
    i32(0x4A8078) = v29;
    call(f_002A4038, 0x2A3D90, frame.sp + 0x10, 0x4A8078, 0x414708 /* "Mono Sound" */, 0x414718 /* "Stereo Sound" */, 0x414728 /* "Dolby Pro Logic(R) II" */, 0);
    i32(frame.sp + 0x24) = 0x10;
    i32(frame.sp + 0x2C) = frame.sp;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x28) = 0;
    i32(frame.sp + 0x38) = 0x10;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x3C) = 0;
    i32(frame.sp + 0x40) = frame.sp + 0x10;
    i32(frame.sp + 0x58) = 0x1B;
    i32(frame.sp + 0x4C) = 6;
    i32(frame.sp + 0x50) = 0x2A4110;
    i32(frame.sp + 0x54) = -1;
    i32(frame.sp + 0x68) = 3;
    i32(frame.sp + 0x6C) = 0;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x64) = 0;
    i32(frame.sp + 0x78) = 0x29FB78;
    i32(frame.sp + 0x7C) = 2;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x74) = 8;
    i32(frame.sp + 0x34) = 0x414748 /* "audio" */;
    i32(frame.sp + 0x5C) = 0x414750 /* "adjust" */;
    i32(frame.sp + 0x20) = 0x414740 /* "display" */;
    i32(frame.sp + 0x88) = 8;
    i32(frame.sp + 0x84) = 0x414698;
    i32(frame.sp + 0x8C) = 0x2A3930;
    i32(frame.sp + 0x94) = 0;
    i32(frame.sp + 0x48) = 0x414698;
    i32(frame.sp + 0x70) = 0x414698;
    i32(frame.sp + 0x90) = 0;
    uint64_t v80 = u64(0x4A8060);
    int32_t v81 = i32(0x4A8068);
    u64(frame.sp + 0x98) = u64(0x4A8058);
    u64(frame.sp + 0xA0) = v80;
    i32(frame.sp + 0xA8) = v81;
    call(f_003A5FD0, 0x2A3EB4, frame.sp + 0xD0, 0, 0x14);
    if (call(f_002DE250, 0x2A3EBC) == 0) {
        v91 = 0x414768 /* "display.lyt" */;
    } else {
        v91 = 0x414758 /* "opdisplay.lyt" */;
    }
    i32(frame.sp + 0xD4) = frame.sp + 0x20;
    i32(frame.sp + 0xD0) = v91;
    i32(frame.sp + 0xD8) = 0x2A3960;
    u64(frame.sp + 0xB0) = u64(frame.sp + 0xD0);
    u64(frame.sp + 0xB8) = u64(frame.sp + 0xD8);
    i32(frame.sp + 0xC0) = i32(frame.sp + 0xE0);
    for (;;) {
        call(f_002A0AF0, 0x2A3F28);
        i32(0x4A8088) = 0;
        if (call(f_00270C10, 0x2A3F40, frame.sp + 0xB0, -999, -999, 1) != 3) {
            call(f_002A3960, 0x2A3F60, 0);
            call(f_002A3FE8, 0x2A3F6C, frame.sp + 0x10, 2);
            return ret(call(f_002A3FE8, 0x2A3F78, frame.sp, 2));
        }
        call(f_002A3B40, 0x2A3F50);
    }
}
DECOMP_PORT(002A3CF0, kDiffNoResult)

// MenuSettingsStaticInit
static void decomp_002A3F98(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2A3FAC, 0x4A8070);
    i32(0x4A805C) = 0x7B;
    i32(0x4A8050) = 0x7F000000;
    i32(0x4A8058) = 0;
    i32(0x4A8068) = 0;
    i32(0x4A8060) = 0;
    i32(0x4A8064) = 0;
    return ret(0x4A8058);
}
DECOMP_PORT(002A3F98, 0)

// ListChoiceDestroy
static void decomp_002A3FE8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x414778;
    int32_t v9 = i32(self + 4);
    if (v9 != 0) call(f_0012DC38, 0x2A401C, v9);
    return tail(frame, f_00279648, self, b);
}
DECOMP_PORT(002A3FE8, 0)

// ListChoiceInit
static void decomp_002A4038(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    int32_t v22;
    u64(frame.sp + 0x98) = d;
    int32_t v16 = frame.sp + 0x98;
    u64(frame.sp + 0xA0) = e;
    int32_t v18 = v16;
    u64(frame.sp + 0xA8) = f;
    u64(frame.sp + 0xB0) = g;
    u64(frame.sp + 0xB8) = h;
    i32(self) = 0x414778;
    i32(self + 8) = 0;
    for (;;) {
        v22 = i32(self + 8);
        v16 += 8;
        i32(self + 8) = v22 + 1;
        if (i32(v16 - 8) == 0) {
            i32(self + 4) = call(f_0012E7D0, 0x2A40B4, v22 * 4 + 4, 0x4146A0 /* "StringMulti" */);
            int32_t v31 = v18;
            int32_t v32 = c;
            int32_t i = 0;
            for (;;) {
                v31 += 8;
                i32(i * 4 + i32(self + 4)) = v32;
                v32 = i32(v31 - 8);
                ++i;
                if (v32 == 0) {
                    i32(self + 0xC) = b;
                    return ret(self);
                }
            }
        }
    }
}
DECOMP_PORT(002A4038, kDiffNoResult)

// AdjustDone
static void decomp_002A4110(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2A4120);
    return ret(1);
}
DECOMP_PORT(002A4110, 0)

// MenuSettingsUnusedNothing1
// AdjustNothing
static void decomp_002A4130(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4130, 0)

// ChoiceDestroy2
static void decomp_002A4138(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410C48;
    if ((b & 1) == 0) return ret(0x410C48);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002A4138, 0)

// ListChoiceGetText
static void decomp_002A4160(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(i32(self + 0xC)) * 4 + i32(self + 4)));
}
DECOMP_PORT(002A4160, 0)

// ListChoiceNext
static void decomp_002A4180(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0xC);
    int32_t v3 = i32(v1);
    i32(v1) = modulo(v3 + 1, i32(self + 8));
    return ret(v3 + 1);
}
DECOMP_PORT(002A4180, 0)

// ListChoicePrevious
static void decomp_002A41A0(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0xC);
    int32_t v2 = i32(self + 8);
    int32_t v3 = i32(v1);
    i32(v1) = modulo(v3 + v2 - 1, v2);
    return ret(v3 + v2 - 1);
}
DECOMP_PORT(002A41A0, 0)

// SoundMenuEveryFrame
static void decomp_002A41C8(void) {
    Frame frame(0x10);
    if (i32(0x3D74B4) == 0) call(f_00271420, 0x2A41E4, 0x1F);
    return tail(frame, f_00271420, 1);
}
DECOMP_PORT(002A41C8, 0)

// SoundSettingsRead
static void decomp_002A41F8(void) {
    Frame frame(0x50);
    i32(0x4A80B0) = 0;
    call(f_00137750, 0x2A4234, 4, 0x4147C0 /* "music_enabled" */, 0x4A80B0);
    f32(0x4A80B4) = 1.0f;
    call(f_00137940, 0x2A4258, 4, 0x4147D0 /* "music_volume" */, 0x4A80B4);
    i32(0x4A80B8) = 1;
    call(f_00137838, 0x2A4278, 4, 0x4147E0 /* "fidelity" */, 0x4A80B8);
    f32(0x4A80BC) = 1.0f;
    call(f_00137940, 0x2A4294, 4, 0x4147F0 /* "spotter_volume" */, 0x4A80BC);
    f32(0x4A80C0) = 1.0f;
    call(f_00137940, 0x2A42AC, 4, 0x414800 /* "effects_volume" */, 0x4A80C0);
    call(f_0023C010, 0x2A42B4, Num(f32(0x4A80C0)));
    i32(0x4A80D0) = 0;
    call(f_00137838, 0x2A42CC, 4, 0x414810 /* "quality" */, 0x4A80D0);
    call(f_0023BFF0, 0x2A42D4, i32(0x4A80D0));
    f32(0x4A80C4) = 1.0f;
    call(f_00137940, 0x2A42F0, 4, 0x414818 /* "tire_volume" */, 0x4A80C4);
    f32(0x4A80C8) = 1.0f;
    call(f_00137940, 0x2A430C, 4, 0x414828 /* "video_volume" */, 0x4A80C8);
    i32(0x4A80CC) = 1;
    return tail(frame, f_00137838, 4, 0x414838 /* "race_music_enabled" */, 0x4A80CC);
}
DECOMP_PORT(002A41F8, kDiffNoResult)

// MenuDoSound
static void decomp_002A4340(void) {
    Frame frame(0x490);
    const int32_t self = arg(0);
    i32(frame.sp + 0x3A4) = self;
    call(f_002A41F8, 0x2A4374);
    if (i32(0x4A80B0) == 0) i32(0x4A80B4) = 0;
    int32_t v20 = call(f_0023C110, 0x2A4390);
    i32(frame.sp + 0x3C0) = frame.sp + 0x140;
    i32(frame.sp + 0x3A8) = frame.sp + 0x3A0;
    i32(frame.sp + 0x124) = frame.sp + 0x3A0;
    i32(frame.sp + 0x3A0) = v20;
    i32(frame.sp + 0x114) = 0x414948;
    int32_t v41 = 0xF;
    i32(frame.sp + 0x118) = 0x4A80C0;
    i32(frame.sp + 0x120) = 0x4A80D0;
    i32(frame.sp + 0x11C) = 0x4A80B4;
    i32(frame.sp + 0x12C) = 0x4A80BC;
    i32(frame.sp + 0x130) = 0x4A80C4;
    i32(frame.sp + 0x134) = 0x4A80C8;
    i32(frame.sp + 0x110) = 0;
    i32(frame.sp + 0x128) = frame.sp;
    i32(frame.sp + 0x138) = 0;
    call(f_00273790, 0x2A4420, i32(frame.sp + 0x3C0), 0x11, 0x20);
    i32(frame.sp + 0x3C8) = frame.sp + 0x200;
    i32(frame.sp + 0x3CC) = frame.sp + 0x214;
    i32(frame.sp + 0x3D4) = frame.sp + 0x228;
    i32(frame.sp + 0x3D0) = frame.sp + 0x160;
    i32(frame.sp + 0x3BC) = frame.sp + 0x1EC;
    i32(frame.sp + 0x3C4) = frame.sp + 0x2B4;
    i32(frame.sp + 0x3E0) = frame.sp + 0x300;
    i32(frame.sp + 0x3D8) = frame.sp + 0x2E0;
    i32(frame.sp + 0x3DC) = frame.sp + 0x23C;
    i32(frame.sp + 0x3E4) = frame.sp + 0x250;
    i32(frame.sp + 0x3AC) = frame.sp + 0x264;
    i32(frame.sp + 0x3B0) = frame.sp + 0x278;
    i32(frame.sp + 0x3B4) = frame.sp + 0x28C;
    i32(frame.sp + 0x3B8) = frame.sp + 0x2A0;
    call(f_00273988, 0x2A44B8, frame.sp + 0x140, 0x4148B0 /* "SOUND" */, 0);
    int32_t v74 = frame.sp + 0x140;
    for (;;) {
        v41 -= 4;
        call(f_00273988, 0x2A44D8, v74, 0x4148B0 /* "SOUND" */, 0);
        call(f_00273988, 0x2A44E8, frame.sp + 0x140, 0x4148B0 /* "SOUND" */, 0);
        call(f_00273988, 0x2A44F8, frame.sp + 0x140, 0x4148B0 /* "SOUND" */, 0);
        call(f_00273988, 0x2A4508, frame.sp + 0x140, 0x4148B0 /* "SOUND" */, 0);
        v74 = frame.sp + 0x140;
        if (v41 < 0) {
            int32_t v73 = i32(frame.sp + 0x3D0);
            i32(v73 + 8) = 0x2A41C8;
            i32(v73 + 4) = 8;
            i32(v73 + 0xC) = 0;
            i32(v73 + 0x10) = 0;
            i32(frame.sp + 0x178) = 5;
            i32(frame.sp + 0x184) = 0;
            i32(frame.sp + 0x180) = 0;
            i32(frame.sp + 0x17C) = frame.sp + 0x100;
            i32(frame.sp + 0x198) = 0;
            i32(frame.sp + 0x18C) = 0;
            i32(frame.sp + 0x194) = 0;
            i32(frame.sp + 0x190) = 0x2A4B88;
            i32(frame.sp + 0x1AC) = 0x3F800000;
            i32(frame.sp + 0x1A0) = 9;
            i32(frame.sp + 0x1A8) = 0;
            i32(frame.sp + 0x1A4) = 0x4A80C8;
            i32(frame.sp + 0x1C0) = 0x3F800000;
            i32(frame.sp + 0x1B4) = 9;
            i32(frame.sp + 0x1BC) = 0;
            i32(frame.sp + 0x1B8) = 0x4A80C0;
            i32(frame.sp + 0x1CC) = 0x4A80BC;
            i32(frame.sp + 0x1D4) = 0x3F800000;
            i32(frame.sp + 0x1C8) = 9;
            i32(frame.sp + 0x1D0) = 0;
            i32(frame.sp + 0x1B0) = 0x4148C0 /* "sfx_volume" */;
            i32(frame.sp + 0x1C4) = 0x4148D0 /* "announcer_volume" */;
            i32(frame.sp + 0x188) = 0x4148B8 /* "default" */;
            i32(frame.sp + 0x1E0) = 0x4A80B4;
            i32(frame.sp + 0x160) = 0x4147B0;
            i32(frame.sp + 0x19C) = 0x414828 /* "video_volume" */;
            i32(frame.sp + 0x174) = 0;
            i32(frame.sp + 0x1DC) = 9;
            i32(frame.sp + 0x1D8) = 0x4147D0 /* "music_volume" */;
            i32(frame.sp + 0x1E4) = 0;
            i32(frame.sp + 0x1E8) = 0x3F800000;
            int32_t v147 = i32(frame.sp + 0x3BC);
            i32(v147 + 4) = 9;
            i32(v147 + 0x10) = 0x3F800000;
            i32(i32(frame.sp + 0x3BC) + 0xC) = 0;
            int32_t v160 = i32(frame.sp + 0x3E0);
            i32(i32(frame.sp + 0x3C8) + 0x10) = 0;
            i32(i32(frame.sp + 0x3BC) + 8) = 0x4A80C4;
            int32_t v168 = i32(frame.sp + 0x3C8);
            i32(v168 + 0xC) = -1;
            i32(v168 + 4) = 0;
            int32_t v170 = i32(frame.sp + 0x3CC);
            i32(v170 + 4) = 7;
            i32(v170 + 0xC) = 0x414860 /* "Low" */;
            i32(v170 + 0x10) = 0;
            i32(i32(frame.sp + 0x3C8) + 8) = 0;
            int32_t v174 = i32(frame.sp + 0x3D4);
            i32(v174 + 0xC) = 0x414878 /* "8-bit" */;
            i32(v174 + 0x10) = 0;
            i32(i32(frame.sp + 0x3CC) + 8) = 0x4A80D0;
            i32(i32(frame.sp + 0x3D4) + 4) = 7;
            int32_t v179 = i32(frame.sp + 0x3DC);
            i32(v179 + 4) = 7;
            i32(v179 + 0xC) = 0x414888 /* "In-Game Music Off" */;
            i32(v179 + 0x10) = 0;
            i32(i32(frame.sp + 0x3D4) + 8) = 0x4A80B8;
            i32(i32(frame.sp + 0x3DC) + 8) = 0x4A80CC;
            int32_t v187 = i32(frame.sp + 0x3E4);
            i32(v187 + 0x10) = 0;
            i32(v187 + 4) = 2;
            i32(v187 + 0xC) = 0;
            i32(frame.sp + 0x250) = 0x414900 /* "mixer" */;
            i32(frame.sp + 0x200) = 0x4148E8 /* "back" */;
            i32(frame.sp + 0x214) = 0x414810 /* "quality" */;
            i32(frame.sp + 0x23C) = 0x4148F0 /* "race_music" */;
            i32(i32(frame.sp + 0x3AC) + 4) = 3;
            i32(frame.sp + 0x264) = 0x414908 /* "mixer_name" */;
            i32(v187 + 8) = i32(frame.sp + 0x3A8);
            int32_t v195 = i32(frame.sp + 0x3AC);
            i32(frame.sp + 0x1EC) = 0x414818 /* "tire_volume" */;
            i32(frame.sp + 0x228) = 0x4147E0 /* "fidelity" */;
            i32(v195 + 8) = frame.sp;
            i32(v195 + 0xC) = 0x100;
            i32(v195 + 0x10) = 0;
            int32_t v198 = i32(frame.sp + 0x3B0);
            i32(v198 + 4) = 0xA;
            i32(v198 + 0x10) = 0;
            i32(v198 + 0xC) = 0;
            i32(v198 + 8) = frame.sp + 0x140;
            int32_t v200 = i32(frame.sp + 0x3B4);
            i32(v200 + 0x10) = 0x1B;
            i32(v200 + 4) = 6;
            i32(v200 + 0xC) = -1;
            i32(v200 + 8) = 0x2A4B68;
            int32_t v202 = i32(frame.sp + 0x3B8);
            i32(v202 + 0xC) = 1;
            i32(v202 + 0x10) = 0;
            i32(v202 + 4) = 8;
            i32(v202 + 8) = 0x2A4EA8;
            i32(frame.sp + 0x278) = 0x414918 /* "circle_list" */;
            int32_t v203 = i32(frame.sp + 0x3C4);
            i32(v203 + 8) = 0x29FB78;
            i32(v203 + 4) = 8;
            i32(v203 + 0xC) = 2;
            i32(v203 + 0x10) = 0;
            i32(frame.sp + 0x28C) = 0x4147B0;
            i32(frame.sp + 0x2A0) = 0x4147B0;
            i32(frame.sp + 0x2B4) = 0x4147B0;
            uint64_t v209 = u64(0x4A8098);
            int32_t v210 = i32(0x4A80A0);
            u64(frame.sp + 0x2C8) = u64(0x4A8090);
            u64(frame.sp + 0x2D0) = v209;
            i32(frame.sp + 0x2D8) = v210;
            call(f_003A5FD0, 0x2A4864, v160, 0, 0x14);
            i32(frame.sp + 0x300) = i32(frame.sp + 0x3A4);
            i32(frame.sp + 0x304) = i32(frame.sp + 0x3D0);
            u64(frame.sp + 0x2E0) = u64(frame.sp + 0x300);
            u64(frame.sp + 0x2E8) = u64(frame.sp + 0x308);
            i32(frame.sp + 0x2F0) = i32(frame.sp + 0x310);
            call(f_002A0AF0, 0x2A48A4);
            int32_t v227 = call(f_00270C10, 0x2A48B8, i32(frame.sp + 0x3D8), -999, -999, 1);
            if (v227 == -2) {
                i32(frame.sp + 0x32C) = -1;
                i32(frame.sp + 0x330) = 0x1B;
                i32(frame.sp + 0x324) = 6;
                i32(frame.sp + 0x344) = 0xD;
                i32(frame.sp + 0x338) = 6;
                i32(frame.sp + 0x334) = 0x4147B0;
                i32(frame.sp + 0x340) = v227;
                i32(frame.sp + 0x320) = 0x4147B0;
                i32(frame.sp + 0x328) = 0;
                i32(frame.sp + 0x33C) = 0;
                uint64_t v245 = u64(0x4A8098);
                int32_t v246 = i32(0x4A80A0);
                u64(frame.sp + 0x348) = u64(0x4A8090);
                u64(frame.sp + 0x350) = v245;
                i32(frame.sp + 0x358) = v246;
                call(f_003A5FD0, 0x2A494C, frame.sp + 0x380, 0, 0x14);
                i32(frame.sp + 0x380) = 0x414850 /* "imgtest.lyt" */;
                i32(frame.sp + 0x384) = frame.sp + 0x320;
                u64(frame.sp + 0x360) = u64(frame.sp + 0x380);
                u64(frame.sp + 0x368) = u64(frame.sp + 0x388);
                i32(frame.sp + 0x370) = i32(frame.sp + 0x390);
                call(f_00270C10, 0x2A4998, frame.sp + 0x360, -999, -999, 1);
            }
            call(f_001377C0, 0x2A49B0, 4, 0x4147E0 /* "fidelity" */, i32(0x4A80B8));
            Num r274 = f32(0x4A80B4);
            int32_t v276 = 1;
            if (!(0.01f < r274)) v276 = 0;
            i32(0x4A80B0) = v276;
            call(f_001378A8, 0x2A49F0, 4, 0x4147D0 /* "music_volume" */, r274);
            call(f_001376A8, 0x2A4A08, 4, 0x4147C0 /* "music_enabled" */, i32(0x4A80B0));
            call(f_001378A8, 0x2A4A20, 4, 0x4147F0 /* "spotter_volume" */, Num(f32(0x4A80BC)));
            call(f_001378A8, 0x2A4A38, 4, 0x414818 /* "tire_volume" */, Num(f32(0x4A80C4)));
            call(f_001378A8, 0x2A4A50, 4, 0x414828 /* "video_volume" */, Num(f32(0x4A80C8)));
            call(f_001377C0, 0x2A4A68, 4, 0x414838 /* "race_music_enabled" */, i32(0x4A80CC));
            call(f_00273890, 0x2A4A74, i32(frame.sp + 0x3C0), 2);
            return ret(call(f_002A4E48, 0x2A4A80, frame.sp + 0x100, 2));
        }
    }
}
DECOMP_PORT(002A4340, kDiffNoResult)

// MenuSettingsStaticInit2
static void decomp_002A4AB0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2A4AC4, 0x4A80A8);
    i32(0x4A8090) = 0;
    i32(0x4A8094) = 0x7B;
    i32(0x4A80A0) = 0;
    i32(0x4A8098) = 0;
    i32(0x4A809C) = 0;
    return ret(0x4A8090);
}
DECOMP_PORT(002A4AB0, 0)

// MenuDoSoundInOptions
static void decomp_002A4AF0(void) {
    Frame frame(0x20);
    i32(0x3D74B4) = 1;
    call(f_002A4340, 0x2A4B14, 0x414938 /* "opsound.lyt" */);
    i32(0x3D74B4) = 2;
    return ret(2);
}
DECOMP_PORT(002A4AF0, 0)

// MenuDoSoundInRace
static void decomp_002A4B30(void) {
    Frame frame(0x20);
    i32(0x3D74B4) = 0;
    call(f_002A4340, 0x2A4B50, 0x414928 /* "sound.lyt" */);
    i32(0x3D74B4) = 2;
    return ret(2);
}
DECOMP_PORT(002A4B30, kDiffNoResult)

// SoundMenuFadeIn
static void decomp_002A4B68(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2A4B78);
    return ret(1);
}
DECOMP_PORT(002A4B68, 0)

// SoundSettingsDefaults
static void decomp_002A4B88(void) {
    Frame frame(0x10);
    call(f_00136218, 0x2A4B98, 4);
    call(f_002A41F8, 0x2A4BA0);
    return ret(0);
}
DECOMP_PORT(002A4B88, 0)

// SoundSettingsPageWatchedChanged
static void decomp_002A4BB0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v38;
    int32_t v3 = (uint32_t)b < (uint32_t)7;
    if (v3 != 0) {
        v3 = 0x4149B0 /* "XL*" */;
        if (b == 0) return tail(frame, f_0023C010, Num(f32(i32(self + 0x18))));
        if (b == 1) return tail(frame, f_0023BFF0, i32(i32(self + 0x20)));
        if (b == 2) {
            int32_t v29 = i32(self + 0x24);
            int32_t v30 = call(f_0023C148, 0x2A4BF0);
            if (i32(v29) < v30) {
                v38 = i32(self + 0x24);
            } else {
                int32_t v35 = call(f_0023C148, 0x2A4C08);
                v38 = i32(self + 0x24);
                i32(v38) = v35 - 1;
            }
            call(f_0023C120, 0x2A4C1C, i32(v38));
            call(f_002393E0, 0x2A4C24);
            return tail(frame, f_002A4CE8, self);
        }
        if (b == 3) return tail(frame, f_0023CFF0, Num(f32(i32(self + 0x1C))));
        if (b == 4) {
            int32_t v14 = i32(self + 0x38);
            if (v14 != 0) {
                Num r18 = f32(i32(self + 0x2C));
                v3 = 1;
                if (!(r18 == f32(v14 + 4))) {
                    f32(v14 + 4) = r18;
                    i32(v14 + 0x64) = v3;
                    v3 = 1;
                }
                i32(v14 + 0x58) = 0;
                i32(v14 + 0x54) = v3;
                i32(v14 + 0x60) = 0;
                i32(v14 + 0x5C) = 0;
            }
        }
    }
    return ret(v3);
}
DECOMP_PORT(002A4BB0, 0)

// SoundMenuPlaySample
static void decomp_002A4CE8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v35;
    int32_t v7 = i32(self + 0x24);
    if (i32(v7) < 0) {
        v35 = i32(self + 0x28);
    } else {
        int32_t v9 = call(f_0023C148, 0x2A4D14);
        if (i32(v7) < v9) {
            int32_t v16 = call(f_0023C130, 0x2A4D30, i32(i32(self + 0x24)));
            int32_t v23 = call_at(i32(i32(v16) + 0xC), 0x2A4D44, v16);
            return tail(frame, f_003A778C, i32(self + 0x28), v23);
        }
        v35 = i32(self + 0x28);
    }
    i32(v35) = i32(0x4147B8);
    return ret(0x410000);
}
DECOMP_PORT(002A4CE8, 0)

// SoundSettingsPageOpen
static void decomp_002A4D90(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0028D640, 0x2A4DB0, self, 2, i32(self + 0x24), 4);
    call(f_0028D640, 0x2A4DC4, self, 0, i32(self + 0x18), 4);
    call(f_0028D640, 0x2A4DD8, self, 1, i32(self + 0x20), 4);
    call(f_0028D640, 0x2A4DEC, self, 3, i32(self + 0x1C), 4);
    call(f_0028D640, 0x2A4E00, self, 4, i32(self + 0x2C), 4);
    call(f_0028D640, 0x2A4E14, self, 5, i32(self + 0x30), 4);
    call(f_0028D640, 0x2A4E28, self, 6, i32(self + 0x34), 4);
    return tail(frame, f_002A4CE8, self);
}
DECOMP_PORT(002A4D90, 0)

// SoundSettingsPageDrawOnCanvas
static void decomp_002A4E40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4E40, 0)

// SoundSettingsPageDestroy
static void decomp_002A4E48(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x414948;
    int32_t v9 = i32(self + 0x38);
    if (v9 != 0) {
        call_at(i32(i32(v9 + 0x80) + 8), 0x2A4E84, v9, 3);
        i32(self + 0x38) = 0;
    }
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002A4E48, 0)

// SettingsMenuNothing
static void decomp_002A4EA8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4EA8, 0)

// MenuSettingsUnusedZero1
static void decomp_002A4EB0(void) {
    return ret(0);
}
DECOMP_PORT(002A4EB0, 0)

// MenuSettingsUnusedZero2
static void decomp_002A4EB8(void) {
    return ret(0);
}
DECOMP_PORT(002A4EB8, 0)

// MenuSettingsUnusedZero3
static void decomp_002A4EC0(void) {
    return ret(0);
}
DECOMP_PORT(002A4EC0, 0)

// MenuSettingsUnusedNothing2
static void decomp_002A4EC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4EC8, 0)

// MenuSettingsUnusedNothing3
static void decomp_002A4ED0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4ED0, 0)

// MenuSettingsUnusedNothing4
static void decomp_002A4ED8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4ED8, 0)

// MenuSettingsUnusedNothing5
static void decomp_002A4EE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4EE0, 0)

// MenuSettingsUnusedNothing6
static void decomp_002A4EE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4EE8, 0)

// MenuSettingsUnusedNothing7
static void decomp_002A4EF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4EF0, 0)

// MenuSettingsUnusedNothing8
static void decomp_002A4EF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4EF8, 0)

// MenuSettingsUnusedNothing9
static void decomp_002A4F00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4F00, 0)

// MenuSettingsUnusedNothing10
static void decomp_002A4F08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4F08, 0)

// MenuSettingsUnusedNothing11
static void decomp_002A4F10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4F10, 0)

// MenuSettingsUnusedNothing12
static void decomp_002A4F18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4F18, 0)

// MenuSettingsUnusedNothing13
static void decomp_002A4F20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4F20, 0)

// MenuSettingsUnusedNothing14
static void decomp_002A4F28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4F28, 0)

// MenuSettingsUnusedNothing15
static void decomp_002A4F30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4F30, 0)

// PageDestroy4
static void decomp_002A4F38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002A4F38, 0)

// MenuSettingsUnusedNothing16
// SoundMenuNothing
static void decomp_002A4F60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4F60, 0)

// MenuSettingsUnusedRedraw1
// SoundPageRedraw
static void decomp_002A4F68(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002A4F68, 0)

// MenuSettingsUnusedNothing17
// SoundPageNothing1
static void decomp_002A4F70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4F70, 0)

// SoundPageNothing2
static void decomp_002A4F78(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A4F78, kDiffNoResult)

// MenuDoCarForPlayer
static void decomp_002A4F80(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_002C9930, 0x2A4F98, 0);
    return tail(frame, f_002A59E0, 4, v7, self, 0);
}
DECOMP_PORT(002A4F80, 0)

// CarMenuRestoreIndex
static void decomp_002A4FB8(void) {
    return tail(f_00271808, i32(0x3D74D8));
}
DECOMP_PORT(002A4FB8, 0)
