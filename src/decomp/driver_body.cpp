// Joints, loose particles and poses: hoods, doors and the body of a driver.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012E7D0(void), f_0012E870(void), f_0012FBC0(void), f_0012FBE0(void), f_0012FCF0(void), f_001326F8(void);
void f_001E2A18(void), f_001E30E0(void), f_00205BD8(void), f_00205EE8(void), f_002066D8(void), f_00331E48(void), f_0034B968(void);
void f_0034BF78(void), f_0034C9F8(void), f_0034CE78(void), f_0034CEF0(void), f_0034D060(void), f_0039BB28(void), f_0039BD68(void);
void f_003A3CC8(void), f_003A5FD0(void), f_003A70E0(void), f_003A72D8(void), f_003A74B8(void), f_003A778C(void);
}

using namespace decomp_lang;

static void decomp_001E6A70(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1E6A84, 0x494DB0);
    i32(0x494DA8) = (int32_t)0xFFFF0000u;
    return ret((int32_t)0xFFFF0000u);
}
DECOMP_PORT(001E6A70, 0)

static void decomp_001E6AA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v1 = i32(self + 0x20);
    int32_t v2 = i32(self + 0x10);
    int32_t v3 = i32(self + 0x1C);
    i32(b) = v2;
    i32(c) = v3;
    i32(d) = v1;
    return ret(v2);
}
DECOMP_PORT(001E6AA0, kDiffNoResult)

static void decomp_001E6AC0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v17 = i32(d + 8);
    u64(self + 0x44) = u64(d);
    i32(self + 0x4C) = v17;
    int32_t v20 = i32(e + 8);
    u64(self + 0x50) = u64(e);
    i32(self + 0x58) = v20;
    int32_t i = 0;
    Num r24 = f32(f);
    Num r25 = f32(f + 4);
    int32_t v28 = i32(self + 0x10);
    f32(frame.sp + 8) = f32(f + 8) * 0.0110011f;
    f32(frame.sp) = r24 * 0.0110011f;
    f32(frame.sp + 4) = r25 * 0.0110011f;
    if (v28 > 0) {
        int32_t v30 = i32(self + 0x24);
        for (;;) {
            int32_t v35 = i * 0xC;
            ++i;
            int32_t v36 = v35 + v30;
            f32(v36) = f32(v36) + f32(frame.sp);
            f32(v36 + 4) = f32(v36 + 4) + f32(frame.sp + 4);
            f32(v36 + 8) = f32(v36 + 8) + f32(frame.sp + 8);
            if (i >= v28) break;
        }
    }
    int32_t v47 = call(f_001E30E0, 0x1E6BA0, self);
    int32_t v50 = i32(self + 0x10);
    int32_t j = 0;
    if (v50 > 0) {
        int32_t v52 = b;
        int32_t v53 = 0;
        for (;;) {
            ++j;
            int32_t v55 = i32(self + 0x1C) + v53;
            int32_t v57 = i32(v55 + 8);
            u64(v52) = u64(v55);
            v53 += 0xC;
            i32(v52 + 8) = v57;
            v47 = j < i32(self + 0x10);
            v52 += 0xC;
            if (v47 == 0) break;
        }
    }
    i32(c) = v50;
    return ret(v47);
}
DECOMP_PORT(001E6AC0, kDiffNoResult)

static void decomp_001E6C10(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v17 = call(f_0012E870, 0x1E6C48, 0x5C, 0x400F70 /* "ppsys" */);
    int32_t v24 = b * 0x14;
    i32(v17 + 4) = self;
    i32(v17 + 8) = b;
    i32(v17 + 0xC) = c;
    int32_t v36 = call(f_0012E7D0, 0x1E6C80, self * 0x28 + v24 + c * 0x14, 0x400F30 /* "psys_mem" */);
    int32_t v43 = self * 0xC;
    f32(v17 + 0x40) = 0.016666668f;
    i32(v17 + 0x2C) = 0;
    int32_t v53 = v36 + v43;
    f32(v17 + 0x30) = -9.81f;
    i32(v17 + 0x20) = v53;
    int32_t v55 = v53 + v43;
    i32(v17 + 0x34) = 0;
    i32(v17 + 0x24) = v55;
    int32_t v57 = v55 + v43;
    i32(v17 + 0x28) = v57;
    int32_t v60 = v57 + self * 4;
    i32(v17 + 0x50) = 0;
    i32(v17 + 0x38) = v60;
    f32(v17 + 0x54) = 1.0f;
    i32(v17 + 0x58) = 0;
    i32(v17 + 0x44) = 0;
    i32(v17 + 0x3C) = v60 + v24;
    i32(v17) = v36;
    i32(v17 + 0x1C) = v36;
    i32(v17 + 0x10) = 0;
    i32(v17 + 0x14) = 0;
    i32(v17 + 0x18) = 0;
    i32(v17 + 0x4C) = 0;
    i32(v17 + 0x48) = 0;
    return ret(v17);
}
DECOMP_PORT(001E6C10, 0)

static void decomp_001E6D48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001E6D48, 0)

static void decomp_001E6D50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001E6D50, 0)

static void decomp_001E6D58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001E2A18, self, b);
}
DECOMP_PORT(001E6D58, kDiffNoResult)

static void decomp_001E6D60(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t i = 0;
    call(f_00331E48, 0x1E6D98, 0x400F40 /* "ParticleSystem" */);
    int32_t v18 = i32(self + 0x10);
    if (v18 > 0) {
        for (;;) {
            int32_t v24 = i * 0xC;
            uint64_t v28 = call_wide(f_003A3CC8, 0x1E6DC0, Num(f32(v24 + i32(self + 0x1C))));
            uint64_t v35 = call_wide(f_003A3CC8, 0x1E6DD4, Num(f32(v24 + i32(self + 0x1C) + 4)));
            uint64_t v42 = call_wide(f_003A3CC8, 0x1E6DE8, Num(f32(v24 + i32(self + 0x1C) + 8)));
            int32_t v45 = i;
            ++i;
            call(f_00331E48, 0x1E6E04, 0x400F50 /* "  %3d: %3.1f, %3.1f, %3.1f" */, v45, v28, v35, v42);
            v18 = i < i32(self + 0x10);
            if (v18 == 0) break;
        }
    }
    return ret(v18);
}
DECOMP_PORT(001E6D60, 0)

static void decomp_001E6E40(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x10);
    int32_t i = 0;
    if (v1 > 0) {
        int32_t v3 = 0;
        for (;;) {
            ++i;
            int32_t v5 = v3 + i32(self + 0x24);
            int32_t v7 = i32(self + 0x34);
            u64(v5) = u64(self + 0x2C);
            i32(v5 + 8) = v7;
            v1 = i < i32(self + 0x10);
            v3 += 0xC;
            if (v1 == 0) break;
        }
    }
    return ret(v1);
}
DECOMP_PORT(001E6E40, 0)

static void decomp_00205A58(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v70;
    int32_t v80;
    int32_t i;
    int32_t v19;
    int32_t v26;
    int32_t v29;
    int32_t j;
    int32_t v31;
    int32_t v32;
    int32_t v36;
    int32_t v47;
    int32_t v57;
    i = 0;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x40) = 0;
    v19 = call(f_003A74B8, 0x205AA0, b, 0x20);
    for (;;) {
        v26 = call(f_0034D060, 0x205B40, self);
        v29 = i32(v26 + 8);
        j = 0;
        if (v29 <= 0) break;
        v31 = i32(v26 + 0xC);
        v32 = j * 4;
        for (;;) {
            v36 = i32(v32 + v31);
            ++j;
            if (i32(v36) == 0x4D524A54 && i >= 0 && i < i32(v36 + 8)) {
                v47 = v36 + i * 0x50 + 0xC;
                i32(frame.sp + 0x40) = v47;
                i32(frame.sp + 0x44) = v47 + 0x20;
                i8(frame.sp) = u8(0x405948);
                call(f_003A5FD0, 0x205AC8, frame.sp + 1, 0, 0x3F);
                v57 = i32(frame.sp + 0x40);
                if (v19 != 0) {
                    call(f_003A778C, 0x205AF4, frame.sp, v57);
                    v70 = frame.sp;
                } else {
                    call(f_003A70E0, 0x205AE4, i32(frame.sp + 0x40), 0x405950, frame.sp);
                    v70 = frame.sp;
                }
                ++i;
                if (call(f_003A72D8, 0x205B00, v70, b) != 0) break;
                v80 = 1;
                i32(c) = i32(frame.sp + 0x44);
                return ret(v80);
            }
            v32 = j * 4;
            if (j >= v29) goto L205BA4;
        }
    }
L205BA4:
    i32(c) = 0;
    v80 = 0;
    return ret(v80);
}
DECOMP_PORT(00205A58, 0)

static void decomp_00205BD8(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v69;
    int32_t v7;
    int32_t v72;
    int32_t v18;
    int32_t v83;
    uint64_t v85;
    uint64_t v86;
    uint64_t v87;
    uint64_t v89;
    int32_t v31;
    int32_t v98;
    int32_t v35;
    int32_t v36;
    int32_t v101;
    int32_t v39;
    int32_t v42;
    int32_t i;
    int32_t v118;
    int32_t v63;
    v7 = i32(0x495178);
    i32(frame.sp + 0x60) = b;
    i32(frame.sp + 0x64) = c;
    v18 = call(f_0012FBE0, 0x205C1C, v7);
    f32(v18 + 8) = 1.0f;
    f32(v18 + 0x28) = 1.0f;
    i32(v18 + 0xC) = 0;
    i32(v18 + 0x10) = 0;
    i32(v18 + 0x14) = 0;
    f32(v18 + 0x18) = 1.0f;
    i32(v18 + 0x1C) = 0;
    i32(v18 + 0x20) = 0;
    i32(v18 + 0x24) = 0;
    i32(v18 + 0x2C) = 0;
    i32(v18 + 0x34) = 0;
    i32(v18 + 0x30) = 0;
    f32(v18 + 0x38) = 1.0f;
    f32(v18 + 0x58) = 1.0f;
    i32(v18 + 0x3C) = 0;
    i32(v18 + 0x40) = 0;
    i32(v18 + 0x44) = 0;
    f32(v18 + 0x48) = 1.0f;
    i32(v18 + 0x4C) = 0;
    i32(v18 + 0x50) = 0;
    i32(v18 + 0x54) = 0;
    i32(v18 + 0x5C) = 0;
    i32(v18 + 0x64) = 0;
    i32(v18 + 4) = 0;
    i32(v18) = -1;
    i32(v18 + 0x60) = 0;
    if (self != -1) {
        v31 = call(f_0034D060, 0x205CB4, self);
        v35 = i32(v31 + 8);
        v36 = 0;
        if (v35 > 0) {
            v39 = i32(v31 + 0xC);
            for (;;) {
                v42 = i32(v36 * 4 + v39);
                if (i32(v42) != 0x4D524A54) {
                    ++v36;
                } else {
                    i = 0;
                    if (i32(v42 + 8) > 0) {
                        for (;;) {
                            i8(frame.sp + 0x40) = u8(0x405948);
                            call(f_003A5FD0, 0x205D18, frame.sp + 0x41, 0, 0x1F);
                            v63 = v42 + i * 0x50 + 0xC;
                            v69 = call(f_003A70E0, 0x205D3C, v63, 0x405958 /* "%s %s" */, frame.sp + 0x20, frame.sp + 0x40);
                            v72 = i32(frame.sp + 0x60);
                            if (v69 <= 0) {
                                v118 = i32(v42 + 8);
                            } else {
                                if (call(f_003A72D8, 0x205D4C, frame.sp + 0x20, v72) == 0) {
                                    if (frame.sp != 0) call(f_003A778C, 0x205D64, frame.sp, frame.sp + 0x40);
                                    v83 = v18;
                                    if (v63 == 0) return ret(v83);
                                    v85 = u64(v63 + 0x28);
                                    v86 = u64(v63 + 0x30);
                                    v87 = u64(v63 + 0x38);
                                    u64(v18 + 0x38) = u64(v63 + 0x20);
                                    u64(v18 + 0x40) = v85;
                                    u64(v18 + 0x48) = v86;
                                    u64(v18 + 0x50) = v87;
                                    v89 = u64(v63 + 0x48);
                                    u64(v18 + 0x58) = u64(v63 + 0x40);
                                    u64(v18 + 0x60) = v89;
                                    if (i8(frame.sp) == 0) goto L205E68;
                                    v83 = v18;
                                    if (call(f_003A74B8, 0x205E14, frame.sp, 0x2E) == 0) return ret(v83);
                                    v98 = call(f_001326F8, 0x205E24, frame.sp);
                                    v101 = i32(frame.sp + 0x64);
                                    if (v98 == 0) {
                                        call(f_00331E48, 0x205E68, 0x405970 /* "Joint %s: can't load model %s" */, i32(frame.sp + 0x60), frame.sp);
                                        goto L205E68;
                                    }
                                    if (v101 < 0) {
                                        i32(v18) = call(f_0034CE78, 0x205E4C, frame.sp);
                                        goto L205E68;
                                    }
                                    i32(v18) = call(f_0034CEF0, 0x205E3C, frame.sp, v101);
                                    goto L205E68;
                                }
                                v118 = i32(v42 + 8);
                            }
                            ++i;
                            if (i >= v118) {
                                v35 = i32(v31 + 8);
                                break;
                            }
                        }
                    }
                    ++v36;
                }
                if (v36 >= v35) break;
                v39 = i32(v31 + 0xC);
            }
        }
        v83 = v18;
        return ret(v83);
    }
L205E68:
    v83 = v18;
    return ret(v83);
}
DECOMP_PORT(00205BD8, 0)

static void decomp_00205EA0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = i32(self);
    if (v7 != -1) call(f_0034B968, 0x205EC8, v7);
    return tail(frame, f_0012FBC0, i32(0x495178), self);
}
DECOMP_PORT(00205EA0, kDiffNoResult)

static void decomp_00205EE8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15;
    int32_t v7 = i32(b + 4);
    if (v7 == 0) {
        uint64_t v17 = u64(c + 8);
        uint64_t v18 = u64(c + 0x10);
        uint64_t v19 = u64(c + 0x18);
        u64(frame.sp) = u64(c);
        u64(frame.sp + 8) = v17;
        u64(frame.sp + 0x10) = v18;
        u64(frame.sp + 0x18) = v19;
        uint64_t v21 = u64(c + 0x28);
        u64(frame.sp + 0x20) = u64(c + 0x20);
        u64(frame.sp + 0x28) = v21;
        v15 = b + 0x38;
    } else {
        call(f_00205EE8, 0x205F10, frame.sp, v7, c);
        v15 = b + 0x38;
    }
    if (frame.sp + 0x54 != b + 0x5C) {
        Num r46 = f32(b + 0x5C);
        f32(frame.sp + 0x54) = r46 * f32(frame.sp) + f32(b + 0x60) * f32(frame.sp + 0xC) + f32(b + 0x64) * f32(frame.sp + 0x18);
        f32(frame.sp + 0x58) = r46 * f32(frame.sp + 4) + f32(b + 0x60) * f32(frame.sp + 0x10) + f32(b + 0x64) * f32(frame.sp + 0x1C);
        f32(frame.sp + 0x5C) = r46 * f32(frame.sp + 8) + f32(b + 0x60) * f32(frame.sp + 0x14) + f32(b + 0x64) * f32(frame.sp + 0x20);
    } else {
        Num r25 = f32(frame.sp + 0x58);
        Num r26 = f32(frame.sp + 0x5C);
        Num r27 = f32(b + 0x5C);
        f32(frame.sp + 0x54) = r27 * f32(frame.sp) + r25 * f32(frame.sp + 0xC) + r26 * f32(frame.sp + 0x18);
        f32(frame.sp + 0x58) = r27 * f32(frame.sp + 4) + r25 * f32(frame.sp + 0x10) + r26 * f32(frame.sp + 0x1C);
        f32(frame.sp + 0x5C) = r27 * f32(frame.sp + 8) + r25 * f32(frame.sp + 0x14) + r26 * f32(frame.sp + 0x20);
    }
    f32(frame.sp + 0x54) = f32(frame.sp + 0x54) + f32(frame.sp + 0x24);
    f32(frame.sp + 0x58) = f32(frame.sp + 0x58) + f32(frame.sp + 0x28);
    f32(frame.sp + 0x5C) = f32(frame.sp + 0x5C) + f32(frame.sp + 0x2C);
    if (frame.sp + 0x30 != v15 && frame.sp + 0x30 != frame.sp) {
        Num r82 = f32(v15);
        f32(frame.sp + 0x30) = f32(frame.sp) * r82 + f32(frame.sp + 0xC) * f32(v15 + 4) + f32(frame.sp + 0x18) * f32(v15 + 8);
        f32(frame.sp + 0x3C) = f32(frame.sp) * f32(v15 + 0xC) + f32(frame.sp + 0xC) * f32(v15 + 0x10) + f32(frame.sp + 0x18) * f32(v15 + 0x14);
        f32(frame.sp + 0x48) = f32(frame.sp) * f32(v15 + 0x18) + f32(frame.sp + 0xC) * f32(v15 + 0x1C) + f32(frame.sp + 0x18) * f32(v15 + 0x20);
        f32(frame.sp + 0x34) = f32(frame.sp + 4) * r82 + f32(frame.sp + 0x10) * f32(v15 + 4) + f32(frame.sp + 0x1C) * f32(v15 + 8);
        f32(frame.sp + 0x40) = f32(frame.sp + 4) * f32(v15 + 0xC) + f32(frame.sp + 0x10) * f32(v15 + 0x10) + f32(frame.sp + 0x1C) * f32(v15 + 0x14);
        f32(frame.sp + 0x4C) = f32(frame.sp + 4) * f32(v15 + 0x18) + f32(frame.sp + 0x10) * f32(v15 + 0x1C) + f32(frame.sp + 0x1C) * f32(v15 + 0x20);
        f32(frame.sp + 0x38) = f32(frame.sp + 8) * r82 + f32(frame.sp + 0x14) * f32(v15 + 4) + f32(frame.sp + 0x20) * f32(v15 + 8);
        f32(frame.sp + 0x44) = f32(frame.sp + 8) * f32(v15 + 0xC) + f32(frame.sp + 0x14) * f32(v15 + 0x10) + f32(frame.sp + 0x20) * f32(v15 + 0x14);
        f32(frame.sp + 0x50) = f32(frame.sp + 8) * f32(v15 + 0x18) + f32(frame.sp + 0x14) * f32(v15 + 0x1C) + f32(frame.sp + 0x20) * f32(v15 + 0x20);
    } else {
        Num r161 = f32(frame.sp + 0xC);
        Num r162 = f32(frame.sp + 0x18);
        Num r163 = f32(frame.sp);
        Num r164 = f32(v15 + 4);
        Num r165 = f32(v15 + 8);
        Num r166 = f32(v15);
        Num r167 = f32(v15 + 0xC);
        Num r171 = f32(v15 + 0x10);
        Num r172 = f32(v15 + 0x14);
        Num r173 = f32(v15 + 0x20);
        Num r177 = f32(v15 + 0x18);
        Num r178 = f32(v15 + 0x1C);
        Num r182 = f32(frame.sp + 4);
        Num r183 = f32(frame.sp + 0x10);
        Num r184 = f32(frame.sp + 0x1C);
        Num r185 = f32(frame.sp + 0x20);
        Num r189 = f32(frame.sp + 8);
        Num r193 = f32(frame.sp + 0x14);
        f32(frame.sp + 0x30) = r163 * r166 + r161 * r164 + r162 * r165;
        f32(frame.sp + 0x3C) = r163 * r167 + r161 * r171 + r162 * r172;
        f32(frame.sp + 0x48) = r163 * r177 + r161 * r178 + r162 * r173;
        f32(frame.sp + 0x34) = r182 * r166 + r183 * r164 + r184 * r165;
        f32(frame.sp + 0x40) = r182 * r167 + r183 * r171 + r184 * r172;
        f32(frame.sp + 0x4C) = r182 * r177 + r183 * r178 + r184 * r173;
        f32(frame.sp + 0x38) = r189 * r166 + r193 * r164 + r185 * r165;
        f32(frame.sp + 0x44) = r189 * r167 + r193 * r171 + r185 * r172;
        f32(frame.sp + 0x50) = r189 * r177 + r193 * r178 + r185 * r173;
    }
    if (frame.sp + 0x84 != b + 0x2C) {
        Num r230 = f32(b + 0x2C);
        f32(frame.sp + 0x84) = r230 * f32(frame.sp + 0x30) + f32(b + 0x30) * f32(frame.sp + 0x3C) + f32(b + 0x34) * f32(frame.sp + 0x48);
        f32(frame.sp + 0x88) = r230 * f32(frame.sp + 0x34) + f32(b + 0x30) * f32(frame.sp + 0x40) + f32(b + 0x34) * f32(frame.sp + 0x4C);
        f32(frame.sp + 0x8C) = r230 * f32(frame.sp + 0x38) + f32(b + 0x30) * f32(frame.sp + 0x44) + f32(b + 0x34) * f32(frame.sp + 0x50);
    } else {
        Num r209 = f32(b + 0x2C);
        Num r210 = f32(frame.sp + 0x88);
        Num r211 = f32(frame.sp + 0x8C);
        f32(frame.sp + 0x84) = r209 * f32(frame.sp + 0x30) + r210 * f32(frame.sp + 0x3C) + r211 * f32(frame.sp + 0x48);
        f32(frame.sp + 0x88) = r209 * f32(frame.sp + 0x34) + r210 * f32(frame.sp + 0x40) + r211 * f32(frame.sp + 0x4C);
        f32(frame.sp + 0x8C) = r209 * f32(frame.sp + 0x38) + r210 * f32(frame.sp + 0x44) + r211 * f32(frame.sp + 0x50);
    }
    f32(frame.sp + 0x84) = f32(frame.sp + 0x84) + f32(frame.sp + 0x54);
    f32(frame.sp + 0x88) = f32(frame.sp + 0x88) + f32(frame.sp + 0x58);
    f32(frame.sp + 0x8C) = f32(frame.sp + 0x8C) + f32(frame.sp + 0x5C);
    if (frame.sp + 0x60 != b + 8) {
        Num r310 = f32(b + 8);
        Num r314 = f32(frame.sp + 0x30);
        f32(frame.sp + 0x60) = r314 * r310 + f32(frame.sp + 0x3C) * f32(b + 0xC) + f32(frame.sp + 0x48) * f32(b + 0x10);
        f32(frame.sp + 0x6C) = r314 * f32(b + 0x14) + f32(frame.sp + 0x3C) * f32(b + 0x18) + f32(frame.sp + 0x48) * f32(b + 0x1C);
        f32(frame.sp + 0x78) = f32(frame.sp + 0x30) * f32(b + 0x20) + f32(frame.sp + 0x3C) * f32(b + 0x24) + f32(frame.sp + 0x48) * f32(b + 0x28);
        f32(frame.sp + 0x64) = f32(frame.sp + 0x34) * r310 + f32(frame.sp + 0x40) * f32(b + 0xC) + f32(frame.sp + 0x4C) * f32(b + 0x10);
        f32(frame.sp + 0x70) = f32(frame.sp + 0x34) * f32(b + 0x14) + f32(frame.sp + 0x40) * f32(b + 0x18) + f32(frame.sp + 0x4C) * f32(b + 0x1C);
        f32(frame.sp + 0x7C) = f32(frame.sp + 0x34) * f32(b + 0x20) + f32(frame.sp + 0x40) * f32(b + 0x24) + f32(frame.sp + 0x4C) * f32(b + 0x28);
        f32(frame.sp + 0x68) = f32(frame.sp + 0x38) * r310 + f32(frame.sp + 0x44) * f32(b + 0xC) + f32(frame.sp + 0x50) * f32(b + 0x10);
        f32(frame.sp + 0x74) = f32(frame.sp + 0x38) * f32(b + 0x14) + f32(frame.sp + 0x44) * f32(b + 0x18) + f32(frame.sp + 0x50) * f32(b + 0x1C);
        f32(frame.sp + 0x80) = f32(frame.sp + 0x38) * f32(b + 0x20) + f32(frame.sp + 0x44) * f32(b + 0x24) + f32(frame.sp + 0x50) * f32(b + 0x28);
    } else {
        Num r265 = f32(frame.sp + 0x60);
        Num r266 = f32(frame.sp + 0x3C);
        Num r267 = f32(frame.sp + 0x48);
        Num r268 = f32(frame.sp + 0x34);
        Num r269 = f32(frame.sp + 0x40);
        Num r270 = f32(frame.sp + 0x4C);
        Num r271 = f32(frame.sp + 0x30);
        Num r272 = f32(frame.sp + 0x64);
        Num r273 = f32(frame.sp + 0x68);
        Num r274 = f32(frame.sp + 0x50);
        Num r278 = f32(frame.sp + 0x38);
        Num r282 = f32(frame.sp + 0x44);
        Num r286 = f32(frame.sp + 0x6C);
        Num r287 = f32(frame.sp + 0x70);
        Num r288 = f32(frame.sp + 0x74);
        Num r295 = f32(frame.sp + 0x78);
        Num r299 = f32(frame.sp + 0x7C);
        Num r300 = f32(frame.sp + 0x80);
        f32(frame.sp + 0x60) = r271 * r265 + r266 * r272 + r267 * r273;
        f32(frame.sp + 0x80) = r278 * r295 + r282 * r299 + r274 * r300;
        f32(frame.sp + 0x6C) = r271 * r286 + r266 * r287 + r267 * r288;
        f32(frame.sp + 0x78) = r271 * r295 + r266 * r299 + r267 * r300;
        f32(frame.sp + 0x64) = r268 * r265 + r269 * r272 + r270 * r273;
        f32(frame.sp + 0x70) = r268 * r286 + r269 * r287 + r270 * r288;
        f32(frame.sp + 0x7C) = r268 * r295 + r269 * r299 + r270 * r300;
        f32(frame.sp + 0x68) = r278 * r265 + r282 * r272 + r274 * r273;
        f32(frame.sp + 0x74) = r278 * r286 + r282 * r287 + r274 * r288;
    }
    uint64_t v389 = u64(frame.sp + 0x68);
    uint64_t v390 = u64(frame.sp + 0x70);
    uint64_t v391 = u64(frame.sp + 0x78);
    u64(self) = u64(frame.sp + 0x60);
    u64(self + 8) = v389;
    u64(self + 0x10) = v390;
    u64(self + 0x18) = v391;
    uint64_t v392 = u64(frame.sp + 0x80);
    uint64_t v393 = u64(frame.sp + 0x88);
    u64(self + 0x20) = v392;
    u64(self + 0x28) = v393;
    return ret(v392);
}
DECOMP_PORT(00205EE8, kDiffNoResult)

static void decomp_002066A8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2066BC, 0x495170));
}
DECOMP_PORT(002066A8, 0)

static void decomp_002066C8(void) {
    const int32_t self = arg(0);
    return ret(self + 0x5C);
}
DECOMP_PORT(002066C8, 0)

static void decomp_002066D0(void) {
    const int32_t self = arg(0);
    return ret(self + 0x38);
}
DECOMP_PORT(002066D0, 0)

static void decomp_002066D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x2C) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x30) = 0;
    uint64_t v4 = u64(b + 8);
    uint64_t v5 = u64(b + 0x10);
    uint64_t v6 = u64(b + 0x18);
    u64(self + 8) = u64(b);
    u64(self + 0x10) = v4;
    u64(self + 0x18) = v5;
    u64(self + 0x20) = v6;
    int32_t v7 = i32(b + 0x20);
    i32(self + 0x28) = v7;
    return ret(v7);
}
DECOMP_PORT(002066D8, 0)

static void decomp_00206738(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r12 = call_f(f_0039BB28, 0x206758, x0);
    Num r17 = call_f(f_0039BD68, 0x206764, x0);
    f32(frame.sp + 0x10) = r12;
    f32(frame.sp) = r12;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp + 0xC) = -r17;
    f32(frame.sp + 4) = r17;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    return ret(call(f_002066D8, 0x2067A0, self, frame.sp));
}
DECOMP_PORT(00206738, kDiffNoResult)

static void decomp_002067B8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r12 = call_f(f_0039BB28, 0x2067D8, x0);
    Num r17 = call_f(f_0039BD68, 0x2067E4, x0);
    f32(frame.sp + 0x20) = r12;
    f32(frame.sp) = r12;
    f32(frame.sp + 0x18) = r17;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 8) = -r17;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x1C) = 0;
    return ret(call(f_002066D8, 0x206820, self, frame.sp));
}
DECOMP_PORT(002067B8, 0)

static void decomp_00206838(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r12 = call_f(f_0039BB28, 0x206858, x0);
    Num r17 = call_f(f_0039BD68, 0x206864, x0);
    f32(frame.sp + 0x20) = r12;
    f32(frame.sp + 0x10) = r12;
    f32(frame.sp) = 1.0f;
    i32(frame.sp + 4) = 0;
    f32(frame.sp + 0x1C) = -r17;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x14) = r17;
    i32(frame.sp + 0x18) = 0;
    return ret(call(f_002066D8, 0x2068A0, self, frame.sp));
}
DECOMP_PORT(00206838, 0)

static void decomp_002068B8(void) {
    const int32_t self = arg(0);
    return ret(i32(self));
}
DECOMP_PORT(002068B8, 0)

static void decomp_002068C0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = -1;
    if (i32(self) != -1) {
        call(f_00205EE8, 0x2068EC, frame.sp, self, b);
        v2 = call(f_0034BF78, 0x2068F8, i32(self), frame.sp);
    }
    return ret(v2);
}
DECOMP_PORT(002068C0, kDiffNoResult)

static void decomp_00206908(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp + 4) = 0;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp) = 1.0f;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = 1.0f;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x28) = 0;
    call(f_00205EE8, 0x206960, frame.sp + 0x30, b, frame.sp);
    uint64_t v15 = u64(frame.sp + 0x54);
    int32_t v16 = i32(frame.sp + 0x5C);
    u64(self) = v15;
    i32(self + 8) = v16;
    return ret(v15);
}
DECOMP_PORT(00206908, kDiffNoResult)

static void decomp_00206988(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00205EE8, 0x2069A0, frame.sp, b, c);
    uint64_t v12 = u64(frame.sp + 0x24);
    int32_t v13 = i32(frame.sp + 0x2C);
    u64(self) = v12;
    i32(self + 8) = v13;
    return ret(v12);
}
DECOMP_PORT(00206988, kDiffNoResult)

static void decomp_002069C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp + 4) = 0;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp) = 1.0f;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = 1.0f;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x28) = 0;
    return ret(call(f_00205EE8, 0x206A14, self, b, frame.sp));
}
DECOMP_PORT(002069C8, kDiffNoResult)

static void decomp_00206A20(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v48;
    int32_t v62;
    int32_t v63;
    int32_t v8 = 0;
    int32_t v17 = call(f_0034D060, 0x206A5C, i32(self));
    int32_t v21 = i32(v17 + 8);
    if (v21 > 0) {
        int32_t v24 = i32(v17 + 0xC);
        for (;;) {
            int32_t v27 = i32(v8 * 4 + v24);
            if (i32(v27) != 0x4D524A54) {
                ++v8;
            } else {
                int32_t i = 0;
                if (i32(v27 + 8) > 0) {
                    int32_t v33 = u8(0x405948);
                    for (;;) {
                        i8(frame.sp + 0x20) = v33;
                        call(f_003A5FD0, 0x206ABC, frame.sp + 0x21, 0, 0x1F);
                        v48 = v27 + i * 0x50 + 0xC;
                        if (call(f_003A70E0, 0x206AE0, v48, 0x405958 /* "%s %s" */, frame.sp, frame.sp + 0x20) <= 0) {
                            v63 = i32(v27 + 8);
                        } else {
                            if (call(f_003A72D8, 0x206AF0, frame.sp, b) == 0) {
                                v62 = v48;
                                return ret(v62 != 0);
                            }
                            v63 = i32(v27 + 8);
                        }
                        ++i;
                        v33 = u8(0x405948);
                        if (i >= v63) {
                            v21 = i32(v17 + 8);
                            break;
                        }
                    }
                }
                ++v8;
            }
            if (v8 >= v21) break;
            v24 = i32(v17 + 0xC);
        }
    }
    v62 = 0;
    return ret(v62 != 0);
}
DECOMP_PORT(00206A20, 0)

static void decomp_00206B60(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v47;
    int32_t v61;
    int32_t v62;
    int32_t v8 = 0;
    int32_t v16 = call(f_0034D060, 0x206B98, self);
    int32_t v20 = i32(v16 + 8);
    if (v20 > 0) {
        int32_t v23 = i32(v16 + 0xC);
        for (;;) {
            int32_t v26 = i32(v8 * 4 + v23);
            if (i32(v26) != 0x4D524A54) {
                ++v8;
            } else {
                int32_t i = 0;
                if (i32(v26 + 8) > 0) {
                    int32_t v32 = u8(0x405948);
                    for (;;) {
                        i8(frame.sp + 0x20) = v32;
                        call(f_003A5FD0, 0x206BF4, frame.sp + 0x21, 0, 0x1F);
                        v47 = v26 + i * 0x50 + 0xC;
                        if (call(f_003A70E0, 0x206C18, v47, 0x405958 /* "%s %s" */, frame.sp, frame.sp + 0x20) <= 0) {
                            v62 = i32(v26 + 8);
                        } else {
                            if (call(f_003A72D8, 0x206C28, frame.sp, b) == 0) {
                                v61 = v47;
                                return ret(v61 != 0);
                            }
                            v62 = i32(v26 + 8);
                        }
                        ++i;
                        v32 = u8(0x405948);
                        if (i >= v62) {
                            v20 = i32(v16 + 8);
                            break;
                        }
                    }
                }
                ++v8;
            }
            if (v8 >= v20) break;
            v23 = i32(v16 + 0xC);
        }
    }
    v61 = 0;
    return ret(v61 != 0);
}
DECOMP_PORT(00206B60, 0)

static void decomp_00206C98(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9 = call(f_00205BD8, 0x206CB0, i32(self), b, c);
    i32(v9 + 4) = self;
    return ret(v9);
}
DECOMP_PORT(00206C98, 0)

static void decomp_00206CC8(void) {
    Frame frame(0x20);
    int32_t v10 = result();
    int32_t v5 = i32(0x495178);
    if (v5 == 0) {
        i32(0x495178) = 0;
    } else {
        v10 = call_at(i32(i32(v5 + 0x20) + 8), 0x206CF4, v5, 3);
        i32(0x495178) = 0;
    }
    return ret(v10);
}
DECOMP_PORT(00206CC8, kDiffNoResult)

static void decomp_00206D08(void) {
    Frame frame(0x40);
    int32_t v10 = call(f_0012E870, 0x206D30, 0x24, 0x405960 /* "Joint Pool" */);
    int32_t v19 = call(f_0012FCF0, 0x206D4C, v10, 0x405960 /* "Joint Pool" */, 0x2E4, 0x68);
    i32(0x495178) = v10;
    i32(v10 + 0x20) = 0x405990;
    return ret(v19);
}
DECOMP_PORT(00206D08, kDiffNoResult)

static void decomp_00206D78(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v70;
    int32_t v71;
    int32_t v51;
    int32_t v8 = 0;
    i32(frame.sp + 0x40) = b;
    int32_t v17 = call(f_0034D060, 0x206DB4, self);
    int32_t v21 = i32(v17 + 8);
    if (v21 > 0) {
        i32(frame.sp + 0x44) = 0x4D520000;
        i32(frame.sp + 0x44) = 0x4D524A54;
        int32_t v24 = i32(v17 + 0xC);
        for (;;) {
            int32_t v27 = i32(v8 * 4 + v24);
            if (i32(v27) != i32(frame.sp + 0x44)) {
                ++v8;
            } else {
                int32_t i = 0;
                if (i32(v27 + 8) > 0) {
                    for (;;) {
                        i8(frame.sp + 0x20) = u8(0x405948);
                        call(f_003A5FD0, 0x206E28, frame.sp + 0x21, 0, 0x1F);
                        v51 = v27 + i * 0x50 + 0xC;
                        int32_t v57 = call(f_003A70E0, 0x206E4C, v51, 0x405958 /* "%s %s" */, frame.sp, frame.sp + 0x20);
                        int32_t v60 = i32(frame.sp + 0x40);
                        if (v57 <= 0) {
                            v71 = i32(v27 + 8);
                        } else {
                            if (call(f_003A72D8, 0x206E5C, frame.sp, v60) == 0) {
                                if (c != 0) call(f_003A778C, 0x206E74, c, frame.sp + 0x20);
                                v70 = v51;
                                return ret(v70);
                            }
                            v71 = i32(v27 + 8);
                        }
                        ++i;
                        if (i >= v71) {
                            v21 = i32(v17 + 8);
                            break;
                        }
                    }
                }
                ++v8;
            }
            if (v8 >= v21) break;
            v24 = i32(v17 + 0xC);
        }
    }
    v70 = 0;
    return ret(v70);
}
DECOMP_PORT(00206D78, 0)

static void decomp_00206ED8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v23;
    int32_t v28;
    int32_t v13 = call(f_0034D060, 0x206EFC, self);
    int32_t v16 = i32(v13 + 8);
    int32_t v17 = 0;
    if (v16 > 0) {
        int32_t v18 = i32(v13 + 0xC);
        int32_t v19 = v17 * 4;
        for (;;) {
            v23 = i32(v19 + v18);
            if (i32(v23) != 0x4D524A54) {
                ++v17;
            } else if (b < 0) {
                ++v17;
            } else {
                if (b < i32(v23 + 8)) {
                    v28 = 1;
                    int32_t v33 = v23 + b * 0x50 + 0xC;
                    i32(c) = v33;
                    i32(d) = v33 + 0x20;
                    return ret(v28);
                }
                ++v17;
            }
            v19 = v17 * 4;
            if (v17 >= v16) break;
        }
    }
    v28 = 0;
    return ret(v28);
}
DECOMP_PORT(00206ED8, 0)

static void decomp_0020C800(void) {
    Frame frame(0x680);
    const int32_t self = arg(0);
    int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r128;
    Num r129;
    Num r130;
    Num r131;
    Num r132;
    Num r133;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    Num r134;
    uint64_t v10;
    Num r138;
    int32_t v12;
    int32_t v13;
    Num r139;
    Num r140;
    Num r144;
    Num r145;
    Num r149;
    int32_t v22;
    int32_t v23;
    Num r150;
    uint64_t v25;
    uint64_t v26;
    uint64_t v27;
    Num r151;
    uint64_t v29;
    Num r152;
    Num r156;
    Num r160;
    int32_t v33;
    uint64_t v35;
    uint64_t v36;
    uint64_t v37;
    Num r42;
    Num r44;
    Num r45;
    Num r174;
    Num r47;
    Num r175;
    Num r176;
    Num r180;
    Num r184;
    Num r185;
    Num r186;
    Num r190;
    Num r191;
    Num r221;
    if (d != 0) {
        v6 = u64(b + 8);
        v7 = u64(b + 0x10);
        v8 = u64(b + 0x18);
        u64(d) = u64(b);
        u64(d + 8) = v6;
        u64(d + 0x10) = v7;
        u64(d + 0x18) = v8;
        v10 = u64(b + 0x28);
        u64(d + 0x20) = u64(b + 0x20);
        u64(d + 0x28) = v10;
    }
    v12 = i32(self + 0xC);
    v13 = 0;
    if (c > 0) {
        for (;;) {
            v22 = self + v13 * 0x38 + 0x10;
            v23 = i32(v22 + 0x34);
            if (v23 < 0) {
                ++v13;
            } else {
                v25 = u64(b + 8);
                v26 = u64(b + 0x10);
                v27 = u64(b + 0x18);
                u64(frame.sp + 0x600) = u64(b);
                u64(frame.sp + 0x608) = v25;
                u64(frame.sp + 0x610) = v26;
                u64(frame.sp + 0x618) = v27;
                v29 = u64(b + 0x28);
                u64(frame.sp + 0x620) = u64(b + 0x20);
                u64(frame.sp + 0x628) = v29;
                v33 = v23 * 0x30 + frame.sp;
                v35 = u64(v22 + 8);
                v36 = u64(v22 + 0x10);
                v37 = u64(v22 + 0x18);
                u64(frame.sp + 0x630) = u64(v22);
                u64(frame.sp + 0x638) = v35;
                u64(frame.sp + 0x640) = v36;
                u64(frame.sp + 0x648) = v37;
                i32(frame.sp + 0x650) = i32(v22 + 0x20);
                r42 = f32(frame.sp + 0x63C);
                f32(frame.sp + 0x63C) = f32(frame.sp + 0x634);
                r44 = f32(frame.sp + 0x648);
                f32(frame.sp + 0x648) = f32(frame.sp + 0x638);
                r45 = f32(frame.sp + 0x644);
                f32(frame.sp + 0x634) = r42;
                f32(frame.sp + 0x638) = r44;
                f32(frame.sp + 0x644) = f32(frame.sp + 0x64C);
                f32(frame.sp + 0x64C) = r45;
                if (v33 != frame.sp + 0x600) {
                    r47 = f32(frame.sp + 0x600);
                    if (v33 != frame.sp + 0x630) {
                        f32(v33) = f32(frame.sp + 0x630) * r47 + f32(frame.sp + 0x63C) * f32(frame.sp + 0x604) + f32(frame.sp + 0x648) * f32(frame.sp + 0x608);
                        f32(v33 + 0xC) = f32(frame.sp + 0x630) * f32(frame.sp + 0x60C) + f32(frame.sp + 0x63C) * f32(frame.sp + 0x610) + f32(frame.sp + 0x648) * f32(frame.sp + 0x614);
                        f32(v33 + 0x18) = f32(frame.sp + 0x630) * f32(frame.sp + 0x618) + f32(frame.sp + 0x63C) * f32(frame.sp + 0x61C) + f32(frame.sp + 0x648) * f32(frame.sp + 0x620);
                        f32(v33 + 4) = f32(frame.sp + 0x634) * f32(frame.sp + 0x600) + f32(frame.sp + 0x640) * f32(frame.sp + 0x604) + f32(frame.sp + 0x64C) * f32(frame.sp + 0x608);
                        f32(v33 + 0x10) = f32(frame.sp + 0x634) * f32(frame.sp + 0x60C) + f32(frame.sp + 0x640) * f32(frame.sp + 0x610) + f32(frame.sp + 0x64C) * f32(frame.sp + 0x614);
                        f32(v33 + 0x1C) = f32(frame.sp + 0x634) * f32(frame.sp + 0x618) + f32(frame.sp + 0x640) * f32(frame.sp + 0x61C) + f32(frame.sp + 0x64C) * f32(frame.sp + 0x620);
                        f32(v33 + 8) = f32(frame.sp + 0x638) * f32(frame.sp + 0x600) + f32(frame.sp + 0x644) * f32(frame.sp + 0x604) + f32(frame.sp + 0x650) * f32(frame.sp + 0x608);
                        f32(v33 + 0x14) = f32(frame.sp + 0x638) * f32(frame.sp + 0x60C) + f32(frame.sp + 0x644) * f32(frame.sp + 0x610) + f32(frame.sp + 0x650) * f32(frame.sp + 0x614);
                        f32(v33 + 0x20) = f32(frame.sp + 0x638) * f32(frame.sp + 0x618) + f32(frame.sp + 0x644) * f32(frame.sp + 0x61C) + f32(frame.sp + 0x650) * f32(frame.sp + 0x620);
                        goto L20CBD0;
                    }
                }
                r128 = f32(frame.sp + 0x63C);
                r129 = f32(frame.sp + 0x648);
                r130 = f32(frame.sp + 0x630);
                r131 = f32(frame.sp + 0x600);
                r132 = f32(frame.sp + 0x604);
                r133 = f32(frame.sp + 0x608);
                r134 = f32(frame.sp + 0x60C);
                r138 = f32(frame.sp + 0x610);
                r139 = f32(frame.sp + 0x614);
                r140 = f32(frame.sp + 0x620);
                r144 = f32(frame.sp + 0x618);
                r145 = f32(frame.sp + 0x61C);
                r149 = f32(frame.sp + 0x634);
                r150 = f32(frame.sp + 0x640);
                r151 = f32(frame.sp + 0x64C);
                r152 = f32(frame.sp + 0x650);
                r156 = f32(frame.sp + 0x638);
                r160 = f32(frame.sp + 0x644);
                f32(v33) = r130 * r131 + r128 * r132 + r129 * r133;
                f32(v33 + 0xC) = r130 * r134 + r128 * r138 + r129 * r139;
                f32(v33 + 0x18) = r130 * r144 + r128 * r145 + r129 * r140;
                f32(v33 + 4) = r149 * r131 + r150 * r132 + r151 * r133;
                f32(v33 + 0x10) = r149 * r134 + r150 * r138 + r151 * r139;
                f32(v33 + 0x1C) = r149 * r144 + r150 * r145 + r151 * r140;
                f32(v33 + 8) = r156 * r131 + r160 * r132 + r152 * r133;
                f32(v33 + 0x14) = r156 * r134 + r160 * r138 + r152 * r139;
                f32(v33 + 0x20) = r156 * r144 + r160 * r145 + r152 * r140;
L20CBD0:
                r174 = f32(v22 + 0x24);
                if (frame.sp + 0x660 != v22 + 0x24) {
                    f32(frame.sp + 0x660) = r174 * f32(v33) + f32(v22 + 0x28) * f32(v33 + 0xC) + f32(v22 + 0x2C) * f32(v33 + 0x18);
                    f32(frame.sp + 0x664) = r174 * f32(v33 + 4) + f32(v22 + 0x28) * f32(v33 + 0x10) + f32(v22 + 0x2C) * f32(v33 + 0x1C);
                    f32(frame.sp + 0x668) = r174 * f32(v33 + 8) + f32(v22 + 0x28) * f32(v33 + 0x14) + f32(v22 + 0x2C) * f32(v33 + 0x20);
                } else {
                    r175 = f32(v22 + 0x28);
                    r176 = f32(v22 + 0x2C);
                    r180 = f32(v33 + 4);
                    r184 = f32(v33 + 0x10);
                    r185 = f32(v33 + 0x1C);
                    r186 = f32(v33 + 8);
                    r190 = f32(v33 + 0x14);
                    r191 = f32(v33 + 0x20);
                    f32(frame.sp + 0x660) = r174 * f32(v33) + r175 * f32(v33 + 0xC) + r176 * f32(v33 + 0x18);
                    f32(frame.sp + 0x664) = r174 * r180 + r175 * r184 + r176 * r185;
                    f32(frame.sp + 0x668) = r174 * r186 + r175 * r190 + r176 * r191;
                }
                r221 = f32(v22 + 0x24);
                f32(v33 + 0x24) = r174 - f32(frame.sp + 0x660);
                f32(v33 + 0x28) = f32(v22 + 0x28) - f32(frame.sp + 0x664);
                f32(v33 + 0x2C) = f32(v22 + 0x2C) - f32(frame.sp + 0x668);
                f32(v33 + 0x24) = f32(v33 + 0x24) + f32(frame.sp + 0x624);
                f32(v33 + 0x28) = f32(v33 + 0x28) + f32(frame.sp + 0x628);
                f32(v33 + 0x2C) = f32(v33 + 0x2C) + f32(frame.sp + 0x62C);
                f32(v33 + 0x24) = f32(v33 + 0x24) - r221;
                f32(v33 + 0x28) = f32(v33 + 0x28) - f32(v22 + 0x28);
                f32(v33 + 0x2C) = f32(v33 + 0x2C) - f32(v22 + 0x2C);
                ++v13;
            }
            b += 0x30;
            if (v13 >= c) break;
        }
    }
    return ret(call(f_0034C9F8, 0x20CD58, 0, frame.sp, v12));
}
DECOMP_PORT(0020C800, 0)

static void decomp_0020CD68(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x20CD7C, 0x4951B0));
}
DECOMP_PORT(0020CD68, 0)

static void decomp_0020CD88(void) {
    const int32_t self = arg(0);
    int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1;
    uint64_t v2;
    int32_t v3;
    uint64_t v4;
    int32_t v5;
    uint64_t v10;
    uint64_t v11;
    uint64_t v12;
    uint64_t v15;
    uint64_t v16;
    uint64_t v18;
    uint64_t v19;
    uint64_t v20;
    uint64_t v22;
    uint64_t v23;
    uint64_t v25;
    uint64_t v26;
    uint64_t v27;
    uint64_t v29;
    uint64_t v31;
    uint64_t v32;
    uint64_t v33;
    uint64_t v35;
    uint64_t v36;
    uint64_t v38;
    uint64_t v39;
    uint64_t v40;
    uint64_t v42;
    uint64_t v43;
    uint64_t v45;
    uint64_t v46;
    uint64_t v47;
    uint64_t v49;
    uint64_t v50;
    uint64_t v52;
    uint64_t v53;
    uint64_t v54;
    uint64_t v56;
    v1 = i32(self + 8);
    v2 = 0 - v1;
    if (v1 > 0) {
        v3 = self + 0x10;
        v4 = v2 & 3;
        v5 = v1;
        if (v4 != 0) {
            if (v4 < 3) {
                if (v4 < 2) {
                    v10 = u64(self + 0x18);
                    v11 = u64(self + 0x20);
                    v12 = u64(self + 0x28);
                    u64(b) = u64(self + 0x10);
                    u64(b + 8) = v10;
                    u64(b + 0x10) = v11;
                    u64(b + 0x18) = v12;
                    v15 = u64(self + 0x38);
                    v16 = u64(self + 0x40);
                    u64(b + 0x20) = u64(self + 0x30);
                    u64(b + 0x28) = v15;
                    u64(b + 0x30) = v16;
                    v3 = self + 0x48;
                    b += 0x38;
                    v5 = v1 - 1;
                }
                v18 = u64(v3 + 8);
                v19 = u64(v3 + 0x10);
                v20 = u64(v3 + 0x18);
                u64(b) = u64(v3);
                u64(b + 8) = v18;
                u64(b + 0x10) = v19;
                u64(b + 0x18) = v20;
                v22 = u64(v3 + 0x28);
                v23 = u64(v3 + 0x30);
                u64(b + 0x20) = u64(v3 + 0x20);
                u64(b + 0x28) = v22;
                u64(b + 0x30) = v23;
                --v5;
                b += 0x38;
                v3 += 0x38;
            }
            v25 = u64(v3 + 8);
            v26 = u64(v3 + 0x10);
            v27 = u64(v3 + 0x18);
            u64(b) = u64(v3);
            u64(b + 8) = v25;
            u64(b + 0x10) = v26;
            u64(b + 0x18) = v27;
            v2 = u64(v3 + 0x28);
            v29 = u64(v3 + 0x30);
            u64(b + 0x20) = u64(v3 + 0x20);
            u64(b + 0x28) = v2;
            u64(b + 0x30) = v29;
            --v5;
            b += 0x38;
            v3 += 0x38;
            if (v5 == 0) goto L20D100;
        }
        for (;;) {
            v31 = u64(v3 + 8);
            v32 = u64(v3 + 0x10);
            v33 = u64(v3 + 0x18);
            u64(b) = u64(v3);
            u64(b + 8) = v31;
            u64(b + 0x10) = v32;
            u64(b + 0x18) = v33;
            v35 = u64(v3 + 0x28);
            v36 = u64(v3 + 0x30);
            u64(b + 0x20) = u64(v3 + 0x20);
            u64(b + 0x28) = v35;
            u64(b + 0x30) = v36;
            v5 -= 4;
            v38 = u64(v3 + 0x40);
            v39 = u64(v3 + 0x48);
            v40 = u64(v3 + 0x50);
            u64(b + 0x38) = u64(v3 + 0x38);
            u64(b + 0x40) = v38;
            u64(b + 0x48) = v39;
            u64(b + 0x50) = v40;
            v42 = u64(v3 + 0x60);
            v43 = u64(v3 + 0x68);
            u64(b + 0x58) = u64(v3 + 0x58);
            u64(b + 0x60) = v42;
            u64(b + 0x68) = v43;
            v45 = u64(v3 + 0x78);
            v46 = u64(v3 + 0x80);
            v47 = u64(v3 + 0x88);
            u64(b + 0x70) = u64(v3 + 0x70);
            u64(b + 0x78) = v45;
            u64(b + 0x80) = v46;
            u64(b + 0x88) = v47;
            v49 = u64(v3 + 0x98);
            v50 = u64(v3 + 0xA0);
            u64(b + 0x90) = u64(v3 + 0x90);
            u64(b + 0x98) = v49;
            u64(b + 0xA0) = v50;
            v52 = u64(v3 + 0xB0);
            v53 = u64(v3 + 0xB8);
            v54 = u64(v3 + 0xC0);
            u64(b + 0xA8) = u64(v3 + 0xA8);
            u64(b + 0xB0) = v52;
            u64(b + 0xB8) = v53;
            u64(b + 0xC0) = v54;
            v2 = u64(v3 + 0xD0);
            v56 = u64(v3 + 0xD8);
            u64(b + 0xC8) = u64(v3 + 0xC8);
            u64(b + 0xD0) = v2;
            u64(b + 0xD8) = v56;
            b += 0xE0;
            v3 += 0xE0;
            if (v5 == 0) break;
        }
    }
L20D100:
    i32(c) = v1;
    return ret(v2);
}
DECOMP_PORT(0020CD88, kDiffNoResult)

static void decomp_0020D110(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0020D110, kDiffNoResult)

static void decomp_0020D118(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v4 = call(f_0034D060, 0x20D128, self);
    int32_t v7 = i32(v4 + 8);
    int32_t i = 0;
    if (v7 > 0) {
        int32_t v9 = i32(v4 + 0xC);
        int32_t v10 = i * 4;
        for (;;) {
            v14 = i32(v10 + v9);
            if (i32(v14) == 0x4D52424E) return ret(v14);
            ++i;
            v10 = i * 4;
            if (i >= v7) break;
        }
    }
    v14 = 0;
    return ret(v14);
}
DECOMP_PORT(0020D118, 0)
