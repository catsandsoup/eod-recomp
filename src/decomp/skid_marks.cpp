// Skid marks and other ribbons laid on the ground.
// A mark is a list of joints per wheel. The ribbon itself is written by 0x2EF6E0, which stays original: it runs on the console's second processor,
// and src/native_effects_imm.cpp draws the ribbon natively.
// Memory it takes, bytes: "skid tab" 18432.
// State: 0x4AE6B0, 0x3D9480, 0x4AE6B4, 0x3D9484, 0x4AE6B8, 0x4AE6A0, 0x3D947C, 0x4AE6A4.
// Called by: effects.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/effects.h"

extern "C" {
void f_00119290(void), f_0012DC38(void), f_0012E7D0(void), f_002112B8(void), f_002114B0(void), f_002114D0(void), f_002E8768(void);
void f_002E87B0(void), f_002EEC20(void), f_002EED80(void), f_002EEE90(void), f_002EF010(void), f_002EF128(void), f_002EF6E0(void);
void f_0034DFE0(void), f_0034E4D8(void), f_0034E518(void), f_0034F4A8(void), f_0034F710(void), f_0034F760(void), f_0034F888(void);
void f_0034F8D0(void), f_00351320(void), f_00355290(void), f_0035DF10(void), f_00361BC8(void), f_0039C890(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// SkidMarksBegin
static void decomp_002EEB80(void) {
    Frame frame(0x20);
    int32_t v9 = call(f_0012E7D0, 0x2EEBA4, 0x4800, 0x41FF50 /* "skid tab" */);
    int32_t v14 = 0x8F;
    for (;;) {
        v14 -= 0x30;
        if (v14 == -1) {
            skid_mark::marks() = v9;
            int32_t v15 = call(f_002E87B0, 0x2EEBD4);
            skid_mark::by_wheel() = call(f_0012E7D0, 0x2EEBEC, v15 * 0x30, 0x41FF60 /* "skid cartab" */);
            i32(0x4AE6B8) = call(f_00355290, 0x2EEC04, i32(0x3D947C), 0);
            return tail(frame, f_002EEC20);
        }
    }
}
DECOMP_PORT(002EEB80, kDiffNoResult)

// SkidMarksReset
static void decomp_002EEC20(void) {
    Frame frame(0x20);
    skid_mark::oldest() = -1;
    skid_mark::newest() = -1;
    int32_t v8 = call(f_002E87B0, 0x2EEC48);
    return tail(frame, f_003A5FD0, skid_mark::by_wheel(), 0, v8 * 0x30);
}
DECOMP_PORT(002EEC20, kDiffNoResult)

// SkidMarksDraw
static void decomp_002EEC70(void) {
    Frame frame(0x30);
    int32_t v44;
    int32_t v5 = skid_mark::oldest();
    if (v5 >= 0) {
        int32_t v8 = call(f_002112B8, 0x2EEC94, -1);
        v5 = (uint32_t)v8 < (uint32_t)2;
        if (v5 == 0) {
            v5 = v8 ^ 3;
            if (v5 != 0) {
                call(f_0034F760, 0x2EECBC);
                call(f_0034E4D8, 0x2EECD0, Num(1.1f));
                Num r28 = call_f(f_0034F4A8, 0x2EECDC, Num(f32(0x4AE6A0)));
                call(f_0034DFE0, 0x2EECE8, 8);
                call(f_0034F8D0, 0x2EECF4, i32(0x4AE6B8));
                int32_t v40 = skid_mark::oldest();
                int32_t v41 = skid_mark::newest();
                int32_t v43 = v41 - v40;
                if (v41 < v40) {
                    v44 = v43 + 0xC1;
                } else {
                    v44 = v43 + 1;
                }
                if (call(f_0035DF10, 0x2EED24, v44 * 0xC) != 0) {
                    call(f_002EF6E0, 0x2EED34);
                    call(f_00361BC8, 0x2EED3C);
                }
                call(f_0034F888, 0x2EED44);
                call(f_0034F4A8, 0x2EED4C, r28);
                call(f_0034E518, 0x2EED54);
                return tail(frame, f_0034F710);
            }
        }
    }
    return ret(v5);
}
DECOMP_PORT(002EEC70, kDiffNoResult)

// SkidMarkStart
static void decomp_002EED80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t mark;
    int32_t v3 = skid_mark::oldest();
    if (v3 >= 0) {
        int32_t v9 = skid_mark::newest();
        if (modulo(v9 + 1, 0xC0) == v3) skid_mark::oldest() = modulo(modulo(v9 + 1, 0xC0) + 1, 0xC0);
        skid_mark::newest() = modulo(v9 + 1, 0xC0);
        mark = skid_mark::marks() + modulo(v9 + 1, 0xC0) * 0x60;
    } else {
        skid_mark::newest() = 0;
        skid_mark::oldest() = 0;
        mark = skid_mark::marks();
    }
    int32_t v25 = i32(self + 8);
    u64(mark) = u64(self);
    i32(mark + 8) = v25;
    i32(mark + 0xC) = 0;
    int32_t v28 = i32(self + 8);
    u64(mark + 0x30) = u64(self);
    i32(mark + 0x38) = v28;
    skid_mark::time(mark) = x1;
    int32_t v34 = i32(b + 8);
    u64(mark + 0x10) = u64(b);
    i32(mark + 0x18) = v34;
    skid_mark::strength(mark) = x0;
    int32_t v37 = i32(b + 8);
    u64(mark + 0x40) = u64(b);
    i32(mark + 0x48) = v37;
    skid_mark::strength_end(mark) = x0;
    i32(mark + 0x20) = 0;
    i32(mark + 0x28) = 0;
    i32(mark + 0x24) = 0;
    skid_mark::half_length(mark) = 0.0f;
    i32(mark + 0x50) = 0;
    i32(mark + 0x58) = 0;
    i32(mark + 0x54) = 0;
    return ret(mark);
}
DECOMP_PORT(002EED80, 0)

// SkidMarkCorners
static void decomp_002EEE90(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r1 = f32(c);
    Num r7 = f32(c + 8);
    Num r11 = f32(c + 4) - f32(self + 4);
    int32_t v13 = i32(c + 8);
    u64(self + 0x30) = u64(c);
    i32(self + 0x38) = v13;
    f32(self + 0x3C) = x1;
    Num r16 = r1 - f32(self);
    uint64_t v18 = u64(d);
    int32_t v19 = i32(d + 8);
    u64(self + 0x40) = v18;
    i32(self + 0x48) = v19;
    f32(self + 0x4C) = x0;
    Num r27 = f32(self + 4) - f32(c + 4);
    Num r28 = f32(self + 8) - f32(c + 8);
    Num r31 = f32(self) - f32(c);
    f32(frame.sp + 8) = r7 - f32(self + 8);
    f32(frame.sp) = r16;
    f32(frame.sp + 4) = r11;
    f32(frame.sp + 0x10) = r31;
    f32(frame.sp + 0x14) = r27;
    f32(frame.sp + 0x18) = r28;
    f32(self + 0x2C) = sqrt(r31 * r31 + r27 * r27 + r28 * r28) * 0.5f;
    if (b == 0) {
        int32_t v61 = i32(frame.sp + 8);
        u64(self + 0x20) = u64(frame.sp);
        i32(self + 0x28) = v61;
    } else {
        Num r41 = f32(b + 4);
        Num r42 = f32(b + 0x30) - f32(b);
        Num r43 = f32(b + 8);
        f32(frame.sp + 0x10) = r42;
        Num r46 = f32(b + 0x34) - r41;
        f32(frame.sp + 0x14) = r46;
        Num r48 = f32(b + 0x38);
        f32(self + 0x20) = r16 + r42;
        f32(frame.sp + 0x18) = r48 - r43;
        f32(self + 0x24) = r11 + r46;
        f32(self + 0x28) = f32(frame.sp + 8) + f32(frame.sp + 0x18);
        f32(self + 0x20) = f32(self + 0x20) * 0.5f;
        f32(self + 0x24) = f32(self + 0x24) * 0.5f;
        f32(self + 0x28) = f32(self + 0x28) * 0.5f;
        v18 = u64(self + 0x20);
        int32_t v59 = i32(self + 0x28);
        u64(b + 0x50) = v18;
        i32(b + 0x58) = v59;
    }
    return ret(v18);
}
DECOMP_PORT(002EEE90, kDiffNoResult)

// SkidMarksForgetOld
static void decomp_002EF010(void) {
    const Num x0 = arg_f(0);
    int32_t v53;
    int32_t v2 = skid_mark::oldest();
    if (!(20.0f < x0 - f32(v2 * 0x60 + skid_mark::marks() + 0x3C))) {
        skid_mark::oldest() = v2;
    } else {
        int32_t v16 = skid_mark::newest();
        for (;;) {
            int32_t v17 = v2 + 1;
            if (v2 == v16) {
                skid_mark::oldest() = -1;
                skid_mark::newest() = -1;
                return ret(-1);
            }
            v2 = modulo(v17, 0xC0);
            v16 = skid_mark::newest();
            if (!(20.0f < x0 - f32(v2 * 0x60 + skid_mark::marks() + 0x3C))) {
                skid_mark::oldest() = v2;
                break;
            }
        }
    }
    for (;;) {
        int32_t v43 = v2 * 0x60;
        int32_t v45 = skid_mark::marks();
        int32_t v46 = v2 ^ skid_mark::newest();
        f32(v43 + v45 + 0x1C) = f32(v43 + v45 + 0x1C) * 0.9975f;
        v53 = skid_mark::marks();
        v2 = modulo(v2 + 1, 0xC0);
        f32(v43 + v53 + 0x4C) = f32(v43 + v53 + 0x4C) * 0.9975f;
        if (v46 == 0) return ret(v53);
    }
}
DECOMP_PORT(002EF010, kDiffNoResult)

// SkidMarksOfCar
static void decomp_002EF128(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r256;
    Num r257;
    Num r258;
    Num r259;
    Num r134;
    Num r135;
    Num r136;
    Num r137;
    Num r138;
    Num r262;
    Num r141;
    int32_t v274;
    int32_t v276;
    int32_t v22;
    int32_t v151;
    int32_t v287;
    Num r33;
    Num r171;
    int32_t v48;
    int32_t v49;
    Num r50;
    Num r51;
    int32_t v179;
    int32_t v184;
    Num r186;
    Num r187;
    Num r188;
    int32_t v63;
    Num r192;
    Num r65;
    Num r66;
    Num r67;
    Num r193;
    Num r194;
    Num r198;
    Num r71;
    Num r72;
    Num r73;
    Num r199;
    Num r200;
    Num r77;
    Num r78;
    Num r79;
    Num r255;
    v22 = call(f_002E8768, 0x2EF178, self);
    r33 = f32(v22);
    i32(frame.sp + 0x44) = self * 0x30;
    v48 = v22 + 0x74;
    v49 = v22 + 0x68;
    r50 = f32(v22 + 0xC);
    r51 = f32(v22 + 0x18);
    i32(frame.sp + 0x40) = 0;
    for (;;) {
        v63 = skid_mark::by_wheel() + i32(frame.sp + 0x44) + i32(frame.sp + 0x40) * 0xC;
        if ((i32(v49 + 0x20) & 1) == 0) {
            v184 = i32(frame.sp + 0x40);
            if (i32(v63) == 0) goto L2EF674;
            if (frame.sp != v49) {
                f32(frame.sp) = f32(v49) * r33 + f32(v49 + 4) * r50 + f32(v49 + 8) * r51;
                f32(frame.sp + 4) = f32(v49) * f32(v22 + 4) + f32(v49 + 4) * f32(v22 + 0x10) + f32(v49 + 8) * f32(v22 + 0x1C);
                f32(frame.sp + 8) = f32(v49) * f32(v22 + 8) + f32(v49 + 4) * f32(v22 + 0x14) + f32(v49 + 8) * f32(v22 + 0x20);
            } else {
                r186 = f32(frame.sp);
                r187 = f32(frame.sp + 4);
                r188 = f32(frame.sp + 8);
                r192 = f32(v22 + 0x1C);
                r193 = f32(v22 + 4);
                r194 = f32(v22 + 0x10);
                r198 = f32(v22 + 8);
                r199 = f32(v22 + 0x14);
                r200 = f32(v22 + 0x20);
                f32(frame.sp) = r186 * r33 + r187 * r50 + r188 * r51;
                f32(frame.sp + 4) = r186 * r193 + r187 * r194 + r188 * r192;
                f32(frame.sp + 8) = r186 * r198 + r187 * r199 + r188 * r200;
            }
            f32(frame.sp) = f32(frame.sp) + f32(v22 + 0x24);
            f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v22 + 0x28);
            f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v22 + 0x2C);
            if (frame.sp + 0x30 != v22 + 0x40 && frame.sp + 0x30 != v48) {
                f32(frame.sp + 0x30) = f32(v22 + 0x44) * f32(v48 + 8) - f32(v22 + 0x48) * f32(v48 + 4);
                f32(frame.sp + 0x34) = f32(v22 + 0x48) * f32(v48) - f32(v22 + 0x40) * f32(v48 + 8);
                f32(frame.sp + 0x38) = f32(v22 + 0x40) * f32(v48 + 4) - f32(v22 + 0x44) * f32(v48);
            } else {
                r255 = f32(v22 + 0x44);
                r256 = f32(v48 + 8);
                r257 = f32(v22 + 0x48);
                r258 = f32(v48 + 4);
                r259 = f32(v48);
                r262 = f32(v22 + 0x40);
                f32(frame.sp + 0x30) = r255 * r256 - r257 * r258;
                f32(frame.sp + 0x38) = r262 * r258 - r255 * r259;
                f32(frame.sp + 0x34) = r257 * r259 - r262 * r256;
            }
            v274 = i32(v63);
            v276 = i32(v63 + 4);
            f32(frame.sp + 0x10) = f32(frame.sp + 0x30) * 0.15f;
            f32(frame.sp + 0x14) = f32(frame.sp + 0x34) * 0.15f;
            f32(frame.sp + 0x18) = f32(frame.sp + 0x38) * 0.15f;
            call(f_002EEE90, 0x2EF65C, v274, v276, frame.sp, frame.sp + 0x10, Num(max(0.0f, min(f32(v48 + 0x10) * 0.07f + 0.1f, 1.0f))), x0);
            i32(v63) = 0;
            i32(v63 + 4) = 0;
        } else {
            if (frame.sp != v49) {
                f32(frame.sp) = f32(v49) * r33 + f32(v49 + 4) * r50 + f32(v49 + 8) * r51;
                f32(frame.sp + 4) = f32(v49) * f32(v22 + 4) + f32(v49 + 4) * f32(v22 + 0x10) + f32(v49 + 8) * f32(v22 + 0x1C);
                f32(frame.sp + 8) = f32(v49) * f32(v22 + 8) + f32(v49 + 4) * f32(v22 + 0x14) + f32(v49 + 8) * f32(v22 + 0x20);
            } else {
                r65 = f32(frame.sp);
                r66 = f32(frame.sp + 4);
                r67 = f32(frame.sp + 8);
                r71 = f32(v22 + 0x1C);
                r72 = f32(v22 + 4);
                r73 = f32(v22 + 0x10);
                r77 = f32(v22 + 8);
                r78 = f32(v22 + 0x14);
                r79 = f32(v22 + 0x20);
                f32(frame.sp) = r65 * r33 + r66 * r50 + r67 * r51;
                f32(frame.sp + 4) = r65 * r72 + r66 * r73 + r67 * r71;
                f32(frame.sp + 8) = r65 * r77 + r66 * r78 + r67 * r79;
            }
            f32(frame.sp) = f32(frame.sp) + f32(v22 + 0x24);
            f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v22 + 0x28);
            f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v22 + 0x2C);
            if (frame.sp + 0x20 != v22 + 0x40 && frame.sp + 0x20 != v48) {
                f32(frame.sp + 0x20) = f32(v22 + 0x44) * f32(v48 + 8) - f32(v22 + 0x48) * f32(v48 + 4);
                f32(frame.sp + 0x24) = f32(v22 + 0x48) * f32(v48) - f32(v22 + 0x40) * f32(v48 + 8);
                f32(frame.sp + 0x28) = f32(v22 + 0x40) * f32(v48 + 4) - f32(v22 + 0x44) * f32(v48);
            } else {
                r134 = f32(v22 + 0x44);
                r135 = f32(v48 + 8);
                r136 = f32(v22 + 0x48);
                r137 = f32(v48 + 4);
                r138 = f32(v48);
                r141 = f32(v22 + 0x40);
                f32(frame.sp + 0x20) = r134 * r135 - r136 * r137;
                f32(frame.sp + 0x28) = r141 * r137 - r134 * r138;
                f32(frame.sp + 0x24) = r136 * r138 - r141 * r135;
            }
            v151 = i32(v63);
            f32(frame.sp + 0x10) = f32(frame.sp + 0x20) * 0.15f;
            f32(frame.sp + 0x14) = f32(frame.sp + 0x24) * 0.15f;
            f32(frame.sp + 0x18) = f32(frame.sp + 0x28) * 0.15f;
            if (v151 != 0) {
                call(f_002EEE90, 0x2EF404, v151, i32(v63 + 4), frame.sp, frame.sp + 0x10, Num(max(0.0f, min(f32(v48 + 0x10) * 0.07f + 0.1f, 1.0f))), x0);
                v151 = i32(v63);
                if (v151 == 0) {
                    r171 = f32(v48 + 0x10);
                    goto L2EF438;
                }
                if (!(f32(v63 + 8) + 0.25f < x0)) {
                    r33 = f32(v22);
                    goto L2EF668;
                }
            }
            r171 = f32(v48 + 0x10);
L2EF438:
            i32(v63 + 4) = v151;
            v179 = call(f_002EED80, 0x2EF45C, frame.sp, frame.sp + 0x10, Num(max(0.0f, min(r171 * 0.07f + 0.1f, 1.0f))), x0);
            f32(v63 + 8) = x0;
            i32(v63) = v179;
        }
        r33 = f32(v22);
L2EF668:
        r50 = f32(v22 + 0xC);
        r51 = f32(v22 + 0x18);
        v184 = i32(frame.sp + 0x40);
L2EF674:
        v48 += 0x2C;
        i32(frame.sp + 0x40) = v184 + 1;
        v287 = v184 + 1 < 4;
        v49 += 0x2C;
        if (v287 == 0) return ret(v287);
    }
}
DECOMP_PORT(002EF128, kDiffNoResult)

// SkidMarkSelf
static void decomp_002EF6D8(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(002EF6D8, 0)

// SkidMarksStaticInit
static void decomp_002EFDF8(void) {
    Frame frame(0x20);
    Num r17;
    int32_t v15;
    call(f_00119290, 0x2EFE14, 0x4AE6A8);
    i32(0x4AE6A4) = (int32_t)0xFFFF0000u;
    call(f_0039C890, 0x2EFE30, Num(3.3333333f));
    v15 = result();
    r17 = result_f();
    Num r22 = r17 * 1.442695f;
    f32(0x4AE6A0) = r22;
    return ret_f(r22, v15);
}
DECOMP_PORT(002EFDF8, kDiffFloatRet)

// SkidMarksUpdate
static void decomp_002EFE58(void) {
    Frame frame(0x30);
    int32_t v13;
    if (!(abs(call_f(f_002114B0, 0x2EFE6C)) <= 1.1920929e-07f)) {
        Num r18 = call_f(f_002114D0, 0x2EFEA0);
        if (skid_mark::oldest() >= 0) call(f_002EF010, 0x2EFEB8, r18);
        int32_t i = 0;
        for (;;) {
            v13 = i < call(f_002E87B0, 0x2EFED4);
            int32_t v30 = i;
            if (v13 == 0) break;
            call(f_002EF128, 0x2EFEC8, v30, r18);
            ++i;
        }
    } else {
        v13 = 1;
    }
    return ret(v13);
}
DECOMP_PORT(002EFE58, kDiffNoResult)

// SkidMarksEnd
static void decomp_002EFEF8(void) {
    Frame frame(0x30);
    call(f_00351320, 0x2EFF18, i32(0x4AE6B8));
    int32_t v11 = -1;
    int32_t v12 = skid_mark::by_wheel();
    i32(0x4AE6B8) = -1;
    if (v12 != 0) v11 = call(f_0012DC38, 0x2EFF30, v12);
    skid_mark::by_wheel() = 0;
    int32_t v16 = skid_mark::marks();
    if (v16 == 0) {
        skid_mark::marks() = 0;
    } else {
        v11 = call(f_0012DC38, 0x2EFF4C, v16);
        skid_mark::marks() = 0;
    }
    return ret(v11);
}
DECOMP_PORT(002EFEF8, kDiffNoResult)
