// Battle: kills, respawns and the ranking.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011C7B0(void), f_0011DC10(void), f_0011DC90(void), f_0011DEE0(void), f_0011DF78(void), f_0012E870(void);
void f_0013D460(void), f_0013F8B8(void), f_00151700(void), f_00151768(void), f_00166B50(void), f_00166C60(void), f_00166DA0(void);
void f_00167658(void), f_00167848(void), f_001678A8(void), f_00167908(void), f_00167A88(void), f_00167E30(void), f_00167F20(void);
void f_00179A08(void), f_0017DE78(void), f_001DA9C8(void), f_00211230(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_00166B00(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x30);
    int32_t v2 = i32(self + 0x34);
    if (v1 != v2) {
        v2 = 0x3D0000;
        if (f32(v1 * 0xC + self + 8) + 4.0f < f32(kRaceClock)) return tail(f_00167E30, self);
    }
    return ret(v2);
}
DECOMP_PORT(00166B00, kDiffNoResult)

static void decomp_00166C60(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F7770;
    i16(self + 0x50) = -1;
    i16(self + 0x44C) = -1;
    i16(self + 0x94) = -1;
    i16(self + 0xD8) = -1;
    i16(self + 0x11C) = -1;
    i16(self + 0x160) = -1;
    i16(self + 0x1A4) = -1;
    i16(self + 0x1E8) = -1;
    i16(self + 0x22C) = -1;
    i16(self + 0x270) = -1;
    i16(self + 0x2B4) = -1;
    i16(self + 0x2F8) = -1;
    i16(self + 0x33C) = -1;
    i16(self + 0x380) = -1;
    i16(self + 0x3C4) = -1;
    i16(self + 0x408) = -1;
    call(f_00167F20, 0x166CE8, self + 0x46C);
    call(f_00167F20, 0x166CF0, self + 0x4BC);
    call(f_00167F20, 0x166CF8, self + 0x50C);
    call(f_00167F20, 0x166D00, self + 0x55C);
    int32_t v34 = i32(0x3C4190);
    i32(self + 8) = v34;
    i32(self + 0xC) = 0;
    i32(0x3C4190) = (v34 & -129) | 8;
    call(f_001678A8, 0x166D2C, self, b);
    call(f_00151768, 0x166D3C, frame.sp, 0x3F7630 /* "battle" */, 0x3F7638 /* "respawn" */);
    call(f_00167A88, 0x166D48, self, i32(frame.sp));
    call(f_00166DA0, 0x166D50, self);
    call(f_00151700, 0x166D5C, frame.sp, 2);
    return ret(self);
}
DECOMP_PORT(00166C60, 0)

static void decomp_00166D80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F7770;
    i32(0x3C4190) = i32(self + 8);
    return tail(f_001DA9C8, self, b);
}
DECOMP_PORT(00166D80, 0)

static void decomp_00166DA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(self + 4) = 0;
    int32_t i = 0;
    if (i32(self + 0x2E58) > 0) {
        int32_t v9 = i;
        for (;;) {
            call(f_00167908, 0x166DD0, self, v9);
            ++i;
            v9 = i;
            if (i >= i32(self + 0x2E58)) break;
        }
    }
    return tail(frame, f_00167658, self);
}
DECOMP_PORT(00166DA0, 0)

static void decomp_00166E00(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12 = call(f_00211230, 0x166E28, b);
    int32_t v22 = v12 * 0x50;
    int32_t v26 = self + v22;
    call(f_0011DF78, 0x166E64, 0x3F7640 /* "SCORE" */, i32(v26 + 0x460) - i32(v26 + 0x468), 0, 3, Num(1.0f));
    if (i32(self + v22 + 0x458) != 0) {
        if (f32(self + v22 + 0x45C) + 2.0f < f32(kRaceClock) && (i32(kRaceTick) & 0x40) == 0) {
            call(f_0013D460, 0x166EF8);
            call(f_0011DC10, 0x166F00, b);
            call(f_0011DC90, 0x166F08, b);
            call(f_0011C7B0, 0x166F18, i32(0x3CD8F8), 0xB);
        }
    } else {
        call(f_0013F8B8, 0x166E80, b, v12);
        if (call(f_0017DE78, 0x166E8C, v12, 0) != 0) {
            int32_t v50 = call(f_0017DE78, 0x166E9C, v12, 0);
            call(f_00167848, 0x166EAC, kKeep, kKeep, v50);
        }
    }
    return tail(frame, f_00166B50, v12 * 0x50 + self + 0x46C, b);
}
DECOMP_PORT(00166E00, 0)

static void decomp_00167238(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19 = call(f_003A5FD0, 0x16727C, b, 0, 0x620);
    int32_t v22 = i32(self + 0x2E58);
    i8(b + 8) = 0;
    i32(b) = v22;
    int32_t v23 = i32(self + 0x2E58);
    int32_t i = 0;
    if (v23 > 0) {
        int32_t v25 = 0;
        int32_t v30 = 0;
        for (;;) {
            int32_t v33 = i + 1;
            int32_t v38 = i32(self + v30 + 0x2C54) * 0x50;
            int32_t v41 = i32(self + v38 + 0x460);
            v19 = self + v38 + 0x464;
            int32_t v42 = i32(self + v38 + 0x468);
            int32_t v43 = i32(v19);
            if (i >= v23) break;
            int32_t v45 = v30;
            int32_t v52 = self + v45 + 0x2C54;
            for (;;) {
                int32_t v53 = i32(v52);
                int32_t v56 = v53 * 0x50;
                if (i32(self + v56 + 0x460) != v41 || i32(self + v56 + 0x464) != v43) break;
                ++i;
                i32(v53 * 0xC + b + 0x10) = v33;
                v23 = i32(self + 0x2E58);
                v19 = i < v23;
                v45 += 4;
                if (v19 == 0) return ret(v19);
                v25 = v45;
                int32_t v71 = i32(self + v25 + 0x2C54) * 0x50;
                v52 = self + v45 + 0x2C54;
                if (i32(self + v71 + 0x460) - i32(self + v71 + 0x468) != v41 - v42) break;
            }
            v19 = i < v23;
            v30 = v25;
            if (v19 == 0) break;
        }
    }
    return ret(v19);
}
DECOMP_PORT(00167238, 0)

static void decomp_00167658(void) {
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v12;
    int32_t i;
    int32_t v17;
    int32_t v18;
    int32_t v20;
    int32_t v22;
    int32_t v23;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v34;
    int32_t v37;
    int32_t v46;
    int32_t v47;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    v10 = i32(self + 0xC);
    if (v10 == 0) {
        v12 = i32(self + 0x2E58);
        i = 0;
        if (v12 > 0) {
            for (;;) {
                i32(self + i * 4 + 0x2C54) = i;
                ++i;
                v12 = i32(self + 0x2E58);
                v10 = i < v12;
                if (v10 == 0) break;
            }
        }
        v17 = v12;
        v18 = 0;
        if (v17 > 0) {
            v20 = v18 + 1;
            for (;;) {
                v22 = v20;
                if (v20 < v17) {
                    v23 = v18 * 4;
                    v27 = v22 * 4;
                    for (;;) {
                        v28 = self + v23 + 0x2C54;
                        v29 = self + v27 + 0x2C54;
                        v30 = i32(v28);
                        v31 = i32(v29);
                        v34 = v30 * 0x50;
                        v37 = v31 * 0x50;
                        v46 = i32(self + v37 + 0x460) - i32(self + v37 + 0x468);
                        v47 = i32(self + v34 + 0x460) - i32(self + v34 + 0x468);
                        if (v47 < v46) {
                            i32(v28) = v31;
                        } else {
                            if (v46 != v47) {
                                ++v22;
                                goto L167794;
                            }
                            v51 = self + v34 + 0x454;
                            v52 = self + v37 + 0x454;
                            v53 = i32(v52 + 0xC);
                            v54 = i32(v51 + 0xC);
                            if (v54 < v53) {
                                i32(v28) = v31;
                            } else {
                                if (v53 != v54) {
                                    ++v22;
                                    goto L167794;
                                }
                                if (i32(v52 + 0x10) >= i32(v51 + 0x10)) {
                                    ++v22;
                                    goto L167794;
                                }
                                i32(v28) = v31;
                            }
                        }
                        i32(v29) = v30;
                        v12 = i32(self + 0x2E58);
                        ++v22;
L167794:
                        v27 = v22 * 4;
                        if (v22 >= v12) break;
                    }
                }
                v18 = v20;
                v17 = v12;
                v10 = v18 < v17;
                v20 = v18 + 1;
                if (v10 == 0) break;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(00167658, 0)

static void decomp_001677D8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1677EC, 0x4470A0);
    Num r10 = f32(0x3F0FF4);
    i32(0x447084) = 0x7F000000;
    f32(0x44707C) = r10;
    i32(0x447078) = (int32_t)0xFFFF0000u;
    i32(0x44708C) = 0x7B;
    i32(0x447088) = 0;
    i32(0x447098) = 0;
    f32(0x447080) = r10;
    i32(0x447090) = 0;
    i32(0x447094) = 0;
    return ret_f(r10, (int32_t)0xFFFF0000u);
}
DECOMP_PORT(001677D8, kDiffFloatRet)

static void decomp_00167848(void) {
    Frame frame(0x20);
    const int32_t c = arg(2);
    i32(frame.sp) = 0;
    int32_t v6 = i32(c);
    i32(frame.sp + 4) = 0;
    int32_t v10 = call_at(i32(v6 + 0xC), 0x167870, c, frame.sp, frame.sp + 4);
    int32_t v13 = i32(frame.sp);
    int32_t v14 = i32(frame.sp + 4);
    if (v13 != 0) v10 = call(f_0011DEE0, 0x16789C, v13, 0, v14 == 0 ? -1 : 0xA, 0xA, Num(1.0f));
    return ret(v10);
}
DECOMP_PORT(00167848, kDiffNoResult)

static void decomp_001678A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(setup_fix(b + 0x98C));
    int32_t i = 0;
    i32(self + 0x2E58) = v4;
    if (v4 > 0) {
        for (;;) {
            int32_t v11 = i * 0x78;
            int32_t v15 = i * 0x50;
            ++i;
            v4 = u8(v11 + b + 0x9C) & 3;
            i32(v15 + self + 0x454) = v4;
            if (i >= i32(self + 0x2E58)) break;
        }
    }
    return ret(v4);
}
DECOMP_PORT(001678A8, kDiffNoResult)

static void decomp_00167908(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = self + b * 0x50 + 0x454;
    i32(v7 + 0xC) = 0;
    i32(v7 + 0x10) = 0;
    i32(v7 + 0x14) = 0;
    i32(v7 + 0x4C) = 0;
    i32(v7 + 4) = 0;
    i32(v7 + 8) = 0;
    i32(v7 + 0x48) = 0;
    return ret(v7 + 0x18);
}
DECOMP_PORT(00167908, kDiffNoResult)

static void decomp_00167940(void) {
    Frame frame(0xA0);
    int32_t v42 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r54;
    int32_t i = 0;
    Num r18 = 0.0f;
    int32_t v19 = i32(self + 0x2E58);
    int32_t v20 = 0;
    if (v19 > 0) {
        int32_t v22 = self + 0x458;
        for (;;) {
            if (v20 == c) {
                ++v20;
            } else if (i32(v22) != 0) {
                ++v20;
            } else {
                ++i;
                int32_t car = call(f_00179A08, 0x1679B0, v20);
                v19 = i32(self + 0x2E58);
                Num r31 = f32(b + 0x24) - f32(car + 0x58);
                f32(frame.sp) = r31;
                Num r34 = f32(b + 0x28) - f32(car + 0x5C);
                f32(frame.sp + 4) = r34;
                Num r37 = f32(b + 0x2C) - f32(car + 0x60);
                f32(frame.sp + 8) = r37;
                r18 += sqrt(r31 * r31 + r34 * r34 + r37 * r37);
                ++v20;
            }
            v42 = v20 < v19;
            v22 += 0x50;
            if (v42 == 0) {
                if (i <= 0) break;
                r54 = max(0.0f, min(r18 / to_float(i) * 0.005f, 1.0f));
                return ret_f(r54, v42);
            }
        }
    }
    r54 = 1.0f;
    return ret_f(r54, v42);
}
DECOMP_PORT(00167940, kDiffFloatRet)

static void decomp_00167B98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r1 = f32(self);
    Num r3 = f32(b);
    int32_t v5 = -1;
    if (!(r1 < r3)) {
        v5 = 0;
        if (r3 < r1) v5 = 1;
    }
    return ret_f(r3, v5);
}
DECOMP_PORT(00167B98, kDiffFloatRet)

static void decomp_00167BD0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v18;
    if (b < i32(self + 0x2E58) - 1) {
        int32_t v19 = call(f_00211230, 0x167C14, e);
        int32_t car = call(f_00179A08, 0x167C24, b < v19 ? b : b + 1);
        int32_t v30 = i32(car + 0x90);
        u64(c) = u64(car + 0x88);
        i32(c + 8) = v30;
        v18 = 1;
        i32(d) = -1;
    } else {
        v18 = 0;
    }
    return ret(v18);
}
DECOMP_PORT(00167BD0, 0)

static void decomp_00167C68(void) {
    const int32_t c = arg(2);
    // reads register 2 on entry: v1
    i32(c + 0x3C) = 0;
    return;
}
DECOMP_PORT(00167C68, 0)

static void decomp_00167E30(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0x30);
    int32_t v3 = i32(self + 0x34);
    if (v2 != v3) {
        v3 = ((-1 < v2 + 1 ? v2 + 1 : v2 + 4) >> 2) * 4;
        i32(self + 0x30) = v2 + 1 - v3;
    }
    return ret(v3);
}
DECOMP_PORT(00167E30, kDiffNoResult)

static void decomp_00167E70(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v12 = i32(self + 0x34);
    int32_t v20 = v12 + 1 - ((-1 < v12 + 1 ? v12 + 1 : v12 + 4) >> 2) * 4;
    if (v20 == i32(self + 0x30)) {
        call(f_00167E30, 0x167EC8, self);
        v12 = i32(self + 0x34);
    }
    Num r32 = f32(kRaceClock);
    int32_t v34 = self + v12 * 0xC;
    i32(v34 + 4) = c;
    i32(v34) = b;
    int32_t v36 = i32(self + 0x34);
    i32(self + 0x34) = v20;
    int32_t v43 = v36 * 0xC + self;
    f32(v43 + 8) = r32;
    return ret_f(r32, v43);
}
DECOMP_PORT(00167E70, kDiffFloatRet)

static void decomp_00167F20(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x34) = 0;
    i32(self + 0x30) = 0;
    return;
}
DECOMP_PORT(00167F20, kDiffNoResult)

static void decomp_00167F30(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0012E870, 0x167F50, 0x2E5C, 0x3F7620 /* "BattleMaster" */);
    return ret(call(f_00166C60, 0x167F5C, v9, self));
}
DECOMP_PORT(00167F30, 0)

static void decomp_00167F70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = self + b * 0x50;
    return ret(i32(v6 + 0x460) - i32(v6 + 0x468));
}
DECOMP_PORT(00167F70, 0)

static void decomp_00167F90(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0xC) = 0;
    return;
}
DECOMP_PORT(00167F90, 0)

static void decomp_00167F98(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = 1;
    return ret(1);
}
DECOMP_PORT(00167F98, 0)

static void decomp_00167FA8(void) {
    return ret(1);
}
DECOMP_PORT(00167FA8, 0)

static void decomp_00167FB0(void) {
    return ret(0x30);
}
DECOMP_PORT(00167FB0, 0)

static void decomp_00167FB8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4) == 2);
}
DECOMP_PORT(00167FB8, 0)

static void decomp_00167FC8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4) == 1);
}
DECOMP_PORT(00167FC8, 0)

static void decomp_00167FD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00167FD8, 0)

static void decomp_00167FE0(void) {
    const int32_t self = arg(0);
    i32(self + 4) = 1;
    return ret(1);
}
DECOMP_PORT(00167FE0, 0)
