// A track cut into boxes, to find quickly what is near a car.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DB78(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012E9B0(void);
void f_00176698(void), f_001766E8(void), f_001766F8(void), f_00176710(void), f_00178930(void), f_00178DC0(void), f_00179290(void);
void f_00179A08(void), f_001A18E8(void), f_001B3770(void), f_001BC348(void), f_001BE050(void), f_001BE0F0(void), f_001BE158(void);
void f_001BE2F8(void), f_001BE3B8(void), f_001BE598(void), f_001BE5F0(void), f_001BE878(void), f_001BEAF8(void), f_001BFC98(void);
void f_001BFCE8(void), f_001BFE08(void), f_001BFE30(void), f_001BFF18(void), f_001BFFD0(void), f_001C05F0(void), f_001C0660(void);
void f_001C0D60(void), f_001C1DF8(void), f_001C2110(void), f_002393A8(void), f_002393B8(void), f_0032EC80(void), f_00330268(void);
void f_00330390(void), f_00331DF0(void), f_00331E48(void), f_00335CF8(void), f_00335D00(void), f_00335D08(void), f_00335D10(void);
void f_003A2840(void), f_003A2F30(void), f_003A3CC8(void), f_003A5E1C(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_001BE050(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call_at(i32(i32(v7) + 8), 0x1BE080, v7, 3);
    int32_t v17 = i32(self + 0x18);
    i32(self) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x10) = 0;
    i32(self + 0xC) = 0;
    i32(self + 8) = 0;
    i32(self + 4) = 0;
    if (v17 != 0) call(f_0012DC38, 0x1BE0A8, v17);
    int32_t v21 = b & 1;
    i32(self + 0x18) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x1C) = 0;
    if (v21 == 0) return ret(v21);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001BE050, kDiffNoResult)

static void decomp_001BE0F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + 0x1C) = b;
    int32_t v17 = call(f_0012E7D0, 0x1BE128, b * 0xC, 0x3FE3A8 /* "FramePool::mFrames" */);
    i32(self + 4) = c;
    i32(self + 0x18) = v17;
    i32(self) = call(f_0032EC80, 0x1BE138, c);
    return tail(frame, f_001C0660, self);
}
DECOMP_PORT(001BE0F0, kDiffNoResult)

static void decomp_001BE158(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3;
    int32_t v4;
    int32_t v8;
    int32_t v9;
    int32_t v13;
    int32_t v15;
    int32_t v18;
    int32_t v22;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v30;
    int32_t v31;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v42;
    int32_t v51;
    int32_t v53;
    v3 = i32(self + 0x24);
    v4 = i32(self + 0x18);
    v8 = v4 + v3 * 0xC;
    v9 = i32(v8 + 4);
    if (v9 == 0) {
        v22 = i32(self + 0x20);
    } else {
        if (i32(v8 + 8) != 0) {
            v13 = i32(self + 0xC);
        } else {
            i32(self + 0x10) = i32(self + 8);
            i32(self + 0x14) = i32(self + 0xC);
            i32(self + 8) = 0;
            i32(self + 0xC) = 0;
            v9 = i32(v8 + 4);
            v13 = i32(self + 0xC);
        }
        v15 = v13 + v9;
        i32(self + 0xC) = v15;
        if (i32(self + 8) + v15 == i32(self + 0x10)) {
            v18 = i32(self + 0x14);
            i32(self + 0x14) = 0;
            i32(self + 0xC) = v15 + v18;
            i32(self + 0x10) = i32(self + 4);
        }
        i32(v8 + 8) = 0;
        i32(v8) = -1;
        i32(v8 + 4) = 0;
        v22 = i32(self + 0x20);
        if (v22 != v3) {
            v27 = i32(self + 0xC);
            goto L1BE210;
        }
        v26 = (uint32_t)(v3 + 1) >= (uint32_t)i32(self + 0x1C) ? 0 : v3 + 1;
        v22 = v26;
        i32(self + 0x20) = v26;
    }
    v27 = i32(self + 0xC);
L1BE210:
    v28 = v27;
    v30 = (uint32_t)v28 < (uint32_t)b;
    v31 = v22;
    if (v30 != 0) {
        for (;;) {
            v38 = v31 * 0xC + v4;
            v39 = i32(v38 + 4);
            v40 = v31 + 1;
            if (v39 != 0) {
                v42 = v27 + v39;
                if (i32(v38 + 8) == 0) {
                    i32(self + 0x14) = v28;
                    i32(self + 0x10) = i32(self + 8);
                    i32(self + 8) = 0;
                    i32(self + 0xC) = 0;
                    v42 = i32(v38 + 4);
                }
                i32(self + 0xC) = v42;
                if (i32(self + 8) + v42 == i32(self + 0x10)) {
                    v51 = v42 + i32(self + 0x14);
                    i32(self + 0x14) = 0;
                    i32(self + 0xC) = v51;
                    i32(self + 0x10) = i32(self + 4);
                }
                i32(v38 + 8) = 0;
                i32(v38) = -1;
                i32(v38 + 4) = 0;
                v27 = i32(self + 0xC);
                if (i32(self + 0x20) == v31) {
                    v53 = i32(self + 0x1C);
                    v40 = v31 + 1;
                    i32(self + 0x20) = (uint32_t)v40 < (uint32_t)v53 ? v40 : 0;
                    goto L1BE2D8;
                }
                v40 = v31 + 1;
            }
            v53 = i32(self + 0x1C);
L1BE2D8:
            v28 = v27;
            v30 = (uint32_t)v28 < (uint32_t)b;
            v31 = (uint32_t)v40 < (uint32_t)v53 ? v40 : 0;
            if (v30 == 0) break;
        }
    }
    return ret(v30);
}
DECOMP_PORT(001BE158, kDiffNoResult)

static void decomp_001BE2F8(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t drivers = call(f_001BC348, 0x1BE31C);
    i32(b) = 0x5000;
    i32(c) = 0x32;
    int32_t v30 = i32(b);
    int32_t v42 = 0x7E8F < (int32_t)((uint32_t)d / (uint32_t)(drivers * 0x40 + 0x4C));
    int32_t v43 = v42 == 0 ? (int32_t)((uint32_t)d / (uint32_t)(drivers * 0x40 + 0x4C)) : 0x7E90;
    return tail(frame, f_00331E48, 0x3FE428 /* "replay: Allocing %d:%2.2ds (%dK) frames and %dK data (%dK av" */, quotient(v43, 0x21C), modulo(quotient(v43, 9), 0x3C), 0, (-1 < v30 ? v30 : v30 + 0x3FF) >> 0xA, (int32_t)((uint32_t)d >> 0xA), quotient(v43, 9), v42);
}
DECOMP_PORT(001BE2F8, kDiffNoResult)

static void decomp_001BE3B8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v27;
    i32(self + 4) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x10) = 0;
    i32(self + 0xC) = 0;
    i32(self + 8) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x20) = 0;
    i32(self) = 1;
    if (call(f_00330390, 0x1BE420, b, frame.sp, 0x18) != 0) {
        if (i32(frame.sp) == 0x6630307A) {
            int32_t v35 = i32(frame.sp + 4);
            if (v35 == 1) {
                int32_t v42 = i32(frame.sp + 0x14);
                if ((uint32_t)0x10000000 >= (uint32_t)v42) {
                    call(f_001BE0F0, 0x1BE4B4, self + 4, i32(frame.sp + 0x10), v42);
                    int32_t v57 = i32(self + 4);
                    int32_t v63 = call_at(i32(i32(v57) + 0x10), 0x1BE4CC, v57, 0, i32(self + 8));
                    if (call(f_00330390, 0x1BE4E0, b, v63, i32(self + 8)) != 0) {
                        int32_t v88 = 0;
                        i32(self + 0x10) = 0;
                        int32_t i = 0;
                        i32(self + 0x24) = 0;
                        if (i32(self + 0x20) != 0) {
                            int32_t v90 = i32(self + 0x1C);
                            for (;;) {
                                int32_t v95 = i * 0xC;
                                int32_t v98 = i * 6;
                                int32_t v99 = v63 + v88;
                                ++i;
                                int32_t v101 = v95 + v90;
                                i32(v101) = v98;
                                int32_t v102 = i32(v99);
                                i32(v101 + 8) = v88 + 4;
                                i32(v101 + 4) = v102;
                                v88 = v88 + i32(v99) + 4;
                                if ((uint32_t)i >= (uint32_t)i32(self + 0x20)) break;
                            }
                        }
                        v27 = self;
                    } else {
                        call(f_00331E48, 0x1BE4F8, 0x3FE3C0 /* "FramePool::Read - Can't load data (%d K)" */, (int32_t)((uint32_t)v42 >> 0xA));
                        call(f_00331E48, 0x1BE574, 0x3FE560 /* "ReplayLoad: Failed to read frames." */);
                        v27 = self;
                    }
                } else {
                    call(f_00331E48, 0x1BE49C, 0x3FE530 /* "ReplayLoad: clearly bogus data size (%d MB)" */, (int32_t)((uint32_t)v42 >> 0x14));
                    v27 = self;
                }
            } else {
                call(f_00331E48, 0x1BE474, 0x3FE4B0 /* "ReplayLoad: Bad file version %x, expecting %x" */, v35, 1);
                v27 = self;
            }
        } else {
            call(f_00331E48, 0x1BE454, 0x3FE490 /* "ReplayLoad: Bad replay cookie" */);
            v27 = self;
        }
    } else {
        call(f_00331E48, 0x1BE434, 0x3FE470 /* "ReplayLoad: Can't read header." */);
        v27 = self;
    }
    return ret(v27);
}
DECOMP_PORT(001BE3B8, 0)

static void decomp_001BE598(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = call(f_001BE050, 0x1BE5BC, self + 4, 2);
    if ((b & 1) == 0) return ret(v11);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001BE598, kDiffNoResult)

static void decomp_001BE5F0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v21;
    i32(frame.sp) = 0x6630307A;
    i32(frame.sp + 4) = 1;
    i32(frame.sp + 0xC) = 0;
    int32_t v16 = i32(self + 0x24);
    int32_t v17 = i32(self + 0x28);
    if ((uint32_t)v16 >= (uint32_t)v17) {
        v21 = i32(self + 0x20) - v16 + v17;
    } else {
        v21 = v17 - v16;
    }
    i32(frame.sp + 0x10) = v21;
    int32_t i = 0;
    i32(frame.sp + 0x14) = 0;
    int32_t v25 = i32(self + 0x24);
    if (v21 != 0) {
        int32_t v26 = v21;
        for (;;) {
            ++i;
            i32(frame.sp + 0x14) = i32(frame.sp + 0x14) + i32(i32(self + 0x1C) + v25 * 0xC + 4) + 4;
            v25 = (uint32_t)(v25 + 1) < (uint32_t)i32(self + 0x20) ? v25 + 1 : 0;
            if ((uint32_t)i >= (uint32_t)v26) break;
        }
    }
    int32_t j = 0;
    int32_t v46 = call(f_00330268, 0x1BE6D0, b, frame.sp, 0x18);
    int32_t v50 = i32(self + 0x24);
    if (i32(frame.sp + 0x10) != 0) {
        for (;;) {
            int32_t v53 = i32(self + 0x1C);
            i32(frame.sp + 0x20) = 0;
            ++j;
            int32_t v60 = v53 + v50 * 0xC;
            i32(frame.sp + 0x20) = i32(v60 + 4);
            call(f_00330268, 0x1BE710, b, frame.sp + 0x20, 4);
            int32_t v65 = i32(self + 4);
            int32_t v71 = call_at(i32(i32(v65) + 0xC), 0x1BE728, v65, i32(v60 + 8), i32(v60 + 4));
            call(f_00330268, 0x1BE738, b, v71, i32(v60 + 4));
            v46 = (uint32_t)j < (uint32_t)i32(frame.sp + 0x10);
            v50 = (uint32_t)(v50 + 1) < (uint32_t)i32(self + 0x20) ? v50 + 1 : 0;
            if (v46 == 0) break;
        }
    }
    return ret(v46);
}
DECOMP_PORT(001BE5F0, kDiffNoResult)

static void decomp_001BE780(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_00178DC0, 0x1BE794);
    i32(self) = i32(v6);
    i8(self + 4) = u8(v6 + 4);
    Num r24 = f32(v6 + 8);
    Num r55 = bits(to_int(max(0.0f, min((f32(v6 + 0xC) - -4.0f) / 8.0f, 1.0f)) * 65535.0f + 0.5f));
    i16(self + 0xA) = to_int(max(0.0f, min((f32(v6 + 0x10) - -4.0f) / 8.0f, 1.0f)) * 65535.0f + 0.5f);
    i16(self + 6) = to_int(max(0.0f, min((r24 - -300.0f) / 600.0f, 1.0f)) * 65535.0f + 0.5f);
    i16(self + 8) = bits_of(r55);
    return ret_f(r55, 0xC);
}
DECOMP_PORT(001BE780, kDiffFloatRet)

static void decomp_001BE878(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v1 = u16(b + 0xA);
    int32_t v3 = u16(c + 0xA);
    int32_t v6 = u16(b + 6);
    int32_t v9 = u16(b + 8);
    int32_t v10 = u16(c + 6);
    int32_t v13 = u16(c + 8);
    i32(self) = i32(b);
    int32_t v57 = u8(b + 4);
    i32(self + 4) = v57;
    Num r61 = max(0.0f, min(to_float(v6) / 65535.0f, 1.0f)) * 600.0f + -300.0f;
    Num r62 = max(0.0f, min(to_float(v9) / 65535.0f, 1.0f)) * 8.0f + -4.0f;
    Num r63 = max(0.0f, min(to_float(v1) / 65535.0f, 1.0f)) * 8.0f + -4.0f;
    f32(self + 8) = r61 + (max(0.0f, min(to_float(v10) / 65535.0f, 1.0f)) * 600.0f + -300.0f - r61) * x0;
    f32(self + 0x10) = r63 + (max(0.0f, min(to_float(v3) / 65535.0f, 1.0f)) * 8.0f + -4.0f - r63) * x0;
    f32(self + 0xC) = r62 + (max(0.0f, min(to_float(v13) / 65535.0f, 1.0f)) * 8.0f + -4.0f - r62) * x0;
    return ret(v57);
}
DECOMP_PORT(001BE878, kDiffNoResult)

static void decomp_001BE9D0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v12 = call(f_00178DC0, 0x1BE9F4);
    return tail(frame, f_001BE878, v12, self, b, x0);
}
DECOMP_PORT(001BE9D0, kDiffNoResult)

static void decomp_001BEA20(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v25
    if (!(x0 < -10000.0f) && !(10000.0f < x0)) return;
    uint64_t v28 = call_wide(f_003A3CC8, 0x1BEA80, x0);
    return tail(frame, f_00331DF0, 0x3FE588 /* "Very unlikely replay data: [rpsize was %d] (%c == %f) (t == " */, b, (int8_t)self, v28, i32(kRaceTick));
}
DECOMP_PORT(001BEA20, 0)

static void decomp_001BEAC8(void) {
    Frame frame(0x10);
    call(f_00176710, 0x1BEAD8);
    return tail(frame, f_00335CF8);
}
DECOMP_PORT(001BEAC8, kDiffNoResult)

static void decomp_001BEAF8(void) {
    Frame frame(0x20);
    i32(0x4853E4) = 2;
    call(f_00335D08, 0x1BEB24);
    int32_t v15 = i32(0x3CE930);
    call(f_00176698, 0x1BEB4C, i32(i32(v15 + 0x1C) + i32(v15 + 0x24) * 0xC));
    call(f_00335D00, 0x1BEB5C);
    return tail(frame, f_00178930);
}
DECOMP_PORT(001BEAF8, kDiffNoResult)

static void decomp_001BEB70(void) {
    Frame frame(0x20);
    call(f_00335D08, 0x1BEB90);
    call(f_00176710, 0x1BEB98);
    call(f_002393B8, 0x1BEBA0);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(001BEB70, 0)

static void decomp_001BEBC0(void) {
    Frame frame(0x20);
    i32(0x4853E4) = 0;
    call(f_00335D08, 0x1BEBE8);
    call(f_001766F8, 0x1BEBF0);
    call(f_002393A8, 0x1BEBF8);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(001BEBC0, kDiffNoResult)

static void decomp_001BEC18(void) {
    Frame frame(0x30);
    i32(0x4853E4) = 1;
    call(f_00335D08, 0x1BEC48);
    int32_t v15 = i32(0x3CE930);
    int32_t v19 = call(f_001C05F0, 0x1BEC60, v15 + 4, i32(v15 + 0x28));
    call(f_00176698, 0x1BEC78, i32(i32(v15 + 0x1C) + v19 * 0xC));
    call(f_00335D00, 0x1BEC88);
    return tail(frame, f_00178930);
}
DECOMP_PORT(001BEC18, kDiffNoResult)

static void decomp_001BECA0(void) {
    Frame frame(0x60);
    const Num x0 = arg_f(0);
    int32_t v4 = 2;
    if (0.0f < x0) v4 = 1;
    i32(0x4853E4) = v4;
    int32_t v18 = to_int(x0 * 59.939995f);
    if (v18 == 0) {
        Num r22 = -1.0f;
        if (0.0f < x0) r22 = 1.0f;
        v18 = to_int(r22);
    }
    call(f_00335D08, 0x1BED3C);
    int32_t v33 = i32(0x3CE930);
    int32_t v43 = i32(i32(v33 + 0x1C) + i32(v33 + 0x24) * 0xC);
    int32_t v44 = call(f_001C05F0, 0x1BED68, v33 + 4, i32(v33 + 0x28));
    int32_t v54 = i32(kRaceTick) + v18;
    int32_t v55 = i32(i32(v33 + 0x1C) + v44 * 0xC);
    int32_t v57 = v43 < v54 ? v54 : v43;
    call(f_00176698, 0x1BED98, v57 < v55 ? v57 : v55);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(001BECA0, kDiffNoResult)

static void decomp_001BEDC8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v50;
    int32_t v58;
    call(f_00335D08, 0x1BEDFC);
    call(f_00335D00, 0x1BEE10);
    call(f_00176710, 0x1BEE18);
    int32_t v28 = i32(0x3CE930);
    i32(0x4853E4) = 0;
    if (v28 != 0) {
        call(f_001BE598, 0x1BEE30, v28, 3);
        i32(0x3CE930) = 0;
    }
    int32_t v36 = call(f_0012E870, 0x1BEE44, 0x2C, 0x3FE5D8 /* "ReplayPacketQueue(file)" */);
    int32_t v41 = call(f_001BE3B8, 0x1BEE50, v36, self);
    i32(0x3CE930) = v41;
    int32_t v46 = i32(v41 + 0x24);
    int32_t v47 = i32(v41 + 0x28);
    int32_t v49 = 0;
    if ((uint32_t)v46 >= (uint32_t)v47) {
        v50 = i32(v41 + 0x20) - v46 + v47;
    } else {
        v50 = v47 - v46;
    }
    if (v50 != 0) v49 = i32(v41) != 0;
    int32_t v54 = i32(0x3CE930);
    if (v49 == 0) {
        if (v54 == 0) {
            i32(0x3CE930) = 0;
        } else {
            call(f_001BE598, 0x1BEEBC, v54, 3, v41, v49);
            i32(0x3CE930) = 0;
        }
        v58 = i32(0x3CE930);
    } else {
        call(f_001BEAF8, 0x1BEEA4);
        v58 = i32(0x3CE930);
    }
    return ret(v58 != 0);
}
DECOMP_PORT(001BEDC8, 0)

static void decomp_001BEEE8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00335D08, 0x1BEF10);
    call(f_001BE5F0, 0x1BEF20, i32(0x3CE930), self);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(001BEEE8, kDiffNoResult)

static void decomp_001BF250(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v45;
    int32_t v8 = i32(0x3CE930);
    if (v8 != 0) {
        uint64_t v22 = call_wide(f_003A3CC8, 0x1BF2A4, Num(x0 * 59.939995f));
        uint64_t v28 = call_wide(f_003A2840, 0x1BF2B4, v22, (uint64_t)((int64_t)0xFF80 << 0x2E));
        int32_t v32 = call(f_003A2F30, 0x1BF2BC, v28);
        v45 = 0;
        if (v32 < i32(i32(v8 + 0x1C) + i32(v8 + 0x24) * 0xC)) return ret(v45);
        int32_t v48 = call(f_001C05F0, 0x1BF2EC, v8 + 4, i32(v8 + 0x28));
        int32_t v58 = i32(0x3CE930);
        if (v32 < i32(i32(v8 + 0x1C) + v48 * 0xC) && call(f_001BFFD0, 0x1BF314, v58) != 0) {
            int32_t v68 = call(f_001BFCE8, 0x1BF32C, v58, v32);
            int32_t v74 = call(f_001BFE30, 0x1BF33C, v58, v68);
            int32_t v77 = i32(v58 + 4);
            int32_t v83 = call_at(i32(i32(v77) + 0xC), 0x1BF354, v77, i32(v74 + 8), 0x2200);
            int32_t v92 = v83;
            if (call(f_001BFF18, 0x1BF364, v58, v32) == 0) {
                int32_t v95 = call(f_001BFE08, 0x1BF378, v58, v68);
                int32_t v98 = i32(v58 + 4);
                v92 = call_at(i32(i32(v98) + 0xC), 0x1BF390, v98, i32(v95 + 8), 0x2200);
            }
            f32(frame.sp) = call_f(f_001BFC98, 0x1BF3A0, v58, v32);
            call(f_001BE878, 0x1BF3C0, self, v83, v92, Num(f32(frame.sp)));
            v45 = 1;
            return ret(v45);
        }
    }
    v45 = 0;
    return ret(v45);
}
DECOMP_PORT(001BF250, 0)

static void decomp_001BF408(void) {
    const int32_t self = arg(0);
    int32_t v7;
    int32_t v4 = 0;
    int32_t v5 = 0x4855F0;
    for (;;) {
        v7 = v4 * 4;
        if (i32(v5) == self) break;
        v7 = v4 * 4 + 4;
        if (i32(v5 + 4) == self) break;
        v7 = v4 * 4 + 8;
        if (i32(v5 + 8) == self) break;
        v7 = v4 * 4 + 0xC;
        if (i32(v5 + 0xC) == self) break;
        v7 = v4 * 4 + 0x10;
        if (i32(v5 + 0x10) == self) break;
        v7 = v4 * 4 + 0x14;
        if (i32(v5 + 0x14) == self) break;
        v7 = v4 * 4 + 0x18;
        if (i32(v5 + 0x18) == self) break;
        v7 = v4 * 4 + 0x1C;
        if (i32(v5 + 0x1C) == self) break;
        v4 += 8;
        v5 += 0x20;
        if (v4 >= 0x10) return tail(f_00331DF0, 0x3FE670 /* "PhysReplayUninstallEventHandler: couldn't find handler 0x%x!" */, self, v4, v5, 0x480000);
    }
    i32(v7 + 0x4855F0) = 0;
    return ret(v7 + 0x4853E8);
}
DECOMP_PORT(001BF408, kDiffNoResult)

static void decomp_001BF4C8(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v4;
    int32_t v135;
    int32_t v140;
    int32_t v143;
    int32_t v145;
    uint64_t v147;
    int32_t v20;
    uint64_t v148;
    int32_t v22;
    uint64_t v149;
    int32_t v24;
    uint64_t v151;
    uint64_t v152;
    uint64_t v153;
    int32_t car;
    int32_t v34;
    int32_t v40;
    int32_t v44;
    int32_t v50;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t v61;
    int32_t v63;
    int32_t v64;
    int32_t v68;
    int32_t v71;
    int32_t v74;
    int32_t v76;
    int32_t v88;
    int32_t v89;
    int32_t i;
    int32_t v91;
    int32_t v98;
    int32_t v107;
    int32_t v110;
    int32_t v111;
    int32_t v112;
    int32_t v113;
    int32_t v114;
    int32_t v115;
    int32_t v116;
    int32_t v117;
    int32_t v121;
    int32_t v125;
    int32_t v127;
    v4 = i32(0x3CE930);
    i32(frame.sp + 0x18) = d;
    v20 = i32(v4 + 0x24);
    i32(frame.sp + 0x1C) = e;
    v22 = i32(v4 + 0x28);
    v24 = v22 - v20;
    if ((uint32_t)v20 >= (uint32_t)v22) v24 = i32(v4 + 0x20) - v20 + v22;
    car = call(f_00179A08, 0x1BF538, self);
    v34 = v24 * 6;
    i32(frame.sp + 0x20) = 0;
    if (car != 0) {
        if (c >= v34) {
            v56 = i32(frame.sp + 0x1C);
            v57 = i32(v56);
            if (v24 < v57) {
                i32(v56) = v24;
                v57 = v24;
            }
            v61 = i32(0x3CE930);
            i32(frame.sp + 0x20) = c - v34;
            i32(frame.sp + 0x24) = v57;
            v55 = i32(v61 + 0x24);
        } else {
            v40 = i32(0x3CE930);
            i32(frame.sp + 0x20) = 6 - modulo(b, 6);
            v44 = call(f_001BFCE8, 0x1BF570, v40, b);
            v50 = i32(0x3CE930);
            i32(frame.sp + 0x24) = quotient(c, 6);
            v55 = (uint32_t)(v44 + 1) >= (uint32_t)i32(v50 + 0x20) ? 0 : v44 + 1;
        }
        v63 = v55;
        v64 = 0;
        if (i32(frame.sp + 0x24) > 0) {
            v68 = i32(frame.sp + 0x1C);
            if (i32(i32(frame.sp + 0x1C)) <= 0) goto L1BF7D8;
            for (;;) {
                v71 = i32(0x3CE930);
                v74 = v63 * 0xC;
                v76 = i32(v71 + 4);
                if (call_at(i32(i32(v76) + 0xC), 0x1BF61C, v76, i32(i32(v71 + 0x1C) + v74 + 8), 0x2200, v71) == 0) break;
                v88 = i32(0x3CE930);
                v89 = 0;
                i = 0;
                v91 = i32(v88 + 4);
                v98 = call_at(i32(i32(v91) + 0xC), 0x1BF650, v91, i32(i32(v88 + 0x1C) + v74 + 8), 0x2200);
                i32(frame.sp + 0x10) = 0;
                call(f_00179290, 0x1BF664, frame.sp + 0x10, frame.sp + 0x14);
                v107 = i32(frame.sp + 0x10);
                v110 = i32(frame.sp + 0x14);
                if (i32(v107) != car) {
                    v111 = v63 + 1;
                    if (v110 > 0) {
                        v112 = v64 + 1;
                        v113 = 0;
                        v114 = v98 + 0xC;
                        v115 = v64 * 0x40;
                        v116 = v107;
                        for (;;) {
                            v117 = i32(v116);
                            v121 = call_at(i32(i32(v117 + 0x98) + 0x3C), 0x1BF6A4, v117);
                            v125 = i32(frame.sp + 0x10);
                            if (v121 != 0) {
                                v127 = i32(v113 + v125);
                                v89 += call_at(i32(i32(v127 + 0x98) + 0x28), 0x1BF6C4, v127, v114);
                                v114 = v98 + v89 + 0xC;
                            }
                            ++i;
                            v135 = i32(frame.sp + 0x10);
                            v113 = i * 4;
                            v140 = i32(frame.sp + 0x14);
                            if (i32(v113 + v135) == car) goto L1BF710;
                            v116 = v113 + v135;
                            if (i >= v140) {
                                v143 = i32(frame.sp + 0x18);
                                goto L1BF714;
                            }
                        }
                    }
                }
                v112 = v64 + 1;
                v114 = v98 + 0xC;
                v111 = v63 + 1;
                v115 = v64 * 0x40;
L1BF710:
                v143 = i32(frame.sp + 0x18);
L1BF714:
                v145 = v115 + v143;
                v147 = u64(v114 + 8);
                v148 = u64(v114 + 0x10);
                v149 = u64(v114 + 0x18);
                u64(v145) = u64(v114);
                u64(v145 + 8) = v147;
                u64(v145 + 0x10) = v148;
                u64(v145 + 0x18) = v149;
                v151 = u64(v114 + 0x28);
                v152 = u64(v114 + 0x30);
                v153 = u64(v114 + 0x38);
                u64(v145 + 0x20) = u64(v114 + 0x20);
                u64(v145 + 0x28) = v151;
                u64(v145 + 0x30) = v152;
                u64(v145 + 0x38) = v153;
                v64 = v112;
                v63 = (uint32_t)v111 < (uint32_t)i32(i32(0x3CE930) + 0x20) ? v111 : 0;
                if (v64 >= i32(frame.sp + 0x24) || v64 >= i32(i32(frame.sp + 0x1C))) break;
            }
        }
        v68 = i32(frame.sp + 0x1C);
L1BF7D8:
        i32(v68) = v64;
    }
    return ret(i32(frame.sp + 0x20));
}
DECOMP_PORT(001BF4C8, 0)

static void decomp_001BF810(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    if (quotient(c, 6) + 1 >= d) return ret(quotient(c, 6));
    return tail(f_001B3770, self, b + quotient(c, 6) * 0x40, b + quotient(c, 6) * 0x40 + 0x40, Num(to_float(modulo(c, 6)) * 0.16666667f + 0.008341676f));
}
DECOMP_PORT(001BF810, kDiffNoResult)

static void decomp_001BF878(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1BF88C, 0x4853D8);
    Num r10 = f32(0x3F0FF4);
    f32(0x4853CC) = r10;
    f32(0x4853D0) = r10;
    return ret_f(r10, 0x480000);
}
DECOMP_PORT(001BF878, kDiffFloatRet)

static void decomp_001BF8B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = self * 4 + 0x4853E8;
    i32(v4 + 0x208) = b;
    return ret(v4);
}
DECOMP_PORT(001BF8B0, kDiffNoResult)

static void decomp_001BF8C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BF8C8, kDiffNoResult)

static void decomp_001BF8D0(void) {
    i32(i32(0x3CE930)) = 1;
    return ret(0x3D0000);
}
DECOMP_PORT(001BF8D0, kDiffNoResult)

static void decomp_001BF8E8(void) {
    Frame frame(0x20);
    int32_t v8 = result();
    int32_t v5 = i32(0x3CE930);
    if (v5 != 0) {
        v8 = call(f_001BE598, 0x1BF90C, v5, 3);
        i32(0x3CE930) = 0;
    }
    return ret(v8);
}
DECOMP_PORT(001BF8E8, kDiffNoResult)

static void decomp_001BF920(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BF920, kDiffNoResult)

static void decomp_001BF928(void) {
    Frame frame(0x50);
    call(f_00331E48, 0x1BF94C, 0x3FE5F0 /* "replay: done creating" */);
    int32_t v15 = call(f_0012E870, 0x1BF95C, 0x2C, 0x3FE608 /* "ReplayPacketQueue::recording" */);
    i32(v15 + 4) = 0;
    i32(v15 + 0x18) = 0;
    i32(v15 + 0x14) = 0;
    i32(v15 + 0x10) = 0;
    i32(v15 + 0xC) = 0;
    i32(v15 + 8) = 0;
    i32(v15 + 0x1C) = 0;
    i32(v15 + 0x28) = 0;
    i32(v15 + 0x24) = 0;
    i32(v15 + 0x20) = 0;
    call(f_001BE2F8, 0x1BF9A0, kKeep, frame.sp, frame.sp + 4, 0x100000);
    int32_t v30 = call(f_001BE0F0, 0x1BF9B0, v15 + 4, i32(frame.sp + 4), i32(frame.sp));
    i32(0x3CE930) = v15;
    i32(v15) = 0;
    return ret(v30);
}
DECOMP_PORT(001BF928, kDiffNoResult)

static void decomp_001BF9D0(void) {
    Frame frame(0x20);
    call(f_003A5FD0, 0x1BF9F4, 0x4855F0, 0, 0x40);
    i32(0x4855EC) = 0;
    i32(0x4855E8) = 0;
    i32(0x4853E4) = 3;
    i32(0x3CE930) = 0;
    i32(0x4853E0) = 0;
    return ret(3);
}
DECOMP_PORT(001BF9D0, kDiffNoResult)

static void decomp_001BFA40(void) {
    Frame frame(0x30);
    int32_t v5 = i32(0x3CE930);
    int32_t v9 = i32(kRaceTick);
    int32_t v12 = call(f_001C05F0, 0x1BFA70, v5 + 4, i32(v5 + 0x28));
    return ret(v9 >= i32(i32(v5 + 0x1C) + v12 * 0xC));
}
DECOMP_PORT(001BFA40, 0)

static void decomp_001BFAA0(void) {
    Frame frame(0x10);
    return ret(call(f_001766E8, 0x1BFAB0));
}
DECOMP_PORT(001BFAA0, 0)

static void decomp_001BFAC0(void) {
    return ret((uint32_t)(i32(0x4853E4) - 1) < (uint32_t)2);
}
DECOMP_PORT(001BFAC0, 0)

static void decomp_001BFAD8(void) {
    Frame frame(0x20);
    int32_t v9;
    int32_t v20;
    int32_t v3 = i32(0x3CE930);
    int32_t i = 0;
    if (i32(v3 + 0x20) == 0) {
        v9 = i32(v3 + 4);
        v20 = i32(v9);
    } else {
        v9 = i32(v3 + 4);
        int32_t v11 = i32(v3 + 0x1C);
        for (;;) {
            int32_t v16 = i * 0xC;
            ++i;
            int32_t v17 = v16 + v11;
            i32(v17) = -1;
            i32(v17 + 8) = 0;
            i32(v17 + 4) = 0;
            if ((uint32_t)i >= (uint32_t)i32(v3 + 0x20)) {
                v20 = i32(v9);
                break;
            }
        }
    }
    int32_t v21 = i32(v3 + 8);
    int32_t v22 = i32(v20 + 0x18);
    i32(v3 + 0x14) = v21;
    i32(v3 + 0x28) = 0;
    i32(v3 + 0xC) = 0;
    i32(v3 + 0x10) = v21;
    i32(v3 + 0x18) = 0;
    i32(v3 + 0x24) = 0;
    int32_t v24 = call_at(v22, 0x1BFB74, v9, v22, v3 + 4);
    i32(0x4853E0) = 0;
    return ret(v24);
}
DECOMP_PORT(001BFAD8, 0)

static void decomp_001BFB88(void) {
    Frame frame(0x20);
    int32_t v16;
    int32_t v4 = i32(0x3CE930);
    if (v4 != 0) {
        int32_t v7 = i32(v4 + 4);
        v16 = 0;
        if (call_at(i32(i32(v7) + 0x1C), 0x1BFBB8, v7) == 1) return ret(v16);
    }
    v16 = 1;
    return ret(v16);
}
DECOMP_PORT(001BFB88, 0)

static void decomp_001BFBE0(void) {
    Frame frame(0x20);
    int32_t v7;
    int32_t v14;
    int32_t v16;
    int32_t v17;
    int32_t v19;
    int32_t v20;
    int32_t v24;
    int32_t v28;
    v7 = call(f_00335D10, 0x1BFBFC);
    v14 = i32(0x3CE930);
    i32(0x3CE92C) = v7;
    i32(0x4853E0) = 1;
    i32(0x4853E4) = 0;
    if (v14 != 0) {
        v16 = i32(v14 + 0x24);
        v17 = i32(v14 + 0x28);
        v19 = 0;
        if ((uint32_t)v16 >= (uint32_t)v17) {
            v20 = i32(v14 + 0x20) - v16 + v17;
        } else {
            v20 = v17 - v16;
        }
        if (v20 != 0) v19 = i32(v14) != 0;
        v24 = i32(0x3CE930);
        if (v19 == 0) goto L1BFC70;
        call(f_001BEAF8, 0x1BFC6C);
    }
    v24 = i32(0x3CE930);
L1BFC70:
    v28 = i32(v24 + 4);
    return ret(call_at(i32(i32(v28) + 0x1C), 0x1BFC84, v28));
}
DECOMP_PORT(001BFBE0, kDiffNoResult)

static void decomp_001BFC98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13 = i32(i32(self + 0x1C) + i32(self + 0x24) * 0xC);
    return ret_f(to_float(modulo(b - v13, 6)) * 0.16666667f, modulo(b - v13, 6));
}
DECOMP_PORT(001BFC98, kDiffFloatRet | kDiffNoResult)

static void decomp_001BFCE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v34;
    int32_t v3;
    int32_t v10;
    int32_t v19;
    int32_t v20;
    int32_t v22;
    int32_t v23;
    int32_t v28;
    v3 = i32(self + 0x24);
    v10 = v3;
    v19 = quotient(b - i32(i32(self + 0x1C) + v3 * 0xC), 6) - 1;
    v20 = ~v19;
    if (v19 != -1) {
        v22 = v20 & 3;
        v23 = i32(self + 0x20);
        if (v22 == 0) {
L1BFD88:
            for (;;) {
                v19 -= 4;
                v34 = ((uint32_t)(((uint32_t)(((uint32_t)(v10 + 1) < (uint32_t)v23 ? v10 + 1 : 0) + 1) < (uint32_t)v23 ? ((uint32_t)(v10 + 1) < (uint32_t)v23 ? v10 + 1 : 0) + 1 : 0) + 1) < (uint32_t)v23 ? ((uint32_t)(((uint32_t)(v10 + 1) < (uint32_t)v23 ? v10 + 1 : 0) + 1) < (uint32_t)v23 ? ((uint32_t)(v10 + 1) < (uint32_t)v23 ? v10 + 1 : 0) + 1 : 0) + 1 : 0) + 1;
                break;
            }
        } else {
            if (v22 < 3) {
                v28 = v10 + 1;
                if (v22 < 2) {
                    --v19;
                    v10 = (uint32_t)v28 < (uint32_t)v23 ? v28 : 0;
                }
                --v19;
                v10 = (uint32_t)(v10 + 1) < (uint32_t)v23 ? v10 + 1 : 0;
            }
            v34 = v10 + 1;
            --v19;
        }
        v10 = (uint32_t)v34 < (uint32_t)v23 ? v34 : 0;
        if (v19 != -1) goto L1BFD88;
    }
    return ret(v10);
}
DECOMP_PORT(001BFCE8, 0)

static void decomp_001BFDD8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3;
    if (b == 0) {
        v3 = i32(self + 0x20) - 1;
    } else {
        v3 = b - 1;
    }
    return ret(i32(self + 0x1C) + v3 * 0xC);
}
DECOMP_PORT(001BFDD8, 0)

static void decomp_001BFE08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 0x1C) + ((uint32_t)(b + 1) >= (uint32_t)i32(self + 0x20) ? 0 : b + 1) * 0xC);
}
DECOMP_PORT(001BFE08, 0)

static void decomp_001BFE30(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 0x1C) + b * 0xC);
}
DECOMP_PORT(001BFE30, 0)

static void decomp_001BFE48(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = i32(self + 4);
    int32_t v12 = i32(v10);
    return ret(call_at(i32(v12 + 0xC), 0x1BFE7C, v10, i32(i32(self + 0x1C) + b * 0xC + 8), 0x2200, v10, v12));
}
DECOMP_PORT(001BFE48, 0)

static void decomp_001BFE88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret((uint32_t)(b + 1) >= (uint32_t)i32(self + 0x20) ? 0 : b + 1);
}
DECOMP_PORT(001BFE88, 0)

static void decomp_001BFEA0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_001C05F0, 0x1BFEB4, self + 4, i32(self + 0x28)));
}
DECOMP_PORT(001BFEA0, 0)

static void decomp_001BFEC0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x24));
}
DECOMP_PORT(001BFEC0, 0)

static void decomp_001BFEC8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_001BFCE8, 0x1BFED8, self, b));
}
DECOMP_PORT(001BFEC8, 0)

static void decomp_001BFEE8(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0x24);
    int32_t v3 = i32(self + 0x28);
    if ((uint32_t)v2 >= (uint32_t)v3) return ret(i32(self + 0x20) - v2 + v3);
    return ret(v3 - v2);
}
DECOMP_PORT(001BFEE8, 0)

static void decomp_001BFF18(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = call(f_001C05F0, 0x1BFF3C, self + 4, i32(self + 0x28));
    return ret(b >= i32(i32(self + 0x1C) + v11 * 0xC));
}
DECOMP_PORT(001BFF18, 0)

static void decomp_001BFF70(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = call(f_001C05F0, 0x1BFF8C, self + 4, i32(self + 0x28));
    return ret(i32(i32(self + 0x1C) + v8 * 0xC));
}
DECOMP_PORT(001BFF70, 0)

static void decomp_001BFFB0(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 0x1C) + i32(self + 0x24) * 0xC));
}
DECOMP_PORT(001BFFB0, 0)

static void decomp_001BFFD0(void) {
    const int32_t self = arg(0);
    int32_t v6;
    int32_t v2 = i32(self + 0x24);
    int32_t v3 = i32(self + 0x28);
    int32_t v5 = 0;
    if ((uint32_t)v2 >= (uint32_t)v3) {
        v6 = i32(self + 0x20) - v2 + v3;
    } else {
        v6 = v3 - v2;
    }
    if (v6 != 0) v5 = i32(self) != 0;
    return ret(v5);
}
DECOMP_PORT(001BFFD0, 0)

static void decomp_001C0018(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = call(f_001BFCE8, 0x1C0030, self, b);
    int32_t v14 = call(f_001BFE30, 0x1C0040, self, v8);
    int32_t v17 = i32(self + 4);
    call_at(i32(i32(v17) + 0x14), 0x1C0058, v17, i32(v14 + 8));
    int32_t v27 = call(f_001BFE08, 0x1C0064, self, v8);
    int32_t v30 = i32(self + 4);
    return ret(call_at(i32(i32(v30) + 0x14), 0x1C007C, v30, i32(v27 + 8)));
}
DECOMP_PORT(001C0018, 0)

static void decomp_001C0090(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v49;
    int32_t v23;
    if (call(f_001BFFD0, 0x1C00C8, self) != 0) {
        int32_t v25 = call(f_001BFCE8, 0x1C00E0, self, e);
        int32_t v31 = call(f_001BFE30, 0x1C00F0, self, v25);
        int32_t v34 = i32(self + 4);
        i32(b) = call_at(i32(i32(v34) + 0xC), 0x1C0108, v34, i32(v31 + 8), 0x2200);
        if (call(f_001BFF18, 0x1C0118, self, e) == 0) {
            int32_t v51 = call(f_001BFE08, 0x1C0130, self, v25);
            int32_t v54 = i32(self + 4);
            v49 = call_at(i32(i32(v54) + 0xC), 0x1C0148, v54, i32(v51 + 8), 0x2200);
        } else {
            v49 = i32(b);
        }
        i32(c) = v49;
        f32(d) = call_f(f_001BFC98, 0x1C0158, self, e);
        v23 = 1;
    } else {
        v23 = 0;
    }
    return ret(v23);
}
DECOMP_PORT(001C0090, 0)

static void decomp_001C0188(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    call(f_001BE158, 0x1C01CC, self + 4, c);
    int32_t v24 = i32(self + 0x28);
    int32_t v33 = i32(self + 0x1C);
    i32(self + 0x28) = (uint32_t)(v24 + 1) >= (uint32_t)i32(self + 0x20) ? 0 : v24 + 1;
    int32_t v35 = v24 * 0xC + v33;
    i32(v35) = -1;
    i32(v35 + 4) = c;
    int32_t v36 = i32(self + 0x10);
    int32_t v38 = 0;
    if ((uint32_t)v36 < (uint32_t)c) {
        call(f_00331DF0, 0x1C0234, 0x3FE3F0 /* "Invalid call to takeSpace" */, -1, v33);
        v33 = i32(self + 0x1C);
    } else {
        v38 = i32(self + 0xC);
        i32(self + 0x10) = v36 - c;
        i32(self + 0xC) = v38 + c;
    }
    int32_t v47 = i32(self + 4);
    int32_t v52 = i32(v47);
    int32_t v53 = v24 * 0xC + v33;
    i32(v53) = d;
    i32(v53 + 8) = v38;
    int32_t v57 = call_at(i32(v52 + 0x10), 0x1C0264, v47, v38, i32(v53 + 4));
    call(f_003A5E1C, 0x1C0274, v57, b, i32(v53 + 4));
    int32_t v66 = i32(self + 4);
    return ret(call_at(i32(i32(v66) + 0x14), 0x1C0288, v66, i32(v53 + 8)));
}
DECOMP_PORT(001C0188, 0)

static void decomp_001C02B0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = call(f_001C05F0, 0x1C02D4, self + 4, i32(self + 0x28));
    int32_t v16 = call(f_001BFE30, 0x1C02E0, self, v11);
    int32_t v19 = i32(v16);
    int32_t v20 = 0;
    if (v19 < 0 || b - v19 >= 6) v20 = 1;
    return ret(v20);
}
DECOMP_PORT(001C02B0, 0)

static void decomp_001C0318(void) {
    const int32_t self = arg(0);
    i32(self) = 1;
    return ret(1);
}
DECOMP_PORT(001C0318, 0)

static void decomp_001C0328(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    i32(self + 4) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x10) = 0;
    i32(self + 0xC) = 0;
    i32(self + 8) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x20) = 0;
    call(f_001BE2F8, 0x1C0378, kKeep, frame.sp, frame.sp + 4, 0x100000);
    call(f_001BE0F0, 0x1C0388, self + 4, i32(frame.sp + 4), i32(frame.sp));
    i32(self) = 0;
    return ret(self);
}
DECOMP_PORT(001C0328, 0)

static void decomp_001C03A8(void) {
    return ret(0x100000);
}
DECOMP_PORT(001C03A8, 0)

static void decomp_001C03B0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_001BE158, 0x1C03D4, self, b);
    int32_t v14 = i32(self + 0x24);
    int32_t v23 = i32(self + 0x18);
    i32(self + 0x24) = (uint32_t)(v14 + 1) >= (uint32_t)i32(self + 0x1C) ? 0 : v14 + 1;
    int32_t v25 = v14 * 0xC + v23;
    i32(v25) = -1;
    i32(v25 + 4) = b;
    int32_t v26 = i32(self + 0xC);
    int32_t v28 = 0;
    if ((uint32_t)v26 < (uint32_t)b) {
        call(f_00331DF0, 0x1C043C, 0x3FE3F0 /* "Invalid call to takeSpace" */, -1, v23);
        v23 = i32(self + 0x18);
    } else {
        v28 = i32(self + 8);
        i32(self + 0xC) = v26 - b;
        i32(self + 8) = v28 + b;
    }
    int32_t v44 = v14 * 0xC + v23;
    i32(v44 + 8) = v28;
    return ret(v44);
}
DECOMP_PORT(001C03B0, 0)

static void decomp_001C0470(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = i32(self + 0xC);
    int32_t v8 = 0;
    if ((uint32_t)v5 < (uint32_t)b) {
        call(f_00331DF0, 0x1C04B0, 0x3FE3F0 /* "Invalid call to takeSpace" */, b);
    } else {
        v8 = i32(self + 8);
        i32(self + 0xC) = v5 - b;
        i32(self + 8) = v8 + b;
    }
    return ret(v8);
}
DECOMP_PORT(001C0470, 0)

static void decomp_001C04C8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x1C);
    int32_t i = 0;
    int32_t v3 = 0;
    if (v1 != 0) {
        int32_t v4 = i32(self + 0x18);
        for (;;) {
            int32_t v9 = i * 0xC;
            ++i;
            v3 = -1 >= i32(v9 + v4) ? v3 + 1 : v3;
            if ((uint32_t)i >= (uint32_t)v1) break;
        }
    }
    return ret(v3);
}
DECOMP_PORT(001C04C8, 0)

static void decomp_001C0518(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13;
    int32_t v6 = b * 0xC;
    int32_t v8 = i32(self + 0x18) + v6;
    int32_t v9 = i32(v8 + 4);
    if (v9 != 0) {
        if (i32(v8 + 8) != 0) {
            v13 = i32(self + 0xC);
        } else {
            i32(self + 0x10) = i32(self + 8);
            i32(self + 0x14) = i32(self + 0xC);
            i32(self + 8) = 0;
            i32(self + 0xC) = 0;
            v9 = i32(v8 + 4);
            v13 = i32(self + 0xC);
        }
        int32_t v15 = v13 + v9;
        i32(self + 0xC) = v15;
        if (i32(self + 8) + v15 == i32(self + 0x10)) {
            int32_t v18 = i32(self + 0x14);
            i32(self + 0x14) = 0;
            i32(self + 0xC) = v15 + v18;
            i32(self + 0x10) = i32(self + 4);
        }
        i32(v8 + 8) = 0;
        i32(v8) = -1;
        i32(v8 + 4) = 0;
        int32_t v22 = i32(self + 0x20);
        v6 = v22 + 1;
        if (v22 == b) {
            v6 = (uint32_t)v6 >= (uint32_t)i32(self + 0x1C) ? 0 : v6;
            i32(self + 0x20) = v6;
        }
    }
    return ret(v6);
}
DECOMP_PORT(001C0518, 0)

static void decomp_001C05C8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x20);
    int32_t v2 = i32(self + 0x24);
    if ((uint32_t)v1 >= (uint32_t)v2) return ret(i32(self + 0x1C) - v1 + v2);
    return ret(v2 - v1);
}
DECOMP_PORT(001C05C8, 0)

static void decomp_001C05F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b == 0) return ret(i32(self + 0x1C) - 1);
    return ret(b - 1);
}
DECOMP_PORT(001C05F0, 0)

static void decomp_001C0608(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret((uint32_t)(b + 1) >= (uint32_t)i32(self + 0x1C) ? 0 : b + 1);
}
DECOMP_PORT(001C0608, 0)

static void decomp_001C0620(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_001C05F0, 0x1C0630, self, i32(self + 0x24)));
}
DECOMP_PORT(001C0620, 0)

static void decomp_001C0640(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x20));
}
DECOMP_PORT(001C0640, 0)

static void decomp_001C0648(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 0x18) + b * 0xC);
}
DECOMP_PORT(001C0648, 0)

static void decomp_001C0660(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v17;
    int32_t i = 0;
    if (i32(self + 0x1C) == 0) {
        v8 = i32(self);
        v17 = i32(v8);
    } else {
        int32_t v7 = i32(self + 0x18);
        v8 = i32(self);
        for (;;) {
            int32_t v13 = i * 0xC;
            ++i;
            int32_t v14 = v13 + v7;
            i32(v14) = -1;
            i32(v14 + 8) = 0;
            i32(v14 + 4) = 0;
            if ((uint32_t)i >= (uint32_t)i32(self + 0x1C)) {
                v17 = i32(v8);
                break;
            }
        }
    }
    int32_t v18 = i32(self + 4);
    int32_t v19 = i32(v17 + 0x18);
    i32(self + 0x10) = v18;
    i32(self + 0x24) = 0;
    i32(self + 8) = 0;
    i32(self + 0xC) = v18;
    i32(self + 0x14) = 0;
    i32(self + 0x20) = 0;
    return ret(call_at(v19, 0x1C06E8, v8, v19, self));
}
DECOMP_PORT(001C0660, kDiffNoResult)

static void decomp_001C06F8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v39;
    call(f_001BE0F0, 0x1C0720, self, b, c);
    int32_t v17 = i32(self);
    int32_t v23 = call_at(i32(i32(v17) + 0x10), 0x1C0738, v17, 0, i32(self + 4));
    if (call(f_00330390, 0x1C074C, d, v23, i32(self + 4)) != 0) {
        int32_t v41 = 0;
        i32(self + 0xC) = 0;
        int32_t i = 0;
        i32(self + 0x20) = 0;
        if (i32(self + 0x1C) != 0) {
            int32_t v43 = i32(self + 0x18);
            for (;;) {
                int32_t v48 = i * 0xC;
                int32_t v51 = i * 6;
                int32_t v52 = v23 + v41;
                ++i;
                int32_t v54 = v48 + v43;
                i32(v54) = v51;
                int32_t v55 = i32(v52);
                i32(v54 + 8) = v41 + 4;
                i32(v54 + 4) = v55;
                v41 = v41 + i32(v52) + 4;
                if ((uint32_t)i >= (uint32_t)i32(self + 0x1C)) break;
            }
        }
        v39 = 1;
    } else {
        call(f_00331E48, 0x1C0764, 0x3FE3C0 /* "FramePool::Read - Can't load data (%d K)" */, (int32_t)((uint32_t)c >> 0xA));
        v39 = 0;
    }
    return ret(v39);
}
DECOMP_PORT(001C06F8, 0)

static void decomp_001C07F0(void) {
    const int32_t self = arg(0);
    i32(self) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x10) = 0;
    i32(self + 0xC) = 0;
    i32(self + 8) = 0;
    i32(self + 4) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x1C) = 0;
    return ret(self);
}
DECOMP_PORT(001C07F0, 0)

static void decomp_001C0820(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_0012DB78, 0x1C0840, i32(self + 0x7004));
    i32(self + 0x7004) = 0;
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001C0820, kDiffNoResult)

static void decomp_001C0878(void) {
    Frame frame(0x3E0);
    const int32_t self = arg(0);
    int32_t v261;
    int32_t v22;
    int32_t v24;
    int32_t v122;
    i32(self + 0x1F6C4) = 0;
    int32_t v19 = i32(self + 0x7000);
    int32_t v20 = v19;
    int32_t v21 = 0;
    if (v20 <= 0) {
        v22 = frame.sp + 0x10;
        v24 = self + 0x700C;
        v122 = i32(self + 0x7008);
    } else {
        v22 = frame.sp + 0x10;
        v24 = self + 0x700C;
        int32_t v25 = v21 + 1;
        for (;;) {
            int32_t v27 = v25;
            if (v25 < v20) {
                int32_t v35 = v21 * 0x1C + self;
                Num r37 = f32(v35 + 4);
                int32_t v39 = v25 * 0x1C + self + 0x10;
                for (;;) {
                    Num r40 = f32(v39 - 0xC);
                    Num r41 = r37 - r40;
                    f32(frame.sp) = r41;
                    Num r44 = f32(v35 + 8) - f32(v39 - 8);
                    f32(frame.sp + 4) = r44;
                    Num r47 = f32(v35 + 0xC) - f32(v39 - 4);
                    f32(frame.sp + 8) = r47;
                    if (r41 * r41 + r44 * r44 + r47 * r47 < 0.010000001f) {
                        int32_t v53 = i32(v39 - 0x10);
                        int32_t v54 = i32(i32(v35) + 0x3C);
                        i32(v54 + 0x30) = i32(v54 + 0x30) | 1;
                        int32_t v57 = i32(v53 + 0x3C);
                        i32(v57 + 0x30) = i32(v57 + 0x30) | 1;
                    }
                    Num r60 = f32(v39);
                    Num r61 = r37 - r60;
                    f32(frame.sp) = r61;
                    Num r64 = f32(v35 + 8) - f32(v39 + 4);
                    f32(frame.sp + 4) = r64;
                    Num r67 = f32(v35 + 0xC) - f32(v39 + 8);
                    f32(frame.sp + 8) = r67;
                    if (r61 * r61 + r64 * r64 + r67 * r67 < 0.010000001f) {
                        int32_t v73 = i32(v39 - 0x10);
                        int32_t v74 = i32(i32(v35) + 0x3C);
                        i32(v74 + 0x30) = i32(v74 + 0x30) | 1;
                        int32_t v77 = i32(v73 + 0x3C);
                        i32(v77 + 0x30) = i32(v77 + 0x30) | 2;
                    }
                    Num r80 = f32(v35 + 0x10);
                    Num r82 = r80 - r40;
                    f32(frame.sp) = r82;
                    Num r85 = f32(v35 + 0x14) - f32(v39 - 8);
                    f32(frame.sp + 4) = r85;
                    Num r88 = f32(v35 + 0x18) - f32(v39 - 4);
                    f32(frame.sp + 8) = r88;
                    if (r82 * r82 + r85 * r85 + r88 * r88 < 0.010000001f) {
                        int32_t v94 = i32(v39 - 0x10);
                        int32_t v95 = i32(i32(v35) + 0x3C);
                        i32(v95 + 0x30) = i32(v95 + 0x30) | 2;
                        int32_t v98 = i32(v94 + 0x3C);
                        i32(v98 + 0x30) = i32(v98 + 0x30) | 1;
                    }
                    Num r101 = r80 - r60;
                    f32(frame.sp) = r101;
                    Num r104 = f32(v35 + 0x14) - f32(v39 + 4);
                    f32(frame.sp + 4) = r104;
                    Num r107 = f32(v35 + 0x18) - f32(v39 + 8);
                    f32(frame.sp + 8) = r107;
                    if (r101 * r101 + r104 * r104 + r107 * r107 < 0.010000001f) {
                        int32_t v113 = i32(v39 - 0x10);
                        int32_t v114 = i32(i32(v35) + 0x3C);
                        i32(v114 + 0x30) = i32(v114 + 0x30) | 2;
                        int32_t v117 = i32(v113 + 0x3C);
                        i32(v117 + 0x30) = i32(v117 + 0x30) | 2;
                    }
                    v19 = i32(self + 0x7000);
                    ++v27;
                    v39 += 0x1C;
                    if (v27 >= v19) break;
                }
            }
            v21 = v25;
            v20 = v19;
            v25 = v21 + 1;
            if (v21 >= v20) {
                v122 = i32(self + 0x7008);
                break;
            }
        }
    }
    int32_t i = 0;
    i32(frame.sp + 0x330) = 0;
    i32(frame.sp + 0x334) = 0;
    if (v122 > 0) {
        for (;;) {
            int32_t v129 = i * 0x108;
            int32_t v132 = i32(v129 + i32(self + 0x7004) + 0x3C);
            call_at(i32(i32(v132 + 0x1C) + 0x28), 0x1C0B3C, v132, frame.sp, frame.sp + 0x340);
            Num r142 = f32(frame.sp + 8);
            Num r144 = f32(frame.sp + 0x340);
            Num r146 = f32(frame.sp + 0x348);
            f32(self + 0x1F6B4) = f32(frame.sp) - 4.0f;
            f32(self + 0x1F6BC) = r142 - 4.0f;
            f32(self + 0x1F6B8) = r144 + 4.0f;
            f32(self + 0x1F6C0) = r146 + 4.0f;
            call(f_001C0D60, 0x1C0BBC, self, i32(self + 0x7004) + v129, i, v22, 0, Num(-4000000.0f), Num(-4000000.0f), Num(4000000.0f), Num(4000000.0f));
            ++i;
            if (i >= i32(self + 0x7008)) break;
        }
    }
    call(f_001C1DF8, 0x1C0BE4, self, v22, 0, 0);
    call(f_001C2110, 0x1C0BF4, v22, 2);
    int32_t j = 0;
    int32_t v202 = i32(self + 0x7008) * 0x108 + i32(self + 0x1F6B0) * 8 + i32(self + 0xBE2C) * 2 + 0x14;
    int32_t v204 = call(f_0012E9B0, 0x1C0C3C, 0x3FE758 /* "SolBuilder::StaticObjectList" */, v202);
    int32_t v208 = i32(self + 0x7008);
    i32(v204 + 8) = v204 + 0x14;
    i32(v204) = v208;
    int32_t v212 = i32(self + 0x7004);
    i32(v204 + 4) = i32(self + 0xBE2C);
    int32_t v218 = i32(self + 0x7008) * 0x108;
    i32(v204 + 0x10) = v204 + v202 - i32(self + 0x1F6B0) * 8;
    i32(v204 + 0xC) = v204 + v218 + 0x14;
    call(f_003A5E1C, 0x1C0C8C, v204 + 0x14, v212, v218);
    int32_t v226 = i32(self + 0x7008);
    call(f_003A5E1C, 0x1C0CAC, v204 + v226 * 0x108 + 0x14, v24, i32(self + 0xBE2C) * 2);
    call(f_003A5E1C, 0x1C0CCC, v204 + (v226 * 0x108 + i32(self + 0xBE2C) * 2) + 0x14, self + 0xBE30, i32(self + 0x1F6B0) * 8);
    if (i32(v204) > 0) {
        int32_t v251 = 0;
        for (;;) {
            int32_t v253 = v251 + i32(v204 + 8);
            int32_t v254 = i32(v253 + 0x38);
            if (v254 == 0) {
                i32(v253 + 0x34) = 0x3E8;
                i32(v253 + 0x38) = 0;
                i32(v253 + 0x3C) = 0;
                i32(v253 + 0x30) = -1;
                v261 = i32(v204);
            } else {
                call(f_001A18E8, 0x1C0D00, v253, v254, i32(v253 + 0x30), i32(v253 + 0x34), 0);
                v261 = i32(v204);
            }
            ++j;
            v251 += 0x108;
            if (j >= v261) break;
        }
    }
    return ret(v204);
}
DECOMP_PORT(001C0878, 0)

static void decomp_001C0D60(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    int32_t v128;
    int32_t v131;
    Num r25;
    Num r26;
    int32_t v159;
    int32_t v166;
    int32_t v45;
    int32_t v49;
    int32_t v173;
    int32_t v174;
    int32_t v80;
    Num r81;
    int32_t v82;
    int32_t v83;
    int32_t v84;
    Num r96;
    int32_t v97;
    int32_t v99;
    int32_t v113;
    int32_t v117;
    int32_t v118;
    int32_t v122;
    int32_t v126;
    int32_t v127;
    r25 = (x0 + x2) * 0.5f;
    r26 = (x1 + x3) * 0.5f;
    v45 = 0;
    call(f_003A5FD0, 0x1C0DF4, frame.sp, 0, 0x10);
    v49 = -1;
    f32(frame.sp) = x0;
    f32(frame.sp + 4) = x1;
    f32(frame.sp + 8) = r25;
    f32(frame.sp + 0xC) = r26;
    call(f_003A5FD0, 0x1C0E18, frame.sp + 0x10, 0, 0x10);
    f32(frame.sp + 0x14) = x1;
    f32(frame.sp + 0x10) = r25;
    f32(frame.sp + 0x18) = x2;
    f32(frame.sp + 0x1C) = r26;
    call(f_003A5FD0, 0x1C0E38, frame.sp + 0x20, 0, 0x10);
    f32(frame.sp + 0x20) = x0;
    f32(frame.sp + 0x24) = r26;
    f32(frame.sp + 0x28) = r25;
    f32(frame.sp + 0x2C) = x3;
    call(f_003A5FD0, 0x1C0E58, frame.sp + 0x30, 0, 0x10);
    f32(frame.sp + 0x30) = r25;
    f32(frame.sp + 0x34) = r26;
    f32(frame.sp + 0x3C) = x3;
    f32(frame.sp + 0x38) = x2;
    call(f_003A5FD0, 0x1C0E7C, frame.sp + 0x40, 0, 0x10);
    v80 = 0;
    r81 = f32(self + 0x1F6B4);
    v82 = frame.sp + 0x40;
    v83 = frame.sp;
    v84 = frame.sp + 8;
    for (;;) {
        if (!(r81 < f32(v84))) {
            r96 = f32(v84 + 0x10);
        } else if (!(f32(v83) < f32(self + 0x1F6B8))) {
            r96 = f32(v84 + 0x10);
        } else if (!(f32(self + 0x1F6BC) < f32(v83 + 0xC))) {
            r96 = f32(v84 + 0x10);
        } else if (!(f32(v83 + 4) < f32(self + 0x1F6C0))) {
            r96 = f32(v84 + 0x10);
        } else {
            i32(v82) = 1;
            ++v45;
            v49 = v80;
            r96 = f32(v84 + 0x10);
        }
        v97 = v83 + 0x10;
        v99 = v80 + 1;
        if (r81 < r96) {
            if (!(f32(v83 + 0x10) < f32(self + 0x1F6B8))) {
                v80 += 2;
                goto L1C0F80;
            }
            if (!(f32(self + 0x1F6BC) < f32(v97 + 0xC))) {
                v80 += 2;
                goto L1C0F80;
            }
            if (!(f32(v97 + 4) < f32(self + 0x1F6C0))) {
                v80 += 2;
                goto L1C0F80;
            }
            i32(v82 + 4) = 1;
            v49 = v99;
            ++v45;
        }
        v80 += 2;
L1C0F80:
        v82 += 8;
        v83 += 0x20;
        v84 += 0x20;
        if (v80 >= 4) {
            if (v45 != 0) {
                if (v45 != 1) {
                    if (!(x2 - x0 < 50.0f)) {
                        if (i32(d + 0x324) != 0) {
                            v174 = i32(frame.sp + 0x40);
                        } else {
                            v166 = call(f_0012E7D0, 0x1C10DC, 0xCB0, 0x3FE720 /* "QuadTree::children" */);
                            i32(v166) = 4;
                            i32(v166 + 0x330) = 0;
                            i32(v166 + 0x334) = 0;
                            i32(v166 + 0x65C) = 0;
                            i32(v166 + 0x658) = 0;
                            i32(v166 + 0x984) = 0;
                            i32(v166 + 0x980) = 0;
                            v173 = setup_fix(v166 + 0x988);
                            i32(v173 + 0x324) = 0;
                            i32(v173 + 0x320) = 0;
                            i32(d + 0x324) = v166 + 0x10;
                            v174 = i32(frame.sp + 0x40);
                        }
                        if (v174 != 0) call(f_001C0D60, 0x1C114C, self, b, c, i32(d + 0x324), e + 1, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0xC)));
                        if (i32(frame.sp + 0x44) != 0) call(f_001C0D60, 0x1C1184, self, b, c, i32(d + 0x324) + 0x328, e + 1, Num(f32(frame.sp + 0x10)), Num(f32(frame.sp + 0x14)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                        if (i32(frame.sp + 0x48) != 0) call(f_001C0D60, 0x1C11BC, self, b, c, i32(d + 0x324) + 0x650, e + 1, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x2C)));
                        v113 = i32(frame.sp + 0x4C);
                        if (v113 != 0) v113 = call(f_001C0D60, 0x1C11F4, self, b, c, setup_fix(i32(d + 0x324) + 0x978), e + 1, Num(f32(frame.sp + 0x30)), Num(f32(frame.sp + 0x34)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                    } else {
                        i32(d + i32(d + 0x320) * 4 + 0x190) = c;
                        v159 = i32(d + 0x320);
                        v113 = d + v159 * 4;
                        i32(v113) = b;
                        i32(d + 0x320) = v159 + 1;
                    }
                } else {
                    v117 = i32(d + 0x324);
                    v118 = e + 1;
                    if (v117 != 0) {
                        v126 = frame.sp + 0xC;
                        v127 = frame.sp + 4;
                        v128 = v49 * 0x10;
                    } else {
                        v122 = call(f_0012E7D0, 0x1C0FD4, 0xCB0, 0x3FE720 /* "QuadTree::children" */);
                        v118 = e + 1;
                        i32(v122) = 4;
                        v126 = frame.sp + 0xC;
                        v117 = v122 + 0x10;
                        v127 = frame.sp + 4;
                        v128 = v49 * 0x10;
                        i32(v117 + 0x320) = 0;
                        i32(v117 + 0x324) = 0;
                        i32(v122 + 0x65C) = 0;
                        i32(v122 + 0x658) = 0;
                        i32(v122 + 0x984) = 0;
                        i32(v122 + 0x980) = 0;
                        v131 = setup_fix(v122 + 0x988);
                        i32(v131 + 0x324) = 0;
                        i32(v131 + 0x320) = 0;
                        i32(d + 0x324) = v117;
                    }
                    v113 = call(f_001C0D60, 0x1C1074, self, b, c, v49 * 0x328 + v117, v118, Num(f32(frame.sp + v128)), Num(f32(v127 + v128)), Num(f32(frame.sp + v128 + 8)), Num(f32(v126 + v128)));
                }
            } else {
                v113 = call(f_00331DF0, 0x1C0FA8, 0x3FE778 /* "add_object(QuadTree): Object not in any square" */, v99, v80, v84, v82, 1);
            }
            return ret(v113);
        }
    }
}
DECOMP_PORT(001C0D60, kDiffNoResult)
