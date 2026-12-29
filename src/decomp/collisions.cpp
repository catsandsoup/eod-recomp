// Which pairs can meet, and the sound of it.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0013A3A0(void), f_0013AAE8(void);
void f_001741C0(void), f_001767A8(void), f_00177328(void), f_00178DB0(void), f_0017D770(void), f_001BB1A8(void), f_001BC490(void);
void f_001BC5F8(void), f_001BC698(void), f_001BC750(void), f_001BC7A8(void), f_001BC808(void), f_001BC8F8(void), f_001BD1A0(void);
void f_001BD2A0(void), f_001BD2A8(void), f_001BD480(void), f_001BD5F0(void), f_001BD7C8(void), f_001BD878(void), f_001BD9B8(void);
void f_001BDA78(void), f_001BDBD8(void), f_001BDD28(void), f_001BDF90(void), f_001BDFE0(void), f_001BF408(void), f_001BF8B0(void);
void f_001BF8C8(void), f_001DA4A0(void), f_00238440(void), f_00331DF0(void), f_00331E48(void), f_003A6130(void);
}

using namespace decomp_lang;

static void decomp_001BC488(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001BC5F8, self, b);
}
DECOMP_PORT(001BC488, 0)

static void decomp_001BC490(void) {
    const int32_t self = arg(0);
    int32_t v11 = i32(i32(self + 0xB4) + 0x2A8) == 0;
    f32(self + 0x94) = -1.0f;
    i32(self + 0x3C) = 0x63;
    f32(self + 0xC) = 1.0f;
    i32(self + 0x54) = 1;
    i32(self + 0x5C) = v11;
    f32(self + 0x20) = 60.0f;
    i32(self + 0x6C) = 0;
    i32(self + 0x70) = 0;
    i32(self + 4) = 1;
    i32(self + 8) = 0x63;
    f32(self + 0x40) = -1.0f;
    f32(self + 0x14) = 1.0f;
    f32(self + 0x10) = 1.0f;
    i32(self + 0x58) = 1;
    i32(self + 0x68) = 0;
    i32(self + 0x64) = 0;
    i16(self + 0x74) = 0;
    i32(self + 0x98) = 0;
    i32(self + 0x9C) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x48) = 0;
    i32(self + 0x4C) = 0;
    i32(self + 0x50) = 0;
    i32(self + 0x60) = 0;
    i32(self + 0x7C) = 0;
    i32(self + 0x84) = 0;
    i32(self + 0x80) = 0;
    i32(self + 0x90) = 0;
    return ret(v11);
}
DECOMP_PORT(001BC490, 0)

static void decomp_001BC538(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xB0));
}
DECOMP_PORT(001BC538, 0)

static void decomp_001BC540(void) {
    const int32_t self = arg(0);
    return ret(self + 4);
}
DECOMP_PORT(001BC540, 0)

static void decomp_001BC548(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xB4));
}
DECOMP_PORT(001BC548, 0)

static void decomp_001BC550(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0xB4);
    int32_t v8 = i32(self + 0xB0);
    Num r9 = f32(v7 + 0x490);
    f32(frame.sp + 0x20) = f32(v7 + 0x58) + f32(v7 + 0x7C) * r9;
    f32(frame.sp + 0x24) = f32(v7 + 0x5C) + f32(v7 + 0x80) * r9;
    f32(frame.sp + 0x28) = f32(v7 + 0x60) + f32(v7 + 0x84) * r9;
    u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
    i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
    f32(frame.sp) = f32(frame.sp + 0x10);
    f32(frame.sp + 4) = f32(frame.sp + 0x18);
    return ret(call(f_0013A3A0, 0x1BC5E0, v8, frame.sp, 0, 1));
}
DECOMP_PORT(001BC550, 0)

static void decomp_001BC5F0(void) {
    const int32_t self = arg(0);
    return tail(f_001BC490, self);
}
DECOMP_PORT(001BC5F0, 0)

static void decomp_001BC5F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3FDB48;
    int32_t v9 = i32(self + 0xB0);
    if (v9 != 0) call_at(i32(i32(v9 + 0x34) + 8), 0x1BC634, v9, 3);
    return tail(frame, f_001BC698, self, b);
}
DECOMP_PORT(001BC5F8, 0)

static void decomp_001BC650(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BC650, 0)

static void decomp_001BC658(void) {
    return ret(0);
}
DECOMP_PORT(001BC658, 0)

static void decomp_001BC660(void) {
    Frame frame(0x10);
    return ret(call(f_00178DB0, 0x1BC670));
}
DECOMP_PORT(001BC660, 0)

static void decomp_001BC680(void) {
    return ret(0);
}
DECOMP_PORT(001BC680, 0)

static void decomp_001BC688(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BC688, 0)

static void decomp_001BC690(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BC690, 0)

static void decomp_001BC698(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001BC808, self, b);
}
DECOMP_PORT(001BC698, 0)

static void decomp_001BC6A0(void) {
    const int32_t self = arg(0);
    i32(self + 0xC0) = 0;
    f32(self + 0xC4) = -1.0f;
    return tail(f_001BC7A8, self + 0x100);
}
DECOMP_PORT(001BC6A0, kDiffNoResult)

static void decomp_001BC6C0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xCC));
}
DECOMP_PORT(001BC6C0, 0)

static void decomp_001BC6C8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    i32(self + 0xCC) = 0;
    f32(self + 0xD0) = -1.0f;
    return ret_f(-1.0f);
}
DECOMP_PORT(001BC6C8, kDiffFloatRet)

static void decomp_001BC6E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(0x484FC8) <= 0) return ret(0);
    i32(self + 0xA0) = 1;
    i16(self + 0xB0) = u16(self + 0xB0) | b;
    return ret(1);
}
DECOMP_PORT(001BC6E0, 0)

static void decomp_001BC710(void) {
    const int32_t self = arg(0);
    i32(self + 0x9C) = 1;
    i32(self + 0x18) = -1;
    return ret(1);
}
DECOMP_PORT(001BC710, 0)

static void decomp_001BC728(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(001BC728, 0)

static void decomp_001BC730(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xE8));
}
DECOMP_PORT(001BC730, 0)

static void decomp_001BC738(void) {
    const int32_t self = arg(0);
    return ret(self + 0x40);
}
DECOMP_PORT(001BC738, 0)

static void decomp_001BC740(void) {
    const int32_t self = arg(0);
    i32(self) = 0;
    return ret(self);
}
DECOMP_PORT(001BC740, kDiffNoResult)

static void decomp_001BC750(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_001767A8, 0x1BC764) & 0x400;
    if (v9 != 0) {
        v9 = call(f_001741C0, 0x1BC778);
        if (v9 != 0) {
            f32(self + 0x48) = 2.0f;
            return ret(v9);
        }
    }
    f32(self + 0x48) = 5.0f;
    return ret(v9);
}
DECOMP_PORT(001BC750, kDiffNoResult)

static void decomp_001BC7A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v16;
    call(f_001BC750, 0x1BC7C0, self);
    int32_t v10 = i32(self + 0x50);
    if (v10 == 0) {
        v16 = self + 0x40;
    } else {
        for (;;) {
            call(f_001BC8F8, 0x1BC7D8, v10);
            v10 = i32(v10);
            v16 = self + 0x40;
            if (v10 == 0) break;
        }
    }
    return tail(frame, f_001BC8F8, v16);
}
DECOMP_PORT(001BC7A8, kDiffNoResult)

static void decomp_001BC808(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3FDC20;
    if ((b & 1) == 0) return ret(0x3FDC20);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001BC808, 0)

static void decomp_001BC830(void) {
    return ret(0);
}
DECOMP_PORT(001BC830, 0)

static void decomp_001BC838(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BC838, 0)

static void decomp_001BC840(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BC840, 0)

static void decomp_001BC848(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BC848, 0)

static void decomp_001BC850(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BC850, 0)

static void decomp_001BC858(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(001BC858, kDiffFloatRet)

static void decomp_001BC868(void) {
    return ret(0);
}
DECOMP_PORT(001BC868, 0)

static void decomp_001BC870(void) {
    return ret(0);
}
DECOMP_PORT(001BC870, 0)

static void decomp_001BC878(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r22;
    Num r26;
    int32_t v6 = i32(self + 0x20);
    int32_t v7 = i32(b + 0x20);
    int32_t v11 = v7 >= v6 ? self : b;
    int32_t v12 = v6 >= v7 ? self : b;
    int32_t v19 = i32(v11 + 0x1C) - i32(v12 + 0x1C) - ((uint32_t)i32(v11 + 0xC) < (uint32_t)i32(v12 + 0xC));
    if (v19 == 0) {
        call(f_0013AAE8, 0x1BC8E8, i32(v12 + 0xC4), i32(v11 + 0xC4));
        v19 = result();
        r26 = result_f();
        r22 = abs(r26);
    } else {
        if (v19 < 0) v19 = 0 - v19;
        r22 = -to_float(v19);
    }
    return ret_f(r22, v19);
}
DECOMP_PORT(001BC878, kDiffFloatRet | kDiffNoResult)

static void decomp_001BC8F8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0xC) = 0;
    return;
}
DECOMP_PORT(001BC8F8, kDiffNoResult)

static void decomp_001BC900(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x1BC91C, 0xAA0, 0x3FDCA0 /* "CollisionSoundMan" */);
    i32(0x3CE928) = call(f_001BDD28, 0x1BC928, v7);
    call(f_001BF8B0, 0x1BC93C, 1, 0x1BDF50);
    return tail(frame, f_001BF8B0, 0xF, 0x1BDEB8);
}
DECOMP_PORT(001BC900, kDiffNoResult)

static void decomp_001BC958(void) {
    return tail(f_001BD2A0, i32(0x3CE928));
}
DECOMP_PORT(001BC958, kDiffNoResult)

static void decomp_001BC968(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v268;
    int32_t v269;
    int32_t v28;
    Num r34;
    Num r284;
    Num r36;
    Num r285;
    Num r38;
    Num r39;
    Num r40;
    Num r41;
    Num r42;
    Num r43;
    Num r44;
    int32_t v293;
    int32_t v298;
    Num r302;
    Num r304;
    Num r305;
    int32_t v51;
    Num r311;
    Num r57;
    int32_t v61;
    Num r68;
    Num r69;
    Num r70;
    int32_t v77;
    int32_t v334;
    int32_t v79;
    Num r338;
    Num r342;
    int32_t v90;
    int32_t v92;
    int32_t v93;
    int32_t v95;
    int32_t v119;
    int32_t v121;
    int32_t v123;
    Num r144;
    int32_t v151;
    int32_t v183;
    int32_t v195;
    int32_t v203;
    int32_t v205;
    int32_t v216;
    int32_t v219;
    int32_t v222;
    Num r235;
    Num r242;
    Num r243;
    int32_t v252;
    call(f_0017D770, 0x1BC9B4, i32(self), frame.sp, c);
    if (b == 0) {
        i32(frame.sp + 0x20) = 0;
    } else {
        v28 = i32(b);
        if (v28 != 0) {
            call(f_0017D770, 0x1BC9D0, v28, frame.sp + 0x20, c);
            r34 = f32(frame.sp);
            goto L1BC9E8;
        }
        i32(frame.sp + 0x20) = 0;
    }
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    r34 = f32(frame.sp);
L1BC9E8:
    r36 = f32(frame.sp + 4);
    r38 = f32(frame.sp + 8);
    r39 = r34;
    r40 = f32(frame.sp + 0x20);
    r41 = r36;
    r42 = f32(frame.sp + 0x24);
    r43 = r38;
    r44 = f32(frame.sp + 0x28);
    v51 = 0;
    r57 = f32(e) * f32(d) + f32(e + 4) * f32(d + 4) + f32(e + 8) * f32(d + 8);
    f32(frame.sp + 0x10) = r34 - r40;
    f32(frame.sp + 0x14) = r36 - r42;
    f32(frame.sp + 0x18) = r38 - r44;
    if ((uint32_t)(f - 0x6D) >= (uint32_t)2 && f != 0x6B && f >= 0x1A) {
        v61 = i32(self + 0x18);
    } else {
        v51 = 1;
        v61 = i32(self + 0x18);
    }
    if (v61 == 0x6D && v51 != 0) {
        r68 = f32(frame.sp + 0x10);
        if (25000000.0f < r57 * r57) {
            r69 = f32(frame.sp + 0x14);
            r70 = f32(frame.sp + 0x18);
            if (64.0f < r68 * r68 + r69 * r69 + r70 * r70) {
                v77 = i32(self);
                if (v77 != 0) {
                    v79 = i32(v77 + 0xC);
                    if (v79 == 0x434152 || v79 == 0x50434152 || v79 == 0x41434152 || v79 == 0x4E434152) {
                        v90 = v77;
                        goto L1BCB28;
                    }
                }
                v90 = 0;
L1BCB28:
                v92 = 0;
                if (b != 0) {
                    v93 = i32(b);
                    if (v93 != 0) {
                        v95 = i32(v93 + 0xC);
                        if (v95 != 0x434152 && v95 != 0x50434152 && v95 != 0x41434152 && v95 != 0x4E434152) {
                            v92 = 0;
                        } else {
                            v92 = v93;
                        }
                    }
                }
                f32(frame.sp + 0x38) = r43 * 0.5f + r44 * 0.5f;
                f32(frame.sp + 0x30) = r39 * 0.5f + r40 * 0.5f;
                f32(frame.sp + 0x34) = r41 * 0.5f + r42 * 0.5f;
                v119 = i32(d + 8);
                u64(frame.sp + 0x48) = u64(d);
                i32(frame.sp + 0x50) = v119;
                v121 = i32(c + 8);
                u64(frame.sp + 0x3C) = u64(c);
                i32(frame.sp + 0x44) = v121;
                v123 = i32(e + 8);
                u64(frame.sp + 0x54) = u64(e);
                i32(frame.sp + 0x5C) = v123;
                i32(frame.sp + 0x64) = f;
                if (v90 != 0) {
                    i32(frame.sp + 0x60) = i32(v90 + 0x1DC);
                    call(f_00177328, 0x1BCC28, 2, frame.sp + 0x30, 0x38);
                    u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
                    u64(frame.sp + 0x78) = u64(frame.sp + 0x38);
                    u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
                    u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
                    u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
                    u64(frame.sp + 0x98) = u64(frame.sp + 0x58);
                    u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                    call(f_001BF8C8, 0x1BCCA8);
                }
                r144 = f32(frame.sp + 0x30);
                if (v92 != 0) {
                    v151 = i32(v92 + 0x1DC);
                    f32(frame.sp + 0x30) = -r144;
                    f32(frame.sp + 0x34) = -f32(frame.sp + 0x34);
                    f32(frame.sp + 0x38) = -f32(frame.sp + 0x38);
                    i32(frame.sp + 0x60) = v151;
                    call(f_00177328, 0x1BCCE8, 2, frame.sp + 0x30, 0x38);
                    u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
                    u64(frame.sp + 0x78) = u64(frame.sp + 0x38);
                    u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
                    u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
                    u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
                    u64(frame.sp + 0x98) = u64(frame.sp + 0x58);
                    u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                    call(f_001BF8C8, 0x1BCD68);
                }
                r34 = f32(frame.sp);
                r36 = f32(frame.sp + 4);
                r38 = f32(frame.sp + 8);
                v61 = i32(self + 0x18);
            }
        }
    }
    if (25.0f < r34 * r34 + r36 * r36 + r38 * r38) {
        i32(frame.sp + 0x50) = v61;
        i32(frame.sp + 0x54) = f;
        u64(frame.sp + 0x40) = u64(frame.sp + 0x50);
        u64(frame.sp + 0x30) = u64(frame.sp + 0x40);
        if (i32(frame.sp + 0x30) != 0x6D) {
            v183 = i32(frame.sp + 0x34) == 0x6D ? 1 : -1;
            if (v183 == -1) goto L1BCEF0;
        } else {
            v183 = 0;
        }
        v195 = i32(frame.sp + (v183 != 0 ? 0 : 4) + 0x30);
        if (v195 != 5) {
            if (v195 >= 6) {
                if (v195 != 0x6E) goto L1BCEF0;
            } else if (v195 != 0) goto L1BCEF0;
        }
        v203 = i32(self);
        if (v203 != 0) {
            v205 = i32(v203 + 0xC);
            if (v205 == 0x434152 || v205 == 0x50434152 || v205 == 0x41434152 || v205 == 0x4E434152) {
                v216 = v203;
                goto L1BCE94;
            }
        }
        v216 = 0;
L1BCE94:
        v219 = i32(c + 8);
        u64(frame.sp + 0x3C) = u64(c);
        i32(frame.sp + 0x44) = v219;
        u64(frame.sp + 0x30) = u64(frame.sp);
        i32(frame.sp + 0x38) = i32(frame.sp + 8);
        v222 = -1;
        i16(frame.sp + 0x48) = u16(v203 + 0x94);
        if (v216 != 0) v222 = i32(v216 + 0x1DC);
        i32(frame.sp + 0x4C) = v222;
        call(f_00177328, 0x1BCEE8, 1, frame.sp + 0x30, 0x20);
        v61 = i32(self + 0x18);
    }
L1BCEF0:
    if (v61 == 0x6D) {
        if (f == 6 || f == 2) {
            r235 = f32(frame.sp + 0x10);
            goto L1BCF44;
        }
        if (f == 0x6F) {
            r235 = f32(frame.sp + 0x10);
            goto L1BCF44;
        }
    }
    if (v61 != 0x6F || f != 0x6D) goto L1BCFC0;
    r235 = f32(frame.sp + 0x10);
L1BCF44:
    r242 = f32(frame.sp + 0x14);
    r243 = f32(frame.sp + 0x18);
    if (56.25f < r235 * r235 + r242 * r242 + r243 * r243) {
        v252 = i32(c + 8);
        u64(frame.sp + 0x30) = u64(c);
        i32(frame.sp + 0x38) = v252;
        u64(frame.sp + 0x3C) = u64(frame.sp + 0x10);
        i32(frame.sp + 0x44) = i32(frame.sp + 0x18);
        i32(frame.sp + 0x48) = f < 0x1A ? f : 0x6F;
        call(f_00177328, 0x1BCFBC, 7, frame.sp + 0x30, 0x1C);
        v61 = i32(self + 0x18);
    }
L1BCFC0:
    if (v61 == 0x6D && f == v61) {
        v268 = i32(self);
        v269 = i32(b);
        call(f_001DA4A0, 0x1BCFEC, v268, v269, c, d);
        call(f_001BB1A8, 0x1BD000, v268, v269, c, d);
    }
    if (f != 0x6E) {
        v293 = i32(d + 8);
        u64(frame.sp + 0x30) = u64(d);
        i32(frame.sp + 0x38) = v293;
    } else {
        r284 = f32(d);
        r285 = f32(d + 4);
        f32(frame.sp + 0x38) = f32(d + 8) * 0.65f;
        f32(frame.sp + 0x30) = r284 * 0.65f;
        f32(frame.sp + 0x34) = r285 * 0.65f;
    }
    v298 = call(f_001BDBD8, 0x1BD070, i32(0x3CE928), self, b);
    if (v298 == 0) {
        r302 = f32(frame.sp + 0x30);
        r304 = f32(frame.sp + 0x34);
        r305 = f32(frame.sp + 0x38);
        r311 = r302 * r302 + r304 * r304 + r305 * r305;
        if (!(250000.0f < r311)) {
            v298 = 0x4D2;
        } else {
            v334 = i32(c + 8);
            u64(frame.sp + 0x60) = u64(c);
            i32(frame.sp + 0x68) = v334;
            u64(frame.sp + 0x44) = u64(frame.sp + 0x60);
            i32(frame.sp + 0x4C) = i32(frame.sp + 0x68);
            i32(frame.sp + 0x40) = 0x4D2;
            r338 = (sqrt(r311) - 12000.0f) * 0.00008333333f;
            r342 = (1.0f - r338 * r338) * 0.7f + 0.3f;
            f32(frame.sp + 0x50) = r342;
            call(f_001BF8C8, 0x1BD154);
            v298 = call(f_001BD2A8, 0x1BD170, i32(0x3CE928), c, self, b, f, r342);
        }
    }
    return ret(v298);
}
DECOMP_PORT(001BC968, 0)

static void decomp_001BD1A0(void) {
    Frame frame(0x50);
    int32_t v13 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    int32_t v22;
    int32_t v25;
    int32_t v28;
    int32_t v11 = i32(self);
    if (v11 != 0) v13 = call(f_0012DC38, 0x1BD1D4, v11);
    int32_t v16 = i32(self + 0xC);
    if (v16 == 0) {
        v19 = i32(self + 0x18);
    } else {
        v13 = call(f_0012DC38, 0x1BD1EC, v16);
        v19 = i32(self + 0x18);
    }
    if (v19 == 0) {
        v22 = i32(self + 0x24);
    } else {
        v13 = call(f_0012DC38, 0x1BD200, v19);
        v22 = i32(self + 0x24);
    }
    if (v22 == 0) {
        v25 = i32(self + 0x30);
    } else {
        v13 = call(f_0012DC38, 0x1BD214, v22);
        v25 = i32(self + 0x30);
    }
    if (v25 == 0) {
        v28 = i32(self + 0x3C);
    } else {
        v13 = call(f_0012DC38, 0x1BD228, v25);
        v28 = i32(self + 0x3C);
    }
    if (v28 != 0) v13 = call(f_0012DC38, 0x1BD23C, v28);
    if (self != -956) {
        int32_t v33 = self + 0xA70;
        if (self + 0x3BC != self + 0xA9C) {
            for (;;) {
                v13 = call(f_001BDF90, 0x1BD25C, v33, 0);
                int32_t v38 = self + 0x3BC != v33;
                v33 -= 0x2C;
                if (v38 == 0) break;
            }
        }
    }
    if ((b & 1) == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001BD1A0, kDiffNoResult)

static void decomp_001BD2A0(void) {
    const int32_t self = arg(0);
    return tail(f_001BD9B8, self);
}
DECOMP_PORT(001BD2A0, kDiffNoResult)

static void decomp_001BD2A8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    int32_t v71;
    int32_t v26;
    int32_t v27;
    int32_t v20 = i32(c + 0x18);
    if (v20 >= 0 && e >= 0) {
        int32_t v25 = v20 << 0x10;
        if (v20 >= e) {
            v25 = e << 0x10;
            v26 = v20 & 0xFFFF;
        } else {
            v26 = e & 0xFFFF;
        }
        v27 = v25 | v26;
    } else {
        v27 = -1;
    }
    int32_t v30 = call(f_001BD878, 0x1BD328, self, v27);
    int32_t v40 = self + i32(self + 0xA9C) * 0x2C + 0x3BC;
    int32_t v41 = i32(v30);
    int32_t v43 = i32(i32(v40 + 0x18) + 8);
    int32_t v48 = call_at(i32(i32(v43) + 0x20), 0x1BD35C, v43);
    int32_t v53 = i32(v43);
    if (v48 != 3) {
        call_at(i32(v53 + 0x1C), 0x1BD374, v43);
        v53 = i32(v43);
    }
    if (call_at(i32(v53 + 0x10), 0x1BD388, v43, v41) != 0) {
        i32(v40 + 0x20) = c;
        Num r75 = f32(kRaceClock);
        i32(v40 + 0x24) = d;
        f32(v40 + 0x28) = r75;
        Num r78 = f32(v30 + 4);
        i32(frame.sp) = 0;
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        int32_t v81 = i32(frame.sp + 8);
        u64(v40 + 0xC) = u64(frame.sp);
        i32(v40 + 0x14) = v81;
        int32_t v83 = i32(b + 8);
        u64(v40) = u64(b);
        i32(v40 + 8) = v83;
        int32_t v84 = i32(v40 + 0x18);
        Num r85 = min(x0 * r78, 1.0f);
        if (v84 != 0) {
            if (!(r85 == f32(v84 + 4))) {
                f32(v84 + 4) = r85;
                i32(v84 + 0x64) = 1;
            }
            i32(v84 + 0x58) = 0;
            i32(v84 + 0x54) = 1;
            i32(v84 + 0x5C) = 0;
        }
        v71 = i32(self + 0xA9C) + 1;
        i32(self + 0xA9C) = modulo(v71, 0x28);
    } else {
        v71 = call(f_00331E48, 0x1BD39C, 0x3FDD30 /* "collide: failed to rebind sound" */);
    }
    return ret(v71);
}
DECOMP_PORT(001BD2A8, 0)

static void decomp_001BD480(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v66;
    int32_t v13;
    int32_t v15;
    int32_t v17;
    int32_t v20;
    int32_t v24;
    int32_t v27;
    int32_t v30;
    int32_t v34;
    int32_t v35;
    int32_t v46;
    int32_t v48;
    int32_t i;
    int32_t v57;
    int32_t v60;
    i32(frame.sp) = self;
    v13 = 0;
    v15 = 0;
    v17 = 1;
    v20 = 0;
    v24 = 0;
    for (;;) {
        v27 = v13 + 1;
        if (i32(v24 + 0x3FE03C) == v13) {
            for (;;) {
                v15 = v17;
                v30 = v15 * 0xC;
                v17 = v15 + 1;
                if ((uint32_t)v15 >= (uint32_t)0xD) break;
                v34 = v15 - v20;
                if (i32(v30 + 0x3FE03C) != v13) goto L1BD524;
            }
        }
L1BD520:
        for (;;) {
            v34 = v15 - v20;
            break;
        }
L1BD524:
        v35 = i32(frame.sp);
        if (v34 <= 0) {
            call(f_00331DF0, 0x1BD53C, 0x3FDDB8 /* "collide: sound pool %d is empty!" */, v13);
            v35 = i32(frame.sp);
        }
        v46 = v35 + v13 * 0xC;
        v48 = call(f_0012E7D0, 0x1BD558, v34 * 8, 0x3FDE08 /* "sound pool" */);
        i = 0;
        i32(v46 + 8) = 0;
        i32(v46) = v48;
        i32(v46 + 4) = v34;
        if (v34 > 0) {
            for (;;) {
                v57 = (v20 + i) * 0xC;
                v60 = v48 + i * 8;
                ++i;
                v65 = i32(v57 + 0x3FE038);
                f32(v60 + 4) = f32(v57 + 0x3FE040);
                i32(v60) = v65;
                if (i >= v34) break;
            }
        }
        v13 = v27;
        v66 = v13 < 6;
        v20 = v15;
        if (v66 == 0) return ret(v66);
        v24 = v20 * 0xC;
        if ((uint32_t)v20 >= (uint32_t)0xD) {
            v27 = v13 + 1;
            goto L1BD520;
        }
    }
}
DECOMP_PORT(001BD480, kDiffNoResult)

static void decomp_001BD5F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v22;
    int32_t v43;
    int32_t v63;
    int32_t v12 = i32(0x3FE0DC);
    int32_t v17 = i32(0x3FE0E0);
    if (v12 >= 0 && v17 >= 0) {
        if (v12 >= v17) {
            v22 = (v17 << 0x10) | (v12 & 0xFFFF);
        } else {
            v22 = (v12 << 0x10) | (v17 & 0xFFFF);
        }
    } else {
        v22 = -1;
    }
    int32_t v26 = i32(0x3FE0D8);
    int32_t v27 = 0x35;
    i32(self + 0x50) = 0;
    int32_t v28 = 0x3FE0E4;
    i32(self + 0x48) = v22;
    i32(self + 0x54) = 0;
    int32_t v32 = self + 0x60;
    int32_t v33 = self + 0x64;
    int32_t v34 = self + 0x58;
    i32(self + 0x4C) = v26 * 0xC + self;
    int32_t v36 = self + 0x5C;
    for (;;) {
        int32_t v37 = i32(v28 + 4);
        int32_t v38 = i32(v28 + 8);
        if (v37 >= 0 && v38 >= 0) {
            if (v37 >= v38) {
                v43 = (v38 << 0x10) | (v37 & 0xFFFF);
            } else {
                v43 = (v37 << 0x10) | (v38 & 0xFFFF);
            }
        } else {
            v43 = -1;
        }
        int32_t v47 = i32(v28);
        int32_t v48 = v28 + 0xC;
        i32(v34) = v43;
        int32_t v49 = v33 + 0x10;
        i32(v32) = 0;
        int32_t v53 = i32(v48 + 4);
        int32_t v54 = v32 + 0x10;
        i32(v33) = 0;
        int32_t v55 = v36 + 0x10;
        int32_t v56 = v34 + 0x10;
        int32_t v57 = i32(v48 + 8);
        i32(v36) = v47 * 0xC + self;
        if (v53 >= 0 && v57 >= 0) {
            if (v53 >= v57) {
                v63 = (v57 << 0x10) | (v53 & 0xFFFF);
            } else {
                v63 = (v53 << 0x10) | (v57 & 0xFFFF);
            }
        } else {
            v63 = -1;
        }
        int32_t v67 = i32(v48);
        v33 += 0x20;
        i32(v54) = 0;
        v32 += 0x20;
        i32(v56) = v63;
        i32(v49) = 0;
        v36 += 0x20;
        v34 += 0x20;
        v28 += 0x18;
        v27 -= 2;
        i32(v55) = v67 * 0xC + self;
        if (v27 < 0) {
            call(f_003A6130, 0x1BD7A0, self + 0x48, 0x37, 0x10, 0x1BD970, v34, v36, v32, v33);
            int32_t v83 = call(f_001BD7C8, 0x1BD7B0, self, self + 0x48, 0x37);
            i32(self + 0x3B8) = v83;
            return ret(v83);
        }
    }
}
DECOMP_PORT(001BD5F0, kDiffNoResult)

static void decomp_001BD7C8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v22;
    int32_t v15;
    if (c != 1) {
        int32_t v18 = (c + (int32_t)((uint32_t)c >> 0x1F)) >> 1;
        if (v18 <= 0) {
            v22 = v18 * 0x10;
        } else {
            v22 = v18 * 0x10;
            i32(v22 + b + 8) = call(f_001BD7C8, 0x1BD824, self, b, v18);
        }
        int32_t v29 = b + v22;
        if (c - v18 - 1 > 0) i32(v29 + 0xC) = call(f_001BD7C8, 0x1BD850, self, v29 + 0x10, c - v18 - 1);
        v15 = b + v22;
    } else {
        v15 = b;
    }
    return ret(v15);
}
DECOMP_PORT(001BD7C8, 0)

static void decomp_001BD878(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9;
    int32_t v11;
    int32_t v1 = i32(self + 0x3B8);
    for (;;) {
        int32_t v2 = i32(v1);
        if ((uint32_t)b >= (uint32_t)v2) {
            v11 = v1;
            if ((uint32_t)v2 >= (uint32_t)b) {
                v9 = self;
                if (v11 == 0) break;
                v9 = i32(v11 + 4);
                break;
            }
            int32_t v12 = i32(v1 + 0xC);
            v1 = v12;
            if (v12 == 0) {
                v9 = self;
                break;
            }
        } else {
            int32_t v7 = i32(v1 + 8);
            v1 = v7;
            if (v7 == 0) {
                v9 = self;
                break;
            }
        }
    }
    int32_t v14 = i32(v9 + 8);
    i32(v9 + 8) = modulo(v14 + 1, i32(v9 + 4));
    return ret(i32(v9) + v14 * 8);
}
DECOMP_PORT(001BD878, 0)

static void decomp_001BD8F0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1BD904, 0x4853C0);
    Num r10 = f32(0x3F0FF4);
    f32(0x4853B4) = r10;
    f32(0x4853B8) = r10;
    return ret_f(r10, 0x480000);
}
DECOMP_PORT(001BD8F0, kDiffFloatRet)

static void decomp_001BD928(void) {
    int32_t b = arg(1);
    const int32_t c = arg(2);
    // Finds a key in a tree: smaller keys hang at +8, larger ones at +0xC.
    for (;;) {
        const uint32_t key = i32(b);
        if (key == (uint32_t)c) return ret(b);
        b = (uint32_t)c < key ? i32(b + 8) : i32(b + 0xC);
        if (b == 0) return ret(0);
    }
}
DECOMP_PORT(001BD928, 0)

static void decomp_001BD970(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(self);
    int32_t v6 = i32(b);
    int32_t v9 = -1;
    if ((uint32_t)v4 >= (uint32_t)v6) {
        v9 = 1;
        if ((uint32_t)v6 >= (uint32_t)v4) {
            call(f_00331DF0, 0x1BD9A4, 0x3FDE58 /* "collide: tree nodes can't have the same key" */, v6);
            v9 = 0;
        }
    }
    return ret(v9);
}
DECOMP_PORT(001BD970, 0)

static void decomp_001BD9B8(void) {
    const int32_t self = arg(0);
    int32_t v11;
    int32_t v3 = self + 0x3BC;
    int32_t v4 = 0x27;
    for (;;) {
        i32(v3 + 0x20) = 0;
        i32(v3 + 0x24) = 0;
        f32(v3 + 0x28) = -5.0f;
        int32_t v7 = v3 + 0x84;
        i32(v3 + 0x4C) = 0;
        int32_t v8 = v3 + 0xB0;
        i32(v3 + 0x50) = 0;
        int32_t v9 = v3 + 0xDC;
        f32(v3 + 0x54) = -5.0f;
        int32_t v10 = v3 + 0x108;
        i32(v3 + 0x78) = 0;
        v11 = v3 + 0x134;
        i32(v3 + 0x7C) = 0;
        int32_t v12 = v3 + 0x160;
        f32(v3 + 0x80) = -5.0f;
        int32_t v13 = v3 + 0x18C;
        i32(v7 + 0x20) = 0;
        v3 += 0x1B8;
        i32(v7 + 0x24) = 0;
        v4 -= 0xA;
        f32(v7 + 0x28) = -5.0f;
        i32(v8 + 0x20) = 0;
        i32(v8 + 0x24) = 0;
        f32(v8 + 0x28) = -5.0f;
        i32(v9 + 0x20) = 0;
        i32(v9 + 0x24) = 0;
        f32(v9 + 0x28) = -5.0f;
        i32(v10 + 0x20) = 0;
        i32(v10 + 0x24) = 0;
        f32(v10 + 0x28) = -5.0f;
        i32(v11 + 0x20) = 0;
        i32(v11 + 0x24) = 0;
        f32(v11 + 0x28) = -5.0f;
        i32(v12 + 0x20) = 0;
        i32(v12 + 0x24) = 0;
        f32(v12 + 0x28) = -5.0f;
        f32(v13 + 0x28) = -5.0f;
        i32(v13 + 0x20) = 0;
        i32(v13 + 0x24) = 0;
        if (v4 < 0) return ret_f(-5.0f, v11);
    }
}
DECOMP_PORT(001BD9B8, kDiffFloatRet | kDiffNoResult)

static void decomp_001BDA78(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v57;
    int32_t v8 = 0x27;
    int32_t v12 = self + 0x3BC;
    int32_t v14 = self + 0x3C8;
    for (;;) {
        int32_t v25 = call(f_00238440, 0x1BDADC, i32(0x3FE038), 5, v14, v12);
        int32_t v28 = v14 + 0x2C;
        i32(v14 + 0x14) = 0;
        i32(v14 + 0x18) = 0;
        f32(v14 + 0x1C) = -5.0f;
        int32_t v32 = i32(0x3FE038);
        int32_t v33 = v14 + 0x58;
        i32(v14 + 0xC) = v25;
        int32_t v34 = v14 + 0x84;
        int32_t v35 = call(f_00238440, 0x1BDB0C, v32, 5, v28, v12 + 0x2C);
        int32_t v38 = v14 + 0xB0;
        f32(v28 + 0x1C) = -5.0f;
        i32(v28 + 0x14) = 0;
        i32(v28 + 0x18) = 0;
        int32_t v42 = i32(0x3FE038);
        v14 += 0xDC;
        i32(v28 + 0xC) = v35;
        v8 -= 5;
        int32_t v43 = call(f_00238440, 0x1BDB3C, v42, 5, v33, v12 + 0x58);
        f32(v33 + 0x1C) = -5.0f;
        i32(v33 + 0x14) = 0;
        i32(v33 + 0x18) = 0;
        int32_t v49 = i32(0x3FE038);
        i32(v33 + 0xC) = v43;
        int32_t v50 = call(f_00238440, 0x1BDB60, v49, 5, v34, v12 + 0x84);
        f32(v34 + 0x1C) = -5.0f;
        int32_t v53 = v12 + 0xB0;
        i32(v34 + 0x14) = 0;
        i32(v34 + 0x18) = 0;
        int32_t v56 = i32(0x3FE038);
        v12 += 0xDC;
        i32(v34 + 0xC) = v50;
        v57 = call(f_00238440, 0x1BDB88, v56, 5, v38, v53);
        i32(v38 + 0xC) = v57;
        f32(v38 + 0x1C) = -5.0f;
        i32(v38 + 0x14) = 0;
        i32(v38 + 0x18) = 0;
        if (v8 < 0) {
            i32(self + 0xA9C) = 0;
            return ret(v57);
        }
    }
}
DECOMP_PORT(001BDA78, kDiffNoResult)

static void decomp_001BDBD8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v8;
    int32_t v16;
    Num r3 = f32(kRaceClock);
    int32_t v5 = self + 0x3BC;
    int32_t v6 = 0;
    int32_t v7 = i32(v5 + 0x20);
    for (;;) {
        v8 = 0;
        if (v7 != b) {
            v16 = v5 + 0x2C;
        } else {
            if (i32(v5 + 0x24) == c && r3 - 0.5f < f32(v5 + 0x28)) {
                v8 = 1;
                break;
            }
            v16 = v5 + 0x2C;
            if (v8 != 0) break;
        }
        if (i32(v16 + 0x20) == b && i32(v16 + 0x24) == c && r3 - 0.5f < f32(v16 + 0x28)) {
            v8 = 1;
            break;
        }
        int32_t v23 = v5 + 0x58;
        if (v8 != 0) break;
        if (i32(v23 + 0x20) == b && i32(v23 + 0x24) == c && r3 - 0.5f < f32(v23 + 0x28)) {
            v8 = 1;
            break;
        }
        int32_t v30 = v5 + 0x84;
        if (v8 != 0) break;
        if (i32(v30 + 0x20) == b && i32(v30 + 0x24) == c && r3 - 0.5f < f32(v30 + 0x28)) {
            v8 = 1;
            break;
        }
        int32_t v37 = v5 + 0xB0;
        if (v8 != 0) break;
        if (i32(v37 + 0x20) != b) {
            v5 += 0xDC;
        } else {
            if (i32(v37 + 0x24) != c) {
                v5 += 0xDC;
            } else {
                if (r3 - 0.5f < f32(v37 + 0x28)) v8 = 1;
                v5 += 0xDC;
            }
        }
        v6 += 5;
        if (v8 != 0 || v6 >= 0x28) break;
        v7 = i32(v5 + 0x20);
    }
    return ret(v8);
}
DECOMP_PORT(001BDBD8, 0)

static void decomp_001BDD28(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = self + 0x3C8;
    int32_t v9 = 0x27;
    int32_t v11 = v8;
    int32_t v12 = v8;
    int32_t v13 = v8;
    int32_t v14 = v8;
    int32_t v15 = v8;
    int32_t v16 = v8;
    int32_t v17 = v8;
    for (;;) {
        i32(v16 - 0xC) = 0;
        v9 -= 5;
        i32(v15 - 8) = 0;
        i32(v14 - 4) = 0;
        i32(v13) = 0;
        i32(v12 + 4) = 0;
        i32(v11 + 8) = 0;
        i32(v16 + 0x20) = 0;
        i32(v15 + 0x24) = 0;
        i32(v14 + 0x28) = 0;
        i32(v13 + 0x2C) = 0;
        i32(v12 + 0x30) = 0;
        i32(v11 + 0x34) = 0;
        i32(v16 + 0x4C) = 0;
        i32(v15 + 0x50) = 0;
        i32(v14 + 0x54) = 0;
        i32(v13 + 0x58) = 0;
        i32(v12 + 0x5C) = 0;
        i32(v11 + 0x60) = 0;
        i32(v16 + 0x78) = 0;
        i32(v15 + 0x7C) = 0;
        i32(v14 + 0x80) = 0;
        i32(v13 + 0x84) = 0;
        i32(v12 + 0x88) = 0;
        i32(v17 + 0x10) = 0x3FDF58;
        i32(v8 + 0xC) = 0;
        i32(v17 + 0x3C) = 0x3FDF58;
        i32(v8 + 0x38) = 0;
        i32(v17 + 0x68) = 0x3FDF58;
        i32(v8 + 0x64) = 0;
        i32(v17 + 0x94) = 0x3FDF58;
        i32(v11 + 0x8C) = 0;
        i32(v8 + 0x90) = 0;
        i32(v17 + 0xC0) = 0x3FDF58;
        i32(v16 + 0xA4) = 0;
        v17 += 0xDC;
        i32(v15 + 0xA8) = 0;
        v16 += 0xDC;
        i32(v14 + 0xAC) = 0;
        v15 += 0xDC;
        i32(v13 + 0xB0) = 0;
        v14 += 0xDC;
        i32(v12 + 0xB4) = 0;
        v13 += 0xDC;
        i32(v11 + 0xB8) = 0;
        v12 += 0xDC;
        i32(v8 + 0xBC) = 0;
        v11 += 0xDC;
        v8 += 0xDC;
        if (v9 == -1) {
            call(f_001BD480, 0x1BDE38, self);
            call(f_001BD5F0, 0x1BDE40, self);
            call(f_001BDA78, 0x1BDE48, self);
            return ret(self);
        }
    }
}
DECOMP_PORT(001BDD28, 0)

static void decomp_001BDE60(void) {
    Frame frame(0x20);
    call(f_001BF408, 0x1BDE7C, 0x1BDF50);
    int32_t v12 = call(f_001BF408, 0x1BDE88, 0x1BDEB8);
    int32_t v15 = i32(0x3CE928);
    if (v15 == 0) {
        i32(0x3CE928) = 0;
    } else {
        v12 = call(f_001BD1A0, 0x1BDE9C, v15, 3);
        i32(0x3CE928) = 0;
    }
    return ret(v12);
}
DECOMP_PORT(001BDE60, kDiffNoResult)

static void decomp_001BDEB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BDEB0, kDiffNoResult)

static void decomp_001BDEB8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    uint64_t v5 = u64(self + 8);
    uint64_t v6 = u64(self + 0x10);
    uint64_t v7 = u64(self + 0x18);
    u64(frame.sp) = u64(self);
    u64(frame.sp + 8) = v5;
    u64(frame.sp + 0x10) = v6;
    u64(frame.sp + 0x18) = v7;
    uint64_t v9 = u64(self + 0x28);
    uint64_t v10 = u64(self + 0x30);
    u64(frame.sp + 0x20) = u64(self + 0x20);
    u64(frame.sp + 0x28) = v9;
    u64(frame.sp + 0x30) = v10;
    call(f_00177328, 0x1BDF40, 2, frame.sp, 0x38);
    return ret(0x38);
}
DECOMP_PORT(001BDEB8, 0)

static void decomp_001BDF50(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    call(f_001BD2A8, 0x1BDF7C, i32(0x3CE928), self + 4, 0, 0, 0x64, Num(f32(self + 0x10)));
    return ret(0x14);
}
DECOMP_PORT(001BDF50, 0)

static void decomp_001BDF90(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_001BDFE0, 0x1BDFB0, self, 2);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001BDF90, kDiffNoResult)

static void decomp_001BDFE0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x1C) = 0x3FDF58;
    int32_t v9 = i32(self + 0x18);
    if (v9 != 0) {
        call_at(i32(i32(v9 + 0x80) + 8), 0x1BE01C, v9, 3);
        i32(self + 0x18) = 0;
    }
    int32_t v19 = b & 1;
    if (v19 == 0) return ret(v19);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001BDFE0, 0)
