// Static objects of a track, sorted for a quick search.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012E9B0(void), f_0019E368(void), f_0019F860(void), f_001A03A0(void), f_001A0500(void), f_001A0518(void);
void f_001A06D0(void), f_001A0798(void), f_001A15F0(void), f_001A18E8(void), f_001A1A68(void), f_001C1520(void), f_001C1DF8(void);
void f_00331DF0(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_001C1240(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    call(f_001C1520, 0x1C1264, self, b, x0, x1, x2);
    int32_t v17 = i32(self + 0x7000);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    f32(frame.sp + 8) = x2;
    f32(frame.sp + 0x18) = -x2;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x14) = 0;
    if (v17 * 0x1C + self + 4 != frame.sp) {
        Num r47 = f32(frame.sp);
        Num r51 = f32(frame.sp);
        f32(v17 * 0x1C + self + 4) = r47 * f32(b) + r47 * f32(b + 0xC) + x2 * f32(b + 0x18);
        f32(v17 * 0x1C + self + 8) = r51 * f32(b + 4) + f32(frame.sp + 4) * f32(b + 0x10) + f32(frame.sp + 8) * f32(b + 0x1C);
        f32(v17 * 0x1C + self + 0xC) = f32(frame.sp) * f32(b + 8) + f32(frame.sp + 4) * f32(b + 0x14) + f32(frame.sp + 8) * f32(b + 0x20);
    } else {
        Num r27 = f32(frame.sp);
        Num r32 = f32(b + 4);
        Num r33 = f32(b + 0x1C);
        Num r34 = f32(b + 0x10);
        Num r38 = f32(b + 8);
        Num r39 = f32(b + 0x14);
        Num r40 = f32(b + 0x20);
        f32(frame.sp) = r27 * f32(b) + r27 * f32(b + 0xC) + x2 * f32(b + 0x18);
        f32(frame.sp + 4) = r27 * r32 + r27 * r34 + x2 * r33;
        f32(frame.sp + 8) = r27 * r38 + r27 * r39 + x2 * r40;
    }
    f32(v17 * 0x1C + self + 4) = f32(v17 * 0x1C + self + 4) + f32(b + 0x24);
    f32(v17 * 0x1C + self + 8) = f32(v17 * 0x1C + self + 8) + f32(b + 0x28);
    f32(v17 * 0x1C + self + 0xC) = f32(v17 * 0x1C + self + 0xC) + f32(b + 0x2C);
    if (v17 * 0x1C + self + 0x10 != frame.sp + 0x10) {
        Num r116 = f32(frame.sp + 0x10);
        f32(v17 * 0x1C + self + 0x10) = f32(frame.sp + 0x10) * f32(b) + f32(frame.sp + 0x14) * f32(b + 0xC) + f32(frame.sp + 0x18) * f32(b + 0x18);
        f32(v17 * 0x1C + self + 0x14) = r116 * f32(b + 4) + f32(frame.sp + 0x14) * f32(b + 0x10) + f32(frame.sp + 0x18) * f32(b + 0x1C);
        f32(v17 * 0x1C + self + 0x18) = f32(frame.sp + 0x10) * f32(b + 8) + f32(frame.sp + 0x14) * f32(b + 0x14) + f32(frame.sp + 0x18) * f32(b + 0x20);
    } else {
        Num r86 = f32(frame.sp + 0x10);
        Num r87 = f32(frame.sp + 0x14);
        Num r88 = f32(frame.sp + 0x18);
        Num r95 = f32(b + 4);
        Num r96 = f32(b + 0x1C);
        Num r97 = f32(b + 0x10);
        Num r101 = f32(b + 8);
        Num r102 = f32(b + 0x14);
        Num r103 = f32(b + 0x20);
        f32(frame.sp + 0x10) = r86 * f32(b) + r87 * f32(b + 0xC) + r88 * f32(b + 0x18);
        f32(v17 * 0x1C + self + 0x14) = r86 * r95 + r87 * r97 + r88 * r96;
        f32(v17 * 0x1C + self + 0x18) = r86 * r101 + r87 * r102 + r88 * r103;
    }
    Num r138 = f32(v17 * 0x1C + self + 0x14);
    int32_t v143 = i32(self + 0x7008);
    Num r144 = f32(v17 * 0x1C + self + 0x18);
    int32_t v149 = i32(self + 0x7004);
    f32(v17 * 0x1C + self + 0x10) = f32(v17 * 0x1C + self + 0x10) + f32(b + 0x24);
    int32_t v150 = self + v17 * 0x1C;
    i32(self + 0x7000) = v17 + 1;
    int32_t v157 = v149 + v143 * 0x108 - 0x108;
    f32(v17 * 0x1C + self + 0x14) = r138 + f32(b + 0x28);
    Num r161 = f32(b + 0x2C);
    i32(v157 + 0x34) = 0x6E;
    i32(v150) = v157;
    f32(v17 * 0x1C + self + 0x18) = r144 + r161;
    i32(v150 + 8) = 0;
    i32(v150 + 0x14) = 0;
    return ret_f(r161, v150);
}
DECOMP_PORT(001C1240, kDiffFloatRet | kDiffNoResult)

static void decomp_001C1520(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v17 = i32(self + 0x7008);
    if (v17 >= 0x400) {
        call(f_00331DF0, 0x1C1570, 0x3FE7A8 /* "Too many static objects (more than %d)!" */, 0x400, x0, x1, x2);
        v17 = i32(self + 0x7008);
    }
    int32_t v37 = i32(self + 0x7004) + v17 * 0x108;
    uint64_t v39 = u64(b + 8);
    uint64_t v40 = u64(b + 0x10);
    uint64_t v41 = u64(b + 0x18);
    u64(v37) = u64(b);
    u64(v37 + 8) = v39;
    u64(v37 + 0x10) = v40;
    u64(v37 + 0x18) = v41;
    uint64_t v43 = u64(b + 0x28);
    u64(v37 + 0x20) = u64(b + 0x20);
    u64(v37 + 0x28) = v43;
    i32(v37 + 0x30) = -1;
    i32(v37 + 0x38) = 0x424F5820;
    i32(v37 + 0x34) = 0x64;
    i32(v37 + 0x3C) = v37 + 0x40;
    call(f_001A06D0, 0x1C1618, v37 + 0x40, v37);
    int32_t v50 = i32(v37 + 0x3C);
    call_at(i32(i32(v50 + 0x1C) + 0x2C), 0x1C162C, v50, i32(v37 + 0x34));
    int32_t v58 = i32(v37 + 0x3C);
    call_at(i32(i32(v58 + 0x1C) + 0xC), 0x1C1640, v58);
    int32_t v65 = i32(v37 + 0x3C);
    f32(v65 + 0x20) = x0;
    f32(v65 + 0x24) = x1;
    f32(v65 + 0x28) = x2;
    i32(v65 + 0x30) = 0;
    f32(v65 + 8) = 50000.0f;
    f32(v65 + 0xC) = 0.2f;
    Num r75 = call_f(f_001A1A68, 0x1C167C, v65);
    int32_t v76 = i32(self + 0x7008);
    f32(v65 + 0x2C) = r75;
    i32(self + 0x7008) = v76 + 1;
    return ret(v76 + 1);
}
DECOMP_PORT(001C1520, kDiffNoResult)

static void decomp_001C16B0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v11 = i32(self + 0x7008);
    if (v11 >= 0x400) {
        call(f_00331DF0, 0x1C16F0, 0x3FE7A8 /* "Too many static objects (more than %d)!" */, 0x400, x0);
        v11 = i32(self + 0x7008);
    }
    int32_t v31 = i32(self + 0x7004) + v11 * 0x108;
    uint64_t v33 = u64(b + 8);
    uint64_t v34 = u64(b + 0x10);
    uint64_t v35 = u64(b + 0x18);
    u64(v31) = u64(b);
    u64(v31 + 8) = v33;
    u64(v31 + 0x10) = v34;
    u64(v31 + 0x18) = v35;
    uint64_t v37 = u64(b + 0x28);
    u64(v31 + 0x20) = u64(b + 0x20);
    u64(v31 + 0x28) = v37;
    i32(v31 + 0x30) = -1;
    i32(v31 + 0x38) = 0x53504852;
    i32(v31 + 0x34) = 0x64;
    i32(v31 + 0x3C) = v31 + 0x40;
    call(f_001A15F0, 0x1C1798, v31 + 0x40, v31);
    int32_t v44 = i32(v31 + 0x3C);
    call_at(i32(i32(v44 + 0x1C) + 0x2C), 0x1C17AC, v44, i32(v31 + 0x34));
    int32_t v52 = i32(v31 + 0x3C);
    call_at(i32(i32(v52 + 0x1C) + 0xC), 0x1C17C0, v52);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    int32_t v62 = i32(v31 + 0x3C);
    f32(v62 + 0x20) = x0;
    f32(v62 + 8) = 50000.0f;
    f32(v62 + 0xC) = 0.2f;
    int32_t v67 = i32(frame.sp + 8);
    u64(v62 + 0x24) = u64(frame.sp);
    i32(v62 + 0x2C) = v67;
    int32_t v69 = i32(self + 0x7008);
    i32(self + 0x7008) = v69 + 1;
    return ret_f(0.2f, v69 + 1);
}
DECOMP_PORT(001C16B0, kDiffFloatRet)

static void decomp_001C1838(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v14 = i32(self + 0x7008);
    if (v14 >= 0x400) {
        call(f_00331DF0, 0x1C1880, 0x3FE7A8 /* "Too many static objects (more than %d)!" */, 0x400, x0, x1);
        v14 = i32(self + 0x7008);
    }
    int32_t v34 = i32(self + 0x7004) + v14 * 0x108;
    uint64_t v36 = u64(b + 8);
    uint64_t v37 = u64(b + 0x10);
    uint64_t v38 = u64(b + 0x18);
    u64(v34) = u64(b);
    u64(v34 + 8) = v36;
    u64(v34 + 0x10) = v37;
    u64(v34 + 0x18) = v38;
    uint64_t v40 = u64(b + 0x28);
    u64(v34 + 0x20) = u64(b + 0x20);
    u64(v34 + 0x28) = v40;
    i32(v34 + 0x30) = -1;
    i32(v34 + 0x38) = 0x54554245;
    i32(v34 + 0x34) = 0x64;
    i32(v34 + 0x3C) = v34 + 0x40;
    call(f_0019E368, 0x1C1928, v34 + 0x40, v34);
    int32_t v47 = i32(v34 + 0x3C);
    call_at(i32(i32(v47 + 0x1C) + 0x2C), 0x1C193C, v47, i32(v34 + 0x34));
    int32_t v55 = i32(v34 + 0x3C);
    call_at(i32(i32(v55 + 0x1C) + 0xC), 0x1C1950, v55);
    call(f_001A0798, 0x1C1978, i32(v34 + 0x3C), Num(50000.0f), Num(0.2f), x0, x1);
    int32_t v74 = i32(self + 0x7008);
    i32(self + 0x7008) = v74 + 1;
    return ret(v74 + 1);
}
DECOMP_PORT(001C1838, 0)

static void decomp_001C19A8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v17 = i32(self + 0x7008);
    if (v17 >= 0x400) {
        call(f_00331DF0, 0x1C19F8, 0x3FE7A8 /* "Too many static objects (more than %d)!" */, 0x400, x0, x1);
        v17 = i32(self + 0x7008);
    }
    int32_t v36 = i32(self + 0x7004) + v17 * 0x108;
    uint64_t v38 = u64(b + 8);
    uint64_t v39 = u64(b + 0x10);
    uint64_t v40 = u64(b + 0x18);
    u64(v36) = u64(b);
    u64(v36 + 8) = v38;
    u64(v36 + 0x10) = v39;
    u64(v36 + 0x18) = v40;
    uint64_t v42 = u64(b + 0x28);
    u64(v36 + 0x20) = u64(b + 0x20);
    u64(v36 + 0x28) = v42;
    i32(v36 + 0x30) = d;
    i32(v36 + 0x38) = 0x54554245;
    i32(v36 + 0x34) = 0x64;
    i32(v36 + 0x3C) = v36 + 0x40;
    call(f_0019E368, 0x1C1A9C, v36 + 0x40, v36);
    int32_t v49 = i32(v36 + 0x3C);
    call_at(i32(i32(v49 + 0x1C) + 0x2C), 0x1C1AB0, v49, i32(v36 + 0x34));
    int32_t v57 = i32(v36 + 0x3C);
    call_at(i32(i32(v57 + 0x1C) + 0xC), 0x1C1AC4, v57);
    call(f_001A0798, 0x1C1AEC, i32(v36 + 0x3C), Num(50000.0f), Num(0.2f), x0, x1);
    int32_t v76 = i32(self + 0x7008);
    i32(self + 0x7008) = v76 + 1;
    return ret(v76 + 1);
}
DECOMP_PORT(001C19A8, 0)

static void decomp_001C1B20(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11 = i32(self + 0x7008);
    if (v11 >= 0x400) {
        call(f_00331DF0, 0x1C1B60, 0x3FE7A8 /* "Too many static objects (more than %d)!" */, 0x400, c);
        v11 = i32(self + 0x7008);
    }
    i32(self + 0x7008) = v11 + 1;
    int32_t v32 = i32(self + 0x7004) + v11 * 0x108;
    uint64_t v34 = u64(b + 8);
    uint64_t v35 = u64(b + 0x10);
    uint64_t v36 = u64(b + 0x18);
    u64(v32) = u64(b);
    u64(v32 + 8) = v34;
    u64(v32 + 0x10) = v35;
    u64(v32 + 0x18) = v36;
    uint64_t v38 = u64(b + 0x28);
    u64(v32 + 0x20) = u64(b + 0x20);
    u64(v32 + 0x28) = v38;
    i32(v32 + 0x30) = -1;
    i32(v32 + 0x38) = 0x504F4C59;
    i32(v32 + 0x34) = 5;
    i32(v32 + 0x3C) = v32 + 0x40;
    call(f_001A03A0, 0x1C1C10, v32 + 0x40, v32);
    int32_t v45 = i32(v32 + 0x3C);
    call_at(i32(i32(v45 + 0x1C) + 0x2C), 0x1C1C24, v45, i32(v32 + 0x34));
    int32_t v53 = i32(v32 + 0x3C);
    call_at(i32(i32(v53 + 0x1C) + 0xC), 0x1C1C38, v53);
    return tail(frame, f_0019F860, i32(v32 + 0x3C), c);
}
DECOMP_PORT(001C1B20, kDiffNoResult)

static void decomp_001C1C60(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v14 = i32(self + 0x7008);
    if (v14 >= 0x400) {
        call(f_00331DF0, 0x1C1CA8, 0x3FE7A8 /* "Too many static objects (more than %d)!" */, 0x400, x0, x1);
        v14 = i32(self + 0x7008);
    }
    i32(self + 0x7008) = v14 + 1;
    int32_t v35 = i32(self + 0x7004) + v14 * 0x108;
    uint64_t v37 = u64(b + 8);
    uint64_t v38 = u64(b + 0x10);
    uint64_t v39 = u64(b + 0x18);
    u64(v35) = u64(b);
    u64(v35 + 8) = v37;
    u64(v35 + 0x10) = v38;
    u64(v35 + 0x18) = v39;
    uint64_t v41 = u64(b + 0x28);
    u64(v35 + 0x20) = u64(b + 0x20);
    u64(v35 + 0x28) = v41;
    i32(v35 + 0x30) = -1;
    i32(v35 + 0x38) = 0x52494E47;
    i32(v35 + 0x34) = 0x64;
    i32(v35 + 0x3C) = v35 + 0x40;
    call(f_001A0518, 0x1C1D58, v35 + 0x40, v35);
    int32_t v48 = i32(v35 + 0x3C);
    call_at(i32(i32(v48 + 0x1C) + 0x2C), 0x1C1D6C, v48, i32(v35 + 0x34));
    int32_t v56 = i32(v35 + 0x3C);
    call_at(i32(i32(v56 + 0x1C) + 0xC), 0x1C1D80, v56);
    return tail(frame, f_001A0500, i32(v35 + 0x3C), Num(50000.0f), Num(1.0f), x0, x1);
}
DECOMP_PORT(001C1C60, kDiffNoResult)

static void decomp_001C1DC0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1C1DD4, 0x485638);
    Num r10 = f32(0x3F0FF4);
    f32(0x485630) = r10;
    f32(0x485634) = r10;
    return ret_f(r10, 0x480000);
}
DECOMP_PORT(001C1DC0, kDiffFloatRet)

static void decomp_001C1DF8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    if (d >= i32(self + 0x1F6B0)) i32(self + 0x1F6B0) = d + 1;
    int32_t v25 = self + d * 8 + 0xBE30;
    int32_t v26 = i32(b + 0x324);
    i16(v25) = u16(self + 0x1F6C4);
    int32_t v27 = u16(self + 0x1F6C4);
    int32_t v28 = u16(b + 0x320);
    i16(v25 + 6) = 0;
    i16(v25 + 2) = v27 + v28;
    if (v26 == 0) {
        i16(v25 + 4) = 0;
    } else {
        i16(v25 + 4) = u16(self + 0x1F6B0);
    }
    int32_t v31 = i32(b + 0x320);
    int32_t i = 0;
    if (v31 > 0) {
        for (;;) {
            int32_t v36 = i * 4;
            int32_t v39 = i32(self + 0xBE2C);
            ++i;
            i16(self + v39 * 2 + 0x700C) = u16(b + v36 + 0x190);
            i32(self + 0xBE2C) = v39 + 1;
            v31 = i32(b + 0x320);
            if (i >= v31) {
                v26 = i32(b + 0x324);
                break;
            }
        }
    }
    int32_t v46 = 0x18000;
    i32(self + 0x1F6C4) = i32(self + 0x1F6C4) + v31;
    if (v26 != 0) {
        int32_t v52 = u16(v25 + 4);
        int32_t j = 0;
        i32(self + 0x1F6B0) = i32(self + 0x1F6B0) + 4;
        for (;;) {
            int32_t v56 = v52;
            int32_t v59 = j * 0x328;
            ++j;
            ++v52;
            call(f_001C1DF8, 0x1C1F3C, self, v59 + v26, c + 1, v56);
            v46 = j < 4;
            if (v46 == 0) break;
            v26 = i32(b + 0x324);
        }
    }
    return ret(v46);
}
DECOMP_PORT(001C1DF8, kDiffNoResult)

static void decomp_001C1F68(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v42;
    int32_t v52;
    int32_t v62;
    i32(self + 0x1F6B0) = 0;
    i32(self + 0xBE2C) = 0;
    i32(self + 0x7008) = 0;
    i32(self + 0x7000) = 0;
    int32_t v21 = 0;
    int32_t v22 = call(f_0012E9B0, 0x1C1FCC, 0x3FE738 /* "SolBuilder::StaticObject[]" */, 0x42000);
    int32_t v25 = 0x3FF;
    i32(self + 0x7004) = v22;
    call(f_003A5FD0, 0x1C1FE8, v22, 0, 0x42000);
    int32_t v33 = i32(self + 0x7004);
    for (;;) {
        int32_t v34 = v21 + v33;
        int32_t v35 = i32(v34 + 0x38);
        if (v35 == 0) {
            i32(v34 + 0x34) = 0x3E8;
            i32(v34 + 0x38) = 0;
            i32(v34 + 0x3C) = 0;
            i32(v34 + 0x30) = -1;
            v42 = i32(self + 0x7004);
        } else {
            call(f_001A18E8, 0x1C200C, v34, v35, i32(v34 + 0x30), i32(v34 + 0x34), 0);
            v42 = i32(self + 0x7004);
        }
        int32_t v44 = v21 + v42 + 0x108;
        int32_t v45 = i32(v44 + 0x38);
        if (v45 == 0) {
            i32(v44 + 0x34) = 0x3E8;
            i32(v44 + 0x38) = 0;
            i32(v44 + 0x3C) = 0;
            i32(v44 + 0x30) = -1;
            v52 = i32(self + 0x7004);
        } else {
            call(f_001A18E8, 0x1C2048, v44, v45, i32(v44 + 0x30), i32(v44 + 0x34), 0);
            v52 = i32(self + 0x7004);
        }
        int32_t v54 = v21 + v52 + 0x210;
        int32_t v55 = i32(v54 + 0x38);
        if (v55 == 0) {
            i32(v54 + 0x34) = 0x3E8;
            i32(v54 + 0x38) = 0;
            i32(v54 + 0x3C) = 0;
            i32(v54 + 0x30) = -1;
            v62 = i32(self + 0x7004);
        } else {
            call(f_001A18E8, 0x1C2084, v54, v55, i32(v54 + 0x30), i32(v54 + 0x34), 0);
            v62 = i32(self + 0x7004);
        }
        int32_t v64 = v21 + v62 + 0x318;
        int32_t v65 = i32(v64 + 0x38);
        if (v65 == 0) {
            i32(v64 + 0x34) = 0x3E8;
            i32(v64 + 0x38) = 0;
            i32(v64 + 0x3C) = 0;
            i32(v64 + 0x30) = -1;
            v21 += 0x420;
        } else {
            call(f_001A18E8, 0x1C20C0, v64, v65, i32(v64 + 0x30), i32(v64 + 0x34), 0);
            v21 += 0x420;
        }
        v25 -= 4;
        if (v25 < 0) return ret(self);
        v33 = i32(self + 0x7004);
    }
}
DECOMP_PORT(001C1F68, 0)
