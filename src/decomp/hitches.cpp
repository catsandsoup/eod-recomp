// Trailers and chains: what holds two cars together, and the races built on it.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012A270(void), f_0012E870(void), f_00176768(void), f_00179A08(void), f_0017A490(void), f_0017AF80(void);
void f_0017AFF8(void), f_0017B020(void), f_0017B050(void), f_0017B470(void), f_0017B530(void), f_0017BBC0(void), f_0017D898(void);
void f_00185390(void), f_001A1668(void), f_001AC490(void), f_001ADC40(void), f_001ADE20(void), f_001BC348(void), f_001DB428(void);
void f_00331E48(void), f_0039BB28(void), f_0039BD68(void), f_003A3CC8(void);
}

using namespace decomp_lang;

static void decomp_00174A80(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0xE1C) = 0;
    return;
}
DECOMP_PORT(00174A80, 0)

static void decomp_00174A88(void) {
    const int32_t self = arg(0);
    i32(self + 0xE1C) = 1;
    return ret(1);
}
DECOMP_PORT(00174A88, 0)

static void decomp_00174B70(void) {
    Frame frame(0x10);
    return ret(call(f_0012A270, 0x174B80) < 2 ? 0x7FF : 0x7DF);
}
DECOMP_PORT(00174B70, 0)

static void decomp_00174BA0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xE18));
}
DECOMP_PORT(00174BA0, 0)

static void decomp_00174BA8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(b * 0x1C + self + 0xC));
}
DECOMP_PORT(00174BA8, 0)

static void decomp_00174D88(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0xE14) = 1;
    int32_t drivers = call(f_001BC348, 0x174DA4);
    i32(self + 4) = drivers;
    return ret(drivers);
}
DECOMP_PORT(00174D88, 0)

static void decomp_001ADA40(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    f32(self + 0x1E4) = f32(kRaceClock);
    call(f_0017AFF8, 0x1ADA8C, self, d);
    i32(self + 0x1DC) = b;
    i32(self + 0x1E0) = c;
    int32_t v31 = i32(g + 8);
    u64(self + 0x110) = u64(g);
    i32(self + 0x118) = v31;
    int32_t v33 = i32(f + 8);
    u64(self + 0x104) = u64(f);
    i32(self + 0x10C) = v33;
    return tail(frame, f_0017AF80, self, e);
}
DECOMP_PORT(001ADA40, 0)

static void decomp_001ADAF0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16 = i32(b + 0x10);
    u64(self + 0x1DC) = u64(b + 8);
    i32(self + 0x1E4) = v16;
    i32(self + 0x1F4) = 0;
    uint64_t v20 = call_wide(f_003A3CC8, 0x1ADB4C, Num(f32(self + 0x1DC)));
    uint64_t v25 = call_wide(f_003A3CC8, 0x1ADB58, Num(f32(self + 0x1E0)));
    uint64_t v30 = call_wide(f_003A3CC8, 0x1ADB64, Num(f32(self + 0x1E4)));
    call(f_00331E48, 0x1ADB78, 0x3FC638 /* "PowerUp: (%f,%f,%f)" */, v20, v25, v30);
    u64(self + 0x1E8) = u64(self + 0x1DC);
    i32(self + 0x1F0) = i32(self + 0x1E4);
    i32(frame.sp + 4) = 0x18;
    int32_t v45 = i32(b);
    f32(frame.sp + 8) = 1.0f;
    f32(frame.sp + 0x14) = 1.0f;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0xC) = 1.0f;
    i32(frame.sp) = v45;
    call(f_0017B470, 0x1ADBBC, self, frame.sp);
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    int32_t v52 = call(f_0012E870, 0x1ADBD8, 0x50, 0x3FC650 /* "pwrup:sphvol" */);
    int32_t v64 = call(f_001A1668, 0x1ADC00, v52, self + 0x64, frame.sp + 0x20, self, Num(10.0f), Num(1.0f), Num(0.5f));
    call(f_0017B050, 0x1ADC0C, self, v64);
    i32(self + 0x1D4) = 0;
    return ret(call(f_001ADC40, 0x1ADC18, self));
}
DECOMP_PORT(001ADAF0, 0)

static void decomp_001ADC40(void) {
    const int32_t self = arg(0);
    i32(self + 0x200) = 1;
    i32(self + 0x1FC) = 1;
    i32(self + 0x204) = 0;
    i32(self + 0x1F8) = 0;
    return tail(f_001ADE20, self, self + 0x1DC);
}
DECOMP_PORT(001ADC40, 0)

static void decomp_001ADC60(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017B530, 0x1ADC74, self);
    return tail(frame, f_001ADC40, self);
}
DECOMP_PORT(001ADC60, 0)

static void decomp_001ADC88(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    Num r28;
    int32_t v8 = i32(self + 0x200);
    if (v8 != 0) {
        r28 = f32(self + 0x204);
    } else {
        Num r14 = f32(self + 0x1F8) - 0.016683351f;
        f32(self + 0x1F8) = r14;
        if (r14 < 0.0f) {
            call(f_00331E48, 0x1ADCE0, 0x3FC660 /* "powerup: respawn!" */);
            i32(self + 0x200) = 1;
            call(f_001ADE20, 0x1ADCF4, self, self + 0x1DC);
            v8 = i32(self + 0x200);
        }
        if (v8 == 0) return ret(v8);
        r28 = f32(self + 0x204);
    }
    Num r35 = r28 + 0.052412298f;
    f32(self + 0x204) = r35;
    if (6.2831855f < r35) f32(self + 0x204) = r35 - 6.2831855f;
    Num r38 = f32(self + 0x204);
    Num r42 = call_f(f_0039BB28, 0x1ADD44, r38);
    Num r47 = call_f(f_0039BD68, 0x1ADD50, r38);
    f32(frame.sp + 0x18) = r47;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0x20) = r42;
    f32(frame.sp + 8) = -r47;
    f32(frame.sp) = r42;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x1C) = 0;
    int32_t v53 = i32(self + 0x1F0);
    u64(frame.sp + 0x24) = u64(self + 0x1E8);
    i32(frame.sp + 0x2C) = v53;
    call(f_0017AF80, 0x1ADDA8, self, frame.sp);
    v8 = call(f_0017A490, 0x1ADDB0, self);
    return ret(v8);
}
DECOMP_PORT(001ADC88, 0)

static void decomp_001ADDC8(void) {
    return tail(f_001AC490);
}
DECOMP_PORT(001ADDC8, kDiffNoResult)

static void decomp_001ADDD8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1ADDEC, 0x483E28);
    Num r10 = f32(0x3F0FF4);
    f32(0x483E1C) = r10;
    i32(0x483E18) = (int32_t)0xFFFF0000u;
    f32(0x483E20) = r10;
    return ret_f(r10, (int32_t)0xFFFF0000u);
}
DECOMP_PORT(001ADDD8, kDiffFloatRet)

static void decomp_001ADE20(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = i32(b + 8);
    u64(self + 0x1E8) = u64(b);
    i32(self + 0x1F0) = v11;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp) = 1.0f;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = 1.0f;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    int32_t v13 = i32(b + 8);
    u64(frame.sp + 0x24) = u64(b);
    i32(frame.sp + 0x2C) = v13;
    call(f_0017AF80, 0x1ADE98, self, frame.sp);
    call(f_0017BBC0, 0x1ADEA0, self);
    call(f_0017AF80, 0x1ADEAC, self, frame.sp);
    int32_t v28 = 0;
    if (i32(self + 0x20) > 0) v28 = i32(self + 0x10);
    return ret(call_at(i32(i32(v28 + 0x1C) + 0xC), 0x1ADECC, v28));
}
DECOMP_PORT(001ADE20, 0)

static void decomp_001ADEE0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v4 = 0x6D;
    if (d == 0x6D && e != 0) {
        v4 = i32(self + 0x200);
        if (v4 != 0) {
            f32(self + 0x1F8) = 10.0f;
            f32(frame.sp + 4) = -1000.0f;
            i32(self + 0x200) = 0;
            i32(frame.sp) = 0;
            i32(frame.sp + 8) = 0;
            v4 = call(f_001ADE20, 0x1ADF34, self, frame.sp);
        }
    }
    return ret(v4);
}
DECOMP_PORT(001ADEE0, 0)

static void decomp_001ADF40(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017D898, 0x1ADF54, self);
    i32(self + 0x98) = 0x3FC718;
    return ret(self);
}
DECOMP_PORT(001ADF40, 0)

static void decomp_001ADF78(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017BBC0, 0x1ADF8C, self);
    if (i32(self + 0x1DC) == -1 || !(f32(kRaceClock) < f32(self + 0x1E4) + 20.0f)) i32(self + 0x1DC) = -1;
    return ret(0x3D0000);
}
DECOMP_PORT(001ADF78, 0)

static void decomp_001ADFD8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_0017B020, 0x1ADFF4, self, b);
    uint64_t v13 = u64(self + 0x3C);
    uint64_t v14 = u64(self + 0x44);
    uint64_t v15 = u64(self + 0x4C);
    u64(v9) = u64(self + 0x34);
    u64(v9 + 8) = v13;
    u64(v9 + 0x10) = v14;
    u64(v9 + 0x18) = v15;
    uint64_t v17 = u64(self + 0x5C);
    u64(v9 + 0x20) = u64(self + 0x54);
    u64(v9 + 0x28) = v17;
    int32_t v21 = b + i32(self + 4);
    int32_t v22 = u16(self + 0x94);
    i32(v21 + 0x34) = i32(self + 0x1DC);
    i16(v9 + 0x30) = v22;
    int32_t v23 = i32(self + 0x1E0);
    i32(v21 + 0x38) = v23;
    return ret(v23);
}
DECOMP_PORT(001ADFD8, 0)

static void decomp_001DB158(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v31;
    int32_t v6 = call(f_00176768, 0x1DB16C);
    if ((i32(v6 + 0x14) & 0x800) != 0) {
        int32_t v12 = i32(self + 0x3A4);
        int32_t v13 = 0;
        if (v12 > 0) {
            int32_t v16 = i32(0x3CF1F8);
            v6 = v13 * 0xE4;
            for (;;) {
                int32_t v24 = self + v6 + 4;
                int32_t v25 = i32(v24 + 0x3C);
                if (v25 >= 0 && v25 < v16) {
                    int32_t v30 = i32(v25 * 4 + 0xB4800);
                    v31 = v13 + 1;
                    if (v30 != 0) {
                        int32_t v32 = i32(v30 + 0x1DC);
                        if (i32(v24 + 0x84) == v32) i32(v24 + 0x84) = -1;
                        if (i32(v24 + 0x9C) == v32) i32(v24 + 0x9C) = -1;
                        if (i32(v24 + 0xB4) == v32) i32(v24 + 0xB4) = -1;
                        if (i32(v24 + 0xCC) == v32) i32(v24 + 0xCC) = -1;
                        f32(v24 + 0x88) = 0.5f;
                        i32(v24 + 0x84) = v32;
                        Num r39 = f32(v30 + 0x1BEC);
                        int32_t v40 = i32(v30 + 0x1BE8);
                        f32(v24 + 0x8C) = r39;
                        i32(v24 + 0x98) = v40;
                        Num r41 = f32(v30 + 0x1BF0);
                        v12 = i32(self + 0x3A4);
                        f32(v24 + 0x90) = r41;
                        f32(v24 + 0x94) = r39 - r41;
                    }
                } else {
                    v31 = v13 + 1;
                }
                v13 = v31;
                v6 = v13 * 0xE4;
                if (v13 >= v12) break;
            }
        }
    }
    return ret(v6);
}
DECOMP_PORT(001DB158, kDiffNoResult)

static void decomp_001DB268(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1DB27C, 0x48E3A8);
    Num r10 = f32(0x3F0FF4);
    f32(0x48E39C) = r10;
    i32(0x48E398) = (int32_t)0xFFFF0000u;
    f32(0x48E3A0) = r10;
    return ret_f(r10, (int32_t)0xFFFF0000u);
}
DECOMP_PORT(001DB268, kDiffFloatRet)

static void decomp_001DB330(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t car = call(f_00179A08, 0x1DB340, self);
    return ret(i32(i32(car + 0x1C5C) + 0x1E0) == 0x50);
}
DECOMP_PORT(001DB330, 0)

static void decomp_001DB398(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x1DB3B4, 0x1C6C, 0x4008A0 /* "trlr_car" */);
    call(f_00185390, 0x1DB3C0, v7);
    i32(v7 + 0x98) = 0x4008B0;
    i32(v7 + 0x1C40) = 0;
    call(f_001DB428, 0x1DB3DC, v7 + 0x1C0C);
    int32_t v24 = i32(0x3CF1F8);
    i32(v7 + 0x1C08) = v24;
    int32_t v27 = i32(v7 + 0x1C08);
    i32(0x3CF1F8) = v24 + 1;
    i32(v27 * 4 + 0xB4800) = v7;
    i32(v7 + 0x1C5C) = call(f_00179A08, 0x1DB40C, v27);
    i32(v7 + 0x1C64) = 0;
    return ret(v7);
}
DECOMP_PORT(001DB398, 0)
