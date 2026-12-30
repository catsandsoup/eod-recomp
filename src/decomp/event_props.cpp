// What an event sets on a track: stop signs and the flagpole.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0012E870(void), f_0013A2B0(void), f_0013A950(void), f_0013BBD8(void), f_001711B0(void), f_001D4140(void), f_001D4160(void);
void f_001D4178(void), f_001D4190(void), f_0020F4A0(void), f_0020F890(void), f_002112E8(void), f_00211BA8(void), f_00212C90(void);
void f_00212D08(void), f_00212E30(void), f_00212E40(void), f_002139C0(void), f_0022DA68(void), f_0034D7D0(void), f_0034D8A0(void);
void f_0034D988(void);
}

using namespace decomp_lang;

static void decomp_0020F508(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v2 = i32(0x3DC978);
    call(f_0034D8A0, 0x20F584, v2 - to_int(to_float(quotient(v2 * 0xEE, 0x280)) * 1.07f) + b, c + 0x40, quotient(v2 * 0xEE, 0x280), quotient(i32(0x3DC97C), 0xA));
    call(f_0034D988, 0x20F58C, 3);
    int32_t v44 = call(f_002112E8, 0x20F594, -1);
    int32_t v53 = visual_car(v44 * 4 + 0x3D1C90);
    uint64_t v55 = u64(v53 + 0xC);
    uint64_t v56 = u64(v53 + 0x14);
    uint64_t v57 = u64(v53 + 0x1C);
    u64(frame.sp) = u64(v53 + 4);
    u64(frame.sp + 8) = v55;
    u64(frame.sp + 0x10) = v56;
    u64(frame.sp + 0x18) = v57;
    uint64_t v59 = u64(v53 + 0x2C);
    u64(frame.sp + 0x20) = u64(v53 + 0x24);
    u64(frame.sp + 0x28) = v59;
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0xC) + f32(frame.sp + 0x18);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x14) + f32(frame.sp + 0x20);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x10) + f32(frame.sp + 0x1C);
    uint64_t v76 = u64(v53 + 0xC);
    uint64_t v77 = u64(v53 + 0x14);
    uint64_t v78 = u64(v53 + 0x1C);
    u64(frame.sp) = u64(v53 + 4);
    u64(frame.sp + 8) = v76;
    u64(frame.sp + 0x10) = v77;
    u64(frame.sp + 0x18) = v78;
    i32(frame.sp + 0x20) = i32(v53 + 0x24);
    Num r83 = -f32(frame.sp + 0x18);
    Num r84 = -f32(frame.sp + 0x1C);
    Num r85 = -f32(frame.sp + 0x20);
    f32(frame.sp + 0x18) = r83;
    f32(frame.sp + 0x1C) = r84;
    f32(frame.sp + 0x20) = r85;
    Num r86 = f32(frame.sp + 0x10);
    Num r87 = f32(frame.sp + 0x14);
    Num r90 = f32(frame.sp + 0xC);
    f32(frame.sp) = r86 * r85 - r87 * r84;
    f32(frame.sp + 4) = r87 * r83 - r90 * r85;
    f32(frame.sp + 8) = r90 * r84 - r86 * r83;
    f32(frame.sp) = -f32(frame.sp);
    f32(frame.sp + 4) = -f32(frame.sp + 4);
    f32(frame.sp + 8) = -f32(frame.sp + 8);
    call(f_0034D7D0, 0x20F720, frame.sp);
    call(f_00212E40, 0x20F728);
    call(f_00212C90, 0x20F744, i32(self * 4 + 0x495C78), 0);
    call(f_0020F4A0, 0x20F74C);
    return ret(call(f_00212E30, 0x20F754));
}
DECOMP_PORT(0020F508, 0)

static void decomp_0020F768(void) {
    return tail(f_001D4178);
}
DECOMP_PORT(0020F768, kDiffNoResult)

static void decomp_0020F780(void) {
    return tail(f_001D4160);
}
DECOMP_PORT(0020F780, kDiffNoResult)

static void decomp_0020F798(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v22;
    int32_t v2 = -1;
    if (self != -1) {
        if (self >= 0) {
            v2 = self < call(f_001D4140, 0x20F824);
            if (v2 != 0) return tail(frame, f_001D4190, self, 0);
        }
    } else {
        v2 = i32(setup_fix(0x9B98C));
        int32_t i = 0;
        if (v2 > 0) {
            int32_t v15 = 0x9B02C;
            for (;;) {
                if (i32(v15) != 0x54) {
                    v22 = i32(setup_fix(0x9B98C));
                } else {
                    call(f_001D4190, 0x20F7F8, i, 0);
                    v22 = i32(setup_fix(0x9B98C));
                }
                ++i;
                v2 = i < v22;
                v15 += 0x78;
                if (v2 == 0) break;
            }
        }
    }
    return ret(v2);
}
DECOMP_PORT(0020F798, kDiffNoResult)

static void decomp_0020F870(void) {
    Frame frame(0x10);
    call(f_00212D08, 0x20F880, 0);
    return tail(frame, f_0020F4A0);
}
DECOMP_PORT(0020F870, 0)

static void decomp_0020F890(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r15 = f32(self);
    f32(frame.sp + 0x2C) = f32(self + 4);
    f32(frame.sp + 0x24) = r15;
    i32(frame.sp + 0x28) = 0;
    call(f_00211BA8, 0x20F8D4, frame.sp + 0x24, frame.sp + 0xC, frame.sp + 0x30);
    Num r20 = f32(b + 4);
    Num r22 = f32(b);
    i32(frame.sp + 0x1C) = 0;
    f32(frame.sp + 0x18) = r22;
    f32(frame.sp + 0x20) = r20;
    Num r23 = f32(frame.sp + 0x10);
    Num r24 = f32(frame.sp + 0x14);
    Num r25 = f32(frame.sp + 0x1C);
    Num r26 = f32(frame.sp + 0xC);
    f32(frame.sp) = r23 * r20 - r24 * r25;
    f32(frame.sp + 8) = r26 * r25 - r23 * r22;
    f32(frame.sp + 4) = r24 * r22 - r26 * r20;
    Num r33 = f32(frame.sp + 4);
    Num r34 = f32(frame.sp + 8);
    Num r35 = f32(frame.sp);
    f32(frame.sp + 0x18) = r33 * r24 - r34 * r23;
    f32(frame.sp + 0x1C) = r34 * r26 - r35 * r24;
    f32(frame.sp + 0x20) = r35 * r23 - r33 * r26;
    Num r47 = rsqrt(1.0f, r35 * r35 + r33 * r33 + r34 * r34);
    Num r48 = f32(frame.sp + 0x18);
    Num r49 = f32(frame.sp + 0x1C);
    Num r51 = f32(frame.sp + 0x20);
    Num r59 = rsqrt(1.0f, r48 * r48 + r49 * r49 + r51 * r51);
    f32(frame.sp + 8) = r34 * r47;
    Num r60 = rsqrt(1.0f, r26 * r26 + r23 * r23 + r24 * r24);
    f32(frame.sp + 0x20) = r51 * r59;
    f32(frame.sp + 0x14) = r24 * r60;
    f32(frame.sp) = r35 * r47;
    f32(frame.sp + 4) = r33 * r47;
    f32(frame.sp + 0xC) = r26 * r60;
    f32(frame.sp + 0x10) = r23 * r60;
    f32(frame.sp + 0x18) = r48 * r59;
    f32(frame.sp + 0x1C) = r49 * r59;
    return ret(call(f_0022DA68, 0x20F9EC, c, frame.sp, r23));
}
DECOMP_PORT(0020F890, kDiffNoResult)

static void decomp_0020FA08(void) {
    Frame frame(0x50);
    call(f_001711B0, 0x20FA28, frame.sp);
    Num r15 = f32(frame.sp) - f32(frame.sp + 8);
    Num r18 = f32(frame.sp + 0xC) - f32(frame.sp + 4);
    Num r21 = rsqrt(1.0f, r18 * r18 + r15 * r15);
    f32(frame.sp + 0x14) = r15 * r21;
    f32(frame.sp + 0x10) = r18 * r21;
    call(f_0020F890, 0x20FA74, frame.sp, frame.sp + 0x10, 0x4062F0 /* "stopsign_tire" */);
    return ret(call(f_0020F890, 0x20FA84, frame.sp + 8, frame.sp + 0x10, 0x4062F0 /* "stopsign_tire" */));
}
DECOMP_PORT(0020FA08, kDiffNoResult)

static void decomp_0020FA98(void) {
    Frame frame(0x190);
    int32_t i = 0;
    call(f_0013A2B0, 0x20FAEC, frame.sp, 0, 4);
    Num r32 = f32(i32(frame.sp + 0x2C) + 0xC);
    int32_t v37 = frame.sp + 0xA0;
    i32(frame.sp + 0x70) = 0x4647504C;
    i32(frame.sp + 0x74) = 0x30;
    f32(frame.sp + 0x78) = 1000000.0f;
    f32(frame.sp + 0x84) = 1000000.0f;
    int32_t v45 = v37;
    f32(frame.sp + 0x80) = 1000000.0f;
    f32(frame.sp + 0x7C) = 1000000.0f;
    f32(frame.sp + 0xB0) = r32 * 0.4f;
    f32(frame.sp + 0xB4) = r32 * 0.9f;
    u64(frame.sp + 0xA0) = u64(frame.sp + 0xB0);
    for (;;) {
        call(f_0013A950, 0x20FB90, frame.sp + 0xC0, frame.sp, Num(f32(v37 + i * 4)));
        Num r55 = f32(frame.sp + 0xC4);
        int32_t v56 = i32(frame.sp + 0xC0);
        int32_t v57 = i32(v56 + 0x14);
        Num r58 = f32(v56);
        f32(frame.sp + 0x88) = r58 + (f32(v57) - r58) * r55;
        Num r63 = f32(v56 + 4);
        f32(frame.sp + 0x8C) = r63 + (f32(v57 + 4) - r63) * r55;
        Num r68 = f32(v56 + 8);
        Num r72 = r68 + (f32(v57 + 8) - r68) * r55;
        f32(frame.sp + 0x90) = r72;
        Num r73 = f32(v56 + 0xC);
        v37 = frame.sp + 0xA0;
        ++i;
        Num r85 = r73 + (f32(v57 + 0xC) - r73) * r55;
        Num r88 = rsqrt(1.0f, r72 * r72 + r85 * r85);
        f32(frame.sp + 0x94) = r85 * r88;
        f32(frame.sp + 0x90) = r72 * r88;
        u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
        Num r93 = f32(frame.sp + 0xD0);
        Num r94 = -f32(frame.sp + 0xD4);
        int32_t v95 = i32(frame.sp + 0xC0);
        f32(frame.sp + 0xD4) = r93;
        f32(frame.sp + 0xD0) = r94;
        Num r99 = f32(v95 + 0x28) * 0.25f;
        f32(frame.sp + 0x8C) = f32(frame.sp + 0x8C) + r93 * r99;
        f32(frame.sp + 0x88) = f32(frame.sp + 0x88) + r94 * r99;
        f32(frame.sp + 0x98) = f32(v95 + 0x28) * 0.4f;
        Num r106 = f32(v45);
        v45 += 4;
        f32(frame.sp + 0x9C) = r106;
        int32_t v107 = call(f_0012E870, 0x20FCA8, 0x40, 0x406300 /* "flagpole" */);
        int32_t v116 = call(f_002139C0, 0x20FCC4, v107, frame.sp + 0x70, 0x406310 /* "flagpole.mod" */, 0x406320 /* "flagpole_light" */);
        int32_t v119 = i32(0x495CAC);
        int32_t v122 = i32(0x495CB0);
        int32_t v124 = i32(0x495CB8);
        i32(v119 * 4 + i32(0x495CB4)) = v116;
        i32(0x495CAC) = v119 + 1;
        i32(v122 * 4 + v124) = v116;
        i32(0x495CB0) = v122 + 1;
        if (i >= 2) return ret(call(f_0013BBD8, 0x20FD10, frame.sp, 2));
    }
}
DECOMP_PORT(0020FA98, kDiffNoResult)
