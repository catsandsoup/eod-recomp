// Parts of a track that wobble or move, and the light and height of its ground.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00101478(void), f_00119290(void), f_0012DC30(void), f_0012E870(void), f_00132638(void), f_001326F8(void), f_002110D8(void);
void f_00211410(void), f_002114D0(void), f_00213CA8(void), f_00213D60(void), f_00221A18(void), f_00223D00(void), f_00224E20(void);
void f_00224E48(void), f_00224FA8(void), f_002251D8(void), f_00225330(void), f_00225450(void), f_002256A8(void), f_00226138(void);
void f_00226148(void), f_00226258(void), f_002263B8(void), f_002268D8(void), f_00226C18(void), f_00226F40(void), f_002271D0(void);
void f_00227768(void), f_00227AE0(void), f_0030B108(void), f_00331DF0(void), f_00331E48(void), f_0034CB98(void), f_0034CC98(void);
void f_0034E788(void), f_0034E7E8(void), f_003591D0(void), f_00359280(void), f_003A3CC8(void), f_003A5ECC(void), f_003A5FD0(void);
void f_003A6130(void), f_003A778C(void);
}

using namespace decomp_lang;

static void decomp_00225330(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = 0x4F425354;
    i32(frame.sp + 4) = 0x74;
    f32(frame.sp + 0x14) = 806234.8f;
    f32(frame.sp + 8) = 3000.0f;
    Num r22 = f32(self + 0x44);
    f32(frame.sp + 0xC) = 806234.8f;
    f32(frame.sp + 0x10) = 806234.8f;
    i32(frame.sp + 0x54) = 0;
    Num r25 = f32(self + 0x3C);
    Num r26 = f32(self + 0x40);
    uint64_t v28 = u64(self + 0x14);
    uint64_t v29 = u64(self + 0x1C);
    uint64_t v30 = u64(self + 0x24);
    u64(frame.sp + 0x18) = u64(self + 0xC);
    u64(frame.sp + 0x20) = v28;
    u64(frame.sp + 0x28) = v29;
    u64(frame.sp + 0x30) = v30;
    uint64_t v32 = u64(self + 0x34);
    u64(frame.sp + 0x38) = u64(self + 0x2C);
    u64(frame.sp + 0x40) = v32;
    i32(frame.sp + 0x48) = 0x6E;
    f32(frame.sp + 0x4C) = 2.0f;
    i32(frame.sp + 0x50) = 6;
    f32(frame.sp + 0x58) = r25;
    f32(frame.sp + 0x5C) = r26;
    f32(frame.sp + 0x60) = r22;
    int32_t v33 = call(f_0012E870, 0x225428, 0x40, 0x408550 /* "WobbleObject" */);
    int32_t v39 = call(f_00213CA8, 0x225438, v33, frame.sp, i32(b + 4));
    return ret(call(f_002110D8, 0x225440, v39));
}
DECOMP_PORT(00225330, 0)

static void decomp_00225450(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0034CB98, 0x225474, i32(b + 4), frame.sp);
    f32(frame.sp + 0x28) = 900.0f;
    i32(frame.sp + 0x44) = 0;
    f32(frame.sp + 0x6C) = 1.0f;
    f32(frame.sp + 0x38) = 1.0f;
    i32(frame.sp + 0x3C) = 0;
    i32(frame.sp + 0x40) = 0;
    f32(frame.sp + 0x48) = 1.0f;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x50) = 0;
    i32(frame.sp + 0x54) = 0;
    f32(frame.sp + 0x58) = 1.0f;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x20) = 0x4F425354;
    i32(frame.sp + 0x24) = 0x74;
    i32(frame.sp + 0x68) = 0x6B;
    i32(frame.sp + 0x70) = 8;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x5C) = 0;
    i32(frame.sp + 0x64) = 0;
    int32_t v31 = i32(b + 0x28);
    u64(frame.sp + 0x5C) = u64(b + 0x20);
    i32(frame.sp + 0x64) = v31;
    Num r42 = f32(self + 0x10);
    f32(frame.sp + 0x7C) = f32(self + 0xC);
    f32(frame.sp + 0x60) = f32(frame.sp + 0x60) + 0.3048f;
    f32(frame.sp + 0x78) = (f32(frame.sp + 0xC) - f32(frame.sp + 8)) * 0.8f;
    f32(frame.sp + 0x80) = r42;
    int32_t v44 = i32(self + 0x1C);
    u64(frame.sp + 0x50) = u64(self + 0x14);
    i32(frame.sp + 0x58) = v44;
    i32(frame.sp + 0x44) = 0;
    f32(frame.sp + 0x48) = 1.0f;
    i32(frame.sp + 0x4C) = 0;
    Num r46 = f32(frame.sp + 0x58);
    Num r47 = f32(frame.sp + 0x54);
    Num r48 = f32(frame.sp + 0x4C);
    Num r50 = 1.0f * r46 - r48 * r47;
    Num r51 = f32(frame.sp + 0x50);
    Num r52 = f32(frame.sp + 0x44);
    Num r54 = r48 * r51 - r52 * r46;
    Num r56 = r52 * r47 - 1.0f * r51;
    Num r58 = r51 * r54 - r47 * r50;
    Num r59 = f32(frame.sp + 0x28);
    Num r61 = r46 * r50 - r51 * r56;
    Num r63 = r47 * r56 - r46 * r54;
    Num r73 = rsqrt(1.0f, r63 * r63 + r61 * r61 + r58 * r58);
    Num r78 = r61 * r73;
    Num r84 = rsqrt(1.0f, r50 * r50 + r54 * r54 + r56 * r56);
    Num r89 = r59 * 397.74252f * 0.125f;
    f32(frame.sp + 0x48) = r78;
    f32(frame.sp + 0x4C) = r58 * r73;
    f32(frame.sp + 0x30) = r89;
    f32(frame.sp + 0x40) = r56 * r84;
    f32(frame.sp + 0x7C) = f32(frame.sp + 0x7C) * 1.05f;
    f32(frame.sp + 0x78) = f32(frame.sp + 0x78) * r78;
    f32(frame.sp + 0x34) = r59 * 773.9855f * 0.125f;
    f32(frame.sp + 0x44) = r63 * r73;
    f32(frame.sp + 0x38) = r50 * r84;
    f32(frame.sp + 0x3C) = r54 * r84;
    f32(frame.sp + 0x2C) = r89;
    int32_t v97 = call(f_0012E870, 0x225678, 0x40, 0x408550 /* "WobbleObject" */);
    int32_t v103 = call(f_00213CA8, 0x225688, v97, frame.sp + 0x20, i32(b + 4));
    return ret(call(f_002110D8, 0x225690, v103));
}
DECOMP_PORT(00225450, 0)

static void decomp_002256A8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    f32(frame.sp + 8) = 50000.0f;
    i32(frame.sp) = 0x4F425354;
    i32(frame.sp + 4) = 0x74;
    i32(frame.sp + 0x48) = 0x6E;
    i32(frame.sp + 0x50) = 9;
    f32(frame.sp + 0x4C) = 1.0f;
    i32(frame.sp + 0x54) = 0;
    uint64_t v25 = u64(self + 0x14);
    uint64_t v26 = u64(self + 0x1C);
    uint64_t v27 = u64(self + 0x24);
    u64(frame.sp + 0x18) = u64(self + 0xC);
    u64(frame.sp + 0x20) = v25;
    u64(frame.sp + 0x28) = v26;
    u64(frame.sp + 0x30) = v27;
    uint64_t v29 = u64(self + 0x34);
    u64(frame.sp + 0x38) = u64(self + 0x2C);
    u64(frame.sp + 0x40) = v29;
    Num r38 = f32(self + 0x40);
    f32(frame.sp + 0x58) = f32(self + 0x3C);
    Num r39 = f32(frame.sp + 8) * 2149.9595f * 0.125f;
    f32(frame.sp + 0x5C) = r38;
    f32(frame.sp + 0x14) = r39;
    f32(frame.sp + 0xC) = r39;
    f32(frame.sp + 0x10) = r39;
    int32_t v40 = call(f_0012E870, 0x2257BC, 0x40, 0x408550 /* "WobbleObject" */);
    int32_t v46 = call(f_00213CA8, 0x2257CC, v40, frame.sp, i32(b + 4));
    call(f_002110D8, 0x2257D4, v46);
    int32_t v53 = i32(self + 0x44);
    if (v53 != 0) v53 = call(f_0030B108, 0x2257EC, self + 0xC, Num(f32(self + 0x3C)));
    return ret(v53);
}
DECOMP_PORT(002256A8, 0)

static void decomp_00225808(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = i32(self + 4);
    uint64_t v7 = (uint32_t)v6 < (uint32_t)8;
    if (v7 != 0) {
        if (v6 == 1) {
            int32_t v78 = i32(b + 4);
            i32(frame.sp) = 0x574F424C;
            i32(frame.sp + 4) = 0x2C;
            f32(frame.sp + 8) = 20000.0f;
            f32(frame.sp + 0xC) = 500.0f;
            f32(frame.sp + 0x14) = 500.0f;
            f32(frame.sp + 0x10) = 500.0f;
            i32(frame.sp + 0x1C) = 0;
            call(f_0034CB98, 0x2258A0, v78, frame.sp + 0x30);
            i32(frame.sp + 0x50) = 0;
            f32(frame.sp + 0x58) = f32(frame.sp + 0x40);
            i32(frame.sp + 0x54) = 0;
            int32_t v88 = i32(b + 0x14);
            u64(frame.sp + 0x20) = u64(frame.sp + 0x50);
            i32(frame.sp + 0x28) = i32(frame.sp + 0x58);
            i32(frame.sp + 0x18) = v88;
            int32_t v91 = call(f_0012E870, 0x2258E0, 0x40, 0x408550 /* "WobbleObject" */);
            int32_t v97 = call(f_00213CA8, 0x2258F0, v91, frame.sp, i32(b + 4));
            v7 = call(f_002110D8, 0x2258F8, v97);
        } else if (v6 == 2) {
            v7 = call(f_00224FA8, 0x22590C, self, b);
        } else if (v6 == 3) {
            v7 = call(f_002251D8, 0x225920, kKeep, b);
        } else if (v6 == 4) {
            v7 = call(f_00225450, 0x225934, self, b);
        } else if (v6 == 5) {
            v7 = call(f_00225330, 0x225948, self, b);
        } else if (v6 == 6) {
            f32(frame.sp + 0x68) = 3000.0f;
            i32(frame.sp + 0x60) = 0x4F425354;
            i32(frame.sp + 0x64) = 0x74;
            i32(frame.sp + 0xB4) = 0;
            Num r43 = f32(frame.sp + 0x68) * 2149.9595f * 0.125f;
            Num r44 = f32(self + 0x3C);
            Num r45 = f32(self + 0x40);
            f32(frame.sp + 0x74) = r43;
            f32(frame.sp + 0x6C) = r43;
            f32(frame.sp + 0x70) = r43;
            uint64_t v47 = u64(self + 0x14);
            uint64_t v48 = u64(self + 0x1C);
            uint64_t v49 = u64(self + 0x24);
            u64(frame.sp + 0x78) = u64(self + 0xC);
            u64(frame.sp + 0x80) = v47;
            u64(frame.sp + 0x88) = v48;
            u64(frame.sp + 0x90) = v49;
            v7 = u64(self + 0x34);
            u64(frame.sp + 0x98) = u64(self + 0x2C);
            u64(frame.sp + 0xA0) = v7;
            i32(frame.sp + 0xB0) = 7;
            i32(frame.sp + 0xA8) = 0x6E;
            f32(frame.sp + 0xAC) = 2.0f;
            f32(frame.sp + 0xB8) = r45;
            f32(frame.sp + 0xBC) = r44;
        } else if (v6 == 7) {
            v7 = call(f_002256A8, 0x225A48, self, b);
        } else {
            v7 = call(f_00224E48, 0x225850, self, b);
        }
    }
    return ret(v7);
}
DECOMP_PORT(00225808, 0)

static void decomp_00225A58(void) {
    Frame frame(0x10);
    call(f_00119290, 0x225A6C, 0x4964A0);
    Num r12 = f32(0x3F0FF4);
    f32(0x496494) = r12;
    f32(0x496490) = 0.78539824f;
    f32(0x496498) = r12;
    return ret_f(r12, 0x490000);
}
DECOMP_PORT(00225A58, kDiffFloatRet)

static void decomp_00225AA8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v44;
    call(f_003A5FD0, 0x225AD0, frame.sp, 0, 0x24);
    i32(frame.sp + 4) = 0x24;
    i32(frame.sp) = 0x50575255;
    int32_t v20 = i32(b + 8);
    u64(frame.sp + 8) = u64(b);
    i32(frame.sp + 0x10) = v20;
    call(f_003A778C, 0x225B08, frame.sp + 0x14, self);
    if (call(f_001326F8, 0x225B18, 0x408580 /* "health.mod" */) == 0) {
        v44 = call(f_00331E48, 0x225B5C, 0x4085A0 /* "dyno: powerup model %s doesn't exist!" */, 0x408580 /* "health.mod" */);
    } else {
        int32_t v34 = call(f_0012E870, 0x225B2C, 0x40, 0x408590 /* "PwrupWob" */);
        int32_t v40 = call(f_00213D60, 0x225B3C, v34, frame.sp, 0x408580 /* "health.mod" */);
        v44 = call(f_002110D8, 0x225B44, v40);
    }
    return ret(v44);
}
DECOMP_PORT(00225AA8, 0)

static void decomp_00225B70(void) {
    Frame frame(0x10);
    call(f_00119290, 0x225B84, 0x4964B0);
    i32(0x4964A8) = (int32_t)0xFFFF0000u;
    return ret((int32_t)0xFFFF0000u);
}
DECOMP_PORT(00225B70, 0)

static void decomp_00225BA0(void) {
    Frame frame(0x10);
    return ret(call(f_00221A18, 0x225BB0));
}
DECOMP_PORT(00225BA0, 0)

static void decomp_00225BC0(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x225BD8, 0x2D18, 0x408678 /* "AnimTMH" */);
    int32_t v12 = v6 + 8;
    int32_t v14 = 0x1F;
    i32(v6) = 0x408680;
    for (;;) {
        i32(v12 + 8) = 0;
        i32(v12 + 4) = 0;
        i32(v12 + 0x14C) = 0;
        i32(v12 + 0x170) = 0;
        i32(v12 + 0x16C) = 0;
        i32(v12 + 0x2B4) = 0;
        i32(v12 + 0x2D8) = 0;
        int32_t v21 = setup_fix(v12 + 0x9D8);
        i32(v12 + 0x2D4) = 0;
        v14 -= 8;
        i32(v12 + 0x41C) = 0;
        i32(v12 + 0x440) = 0;
        i32(v12 + 0x43C) = 0;
        i32(v12 + 0x584) = 0;
        i32(v12 + 0x5A8) = 0;
        i32(v12 + 0x5A4) = 0;
        i32(v12 + 0x6EC) = 0;
        i32(v12 + 0x710) = 0;
        i32(v12 + 0x70C) = 0;
        i32(v12 + 0x854) = 0;
        i32(v12 + 0x878) = 0;
        i32(v12 + 0x874) = 0;
        i32(v12 + 0x9BC) = 0;
        i32(v12) = 0;
        i32(v12 + 0x168) = 0;
        i32(v12 + 0x2D0) = 0;
        i32(v12 + 0x438) = 0;
        i32(v12 + 0x5A0) = 0;
        i32(v12 + 0x708) = 0;
        i32(v12 + 0x870) = 0;
        i32(setup_fix(v12 + 0x9D8)) = 0;
        i32(v21 + 0x14C) = 0;
        v12 += 0xB40;
        i32(v21 + 8) = 0;
        i32(v21 + 4) = 0;
        if (v14 == -1) {
            i32(v6 + 0x2D08) = 0;
            i32(v6 + 0x2D14) = 0;
            i32(v6 + 0x2D0C) = 0;
            i32(v6 + 4) = 0;
            return ret(v6);
        }
    }
}
DECOMP_PORT(00225BC0, 0)

static void decomp_00225CC0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    if (i32(self + 4) == 0) {
        int32_t v22 = call(f_0012E870, 0x225D0C, 0xC208, 0x408670 /* "ml_obj" */);
        i32(v22) = 0x4086B0;
        call(f_003A5FD0, 0x225D2C, v22 + 4, 0, 0xC200);
        i32(self + 4) = v22;
        i32(v22 + 0xC204) = 0;
        call(f_00359280, 0x225D48, b, v22);
    }
    return tail(frame, f_00226258, i32(self + 4), d, i32(c + 0x14), c + 0x2C);
}
DECOMP_PORT(00225CC0, 0)

static void decomp_00225D80(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x2D08);
    int32_t i = 0;
    if (v8 > 0) {
        int32_t v10 = self + 8;
        for (;;) {
            ++i;
            call(f_00226148, 0x225DB4, v10);
            v8 = i < i32(self + 0x2D08);
            v10 += 0x168;
            if (v8 == 0) break;
        }
    }
    return ret(v8);
}
DECOMP_PORT(00225D80, 0)

static void decomp_00225DE0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v53;
    int32_t i = 0;
    int32_t v12 = call(f_00211410, 0x225E0C);
    i32(self + 0x2D10) = i32(v12 + 0x20) == 1;
    Num r20 = call_f(f_002114D0, 0x225E20);
    int32_t v21 = i32(self + 0x2D08);
    Num r22 = r20;
    if (v21 > 0) {
        v21 = 0x168;
        for (;;) {
            int32_t v27 = i * v21;
            int32_t v32 = call(f_002263B8, 0x225E54, self, i32(self + v27 + 0x16C));
            if (v32 == 0) {
                r20 = f32(v27 + self + 8);
            } else if (i32(v27 + self + 0x164) != 0) {
                r20 = f32(v27 + self + 8);
            } else {
                call(f_00226138, 0x225E78, v27 + self + 8, r22);
                r20 = f32(v27 + self + 8);
            }
            i32(v27 + self + 0x164) = v32;
            if (r22 < r20) f32(v27 + self + 8) = r22;
            if (i32(v27 + self + 0x164) == 0) {
                v53 = i32(self + 0x2D08);
            } else {
                int32_t v44 = i32(v27 + self + 0x10);
                Num r45 = f32(v27 + self + 8);
                r20 = r22 - r45;
                Num r48 = f32(v27 + self + v44 * 0x10 + 0x1C);
                if (r48 < r20) {
                    r20 = r45 + r48;
                    i32(v27 + self + 0x10) = v44 + 1;
                    f32(v27 + self + 8) = r20;
                    if (v44 + 1 >= i32(v27 + self + 0xC)) i32(v27 + self + 0x10) = 0;
                }
                v53 = i32(self + 0x2D08);
            }
            ++i;
            v21 = 0x168;
            if (i >= v53) break;
        }
    }
    return ret_f(r20, v21);
}
DECOMP_PORT(00225DE0, kDiffFloatRet)

static void decomp_00225F18(void) {
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v1;
    int32_t v2;
    int32_t v3;
    v1 = i32(self + 0x2D08);
    v2 = v1;
    if (v1 > 0) {
        v1 = 0 - v2;
        v3 = v1 & 3;
        if (v3 == 0) {
            v8 = v2 - 4;
L225F64:
            for (;;) {
                if (v8 != 0) break;
                return ret(v1);
            }
        } else {
            v1 = 1;
            if (v3 < 3) {
                v1 = v1 < v3;
                v2 = (v1 == 0 ? v2 - 1 : v2) - 1;
            }
            v8 = v2 - 1;
            if (v8 == 0) return ret(v1);
        }
        v8 -= 4;
        goto L225F64;
    }
    return ret(v1);
}
DECOMP_PORT(00225F18, 0)

static void decomp_00225F88(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13;
    int32_t v15;
    Num r17;
    int32_t v22;
    int32_t v23;
    int32_t v27;
    int32_t v29;
    int32_t v30;
    int32_t v32;
    int32_t v35;
    int32_t v36;
    int32_t v41;
    int32_t v49;
    uint64_t v51;
    int32_t v54;
    uint64_t v56;
    int32_t v59;
    if ((uint32_t)u8(b + 0x35) >= (uint32_t)0x20) {
        v59 = call(f_00331DF0, 0x226104, 0x408628 /* "track anim: I can only have %d anims.  Tell broske to give y" */, 0x20, b);
    } else {
        v13 = u8(b + 0x35);
        v15 = i32(self + 0x2D08);
        r17 = f32(b + 0x38);
        i32(frame.sp) = b;
        i32(self + 0x2D08) = v13 + 1 >= v15 ? v13 + 1 : v15;
        f32(frame.sp + 8) = r17;
        v22 = u8(b + 0x35);
        v23 = i32(b + 0x14);
        v27 = u8(b + 0x34);
        i32(frame.sp + 4) = v23;
        i8(frame.sp + 0xC) = v27;
        v29 = self + v22 * 0x168 + 8;
        if (!(0.0f < r17)) {
            v56 = u64(frame.sp + 8);
            u64(v29 + 0x14C) = u64(frame.sp);
            u64(v29 + 0x154) = v56;
        } else {
            v30 = i32(v29 + 4);
            if ((uint32_t)v30 >= (uint32_t)0x14) {
                v54 = i32(b + 0x2C);
                goto L2260DC;
            }
            v32 = 0;
            if (v30 <= 0) {
                v35 = 0;
            } else {
                v35 = 0;
                if (v23 >= i32(v29 + 0x10)) {
                    v36 = v29 + 0x10;
                    ++v32;
                    for (;;) {
                        v35 = v32 * 0x10;
                        if (v32 >= v30) goto L226068;
                        if (v23 < i32(v36 + v35)) {
                            v41 = v30 - v32;
                            goto L226070;
                        }
                        ++v32;
                    }
                }
            }
            v36 = v29 + 0x10;
L226068:
            v41 = v30 - v32;
L226070:
            call(f_003A5ECC, 0x226084, v36 + v35 + 0xC, v29 + v35 + 0xC, v41 * 0x10);
            v49 = v35 + v29;
            v51 = u64(frame.sp + 8);
            u64(v49 + 0xC) = u64(frame.sp);
            u64(v49 + 0x14) = v51;
            i32(v29 + 4) = i32(v29 + 4) + 1;
        }
        v54 = i32(b + 0x2C);
L2260DC:
        v59 = v54 != 1;
        i32(v29 + 0x164) = i32(b + 0x30);
        i32(v29 + 0x160) = v59;
    }
    return ret(v59);
}
DECOMP_PORT(00225F88, 0)

static void decomp_00226120(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226120, 0)

static void decomp_00226128(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 4) = 0;
    return;
}
DECOMP_PORT(00226128, 0)

static void decomp_00226130(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00226130, 0)

static void decomp_00226138(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    f32(self) = x0;
    i32(self + 8) = 0;
    return;
}
DECOMP_PORT(00226138, kDiffNoResult)

static void decomp_00226148(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v11;
    if (i32(self + 0x15C) == 0) {
        v10 = i32(self + 0x14C);
        v11 = v10 == 0 ? 0 : self + 0x14C;
    } else {
        v10 = i32(self + 8) * 0x10 + 0xC;
        v11 = self + v10;
    }
    if (v11 != 0) {
        call(f_0034CC98, 0x226198, i32(i32(v11) + 4));
        v10 = self + 0x14C;
        if (i32(self + 0x160) != 0 && v11 != v10) {
            Num r24 = call_f(f_002114D0, 0x2261B4);
            call(f_0034E788, 0x226200, Num(0.99f - max(0.0f, min((r24 - f32(self)) / (f32(v11 + 8) * 0.25f), 0.98f))));
            int32_t v45 = i32(self + 4);
            call(f_0034CC98, 0x226230, i32(i32(self + modulo(i32(self + 8) + v45 - 1, v45) * 0x10 + 0xC) + 4));
            return tail(frame, f_0034E7E8);
        }
    }
    return ret(v10);
}
DECOMP_PORT(00226148, kDiffNoResult)

static void decomp_00226258(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v45;
    if ((uint32_t)u8(d + 9) >= (uint32_t)0x20) call(f_00331DF0, 0x22629C, 0x4085E0 /* "anim: more than %d anims" */, u8(d + 9), c, d);
    int32_t v24 = u8(d + 9);
    int32_t v27 = i32(self + 0xC204);
    i32(self + 0xC204) = v27 >= v24 + 1 ? v27 : v24 + 1;
    int32_t v31 = u8(d + 9);
    int32_t v36 = self + v31 * 0x610 + 4;
    int32_t v37 = i32(v36 + 0x600);
    if (v37 < 0x80) {
        v45 = i32(d + 4);
    } else {
        call(f_00331DF0, 0x2262F0, 0x408600 /* "anim: more than %d objs in group %d" */, 0x80, v31);
        v37 = i32(v36 + 0x600);
        v45 = i32(d + 4);
    }
    i32(v36 + 0x600) = v37 + 1;
    i32(v36 + 0x60C) = v45;
    Num r51 = f32(d + 0xC);
    int32_t v57 = v37 * 0xC + v36;
    i32(v57 + 4) = c;
    i16(v57 + 8) = b;
    f32(v57) = r51;
    i8(v57 + 0xA) = u8(d + 8);
    return tail(frame, f_003A6130, v36, i32(v36 + 0x600), 0xC, 0x2263D8);
}
DECOMP_PORT(00226258, 0)

static void decomp_00226358(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v3 = i32(self);
    return ret(call_at(i32(v3 + 0x28), 0x226378, self, c, b, kKeep, v3));
}
DECOMP_PORT(00226358, 0)

static void decomp_00226388(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226388, 0)

static void decomp_00226390(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4084B0;
    if ((b & 1) == 0) return ret(0x4084B0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00226390, 0)

static void decomp_002263B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b != 1) return ret(1);
    return ret(i32(self + 0x2D10));
}
DECOMP_PORT(002263B8, 0)

static void decomp_002263D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = 1;
    if (!(f32(self) < 0.0f)) v4 = 0;
    Num r6 = f32(b);
    int32_t v8 = 1;
    if (!(r6 < 0.0f)) v8 = 0;
    if (v4 == v8) return ret_f(r6, i32(b + 4) - i32(self + 4));
    return ret_f(r6, v4 == 0 ? 1 : -1);
}
DECOMP_PORT(002263D8, kDiffFloatRet)

static void decomp_00226430(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v66;
    int32_t v67;
    int32_t v75;
    int32_t v76;
    int32_t v18;
    int32_t v84;
    int32_t v21;
    Num r26;
    int32_t v30;
    int32_t v31;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v48;
    Num r50;
    int32_t v52;
    Num r57;
    v18 = call(f_00211410, 0x226470);
    v21 = i32(v18 + 0x20);
    r26 = call_f(f_002114D0, 0x226480);
    v30 = i32(self + 0xC204);
    v31 = 0;
    if (v30 > 0) {
        v30 = 0x610;
        for (;;) {
            v39 = self + v31 * v30 + 4;
            v40 = i32(v39 + 0x600);
            v41 = v40;
            if (v40 == 0) {
                v48 = v31 + 1;
            } else {
                if ((i32(v39 + 0x60C) == 1 ? v21 == 1 : 1) != 0) {
                    r50 = f32(v39 + 0x608);
                    if (!(r26 < r50)) {
                        v52 = i32(v39 + 0x604);
                        if (v52 >= 0) {
                            r57 = f32(v52 * 0xC + v39);
                            if (!(r57 < 0.0f)) {
                                if (r57 < r26 - r50) {
                                    f32(v39 + 0x608) = r26;
                                    i32(v39 + 0x604) = v52 + 1;
                                    if (v52 + 1 >= v40) {
                                        v48 = v31 + 1;
                                        goto L2265BC;
                                    }
                                }
                                v48 = v31 + 1;
                                goto L2265C8;
                            }
                        }
                    }
                    i32(v39 + 0x604) = 0;
                    if (v41 > 0) {
                        v48 = v31 + 1;
                        if (f32(v39) < 0.0f) {
                            v66 = i32(v39 + 0x604);
                            for (;;) {
                                v67 = v66 + 1;
                                i32(v39 + 0x604) = v67;
                                if (v67 >= v40) goto L226590;
                                if (!(f32(v67 * 0xC + v39) < 0.0f)) {
                                    f32(v39 + 0x608) = r26;
                                    goto L2265C8;
                                }
                                v66 = i32(v39 + 0x604);
                            }
                        }
                    }
                    v48 = v31 + 1;
L226590:
                    f32(v39 + 0x608) = r26;
                    goto L2265C8;
                }
                v48 = v31 + 1;
                if (!(f32(v39) < 0.0f)) {
                    i32(v39 + 0x604) = -1;
                    goto L2265C8;
                }
L2265BC:
                i32(v39 + 0x604) = 0;
L2265C8:
                v75 = 0;
                if (v41 > 0) {
                    v76 = v39 + 8;
                    for (;;) {
                        if (i32(v39 + 0x604) == v75) {
                            ++v75;
                        } else {
                            call(f_003591D0, 0x2265F0, b, u16(v76));
                            v40 = i32(v39 + 0x600);
                            ++v75;
                        }
                        v76 += 0xC;
                        if (v75 >= v40) {
                            v84 = i32(self + 0xC204);
                            goto L226614;
                        }
                    }
                }
            }
            v84 = i32(self + 0xC204);
L226614:
            v31 = v48;
            v30 = 0x610;
            if (v31 >= v84) break;
        }
    }
    return ret(v30);
}
DECOMP_PORT(00226430, 0)

static void decomp_00226660(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00224E20, self, b);
}
DECOMP_PORT(00226660, 0)

static void decomp_00226668(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226668, 0)

static void decomp_00226670(void) {
    return ret(-1);
}
DECOMP_PORT(00226670, 0)

static void decomp_00226678(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4084E0;
    if ((b & 1) == 0) return ret(0x4084E0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00226678, 0)

static void decomp_002266A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002266A0, 0)

static void decomp_002266A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002266A8, 0)

static void decomp_002266B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002266B0, 0)

static void decomp_002266B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002266B8, 0)

static void decomp_002266C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002266C0, 0)

static void decomp_002266C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002266C8, 0)

static void decomp_002266D0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2266E4, 0x4964B8));
}
DECOMP_PORT(002266D0, 0)

static void decomp_002266F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002266F0, 0)

static void decomp_002266F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002266F8, kDiffNoResult)

static void decomp_00226700(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226700, kDiffNoResult)

static void decomp_00226708(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226708, kDiffNoResult)

static void decomp_00226710(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226710, kDiffNoResult)

static void decomp_00226718(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226718, kDiffNoResult)

static void decomp_00226720(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x226734, 0x4964C0));
}
DECOMP_PORT(00226720, 0)

static void decomp_00226740(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226740, kDiffNoResult)

static void decomp_00226748(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226748, kDiffNoResult)

static void decomp_00226750(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226750, 0)

static void decomp_00226758(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226758, kDiffNoResult)

static void decomp_00226760(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00226760, kDiffNoResult)

static void decomp_00226768(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v44;
    int32_t v4 = i32(0x3C39D4);
    i32(frame.sp + 4) = 0;
    i32(frame.sp) = 0;
    i32(frame.sp + 8) = 0;
    if (v4 == 0) {
        i32(0x3D2098) = call(f_00132638, 0x2267C8, self, 0x53434F4C, frame.sp, frame.sp + 4, 0, frame.sp + 8);
    } else {
        i32(0x3D2098) = call(f_00101478, 0x22679C);
    }
    int32_t v23 = i32(0x3D2098);
    int32_t v24 = i32(frame.sp + 8);
    if (v23 == 0) {
        call(f_00331DF0, 0x2268A8, 0x408738 /* "SeqCol file not found: %s" */, self, v23);
    } else {
        int32_t v25 = i32(frame.sp);
        if (v24 != 0) {
            if (v25 != 4) {
                call(f_00331DF0, 0x2267F8, 0x408710 /* "bad scol version, run mkworld for %s" */, self, v23);
                v23 = i32(0x3D2098);
            }
            int32_t i = 0;
            i32(v23 + 4) = v23 + i32(v23 + 4);
            i32(v23 + 8) = v23 + i32(v23 + 8);
            if (i32(v23) <= 0) {
                v44 = i32(0x3D2098);
            } else {
                for (;;) {
                    ++i;
                    if (i >= i32(i32(0x3D2098))) {
                        v44 = i32(0x3D2098);
                        break;
                    }
                }
            }
            int32_t v45 = i32(v44);
            int32_t j = 0;
            if (v45 > 0) {
                for (;;) {
                    ++j;
                    if (j >= v45) break;
                }
            }
        }
    }
    i32(0x4964D8) = 0;
    i32(0x3D209C) = 1;
    i32(0x4964DC) = 0;
    return ret(1);
}
DECOMP_PORT(00226768, kDiffNoResult)

static void decomp_002268D8(void) {
    Frame frame(0x440);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v129;
    int32_t v130;
    int32_t v9;
    int32_t v75;
    int32_t i;
    int32_t v15;
    int32_t v78;
    int32_t v79;
    int32_t v18;
    int32_t v80;
    int32_t v81;
    int32_t v82;
    int32_t v22;
    int32_t v83;
    int32_t v29;
    int32_t v32;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v102;
    int32_t v41;
    int32_t v105;
    int32_t v106;
    int32_t v44;
    int32_t v49;
    int32_t v51;
    int32_t v55;
    int32_t v126;
    v9 = (int16_t)b;
    i = 0;
    i32(0x4964D0) = 0;
    v15 = 0;
    i16(frame.sp + 0x3F0) = -1;
    i16(frame.sp + 0x3F2) = -1;
    if (v9 != -1) {
        i16(frame.sp) = v9;
        i16(frame.sp + 2) = -1;
        i32(0x4964D0) = 1;
    }
    v18 = i32(0x3D2098);
    for (;;) {
        ++i;
        v22 = i32(0x4964D0);
        if (i32(v18) * 2 < i || v22 + 2 >= 0xFA) {
            v130 = call(f_00226F40, 0x226968, self);
            break;
        }
        i32(0x4964D0) = v22 - 1;
        if (v22 - 1 < 0) {
            v15 = 1;
            i16(frame.sp + 0x3F0) = -1;
            v32 = u16(frame.sp + 0x3F0);
        } else {
            v29 = v22 * 4 + frame.sp - 4;
            i16(frame.sp + 0x3F0) = u16(v29);
            i16(frame.sp + 0x3F2) = u16(v29 + 2);
            v32 = u16(frame.sp + 0x3F0);
        }
        v37 = v32 << 0x10;
        v38 = v37 >> 0x10;
        v39 = i32(0x3D2098);
        if (v38 != -1) {
            v41 = i16(frame.sp + 0x3F2);
            v44 = 0;
            v49 = i32(v39 + 4) + v38 * 0x20;
            v51 = i16(v49 + 0x18);
            if (v51 == v41 && v51 != -1) {
                v55 = v49 + 8;
            } else {
                if (0.0f <= to_float(i16(v49)) * 0.00003051851f * f32(self) + to_float(i16(v49 + 2)) * 0.00003051851f * f32(self + 4) + f32(v49 + 4)) {
                    v55 = v49 + 8;
                } else {
                    if (v51 != -1) {
                        v75 = i32(0x4964D0);
                        v78 = v75 * 4 + frame.sp;
                        i32(0x4964D0) = v75 + 1;
                        i16(v78 + 2) = v38;
                        i16(v78) = v51;
                    }
                    v44 = 1;
                    v55 = v49 + 8;
                }
            }
            v79 = 1;
            v80 = v49 + 0x1A;
            for (;;) {
                v81 = i16(v80);
                if (v81 != v41) {
                    v82 = i16(v55);
                } else {
                    if (v81 != -1) {
                        v83 = i16(v80 + 2);
                        goto L226B48;
                    }
                    v82 = i16(v55);
                }
                if (0.0f <= to_float(v82) * 0.00003051851f * f32(self) + to_float(i16(v55 + 2)) * 0.00003051851f * f32(self + 4) + f32(v55 + 4)) {
                    v83 = i16(v80 + 2);
                } else {
                    if (v81 != -1) {
                        v102 = i32(0x4964D0);
                        v105 = v102 * 4 + frame.sp;
                        i32(0x4964D0) = v102 + 1;
                        i16(v105 + 2) = v37 >> 0x10;
                        i16(v105) = v81;
                    }
                    v44 = 1;
                    v83 = i16(v80 + 2);
                }
L226B48:
                v106 = v55 + 8;
                if (v83 == v41 && v83 != -1) {
                    v55 += 0x10;
                } else {
                    if (0.0f <= to_float(i16(v55 + 8)) * 0.00003051851f * f32(self) + to_float(i16(v106 + 2)) * 0.00003051851f * f32(self + 4) + f32(v106 + 4)) {
                        v55 += 0x10;
                    } else {
                        if (v83 != -1) {
                            v126 = i32(0x4964D0);
                            v129 = v126 * 4 + frame.sp;
                            i32(0x4964D0) = v126 + 1;
                            i16(v129 + 2) = v37 >> 0x10;
                            i16(v129) = v83;
                        }
                        v44 = 1;
                        v55 += 0x10;
                    }
                }
                v79 -= 2;
                v80 += 4;
                if (v79 < 0) {
                    v15 = v44 ^ 1;
                    break;
                }
            }
        }
        if (v15 != 0) {
            v130 = i16(frame.sp + 0x3F0);
            break;
        }
        v18 = i32(0x3D2098);
    }
    return ret(v130);
}
DECOMP_PORT(002268D8, 0)

static void decomp_00226C18(void) {
    Frame frame(0x430);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v73;
    int32_t v12;
    int32_t v76;
    int32_t v77;
    int32_t v15;
    int32_t v78;
    int32_t v17;
    int32_t v79;
    int32_t v80;
    int32_t v81;
    int32_t v21;
    int32_t i;
    int32_t v27;
    int32_t v28;
    int32_t v32;
    int32_t v36;
    int32_t v37;
    int32_t v100;
    int32_t v103;
    int32_t v40;
    int32_t v104;
    int32_t v42;
    int32_t v43;
    int32_t v44;
    int32_t v53;
    int32_t v124;
    int32_t v127;
    v12 = (int16_t)b;
    v15 = i32(i32(0x3D2098));
    i32(0x4964D0) = 0;
    v17 = 0;
    i16(frame.sp + 0x3F0) = -1;
    i16(frame.sp + 0x3F2) = -1;
    if (v12 != -1) {
        i16(frame.sp) = v12;
        i16(frame.sp + 2) = -1;
        i32(0x4964D0) = 1;
    }
    v21 = i32(0x3D2098);
    i = 1;
    for (;;) {
        v27 = i32(0x4964D0);
        if (i >= (0x64 < v15 ? 0x64 : v15)) {
            v28 = 0;
            break;
        }
        i32(0x4964D0) = v27 - 1;
        if (v27 - 1 < 0) {
            v28 = -1;
            break;
        }
        v32 = v27 * 4 + frame.sp - 4;
        i16(frame.sp + 0x3F0) = u16(v32);
        i16(frame.sp + 0x3F2) = u16(v32 + 2);
        v36 = u16(frame.sp + 0x3F0) << 0x10;
        v37 = v36 >> 0x10;
        if (v37 != -1) {
            v40 = i16(frame.sp + 0x3F2);
            v42 = i32(v21 + 4) + v37 * 0x20;
            v43 = 0;
            v44 = i16(v42 + 0x18);
            if (v44 == v40 && v44 != -1) {
                v53 = v42 + 8;
            } else {
                if (0.0f <= to_float(i16(v42)) * 0.00003051851f * f32(self) + to_float(i16(v42 + 2)) * 0.00003051851f * f32(self + 4) + f32(v42 + 4)) {
                    v53 = v42 + 8;
                } else {
                    if (v44 != -1) {
                        v73 = i32(0x4964D0);
                        v76 = v73 * 4 + frame.sp;
                        i32(0x4964D0) = v73 + 1;
                        i16(v76 + 2) = v37;
                        i16(v76) = v44;
                    }
                    v43 = 1;
                    v53 = v42 + 8;
                }
            }
            v77 = 1;
            v78 = v42 + 0x1A;
            for (;;) {
                v79 = i16(v78);
                if (v79 != v40) {
                    v80 = i16(v53);
                } else {
                    if (v79 != -1) {
                        v81 = i16(v78 + 2);
                        goto L226E70;
                    }
                    v80 = i16(v53);
                }
                if (0.0f <= to_float(v80) * 0.00003051851f * f32(self) + to_float(i16(v53 + 2)) * 0.00003051851f * f32(self + 4) + f32(v53 + 4)) {
                    v81 = i16(v78 + 2);
                } else {
                    if (v79 != -1) {
                        v100 = i32(0x4964D0);
                        v103 = v100 * 4 + frame.sp;
                        i32(0x4964D0) = v100 + 1;
                        i16(v103 + 2) = v36 >> 0x10;
                        i16(v103) = v79;
                    }
                    v43 = 1;
                    v81 = i16(v78 + 2);
                }
L226E70:
                v104 = v53 + 8;
                if (v81 == v40 && v81 != -1) {
                    v53 += 0x10;
                } else {
                    if (0.0f <= to_float(i16(v53 + 8)) * 0.00003051851f * f32(self) + to_float(i16(v104 + 2)) * 0.00003051851f * f32(self + 4) + f32(v104 + 4)) {
                        v53 += 0x10;
                    } else {
                        if (v81 != -1) {
                            v124 = i32(0x4964D0);
                            v127 = v124 * 4 + frame.sp;
                            i32(0x4964D0) = v124 + 1;
                            i16(v127 + 2) = v36 >> 0x10;
                            i16(v127) = v81;
                        }
                        v43 = 1;
                        v53 += 0x10;
                    }
                }
                v77 -= 2;
                v78 += 4;
                if (v77 < 0) {
                    v17 = v43 ^ 1;
                    break;
                }
            }
        }
        if (v17 != 0) {
            v28 = i16(frame.sp + 0x3F0);
            break;
        }
        ++i;
    }
    return ret(v28);
}
DECOMP_PORT(00226C18, 0)

static void decomp_00226F40(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v114;
    int32_t v117;
    int32_t v9 = i32(0x3D2098);
    int32_t v13 = i32(v9 + 4);
    Num r14 = f32(self);
    Num r20 = f32(self + 4);
    Num r62 = max(-(to_float(i16(v13 + 0x10)) * 0.00003051851f * r14 + to_float(i16(v13 + 0x12)) * 0.00003051851f * r20 + f32(v13 + 0x14)), max(-(to_float(i16(v13 + 8)) * 0.00003051851f * r14 + to_float(i16(v13 + 0xA)) * 0.00003051851f * r20 + f32(v13 + 0xC)), -(to_float(i16(v13)) * 0.00003051851f * r14 + to_float(i16(v13 + 2)) * 0.00003051851f * r20 + f32(v13 + 4))));
    int32_t v63 = i32(v9);
    int32_t v64 = 0;
    int32_t v65 = 0;
    if (v63 > 0) {
        for (;;) {
            Num r112 = max(-(to_float(i16(v13 + 0x10)) * 0.00003051851f * r14 + to_float(i16(v13 + 0x12)) * 0.00003051851f * r20 + f32(v13 + 0x14)), max(-(to_float(i16(v13 + 8)) * 0.00003051851f * r14 + to_float(i16(v13 + 0xA)) * 0.00003051851f * r20 + f32(v13 + 0xC)), -(to_float(i16(v13)) * 0.00003051851f * r14 + to_float(i16(v13 + 2)) * 0.00003051851f * r20 + f32(v13 + 4))));
            v114 = v65 << 0x10;
            if (r112 <= 0.0f) {
                v117 = v114 >> 0x10;
                return ret(v117);
            }
            if (!(r112 < r62)) {
                ++v65;
            } else {
                r62 = r112;
                v64 = v65;
                ++v65;
            }
            v13 += 0x20;
            if (v65 >= v63) break;
        }
    }
    if (i32(0x3D20A0) != 0) {
        v117 = -1;
    } else {
        uint64_t v123 = call_wide(f_003A3CC8, 0x22718C, Num(f32(self)));
        uint64_t v128 = call_wide(f_003A3CC8, 0x227198, Num(f32(self + 4)));
        call(f_00331E48, 0x2271A8, 0x408820 /* "Terrain Height detection failed initial placement at (%1.3f," */, v123, v128);
        v117 = (int16_t)v64;
    }
    return ret(v117);
}
DECOMP_PORT(00226F40, 0)

static void decomp_002271D0(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r264;
    uint64_t v266;
    int32_t v277;
    uint64_t v27;
    uint64_t v33;
    uint64_t v39;
    uint64_t v44;
    uint64_t v49;
    uint64_t v54;
    int32_t v67;
    Num r70;
    Num r71;
    Num r72;
    Num r75;
    Num r76;
    int32_t v78;
    int32_t v79;
    int32_t v81;
    int32_t v85;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v93;
    uint64_t v95;
    uint64_t v100;
    uint64_t v105;
    uint64_t v110;
    Num r126;
    int32_t v127;
    int32_t v128;
    int32_t v132;
    int32_t v137;
    Num r140;
    Num r141;
    Num r143;
    Num r148;
    Num r159;
    uint64_t v161;
    uint64_t v166;
    uint64_t v171;
    uint64_t v176;
    uint64_t v204;
    int32_t v214;
    int32_t v219;
    Num r232;
    Num r233;
    Num r234;
    int32_t v236;
    Num r239;
    Num r240;
    Num r241;
    Num r242;
    Num r243;
    Num r244;
    Num r245;
    Num r246;
    Num r247;
    Num r251;
    int32_t v254;
    i32(frame.sp + 0x58) = d;
    i32(frame.sp + 0x50) = self;
    i32(frame.sp + 0x54) = (int16_t)c;
    if (d != 0) {
        v27 = call_wide(f_003A3CC8, 0x22723C, Num(f32(self)));
        v33 = call_wide(f_003A3CC8, 0x22724C, Num(f32(i32(frame.sp + 0x50) + 4)));
        v39 = call_wide(f_003A3CC8, 0x22725C, Num(f32(i32(frame.sp + 0x50) + 8)));
        v44 = call_wide(f_003A3CC8, 0x227268, Num(f32(b)));
        v49 = call_wide(f_003A3CC8, 0x227274, Num(f32(b + 4)));
        v54 = call_wide(f_003A3CC8, 0x227280, Num(f32(b + 8)));
        call(f_00331E48, 0x2272A0, 0x408898 /* "pt: (%0.2f, %0.2f, %0.2f), v: (%0.2f, %0.2f, %0.2f)" */, v27, v33, v39, v44, v49, v54);
    }
    v67 = i32(frame.sp + 0x50);
    r70 = f32(v67);
    i32(frame.sp + 0x5C) = i32(frame.sp + 0x54);
    r71 = 0.0f;
    r72 = f32(v67 + 8);
    i32(frame.sp + 0x60) = -1;
    r75 = f32(b);
    i32(frame.sp + 0x64) = 0;
    r76 = f32(b + 8);
    f32(frame.sp) = r70;
    f32(frame.sp + 4) = r72;
    f32(frame.sp + 0x10) = r75;
    f32(frame.sp + 0x14) = r76;
    for (;;) {
        v78 = i32(frame.sp + 0x5C);
        v79 = i32(0x3D2098);
        v81 = i32(frame.sp + 0x64);
        v85 = i32(v79 + 8);
        i32(frame.sp + 0x64) = v81 + 1;
        v89 = v85 + v78 * 0x14;
        v90 = i32(v79 + 4);
        v91 = v90 + v78 * 0x20;
        if (v81 + 1 >= 0x33) break;
        v93 = v91;
        if (i32(frame.sp + 0x58) != 0) {
            v95 = call_wide(f_003A3CC8, 0x227338, Num(f32(v89)));
            v100 = call_wide(f_003A3CC8, 0x227344, Num(f32(v89 + 4)));
            v105 = call_wide(f_003A3CC8, 0x227350, Num(f32(v89 + 8)));
            v110 = call_wide(f_003A3CC8, 0x22735C, Num(f32(v89 + 0xC)));
            call(f_00331E48, 0x227380, 0x4088F8 /* "tri #%d (%d): (%0.2f, %0.2f, %0.2f, %0.2f)" */, i32(frame.sp + 0x64), i32(frame.sp + 0x5C), v95, v100, v105, v110);
            v93 = v91;
        }
        r126 = 0.0f;
        i32(frame.sp + 0x6C) = v91 + 0x18;
        v127 = v91 + 0x18;
        i32(frame.sp + 0x68) = -1;
        v128 = 0;
        v132 = v93 + 4;
        for (;;) {
            v137 = i32(frame.sp + 0x60);
            r140 = to_float(i16(v93)) * 0.00003051851f;
            r141 = to_float(i16(v93 + 2)) * 0.00003051851f;
            f32(frame.sp + 0x20) = r140;
            f32(frame.sp + 0x24) = r141;
            r143 = f32(frame.sp + 0x10);
            if (i16(v127) == v137) {
                if (v137 != -1) {
                    ++v128;
                    goto L227510;
                }
                r143 = f32(frame.sp + 0x10);
            }
            r148 = r140 * r143 + r141 * f32(frame.sp + 0x14);
            if (abs(r148) <= 1.1920929e-07f) {
                ++v128;
            } else {
                r159 = -(f32(v132) + (r140 * f32(frame.sp) + r141 * f32(frame.sp + 4))) / r148;
                if (i32(frame.sp + 0x58) != 0) {
                    v161 = call_wide(f_003A3CC8, 0x22745C, r140);
                    v166 = call_wide(f_003A3CC8, 0x227468, Num(f32(frame.sp + 0x24)));
                    v171 = call_wide(f_003A3CC8, 0x227474, Num(f32(v132)));
                    v176 = call_wide(f_003A3CC8, 0x227480, r159);
                    call(f_00331E48, 0x2274A0, 0x408928, v128, v161, v166, v171, v176);
                }
                if (i32(frame.sp + 0x68) >= 0 && !(r159 < r126)) {
                    ++v128;
                } else {
                    if (r71 < r159) {
                        i32(frame.sp + 0x68) = v128;
                    } else {
                        if (i32(frame.sp + 0x60) == -1) {
                            ++v128;
                            goto L227510;
                        }
                        if (!(abs(r159 - r71) < 0.0005f)) {
                            ++v128;
                            goto L227510;
                        }
                        i32(frame.sp + 0x68) = v128;
                    }
                    r126 = r159;
                    ++v128;
                }
            }
L227510:
            v127 += 2;
            v93 += 8;
            v132 += 8;
            if (v128 >= 3) {
                v90 = i32(frame.sp + 0x68);
                if (i32(frame.sp + 0x58) != 0) {
                    v204 = call_wide(f_003A3CC8, 0x227538, r126);
                    call(f_00331E48, 0x22754C, 0x408950, i32(frame.sp + 0x68), v204);
                    v90 = i32(frame.sp + 0x68);
                }
                v214 = i32(frame.sp + 0x68);
                if (v90 < 0) return ret(v90);
                v90 = i16(i32(frame.sp + 0x6C) + v214 * 2);
                if (v90 == -1) {
                    v219 = i32(frame.sp + 0x58);
                    if (v219 == 0) return ret(v90);
                    v90 = call(f_00331E48, 0x227590, 0x408968 /* "reached end of world" */, v219);
                    return ret(v90);
                }
                r232 = f32(b);
                r233 = f32(b + 4);
                r234 = f32(b + 8);
                v236 = i32(frame.sp + 0x50);
                r239 = f32(v89);
                r240 = f32(v236);
                r241 = f32(v236 + 4);
                r242 = f32(v236 + 8);
                r243 = r240 + r232 * r126;
                r244 = r241 + r233 * r126;
                r245 = f32(v89 + 4);
                r246 = r242 + r234 * r126;
                r247 = f32(v89 + 8);
                f32(frame.sp + 0x30) = r239;
                f32(frame.sp + 0x34) = r245;
                f32(frame.sp + 0x48) = r246;
                f32(frame.sp + 0x38) = r247;
                f32(frame.sp + 0x40) = r243;
                f32(frame.sp + 0x44) = r244;
                r251 = f32(v89 + 0xC);
                v254 = i32(frame.sp + 0x5C);
                if (!(r243 * r239 + r244 * r245 + r246 * r247 <= -r251)) {
                    r71 = r126;
                    i32(frame.sp + 0x60) = v254;
                    i32(frame.sp + 0x5C) = v90;
                    break;
                }
                r264 = -(r251 + (r239 * r240 + r245 * r241 + r247 * r242)) / (r239 * r232 + r245 * r233 + r247 * r234);
                if (i32(frame.sp + 0x58) != 0) {
                    v266 = call_wide(f_003A3CC8, 0x227660, r264);
                    v90 = call(f_00331E48, 0x227670, 0x408980 /* "done @ %0.4f" */, v266);
                    return ret(v90);
                }
                v90 = 0;
                if (!(abs(r264) <= 1.1920929e-07f)) {
                    v277 = i32(frame.sp + 0x50);
                    if (!(r264 < 0.0f)) return ret(v90);
                } else {
                    v277 = i32(frame.sp + 0x50);
                }
                call(f_002271D0, 0x2276C0, v277, b, i32(frame.sp + 0x54), 1);
                v90 = call(f_00331DF0, 0x2276CC, 0x408990 /* "scol: zero_t <= 0" */);
                return ret(v90);
            }
        }
    }
    return ret(v90);
}
DECOMP_PORT(002271D0, 0)

static void decomp_00227748(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x22775C, 0x4964C8));
}
DECOMP_PORT(00227748, 0)

static void decomp_00227768(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    int32_t v4 = (int16_t)b;
    if (v4 != -1) {
        v8 = call(f_002268D8, 0x227798, self, v4);
    } else {
        v8 = call(f_00226F40, 0x227788, self);
    }
    return ret(v8);
}
DECOMP_PORT(00227768, 0)

static void decomp_002277A8(void) {
    i32(0x4964D8) = 0;
    i32(0x4964DC) = 0;
    return ret(0x490000);
}
DECOMP_PORT(002277A8, 0)

static void decomp_002277C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x4964D8) = self;
    i32(0x4964DC) = b;
    return ret(0x490000);
}
DECOMP_PORT(002277C0, kDiffNoResult)

static void decomp_002277D8(void) {
    const int32_t self = arg(0);
    i32(0x3D20A0) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(002277D8, kDiffNoResult)

static void decomp_002277E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = (int16_t)self;
    if (v4 != -1) return ret(u8(v4 * 0x14 + i32(i32(0x3D2098) + 8) + b + 0x12));
    return ret(0xFF);
}
DECOMP_PORT(002277E8, 0)

static void decomp_00227850(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return ret(call(f_002271D0, 0x227868, self, b, (int16_t)c, 0));
}
DECOMP_PORT(00227850, 0)

// ScolQueryStaticGroundFast
static void decomp_00227878(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v40;
    int32_t v15 = i16(d);
    if (v15 != -1) {
        Num r20 = f32(self + 8);
        f32(frame.sp) = f32(self);
        f32(frame.sp + 4) = r20;
        int32_t v22 = call(f_00226C18, 0x2278CC, frame.sp, v15);
        int32_t v26 = (int16_t)v22;
        i16(d) = v22;
        if (v26 != -1) {
            int32_t v35 = i32(i32(0x3D2098) + 8) + v26 * 0x14;
            f32(self + 4) = call_f(f_00227AE0, 0x227908, frame.sp, v35);
            v40 = 1;
            Num r42 = f32(v35 + 4);
            Num r43 = f32(v35 + 8);
            f32(b) = f32(v35);
            f32(b + 8) = r43;
            f32(b + 4) = r42;
            i32(c) = i16(v35 + 0x10);
            return ret(v40);
        }
    }
    v40 = 0;
    return ret(v40);
}
DECOMP_PORT_INSIDE(00227878, 0)

// ScolQueryHeightOnly
static void decomp_00227A18(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r16;
    int32_t v10 = call(f_00227768, 0x227A38, self, i16(b));
    int32_t v15 = (int16_t)v10;
    i16(b) = v10;
    if (v15 != -1) {
        call(f_00227AE0, 0x227A78, self, i32(i32(0x3D2098) + 8) + v15 * 0x14);
        v10 = result();
        r16 = result_f();
    } else {
        r16 = 0.0f;
    }
    return ret_f(r16, v10);
}
DECOMP_PORT_INSIDE(00227A18, kDiffFloatRet | kDiffNoResult)
