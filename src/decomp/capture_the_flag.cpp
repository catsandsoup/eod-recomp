// Capture the Flag: flags, bases and the drivers.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011C4A0(void), f_0011DEE0(void), f_0011E020(void), f_0011E960(void), f_0012DC38(void), f_0012F4F0(void);
void f_0013F8B8(void), f_00151930(void), f_00164358(void), f_001654F0(void), f_00165538(void), f_00165720(void), f_001658E0(void);
void f_00165C78(void), f_00175AF0(void), f_00179A08(void), f_001D8F58(void), f_001DA9C8(void), f_002112E8(void), f_00213238(void);
void f_00327610(void), f_00327878(void), f_003278D8(void), f_003A5FD0(void), f_003A7068(void);
}

using namespace decomp_lang;

static void decomp_00164358(void) {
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
DECOMP_PORT(00164358, 0)

static void decomp_00164A28(void) {
    Frame frame(0x10);
    call(f_00119290, 0x164A3C, 0x447058);
    Num r10 = f32(0x3F0FF4);
    f32(0x447050) = r10;
    i32(0x44704C) = (int32_t)0xFFFF0000u;
    i32(0x447048) = 0x7F000000;
    f32(0x447054) = r10;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(00164A28, kDiffFloatRet)

static void decomp_00164A78(void) {
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v18;
    if (!(abs(f32(b) - f32(c)) <= 1.1920929e-07f)) {
        v18 = 0;
    } else if (!(abs(f32(b + 4) - f32(c + 4)) <= 1.1920929e-07f)) {
        v18 = 0;
    } else {
        v18 = 1;
    }
    return ret(v18);
}
DECOMP_PORT(00164A78, 0)

static void decomp_00164AE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b == i32(self + 0x8050));
}
DECOMP_PORT(00164AE8, 0)

static void decomp_00164B00(void) {
    return ret(1);
}
DECOMP_PORT(00164B00, 0)

static void decomp_00164B08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b == i32(self + 0x8050));
}
DECOMP_PORT(00164B08, 0)

static void decomp_00164B20(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v18;
    if (b != 0) {
        v18 = 0;
        if (b == 1) {
            if (i32(self + 0x8050) != -1) {
                int32_t v52 = call(f_002112E8, 0x164C00, e);
                int32_t v55 = i32(self + 0x8050);
                v18 = 0;
                if (v52 == v55) return ret(v18);
                int32_t car = call(f_00179A08, 0x164C14, v55);
                int32_t v61 = i32(car + 0x90);
                u64(c) = u64(car + 0x88);
                i32(c + 8) = v61;
            } else {
                int32_t v38 = i32(self + 0x8054);
                Num r46 = f32(v38 * 8 + self + 8);
                i32(c + 4) = 0;
                f32(c) = r46;
                f32(c + 8) = f32(v38 * 8 + self + 0xC);
                f32(c + 4) = f32(v38 * 0xC0 + self + 0x352C);
            }
            v18 = 1;
            i32(d) = (int32_t)0xFF0000FFu;
        }
    } else {
        int32_t v17 = i32(self + 0x8058);
        v18 = 1;
        i32(d) = (int32_t)0xFFFF0000u;
        Num r26 = f32(v17 * 8 + self + 8);
        i32(c + 4) = 0;
        f32(c) = r26;
        f32(c + 8) = f32(v17 * 8 + self + 0xC);
        f32(c + 4) = f32(v17 * 0xC0 + self + 0x352C);
    }
    return ret(v18);
}
DECOMP_PORT(00164B20, 0)

static void decomp_00164C58(void) {
    const int32_t self = arg(0);
    i32(self + 0x8034) = 0;
    return ret(0x8000);
}
DECOMP_PORT(00164C58, 0)

static void decomp_00164C68(void) {
    const int32_t self = arg(0);
    i32(self + 0x8034) = 1;
    return ret(0x8000);
}
DECOMP_PORT(00164C68, 0)

static void decomp_00164C80(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x164CA8, b, 0, 0x620);
    int32_t v17 = i32(self + 0x8030);
    i8(b + 8) = 0;
    i32(b) = v17;
    int32_t v18 = i32(self + 0x8030);
    int32_t i = 0;
    if (v18 > 0) {
        for (;;) {
            int32_t v25 = i * 0xC;
            ++i;
            i32(b + v25 + 0x10) = i32(v25 + i32(self + 0x802C));
            v18 = i < i32(self + 0x8030);
            if (v18 == 0) break;
        }
    }
    return ret(v18);
}
DECOMP_PORT(00164C80, 0)

static void decomp_00164D18(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x8028) == 2);
}
DECOMP_PORT(00164D18, 0)

static void decomp_00164D30(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x8028) == 1);
}
DECOMP_PORT(00164D30, 0)

static void decomp_00164D48(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v34;
    int32_t v35;
    int32_t v14;
    int32_t v16;
    int32_t v49;
    int32_t v22;
    v14 = i32(b + 0x1DC);
    v16 = i32(c + 0x1DC);
    v22 = call_at(i32(i32(self) + 0x24), 0x164D90, self, v14, c);
    if (v22 != 0) {
        v22 = 0x8000;
        if (call_at(i32(i32(self) + 0x24), 0x164DA8, self, v16) != 0) {
            v34 = self + v22;
            v35 = i32(v34 + 0x50);
            if (v35 == v14) {
                v22 = 0x8000;
                if (i32(v16 * 0xC + i32(v34 + 0x2C) + 8) <= 0) {
                    i32(v34 + 0x50) = v16;
                    call(f_001654F0, 0x164DE4, self);
                    v49 = v14 * 0xC;
                    goto L164E28;
                }
                v34 = self + v22;
                v35 = i32(v34 + 0x50);
            }
            if (v35 != v16) return ret(v22);
            v22 = v14 * 0xC + i32(v34 + 0x2C);
            if (i32(v22 + 8) > 0) return ret(v22);
            i32(v34 + 0x50) = v14;
            call(f_001654F0, 0x164E24, self);
            v49 = v16 * 0xC;
L164E28:
            v22 = v49 + i32(v34 + 0x2C);
            i32(v22 + 8) = 0x12B;
        }
    }
    return ret(v22);
}
DECOMP_PORT(00164D48, 0)

static void decomp_00164FA0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    call(f_003278D8, 0x164FC8);
    if (i32(self + 0x8050) == -1) {
        int32_t v19 = 0;
        int32_t v23 = 1;
        for (;;) {
            int32_t v40 = self + i32(self + 0x8054) * 0xC0 + 0x3528;
            call(f_00327610, 0x16503C, v19 * 0xC + v40, (v23 - ((-1 < v23 ? v23 : v19 + 0x10) >> 4) * 0x10) * 0xC + v40, (int32_t)0xFF0000FFu);
            v19 = v23;
            v23 = v19 + 1;
            if (v19 >= 0x10) break;
        }
    }
    int32_t v51 = 0;
    int32_t v56 = 1;
    for (;;) {
        int32_t v72 = self + i32(self + 0x8058) * 0xC0 + 0x3528;
        call(f_00327610, 0x1650A8, v51 * 0xC + v72, (v56 - ((-1 < v56 ? v56 : v51 + 0x10) >> 4) * 0x10) * 0xC + v72, (int32_t)0xFFFF0000u);
        v51 = v56;
        v56 = v51 + 1;
        if (v51 >= 0x10) return tail(frame, f_00327878);
    }
}
DECOMP_PORT(00164FA0, 0)

static void decomp_001650E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001658E0, self, b);
}
DECOMP_PORT(001650E0, 0)

static void decomp_001650E8(void) {
    return ret(0);
}
DECOMP_PORT(001650E8, 0)

static void decomp_001650F0(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v43;
    int32_t v28;
    int32_t v10 = call(f_002112E8, 0x165110, b);
    if (i32(v10 * 0xC + i32(self + 0x802C)) != 1) {
        v28 = 0x3F7170 /* "Better luck next time" */;
    } else if (i32(self + 0x8038) == 0) {
        v28 = 0x3F7160 /* "You won!" */;
    } else {
        v28 = 0x3F7150 /* "You tied" */;
    }
    int32_t v39 = v10 * 0xC + i32(self + 0x802C);
    if (i32(v39 + 4) != 1) {
        v43 = 0x3F71A8;
    } else {
        v43 = 0x3F71A0;
    }
    call(f_003A7068, 0x1651B4, frame.sp, 0x3F7188, v28, i32(v39 + 4), v43, v28);
    call(f_0011E960, 0x1651C0, frame.sp);
    return ret(1);
}
DECOMP_PORT(001650F0, 0)

static void decomp_001651D8(void) {
    // reads register 2 on entry: v2
    return ret_f(3.0f);
}
DECOMP_PORT(001651D8, kDiffFloatRet)

static void decomp_001651E8(void) {
    const int32_t self = arg(0);
    i32(self + 0x8028) = 2;
    return ret(0x8000);
}
DECOMP_PORT(001651E8, 0)

static void decomp_00165200(void) {
    const int32_t self = arg(0);
    Num r2 = f32(kRaceClock);
    f32(self + 0x803C) = r2;
    i32(self + 0x8028) = 1;
    return ret_f(r2, 1);
}
DECOMP_PORT(00165200, kDiffFloatRet)

static void decomp_00165220(void) {
    const int32_t c = arg(2);
    // reads register 2 on entry: v1
    i32(c + 0x3C) = 0;
    i32(c + 0x38) = 0;
    return;
}
DECOMP_PORT(00165220, 0)

static void decomp_00165230(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r49;
    Num r13 = f32(self + 0x8048);
    u64(frame.sp) = u64(i32(self + 0x8054) * 8 + self + 8);
    Num r20 = f32(frame.sp);
    Num r21 = f32(frame.sp + 4);
    Num r22 = r20 - r13;
    f32(frame.sp + 0x10) = r22;
    Num r24 = r21 - f32(self + 0x804C);
    Num r26 = r22 * r22 + r24 * r24;
    f32(frame.sp + 0x14) = r24;
    if (0.01f < r26) {
        Num r30 = rsqrt(1.0f, r26);
        f32(frame.sp + 0x14) = r24 * r30;
        f32(frame.sp + 0x10) = r22 * r30;
    }
    Num r39 = (r20 - f32(self + 0x8048)) / (f32(self + 0x804C) - r21);
    if ((i32(self + 0x8030) & 1) == 0) {
        r49 = to_float((c + (int32_t)((uint32_t)c >> 0x1F)) >> 1) * 8.0f + 4.0f;
    } else {
        r49 = to_float((c + (int32_t)((uint32_t)(c + 1) >> 0x1F) + 1) >> 1) * 8.0f;
    }
    Num r75 = f32(self + 0x804C);
    Num r80 = to_float((c & 1) != 0 ? -1 : 1) * sqrt(r49 * r49 / (r39 * r39 + 1.0f));
    f32(frame.sp + 0x20) = f32(self + 0x8048) + r80;
    f32(frame.sp + 0x24) = r75 + r80 * r39;
    call(f_001D8F58, 0x1653BC, b, frame.sp + 0x20, frame.sp + 0x10);
    i32(b + 0x44) = 2;
    return ret(1);
}
DECOMP_PORT_INSIDE(00165230, 0)  // src/battle_bots.cpp folds a long start line

static void decomp_001653D8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t i = 0;
    i32(self + 0x803C) = 0;
    i32(self + 0x8040) = 0;
    i32(self + 0x8054) = -1;
    i32(self + 0x8058) = -1;
    call(f_00165538, 0x165418, self);
    call(f_00165720, 0x165424, self, i32(self + 0x8054));
    int32_t v22 = 0;
    if (i32(self + 0x8030) > 0) {
        for (;;) {
            ++i;
            call(f_00165C78, 0x165444, i32(self + 0x802C) + v22, i32(self + 0x8034));
            v22 += 0xC;
            if (i >= i32(self + 0x8030)) break;
        }
    }
    if (i32(self + 0x8034) == 0) i32(self + 0x8038) = 0;
    return ret(0x8000);
}
DECOMP_PORT(001653D8, 0)

static void decomp_00165488(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F7238;
    int32_t v12 = i32(self + 0x802C);
    if (v12 != 0) call(f_0012DC38, 0x1654C8, v12);
    i32(self + 0x802C) = 0;
    return tail(frame, f_001DA9C8, self, b);
}
DECOMP_PORT(00165488, 0)

static void decomp_001654F0(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(self + 0x8030);
    int32_t i = 0;
    if (v3 > 0) {
        int32_t v6 = 0;
        for (;;) {
            ++i;
            i32(v6 + i32(self + 0x802C) + 8) = 0x3B;
            v3 = i < i32(self + 0x8030);
            v6 += 0xC;
            if (v3 == 0) break;
        }
    }
    return ret(v3);
}
DECOMP_PORT(001654F0, kDiffNoResult)

static void decomp_00165538(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t roll;
    int32_t v23;
    i32(self + 0x8050) = -1;
    for (;;) {
        int32_t v17 = i32(self + 4);
        for (;;) {
            roll = call(f_0012F4F0, 0x1655D4, 4, v17);
            v23 = i32(self + 0x8054);
            if (v23 == roll) {
                v17 = i32(self + 4);
            } else {
                if (v23 != -1) {
                    int32_t v24 = i32(self + 0x8058);
                    Num r35 = f32(roll * 8 + self + 0xC) - f32(v24 * 8 + self + 0xC);
                    Num r36 = f32(roll * 8 + self + 8) - f32(v24 * 8 + self + 8);
                    f32(frame.sp + 4) = r35;
                    f32(frame.sp) = r36;
                    if (r36 * r36 + r35 * r35 < 10000.0f) break;
                }
                i32(self + 0x8054) = roll;
                int32_t v53 = roll * 0x80 + self + 0x328;
                int32_t v54 = self + 0x805C;
                int32_t v55 = 0xF;
                i32(self + 0x8058) = modulo(roll + ((roll & 1) != 0 ? -1 : 1), i32(self + 4));
                for (;;) {
                    u64(v54) = u64(v53);
                    v55 -= 8;
                    u64(v54 + 8) = u64(v53 + 8);
                    u64(v54 + 0x10) = u64(v53 + 0x10);
                    u64(v54 + 0x18) = u64(v53 + 0x18);
                    u64(v54 + 0x20) = u64(v53 + 0x20);
                    u64(v54 + 0x28) = u64(v53 + 0x28);
                    u64(v54 + 0x30) = u64(v53 + 0x30);
                    u64(v54 + 0x38) = u64(v53 + 0x38);
                    v54 += 0x40;
                    v53 += 0x40;
                    if (v55 < 0) {
                        int32_t v67 = i32(self + 0x8030);
                        int32_t i = 0;
                        if (v67 > 0) {
                            int32_t v69 = 0;
                            for (;;) {
                                ++i;
                                i32(v69 + i32(self + 0x802C) + 8) = 0;
                                v67 = i < i32(self + 0x8030);
                                v69 += 0xC;
                                if (v67 == 0) break;
                            }
                        }
                        return ret(v67);
                    }
                }
            }
        }
    }
}
DECOMP_PORT(00165538, kDiffNoResult)

static void decomp_00165720(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = b * 0x80 + self + 0x328;
    int32_t v6 = self + 0x805C;
    int32_t v7 = 0xF;
    for (;;) {
        u64(v6) = u64(v5);
        v7 -= 8;
        u64(v6 + 8) = u64(v5 + 8);
        u64(v6 + 0x10) = u64(v5 + 0x10);
        u64(v6 + 0x18) = u64(v5 + 0x18);
        u64(v6 + 0x20) = u64(v5 + 0x20);
        u64(v6 + 0x28) = u64(v5 + 0x28);
        u64(v6 + 0x30) = u64(v5 + 0x30);
        u64(v6 + 0x38) = u64(v5 + 0x38);
        v6 += 0x40;
        v5 += 0x40;
        if (v7 < 0) return ret(v7);
    }
}
DECOMP_PORT(00165720, kDiffNoResult)

static void decomp_001657D0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v34;
    int32_t v13;
    int32_t v12 = i32(self + 0x8050);
    if (v12 != -1) {
        int32_t car2 = call(f_00179A08, 0x165870, v12);
        v13 = call(f_00151930, 0x165880, car2, self + 0x805C);
        if (v13 != 0) {
            int32_t v57 = i32(self + 0x8050) * 0xC + i32(self + 0x802C);
            i32(v57 + 4) = i32(v57 + 4) + 1;
            return tail(frame, f_00165538, self);
        }
    } else {
        v13 = i32(self + 0x8030);
        int32_t i = 0;
        if (v13 > 0) {
            for (;;) {
                int32_t car = call(f_00179A08, 0x165820, i);
                if (call(f_00151930, 0x16582C, car, self + 0x805C) == 0) {
                    v34 = i32(self + 0x8030);
                } else {
                    i32(self + 0x8050) = i;
                    call(f_00165720, 0x165844, self, i32(self + 0x8058));
                    call(f_001654F0, 0x16584C, self);
                    v34 = i32(self + 0x8030);
                }
                ++i;
                v13 = i < v34;
                if (v13 == 0) break;
            }
        }
    }
    return ret(v13);
}
DECOMP_PORT(001657D0, kDiffNoResult)

static void decomp_001658E0(void) {
    Frame frame(0x1B0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v128;
    int32_t v131;
    int32_t v132;
    int32_t v133;
    int32_t v142;
    int32_t v19;
    int32_t v31;
    int32_t v32;
    int32_t car;
    int32_t car2;
    Num r47;
    Num r53;
    Num r54;
    Num r58;
    int32_t v69;
    int32_t v82;
    Num r102;
    int32_t v104;
    int32_t v116;
    int32_t v124;
    int32_t v125;
    call(f_0011E020, 0x165914, 1);
    v19 = call(f_002112E8, 0x16591C, b);
    call(f_0013F8B8, 0x16592C, b, v19);
    v31 = i32(self + 0x8050);
    if (v31 != -1) {
        if (v31 != v19) {
            car = call(f_00179A08, 0x165980, v31);
            f32(frame.sp) = f32(car + 0x88);
            f32(frame.sp + 4) = f32(car + 0x90);
            goto L165990;
        }
        v32 = i32(self + 0x8058);
    } else {
        v32 = i32(self + 0x8054);
    }
    u64(frame.sp) = u64(v32 * 8 + self + 8);
L165990:
    car2 = call(f_00179A08, 0x1659A0, v19);
    r47 = f32(car2 + 0x88);
    f32(frame.sp + 0x10) = r47;
    r53 = f32(frame.sp) - r47;
    r54 = f32(car2 + 0x90);
    r58 = f32(frame.sp + 4) - r54;
    f32(frame.sp + 0x14) = r54;
    f32(frame.sp + 0x20) = r53;
    f32(frame.sp + 0x24) = r58;
    v69 = call(f_00164358, 0x165A0C, (int32_t)0xFF3F3FDFu, (int32_t)0xFFDF3F3Fu, Num(max(0.0f, min((sqrt(r53 * r53 + r58 * r58) - 50.0f) / -47.0f, 1.0f))));
    call(f_0011C4A0, 0x165A1C, frame.sp, b, v69);
    v82 = v19 * 0xC;
    call(f_0011DEE0, 0x165A50, 0x3F71E0 /* "FLAGS" */, i32(v82 + i32(self + 0x802C) + 4), 4, 4, Num(1.0f));
    r102 = 240.0f - f32(self + 0x8040);
    v104 = call(f_00175AF0, 0x165A78, 0, r102);
    call(f_003A7068, 0x165A88, frame.sp + 0x30, 0x3F71E8 /* "TIME %s" */, v104);
    v116 = 1;
    if (!(r102 <= 20.0f)) v116 = 0;
    call(f_0011DEE0, 0x165ABC, frame.sp + 0x30, v116, 0, 1, Num(1.0f));
    v124 = i32(self + 0x8050);
    v125 = -1;
    if (v124 != -1) {
        if (v124 != v19) {
            v132 = frame.sp + 0xC0;
            v128 = i32(v82 + i32(self + 0x802C) + 8) >= 1 ? 1 : 4;
            v142 = call(f_00213238, 0x165B28, v124);
            call(f_003A7068, 0x165B38, v132, 0x3F7218 /* "FLAG: %s" */, v142 + 0xB8);
        } else {
            v128 = 3;
            v131 = u8(0x3F7212);
            v132 = frame.sp + 0xC0;
            v133 = u16(0x3F7210);
            u64(frame.sp + 0xC0) = u64(0x3F7208 /* "FLAG: YOU!" */);
            i16(frame.sp + 0xC8) = v133;
            i8(frame.sp + 0xCA) = v131;
        }
        v125 = call(f_0011DEE0, 0x165B54, v132, v128, 0, 1, Num(1.0f));
    }
    return ret(v125);
}
DECOMP_PORT(001658E0, 0)

static void decomp_00165B80(void) {
    const int32_t self = arg(0);
    int32_t v23;
    int32_t v31;
    int32_t v2 = 0x8000;
    if (i32(self + 0x8034) == 0) {
        int32_t i = 0;
        if (i32(self + 0x8030) > 0) {
            int32_t v9 = 0;
            for (;;) {
                ++i;
                i32(v9 + i32(self + 0x802C)) = -1;
                v9 += 0xC;
                if (i >= i32(self + 0x8030)) break;
            }
        }
        int32_t v15 = 0;
        int32_t v17 = 1;
        int32_t v18 = 5;
        int32_t j = 1;
        for (;;) {
            v2 = i32(self + 0x8030);
            int32_t k = 0;
            if (v2 <= 0) {
                v23 = v18 - 1;
            } else {
                v23 = v18 - 1;
                int32_t v26 = k * 0xC;
                for (;;) {
                    int32_t v29 = v26 + i32(self + 0x802C);
                    if (i32(v29 + 4) != v18) {
                        v31 = i32(self + 0x8030);
                    } else {
                        v15 = j;
                        i32(v29) = v17;
                        ++j;
                        v31 = i32(self + 0x8030);
                    }
                    ++k;
                    v2 = k < v31;
                    v26 = k * 0xC;
                    if (v2 == 0) break;
                }
            }
            v18 = v23;
            if (v17 == 1) {
                v2 = v15 < 2;
                if (v2 != 0) {
                    i32(self + 0x8038) = 0;
                } else {
                    i32(self + 0x8038) = v17;
                }
            }
            v17 = j;
            if (v18 < 0) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(00165B80, kDiffNoResult)

static void decomp_00165C78(void) {
    int32_t v2 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = 0;
    i32(self + 8) = 0;
    if (b == 0) {
        v2 = -1;
        i32(self) = -1;
    }
    return ret(v2);
}
DECOMP_PORT(00165C78, kDiffNoResult)
