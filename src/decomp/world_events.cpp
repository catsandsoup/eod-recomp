// Who is told when something happens in the world of a race.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_00331DF0(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_0021CAE0(void) {
    return tail(f_003A5FD0, 0x496288, 0, 0xA0);
}
DECOMP_PORT(0021CAE0, kDiffNoResult)

static void decomp_0021CAF8(void) {
    const int32_t self = arg(0);
    int32_t v5;
    int32_t v14;
    int32_t v3 = 0;
    int32_t v4 = 0;
    for (;;) {
        v5 = v4 + 0x496288;
        int32_t v7 = v5;
        if (i32(v5) == self) break;
        v5 += 4;
        if (i32(v5) == self) {
            i32(v5) = 0;
            return ret(v5);
        }
        v5 = v7 + 8;
        if (i32(v7 + 8) == self) break;
        v5 = v7 + 0xC;
        if (i32(v7 + 0xC) == self) break;
        v5 = v4 + 0x496298;
        v14 = v5;
        if (i32(v5) == self) break;
        v5 += 4;
        if (i32(v5) == self) {
            i32(v5) = 0;
            return ret(v5);
        }
        v5 = v14 + 8;
        if (i32(v14 + 8) == self) break;
        v5 = v14 + 0xC;
        if (i32(v14 + 0xC) == self) break;
        v3 += 2;
        v4 += 0x20;
        if (v3 >= 0xA) return tail(f_00331DF0, 0x407598 /* "EventUnInstallHandler: Can't find handler!" */, v14, v4, v3, 0x496288, 0);
    }
    i32(v5) = 0;
    return ret(v5);
}
DECOMP_PORT(0021CAF8, kDiffNoResult)

static void decomp_0021CBC0(void) {
    Frame frame(0x470);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v20;
    uint64_t v30;
    uint64_t v31;
    uint64_t v32;
    uint64_t v33;
    int32_t v34;
    int32_t v11 = i32(self);
    int32_t v12 = 0;
    if (v11 > 0) {
        v11 = self + v12 + 4;
        for (;;) {
            int32_t v17 = -1;
            v18 = 0;
            int32_t v19 = i8(v11) * 0x10;
            v20 = 0;
            for (;;) {
                int32_t v24 = v18 + 1;
                if (i32(v20 + v19 + 0x496288) != 0) {
                    int32_t v25 = self + v12;
                    int32_t v26 = v25 + 5;
                    int32_t v28 = frame.sp;
                    if ((v26 & 7) == 0) {
                        v24 = v18 + 1;
                        for (;;) {
                            v30 = u64(v26);
                            v31 = u64(v26 + 8);
                            v32 = u64(v26 + 0x10);
                            v33 = u64(v26 + 0x18);
                            u64(v28) = v30;
                            u64(v28 + 8) = v31;
                            u64(v28 + 0x10) = v32;
                            u64(v28 + 0x18) = v33;
                            v26 += 0x20;
                            v28 += 0x20;
                            if (v26 == v25 + 0x405) {
                                v34 = v20 + v19;
                                break;
                            }
                        }
                    } else {
                        v24 = v18 + 1;
                        for (;;) {
                            v30 = u64(v26);
                            v31 = u64(v26 + 8);
                            v32 = u64(v26 + 0x10);
                            v33 = u64(v26 + 0x18);
                            u64(v28) = v30;
                            u64(v28 + 8) = v31;
                            u64(v28 + 0x10) = v32;
                            u64(v28 + 0x18) = v33;
                            v26 += 0x20;
                            v28 += 0x20;
                            if (v26 == v25 + 0x405) {
                                v34 = v20 + v19;
                                break;
                            }
                        }
                    }
                    v17 = call_at(i32(v34 + 0x496288), 0x21CCF4, frame.sp, v30, v31, v20, v32, v33);
                }
                v18 = v24;
                v20 = v18 * 4;
                if ((uint32_t)v18 >= (uint32_t)4) {
                    int32_t v45 = v12 + 1;
                    if (v17 == -1) {
                        v11 = call(f_00331DF0, 0x21CD28, 0x4075C8 /* "world/event.cpp: No handler for evt type %d" */, u8(self + v12 + 4), v18, v20);
                        return ret(v11);
                    }
                    v12 = v45 + v17;
                    v11 = self + v12 + 4;
                    if (v12 < i32(self)) break;
                    return ret(v11);
                }
            }
        }
    }
    return ret(v11);
}
DECOMP_PORT(0021CBC0, kDiffNoResult)

static void decomp_0021CD68(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x21CD7C, 0x496280));
}
DECOMP_PORT(0021CD68, 0)

static void decomp_0021CD88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0021CD88, kDiffNoResult)

static void decomp_0021CD90(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13;
    int32_t v4 = (b & 0xFF) * 0x10;
    int32_t v8 = i32(v4 + 0x496288);
    if (v8 == 0) {
        i32(v4 + 0x496288) = self;
        return ret(v8);
    }
    int32_t i = 1;
    for (;;) {
        v13 = i * 4;
        if ((uint32_t)i >= (uint32_t)4) break;
        v13 = v13 + v4 + 0x496288;
        ++i;
        if (i32(v13) == 0) {
            i32(v13) = self;
            break;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0021CD90, kDiffNoResult)

static void decomp_0021F140(void) {
    Frame frame(0x20);
    int32_t v6 = i32(0x3D1DFC);
    if (v6 == 2) {
        int32_t v10 = i32(0x496468);
        i32(0x3D1DFC) = 1;
        v6 = call_at(v10, 0x21F17C, 0x496368, v10);
        i32(0x3D1DFC) = 0;
    }
    return ret(v6);
}
DECOMP_PORT(0021F140, kDiffNoResult)
