// Who takes part: drivers, their cars, points and prizes.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011B960(void), f_0011C7B0(void), f_0011DC10(void), f_0011DC30(void), f_0011DC70(void), f_0011E010(void);
void f_00120A78(void), f_001252C0(void), f_001252F0(void), f_00125388(void), f_00125558(void), f_00128940(void), f_00128958(void);
void f_00128A30(void), f_00128AF0(void), f_00128BE8(void), f_00128DC0(void), f_00129210(void), f_00129260(void), f_00129338(void);
void f_00129558(void), f_00129B30(void), f_00129CD8(void), f_00129F50(void), f_00129F88(void), f_0012A1A0(void), f_0012A220(void);
void f_0012A270(void), f_0012A280(void), f_0012A2D8(void), f_0012A3C0(void), f_0012A450(void), f_0012A460(void), f_0012A508(void);
void f_0012A550(void), f_0012A560(void), f_0012A608(void), f_0012AEF0(void), f_0012B9B8(void), f_0012BBD8(void), f_0012BEB8(void);
void f_0012C048(void), f_0012C0B0(void), f_0012C158(void), f_0012C1C0(void), f_0012C1F8(void), f_0012C298(void), f_0012C2F0(void);
void f_0012C398(void), f_0012C480(void), f_0012C580(void), f_0012C940(void), f_0012CF00(void), f_0012D028(void), f_0012D3F8(void);
void f_0012D678(void), f_0012D6D0(void), f_0012DB48(void), f_0012DB78(void), f_0012DC30(void), f_0012DC38(void), f_0012DC50(void);
void f_0012DC58(void), f_0012DF20(void), f_0012E030(void), f_0012E540(void), f_0012E5E0(void), f_0012E7D0(void), f_0012F4F0(void);
void f_00131460(void), f_001326F8(void), f_00132720(void), f_00134D60(void), f_00134DD0(void), f_00164050(void), f_00164218(void);
void f_00164318(void), f_00173C68(void), f_00201728(void), f_0029DC50(void), f_0029DD80(void), f_0029E138(void), f_002CBCC8(void);
void f_002D5EB0(void), f_002D5FC8(void), f_002DD1C8(void), f_002DE250(void), f_002E03C8(void), f_002E1BB0(void), f_002E27E8(void);
void f_002E27F0(void), f_002E2C20(void), f_002E2EC8(void), f_002E41E0(void), f_002E41F0(void), f_002E4280(void), f_00331DF0(void);
void f_00331E48(void), f_00335CE0(void), f_00335CE8(void), f_00335CF0(void), f_00337718(void), f_00337820(void), f_00337898(void);
void f_00338398(void), f_00355290(void), f_0038F858(void), f_0039C750(void), f_003A0C58(void), f_003A3CC8(void), f_003A52C8(void);
void f_003A5FD0(void), f_003A6130(void), f_003A7068(void), f_003A70E0(void), f_003A72D8(void), f_003A7648(void), f_003A778C(void);
void f_003A78A0(void), f_003A7C70(void), f_003A9110(void), f_003A9130(void);
int eod_davmap_human_special(uint32_t);  // battle_bots.cpp: a car kept for the people of Gauntlet or Detention
}

using namespace decomp_lang;

static void decomp_00128090(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r64;
    Num r1;
    Num r68;
    Num r78;
    Num r24;
    Num r152;
    Num r94;
    Num r158;
    Num r33;
    Num r102;
    Num r110;
    int32_t v174;
    Num r113;
    Num r52;
    Num r119;
    Num r58;
    r1 = -1.0f;
    if (!(x0 < -1.0f)) {
        r1 = 1.0f;
        if (!(1.0f < x0)) {
            r24 = x0 * x0;
            if (!(0.0f < x0)) {
                r33 = r24 * (x0 * -2.0f) - x0 * (x0 * 3.0f);
                goto L128168;
            }
            r33 = r24 * (x0 * -2.0f) + x0 * (x0 * 3.0f);
            goto L128168;
        }
    }
    r33 = r1;
L128168:
    r52 = max(0.0f, min(r33, 1.0f));
    r58 = r52 * -0.59999996f + 1.3f;
    r64 = call_f(f_0011DC30, 0x1281B8, i32(i32(0x3C3A6C) + 0x20)) - 140.0f;
    r68 = r64;
    if (call(f_0011E010, 0x1281C8) != 0) r68 = r64 - 56.0f;
    r78 = call_f(f_0011DC70, 0x1281F8, i32(i32(0x3C3A6C) + 0x20));
    r94 = r78 + call_f(f_0029DC50, 0x128208, i32(self + 0x58), 0) * 0.35f + 20.0f;
    r102 = r68 - call_f(f_0029DD80, 0x128234, i32(self + 0x58), 0) * r58 * 0.5f;
    r110 = r94 + call_f(f_0029DC50, 0x12824C, i32(self + 0x58), 0) * r58 * 0.5f;
    r113 = call_f(f_0029DD80, 0x128264, i32(self + 0x58), 0);
    r119 = call_f(f_0029DC50, 0x128274, i32(self + 0x58), 0);
    call(f_0029E138, 0x12829C, i32(self + 0x58), 0, -1, r102, r110, Num(0.0f), Num(r113 * r58), Num(r119 * r58));
    if (r52 < 0.98f) {
        r152 = call_f(f_0029DD80, 0x1282F8, i32(self + 0x5C), 0);
        r158 = call_f(f_0029DC50, 0x128308, i32(self + 0x5C), 0);
        call(f_0029E138, 0x12832C, i32(self + 0x5C), 0, (to_int((1.0f - r52) * 255.0f) << 0x18) | 0xFFFFFF, r102, r110, Num(0.0f), Num(r152 * r58), Num(r158 * r58));
    }
    v174 = call(f_00201728, 0x128340, u8(i32(i32(0x3C3A6C) + 0x2C) + 0x124) & 3);
    return tail(frame, f_0011B960, -1, 0xC, 0x3EFAC0 /* "x%d" */, v174, Num(1.0f), r68, Num(r94 - 25.0f));
}
DECOMP_PORT(00128090, kDiffNoResult)

static void decomp_001283A8(void) {
    Frame frame(0x70);
    call(f_00119290, 0x1283CC, 0x4396E8);
    Num r14 = f32(0x3F0FF4);
    i32(0x4396DC) = 0x7F000000;
    i32(0x4396E0) = (int32_t)0xFFFF0000u;
    f32(0x4396D8) = r14;
    f32(0x4396D4) = r14;
    call(f_003A5FD0, 0x128408, frame.sp, 0, 0x3C);
    i32(frame.sp + 0x10) = 0x7F000000;
    i32(frame.sp) = (int32_t)0xDC000000u;
    i32(frame.sp + 4) = (int32_t)0x90900000u;
    i32(frame.sp + 8) = (int32_t)0xC8800000u;
    i32(frame.sp + 0xC) = (int32_t)0xC8000060u;
    i32(frame.sp + 0x14) = (int32_t)0x90000000u;
    i32(frame.sp + 0x18) = -12225;
    i32(frame.sp + 0x1C) = -1;
    i32(frame.sp + 0x20) = 0x64FFFFFF;
    i32(frame.sp + 0x24) = (int32_t)0xA0000000u;
    i32(frame.sp + 0x28) = (int32_t)0x82000000u;
    i32(frame.sp + 0x2C) = 0x6E000000;
    i32(frame.sp + 0x30) = 0x58000000;
    i32(frame.sp + 0x34) = 0x2D000000;
    i32(frame.sp + 0x38) = 0x64000000;
    uint64_t v46 = u64(frame.sp + 8);
    uint64_t v47 = u64(frame.sp + 0x10);
    u64(0x439698) = u64(frame.sp);
    u64(0x4396A0) = v46;
    u64(0x4396A8) = v47;
    uint64_t v49 = u64(frame.sp + 0x20);
    uint64_t v50 = u64(frame.sp + 0x28);
    u64(0x4396B0) = u64(frame.sp + 0x18);
    u64(0x4396B8) = v49;
    u64(0x4396C0) = v50;
    uint64_t v51 = u64(frame.sp + 0x30);
    int32_t v52 = i32(frame.sp + 0x38);
    u64(0x4396C8) = v51;
    i32(0x4396D0) = v52;
    return ret(v51);
}
DECOMP_PORT(001283A8, 0)

static void decomp_00128520(void) {
    Frame frame(0x10);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    if (c == 0x3E8) call(f_00173C68, 0x12853C, kKeep, d & 0xFFFF);
    return ret(0);
}
DECOMP_PORT(00128520, 0)

static void decomp_00128550(void) {
    Frame frame(0x10);
    int32_t v18;
    if (0.5f < call_f(f_0039C750, 0x128570, Num(f32(i32(0x3C3A6C) + 0x14)), Num(1.0f))) {
        v18 = 0;
        if (i32(0x3CE698) != 0) {
            call(f_0011DC10, 0x1285AC, 0);
            call(f_0011C7B0, 0x1285BC, 0x3EFAA8 /* "Please try again" */, 0xC);
            v18 = 1;
        }
    } else {
        v18 = 0;
    }
    return ret(v18);
}
DECOMP_PORT(00128550, 0)

static void decomp_001285D8(void) {
    Frame frame(0x10);
    int32_t v22;
    int32_t v5 = i32(0x3C3A6C);
    int32_t v7 = i32(i32(v5 + 0xC) + 0x14);
    int32_t v9 = 0;
    if ((v7 & 0x40000) != 0) {
        int32_t v10 = i32(v5 + 0x34);
        if (f32(v10 + 8) < 5.0f) {
            v9 = 0;
            if (i32(v10) >= 2) {
                if (v7 != 0x42119) {
                    if (i32(v10 + 0x7C) == 0) {
                        v22 = 0x3EFA88 /* "Now you must drive FORWARDS!" */;
                    } else {
                        v22 = 0x3EFA68 /* "Now you must drive BACKWARDS!" */;
                    }
                } else {
                    v22 = 0x3EFA48 /* "Now you must go the OTHER WAY!" */;
                }
                call(f_0011C7B0, 0x12866C, v22, 0xB);
                v9 = 1;
            }
        }
    }
    return ret(v9);
}
DECOMP_PORT(001285D8, 0)

static void decomp_00128680(void) {
    Frame frame(0x10);
    int32_t v12;
    int32_t v5 = i32(0x3C3A6C);
    if ((i32(i32(v5 + 0xC) + 0x14) & 0x20000) == 0) {
        v12 = 0;
    } else {
        v12 = 0;
        if (i32(i32(v5 + 0x34) + 0x88) == 1) {
            call(f_0011C7B0, 0x1286C8, 0x3EFA28 /* "You have missed the flagpole!" */, 0xC);
            v12 = 1;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00128680, kDiffNoResult)

static void decomp_001286E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001286E0, kDiffNoResult)

static void decomp_001286E8(void) {
    int32_t v1;
    int32_t v3;
    int32_t v4;
    int32_t v5;
    Num r11;
    int32_t v13;
    int32_t v18;
    int32_t v19;
    v1 = i32(0x3C3A6C);
    v3 = i32(v1 + 8);
    v4 = 0;
    if (v3 != 1) {
        v5 = i32(v1 + 0x34);
    } else {
        v5 = i32(v1 + 0x34);
        v4 = i32(v5) < 1 ? 0 : v3;
    }
    r11 = 1.0f;
    v13 = 0;
    if (!(1.0f < f32(v5 + 0x10))) {
        v18 = i32(0x3C3A6C);
        if (i32(v5) == i32(i32(v1 + 0x10) + 8)) goto L12875C;
        if (v4 == 0) {
            v19 = i32(v18 + 0x10);
            goto L128784;
        }
    }
    v18 = i32(0x3C3A6C);
L12875C:
    r11 = f32(i32(v18 + 0x34) + 8);
    if (r11 < 5.0f) {
        v13 = 1;
        return ret_f(r11, v13);
    }
    v18 = i32(0x3C3A6C);
    v19 = i32(v18 + 0x10);
L128784:
    if (i32(v19 + 8) < i32(i32(v18 + 0x34))) v13 = 1;
    return ret_f(r11, v13);
}
DECOMP_PORT(001286E8, kDiffFloatRet)

static void decomp_001287A8(void) {
    return ret(0);
}
DECOMP_PORT(001287A8, 0)

static void decomp_001287B0(void) {
    const int32_t self = arg(0);
    Num r2 = f32(self + 0x14);
    int32_t v7 = i32(i32(0x3C3A6C) + 0x30);
    f32(self + 0x10) = f32(v7 + 0x34);
    Num r14 = f32(v7 + 0x4C);
    Num r19 = min(abs(r2 - r14) * 0.044444446f, 1.0f);
    f32(self + 0x14) = r2 + (r14 - r2) * max(0.05f, r19);
    return ret_f(r19, v7);
}
DECOMP_PORT(001287B0, kDiffFloatRet)

static void decomp_00128818(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = i32(0x3C3A6C);
    int32_t v9 = i32(v7 + 0x2C);
    f32(self + 0x14) = f32(i32(v7 + 0x30) + 0x4C);
    int32_t v13 = call(f_00201728, 0x12884C, u8(v9 + 0x124) & 3);
    i32(self + 0x68) = v13;
    return ret(v13);
}
DECOMP_PORT(00128818, 0)

static void decomp_00128860(void) {
    const int32_t self = arg(0);
    i32(self + 0x18) = 6;
    f32(self + 0x20) = -1000.0f;
    f32(self + 0x30) = 1.0f;
    i32(self + 0x2C) = 0;
    i32(self + 0x24) = 0;
    f32(self + 0x34) = 1.0f;
    return ret(6);
}
DECOMP_PORT(00128860, 0)

static void decomp_00128890(void) {
    return ret(0x3EF5F8 /* "RacingOverlay" */);
}
DECOMP_PORT(00128890, 0)

static void decomp_001288A0(void) {
    return tail(f_00331DF0, 0x3EF5C8 /* "I thought nobody was calling this! - Victor" */);
}
DECOMP_PORT(001288A0, 0)

static void decomp_001288B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001288B0, 0)

static void decomp_001288B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001288B8, 0)

static void decomp_001288C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001288C0, 0)

static void decomp_001288C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3EBAB8;
    if ((b & 1) == 0) return ret(0x3EBAB8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001288C8, 0)

static void decomp_001288F0(void) {
    return ret(0x3EF5B8 /* "<unknown>" */);
}
DECOMP_PORT(001288F0, 0)

static void decomp_00128900(void) {
    return ret(0);
}
DECOMP_PORT(00128900, 0)

static void decomp_00128908(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00128908, 0)

static void decomp_00128910(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00128910, 0)

static void decomp_00128918(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00128918, 0)

static void decomp_00128920(void) {
    return tail(f_00131460, 0x3EFB28 /* "ct.res" */);
}
DECOMP_PORT(00128920, kDiffNoResult)

static void decomp_00128930(void) {
    return tail(f_00132720, 0x3EFB28 /* "ct.res" */);
}
DECOMP_PORT(00128930, kDiffNoResult)

static void decomp_00128940(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (c >= 0) return tail(f_00128958, self, kKeep, c);
    return tail(f_00128A30, self, b);
}
DECOMP_PORT(00128940, kDiffNoResult)

static void decomp_00128958(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    int32_t v40;
    if (call(f_0012A1A0, 0x12897C, c, 0) == 0 && call(f_00120A78, 0x12898C) != 0) {
        int32_t v18 = call(f_0012A280, 0x12899C, 0);
        return tail(frame, f_003A778C, self, v18 + 0x28);
    }
    if (call(f_002D5FC8, 0x1289C0, c) == 0) {
        int32_t v45 = call(f_0012A460, 0x1289EC, c);
        v40 = call(f_003A778C, 0x1289F8, self, v45 + 0x28);
    } else {
        int32_t v35 = call(f_002D5EB0, 0x1289D0, c);
        v40 = call(f_003A778C, 0x1289DC, self, v35);
    }
    return ret(v40);
}
DECOMP_PORT(00128958, kDiffNoResult)

static void decomp_00128A10(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x128A24, 0x4396F0));
}
DECOMP_PORT(00128A10, 0)

static void decomp_00128A30(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A7C70, 0x128A4C, frame.sp, b, 3);
    i8(frame.sp + 3) = 0;
    call(f_003A7068, 0x128A6C, self, 0x3EFB30 /* "*%s/%s.tex" */, 0x3EFB28 /* "ct.res" */, frame.sp);
    return ret(call(f_00331E48, 0x128A7C, 0x3EFB40 /* "Using default car texture: %s" */, self));
}
DECOMP_PORT(00128A30, kDiffNoResult)

static void decomp_00128A90(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00128940, 0x128AA8, frame.sp, self, b);
    return ret(call(f_00355290, 0x128AB4, frame.sp, 0));
}
DECOMP_PORT(00128A90, 0)

static void decomp_00128AC0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00128940, 0x128AD4, self, b, c);
    return ret(call(f_00355290, 0x128AE0, self, 0));
}
DECOMP_PORT(00128AC0, 0)

static void decomp_00128AF0(void) {
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v35;
    int32_t i;
    int32_t v11;
    int32_t v14;
    int32_t v17;
    int32_t j;
    int32_t v22;
    int32_t v26;
    int32_t v31;
    i = 0;
    if (i32(0x439858) > 0) {
        for (;;) {
            v11 = i * 0x54;
            v14 = i32(0x439858);
            if (i32(v11 + 0x43970C) == self) {
                v17 = v11 + 0x439708;
                goto L128BA0;
            }
            ++i;
            if (i >= v14) break;
        }
    }
    j = 0;
    if (i32(0x439700) > 0) {
        v22 = i32(0x3CBEE0);
        for (;;) {
            v26 = j * 0x54 + v22;
            if (i32(v26 + 4) == self) {
                v31 = i32(v26 + 0x4C);
                goto L128BA4;
            }
            ++j;
            if (j >= i32(0x439700)) break;
        }
    }
    v17 = 0x439708;
L128BA0:
    v31 = i32(v17 + 0x4C);
L128BA4:
    v33 = i32(0x439704);
    v35 = v31 - v33;
    if (v31 >= v33) return ret(v35 * 0x54 + 0x439860);
    return ret(i32(0x3CBEE4) + v31 * 0x54);
}
DECOMP_PORT(00128AF0, 0)

static void decomp_00128BE8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v23;
    int32_t v31;
    int32_t i = 0;
    int32_t j = 0;
    if (i32(0x439704) <= 0) {
        v33 = i32(0x3CBEE4);
    } else {
        for (;;) {
            v23 = j * 0x54;
            if (call(f_003A72D8, 0x128C48, i32(0x3CBEE4) + v23 + 8, self) != 0) {
                v31 = i32(0x439704);
            } else {
                int32_t v30 = i == b;
                ++i;
                if (v30 != 0) {
                    v33 = i32(0x3CBEE4) + v23;
                    break;
                }
                v31 = i32(0x439704);
            }
            ++j;
            if (j >= v31) {
                v33 = i32(0x3CBEE4);
                break;
            }
        }
    }
    return ret(v33);
}
DECOMP_PORT(00128BE8, 0)

static void decomp_00128CB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_003A778C, b * 0x54 + 0x439710, self);
}
DECOMP_PORT(00128CB0, kDiffNoResult)

static void decomp_00128CD0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v6 = i32(0x439704);
    int32_t v10 = b * 0x54;
    i32(v10 + 0x43970C) = self;
    i32(v10 + 0x439754) = v6 + b;
    call(f_003A778C, 0x128D30, v10 + 0x439868, c);
    call(f_003A7068, 0x128D50, v10 + 0x439888, 0x3EFF50 /* "%s%d.tex" */, i32(0x3CBEDC), self);
    i32(v10 + 0x439898) = d;
    i32(v10 + 0x43989C) = (int32_t)0xFF4F4F4Fu;
    i32(v10 + 0x4398A0) = 0;
    i32(v10 + 0x4398A4) = 0;
    i32(v10 + 0x4398A8) = 0;
    int32_t v52 = call(f_003A7068, 0x128D94, v10 + 0x4398AC, 0x3EFF60, self);
    i32(v10 + 0x439864) = self;
    return ret(v52);
}
DECOMP_PORT(00128CD0, kDiffNoResult)

static void decomp_00128DB8(void) {
    const int32_t self = arg(0);
    return tail(f_00129CD8, self);
}
DECOMP_PORT(00128DB8, kDiffNoResult)

static void decomp_00128DC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t j;
    int32_t v4;
    int32_t v41;
    int32_t v50;
    int32_t i;
    int32_t v27;
    int32_t v30;
    v4 = self * 8;
    if (i32(v4 + 0x4399B0) == 0) {
        i32(v4 + 0x4399B0) = 1;
        i32(v4 + 0x4399B4) = i32(self * 0x54 + 0x439754);
    }
    i = 0;
    if (i32(0x439858) > 0) {
        for (;;) {
            v27 = i * 0x54;
            v30 = i32(0x439858);
            if (i32(v27 + 0x439864) == b) {
                v32 = v27 + 0x439860;
                goto L128EBC;
            }
            ++i;
            if (i >= v30) break;
        }
    }
    j = 0;
    if (i32(0x439704) <= 0) {
        v32 = i32(0x3CBEE4);
    } else {
        v32 = i32(0x3CBEE4);
        for (;;) {
            v41 = j * 0x54 + v32;
            ++j;
            if (i32(v41 + 4) == b) {
                v32 = v41;
                break;
            }
            if (j >= i32(0x439704)) break;
        }
    }
L128EBC:
    v50 = self * 0x54;
    i32(v50 + 0x439754) = i32(v32);
    return ret(v50);
}
DECOMP_PORT(00128DC0, kDiffNoResult)

static void decomp_00128ED0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v22;
    int32_t v4 = -1;
    int32_t i = 0;
    if (i32(0x439858) > 0) {
        for (;;) {
            int32_t v13 = i32(0x439704);
            int32_t v15 = i32(i * 0x54 + 0x439754);
            if (v15 >= v13) {
                v22 = (v15 - v13) * 0x54 + 0x439860;
            } else {
                v22 = i32(0x3CBEE4) + v15 * 0x54;
            }
            v4 = i32(v22 + 4) == b ? i : v4;
            ++i;
            if (i >= i32(0x439858) || v4 != -1) {
                if (v4 == -1) break;
                int32_t v41 = v4 * 0x50;
                if (i32(v41 + 0x4399D0) == 0) break;
                int32_t v47 = self;
                int32_t v48 = v41 + 0x4399D4;
                int32_t v52 = v48 + 0x40;
                if (((v48 | v47) & 7) == 0) {
                    for (;;) {
                        uint64_t v58 = u64(v48 + 8);
                        uint64_t v59 = u64(v48 + 0x10);
                        uint64_t v60 = u64(v48 + 0x18);
                        u64(v47) = u64(v48);
                        u64(v47 + 8) = v58;
                        u64(v47 + 0x10) = v59;
                        u64(v47 + 0x18) = v60;
                        v48 += 0x20;
                        v47 += 0x20;
                        if (v48 == v52) break;
                    }
                } else {
                    for (;;) {
                        uint64_t v54 = u64(v48 + 8);
                        uint64_t v55 = u64(v48 + 0x10);
                        uint64_t v56 = u64(v48 + 0x18);
                        u64(v47) = u64(v48);
                        u64(v47 + 8) = v54;
                        u64(v47 + 0x10) = v55;
                        u64(v47 + 0x18) = v56;
                        v48 += 0x20;
                        v47 += 0x20;
                        if (v48 == v52) break;
                    }
                }
                uint64_t v61 = u64(v48);
                int32_t v62 = i32(v48 + 8);
                u64(v47) = v61;
                i32(v47 + 8) = v62;
                return ret(v61);
            }
        }
    }
    return tail(f_002DD1C8, self);
}
DECOMP_PORT(00128ED0, kDiffNoResult)

static void decomp_00129060(void) {
    Frame frame(0xB0);
    int32_t v97;
    int32_t v4 = 1;
    int32_t i = 0;
    int32_t v13 = call(f_00337718, 0x129090);
    call(f_00331E48, 0x1290A4, 0x3EFF68 /* "driver: Beginning hardcore vehicle verify with %d vehicles" */, i32(0x439704));
    int32_t v24 = v13 + 0xBB8;
    if (i32(0x439704) > 0) {
        for (;;) {
            int32_t v32 = i32(0x3CBEE4) + i * 0x54;
            call(f_00128940, 0x1290D4, frame.sp, v32 + 8, i32(v32 + 4));
            if (call(f_001326F8, 0x1290DC, frame.sp) == 0) {
                v4 = 0;
                call(f_00331E48, 0x1290F4, 0x3EFFA8 /* "!!I'm surprised texture %s does not exist" */, frame.sp);
            }
            int32_t v52 = v24 < call(f_00337718, 0x1290FC);
            int32_t v54 = i32(0x439704);
            if (v52 != 0) {
                uint64_t v65 = call_wide(f_003A3CC8, 0x129138, Num(to_float(i) * 100.0f / to_float(i32(0x439704))));
                call(f_00331E48, 0x129144, 0x3EFFD8, v65);
                v24 = call(f_00337718, 0x12914C) + 0xBB8;
                v54 = i32(0x439704);
            }
            ++i;
            if (i >= v54) {
                if (v4 != 0) break;
                int32_t v82 = call(f_00337718, 0x1291B8);
                uint64_t v92 = call_wide(f_003A3CC8, 0x1291DC, Num(to_float(v82 - v13) * 0.001f));
                v97 = call(f_00331E48, 0x1291E8, 0x3F0040 /* "driver: Verify failed!! (%2.1f seconds)" */, v92);
                return ret(v97);
            }
        }
    }
    int32_t v104 = call(f_00337718, 0x129178);
    uint64_t v114 = call_wide(f_003A3CC8, 0x12919C, Num(to_float(v104 - v13) * 0.001f));
    v97 = call(f_00331E48, 0x1291A8, 0x3F0000 /* "driver: Everything is okay.  Verify completed in %2.1f secon" */, v114);
    return ret(v97);
}
DECOMP_PORT(00129060, 0)

static void decomp_00129210(void) {
    Frame frame(0x10);
    call(f_00164050, 0x129220);
    i32(0x439700) = 0;
    i32(0x439704) = 0;
    call(f_00129260, 0x12923C, 0x3F00D0 /* "dirt.val" */);
    call(f_00129260, 0x129248, 0x3F00E0 /* "buycar.val" */);
    call(f_00129B30, 0x129250);
    return tail(frame, f_00164318);
}
DECOMP_PORT(00129210, kDiffNoResult)

static void decomp_00129260(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v8 = 0;
    int32_t v12 = call(f_00134DD0, 0x12928C, self);
    for (;;) {
        int32_t v21 = call_at(i32(i32(v12) + 0xC), 0x129308, v12, v8);
        if (v21 == 0) return tail(frame, f_00134D60, v12);
        int32_t v40 = call_at(i32(i32(v21) + 8), 0x1292A4, v21);
        if (call(f_003A72D8, 0x1292B0, v40, 0x3F00F0 /* "driver" */) != 0) {
            int32_t v56 = call_at(i32(i32(v21) + 8), 0x1292D4, v21);
            if (call(f_003A72D8, 0x1292E0, v56, 0x3F00F8 /* "vehicle" */) != 0) {
                ++v8;
            } else {
                call(f_00129558, 0x1292F0, v21);
                ++v8;
            }
        } else {
            call(f_00129338, 0x1292C0, v21);
            ++v8;
        }
    }
}
DECOMP_PORT(00129260, kDiffNoResult)

static void decomp_00129338(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v128;
    int32_t v131;
    int32_t v7;
    int32_t v147;
    int32_t v21;
    int32_t v23;
    int32_t v24;
    int32_t v47;
    int32_t v56;
    int32_t v67;
    int32_t v76;
    int32_t v103;
    int32_t v108;
    int32_t v113;
    int32_t v115;
    v7 = i32(0x439700);
    v21 = i32(0x3CBEE0);
    v23 = v21 + v7 * 0x54;
    v24 = i32(i32(self) + 0xC);
    i32(v23) = v7;
    if (call_at(v24, 0x129398, self, 0x3F0130 /* "name" */, v21, v7) != 0) {
        v56 = i32(self);
    } else if (call_at(i32(i32(self) + 0xC), 0x1293B8, self, 0x3F0138 /* "number" */) == 0) {
        call(f_00331DF0, 0x129400, 0x3F0170 /* "driver: Driver index %d has no name" */, i32(0x439700));
        v56 = i32(self);
    } else {
        v47 = call_at(i32(i32(self) + 0x1C), 0x1293D8, self, 0x3F0138 /* "number" */);
        call(f_00331DF0, 0x1293E8, 0x3F0140 /* "driver: Driver number %d (index %d) has no name" */, v47, i32(0x439700));
        v56 = i32(self);
    }
    v67 = call_at(i32(v56 + 0x14), 0x12941C, self, 0x3F0130 /* "name" */);
    v76 = v23 + 8;
    if ((uint32_t)call(f_003A78A0, 0x129428, v67) >= (uint32_t)0x40) {
        call(f_00331DF0, 0x129448, 0x3F0198 /* "driver: %s's name is too long (more than %d letters)" */, v67, 0x3F);
        v76 = v23 + 8;
    }
    call(f_003A778C, 0x129454, v76, v67);
    if (call_at(i32(i32(self) + 0xC), 0x12946C, self, 0x3F0138 /* "number" */) != 0) {
        v103 = i32(self);
    } else {
        call(f_00331DF0, 0x129484, 0x3F01D0 /* "driver: %s has no number" */, v67);
        v103 = i32(self);
    }
    v108 = call_at(i32(v103 + 0x1C), 0x129498, self, 0x3F0138 /* "number" */);
    i32(v23 + 4) = v108;
    if (v108 != -1000) {
        v113 = v108;
        if (v108 < 0) v113 = 0 - v113;
        if (v113 < 0x3E8) {
            v115 = i32(self);
            goto L1294D4;
        }
    }
    call(f_00331DF0, 0x1294D0, 0x3F01F0 /* "driver: %s has an invalid number %d" */, v67, v108);
    v115 = i32(self);
L1294D4:
    v128 = call_at(i32(v115 + 0x20), 0x1294EC, self, 0x3F0218 /* "sample" */, -1);
    v131 = i32(self);
    i32(v23 + 0x50) = v128;
    i32(v23 + 0x48) = call_at(i32(v131 + 0x20), 0x12950C, self, 0x3F0220 /* "rank" */, 0x3E8);
    i32(v23 + 0x4C) = i32(0x439704);
    call(f_00129558, 0x129524, self);
    v147 = i32(0x439700);
    i32(0x439700) = v147 + 1;
    return ret(v147 + 1);
}
DECOMP_PORT(00129338, kDiffNoResult)

static void decomp_00129558(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    int32_t v262;
    int32_t v268;
    int32_t v15;
    int32_t v23;
    int32_t v25;
    int32_t v38;
    int32_t v46;
    int32_t v309;
    int32_t v312;
    int32_t v315;
    int32_t v63;
    int32_t v326;
    int32_t v332;
    int32_t v80;
    int32_t v82;
    int32_t v345;
    int32_t v359;
    int32_t v373;
    int32_t v126;
    int32_t v127;
    int32_t v382;
    int32_t v395;
    int32_t v160;
    int32_t v170;
    int32_t v191;
    int32_t v192;
    int32_t v224;
    int32_t v235;
    int32_t v254;
    v15 = i32(0x439704) * 0x54;
    v23 = i32(0x3CBEE4);
    v25 = v23 + v15;
    if (call_at(i32(i32(self) + 0xC), 0x1295BC, self, 0x3F0130 /* "name" */, v15, v23) == 0) {
        if (call_at(i32(i32(self) + 0xC), 0x129608, self, 0x3F0138 /* "number" */) == 0) {
            call(f_003A7068, 0x129654, frame.sp, 0x3F0240 /* "vehicle index %d" */, i32(0x439704));
            v46 = i32(self);
        } else {
            v63 = call_at(i32(i32(self) + 0x1C), 0x129628, self, 0x3F0138 /* "number" */);
            call(f_003A7068, 0x129638, frame.sp, 0x3F0228 /* "vehicle number %d" */, v63);
            v46 = i32(self);
        }
    } else {
        v38 = call_at(i32(i32(self) + 0x14), 0x1295D8, self, 0x3F0130 /* "name" */);
        call(f_003A778C, 0x1295E4, frame.sp, v38);
        v46 = i32(self);
    }
    v80 = i32(0x439704);
    v82 = i32(v46 + 0xC);
    i32(v25) = v80;
    if (call_at(v82, 0x129674, self, 0x3F0138 /* "number" */, v80) == 0) {
        i32(v25 + 4) = i32(0x439700) | (int32_t)0x80000000u;
    } else {
        i32(v25 + 4) = call_at(i32(i32(self) + 0x1C), 0x12968C, self, 0x3F0138 /* "number" */);
    }
    if (i32(v25 + 4) == -1000) call(f_00331DF0, 0x1296CC, 0x3F0258 /* "driver: %s has invalid static id %d" */, frame.sp, -1000);
    if (call_at(i32(i32(self) + 0xC), 0x1296E8, self, 0x3F0280 /* "chassis" */) == 0) {
        call(f_00331DF0, 0x129728, 0x3F0288 /* "driver: %s has no chassis" */, frame.sp);
        v126 = v25 + 8;
    } else {
        v126 = v25 + 8;
        v127 = call_at(i32(i32(self) + 0x14), 0x129708, self, 0x3F0280 /* "chassis" */);
        call(f_003A778C, 0x129714, v126, v127);
    }
    i8(v25 + 8) = call(f_003A9130, 0x129734, i8(v25 + 8));
    if (call_at(i32(i32(self) + 0xC), 0x129754, self, 0x3F02A8 /* "texture_name" */) == 0) {
        v192 = i32(v25 + 4);
        if (v192 >= 0) {
            if (v192 < 0) v192 = 0 - v192;
            if (v192 >= 0x3E8) call(f_00331DF0, 0x129814, 0x3F0330 /* "driver: %s has an out of range number for texture name gener" */, frame.sp);
        } else {
            call(f_00331DF0, 0x1297E8, 0x3F0300 /* "driver: %s has have a number or a texture name" */, frame.sp);
        }
        call(f_003A7068, 0x129830, v25 + 0x28, 0x3EFF50 /* "%s%d.tex" */, i32(0x3CBEDC), i32(v25 + 4));
        v191 = i32(self);
    } else {
        v160 = call_at(i32(i32(self) + 0x14), 0x129770, self, 0x3F02A8 /* "texture_name" */);
        v170 = 0x10 - call(f_003A78A0, 0x12977C, i32(0x3CBEDC));
        if ((uint32_t)call(f_003A78A0, 0x12978C, v160) >= (uint32_t)v170) call(f_00331DF0, 0x1297B0, 0x3F02B8 /* "driver: %s has texture name (%s) too long (%d letters max)" */, frame.sp, v160, v170);
        call(f_003A7068, 0x1297C8, v25 + 0x28, 0x3F02F8 /* "%s%s" */, i32(0x3CBEDC), v160);
        v191 = i32(self);
    }
    v224 = call_at(i32(v191 + 0x18), 0x129854, self, 0x3F0068 /* "body_style" */, 0x3F0078 /* "chevy" */);
    if (call(f_003A72D8, 0x129868, v224, 0x3F0080 /* "pontiac" */) != 0) {
        if (call(f_003A72D8, 0x129884, v224, 0x3F0088 /* "ford" */) != 0) {
            if (call(f_003A72D8, 0x12989C, v224, 0x3F0078 /* "chevy" */) != 0) {
                v235 = call(f_003A72D8, 0x1298B8, v224, 0x3F0090 /* "dodge" */) == 0 ? 3 : -1;
            } else {
                v235 = 2;
            }
        } else {
            v235 = 1;
        }
    } else {
        v235 = 0;
    }
    v254 = i32(self);
    i32(v25 + 0x38) = v235;
    v262 = call_at(i32(v254 + 0x18), 0x1298E8, self, 0x3F0378 /* "body_color" */, 0x3F0388 /* "invalid" */);
    v268 = u8(v262);
    if (i8(v262) == 0x30) {
        if (call(f_003A9110, 0x129904, i8(v262 + 1)) == 0x78) {
            call(f_003A70E0, 0x129924, v262 + 2, 0x3F0390, v25 + 0x3C);
            goto L12998C;
        }
        v268 = u8(v262);
    }
    if ((uint32_t)(v268 - 0x30) >= (uint32_t)0xA) {
        i32(v25 + 0x3C) = (int32_t)0xFF4F4F4Fu;
    } else {
        call(f_003A70E0, 0x129954, v262, 0x3F0398 /* "%d, %d, %d" */, frame.sp + 0x60, frame.sp + 0x64, frame.sp + 0x68);
        i32(v25 + 0x3C) = u8(frame.sp + 0x68) | (int32_t)0xFF000000u | ((u8(frame.sp + 0x64) * 0x100) | (u8(frame.sp + 0x60) << 0x10));
    }
L12998C:
    v309 = call(f_00164218, 0x129994, v126);
    v312 = i32(self);
    i32(v25 + 0x44) = 0;
    v315 = i32(v312 + 0x30);
    i32(v25 + 0x40) = v309;
    if (call_at(v315, 0x1299B8, self, 0x3F03A8 /* "is_trailer" */, 0, v315) != 0) i32(v25 + 0x44) = i32(v25 + 0x44) | 1;
    v326 = 0;
    i32(v25 + 0x48) = 0x3FFFF;
    for (;;) {
        v332 = v326 + 1;
        call(f_003A7068, 0x129A08, frame.sp + 0x40, 0x3F03B8 /* "group_%d" */, v332);
        v345 = call_at(i32(i32(self) + 0x20), 0x129A20, self, frame.sp + 0x40, 0);
        if (v345 == 0) {
            v359 = i32(self);
            if (call_at(i32(v359 + 0xC), 0x129A7C, self, 0x3F03C8 /* "display_number" */) == 0) {
                call(f_003A7068, 0x129AF8, v25 + 0x4C, 0x3EFF60, i32(v25 + 4) & 0x7FFFFFFF);
                v395 = i32(0x439704);
            } else {
                v373 = call_at(i32(i32(self) + 0x14), 0x129A98, self, 0x3F03C8 /* "display_number" */);
                v382 = v25 + 0x4C;
                if ((uint32_t)call(f_003A78A0, 0x129AA4, v373) >= (uint32_t)8) {
                    call(f_00331DF0, 0x129AC8, 0x3F03D8 /* "driver: %s has too long display number %s (%d max)" */, frame.sp, v373, 8);
                    v382 = v25 + 0x4C;
                }
                call(f_003A778C, 0x129AD4, v382, v373);
                v395 = i32(0x439704);
            }
            i32(0x439704) = v395 + 1;
            return ret(v395 + 1);
        }
        if (v345 < 0) {
            i32(v25 + 0x48) = i32(v25 + 0x48) & ~(1 << ((0 - v345) & 0x1F));
        } else {
            i32(v25 + 0x48) = i32(v25 + 0x48) | (1 << (v345 & 0x1F));
        }
        v326 = v332;
    }
}
DECOMP_PORT(00129558, kDiffNoResult)

static void decomp_00129B30(void) {
    Frame frame(0x80);
    int32_t v7 = 0;
    if (i32(0x439700) > 0) {
        int32_t v15 = i32(0x439700);
        for (;;) {
            int32_t v16 = v7 + 1;
            int32_t v18 = v16;
            if (v16 < v15) {
                for (;;) {
                    int32_t v21 = i32(0x3CBEE0);
                    int32_t v28 = v18 * 0x54 + v21;
                    int32_t v29 = v7 * 0x54 + v21;
                    int32_t v31 = i32(v29 + 4);
                    int32_t v33 = i32(0x439700);
                    if (v31 == i32(v28 + 4)) {
                        call(f_00331DF0, 0x129BC0, 0x3F0410 /* "driver: Drivers %s and %s have the same number (%d)" */, v29 + 8, v28 + 8, v31);
                        v33 = i32(0x439700);
                    }
                    ++v18;
                    if (v18 >= v33) break;
                }
            }
            v7 = v16;
            v15 = i32(0x439700);
            if (v7 >= i32(0x439700)) break;
        }
    }
    int32_t v48 = i32(0x439704);
    int32_t v49 = 0;
    if (v48 > 0) {
        v48 = i32(0x439704);
        for (;;) {
            int32_t v52 = v49 + 1;
            int32_t v54 = v52;
            if (v52 < v48) {
                int32_t v58 = v49 * 0x54;
                for (;;) {
                    int32_t v62 = i32(0x3CBEE4);
                    int32_t v63 = v58 + v62;
                    int32_t v64 = v54 * 0x54 + v62;
                    int32_t v65 = i32(v63 + 4);
                    int32_t v68 = i32(0x439704);
                    if (v65 == i32(v64 + 4)) {
                        call(f_00331DF0, 0x129C60, 0x3F0478 /* "driver: two vehicles (%s and %s) have the same number (%d)" */, v63 + 8, v64 + 8, v65);
                        v68 = i32(0x439704);
                    }
                    ++v54;
                    v58 = v49 * 0x54;
                    if (v54 >= v68) break;
                }
            }
            v49 = v52;
            v48 = i32(0x439704);
            if (v49 >= i32(0x439704)) break;
        }
    }
    return ret(v48);
}
DECOMP_PORT(00129B30, kDiffNoResult)

static void decomp_00129CB8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x129CCC, 0x4396F8));
}
DECOMP_PORT(00129CB8, 0)

static void decomp_00129CD8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v12 = self * 0x54;
    call(f_003A5FD0, 0x129D10, v12 + 0x439708, 0, 0x54);
    i32(v12 + 0x43970C) = -1000;
    call(f_003A7068, 0x129D34, v12 + 0x439710, 0x3F04D0 /* "Player-%d" */, self + 1);
    i32(self * 8 + 0x4399B0) = 0;
    i32(v12 + 0x439750) = 0x3E8;
    i32(self * 0x50 + 0x4399D0) = 0;
    return ret(0x4399B0);
}
DECOMP_PORT(00129CD8, kDiffNoResult)

static void decomp_00129D88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00129D88, 0)

static void decomp_00129D90(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v25;
    int32_t v14 = call_at(i32(i32(self) + 0x18), 0x129DC0, self, 0x3F0068 /* "body_style" */, 0x3F0078 /* "chevy" */);
    if (call(f_003A72D8, 0x129DD4, v14, 0x3F0080 /* "pontiac" */) != 0) {
        if (call(f_003A72D8, 0x129DF0, v14, 0x3F0088 /* "ford" */) != 0) {
            if (call(f_003A72D8, 0x129E08, v14, 0x3F0078 /* "chevy" */) != 0) {
                v25 = call(f_003A72D8, 0x129E24, v14, 0x3F0090 /* "dodge" */) != 0 ? -1 : 3;
            } else {
                v25 = 2;
            }
        } else {
            v25 = 1;
        }
    } else {
        v25 = 0;
    }
    return ret(v25);
}
DECOMP_PORT(00129D90, 0)

static void decomp_00129E48(void) {
    const int32_t self = arg(0);
    i32(self * 0x50 + 0x4399D0) = 0;
    return ret(0x4399D0);
}
DECOMP_PORT(00129E48, kDiffNoResult)

static void decomp_00129E68(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = b * 0x50;
    int32_t v9 = self;
    int32_t v11 = v5 + 0x4399D4;
    i32(v5 + 0x4399D0) = 1;
    if (((v9 | v11) & 7) == 0) {
        int32_t v20 = v9 + 0x40;
        for (;;) {
            uint64_t v22 = u64(v9 + 8);
            uint64_t v23 = u64(v9 + 0x10);
            uint64_t v24 = u64(v9 + 0x18);
            u64(v11) = u64(v9);
            u64(v11 + 8) = v22;
            u64(v11 + 0x10) = v23;
            u64(v11 + 0x18) = v24;
            v9 += 0x20;
            v11 += 0x20;
            if (v9 == v20) break;
        }
    } else {
        int32_t v15 = v9 + 0x40;
        for (;;) {
            uint64_t v17 = u64(v9 + 8);
            uint64_t v18 = u64(v9 + 0x10);
            uint64_t v19 = u64(v9 + 0x18);
            u64(v11) = u64(v9);
            u64(v11 + 8) = v17;
            u64(v11 + 0x10) = v18;
            u64(v11 + 0x18) = v19;
            v9 += 0x20;
            v11 += 0x20;
            if (v9 == v15) break;
        }
    }
    uint64_t v25 = u64(v9);
    int32_t v26 = i32(v9 + 8);
    u64(v11) = v25;
    i32(v11 + 8) = v26;
    return ret(v25);
}
DECOMP_PORT(00129E68, kDiffNoResult)

static void decomp_00129F50(void) {
    const int32_t self = arg(0);
    int32_t v7 = self * 8;
    int32_t v13 = self * 0x54 + 0x439708;
    i32(v7 + 0x4399B0) = 0;
    i32(v13 + 0x4C) = i32(v7 + 0x4399B4);
    return ret(v13);
}
DECOMP_PORT(00129F50, kDiffNoResult)

static void decomp_00129F88(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 8 + 0x4399B0));
}
DECOMP_PORT(00129F88, 0)

static void decomp_00129FA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = b * 0x54 + 0x439708;
    i32(v7 + 0x50) = self;
    return ret(v7);
}
DECOMP_PORT(00129FA0, kDiffNoResult)

static void decomp_00129FC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9;
    int32_t i;
    int32_t v44;
    int32_t v20;
    int32_t v23;
    int32_t v26;
    int32_t j;
    int32_t v31;
    v9 = i32(0x439858);
    i = 0;
    i32(self * 0x54 + 0x43970C) = b;
    if (v9 > 0) {
        for (;;) {
            v20 = i * 0x54;
            v23 = i32(0x439858);
            if (i32(v20 + 0x439864) == c) {
                v26 = v20 + 0x439860;
                goto L12A08C;
            }
            ++i;
            if (i >= v23) break;
        }
    }
    j = 0;
    if (i32(0x439704) <= 0) {
        v26 = i32(0x3CBEE4);
    } else {
        v31 = i32(0x3CBEE4);
        for (;;) {
            v26 = j * 0x54 + v31;
            ++j;
            if (i32(v26 + 4) == c) break;
            if (j >= i32(0x439704)) {
                v26 = i32(0x3CBEE4);
                break;
            }
        }
    }
L12A08C:
    v44 = self * 0x54;
    i32(v44 + 0x439754) = i32(v26);
    i32(v44 + 0x439864) = -1000;
    return ret(v44 + 0x439708);
}
DECOMP_PORT(00129FC0, kDiffNoResult)

static void decomp_0012A0B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t i;
    int32_t v36;
    int32_t v42;
    int32_t v11;
    int32_t v14;
    int32_t v17;
    int32_t j;
    int32_t v22;
    int32_t v26;
    i = 0;
    if (i32(0x439858) > 0) {
        for (;;) {
            v11 = i * 0x54;
            v14 = i32(0x439858);
            if (i32(v11 + 0x43970C) == self) {
                v17 = v11 + 0x439708;
                goto L12A168;
            }
            ++i;
            if (i >= v14) break;
        }
    }
    j = 0;
    if (i32(0x439700) > 0) {
        v22 = i32(0x3CBEE0);
        for (;;) {
            v26 = j * 0x54 + v22;
            ++j;
            if (i32(v26 + 4) == self) {
                v17 = v26;
                goto L12A168;
            }
            if (j >= i32(0x439700)) break;
        }
    }
    v17 = 0x439708;
L12A168:
    v36 = b * 0x54;
    i32(v36 + 0x43970C) = self;
    v42 = i32(v17 + 0x4C);
    i32(v36 + 0x439864) = -1000;
    i32(v36 + 0x439754) = v42;
    return ret(v36);
}
DECOMP_PORT(0012A0B8, kDiffNoResult)

static void decomp_0012A1A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v30;
    int32_t v22;
    if (b < i32(0x439858)) {
        int32_t v13 = i32(0x439704);
        int32_t v15 = i32(b * 0x54 + 0x439754);
        if (v15 >= v13) {
            v22 = (v15 - v13) * 0x54 + 0x439860;
        } else {
            v22 = i32(0x3CBEE4) + v15 * 0x54;
        }
        v30 = 1;
        if (i32(v22 + 4) == self) return ret(v30);
    }
    v30 = 0;
    return ret(v30);
}
DECOMP_PORT(0012A1A0, 0)

static void decomp_0012A220(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = 0;
    if (b < i32(0x439858)) v4 = i32(b * 0x54 + 0x43970C) == self;
    return ret(v4);
}
DECOMP_PORT(0012A220, 0)

static void decomp_0012A260(void) {
    const int32_t self = arg(0);
    i32(0x439858) = self;
    return ret(0x440000);
}
DECOMP_PORT(0012A260, kDiffNoResult)

static void decomp_0012A270(void) {
    return ret(i32(0x439858));
}
DECOMP_PORT(0012A270, 0)

static void decomp_0012A280(void) {
    const int32_t self = arg(0);
    int32_t v8 = i32(0x439704);
    int32_t v10 = i32(self * 0x54 + 0x439754);
    if (v10 >= v8) return ret((v10 - v8) * 0x54 + 0x439860);
    return ret(i32(0x3CBEE4) + v10 * 0x54);
}
DECOMP_PORT(0012A280, 0)

static void decomp_0012A2D8(void) {
    const int32_t self = arg(0);
    return ret(self * 0x54 + 0x439708);
}
DECOMP_PORT(0012A2D8, 0)

static void decomp_0012A2F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12;
    int32_t i = 0;
    int32_t j = 0;
    if (i32(0x439704) <= 0) return ret(i32(0x3CBEE4));
    for (;;) {
        v12 = j * 0x54 + i32(0x3CBEE4);
        int32_t v16 = i32(0x439704);
        if ((i32(v12 + 0x44) & self) == self) {
            int32_t v18 = i == b;
            ++i;
            if (v18 != 0) return ret(v12);
            v16 = i32(0x439704);
        }
        ++j;
        if (j >= v16) return ret(i32(0x3CBEE4));
    }
}
DECOMP_PORT(0012A2F0, 0)

static void decomp_0012A368(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(0x439704);
    int32_t i = 0;
    int32_t v5 = 0;
    if (v3 > 0) {
        for (;;) {
            int32_t v11 = i * 0x54;
            ++i;
            v5 = (i32(v11 + i32(0x3CBEE4) + 0x44) & self) == self ? v5 + 1 : v5;
            if (i >= v3) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0012A368, 0)

static void decomp_0012A3C0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t i = 0;
    int32_t v11 = 0;
    if (i32(0x439704) > 0) {
        for (;;) {
            int32_t v19 = i * 0x54;
            ++i;
            v11 = call(f_003A72D8, 0x12A418, i32(0x3CBEE4) + v19 + 8, self) == 0 ? v11 + 1 : v11;
            if (i >= i32(0x439704)) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(0012A3C0, 0)

static void decomp_0012A450(void) {
    return ret(i32(0x439704));
}
DECOMP_PORT(0012A450, 0)

static void decomp_0012A460(void) {
    const int32_t self = arg(0);
    int32_t v25;
    int32_t v10;
    int32_t i = 0;
    if (i32(0x439858) > 0) {
        for (;;) {
            v10 = i * 0x54;
            int32_t v13 = i32(0x439858);
            if (i32(v10 + 0x439864) == self) return ret(v10 + 0x439860);
            ++i;
            if (i >= v13) break;
        }
    }
    int32_t j = 0;
    if (i32(0x439704) <= 0) {
        v25 = i32(0x3CBEE4);
    } else {
        int32_t v21 = i32(0x3CBEE4);
        for (;;) {
            v25 = j * 0x54 + v21;
            ++j;
            if (i32(v25 + 4) == self) break;
            if (j >= i32(0x439704)) return ret(i32(0x3CBEE4));
        }
    }
    return ret(v25);
}
DECOMP_PORT(0012A460, 0)

static void decomp_0012A508(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(0x439704);
    if (self >= v3) return ret((self - v3) * 0x54 + 0x439860);
    return ret(i32(0x3CBEE4) + self * 0x54);
}
DECOMP_PORT(0012A508, 0)

static void decomp_0012A550(void) {
    return ret(i32(0x439700));
}
DECOMP_PORT(0012A550, 0)

static void decomp_0012A560(void) {
    const int32_t self = arg(0);
    int32_t v25;
    int32_t v10;
    int32_t i = 0;
    if (i32(0x439858) > 0) {
        for (;;) {
            v10 = i * 0x54;
            int32_t v13 = i32(0x439858);
            if (i32(v10 + 0x43970C) == self) return ret(v10 + 0x439708);
            ++i;
            if (i >= v13) break;
        }
    }
    int32_t j = 0;
    if (i32(0x439700) > 0) {
        int32_t v21 = i32(0x3CBEE0);
        for (;;) {
            v25 = j * 0x54 + v21;
            ++j;
            if (i32(v25 + 4) == self) return ret(v25);
            if (j >= i32(0x439700)) break;
        }
    }
    v25 = 0x439708;
    return ret(v25);
}
DECOMP_PORT(0012A560, 0)

static void decomp_0012A608(void) {
    const int32_t self = arg(0);
    return ret(i32(0x3CBEE0) + self * 0x54);
}
DECOMP_PORT(0012A608, 0)

static void decomp_0012A620(void) {
    Frame frame(0x40);
    i32(0x439704) = 0;
    call(f_0012DC30, 0x12A650, i32(0x3CBEE4));
    i32(0x3CBEE4) = 0;
    i32(0x439700) = 0;
    int32_t v15 = call(f_0012DC30, 0x12A660, i32(0x3CBEE0));
    i32(0x3CBEE0) = 0;
    return ret(v15);
}
DECOMP_PORT_INSIDE(0012A620, kDiffNoResult)

static void decomp_0012A680(void) {
    Frame frame(0x30);
    i32(0x3CBEE0) = call(f_0012E7D0, 0x12A6A4, 0x3B10, 0x3EFE70 /* "DriverInfoList" */);
    i32(0x3CBEE4) = call(f_0012E7D0, 0x12A6BC, 0x6AA4, 0x3EFE80 /* "VehicleInfoList" */);
    call(f_00129210, 0x12A6C4);
    i32(0x439858) = 0;
    call(f_00129CD8, 0x12A6D4, 0);
    call(f_00129CD8, 0x12A6DC, 1);
    call(f_00129CD8, 0x12A6E4, 2);
    return ret(call(f_00129CD8, 0x12A6EC, 3));
}
DECOMP_PORT_INSIDE(0012A680, kDiffNoResult)

static void decomp_0012A700(void) {
    const int32_t vehicles = i32(0x439704);
    // The marks at 0xA00, one for each vehicle, are the last list on the stack; beyond the original's 320 the frame grows.
    const int32_t more_marks = vehicles > 320 ? static_cast<int32_t>(((vehicles - 320) * 4 + 15) & ~15u) : 0;
    Frame frame(0x1010 + more_marks);
    I32 grid = i32(frame.sp + more_marks + 0xF28), eve = i32(frame.sp + more_marks + 0xF2C);
    grid = arg(0);
    eve = arg(1);
    const int32_t marks = frame.sp + 0xA00;
    const int32_t reserved_for_people = frame.sp + more_marks + 0xF20;
    const int32_t only_people = reserved_for_people + 4;
    // Named places on the stack: with absurd numbers the original runs over them, and so does this.
    I32 people = i32(frame.sp + more_marks + 0xF30);
    I32 people_cars = i32(frame.sp + more_marks + 0xF34);
    I32 drivers = i32(frame.sp + more_marks + 0xF38);
    I32 most_open = i32(frame.sp + more_marks + 0xF3C);
    I32 specials = i32(frame.sp + more_marks + 0xF40);
    I32 info = i32(frame.sp + more_marks + 0xF44);
    I32 wanted = i32(frame.sp + more_marks + 0xF48);
    I32 nobody_brings_it = i32(frame.sp + more_marks + 0xF4C);
    I32 computers = i32(frame.sp + more_marks + 0xF50);
    I32 driver_list = i32(frame.sp + more_marks + 0xF54);
    I32 spare = i32(frame.sp + more_marks + 0xF58);
    I32 open = i32(frame.sp + more_marks + 0xF5C);
    I32 more = i32(frame.sp + more_marks + 0xF60);
    int32_t roll;
    int32_t v265;
    int32_t v14;
    int32_t v271;
    int32_t i;
    int32_t v19;
    int32_t v279;
    int32_t v25;
    int32_t v281;
    int32_t v286;
    int32_t v287;
    int32_t v32;
    int32_t v289;
    int32_t v290;
    int32_t v35;
    int32_t v36;
    int32_t v291;
    int32_t v293;
    int32_t v41;
    int32_t v298;
    int32_t v44;
    int32_t v301;
    int32_t v46;
    int32_t v47;
    int32_t v303;
    int32_t v305;
    int32_t v306;
    int32_t v307;
    int32_t v52;
    int32_t v58;
    int32_t v315;
    int32_t v318;
    int32_t j;
    int32_t v66;
    int32_t v321;
    int32_t v69;
    int32_t v327;
    int32_t v73;
    int32_t v75;
    int32_t roll2;
    int32_t v341;
    int32_t v346;
    int32_t v92;
    int32_t v93;
    int32_t v94;
    int32_t k;
    int32_t v96;
    int32_t v348;
    int32_t v350;
    int32_t v353;
    int32_t v355;
    int32_t v101;
    int32_t v102;
    int32_t v103;
    int32_t v356;
    int32_t v105;
    int32_t v357;
    int32_t v362;
    int32_t v368;
    int32_t v369;
    int32_t v370;
    int32_t v117;
    int32_t v119;
    int32_t m;
    int32_t v376;
    int32_t v122;
    int32_t v123;
    int32_t v379;
    int32_t v384;
    int32_t v129;
    int32_t v388;
    int32_t v389;
    int32_t v392;
    int32_t v138;
    int32_t v394;
    int32_t v140;
    int32_t v395;
    int32_t v142;
    int32_t v143;
    int32_t v144;
    int32_t v396;
    int32_t v402;
    int32_t v406;
    int32_t v152;
    int32_t v153;
    int32_t v159;
    int32_t v163;
    int32_t v164;
    int32_t v173;
    int32_t v178;
    int32_t v181;
    int32_t n;
    int32_t v196;
    int32_t v203;
    int32_t v207;
    int32_t v210;
    int32_t v211;
    int32_t v219;
    int32_t v220;
    int32_t v224;
    int32_t v234;
    int32_t v245;
    int32_t v246;
    int32_t v248;
    int32_t v249;
    int32_t v251;
    int32_t v253;
    int32_t v254;
    v14 = call(f_002E2C20, 0x12A738, grid);
    if (v14 == 0) {
        i = 0;
        v19 = call(f_0012A270, 0x12A748);
        people = v19;
        people_cars = 0;
        if (v19 <= 0) {
            driver_list = grid + 4;
            v32 = eve;
        } else {
            driver_list = grid + 4;
            for (;;) {
                v25 = call(f_0012C1C0, 0x12A768);
                ++i;
                people_cars += v25;
                if (i >= people) {
                    v32 = eve;
                    break;
                }
            }
        }
        v35 = 0;
        drivers = 0;
        v36 = call(f_00125558, 0x12A7A8, v32);
        most_open = 0;
        info = v36;
        specials = 0;
        v41 = people_cars;
        if (i32(v36 + 0x70) > 0) {
            spare = v41 - people;
            v44 = eve;
            for (;;) {
                v47 = call(f_001252F0, 0x12A7D8, v44, v35);
                v52 = call(f_0012C158, 0x12A7E4, v47);
                v58 = call(f_0012C398, 0x12A7F4, i32(v47), v52);
                wanted = v58;
                i32(reserved_for_people) = 0;
                i32(only_people) = 0;
                if (v58 <= 0) {
                    v73 = v35 + 1;
                    v46 = 0;
                    v122 = i32(info + 0x70);
                    more = drivers < v52;
                } else {
                    j = 0;
                    v66 = call(f_0012C2F0, 0x12A81C, i32(v47), reserved_for_people, only_people);
                    v69 = 0;
                    if (specials <= 0) {
                        v73 = v35 + 1;
                        more = drivers < v52;
                    } else {
                        v73 = v35 + 1;
                        more = drivers < v52;
                        v75 = j * 4;
                        for (;;) {
                            ++j;
                            v69 = call(f_003A72D8, 0x12A854, v66, i32(frame.sp + v75)) == 0 ? v69 + 1 : v69;
                            if (j >= specials) break;
                            v75 = j * 4;
                            if (v69 >= wanted) {
                                v46 = i32(reserved_for_people);
                                goto L12A894;
                            }
                        }
                    }
                    v46 = i32(reserved_for_people);
L12A894:
                    if (v46 != 0) {
                        nobody_brings_it = 1;
                        v92 = 0;
                        if (people <= 0) {
                            v93 = v69 + 1;
                        } else {
                            v93 = v69 + 1;
                            for (;;) {
                                v94 = 0;
                                k = 0;
                                v96 = v92 + 1;
                                for (;;) {
                                    v101 = k < call(f_0012C1C0, 0x12A8E4);
                                    v102 = nobody_brings_it;
                                    if (v101 == 0) break;
                                    v103 = k;
                                    if (v94 != 0) break;
                                    v105 = call(f_0012C298, 0x12A8C8, v92, v103);
                                    ++k;
                                    v94 = call(f_003A72D8, 0x12A8D8, v66, v105 + 8) == 0;
                                }
                                v92 = v96;
                                nobody_brings_it = v94 == 0 ? 0 : v102;
                                if (v92 >= people) {
                                    v46 = i32(reserved_for_people);
                                    break;
                                }
                            }
                        }
                        v69 = nobody_brings_it != 0 ? v93 : v69;
                    }
                    v117 = wanted;
                    v119 = v117 - v69;
                    if (v69 >= v117) {
                        v122 = i32(info + 0x70);
                    } else {
                        m = 0;
                        if (v119 <= 0) {
                            v122 = i32(info + 0x70);
                        } else {
                            v122 = i32(info + 0x70);
                            for (;;) {
                                v123 = specials;
                                ++m;
                                specials += 1;
                                i32(frame.sp + v123 * 4) = v66;
                                if (m >= v119) {
                                    v129 = drivers;
                                    goto L12A9B0;
                                }
                            }
                        }
                    }
                }
                v129 = drivers;
L12A9B0:
                drivers = more != 0 ? v52 : v129;
                v138 = v52 + spare;
                if (v46 == 0) {
                    v142 = wanted;
                } else {
                    v140 = wanted;
                    if (i32(only_people) == 0) {
                        v143 = v138;
                        goto L12A9F0;
                    }
                    v142 = v140 - people;
                }
                v143 = v138 - v142;
L12A9F0:
                v144 = most_open;
                v35 = v73;
                most_open = v144 < v143 ? v143 : v144;
                v44 = eve;
                if (v35 >= v122) break;
            }
        }
        v152 = i32(info + 0x80);
        v153 = -1;
        i32(grid) = drivers;
        v159 = call_at(i32(i32(v152) + 0xC), 0x12AA40, v152, 0x3F0540 /* "rtt_driver" */);
        v163 = info;
        if (v159 != 0) {
            v164 = i32(v163 + 0x80);
            v153 = call_at(i32(i32(v164) + 0x1C), 0x12AA5C, v164, 0x3F0540 /* "rtt_driver" */);
            v173 = call(f_00128AF0, 0x12AA68, v153);
            v178 = call(f_0012BEB8, 0x12AA74, v173, info);
            v181 = grid;
            if (v178 == 0) {
                call(f_00331DF0, 0x12AA94, 0x3F0580 /* "DAVMapMakeForEve: Race to track driver (%d) for %s has wrong" */, v153, info + 0x28);
                v181 = grid;
            }
            i32(v181 + 4) = v153;
        }
        n = 0;
        v196 = i32(grid) - people;
        computers = v196;
        call(f_0012B9B8, 0x12AAC8, driver_list, info, v196, v153);
        v203 = most_open;
        if (people <= 0) {
            open = v203 - people_cars;
            v207 = specials + v203;
            v220 = v207 < 0x111;
        } else {
            open = v203 - people_cars;
            v207 = specials + v203;
            for (;;) {
                v210 = computers + n;
                v211 = call(f_0012A2D8, 0x12AAF8, n);
                ++n;
                v219 = n < people;
                i32(driver_list + v210 * 4) = i32(v211 + 4);
                if (v219 == 0) {
                    v220 = v207 < 0x111;
                    break;
                }
            }
        }
        v224 = people_cars;
        if (v220 == 0) {
            call(f_00331DF0, 0x12AB60, 0x3F05E8 /* "davmap: Too many chassis requests! (%d requested, %d special" */, v207, specials, most_open, 0x110);
            v224 = people_cars;
        }
        v234 = 0;
        i32(grid + 0x444) = v224 >= v207 ? v224 : v207;
L12AC08:
        for (;;) {
            if (v234 < call(f_0012A450, 0x12AC10)) {
                v384 = v234 * 4;
                v388 = 0;
                i32(marks + v384) = 0;
                v389 = call(f_0012A508, 0x12AB9C, v234);
                v392 = i32(v389 + 4);
                v394 = v234 + 1;
                if (people <= 0) {
                    v234 = v394;
                } else {
                    v395 = 0;
                    for (;;) {
                        v396 = v388 + 1;
                        for (;;) {
                            v402 = v388;
                            if (v395 >= call(f_0012C1C0, 0x12ABDC)) {
                                v388 = v396;
                                v395 = 0;
                                if (v388 < people) break;
                                v234 = v394;
                                goto L12AC08;
                            }
                            v406 = call(f_0012C298, 0x12ABC0, v402, v395);
                            ++v395;
                            if (v392 == i32(v406 + 4)) i32(marks + v384) = 1;
                        }
                    }
                }
            } else {
                v245 = 0;
                if (specials > 0) {
                    v246 = grid;
                    v248 = v245 * 4;
                    for (;;) {
                        v249 = 0;
                        v251 = v248;
                        v253 = 0;
                        v254 = call(f_0012A3C0, 0x12AC50, i32(frame.sp + v248));
                        roll = call(f_0012F4F0, 0x12AC60, 1, v254);
                        if (v254 <= 0) {
                            ++v245;
                            v286 = specials;
                        } else {
                            ++v245;
                            v265 = v249 + roll;
                            for (;;) {
                                v271 = call(f_00128BE8, 0x12AC8C, i32(frame.sp + v251), modulo(v265, v254));
                                if (i32(marks + i32(v271) * 4) != 0) {
                                    ++v249;
                                } else {
                                    v279 = i32(v271 + 4);
                                    v281 = v246 + v248 + 0x448;
                                    if (v279 < 0x320) {
                                        v253 = 1;
                                        i32(v281) = v279;
                                        i32(marks + i32(v271) * 4) = 1;
                                    }
                                    ++v249;
                                }
                                v286 = specials;
                                if (v249 >= v254) break;
                                v265 = v249 + roll;
                                if (v253 != 0) {
                                    v287 = v245 < v286;
                                    goto L12ACFC;
                                }
                            }
                        }
                        v287 = v245 < v286;
L12ACFC:
                        if (v253 == 0) {  // every paint of this model is taken: use one again
                            const uint32_t paints = v254, first = v245 > 0 ? v245 - 1 : 0;
                            for (uint32_t k = 0; v254 > 0 && k < paints; ++k) {
                                const int32_t info_of = call(f_00128BE8, 0x12AC8C, i32(frame.sp + v251), static_cast<int32_t>((first + k) % paints));
                                if (info_of == 0) continue;
                                const int32_t vehicle = i32(info_of + 4);
                                i32(v246 + v248 + 0x448) = vehicle;
                                if (vehicle < 800) break;
                            }
                        }
                        v248 = v245 * 4;
                        if (v287 == 0) break;
                    }
                }
                v289 = 0;
                v290 = 0 < open;
                v291 = 0;
                if (v290 != 0) {
                    v293 = driver_list;
                    if (computers > 0) {
                        for (;;) {
                            v298 = call(f_0012A560, 0x12AD38, i32(v293 + v291 * 4));
                            v301 = i32(v298 + 0x4C);
                            v303 = marks + v301 * 4;
                            v305 = specials;
                            if (i32(v303) == 0) {
                                v306 = v289 + v305;
                                v307 = call(f_0012A508, 0x12AD58, v301);
                                ++v289;
                                i32(grid + v306 * 4 + 0x448) = i32(v307 + 4);
                                v315 = open;
                                i32(v303) = 1;
                                v290 = v289 < v315;
                            }
                            ++v291;
                            if (v290 == 0) break;
                            v293 = driver_list;
                            if (v291 >= computers) break;
                        }
                    }
                }
                v318 = 0;
                v14 = call(f_0012A450, 0x12ADA0);
                v321 = v14;
                if (v290 != 0) {
                    v14 = 0x64;
                    for (;;) {
                        if (v321 > 0 && v318 >= 20 * v321) {  // more cars than suitable vehicles: they repeat
                            bool any = false;
                            for (int32_t k = 0; k < v321; ++k) if (i32(marks + 4 * k) != 0) any = true, i32(marks + 4 * k) = 0;
                            if (any) v318 = 0;
                        }
                        ++v318;
                        v327 = open;
                        if (v321 * v14 < v318) call(f_00331DF0, 0x12ADD4, 0x3F0640 /* "davmap: infinite loop (%d) finding %d eligible vehicles (are" */, v318, v327);
                        roll2 = call(f_0012F4F0, 0x12ADE0, 1, v321);
                        v341 = call(f_0012A508, 0x12ADEC, roll2);
                        v346 = marks + roll2 * 4;
                        v348 = info;
                        if (i32(v346) == 0) {
                            v350 = call(f_0012BEB8, 0x12AE0C, v341, v348);
                            v353 = specials;
                            if (v350 != 0) {
                                v355 = i32(v341 + 4);
                                v356 = v289 + v353;
                                v357 = grid;
                                i32(v346) = 1;
                                ++v289;
                                i32(v357 + v356 * 4 + 0x448) = v355;
                                v290 = v289 < open;
                            }
                        }
                        v14 = 0x64;
                        if (v290 == 0) break;
                    }
                }
                v362 = 0;
                if (people <= 0) break;
                v368 = (specials + v289) * 4 + grid + 0x448;
                v369 = 0;
                for (;;) {
                    v370 = v362 + 1;
                    for (;;) {
                        v376 = v369;
                        if (v369 >= call(f_0012C1C0, 0x12AE98)) {
                            v362 = v370;
                            v14 = v362 < people;
                            v369 = 0;
                            if (v14 != 0) break;
                            return ret(v14);
                        }
                        v379 = call(f_0012C298, 0x12AE80, v362, v376);
                        ++v369;
                        i32(v368) = i32(v379 + 4);
                        v368 += 4;
                    }
                }
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT_INSIDE(0012A700, 0)

static void decomp_0012AEE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_0012AEF0, self, b, c, 0);
}
DECOMP_PORT(0012AEE8, kDiffNoResult)

static void decomp_0012AEF0(void) {
    Frame frame(0xDF0);
    I32 grid = i32(frame.sp + 0xCD0), contest = i32(frame.sp + 0xCD4), first_person = i32(frame.sp + 0xCD8);
    grid = arg(0);
    contest = arg(1);
    const int32_t c = arg(2);
    first_person = arg(3);
    const int32_t car_used = frame.sp + 0x440;
    // Named places on the stack: with absurd numbers the original runs over them, and so does this.
    I32 people = i32(frame.sp + 0xCDC);
    I32 event = i32(frame.sp + 0xCE0);
    I32 info = i32(frame.sp + 0xCE4);
    I32 cars = i32(frame.sp + 0xCE8);
    I32 rtt_driver = i32(frame.sp + 0xCEC);
    I32 specials = i32(frame.sp + 0xCF0);
    I32 found = i32(frame.sp + 0xCF4);
    I32 open = i32(frame.sp + 0xCF8);
    I32 place = i32(frame.sp + 0xCFC);
    I32 special = i32(frame.sp + 0xD00);
    I32 grid_drivers = i32(frame.sp + 0xD04);
    I32 eve_drivers = i32(frame.sp + 0xD08);
    I32 driver_used = i32(frame.sp + 0xD0C);
    I32 next_special = i32(frame.sp + 0xD10);
    I32 grid_cars = i32(frame.sp + 0xD14);
    I32 first_seat = i32(frame.sp + 0xD18);
    I32 taken = i32(frame.sp + 0xD1C);
    I32 keep_rank = i32(frame.sp + 0xD20);
    I32 keep_i = i32(frame.sp + 0xD30);
    I32 keep_k = i32(frame.sp + 0xD40);
    int32_t v17;
    int32_t v25;
    int32_t v29;
    int32_t v34;
    int32_t v44;
    int32_t v57;
    int32_t v59;
    int32_t v63;
    int32_t v64;
    int32_t v68;
    int32_t v76;
    int32_t v78;
    int32_t v84;
    int32_t v87;
    int32_t v96;
    int32_t v101;
    int32_t i;
    int32_t v113;
    int32_t v119;
    int32_t v124;
    int32_t v128;
    int32_t v130;
    int32_t v131;
    int32_t j;
    int32_t v137;
    int32_t v138;
    int32_t v142;
    int32_t v145;
    int32_t v152;
    int32_t v153;
    int32_t v154;
    int32_t v158;
    int32_t v159;
    int32_t v161;
    int32_t v162;
    int32_t v167;
    int32_t v171;
    int32_t v176;
    int32_t v177;
    int32_t v179;
    int32_t k;
    int32_t v182;
    int32_t v185;
    int32_t v186;
    int32_t v188;
    int32_t v189;
    int32_t v193;
    int32_t v198;
    int32_t v199;
    int32_t v201;
    int32_t v205;
    int32_t v207;
    int32_t v208;
    int32_t v213;
    int32_t v215;
    int32_t v220;
    int32_t v225;
    int32_t v226;
    int32_t m;
    int32_t v232;
    int32_t v235;
    int32_t v237;
    int32_t v257;
    int32_t v260;
    int32_t v262;
    int32_t n;
    int32_t v264;
    int32_t v265;
    int32_t v267;
    int32_t v275;
    int32_t v279;
    int32_t v284;
    int32_t v285;
    int32_t v287;
    int32_t v290;
    int32_t v291;
    int32_t v292;
    int32_t v293;
    int32_t v294;
    int32_t v295;
    int32_t v297;
    int32_t v302;
    int32_t v306;
    int32_t v307;
    int32_t v310;
    int32_t v311;
    int32_t v317;
    int32_t v322;
    int32_t v345;
    int32_t v350;
    int32_t v359;
    int32_t v360;
    int32_t v361;
    int32_t v363;
    int32_t v368;
    int32_t v370;
    int32_t v375;
    int32_t v379;
    int32_t v385;
    int32_t v395;
    int32_t v396;
    int32_t v402;
    int32_t v410;
    int32_t v413;
    int32_t v419;
    int32_t v422;
    int32_t v435;
    int32_t v437;
    int32_t v445;
    int32_t v447;
    int32_t v450;
    int32_t v451;
    int32_t v454;
    int32_t v465;
    int32_t v470;
    int32_t v472;
    int32_t v473;
    int32_t v481;
    int32_t v482;
    int32_t v483;
    int32_t v491;
    int32_t v492;
    int32_t v495;
    int32_t v498;
    int32_t v501;
    int32_t v503;
    int32_t v504;
    int32_t v506;
    int32_t v507;
    int32_t v508;
    int32_t v509;
    int32_t v510;
    int32_t v511;
    // Set once the named drivers or their cars have run out and are used again.
    g_davmap_fallback = 0;
    g_davmap_last = -1;
    v17 = call(f_002E2C20, 0x12AF30, grid);
    if (v17 == 0) {
        people = call(f_0012A270, 0x12AF40);
        v25 = call(f_00125388, 0x12AF4C, contest);
        event = v25;
        v29 = call(f_00125558, 0x12AF58, i32(v25 + 4));
        info = v29;
        v34 = i32(v29 + 0x80);
        if (call_at(i32(i32(v34) + 0x30), 0x12AF78, v34, 0x3F06C0 /* "home_eve" */, 0) == 0) {
            v44 = event;
        } else {
            v44 = event;
            if (i32(v44 + 8) == 0x8000226) {
                v17 = call(f_0012BBD8, 0x12AFA0, grid, c);
                return ret(v17);
            }
        }
        rtt_driver = -1;
        cars = call(f_0012C158, 0x12AFB8, v44);
        v57 = event;
        v59 = call(f_001252F0, 0x12AFCC, i32(v57 + 4), 0);
        v63 = contest;
        v64 = contest;
        if (i32(v59) == v63) {
            v68 = i32(info + 0x80);
            rtt_driver = call_at(i32(i32(v68) + 0x20), 0x12AFFC, v68, 0x3F0540 /* "rtt_driver" */, -1);
            v64 = contest;
        }
        v76 = 0;
        v78 = call(f_0012C398, 0x12B010, v64, cars);
        specials = 0;
        if (v78 > 0) {
            v84 = contest;
            for (;;) {
                v87 = call(f_0012C2F0, 0x12B034, v84, frame.sp + 0xCC0, frame.sp + 0xCC4);
                if (v76 < people && i32(frame.sp + 0xCC0) != 0) {
                    ++v76;
                } else {
                    if (i32(frame.sp + 0xCC4) == 0) {
                        ++v76;
                    } else {
                        v96 = call(f_0012A270, 0x12B064);
                        v101 = specials;
                        if (v96 < cars) {
                            specials = v101 + 1;
                            i32(frame.sp + v101 * 4) = v87;
                        }
                        ++v76;
                    }
                }
                v84 = contest;
                if (v76 >= v78) break;
            }
        }
        i = 0;
        if (i32(c + 0x444) <= 0) {
            taken = specials + people;
            v124 = i32(c);
        } else {
            taken = specials + people;
            v113 = i * 4;
            for (;;) {
                v119 = car_used + v113;
                if (call(f_0012C1F8, 0x12B0CC, i32(c + v113 + 0x448)) == 0) {
                    i32(car_used + v113) = 0;
                } else {
                    i32(v119) = 1;
                }
                ++i;
                v113 = i * 4;
                if (i >= i32(c + 0x444)) {
                    v124 = i32(c);
                    break;
                }
            }
        }
        v128 = 0;
        if (v124 > 0) {
            driver_used = frame.sp + 0x880;
            v130 = driver_used;
            for (;;) {
                v131 = v128 * 4;
                j = 0;
                i32(v130 + v131) = 0;
                if (people <= 0) {
                    v137 = v128 + 1;
                } else {
                    v137 = v128 + 1;
                    eve_drivers = c + 4;
                    v138 = eve_drivers;
                    for (;;) {
                        v142 = call(f_0012A220, 0x12B170, i32(v138 + v131), j);
                        v145 = driver_used;
                        if (v142 != 0) i32(v145 + v131) = 1;
                        ++j;
                        v138 = eve_drivers;
                        if (j >= people) {
                            v124 = i32(c);
                            break;
                        }
                    }
                }
                v128 = v137;
                v130 = driver_used;
                if (v128 >= v124) break;
            }
        }
        v152 = 0;
        if (specials > 0) {
            v153 = i32(c + 0x444);
            v154 = 0;
            for (;;) {
                found = 0;
                if (v153 <= 0) {
                    next_special = v152 + 1;
                } else {
                    next_special = v152 + 1;
                    v158 = v154 * 4;
                    for (;;) {
                        v159 = car_used + v158;
                        v161 = i32(c + v158 + 0x448);
                        keep_i = v152;
                        v162 = call(f_0012A460, 0x12B1FC, v161);
                        v152 = keep_i;
                        if (i32(v159) == 0) {
                            v167 = v152 * 4;
                            v171 = call(f_003A72D8, 0x12B220, v162 + 8, i32(frame.sp + v167));
                            v152 = keep_i;
                            if (v171 == 0) {
                                v176 = i32(v162 + 4);
                                v177 = -1;
                                found = 1;
                                i32(grid + v167 + 0x448) = v176;
                                v179 = 0x7530;
                                i32(v159) = 1;
                                k = 0;
                                v182 = 0;
                                if (i32(c) <= 0) {
                                    ++v154;
                                } else {
                                    driver_used = frame.sp + 0x880;
                                    ++v154;
                                    eve_drivers = c + 4;
                                    v185 = eve_drivers;
                                    for (;;) {
                                        v186 = k * 4;
                                        v188 = i32(v185 + v186);
                                        keep_rank = v179;
                                        keep_i = v152;
                                        keep_k = v177;
                                        v189 = call(f_0012A560, 0x12B294, v188);
                                        v179 = keep_rank;
                                        v193 = driver_used + v186;
                                        v152 = keep_i;
                                        v177 = keep_k;
                                        if (i32(v193) == 0) {
                                            if (i32(v189 + 0x4C) != i32(v162)) {
                                                v201 = i32(v189 + 0x48);
                                                if (v201 >= v179) {
                                                    v205 = i32(c);
                                                    goto L12B308;
                                                }
                                                if (i32(v189 + 4) == rtt_driver) {
                                                    v205 = i32(c);
                                                    goto L12B308;
                                                }
                                                v179 = v201;
                                                v177 = k;
                                            } else {
                                                v198 = grid;
                                                v182 = 1;
                                                v199 = i32(v189 + 4);
                                                i32(v193) = 1;
                                                i32(v198 + v167 + 4) = v199;
                                            }
                                        }
                                        v205 = i32(c);
L12B308:
                                        ++k;
                                        if (k >= v205) break;
                                        v185 = eve_drivers;
                                        if (v182 != 0) break;
                                    }
                                }
                                if (v182 != 0) {
                                    v153 = i32(c + 0x444);
                                    goto L12B364;
                                }
                                v207 = grid;
                                v208 = v177 * 4;
                                v213 = i32(c + v208 + 4);
                                i32(frame.sp + v208 + 0x490) = 1;
                                i32(v207 + v167 + 4) = v213;
                                goto L12B360;
                            }
                        }
                        ++v154;
L12B360:
                        v153 = i32(c + 0x444);
L12B364:
                        v215 = found;
                        if (v154 >= v153) break;
                        v158 = v154 * 4;
                        if (v215 != 0) {
                            v152 = next_special;
                            goto L12B38C;
                        }
                    }
                }
                v152 = next_special;
L12B38C:
                v154 = 0;
                if (v152 >= specials) break;
            }
        }
        v220 = 0;
        open = cars - taken;
        if (rtt_driver != -1) {
            v225 = i32(c);
            v226 = -1;
            m = 0;
            if (v225 <= 0) {
                v235 = car_used;
                driver_used = frame.sp + 0x880;
                grid_cars = grid + 0x448;
                v232 = specials * 4;
                grid_drivers = grid + 4;
            } else {
                v232 = specials * 4;
                driver_used = frame.sp + 0x880;
                eve_drivers = c + 4;
                v235 = car_used;
                grid_cars = grid + 0x448;
                grid_drivers = grid + 4;
                v237 = eve_drivers;
                for (;;) {
                    v226 = i32(v237 + m * 4) == rtt_driver ? m : v226;
                    ++m;
                    if (m >= v225) break;
                    v237 = eve_drivers;
                    if (v226 != -1) break;
                }
            }
            call(f_0012A560, 0x12B474, rtt_driver);
            v257 = call(f_00128AF0, 0x12B47C, rtt_driver);
            v260 = i32(c + 0x444);
            v262 = -1;
            n = 0;
            if (v260 <= 0) {
                v265 = v226 * 4;
            } else {
                v264 = i32(v257 + 4);
                v265 = v226 * 4;
                v267 = n * 4;
                for (;;) {
                    v262 = i32(c + v267 + 0x448) == v264 ? n : v262;
                    ++n;
                    if (n >= v260) break;
                    v267 = n * 4;
                    if (v262 != -1) {
                        v275 = grid_drivers;
                        goto L12B4D8;
                    }
                }
            }
            v275 = grid_drivers;
L12B4D8:
            v220 = 1;
            v279 = driver_used + v265;
            i32(v275 + v232) = rtt_driver;
            v284 = i32(v257 + 4);
            v285 = grid_cars + v232;
            i32(v279) = 1;
            i32(v235 + v262 * 4) = 1;
            i32(v285) = v284;
        }
        v287 = v220 < open;
        if (v287 != 0) {
            driver_used = frame.sp + 0x880;
            eve_drivers = c + 4;
            for (;;) {
                v290 = i32(c);
                v291 = -1;
                v292 = 0x7530;
                v293 = 0;
                if (v290 > 0) {
                    v294 = driver_used;
                    v295 = eve_drivers;
                    for (;;) {
                        v297 = call(f_0012A560, 0x12B558, i32(v295));
                        v290 = i32(c);
                        if (i32(v294) == 0) {
                            v302 = i32(v297 + 0x48);
                            if (v302 < v292) {
                                v292 = v302;
                                v291 = v293;
                            }
                        }
                        ++v293;
                        v294 += 4;
                        v295 += 4;
                        if (v293 >= v290) {
                            v306 = v291 * 4;
                            if (v291 == -1) break;
                            v307 = eve_drivers;
                            goto L12B63C;
                        }
                    }
                }
                if (g_davmap_last == v220) {  // the last pass placed nobody: the cars may be used again, by any driver
                    bool any_car = false;
                    for (int32_t at = 0; at < i32(c + 0x444); ++at) if (i32(car_used + 4 * at) != 0) any_car = true, i32(car_used + 4 * at) = 0;
                    if (g_davmap_fallback != 0 && !any_car) break;
                    g_davmap_fallback = 1;
                }
                g_davmap_last = v220;
                {
                    bool any_driver = false;
                    const int32_t computers = v290 - people;
                    for (int32_t at = 0; at < computers; ++at) if (i32(driver_used + 4 * at) != 0) any_driver = true, i32(driver_used + 4 * at) = 0;
                    if (any_driver) continue;
                }
                v310 = 0;
                v311 = 0;
                if (v290 <= 0) {
                    v306 = -4;
                    v322 = i32(c);
                } else {
                    v306 = -4;
                    for (;;) {
                        v317 = v310 * 4;
                        ++v310;
                        v311 = i32(driver_used + v317) != 0 ? v311 + 1 : v311;
                        if (v310 >= v290) {
                            v322 = i32(c);
                            break;
                        }
                    }
                }
                call(f_00331E48, 0x12B610, 0x3F07A8 /* "davmap: Couldn't find best ranked. %d of %d drivers used, be" */, v322, v311, v292, v310, 0x3F0000 /* "driver: Everything is okay.  Verify completed in %2.1f secon" */);
                call(f_00331E48, 0x12B620, 0x3F07F0 /* "davmap: %d of %d generics added" */, v220, open);
                call(f_00331E48, 0x12B628, 0x3F0810 /* "davmap: Drivers at Eve:" */);
                call(f_0012C480, 0x12B630, c);
                v307 = eve_drivers;
L12B63C:
                v345 = call(f_0012A560, 0x12B648, i32(v307 + v306));
                v350 = call(f_0012A508, 0x12B654, i32(v345 + 0x4C));
                v359 = 0;
                const int32_t suits = call(f_0012BEB8, 0x12B664, v350, info);
                if (g_davmap_fallback != 0 || suits != 0) {
                    v360 = i32(c + 0x444);
                    v361 = 0;
                    if (v360 > 0) {
                        v363 = v359 * 4;
                        for (;;) {
                            const int32_t car = i32(c + v363 + 0x448);
                            const bool any_will_do = g_davmap_fallback != 0 && i32(car_used + v363) == 0 && eod_davmap_human_special(static_cast<uint32_t>(car)) == 0;
                            if (car != i32(v350 + 4) && !any_will_do) {
                                ++v359;
                            } else {
                                v368 = car_used + v363;
                                v361 = 1;
                                if (i32(v368) == 0) {
                                    v370 = specials;
                                    i32(v368) = v361;
                                    v375 = grid + (v220 + v370) * 4;
                                    ++v220;
                                    i32(v375 + 4) = i32(v345 + 4);
                                    i32(v375 + 0x448) = i32(v350 + 4);
                                    v360 = i32(c + 0x444);
                                }
                                ++v359;
                            }
                            v379 = open;
                            if (v359 >= v360) {
                                v287 = v220 < v379;
                                break;
                            }
                            v363 = v359 * 4;
                            if (v361 != 0) {
                                v287 = v220 < open;
                                break;
                            }
                        }
                    }
                }
                i32(driver_used + v306) = 1;
                if (v287 == 0) break;
            }
        }
        v385 = 0;
        if (people > 0) {
            first_seat = v220 + specials;
            grid_cars = grid + 0x448;
            grid_drivers = grid + 4;
            for (;;) {
                v395 = people;
                v396 = first_person + v385;
                place = (first_seat + v385) * 4;
                v402 = call(f_0012A2D8, 0x12B774, modulo(v396, v395));
                i32(grid_drivers + place) = i32(v402 + 4);
                v410 = call(f_00129F88, 0x12B790, modulo(v396, v395));
                v413 = contest;
                if (v410 != 0) {
                    call(f_00129F50, 0x12B7A0, modulo(v396, v395));
                    v413 = contest;
                }
                v419 = call(f_0012C398, 0x12B7AC, v413, cars);
                v422 = contest;
                if (v419 != 0) {
                    special = call(f_0012C2F0, 0x12B7C0, v422, frame.sp + 0xCC8, frame.sp + 0xCCC);
                    v435 = v385 + 1;
                    if (call(f_0012C048, 0x12B7D8, i32(frame.sp + 0xCC8), i32(frame.sp + 0xCCC), cars, v385) == 0) goto L12B88C;
                    v437 = call(f_0012A280, 0x12B7E8, modulo(v396, v395));
                    v445 = 0;
                    if (call(f_003A72D8, 0x12B7F4, v437 + 8, special) != 0) {
                        v447 = 0;
                        if (i32(c + 0x444) > 0) {
                            v435 = v385 + 1;
                            v450 = v445 * 4;
                            for (;;) {
                                v451 = car_used + v450;
                                v454 = call(f_0012A460, 0x12B828, i32(c + v450 + 0x448));
                                if (i32(v451) != 0) {
                                    v470 = i32(c + 0x444);
                                } else if (call(f_003A72D8, 0x12B844, special, v454 + 8) != 0) {
                                    v470 = i32(c + 0x444);
                                } else {
                                    v465 = i32(v454 + 4);
                                    i32(v451) = 1;
                                    call(f_00128DC0, 0x12B860, modulo(v396, v395), v465);
                                    v447 = 1;
                                    v470 = i32(c + 0x444);
                                }
                                ++v445;
                                v472 = modulo(v396, v395);
                                if (v445 >= v470) goto L12B890;
                                v450 = v445 * 4;
                                if (v447 != 0) goto L12B890;
                            }
                        }
                    }
                }
                v435 = v385 + 1;
L12B88C:
                v472 = modulo(v396, v395);
L12B890:
                v385 = v435;
                v473 = call(f_0012A280, 0x12B898, v472);
                v481 = v385 < people;
                i32(grid_cars + place) = i32(v473 + 4);
                if (v481 == 0) break;
            }
        }
        v482 = cars;
        v483 = grid;
        i32(v483 + 0x444) = v482;
        i32(v483) = v482;
        v17 = i32(event + 8) & 0x8000;
        if (v17 != 0) {
            call(f_00331E48, 0x12B8E4, 0x3F0828 /* "davmap: inverting the field for chain racing!" */);
            v491 = grid;
            v492 = i32(v491);
            v17 = (v492 + (int32_t)((uint32_t)v492 >> 0x1F)) >> 1;
            v495 = 0;
            if (v17 > 0) {
                grid_cars = v491 + 0x448;
                grid_drivers = v491 + 4;
                v498 = grid_drivers;
                for (;;) {
                    v501 = v495 * 4;
                    v503 = v498 + v501;
                    v504 = (v492 - v495) * 4 - 4;
                    v506 = v498 + v504;
                    v507 = grid_cars + v501;
                    v508 = i32(v506);
                    ++v495;
                    v509 = grid_cars;
                    i32(v506) = i32(v503);
                    i32(v503) = v508;
                    v510 = v509 + v504;
                    v511 = i32(v510);
                    i32(v510) = i32(v507);
                    i32(v507) = v511;
                    v492 = i32(grid);
                    v17 = v495 < (v492 + (int32_t)((uint32_t)v492 >> 0x1F)) >> 1;
                    v498 = grid_drivers;
                    if (v17 == 0) break;
                }
            }
        }
    }
    return ret(v17);
}
DECOMP_PORT_INSIDE(0012AEF0, 0)

static void decomp_0012B9B8(void) {
    Frame frame(0x650);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v69;
    int32_t v74;
    int32_t i;
    int32_t v15;
    int32_t v87;
    int32_t v26;
    int32_t v91;
    int32_t v34;
    int32_t v35;
    int32_t v99;
    int32_t v38;
    int32_t v43;
    int32_t v109;
    int32_t v110;
    int32_t v111;
    int32_t v114;
    i = 0;
    i32(frame.sp + 0x5A0) = b;
    v15 = 0;
L12BAF0:
    for (;;) {
        if (v15 >= call(f_0012A550, 0x12BAF8)) {
            v26 = ~d != 0;
            if (v26 < c) {
                for (;;) {
                    if (i <= 0) break;
                    // More cars than kinds of car: once each was used, all may be used again.
                    int32_t used = 0;
                    while (used < i && i32(frame.sp + used * 4) != 0) ++used;
                    if (used == i) for (used = 0; used < i; ++used) i32(frame.sp + used * 4) = 0;
                    v34 = call(f_0012F4F0, 0x12BB24, 1, i);
                    v35 = v34 * 4;
                    v38 = v26 * 4;
                    if (i32(frame.sp + v35) == 0) {
                        ++v26;
                        v43 = frame.sp + v35 + 0x2D0;
                    } else {
                        ++v26;
                        for (;;) {
                            v34 = v34 + 1 >= i ? 0 : v34 + 1;
                            v35 = v34 * 4;
                            if (i32(frame.sp + v35) == 0) {
                                v43 = frame.sp + v35 + 0x2D0;
                                break;
                            }
                        }
                    }
                    i32(v38 + self) = i32(v43);
                    i32(frame.sp + v35) = 1;
                    if (v26 >= c) break;
                }
            }
            return ret(call(f_003A6130, 0x12BBA8, self, c, 4, 0x12C110));
        }
        v69 = call(f_0012A608, 0x12BA10, v15);
        v74 = call(f_00128AF0, 0x12BA1C, i32(v69 + 4));
        if (call(f_0012BEB8, 0x12BA2C, v74, i32(frame.sp + 0x5A0)) == 0) {
            ++v15;
        } else {
            if (call(f_0012C0B0, 0x12BA3C, i32(v69 + 4)) != 0) {
                ++v15;
            } else {
                v87 = i32(v74 + 4);
                v91 = 0;
                if (call(f_002DE250, 0x12BA4C) == 0) {
                    ++v15;
                    for (;;) {
                        if (v91 >= call(f_0012A270, 0x12BABC)) break;
                        v114 = call(f_0012A280, 0x12BAA8, v91);
                        ++v91;
                        if (v87 == i32(v114 + 4)) goto L12BAF0;
                    }
                } else {
                    ++v15;
                    for (;;) {
                        if (v91 >= call(f_002E1BB0, 0x12BA7C)) break;
                        v99 = call(f_002E4280, 0x12BA68, v91);
                        ++v91;
                        if (i32(v99 + 4) == v87) goto L12BAF0;
                    }
                }
                v109 = i32(v69 + 4);
                v110 = i * 4;
                if (v109 != d) {
                    v111 = frame.sp + v110;
                    ++i;
                    i32(v111 + 0x2D0) = v109;
                    i32(v111) = 0;
                }
            }
        }
    }
}
DECOMP_PORT(0012B9B8, kDiffNoResult)

static void decomp_0012BBD8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v70;
    int32_t v71;
    int32_t v74;
    int32_t v84;
    int32_t j;
    int32_t v86;
    int32_t v87;
    int32_t v88;
    int32_t i;
    int32_t v30;
    int32_t v31;
    int32_t v32;
    int32_t v94;
    int32_t v95;
    int32_t v96;
    int32_t v98;
    int32_t v37;
    int32_t v38;
    int32_t v99;
    int32_t v103;
    int32_t v122;
    int32_t v42;
    int32_t k;
    int32_t v107;
    int32_t v45;
    int32_t v46;
    int32_t v108;
    int32_t v109;
    int32_t v110;
    int32_t v54;
    int32_t v58;
    i32(frame.sp) = self + 0x448;
    i32(self + 4) = i32(b + 4);
    i32(self + 0x448) = i32(b + 0x448);
    i32(self + 8) = i32(b + 8);
    i32(self + 0x44C) = i32(b + 0x44C);
    i32(self + 0xC) = i32(b + 0xC);
    i32(self + 0x450) = i32(b + 0x450);
    i32(self + 0x10) = i32(b + 0x10);
    i32(self + 0x454) = i32(b + 0x454);
    i32(self + 0x14) = i32(b + 0x14);
    i32(self + 0x458) = i32(b + 0x458);
    i = 0;
    v30 = self + 0x45C;
    v31 = self + 0x18;
    v32 = b + 0x18;
    for (;;) {
        if (i < call(f_002E41E0, 0x12BCB0)) {
            i32(v31) = i32(v32);
            v122 = call(f_002E41F0, 0x12BC8C, i);
            i32(v30) = i32(v122 + 4);
            v30 += 4;
            v31 += 4;
            v32 += 4;
            ++i;
        } else {
            v37 = 0;
            v38 = call(f_002E03C8, 0x12BCC4);
            v42 = call(f_0012A2D8, 0x12BCCC, v38);
            v45 = i32(v42 + 4);
            v46 = call(f_002E41E0, 0x12BCD4);
            for (;;) {
                v54 = v37;
                if (v37 >= call(f_002E1BB0, 0x12BE44)) {
                    v58 = v46 + call(f_002E1BB0, 0x12BE58) + 5;
                    i32(self + 0x444) = v58;
                    i32(self) = v58;
                    return ret(v58);
                }
                v70 = v46 + v37 + 5;
                v71 = call(f_002E4280, 0x12BCE8, v54);
                v74 = v70 * 4;
                i32(i32(frame.sp) + v74) = i32(v71 + 4);
                if (v37 != call(f_002E2EC8, 0x12BD00)) {
                    j = 0;
                    v86 = i32(b + v74 + 4);
                    v87 = 0;
                    if (v46 + 5 <= 0) {
                        v84 = v37 + 1;
                    } else {
                        v84 = v37 + 1;
                        v88 = j * 4;
                        for (;;) {
                            ++j;
                            v87 = i32(self + v88 + 4) == v86 ? 1 : v87;
                            if (j >= v46 + 5) break;
                            v88 = j * 4;
                            if (v87 != 0) break;
                        }
                    }
                    if (v86 == v45) {
                        v95 = i32(b);
                    } else {
                        v94 = self + v74 + 4;
                        if (v87 == 0) goto L12BE34;
                        v95 = i32(b);
                    }
                    v96 = 0;
                    v98 = v46 + 5;
                    if (v46 + 5 < v95) {
                        v99 = v95;
                        v103 = v98 * 4;
                        for (;;) {
                            k = 0;
                            if (i32(b + v103 + 4) == v45) {
                                ++v98;
                            } else {
                                v107 = 0;
                                if (v70 <= 0) {
                                    v108 = v98 + 1;
                                } else {
                                    v108 = v98 + 1;
                                    v109 = k * 4;
                                    v110 = b + v103 + 4;
                                    for (;;) {
                                        ++k;
                                        v107 = i32(self + v109 + 4) == i32(v110) ? 1 : v107;
                                        if (k >= v70) break;
                                        v109 = k * 4;
                                        if (v107 != 0) break;
                                    }
                                }
                                v98 = v108;
                                if (v107 == 0) {
                                    v96 = 1;
                                    v86 = i32(b + v103 + 4);
                                }
                            }
                            v94 = self + v74 + 4;
                            if (v98 >= v99) goto L12BE34;
                            v103 = v98 * 4;
                            if (v96 != 0) break;
                        }
                    }
                    v94 = self + v74 + 4;
L12BE34:
                    i32(v94) = v86;
                } else {
                    v84 = v37 + 1;
                    i32(self + v74 + 4) = v45;
                }
                v37 = v84;
            }
        }
    }
}
DECOMP_PORT(0012BBD8, kDiffNoResult)

static void decomp_0012BE98(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x12BEAC, 0x439B10));
}
DECOMP_PORT(0012BE98, 0)

static void decomp_0012BEB8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v64;
    int32_t v65;
    int32_t v69;
    int32_t v72;
    int32_t v13;
    int32_t v83;
    int32_t v20;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v31;
    int32_t v34;
    int32_t v37;
    int32_t v40;
    int32_t v43;
    int32_t v47;
    int32_t v50;
    int32_t v53;
    int32_t v54;
    int32_t v57;
    int32_t v60;
    int32_t v61;
    v13 = i32(b + 0x7C);
    if (call(f_002DE250, 0x12BEE8) != 0) {
        v72 = i32(b + 0x74);
    } else {
        if (call(f_002CBCC8, 0x12BEF8) != 0) {
            v72 = i32(b + 0x74);
        } else {
            v20 = call(f_0012A270, 0x12BF08);
            v24 = 4;
            if (v20 > 0) {
                v25 = 0;
                if (v20 > 0) {
                    v26 = v20 & 3;
                    if (v26 == 0) {
L12BF78:
                        for (;;) {
                            v47 = call(f_0012A280, 0x12BF80, v25);
                            v50 = i32(v47 + 0x40);
                            v53 = v50 < v24 ? v50 : v24;
                            v54 = call(f_0012A280, 0x12BF94, v25 + 1);
                            v57 = i32(v54 + 0x40);
                            v60 = v57 < v53 ? v57 : v53;
                            v61 = call(f_0012A280, 0x12BFA8, v25 + 2);
                            v64 = i32(v61 + 0x40);
                            v65 = v25 + 3;
                            v25 += 4;
                            v24 = v64 < v60 ? v64 : v60;
                            v43 = call(f_0012A280, 0x12BFC0, v65);
                            break;
                        }
                    } else {
                        if (v26 >= 2) {
                            if (v26 >= 3) {
                                v25 = 1;
                                v31 = call(f_0012A280, 0x12BF40, 0);
                                v34 = i32(v31 + 0x40);
                                v24 = v34 < 4 ? v34 : v24;
                            }
                            v37 = call(f_0012A280, 0x12BF54, v25);
                            ++v25;
                            v40 = i32(v37 + 0x40);
                            v24 = v40 < v24 ? v40 : v24;
                        }
                        v43 = call(f_0012A280, 0x12BF6C, v25);
                        ++v25;
                    }
                    v69 = i32(v43 + 0x40);
                    v24 = v69 < v24 ? v69 : v24;
                    if (v25 < v20) goto L12BF78;
                }
                v72 = v24;
                if (v72 != 3) goto L12BFE8;
            }
            v72 = i32(b + 0x74);
        }
    }
L12BFE8:
    if (v13 == 0) {
        v83 = 0;
        if (i32(self + 0x40) == v72) v83 = 1;
    } else {
        v83 = 1;
        if (call_at(i32(i32(v13) + 0xC), 0x12C000, v13, self + 8) == 0) v83 = 0;
    }
    return ret(v83);
}
DECOMP_PORT_INSIDE(0012BEB8, 0)

static void decomp_0012C048(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v7;
    if (self == 0) {
        v7 = 0;
        if (b != 0 && d == 0) {
            v7 = 1;
            if (call(f_0012A270, 0x12C08C) < c) v7 = 0;
        }
    } else {
        v7 = 1;
        if (d != 0 && b == 0) v7 = 0;
    }
    return ret(v7);
}
DECOMP_PORT(0012C048, 0)

static void decomp_0012C0B0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t i = 0;
    for (;;) {
        if (i >= call(f_0012A270, 0x12C0EC)) {
            v13 = 0;
            break;
        }
        v13 = 1;
        if (call(f_0012A220, 0x12C0D8, self, i) != 0) break;
        ++i;
    }
    return ret(v13);
}
DECOMP_PORT(0012C0B0, 0)

static void decomp_0012C110(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = i32(b);
    int32_t v9 = call(f_0012A560, 0x12C12C, i32(self));
    int32_t v14 = call(f_0012A560, 0x12C138, v6);
    return ret(i32(v9 + 0x48) - i32(v14 + 0x48));
}
DECOMP_PORT(0012C110, 0)

static void decomp_0012C1C0(void) {
    Frame frame(0x10);
    int32_t v7 = 1;
    if (call(f_002DE250, 0x12C1D0) != 0) v7 = call(f_002E1BB0, 0x12C1E0);
    return ret(v7);
}
DECOMP_PORT(0012C1C0, 0)

static void decomp_0012C1F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v10 = 0;
    if (call(f_002DE250, 0x12C210) == 0) {
        for (;;) {
            v16 = 0;
            if (v10 >= call(f_0012A270, 0x12C274)) return ret(v16);
            int32_t v29 = call(f_0012A280, 0x12C260, v10);
            ++v10;
            if (self == i32(v29 + 4)) break;
        }
    } else {
        for (;;) {
            v16 = 0;
            if (v10 >= call(f_002E1BB0, 0x12C23C)) return ret(v16);
            int32_t v19 = call(f_002E4280, 0x12C228, v10);
            ++v10;
            if (i32(v19 + 4) == self) break;
        }
    }
    v16 = 1;
    return ret(v16);
}
DECOMP_PORT(0012C1F8, 0)

static void decomp_0012C298(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    if (call(f_002DE250, 0x12C2B4) == 0) {
        v17 = call(f_0012A280, 0x12C2DC, self);
    } else {
        int32_t v13 = call(f_002E4280, 0x12C2C4, b);
        v17 = call(f_0012A460, 0x12C2CC, i32(v13 + 4));
    }
    return ret(v17);
}
DECOMP_PORT(0012C298, 0)

static void decomp_0012C2F0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v32;
    int32_t v12 = call(f_00125388, 0x12C314, self);
    int32_t v17 = call(f_0012C580, 0x12C320, frame.sp, i32(v12 + 8));
    int32_t v21 = i32(frame.sp);
    if (v17 == 0) {
        int32_t v37 = call(f_001252C0, 0x12C36C, self);
        call(f_00331DF0, 0x12C37C, 0x3F08E0 /* "davmap: contest %s (%d) has no special chassis" */, v37, self);
        v32 = 0;
    } else {
        int32_t v28 = v21 * 0x14 + 0x3CBEE8;
        v32 = i32(v28 + 0x10);
        i32(b) = i32(v28 + 8);
        i32(c) = i32(v28 + 0xC);
    }
    return ret(v32);
}
DECOMP_PORT(0012C2F0, 0)

static void decomp_0012C398(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v30;
    int32_t v7 = call(f_00125388, 0x12C3AC, self);
    int32_t v12 = call(f_0012C580, 0x12C3B8, frame.sp, i32(v7 + 8));
    int32_t v15 = i32(frame.sp);
    if (v12 == 0) {
        v30 = 0;
    } else {
        int32_t v22 = v15 * 0x14 + 0x3CBEE8;
        int32_t v25 = i32(v22 + 8);
        if (i32(v22 + 4) == 0) {
            if (v25 == 0) {
                v30 = 1;
            } else {
                v30 = i32(v22 + 0xC) != 0 ? 2 : 1;
            }
        } else if (v25 != 0) {
            v30 = b;
        } else {
            v30 = b - call(f_0012A270, 0x12C3F0);
        }
    }
    return ret(v30);
}
DECOMP_PORT(0012C398, 0)

static void decomp_0012C430(void) {
    const int32_t self = arg(0);
    int32_t v1 = 0x3CBEE8;
    if (self != i32(0x3CBEE8)) {
        v1 += 0x14;
        if (self != i32(0x3CBEFC)) {
            v1 = 0x3CBF10;
            if (self != i32(0x3CBF10)) {
                v1 = 0x3CBF24;
                if (self != i32(0x3CBF24)) return ret(0);
            }
        }
    }
    return ret(i32(v1 + 8));
}
DECOMP_PORT(0012C430, 0)

static void decomp_0012C480(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t i = 0;
    call(f_00331E48, 0x12C4BC, 0x3F0880 /* "davmap: map has %d drivers and %d vehicles" */, i32(self), i32(self + 0x444));
    if (i32(self) > 0) {
        int32_t v22 = i * 4;
        for (;;) {
            int32_t v24 = self + v22 + 4;
            int32_t v26 = call(f_0012A560, 0x12C4E0, i32(v24));
            call(f_00331E48, 0x12C4F4, 0x3F08B0, i, i32(v24), v26 + 8);
            ++i;
            v22 = i * 4;
            if (i >= i32(self)) break;
        }
    }
    int32_t v38 = i32(self + 0x444);
    int32_t j = 0;
    if (v38 > 0) {
        int32_t v42 = j * 4;
        for (;;) {
            int32_t v44 = self + v42 + 0x448;
            int32_t v46 = call(f_0012A460, 0x12C530, i32(v44));
            call(f_00331E48, 0x12C544, 0x3F08C8, j, i32(v44), v46 + 8);
            ++j;
            v38 = j < i32(self + 0x444);
            v42 = j * 4;
            if (v38 == 0) break;
        }
    }
    return ret(v38);
}
DECOMP_PORT(0012C480, kDiffNoResult)

static void decomp_0012C580(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(0x3CBEE8) == b) {
        i32(self) = 0;
        return ret(1);
    }
    int32_t v7 = 1;
    if (i32(0x3CBEFC) != b) {
        v7 = 2;
        if (i32(0x3CBF10) != b) {
            v7 = 3;
            if (i32(0x3CBF24) != b) return ret(0);
        }
    }
    i32(self) = v7;
    return ret(1);
}
DECOMP_PORT(0012C580, 0)

static void decomp_0012C5D8(void) {
    Frame frame(0xA0);
    int32_t v54;
    int32_t i = 0;
    i32(0x3CBF38) = 1;
    i32(0x3CBF3C) = call(f_00134DD0, 0x12C628, 0x3F0920 /* "car_stats.val" */);
    i32(0x3CBF40) = 0;
    for (;;) {
        int32_t v26 = i32(0x3CBF3C);
        int32_t v27 = i;
        ++i;
        int32_t v31 = call_at(i32(i32(v26) + 0xC), 0x12C6A8, v26, v27);
        if (v31 != 0) {
            int32_t v146 = call_at(i32(i32(v31) + 8), 0x12C658, v31);
            if (call(f_003A72D8, 0x12C664, v146, 0x3F0930 /* "carstats" */) == 0) {
                int32_t v159 = call_at(i32(i32(v31) + 0xC), 0x12C680, v31, 0x3F0940 /* "chassis" */);
                int32_t v163 = i32(0x3CBF40);
                if (v159 != 0) i32(0x3CBF40) = v163 + 1;
            }
        } else {
            int32_t v39 = 0;
            int32_t j = 0;
            i32(0x439B20) = call(f_0012E7D0, 0x12C6D4, i32(0x3CBF40) * 0x14, 0x3F0948 /* "car_stats" */);
            int32_t k = 1;
            for (;;) {
                int32_t v48 = i32(0x3CBF3C);
                int32_t v49 = j;
                ++j;
                v54 = call_at(i32(i32(v48) + 0xC), 0x12C7E8, v48, v49);
                if (v54 == 0) return ret(v54);
                int32_t v73 = call_at(i32(i32(v54) + 8), 0x12C6F0, v54);
                if (call(f_003A72D8, 0x12C6FC, v73, 0x3F0930 /* "carstats" */) == 0) {
                    int32_t v93 = v39 * 0x14;
                    if (call_at(i32(i32(v54) + 0xC), 0x12C718, v54, 0x3F0940 /* "chassis" */) != 0) {
                        v39 = k;
                        ++k;
                        int32_t v99 = i32(0x439B20) + v93;
                        i32(v99) = call_at(i32(i32(v54) + 0x14), 0x12C748, v54, 0x3F0940 /* "chassis" */, v93);
                        i32(v99 + 4) = call_at(i32(i32(v54) + 0x20), 0x12C768, v54, 0x3F0958 /* "speed" */, 0);
                        i32(v99 + 8) = call_at(i32(i32(v54) + 0x20), 0x12C788, v54, setup_fix(0x3F0960 /* "handling" */), 0);
                        i32(v99 + 0xC) = call_at(i32(i32(v54) + 0x20), 0x12C7A8, v54, setup_fix(0x3F0970 /* "durability" */), 0);
                        i32(v99 + 0x10) = call_at(i32(i32(v54) + 0x30), 0x12C7C8, v54, setup_fix(0x3F0980 /* "is_demo_car" */), 0);
                    }
                }
            }
        }
    }
}
DECOMP_PORT(0012C5D8, kDiffNoResult)

static void decomp_0012C828(void) {
    Frame frame(0x20);
    int32_t v6 = i32(0x439B20);
    i32(0x3CBF38) = 0;
    if (v6 != 0) call(f_0012DC38, 0x12C850, v6);
    i32(0x439B20) = 0;
    i32(0x3CBF40) = 0;
    return tail(frame, f_00134D60, i32(0x3CBF3C));
}
DECOMP_PORT(0012C828, kDiffNoResult)

static void decomp_0012C878(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x12C88C, 0x439B18));
}
DECOMP_PORT(0012C878, 0)

// CarStatsLookup
static void decomp_0012C898(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v26;
    int32_t i = 0;
    if (i32(0x3CBF40) > 0) {
        for (;;) {
            v18 = i * 0x14;
            if (call(f_003A72D8, 0x12C8E8, i32(v18 + i32(0x439B20)), self) == 0) {
                v26 = i32(0x439B20) + v18;
                return ret(v26);
            }
            ++i;
            if (i >= i32(0x3CBF40)) break;
        }
    }
    call(f_00331DF0, 0x12C91C, setup_fix(0x3F0990 /* "CarStatsLookup: no such car as %s, AFAIK" */), self);
    v26 = 0;
    return ret(v26);
}
DECOMP_PORT_INSIDE(0012C898, 0)

// PointsRosterLoad
static void decomp_0012C940(void) {
    Frame frame(0x70);
    int32_t v11 = 0;
    i32(0x3CC14C) = call(f_00134DD0, 0x12C970, setup_fix(0x3F09C0 /* "common.res/unlock.val" */));
    for (;;) {
        int32_t v17 = i32(0x3CC14C);
        int32_t v22 = call_at(i32(i32(v17) + 0xC), 0x12C998, v17, v11);
        if (v22 == 0) return ret(call(f_0012CF00, 0x12CA70, 0x3CBF48, 0x12CF18));
        int32_t v31 = call_at(i32(i32(v22) + 8), 0x12C9B4, v22);
        if (call(f_003A7648, 0x12C9C4, v31, setup_fix(0x3F09D8 /* "schedule" */)) != 0) {
            ++v11;
        } else {
            int32_t v46 = call_at(i32(i32(v22) + 0x14), 0x12C9E4, v22, 0x3F09E8 /* "type" */);
            int32_t v49 = i32(v22);
            i32(frame.sp) = v46;
            int32_t v55 = call_at(i32(v49 + 0x14), 0x12CA00, v22, 0x3F09F0 /* "name" */);
            int32_t v58 = i32(v22);
            i32(frame.sp + 4) = v55;
            int32_t v64 = call_at(i32(v58 + 0x1C), 0x12CA1C, v22, 0x3F09F8 /* "points" */);
            int32_t v67 = i32(0x3CBF48);
            i32(frame.sp + 8) = v64;
            i32(frame.sp + 0xC) = 0;
            if (v67 < 0x20) {
                int32_t v71 = v67 * 0x10 + 0x3CBF48;
                uint64_t v74 = u64(frame.sp + 8);
                u64(v71 + 4) = u64(frame.sp);
                u64(v71 + 0xC) = v74;
                i32(0x3CBF48) = v67 + 1;
            }
            ++v11;
        }
    }
}
DECOMP_PORT(0012C940, kDiffNoResult)

static void decomp_0012CA90(void) {
    Frame frame(0x10);
    call(f_00119290, 0x12CAA4, 0x439B28);
    i32(0x3CBF48) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(0012CA90, 0)

// PointsRosterUnlockAll
static void decomp_0012CAB8(void) {
    int32_t v3 = result();
    const int32_t self = arg(0);
    if (self >= 0) {
        v3 = self < i32(0x3CBF48);
        if (v3 != 0) {
            v3 = self * 0x10 + 0x3CBF48;
            i32(v3 + 0x10) = 1;
        }
    }
    return ret(v3);
}
DECOMP_PORT(0012CAB8, 0)

static void decomp_0012CAE8(void) {
    return ret(i32(0x3CBF48));
}
DECOMP_PORT(0012CAE8, 0)

static void decomp_0012CAF8(void) {
    const int32_t self = arg(0);
    if (self >= 0 && self < i32(0x3CBF48)) return ret(self * 0x10 + 0x3CBF4C);
    return ret(0);
}
DECOMP_PORT(0012CAF8, 0)

static void decomp_0012CB28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    int32_t i;
    int32_t v11;
    uint64_t v22;
    i = 0;
    if (i32(0x3CBF48) > 0) {
        v8 = i32(0x3CBF48);
        if (b >= i32(0x3CBF54)) {
            for (;;) {
                ++i;
                if (i >= v8) {
                    v11 = i * 0x10;
                    goto L12CBA4;
                }
                v11 = i * 0x10;
                v8 = i32(0x3CBF48);
                if (b < i32(v11 + 0x3CBF54)) {
                    if (i <= 0) break;
                    goto L12CBA4;
                }
            }
        }
        return ret(0);
    }
    v11 = 0;
L12CBA4:
    v22 = u64(v11 + 0x3CBF44);
    u64(self) = u64(v11 + 0x3CBF3C);
    u64(self + 8) = v22;
    return ret(1);
}
DECOMP_PORT(0012CB28, 0)

static void decomp_0012CBD0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t i = 0;
    if (i32(0x3CBF48) > 0) {
        int32_t v5 = 0x3CBF4C;
        for (;;) {
            int32_t v10 = i32(0x3CBF48);
            if (b < i32(v5 + 8)) {
                uint64_t v12 = u64(v5 + 8);
                u64(self) = u64(v5);
                u64(self + 8) = v12;
                return ret(1);
            }
            ++i;
            v5 += 0x10;
            if (i >= v10) break;
        }
    }
    return ret(0);
}
DECOMP_PORT(0012CBD0, 0)

// TrackPickerIsUnlocked
static void decomp_0012CC40(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v38;
    int32_t i = 0;
    if (i32(0x3CBF48) > 0) {
        int32_t v16 = 0x3CBF58;
        for (;;) {
            int32_t v19 = call(f_003A72D8, 0x12CC8C, self, i32(v16 - 8));
            int32_t v23 = i32(0x3CBF48);
            if (v19 == 0) {
                int32_t v26 = call(f_003A72D8, 0x12CCA0, 0x3F0A38 /* "track" */, i32(v16 - 0xC));
                v23 = i32(0x3CBF48);
                if (v26 == 0) {
                    int32_t v31 = call(f_0012D028, 0x12CCB0);
                    if (v31 < i32(v16 - 4)) {
                        v38 = 0;
                        if (i32(v16) == 0) return ret(v38);
                    }
                    v38 = 1;
                    return ret(v38);
                }
            }
            ++i;
            v16 += 0x10;
            if (i >= v23) break;
        }
    }
    v38 = 1;
    return ret(v38);
}
DECOMP_PORT(0012CC40, 0)

static void decomp_0012CD10(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v38;
    int32_t i = 0;
    if (i32(0x3CBF48) > 0) {
        int32_t v16 = 0x3CBF58;
        for (;;) {
            int32_t v19 = call(f_003A72D8, 0x12CD5C, self, i32(v16 - 8));
            int32_t v23 = i32(0x3CBF48);
            if (v19 == 0) {
                int32_t v26 = call(f_003A72D8, 0x12CD70, 0x3F0A30 /* "car" */, i32(v16 - 0xC));
                v23 = i32(0x3CBF48);
                if (v26 == 0) {
                    int32_t v31 = call(f_0012D028, 0x12CD80);
                    if (v31 < i32(v16 - 4)) {
                        v38 = 0;
                        if (i32(v16) == 0) return ret(v38);
                    }
                    v38 = 1;
                    return ret(v38);
                }
            }
            ++i;
            v16 += 0x10;
            if (i >= v23) break;
        }
    }
    v38 = 1;
    return ret(v38);
}
DECOMP_PORT(0012CD10, 0)

static void decomp_0012CDE0(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_00134D60, 0x12CDF8, i32(0x3CC14C));
    i32(0x3CC14C) = 0;
    return ret(v6);
}
DECOMP_PORT(0012CDE0, kDiffNoResult)

static void decomp_0012CE10(void) {
    Frame frame(0x20);
    return ret(call(f_0012C940, 0x12CE20));
}
DECOMP_PORT(0012CE10, kDiffNoResult)

static void decomp_0012CE30(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v38;
    int32_t i = 0;
    if (i32(0x3CBF48) > 0) {
        int32_t v16 = 0x3CBF58;
        for (;;) {
            int32_t v19 = call(f_003A72D8, 0x12CE7C, b, i32(v16 - 8));
            int32_t v23 = i32(0x3CBF48);
            if (v19 == 0) {
                int32_t v26 = call(f_003A72D8, 0x12CE90, self, i32(v16 - 0xC));
                v23 = i32(0x3CBF48);
                if (v26 == 0) {
                    int32_t v31 = call(f_0012D028, 0x12CEA0);
                    if (v31 < i32(v16 - 4)) {
                        v38 = 0;
                        if (i32(v16) == 0) return ret(v38);
                    }
                    v38 = 1;
                    return ret(v38);
                }
            }
            ++i;
            v16 += 0x10;
            if (i >= v23) break;
        }
    }
    v38 = 1;
    return ret(v38);
}
DECOMP_PORT(0012CE30, 0)

static void decomp_0012CF00(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_003A6130, self + 4, i32(self), 0x10, b);
}
DECOMP_PORT(0012CF00, kDiffNoResult)

static void decomp_0012CF18(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 8) - i32(b + 8));
}
DECOMP_PORT(0012CF18, 0)

static void decomp_0012CF28(void) {
    return ret(i32(0x3CC14C) != 0);
}
DECOMP_PORT(0012CF28, 0)

static void decomp_0012CF38(void) {
    Frame frame(0x10);
    return ret(call(f_0012D028, 0x12CF48));
}
DECOMP_PORT(0012CF38, 0)

static void decomp_0012CF58(void) {
    return tail(f_00338398, 0x52657030, 0, 0x3CC150, 0xC, 0);
}
DECOMP_PORT(0012CF58, kDiffNoResult)

static void decomp_0012CF78(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x12CF8C, 0x439B30));
}
DECOMP_PORT(0012CF78, 0)

// UnlockAllActionPrizes
static void decomp_0012CF98(void) {
    Frame frame(0x20);
    int32_t v4 = call(f_002E27E8, 0x12CFAC);
    int32_t v8 = call(f_002E27F0, 0x12CFB4);
    int32_t v14 = i32(0x3CC150);
    int32_t v15 = i32(0x3CC154);
    int32_t v20 = i32(0x3CC158);
    int32_t v26 = v14 * v4 + v15 * v8 + v20;
    int32_t v27 = 0xF423F < v26;
    if ((v27 == 0 ? v26 : 0xF423F) != 0xF423F) {
        v27 = v15 + 0x3E8;
        i32(0x3CC150) = v14 + 0x3E8;
        i32(0x3CC158) = v20 + 0x3E8;
        i32(0x3CC154) = v27;
    }
    return ret(v27);
}
DECOMP_PORT(0012CF98, kDiffNoResult)

static void decomp_0012D018(void) {
    return ret(0xF423F);
}
DECOMP_PORT(0012D018, 0)

static void decomp_0012D028(void) {
    Frame frame(0x20);
    int32_t v4 = call(f_002E27E8, 0x12D03C);
    int32_t v8 = call(f_002E27F0, 0x12D044);
    int32_t v28 = i32(0x3CC150) * v4 + i32(0x3CC154) * v8 + i32(0x3CC158);
    return ret(0xF423F >= v28 ? v28 : 0xF423F);
}
DECOMP_PORT(0012D028, 0)

static void decomp_0012D090(void) {
    return ret(i32(0x3CC158));
}
DECOMP_PORT(0012D090, 0)

static void decomp_0012D0A0(void) {
    return ret(i32(0x3CC154));
}
DECOMP_PORT(0012D0A0, 0)

static void decomp_0012D0B0(void) {
    return ret(i32(0x3CC150));
}
DECOMP_PORT(0012D0B0, 0)

static void decomp_0012D0C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v6 = i32(0x3CC150) + self;
    i32(0x3CC150) = v6;
    i32(0x3CC154) = i32(0x3CC154) + b;
    i32(0x3CC158) = i32(0x3CC158) + c;
    return ret(v6);
}
DECOMP_PORT(0012D0C0, kDiffNoResult)

static void decomp_0012D0F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012D0F0, kDiffNoResult)

static void decomp_0012D0F8(void) {
    const int32_t self = arg(0);
    int32_t v3 = 0;
    if (i32(0x439F70) != 0) {
        v3 = 4;
        if (i32(0x439F74) != 0) {
            v3 = 8;
            if (i32(0x439F78) != 0) {
                v3 = 0xC;
                if (i32(0x439F7C) != 0) return tail(f_00331DF0, 0x3F0A68 /* "prof: out of room for callbacks (%s)" */);
            }
        }
    }
    i32(v3 + 0x439F70) = self;
    return ret(v3 + 0x439F70);
}
DECOMP_PORT(0012D0F8, 0)

static void decomp_0012D150(void) {
    const int32_t self = arg(0);
    int32_t v3 = 0;
    if (i32(0x439F70) != self) {
        v3 = 4;
        if (i32(0x439F74) != self) {
            v3 = 8;
            if (i32(0x439F78) != self) {
                v3 = 0xC;
                if (i32(0x439F7C) != self) return tail(f_00331DF0, 0x3F0A90 /* "prof: can't remove callback %s" */);
            }
        }
    }
    i32(v3 + 0x439F70) = 0;
    return ret(v3 + 0x439F70);
}
DECOMP_PORT(0012D150, 0)

static void decomp_0012D1A8(void) {
    const int32_t self = arg(0);
    return tail(f_00337898, self);
}
DECOMP_PORT(0012D1A8, 0)

static void decomp_0012D3F8(void) {
    Frame frame(0x80);
    int32_t v93;
    int32_t v134;
    int32_t v139;
    int32_t v5 = 0xF;
    int32_t v7 = 0x439B40;
    for (;;) {
        int32_t v12 = i32(v7 + 0x38);
        int32_t v15 = v7 + 0x40;
        call(f_003A778C, 0x12D43C, frame.sp, v7);
        int32_t v19 = v7 + 0x80;
        int32_t v23 = v7 + 0xC0;
        call(f_003A5FD0, 0x12D454, v7, 0, 0x40);
        v5 -= 4;
        call(f_003A778C, 0x12D464, v7, frame.sp);
        i32(v7 + 0x38) = v12;
        v7 += 0x100;
        int32_t v34 = i32(v15 + 0x38);
        call(f_003A778C, 0x12D47C, frame.sp, v15);
        call(f_003A5FD0, 0x12D48C, v15, 0, 0x40);
        call(f_003A778C, 0x12D498, v15, frame.sp);
        i32(v15 + 0x38) = v34;
        int32_t v51 = i32(v19 + 0x38);
        call(f_003A778C, 0x12D4AC, frame.sp, v19);
        call(f_003A5FD0, 0x12D4BC, v19, 0, 0x40);
        call(f_003A778C, 0x12D4C8, v19, frame.sp);
        i32(v19 + 0x38) = v51;
        int32_t v68 = i32(v23 + 0x38);
        call(f_003A778C, 0x12D4DC, frame.sp, v23);
        call(f_003A5FD0, 0x12D4EC, v23, 0, 0x40);
        call(f_003A778C, 0x12D4F8, v23, frame.sp);
        i32(v23 + 0x38) = v68;
        if (v5 < 0) {
            int32_t v85 = 0x3CC178;
            u64(0x439F40) = 0;
            i32(0x439F58) = 0;
            i32(0x439F5C) = 0;
            u64(0x439F50) = 0;
            u64(0x439F60) = 0;
            int32_t v91 = i32(0x3CC178);
            for (;;) {
                if (v91 == 0) {
                    v93 = i32(v85 + 0x2C);
                } else {
                    i32(i32(v85 + 0x24)) = 0;
                    v93 = i32(v85 + 0x2C);
                }
                int32_t v94 = v85 + 0x2C;
                if (v93 != 0) i32(i32(v94 + 0x24)) = 0;
                int32_t v97 = v85 + 0x58;
                if (i32(v85 + 0x58) != 0) i32(i32(v97 + 0x24)) = 0;
                int32_t v100 = v85 + 0x84;
                if (i32(v85 + 0x84) != 0) i32(i32(v100 + 0x24)) = 0;
                int32_t v103 = v85 + 0xB0;
                if (i32(v85 + 0xB0) != 0) i32(i32(v103 + 0x24)) = 0;
                int32_t v106 = v85 + 0xDC;
                if (i32(v85 + 0xDC) != 0) i32(i32(v106 + 0x24)) = 0;
                int32_t v109 = v85 + 0x108;
                if (i32(v85 + 0x108) != 0) i32(i32(v109 + 0x24)) = 0;
                int32_t v112 = v85 + 0x134;
                if (i32(v85 + 0x134) != 0) i32(i32(v112 + 0x24)) = 0;
                v85 += 0x160;
                if (v85 >= 0x3CC438) {
                    i32(0x439F68) = call(f_00337718, 0x12D5EC);
                    int32_t v121 = i32(0x439F70);
                    if (v121 != 0) call_at(v121, 0x12D60C, 0);
                    int32_t v128 = i32(0x439F74);
                    if (v128 == 0) {
                        v134 = i32(0x439F78);
                    } else {
                        call_at(v128, 0x12D624, 0);
                        v134 = i32(0x439F78);
                    }
                    if (v134 == 0) {
                        v139 = i32(0x439F7C);
                    } else {
                        v134 = call_at(v134, 0x12D638, 0);
                        v139 = i32(0x439F7C);
                    }
                    if (v139 != 0) v134 = call_at(v139, 0x12D64C, 0);
                    return ret(v134);
                }
                v91 = i32(v85);
            }
        }
    }
}
DECOMP_PORT(0012D3F8, kDiffNoResult)

static void decomp_0012D670(void) {
    return tail(f_0012D3F8);
}
DECOMP_PORT(0012D670, kDiffNoResult)

static void decomp_0012D678(void) {
    return tail(f_0038F858);
}
DECOMP_PORT(0012D678, kDiffNoResult)

static void decomp_0012D680(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x12D694, 0x439B38));
}
DECOMP_PORT(0012D680, 0)

static void decomp_0012D6A0(void) {
    int32_t v1 = i32(0x439F58);
    i32(0x439F58) = v1 + 1;
    return ret(v1 + 1);
}
DECOMP_PORT(0012D6A0, kDiffNoResult)

static void decomp_0012D6B8(void) {
    int32_t v1 = i32(0x439F5C);
    i32(0x439F5C) = v1 + 1;
    return ret(v1 + 1);
}
DECOMP_PORT(0012D6B8, kDiffNoResult)

static void decomp_0012D720(void) {
    return ret(0);
}
DECOMP_PORT(0012D720, 0)

static void decomp_0012D728(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012D728, 0)

static void decomp_0012D730(void) {
    Frame frame(0x10);
    return ret(call(f_00337718, 0x12D740));
}
DECOMP_PORT(0012D730, kDiffNoResult)

static void decomp_0012D750(void) {
    return ret(0x12C);
}
DECOMP_PORT(0012D750, 0)

static void decomp_0012D758(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012D758, kDiffNoResult)

static void decomp_0012D760(void) {
    Frame frame(0x10);
    call(f_003A5FD0, 0x12D77C, 0x439B40, 0, 0x400);
    call(f_003A5FD0, 0x12D790, 0x439F70, 0, 0x10);
    call(f_0012D6D0, 0x12D798);
    call(f_0038F858, 0x12D7A0);
    u64(0x439F40) = 0;
    i32(0x439F58) = 0;
    i32(0x439F5C) = 0;
    return ret(1);
}
DECOMP_PORT(0012D760, kDiffNoResult)

static void decomp_0012D7C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v4 = i32(0x3CC164);
    i32(0x3CC164) = v4 + 1;
    if ((uint32_t)v4 >= (uint32_t)0x10) {
        call(f_00331DF0, 0x12D864, 0x3F0AD0 /* "prof: out of profs for %s" */, self);
    } else {
        int32_t v16 = v4 * 0x40 + 0x439B40;
        call(f_003A5FD0, 0x12D818, v16, 0, 0x40);
        call(f_003A7C70, 0x12D828, v16, self, 0xF);
        int32_t v30 = i8(0x3CC160);
        i32(v16 + 0x38) = 1;
        i32(v16 + 0x3C) = v30 == i8(v16) ? 0 : v30 != 0;
    }
    return ret(v4);
}
DECOMP_PORT(0012D7C8, 0)

static void decomp_0012D880(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x14) = b;
    i32(self + 0x10) = 0;
    u64(self + 8) = 0;
    return ret(self);
}
DECOMP_PORT(0012D880, 0)

static void decomp_0012D898(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v10 = call(f_00337820, 0x12D8B4, self, kKeep, kKeep, d);
    int32_t v14 = i32(self + 0x10);
    uint64_t v15 = u64(self + 8) + v10;
    u64(self + 8) = v15;
    i32(self + 0x10) = v14 + 1;
    if (v14 + 1 >= b) {
        int32_t v23 = call(f_003A0C58, 0x12D8E4, v15, v14 + 1);
        v10 = call(f_00331E48, 0x12D8F4, 0x3F0AB0 /* "hrprof: %7d usec avg for %s" */, v23, i32(self + 0x14));
        u64(self + 8) = 0;
        i32(self + 0x10) = 0;
    }
    return ret(v10);
}
DECOMP_PORT(0012D898, 0)

static void decomp_0012D910(void) {
    const int32_t self = arg(0);
    i32(self * 0x2C + 0x3CC178) = 0;
    return ret(0x3CC178);
}
DECOMP_PORT(0012D910, 0)

static void decomp_0012D930(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v27;
    int32_t v29;
    int32_t v30;
    int32_t v12 = 0x3CC178;
    int32_t v17 = 0;
    int32_t v20 = 0x3CC17C;
    for (;;) {
        if (i32(v12) == 0) {
            i32(v12) = 1;
            call(f_003A778C, 0x12D994, v20, self);
            f32(v20 + 0x24) = x0;
            v27 = v17;
            i32(b) = 0;
            i32(v20 + 0x20) = b;
            break;
        }
        v29 = v20 + 0x2C;
        v30 = v17 + 1;
        if (i32(v12 + 0x2C) != 0) {
            v29 = v20 + 0x58;
            v30 = v17 + 2;
            if (i32(v12 + 0x58) != 0) {
                v29 = v20 + 0x84;
                v30 = v17 + 3;
                if (i32(v12 + 0x84) != 0) {
                    v17 += 4;
                    v20 += 0xB0;
                    v12 += 0xB0;
                    if (v17 < 0x10) continue;
                    call(f_00331DF0, 0x12DA2C, 0x3F0A40 /* "prof: out of custom counters (%s)" */, self, self, x0);
                    v27 = -1;
                    break;
                }
                i32(v12 + 0x84) = 1;
            } else {
                i32(v12 + 0x58) = 1;
            }
        } else {
            i32(v12 + 0x2C) = 1;
        }
        call(f_003A778C, 0x12D9F4, v29, self);
        f32(v29 + 0x24) = x0;
        v27 = v30;
        i32(b) = 0;
        i32(v29 + 0x20) = b;
        break;
    }
    return ret(v27);
}
DECOMP_PORT(0012D930, 0)

static void decomp_0012DA58(void) {
    Frame frame(0x50);
    int32_t v8 = 0;
    int32_t v10 = 0x1900000;
    i32(0x3CC464) = call(f_00335CF0, 0x12DA84);
    for (;;) {
        int32_t v19 = call(f_0012E5E0, 0x12DAB4, 0x40, v10);
        if (v19 == 0) {
            int32_t v25 = call(f_0012E5E0, 0x12DAC8, 0x40, v8);
            call(f_0012DC58, 0x12DADC, 0x3CC438, v25, v8);
            i32(0x3CC46C) = v25;
            return ret(1);
        }
        v8 = v10;
        call(f_0012DC50, 0x12DAA0, v19);
        v10 = v8 + 0x40000;
    }
}
DECOMP_PORT(0012DA58, kDiffNoResult)

static void decomp_0012DB00(void) {
    Frame frame(0x20);
    call(f_00335CE8, 0x12DB20);
    call(f_0012E540, 0x12DB2C, 0x3CC438);
    return tail(frame, f_00335CE0);
}
DECOMP_PORT(0012DB00, 0)

static void decomp_0012DB48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012D678, 0x12DB5C);
    return tail(frame, f_0012E030, 0x3CC438, self);
}
DECOMP_PORT(0012DB48, 0)

// MemFree
static void decomp_0012DB78(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v5 = i32(0x3CC458);
    if (v5 != 0 && self == 0) return ret(v5);
    call(f_0012D678, 0x12DBA8);
    if (i32(0x3CC458) == 0 && i32(0x3CC460) != 0) call(f_00331DF0, 0x12DBCC, 0x3F0B88 /* "MemFree: Subsystem is disabled." */);
    call(f_00335CE8, 0x12DBE4);
    call(f_0012DF20, 0x12DBF4, 0x3CC438, self);
    return tail(frame, f_00335CE0);
}
DECOMP_PORT_INSIDE(0012DB78, 0)

static void decomp_0012DC28(void) {
    const int32_t self = arg(0);
    return tail(f_0012DB78, self);
}
DECOMP_PORT(0012DC28, kDiffNoResult)

static void decomp_0012DC30(void) {
    const int32_t self = arg(0);
    return tail(f_0012DB78, self);
}
DECOMP_PORT(0012DC30, 0)

static void decomp_0012DC38(void) {
    const int32_t self = arg(0);
    return tail(f_0012DB78, self);
}
DECOMP_PORT(0012DC38, 0)

static void decomp_0012DC40(void) {
    return tail(f_00331DF0, 0x3F0BC0 /* "Do not use free()" */);
}
DECOMP_PORT(0012DC40, 0)

static void decomp_0012DC50(void) {
    const int32_t self = arg(0);
    return tail(f_003A52C8, self);
}
DECOMP_PORT(0012DC50, kDiffNoResult)

static void decomp_0012DC58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + 4) = 0;
    i32(self + 8) = c;
    i32(self + 0x10) = 0;
    i32(self + 0xC) = b;
    if (b == 0) return tail(frame, f_00331DF0, 0x3F0C20 /* "Can't alloc %dK" */, (-1 < c ? c : c + 0x3FF) >> 0xA, c);
    call(f_00331E48, 0x12DCB4, 0x3F0BD8 /* "stack_base = 0x%x, stack_size = %d" */, b, c);
    int32_t v26 = i32(self + 0xC);
    call(f_00331E48, 0x12DCCC, 0x3F0C00 /* "stack range: 0x%x --> 0x%x" */, v26, v26 + i32(self + 8));
    i32(self + 0x1C) = 0;
    i32(self + 0x18) = 0x2000000;
    i32(self + 0x14) = 0;
    return ret(0x2000000);
}
DECOMP_PORT(0012DC58, 0)

static void decomp_0012DCF0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v9 = i32(self + 0x14);
    int32_t v11 = i32(self + 0x1C);
    call(f_00331E48, 0x12DD30, 0x3F0C30 /* "Max alloc: %dK  Highest address: 0x%x (%dK)" */, (-1 < v9 ? v9 : v9 + 0x3FF) >> 0xA, v11, (int32_t)((uint32_t)v11 >> 0xA));
    int32_t v20 = i32(self + 0x18);
    call(f_00331E48, 0x12DD54, 0x3F0C60 /* "Lowest address: 0x%x (%dK)  Range: %dK" */, v20, (int32_t)((uint32_t)v20 >> 0xA), (int32_t)((uint32_t)(i32(self + 0x1C) - v20) >> 0xA));
    int32_t v35 = i32(self + 8) - i32(self + 0x14);
    call(f_00331E48, 0x12DD7C, 0x3F0C88 /* "Unused: %dK" */, (-1 < v35 ? v35 : v35 + 0x3FF) >> 0xA);
    int32_t v43 = i32(self + 4);
    if (v43 == 0) {
        i32(self + 0xC) = 0;
    } else {
        call(f_0012DB48, 0x12DD90, 1);
        v43 = call(f_00331DF0, 0x12DDA0, 0x3F0C98 /* "mem: Memory not freed: stack_top != 0 (%d)" */, i32(self + 4));
        i32(self + 0xC) = 0;
    }
    return ret(v43);
}
DECOMP_PORT(0012DCF0, 0)

// MemAlloc
static void decomp_0012DDB8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10 = (b + 0x3F) & -64;
    int32_t v16 = i32(self + 4);
    if (v16 + v10 + 0x40 >= i32(self + 8)) {
        call(f_0012DB48, 0x12DE10, 1);
        call(f_00331DF0, 0x12DE24, 0x3F0CD8 /* "MemAlloc(%s, %d): exceeded stack" */, c, v10);
        v16 = i32(self + 4);
    }
    int32_t v38 = i32(self + 0xC) + v16;
    call(f_003A5FD0, 0x12DE48, v38, 0, 0x40);
    call(f_003A778C, 0x12DE54, v38 + 4, c);
    int32_t v49 = i32(self + 0x10);
    i32(v38 + 0x24) = 1;
    i32(v38 + 0x30) = v49;
    i32(v38 + 0x2C) = b;
    i32(v38 + 0x28) = v10;
    i32(v38) = 0x53544B41;
    i32(v38 + 0x3C) = 0x53544B41;
    i32(self + 0x10) = v38;
    call(f_003A5FD0, 0x12DE8C, v38 + 0x40, 0xE3, v10);
    int32_t v61 = i32(self + 4) + v10 + 0x40;
    i32(self + 4) = v61;
    if (v61 < i32(self + 8)) i32(v38 + ((i32(v38 + 0x2C) + 3) & -4) + 0x40) = 0x53544B41;
    int32_t v68 = i32(self + 0x14);
    int32_t v69 = v10 + v38 + 0x40;
    int32_t v70 = i32(self + 4);
    i32(self + 0x14) = v68 >= v70 ? v68 : v70;
    if ((uint32_t)v69 >= (uint32_t)i32(self + 0x1C)) i32(self + 0x1C) = v69;
    if ((uint32_t)(v38 + 0x40) < (uint32_t)i32(self + 0x18)) i32(self + 0x18) = v38 + 0x40;
    return ret(v38 + 0x40);
}
DECOMP_PORT_INSIDE(0012DDB8, 0)

static void decomp_0012DF20(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v46;
    if (i32(b - 0x40) != 0x53544B41) call(f_00331DF0, 0x12DF64, 0x3F0D00 /* "MemFree: bad cookie at %x" */, b - 0x40);
    if (i32(b + ((i32(b - 0x14) + 3) & -4)) != 0x53544B41) call(f_00331DF0, 0x12DF90, 0x3F0D20 /* "MemFree: overrun: footer cookie corruption in %s" */, b - 0x3C);
    int32_t v33 = i32(b - 4);
    if (v33 != 0x53544B41) call(f_00331DF0, 0x12DFA8, 0x3F0D58 /* "MemFree: underrun: header cookie corruption in %s (0x%x)" */, b - 0x3C, v33);
    int32_t v40 = i32(b - 0x1C);
    if (v40 != 0) {
        v46 = i32(self + 0x10);
    } else {
        v40 = call(f_00331DF0, 0x12DFC4, 0x3F0D98 /* "MemFree: %s not in use" */, b - 0x3C);
        v46 = i32(self + 0x10);
    }
    i32(b - 0x1C) = 0;
    for (;;) {
        if (v46 == 0) {
            i32(self + 4) = 0;
            break;
        }
        v40 = i32(v46 + 0x24);
        int32_t v47 = v46;
        if (v40 != 0) {
            if (v46 == 0) {
                i32(self + 4) = 0;
                break;
            }
            v40 = v46 - i32(self + 0xC) + i32(v46 + 0x28) + 0x40;
            i32(self + 4) = v40;
            break;
        }
        v40 = i32(v47 + 0x30);
        i32(self + 0x10) = v40;
        i32(v47 + 0x30) = 0;
        v46 = i32(self + 0x10);
    }
    return ret(v40);
}
DECOMP_PORT(0012DF20, 0)
