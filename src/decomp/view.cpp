// The view: screen shape, viewports, projection, what is in sight, light, fog and simple shapes.
// It keeps the camera, the field of view, the planes that decide what is in sight, light and fog. Settings: display_type, ctr_adjust_x,
// ctr_adjust_y.
// Names it looks up (settings, widgets, parts): display_type, ctr_adjust_x, ctr_adjust_y.
// Memory it takes, bytes: "DrawListWrapper::pool" 36.
// State: 0x4CD398, 0x3DD668, 0x4CD3A4, 0x3DD66C, 0x4CD468, 0x4CD3A0, 0x4CD364, 0x3DC978, 0x3DD658, 0x4CD320.
// Called by: particle_systems, ui_windows, particles, race_screens, menu_save_names, race_loop, pictures, backdrops, menu_main.
// Native code around it: game_patches.cpp, hle_camera.cpp, hle_lod.cpp, hle_paintkit.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_0012FBC0(void), f_0012FBE0(void), f_0012FCF0(void), f_001373C0(void);
void f_00137450(void), f_001377C0(void), f_00137838(void), f_001379B0(void), f_00331E48(void), f_0034CA38(void), f_0034CC38(void);
void f_0034CC60(void), f_0034D088(void), f_0034D1F8(void), f_0034D328(void), f_0034D7D0(void), f_0034D8A0(void), f_0034D988(void);
void f_0034D9A8(void), f_0034DEC0(void), f_0034DFE0(void), f_0034E120(void), f_0034E198(void), f_0034E308(void), f_0034E530(void);
void f_0034ED28(void), f_0034EE70(void), f_0034EEB8(void), f_0034F028(void), f_0034F0C0(void), f_0034F710(void), f_0034F760(void);
void f_003514F0(void), f_003534D8(void), f_00353568(void), f_00353A20(void), f_00354C60(void), f_00355068(void), f_0035CAA0(void);
void f_0035CB88(void), f_0035DF10(void), f_0035E0A0(void), f_0035E120(void), f_0035E1A0(void), f_0035E1C8(void), f_0035E1E8(void);
void f_0035E848(void), f_0035E880(void), f_00361708(void), f_00361BC8(void), f_00361EC0(void), f_003647C8(void), f_00364930(void);
void f_00365308(void), f_00365428(void), f_00365478(void), f_003654E0(void), f_00365510(void), f_00365540(void), f_0039B7A8(void);
void f_0039BB28(void), f_0039BD68(void), f_0039BE58(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// DisplaySetAspectMode
static void decomp_0034D328(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v29;
    i32(0x3DD660) = self;
    if (call(f_001379B0, 0x34D358) != 0) call(f_001377C0, 0x34D370, 1, 0x4286E0 /* "display_type" */, i32(0x3DD660));
    f32(0x3DD65C) = 1.0f;
    f32(0x3DD658) = 1.0f;
    i32(0x3DD64C) = 0;
    i32(0x3DD650) = 0;
    if (self == 1) {
        v29 = call(f_00331E48, 0x34D400, 0x428720 /* "mr: widescreen mode" */);
        i32(0x3DD64C) = 1;
    } else {
        v29 = self < 2;
        if (v29 != 0) {
            if (self == 0) return tail(frame, f_00331E48, 0x428710 /* "mr: normal mode" */);
            return ret(v29);
        }
        v29 = 2;
        if (self != 2) return ret(v29);
        v29 = call(f_00331E48, 0x34D41C, 0x428738 /* "mr: letterbox mode" */);
        i32(0x3DD650) = 1;
        f32(0x3DD65C) = 0.75f;
    }
    f32(0x3DD658) = 0.75f;
    return ret(v29);
}
DECOMP_PORT_INSIDE(0034D328, kDiffNoResult)

static void decomp_0034D458(void) {
    Frame frame(0x30);
    f32(0x4CD2F8) = 1.0f;
    i32(0x4CD31C) = 0;
    i32(0x4CD324) = 0;
    i32(0x4CD2FC) = 0;
    i32(0x4CD300) = 0;
    i32(0x4CD304) = 0;
    f32(0x4CD308) = 1.0f;
    i32(0x4CD30C) = 0;
    i32(0x4CD310) = 0;
    i32(0x4CD314) = 0;
    f32(0x4CD318) = 1.0f;
    i32(0x4CD394) = 0xA;
    i32(0x4CD388) = 0;
    i32(0x4CD38C) = 0;
    i32(0x4CD390) = 0xA;
    i32(0x4CD320) = 0;
    call(f_0034D1F8, 0x34D4D4);
    i32(0x4CD360) = 0;
    call(f_0034E530, 0x34D4F8, Num(1.0f), Num(100.0f), Num(1.308997f));
    i32(0x4CD470) = 0;
    i32(0x4CD468) = 0;
    i8(0x4CD46C) = 0;
    call(f_00365428, 0x34D520, 0xC9, 0xC9, 0xEB);
    call(f_0034CC38, 0x34D528);
    i32(0x3DD660) = 0;
    int32_t v42 = call(f_001379B0, 0x34D538);
    if (v42 != 0) {
        call(f_00137838, 0x34D550, 1, 0x4286E0 /* "display_type" */, 0x3DD660);
        v42 = call(f_00137450, 0x34D564, 0x428750, 0x34FCB8);
        i32(0x3DD664) = v42;
    }
    return ret(v42);
}
DECOMP_PORT(0034D458, kDiffNoResult)

static void decomp_0034D580(void) {
    Frame frame(0x20);
    if (call(f_001379B0, 0x34D590) != 0) {
        call(f_001373C0, 0x34D5A8, i32(0x3DD664), 0x34FCB8);
        i32(0x3DD664) = -1;
    }
    return tail(frame, f_0034D088);
}
DECOMP_PORT(0034D580, kDiffNoResult)

static void decomp_0034D5C0(void) {
    Frame frame(0x10);
    i32(0x4CD468) = 1;
    call(f_003534D8, 0x34D5D8);
    call(f_0035E880, 0x34D5E0);
    return tail(frame, f_0034F0C0);
}
DECOMP_PORT(0034D5C0, kDiffNoResult)

static void decomp_0034D5F0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v2;
    Num r9;
    Num r12;
    Num r77;
    Num r78;
    Num r76;
    Num r16;
    Num r19;
    Num r20;
    Num r24;
    Num r28;
    Num r29;
    Num r30;
    Num r31;
    Num r34;
    Num r35;
    Num r42;
    Num r43;
    Num r44;
    Num r51;
    Num r53;
    Num r54;
    Num r60;
    Num r61;
    Num r62;
    Num r63;
    v2 = i32(b + 8);
    u64(self + 0x24) = u64(b);
    i32(self + 0x2C) = v2;
    r9 = f32(b);
    r12 = f32(c);
    f32(frame.sp + 4) = 1.0f;
    i32(frame.sp) = 0;
    i32(frame.sp + 8) = 0;
    f32(self + 0x18) = r12 - r9;
    r16 = f32(c + 4) - f32(b + 4);
    f32(self + 0x1C) = r16;
    r19 = f32(c + 8) - f32(b + 8);
    f32(self + 0x20) = r19;
    r20 = f32(self + 0x18);
    r24 = rsqrt(1.0f, r20 * r20 + r16 * r16 + r19 * r19);
    f32(self + 0x18) = r20 * r24;
    r28 = f32(self + 0x1C) * r24;
    r29 = f32(self + 0x20) * r24;
    f32(self + 0x1C) = r28;
    f32(self + 0x20) = r29;
    if (self != frame.sp) {
        r30 = f32(frame.sp + 4);
        if (self != self + 0x18) {
            r31 = f32(frame.sp + 8);
            r34 = f32(frame.sp);
            f32(self) = r30 * r29 - r31 * r28;
            r35 = f32(self + 0x18);
            f32(self + 4) = r31 * r35 - r34 * f32(self + 0x20);
            f32(self + 8) = r34 * f32(self + 0x1C) - r30 * r35;
            goto L34D708;
        }
    }
    r42 = f32(frame.sp + 4);
    r43 = f32(frame.sp + 8);
    r44 = f32(frame.sp);
    r35 = f32(self + 0x18);
    f32(self) = r42 * r29 - r43 * r28;
    f32(self + 4) = r43 * r35 - r44 * r29;
    f32(self + 8) = r44 * r28 - r42 * r35;
L34D708:
    r51 = f32(self);
    r53 = f32(self + 4);
    r54 = f32(self + 8);
    r60 = rsqrt(1.0f, r51 * r51 + r53 * r53 + r54 * r54);
    r61 = r51 * r60;
    r62 = r54 * r60;
    r63 = r53 * r60;
    f32(self) = r61;
    f32(self + 8) = r62;
    f32(self + 4) = r63;
    if (self + 0xC != self + 0x18 && self + 0xC != self) {
        f32(self + 0xC) = f32(self + 0x1C) * r62 - f32(self + 0x20) * r63;
        f32(self + 0x10) = f32(self + 0x20) * r61 - r35 * r62;
        r76 = f32(self + 0x18) * f32(self + 4) - f32(self + 0x1C) * f32(self);
        f32(self + 0x14) = r76;
    } else {
        r77 = f32(self + 0x20);
        r78 = f32(self + 0x1C);
        r76 = r78 * r62 - r77 * r63;
        f32(self + 0xC) = r76;
        f32(self + 0x14) = r35 * r63 - r78 * r61;
        f32(self + 0x10) = r77 * r61 - r35 * r62;
    }
    return ret_f(r76, self + 0x18);
}
DECOMP_PORT(0034D5F0, kDiffFloatRet)

static void decomp_0034D7D0(void) {
    const int32_t self = arg(0);
    uint64_t v4 = u64(self + 8);
    uint64_t v5 = u64(self + 0x10);
    u64(0x4CD2F8) = u64(self);
    u64(0x4CD300) = v4;
    u64(0x4CD308) = v5;
    uint64_t v7 = u64(self + 0x20);
    uint64_t v8 = u64(self + 0x28);
    u64(0x4CD310) = u64(self + 0x18);
    u64(0x4CD318) = v7;
    u64(0x4CD320) = v8;
    return tail(f_0035E0A0, 0x4CD2F8);
}
DECOMP_PORT(0034D7D0, 0)

static void decomp_0034D840(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13 = call(f_0034D8A0, 0x34D86C, i32(self), i32(self + 4), i32(self + 8), i32(self + 0xC));
    if ((b & 1) == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0034D840, 0)

static void decomp_0034D988(void) {
    const int32_t self = arg(0);
    return tail(f_0035E1A0, self & 1, Num(f32(0x3DD63C)), Num(f32(0x3DD640)), Num(f32(0x3DD644)));
}
DECOMP_PORT(0034D988, kDiffNoResult)

static void decomp_0034D9A8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    Num r35;
    int32_t v2 = i32(0x3DC978);
    i32(0x4CD364) = 1;
    u64(0x4CD328) = u64(0x4CD2F8);
    u64(0x4CD330) = u64(0x4CD300);
    u64(0x4CD338) = u64(0x4CD308);
    u64(0x4CD340) = u64(0x4CD310);
    u64(0x4CD348) = u64(0x4CD318);
    u64(0x4CD350) = u64(0x4CD320);
    Num r29 = to_float((v2 + (int32_t)((uint32_t)v2 >> 0x1F)) >> 1) / f32(0x4CD378);
    if (i32(0x4CD474) != 0) {
        r35 = 1.0f;
    } else {
        Num r34 = 1.0f / f32(0x3DD658);
        r35 = r34;
        r29 *= r34;
    }
    int32_t v38 = i32(0x3DC978);
    int32_t v39 = i32(0x3DC97C);
    f32(frame.sp) = r35;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = -1.0f;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp + 0x24) = to_float((v38 + (int32_t)((uint32_t)v38 >> 0x1F)) >> 1);
    f32(frame.sp + 0x28) = to_float((v39 + (int32_t)((uint32_t)v39 >> 0x1F)) >> 1);
    f32(frame.sp + 0x2C) = -r29;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    call(f_0034D7D0, 0x34DB20, frame.sp);
    call(f_0034CC38, 0x34DB28);
    call(f_0034F760, 0x34DB30);
    if (call(f_00355068, 0x34DB38, self) != 0) call(f_0034DEC0, 0x34DB48, 0x80);
    call(f_003514F0, 0x34DB50, self);
    i32(0x4CD468) = 2;
    return ret(2);
}
DECOMP_PORT(0034D9A8, kDiffNoResult)

static void decomp_0034DB70(void) {
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    return tail(f_0035CAA0, self, kKeep, c, d);
}
DECOMP_PORT(0034DB70, 0)

static void decomp_0034DB78(void) {
    const int32_t self = arg(0);
    return tail(f_0035CB88, self);
}
DECOMP_PORT(0034DB78, 0)

static void decomp_0034DB80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r11 = f32(self) - f32(0x4CD31C);
    f32(b) = r11;
    Num r14 = f32(self + 4) - f32(0x4CD320);
    f32(b + 4) = r14;
    Num r17 = f32(self + 8) - f32(0x4CD324);
    f32(b + 8) = r17;
    Num r23 = r11 * f32(0x4CD310) + r14 * f32(0x4CD314) + r17 * f32(0x4CD318);
    Num r30 = r11 * f32(0x4CD2F8) + r14 * f32(0x4CD2FC) + r17 * f32(0x4CD300);
    Num r36 = r11 * f32(0x4CD304) + r14 * f32(0x4CD308) + r17 * f32(0x4CD30C);
    f32(b) = r30;
    f32(b + 4) = r36;
    f32(b + 8) = r23;
    if (!(0.1f < r23)) return ret(0);
    Num r40 = f32(0x4CD36C);
    Num r42 = 1.0f / r23;
    int32_t v46 = i32(0x3DC978);
    int32_t v48 = i32(0x3DC97C);
    f32(b) = r30 * (f32(0x4CD368) * r42) + to_float((v46 + (int32_t)((uint32_t)v46 >> 0x1F)) >> 1);
    f32(b + 4) = r36 * (r40 * r42) + to_float((v48 + (int32_t)((uint32_t)v48 >> 0x1F)) >> 1);
    return ret(1);
}
DECOMP_PORT(0034DB80, 0)

static void decomp_0034DCB8(void) {
    Frame frame(0x30);
    i32(0x4CD468) = 2;
    call(f_0034F710, 0x34DCDC);
    i32(0x4CD468) = 1;
    if (i32(0x4CD364) != 0) call(f_0034D7D0, 0x34DCF8, 0x4CD328);
    i32(0x4CD364) = 0;
    return tail(frame, f_0034F710);
}
DECOMP_PORT(0034DCB8, 0)

static void decomp_0034DD10(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    int32_t v36 = call(f_0035DF10, 0x34DD7C, 4);
    if (v36 == 0) return ret(v36);
    Num r41 = to_float(c);
    Num r44 = to_float(b);
    Num r49 = to_float(self);
    Num r54 = to_float(d);
    call(f_00361708, 0x34DDD8, e, 0, r41, r44, Num(0.0f), x2, x1);
    call(f_00361708, 0x34DDF8, e, 0, r49, r44, Num(0.0f), x0, x1);
    call(f_00361708, 0x34DE18, e, 1, r41, r54, Num(0.0f), x2, x3);
    call(f_00361708, 0x34DE38, e, 1, r49, r54, Num(0.0f), x0, x3);
    return tail(frame, f_00361BC8);
}
DECOMP_PORT(0034DD10, kDiffNoResult)

static void decomp_0034DEC0(void) {
    const int32_t self = arg(0);
    i32(0x4CD39C) = i32(0x4CD39C) | self;
    if (self == 0x10) {
        int32_t v48 = i32(0x4CD398) | 0x1000;
        i32(0x4CD398) = v48;
        return ret(v48);
    }
    if (self < 0x11) {
        if (self == 2) {
            int32_t v21 = i32(0x4CD398) | 8;
            i32(0x4CD398) = v21;
            return ret(v21);
        }
        int32_t v13 = 4;
        if (self >= 3) {
            if (self == v13) {
                int32_t v19 = i32(0x4CD398) | 0x40;
                i32(0x4CD398) = v19;
                return ret(v19);
            }
            v13 = i32(0x4CD398);
            if (self == 8) {
                int32_t v17 = v13 | 0x80;
                i32(0x4CD398) = v17;
                return ret(v17);
            }
        }
        return ret(v13);
    }
    if (self == 0x100) {
        int32_t v46 = i32(0x4CD398) | 0x400;
        i32(0x4CD398) = v46;
        return ret(v46);
    }
    if (self >= 0x101) {
        if (self == 0x200) {
            i32(0x4CD398) = i32(0x4CD398) | 0x800;
            return tail(f_0034F028);
        }
        int32_t v38 = i32(0x4CD398);
        if (self != 0x400) return ret(v38);
        int32_t v39 = v38 | 2;
        i32(0x4CD398) = v39;
        return ret(v39);
    }
    if (self == 0x20) {
        int32_t v33 = i32(0x4CD398) | 0x100;
        i32(0x4CD398) = v33;
        return ret(v33);
    }
    int32_t v30 = i32(0x4CD398);
    if (self != 0x80) return ret(v30);
    int32_t v31 = v30 | 1;
    i32(0x4CD398) = v31;
    return ret(v31);
}
DECOMP_PORT(0034DEC0, 0)

static void decomp_0034DFE0(void) {
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v37;
    int32_t v14;
    i32(0x4CD39C) = i32(0x4CD39C) & ~self;
    if (self == 0x10) {
        v14 = i32(0x4CD398);
        v18 = -4097;
    } else {
        if (self >= 0x11) {
            if (self == 0x100) {
                v14 = i32(0x4CD398);
                v18 = -1025;
            } else if (self >= 0x101) {
                if (self == 0x200) {
                    i32(0x4CD398) = i32(0x4CD398) & -2049;
                    return tail(f_0034F028);
                }
                v14 = i32(0x4CD398);
                if (self != 0x400) return ret(v14);
                v18 = -3;
            } else if (self == 0x20) {
                v14 = i32(0x4CD398);
                v18 = -257;
            } else {
                v14 = i32(0x4CD398);
                if (self != 0x80) return ret(v14);
                v18 = -2;
            }
        } else {
            if (self != 2) {
                v14 = 4;
                if (self >= 3) {
                    if (self == v14) {
                        v14 = i32(0x4CD398);
                        v18 = -65;
                        goto L34E088;
                    }
                    v14 = i32(0x4CD398);
                    if (self == 8) {
                        v18 = -129;
                        goto L34E088;
                    }
                }
                return ret(v14);
            }
            v14 = i32(0x4CD398);
            v18 = -9;
        }
    }
L34E088:
    v37 = v14 & v18;
    i32(0x4CD398) = v37;
    return ret(v37);
}
DECOMP_PORT(0034DFE0, kDiffNoResult)

static void decomp_0034E0F0(void) {
    const int32_t self = arg(0);
    if ((uint32_t)(self + 2) < (uint32_t)2) {
        i32(0x4CD474) = 0;
    } else {
        i32(0x4CD474) = 1;
    }
    return tail(f_00354C60, self);
}
DECOMP_PORT(0034E0F0, kDiffNoResult)

static void decomp_0034E120(void) {
    Frame frame(0x10);
    int32_t v2 = i32(0x4CD3A4);
    i32(0x4CD3A4) = v2 + 1;
    int32_t v13 = v2 * 0xC + 0x4CD3A8;
    int32_t v16 = i32(0x4CD3A0);
    u64(v13) = u64(0x4CD398);
    i32(v13 + 8) = v16;
    call(f_0034DFE0, 0x34E174, 4);
    call(f_0034DFE0, 0x34E17C, 8);
    call(f_0034DEC0, 0x34E184, 0x80);
    return tail(frame, f_0034D9A8, -1);
}
DECOMP_PORT(0034E120, kDiffNoResult)

static void decomp_0034E198(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v24 = call(f_0035DF10, 0x34E1E4, 4);
    if (v24 == 0) return ret(v24);
    Num r29 = to_float(c);
    Num r32 = to_float(b);
    Num r36 = to_float(self);
    call(f_00361708, 0x34E234, e, 0, r29, r32, Num(0.0f), Num(0.0f), Num(0.0f));
    Num r46 = to_float(d);
    call(f_00361708, 0x34E260, e, 0, r36, r32, Num(0.0f), Num(0.0f), Num(0.0f));
    call(f_00361708, 0x34E280, e, 1, r29, r46, Num(0.0f), Num(0.0f), Num(0.0f));
    call(f_00361708, 0x34E2A0, e, 1, r36, r46, Num(0.0f), Num(0.0f), Num(0.0f));
    return tail(frame, f_00361BC8);
}
DECOMP_PORT(0034E198, kDiffNoResult)

// FrustumTestSphere
static void decomp_0034E308(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v61;
    Num r2 = f32(0x4CD370);
    int32_t v14 = 0;
    Num r16 = f32(self + 4) - f32(0x4CD320);
    Num r18 = f32(self) - f32(0x4CD31C);
    Num r21 = f32(self + 8) - f32(0x4CD324);
    Num r25 = r18 * f32(0x4CD310) + r16 * f32(0x4CD314) + r21 * f32(0x4CD318);
    f32(frame.sp) = r18;
    f32(frame.sp + 4) = r16;
    f32(frame.sp + 8) = r21;
    if (!(r25 < r2 - x0)) {
        Num r28 = f32(0x4CD374);
        if (r28 + x0 < r25) {
            v61 = 0;
            return ret(v61);
        }
        if (r2 + x0 + 0.1f < r25 && r25 < r28 - x0) v14 = 1;
        Num r45 = x0 * f32(0x4CD380);
        Num r48 = f32(frame.sp);
        Num r50 = f32(frame.sp + 4);
        Num r51 = max(r25 * f32(0x4CD378), 0.0f);
        Num r53 = f32(frame.sp + 8);
        Num r54 = r51 + r45;
        Num r59 = abs(r48 * f32(0x4CD2F8) + r50 * f32(0x4CD2FC) + r53 * f32(0x4CD300));
        v61 = 0;
        if (r54 < r59) return ret(v61);
        Num r69 = r51 * 6.3984375f - r45 * f32(0x4CD384);
        if (r59 < r69) ++v14;
        Num r78 = abs(r48 * f32(0x4CD304) + r50 * f32(0x4CD308) + r53 * f32(0x4CD30C));
        if (!(r54 < r78)) {
            if (r78 < r69) ++v14;
            int32_t v81 = v14 ^ 3;
            if (b != 0) i32(b) = v81 != 0;
            v61 = 1;
            if (c == 0) return ret(v61);
            f32(c) = r25 - x0;
            return ret(v61);
        }
    }
    v61 = 0;
    return ret(v61);
}
DECOMP_PORT_INSIDE(0034E308, 0)

static void decomp_0034E4D8(void) {
    const Num x0 = arg_f(0);
    Num r2 = f32(0x4CD370);
    Num r5 = f32(0x4CD374);
    Num r7 = r2 * x0;
    Num r9 = r5 * x0;
    f32(0x4CD480) = r2;
    f32(0x4CD370) = r7;
    f32(0x4CD374) = r9;
    f32(0x4CD484) = r5;
    return tail(f_0034E530, r7, r9, Num(f32(0x4CD488)));
}
DECOMP_PORT(0034E4D8, kDiffNoResult)

static void decomp_0034E518(void) {
    return tail(f_0034E530, Num(f32(0x4CD480)), Num(f32(0x4CD484)), Num(f32(0x4CD488)));
}
DECOMP_PORT(0034E518, kDiffNoResult)

// ProjectionSetPerspective
static void decomp_0034E530(void) {
    Frame frame(0xA0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v132;
    Num r134;
    Num r8 = x2;
    f32(0x4CD488) = r8;
    if (i32(0x4CD474) == 0 && !(abs(f32(0x3DD658) - 1.0f) <= 1.1920929e-07f)) {
        Num r40 = call_f(f_0039BE58, 0x34E5D4, Num(r8 * 0.5f));
        Num r45 = call_f(f_0039B7A8, 0x34E5E0, Num(r40 / f32(0x3DD658)));
        r8 = r45 + r45;
    }
    f32(0x4CD370) = x0;
    Num r50 = r8 * 0.5f;
    f32(0x4CD374) = x1;
    Num r62 = call_f(f_0039BD68, 0x34E628, r50);
    Num r68 = call_f(f_0039BB28, 0x34E638, r50);
    Num r70 = r68 / r62;
    Num r74 = to_float(i32(0x3DC978));
    Num r76 = to_float(i32(0x3DC97C));
    Num r78 = r62 / r68;
    f32(0x4CD37C) = r62;
    f32(0x3DD670) = r78;
    f32(0x4CD378) = r78;
    f32(0x4CD368) = r70 * r74 * 0.5f;
    f32(0x4CD36C) = -r70 * r76 * (r74 * 0.5f) / r76;
    f32(0x4CD380) = 1.0f / call_f(f_0039BD68, 0x34E6A4, Num(1.5707964f - r50));
    Num r101 = call_f(f_0039B7A8, 0x34E6C8, Num(f32(0x4CD378) * 6.3984375f));
    Num r105 = call_f(f_0039BD68, 0x34E6D0, Num(1.5707964f - r101));
    f32(0x4CD384) = 1.0f / r105 / f32(0x4CD380);
    call(f_0035E120, 0x34E718, Num(f32(0x4CD370)), Num(f32(0x4CD374)), r8);
    call(f_00353A20, 0x34E728, i32(0x4CD390), Num(f32(0x4CD378)));
    call(f_0039BE58, 0x34E73C, Num(0.8508481f));
    v132 = result();
    r134 = result_f();
    f32(0x3DD638) = f32(0x4CD378) / r134;
    return ret(v132);
}
DECOMP_PORT_INSIDE(0034E530, 0)

static void decomp_0034E788(void) {
    Frame frame(0x30);
    const Num x0 = arg_f(0);
    if (x0 < 0.999f) call(f_0034DEC0, 0x34E7C8, 0x80);
    call(f_0034CA38, 0x34E7D0);
    return tail(frame, f_00365510, x0);
}
DECOMP_PORT(0034E788, kDiffNoResult)

static void decomp_0034E7E8(void) {
    Frame frame(0x10);
    call(f_0034DFE0, 0x34E7F8, 0x80);
    call(f_0034CA38, 0x34E800);
    return tail(frame, f_00365510, Num(1.0f));
}
DECOMP_PORT(0034E7E8, 0)

static void decomp_0034E818(void) {
    return tail(f_0034DEC0, 0x80);
}
DECOMP_PORT(0034E818, kDiffNoResult)

static void decomp_0034E820(void) {
    const int32_t self = arg(0);
    if (self != 0) return tail(f_00365428, 0, 0, 0);
    return tail(f_00365428, 0xC9, 0xC9, 0xEB);
}
DECOMP_PORT(0034E820, kDiffNoResult)

static void decomp_0034E8C8(void) {
    return tail(f_0034F028);
}
DECOMP_PORT(0034E8C8, kDiffNoResult)

// PillarboxDraw
static void decomp_0034E8D0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v43;
    int32_t v47;
    int32_t v57;
    int32_t v60;
    int32_t v64;
    int32_t v74;
    int32_t v77;
    int32_t v97;
    int32_t v116;
    int32_t v125;
    int32_t v126;
    int32_t v129;
    int32_t v132;
    int32_t v135;
    int32_t v145;
    int32_t v147;
    int32_t v151;
    int32_t v161;
    int32_t v164;
    int32_t v184;
    int32_t v203;
    int32_t v210;
    int32_t v211;
    int32_t v215;
    int32_t v218;
    i32(0x4CD474) = 1;
    if (i32(0x3DD650) != 0) {
        call(f_0034D8A0, 0x34E934, 0, 0, i32(0x3DC978), i32(0x3DC97C));
        call(f_0034D988, 0x34E93C, 2);
        call(f_0034E530, 0x34E95C, Num(f32(0x4CD370)), Num(f32(0x4CD374)), Num(1.5707965f));
    }
    v43 = i32(0x3DD650);
    if (i32(0x3DD64C) != 0 || v43 != 0) {
        if (self != 0) {
            v47 = i32(0x3DC978);
            v57 = v47 - to_int(to_float(v47) * f32(0x3DD658) + 0.5f);
            v60 = (v57 + (int32_t)((uint32_t)v57 >> 0x1F)) >> 1;
            v43 = i32(0x3DD650);
            if (v60 < 2) goto L34EAEC;
            v64 = i32(0x4CD3A4);
            i32(0x4CD3A4) = v64 + 1;
            v74 = v64 * 0xC + 0x4CD3A8;
            v77 = i32(0x4CD3A0);
            u64(v74) = u64(0x4CD398);
            i32(v74 + 8) = v77;
            call(f_0034DFE0, 0x34EA24, 4);
            call(f_0034DFE0, 0x34EA2C, 8);
            call(f_0034E120, 0x34EA34);
            call(f_0034E198, 0x34EA4C, 0, 0, v60, i32(0x3DC97C), (int32_t)0xFF000000u);
            v97 = i32(0x3DC978);
            call(f_0034E198, 0x34EA64, v97 - v60, 0, v97, i32(0x3DC97C), (int32_t)0xFF000000u);
            call(f_0034F710, 0x34EA6C);
            i32(0x4CD468) = 1;
            if (i32(0x4CD364) != 0) call(f_0034D7D0, 0x34EA8C, 0x4CD328);
            v116 = i32(0x4CD3A4);
            i32(0x4CD364) = 0;
            i32(0x4CD3A4) = v116 - 2;
            v125 = v116 * 0xC + 0x4CD39C;
            v126 = v116 * 0xC + 0x4CD390;
            v129 = i32(v125 + 8);
            u64(0x4CD398) = u64(v125);
            i32(0x4CD3A0) = v129;
            v132 = i32(v126 + 8);
            u64(0x4CD398) = u64(v126);
            i32(0x4CD3A0) = v132;
        }
        v43 = i32(0x3DD650);
L34EAEC:
        if (v43 != 0) {
            v135 = i32(0x3DC97C);
            v145 = v135 - to_int(to_float(v135) * f32(0x3DD65C) + 0.5f);
            v43 = v145 + (int32_t)((uint32_t)v145 >> 0x1F);
            v147 = v43 >> 1;
            if (v147 >= 2) {
                v151 = i32(0x4CD3A4);
                i32(0x4CD3A4) = v151 + 1;
                v161 = v151 * 0xC + 0x4CD3A8;
                v164 = i32(0x4CD3A0);
                u64(v161) = u64(0x4CD398);
                i32(v161 + 8) = v164;
                call(f_0034DFE0, 0x34EB9C, 4);
                call(f_0034DFE0, 0x34EBA4, 8);
                call(f_0034E120, 0x34EBAC);
                call(f_0034E198, 0x34EBC4, 0, 0, i32(0x3DC978), v147, (int32_t)0xFF000000u);
                v184 = i32(0x3DC97C);
                call(f_0034E198, 0x34EBDC, 0, v184 - v147, i32(0x3DC978), v184, (int32_t)0xFF000000u);
                call(f_0034F710, 0x34EBE4);
                i32(0x4CD468) = 1;
                if (i32(0x4CD364) != 0) call(f_0034D7D0, 0x34EC04, 0x4CD328);
                v203 = i32(0x4CD3A4);
                i32(0x4CD364) = 0;
                v43 = v203 - 2;
                v210 = v43 * 0xC;
                i32(0x4CD3A4) = v43;
                v211 = v203 * 0xC + 0x4CD39C;
                v215 = i32(v211 + 8);
                u64(0x4CD398) = u64(v211);
                i32(0x4CD3A0) = v215;
                v218 = i32(v210 + 0x4CD3B0);
                u64(0x4CD398) = u64(v210 + 0x4CD3A8);
                i32(0x4CD3A0) = v218;
            }
        }
    }
    i32(0x4CD474) = 0;
    return ret(v43);
}
DECOMP_PORT_INSIDE(0034E8D0, kDiffNoResult)

static void decomp_0034EC98(void) {
    Frame frame(0x40);
    if (i32(0x3DD66C) == 0) {
        int32_t v13 = call(f_0012E870, 0x34ECD0, 0x24, 0x428758 /* "DrawListWrapper::pool" */);
        i32(0x3DD668) = call(f_0012FCF0, 0x34ECE4, v13, 0x428758 /* "DrawListWrapper::pool" */, 0x10, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x34ECF8, i32(0x3DD668));
    int32_t v28 = i32(0x3DD66C);
    if (v24 != 0) i32(0x3DD66C) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3DD668), v24);
}
DECOMP_PORT(0034EC98, 0)

static void decomp_0034ED28(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    if (i32(self + 0x14) != 0) {
        Num r11 = f32(self + 4);
        f32(frame.sp) = x0;
        f32(frame.sp + 4) = x1;
        Num r13 = r11 - x0;
        f32(frame.sp + 8) = x2;
        Num r14 = f32(self + 0x10);
        f32(frame.sp + 0x10) = r13;
        Num r16 = f32(self + 8) - x1;
        f32(frame.sp + 0x14) = r16;
        Num r18 = f32(self + 0xC) - x2;
        Num r22 = sqrt(r13 * r13 + r16 * r16 + r18 * r18);
        f32(frame.sp + 0x18) = r18;
        if (r14 < r22) {
            Num r24 = x0 - r11;
            f32(frame.sp + 0x10) = r24;
            Num r30 = (r22 - r14) * 0.5f;
            Num r32 = x1 - f32(self + 8);
            f32(frame.sp + 0x14) = r32;
            Num r34 = x2 - f32(self + 0xC);
            Num r38 = rsqrt(1.0f, r24 * r24 + r32 * r32 + r34 * r34);
            Num r39 = r24 * r38;
            Num r41 = r32 * r38;
            f32(frame.sp + 0x10) = r39;
            f32(frame.sp + 0x18) = r34 * r38;
            f32(frame.sp + 0x14) = r41;
            f32(self + 4) = r11 + r39 * r30;
            f32(self + 8) = f32(self + 8) + r41 * r30;
            f32(self + 0xC) = f32(self + 0xC) + f32(frame.sp + 0x18) * r30;
            f32(self + 0x10) = (f32(self + 0x10) + r22) * 0.5f;
        }
    } else {
        f32(self + 4) = x0;
        f32(self + 0xC) = x2;
        f32(self + 8) = x1;
        i32(self + 0x10) = 0;
    }
    call(f_003647C8, 0x34EE50, i32(self), b, c, x0, x1, x2, x3, x4);
    int32_t v62 = i32(self + 0x14);
    i32(self + 0x14) = v62 + 1;
    return ret(v62 + 1);
}
DECOMP_PORT(0034ED28, kDiffNoResult)

static void decomp_0034F010(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    return tail(f_0034ED28, self, b, c, x0, x1, x2, x3, x4);
}
DECOMP_PORT(0034F010, kDiffNoResult)

static void decomp_0034F018(void) {
    const int32_t self = arg(0);
    return tail(f_0034EE70, self);
}
DECOMP_PORT(0034F018, kDiffNoResult)

static void decomp_0034F020(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0034EEB8, self, b);
}
DECOMP_PORT(0034F020, 0)

static void decomp_0034F028(void) {
    Frame frame(0x20);
    int32_t v8 = i32(0x4CD398);
    if (i32(0x4CD3A0) == 1) v8 &= -9;
    call(f_00365540, 0x34F060, v8);
    return tail(frame, f_003654E0, i32(0x4CD3A0) == 0);
}
DECOMP_PORT(0034F028, 0)

static void decomp_0034F078(void) {
    Frame frame(0x10);
    call(f_00119290, 0x34F08C, 0x4CD358);
    f32(0x4CD2F0) = 0.0f;
    f32(0x4CD2E8) = 0.0f;
    f32(0x4CD2EC) = -1.0f;
    return ret_f(0.0f, 0x4CD2E8);
}
DECOMP_PORT(0034F078, kDiffFloatRet)

static void decomp_0034F0C0(void) {
    Frame frame(0x20);
    call(f_003A5FD0, 0x34F0E0, 0x4CD398, 0, 0xC);
    i32(0x4CD398) = 0x630;
    call(f_0034DEC0, 0x34F0F0, 4);
    call(f_0034DEC0, 0x34F0F8, 8);
    i32(0x4CD3A4) = 0;
    return ret(0x4D0000);
}
DECOMP_PORT(0034F0C0, kDiffNoResult)

static void decomp_0034F110(void) {
    Frame frame(0x30);
    int32_t v19 = result();
    const int32_t self = arg(0);
    if (self != 0) {
        call(f_00361EC0, 0x34F134, i32(self));
        call(f_0012FBC0, 0x34F140, i32(0x3DD668), self);
        v19 = i32(0x3DD66C) - 1;
        i32(0x3DD66C) = v19;
        if (v19 == 0) {
            int32_t v20 = i32(0x3DD668);
            if (v20 == 0) {
                i32(0x3DD668) = 0;
            } else {
                v19 = call_at(i32(i32(v20 + 0x20) + 8), 0x34F170, v20, 3);
                i32(0x3DD668) = 0;
            }
        }
    }
    return ret(v19);
}
DECOMP_PORT(0034F110, kDiffNoResult)

static void decomp_0034F188(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    if (i32(0x3DD66C) == 0) {
        int32_t v16 = call(f_0012E870, 0x34F1C8, 0x24, 0x428758 /* "DrawListWrapper::pool" */);
        i32(0x3DD668) = call(f_0012FCF0, 0x34F1DC, v16, 0x428758 /* "DrawListWrapper::pool" */, 0x10, 0x18);
    }
    int32_t v27 = call(f_0012FBE0, 0x34F1F0, i32(0x3DD668));
    int32_t v31 = i32(0x3DD66C);
    if (v27 != 0) i32(0x3DD66C) = v31 + 1;
    int32_t v34 = call(f_00364930, 0x34F20C, self);
    i32(v27 + 4) = 0;
    i32(v27) = v34;
    i32(v27 + 0xC) = 0;
    i32(v27 + 8) = 0;
    i32(v27 + 0x10) = 0;
    i32(v27 + 0x14) = 0;
    return ret(v27);
}
DECOMP_PORT(0034F188, 0)

static void decomp_0034F248(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_00361EC0, 0x34F268, i32(self));
    if ((b & 1) != 0) {
        call(f_0012FBC0, 0x34F280, i32(0x3DD668), self);
        v10 = i32(0x3DD66C) - 1;
        i32(0x3DD66C) = v10;
        if (v10 == 0) {
            int32_t v23 = i32(0x3DD668);
            if (v23 == 0) {
                i32(0x3DD668) = 0;
            } else {
                v10 = call_at(i32(i32(v23 + 0x20) + 8), 0x34F2B0, v23, 3);
                i32(0x3DD668) = 0;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(0034F248, 0)

static void decomp_0034F2C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = call(f_00364930, 0x34F2E0, b);
    i32(self + 4) = 0;
    i32(self) = v8;
    i32(self + 0xC) = 0;
    i32(self + 8) = 0;
    i32(self + 0x10) = 0;
    i32(self + 0x14) = 0;
    return ret(self);
}
DECOMP_PORT(0034F2C8, 0)

static void decomp_0034F310(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3E0000;
    int32_t v6 = i32(0x3DD668);
    i32(0x3DD66C) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x34F340, v6, 3);
    i32(0x3DD668) = 0;
    return ret(v2);
}
DECOMP_PORT(0034F310, 0)

static void decomp_0034F358(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x34F374, i32(0x3DD668), self);
    int32_t v13 = i32(0x3DD66C) - 1;
    i32(0x3DD66C) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3DD668);
        if (v14 == 0) {
            i32(0x3DD668) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x34F3A4, v14, 3);
            i32(0x3DD668) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0034F358, 0)

static void decomp_0034F3B8(void) {
    Frame frame(0x40);
    if (i32(0x3DD66C) == 0) {
        int32_t v13 = call(f_0012E870, 0x34F3F0, 0x24, 0x428758 /* "DrawListWrapper::pool" */);
        i32(0x3DD668) = call(f_0012FCF0, 0x34F404, v13, 0x428758 /* "DrawListWrapper::pool" */, 0x10, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x34F418, i32(0x3DD668));
    int32_t v28 = i32(0x3DD66C);
    if (v24 != 0) i32(0x3DD66C) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(0034F3B8, 0)

static void decomp_0034F448(void) {
    return ret(i32(0x3DD654));
}
DECOMP_PORT(0034F448, 0)

static void decomp_0034F458(void) {
    return ret(i32(0x3DD650));
}
DECOMP_PORT(0034F458, 0)

static void decomp_0034F468(void) {
    return ret(i32(0x3DD64C));
}
DECOMP_PORT(0034F468, 0)

static void decomp_0034F478(void) {
    return ret_f(f32(0x3DD65C), 0x3E0000);
}
DECOMP_PORT(0034F478, kDiffFloatRet)

static void decomp_0034F488(void) {
    const Num x0 = arg_f(0);
    f32(0x3DD658) = x0;
    return ret(0x3E0000);
}
DECOMP_PORT(0034F488, kDiffNoResult)

static void decomp_0034F498(void) {
    return ret_f(f32(0x3DD658), 0x3E0000);
}
DECOMP_PORT(0034F498, kDiffFloatRet | kDiffNoResult)

static void decomp_0034F4A8(void) {
    Frame frame(0x10);
    const Num x0 = arg_f(0);
    int32_t v4;
    Num r6;
    call(f_00365308, 0x34F4B8, x0);
    v4 = result();
    r6 = result_f();
    return ret_f(r6, v4);
}
DECOMP_PORT(0034F4A8, kDiffFloatRet)

static void decomp_0034F4C8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v21;
    int32_t v7 = self & 0xFF;
    if (v7 == u8(0x4CD46C) && abs(x0 - f32(0x4CD470)) <= 1.1920929e-07f) {
        v21 = 1;
    } else {
        v21 = call(f_00365478, 0x34F53C);
        i8(0x4CD46C) = v7;
        f32(0x4CD470) = x0;
    }
    return ret(v21);
}
DECOMP_PORT(0034F4C8, 0)

static void decomp_0034F560(void) {
    return ret(0x4CD2E8);
}
DECOMP_PORT(0034F560, 0)

static void decomp_0034F5E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    f32(self) = f32(0x4CD378);
    f32(b) = f32(0x4CD370);
    f32(c) = f32(0x4CD374);
    f32(d) = f32(0x4CD37C);
    return ret(0x4D0000);
}
DECOMP_PORT(0034F5E8, kDiffNoResult)

// ProjectionGetFovLodScale
static void decomp_0034F620(void) {
    return ret_f(f32(0x3DD638), 0x3E0000);
}
DECOMP_PORT(0034F620, kDiffFloatRet | kDiffNoResult)

static void decomp_0034F630(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    return ret(call(f_0034E308, 0x34F644, self, 0, 0, x0));
}
DECOMP_PORT(0034F630, 0)

static void decomp_0034F650(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    return ret(call(f_0034E308, 0x34F660, self, b, 0, x0));
}
DECOMP_PORT(0034F650, 0)

static void decomp_0034F670(void) {
    Frame frame(0x20);
    call(f_0034F710, 0x34F684);
    i32(0x4CD468) = 1;
    if (i32(0x4CD364) != 0) call(f_0034D7D0, 0x34F6A4, 0x4CD328);
    int32_t v18 = i32(0x4CD3A4);
    i32(0x4CD364) = 0;
    i32(0x4CD3A4) = v18 - 1;
    int32_t v28 = v18 * 0xC + 0x4CD39C;
    uint64_t v30 = u64(v28);
    int32_t v31 = i32(v28 + 8);
    u64(0x4CD398) = v30;
    i32(0x4CD3A0) = v31;
    return ret(v30);
}
DECOMP_PORT(0034F670, 0)

static void decomp_0034F700(void) {
    const int32_t self = arg(0);
    i32(0x4CD3A0) = self;
    return ret(0x4D0000);
}
DECOMP_PORT(0034F700, kDiffNoResult)

static void decomp_0034F710(void) {
    int32_t v2 = i32(0x4CD3A4);
    i32(0x4CD3A4) = v2 - 1;
    int32_t v10 = v2 * 0xC + 0x4CD39C;
    uint64_t v12 = u64(v10);
    int32_t v13 = i32(v10 + 8);
    u64(0x4CD398) = v12;
    i32(0x4CD3A0) = v13;
    return ret(v12);
}
DECOMP_PORT(0034F710, 0)

static void decomp_0034F760(void) {
    int32_t v2 = i32(0x4CD3A4);
    i32(0x4CD3A4) = v2 + 1;
    int32_t v10 = v2 * 0xC + 0x4CD3A8;
    uint64_t v12 = u64(0x4CD398);
    int32_t v13 = i32(0x4CD3A0);
    u64(v10) = v12;
    i32(v10 + 8) = v13;
    return ret(v12);
}
DECOMP_PORT(0034F760, kDiffNoResult)

static void decomp_0034F7B0(void) {
    const int32_t self = arg(0);
    return ret((i32(0x4CD39C) & self) != 0);
}
DECOMP_PORT(0034F7B0, 0)

static void decomp_0034F7C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b == 0) {
        int32_t v9 = i32(0x4CD398) & ~self;
        i32(0x4CD398) = v9;
        return ret(v9);
    }
    int32_t v5 = i32(0x4CD398) | self;
    i32(0x4CD398) = v5;
    return ret(v5);
}
DECOMP_PORT(0034F7C8, kDiffNoResult)

static void decomp_0034F800(void) {
    const int32_t self = arg(0);
    int32_t v4 = i32(0x4CD398) & ~self;
    i32(0x4CD398) = v4;
    return ret(v4);
}
DECOMP_PORT(0034F800, 0)

static void decomp_0034F818(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(0x4CD398) | self;
    i32(0x4CD398) = v3;
    return ret(v3);
}
DECOMP_PORT(0034F818, 0)

static void decomp_0034F830(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0034F760, 0x34F844);
    call(f_0034DFE0, 0x34F84C, 4);
    call(f_0034DFE0, 0x34F854, 8);
    call(f_0034D9A8, 0x34F85C, self);
    i32(0x4CD468) = 3;
    return ret(3);
}
DECOMP_PORT(0034F830, kDiffNoResult)

static void decomp_0034F878(void) {
    return ret(i32(0x4CD468) == 0);
}
DECOMP_PORT(0034F878, 0)

static void decomp_0034F888(void) {
    Frame frame(0x20);
    call(f_0034F710, 0x34F89C);
    int32_t v8 = 0x4D0000;
    i32(0x4CD468) = 1;
    if (i32(0x4CD364) != 0) v8 = call(f_0034D7D0, 0x34F8BC, 0x4CD328);
    i32(0x4CD364) = 0;
    return ret(v8);
}
DECOMP_PORT(0034F888, 0)

static void decomp_0034F8D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0034CC38, 0x34F8E4);
    call(f_0034F760, 0x34F8EC);
    if (call(f_00355068, 0x34F8F4, self) != 0) call(f_0034DEC0, 0x34F904, 0x80);
    call(f_003514F0, 0x34F90C, self);
    i32(0x4CD468) = 2;
    return ret(2);
}
DECOMP_PORT(0034F8D0, kDiffNoResult)

static void decomp_0034F928(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0034CC60, 0x34F940, b);
    call(f_0034F760, 0x34F948);
    if (call(f_00355068, 0x34F950, self) != 0) call(f_0034DEC0, 0x34F960, 0x80);
    call(f_003514F0, 0x34F968, self);
    i32(0x4CD468) = 2;
    return ret(2);
}
DECOMP_PORT(0034F928, kDiffNoResult)

static void decomp_0034F988(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0034F760, 0x34F99C);
    if (call(f_00355068, 0x34F9A4, self) != 0) call(f_0034DEC0, 0x34F9B4, 0x80);
    call(f_003514F0, 0x34F9BC, self);
    i32(0x4CD468) = 2;
    return ret(2);
}
DECOMP_PORT(0034F988, kDiffNoResult)

static void decomp_0034F9D8(void) {
    const int32_t self = arg(0);
    uint64_t v3 = u64(0x4CD300);
    uint64_t v4 = u64(0x4CD308);
    u64(self) = u64(0x4CD2F8);
    u64(self + 8) = v3;
    u64(self + 0x10) = v4;
    uint64_t v7 = u64(0x4CD318);
    uint64_t v8 = u64(0x4CD320);
    u64(self + 0x18) = u64(0x4CD310);
    u64(self + 0x20) = v7;
    u64(self + 0x28) = v8;
    return ret(0x4D0000);
}
DECOMP_PORT(0034F9D8, kDiffNoResult)

static void decomp_0034FA48(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    Num r10 = f32(0x4CD324) - f32(self + 8);
    Num r12 = f32(0x4CD31C) - f32(self);
    Num r13 = f32(0x4CD320) - f32(self + 4);
    f32(frame.sp + 8) = r10;
    f32(frame.sp) = r12;
    f32(frame.sp + 4) = r13;
    return ret_f(r12 * r12 + r13 * r13 + r10 * r10, 0x4D0000);
}
DECOMP_PORT(0034FA48, kDiffFloatRet | kDiffNoResult)

// CameraCalcDistanceToPoint
static void decomp_0034FA98(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    Num r9 = f32(0x4CD324) - f32(self + 8);
    Num r12 = f32(0x4CD31C) - f32(self);
    Num r13 = f32(0x4CD320) - f32(self + 4);
    f32(frame.sp + 8) = r9;
    f32(frame.sp) = r12;
    f32(frame.sp + 4) = r13;
    return ret_f(sqrt(r12 * r12 + r13 * r13 + r9 * r9), 0x4D0000);
}
DECOMP_PORT(0034FA98, kDiffFloatRet)

static void decomp_0034FAF0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v8 = i32(0x4CD38C);
    int32_t v13 = i32(0x4CD390);
    int32_t v16 = i32(0x4CD394);
    i32(self) = i32(0x4CD388);
    i32(self + 4) = v8;
    i32(self + 8) = v13;
    i32(self + 0xC) = v16;
    call(f_0034D8A0, 0x34FB44, b, c, d, e);
    return ret(self);
}
DECOMP_PORT(0034FAF0, kDiffNoResult)

static void decomp_0034FB58(void) {
    const int32_t self = arg(0);
    Num r35;
    Num r9;
    Num r22;
    int32_t v1 = (int32_t)((uint32_t)self >> 0x10);
    int32_t v2 = self & 0xFF;
    int32_t v5 = v1 & 0xFF;
    int32_t v7 = (int32_t)((uint32_t)self >> 8) & 0xFF;
    if (v5 < 0) {
        Num r14 = to_float((v1 & 1) | (int32_t)((uint32_t)v5 >> 1));
        r9 = r14 + r14;
    } else {
        r9 = to_float(v5);
    }
    f32(0x3DD63C) = r9 * 0.003921569f;
    if (v7 < 0) {
        Num r27 = to_float((v7 & 1) | (int32_t)((uint32_t)v7 >> 1));
        r22 = r27 + r27;
    } else {
        r22 = to_float(v7);
    }
    int32_t v31 = 0x3E0000;
    f32(0x3DD640) = r22 * 0.003921569f;
    if (v2 < 0) {
        v31 = (v2 & 1) | (int32_t)((uint32_t)v2 >> 1);
        Num r39 = to_float(v31);
        r35 = r39 + r39;
    } else {
        r35 = to_float(v2);
    }
    f32(0x3DD644) = r35 * 0.003921569f;
    return ret(v31);
}
DECOMP_PORT(0034FB58, kDiffNoResult)

static void decomp_0034FC68(void) {
    return ret(0x4CD2F8);
}
DECOMP_PORT(0034FC68, 0)

static void decomp_0034FC78(void) {
    Frame frame(0x10);
    call(f_0035E848, 0x34FC88);
    call(f_00353568, 0x34FC90);
    i32(0x4CD468) = 0;
    return ret(0x4D0000);
}
DECOMP_PORT(0034FC78, kDiffNoResult)

static void decomp_0034FCA8(void) {
    return ret(i32(0x3DD660));
}
DECOMP_PORT(0034FCA8, 0)

static void decomp_0034FCB8(void) {
    Frame frame(0x30);
    call(f_00137838, 0x34FCDC, 1, 0x4286E0 /* "display_type" */, 0x3DD660);
    call(f_0034D328, 0x34FCE4, i32(0x3DD660));
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    call(f_0035E1C8, 0x34FCFC, frame.sp, frame.sp + 4);
    call(f_00137838, 0x34FD10, 1, 0x4286F0 /* "ctr_adjust_x" */, frame.sp);
    call(f_00137838, 0x34FD24, 1, 0x428700 /* "ctr_adjust_y" */, frame.sp + 4);
    return ret(call(f_0035E1E8, 0x34FD30, i32(frame.sp), i32(frame.sp + 4)));
}
DECOMP_PORT(0034FCB8, 0)
