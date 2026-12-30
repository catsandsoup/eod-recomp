// The crowd: cheers and boos.
// Three sounds (cheer.sfx, cheer2.sfx, cheer3.sfx) whose volumes ramp, times effects_volume. Lap rules and the announcer raise them.
// Files: cheer.sfx, cheer2.sfx, cheer3.sfx.
// Names it looks up (settings, widgets, parts): effects_volume.
// Memory it takes, bytes: "Crowd" 36.
// State: 0x3D72C8, 0x3D72C0, 0x3D72C4, 0x3D72F8, 0x3D72BC, 0x3D7310, 0x3D72FC, 0x3D733C, 0x3D72B8, 0x3C4190.
// Called by: race_music, lap_rules, announcer_lines, announcer_events, announcer, race_loop, announcer_facts.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/music.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_0012ED60(void), f_0012ED68(void), f_0012F3C8(void), f_0012F4F0(void);
void f_00137940(void), f_00238630(void), f_00268758(void), f_00268778(void), f_00268858(void), f_00268888(void), f_00331DF0(void);
void f_00331E48(void);
}

using namespace decomp_lang;

// CrowdBegin
static void decomp_00267CB8(void) {
    Frame frame(0x40);
    int32_t v10 = call(f_0012E870, 0x267CE0, 0x24, 0x40F6A8 /* "Crowd" */);
    i32(v10) = 0;
    int32_t v18 = call(f_00238630, 0x267CFC, 0x40F6B0 /* "cheer.sfx" */, 1);
    i32(v10) = v18;
    if (v18 == 0) call(f_00331E48, 0x267D14, 0x40F660 /* "Crowd: couldn't get sound %s" */, 0x40F6B0 /* "cheer.sfx" */);
    call(f_00268858, 0x267D1C, v10);
    i32(0x3D72C0) = v10;
    int32_t v34 = call(f_0012E870, 0x267D30, 0x24, 0x40F6A8 /* "Crowd" */);
    i32(v34) = 0;
    int32_t v42 = call(f_00238630, 0x267D4C, 0x40F6C0 /* "cheer2.sfx" */, 1);
    i32(v34) = v42;
    if (v42 == 0) call(f_00331E48, 0x267D64, 0x40F660 /* "Crowd: couldn't get sound %s" */, 0x40F6C0 /* "cheer2.sfx" */);
    call(f_00268858, 0x267D6C, v34);
    i32(0x3D72C4) = v34;
    int32_t v58 = call(f_0012E870, 0x267D80, 0x24, 0x40F6A8 /* "Crowd" */);
    i32(v58) = 0;
    int32_t v66 = call(f_00238630, 0x267D9C, 0x40F6D0 /* "cheer3.sfx" */, 1);
    i32(v58) = v66;
    if (v66 == 0) call(f_00331E48, 0x267DB4, 0x40F660 /* "Crowd: couldn't get sound %s" */, 0x40F6D0 /* "cheer3.sfx" */);
    call(f_00268858, 0x267DBC, v58);
    i32(0x3D72C8) = v58;
    f32(0x3D72BC) = 1.0f;
    return tail(frame, f_00137940, 4, 0x40F6E0 /* "effects_volume" */, 0x3D72B8);
}
DECOMP_PORT(00267CB8, kDiffNoResult)

// CrowdRampStep
static void decomp_00267E00(void) {
    Frame frame(0x30);
    Num r259;
    Num r132;
    int32_t v260;
    int32_t v6;
    int32_t v7;
    Num r134;
    Num r10;
    Num r16;
    Num r18;
    Num r150;
    Num r153;
    Num r26;
    Num r28;
    Num r34;
    Num r35;
    Num r45;
    Num r173;
    Num r47;
    int32_t v174;
    int32_t v180;
    int32_t v181;
    int32_t v182;
    Num r184;
    Num r190;
    Num r63;
    Num r192;
    Num r66;
    Num r199;
    Num r201;
    Num r207;
    Num r208;
    Num r86;
    int32_t v87;
    Num r218;
    Num r220;
    int32_t v93;
    int32_t v94;
    Num r97;
    Num r103;
    Num r105;
    Num r236;
    Num r239;
    Num r113;
    Num r115;
    Num r121;
    Num r122;
    v6 = i32(0x3D72C0);
    v7 = i32(v6);
    if (v7 != 0) {
        r10 = f32(kRaceClock);
        if (!(r10 < f32(v6 + 0x20))) {
            r16 = f32(v6 + 8);
            if (!(r16 <= r10)) {
                r26 = f32(v6 + 4);
                if (!(r26 <= r10)) {
                    f32(v6 + 0x20) = r10;
                    goto L268034;
                }
                r28 = f32(v6 + 0x10);
                if (!(r28 <= r10)) {
                    r47 = f32(v6 + 0x18);
                    r45 = r47 + (f32(v6 + 0xC) - r47) * max(0.0f, min((r10 - r26) / (r28 - r26), 1.0f));
                    f32(v6 + 0x14) = r45;
                } else {
                    r34 = f32(v6 + 0x14);
                    r35 = r16 - 2.6f;
                    r45 = r34 + -r34 * max(0.0f, min((r10 - r35) / (r16 - r35), 1.0f));
                }
                if (r45 < -1.0f) {
                    r63 = -1.0f;
                } else if (!(1.0f < r45)) {
                    r66 = r45 * r45;
                    if (!(0.0f < r45)) {
                        r63 = r66 * (r45 * -2.0f) - r45 * (r45 * 3.0f);
                    } else {
                        r63 = r66 * (r45 * -2.0f) + r45 * (r45 * 3.0f);
                    }
                } else {
                    r63 = 1.0f;
                }
                f32(v6 + 0x1C) = r63;
                r86 = call_f(f_00268758, 0x267FFC, v6);
                v87 = i32(v6);
                if (!(r86 == f32(v87 + 4))) {
                    f32(v87 + 4) = r86;
                    i32(v87 + 0x64) = 1;
                }
                i32(v87 + 0x58) = 0;
                i32(v87 + 0x54) = 1;
                i32(v87 + 0x5C) = 1;
            } else {
                i32(v6 + 0x1C) = 0;
                r18 = f32(v6 + 0x1C);
                if (!(f32(v7 + 4) == r18)) {
                    f32(v7 + 4) = r18;
                    i32(v7 + 0x64) = 1;
                }
                i32(v7 + 0x58) = 1;
                i32(v7 + 0x60) = 0;
                f32(v6 + 8) = -999.0f;
            }
        } else {
            f32(v6 + 8) = r10 + 2.6f;
        }
        f32(v6 + 0x20) = r10;
    }
L268034:
    v93 = i32(0x3D72C4);
    v94 = i32(v93);
    if (v94 != 0) {
        r97 = f32(kRaceClock);
        if (!(r97 < f32(v93 + 0x20))) {
            r103 = f32(v93 + 8);
            if (!(r103 <= r97)) {
                r113 = f32(v93 + 4);
                if (!(r113 <= r97)) {
                    f32(v93 + 0x20) = r97;
                    goto L268258;
                }
                r115 = f32(v93 + 0x10);
                if (!(r115 <= r97)) {
                    r134 = f32(v93 + 0x18);
                    r132 = r134 + (f32(v93 + 0xC) - r134) * max(0.0f, min((r97 - r113) / (r115 - r113), 1.0f));
                    f32(v93 + 0x14) = r132;
                } else {
                    r121 = f32(v93 + 0x14);
                    r122 = r103 - 2.6f;
                    r132 = r121 + -r121 * max(0.0f, min((r97 - r122) / (r103 - r122), 1.0f));
                }
                if (r132 < -1.0f) {
                    r150 = -1.0f;
                } else if (!(1.0f < r132)) {
                    r153 = r132 * r132;
                    if (!(0.0f < r132)) {
                        r150 = r153 * (r132 * -2.0f) - r132 * (r132 * 3.0f);
                    } else {
                        r150 = r153 * (r132 * -2.0f) + r132 * (r132 * 3.0f);
                    }
                } else {
                    r150 = 1.0f;
                }
                f32(v93 + 0x1C) = r150;
                r173 = call_f(f_00268758, 0x268220, v93);
                v174 = i32(v93);
                if (!(r173 == f32(v174 + 4))) {
                    f32(v174 + 4) = r173;
                    i32(v174 + 0x64) = 1;
                }
                i32(v174 + 0x58) = 0;
                i32(v174 + 0x54) = 1;
                i32(v174 + 0x5C) = 1;
            } else {
                i32(v93 + 0x1C) = 0;
                r105 = f32(v93 + 0x1C);
                if (!(f32(v94 + 4) == r105)) {
                    f32(v94 + 4) = r105;
                    i32(v94 + 0x64) = 1;
                }
                i32(v94 + 0x58) = 1;
                i32(v94 + 0x60) = 0;
                f32(v93 + 8) = -999.0f;
            }
        } else {
            f32(v93 + 8) = r97 + 2.6f;
        }
        f32(v93 + 0x20) = r97;
    }
L268258:
    v180 = i32(0x3D72C8);
    v181 = i32(v180);
    v182 = 0x3D0000;
    if (v181 != 0) {
        r184 = f32(v182 - 0x2534);
        if (!(r184 < f32(v180 + 0x20))) {
            r190 = f32(v180 + 8);
            if (!(r190 <= r184)) {
                r199 = f32(v180 + 4);
                if (!(r199 <= r184)) {
                    f32(v180 + 0x20) = r184;
                    return ret(v182);
                }
                r201 = f32(v180 + 0x10);
                if (!(r201 <= r184)) {
                    r220 = f32(v180 + 0x18);
                    r218 = r220 + (f32(v180 + 0xC) - r220) * max(0.0f, min((r184 - r199) / (r201 - r199), 1.0f));
                    f32(v180 + 0x14) = r218;
                } else {
                    r207 = f32(v180 + 0x14);
                    r208 = r190 - 2.6f;
                    r218 = r207 + -r207 * max(0.0f, min((r184 - r208) / (r190 - r208), 1.0f));
                }
                if (r218 < -1.0f) {
                    r236 = -1.0f;
                } else if (!(1.0f < r218)) {
                    r239 = r218 * r218;
                    if (!(0.0f < r218)) {
                        r236 = r239 * (r218 * -2.0f) - r218 * (r218 * 3.0f);
                    } else {
                        r236 = r239 * (r218 * -2.0f) + r218 * (r218 * 3.0f);
                    }
                } else {
                    r236 = 1.0f;
                }
                f32(v180 + 0x1C) = r236;
                r259 = call_f(f_00268758, 0x268444, v180);
                v260 = i32(v180);
                v182 = 1;
                if (!(r259 == f32(v260 + 4))) {
                    f32(v260 + 4) = r259;
                    i32(v260 + 0x64) = v182;
                    v182 = 1;
                }
                i32(v260 + 0x58) = 0;
                i32(v260 + 0x54) = v182;
                i32(v260 + 0x5C) = v182;
            } else {
                i32(v180 + 0x1C) = 0;
                r192 = f32(v180 + 0x1C);
                if (!(f32(v181 + 4) == r192)) {
                    f32(v181 + 4) = r192;
                    i32(v181 + 0x64) = 1;
                }
                v182 = 1;
                i32(v181 + 0x58) = 1;
                i32(v181 + 0x60) = 0;
                f32(v180 + 8) = -999.0f;
            }
        } else {
            f32(v180 + 8) = r184 + 2.6f;
        }
        f32(v180 + 0x20) = r184;
    }
    return ret(v182);
}
DECOMP_PORT(00267E00, kDiffNoResult)

// CrowdRampStart
static void decomp_00268490(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    return tail(f_00268778, i32(0x3D72C0), self, x0, x1, x2);
}
DECOMP_PORT(00268490, kDiffNoResult)

// CrowdPickSwell
static void decomp_002684A0(void) {
    Frame frame(0x30);
    if (call(f_0012F4F0, 0x2684BC, 6, 2) != 0) {
        Num chance2 = call_f(f_0012F3C8, 0x268530, 6, Num(4.0f), Num(8.0f));
        int32_t roll2 = call(f_0012F4F0, 0x268540, 6, 3);
        return tail(frame, f_00268778, i32(0x3D72C8), roll2, Num(0.0f), chance2, Num(1.0f));
    }
    Num chance = call_f(f_0012F3C8, 0x2684DC, 6, Num(4.0f), Num(8.0f));
    int32_t roll = call(f_0012F4F0, 0x2684EC, 6, 4);
    return tail(frame, f_00268778, i32(0x3D72C4), roll, Num(0.0f), chance, Num(1.0f));
}
DECOMP_PORT(002684A0, 0)

// CrowdStaticInit
static void decomp_00268570(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x268584, 0x4A15D8));
}
DECOMP_PORT(00268570, 0)

// CrowdUpdate
static void decomp_00268590(void) {
    Frame frame(0x50);
    const Num x0 = arg_f(0);
    int32_t v2 = i32(0x3D72C0);
    int32_t v4 = i32(0x3D72C4);
    i32(frame.sp + 0x18) = i32(0x3D72C8);
    i32(frame.sp + 0x10) = v2;
    i32(frame.sp + 0x14) = v4;
    i32(frame.sp + 0x1C) = 0;
    u64(frame.sp) = u64(frame.sp + 0x10);
    u64(frame.sp + 8) = u64(frame.sp + 0x18);
    f32(0x3D72BC) = x0;
    int32_t v15 = i32(frame.sp);
    int32_t v16 = frame.sp;
    if (v15 != 0) {
        int32_t v17 = v15;
        for (;;) {
            if (i32(v17) == 0) {
                v16 += 4;
            } else {
                Num r22 = call_f(f_00268758, 0x268614, v17);
                int32_t v23 = i32(v17);
                v16 += 4;
                if (!(r22 == f32(v23 + 4))) {
                    f32(v23 + 4) = r22;
                    i32(v23 + 0x64) = 1;
                }
            }
            v15 = i32(v16);
            v17 = v15;
            if (v15 == 0) break;
        }
    }
    return ret(v15);
}
DECOMP_PORT(00268590, 0)

// CrowdReset
static void decomp_00268660(void) {
    int32_t v2 = i32(0x3D72C0);
    int32_t v4 = i32(0x3D72C4);
    int32_t v8 = i32(0x3D72C8);
    i32(v2 + 0x20) = 0;
    i32(v2 + 0x18) = 0;
    i32(v2 + 0xC) = 0;
    i32(v2 + 0x1C) = 0;
    i32(v2 + 4) = 0;
    f32(v2 + 8) = -999.0f;
    i32(v2 + 0x10) = 0;
    i32(v4 + 0x20) = 0;
    i32(v4 + 0x18) = 0;
    i32(v4 + 0xC) = 0;
    i32(v4 + 0x1C) = 0;
    i32(v4 + 4) = 0;
    f32(v4 + 8) = -999.0f;
    i32(v4 + 0x10) = 0;
    f32(v8 + 8) = -999.0f;
    i32(v8 + 0x20) = 0;
    i32(v8 + 0x18) = 0;
    i32(v8 + 0xC) = 0;
    i32(v8 + 0x1C) = 0;
    i32(v8 + 4) = 0;
    i32(v8 + 0x10) = 0;
    return ret(v2);
}
DECOMP_PORT(00268660, kDiffNoResult)

// CrowdEnd
static void decomp_002686E0(void) {
    Frame frame(0x30);
    int32_t v8 = result();
    int32_t v5 = i32(0x3D72C0);
    if (v5 != 0) v8 = call(f_00268888, 0x268704, v5, 3);
    i32(0x3D72C0) = 0;
    int32_t v12 = i32(0x3D72C4);
    if (v12 != 0) v8 = call(f_00268888, 0x268720, v12, 3);
    i32(0x3D72C4) = 0;
    int32_t v17 = i32(0x3D72C8);
    if (v17 == 0) {
        i32(0x3D72C8) = 0;
    } else {
        v8 = call(f_00268888, 0x26873C, v17, 3);
        i32(0x3D72C8) = 0;
    }
    return ret(v8);
}
DECOMP_PORT(002686E0, kDiffNoResult)

// CrowdRampVolume
static void decomp_00268758(void) {
    const int32_t self = arg(0);
    return ret_f(f32(self + 0x1C) * f32(0x3D72BC) * f32(0x3D72B8), 0x3D0000);
}
DECOMP_PORT(00268758, kDiffFloatRet | kDiffNoResult)

// CrowdRampSet
static void decomp_00268778(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v1;
    Num r4;
    Num r5;
    Num r20;
    int32_t v21;
    Num r10;
    int32_t v11;
    v1 = i32(self);
    if (v1 == 0) return ret(0x3D0000);
    r4 = f32(kRaceClock);
    r5 = f32(v1 + 4);
    f32(self + 0xC) = x2;
    f32(self + 0x18) = r5;
    if (!(f32(self + 8) < r4)) {
        f32(self + 4) = r4;
    } else {
        f32(self + 4) = r4 + x0;
    }
    r10 = f32(self + 4);
    v11 = 1;
    f32(self + 8) = r10 + x1;
    if (b != 1) {
        v11 = 2;
        if (b >= 2) {
            v21 = b == v11;
            v11 = 3;
            if (v21 != 0) {
                r20 = r10 + 0.75f;
                goto L268808;
            }
            if (b == v11) {
                r20 = r10 + 0.1f;
                goto L268808;
            }
        } else if (b == 0) {
            r20 = r10 + 2.25f;
            goto L268808;
        }
        return tail(f_00331DF0, 0x40F680 /* "crowd.cpp: There is no ramp type %d" */, b, x0, x1, x2);
    }
    r20 = r10 + 1.5f;
L268808:
    f32(self + 0x10) = r20;
    return ret(v11);
}
DECOMP_PORT(00268778, 0)

// CrowdRampClear
static void decomp_00268858(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v4
    i32(self + 0x20) = 0;
    f32(self + 8) = -999.0f;
    i32(self + 0x18) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 4) = 0;
    i32(self + 0x10) = 0;
    return;
}
DECOMP_PORT(00268858, kDiffNoResult)

// CrowdRampDestroy
static void decomp_00268888(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) {
        call_at(i32(i32(v7 + 0x80) + 8), 0x2688B8, v7, 3);
        i32(self) = 0;
    }
    int32_t v17 = b & 1;
    if (v17 == 0) return ret(v17);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00268888, kDiffNoResult)

// CrowdRandomSwitch
static void decomp_002688F0(void) {
    return tail(f_0012ED60, 1);
}
DECOMP_PORT(002688F0, kDiffNoResult)

// CrowdNewRamp
static void decomp_002688F8(void) {
    Frame frame(0x80);
    int32_t v16;
    int32_t v28;
    int32_t v3 = i32(0x3C4190);
    if ((v3 & 1) != 0) {
        v16 = 0x19;
        if ((v3 & 0x200) != 0) return ret(v16);
    }
    if ((uint32_t)i32(0x3D72F8) >= (uint32_t)0xC) {
        i32(0x3D72F8) = 0;
        int32_t v23 = 0;
        int32_t v26 = 0;
        for (;;) {
            int32_t v27 = v26 + 0x3D7310;
            i32(v27) = v23;
            if (v23 <= 0) {
                v28 = v23 + 1;
            } else {
                v28 = v23 + 1;
                int32_t roll = call(f_0012F4F0, 0x26898C, 6, v28);
                int32_t v35 = i32(v27);
                int32_t v36 = roll * 4 + 0x3D7310;
                i32(v27) = i32(v36);
                i32(v36) = v35;
            }
            v23 = v28;
            v26 = v23 * 4;
            if (v23 >= 0xC) {
                int32_t v40 = i32(0x3D7310);
                if (v40 != i32(0x3D72FC)) break;
                int32_t v43 = i32(0x3D733C);
                i32(0x3D733C) = v40;
                i32(0x3D7310) = v43;
                break;
            }
        }
    }
    int32_t v44 = i32(0x3D72F8);
    int32_t v50 = i32(v44 * 4 + 0x3D7310);
    i32(0x3D72F8) = v44 + 1;
    i32(0x3D72FC) = v50;
    v16 = i32(v50 * 4 + 0x40F7F0);
    return ret(v16);
}
DECOMP_PORT(002688F8, 0)

// CrowdExcitement
static void decomp_00268A40(void) {
    Frame frame(0x20);
    Num r20;
    Num r2 = race_music::fade_to();
    Num r5 = race_music::fade_from();
    Num r9 = 2.0f;
    if (r2 < r5) r9 = 1.0f;
    Num r14 = f32(0x3D7308);
    Num r15 = race_music::fade_began();
    if (r14 < r15) {
        r20 = r2;
    } else {
        Num r18 = r15 + r9;
        if (!(r18 < r14)) {
            r20 = r5 + (r2 - r5) * max(0.0f, min((r14 - r15) / (r18 - r15), 1.0f));
        } else {
            r20 = r2;
        }
    }
    call(f_0012ED68, 0x268AEC, 1, Num(r20 * race_music::loudness()));
    race_music::volume() = r20;
    return ret(0x3D0000);
}
DECOMP_PORT(00268A40, kDiffNoResult)
