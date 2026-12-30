// Chain-link fences.
// Files: fencepol.tex.
// Memory it takes, bytes: "chainlink" 5376.
// State: 0x4AF170, 0x3DC198, 0x4AF160.
// Called by: effects.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC38(void), f_0012E7D0(void), f_0021CAF8(void), f_0021CD90(void), f_0034DB70(void), f_0034F888(void);
void f_0034F8D0(void), f_00351320(void), f_00355290(void);
}

using namespace decomp_lang;

// FencesBegin
static void decomp_0032BEC0(void) {
    Frame frame(0x20);
    int32_t v9 = call(f_0012E7D0, 0x32BEE4, 0x1500, 0x423FA0 /* "chainlink" */);
    int32_t v16 = 0x3E;
    int32_t v18 = 5;
    for (;;) {
        v18 -= 2;
        int32_t v25 = v16;
        if (v18 != -1) {
            for (;;) {
                v18 -= 4;
                if (v18 == -1) {
                    v25 = v16;
                    break;
                }
            }
        }
        if (v25 == -1) {
            i32(0x4AF170) = v9;
            i32(0x3DC198) = call(f_00355290, 0x32BF6C, 0x423FB0 /* "fencepol.tex" */, 0);
            return tail(frame, f_0021CD90, 0x32C240, 8);
        }
        v16 = v25 - 1;
        v18 = 5;
    }
}
DECOMP_PORT(0032BEC0, kDiffNoResult)

// FencesDraw
static void decomp_0032BF90(void) {
    Frame frame(0x210);
    int32_t v79;
    int32_t v39;
    call(f_0034F8D0, 0x32BFBC, i32(0x3DC198));
    int32_t v16 = 0;
    for (;;) {
        int32_t v22 = i32(0x4AF170) + v16 * 0x54;
        int32_t v23 = i32(v22 + 8);
        int32_t v25 = v16 + 1;
        if (v23 < 2) {
            v16 = v25;
        } else {
            int32_t v26 = i32(v22);
            int32_t i = 0;
            Num r35 = to_float(v26) * 0.25f;
            if (v23 <= 0) {
                v39 = frame.sp + 0x180;
                v79 = v23 - 1;
            } else {
                v25 = v16 + 1;
                v39 = frame.sp + 0x180;
                for (;;) {
                    int32_t v55 = i * 0xC + v22;
                    int32_t v56 = frame.sp + i * 0x40;
                    int32_t v60 = i32(v55 + 0x14);
                    u64(v56) = u64(v55 + 0xC);
                    i32(v56 + 8) = v60;
                    f32(v56 + 0x1C) = r35;
                    i32(v56 + 0x10) = -1;
                    f32(v56 + 0x18) = to_float(i) * 0.2f * (to_float(v26 * 6) + 1.0f);
                    u64(v56 + 0x20) = u64(v56);
                    u64(v56 + 0x28) = u64(v56 + 8);
                    u64(v56 + 0x30) = u64(v56 + 0x10);
                    u64(v56 + 0x38) = u64(v56 + 0x18);
                    f32(v56 + 0x3C) = r35 + 0.25f;
                    f32(v56 + 0x24) = f32(v56 + 0x24) + 0.15f;
                    if (i > 0) {
                        int32_t v73 = i * 2 - 2;
                        int32_t v76 = i * 0xC + v39 - 0xC;
                        i16(v76 + 0xA) = v73 + 3;
                        i16(v76 + 6) = v73 + 1;
                        i16(v76 + 8) = v73 + 2;
                        i16(v76) = v73;
                        i16(v76 + 2) = v73 + 2;
                        i16(v76 + 4) = v73 + 1;
                    }
                    v23 = i32(v22 + 8);
                    ++i;
                    if (i >= v23) {
                        v79 = v23 - 1;
                        break;
                    }
                }
            }
            call(f_0034DB70, 0x32C168, frame.sp, kKeep, v39, v79 * 6);
            v16 = v25;
        }
        if (v16 >= 0x40) return ret(call(f_0034F888, 0x32C188));
    }
}
DECOMP_PORT(0032BF90, kDiffNoResult)

// FencesStaticInit
static void decomp_0032C1A8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x32C1BC, 0x4AF168);
    i32(0x4AF160) = (int32_t)0xFFFF0000u;
    return ret((int32_t)0xFFFF0000u);
}
DECOMP_PORT(0032C1A8, 0)

// FencesNothing
static void decomp_0032C1D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0032C1D8, kDiffNoResult)

// FencesEnd
static void decomp_0032C1E0(void) {
    Frame frame(0x30);
    call(f_0021CAF8, 0x32C204, 0x32C240);
    call(f_00351320, 0x32C20C, i32(0x3DC198));
    int32_t v16 = -2;
    int32_t v17 = i32(0x4AF170);
    i32(0x3DC198) = -2;
    if (v17 != 0) v16 = call(f_0012DC38, 0x32C224, v17);
    i32(0x4AF170) = 0;
    return ret(v16);
}
DECOMP_PORT(0032C1E0, kDiffNoResult)

// FenceOnBreak
static void decomp_0032C240(void) {
    const int32_t self = arg(0);
    int32_t v4;
    int32_t v1 = self;
    if (i32(v1) == 1) {
        v4 = 0x3F - i32(v1 + 4);
    } else {
        v4 = i32(v1 + 4);
    }
    int32_t v13 = v4 * 0x54 + i32(0x4AF170);
    int32_t v17 = v1 + 0x40;
    if (((v1 | v13) & 7) == 0) {
        for (;;) {
            uint64_t v23 = u64(v1 + 8);
            uint64_t v24 = u64(v1 + 0x10);
            uint64_t v25 = u64(v1 + 0x18);
            u64(v13) = u64(v1);
            u64(v13 + 8) = v23;
            u64(v13 + 0x10) = v24;
            u64(v13 + 0x18) = v25;
            v1 += 0x20;
            v13 += 0x20;
            if (v1 == v17) break;
        }
    } else {
        for (;;) {
            uint64_t v19 = u64(v1 + 8);
            uint64_t v20 = u64(v1 + 0x10);
            uint64_t v21 = u64(v1 + 0x18);
            u64(v13) = u64(v1);
            u64(v13 + 8) = v19;
            u64(v13 + 0x10) = v20;
            u64(v13 + 0x18) = v21;
            v1 += 0x20;
            v13 += 0x20;
            if (v1 == v17) break;
        }
    }
    uint64_t v27 = u64(v1 + 8);
    int32_t v28 = i32(v1 + 0x10);
    u64(v13) = u64(v1);
    u64(v13 + 8) = v27;
    i32(v13 + 0x10) = v28;
    return ret(0x54);
}
DECOMP_PORT(0032C240, 0)
