// Shadows a track paints on the cars: arcs, slanted boxes and ellipses (trkshad).
// A list of areas (arc, slanted box, ellipse), each with an inner and an outer brightness.
// Names it looks up (settings, widgets, parts): trkshad_force_brightness, global, brightness, origin, center, perimeter, inner, outer, line0, line1,
// length, tilt.
// Memory it takes, bytes: "shadow arc" 64, "shadow pgram" 40, "shadow ellipse" 44.
// State: 0x3DC18C, 0x3DC190, 0x3DC194, 0x4AF15C, 0x3DC178, 0x4AF158, 0x3DC180, 0x3DC184, 0x3DC188, 0x4AF048.
// Called by: effects.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/effects.h"

extern "C" {
void f_00119290(void), f_0011B8C8(void), f_00120C80(void), f_00125388(void), f_0012DC30(void), f_0012E870(void), f_001326F8(void);
void f_00134D60(void), f_00134DD0(void), f_00211150(void), f_002277E8(void), f_0032AAA0(void), f_0032AC00(void), f_0032AD98(void);
void f_0032B030(void), f_0032B5F0(void), f_0032B858(void), f_0032BE98(void), f_00331DF0(void), f_00331E48(void), f_00351320(void);
void f_0039BB28(void), f_0039BD68(void), f_003A3CC8(void), f_003A5FD0(void), f_003A72D8(void);
}

using namespace decomp_lang;

// GroundLightBegin
static void decomp_0032A978(void) {
    Frame frame(0x30);
    int32_t v5 = call(f_00211150, 0x32A98C);
    Num r11 = 1.0f;
    if (i32(v5 + 0xC) == 2) r11 = 0.2f;
    f32(0x3DC190) = r11;
    call(f_003A5FD0, 0x32A9CC, 0x4AF058, 0, 0x100);
    ground_light::count() = 0;
    call(f_0032AC00, 0x32A9D8);
    i32(0x3DC194) = -1;
    int32_t v29 = call(f_00120C80, 0x32A9E8);
    int32_t v33 = call(f_00125388, 0x32A9F0, v29);
    int32_t v36 = i32(v33 + 0x20);
    if (v36 == 0 || call_at(i32(i32(v36) + 0xC), 0x32AA14, v36, 0x423CB0 /* "trkshad_force_brightness" */) == 0) {
        i32(0x4AF15C) = 0;
        return ret(0x4B0000);
    }
    Num r56 = call_f_at(i32(i32(v36) + 0x24), 0x32AA30, v36, 0x423CB0 /* "trkshad_force_brightness" */);
    i32(0x4AF15C) = 1;
    f32(0x4AF158) = r56;
    uint64_t v63 = call_wide(f_003A3CC8, 0x32AA54, r56);
    return tail(frame, f_00331E48, 0x423CD0 /* "trkshad: forcing brightness to %0.2f" */, v63);
}
DECOMP_PORT(0032A978, kDiffNoResult)

// GroundLightNothing
static void decomp_0032AA90(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(0032AA90, kDiffNoResult)

// GroundLightMake
static void decomp_0032AAA0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v58;
    int32_t v38;
    int32_t v75;
    int32_t v44;
    int32_t v13;
    int32_t v49;
    int32_t v86;
    int32_t v24;
    int32_t v26;
    int32_t v61;
    v13 = call_at(i32(i32(self) + 8), 0x32AACC, self);
    v24 = 1;
    if (call(f_003A72D8, 0x32AAE4, v13, i32(0x3DC180)) == 0) {
        v38 = v24 < 3;
    } else {
        v26 = 1;
        if (call(f_003A72D8, 0x32AAFC, v13, i32(0x3DC184)) != 0) {
            v26 = 2;
            v24 = 0;
            if (call(f_003A72D8, 0x32AB10, v13, i32(0x3DC188)) != 0) {
                v38 = v24 < 3;
                goto L32AB24;
            }
        }
        v24 = v26 + 1;
        v38 = v24 < 3;
        if (v24 == 2) {
            v44 = call(f_0012E870, 0x32AB88, 0x40, 0x423D30 /* "shadow arc" */);
            v49 = call(f_0032B030, 0x32AB94, v44, self);
            return ret(v49);
        }
    }
L32AB24:
    if (v38 == 0) {
        if (v24 == 3) {
            v86 = call(f_0012E870, 0x32ABA8, 0x28, 0x423D40 /* "shadow pgram" */);
            v49 = call(f_0032B5F0, 0x32ABB4, v86, self);
            return ret(v49);
        }
        v58 = i32(self);
    } else {
        if (v24 == 1) {
            v61 = call(f_0012E870, 0x32AB64, 0x2C, 0x423D20 /* "shadow ellipse" */);
            v49 = call(f_0032AD98, 0x32AB70, v61, self);
            return ret(v49);
        }
        v58 = i32(self);
    }
    v75 = call_at(i32(v58 + 8), 0x32ABD0, self, 0x420000 /* "Allocated:" */);
    call(f_00331DF0, 0x32ABDC, 0x423D50 /* "trkshad: invalid area type: %s" */, v75);
    v49 = 0;
    return ret(v49);
}
DECOMP_PORT(0032AAA0, 0)

// GroundLightRead
static void decomp_0032AC00(void) {
    Frame frame(0x80);
    if (call(f_001326F8, 0x32AC30, i32(0x3DC178)) == 0) return tail(frame, f_00331E48, 0x423D70 /* "trkshad: could not find '%s'" */, i32(0x3DC178));
    int32_t v33 = call(f_00134DD0, 0x32AC78, i32(0x3DC178));
    if (call_at(i32(i32(v33) + 0x10), 0x32AC90, v33, 0x423D90 /* "global" */) != 0) {
        int32_t v51 = call_at(i32(i32(v33) + 8), 0x32ACAC, v33, 0x423D90 /* "global" */);
        f32(0x3DC190) = call_f_at(i32(i32(v51) + 0x28), 0x32ACC8, v51, 0x423D98 /* "brightness" */, Num(f32(0x3DC190)));
    }
    ground_light::count() = 0;
    int32_t i = 0;
    for (;;) {
        if (call_at(i32(i32(v33) + 0xC), 0x32ACFC, v33, i) == 0) break;
        int32_t v82 = call_at(i32(i32(v33) + 0xC), 0x32AD14, v33, i);
        int32_t v90 = call_at(i32(i32(v82) + 8), 0x32AD28, v82);
        int32_t v95 = call(f_003A72D8, 0x32AD34, v90, 0x423D90 /* "global" */);
        int32_t v99 = ground_light::count();
        if (v95 != 0) {
            int32_t v101 = call(f_0032AAA0, 0x32AD44, v82);
            int32_t v104 = ground_light::count();
            ground_light::count() = v104 + 1;
            i32(v104 * 4 + 0x4AF058) = v101;
            v99 = ground_light::count();
        }
        ++i;
        if (v99 >= 0x40) break;
    }
    return tail(frame, f_00134D60, v33);
}
DECOMP_PORT(0032AC00, kDiffNoResult)

// ShadowEllipseInit
static void decomp_0032AD98(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v139;
    Num r120;
    i32(self) = 0x423F70;
    call_at(i32(i32(b) + 0x3C), 0x32ADF0, frame.sp, b, 0x423DD8 /* "origin" */);
    call_at(i32(i32(b) + 0x3C), 0x32AE0C, frame.sp + 0x10, b, 0x423DE0);
    Num r37 = f32(frame.sp + 0x10);
    Num r39 = f32(frame.sp + 0x14);
    Num r44 = rsqrt(1.0f, r37 * r37 + r39 * r39);
    Num r45 = r39 * r44;
    Num r46 = r37 * r44;
    f32(frame.sp + 0x14) = r45;
    f32(frame.sp + 0x10) = r46;
    u64(self + 4) = u64(frame.sp);
    u64(self + 0xC) = u64(frame.sp + 0x10);
    f32(frame.sp + 0x20) = -r45;
    f32(frame.sp + 0x24) = r46;
    u64(self + 0x14) = u64(frame.sp + 0x20);
    Num r56 = call_f_at(i32(i32(b) + 0x24), 0x32AE88, b, 0x423DE8);
    Num r66 = call_f_at(i32(i32(b) + 0x24), 0x32AEA4, b, 0x423DF0);
    int32_t v74 = i32(i32(b) + 0x54);
    f32(self + 0x1C) = 1.0f / (r56 * r56);
    f32(self + 0x20) = 1.0f / (r66 * r66);
    if (call_at(v74, 0x32AED8, b, 0x423D98 /* "brightness" */) == 0) {
        call(f_00331DF0, 0x32AF3C, 0x423E10 /* "trkshad: unsupported old-school ellipse format" */);
    } else {
        int32_t v86 = call_at(i32(i32(b) + 0x54), 0x32AEF4, b, 0x423D98 /* "brightness" */);
        Num r98 = call_f_at(i32(i32(v86) + 0x24), 0x32AF10, v86, 0x423DF8 /* "center" */);
        int32_t v99 = i32(v86);
        f32(self + 0x24) = r98;
        f32(self + 0x28) = call_f_at(i32(v99 + 0x24), 0x32AF2C, v86, 0x423E00 /* "perimeter" */);
    }
    Num r113 = f32(self + 0x24);
    if (!(r113 < 0.0f) && !(1.5f < r113)) {
        r120 = f32(self + 0x28);
    } else {
        uint64_t v124 = call_wide(f_003A3CC8, 0x32AF84, r113);
        call(f_00331DF0, 0x32AF94, 0x423E40 /* "trkshad: invalid %s brightness: %0.2f" */, 0x423DF8 /* "center" */, v124);
        r120 = f32(self + 0x28);
    }
    if (!(r120 < 0.0f)) {
        v139 = self;
        if (!(1.5f < r120)) return ret(v139);
    }
    uint64_t v143 = call_wide(f_003A3CC8, 0x32AFDC, r120);
    call(f_00331DF0, 0x32AFEC, 0x423E40 /* "trkshad: invalid %s brightness: %0.2f" */, 0x423E00 /* "perimeter" */, v143);
    v139 = self;
    return ret(v139);
}
DECOMP_PORT(0032AD98, 0)

// ShadowEllipseDestroy
static void decomp_0032B018(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423F70;
    return tail(f_0032BE98, self, b);
}
DECOMP_PORT(0032B018, 0)

// ShadowArcInit
static void decomp_0032B030(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v40;
    int32_t v176;
    i32(self) = 0x423F58;
    if (call_at(i32(i32(b) + 0x54), 0x32B098, b, 0x423E80 /* "inner" */) != 0 && call_at(i32(i32(b) + 0x54), 0x32B0B4, b, 0x423E88 /* "outer" */) != 0) {
        v40 = i32(b);
    } else {
        call(f_00331DF0, 0x32B0C8, 0x423E90 /* "trkshad: arcs require two ellipses" */);
        v40 = i32(b);
    }
    call_at(i32(v40 + 0x3C), 0x32B0F0, frame.sp, b, 0x423EB8 /* "line0" */);
    u64(self + 0x2C) = u64(frame.sp);
    call_at(i32(i32(b) + 0x3C), 0x32B128, frame.sp, b, 0x423EC0 /* "line1" */);
    u64(self + 0x34) = u64(frame.sp);
    call_at(i32(i32(b) + 0x3C), 0x32B154, frame.sp + 0x10, b, 0x423DD8 /* "origin" */);
    int32_t v82 = i32(b);
    call_at(i32(v82 + 0x3C), 0x32B170, frame.sp + 0x20, b, 0x423DE0, v82);
    Num r92 = f32(frame.sp + 0x20);
    Num r94 = f32(frame.sp + 0x24);
    Num r98 = rsqrt(1.0f, r92 * r92 + r94 * r94);
    Num r99 = r94 * r98;
    Num r100 = r92 * r98;
    f32(frame.sp + 0x24) = r99;
    f32(frame.sp + 0x20) = r100;
    u64(self + 4) = u64(frame.sp + 0x10);
    u64(self + 0xC) = u64(frame.sp + 0x20);
    f32(frame.sp + 0x30) = -r99;
    f32(frame.sp + 0x34) = r100;
    uint64_t v104 = u64(frame.sp + 0x30);
    u64(self + 0x14) = v104;
    int32_t v108 = call_at(i32(i32(b) + 0x54), 0x32B1E8, b, 0x423E80 /* "inner" */, v104);
    Num r119 = call_f_at(i32(i32(v108) + 0x24), 0x32B200, v108, 0x423DE8);
    Num r128 = call_f_at(i32(i32(v108) + 0x24), 0x32B218, v108, 0x423DF0);
    int32_t v133 = i32(i32(b) + 0x54);
    f32(self + 0x1C) = 1.0f / (r119 * r119);
    f32(self + 0x20) = 1.0f / (r128 * r128);
    int32_t v138 = call_at(v133, 0x32B244, b, 0x423E88 /* "outer" */);
    Num r149 = call_f_at(i32(i32(v138) + 0x24), 0x32B25C, v138, 0x423DE8);
    Num r158 = call_f_at(i32(i32(v138) + 0x24), 0x32B274, v138, 0x423DF0);
    int32_t v163 = i32(i32(b) + 0x24);
    f32(self + 0x24) = 1.0f / (r149 * r149);
    f32(self + 0x28) = 1.0f / (r158 * r158);
    Num r171 = call_f_at(v163, 0x32B2A4, b, 0x423D98 /* "brightness" */);
    f32(self + 0x3C) = r171;
    if (!(r171 < 0.0f)) {
        v176 = self;
        if (!(1.0f < r171)) return ret(v176);
    }
    uint64_t v179 = call_wide(f_003A3CC8, 0x32B2DC, r171);
    call(f_00331DF0, 0x32B2E8, 0x423EC8 /* "trkshad: invalid arc brightness: %0.2f" */, v179);
    v176 = self;
    return ret(v176);
}
DECOMP_PORT(0032B030, 0)

// ShadowArcDestroy
static void decomp_0032B320(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423F58;
    return tail(f_0032BE98, self, b);
}
DECOMP_PORT(0032B320, 0)

// ShadowArcContains
static void decomp_0032B338(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v39;
    Num r9 = f32(b) - f32(self + 4);
    Num r12 = f32(b + 4) - f32(self + 8);
    Num r15 = r9 * f32(self + 0xC) + r12 * f32(self + 0x10);
    Num r17 = r15 * r15;
    Num r19 = r9 * f32(self + 0x14) + r12 * f32(self + 0x18);
    Num r20 = f32(self + 0x1C);
    Num r21 = r19 * r19;
    Num r22 = f32(self + 0x20);
    f32(frame.sp + 0x10) = r9;
    f32(frame.sp + 0x14) = r12;
    f32(frame.sp) = r15;
    Num r27 = r17 * r20 + r21 * r22;
    f32(frame.sp + 4) = r19;
    if (r27 <= 1.0f) {
        v39 = 0;
    } else {
        r27 = r21 * f32(self + 0x28);
        if (r17 * f32(self + 0x24) + r27 <= 1.0f) {
            r27 = f32(self + 0x2C) * r15 + f32(self + 0x30) * r19;
            v39 = 0;
            if (!(r27 < 0.0f)) {
                r27 = f32(self + 0x34) * r15 + f32(self + 0x38) * r19;
                if (!(r27 < 0.0f)) {
                    r27 = f32(self + 0x3C);
                    v39 = 1;
                    f32(c) = r27;
                }
            }
        } else {
            v39 = 0;
        }
    }
    return ret_f(r27, v39);
}
DECOMP_PORT(0032B338, kDiffFloatRet)

// ShadowArcDrawLabel
static void decomp_0032B450(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r23 = f32(b) - f32(self + 4);
    Num r26 = f32(b + 4) - f32(self + 8);
    Num r29 = f32(self + 0x14);
    Num r30 = f32(self + 0x18);
    f32(frame.sp + 0x10) = r23 * f32(self + 0xC) + r26 * f32(self + 0x10);
    Num r32 = r23 * r29 + r26 * r30;
    f32(frame.sp + 0x20) = r23;
    f32(frame.sp + 0x24) = r26;
    f32(frame.sp + 0x14) = r32;
    Num r34 = f32(frame.sp + 0x10);
    uint64_t v41 = call_wide(f_003A3CC8, 0x32B4F4, Num(r34 * r34 * f32(self + 0x1C) + r32 * r32 * f32(self + 0x20)));
    Num r44 = f32(frame.sp + 0x14);
    Num r46 = f32(frame.sp + 0x10);
    uint64_t v54 = call_wide(f_003A3CC8, 0x32B520, Num(r46 * r46 * f32(self + 0x24) + r44 * r44 * f32(self + 0x28)));
    uint64_t v64 = call_wide(f_003A3CC8, 0x32B544, Num(f32(self + 0x2C) * f32(frame.sp + 0x10) + f32(self + 0x30) * f32(frame.sp + 0x14)));
    uint64_t v75 = call_wide(f_003A3CC8, 0x32B568, Num(f32(self + 0x34) * f32(frame.sp + 0x10) + f32(self + 0x38) * f32(frame.sp + 0x14)));
    uint64_t v81 = call_wide(f_003A3CC8, 0x32B578, Num(f32(frame.sp + 0x10)));
    uint64_t v86 = call_wide(f_003A3CC8, 0x32B584, Num(f32(frame.sp + 0x14)));
    u64(frame.sp) = v75;
    call(f_0011B8C8, 0x32B5C0, -1, 9, 0x423EF0 /* "(%0.1f,%0.1f): %0.2f/%0.2f, %0.2f/%0.2f" */, v81, v86, v41, v54, v64, Num(1.0f), x0, x1);
    return ret(1);
}
DECOMP_PORT(0032B450, 0)

// ShadowPgramInit
static void decomp_0032B5F0(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423F40;
    int32_t v31 = i32(b);
    i32(frame.sp + 0x74) = frame.sp + 0x60;
    i32(frame.sp + 0x70) = self + 0x14;
    call_at(i32(v31 + 0x3C), 0x32B680, frame.sp, b, 0x423DD8 /* "origin" */);
    call_at(i32(i32(b) + 0x3C), 0x32B698, frame.sp + 0x10, b, 0x423DE0);
    int32_t v54 = i32(i32(b) + 0x3C);
    f32(frame.sp + 0x24) = f32(frame.sp + 0x10);
    f32(frame.sp + 0x20) = -f32(frame.sp + 0x14);
    call_at(v54, 0x32B6C4, frame.sp + 0x30, b, 0x423F18 /* "length" */, v54);
    Num r68 = call_f_at(i32(i32(b) + 0x24), 0x32B6DC, b, 0x423F20 /* "tilt" */);
    u64(frame.sp + 0x40) = u64(frame.sp + 0x20);
    Num r72 = f32(frame.sp + 0x40);
    Num r75 = call_f(f_0039BB28, 0x32B6FC, r68);
    Num r80 = call_f(f_0039BD68, 0x32B708, r68);
    Num r81 = f32(frame.sp + 0x44);
    Num r86 = f32(frame.sp + 0x34);
    Num r88 = f32(frame.sp + 0x30);
    Num r91 = r72 * r80 + r81 * r75;
    Num r95 = f32(frame.sp + 0x40) * r75 - r81 * r80;
    f32(frame.sp + 0x44) = r91;
    f32(frame.sp + 0x40) = r95;
    f32(frame.sp + 0x54) = f32(frame.sp + 4) + r91 * r86 + f32(frame.sp + 0x14) * r88;
    f32(frame.sp + 0x50) = f32(frame.sp) + r95 * r86 + f32(frame.sp + 0x10) * r88;
    call(f_0032B858, 0x32B788, kKeep, self + 4, frame.sp + 0x20, frame.sp, frame.sp + 0x50);
    f32(frame.sp + 0x64) = f32(frame.sp + 0x40);
    f32(frame.sp + 0x60) = -f32(frame.sp + 0x44);
    call(f_0032B858, 0x32B7B4, kKeep, i32(frame.sp + 0x70), i32(frame.sp + 0x74), frame.sp, frame.sp + 0x50);
    f32(self + 0x24) = call_f_at(i32(i32(b) + 0x24), 0x32B7CC, b, 0x423D98 /* "brightness" */);
    return ret(self);
}
DECOMP_PORT(0032B5F0, 0)

// ShadowPgramDestroy
static void decomp_0032B810(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423F40;
    return tail(f_0032BE98, self, b);
}
DECOMP_PORT(0032B810, 0)

// TrackShadowsStaticInit
static void decomp_0032B828(void) {
    Frame frame(0x10);
    call(f_00119290, 0x32B83C, 0x4AF050);
    i32(0x4AF048) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(0032B828, 0)

// LineThroughPoints
static void decomp_0032B858(void) {
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    Num r1 = f32(c);
    Num r2 = f32(c + 4);
    Num r7 = f32(e);
    Num r10 = f32(e + 4);
    Num r11 = -(r1 * f32(d) + r2 * f32(d + 4));
    uint64_t v14 = u64(c);
    u64(b) = v14;
    Num r16 = -(r1 * r7 + r2 * r10);
    f32(b + 0xC) = max(r16, r11);
    f32(b + 8) = min(r16, r11);
    return ret(v14);
}
DECOMP_PORT(0032B858, kDiffNoResult)

// ShadowPgramDrawLabel
static void decomp_0032B8B0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    uint64_t v29 = call_wide(f_003A3CC8, 0x32B910, Num(-(f32(self + 4) * f32(b) + f32(self + 8) * f32(b + 4))));
    uint64_t v34 = call_wide(f_003A3CC8, 0x32B91C, Num(f32(self + 0xC)));
    uint64_t v39 = call_wide(f_003A3CC8, 0x32B928, Num(f32(self + 0x10)));
    call(f_0011B8C8, 0x32B958, -1, 9, 0x423F28 /* "%0.2f [%0.2f,%0.2f]" */, v29, v34, v39, Num(1.0f), x0, x1);
    uint64_t v66 = call_wide(f_003A3CC8, 0x32B97C, Num(-(f32(self + 0x14) * f32(b) + f32(self + 0x18) * f32(b + 4))));
    uint64_t v71 = call_wide(f_003A3CC8, 0x32B988, Num(f32(self + 0x1C)));
    uint64_t v76 = call_wide(f_003A3CC8, 0x32B994, Num(f32(self + 0x20)));
    call(f_0011B8C8, 0x32B9C4, -1, 9, 0x423F28 /* "%0.2f [%0.2f,%0.2f]" */, v66, v71, v76, Num(1.0f), x0, Num(x1 + x2));
    return ret(2);
}
DECOMP_PORT(0032B8B0, 0)

// ShadowPgramContains
static void decomp_0032B9F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r1 = f32(b + 4);
    Num r4 = f32(b);
    Num r6 = f32(self + 8);
    Num r10 = -(f32(self + 4) * r4 + r6 * r1);
    if (!(r10 < f32(self + 0xC))) {
        r6 = f32(self + 0x10);
        if (!(r6 < r10)) {
            r6 = f32(self + 0x14) * r4 + f32(self + 0x18) * r1;
            Num r18 = -r6;
            if (!(r18 < f32(self + 0x1C))) {
                r6 = f32(self + 0x20);
                if (!(r6 < r18)) {
                    Num r22 = f32(self + 0x24);
                    f32(c) = r22;
                    return ret_f(r22, 1);
                }
            }
        }
    }
    return ret_f(r6, 0);
}
DECOMP_PORT(0032B9F8, kDiffFloatRet)

// ShadowEllipseDrawLabel
static void decomp_0032BA90(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r22 = f32(b + 4) - f32(self + 8);
    Num r24 = f32(b) - f32(self + 4);
    Num r25 = f32(self + 0x18);
    Num r27 = f32(self + 0x14);
    Num r29 = r24 * f32(self + 0xC) + r22 * f32(self + 0x10);
    f32(frame.sp + 0x10) = r24;
    f32(frame.sp + 4) = r24 * r27 + r22 * r25;
    f32(frame.sp + 0x14) = r22;
    f32(frame.sp) = r29;
    uint64_t v33 = call_wide(f_003A3CC8, 0x32BB14, r29);
    uint64_t v38 = call_wide(f_003A3CC8, 0x32BB20, Num(f32(frame.sp + 4)));
    Num r41 = f32(frame.sp);
    Num r43 = f32(frame.sp + 4);
    uint64_t v51 = call_wide(f_003A3CC8, 0x32BB4C, Num(r41 * r41 * f32(self + 0x1C) + r43 * r43 * f32(self + 0x20)));
    call(f_0011B8C8, 0x32BB7C, -1, 9, 0x423E68 /* "(%0.1f,%0.1f): %0.2f" */, v33, v38, v51, Num(1.0f), x0, x1);
    return ret(1);
}
DECOMP_PORT(0032BA90, 0)

// ShadowEllipseContains
static void decomp_0032BBA8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v29;
    Num r8 = f32(b + 4) - f32(self + 8);
    Num r10 = f32(b) - f32(self + 4);
    Num r15 = r10 * f32(self + 0xC) + r8 * f32(self + 0x10);
    Num r17 = r10 * f32(self + 0x14) + r8 * f32(self + 0x18);
    Num r20 = f32(self + 0x1C);
    Num r25 = r17 * r17 * f32(self + 0x20);
    f32(frame.sp + 0x10) = r10;
    f32(frame.sp + 0x14) = r8;
    f32(frame.sp) = r15;
    Num r26 = r15 * r15 * r20 + r25;
    f32(frame.sp + 4) = r17;
    if (!(r26 <= 1.0f)) {
        v29 = 0;
    } else {
        Num r28 = f32(self + 0x24);
        v29 = 1;
        r25 = r28 + (f32(self + 0x28) - r28) * r26;
        f32(c) = r25;
    }
    return ret_f(r25, v29);
}
DECOMP_PORT(0032BBA8, kDiffFloatRet)

// GroundLightAt
static void decomp_0032BC50(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v34;
    int32_t v4;
    int32_t v9;
    int32_t v42;
    int32_t v44;
    Num r17;
    int32_t v50;
    Num r21;
    int32_t v55;
    int32_t v24;
    Num r58;
    int32_t v59;
    int32_t v28;
    v4 = 0x4AF158;
    v9 = (int16_t)b;
    if (i32(0x4AF15C) == 0) {
        r21 = 0.0f;
        u64(frame.sp) = u64(0x423D18);
        v24 = 0;
        v28 = call(f_002277E8, 0x32BCCC, v9, 0);
        f32(frame.sp + 0x10) = 0.0f;
        if (v28 != 0xFF) {
            v34 = i32(v28 * 4 + 0x4AF058);
            v42 = v9;
            if (call_at(i32(i32(v34) + 0x10), 0x32BCF4, v34, self, frame.sp + 0x10) == 0) goto L32BD0C;
            r21 = f32(frame.sp + 0x10);
            v24 = 1;
        }
        v42 = v9;
L32BD0C:
        v44 = call(f_002277E8, 0x32BD14, v42, 1);
        i32(frame.sp + 0x10) = 0;
        if (v44 != 0xFF) {
            v50 = i32(v44 * 4 + 0x4AF058);
            v55 = call_at(i32(i32(v50) + 0x10), 0x32BD3C, v50, self, frame.sp + 0x10);
            r58 = f32(frame.sp + 0x10);
            if (v55 != 0) {
                ++v24;
                r21 += r58;
            }
        }
        v59 = v24 - 1;
        if (v24 != 0) {
            v4 = v59 * 4;
            r17 = r21 * f32(frame.sp + v4);
        } else {
            v4 = 0x3E0000;
            r17 = f32(0x3DC190);
        }
    } else {
        r17 = f32(0x4AF158);
    }
    return ret_f(r17, v4);
}
DECOMP_PORT(0032BC50, kDiffFloatRet)

// GroundLightEverywhere
static void decomp_0032BD98(void) {
    return ret_f(f32(0x3DC190), 0x3E0000);
}
DECOMP_PORT(0032BD98, kDiffFloatRet)

// GroundLightEnd
static void decomp_0032BDA8(void) {
    Frame frame(0x70);
    int32_t v28;
    int32_t i = 0;
    if (ground_light::count() <= 0) {
        v28 = i32(0x3DC194);
    } else {
        for (;;) {
            int32_t v16 = i * 4;
            int32_t v18 = i32(v16 + 0x4AF058);
            int32_t v19 = ground_light::count();
            if (v18 != 0) {
                call_at(i32(i32(v18) + 8), 0x32BE10, v18, 3);
                v19 = ground_light::count();
            }
            ++i;
            i32(v16 + 0x4AF058) = 0;
            if (i >= v19) {
                v28 = i32(0x3DC194);
                break;
            }
        }
    }
    ground_light::count() = 0;
    if (v28 != -1) {
        call(f_00351320, 0x32BE4C, v28);
        i32(0x3DC194) = -1;
    }
    i32(0x4AF15C) = 0;
    return ret(0x4AF158);
}
DECOMP_PORT(0032BDA8, kDiffNoResult)

// ShadowPgramGetKind
static void decomp_0032BE80(void) {
    return ret(3);
}
DECOMP_PORT(0032BE80, 0)

// ShadowArcGetKind
static void decomp_0032BE88(void) {
    return ret(2);
}
DECOMP_PORT(0032BE88, 0)

// ShadowEllipseGetKind
static void decomp_0032BE90(void) {
    return ret(1);
}
DECOMP_PORT(0032BE90, 0)

// StaticShadowDestroy
static void decomp_0032BE98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x423F88;
    if ((b & 1) == 0) return ret(0x423F88);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0032BE98, 0)
