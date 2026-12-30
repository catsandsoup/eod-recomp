// Scoreboards on a track: finding their digits and showing places on them.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_002114D0(void), f_00222EE8(void), f_00224E20(void), f_00331DF0(void), f_0034BF78(void), f_00351320(void), f_00359198(void);
void f_003591F8(void), f_0039BB28(void), f_0039BD68(void);
}

using namespace decomp_lang;

static void decomp_00224300(void) {
    return ret(3);
}
DECOMP_PORT(00224300, 0)

static void decomp_00224308(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x2D4);
    if (v1 == 0) return ret(v1);
    return tail(f_00222EE8, self);
}
DECOMP_PORT(00224308, 0)

static void decomp_00224328(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self + 4) == -1) call(f_00331DF0, 0x224358, 0x407D48 /* "Leader board doesn't have a static model" */, b);
    int32_t v18 = call(f_00359198, 0x224364, b, i32(self + 8));
    i32(self + 0x2D4) = v18;
    return ret(v18);
}
DECOMP_PORT(00224328, 0)

static void decomp_00224380(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x408480;
    int32_t v11 = i32(self + 0x2CC);
    if (v11 != -1) {
        call(f_00351320, 0x2243BC, v11);
        i32(self + 0x2CC) = -1;
    }
    return tail(frame, f_00224E20, self, b);
}
DECOMP_PORT(00224380, 0)

static void decomp_002243E0(void) {
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(c) = b;
    i32(d) = b + 0x2C;
    return ret(b + 0x2C);
}
DECOMP_PORT(002243E0, kDiffNoResult)

static void decomp_002243F0(void) {
    Frame frame(0x60);
    const int32_t b = arg(1);
    Num r10 = call_f(f_002114D0, 0x22440C);
    Num r13 = r10 * f32(b + 0x30);
    Num r17 = call_f(f_0039BB28, 0x224420, r13);
    Num r22 = call_f(f_0039BD68, 0x22442C, r13);
    Num r23 = -r22;
    i32(frame.sp + 4) = 0;
    f32(frame.sp) = r17;
    f32(frame.sp + 0x18) = r22;
    f32(frame.sp + 0x20) = r17;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 8) = r23;
    f32(frame.sp + 0x10) = 1.0f;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x1C) = 0;
    Num r28 = f32(frame.sp + 4);
    Num r29 = f32(b + 0x54);
    Num r30 = f32(b + 0x38);
    Num r31 = f32(b + 0x44);
    Num r32 = f32(b + 0x50);
    Num r33 = f32(b + 0x3C);
    Num r37 = f32(b + 0x48);
    Num r41 = f32(b + 0x34);
    Num r45 = f32(b + 0x40);
    Num r49 = f32(b + 0x4C);
    f32(frame.sp + 0x18) = r41 * r22 + r45 * r28 + r49 * r17;
    f32(frame.sp) = r41 * r17 + r45 * r28 + r49 * r23;
    f32(frame.sp + 0xC) = r41 * r28 + r45 * 1.0f + r49 * r28;
    f32(frame.sp + 4) = r30 * r17 + r31 * r28 + r32 * r23;
    f32(frame.sp + 0x10) = r30 * r28 + r31 * 1.0f + r32 * r28;
    f32(frame.sp + 0x1C) = r30 * r22 + r31 * r28 + r32 * r17;
    f32(frame.sp + 8) = r33 * r17 + r37 * r28 + r29 * r23;
    f32(frame.sp + 0x14) = r33 * r28 + r37 * 1.0f + r29 * r28;
    f32(frame.sp + 0x20) = r33 * r22 + r37 * r28 + r29 * r17;
    int32_t v65 = i32(b + 4);
    int32_t v67 = i32(b + 0x28);
    u64(frame.sp + 0x24) = u64(b + 0x20);
    i32(frame.sp + 0x2C) = v67;
    return ret(call(f_0034BF78, 0x224540, v65, frame.sp));
}
DECOMP_PORT(002243F0, 0)

static void decomp_00224558(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v16 = i32(self + 8);
    int32_t i = 0;
    if (v16 > 0) {
        int32_t v20 = 0;
        int32_t v22 = i32(self + 4);
        for (;;) {
            ++i;
            int32_t v23 = v22 + v20;
            Num r26 = call_f(f_002114D0, 0x2245BC);
            v20 += 0x18;
            Num r28 = r26 * f32(v23 + 0x14);
            Num r32 = call_f(f_0039BB28, 0x2245D0, r28);
            Num r37 = call_f(f_0039BD68, 0x2245DC, r28);
            Num r38 = -r37;
            f32(frame.sp) = r32;
            f32(frame.sp + 0x18) = r37;
            f32(frame.sp + 0x20) = r32;
            i32(frame.sp + 4) = 0;
            i32(frame.sp + 0xC) = 0;
            f32(frame.sp + 0x10) = 1.0f;
            f32(frame.sp + 8) = r38;
            i32(frame.sp + 0x14) = 0;
            i32(frame.sp + 0x1C) = 0;
            int32_t v41 = i32(v23 + 0x10);
            Num r42 = f32(v41 + 0xC);
            Num r43 = f32(v41 + 0x18);
            Num r44 = f32(v41);
            Num r51 = f32(v41 + 4);
            Num r55 = f32(v41 + 0x10);
            Num r56 = f32(v41 + 0x1C);
            Num r57 = f32(v41 + 0x20);
            Num r61 = f32(v41 + 8);
            Num r65 = f32(v41 + 0x14);
            f32(frame.sp) = r44 * r32 + r42 * 0.0f + r43 * r38;
            f32(frame.sp + 0xC) = r44 * 0.0f + r42 * 1.0f + r43 * 0.0f;
            f32(frame.sp + 0x18) = r44 * r37 + r42 * 0.0f + r43 * r32;
            f32(frame.sp + 4) = r51 * r32 + r55 * 0.0f + r56 * r38;
            f32(frame.sp + 0x10) = r51 * 0.0f + r55 * 1.0f + r56 * 0.0f;
            f32(frame.sp + 0x1C) = r51 * r37 + r55 * 0.0f + r56 * r32;
            f32(frame.sp + 8) = r61 * r32 + r65 * 0.0f + r57 * r38;
            f32(frame.sp + 0x14) = r61 * 0.0f + r65 * 1.0f + r57 * 0.0f;
            f32(frame.sp + 0x20) = r61 * r37 + r65 * 0.0f + r57 * r32;
            int32_t v79 = i32(v23 + 0xC);
            u64(frame.sp + 0x24) = u64(v23 + 4);
            i32(frame.sp + 0x2C) = v79;
            call(f_003591F8, 0x2246E4, kKeep, i32(v23), frame.sp);
            v16 = i < i32(self + 8);
            if (v16 == 0) break;
            v22 = i32(self + 4);
        }
    }
    return ret(v16);
}
DECOMP_PORT(00224558, 0)
