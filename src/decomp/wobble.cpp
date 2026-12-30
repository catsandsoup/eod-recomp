// Objects of a track that wobble when a car hits them (WobbleObject).
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0012DC30(void), f_0012E870(void), f_002110D8(void), f_00213CA8(void), f_0034CB98(void);
}

using namespace decomp_lang;

static void decomp_00224E10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00224E10, 0)

static void decomp_00224E18(void) {
    return ret(-1);
}
DECOMP_PORT(00224E18, 0)

static void decomp_00224E20(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4084E0;
    if ((b & 1) == 0) return ret(0x4084E0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00224E20, 0)

static void decomp_00224E48(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r13 = f32(self + 0x44);
    Num r15 = f32(self + 0x3C);
    Num r18 = f32(self + 0x40);
    Num r19 = r13 * 3.2786884f;
    Num r20 = r15 * 3.2786884f;
    Num r23 = r18 * 3.2786884f;
    i32(frame.sp) = 0x4F425354;
    Num r24 = r19 * r19;
    i32(frame.sp + 4) = 0x74;
    Num r25 = r20 * r20;
    i32(frame.sp + 0x50) = 2;
    Num r26 = r23 * r23;
    i32(frame.sp + 0x54) = 0;
    uint64_t v32 = u64(self + 0x14);
    uint64_t v33 = u64(self + 0x1C);
    uint64_t v34 = u64(self + 0x24);
    u64(frame.sp + 0x18) = u64(self + 0xC);
    u64(frame.sp + 0x20) = v32;
    u64(frame.sp + 0x28) = v33;
    u64(frame.sp + 0x30) = v34;
    uint64_t v36 = u64(self + 0x34);
    u64(frame.sp + 0x38) = u64(self + 0x2C);
    u64(frame.sp + 0x40) = v36;
    i32(frame.sp + 0x48) = 0x64;
    f32(frame.sp + 0x4C) = 1.0f;
    f32(frame.sp + 0x58) = r15;
    f32(frame.sp + 0x5C) = r18;
    f32(frame.sp + 0x60) = r13;
    f32(frame.sp + 0x10) = (r24 + r25) * 500.0f * 0.125f;
    f32(frame.sp + 0x14) = (r25 + r26) * 500.0f * 0.125f;
    f32(frame.sp + 0xC) = (r26 + r24) * 500.0f * 0.125f;
    f32(frame.sp + 8) = 500.0f;
    int32_t v48 = call(f_0012E870, 0x224F7C, 0x40, 0x408550 /* "WobbleObject" */);
    int32_t v54 = call(f_00213CA8, 0x224F8C, v48, frame.sp, i32(b + 4));
    return ret(call(f_002110D8, 0x224F94, v54));
}
DECOMP_PORT(00224E48, 0)

static void decomp_00224FA8(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0034CB98, 0x224FCC, i32(b + 4), frame.sp);
    Num r21 = f32(frame.sp + 4) - f32(frame.sp);
    Num r26 = f32(frame.sp + 0xC) - f32(frame.sp + 8);
    Num r29 = r21 * 3.2786884f;
    Num r35 = r26 * 3.2786884f;
    i32(frame.sp + 0x24) = 0x74;
    Num r36 = r29 * r29;
    i32(frame.sp + 0x68) = 0x6B;
    f32(frame.sp + 0x28) = 100.0f;
    f32(frame.sp + 0x6C) = 1.0f;
    i32(frame.sp + 0x20) = 0x4F425354;
    i32(frame.sp + 0x70) = 4;
    i32(frame.sp + 0x74) = 0;
    Num r52 = (r35 * r35 + r36) * 100.0f * 0.125f;
    f32(frame.sp + 0x30) = (r36 + r36) * 100.0f * 0.125f;
    f32(frame.sp + 0x34) = r52;
    f32(frame.sp + 0x2C) = r52;
    int32_t v54 = i32(b + 0x28);
    u64(frame.sp + 0x5C) = u64(b + 0x20);
    i32(frame.sp + 0x64) = v54;
    int32_t v56 = i32(self + 0x14);
    u64(frame.sp + 0x50) = u64(self + 0xC);
    i32(frame.sp + 0x58) = v56;
    f32(frame.sp + 0x48) = 1.0f;
    Num r57 = f32(frame.sp + 0x50);
    Num r58 = f32(frame.sp + 0x54);
    Num r60 = f32(frame.sp + 0x58);
    i32(frame.sp + 0x4C) = 0;
    Num r64 = rsqrt(1.0f, r57 * r57 + r58 * r58 + r60 * r60);
    i32(frame.sp + 0x44) = 0;
    Num r65 = r60 * r64;
    Num r66 = f32(frame.sp + 0x4C);
    Num r67 = r57 * r64;
    Num r68 = f32(frame.sp + 0x44);
    Num r69 = r58 * r64;
    f32(frame.sp + 0x58) = r65;
    f32(frame.sp + 0x50) = r67;
    f32(frame.sp + 0x54) = r69;
    Num r74 = 1.0f * r65 - r66 * r69;
    Num r76 = r66 * r67 - r68 * r65;
    Num r78 = r68 * r69 - 1.0f * r67;
    Num r80 = r67 * r76 - r69 * r74;
    Num r85 = r65 * r74 - r67 * r78;
    Num r87 = r69 * r78 - r65 * r76;
    Num r91 = rsqrt(1.0f, r74 * r74 + r76 * r76 + r78 * r78);
    Num r92 = rsqrt(1.0f, r87 * r87 + r85 * r85 + r80 * r80);
    f32(frame.sp + 0x44) = r87 * r92;
    f32(frame.sp + 0x4C) = r80 * r92;
    f32(frame.sp + 0x48) = r85 * r92;
    f32(frame.sp + 0x38) = r74 * r91;
    f32(frame.sp + 0x3C) = r76 * r91;
    f32(frame.sp + 0x40) = r78 * r91;
    f32(frame.sp + 0x78) = r21 * 0.5f;
    f32(frame.sp + 0x7C) = 0.0762f;
    f32(frame.sp + 0x80) = r26;
    int32_t v99 = call(f_0012E870, 0x2251A8, 0x40, 0x408550 /* "WobbleObject" */);
    int32_t v105 = call(f_00213CA8, 0x2251B8, v99, frame.sp + 0x20, i32(b + 4));
    return ret(call(f_002110D8, 0x2251C0, v105));
}
DECOMP_PORT(00224FA8, 0)

static void decomp_002251D8(void) {
    Frame frame(0xC0);
    const int32_t b = arg(1);
    call(f_0034CB98, 0x2251F4, i32(b + 4), frame.sp);
    Num r18 = f32(frame.sp + 4) - f32(frame.sp);
    Num r23 = f32(frame.sp + 0xC) - f32(frame.sp + 8);
    Num r26 = r18 * 3.2786884f;
    f32(frame.sp + 0x6C) = 2.0f;
    Num r31 = r23 * 3.2786884f;
    Num r34 = r26 * r26;
    i32(frame.sp + 0x20) = 0x4F425354;
    i32(frame.sp + 0x24) = 0x74;
    i32(frame.sp + 0x68) = 0x6B;
    i32(frame.sp + 0x70) = 5;
    f32(frame.sp + 0x28) = 3000.0f;
    i32(frame.sp + 0x74) = 0;
    Num r50 = (r31 * r31 + r34) * 3000.0f * 0.125f;
    f32(frame.sp + 0x30) = (r34 + r34) * 3000.0f * 0.125f;
    f32(frame.sp + 0x34) = r50;
    f32(frame.sp + 0x2C) = r50;
    int32_t v52 = i32(b + 0x28);
    u64(frame.sp + 0x5C) = u64(b + 0x20);
    i32(frame.sp + 0x64) = v52;
    f32(frame.sp + 0x38) = 1.0f;
    i32(frame.sp + 0x3C) = 0;
    i32(frame.sp + 0x40) = 0;
    i32(frame.sp + 0x44) = 0;
    f32(frame.sp + 0x48) = 1.0f;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x50) = 0;
    i32(frame.sp + 0x54) = 0;
    f32(frame.sp + 0x58) = 1.0f;
    f32(frame.sp + 0x78) = r18 * 0.5f;
    f32(frame.sp + 0x7C) = r23;
    int32_t v53 = call(f_0012E870, 0x225308, 0x40, 0x408550 /* "WobbleObject" */);
    int32_t v59 = call(f_00213CA8, 0x225318, v53, frame.sp + 0x20, i32(b + 4));
    return ret(call(f_002110D8, 0x225320, v59));
}
DECOMP_PORT(002251D8, 0)
