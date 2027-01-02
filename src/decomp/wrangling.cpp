// Wrangling: the quarry, the wranglers and the rounds.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#ifndef DECOMP_PARITY_TEST
#include "../netplay_hooks.h"
#endif

extern "C" {
void f_00119290(void), f_0011C4A0(void), f_0011DF78(void), f_0011E030(void), f_0011E960(void), f_0012A270(void), f_0012DC30(void);
void f_0012DC38(void), f_0012E870(void), f_0012F3C8(void), f_0012F4F0(void), f_0013E7B8(void), f_00144B60(void), f_00144BB0(void);
void f_00144BC0(void), f_00151930(void), f_00159590(void), f_00159B60(void), f_0015AF98(void), f_0015B060(void), f_0015B068(void);
void f_0015B2A0(void), f_0015B308(void), f_0015B328(void), f_0015B468(void), f_0015B528(void), f_0015B7E8(void), f_0015B7F0(void);
void f_0015B978(void), f_00179888(void), f_00179A08(void), f_0018A970(void), f_0018AA28(void), f_0018AA30(void), f_0018AA50(void);
void f_0018AA58(void), f_0018AA60(void), f_0018AA68(void), f_0018AA70(void), f_0018AA78(void), f_0018AA80(void), f_00197758(void);
void f_00197890(void), f_001BBED0(void), f_001D8F58(void), f_001DA528(void), f_001DA9C8(void), f_002018E0(void), f_002112E8(void);
void f_00213260(void), f_00331DF0(void), f_003A3CC8(void), f_003A5FD0(void), f_003A7068(void);
}

using namespace decomp_lang;

static void decomp_00159590(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r5;
    int32_t v7;
    Num r16;
    Num r31;
    int32_t v32;
    Num r42;
    Num r56;
    int32_t v57;
    Num r67;
    Num r80;
    int32_t v81;
    Num r89;
    int32_t v1 = (int32_t)((uint32_t)self >> 0x18);
    int32_t v2 = v1 & 0xFF;
    if (v2 < 0) {
        Num r11 = to_float((v1 & 1) | (int32_t)((uint32_t)v2 >> 1));
        r5 = r11 + r11;
        v7 = (int32_t)((uint32_t)b >> 0x18);
    } else {
        r5 = to_float(v2);
        v7 = (int32_t)((uint32_t)b >> 0x18);
    }
    int32_t v12 = v7 & 0xFF;
    int32_t v13 = v7 & 1;
    if (v12 < 0) {
        Num r20 = to_float(v13 | (int32_t)((uint32_t)v12 >> 1));
        r16 = r20 + r20 - r5;
    } else {
        r16 = to_float(v12) - r5;
    }
    int32_t v22 = (int32_t)((uint32_t)self >> 0x10);
    int32_t v23 = v22 & 0xFF;
    Num r26 = r5 + r16 * x0;
    if (v23 < 0) {
        Num r37 = to_float((v22 & 1) | (int32_t)((uint32_t)v23 >> 1));
        r31 = r37 + r37;
        v32 = (int32_t)((uint32_t)b >> 0x10);
    } else {
        r31 = to_float(v23);
        v32 = (int32_t)((uint32_t)b >> 0x10);
    }
    int32_t v38 = v32 & 0xFF;
    int32_t v39 = v32 & 1;
    if (v38 < 0) {
        Num r46 = to_float(v39 | (int32_t)((uint32_t)v38 >> 1));
        r42 = r46 + r46 - r31;
    } else {
        r42 = to_float(v38) - r31;
    }
    int32_t v48 = (int32_t)((uint32_t)self >> 8);
    int32_t v49 = v48 & 0xFF;
    Num r51 = r31 + r42 * x0;
    if (v49 < 0) {
        Num r62 = to_float((v48 & 1) | (int32_t)((uint32_t)v49 >> 1));
        r56 = r62 + r62;
        v57 = (int32_t)((uint32_t)b >> 8);
    } else {
        r56 = to_float(v49);
        v57 = (int32_t)((uint32_t)b >> 8);
    }
    int32_t v63 = v57 & 0xFF;
    int32_t v64 = v57 & 1;
    if (v63 < 0) {
        Num r71 = to_float(v64 | (int32_t)((uint32_t)v63 >> 1));
        r67 = r71 + r71 - r56;
    } else {
        r67 = to_float(v63) - r56;
    }
    int32_t v73 = self & 0xFF;
    Num r75 = r56 + r67 * x0;
    if (v73 < 0) {
        Num r86 = to_float((self & 1) | (int32_t)((uint32_t)v73 >> 1));
        r80 = r86 + r86;
        v81 = b & 0xFF;
    } else {
        r80 = to_float(v73);
        v81 = b & 0xFF;
    }
    if (v81 < 0) {
        Num r94 = to_float((b & 1) | (int32_t)((uint32_t)v81 >> 1));
        r89 = r94 + r94 - r80;
    } else {
        r89 = to_float(v81) - r80;
    }
    return ret(((to_int(r26) & 0xFF) << 0x18) | (to_int(r80 + r89 * x0) & 0xFF) | (((to_int(r75) & 0xFF) * 0x100) | ((to_int(r51) & 0xFF) << 0x10)));
}
DECOMP_PORT(00159590, 0)

static void decomp_00159AC0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x159AD4, 0x446F30);
    Num r10 = f32(0x3F0FF4);
    i32(0x446F2C) = (int32_t)0xFFFF0000u;
    f32(0x446F24) = r10;
    i32(0x446F20) = 0x7F000000;
    f32(0x446F28) = r10;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(00159AC0, kDiffFloatRet)

static void decomp_00159B10(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x159B2C, 0x40, 0x3F5E18 /* "WringleDriver" */);
    call(f_00197890, 0x159B38, v7);
    i32(v7 + 4) = 0;
    i32(v7) = 0x3F5EE8;
    i32(v7 + 8) = 0;
    return ret(v7);
}
DECOMP_PORT(00159B10, 0)

static void decomp_00159BA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if ((uint32_t)b >= (uint32_t)5) return tail(f_00331DF0, 0x3F5DC0 /* "Wrangle: unrecognized ai strength (%d)" */, b, self);
    if (b == 1) {
        f32(self + 0x18) = 25.0f;
        return ret(0x3F5ED0);
    }
    if (b == 2) {
        f32(self + 0x18) = 50.0f;
        return ret(0x3F5ED0);
    }
    if (b == 3) {
        f32(self + 0x18) = 75.0f;
        return ret(0x3F5ED0);
    }
    if (b == 4) {
        f32(self + 0x18) = 100.0f;
        return ret(0x3F5ED0);
    }
    i32(self + 0x18) = 0;
    return ret(0x3F5ED0);
}
DECOMP_PORT(00159BA0, kDiffNoResult)

static void decomp_00159C20(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(b * 0xC + i32(self + 0x1C) + 4));
}
DECOMP_PORT(00159C20, 0)

static void decomp_00159C38(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x24) = 0;
    return;
}
DECOMP_PORT(00159C38, 0)

static void decomp_00159C40(void) {
    const int32_t self = arg(0);
    i32(self + 0x24) = 1;
    return ret(1);
}
DECOMP_PORT(00159C40, 0)

static void decomp_00159C50(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_003A5FD0, 0x159C84, b, 0, 0x620);
    int32_t i = 0;
    i32(b) = c;
    i8(b + 8) = 1;
    if (c > 0) {
        Num r22 = f32(self + 0x54);
        for (;;) {
#ifndef DECOMP_PARITY_TEST
            Num chance = (netplay_hooks::event_active && netplay_hooks::event_active())
                             ? Num((r22 + f32(self + 0x58)) * 0.5f)
                             : call_f(f_0012F3C8, 0x159CAC, 4, r22, Num(f32(self + 0x58)));
#else
            Num chance = call_f(f_0012F3C8, 0x159CAC, 4, r22, Num(f32(self + 0x58)));
#endif
            int32_t v36 = i * 0xC;
            ++i;
            i32(v36 + b + 0x14) = call(f_0015B2A0, 0x159CB8, self, chance);
            if (i >= i32(b)) break;
            r22 = f32(self + 0x54);
        }
    }
    return ret(1);
}
DECOMP_PORT(00159C50, 0)

static void decomp_00159D00(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t i = 0;
    call(f_003A5FD0, 0x159D38, b, 0, 0x620);
    i8(b + 8) = 1;
    i32(b) = i32(self + 0x20);
    int32_t v21 = call(f_0012A270, 0x159D4C);
    int32_t v24 = i32(self);
    i32(b + 4) = v21;
    int32_t v28 = call_at(i32(v24 + 0x28), 0x159D60, self);
    int32_t v31 = i32(self + 0x20);
    i32(b + 0xC) = v28;
    if (v31 > 0) {
        int32_t v32 = b + 0x18;
        int32_t v34 = 0;
        for (;;) {
            if (i32(self + 0x50) != i32(v34 + i32(self + 0x1C) + 4)) {
                i32(v32) = 1;
            } else {
                i32(v32 - 4) = call(f_0015B308, 0x159D98, self);
                v31 = i32(self + 0x20);
            }
            ++i;
            v32 += 0xC;
            v28 = i < v31;
            v34 += 0xC;
            if (v28 == 0) break;
        }
    }
    return ret(v28);
}
DECOMP_PORT(00159D00, 0)

static void decomp_00159DD8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x14) == 2);
}
DECOMP_PORT(00159DD8, 0)

static void decomp_00159DE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v28;
    int32_t v7 = 0;
    if (i32(self + 0x14) == 1) {
        if (i32(b * 0xC + i32(self + 0x1C) + 4) == 0) {
            v7 = 1;
        } else {
            int32_t contest_car = call(f_001BBED0, 0x159E28, b);
            v28 = v7;
            if (call_at(i32(i32(contest_car) + 0x3C), 0x159E3C, contest_car) != 0) return ret(v28);
            v7 = 1;
        }
    }
    v28 = v7;
    return ret(v28);
}
DECOMP_PORT(00159DE8, 0)

static void decomp_00159E60(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v2;
    int32_t v11;
    Num r13;
    int32_t k;
    int32_t v79;
    Num r20;
    Num r23;
    int32_t v29;
    int32_t i;
    int32_t v33;
    int32_t v35;
    int32_t m;
    int32_t v108;
    int32_t v45;
    int32_t v47;
    int32_t j;
    int32_t v49;
    int32_t v112;
    int32_t v51;
    int32_t v120;
    v2 = 1;
    v11 = i32(self + 0x14);
    if (v11 == 1) {
        r13 = f32(self + 4);
        r20 = f32(kRaceClock);
        if (!(abs(r13) <= 1.1920929e-07f)) {
            r23 = r20 - r13;
        } else {
            f32(self + 4) = r20;
            r23 = r20 - r20;
        }
        f32(self + 8) = r23;
        if (!(f32(self + 0x58) < r23)) {
            v29 = i32(self + 0x20);
            if (i32(self + 0x50) == 0) {
                v47 = 1;
                j = 0;
                if (v29 > 0) {
                    v49 = 0;
                    for (;;) {
                        v51 = v49 + i32(self + 0x1C);
                        i32(v51 + 8) = i32(v51 + 8) - 1;
                        if (i32(v51 + 4) != 0) v47 = call(f_0015AF98, 0x159FB0, self, j) == 0 ? 0 : v47;
                        ++j;
                        v49 += 0xC;
                        if (j >= i32(self + 0x20)) {
                            if (v47 == 0) goto L159F6C;
                            break;
                        }
                    }
                }
                i32(self + 0x14) = 2;
                if (i32(self + 0x24) != 0) goto L15A004;
                i32(self + 0x10) = 1;
                f32(self + 0xC) = f32(self + 8);
                goto L15A004;
            }
            i = 0;
            if (v29 <= 0) goto L159FF8;
            v33 = 0;
            for (;;) {
                v35 = v33 + i32(self + 0x1C);
                i32(v35 + 8) = i32(v35 + 8) - 1;
                if (i32(v35 + 4) != 0) {
                    if (call(f_0015AF98, 0x159F40, self, i) == 0) {
                        v45 = i32(self + 0x20);
                        goto L159F5C;
                    }
                    i32(self + 0x14) = 2;
                    f32(self + 0xC) = f32(self + 8);
                    i32(self + 0x10) = 1;
                }
                v45 = i32(self + 0x20);
L159F5C:
                ++i;
                v33 += 0xC;
                if (i >= v45) break;
            }
L159F6C:
            v11 = i32(self + 0x14);
L159FF8:
            if (v11 != 2) {
                v2 = i32(self + 0x50);
                if (v2 != 0) return ret(v2);
                v2 = call_at(i32(i32(self) + 0x24), 0x15A0B0, self, i32(self + i32(self + 0x20) * 4 + 0x5C));
                if (v2 != 0) return ret(v2);
                k = 0;
                v79 = i32(self + 0x20);
                for (;;) {
                    v2 = 0xC;
                    if (k >= v79) return ret(v2);
                    if (i32(k * v2 + i32(self + 0x1C) + 4) != 0) {
                        if (call_at(i32(i32(self) + 0x24), 0x15A100, self, k) != 0) {
                            v2 = self + i32(self + 0x20) * 4 + 0x5C;
                            i32(v2) = k;
                            return ret(v2);
                        }
                        v79 = i32(self + 0x20);
                    }
                    ++k;
                }
            }
        } else {
            f32(self + 0xC) = r23;
            i32(self + 0x14) = 2;
        }
L15A004:
        m = 0;
        v108 = call(f_0015B308, 0x15A010, self);
        v2 = i32(self + 0x20);
        v112 = 0 < v108;
        if (v2 > 0) {
            v2 = 0xC;
            for (;;) {
                if (i32(m * v2 + i32(self + 0x1C) + 4) == 0) {
                    v120 = 1;
                    if (v112 == 0) v120 = 2;
                } else {
                    v120 = 1;
                    if (v112 == 1) v120 = 2;
                }
                call(f_002018E0, 0x15A064, m, v120);
                ++m;
                v2 = 0xC;
                if (m >= i32(self + 0x20)) break;
            }
        }
    }
    return ret(v2);
}
DECOMP_PORT(00159E60, 0)

static void decomp_0015A140(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0015B068, self, b);
}
DECOMP_PORT(0015A140, 0)

static void decomp_0015A148(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = call(f_002112E8, 0x15A160, b);
    return ret(i32(v8 * 0xC + i32(self + 0x1C) + 4) == 0 ? 0x20 : 0x10);
}
DECOMP_PORT(0015A148, 0)

static void decomp_0015A198(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v18;
    int32_t contest_car;
    int32_t v41;
    uint64_t v45;
    int32_t v54;
    int32_t i;
    int32_t v56;
    int32_t j;
    int32_t v58;
    int32_t contest_car2;
    int32_t v69;
    int32_t v73;
    int32_t v74;
    i8(frame.sp) = 0;
    v14 = call(f_002112E8, 0x15A1CC, b);
    v18 = i32(self + 0x1C);
    if (i32(v14 * 0xC + v18 + 4) == 0) {
        v54 = i32(self + 0x20);
        i = 0;
        v56 = 0;
        j = 0;
        if (v54 <= 0) {
            v73 = i + j;
        } else {
            v58 = 0;
            for (;;) {
                if (i32(v58 + v18 + 4) == 0) {
                    ++v56;
                } else {
                    contest_car2 = call(f_001BBED0, 0x15A284, v56);
                    v69 = call_at(i32(i32(contest_car2) + 0x3C), 0x15A298, contest_car2);
                    v54 = i32(self + 0x20);
                    if (v69 != 0) {
                        ++j;
                    } else {
                        ++i;
                    }
                    ++v56;
                }
                v58 += 0xC;
                if (v56 >= v54) {
                    v73 = i + j;
                    if (i <= 0) break;
                    v74 = v73 < 2;
                    if (j == 0) {
                        call(f_003A7068, 0x15A2DC, frame.sp, 0x3F5D48 /* "You failed!" */);
                        v41 = i8(frame.sp);
                        goto L15A33C;
                    }
                    v41 = i8(frame.sp);
                    if (v74 != 0) goto L15A33C;
                    call(f_003A7068, 0x15A300, frame.sp, 0x3F5D58 /* "You took out %d of them!" */, j);
                    v41 = i8(frame.sp);
                    goto L15A33C;
                }
                v18 = i32(self + 0x1C);
            }
        }
        if (v73 != 1) {
            call(f_003A7068, 0x15A338, frame.sp, 0x3F5D90 /* "You took them all out!" */);
            v41 = i8(frame.sp);
        } else {
            call(f_003A7068, 0x15A324, frame.sp, 0x3F5D78 /* "You took out the Moth!" */);
            v41 = i8(frame.sp);
        }
    } else {
        contest_car = call(f_001BBED0, 0x15A1F4, v14);
        if (call_at(i32(i32(contest_car) + 0x3C), 0x15A208, contest_car) != 0) {
            v45 = call_wide(f_003A3CC8, 0x15A234, Num(f32(self + 0xC)));
            call(f_003A7068, 0x15A244, frame.sp, 0x3F5D28 /* "You lasted %2.2f seconds!" */, v45);
            v41 = i8(frame.sp);
        } else {
            call(f_003A7068, 0x15A220, frame.sp, 0x3F5D18 /* "You survived!" */);
            v41 = i8(frame.sp);
        }
    }
L15A33C:
    if (v41 != 0) call(f_0011E960, 0x15A34C, frame.sp);
    return ret(1);
}
DECOMP_PORT(0015A198, 0)

static void decomp_0015A378(void) {
    // reads register 2 on entry: v2
    return ret_f(3.0f);
}
DECOMP_PORT(0015A378, kDiffFloatRet)

static void decomp_0015A388(void) {
    const int32_t self = arg(0);
    i32(self + 0x14) = 2;
    return ret(2);
}
DECOMP_PORT(0015A388, 0)

static void decomp_0015A398(void) {
    const int32_t self = arg(0);
    Num r2 = f32(kRaceClock);
    i32(self + 0x14) = 1;
    f32(self + 4) = r2;
    return ret_f(r2, 1);
}
DECOMP_PORT(0015A398, kDiffFloatRet)

static void decomp_0015A3B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v5 = 0xC;
    if (b < i32(self + 0x20)) {
        v5 = b * v5 + i32(self + 0x1C);
        if (i32(v5 + 4) == 0) {
            i32(c + 0x38) = 0;
        } else {
            f32(c + 0x38) = -10.0f;
        }
    }
    i32(c + 0x3C) = 0;
    return ret(v5);
}
DECOMP_PORT(0015A3B0, 0)

static void decomp_0015A3F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = -1;
    int32_t v9 = i32(self + 0x20);
    int32_t i = 0;
    if (v9 > 0) {
        int32_t v11 = i32(self + 0x1C);
        for (;;) {
            v7 = i32(i * 0xC + v11 + 4) != 0 ? i : v7;
            ++i;
            if (i >= v9) break;
        }
    }
    int32_t car = call(f_00179A08, 0x15A448, v7);
    int32_t v25 = i32(b + 0x3A4);
    int32_t j = 0;
    if (v25 > 0) {
        v25 = j * 0xE4;
        for (;;) {
            int32_t v32 = b + v25 + 4;
            if (i32(v32 + 0x3C) != v7) {
                i32(v32 + 0x88) = 0;
                i32(v32 + 0x84) = v7;
                Num r34 = f32(car + 0x1BEC);
                int32_t v35 = i32(car + 0x1BE8);
                f32(v32 + 0x8C) = r34;
                i32(v32 + 0x98) = v35;
                Num r36 = f32(car + 0x1BF0);
                f32(v32 + 0x90) = r36;
                f32(v32 + 0x94) = r36 - r34;
            } else {
                i32(v32 + 0x84) = -1;
            }
            i32(v32 + 0x9C) = -1;
            i32(v32 + 0xCC) = -1;
            i32(v32 + 0xB4) = -1;
            ++j;
            v25 = j * 0xE4;
            if (j >= i32(b + 0x3A4)) break;
        }
    }
    return ret(v25);
}
DECOMP_PORT(0015A3F0, 0)

static void decomp_0015A4E8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r47;
    int32_t v24;
    int32_t v25;
    if (i32(c * 0xC + i32(self + 0x1C) + 4) == 0) {
        u64(frame.sp) = u64(self + 0x30);
        v25 = call(f_0012A270, 0x15A560);
        v24 = c - (i32(self + 0x20) - v25);
    } else {
        u64(frame.sp) = u64(self + 0x28);
        int32_t v20 = call(f_0012A270, 0x15A538);
        v24 = c;
        v25 = i32(self + 0x20) - v20;
    }
    Num r38 = (f32(self + 0x28) - f32(self + 0x30)) / (f32(self + 0x34) - f32(self + 0x2C));
    if ((v25 & 1) == 0) {
        r47 = to_float((v24 + (int32_t)((uint32_t)v24 >> 0x1F)) >> 1) * 8.0f + 4.0f;
    } else {
        r47 = to_float((v24 + (int32_t)((uint32_t)(v24 + 1) >> 0x1F) + 1) >> 1) * 8.0f;
    }
    Num r76 = to_float((v24 & 1) != 0 ? -1 : 1) * sqrt(r47 * r47 / (r38 * r38 + 1.0f));
    f32(frame.sp + 0x10) = f32(frame.sp) + r76;
    f32(frame.sp + 0x14) = f32(frame.sp + 4) + r76 * r38;
    call(f_001D8F58, 0x15A654, b, frame.sp + 0x10, self + 0x38);
    i32(b + 0x44) = 2;
    return ret(1);
}
DECOMP_PORT_INSIDE(0015A4E8, 0)

static void decomp_0015A678(void) {
    Frame frame(0x60);
    int32_t v23 = result();
    const int32_t self = arg(0);
    int32_t v4 = -1;
    int32_t i = 0;
    i32(self + 4) = 0;
    int32_t v12 = i32(self + 0x20);
    i32(self + 8) = 0;
    i32(self + 0x10) = 0;
    i32(self + 0x14) = 0;
    if (v12 > 0) {
        int32_t v14 = 0;
        for (;;) {
            call(f_0015B328, 0x15A6CC, i32(self + 0x1C) + v14);
            if (v4 != -1) {
                v12 = i32(self + 0x20);
            } else {
                v4 = i32(v14 + i32(self + 0x1C) + 4) != 0 ? i : v4;
                v12 = i32(self + 0x20);
            }
            ++i;
            v23 = i < v12;
            v14 += 0xC;
            if (v23 == 0) break;
        }
    }
    int32_t j = 0;
    if (v12 > 0) {
        for (;;) {
            int32_t v26 = j * 4;
            ++j;
            i32(self + v26 + 0x60) = v4;
            v23 = j < i32(self + 0x20);
            if (v23 == 0) break;
        }
    }
    return ret(v23);
}
DECOMP_PORT(0015A678, 0)

static void decomp_0015A748(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F5E28;
    int32_t v10 = i32(self + 0x5C);
    if (v10 != 0) {
        call(f_0012DC30, 0x15A780, v10);
        i32(self + 0x5C) = 0;
    }
    call(f_0012DC30, 0x15A790, i32(0x3CD73C));
    int32_t v22 = i32(self + 0x1C);
    i32(0x3CD73C) = 0;
    i32(0x3CD738) = 0;
    if (v22 != 0) call(f_0012DC38, 0x15A7AC, v22);
    i32(self + 0x1C) = 0;
    return tail(frame, f_001DA9C8, self, b);
}
DECOMP_PORT(0015A748, 0)

static void decomp_0015A7D0(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    Num r263;
    Num r21;
    int32_t v22;
    int32_t v26;
    Num r28;
    Num r32;
    int32_t v38;
    int32_t v43;
    Num r45;
    int32_t v51;
    Num r53;
    Num r68;
    Num r71;
    Num r74;
    int32_t car;
    Num r87;
    Num r91;
    int32_t car2;
    Num r103;
    Num r108;
    Num r111;
    int32_t v138;
    Num r141;
    int32_t v143;
    Num r147;
    int32_t v148;
    Num r155;
    Num r156;
    Num r158;
    Num r160;
    Num r166;
    Num r172;
    Num r173;
    Num r175;
    Num r176;
    Num r177;
    Num r184;
    Num r188;
    int32_t v189;
    Num r190;
    Num r191;
    Num r192;
    Num r193;
    Num r194;
    int32_t v198;
    int32_t v207;
    Num r212;
    Num r214;
    Num r225;
    Num r227;
    int32_t v233;
    Num r254;
    call(f_00144BC0, 0x15A814, self + 4);
    r21 = 0.0f;
    v22 = i32(self + 0x1C);
    v26 = i32(self + 0x18);
    r28 = f32(v22 + 0x84);
    r32 = f32(v22 + 0x90);
    f32(frame.sp) = f32(v22 + 0x88) + f32(v22 + 0x7C) * 5.0f;
    f32(frame.sp + 4) = r32 + r28 * 5.0f;
    if (call(f_001DA528, 0x15A858, v26) != 0) {
        v38 = i32(self + 0x38);
        if (v38 <= 0) {
            r45 = f32(self + 0x24);
            f32(frame.sp + 0x10) = f32(v22 + 0x88);
            v51 = i32(self + 0x3C);
            r53 = r45 * 50.0f + 25.0f;
            f32(frame.sp + 0x14) = f32(v22 + 0x90);
            if ((uint32_t)v51 >= (uint32_t)6) {
                call(f_00331DF0, 0x15AA40, 0x3F5DE8 /* "WrangleDriver: Invalid state %d" */, v51);
            } else {
                if (v51 == 0) {
                    call(f_0015B528, 0x15A8E8, self);
                    v43 = i32(self + 0x34);
                    goto L15AA44;
                }
                if (v51 == 1) {
                    car2 = call(f_00179A08, 0x15A8F8, i32(self + 0x28));
                    r103 = f32(v22 + 0x88) - f32(car2 + 0x88);
                    f32(frame.sp + 0x20) = r103;
                    r108 = f32(v22 + 0x8C) - f32(car2 + 0x8C);
                    f32(frame.sp + 0x24) = r108;
                    r111 = f32(v22 + 0x90) - f32(car2 + 0x90);
                    f32(frame.sp + 0x28) = r111;
                    f32(frame.sp) = f32(car2 + 0x88);
                    r21 = (sqrt(r103 * r103 + r108 * r108 + r111 * r111) + 30.0f) * 0.5f;
                    f32(frame.sp + 4) = f32(car2 + 0x90);
                } else if (v51 == 4) {
                    r21 = r53;
                    car = call(f_00179A08, 0x15A9DC, i32(self + 0x28));
                    r87 = f32(car + 0x88);
                    f32(frame.sp + 0x20) = r87;
                    r91 = f32(car + 0x90);
                    f32(frame.sp) = f32(frame.sp + 0x10) - r87;
                    f32(frame.sp + 0x24) = r91;
                    f32(frame.sp + 4) = f32(frame.sp + 0x14) - r91;
                } else {
                    if (v51 == 5) {
                        r21 = r53;
                        call(f_0015B468, 0x15AA1C, frame.sp + 0x20, self, i32(self + 0x28));
                        u64(frame.sp) = u64(frame.sp + 0x20);
                        v43 = i32(self + 0x34);
                        goto L15AA44;
                    }
                    u64(frame.sp) = u64(self + 0x2C);
                    r68 = f32(frame.sp + 0x10) - f32(frame.sp);
                    r71 = f32(frame.sp + 0x14) - f32(frame.sp + 4);
                    f32(frame.sp + 0x20) = r68;
                    r74 = sqrt(r68 * r68 + r71 * r71);
                    f32(frame.sp + 0x24) = r71;
                    r21 = r74 * 0.5f;
                    if (r74 < 12.0f) i32(self + 0x3C) = 0;
                }
            }
            v43 = i32(self + 0x34);
        } else {
            i32(self + 0x38) = v38 - 1;
            if (v38 == 1) i32(self + 0x38) = -59;
            r21 = -20.0f;
            v43 = i32(self + 0x34);
        }
L15AA44:
        i32(self + 0x34) = v43 - 1;
        if (v43 - 1 <= 0) i32(self + 0x3C) = 0;
        if (i32(self + 0x3C) != 3 && call(f_00151930, 0x15AA70, i32(self + 0x1C), i32(0x3CD73C)) == 0) i32(self + 0x3C) = 0;
    }
    v138 = call(f_00179888, 0x15AA80);
    r141 = f32(frame.sp);
    if (v138 == 0) {
        r147 = f32(frame.sp + 4);
        v148 = i32(self + 4);
        i32(frame.sp + 0x34) = 0;
        f32(frame.sp + 0x30) = r141;
        f32(frame.sp + 0x38) = r147;
        r155 = f32(frame.sp + 0x34);
        r156 = r141 - f32(v148 + 0x88);
        f32(frame.sp + 0x40) = r156;
        r158 = -f32(v148 + 0x8C);
        f32(frame.sp + 0x44) = r158;
        r160 = r147 - f32(v148 + 0x90);
        f32(frame.sp + 0x48) = r160;
        r166 = r156 * f32(v148 + 0x64) + r158 * f32(v148 + 0x68) + r160 * f32(v148 + 0x6C);
        r172 = r156 * f32(v148 + 0x7C) + r158 * f32(v148 + 0x80) + r160 * f32(v148 + 0x84);
        r173 = f32(v148 + 0x70);
        r175 = r166 * r166 + r172 * r172;
        r176 = f32(v148 + 0x74);
        r177 = f32(v148 + 0x78);
        f32(frame.sp + 0x40) = r166;
        f32(frame.sp + 0x44) = r156 * r173 + r158 * r176 + r160 * r177;
        f32(frame.sp + 0x48) = r172;
        f32(frame.sp + 0x50) = r166;
        f32(frame.sp + 0x54) = r172;
        if (0.001f < r175) {
            r175 = sqrt(r175);
            r184 = 1.0f / r175;
            f32(frame.sp + 0x54) = r172 * r184;
            f32(frame.sp + 0x50) = r166 * r184;
        }
        r188 = f32(v148 + 0x1B64);
        v189 = 1;
        if (!(r21 < r155)) v189 = 0;
        r190 = abs(r21);
        r191 = r155;
        r192 = r191;
        r193 = r192;
        r194 = r190;
        if (v189 == 0) {
            v198 = 1.0f < f32(frame.sp + 0x48);
        } else {
            v198 = f32(frame.sp + 0x48) < -1.0f;
        }
        if (!v198) {
            r225 = max(-1.0f, min(f32(frame.sp + 0x40), 1.0f));
            if (!(r188 < 13.333333f)) r193 = 0.7f;
            v207 = i32(self + 4);
        } else {
            i32(frame.sp + 0x60) = 0;
            f32(frame.sp + 0x64) = 1.0f;
            v207 = i32(self + 4);
            r212 = f32(v207 + 0x484);
            r214 = 1.0f * f32(frame.sp + 0x50) + -f32(frame.sp + 0x60) * f32(frame.sp + 0x54);
            if (v189 == 0) {
                r225 = r214 / r212;
            } else {
                r225 = max(-1.0f, min((r214 + f32(v207 + 0x114) * 0.9f) / r212, 1.0f));
            }
            r227 = r175;
            if (i32(self + 8) != 0) {
                v233 = call(f_0013E7B8, 0x15AC78, r227, Num(r188 - r194), r188, Num(9.81f));
                v207 = i32(self + 4);
                if (v233 != 0) r190 = 4.4444447f;
            }
        }
        r254 = f32(v207 + 0x1B80);
        r263 = r254 + (max(-1.0f, min(r225, 1.0f)) - r254) * 0.5f;
        if (!(r190 == 0.0f)) {
            if (!(r190 < r188)) {
                r191 = max(max(0.0f, min((r190 - r188) / 2.2222223f, 1.0f)), r155);
            } else {
                r193 = max(max(0.0f, min((r188 - r190 - 2.2222223f) / 4.444444f, 1.0f)), r193);
            }
        } else {
            r193 = 1.0f;
        }
        if (0.01f < r193) r191 = 0.0f;
        if (v189 == 0) {
            call(f_0018AA78, 0x15AE0C, i32(self + 4), r263);
            call(f_0018AA70, 0x15AE24, i32(self + 4), Num(max(0.0f, min(r191, 1.0f))));
            call(f_0018AA68, 0x15AE38, i32(self + 4), Num(max(0.0f, min(r193, 1.0f))));
            call(f_0018AA58, 0x15AE44, i32(self + 4), r192);
            call(f_0018AA30, 0x15AE4C, i32(self + 4));
        } else {
            call(f_0018AA50, 0x15ADC0, i32(self + 4), -1);
            call(f_0018AA70, 0x15ADCC, i32(self + 4), r191);
            call(f_0018AA68, 0x15ADD8, i32(self + 4), r193);
            call(f_0018AA78, 0x15ADE4, i32(self + 4), r263);
            call(f_0018AA60, 0x15ADF4, i32(self + 4), Num(1.0f));
        }
        v143 = call(f_0018AA28, 0x15AE58);
    } else {
        v143 = call(f_00144B60, 0x15AA90, self + 4);
    }
    return ret(v143);
}
DECOMP_PORT(0015A7D0, 0)

static void decomp_0015AE90(void) {
    int32_t v6 = result();
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    if (d >= 0x1B) {
        int32_t v3 = i32(self + 0x38);
        if (v3 < 0) {
            i32(self + 0x38) = v3 + 1;
            return ret(v3 + 1);
        }
        v6 = 0x77;
        if (v3 == 0) i32(self + 0x38) = v6;
    }
    return ret(v6);
}
DECOMP_PORT(0015AE90, 0)

static void decomp_0015AEC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015AEC8, 0)

static void decomp_0015AED0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x38), 0x15AEE8, self));
}
DECOMP_PORT(0015AED0, 0)

static void decomp_0015AEF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015AEF8, 0)

static void decomp_0015AF00(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    i32(self + 0x3C) = 0;
    f32(self + 0x2C) = 0.0f;
    i32(self + 0x38) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x28) = 0;
    f32(self + 0x30) = 0.0f;
    return ret_f(0.0f);
}
DECOMP_PORT(0015AF00, kDiffFloatRet)

static void decomp_0015AF20(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x1C) = b;
    int32_t v8 = i32(b + 0x1DC);
    i32(self + 4) = b;
    i32(self + 0x18) = v8;
    i32(b + 0x1BE4) = 1;
    int32_t v9 = call(f_00213260, 0x15AF4C);
    i32(self + 0x20) = call(f_00159B60, 0x15AF58, i32(self + 0x18), v9);
    f32(self + 0x24) = call_f(f_0015B060, 0x15AF68, i32(0x3CD738));
    return ret(call_at(i32(i32(self) + 0x38), 0x15AF7C, self));
}
DECOMP_PORT(0015AF20, 0)

static void decomp_0015AF90(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00197758, self, b);
}
DECOMP_PORT(0015AF90, 0)

static void decomp_0015AF98(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r33;
    int32_t contest_car2;
    int32_t car;
    int32_t contest_car;
    int32_t v27;
    int32_t v28;
    car = call(f_00179A08, 0x15AFBC, b);
    contest_car = call(f_001BBED0, 0x15AFC8, b);
    v27 = 1;
    if (call_at(i32(i32(contest_car) + 0x3C), 0x15AFDC, contest_car) == 0) {
        v28 = i32(self + 0x5C);
        if (v28 == 0) {
            r33 = f32(car + 0x74);
        } else {
            if (call(f_00151930, 0x15AFF8, car, v28) == 0) goto L15B024;
            r33 = f32(car + 0x74);
        }
        if (!(r33 < -0.2929f)) {
            v27 = 0;
            return ret(v27);
        }
L15B024:
        contest_car2 = call(f_001BBED0, 0x15B02C, b);
        call_at(i32(i32(contest_car2) + 0x34), 0x15B040, contest_car2, -1);
        v27 = 1;
    }
    return ret(v27);
}
DECOMP_PORT(0015AF98, 0)

static void decomp_0015B060(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x18));
}
DECOMP_PORT(0015B060, kDiffFloatRet | kDiffNoResult)

static void decomp_0015B068(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v94;
    call(f_0011E030, 0x15B090, 1);
    int32_t v16 = call(f_002112E8, 0x15B098, b);
    if (i32(v16 * 0xC + i32(self + 0x1C) + 4) != 0) {
        Num r29 = 100.0f;
        Num r33 = 0.0f;
        Num r34 = f32(self + 8);
        if (i32(self + 0x50) != 0) {
            r29 = r33;
            r33 = 100.0f;
        }
        Num r35 = f32(self + 0x54);
#ifndef DECOMP_PARITY_TEST
        Num span = f32(self + 0x58) - r35;
        Num frac = span > 1e-4f ? max(0.0f, min((r34 - r35) / span, 1.0f)) : Num(1.0f);
        call(f_0011DF78, 0x15B134, 0x3F5DA8 /* "SCORE" */, to_int(r29 + (r33 - r29) * frac), 0, 3, Num(1.0f));
#else
        call(f_0011DF78, 0x15B134, 0x3F5DA8 /* "SCORE" */, to_int(r29 + (r33 - r29) * max(0.0f, min((r34 - r35) / (f32(self + 0x58) - r35), 1.0f))), 0, 3, Num(1.0f));
#endif
    }
    uint64_t v59 = call_wide(f_003A3CC8, 0x15B144, Num(f32(self + 8)));
    call(f_003A7068, 0x15B154, frame.sp, 0x3F5DB0 /* "TIME %2.2fs." */, v59);
    int32_t v74 = 1;
    if (!(f32(self + 0x58) - f32(self + 8) <= 10.0f)) v74 = 0;
    call(f_0011DF78, 0x15B194, frame.sp, v74, 0, 1, Num(1.0f));
    int32_t v88 = v16 * 0xC + i32(self + 0x1C);
    if (i32(v88 + 4) == 0) {
        if (i32(self + 0x50) == 0) {
            v94 = i32(self + v16 * 4 + 0x60);
        } else {
            v94 = call(f_0015B7E8, 0x15B1C4);
        }
        int32_t car = call(f_00179A08, 0x15B1E0, v94);
        f32(frame.sp + 0x20) = f32(car + 0x88);
        f32(frame.sp + 0x24) = f32(car + 0x90);
        int32_t car2 = call(f_00179A08, 0x15B1F8, v16);
        Num r109 = f32(car2 + 0x88);
        f32(frame.sp + 0x30) = r109;
        Num r115 = r109 - f32(frame.sp + 0x20);
        Num r116 = f32(car2 + 0x90);
        Num r121 = r116 - f32(frame.sp + 0x24);
        f32(frame.sp + 0x34) = r116;
        f32(frame.sp + 0x40) = r115;
        f32(frame.sp + 0x44) = r121;
        int32_t v134 = call(f_00159590, 0x15B270, (int32_t)0xFF3F3FDFu, (int32_t)0xFFDF3F3Fu, Num(max(0.0f, min((sqrt(r115 * r115 + r121 * r121) - 50.0f) / -47.0f, 1.0f))));
        v88 = call(f_0011C4A0, 0x15B280, frame.sp + 0x20, b, v134);
    }
    return ret(v88);
}
DECOMP_PORT(0015B068, 0)

static void decomp_0015B2A0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r1 = 100.0f;
    Num r6 = 0.0f;
    if (i32(self + 0x50) != 0) {
        r6 = 100.0f;
        r1 = 0.0f;
    }
    Num r7 = f32(self + 0x54);
#ifndef DECOMP_PARITY_TEST
    Num span = f32(self + 0x58) - r7;
    Num frac = span > 1e-4f ? max(0.0f, min((x0 - r7) / span, 1.0f)) : Num(1.0f);
    return ret(to_int(r1 + (r6 - r1) * frac));
#else
    return ret(to_int(r1 + (r6 - r1) * max(0.0f, min((x0 - r7) / (f32(self + 0x58) - r7), 1.0f))));
#endif
}
DECOMP_PORT(0015B2A0, 0)

static void decomp_0015B308(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_0015B2A0, 0x15B318, self, Num(f32(self + 0xC))));
}
DECOMP_PORT(0015B308, 0)

static void decomp_0015B328(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 8) = 0;
    return;
}
DECOMP_PORT(0015B328, kDiffNoResult)

static void decomp_0015B330(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0018AA70, 0x15B354, i32(self), Num(0.0f));
    call(f_0018AA68, 0x15B364, i32(self), Num(1.0f));
    return tail(frame, f_0018AA80, i32(self), Num(0.0f));
}
DECOMP_PORT(0015B330, 0)

static void decomp_0015B380(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v6 = i32(self + 0xC);
    i32(self + 0xC) = v6 - 1;
    if (v6 != 1) return ret(v6 - 1);
    if (!(f32(i32(self) + 0x74) < 0.1f)) {
        v17 = self;
    } else {
        call(f_0018A970, 0x15B3CC);
        v17 = self;
    }
    return tail(frame, f_00144BB0, v17);
}
DECOMP_PORT(0015B380, 0)

static void decomp_0015B3F0(void) {
    return ret(0);
}
DECOMP_PORT(0015B3F0, 0)

static void decomp_0015B3F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015B3F8, 0)

static void decomp_0015B400(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015B400, 0)

static void decomp_0015B408(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015B408, 0)

static void decomp_0015B410(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015B410, 0)

static void decomp_0015B418(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015B418, 0)

static void decomp_0015B420(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015B420, 0)

static void decomp_0015B428(void) {
    return ret(0);
}
DECOMP_PORT(0015B428, 0)

static void decomp_0015B430(void) {
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    // reads register 2 on entry: v2
    i32(e) = 0;
    i32(d) = 0;
    return;
}
DECOMP_PORT(0015B430, 0)

static void decomp_0015B440(void) {
    return ret(0);
}
DECOMP_PORT(0015B440, 0)

static void decomp_0015B448(void) {
    return ret(0);
}
DECOMP_PORT(0015B448, 0)

static void decomp_0015B450(void) {
    return ret(0);
}
DECOMP_PORT(0015B450, 0)

static void decomp_0015B458(void) {
    return tail(f_00331DF0, 0x3F5CA0 /* "idriver: SetCar not overridden" */);
}
DECOMP_PORT(0015B458, 0)

static void decomp_0015B468(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r26;
    int32_t car = call(f_00179A08, 0x15B488, c);
    Num r14 = f32(car + 0x104);
    int32_t v16 = i32(b + 0x1C);
    f32(frame.sp) = r14;
    Num r19 = f32(car + 0x10C);
    f32(frame.sp + 4) = r19;
    f32(frame.sp + 0x10) = f32(v16 + 0x88);
    f32(frame.sp + 0x14) = f32(v16 + 0x90);
    if (!(abs(r19) <= 1.1920929e-07f)) {
        r26 = -r14 / r19;
    } else {
        r26 = 1000.0f;
    }
    Num r35 = f32(frame.sp + 0x14);
    f32(self) = f32(frame.sp + 0x10) + 59.94f;
    f32(self + 4) = r35 + r26 * 59.94f;
    return ret(self);
}
DECOMP_PORT(0015B468, kDiffNoResult)

static void decomp_0015B528(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    Num r64;
    Num r65;
    int32_t v70;
    uint64_t v75;
    int32_t v12;
    int32_t v78;
    int32_t roll;
    int32_t v88;
    int32_t v92;
    int32_t v41;
    int32_t v112;
    int32_t v52;
    int32_t v117;
    int32_t v54;
    Num r57;
    int32_t v58;
    Num r59;
    Num r61;
    v12 = call(f_00213260, 0x15B554);
    roll = call(f_0012F4F0, 0x15B564, 4, 0x64);
    f32(self + 0x34) = bits(to_int(to_float(roll) * 0.030303031f + 179.81999f));
    if (i32(self + 0x20) == 0) {
        v112 = 0;
        i32(self + 0x3C) = 1;
        for (;;) {
            v75 = roll + v112;
            if (v112 >= v12) break;
            v117 = modulo(v75, v12);
            if (v117 == i32(self + 0x18)) {
                ++v112;
            } else {
                v75 = call(f_00159B60, 0x15B7B4, v117, v12);
                ++v112;
                if (v75 != 0) {
                    i32(self + 0x28) = v117;
                    break;
                }
            }
        }
    } else {
        if (call(f_00151930, 0x15B5B4, i32(self + 0x1C), i32(0x3CD73C)) != 0) {
            if (call(f_0015B978, 0x15B5CC, self, roll) != 0) goto L15B5EC;
            v41 = 4;
            if (roll >= 0x19) v41 = 2;
        } else {
            v41 = 3;
        }
        i32(self + 0x3C) = v41;
L15B5EC:
        v52 = 0;
        v54 = call(f_0015B7F0, 0x15B600, i32(0x3CD738), frame.sp, i32(self + 0x18));
        r57 = f32(frame.sp);
        if (v54 != 0) {
            v58 = i32(self + 0x1C);
            r59 = f32(v58 + 0x88);
            f32(frame.sp + 0x10) = r59;
            r61 = r57 - r59;
            r64 = f32(v58 + 0x90);
            f32(frame.sp + 0x20) = r61;
            r65 = f32(frame.sp + 4) - r64;
            f32(frame.sp + 0x14) = r64;
            f32(frame.sp + 0x24) = r65;
            if (r61 * r61 + r65 * r65 < 49.0f) {
                v52 = 1;
                i32(self + 0x3C) = 4;
            }
        }
        v70 = i32(self + 0x3C);
        if (v70 == 3) {
            i32(self + 0x34) = 0x77;
            v75 = u64(0x3CD730);
            u64(self + 0x2C) = v75;
        } else {
            v75 = 2;
            if (v70 >= 4) {
                v75 = 4;
                if (v70 == 4) {
                    v75 = -1;
                    v88 = 0;
                    i32(self + 0x28) = -1;
                    if (v12 > 0) {
                        v75 = roll + v88;
                        for (;;) {
                            v92 = modulo(v75, v12);
                            if (v92 == i32(self + 0x18)) {
                                ++v88;
                            } else {
                                if (v52 != 0) {
                                    if (call(f_00159B60, 0x15B71C, v92, v12) == 0) {
                                        ++v88;
                                        goto L15B72C;
                                    }
                                    i32(self + 0x28) = v92;
                                } else {
                                    if (call(f_00159B60, 0x15B704, v92, v12) != 0) {
                                        ++v88;
                                        goto L15B72C;
                                    }
                                    i32(self + 0x28) = v92;
                                }
                                ++v88;
                            }
L15B72C:
                            v75 = v88 < v12;
                            if (v75 == 0) break;
                            v75 = roll + v88;
                            if (i32(self + 0x28) != -1) break;
                        }
                    }
                }
            } else if (v70 == v75) {
                v78 = i32(0x3CD73C);
                v75 = modulo(roll, i32(v78 + 0x800)) * 8 + v78;
                u64(self + 0x2C) = u64(v75);
            }
        }
    }
    return ret(v75);
}
DECOMP_PORT(0015B528, kDiffNoResult)

static void decomp_0015B7E8(void) {
    return ret(0);
}
DECOMP_PORT(0015B7E8, 0)

static void decomp_0015B7F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v33;
    int32_t v5;
    int32_t v38;
    int32_t v7;
    int32_t v39;
    int32_t v10;
    int32_t v11;
    int32_t car;
    int32_t v48;
    int32_t v20;
    int32_t v25;
    v5 = 0;
    v7 = i32(self + 0x20);
    if (v7 > 0) {
        v10 = 0;
        v11 = v7 & 3;
        if (v7 > 0) {
            if (v11 == 0) goto L15B8A0;
            if (v11 >= 2) {
                if (v11 >= 3) {
                    v10 += 0xC;
                    if (c != 0 && i32(i32(self + 0x1C) + 4) != 0) goto L15B91C;
                    ++v5;
                }
                if (v5 == c) {
                    v10 += 0xC;
                } else {
                    v20 = i32(v10 + i32(self + 0x1C) + 4);
                    v10 += 0xC;
                    if (v20 != 0) goto L15B91C;
                }
                ++v5;
            }
        }
        if (v5 == c) {
            ++v5;
        } else {
            if (i32(v10 + i32(self + 0x1C) + 4) != 0) goto L15B91C;
            ++v5;
        }
        v10 += 0xC;
        if (v5 >= v7) goto L15B950;
L15B8A0:
        for (;;) {
            v25 = v5 + 1;
            if (v5 != c && i32(v10 + i32(self + 0x1C) + 4) != 0) break;
            if (v25 != c && i32(v10 + i32(self + 0x1C) + 0x10) != 0) {
                v5 = v25;
                break;
            }
            v33 = v5 + 2;
            if (v33 != c && i32(v10 + i32(self + 0x1C) + 0x1C) != 0) {
                v5 = v33;
                break;
            }
            v38 = v5 + 3;
            v39 = v10 + 0x24;
            if (v38 == c) {
                v5 += 4;
            } else {
                v5 += 4;
                if (i32(v39 + i32(self + 0x1C) + 4) != 0) {
                    v5 = v38;
                    break;
                }
            }
            v10 += 0x30;
            if (v5 >= v7) goto L15B950;
        }
L15B91C:
        car = call(f_00179A08, 0x15B924, v5);
        v48 = 1;
        f32(b) = f32(car + 0x88);
        f32(b + 4) = f32(car + 0x90);
        return ret(v48);
    }
L15B950:
    v48 = 0;
    return ret(v48);
}
DECOMP_PORT(0015B7F0, 0)

static void decomp_0015B968(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = 0x3C;
    return ret(0x3C);
}
DECOMP_PORT(0015B968, 0)

static void decomp_0015B978(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t car2;
    Num r71;
    Num r74;
    Num r77;
    Num r80;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v82;
    int32_t v83;
    Num r24;
    int32_t v25;
    int32_t v89;
    int32_t v27;
    int32_t car3;
    int32_t v34;
    Num r98;
    int32_t car;
    Num r101;
    Num r104;
    Num r43;
    Num r107;
    Num r46;
    Num r49;
    Num r52;
    int32_t v62;
    v17 = 0;
    if (to_float(b) < f32(self + 0x24)) {
        v18 = -1;
        v19 = call(f_00213260, 0x15B9C8);
        r24 = 160.0f;
        v25 = 0;
        if (v19 > 0) {
            if (v19 > 0 && (v19 & 1) == 0) {
                v27 = i32(self + 0x18);
            } else {
                if (i32(self + 0x18) == 0) {
                    ++v25;
                } else {
                    if (call(f_00159B60, 0x15BA04, 0, v19) != 0) {
                        ++v25;
                    } else {
                        v34 = i32(self + 0x1C);
                        car = call(f_00179A08, 0x15BA18, 0);
                        r43 = f32(v34 + 0x88) - f32(car + 0x88);
                        f32(frame.sp) = r43;
                        r46 = f32(v34 + 0x8C) - f32(car + 0x8C);
                        f32(frame.sp + 4) = r46;
                        r49 = f32(v34 + 0x90) - f32(car + 0x90);
                        r52 = r43 * r43 + r46 * r46 + r49 * r49;
                        f32(frame.sp + 8) = r49;
                        if (r52 < r24) {
                            r24 = r52;
                            v18 = 0;
                        }
                        ++v25;
                    }
                }
                if (v25 >= v19) goto L15BBA4;
                v27 = i32(self + 0x18);
            }
            for (;;) {
                if (v25 == v27) {
                    v82 = i32(self + 0x18);
                } else {
                    if (call(f_00159B60, 0x15BA9C, v25, v19) != 0) {
                        v82 = i32(self + 0x18);
                    } else {
                        v62 = i32(self + 0x1C);
                        car2 = call(f_00179A08, 0x15BAB0, v25);
                        r71 = f32(v62 + 0x88) - f32(car2 + 0x88);
                        f32(frame.sp) = r71;
                        r74 = f32(v62 + 0x8C) - f32(car2 + 0x8C);
                        f32(frame.sp + 4) = r74;
                        r77 = f32(v62 + 0x90) - f32(car2 + 0x90);
                        r80 = r71 * r71 + r74 * r74 + r77 * r77;
                        f32(frame.sp + 8) = r77;
                        if (r80 < r24) {
                            r24 = r80;
                            v18 = v25;
                        }
                        v82 = i32(self + 0x18);
                    }
                }
                v83 = v25 + 1;
                if (v83 == v82) {
                    v25 += 2;
                } else {
                    if (call(f_00159B60, 0x15BB24, v83, v19) != 0) {
                        v25 += 2;
                    } else {
                        v89 = i32(self + 0x1C);
                        car3 = call(f_00179A08, 0x15BB38, v83);
                        r98 = f32(v89 + 0x88) - f32(car3 + 0x88);
                        f32(frame.sp) = r98;
                        r101 = f32(v89 + 0x8C) - f32(car3 + 0x8C);
                        f32(frame.sp + 4) = r101;
                        r104 = f32(v89 + 0x90) - f32(car3 + 0x90);
                        r107 = r98 * r98 + r101 * r101 + r104 * r104;
                        f32(frame.sp + 8) = r104;
                        if (r107 < r24) {
                            v18 = v83;
                            r24 = r107;
                        }
                        v25 += 2;
                    }
                }
                if (v25 >= v19) break;
                v27 = i32(self + 0x18);
            }
        }
L15BBA4:
        if (v18 == -1) {
            v17 = 0;
        } else {
            i32(self + 0x28) = v18;
            i32(self + 0x3C) = 5;
            v17 = 1;
        }
    }
    return ret(v17);
}
DECOMP_PORT(0015B978, 0)
