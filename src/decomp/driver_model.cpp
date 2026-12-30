// The driver's body: which parts it is made of and how it leans, looks and steers.
// The body is placed by named helpers of its model (driver01.mod): butt, neck, wheel, Lhand, Rhand, lshoulder, rshoulder.
// Files: driver01.mod.
// Names it looks up (settings, widgets, parts): butt, wheel, Lhand, Rhand, hand, neck, lshoulder, rshoulder.
// Memory it takes, bytes: "drivrmod" 208, "SoundManager" 1420.
// State: 0x3D21B8, 0x496558, 0x3D21BC, 0x496548, 0x496540, 0x496544.
// Called by: race_session, town, tyres, race_frame, sound, flyover.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/sound.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_001E3150(void), f_001E3168(void), f_001E6AC0(void), f_001E6C10(void);
void f_00205A58(void), f_00205BD8(void), f_00205EA0(void), f_00205EE8(void), f_00206738(void), f_002068C0(void), f_00206908(void);
void f_002069C8(void), f_00206B60(void), f_00206C98(void), f_0020C800(void), f_0020CD88(void), f_0020D110(void), f_0020D118(void);
void f_00234470(void), f_002356B0(void), f_00239688(void), f_00239A10(void), f_0023AF50(void), f_0023B360(void), f_0023B398(void);
void f_0023B3A0(void), f_0023B440(void), f_0023B718(void), f_0023B828(void), f_0023C110(void), f_0023C130(void), f_0023D0A8(void);
void f_0023D0E8(void), f_00331DF0(void), f_00331E48(void), f_0034B968(void), f_0034BDA8(void), f_0034CE78(void), f_0039BB28(void);
void f_0039BD68(void), f_0039C628(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// DriverModelMakeSeated
static void decomp_00234470(void) {
    Frame frame(0x880);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v31;
    i32(0x496558) = self;
    if (call(f_00206B60, 0x2344C0, b, 0x409C98 /* "butt" */) != 0) {
        int32_t v34 = call(f_0012E870, 0x2344EC, 0xD0, 0x409CC0 /* "drivrmod" */);
        i32(frame.sp + 0x798) = v34;
        i32(frame.sp + 0x7B4) = v34 + 0x58;
        i32(frame.sp + 0x7D4) = v34 + 0x94;
        call(f_003A5FD0, 0x234518, v34, 0, 0xD0);
        i32(v34 + 4) = 1;
        int32_t v53 = call(f_00205BD8, 0x234538, b, 0x409CD0 /* "wheel" */, -1);
        i32(v34 + 0x1C) = v53;
        i32(v34 + 0x20) = call(f_00206C98, 0x234554, v53, 0x409CD8 /* "Lhand" */, -1);
        i32(v34 + 0x24) = call(f_00206C98, 0x23456C, i32(v34 + 0x1C), 0x409CE0 /* "Rhand" */, -1);
        i32(v34 + 0x28) = call(f_00205BD8, 0x234584, b, 0x409CE8 /* "hand" */, -1);
        int32_t v80 = call(f_0034CE78, 0x234594, 0x409CF0 /* "driver01.mod" */);
        i32(v34 + 8) = v80;
        i32(v34 + 0xC) = call(f_0020D118, 0x2345A0, v80);
        call(f_00206908, 0x2345B0, frame.sp, i32(v34 + 0x20));
        i32(frame.sp + 0x79C) = frame.sp + 0x20;
        int32_t v93 = i32(v34 + 0x24);
        u64(frame.sp + 0x10) = u64(frame.sp);
        i32(frame.sp + 0x18) = i32(frame.sp + 8);
        call(f_00206908, 0x2345DC, frame.sp + 0x20, v93);
        i32(frame.sp + 0x7A0) = frame.sp + 0xA4;
        i32(frame.sp + 0x7A8) = frame.sp + 0xB8;
        i32(frame.sp + 0x7AC) = frame.sp + 0xCC;
        i32(frame.sp + 0x7B0) = frame.sp + 0xE0;
        i32(frame.sp + 0x7BC) = frame.sp + 0xF4;
        i32(frame.sp + 0x7C8) = frame.sp + 0x108;
        i32(frame.sp + 0x7D8) = frame.sp + 0x120;
        i32(frame.sp + 0x7B8) = frame.sp + 0x1C0;
        i32(frame.sp + 0x7C0) = frame.sp + 0x1CC;
        i32(frame.sp + 0x7C4) = frame.sp + 0x1D8;
        i32(frame.sp + 0x7CC) = frame.sp + 0x1E4;
        i32(frame.sp + 0x7D0) = frame.sp + 0x1F0;
        i32(frame.sp + 0x7A4) = frame.sp + 0x180;
        u64(frame.sp + 0x30) = u64(frame.sp + 0x20);
        i32(frame.sp + 0x38) = i32(frame.sp + 0x28);
        i32(frame.sp + 0x790) = 0x20;
        call(f_0020CD88, 0x23467C, i32(v34 + 0xC), frame.sp + 0x80, frame.sp + 0x790);
        int32_t v126 = call(f_00205A58, 0x23468C, b, 0x409C98 /* "butt" */, frame.sp + 0x794);
        int32_t v130 = i32(frame.sp + 0x794);
        if (v126 == 0) {
            call(f_00331DF0, 0x2346A4, 0x409D00 /* "drivmod: can't get butt helper from %s" */, self);
            v130 = i32(frame.sp + 0x794);
        }
        int32_t v138 = i32(v130 + 0x2C);
        u64(v34 + 0x10) = u64(v130 + 0x24);
        i32(v34 + 0x18) = v138;
        Num r143 = call_f(f_0039C628, 0x2346CC, Num(f32(v130 + 0x14)), Num(f32(v130 + 0x10)));
        Num r144 = f32(v34 + 0x10);
        Num r145 = f32(frame.sp + 0xA4);
        f32(v34 + 0x30) = r143;
        Num r147 = f32(frame.sp + 0xA8);
        Num r148 = f32(frame.sp + 0xAC);
        u64(frame.sp + 0x40) = u64(frame.sp + 0x22C);
        i32(frame.sp + 0x48) = i32(frame.sp + 0x234);
        f32(v34 + 0x10) = r144 - r145;
        u64(frame.sp + 0x60) = u64(frame.sp + 0x184);
        i32(frame.sp + 0x68) = i32(frame.sp + 0x18C);
        Num r156 = f32(v34 + 0x18);
        Num r157 = f32(v34 + 0x14) - r147;
        u64(frame.sp + 0x50) = u64(frame.sp + 0x264);
        i32(frame.sp + 0x58) = i32(frame.sp + 0x26C);
        Num r160 = r156 - r148;
        u64(frame.sp + 0x70) = u64(frame.sp + 0x1BC);
        i32(frame.sp + 0x78) = i32(frame.sp + 0x1C4);
        f32(v34 + 0x14) = r157;
        f32(v34 + 0x18) = r160;
        Num r163 = f32(v34 + 0x10);
        f32(frame.sp + 0x40) = f32(frame.sp + 0x40) + r163;
        f32(frame.sp + 0x60) = f32(frame.sp + 0x60) + r163;
        f32(frame.sp + 0x64) = f32(frame.sp + 0x64) + r157;
        f32(frame.sp + 0x68) = f32(frame.sp + 0x68) + r160;
        f32(frame.sp + 0x44) = f32(frame.sp + 0x44) + r157;
        f32(frame.sp + 0x48) = f32(frame.sp + 0x48) + r160;
        f32(frame.sp + 0x50) = f32(frame.sp + 0x50) + r163;
        f32(frame.sp + 0x54) = f32(frame.sp + 0x54) + r157;
        f32(frame.sp + 0x58) = f32(frame.sp + 0x58) + r160;
        f32(frame.sp + 0x70) = f32(frame.sp + 0x70) + r163;
        f32(frame.sp + 0x74) = f32(frame.sp + 0x74) + r157;
        f32(frame.sp + 0x78) = f32(frame.sp + 0x78) + r160;
        u64(frame.sp + 0x10) = u64(frame.sp + 0x29C);
        i32(frame.sp + 0x18) = i32(frame.sp + 0x2A4);
        Num r195 = f32(frame.sp + 0x10);
        Num r196 = f32(frame.sp + 0x14);
        Num r197 = f32(frame.sp + 0x18);
        f32(frame.sp + 0x780) = r195 + (f32(frame.sp + 0x50) - r195) * 0.5f;
        f32(frame.sp + 0x784) = r196 + (f32(frame.sp + 0x54) - r196) * 0.5f;
        f32(frame.sp + 0x788) = r197 + (f32(frame.sp + 0x58) - r197) * 0.5f;
        u64(frame.sp + 0x10) = u64(frame.sp + 0x780);
        i32(frame.sp + 0x18) = i32(frame.sp + 0x788);
        u64(frame.sp + 0x30) = u64(frame.sp + 0x1F4);
        i32(frame.sp + 0x38) = i32(frame.sp + 0x1FC);
        Num r214 = f32(frame.sp + 0x30);
        Num r215 = f32(frame.sp + 0x34);
        Num r216 = f32(frame.sp + 0x38);
        f32(frame.sp + 0x780) = r214 + (f32(frame.sp + 0x70) - r214) * 0.5f;
        f32(frame.sp + 0x784) = r215 + (f32(frame.sp + 0x74) - r215) * 0.5f;
        f32(frame.sp + 0x788) = r216 + (f32(frame.sp + 0x78) - r216) * 0.5f;
        u64(frame.sp + 0x30) = u64(frame.sp + 0x780);
        i32(frame.sp + 0x38) = i32(frame.sp + 0x788);
        Num r234 = f32(frame.sp + 0x44);
        Num r236 = f32(frame.sp + 0x48);
        f32(frame.sp + 0x80) = f32(frame.sp + 0x40) * 0.5f + f32(frame.sp + 0x60) * 0.5f;
        Num r240 = f32(frame.sp + 0x64);
        Num r241 = f32(frame.sp + 0x68);
        f32(v34 + 0x34) = 1.0f;
        f32(v34 + 0x54) = 1.0f;
        i32(v34 + 0x38) = 0;
        i32(v34 + 0x3C) = 0;
        i32(v34 + 0x40) = 0;
        f32(v34 + 0x44) = 1.0f;
        i32(v34 + 0x48) = 0;
        i32(v34 + 0x4C) = 0;
        i32(v34 + 0x50) = 0;
        i32(v34 + 0x58) = 0;
        f32(frame.sp + 0x88) = r236 * 0.5f + r241 * 0.5f;
        int32_t v247 = i32(frame.sp + 0x7B4);
        f32(frame.sp + 0x84) = r234 * 0.5f + r240 * 0.5f - 1.27f;
        i32(v247 + 8) = 0;
        i32(v247 + 4) = 0;
        if (frame.sp + 0x90 != v34 + 0x10) {
            Num r269 = f32(v34 + 0x18);
            Num r270 = f32(v34 + 0x10);
            Num r271 = f32(v34 + 0x14);
            Num r278 = f32(v34 + 0x38);
            Num r279 = f32(v34 + 0x50);
            Num r280 = f32(v34 + 0x44);
            Num r284 = f32(v34 + 0x3C);
            Num r285 = f32(v34 + 0x48);
            Num r286 = f32(v34 + 0x54);
            f32(frame.sp + 0x90) = r270 * f32(v34 + 0x34) + r271 * f32(v34 + 0x40) + r269 * f32(v34 + 0x4C);
            f32(frame.sp + 0x94) = r270 * r278 + r271 * r280 + r269 * r279;
            f32(frame.sp + 0x98) = r270 * r284 + r271 * r285 + r269 * r286;
        } else {
            Num r248 = f32(frame.sp + 0x94);
            Num r249 = f32(frame.sp + 0x98);
            Num r250 = f32(v34 + 0x10);
            Num r257 = f32(v34 + 0x38);
            Num r258 = f32(v34 + 0x50);
            Num r259 = f32(v34 + 0x44);
            Num r263 = f32(v34 + 0x3C);
            Num r264 = f32(v34 + 0x48);
            Num r265 = f32(v34 + 0x54);
            f32(frame.sp + 0x90) = r250 * f32(v34 + 0x34) + r248 * f32(v34 + 0x40) + r249 * f32(v34 + 0x4C);
            f32(frame.sp + 0x94) = r250 * r257 + r248 * r259 + r249 * r258;
            f32(frame.sp + 0x98) = r250 * r263 + r248 * r264 + r249 * r265;
        }
        Num r294 = f32(frame.sp + 0x94);
        Num r296 = f32(frame.sp + 0x98);
        f32(v34 + 0x58) = f32(v34 + 0x58) + f32(frame.sp + 0x90);
        f32(v34 + 0x5C) = f32(v34 + 0x5C) + r294;
        f32(v34 + 0x60) = f32(v34 + 0x60) + r296;
        int32_t v301 = i32(frame.sp + 0x798);
        u64(v301 + 0x94) = u64(v301 + 0x34);
        u64(v301 + 0x9C) = u64(v301 + 0x3C);
        u64(v301 + 0xA4) = u64(v301 + 0x44);
        u64(v301 + 0xAC) = u64(v301 + 0x4C);
        u64(v301 + 0xB4) = u64(v301 + 0x54);
        u64(v301 + 0xBC) = u64(v301 + 0x5C);
        call(f_002069C8, 0x234AEC, v34 + 0x64, i32(v34 + 0x1C));
        int32_t v315 = 0x409D28;
        u64(frame.sp + 0x90) = u64(frame.sp + 0x40);
        i32(frame.sp + 0x98) = i32(frame.sp + 0x48);
        int32_t v318 = i32(frame.sp + 0x7D8);
        f32(frame.sp + 0x9C) = 1.0f;
        f32(frame.sp + 0xA0) = 1.0f;
        u64(frame.sp + 0xA4) = u64(frame.sp + 0x50);
        i32(frame.sp + 0xAC) = i32(frame.sp + 0x58);
        int32_t v322 = i32(frame.sp + 0x7A0);
        f32(v322 + 0x10) = 1.0f;
        f32(v322 + 0xC) = 1.0f;
        u64(frame.sp + 0xB8) = u64(frame.sp + 0x10);
        i32(frame.sp + 0xC0) = i32(frame.sp + 0x18);
        int32_t v325 = i32(frame.sp + 0x7A8);
        f32(v325 + 0x10) = 1.0f;
        f32(v325 + 0xC) = 1.0f;
        u64(frame.sp + 0xCC) = u64(frame.sp + 0x60);
        i32(frame.sp + 0xD4) = i32(frame.sp + 0x68);
        int32_t v328 = i32(frame.sp + 0x7AC);
        f32(v328 + 0x10) = 1.0f;
        f32(v328 + 0xC) = 1.0f;
        u64(frame.sp + 0xE0) = u64(frame.sp + 0x70);
        i32(frame.sp + 0xE8) = i32(frame.sp + 0x78);
        int32_t v331 = i32(frame.sp + 0x7B0);
        f32(v331 + 0x10) = 1.0f;
        f32(v331 + 0xC) = 1.0f;
        u64(frame.sp + 0xF4) = u64(frame.sp + 0x30);
        i32(frame.sp + 0xFC) = i32(frame.sp + 0x38);
        int32_t v334 = i32(frame.sp + 0x7BC);
        f32(v334 + 0x10) = 1.0f;
        f32(v334 + 0xC) = 1.0f;
        u64(frame.sp + 0x108) = u64(frame.sp + 0x80);
        i32(frame.sp + 0x110) = i32(frame.sp + 0x88);
        int32_t v337 = i32(frame.sp + 0x7C8);
        f32(v337 + 0x10) = 1.0f;
        f32(v337 + 0xC) = 1.0f;
        for (;;) {
            uint64_t v346 = u64(v315 + 8);
            uint64_t v347 = u64(v315 + 0x10);
            uint64_t v348 = u64(v315 + 0x18);
            u64(v318) = u64(v315);
            u64(v318 + 8) = v346;
            u64(v318 + 0x10) = v347;
            u64(v318 + 0x18) = v348;
            v315 += 0x20;
            v318 += 0x20;
            if (v315 == 0x409D88 /* "neck" */) {
                call(f_003A5FD0, 0x234CA8, i32(frame.sp + 0x7B8), 0, 0xC);
                i32(frame.sp + 0x1C4) = i32(frame.sp + 0x7D4);
                call(f_003A5FD0, 0x234CC0, i32(frame.sp + 0x7C0), 0, 0xC);
                i32(frame.sp + 0x1CC) = 2;
                i32(frame.sp + 0x1D0) = v34 + 0x64;
                i32(frame.sp + 0x1D4) = frame.sp;
                call(f_003A5FD0, 0x234CE0, i32(frame.sp + 0x7C4), 0, 0xC);
                i32(frame.sp + 0x1D8) = 3;
                i32(frame.sp + 0x1DC) = i32(frame.sp + 0x7D4);
                call(f_003A5FD0, 0x234D00, i32(frame.sp + 0x7CC), 0, 0xC);
                i32(frame.sp + 0x1EC) = i32(frame.sp + 0x79C);
                i32(frame.sp + 0x1E8) = v34 + 0x64;
                i32(frame.sp + 0x1E4) = 5;
                call(f_003A5FD0, 0x234D24, i32(frame.sp + 0x7D0), 0, 0xC);
                i32(frame.sp + 0x1F4) = v34 + 0x34;
                i32(frame.sp + 0x1F0) = 6;
                u64(frame.sp + 0x180) = u64(frame.sp + 0x1C0);
                u64(frame.sp + 0x188) = u64(frame.sp + 0x1C8);
                u64(frame.sp + 0x190) = u64(frame.sp + 0x1D0);
                u64(frame.sp + 0x198) = u64(frame.sp + 0x1D8);
                u64(frame.sp + 0x1A0) = u64(frame.sp + 0x1E0);
                u64(frame.sp + 0x1A8) = u64(frame.sp + 0x1E8);
                u64(frame.sp + 0x1B0) = u64(frame.sp + 0x1F0);
                i32(frame.sp + 0x1B8) = i32(frame.sp + 0x1F8);
                int32_t v396 = call(f_001E6C10, 0x234DB8, 7, 6, 5);
                call(f_001E3168, 0x234DDC, v396, 7, frame.sp + 0x90, 6, i32(frame.sp + 0x7D8), 5, i32(frame.sp + 0x7A4));
                i32(v34 + 0xC4) = 0;
                v31 = v34;
                i32(v34) = v396;
                Num r410 = f32(v34 + 0xC4);
                f32(v34 + 0xC8) = r410;
                f32(v34 + 0xCC) = r410;
                break;
            }
        }
    } else {
        call(f_00331E48, 0x2344D8, 0x409CA0 /* "drivmod: %s has no butt!" */, self);
        v31 = 0;
    }
    return ret(v31);
}
DECOMP_PORT(00234470, 0)

// DriverModelMakeByNeck
static void decomp_00234E28(void) {
    Frame frame(0x850);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v28;
    int32_t v104;
    int32_t v150;
    i32(0x496558) = self;
    if (call(f_00206B60, 0x234E78, b, 0x409C98 /* "butt" */) == 0) {
        if (call(f_00206B60, 0x234EA4, b, 0x409D88 /* "neck" */) != 0) {
            int32_t v41 = call(f_0012E870, 0x234EC0, 0xD0, 0x409CC0 /* "drivrmod" */);
            i32(frame.sp + 0x77C) = v41;
            call(f_003A5FD0, 0x234ED8, v41, 0, 0xD0);
            int32_t v55 = call(f_00205BD8, 0x234EEC, b, 0x409CD0 /* "wheel" */, -1);
            i32(v41 + 0x1C) = v55;
            i32(v41 + 0x20) = call(f_00206C98, 0x234F04, v55, 0x409CD8 /* "Lhand" */, -1);
            i32(v41 + 0x24) = call(f_00206C98, 0x234F1C, i32(v41 + 0x1C), 0x409CE0 /* "Rhand" */, -1);
            i32(v41 + 0x28) = call(f_00205BD8, 0x234F34, b, 0x409CE8 /* "hand" */, -1);
            int32_t v81 = call(f_0034CE78, 0x234F44, 0x409CF0 /* "driver01.mod" */);
            i32(v41 + 8) = v81;
            i32(v41 + 0xC) = call(f_0020D118, 0x234F50, v81);
            if (call(f_00205A58, 0x234F6C, b, 0x409D90 /* "lshoulder" */, frame.sp + 0x770) != 0) {
                v104 = i32(frame.sp + 0x770) + 0x24;
            } else {
                call(f_00331E48, 0x234F88, 0x409C70 /* "drivmod: can't find helper %s in %s" */, 0x409D90 /* "lshoulder" */, i32(0x496558));
                v104 = 0x496540;
            }
            int32_t v106 = i32(v41 + 0x20);
            int32_t v109 = i32(v104 + 8);
            u64(frame.sp) = u64(v104);
            i32(frame.sp + 8) = v109;
            call(f_00206908, 0x234FBC, frame.sp + 0x10, v106);
            f32(frame.sp + 0x24) = f32(frame.sp + 0x14) * 0.5f + f32(frame.sp + 4) * 0.5f - 0.2032f;
            f32(frame.sp + 0x28) = f32(frame.sp + 0x18) * 0.5f + f32(frame.sp + 8) * 0.5f;
            f32(frame.sp + 0x20) = f32(frame.sp + 0x10) * 0.5f + f32(frame.sp) * 0.5f;
            if (call(f_00205A58, 0x235034, b, 0x409DA0 /* "rshoulder" */, frame.sp + 0x774) != 0) {
                v150 = i32(frame.sp + 0x774) + 0x24;
            } else {
                call(f_00331E48, 0x235050, 0x409C70 /* "drivmod: can't find helper %s in %s" */, 0x409DA0 /* "rshoulder" */, i32(0x496558));
                v150 = 0x496540;
            }
            int32_t v152 = i32(v41 + 0x24);
            int32_t v155 = i32(v150 + 8);
            u64(frame.sp + 0x30) = u64(v150);
            i32(frame.sp + 0x38) = v155;
            call(f_00206908, 0x235088, frame.sp + 0x40, v152);
            Num r170 = f32(frame.sp + 0x34) * 0.5f;
            Num r179 = f32(frame.sp + 0x30) * 0.5f;
            Num r181 = f32(frame.sp + 0x38) * 0.5f;
            i32(frame.sp + 0x7A0) = frame.sp + 0xAC;
            i32(frame.sp + 0x784) = frame.sp + 0xC0;
            i32(frame.sp + 0x788) = frame.sp + 0xD4;
            i32(frame.sp + 0x79C) = frame.sp + 0x178;
            i32(frame.sp + 0x78C) = frame.sp + 0xE8;
            i32(frame.sp + 0x790) = frame.sp + 0x100;
            i32(frame.sp + 0x794) = frame.sp + 0x160;
            i32(frame.sp + 0x798) = frame.sp + 0x16C;
            i32(frame.sp + 0x7A4) = frame.sp + 0x184;
            i32(frame.sp + 0x778) = 0x20;
            f32(frame.sp + 0x68) = f32(frame.sp + 8) * 0.5f + r181;
            f32(frame.sp + 0x54) = f32(frame.sp + 0x44) * 0.5f + r170 - 0.2032f;
            f32(frame.sp + 0x60) = f32(frame.sp) * 0.5f + r179;
            f32(frame.sp + 0x64) = f32(frame.sp + 4) * 0.5f + r170 - 1.27f;
            f32(frame.sp + 0x50) = f32(frame.sp + 0x40) * 0.5f + r179;
            f32(frame.sp + 0x58) = f32(frame.sp + 0x48) * 0.5f + r181;
            i32(frame.sp + 0x780) = frame.sp + 0x190;
            call(f_0020CD88, 0x2351AC, i32(v41 + 0xC), frame.sp + 0x70, frame.sp + 0x778);
            Num r220 = f32(frame.sp + 0x178);
            Num r222 = f32(frame.sp + 0x34);
            Num r223 = f32(frame.sp + 0x17C);
            Num r224 = f32(frame.sp + 0x38);
            f32(v41 + 0x10) = f32(frame.sp + 0x30) - f32(frame.sp + 0x174);
            f32(v41 + 0x14) = r222 - r220;
            f32(v41 + 0x18) = r224 - r223;
            f32(v41 + 0x34) = 1.0f;
            f32(v41 + 0x14) = f32(v41 + 0x14) + 0.0762f;
            f32(v41 + 0x54) = 1.0f;
            i32(v41 + 0x38) = 0;
            i32(v41 + 0x3C) = 0;
            i32(v41 + 0x40) = 0;
            f32(v41 + 0x44) = 1.0f;
            i32(v41 + 0x48) = 0;
            i32(v41 + 0x4C) = 0;
            i32(v41 + 0x50) = 0;
            i32(v41 + 0x58) = 0;
            i32(v41 + 0x60) = 0;
            i32(v41 + 0x5C) = 0;
            if (frame.sp + 0x70 != v41 + 0x10) {
                Num r255 = f32(v41 + 0x18);
                Num r256 = f32(v41 + 0x10);
                Num r257 = f32(v41 + 0x14);
                Num r264 = f32(v41 + 0x38);
                Num r265 = f32(v41 + 0x50);
                Num r266 = f32(v41 + 0x44);
                Num r270 = f32(v41 + 0x3C);
                Num r271 = f32(v41 + 0x48);
                Num r272 = f32(v41 + 0x54);
                f32(frame.sp + 0x70) = r256 * f32(v41 + 0x34) + r257 * f32(v41 + 0x40) + r255 * f32(v41 + 0x4C);
                f32(frame.sp + 0x74) = r256 * r264 + r257 * r266 + r255 * r265;
                f32(frame.sp + 0x78) = r256 * r270 + r257 * r271 + r255 * r272;
            } else {
                Num r234 = f32(frame.sp + 0x74);
                Num r235 = f32(frame.sp + 0x78);
                Num r236 = f32(v41 + 0x10);
                Num r243 = f32(v41 + 0x38);
                Num r244 = f32(v41 + 0x50);
                Num r245 = f32(v41 + 0x44);
                Num r249 = f32(v41 + 0x3C);
                Num r250 = f32(v41 + 0x48);
                Num r251 = f32(v41 + 0x54);
                f32(frame.sp + 0x70) = r236 * f32(v41 + 0x34) + r234 * f32(v41 + 0x40) + r235 * f32(v41 + 0x4C);
                f32(frame.sp + 0x74) = r236 * r243 + r234 * r245 + r235 * r244;
                f32(frame.sp + 0x78) = r236 * r249 + r234 * r250 + r235 * r251;
            }
            Num r280 = f32(frame.sp + 0x74);
            Num r282 = f32(frame.sp + 0x78);
            f32(v41 + 0x58) = f32(v41 + 0x58) + f32(frame.sp + 0x70);
            f32(v41 + 0x5C) = f32(v41 + 0x5C) + r280;
            f32(v41 + 0x60) = f32(v41 + 0x60) + r282;
            int32_t v287 = i32(frame.sp + 0x77C);
            u64(v287 + 0x94) = u64(v287 + 0x34);
            u64(v287 + 0x9C) = u64(v287 + 0x3C);
            u64(v287 + 0xA4) = u64(v287 + 0x44);
            u64(v287 + 0xAC) = u64(v287 + 0x4C);
            u64(v287 + 0xB4) = u64(v287 + 0x54);
            u64(v287 + 0xBC) = u64(v287 + 0x5C);
            call(f_002069C8, 0x23539C, v41 + 0x64, i32(v41 + 0x1C));
            u64(frame.sp + 0x70) = u64(frame.sp);
            i32(frame.sp + 0x78) = i32(frame.sp + 8);
            int32_t v303 = 0x409D28;
            int32_t v304 = i32(frame.sp + 0x790);
            f32(frame.sp + 0x7C) = 1.0f;
            f32(frame.sp + 0x80) = 1.0f;
            u64(frame.sp + 0x84) = u64(frame.sp + 0x20);
            i32(frame.sp + 0x8C) = i32(frame.sp + 0x28);
            f32(frame.sp + 0x94) = 1.0f;
            f32(frame.sp + 0x90) = 1.0f;
            u64(frame.sp + 0x98) = u64(frame.sp + 0x10);
            i32(frame.sp + 0xA0) = i32(frame.sp + 0x18);
            f32(frame.sp + 0xA8) = 1.0f;
            f32(frame.sp + 0xA4) = 1.0f;
            u64(frame.sp + 0xAC) = u64(frame.sp + 0x30);
            i32(frame.sp + 0xB4) = i32(frame.sp + 0x38);
            int32_t v312 = i32(frame.sp + 0x7A0);
            f32(v312 + 0x10) = 1.0f;
            f32(v312 + 0xC) = 1.0f;
            u64(frame.sp + 0xC0) = u64(frame.sp + 0x50);
            i32(frame.sp + 0xC8) = i32(frame.sp + 0x58);
            int32_t v315 = i32(frame.sp + 0x784);
            f32(v315 + 0x10) = 1.0f;
            f32(v315 + 0xC) = 1.0f;
            u64(frame.sp + 0xD4) = u64(frame.sp + 0x40);
            i32(frame.sp + 0xDC) = i32(frame.sp + 0x48);
            int32_t v318 = i32(frame.sp + 0x788);
            f32(v318 + 0x10) = 1.0f;
            f32(v318 + 0xC) = 1.0f;
            u64(frame.sp + 0xE8) = u64(frame.sp + 0x60);
            i32(frame.sp + 0xF0) = i32(frame.sp + 0x68);
            int32_t v321 = i32(frame.sp + 0x78C);
            f32(v321 + 0x10) = 1.0f;
            f32(v321 + 0xC) = 1.0f;
            for (;;) {
                uint64_t v330 = u64(v303 + 8);
                uint64_t v331 = u64(v303 + 0x10);
                uint64_t v332 = u64(v303 + 0x18);
                u64(v304) = u64(v303);
                u64(v304 + 8) = v330;
                u64(v304 + 0x10) = v331;
                u64(v304 + 0x18) = v332;
                v303 += 0x20;
                v304 += 0x20;
                if (v303 == 0x409D88 /* "neck" */) {
                    call(f_003A5FD0, 0x235550, i32(frame.sp + 0x794), 0, 0xC);
                    i32(frame.sp + 0x164) = v41 + 0x94;
                    call(f_003A5FD0, 0x235564, i32(frame.sp + 0x798), 0, 0xC);
                    i32(frame.sp + 0x16C) = 2;
                    i32(frame.sp + 0x170) = v41 + 0x64;
                    call(f_003A5FD0, 0x235580, i32(frame.sp + 0x79C), 0, 0xC);
                    i32(frame.sp + 0x17C) = v41 + 0x94;
                    i32(frame.sp + 0x178) = 3;
                    call(f_003A5FD0, 0x23559C, i32(frame.sp + 0x7A4), 0, 0xC);
                    i32(frame.sp + 0x188) = v41 + 0x64;
                    i32(frame.sp + 0x184) = 5;
                    call(f_003A5FD0, 0x2355B8, i32(frame.sp + 0x780), 0, 0xC);
                    i32(frame.sp + 0x194) = v41 + 0x34;
                    i32(frame.sp + 0x190) = 6;
                    int32_t v369 = call(f_001E6C10, 0x2355D4, 7, 6, 5);
                    call(f_001E3168, 0x2355F8, v369, 7, frame.sp + 0x70, 6, i32(frame.sp + 0x790), 5, i32(frame.sp + 0x794));
                    i32(v41 + 0xC4) = 0;
                    v28 = v41;
                    i32(v41) = v369;
                    Num r383 = f32(v41 + 0xC4);
                    f32(v41 + 0xC8) = r383;
                    f32(v41 + 0xCC) = r383;
                    break;
                }
            }
        } else {
            v28 = 0;
        }
    } else {
        v28 = call(f_00234470, 0x234E8C, self, b);
    }
    return ret(v28);
}
DECOMP_PORT(00234E28, 0)

// DriverModelFree
static void decomp_00235640(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    // reads register 2 on entry: v44
    if (self == 0) return;
    call(f_00205EA0, 0x23565C, i32(self + 0x1C));
    call(f_00205EA0, 0x235664, i32(self + 0x20));
    call(f_00205EA0, 0x23566C, i32(self + 0x24));
    call(f_00205EA0, 0x235674, i32(self + 0x28));
    call(f_001E3150, 0x23567C, i32(self));
    call(f_0020D110, 0x235684);
    call(f_0034B968, 0x23568C, i32(self + 8));
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00235640, kDiffNoResult)

// DriverModelMovePoints
static void decomp_002356B0(void) {
    Frame frame(0x190);
    int32_t v33 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    Num r133;
    Num r135;
    Num r137;
    Num r139;
    int32_t v176;
    int32_t v16 = 0;
    i32(frame.sp + 0xA0) = c;
    if (d > 0) {
        v33 = i32(frame.sp + 0xA0);
        for (;;) {
            Num r38 = f32(f + 0x28);
            int32_t v39 = v33 + v16 * 0xC;
            Num r41 = f32(f + 0x2C);
            Num r42 = f32(f);
            Num r44 = f32(f + 4);
            Num r45 = f32(f + 8);
            int32_t v47 = i32(v39);
            Num r51 = f32(f + 0xC);
            Num r52 = f32(f + 0x10);
            Num r53 = f32(f + 0x14);
            Num r54 = f32(f + 0x18);
            int32_t v55 = i32(v39 + 4) * 0xC + b;
            Num r56 = f32(f + 0x1C);
            Num r61 = f32(f + 0x20);
            Num r65 = f32(v55) - f32(f + 0x24);
            int32_t v66 = v47 * 0x38 + e;
            f32(frame.sp) = r65;
            int32_t v67 = v47 * 0x30 + self;
            Num r69 = f32(v55 + 4) - r38;
            f32(frame.sp + 4) = r69;
            Num r71 = f32(v55 + 8) - r41;
            Num r74 = r65 * r54 + r69 * r56 + r71 * r61;
            Num r77 = r65 * r42 + r69 * r44 + r71 * r45;
            Num r80 = r65 * r51 + r69 * r52 + r71 * r53;
            f32(frame.sp) = r77;
            f32(frame.sp + 4) = r80;
            f32(frame.sp + 8) = r74;
            int32_t v82 = i32(frame.sp + 8);
            u64(v67 + 0x24) = u64(frame.sp);
            i32(v67 + 0x2C) = v82;
            int32_t v83 = i32(v39 + 8);
            if (v83 < 0) {
                uint64_t v314 = u64(v66 + 8);
                uint64_t v315 = u64(v66 + 0x10);
                uint64_t v316 = u64(v66 + 0x18);
                u64(v67) = u64(v66);
                u64(v67 + 8) = v314;
                u64(v67 + 0x10) = v315;
                u64(v67 + 0x18) = v316;
                i32(v67 + 0x20) = i32(v66 + 0x20);
                ++v16;
            } else {
                Num r88 = f32(f + 0x28);
                Num r89 = f32(f + 0x2C);
                Num r90 = f32(f);
                int32_t v91 = v83 * 0xC + b;
                Num r92 = f32(f + 4);
                Num r94 = f32(f + 8);
                Num r95 = f32(v91) - f32(f + 0x24);
                Num r96 = f32(f + 0xC);
                Num r97 = f32(f + 0x10);
                f32(frame.sp + 0x10) = r95;
                Num r102 = f32(f + 0x14);
                Num r103 = f32(v91 + 4) - r88;
                Num r104 = f32(f + 0x18);
                Num r105 = f32(f + 0x20);
                Num r106 = f32(f + 0x1C);
                f32(frame.sp + 0x14) = r103;
                Num r108 = f32(v91 + 8) - r89;
                Num r111 = r95 * r104 + r103 * r106 + r108 * r105;
                Num r114 = r95 * r90 + r103 * r92 + r108 * r94;
                Num r117 = r95 * r96 + r103 * r97 + r108 * r102;
                Num r118 = r114 - r77;
                Num r119 = r117 - r80;
                f32(frame.sp + 0x14) = r117;
                Num r120 = r111 - r74;
                f32(frame.sp + 0x10) = r114;
                f32(frame.sp + 0x18) = r111;
                Num r124 = sqrt(r118 * r118 + r119 * r119 + r120 * r120);
                f32(frame.sp + 0x20) = r118;
                f32(frame.sp + 0x24) = r119;
                f32(frame.sp + 0x28) = r120;
                if (!(0.001f < r124)) {
                    i32(frame.sp + 0x34) = 0;
                    f32(frame.sp + 0x30) = 1.0f;
                    i32(frame.sp + 0x38) = 0;
                    i32(frame.sp + 0x3C) = 0;
                    f32(frame.sp + 0x40) = 1.0f;
                    i32(frame.sp + 0x44) = 0;
                    i32(frame.sp + 0x48) = 0;
                    i32(frame.sp + 0x4C) = 0;
                    f32(frame.sp + 0x50) = 1.0f;
                } else {
                    Num r129 = -1.0f / r124;
                    Num r130 = r118 * r129;
                    Num r131 = r120 * r129;
                    Num r132 = r119 * r129;
                    f32(frame.sp + 0x30) = r130;
                    f32(frame.sp + 0x38) = r131;
                    f32(frame.sp + 0x34) = r132;
                    if (frame.sp + 0x60 != v66) {
                        r133 = f32(v66 + 4);
                        Num r142 = f32(v66);
                        r135 = f32(v66 + 8);
                        r137 = r142 * r132 - r133 * r130;
                        r139 = r135 * r130 - r142 * r131;
                        f32(frame.sp + 0x60) = r133 * r131 - r135 * r132;
                    } else {
                        r133 = f32(v66 + 4);
                        Num r134 = f32(frame.sp + 0x60);
                        r135 = f32(v66 + 8);
                        r137 = r134 * r132 - r133 * r130;
                        r139 = r135 * r130 - r134 * r131;
                        f32(frame.sp + 0x60) = r133 * r131 - r135 * r132;
                    }
                    f32(frame.sp + 0x64) = r139;
                    f32(frame.sp + 0x68) = r137;
                    Num r147 = f32(frame.sp + 0x60);
                    Num r148 = f32(frame.sp + 0x64);
                    Num r149 = f32(frame.sp + 0x68);
                    Num r156 = sqrt(r147 * r147 + r148 * r148 + r149 * r149);
                    if (!(0.0001f < r156)) {
                        v176 = frame.sp + 0x70;
                        i32(frame.sp + 0x74) = 0;
                        f32(frame.sp + 0x70) = 1.0f;
                        i32(frame.sp + 0x78) = 0;
                        i32(frame.sp + 0x7C) = 0;
                        f32(v176 + 0x10) = 1.0f;
                        i32(frame.sp + 0x84) = 0;
                        i32(frame.sp + 0x88) = 0;
                        i32(frame.sp + 0x8C) = 0;
                        f32(v176 + 0x20) = 1.0f;
                    } else {
                        Num r161 = 1.0f / r156;
                        Num r162 = r161 * r149;
                        Num r163 = r161 * r148;
                        Num r164 = r161 * r147;
                        Num r167 = call_f(f_0039BD68, 0x2359A8, r156);
                        Num r172 = call_f(f_0039BB28, 0x2359B4, r156);
                        Num r173 = 1.0f - r172;
                        r133 = f32(v66 + 4);
                        r135 = f32(v66 + 8);
                        v176 = frame.sp + 0x70;
                        Num r177 = r173 * r164;
                        Num r180 = r177 * r162;
                        Num r181 = r173 * r163 * r162;
                        Num r182 = r167 * r164;
                        Num r183 = r167 * r162;
                        Num r186 = r177 * r163;
                        Num r187 = r167 * r163;
                        f32(frame.sp + 0x8C) = r181 - r182;
                        f32(frame.sp + 0x7C) = r186 - r183;
                        f32(frame.sp + 0x88) = r180 + r187;
                        f32(frame.sp + 0x90) = r173 * (r162 * r162) + r172;
                        f32(frame.sp + 0x70) = r173 * (r164 * r164) + r172;
                        f32(frame.sp + 0x80) = r173 * (r163 * r163) + r172;
                        f32(frame.sp + 0x74) = r186 + r183;
                        f32(frame.sp + 0x78) = r180 - r187;
                        f32(frame.sp + 0x84) = r181 + r182;
                    }
                    if (frame.sp + 0x30 != v66) {
                        Num r244 = f32(v66);
                        Num r245 = f32(v66 + 0xC);
                        Num r246 = f32(v66 + 0x18);
                        Num r250 = f32(v66 + 0x10);
                        f32(frame.sp + 0x30) = r244 * f32(frame.sp + 0x70) + r245 * f32(v176 + 4) + r246 * f32(v176 + 8);
                        Num r257 = f32(v66 + 0x1C);
                        Num r261 = f32(v66 + 0x20);
                        f32(frame.sp + 0x3C) = r244 * f32(v176 + 0xC) + r245 * f32(v176 + 0x10) + r246 * f32(v176 + 0x14);
                        Num r265 = f32(v66 + 0x14);
                        f32(frame.sp + 0x48) = r244 * f32(v176 + 0x18) + r245 * f32(v176 + 0x1C) + r246 * f32(v176 + 0x20);
                        f32(frame.sp + 0x34) = r133 * f32(frame.sp + 0x70) + r250 * f32(v176 + 4) + r257 * f32(v176 + 8);
                        f32(frame.sp + 0x40) = r133 * f32(v176 + 0xC) + r250 * f32(v176 + 0x10) + r257 * f32(v176 + 0x14);
                        f32(frame.sp + 0x4C) = r133 * f32(v176 + 0x18) + r250 * f32(v176 + 0x1C) + r257 * f32(v176 + 0x20);
                        f32(frame.sp + 0x38) = r135 * f32(frame.sp + 0x70) + r265 * f32(v176 + 4) + r261 * f32(v176 + 8);
                        f32(frame.sp + 0x44) = r135 * f32(v176 + 0xC) + r265 * f32(v176 + 0x10) + r261 * f32(v176 + 0x14);
                        f32(frame.sp + 0x50) = r135 * f32(v176 + 0x18) + r265 * f32(v176 + 0x1C) + r261 * f32(v176 + 0x20);
                    } else {
                        Num r201 = f32(v176 + 0x20);
                        Num r202 = f32(v176 + 0x18);
                        Num r203 = f32(v176 + 0x1C);
                        Num r204 = f32(frame.sp + 0x30);
                        Num r205 = f32(v66 + 0xC);
                        Num r206 = f32(v66 + 0x18);
                        Num r207 = f32(v66 + 0x10);
                        Num r211 = f32(v66 + 0x1C);
                        Num r212 = f32(v176 + 0xC);
                        Num r216 = f32(v176 + 0x10);
                        Num r217 = f32(v176 + 0x14);
                        Num r218 = f32(v66 + 0x14);
                        Num r222 = f32(v66 + 0x20);
                        Num r226 = f32(v176 + 4);
                        Num r230 = f32(v176 + 8);
                        Num r234 = f32(frame.sp + 0x70);
                        f32(v66 + 0x20) = r135 * r202 + r218 * r203 + r222 * r201;
                        f32(frame.sp + 0x30) = r204 * r234 + r205 * r226 + r206 * r230;
                        f32(v66 + 0xC) = r204 * r212 + r205 * r216 + r206 * r217;
                        f32(v66 + 0x18) = r204 * r202 + r205 * r203 + r206 * r201;
                        f32(v66 + 4) = r133 * r234 + r207 * r226 + r211 * r230;
                        f32(v66 + 0x10) = r133 * r212 + r207 * r216 + r211 * r217;
                        f32(v66 + 0x1C) = r133 * r202 + r207 * r203 + r211 * r201;
                        f32(v66 + 8) = r135 * r234 + r218 * r226 + r222 * r230;
                        f32(v66 + 0x14) = r135 * r212 + r218 * r216 + r222 * r217;
                    }
                }
                uint64_t v309 = u64(frame.sp + 0x38);
                uint64_t v310 = u64(frame.sp + 0x40);
                uint64_t v311 = u64(frame.sp + 0x48);
                u64(v67) = u64(frame.sp + 0x30);
                u64(v67 + 8) = v309;
                u64(v67 + 0x10) = v310;
                u64(v67 + 0x18) = v311;
                i32(v67 + 0x20) = i32(frame.sp + 0x50);
                ++v16;
            }
            v33 = i32(frame.sp + 0xA0);
            if (v16 >= d) break;
        }
    }
    return ret(v33);
}
DECOMP_PORT(002356B0, kDiffNoResult)

// DriverModelPose
static void decomp_00235D98(void) {
    Frame frame(0x10F0);
    int32_t v1091 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1042;
    int32_t v23;
    Num r24;
    Num r25;
    uint64_t v28;
    uint64_t v29;
    uint64_t v30;
    int32_t v1053;
    uint64_t v32;
    Num r1055;
    Num r1059;
    Num r1060;
    int32_t v1065;
    int32_t v1066;
    Num r43;
    Num r45;
    Num r47;
    Num r53;
    Num r61;
    Num r71;
    int32_t v80;
    uint64_t v104;
    uint64_t v105;
    uint64_t v106;
    uint64_t v108;
    int32_t v109;
    Num r111;
    Num r112;
    Num r113;
    Num r120;
    Num r121;
    Num r122;
    Num r126;
    Num r127;
    Num r128;
    int32_t v132;
    Num r133;
    Num r134;
    Num r135;
    Num r142;
    Num r143;
    Num r144;
    Num r148;
    Num r149;
    Num r150;
    Num r157;
    Num r175;
    Num r176;
    Num r178;
    Num r182;
    Num r187;
    Num r188;
    Num r189;
    Num r192;
    Num r197;
    Num r198;
    Num r201;
    Num r204;
    Num r208;
    Num r213;
    Num r214;
    Num r215;
    Num r216;
    Num r218;
    Num r220;
    Num r224;
    Num r225;
    Num r228;
    Num r232;
    Num r233;
    Num r276;
    Num r277;
    Num r278;
    Num r279;
    Num r280;
    Num r281;
    Num r282;
    Num r283;
    Num r287;
    Num r291;
    Num r292;
    Num r296;
    Num r297;
    Num r298;
    Num r305;
    Num r309;
    Num r310;
    int32_t v331;
    int32_t v334;
    int32_t v335;
    int32_t v337;
    int32_t v338;
    int32_t v343;
    int32_t v348;
    int32_t i;
    int32_t v363;
    int32_t v364;
    int32_t v366;
    int32_t v367;
    int32_t v368;
    int32_t v369;
    Num r370;
    Num r371;
    Num r452;
    Num r453;
    Num r454;
    Num r455;
    Num r456;
    Num r457;
    Num r461;
    Num r462;
    Num r463;
    Num r467;
    Num r468;
    Num r472;
    Num r473;
    Num r474;
    Num r475;
    Num r479;
    Num r483;
    Num r496;
    Num r499;
    Num r501;
    Num r502;
    Num r506;
    Num r507;
    Num r508;
    Num r512;
    Num r513;
    Num r514;
    uint64_t v545;
    uint64_t v546;
    uint64_t v547;
    uint64_t v549;
    Num r560;
    Num r566;
    Num r574;
    Num r586;
    Num r590;
    Num r593;
    Num r598;
    Num r603;
    Num r608;
    Num r611;
    Num r612;
    Num r613;
    Num r614;
    Num r615;
    Num r616;
    Num r617;
    Num r618;
    Num r619;
    Num r623;
    Num r627;
    Num r631;
    Num r632;
    Num r633;
    Num r634;
    Num r638;
    Num r642;
    Num r657;
    Num r662;
    int32_t v665;
    int32_t v666;
    Num r668;
    Num r669;
    Num r670;
    Num r671;
    Num r672;
    Num r673;
    Num r674;
    Num r675;
    Num r676;
    Num r677;
    Num r681;
    Num r688;
    Num r689;
    Num r690;
    Num r697;
    Num r701;
    Num r702;
    Num r712;
    Num r713;
    Num r714;
    Num r715;
    Num r716;
    Num r717;
    Num r718;
    Num r719;
    Num r720;
    Num r721;
    Num r725;
    Num r729;
    Num r733;
    Num r734;
    Num r735;
    Num r736;
    Num r740;
    Num r744;
    int32_t v762;
    uint64_t v765;
    uint64_t v766;
    uint64_t v767;
    int32_t v769;
    int32_t v771;
    Num r806;
    Num r807;
    Num r811;
    Num r816;
    Num r821;
    Num r826;
    Num r829;
    Num r830;
    Num r831;
    Num r832;
    Num r833;
    Num r834;
    Num r835;
    Num r836;
    Num r837;
    Num r841;
    Num r845;
    Num r846;
    Num r850;
    Num r851;
    Num r852;
    Num r856;
    Num r860;
    Num r875;
    Num r880;
    int32_t v882;
    Num r883;
    Num r884;
    Num r885;
    Num r886;
    Num r887;
    Num r888;
    Num r889;
    Num r890;
    Num r891;
    Num r894;
    Num r895;
    Num r898;
    Num r899;
    Num r900;
    Num r904;
    Num r905;
    Num r908;
    Num r911;
    Num r912;
    Num r915;
    Num r916;
    Num r917;
    Num r920;
    Num r923;
    Num r926;
    Num r927;
    Num r928;
    Num r929;
    Num r930;
    Num r934;
    Num r938;
    Num r939;
    Num r943;
    Num r947;
    Num r951;
    int32_t v966;
    int32_t v968;
    int32_t v969;
    int32_t v970;
    Num r974;
    int32_t v1006;
    if (c != 0 && self != 0) {
        v23 = i32(b + 0x48);
        r24 = f32(self + 0xC8);
        r25 = f32(self + 0xCC);
        v28 = u64(b + 8);
        v29 = u64(b + 0x10);
        v30 = u64(b + 0x18);
        u64(frame.sp) = u64(b);
        u64(frame.sp + 8) = v28;
        u64(frame.sp + 0x10) = v29;
        u64(frame.sp + 0x18) = v30;
        v32 = u64(b + 0x28);
        u64(frame.sp + 0x20) = u64(b + 0x20);
        u64(frame.sp + 0x28) = v32;
        i32(self + 0xC8) = 0;
        i32(self + 0xCC) = 0;
        if ((uint32_t)(v23 + 1) < (uint32_t)8) {
            if (v23 == 0) {
                f32(self + 0xC8) = r24;
                i32(self + 0xCC) = 0;
            } else {
                if (v23 != 1) {
                    if (v23 != 2) {
                        if (v23 == 3) {
                            r47 = 1.0f;
                            i32(self + 0xC8) = 0;
                        } else {
                            if (v23 != 4) {
                                if (v23 == 5) {
                                    r45 = 1.0f;
                                    f32(self + 0xCC) = 1.0f;
                                    goto L235EF0;
                                }
                                r43 = -1.0f;
                                f32(self + 0xC8) = 1.0f;
                                goto L235F10;
                            }
                            r47 = -1.0f;
                            i32(self + 0xC8) = 0;
                        }
                        f32(self + 0xCC) = r47;
                        goto L235F14;
                    }
                    r45 = -1.0f;
                    f32(self + 0xCC) = -1.0f;
L235EF0:
                    f32(self + 0xC8) = r45;
                    goto L235F14;
                }
                r43 = 1.0f;
                f32(self + 0xC8) = -1.0f;
L235F10:
                f32(self + 0xCC) = r43;
            }
        }
L235F14:
        r53 = f32(self + 0xCC);
        r61 = r25 * 0.5f + r53 * 0.5f;
        f32(self + 0xCC) = r61;
        if (!(abs(r61) < 0.1f) && !(0.0f < r53 * r25)) {
            f32(self + 0xC8) = r24;
        } else {
            if (v23 != 0) {
                r71 = f32(b + 0x3C);
                goto L235F8C;
            }
            f32(self + 0xC8) = r24 * 0.9f;
        }
        r71 = f32(b + 0x3C);
L235F8C:
        i32(frame.sp + 0x1010) = self + 0x10;
        v80 = i32(self + 0x1C);
        i32(frame.sp + 0xFE8) = self + 0x64;
        call(f_00206738, 0x235FBC, v80, Num(r71 * -1.0471977f));
        call(f_002068C0, 0x235FC8, i32(self + 0x1C), frame.sp);
        i32(frame.sp + 0x100C) = frame.sp + 0x30;
        i32(frame.sp + 0xFEC) = frame.sp + 0xFE0;
        i32(frame.sp + 0xFF8) = frame.sp + 0x1F0;
        i32(frame.sp + 0xFFC) = frame.sp + 0x200;
        i32(frame.sp + 0x1000) = frame.sp + 0x210;
        i32(frame.sp + 0xFF4) = frame.sp + 0x850;
        i32(frame.sp + 0xFF0) = frame.sp + 0xFE4;
        i32(frame.sp + 0x1008) = frame.sp + 0x250;
        i32(frame.sp + 0x1004) = frame.sp + 0x220;
        i32(frame.sp + 0xFE0) = 0x20;
        v104 = u64(frame.sp + 8);
        v105 = u64(frame.sp + 0x10);
        v106 = u64(frame.sp + 0x18);
        u64(self + 0x34) = u64(frame.sp);
        u64(self + 0x3C) = v104;
        u64(self + 0x44) = v105;
        u64(self + 0x4C) = v106;
        v108 = u64(frame.sp + 0x28);
        u64(self + 0x54) = u64(frame.sp + 0x20);
        u64(self + 0x5C) = v108;
        v109 = i32(frame.sp + 0x1010);
        if (frame.sp + 0x1B0 != v109) {
            v132 = i32(frame.sp + 0x1010);
            r133 = f32(self + 0x10);
            r134 = f32(v132 + 4);
            r135 = f32(v132 + 8);
            r142 = f32(self + 0x38);
            r143 = f32(self + 0x50);
            r144 = f32(self + 0x44);
            r148 = f32(self + 0x3C);
            r149 = f32(self + 0x48);
            r150 = f32(self + 0x54);
            f32(frame.sp + 0x1B0) = r133 * f32(self + 0x34) + r134 * f32(self + 0x40) + r135 * f32(self + 0x4C);
            f32(frame.sp + 0x1B4) = r133 * r142 + r134 * r144 + r135 * r143;
            f32(frame.sp + 0x1B8) = r133 * r148 + r134 * r149 + r135 * r150;
        } else {
            r111 = f32(self + 0x10);
            r112 = f32(v109 + 4);
            r113 = f32(v109 + 8);
            r120 = f32(self + 0x38);
            r121 = f32(self + 0x50);
            r122 = f32(self + 0x44);
            r126 = f32(self + 0x3C);
            r127 = f32(self + 0x48);
            r128 = f32(self + 0x54);
            f32(frame.sp + 0x1B0) = r111 * f32(self + 0x34) + r112 * f32(self + 0x40) + r113 * f32(self + 0x4C);
            f32(frame.sp + 0x1B4) = r111 * r120 + r112 * r122 + r113 * r121;
            f32(frame.sp + 0x1B8) = r111 * r126 + r112 * r127 + r113 * r128;
        }
        r157 = f32(frame.sp + 0x1B4);
        f32(self + 0x58) = f32(self + 0x58) + f32(frame.sp + 0x1B0);
        f32(self + 0x5C) = f32(self + 0x5C) + r157;
        f32(self + 0x60) = f32(self + 0x60) + f32(frame.sp + 0x1B8);
        i32(frame.sp + 0x1B4) = 0;
        r175 = f32(frame.sp + 0x1B4);
        r176 = f32(b + 0x200) + f32(self + 0x30);
        r178 = max(-0.17453295f, min(-f32(b + 0x1F8), 0.17453295f));
        f32(frame.sp + 0x1B0) = r176;
        r182 = sqrt(r176 * r176 + r175 * r175 + r178 * r178);
        f32(frame.sp + 0x1B8) = r178;
        if (!(0.0001f < r182)) {
            f32(frame.sp + 0x1C4) = r175;
            f32(frame.sp + 0x1C0) = 1.0f;
            f32(frame.sp + 0x1C8) = r175;
            f32(frame.sp + 0x1CC) = r175;
            f32(frame.sp + 0x1D0) = 1.0f;
            f32(frame.sp + 0x1DC) = r175;
            f32(frame.sp + 0x1D4) = r175;
            f32(frame.sp + 0x1D8) = r175;
            f32(frame.sp + 0x1E0) = 1.0f;
        } else {
            r187 = 1.0f / r182;
            r188 = r187 * r178;
            r189 = r187 * r176;
            r192 = call_f(f_0039BD68, 0x236210, r182);
            r197 = call_f(f_0039BB28, 0x23621C, r182);
            r198 = 1.0f - r197;
            f32(frame.sp + 0x1D0) = r197;
            r201 = r192 * r189;
            r204 = r192 * r188;
            f32(frame.sp + 0x1D4) = r201;
            f32(frame.sp + 0x1C4) = r204;
            r208 = r198 * r189 * r188;
            f32(frame.sp + 0x1E0) = r198 * (r188 * r188) + r197;
            f32(frame.sp + 0x1C0) = r198 * (r189 * r189) + r197;
            f32(frame.sp + 0x1D8) = r208;
            f32(frame.sp + 0x1CC) = -r204;
            f32(frame.sp + 0x1DC) = -r201;
            f32(frame.sp + 0x1C8) = r208;
        }
        if (self + 0x94 == frame.sp + 0x1C0) {
            r214 = f32(frame.sp + 0x1C4);
        } else {
            r213 = f32(frame.sp + 0x1C0);
            if (self + 0x94 != self + 0x34) {
                r215 = f32(frame.sp + 0x1C4);
                r216 = f32(frame.sp + 0x1C8);
                r218 = f32(self + 0x34);
                r220 = f32(frame.sp + 0x1CC);
                f32(self + 0x94) = r218 * r213 + f32(self + 0x40) * r215 + f32(self + 0x4C) * r216;
                r224 = f32(frame.sp + 0x1D0);
                r225 = f32(frame.sp + 0x1D4);
                r228 = f32(frame.sp + 0x1D8);
                f32(self + 0xA0) = r218 * r220 + f32(self + 0x40) * r224 + f32(self + 0x4C) * r225;
                r232 = f32(frame.sp + 0x1DC);
                r233 = f32(frame.sp + 0x1E0);
                f32(self + 0xAC) = f32(self + 0x34) * r228 + f32(self + 0x40) * r232 + f32(self + 0x4C) * r233;
                f32(self + 0x98) = f32(self + 0x38) * r213 + f32(self + 0x44) * r215 + f32(self + 0x50) * r216;
                f32(self + 0xA4) = f32(self + 0x38) * r220 + f32(self + 0x44) * r224 + f32(self + 0x50) * r225;
                f32(self + 0xB0) = f32(self + 0x38) * r228 + f32(self + 0x44) * r232 + f32(self + 0x50) * r233;
                f32(self + 0x9C) = f32(self + 0x3C) * r213 + f32(self + 0x48) * r215 + f32(self + 0x54) * r216;
                f32(self + 0xA8) = f32(self + 0x3C) * r220 + f32(self + 0x48) * r224 + f32(self + 0x54) * r225;
                f32(self + 0xB4) = f32(self + 0x3C) * r228 + f32(self + 0x48) * r232 + f32(self + 0x54) * r233;
                goto L2364A8;
            }
            r214 = f32(frame.sp + 0x1C4);
        }
        r276 = f32(frame.sp + 0x1C8);
        r277 = f32(self + 0x40);
        r278 = f32(self + 0x4C);
        r279 = f32(frame.sp + 0x1C0);
        r280 = f32(self + 0x38);
        r281 = f32(self + 0x44);
        r282 = f32(self + 0x50);
        r283 = f32(self + 0x34);
        r287 = f32(self + 0x54);
        r291 = f32(self + 0x3C);
        r292 = f32(self + 0x48);
        r296 = f32(frame.sp + 0x1CC);
        r297 = f32(frame.sp + 0x1D0);
        r298 = f32(frame.sp + 0x1D4);
        r305 = f32(frame.sp + 0x1D8);
        r309 = f32(frame.sp + 0x1DC);
        r310 = f32(frame.sp + 0x1E0);
        f32(self + 0x94) = r283 * r279 + r277 * r214 + r278 * r276;
        f32(self + 0xB4) = r291 * r305 + r292 * r309 + r287 * r310;
        f32(self + 0xA0) = r283 * r296 + r277 * r297 + r278 * r298;
        f32(self + 0xAC) = r283 * r305 + r277 * r309 + r278 * r310;
        f32(self + 0x98) = r280 * r279 + r281 * r214 + r282 * r276;
        f32(self + 0xA4) = r280 * r296 + r281 * r297 + r282 * r298;
        f32(self + 0xB0) = r280 * r305 + r281 * r309 + r282 * r310;
        f32(self + 0x9C) = r291 * r279 + r292 * r214 + r287 * r276;
        f32(self + 0xA8) = r291 * r296 + r292 * r297 + r287 * r298;
L2364A8:
        u64(self + 0xB8) = u64(self + 0x58);
        i32(self + 0xC0) = i32(self + 0x60);
        call(f_00205EE8, 0x2364D0, i32(frame.sp + 0xFE8), i32(self + 0x1C), frame.sp);
        i32(frame.sp + 0x1B0) = 0;
        v331 = i32(frame.sp + 0xFEC);
        f32(frame.sp + 0x1B4) = -1000.0f;
        i32(frame.sp + 0x1B8) = 0;
        i32(frame.sp + 0x1F0) = 0;
        v334 = i32(frame.sp + 0xFF8);
        v335 = i32(frame.sp + 0xFFC);
        v337 = i32(frame.sp + 0x100C);
        f32(v334 + 4) = 1.0f;
        v338 = i32(self);
        i32(frame.sp + 0x1F8) = 0;
        i32(frame.sp + 0x200) = 0;
        i32(frame.sp + 0x204) = 0;
        i32(frame.sp + 0x208) = 0;
        i32(frame.sp + 0x210) = 0;
        i32(frame.sp + 0x214) = 0;
        i32(frame.sp + 0x218) = 0;
        call(f_001E6AC0, 0x236530, v338, v337, v331, frame.sp + 0x1B0, v334, v335);
        v343 = 0x1E;
        for (;;) {
            --v343;
            if (v343 == -1) {
                i32(frame.sp + 0xFE4) = 0x20;
                v348 = 0x1E;
                for (;;) {
                    --v348;
                    if (v348 == -1) {
                        call(f_0020CD88, 0x23658C, i32(self + 0xC), i32(frame.sp + 0xFF4), i32(frame.sp + 0xFF0));
                        u64(frame.sp + 0xF50) = u64(frame.sp + 0x1C0);
                        u64(frame.sp + 0xF58) = u64(frame.sp + 0x1C8);
                        u64(frame.sp + 0xF60) = u64(frame.sp + 0x1D0);
                        u64(frame.sp + 0xF68) = u64(frame.sp + 0x1D8);
                        i32(frame.sp + 0xF70) = i32(frame.sp + 0x1E0);
                        i = 0;
                        i32(frame.sp + 0xF74) = 0;
                        v363 = i32(frame.sp + 0xFE4);
                        i32(frame.sp + 0xF78) = 0;
                        i32(frame.sp + 0xF7C) = 0;
                        if (v363 > 0) {
                            v364 = i32(frame.sp + 0x1010);
                            v366 = i32(frame.sp + 0xFF4);
                            v367 = frame.sp + 0x274;
                            v368 = frame.sp + 0x874;
                            v369 = frame.sp + 0x250;
                            for (;;) {
                                if (i == 0) {
                                    v545 = u64(v368 - 0x1C);
                                    v546 = u64(v368 - 0x14);
                                    v547 = u64(v368 - 0xC);
                                    u64(v367 - 0x24) = u64(v368 - 0x24);
                                    u64(v367 - 0x1C) = v545;
                                    u64(v367 - 0x14) = v546;
                                    u64(v367 - 0xC) = v547;
                                    v549 = u64(v368 + 4);
                                    u64(v367 - 4) = u64(v368 - 4);
                                    u64(v367 + 4) = v549;
                                    v363 = i32(frame.sp + 0xFE4);
                                } else {
                                    if (v369 == frame.sp + 0x1C0) {
                                        r371 = f32(v366 + 0xC);
                                    } else {
                                        r370 = f32(frame.sp + 0x1C0);
                                        if (v369 != v366) {
                                            f32(v369) = f32(v366) * r370 + f32(v366 + 0xC) * f32(frame.sp + 0x1C4) + f32(v366 + 0x18) * f32(frame.sp + 0x1C8);
                                            f32(v369 + 0xC) = f32(v366) * f32(frame.sp + 0x1CC) + f32(v366 + 0xC) * f32(frame.sp + 0x1D0) + f32(v366 + 0x18) * f32(frame.sp + 0x1D4);
                                            f32(v369 + 0x18) = f32(v366) * f32(frame.sp + 0x1D8) + f32(v366 + 0xC) * f32(frame.sp + 0x1DC) + f32(v366 + 0x18) * f32(frame.sp + 0x1E0);
                                            f32(v369 + 4) = f32(v366 + 4) * f32(frame.sp + 0x1C0) + f32(v366 + 0x10) * f32(frame.sp + 0x1C4) + f32(v366 + 0x1C) * f32(frame.sp + 0x1C8);
                                            f32(v369 + 0x10) = f32(v366 + 4) * f32(frame.sp + 0x1CC) + f32(v366 + 0x10) * f32(frame.sp + 0x1D0) + f32(v366 + 0x1C) * f32(frame.sp + 0x1D4);
                                            f32(v369 + 0x1C) = f32(v366 + 4) * f32(frame.sp + 0x1D8) + f32(v366 + 0x10) * f32(frame.sp + 0x1DC) + f32(v366 + 0x1C) * f32(frame.sp + 0x1E0);
                                            f32(v369 + 8) = f32(v366 + 8) * f32(frame.sp + 0x1C0) + f32(v366 + 0x14) * f32(frame.sp + 0x1C4) + f32(v366 + 0x20) * f32(frame.sp + 0x1C8);
                                            f32(v369 + 0x14) = f32(v366 + 8) * f32(frame.sp + 0x1CC) + f32(v366 + 0x14) * f32(frame.sp + 0x1D0) + f32(v366 + 0x20) * f32(frame.sp + 0x1D4);
                                            f32(v369 + 0x20) = f32(v366 + 8) * f32(frame.sp + 0x1D8) + f32(v366 + 0x14) * f32(frame.sp + 0x1DC) + f32(v366 + 0x20) * f32(frame.sp + 0x1E0);
                                            goto L236860;
                                        }
                                        r371 = f32(v366 + 0xC);
                                    }
                                    r452 = f32(v366 + 0x18);
                                    r453 = f32(v366);
                                    r454 = f32(frame.sp + 0x1C0);
                                    r455 = f32(frame.sp + 0x1C4);
                                    r456 = f32(frame.sp + 0x1C8);
                                    r457 = f32(frame.sp + 0x1CC);
                                    r461 = f32(frame.sp + 0x1D0);
                                    r462 = f32(frame.sp + 0x1D4);
                                    r463 = f32(frame.sp + 0x1D8);
                                    r467 = f32(frame.sp + 0x1DC);
                                    r468 = f32(frame.sp + 0x1E0);
                                    r472 = f32(v366 + 4);
                                    r473 = f32(v366 + 0x10);
                                    r474 = f32(v366 + 0x1C);
                                    r475 = f32(v366 + 8);
                                    r479 = f32(v366 + 0x14);
                                    r483 = f32(v366 + 0x20);
                                    f32(v369) = r453 * r454 + r371 * r455 + r452 * r456;
                                    f32(v369 + 0xC) = r453 * r457 + r371 * r461 + r452 * r462;
                                    f32(v369 + 0x18) = r453 * r463 + r371 * r467 + r452 * r468;
                                    f32(v369 + 4) = r472 * r454 + r473 * r455 + r474 * r456;
                                    f32(v369 + 0x10) = r472 * r457 + r473 * r461 + r474 * r462;
                                    f32(v369 + 0x1C) = r472 * r463 + r473 * r467 + r474 * r468;
                                    f32(v369 + 8) = r475 * r454 + r479 * r455 + r483 * r456;
                                    f32(v369 + 0x14) = r475 * r457 + r479 * r461 + r483 * r462;
                                    f32(v369 + 0x20) = r475 * r463 + r479 * r467 + r483 * r468;
L236860:
                                    r496 = f32(frame.sp + 0x1C0);
                                    if (v367 != v368) {
                                        f32(v367) = f32(v368) * r496 + f32(v368 + 4) * f32(frame.sp + 0x1CC) + f32(v368 + 8) * f32(frame.sp + 0x1D8);
                                        f32(v367 + 4) = f32(v368) * f32(frame.sp + 0x1C4) + f32(v368 + 4) * f32(frame.sp + 0x1D0) + f32(v368 + 8) * f32(frame.sp + 0x1DC);
                                        f32(v367 + 8) = f32(v368) * f32(frame.sp + 0x1C8) + f32(v368 + 4) * f32(frame.sp + 0x1D4) + f32(v368 + 8) * f32(frame.sp + 0x1E0);
                                    } else {
                                        r499 = f32(v368);
                                        r501 = f32(v368 + 4);
                                        r502 = f32(v368 + 8);
                                        r506 = f32(frame.sp + 0x1C4);
                                        r507 = f32(frame.sp + 0x1DC);
                                        r508 = f32(frame.sp + 0x1D0);
                                        r512 = f32(frame.sp + 0x1C8);
                                        r513 = f32(frame.sp + 0x1D4);
                                        r514 = f32(frame.sp + 0x1E0);
                                        f32(v368) = r499 * f32(frame.sp + 0x1C0) + r501 * f32(frame.sp + 0x1CC) + r502 * f32(frame.sp + 0x1D8);
                                        f32(v368 + 4) = r499 * r506 + r501 * r508 + r502 * r507;
                                        f32(v368 + 8) = r499 * r512 + r501 * r513 + r502 * r514;
                                    }
                                }
                                ++i;
                                v368 += 0x38;
                                v366 += 0x38;
                                v369 += 0x30;
                                f32(v367) = f32(v367) + f32(self + 0x10);
                                f32(v367 + 4) = f32(v367 + 4) + f32(v364 + 4);
                                f32(v367 + 8) = f32(v367 + 8) + f32(v364 + 8);
                                v367 += 0x30;
                                if (i >= v363) break;
                            }
                        }
                        r560 = f32(b + 0x1F8);
                        r566 = f32(b + 0x3C);
                        r574 = r566 * 0.26179942f;
                        r586 = f32(b + 0x200) * 1.5f - max(-0.26179942f, min(f32(b + 0x1FC) * 8.0f, 0.26179942f));
                        f32(frame.sp + 0x1B4) = r574;
                        r590 = -r560 * 2.5f + r566 * -0.17453295f;
                        f32(frame.sp + 0x1B0) = r586;
                        f32(frame.sp + 0x1B8) = r590;
                        r593 = call_f(f_0039BB28, 0x236A88, r574);
                        r598 = call_f(f_0039BD68, 0x236A94, r574);
                        f32(frame.sp + 0xF80) = r593;
                        i32(frame.sp + 0xF84) = 0;
                        i32(frame.sp + 0xF8C) = 0;
                        f32(frame.sp + 0xF88) = -r598;
                        f32(frame.sp + 0xF90) = 1.0f;
                        f32(frame.sp + 0xF98) = r598;
                        f32(frame.sp + 0xFA0) = r593;
                        i32(frame.sp + 0xF94) = 0;
                        i32(frame.sp + 0xF9C) = 0;
                        r603 = call_f(f_0039BB28, 0x236AC4, r586);
                        r608 = call_f(f_0039BD68, 0x236AD0, r586);
                        f32(frame.sp + 0xFD0) = r603;
                        f32(frame.sp + 0xFB0) = 1.0f;
                        i32(frame.sp + 0xFB4) = 0;
                        i32(frame.sp + 0xFB8) = 0;
                        f32(frame.sp + 0xFCC) = -r608;
                        i32(frame.sp + 0xFBC) = 0;
                        f32(frame.sp + 0xFC0) = r603;
                        f32(frame.sp + 0xFC4) = r608;
                        i32(frame.sp + 0xFC8) = 0;
                        r611 = f32(frame.sp + 0xF80);
                        r612 = f32(frame.sp + 0xFB8);
                        r613 = f32(frame.sp + 0xFC0);
                        r614 = f32(frame.sp + 0xFC4);
                        r615 = f32(frame.sp + 0xFB4);
                        r616 = f32(frame.sp + 0xFBC);
                        r617 = f32(frame.sp + 0xF8C);
                        r618 = f32(frame.sp + 0xF98);
                        r619 = f32(frame.sp + 0xFC8);
                        r623 = f32(frame.sp + 0xFCC);
                        r627 = f32(frame.sp + 0xFD0);
                        r631 = f32(frame.sp + 0xF90);
                        r632 = f32(frame.sp + 0xF9C);
                        r633 = f32(frame.sp + 0xF84);
                        r634 = f32(frame.sp + 0xF88);
                        r638 = f32(frame.sp + 0xF94);
                        r642 = f32(frame.sp + 0xFA0);
                        f32(frame.sp + 0xF80) = r611 * 1.0f + r617 * r615 + r618 * r612;
                        f32(frame.sp + 0xF8C) = r611 * r616 + r617 * r613 + r618 * r614;
                        f32(frame.sp + 0xF98) = r611 * r619 + r617 * r623 + r618 * r627;
                        f32(frame.sp + 0xF84) = r633 * 1.0f + r631 * r615 + r632 * r612;
                        f32(frame.sp + 0xF90) = r633 * r616 + r631 * r613 + r632 * r614;
                        f32(frame.sp + 0xF9C) = r633 * r619 + r631 * r623 + r632 * r627;
                        f32(frame.sp + 0xF88) = r634 * 1.0f + r638 * r615 + r642 * r612;
                        f32(frame.sp + 0xF94) = r634 * r616 + r638 * r613 + r642 * r614;
                        f32(frame.sp + 0xFA0) = r634 * r619 + r638 * r623 + r642 * r627;
                        r657 = call_f(f_0039BB28, 0x236BD4, r590);
                        r662 = call_f(f_0039BD68, 0x236BE0, r590);
                        f32(frame.sp + 0xFB0) = r657;
                        f32(frame.sp + 0xFC0) = r657;
                        f32(frame.sp + 0xFB4) = r662;
                        v665 = 0x409DB0;
                        i32(frame.sp + 0xFB8) = 0;
                        v666 = frame.sp + 0xF80;
                        f32(frame.sp + 0xFBC) = -r662;
                        i32(frame.sp + 0xFC4) = 0;
                        i32(frame.sp + 0xFC8) = 0;
                        i32(frame.sp + 0xFCC) = 0;
                        f32(frame.sp + 0xFD0) = 1.0f;
                        r668 = f32(frame.sp + 0xFB4);
                        r669 = f32(frame.sp + 0xFB8);
                        r670 = f32(frame.sp + 0xFC0);
                        r671 = f32(frame.sp + 0xFC4);
                        r672 = f32(frame.sp + 0xF80);
                        r673 = f32(frame.sp + 0xFBC);
                        r674 = f32(frame.sp + 0xFB0);
                        r675 = f32(frame.sp + 0xF8C);
                        r676 = f32(frame.sp + 0xF98);
                        r677 = f32(frame.sp + 0xFC8);
                        r681 = f32(frame.sp + 0xFCC);
                        r688 = f32(frame.sp + 0xF90);
                        r689 = f32(frame.sp + 0xF9C);
                        r690 = f32(frame.sp + 0xF84);
                        r697 = f32(frame.sp + 0xF88);
                        r701 = f32(frame.sp + 0xF94);
                        r702 = f32(frame.sp + 0xFA0);
                        f32(frame.sp + 0xF80) = r672 * r674 + r675 * r668 + r676 * r669;
                        f32(frame.sp + 0xF8C) = r672 * r673 + r675 * r670 + r676 * r671;
                        f32(frame.sp + 0xF98) = r672 * r677 + r675 * r681 + r676 * 1.0f;
                        f32(frame.sp + 0xF84) = r690 * r674 + r688 * r668 + r689 * r669;
                        f32(frame.sp + 0xF90) = r690 * r673 + r688 * r670 + r689 * r671;
                        f32(frame.sp + 0xF9C) = r690 * r677 + r688 * r681 + r689 * 1.0f;
                        f32(frame.sp + 0xF88) = r697 * r674 + r701 * r668 + r702 * r669;
                        f32(frame.sp + 0xF94) = r697 * r673 + r701 * r670 + r702 * r671;
                        f32(frame.sp + 0xFA0) = r697 * r677 + r701 * r681 + r702 * 1.0f;
                        r712 = f32(frame.sp + 0x2E0);
                        r713 = f32(frame.sp + 0xF84);
                        r714 = f32(frame.sp + 0xF88);
                        r715 = f32(frame.sp + 0xF8C);
                        r716 = f32(frame.sp + 0xF90);
                        r717 = f32(frame.sp + 0xF94);
                        r718 = f32(frame.sp + 0xF80);
                        r719 = f32(frame.sp + 0x2EC);
                        r720 = f32(frame.sp + 0x2F8);
                        r721 = f32(frame.sp + 0xF98);
                        r725 = f32(frame.sp + 0xF9C);
                        r729 = f32(frame.sp + 0xFA0);
                        r733 = f32(frame.sp + 0x2E4);
                        r734 = f32(frame.sp + 0x2F0);
                        r735 = f32(frame.sp + 0x2FC);
                        r736 = f32(frame.sp + 0x2E8);
                        r740 = f32(frame.sp + 0x2F4);
                        r744 = f32(frame.sp + 0x300);
                        f32(frame.sp + 0x2E0) = r712 * r718 + r719 * r713 + r720 * r714;
                        f32(frame.sp + 0x300) = r736 * r721 + r740 * r725 + r744 * r729;
                        f32(frame.sp + 0x2EC) = r712 * r715 + r719 * r716 + r720 * r717;
                        f32(frame.sp + 0x2F8) = r712 * r721 + r719 * r725 + r720 * r729;
                        f32(frame.sp + 0x2E4) = r733 * r718 + r734 * r713 + r735 * r714;
                        f32(frame.sp + 0x2F0) = r733 * r715 + r734 * r716 + r735 * r717;
                        f32(frame.sp + 0x2FC) = r733 * r721 + r734 * r725 + r735 * r729;
                        f32(frame.sp + 0x2E8) = r736 * r718 + r740 * r713 + r744 * r714;
                        f32(frame.sp + 0x2F4) = r736 * r715 + r740 * r716 + r744 * r717;
                        for (;;) {
                            v765 = u64(v665 + 8);
                            v766 = u64(v665 + 0x10);
                            v767 = u64(v665 + 0x18);
                            u64(v666) = u64(v665);
                            u64(v666 + 8) = v765;
                            u64(v666 + 0x10) = v766;
                            u64(v666 + 0x18) = v767;
                            v665 += 0x20;
                            v666 += 0x20;
                            if (v665 == 0x409DF0) {
                                v762 = i32(frame.sp + 0x100C);
                                v769 = i32(frame.sp + 0xFF4);
                                v771 = i32(frame.sp + 0x1008);
                                u64(v666) = u64(v665);
                                call(f_002356B0, 0x236E8C, v771, v762, frame.sp + 0xF80, 6, v769, frame.sp);
                                i32(frame.sp + 0x1B4) = 0;
                                r806 = f32(frame.sp + 0x1B4);
                                r807 = f32(self + 0x30);
                                f32(frame.sp + 0x424) = f32(frame.sp + 0x424) + f32(frame.sp + 0x3D0) * 0.0762f;
                                f32(frame.sp + 0x1B0) = r807;
                                f32(frame.sp + 0x428) = f32(frame.sp + 0x428) + f32(frame.sp + 0x3D4) * 0.0762f;
                                f32(frame.sp + 0x42C) = f32(frame.sp + 0x42C) + f32(frame.sp + 0x3D8) * 0.0762f;
                                f32(frame.sp + 0x394) = f32(frame.sp + 0x394) + f32(frame.sp + 0x340) * 0.0762f;
                                f32(frame.sp + 0x398) = f32(frame.sp + 0x398) + f32(frame.sp + 0x344) * 0.0762f;
                                f32(frame.sp + 0x39C) = f32(frame.sp + 0x39C) + f32(frame.sp + 0x348) * 0.0762f;
                                i32(frame.sp + 0x1B8) = 0;
                                r811 = call_f(f_0039BB28, 0x236F34, r806);
                                r816 = call_f(f_0039BD68, 0x236F40, r806);
                                f32(frame.sp + 0xFA0) = r811;
                                f32(frame.sp + 0xF80) = r811;
                                f32(frame.sp + 0xF84) = r806;
                                f32(frame.sp + 0xF8C) = r806;
                                f32(frame.sp + 0xF98) = r816;
                                f32(frame.sp + 0xF88) = -r816;
                                f32(frame.sp + 0xF90) = 1.0f;
                                f32(frame.sp + 0xF94) = r806;
                                f32(frame.sp + 0xF9C) = r806;
                                r821 = call_f(f_0039BB28, 0x236F70, r807);
                                r826 = call_f(f_0039BD68, 0x236F7C, r807);
                                f32(frame.sp + 0xFD0) = r821;
                                f32(frame.sp + 0xFB4) = r806;
                                f32(frame.sp + 0xFB8) = r806;
                                f32(frame.sp + 0xFBC) = r806;
                                f32(frame.sp + 0xFC0) = r821;
                                f32(frame.sp + 0xFC8) = r806;
                                f32(frame.sp + 0xFB0) = 1.0f;
                                f32(frame.sp + 0xFCC) = -r826;
                                f32(frame.sp + 0xFC4) = r826;
                                r829 = f32(frame.sp + 0xF80);
                                r830 = f32(frame.sp + 0xFB8);
                                r831 = f32(frame.sp + 0xFC8);
                                r832 = f32(frame.sp + 0xFCC);
                                r833 = f32(frame.sp + 0xFD0);
                                r834 = f32(frame.sp + 0xFB4);
                                r835 = f32(frame.sp + 0xF8C);
                                r836 = f32(frame.sp + 0xF98);
                                r837 = f32(frame.sp + 0xFC0);
                                r841 = f32(frame.sp + 0xFC4);
                                r845 = f32(frame.sp + 0xFBC);
                                r846 = f32(frame.sp + 0xF90);
                                r850 = f32(frame.sp + 0xF9C);
                                r851 = f32(frame.sp + 0xF84);
                                r852 = f32(frame.sp + 0xF88);
                                r856 = f32(frame.sp + 0xF94);
                                r860 = f32(frame.sp + 0xFA0);
                                f32(frame.sp + 0xF80) = r829 * 1.0f + r835 * r834 + r836 * r830;
                                f32(frame.sp + 0xF8C) = r829 * r845 + r835 * r837 + r836 * r841;
                                f32(frame.sp + 0xF98) = r829 * r831 + r835 * r832 + r836 * r833;
                                f32(frame.sp + 0xF84) = r851 * 1.0f + r846 * r834 + r850 * r830;
                                f32(frame.sp + 0xF90) = r851 * r845 + r846 * r837 + r850 * r841;
                                f32(frame.sp + 0xF9C) = r851 * r831 + r846 * r832 + r850 * r833;
                                f32(frame.sp + 0xF88) = r852 * 1.0f + r856 * r834 + r860 * r830;
                                f32(frame.sp + 0xF94) = r852 * r845 + r856 * r837 + r860 * r841;
                                f32(frame.sp + 0xFA0) = r852 * r831 + r856 * r832 + r860 * r833;
                                r875 = call_f(f_0039BB28, 0x237080, r806);
                                r880 = call_f(f_0039BD68, 0x23708C, r806);
                                f32(frame.sp + 0xFB0) = r875;
                                f32(frame.sp + 0xFC0) = r875;
                                f32(frame.sp + 0xFCC) = r806;
                                f32(frame.sp + 0xFB8) = r806;
                                f32(frame.sp + 0xFC4) = r806;
                                f32(frame.sp + 0xFC8) = r806;
                                v882 = i32(frame.sp + 0x1008);
                                f32(frame.sp + 0xFBC) = -r880;
                                f32(frame.sp + 0xFB4) = r880;
                                f32(frame.sp + 0xFD0) = 1.0f;
                                r883 = f32(frame.sp + 0xFCC);
                                r884 = f32(frame.sp + 0xFC0);
                                r885 = f32(frame.sp + 0xFC4);
                                r886 = f32(frame.sp + 0xFC8);
                                r887 = f32(frame.sp + 0xFBC);
                                r888 = f32(frame.sp + 0xF80);
                                r889 = f32(frame.sp + 0xF8C);
                                r890 = f32(frame.sp + 0xF98);
                                r891 = f32(frame.sp + 0xFB4);
                                r894 = r888 * r887 + r889 * r884 + r890 * r885;
                                r895 = f32(frame.sp + 0xFB8);
                                r898 = r888 * r886 + r889 * r883 + r890 * 1.0f;
                                r899 = f32(frame.sp + 0xFB0);
                                r900 = f32(frame.sp + 0xF90);
                                r904 = f32(frame.sp + 0xF9C);
                                r905 = f32(frame.sp + 0xF84);
                                r908 = r905 * r887 + r900 * r884 + r904 * r885;
                                r911 = r905 * r886 + r900 * r883 + r904 * 1.0f;
                                r912 = f32(frame.sp + 0xF94);
                                r915 = r905 * r899 + r900 * r891 + r904 * r895;
                                r916 = f32(frame.sp + 0xFA0);
                                r917 = f32(frame.sp + 0xF88);
                                f32(frame.sp + 0xF80) = r888 * r899 + r889 * r891 + r890 * r895;
                                r920 = r917 * r899 + r912 * r891 + r916 * r895;
                                f32(frame.sp + 0xF98) = r898;
                                r923 = r917 * r887 + r912 * r884 + r916 * r885;
                                f32(frame.sp + 0xF8C) = r894;
                                r926 = r917 * r886 + r912 * r883 + r916 * 1.0f;
                                f32(frame.sp + 0xF84) = r915;
                                f32(frame.sp + 0xF90) = r908;
                                f32(frame.sp + 0xF9C) = r911;
                                f32(frame.sp + 0xF88) = r920;
                                f32(frame.sp + 0xF94) = r923;
                                r927 = f32(frame.sp + 0x250);
                                r928 = f32(v882 + 0xC);
                                r929 = f32(v882 + 0x18);
                                r930 = f32(v882 + 4);
                                r934 = f32(v882 + 0x10);
                                r938 = f32(v882 + 0x1C);
                                r939 = f32(frame.sp + 0xF80);
                                r943 = f32(v882 + 8);
                                r947 = f32(v882 + 0x14);
                                r951 = f32(v882 + 0x20);
                                f32(frame.sp + 0xFA0) = r926;
                                f32(frame.sp + 0x250) = r927 * r939 + r928 * r915 + r929 * r920;
                                f32(v882 + 0xC) = r927 * r894 + r928 * r908 + r929 * r923;
                                f32(v882 + 0x18) = r927 * r898 + r928 * r911 + r929 * r926;
                                f32(v882 + 4) = r930 * r939 + r934 * r915 + r938 * r920;
                                f32(v882 + 0x10) = r930 * r894 + r934 * r908 + r938 * r923;
                                f32(v882 + 0x1C) = r930 * r898 + r934 * r911 + r938 * r926;
                                f32(v882 + 8) = r943 * r939 + r947 * r915 + r951 * r920;
                                f32(v882 + 0x14) = r943 * r894 + r947 * r908 + r951 * r923;
                                f32(v882 + 0x20) = r943 * r898 + r947 * r911 + r951 * r926;
                                u64(frame.sp + 0x1B0) = u64(frame.sp + 0x274);
                                i32(frame.sp + 0x1B8) = i32(frame.sp + 0x27C);
                                v966 = i32(frame.sp + 0xFE4);
                                if (v966 > 0) {
                                    v968 = frame.sp + 0x274;
                                    v969 = (0 - v966) & 3;
                                    v970 = v966;
                                    if (v969 != 0) {
                                        if (v969 < 3) {
                                            r974 = f32(frame.sp + 0x274);
                                            if (v969 < 2) {
                                                v970 = v966 - 1;
                                                f32(frame.sp + 0x274) = r974 - f32(frame.sp + 0x1B0);
                                                f32(v968 + 4) = f32(v968 + 4) - f32(frame.sp + 0x1B4);
                                                f32(v968 + 8) = f32(v968 + 8) - f32(frame.sp + 0x1B8);
                                                v968 = frame.sp + 0x2A4;
                                            }
                                            --v970;
                                            f32(v968) = f32(v968) - f32(frame.sp + 0x1B0);
                                            f32(v968 + 4) = f32(v968 + 4) - f32(frame.sp + 0x1B4);
                                            f32(v968 + 8) = f32(v968 + 8) - f32(frame.sp + 0x1B8);
                                            v968 += 0x30;
                                        }
                                        --v970;
                                        f32(v968) = f32(v968) - f32(frame.sp + 0x1B0);
                                        f32(v968 + 4) = f32(v968 + 4) - f32(frame.sp + 0x1B4);
                                        f32(v968 + 8) = f32(v968 + 8) - f32(frame.sp + 0x1B8);
                                        v968 += 0x30;
                                        if (v970 == 0) goto L237410;
                                    }
                                    for (;;) {
                                        v1006 = v968 + 0x90;
                                        v970 -= 4;
                                        f32(v968) = f32(v968) - f32(frame.sp + 0x1B0);
                                        f32(v968 + 4) = f32(v968 + 4) - f32(frame.sp + 0x1B4);
                                        f32(v968 + 8) = f32(v968 + 8) - f32(frame.sp + 0x1B8);
                                        f32(v968 + 0x30) = f32(v968 + 0x30) - f32(frame.sp + 0x1B0);
                                        f32(v968 + 0x34) = f32(v968 + 0x34) - f32(frame.sp + 0x1B4);
                                        f32(v968 + 0x38) = f32(v968 + 0x38) - f32(frame.sp + 0x1B8);
                                        f32(v968 + 0x60) = f32(v968 + 0x60) - f32(frame.sp + 0x1B0);
                                        f32(v968 + 0x64) = f32(v968 + 0x64) - f32(frame.sp + 0x1B4);
                                        f32(v968 + 0x68) = f32(v968 + 0x68) - f32(frame.sp + 0x1B8);
                                        f32(v968 + 0x90) = f32(v968 + 0x90) - f32(frame.sp + 0x1B0);
                                        v968 += 0xC0;
                                        f32(v1006 + 4) = f32(v1006 + 4) - f32(frame.sp + 0x1B4);
                                        f32(v1006 + 8) = f32(v1006 + 8) - f32(frame.sp + 0x1B8);
                                        if (v970 == 0) break;
                                    }
                                }
L237410:
                                v1042 = call(f_0020C800, 0x23741C, i32(self + 0xC), v882, v966, 0);
                                u64(frame.sp + 0x1F0) = u64(frame.sp);
                                u64(frame.sp + 0x1F8) = u64(frame.sp + 8);
                                u64(frame.sp + 0x200) = u64(frame.sp + 0x10);
                                u64(frame.sp + 0x208) = u64(frame.sp + 0x18);
                                u64(frame.sp + 0x210) = u64(frame.sp + 0x20);
                                u64(frame.sp + 0x218) = u64(frame.sp + 0x28);
                                v1053 = i32(frame.sp + 0xFF8);
                                r1055 = f32(frame.sp + 0x1B4);
                                r1059 = f32(frame.sp + 0x1B8);
                                r1060 = f32(frame.sp + 0x1B0);
                                v1065 = i32(self + 8);
                                f32(frame.sp + 0x220) = r1060 * f32(frame.sp + 0x1F0) + r1055 * f32(v1053 + 0xC) + r1059 * f32(v1053 + 0x18);
                                v1066 = i32(frame.sp + 0x1004);
                                f32(v1066 + 4) = r1060 * f32(v1053 + 4) + r1055 * f32(v1053 + 0x10) + r1059 * f32(v1053 + 0x1C);
                                f32(v1066 + 8) = f32(frame.sp + 0x1B0) * f32(v1053 + 8) + f32(frame.sp + 0x1B4) * f32(v1053 + 0x14) + f32(frame.sp + 0x1B8) * f32(v1053 + 0x20);
                                f32(frame.sp + 0x214) = f32(frame.sp + 0x214) + f32(frame.sp + 0x220);
                                f32(frame.sp + 0x218) = f32(frame.sp + 0x218) + f32(frame.sp + 0x224);
                                f32(frame.sp + 0x21C) = f32(frame.sp + 0x21C) + f32(frame.sp + 0x228);
                                v1091 = call(f_0034BDA8, 0x237538, v1065, v1053, v1042, -1);
                                return ret(v1091);
                            }
                        }
                    }
                }
            }
        }
    }
    return ret(v1091);
}
DECOMP_PORT(00235D98, kDiffNoResult)

// DriverModelStaticInit
static void decomp_00237580(void) {
    Frame frame(0x10);
    call(f_00119290, 0x237594, 0x496550);
    f32(0x496548) = 0.0f;
    f32(0x496540) = 0.0f;
    f32(0x496544) = 0.0f;
    return ret_f(0.0f, 0x490000);
}
DECOMP_PORT(00237580, kDiffFloatRet)

// DriverModelNothing3
static void decomp_002375B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002375B8, kDiffNoResult)

// DriverModelNothing4
static void decomp_002375C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002375C0, kDiffNoResult)

// DriverModelHelperPlace
static void decomp_002375C8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v20;
    if (call(f_00205A58, 0x2375E0, self, b, frame.sp) != 0) {
        v20 = i32(frame.sp) + 0x24;
    } else {
        call(f_00331E48, 0x237600, 0x409C70 /* "drivmod: can't find helper %s in %s" */, b, i32(0x496558));
        v20 = 0x496540;
    }
    return ret(v20);
}
DECOMP_PORT(002375C8, 0)

// SoundBegin
static void decomp_00237620(void) {
    Frame frame(0x40);
    int32_t v58;
    call(f_0023B718, 0x237648, i32(0x3D21BC) ^ 1);
    int32_t v15 = call(f_0023C110, 0x237654);
    int32_t v19 = call(f_0023C130, 0x23765C, v15);
    int32_t v26 = call_at(i32(i32(v19) + 0xC), 0x237670, v19);
    call(f_00331E48, 0x23767C, 0x409E20 /* "using sound mixer %s" */, v26);
    int32_t v37 = call(f_0012E870, 0x23768C, 0x58C, 0x409E38 /* "SoundManager" */);
    int32_t v41 = call(f_0023C110, 0x237694);
    int32_t v45 = call(f_0023C130, 0x23769C, v41);
    int32_t v50 = call(f_00239688, 0x2376A8, v37, v45);
    sound_manager::manager() = v50;
    if (v50 != 0) {
        if (i32(v50) != 0) {
            call(f_0023D0E8, 0x2376C8);
            v58 = 1;
            return ret(v58);
        }
        call(f_00239A10, 0x2376D8, v50, 3);
        sound_manager::manager() = 0;
    }
    call(f_0023B828, 0x2376E8, i32(0x3D21BC) ^ 1);
    v58 = 0;
    return ret(v58);
}
DECOMP_PORT(00237620, kDiffNoResult)

// DronesEnd
static void decomp_00237708(void) {
    Frame frame(0x20);
    call(f_0023D0A8, 0x23771C);
    int32_t v8 = sound_manager::manager();
    if (v8 != 0) call(f_00239A10, 0x237730, v8, 3);
    sound_manager::manager() = 0;
    return tail(frame, f_0023B828, i32(0x3D21BC) ^ 1);
}
DECOMP_PORT(00237708, kDiffNoResult)

// DronesDraw
static void decomp_00237750(void) {
    const int32_t d = arg(3);
    return tail(f_0023AF50, sound_manager::manager(), kKeep, kKeep, d);
}
DECOMP_PORT(00237750, kDiffNoResult)

// DronesDrawShadows
static void decomp_00237760(void) {
    const int32_t d = arg(3);
    return tail(f_0023B360, sound_manager::manager(), kKeep, kKeep, d);
}
DECOMP_PORT(00237760, kDiffNoResult)

// DronesUpdate
static void decomp_00237770(void) {
    const int32_t self = arg(0);
    return tail(f_0023B398, sound_manager::manager(), self);
}
DECOMP_PORT(00237770, kDiffNoResult)

// DroneGet
static void decomp_00237780(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0023B3A0, sound_manager::manager(), self, b);
}
DECOMP_PORT(00237780, kDiffNoResult)

// DronesReset
static void decomp_00237798(void) {
    const int32_t self = arg(0);
    return tail(f_0023B440, sound_manager::manager(), self);
}
DECOMP_PORT(00237798, 0)
