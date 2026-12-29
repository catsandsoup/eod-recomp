// Moving bodies: pose, forces, impulses and the contacts between them.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_00179C40(void), f_00179CB8(void), f_00179CE8(void);
void f_00179F40(void), f_0017A490(void), f_0017A498(void), f_0017A6A8(void), f_0017AEB8(void), f_0017AEC8(void), f_0017AF80(void);
void f_0017B020(void), f_0017B030(void), f_0017B050(void), f_0017B558(void), f_0017B708(void), f_0017D2C0(void), f_0017DA50(void);
void f_001A0720(void), f_001AE940(void), f_001AEE98(void), f_001AF160(void), f_001D5A28(void), f_001D5AF0(void), f_001D5B60(void);
void f_00212778(void), f_00331E48(void), f_0039BB28(void), f_0039BD68(void), f_0039C428(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_0017A490(void) {
    const int32_t self = arg(0);
    return tail(f_0017A498, self);
}
DECOMP_PORT(0017A490, 0)

// SceneObjectUpdateBounds
static void decomp_0017A498(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    if (self + 0x58 != self + 0x28) {
        Num r36 = f32(self + 0x28);
        f32(self + 0x58) = r36 * f32(self + 0x64) + f32(self + 0x2C) * f32(self + 0x70) + f32(self + 0x30) * f32(self + 0x7C);
        f32(self + 0x5C) = r36 * f32(self + 0x68) + f32(self + 0x2C) * f32(self + 0x74) + f32(self + 0x30) * f32(self + 0x80);
        f32(self + 0x60) = f32(self + 0x28) * f32(self + 0x6C) + f32(self + 0x2C) * f32(self + 0x78) + f32(self + 0x30) * f32(self + 0x84);
    } else {
        Num r11 = f32(self + 0x28);
        Num r12 = f32(self + 0x5C);
        Num r13 = f32(self + 0x60);
        f32(self + 0x28) = r11 * f32(self + 0x64) + r12 * f32(self + 0x70) + r13 * f32(self + 0x7C);
        f32(self + 0x5C) = r11 * f32(self + 0x68) + r12 * f32(self + 0x74) + r13 * f32(self + 0x80);
        f32(self + 0x60) = r11 * f32(self + 0x6C) + r12 * f32(self + 0x78) + r13 * f32(self + 0x84);
    }
    f32(self + 0x58) = f32(self + 0x58) + f32(self + 0x88);
    f32(self + 0x5C) = f32(self + 0x5C) + f32(self + 0x8C);
    f32(self + 0x60) = f32(self + 0x60) + f32(self + 0x90);
    uint64_t v70 = u64(self + 0x74);
    uint64_t v71 = u64(self + 0x7C);
    u64(self + 0x34) = u64(self + 0x64);
    u64(self + 0x3C) = u64(self + 0x6C);
    u64(self + 0x44) = v70;
    u64(self + 0x4C) = v71;
    i32(self + 0x54) = i32(self + 0x84);
    int32_t v77 = call_at(i32(i32(self + 0x98) + 0x40), 0x17A624, self, v70, v71);
    if (v77 != 0) {
        v77 = call_at(i32(i32(self + 0x98) + 0x3C), 0x17A63C, self);
        if (v77 != 0) {
            int32_t v88 = i32(self + 0x20);
            int32_t i = 0;
            if (v88 > 0) {
                int32_t v90 = self + 0x10;
                for (;;) {
                    int32_t v91 = 0;
                    if (i >= 0 && i < v88) v91 = i32(v90);
                    ++i;
                    v90 += 4;
                    call_at(i32(i32(v91 + 0x1C) + 0xC), 0x17A680, v91);
                    v88 = i32(self + 0x20);
                    v77 = i < v88;
                    if (v77 == 0) break;
                }
            }
        }
    }
    return ret(v77);
}
DECOMP_PORT(0017A498, 0)

static void decomp_0017A6A8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12 = i32(self + 0x90);
    u64(b + 6) = u64(self + 0x88);
    i32(b + 0xE) = v12;
    Num r14 = f32(self + 0x64);
    Num r15 = f32(self + 0x74);
    Num r16 = f32(self + 0x84);
    Num r18 = r14 + r15 + r16;
    if (!(0.0f < r18)) {
        int32_t v42 = 0;
        if (r14 < r15) v42 = 1;
        int32_t v43 = v42 * 0x10;
        if (f32(v43 + self + 0x64) < r16) {
            v42 = 2;
            v43 = 0x20;
        }
        int32_t v54 = v42 * 4;
        int32_t v67 = v42 * 0xC + self + 0x64;
        int32_t v77 = modulo(v42 + 1, 3) * 4;
        int32_t v83 = modulo(modulo(v42 + 1, 3) + 1, 3) * 4;
        int32_t v85 = modulo(v42 + 1, 3) * 0xC + self + 0x64;
        int32_t v88 = modulo(modulo(v42 + 1, 3) + 1, 3) * 0xC + self + 0x64;
        Num r96 = sqrt(f32(v43 + self + 0x64) - (f32(modulo(v42 + 1, 3) * 0x10 + self + 0x64) + f32(modulo(modulo(v42 + 1, 3) + 1, 3) * 0x10 + self + 0x64)) + 1.0f);
        Num r98 = 0.5f / r96;
        f32(v54 + frame.sp + 0x10) = r96 * 0.5f;
        f32(frame.sp + 0x1C) = (f32(v83 + v85) - f32(v77 + v88)) * r98;
        f32(v77 + frame.sp + 0x10) = (f32(v77 + v67) + f32(v54 + v85)) * r98;
        f32(v83 + frame.sp + 0x10) = (f32(v83 + v67) + f32(v54 + v88)) * r98;
    } else {
        Num r26 = sqrt(r18 + 1.0f);
        Num r28 = 0.5f / r26;
        f32(frame.sp + 0x1C) = r26 * 0.5f;
        f32(frame.sp + 0x10) = (f32(self + 0x78) - f32(self + 0x80)) * r28;
        f32(frame.sp + 0x14) = (f32(self + 0x7C) - f32(self + 0x6C)) * r28;
        f32(frame.sp + 0x18) = (f32(self + 0x68) - f32(self + 0x70)) * r28;
    }
    Num r114 = call_f(f_0039C428, 0x17A89C, Num(f32(frame.sp + 0x1C)));
    Num r119 = call_f(f_0039BD68, 0x17A8A8, r114);
    Num r125 = f32(frame.sp + 0x10);
    if (!(1.1920929e-07f < abs(r119))) {
        i32(frame.sp + 8) = 0;
        i32(frame.sp) = 0;
        i32(frame.sp + 4) = 0;
    } else {
        Num r127 = (r114 + r114) / r119;
        f32(frame.sp) = r125 * r127;
        f32(frame.sp + 4) = f32(frame.sp + 0x14) * r127;
        f32(frame.sp + 8) = f32(frame.sp + 0x18) * r127;
    }
    int32_t v173 = to_int(max(0.0f, min((f32(frame.sp) - -6.2831855f) / 12.566371f, 1.0f)) * 65535.0f + 0.5f);
    int32_t v175 = to_int(max(0.0f, min((f32(frame.sp + 8) - -6.2831855f) / 12.566371f, 1.0f)) * 65535.0f + 0.5f);
    int32_t v177 = to_int(max(0.0f, min((f32(frame.sp + 4) - -6.2831855f) / 12.566371f, 1.0f)) * 65535.0f + 0.5f);
    i8(b) = v173;
    i8(b + 1) = ((uint64_t)(int64_t)v173 >> 8);
    i8(b + 5) = ((uint64_t)(int64_t)v175 >> 8);
    i8(b + 3) = ((uint64_t)(int64_t)v177 >> 8);
    i8(b + 2) = v177;
    i8(b + 4) = v175;
    return ret(0x12);
}
DECOMP_PORT(0017A6A8, 0)

static void decomp_0017A9E8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00179C40, 0x17AA04, self, b);
    call(f_0017AF80, 0x17AA10, self, b + 8);
    if (i32(b + 0x38) != 0) return tail(frame, f_00331E48, 0x3F92F0 /* "Collision volume:  Not supported" */);
    int32_t v30 = call(f_0012E870, 0x17AA44, 0x34, 0x3F92E0 /* "box-volume" */);
    int32_t v45 = call(f_001A0720, 0x17AA78, v30, self + 0x64, 0, Num(50000.0f), Num(0.2f), Num(f32(b + 0x3C)), Num(f32(b + 0x40)), Num(f32(b + 0x44)));
    int32_t v48 = i32(self + 0x20);
    i32(self + v48 * 4 + 0x10) = v45;
    i32(self + 0x24) = v48 + 1;
    i32(self + 0x20) = v48 + 1;
    return ret(v45);
}
DECOMP_PORT(0017A9E8, 0)

static void decomp_0017AAA8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t b = arg(1);
    int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v5 = self;
    int32_t v6 = 0xB;
    for (;;) {
        Num r8 = f32(b);
        v6 -= 6;
        f32(v5) = r8 + x0 * (f32(c) - r8);
        Num r15 = f32(b + 4);
        f32(v5 + 4) = r15 + x0 * (f32(c + 4) - r15);
        Num r20 = f32(b + 8);
        f32(v5 + 8) = r20 + x0 * (f32(c + 8) - r20);
        Num r25 = f32(b + 0xC);
        f32(v5 + 0xC) = r25 + x0 * (f32(c + 0xC) - r25);
        Num r30 = f32(b + 0x10);
        f32(v5 + 0x10) = r30 + x0 * (f32(c + 0x10) - r30);
        Num r35 = f32(b + 0x14);
        Num r36 = f32(c + 0x14);
        b += 0x18;
        c += 0x18;
        f32(v5 + 0x14) = r35 + x0 * (r36 - r35);
        v5 += 0x18;
        if (v6 < 0) {
            Num r40 = f32(self + 4);
            Num r41 = f32(self + 8);
            Num r42 = f32(self);
            Num r48 = rsqrt(1.0f, r42 * r42 + r40 * r40 + r41 * r41);
            Num r49 = f32(self + 0xC);
            f32(self + 8) = r41 * r48;
            f32(self) = r42 * r48;
            f32(self + 4) = r40 * r48;
            Num r53 = f32(self + 0x14);
            Num r54 = f32(self + 0x10);
            Num r58 = rsqrt(1.0f, r49 * r49 + r54 * r54 + r53 * r53);
            f32(self + 0xC) = r49 * r58;
            f32(self + 0x10) = f32(self + 0x10) * r58;
            f32(self + 0x14) = f32(self + 0x14) * r58;
            Num r64 = f32(self + 0x18);
            Num r65 = f32(self + 0x20);
            Num r66 = f32(self + 0x1C);
            Num r70 = rsqrt(1.0f, r64 * r64 + r66 * r66 + r65 * r65);
            f32(self + 0x18) = r64 * r70;
            f32(self + 0x1C) = f32(self + 0x1C) * r70;
            f32(self + 0x20) = f32(self + 0x20) * r70;
            Num r76 = f32(self + 4);
            Num r77 = f32(self + 0x18);
            Num r78 = f32(self + 0x1C);
            Num r79 = f32(self);
            Num r80 = f32(self + 8);
            Num r82 = r77 * r76 - r78 * r79;
            Num r83 = f32(self + 0x20);
            Num r88 = r83 * r79 - r77 * r80;
            Num r90 = r78 * r80 - r83 * r76;
            Num r91 = rsqrt(1.0f, r79 * r79 + r76 * r76 + r80 * r80);
            Num r95 = rsqrt(1.0f, r90 * r90 + r88 * r88 + r82 * r82);
            Num r96 = r80 * r91;
            Num r97 = r79 * r91;
            Num r98 = r76 * r91;
            Num r99 = r90 * r95;
            f32(frame.sp + 8) = r96;
            Num r100 = r88 * r95;
            f32(frame.sp) = r97;
            Num r101 = r82 * r95;
            f32(frame.sp + 4) = r98;
            f32(frame.sp + 0x10) = r99;
            Num r103 = r98 * r101 - r96 * r100;
            f32(frame.sp + 0x14) = r100;
            Num r105 = r96 * r99 - r97 * r101;
            f32(frame.sp + 0x18) = r101;
            Num r107 = r97 * r100 - r98 * r99;
            f32(self + 0x20) = r107;
            f32(self + 4) = r98;
            f32(self + 8) = r96;
            f32(self + 0xC) = r99;
            f32(self + 0x10) = r100;
            f32(self + 0x14) = r101;
            f32(self + 0x18) = r103;
            f32(self + 0x1C) = r105;
            f32(self) = r97;
            f32(frame.sp + 0x20) = r103;
            f32(frame.sp + 0x24) = r105;
            f32(frame.sp + 0x28) = r107;
            return ret(v5);
        }
    }
}
DECOMP_PORT(0017AAA8, kDiffNoResult)

static void decomp_0017ACE8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x17ACFC, 0x44AD00));
}
DECOMP_PORT(0017ACE8, 0)

static void decomp_0017AD08(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    f32(self + 0x64) = 1.0f;
    f32(self + 0x84) = 1.0f;
    i32(self + 0x68) = 0;
    i32(self + 0x6C) = 0;
    i32(self + 0x70) = 0;
    f32(self + 0x74) = 1.0f;
    i32(self + 0x78) = 0;
    i32(self + 0x7C) = 0;
    i32(self + 0x80) = 0;
    i32(self + 0x88) = 0;
    i32(self + 8) = 0;
    i32(self + 0x98) = 0x3F9360;
    i32(self + 0x90) = 0;
    i32(self + 0x8C) = 0;
    call(f_0017A498, 0x17AD6C, self);
    call(f_00212778, 0x17AD74, self + 0x94);
    i32(self + 0x98) = 0x3F9318;
    return ret(self);
}
DECOMP_PORT(0017AD08, 0)

static void decomp_0017AD98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (b != c) {
        f32(b) = f32(c) * f32(self + 0x64) + f32(c + 4) * f32(self + 0x70) + f32(c + 8) * f32(self + 0x7C);
        f32(b + 4) = f32(c) * f32(self + 0x68) + f32(c + 4) * f32(self + 0x74) + f32(c + 8) * f32(self + 0x80);
        f32(b + 8) = f32(c) * f32(self + 0x6C) + f32(c + 4) * f32(self + 0x78) + f32(c + 8) * f32(self + 0x84);
    } else {
        Num r7 = f32(b);
        Num r8 = f32(b + 4);
        Num r9 = f32(b + 8);
        Num r13 = f32(self + 0x68);
        Num r14 = f32(self + 0x80);
        Num r15 = f32(self + 0x74);
        Num r19 = f32(self + 0x6C);
        Num r20 = f32(self + 0x78);
        Num r21 = f32(self + 0x84);
        f32(b) = r7 * f32(self + 0x64) + r8 * f32(self + 0x70) + r9 * f32(self + 0x7C);
        f32(b + 4) = r7 * r13 + r8 * r15 + r9 * r14;
        f32(b + 8) = r7 * r19 + r8 * r20 + r9 * r21;
    }
    f32(b) = f32(b) + f32(self + 0x88);
    f32(b + 4) = f32(b + 4) + f32(self + 0x8C);
    f32(b + 8) = f32(b + 8) + f32(self + 0x90);
    return ret(self + 0x88);
}
DECOMP_PORT(0017AD98, kDiffNoResult)

static void decomp_0017AEB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0017AEB8, 0)

static void decomp_0017AEC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 4) = b;
    return;
}
DECOMP_PORT(0017AEC0, kDiffNoResult)

static void decomp_0017AEC8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    f32(self + 0x64) = 1.0f;
    f32(self + 0x84) = 1.0f;
    i32(self + 0x68) = 0;
    i32(self + 0x6C) = 0;
    i32(self + 0x70) = 0;
    f32(self + 0x74) = 1.0f;
    i32(self + 0x78) = 0;
    i32(self + 0x7C) = 0;
    i32(self + 0x80) = 0;
    i32(self + 0x88) = 0;
    i32(self + 8) = 0;
    i32(self + 0x98) = 0x3F9360;
    i32(self + 0x90) = 0;
    i32(self + 0x8C) = 0;
    call(f_0017A498, 0x17AF2C, self);
    call(f_00212778, 0x17AF34, self + 0x94);
    return ret(self);
}
DECOMP_PORT(0017AEC8, kDiffNoResult)

static void decomp_0017AF48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0017AF48, 0)

static void decomp_0017AF50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00179CE8, self, b);
}
DECOMP_PORT(0017AF50, 0)

static void decomp_0017AF58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(b + 8);
    u64(self + 0x88) = u64(b);
    i32(self + 0x90) = v4;
    return tail(f_0017A498, self);
}
DECOMP_PORT(0017AF58, kDiffNoResult)

// SceneObjectSetPose
static void decomp_0017AF80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v4 = u64(b + 8);
    uint64_t v5 = u64(b + 0x10);
    uint64_t v6 = u64(b + 0x18);
    u64(self + 0x64) = u64(b);
    u64(self + 0x6C) = v4;
    u64(self + 0x74) = v5;
    u64(self + 0x7C) = v6;
    uint64_t v8 = u64(b + 0x28);
    u64(self + 0x84) = u64(b + 0x20);
    u64(self + 0x8C) = v8;
    return tail(f_0017A498, self, kKeep, kKeep, v5, v6);
}
DECOMP_PORT(0017AF80, 0)

static void decomp_0017AFF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0017AFF0, 0)

static void decomp_0017AFF8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(b + 8);
    u64(self + 0x28) = u64(b);
    i32(self + 0x30) = v4;
    return tail(f_0017AEB8);
}
DECOMP_PORT(0017AFF8, kDiffNoResult)

static void decomp_0017B020(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b + i32(self + 4));
}
DECOMP_PORT(0017B020, 0)

static void decomp_0017B030(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x20);
    int32_t v3 = self + v1 * 4;
    i32(v3 + 0x10) = b;
    i32(self + 0x24) = v1 + 1;
    i32(self + 0x20) = v1 + 1;
    return ret(v3);
}
DECOMP_PORT(0017B030, 0)

static void decomp_0017B050(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0017B030, self, b);
}
DECOMP_PORT(0017B050, 0)

static void decomp_0017B058(void) {
    const int32_t self = arg(0);
    return ret(self + 0x94);
}
DECOMP_PORT(0017B058, 0)

static void decomp_0017B060(void) {
    const int32_t self = arg(0);
    return ret(self + 0x94);
}
DECOMP_PORT(0017B060, 0)

static void decomp_0017B068(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    // reads register 2 on entry: v13
    f32(b) = f32(c) + f32(self + 0x28);
    f32(b + 4) = f32(c + 4) + f32(self + 0x2C);
    Num r12 = f32(c + 8) + f32(self + 0x30);
    f32(b + 8) = r12;
    return ret_f(r12);
}
DECOMP_PORT(0017B068, kDiffFloatRet)

static void decomp_0017B0A0(void) {
    const int32_t self = arg(0);
    return ret(self + 0x34);
}
DECOMP_PORT(0017B0A0, 0)

static void decomp_0017B0A8(void) {
    const int32_t self = arg(0);
    return ret(self + 0x28);
}
DECOMP_PORT(0017B0A8, 0)

static void decomp_0017B0B0(void) {
    const int32_t self = arg(0);
    return ret(self + 0x64);
}
DECOMP_PORT(0017B0B0, 0)

static void decomp_0017B0B8(void) {
    const int32_t self = arg(0);
    return ret(self + 0x64);
}
DECOMP_PORT(0017B0B8, 0)

static void decomp_0017B0C0(void) {
    return ret(1);
}
DECOMP_PORT(0017B0C0, 0)

static void decomp_0017B0C8(void) {
    return ret(0);
}
DECOMP_PORT(0017B0C8, 0)

static void decomp_0017B0D0(void) {
    return ret(0);
}
DECOMP_PORT(0017B0D0, 0)

static void decomp_0017B0D8(void) {
    const int32_t self = arg(0);
    return ret(self + 0x88);
}
DECOMP_PORT(0017B0D8, 0)

static void decomp_0017B0E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (b != c) {
        f32(b) = f32(c) * f32(self + 0x64) + f32(c + 4) * f32(self + 0x70) + f32(c + 8) * f32(self + 0x7C);
        f32(b + 4) = f32(c) * f32(self + 0x68) + f32(c + 4) * f32(self + 0x74) + f32(c + 8) * f32(self + 0x80);
        Num r48 = f32(self + 0x78);
        f32(b + 8) = f32(c) * f32(self + 0x6C) + f32(c + 4) * r48 + f32(c + 8) * f32(self + 0x84);
        return ret_f(r48, self + 0x64);
    }
    Num r7 = f32(b);
    Num r8 = f32(b + 4);
    Num r9 = f32(b + 8);
    Num r13 = f32(self + 0x68);
    Num r14 = f32(self + 0x74);
    Num r15 = f32(self + 0x80);
    Num r16 = f32(self + 0x84);
    Num r20 = f32(self + 0x6C);
    Num r21 = f32(self + 0x78);
    f32(b) = r7 * f32(self + 0x64) + r8 * f32(self + 0x70) + r9 * f32(self + 0x7C);
    f32(b + 8) = r7 * r20 + r8 * r21 + r9 * r16;
    f32(b + 4) = r7 * r13 + r8 * r14 + r9 * r15;
    return ret_f(r21, self + 0x64);
}
DECOMP_PORT(0017B0E0, kDiffFloatRet)

static void decomp_0017B1C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self) = b;
    return;
}
DECOMP_PORT(0017B1C8, 0)

static void decomp_0017B1D0(void) {
    const int32_t self = arg(0);
    return ret(i32(self));
}
DECOMP_PORT(0017B1D0, 0)

static void decomp_0017B1D8(void) {
    const int32_t b = arg(1);
    // reads register 2 on entry: v1
    i8(b) = 0;
    return;
}
DECOMP_PORT(0017B1D8, 0)

static void decomp_0017B1E0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 8));
}
DECOMP_PORT(0017B1E0, 0)

static void decomp_0017B1E8(void) {
    return ret(0x12);
}
DECOMP_PORT(0017B1E8, 0)

static void decomp_0017B1F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0xC) = b;
    return;
}
DECOMP_PORT(0017B1F0, 0)

static void decomp_0017B1F8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(0017B1F8, 0)

static void decomp_0017B200(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = call(f_0017B020, 0x17B214, self, b);
    uint64_t v11 = u64(self + 0x3C);
    uint64_t v12 = u64(self + 0x44);
    uint64_t v13 = u64(self + 0x4C);
    u64(v7) = u64(self + 0x34);
    u64(v7 + 8) = v11;
    u64(v7 + 0x10) = v12;
    u64(v7 + 0x18) = v13;
    uint64_t v15 = u64(self + 0x5C);
    u64(v7 + 0x20) = u64(self + 0x54);
    u64(v7 + 0x28) = v15;
    i16(v7 + 0x30) = u16(self + 0x94);
    return ret(v7);
}
DECOMP_PORT(0017B200, 0)

static void decomp_0017B290(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x20));
}
DECOMP_PORT(0017B290, 0)

static void decomp_0017B298(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b >= 0 && b < i32(self + 0x20)) return ret(i32(self + b * 4 + 0x10));
    return ret(0);
}
DECOMP_PORT(0017B298, 0)

static void decomp_0017B2C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v0 = 0;
    if (b != 0) v0 = i32(self + 0x24);
    i32(self + 0x20) = v0;
    return ret(v0);
}
DECOMP_PORT(0017B2C8, 0)

static void decomp_0017B2E0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = i32(self + 0x20);
    int32_t i = 0;
    if (v11 > 0) {
        v11 = i * 4;
        for (;;) {
            int32_t v16 = i32(self + v11 + 0x10);
            int32_t v17 = i32(v16 + 0x1C);
            ++i;
            call_at(i32(v17 + 0x14), 0x17B334, v16, b, v17);
            v11 = i * 4;
            if (i >= i32(self + 0x20)) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(0017B2E0, 0)

static void decomp_0017B360(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r2 = f32(self + 0x64);
    Num r3 = f32(self + 0x6C);
    Num r6 = f32(self + 0x68);
    f32(frame.sp + 8) = r3;
    f32(frame.sp) = r2;
    f32(frame.sp + 4) = r6;
    Num r12 = f32(self + 0x7C);
    Num r13 = rsqrt(1.0f, r2 * r2 + r6 * r6 + r3 * r3);
    Num r14 = f32(self + 0x80);
    Num r15 = r2 * r13;
    Num r16 = f32(self + 0x84);
    Num r18 = r12 * r6 - r14 * r2;
    Num r20 = r16 * r2 - r12 * r3;
    Num r22 = r14 * r3 - r16 * r6;
    Num r26 = r3 * r13;
    Num r27 = rsqrt(1.0f, r22 * r22 + r20 * r20 + r18 * r18);
    f32(self + 0x64) = r15;
    Num r28 = r6 * r13;
    f32(frame.sp) = r15;
    Num r29 = r22 * r27;
    f32(frame.sp + 8) = r26;
    Num r30 = r20 * r27;
    Num r31 = r18 * r27;
    f32(frame.sp + 4) = r28;
    f32(frame.sp + 0x10) = r29;
    f32(frame.sp + 0x14) = r30;
    f32(frame.sp + 0x20) = r28 * r31 - r26 * r30;
    f32(frame.sp + 0x24) = r26 * r29 - r15 * r31;
    f32(frame.sp + 0x28) = r15 * r30 - r28 * r29;
    f32(frame.sp + 0x18) = r31;
    f32(self + 0x68) = r28;
    f32(self + 0x6C) = f32(frame.sp + 8);
    f32(self + 0x70) = f32(frame.sp + 0x10);
    f32(self + 0x74) = f32(frame.sp + 0x14);
    f32(self + 0x78) = f32(frame.sp + 0x18);
    f32(self + 0x7C) = f32(frame.sp + 0x20);
    f32(self + 0x80) = f32(frame.sp + 0x24);
    Num r44 = f32(frame.sp + 0x28);
    f32(self + 0x84) = r44;
    return ret_f(r44, self + 0x64);
}
DECOMP_PORT(0017B360, kDiffFloatRet)

static void decomp_0017B468(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0017B468, 0)

static void decomp_0017B470(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00179C40, 0x17B48C, self, b);
    i32(self + 0xBC) = 0;
    call(f_003A5FD0, 0x17B4A0, self + 0x9C, 0, 0x20);
    Num r26 = f32(b + 8) * 0.4545f;
    i32(self + 0x170) = 0;
    f32(self + 0xC0) = r26;
    Num r32 = f32(b + 0xC) * 0.042279866f;
    f32(self + 0xC4) = r32;
    Num r35 = f32(b + 0x10) * 0.042279866f;
    f32(self + 0xC8) = r35;
    Num r37 = f32(b + 0x14);
    f32(self + 0xD0) = 1.0f / r26;
    Num r38 = r37 * 0.042279866f;
    f32(self + 0xD4) = 1.0f / r32;
    f32(self + 0xD8) = 1.0f / r35;
    f32(self + 0xCC) = r38;
    f32(self + 0xDC) = 1.0f / r38;
    return tail(frame, f_0017B558, self);
}
DECOMP_PORT(0017B470, 0)

static void decomp_0017B530(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00179CB8, 0x17B544, self);
    return tail(frame, f_0017B558, self);
}
DECOMP_PORT(0017B530, 0)

static void decomp_0017B558(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v39;
    i32(self + 0x104) = 0;
    i32(self + 0x10C) = 0;
    i32(self + 0x108) = 0;
    i32(self + 0x110) = 0;
    i32(self + 0x118) = 0;
    i32(self + 0x114) = 0;
    i32(self + 0x11C) = 0;
    i32(self + 0x124) = 0;
    i32(self + 0x120) = 0;
    i32(self + 0x128) = 0;
    i32(self + 0x130) = 0;
    i32(self + 0x12C) = 0;
    i32(self + 0x158) = 0;
    i32(self + 0x160) = 0;
    i32(self + 0x15C) = 0;
    i32(self + 0x164) = 0;
    i32(self + 0x16C) = 0;
    i32(self + 0x168) = 0;
    i32(self + 0x174) = 0;
    i32(self + 0x17C) = 0;
    i32(self + 0x178) = 0;
    i32(self + 0x180) = 0;
    i32(self + 0x188) = 0;
    i32(self + 0x184) = 0;
    i32(self + 0x18C) = 0;
    i32(self + 0x1D0) = 0;
    i32(self + 0x1D8) = 1;
    call(f_003A5FD0, 0x17B610, self + 0x190, 0, 0x40);
    f32(self + 0xE0) = 1.0f;
    f32(self + 0x100) = 1.0f;
    i32(self + 0xE4) = 0;
    i32(self + 0xE8) = 0;
    i32(self + 0xEC) = 0;
    f32(self + 0xF0) = 1.0f;
    i32(self + 0xF4) = 0;
    i32(self + 0xF8) = 0;
    i32(self + 0xFC) = 0;
    f32(self + 0xE0) = f32(self + 0xD4);
    f32(self + 0xF0) = f32(self + 0xD8);
    f32(self + 0x100) = f32(self + 0xDC);
    u64(self + 0x134) = u64(self + 0xE0);
    u64(self + 0x13C) = u64(self + 0xE8);
    u64(self + 0x144) = u64(self + 0xF0);
    u64(self + 0x14C) = u64(self + 0xF8);
    i32(self + 0x154) = i32(self + 0x100);
    int32_t v34 = i32(self + 0x170);
    if (v34 == 0) {
        v39 = i32(self + 0xBC);
    } else {
        call(f_001D5A28, 0x17B6B4, v34, self);
        v39 = i32(self + 0xBC);
    }
    int32_t i = 0;
    i32(self + 0x170) = 0;
    if (v39 > 0) {
        v39 = i * 4;
        for (;;) {
            ++i;
            call(f_0017DA50, 0x17B6E0, i32(self + v39 + 0x9C));
            v39 = i * 4;
            if (i >= i32(self + 0xBC)) break;
        }
    }
    return ret(v39);
}
DECOMP_PORT(0017B558, 0)

static void decomp_0017B818(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    f32(self + 0x18C) = f32(self + 0x18C) + x0;
    f32(self + 0x174) = f32(self + 0x174) + f32(b) * x0;
    f32(self + 0x178) = f32(self + 0x178) + f32(b + 4) * x0;
    f32(self + 0x17C) = f32(self + 0x17C) + f32(b + 8) * x0;
    Num r26 = f32(c + 8) - f32(self + 0x90);
    Num r28 = f32(c + 4);
    Num r29 = f32(self + 0x8C);
    Num r30 = f32(c) - f32(self + 0x88);
    f32(frame.sp + 8) = r26;
    Num r31 = r28 - r29;
    f32(frame.sp) = r30;
    f32(frame.sp + 4) = r31;
    Num r32 = f32(b + 8);
    Num r33 = f32(b);
    Num r34 = f32(b + 4);
    f32(frame.sp + 0x10) = r31 * r32 - r26 * r34;
    f32(frame.sp + 0x14) = r26 * r33 - r30 * r32;
    f32(frame.sp + 0x18) = r30 * r34 - r31 * r33;
    Num r45 = f32(frame.sp + 0x14);
    f32(self + 0x180) = f32(self + 0x180) + f32(frame.sp + 0x10) * x0;
    f32(self + 0x184) = f32(self + 0x184) + r45 * x0;
    f32(self + 0x188) = f32(self + 0x188) + f32(frame.sp + 0x18) * x0;
    return ret(self + 0x180);
}
DECOMP_PORT(0017B818, 0)

static void decomp_0017BA08(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r1 = f32(self + 0xC0);
    f32(b) = f32(self + 0x104) * r1;
    f32(b + 4) = f32(self + 0x108) * r1;
    f32(b + 8) = f32(self + 0x10C) * r1;
    Num r19 = f32(c + 8) - f32(self + 0x90);
    Num r21 = f32(c + 4);
    Num r22 = f32(self + 0x8C);
    Num r23 = f32(c) - f32(self + 0x88);
    f32(frame.sp + 8) = r19;
    Num r24 = r21 - r22;
    f32(frame.sp) = r23;
    f32(frame.sp + 4) = r24;
    if (frame.sp + 0x10 != self + 0x110 && frame.sp + 0x10 != frame.sp) {
        Num r27 = f32(self + 0x110);
        f32(frame.sp + 0x10) = f32(self + 0x114) * r19 - f32(self + 0x118) * r24;
        f32(frame.sp + 0x14) = f32(self + 0x118) * r23 - r27 * r19;
        f32(frame.sp + 0x18) = r27 * r24 - f32(self + 0x114) * r23;
    } else {
        Num r36 = f32(self + 0x118);
        Num r37 = f32(self + 0x114);
        Num r38 = f32(self + 0x110);
        f32(frame.sp + 0x10) = r37 * r19 - r36 * r24;
        f32(frame.sp + 0x14) = r36 * r23 - r38 * r19;
        f32(frame.sp + 0x18) = r38 * r24 - r37 * r23;
    }
    Num r46 = f32(self + 0x64);
    Num r47 = f32(self + 0x84);
    Num r48 = f32(self + 0x68);
    Num r49 = f32(self + 0x6C);
    Num r50 = f32(self + 0x7C);
    Num r51 = f32(self + 0x80);
    Num r52 = f32(frame.sp + 0x14);
    Num r53 = f32(frame.sp + 0x18);
    Num r54 = f32(frame.sp + 0x10);
    Num r55 = f32(self + 0x70);
    Num r59 = f32(self + 0x74);
    Num r63 = f32(self + 0x78);
    Num r70 = (r54 * r46 + r52 * r48 + r53 * r49) * f32(self + 0xC4);
    Num r72 = (r54 * r55 + r52 * r59 + r53 * r63) * f32(self + 0xC8);
    Num r73 = f32(b + 8);
    Num r74 = (r54 * r50 + r52 * r51 + r53 * r47) * f32(self + 0xCC);
    Num r75 = f32(b);
    Num r78 = r70 * r49 + r72 * r63 + r74 * r47;
    Num r81 = r70 * r48 + r72 * r59 + r74 * r51;
    Num r84 = r70 * r46 + r72 * r55 + r74 * r50;
    Num r85 = f32(b + 4) + r81;
    f32(frame.sp + 0x20) = r70;
    f32(frame.sp + 0x24) = r72;
    f32(frame.sp + 0x28) = r74;
    f32(b + 4) = r85;
    f32(b + 8) = r73 + r78;
    f32(b) = r75 + r84;
    f32(frame.sp + 0x10) = r84;
    f32(frame.sp + 0x14) = r81;
    f32(frame.sp + 0x18) = r78;
    return ret_f(r85, self + 0x64);
}
DECOMP_PORT(0017BA08, kDiffFloatRet)

static void decomp_0017BBC0(void) {
    Frame frame(0x1B0);
    const int32_t self = arg(0);
    int32_t i;
    Num r25;
    Num r26;
    Num r28;
    int32_t v29;
    int32_t v30;
    int32_t v44;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    int32_t v59;
    int32_t v67;
    Num r579;
    int32_t v72;
    Num r584;
    Num r79;
    Num r86;
    Num r92;
    int32_t v96;
    int32_t j;
    Num r105;
    int32_t v116;
    int32_t v129;
    Num r138;
    Num r143;
    int32_t v145;
    int32_t v148;
    Num r660;
    Num r661;
    Num r662;
    Num r663;
    Num r664;
    Num r665;
    Num r666;
    Num r667;
    Num r668;
    int32_t v163;
    Num r672;
    Num r676;
    Num r680;
    Num r681;
    Num r682;
    Num r683;
    Num r687;
    Num r691;
    Num r188;
    int32_t v705;
    int32_t v706;
    int32_t v195;
    Num r204;
    int32_t v208;
    Num r212;
    Num r213;
    Num r214;
    Num r217;
    Num r221;
    Num r236;
    int32_t v240;
    int32_t v249;
    int32_t v250;
    Num r251;
    Num r252;
    Num r253;
    Num r260;
    Num r261;
    Num r262;
    Num r266;
    Num r267;
    Num r268;
    Num r276;
    int32_t v286;
    int32_t v308;
    int32_t v309;
    Num r314;
    Num r317;
    Num r318;
    Num r321;
    Num r325;
    Num r340;
    int32_t v341;
    Num r346;
    Num r348;
    Num r352;
    Num r357;
    Num r358;
    Num r359;
    Num r360;
    Num r363;
    Num r368;
    Num r369;
    Num r372;
    Num r375;
    Num r376;
    Num r377;
    Num r378;
    Num r381;
    Num r382;
    int32_t v395;
    int32_t v396;
    Num r397;
    Num r398;
    Num r399;
    Num r400;
    Num r401;
    Num r402;
    Num r403;
    Num r404;
    Num r405;
    Num r406;
    Num r410;
    Num r414;
    Num r418;
    Num r419;
    Num r420;
    Num r427;
    Num r431;
    Num r432;
    uint64_t v443;
    uint64_t v444;
    uint64_t v445;
    Num r448;
    Num r450;
    Num r452;
    Num r454;
    Num r455;
    Num r456;
    Num r457;
    Num r458;
    Num r459;
    Num r460;
    Num r461;
    Num r462;
    Num r463;
    Num r467;
    Num r471;
    Num r475;
    Num r476;
    Num r477;
    Num r478;
    Num r482;
    Num r486;
    int32_t v499;
    Num r500;
    i32(frame.sp + 0xB0) = self + 0x11C;
    i = 0;
    r25 = f32(self + 0xC0);
    r26 = f32(self + 0x11C);
    i32(frame.sp + 8) = 0;
    f32(self + 0x11C) = r26;
    i32(frame.sp) = 0;
    r28 = -r25 * 9.81f;
    v29 = i32(frame.sp + 0xB0);
    v30 = i32(self + 0xBC);
    f32(frame.sp + 4) = r28;
    f32(v29 + 4) = f32(v29 + 4) + r28;
    f32(v29 + 8) = f32(v29 + 8) + f32(frame.sp + 8);
    if (v30 <= 0) {
        i32(frame.sp + 0xD0) = self + 0x128;
        i32(frame.sp + 0xB4) = self + 0x158;
        i32(frame.sp + 0xC0) = self + 0x88;
        i32(frame.sp + 0xB8) = self + 0x164;
        v44 = self + 0x104;
        i32(frame.sp + 0xCC) = self + 0x110;
        v45 = self + 0x134;
        i32(frame.sp + 0xC8) = frame.sp + 0x20;
        v46 = self + 0x64;
        i32(frame.sp + 0xC4) = self + 0xE0;
        v47 = frame.sp + 0x50;
        v48 = frame.sp + 0x80;
        v59 = i32(self + 0x20);
    } else {
        i32(frame.sp + 0xD0) = self + 0x128;
        i32(frame.sp + 0xB4) = self + 0x158;
        i32(frame.sp + 0xC0) = self + 0x88;
        i32(frame.sp + 0xB8) = self + 0x164;
        i32(frame.sp + 0xCC) = self + 0x110;
        v44 = self + 0x104;
        i32(frame.sp + 0xC8) = frame.sp + 0x20;
        v45 = self + 0x134;
        i32(frame.sp + 0xC4) = self + 0xE0;
        v46 = self + 0x64;
        v47 = frame.sp + 0x50;
        v48 = frame.sp + 0x80;
        v49 = i * 4;
        for (;;) {
            ++i;
            call(f_001AE940, 0x17BCD4, i32(self + v49 + 0x9C), self);
            v49 = i * 4;
            if (i >= i32(self + 0xBC)) {
                v59 = i32(self + 0x20);
                break;
            }
        }
    }
    v67 = 0 < v59;
    if (v67 != 0) {
        if (i32(self + 0x10) != 0) {
            if (i32(self + 0x1D8) == 0) {
                r79 = f32(self + 0x18C);
                goto L17BD8C;
            }
            if (i32(self + 0x1D4) == 0) {
                r79 = f32(self + 0x18C);
                goto L17BD8C;
            }
            v72 = 0;
            if (v67 != 0) v72 = i32(self + 0x10);
            call_at(i32(i32(v72 + 0x1C) + 0x18), 0x17BD88, v72, v67);
            r79 = f32(self + 0x18C);
            goto L17BD8C;
        }
    }
    r79 = f32(self + 0x18C);
L17BD8C:
    if (!(abs(r79) <= 1.1920929e-07f)) {
        r92 = 1.0f / r79;
        v96 = i32(self + 0x1D0);
        j = 0;
        f32(self + 0x174) = f32(self + 0x174) * r92;
        f32(self + 0x178) = f32(self + 0x178) * r92;
        f32(self + 0x17C) = f32(self + 0x17C) * r92;
        r105 = 1.0f / f32(self + 0x18C);
        f32(self + 0x180) = f32(self + 0x180) * r105;
        f32(self + 0x184) = f32(self + 0x184) * r105;
        f32(self + 0x188) = f32(self + 0x188) * r105;
        f32(self + 0x11C) = f32(self + 0x11C) + f32(self + 0x174) * 59.94f;
        v116 = i32(frame.sp + 0xB0);
        f32(v116 + 4) = f32(v116 + 4) + f32(self + 0x178) * 59.94f;
        f32(v116 + 8) = f32(v116 + 8) + f32(self + 0x17C) * 59.94f;
        f32(self + 0x128) = f32(self + 0x128) + f32(self + 0x180) * 59.94f;
        v129 = i32(frame.sp + 0xD0);
        f32(v129 + 4) = f32(v129 + 4) + f32(self + 0x184) * 59.94f;
        f32(v129 + 8) = f32(v129 + 8) + f32(self + 0x188) * 59.94f;
        if (v96 > 0) {
            i32(frame.sp + 0xBC) = self + 0x190;
            r138 = f32(self + 0x18C);
            for (;;) {
                r143 = 1.0f / r138;
                v145 = i32(i32(frame.sp + 0xBC) + j * 4);
                v148 = i32(v145);
                f32(v145 + 4) = f32(v145 + 4) * r143;
                f32(v145 + 8) = f32(v145 + 8) * r143;
                f32(v145 + 0xC) = f32(v145 + 0xC) * r143;
                if (v148 == 0) {
                    call_at(i32(i32(self + 0x98) + 0x48), 0x17BF48, self, v145 + 4, v145 + 0x10, i32(v145 + 0x1C), i32(v145 + 0x20));
                    v163 = i32(self + 0x1D0);
                } else {
                    call_at(i32(i32(v148 + 0x1C) + 0x20), 0x17BF24, v148, v145 + 4, v145 + 0x10, i32(v145 + 0x1C), i32(v145 + 0x20));
                    v163 = i32(self + 0x1D0);
                }
                ++j;
                if (j >= v163) break;
                r138 = f32(self + 0x18C);
            }
        }
        call_at(i32(i32(self + 0x98) + 0x4C), 0x17BF74, self, self + 0x174, self + 0x180);
        i32(self + 0x174) = 0;
        i32(self + 0x17C) = 0;
        i32(self + 0x178) = 0;
        i32(self + 0x180) = 0;
        i32(self + 0x188) = 0;
        i32(self + 0x184) = 0;
        r86 = f32(self + 0xD0);
    } else {
        r86 = f32(self + 0xD0);
    }
    r188 = r86 * 0.016683351f;
    i32(self + 0x18C) = 0;
    i32(self + 0x1D0) = 0;
    f32(self + 0x104) = f32(self + 0x104) + f32(self + 0x11C) * r188;
    v195 = i32(frame.sp + 0xB0);
    f32(v44 + 4) = f32(v44 + 4) + f32(v195 + 4) * r188;
    f32(v44 + 8) = f32(v44 + 8) + f32(v195 + 8) * r188;
    r204 = f32(self + 0xD0);
    f32(self + 0x158) = f32(self + 0x11C) * r204;
    v208 = i32(frame.sp + 0xB4);
    f32(v208 + 4) = f32(v195 + 4) * r204;
    f32(v208 + 8) = f32(v195 + 8) * r204;
    r212 = f32(self + 0x104);
    r213 = f32(v44 + 4);
    r214 = f32(v44 + 8);
    r217 = r212 * r212 + r213 * r213 + r214 * r214;
    if (!(90000.0f < r217)) {
        r236 = r212 * 0.016683351f;
    } else {
        r221 = rsqrt(1.0f, r217);
        f32(self + 0x104) = r212 * r221;
        f32(v44 + 4) = f32(v44 + 4) * r221;
        f32(v44 + 8) = f32(v44 + 8) * r221;
        f32(self + 0x104) = f32(self + 0x104) * 300.0f;
        f32(v44 + 4) = f32(v44 + 4) * 300.0f;
        f32(v44 + 8) = f32(v44 + 8) * 300.0f;
        r236 = f32(self + 0x104) * 0.016683351f;
    }
    f32(self + 0x88) = f32(self + 0x88) + r236;
    v240 = i32(frame.sp + 0xC0);
    f32(v240 + 4) = f32(v240 + 4) + f32(v44 + 4) * 0.016683351f;
    f32(v240 + 8) = f32(v240 + 8) + f32(v44 + 8) * 0.016683351f;
    v249 = i32(frame.sp + 0xD0);
    v250 = i32(frame.sp + 0xD0);
    if (i32(frame.sp + 0xB8) != v249) {
        r276 = f32(self + 0x128);
        f32(self + 0x164) = r276 * f32(self + 0x134) + f32(v250 + 4) * f32(v45 + 0xC) + f32(v250 + 8) * f32(v45 + 0x18);
        v286 = i32(frame.sp + 0xB8);
        f32(v286 + 4) = r276 * f32(v45 + 4) + f32(v250 + 4) * f32(v45 + 0x10) + f32(v250 + 8) * f32(v45 + 0x1C);
        f32(v286 + 8) = f32(self + 0x128) * f32(v45 + 8) + f32(v250 + 4) * f32(v45 + 0x14) + f32(v250 + 8) * f32(v45 + 0x20);
    } else {
        r251 = f32(self + 0x128);
        r252 = f32(v249 + 4);
        r253 = f32(v249 + 8);
        r260 = f32(v45 + 4);
        r261 = f32(v45 + 0x1C);
        r262 = f32(v45 + 0x10);
        r266 = f32(v45 + 8);
        r267 = f32(v45 + 0x14);
        r268 = f32(v45 + 0x20);
        f32(self + 0x128) = r251 * f32(self + 0x134) + r252 * f32(v45 + 0xC) + r253 * f32(v45 + 0x18);
        f32(v249 + 4) = r251 * r260 + r252 * r262 + r253 * r261;
        f32(v249 + 8) = r251 * r266 + r252 * r267 + r253 * r268;
    }
    f32(self + 0x110) = f32(self + 0x110) + f32(self + 0x164) * 0.016683351f;
    v308 = i32(frame.sp + 0xB8);
    v309 = i32(frame.sp + 0xCC);
    r314 = f32(v309 + 4) + f32(v308 + 4) * 0.016683351f;
    f32(v309 + 4) = r314;
    r317 = f32(v309 + 8) + f32(v308 + 8) * 0.016683351f;
    f32(v309 + 8) = r317;
    r318 = f32(self + 0x110);
    r321 = r318 * r318 + r314 * r314 + r317 * r317;
    if (!(100.0f < r321)) {
        r340 = r318 * 0.016683351f;
    } else {
        r325 = rsqrt(1.0f, r321);
        f32(self + 0x110) = r318 * r325;
        f32(v309 + 4) = f32(v309 + 4) * r325;
        f32(v309 + 8) = f32(v309 + 8) * r325;
        f32(self + 0x110) = f32(self + 0x110) * 10.0f;
        f32(v309 + 4) = f32(v309 + 4) * 10.0f;
        f32(v309 + 8) = f32(v309 + 8) * 10.0f;
        r340 = f32(self + 0x110) * 0.016683351f;
    }
    v341 = i32(frame.sp + 0xCC);
    f32(frame.sp + 0x10) = r340;
    r346 = f32(v341 + 4) * 0.016683351f;
    f32(frame.sp + 0x14) = r346;
    r348 = f32(v341 + 8) * 0.016683351f;
    r352 = sqrt(r340 * r340 + r346 * r346 + r348 * r348);
    f32(frame.sp + 0x18) = r348;
    if (!(0.0001f < r352)) {
        v395 = i32(frame.sp + 0xC8);
        i32(frame.sp + 0x24) = 0;
        f32(frame.sp + 0x20) = 1.0f;
        i32(frame.sp + 0x28) = 0;
        i32(frame.sp + 0x2C) = 0;
        f32(v395 + 0x10) = 1.0f;
        i32(frame.sp + 0x34) = 0;
        i32(frame.sp + 0x38) = 0;
        i32(frame.sp + 0x3C) = 0;
        f32(v395 + 0x20) = 1.0f;
    } else {
        r357 = 1.0f / r352;
        r358 = r357 * r348;
        r359 = r357 * r346;
        r360 = r357 * r340;
        r363 = call_f(f_0039BD68, 0x17C314, r352);
        r368 = call_f(f_0039BB28, 0x17C320, r352);
        r369 = 1.0f - r368;
        r372 = r369 * r360;
        r375 = r372 * r358;
        r376 = r369 * r359 * r358;
        r377 = r363 * r360;
        r378 = r363 * r358;
        r381 = r372 * r359;
        r382 = r363 * r359;
        f32(frame.sp + 0x3C) = r376 - r377;
        f32(frame.sp + 0x2C) = r381 - r378;
        f32(frame.sp + 0x38) = r375 + r382;
        f32(frame.sp + 0x40) = r369 * (r358 * r358) + r368;
        f32(frame.sp + 0x20) = r369 * (r360 * r360) + r368;
        f32(frame.sp + 0x30) = r369 * (r359 * r359) + r368;
        f32(frame.sp + 0x24) = r381 + r378;
        f32(frame.sp + 0x28) = r375 - r382;
        f32(frame.sp + 0x34) = r376 + r377;
    }
    v396 = i32(frame.sp + 0xC8);
    r397 = f32(self + 0x64);
    r398 = f32(v396 + 0xC);
    r399 = f32(v396 + 0x18);
    r400 = f32(v396 + 4);
    r401 = f32(v396 + 0x10);
    r402 = f32(v396 + 0x1C);
    r403 = f32(frame.sp + 0x20);
    r404 = f32(v46 + 4);
    r405 = f32(v46 + 8);
    r406 = f32(v396 + 0x20);
    r410 = f32(v396 + 8);
    r414 = f32(v396 + 0x14);
    r418 = f32(v46 + 0xC);
    r419 = f32(v46 + 0x14);
    r420 = f32(v46 + 0x10);
    r427 = f32(v46 + 0x1C);
    r431 = f32(v46 + 0x20);
    r432 = f32(v46 + 0x18);
    f32(self + 0x64) = r403 * r397 + r398 * r404 + r399 * r405;
    f32(v46 + 0xC) = r403 * r418 + r398 * r420 + r399 * r419;
    f32(v46 + 0x18) = r403 * r432 + r398 * r427 + r399 * r431;
    f32(v46 + 4) = r400 * r397 + r401 * r404 + r402 * r405;
    f32(v46 + 0x10) = r400 * r418 + r401 * r420 + r402 * r419;
    f32(v46 + 0x1C) = r400 * r432 + r401 * r427 + r402 * r431;
    f32(v46 + 8) = r410 * r397 + r414 * r404 + r406 * r405;
    f32(v46 + 0x14) = r410 * r418 + r414 * r420 + r406 * r419;
    f32(v46 + 0x20) = r410 * r432 + r414 * r427 + r406 * r431;
    v443 = u64(self + 0x6C);
    v444 = u64(self + 0x74);
    v445 = u64(self + 0x7C);
    u64(frame.sp + 0x80) = u64(self + 0x64);
    u64(frame.sp + 0x88) = v443;
    u64(frame.sp + 0x90) = v444;
    u64(frame.sp + 0x98) = v445;
    i32(frame.sp + 0xA0) = i32(self + 0x84);
    r448 = f32(frame.sp + 0x8C);
    f32(frame.sp + 0x8C) = f32(frame.sp + 0x84);
    f32(frame.sp + 0x84) = r448;
    r450 = f32(frame.sp + 0x88);
    f32(frame.sp + 0x88) = f32(frame.sp + 0x98);
    f32(frame.sp + 0x98) = r450;
    r452 = f32(frame.sp + 0x9C);
    f32(frame.sp + 0x9C) = f32(frame.sp + 0x94);
    f32(frame.sp + 0x94) = r452;
    if (v47 != i32(frame.sp + 0xC4)) {
        v499 = i32(frame.sp + 0xC4);
        r500 = f32(self + 0xE0);
        f32(frame.sp + 0x50) = r500 * f32(frame.sp + 0x80) + f32(v499 + 0xC) * f32(v48 + 4) + f32(v499 + 0x18) * f32(v48 + 8);
        f32(v47 + 0xC) = r500 * f32(v48 + 0xC) + f32(v499 + 0xC) * f32(v48 + 0x10) + f32(v499 + 0x18) * f32(v48 + 0x14);
        f32(v47 + 0x18) = r500 * f32(v48 + 0x18) + f32(v499 + 0xC) * f32(v48 + 0x1C) + f32(v499 + 0x18) * f32(v48 + 0x20);
        f32(v47 + 4) = f32(v499 + 4) * f32(frame.sp + 0x80) + f32(v499 + 0x10) * f32(v48 + 4) + f32(v499 + 0x1C) * f32(v48 + 8);
        f32(v47 + 0x10) = f32(v499 + 4) * f32(v48 + 0xC) + f32(v499 + 0x10) * f32(v48 + 0x10) + f32(v499 + 0x1C) * f32(v48 + 0x14);
        f32(v47 + 0x1C) = f32(v499 + 4) * f32(v48 + 0x18) + f32(v499 + 0x10) * f32(v48 + 0x1C) + f32(v499 + 0x1C) * f32(v48 + 0x20);
        f32(v47 + 8) = f32(v499 + 8) * f32(frame.sp + 0x80) + f32(v499 + 0x14) * f32(v48 + 4) + f32(v499 + 0x20) * f32(v48 + 8);
        f32(v47 + 0x14) = f32(v499 + 8) * f32(v48 + 0xC) + f32(v499 + 0x14) * f32(v48 + 0x10) + f32(v499 + 0x20) * f32(v48 + 0x14);
        f32(v47 + 0x20) = f32(v499 + 8) * f32(v48 + 0x18) + f32(v499 + 0x14) * f32(v48 + 0x1C) + f32(v499 + 0x20) * f32(v48 + 0x20);
    } else {
        r454 = f32(self + 0xE0);
        r455 = f32(v48 + 4);
        r456 = f32(v48 + 8);
        r457 = f32(frame.sp + 0x80);
        r458 = f32(v48 + 0xC);
        r459 = f32(v48 + 0x10);
        r460 = f32(v48 + 0x14);
        r461 = f32(v47 + 0xC);
        r462 = f32(v47 + 0x18);
        r463 = f32(v48 + 0x20);
        r467 = f32(v48 + 0x18);
        r471 = f32(v48 + 0x1C);
        r475 = f32(v47 + 4);
        r476 = f32(v47 + 0x10);
        r477 = f32(v47 + 0x1C);
        r478 = f32(v47 + 8);
        r482 = f32(v47 + 0x14);
        r486 = f32(v47 + 0x20);
        f32(self + 0xE0) = r454 * r457 + r461 * r455 + r462 * r456;
        f32(v47 + 0xC) = r454 * r458 + r461 * r459 + r462 * r460;
        f32(v47 + 0x18) = r454 * r467 + r461 * r471 + r462 * r463;
        f32(v47 + 4) = r475 * r457 + r476 * r455 + r477 * r456;
        f32(v47 + 0x10) = r475 * r458 + r476 * r459 + r477 * r460;
        f32(v47 + 0x1C) = r475 * r467 + r476 * r471 + r477 * r463;
        f32(v47 + 8) = r478 * r457 + r482 * r455 + r486 * r456;
        f32(v47 + 0x14) = r478 * r458 + r482 * r459 + r486 * r460;
        f32(v47 + 0x20) = r478 * r467 + r482 * r471 + r486 * r463;
    }
    if (v45 == v47) {
        r579 = f32(v46 + 0xC);
    } else {
        if (v45 != v46) {
            r584 = f32(self + 0x64);
            f32(self + 0x134) = r584 * f32(frame.sp + 0x50) + f32(v46 + 0xC) * f32(v47 + 4) + f32(v46 + 0x18) * f32(v47 + 8);
            f32(v45 + 0xC) = r584 * f32(v47 + 0xC) + f32(v46 + 0xC) * f32(v47 + 0x10) + f32(v46 + 0x18) * f32(v47 + 0x14);
            f32(v45 + 0x18) = f32(self + 0x64) * f32(v47 + 0x18) + f32(v46 + 0xC) * f32(v47 + 0x1C) + f32(v46 + 0x18) * f32(v47 + 0x20);
            f32(v45 + 4) = f32(v46 + 4) * f32(frame.sp + 0x50) + f32(v46 + 0x10) * f32(v47 + 4) + f32(v46 + 0x1C) * f32(v47 + 8);
            f32(v45 + 0x10) = f32(v46 + 4) * f32(v47 + 0xC) + f32(v46 + 0x10) * f32(v47 + 0x10) + f32(v46 + 0x1C) * f32(v47 + 0x14);
            f32(v45 + 0x1C) = f32(v46 + 4) * f32(v47 + 0x18) + f32(v46 + 0x10) * f32(v47 + 0x1C) + f32(v46 + 0x1C) * f32(v47 + 0x20);
            f32(v45 + 8) = f32(v46 + 8) * f32(frame.sp + 0x50) + f32(v46 + 0x14) * f32(v47 + 4) + f32(v46 + 0x20) * f32(v47 + 8);
            f32(v45 + 0x14) = f32(v46 + 8) * f32(v47 + 0xC) + f32(v46 + 0x14) * f32(v47 + 0x10) + f32(v46 + 0x20) * f32(v47 + 0x14);
            f32(v45 + 0x20) = f32(v46 + 8) * f32(v47 + 0x18) + f32(v46 + 0x14) * f32(v47 + 0x1C) + f32(v46 + 0x20) * f32(v47 + 0x20);
            goto L17C9C0;
        }
        r579 = f32(v46 + 0xC);
    }
    r660 = f32(v46 + 0x18);
    r661 = f32(v47 + 4);
    r662 = f32(v47 + 8);
    r663 = f32(frame.sp + 0x50);
    r664 = f32(v47 + 0xC);
    r665 = f32(v47 + 0x10);
    r666 = f32(v47 + 0x14);
    r667 = f32(self + 0x64);
    r668 = f32(v47 + 0x20);
    r672 = f32(v47 + 0x18);
    r676 = f32(v47 + 0x1C);
    r680 = f32(v46 + 4);
    r681 = f32(v46 + 0x10);
    r682 = f32(v46 + 0x1C);
    r683 = f32(v46 + 0x20);
    r687 = f32(v46 + 8);
    r691 = f32(v46 + 0x14);
    f32(self + 0x134) = r667 * r663 + r579 * r661 + r660 * r662;
    f32(v45 + 0x20) = r687 * r672 + r691 * r676 + r683 * r668;
    f32(v45 + 0xC) = r667 * r664 + r579 * r665 + r660 * r666;
    f32(v45 + 0x18) = r667 * r672 + r579 * r676 + r660 * r668;
    f32(v45 + 4) = r680 * r663 + r681 * r661 + r682 * r662;
    f32(v45 + 0x10) = r680 * r664 + r681 * r665 + r682 * r666;
    f32(v45 + 0x1C) = r680 * r672 + r681 * r676 + r682 * r668;
    f32(v45 + 8) = r687 * r663 + r691 * r661 + r683 * r662;
    f32(v45 + 0x14) = r687 * r664 + r691 * r665 + r683 * r666;
L17C9C0:
    i32(self + 0x11C) = 0;
    v705 = i32(frame.sp + 0xB0);
    i32(v705 + 8) = 0;
    i32(v705 + 4) = 0;
    i32(self + 0x128) = 0;
    v706 = i32(frame.sp + 0xD0);
    i32(v706 + 8) = 0;
    i32(v706 + 4) = 0;
    call(f_0017A490, 0x17C9E8, self);
    return ret(call(f_0017D2C0, 0x17C9F0, self));
}
DECOMP_PORT(0017BBC0, 0)

static void decomp_0017CA38(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r259;
    Num r260;
    Num r261;
    Num r262;
    Num r263;
    int32_t v19;
    int32_t v24;
    Num r282;
    Num r31;
    Num r287;
    Num r292;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    Num r48;
    Num r50;
    int32_t v55;
    int32_t i;
    Num r64;
    int32_t v87;
    Num r96;
    Num r101;
    int32_t v103;
    int32_t v106;
    Num r363;
    Num r364;
    Num r365;
    Num r366;
    Num r367;
    Num r368;
    Num r369;
    Num r370;
    int32_t v121;
    Num r374;
    Num r378;
    Num r379;
    Num r383;
    Num r384;
    Num r385;
    int32_t v133;
    Num r392;
    int32_t v142;
    Num r396;
    int32_t v144;
    int32_t v145;
    Num r397;
    int32_t v147;
    int32_t v148;
    uint64_t v150;
    uint64_t v151;
    uint64_t v152;
    Num r155;
    Num r157;
    Num r158;
    Num r160;
    Num r165;
    Num r237;
    Num r238;
    Num r239;
    Num r240;
    Num r241;
    Num r242;
    Num r243;
    Num r244;
    Num r248;
    Num r249;
    Num r253;
    Num r254;
    Num r255;
    i32(frame.sp + 0x60) = b;
    v19 = 0 < i32(self + 0x20);
    i32(frame.sp + 0x64) = c;
    if (v19 != 0) {
        if (i32(self + 0x10) != 0) {
            if (i32(self + 0x1D8) == 0) {
                r31 = f32(self + 0x18C);
                goto L17CACC;
            }
            if (i32(self + 0x1D4) == 0) {
                r31 = f32(self + 0x18C);
                goto L17CACC;
            }
            v24 = 0;
            if (v19 != 0) v24 = i32(self + 0x10);
            call_at(i32(i32(v24 + 0x1C) + 0x18), 0x17CAC8, v24, v19, c);
            r31 = f32(self + 0x18C);
            goto L17CACC;
        }
    }
    r31 = f32(self + 0x18C);
L17CACC:
    if (!(abs(r31) <= 1.1920929e-07f)) {
        r48 = f32(self + 0x174);
        r50 = 1.0f / r31;
        i32(frame.sp + 0x68) = self + 0x128;
        v39 = self + 0x11C;
        v55 = i32(self + 0x1D0);
        i = 0;
        f32(self + 0x174) = r48 * r50;
        f32(self + 0x178) = f32(self + 0x178) * r50;
        f32(self + 0x17C) = f32(self + 0x17C) * r50;
        r64 = 1.0f / f32(self + 0x18C);
        f32(self + 0x180) = f32(self + 0x180) * r64;
        f32(self + 0x184) = f32(self + 0x184) * r64;
        f32(self + 0x188) = f32(self + 0x188) * r64;
        f32(self + 0x11C) = f32(self + 0x11C) + f32(self + 0x174) * 59.94f;
        f32(v39 + 4) = f32(v39 + 4) + f32(self + 0x178) * 59.94f;
        f32(v39 + 8) = f32(v39 + 8) + f32(self + 0x17C) * 59.94f;
        f32(self + 0x128) = f32(self + 0x128) + f32(self + 0x180) * 59.94f;
        v87 = i32(frame.sp + 0x68);
        f32(v87 + 4) = f32(v87 + 4) + f32(self + 0x184) * 59.94f;
        f32(v87 + 8) = f32(v87 + 8) + f32(self + 0x188) * 59.94f;
        if (v55 <= 0) {
            v40 = self + 0xE0;
            v41 = frame.sp + 0x30;
            v42 = self + 0x64;
            v43 = self + 0x134;
            v133 = i32(self + 0x98);
        } else {
            v40 = self + 0xE0;
            i32(frame.sp + 0x6C) = self + 0x190;
            v41 = frame.sp + 0x30;
            v42 = self + 0x64;
            v43 = self + 0x134;
            r96 = f32(self + 0x18C);
            for (;;) {
                r101 = 1.0f / r96;
                v103 = i32(i32(frame.sp + 0x6C) + i * 4);
                v106 = i32(v103);
                f32(v103 + 4) = f32(v103 + 4) * r101;
                f32(v103 + 8) = f32(v103 + 8) * r101;
                f32(v103 + 0xC) = f32(v103 + 0xC) * r101;
                if (v106 == 0) {
                    call_at(i32(i32(self + 0x98) + 0x48), 0x17CCA0, self, v103 + 4, v103 + 0x10, i32(v103 + 0x1C), i32(v103 + 0x20));
                    v121 = i32(self + 0x1D0);
                } else {
                    call_at(i32(i32(v106 + 0x1C) + 0x20), 0x17CC7C, v106, v103 + 4, v103 + 0x10, i32(v103 + 0x1C), i32(v103 + 0x20));
                    v121 = i32(self + 0x1D0);
                }
                ++i;
                if (i >= v121) {
                    v133 = i32(self + 0x98);
                    break;
                }
                r96 = f32(self + 0x18C);
            }
        }
        call_at(i32(v133 + 0x4C), 0x17CCE4, self, self + 0x174, self + 0x180);
        i32(self + 0x174) = 0;
        i32(self + 0x17C) = 0;
        i32(self + 0x178) = 0;
        i32(self + 0x180) = 0;
        i32(self + 0x188) = 0;
        i32(self + 0x184) = 0;
    } else {
        v39 = self + 0x11C;
        i32(frame.sp + 0x68) = self + 0x128;
        v40 = self + 0xE0;
        v41 = frame.sp + 0x30;
        v42 = self + 0x64;
        v43 = self + 0x134;
    }
    i32(self + 0x18C) = 0;
    i32(self + 0x1D0) = 0;
    v142 = i32(frame.sp + 0x60);
    v144 = i32(self + 0x124);
    u64(v142) = u64(self + 0x11C);
    i32(v142 + 8) = v144;
    v145 = i32(frame.sp + 0x64);
    v147 = i32(self + 0x130);
    u64(v145) = u64(self + 0x128);
    i32(v145 + 8) = v147;
    i32(self + 0x11C) = 0;
    i32(v39 + 8) = 0;
    i32(v39 + 4) = 0;
    i32(self + 0x128) = 0;
    v148 = i32(frame.sp + 0x68);
    i32(v148 + 8) = 0;
    i32(v148 + 4) = 0;
    v150 = u64(self + 0x6C);
    v151 = u64(self + 0x74);
    v152 = u64(self + 0x7C);
    u64(frame.sp + 0x30) = u64(self + 0x64);
    u64(frame.sp + 0x38) = v150;
    u64(frame.sp + 0x40) = v151;
    u64(frame.sp + 0x48) = v152;
    i32(frame.sp + 0x50) = i32(self + 0x84);
    r155 = f32(frame.sp + 0x3C);
    f32(frame.sp + 0x3C) = f32(frame.sp + 0x34);
    r157 = f32(frame.sp + 0x48);
    f32(frame.sp + 0x48) = f32(frame.sp + 0x38);
    r158 = f32(frame.sp + 0x44);
    f32(frame.sp + 0x34) = r155;
    f32(frame.sp + 0x38) = r157;
    f32(frame.sp + 0x44) = f32(frame.sp + 0x4C);
    f32(frame.sp + 0x4C) = r158;
    if (frame.sp != v41 && frame.sp != v40) {
        r160 = f32(self + 0xE0);
        r165 = f32(frame.sp + 0x30);
        f32(frame.sp) = r160 * r165 + f32(v40 + 0xC) * f32(v41 + 4) + f32(v40 + 0x18) * f32(v41 + 8);
        f32(frame.sp + 0xC) = r160 * f32(v41 + 0xC) + f32(v40 + 0xC) * f32(v41 + 0x10) + f32(v40 + 0x18) * f32(v41 + 0x14);
        f32(frame.sp + 0x18) = r160 * f32(v41 + 0x18) + f32(v40 + 0xC) * f32(v41 + 0x1C) + f32(v40 + 0x18) * f32(v41 + 0x20);
        f32(frame.sp + 4) = f32(v40 + 4) * r165 + f32(v40 + 0x10) * f32(v41 + 4) + f32(v40 + 0x1C) * f32(v41 + 8);
        f32(frame.sp + 0x10) = f32(v40 + 4) * f32(v41 + 0xC) + f32(v40 + 0x10) * f32(v41 + 0x10) + f32(v40 + 0x1C) * f32(v41 + 0x14);
        f32(frame.sp + 0x1C) = f32(v40 + 4) * f32(v41 + 0x18) + f32(v40 + 0x10) * f32(v41 + 0x1C) + f32(v40 + 0x1C) * f32(v41 + 0x20);
        f32(frame.sp + 8) = f32(v40 + 8) * r165 + f32(v40 + 0x14) * f32(v41 + 4) + f32(v40 + 0x20) * f32(v41 + 8);
        f32(frame.sp + 0x14) = f32(v40 + 8) * f32(v41 + 0xC) + f32(v40 + 0x14) * f32(v41 + 0x10) + f32(v40 + 0x20) * f32(v41 + 0x14);
        f32(frame.sp + 0x20) = f32(v40 + 8) * f32(v41 + 0x18) + f32(v40 + 0x14) * f32(v41 + 0x1C) + f32(v40 + 0x20) * f32(v41 + 0x20);
    } else {
        r237 = f32(v41 + 0x1C);
        r238 = f32(v41 + 0x20);
        r239 = f32(v40 + 0x20);
        r240 = f32(v41 + 0x18);
        r241 = f32(v40 + 4);
        r242 = f32(v40 + 0x10);
        r243 = f32(v40 + 0x1C);
        r244 = f32(v40 + 8);
        r248 = f32(v40 + 0x14);
        r249 = f32(v40 + 0xC);
        r253 = f32(v40 + 0x18);
        r254 = f32(self + 0xE0);
        r255 = f32(v41 + 4);
        r259 = f32(v41 + 8);
        r260 = f32(v41 + 0xC);
        r261 = f32(v41 + 0x10);
        r262 = f32(v41 + 0x14);
        r263 = f32(frame.sp + 0x30);
        f32(frame.sp) = r254 * r263 + r249 * r255 + r253 * r259;
        f32(frame.sp + 0xC) = r254 * r260 + r249 * r261 + r253 * r262;
        f32(frame.sp + 0x18) = r254 * r240 + r249 * r237 + r253 * r238;
        f32(frame.sp + 4) = r241 * r263 + r242 * r255 + r243 * r259;
        f32(frame.sp + 0x10) = r241 * r260 + r242 * r261 + r243 * r262;
        f32(frame.sp + 0x1C) = r241 * r240 + r242 * r237 + r243 * r238;
        f32(frame.sp + 8) = r244 * r263 + r248 * r255 + r239 * r259;
        f32(frame.sp + 0x14) = r244 * r260 + r248 * r261 + r239 * r262;
        f32(frame.sp + 0x20) = r244 * r240 + r248 * r237 + r239 * r238;
    }
    r282 = f32(frame.sp + 4);
    if (v43 != frame.sp) {
        if (v43 != v42) {
            r287 = f32(self + 0x64);
            r292 = f32(frame.sp + 0xC);
            f32(self + 0x134) = r287 * f32(frame.sp) + f32(v42 + 0xC) * f32(frame.sp + 4) + f32(v42 + 0x18) * f32(frame.sp + 8);
            f32(v43 + 0xC) = r287 * r292 + f32(v42 + 0xC) * f32(frame.sp + 0x10) + f32(v42 + 0x18) * f32(frame.sp + 0x14);
            f32(v43 + 0x18) = f32(self + 0x64) * f32(frame.sp + 0x18) + f32(v42 + 0xC) * f32(frame.sp + 0x1C) + f32(v42 + 0x18) * f32(frame.sp + 0x20);
            f32(v43 + 4) = f32(v42 + 4) * f32(frame.sp) + f32(v42 + 0x10) * f32(frame.sp + 4) + f32(v42 + 0x1C) * f32(frame.sp + 8);
            f32(v43 + 0x10) = f32(v42 + 4) * f32(frame.sp + 0xC) + f32(v42 + 0x10) * f32(frame.sp + 0x10) + f32(v42 + 0x1C) * f32(frame.sp + 0x14);
            f32(v43 + 0x1C) = f32(v42 + 4) * f32(frame.sp + 0x18) + f32(v42 + 0x10) * f32(frame.sp + 0x1C) + f32(v42 + 0x1C) * f32(frame.sp + 0x20);
            f32(v43 + 8) = f32(v42 + 8) * f32(frame.sp) + f32(v42 + 0x14) * f32(frame.sp + 4) + f32(v42 + 0x20) * f32(frame.sp + 8);
            f32(v43 + 0x14) = f32(v42 + 8) * f32(frame.sp + 0xC) + f32(v42 + 0x14) * f32(frame.sp + 0x10) + f32(v42 + 0x20) * f32(frame.sp + 0x14);
            f32(v43 + 0x20) = f32(v42 + 8) * f32(frame.sp + 0x18) + f32(v42 + 0x14) * f32(frame.sp + 0x1C) + f32(v42 + 0x20) * f32(frame.sp + 0x20);
            goto L17D274;
        }
        r282 = f32(frame.sp + 4);
    }
    r363 = f32(frame.sp + 8);
    r364 = f32(v42 + 0xC);
    r365 = f32(v42 + 0x18);
    r366 = f32(frame.sp);
    r367 = f32(v42 + 4);
    r368 = f32(v42 + 0x10);
    r369 = f32(v42 + 0x1C);
    r370 = f32(self + 0x64);
    r374 = f32(v42 + 0x20);
    r378 = f32(v42 + 8);
    r379 = f32(v42 + 0x14);
    r383 = f32(frame.sp + 0xC);
    r384 = f32(frame.sp + 0x10);
    r385 = f32(frame.sp + 0x14);
    r392 = f32(frame.sp + 0x18);
    r396 = f32(frame.sp + 0x1C);
    r397 = f32(frame.sp + 0x20);
    f32(self + 0x134) = r370 * r366 + r364 * r282 + r365 * r363;
    f32(v43 + 0x20) = r378 * r392 + r379 * r396 + r374 * r397;
    f32(v43 + 0xC) = r370 * r383 + r364 * r384 + r365 * r385;
    f32(v43 + 0x18) = r370 * r392 + r364 * r396 + r365 * r397;
    f32(v43 + 4) = r367 * r366 + r368 * r282 + r369 * r363;
    f32(v43 + 0x10) = r367 * r383 + r368 * r384 + r369 * r385;
    f32(v43 + 0x1C) = r367 * r392 + r368 * r396 + r369 * r397;
    f32(v43 + 8) = r378 * r366 + r379 * r282 + r374 * r363;
    f32(v43 + 0x14) = r378 * r383 + r379 * r384 + r374 * r385;
L17D274:
    call(f_0017A490, 0x17D27C, self);
    return ret(call(f_0017D2C0, 0x17D284, self));
}
DECOMP_PORT(0017CA38, kDiffNoResult)

static void decomp_0017D2C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = call(f_001D5B60, 0x17D2DC, self + 0x88);
    int32_t v11 = i32(self + 0x170);
    int32_t v12 = v8;
    if (v12 != v11) {
        if (v11 != 0) v8 = call(f_001D5A28, 0x17D2FC, v11, self);
        i32(self + 0x170) = v12;
        if (v12 != 0) return tail(frame, f_001D5AF0, v12, self);
    }
    return ret(v8);
}
DECOMP_PORT(0017D2C0, 0)

static void decomp_0017D338(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_0017B708, self, b, c);
}
DECOMP_PORT(0017D338, 0)

static void decomp_0017D340(void) {
    int32_t v3 = i32(0x3CE3F0);
    i32(0x3CE3EC) = 0;
    i32(0x3CE3E8) = 0;
    if (v3 == 0) return ret(v3);
    return tail(f_0012DC38, v3);
}
DECOMP_PORT(0017D340, kDiffNoResult)

static void decomp_0017D370(void) {
    Frame frame(0x10);
    call(f_00119290, 0x17D384, 0x44AD10);
    Num r10 = f32(0x3F0FF4);
    f32(0x44AD08) = r10;
    f32(0x44AD0C) = r10;
    return ret_f(r10, 0x450000);
}
DECOMP_PORT(0017D370, kDiffFloatRet)

static void decomp_0017D3A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(0x3CE3EC) = 0;
    i32(0x3CE3E8) = self;
    int32_t v17 = call(f_0012E7D0, 0x17D3EC, self * 0x24, 0x3F9418 /* "ext_imp_tab" */);
    int32_t v20 = i32(0x3CE3E8);
    int32_t v21 = v17;
    int32_t v22 = v20 - 1;
    if (v20 != 0) {
        v17 = ~v22;
        int32_t v23 = v17 & 3;
        if (v23 != 0) {
            v17 = 1;
            if (v23 < 3) {
                v17 = v17 < v23;
                v22 = (v17 == 0 ? v20 - 2 : v22) - 1;
            }
            --v22;
            if (v22 == -1) {
                i32(0x3CE3F0) = v21;
                return ret(v17);
            }
        }
        for (;;) {
            v22 -= 4;
            if (v22 == -1) break;
        }
    }
    i32(0x3CE3F0) = v21;
    return ret(v17);
}
DECOMP_PORT(0017D3A8, kDiffNoResult)

static void decomp_0017D470(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0017A6A8, 0x17D48C, self, b);
    int32_t v13 = i32(self + 0x10C);
    u64(b + 0x12) = u64(self + 0x104);
    i32(b + 0x1A) = v13;
    return ret(0x1E);
}
DECOMP_PORT(0017D470, 0)

static void decomp_0017D4C0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    i32(self + 0x1D0) = 0;
    call(f_00179F40, 0x17D500, self, b, c, d, e, x0);
    int32_t v27 = u8(b + 0x1D);
    int32_t v28 = u8(b + 0x13);
    int32_t v29 = u8(b + 0x14);
    int32_t v30 = u8(b + 0x15);
    int32_t v31 = u8(b + 0x16);
    int32_t v32 = u8(b + 0x17);
    int32_t v33 = u8(b + 0x18);
    int32_t v34 = u8(b + 0x19);
    int32_t v35 = u8(b + 0x1A);
    int32_t v36 = u8(b + 0x1B);
    int32_t v37 = u8(b + 0x1C);
    i8(frame.sp) = u8(b + 0x12);
    i8(frame.sp + 1) = v28;
    i8(frame.sp + 2) = v29;
    i8(frame.sp + 3) = v30;
    i8(frame.sp + 4) = v31;
    i8(frame.sp + 5) = v32;
    i8(frame.sp + 6) = v33;
    i8(frame.sp + 7) = v34;
    i8(frame.sp + 8) = v35;
    i8(frame.sp + 9) = v36;
    i8(frame.sp + 0xA) = v37;
    i8(frame.sp + 0xB) = v27;
    int32_t v39 = u8(c + 0x1D);
    int32_t v40 = u8(c + 0x13);
    int32_t v41 = u8(c + 0x14);
    int32_t v42 = u8(c + 0x15);
    int32_t v43 = u8(c + 0x16);
    int32_t v44 = u8(c + 0x17);
    int32_t v45 = u8(c + 0x18);
    int32_t v46 = u8(c + 0x19);
    int32_t v47 = u8(c + 0x1A);
    int32_t v48 = u8(c + 0x1B);
    int32_t v49 = u8(c + 0x1C);
    i8(frame.sp + 0x10) = u8(c + 0x12);
    i8(frame.sp + 0x11) = v40;
    i8(frame.sp + 0x12) = v41;
    i8(frame.sp + 0x13) = v42;
    i8(frame.sp + 0x14) = v43;
    i8(frame.sp + 0x15) = v44;
    i8(frame.sp + 0x16) = v45;
    i8(frame.sp + 0x17) = v46;
    i8(frame.sp + 0x18) = v47;
    i8(frame.sp + 0x19) = v48;
    i8(frame.sp + 0x1A) = v49;
    i8(frame.sp + 0x1B) = v39;
    Num r50 = f32(frame.sp);
    Num r55 = f32(frame.sp + 4);
    Num r58 = f32(frame.sp + 8);
    Num r59 = f32(frame.sp + 0x10) - r50;
    Num r60 = f32(frame.sp + 0x18);
    Num r61 = f32(frame.sp + 0x14) - r55;
    i32(e) = 0x1E;
    Num r62 = r60 - r58;
    i32(d) = 0x1E;
    f32(self + 0x104) = r50 + r59 * x0;
    f32(self + 0x108) = r55 + r61 * x0;
    f32(self + 0x10C) = r58 + r62 * x0;
    f32(self + 0x158) = r59;
    f32(self + 0x15C) = r61;
    f32(self + 0x160) = r62;
    f32(self + 0x158) = f32(self + 0x158) * 9.989999f;
    f32(self + 0x15C) = f32(self + 0x15C) * 9.989999f;
    f32(self + 0x160) = f32(self + 0x160) * 9.989999f;
    return ret(0x1E);
}
DECOMP_PORT(0017D4C0, 0)

static void decomp_0017D680(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r9 = f32(c + 8) - f32(self + 0x90);
    Num r11 = f32(c + 4);
    Num r12 = f32(self + 0x8C);
    Num r13 = f32(c) - f32(self + 0x88);
    f32(frame.sp + 8) = r9;
    Num r14 = r11 - r12;
    f32(frame.sp) = r13;
    f32(frame.sp + 4) = r14;
    if (b != self + 0x164 && b != frame.sp) {
        f32(b) = f32(self + 0x168) * r9 - f32(self + 0x16C) * r14;
        f32(b + 4) = f32(self + 0x16C) * r13 - f32(self + 0x164) * r9;
        f32(b + 8) = f32(self + 0x164) * r14 - f32(self + 0x168) * r13;
    } else {
        Num r28 = f32(self + 0x16C);
        Num r29 = f32(self + 0x168);
        Num r30 = f32(self + 0x164);
        f32(b) = r29 * r9 - r28 * r14;
        f32(b + 4) = r28 * r13 - r30 * r9;
        f32(b + 8) = r30 * r14 - r29 * r13;
    }
    f32(b) = f32(b) + f32(self + 0x158);
    f32(b + 4) = f32(b + 4) + f32(self + 0x15C);
    f32(b + 8) = f32(b + 8) + f32(self + 0x160);
    return ret(self + 0x158);
}
DECOMP_PORT(0017D680, kDiffNoResult)

static void decomp_0017D770(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r9 = f32(c + 8) - f32(self + 0x90);
    Num r11 = f32(c + 4);
    Num r12 = f32(self + 0x8C);
    Num r13 = f32(c) - f32(self + 0x88);
    f32(frame.sp + 8) = r9;
    Num r14 = r11 - r12;
    f32(frame.sp) = r13;
    f32(frame.sp + 4) = r14;
    if (b != self + 0x110 && b != frame.sp) {
        f32(b) = f32(self + 0x114) * r9 - f32(self + 0x118) * r14;
        f32(b + 4) = f32(self + 0x118) * r13 - f32(self + 0x110) * r9;
        f32(b + 8) = f32(self + 0x110) * r14 - f32(self + 0x114) * r13;
    } else {
        Num r28 = f32(self + 0x118);
        Num r29 = f32(self + 0x114);
        Num r30 = f32(self + 0x110);
        f32(b) = r29 * r9 - r28 * r14;
        f32(b + 4) = r28 * r13 - r30 * r9;
        f32(b + 8) = r30 * r14 - r29 * r13;
    }
    f32(b) = f32(b) + f32(self + 0x104);
    f32(b + 4) = f32(b + 4) + f32(self + 0x108);
    f32(b + 8) = f32(b + 8) + f32(self + 0x10C);
    return ret(self + 0x104);
}
DECOMP_PORT(0017D770, kDiffNoResult)

static void decomp_0017D860(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    f32(self + 0x128) = f32(self + 0x128) + f32(b);
    f32(self + 0x12C) = f32(self + 0x12C) + f32(b + 4);
    f32(self + 0x130) = f32(self + 0x130) + f32(b + 8);
    return ret(self + 0x128);
}
DECOMP_PORT(0017D860, kDiffNoResult)

static void decomp_0017D898(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017AEC8, 0x17D8AC, self);
    i32(self + 0x170) = 0;
    i32(self + 0x98) = 0x3F9428;
    i32(self + 0x1D4) = 0;
    return ret(self);
}
DECOMP_PORT(0017D898, kDiffNoResult)

static void decomp_0017D8D8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1D0));
}
DECOMP_PORT(0017D8D8, 0)

static void decomp_0017D8E0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v18 = call(f_001AEE98, 0x17D914);
    int32_t v22 = i32(b + 8);
    u64(v18) = u64(b);
    i32(v18 + 8) = v22;
    f32(v18 + 0xC) = x0;
    f32(v18 + 0x10) = x1;
    i32(v18 + 0x18) = 0;
    i32(v18 + 0x20) = 0;
    i32(v18 + 0x1C) = 0;
    f32(v18 + 0x14) = x2;
    int32_t v25 = i32(self + 0xBC);
    i32(self + v25 * 4 + 0x9C) = v18;
    i32(self + 0xBC) = v25 + 1;
    return ret(v18);
}
DECOMP_PORT(0017D8E0, 0)

static void decomp_0017D980(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 4 + 0x9C));
}
DECOMP_PORT(0017D980, 0)

static void decomp_0017D990(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xBC));
}
DECOMP_PORT(0017D990, 0)

static void decomp_0017D998(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0017D998, 0)

static void decomp_0017D9A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0017D9A0, 0)

static void decomp_0017D9A8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x170));
}
DECOMP_PORT(0017D9A8, 0)

static void decomp_0017D9B0(void) {
    const int32_t self = arg(0);
    return ret(self + 0x134);
}
DECOMP_PORT(0017D9B0, 0)

static void decomp_0017D9B8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v5
    f32(self + 0xC0) = x0;
    Num r4 = 1.0f / x0;
    f32(self + 0xD0) = r4;
    return ret_f(r4);
}
DECOMP_PORT(0017D9B8, kDiffFloatRet)

static void decomp_0017D9D0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0xC0));
}
DECOMP_PORT(0017D9D0, kDiffFloatRet)

static void decomp_0017D9D8(void) {
    const int32_t self = arg(0);
    return ret(self + 0x110);
}
DECOMP_PORT(0017D9D8, 0)

static void decomp_0017D9E0(void) {
    const int32_t self = arg(0);
    return ret(self + 0x104);
}
DECOMP_PORT(0017D9E0, 0)

static void decomp_0017D9E8(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(0017D9E8, 0)

static void decomp_0017D9F0(void) {
    return ret(1);
}
DECOMP_PORT(0017D9F0, 0)

static void decomp_0017D9F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x1D8) = b;
    return;
}
DECOMP_PORT(0017D9F8, 0)

static void decomp_0017DA00(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10 = call(f_0017B050, 0x17DA1C, self, b);
    i32(self + 0x1D4) = c;
    return ret(v10);
}
DECOMP_PORT(0017DA00, 0)

static void decomp_0017DA38(void) {
    return ret(0x1E);
}
DECOMP_PORT(0017DA38, 0)

static void decomp_0017DA40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0017DA40, 0)

static void decomp_0017DA48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00179CE8, self, b);
}
DECOMP_PORT(0017DA48, 0)

static void decomp_0017DA50(void) {
    const int32_t self = arg(0);
    return tail(f_001AF160, self);
}
DECOMP_PORT(0017DA50, kDiffNoResult)

static void decomp_0017DD38(void) {
    Frame frame(0x10);
    call(f_00119290, 0x17DD4C, 0x44AD48);
    Num r10 = f32(0x3F0FF4);
    i32(0x44AD3C) = (int32_t)0xFFFF0000u;
    f32(0x44AD34) = r10;
    i32(0x44AD18) = 0x7F000000;
    i32(0x44AD40) = (int32_t)0xFFFF0000u;
    f32(0x44AD38) = r10;
    i32(0x44AD24) = 0x7B;
    i32(0x44AD20) = 0;
    i32(0x44AD30) = 0;
    i32(0x44AD28) = 0;
    i32(0x44AD2C) = 0;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(0017DD38, kDiffFloatRet)
