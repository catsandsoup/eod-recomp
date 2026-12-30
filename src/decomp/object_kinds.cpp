// Kinds of objects a track can hold, by name.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0012E870(void), f_0034FC68(void), f_00355290(void), f_00359280(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_002219E0(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x2219F8, 4, 0x408000 /* "FacingTest" */);
    i32(v6) = 0x408010;
    return ret(v6);
}
DECOMP_PORT(002219E0, 0)

static void decomp_00221A18(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221A30, 4, 0x407FF0 /* "PinkTriangle" */);
    i32(v6) = 0x408040;
    return ret(v6);
}
DECOMP_PORT(00221A18, 0)

static void decomp_00221A50(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x221A6C, 0x88, 0x407FE0 /* "EffectSource" */);
    i32(v7) = 0x408070;
    call(f_003A5FD0, 0x221A8C, v7 + 4, 0, 0x80);
    i32(v7 + 0x84) = 0;
    return ret(v7);
}
DECOMP_PORT(00221A50, 0)

static void decomp_00221AA8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221AC0, 8, 0x407FD8 /* "Water" */);
    i32(v6) = 0x4080A0;
    i32(v6 + 4) = 0;
    return ret(v6);
}
DECOMP_PORT(00221AA8, 0)

static void decomp_00221AE0(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221AF8, 4, 0x407FC8 /* "Fireworks" */);
    i32(v6) = 0x4080D0;
    return ret(v6);
}
DECOMP_PORT(00221AE0, 0)

static void decomp_00221B50(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221B68, 0xC, 0x407FB0 /* "XFader" */);
    i32(v6) = 0x408130;
    i32(v6 + 4) = 0;
    i32(v6 + 8) = 0;
    return ret(v6);
}
DECOMP_PORT(00221B50, 0)

static void decomp_00221B90(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221BA8, 8, 0x407FA0 /* "LeaderBoard" */);
    i32(v6) = 0x408160;
    i32(v6 + 4) = 0;
    return ret(v6);
}
DECOMP_PORT(00221B90, 0)

static void decomp_00221BC8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221BE0, 4, 0x407F90 /* "OptTerrain" */);
    i32(v6) = 0x408190;
    return ret(v6);
}
DECOMP_PORT(00221BC8, 0)

static void decomp_00221C00(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221C18, 4, 0x407F80 /* "NamedPoint" */);
    i32(v6) = 0x408228;
    return ret(v6);
}
DECOMP_PORT(00221C00, 0)

static void decomp_00221C38(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x221C54, 8, 0x407F70 /* "MultiFacing" */);
    i32(v7) = 0x408378;
    i32(v7 + 4) = call(f_00355290, 0x221C74, 0x407BA8 /* "turn.tex" */, 0);
    return ret(v7);
}
DECOMP_PORT(00221C38, 0)

static void decomp_00221C90(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221CA8, 8, 0x407F68 /* "Rotator" */);
    i32(v6) = 0x4081F8;
    i32(v6 + 4) = 0;
    return ret(v6);
}
DECOMP_PORT(00221C90, 0)

static void decomp_00221E80(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221E98, 4, 0x407F10 /* "Dyno" */);
    i32(v6) = 0x4081C8;
    return ret(v6);
}
DECOMP_PORT(00221E80, 0)

static void decomp_00221EB8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221ED0, 4, 0x407F00 /* "AxisFacing" */);
    i32(v6) = 0x4083D8;
    return ret(v6);
}
DECOMP_PORT(00221EB8, 0)

static void decomp_00221EF0(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221F08, 4, 0x407EF0 /* "PointFacing" */);
    i32(v6) = 0x4083A8;
    return ret(v6);
}
DECOMP_PORT(00221EF0, 0)

static void decomp_00221F28(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x221F40, 4, 0x407EE8 /* "Generic" */);
    i32(v6) = 0x408408;
    return ret(v6);
}
DECOMP_PORT(00221F28, 0)

static void decomp_00221F60(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0034FC68, 0x221F74);
    Num r13 = f32(self + 0x18);
    Num r15 = f32(self + 0x24) - f32(v6 + 0x24);
    int32_t v16 = 1;
    f32(frame.sp) = r15;
    Num r20 = f32(self + 0x28) - f32(v6 + 0x28);
    f32(frame.sp + 4) = r20;
    Num r23 = f32(self + 0x2C) - f32(v6 + 0x2C);
    f32(frame.sp + 8) = r23;
    Num r25 = f32(self + 0x1C);
    if (!(r15 * r13 + r20 * r25 + r23 * f32(self + 0x20) < 0.0f)) v16 = 0;
    return ret_f(r25, v16);
}
DECOMP_PORT(00221F60, kDiffFloatRet)

static void decomp_00221FF8(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v15 = call(f_0012E870, 0x222028, 0xC, 0x407EE0 /* "mlfto" */);
    i32(v15 + 4) = c + 0x2C;
    i32(v15 + 8) = d;
    i32(v15) = 0x408438;
    return tail(frame, f_00359280, b, v15);
}
DECOMP_PORT(00221FF8, 0)
