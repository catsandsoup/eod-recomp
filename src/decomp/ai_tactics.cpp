// Race AI: who a driver goes after and how. The Director, grudges (VengeanceTG), chase chains and the tactics
// Spinner, RearEnder, Checker and Blocker.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_00125388(void), f_0012DC30(void), f_0012E870(void), f_0012F3C8(void), f_0012F4F0(void), f_0012FBC0(void);
void f_0012FBE0(void), f_0012FC58(void), f_0012FCF0(void), f_001385F8(void), f_00138E90(void), f_0013A080(void), f_0013CC70(void);
void f_0013CD00(void), f_0013CEC8(void), f_00148E68(void), f_0015DA10(void), f_00165CE8(void), f_00167FF0(void), f_001680E0(void);
void f_00168398(void), f_001684D0(void), f_00168560(void), f_001685F0(void), f_00168680(void), f_00168710(void), f_001687A0(void);
void f_00168830(void), f_001688C0(void), f_00168950(void), f_00168BE8(void), f_00168BF0(void), f_00168BF8(void), f_00168C00(void);
void f_00168C08(void), f_00168C10(void), f_00168DF8(void), f_00169768(void), f_00169868(void), f_00169920(void), f_001699B0(void);
void f_00169C10(void), f_00169D10(void), f_00169D70(void), f_00169E00(void), f_00169FD0(void), f_0016A070(void), f_0016A0A8(void);
void f_0016A100(void), f_0016A160(void), f_0016A280(void), f_0016A2E0(void), f_0016A400(void), f_0016A460(void), f_0016A580(void);
void f_0016A5E0(void), f_0016A6B8(void), f_0016A718(void), f_0016A890(void), f_0016A8F0(void), f_0016A9C8(void), f_0016AA28(void);
void f_0016B340(void), f_0016B430(void), f_0016B468(void), f_0016B958(void), f_0016B9B0(void), f_0016BD38(void), f_0016BEB0(void);
void f_0016C038(void), f_0016C0B0(void), f_0016C2B8(void), f_0016C310(void), f_0016C370(void), f_0016C3D0(void), f_0016C568(void);
void f_0016C608(void), f_0016C7C8(void), f_0016C900(void), f_0016C9C8(void), f_0016CA20(void), f_0016CA40(void), f_0016CB10(void);
void f_0016CE58(void), f_0016DCC0(void), f_0016DD38(void), f_0016E1C8(void), f_0016E280(void), f_0016E2D8(void), f_0016E2E0(void);
void f_0016E3B8(void), f_0016E408(void), f_0016E520(void), f_0016E568(void), f_0016E598(void), f_0016EF48(void), f_0016EF50(void);
void f_001714B0(void), f_00172360(void), f_00176768(void), f_00179920(void), f_00179A08(void), f_001984E8(void), f_00198B30(void);
void f_001BBED0(void), f_001BBEE8(void), f_001DBFF8(void), f_002112E8(void), f_002A0F88(void), f_002A10C0(void), f_002E2D28(void);
void f_0039C750(void), f_003A7068(void);
}

using namespace decomp_lang;

static void decomp_00167FF0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r1 = f32(c + 4);
    Num r5 = f32(d + 4);
    int32_t v6 = 0;
    Num r8 = f32(self + 4);
    Num r10 = r5 - r1;
    Num r11 = f32(c);
    Num r12 = f32(d);
    Num r13 = r8 - r1;
    Num r14 = f32(self);
    Num r16 = f32(b + 4);
    Num r17 = r11 - r12;
    Num r18 = f32(b);
    Num r19 = r14 - r11;
    Num r20 = r16 - r1;
    Num r23 = r18 - r11;
    f32(frame.sp) = r10;
    f32(frame.sp + 4) = r17;
    f32(frame.sp + 0x10) = r19;
    f32(frame.sp + 0x14) = r13;
    f32(frame.sp + 0x20) = r23;
    f32(frame.sp + 0x24) = r20;
    if (!(0.0f < (r10 * r19 + r17 * r13) * (r10 * r23 + r17 * r20))) {
        int32_t v32 = 1;
        Num r33 = r12 - r14;
        Num r34 = r16 - r8;
        Num r35 = r14 - r18;
        Num r36 = r5 - r8;
        f32(frame.sp + 0x20) = r33;
        Num r37 = r11 - r14;
        Num r40 = r1 - r8;
        f32(frame.sp) = r34;
        f32(frame.sp + 4) = r35;
        f32(frame.sp + 0x10) = r37;
        f32(frame.sp + 0x14) = r40;
        f32(frame.sp + 0x24) = r36;
        if (!(0.0f < (r34 * r37 + r35 * r40) * (r34 * r33 + r35 * r36))) v32 = 0;
        v6 = v32 ^ 1;
    }
    return ret(v6);
}
DECOMP_PORT(00167FF0, 0)

static void decomp_001680E0(void) {
    Frame frame(0x40);
    if (i32(0x3CD9F8) == 0) {
        int32_t v13 = call(f_0012E870, 0x168118, 0x24, 0x3F7898 /* "TargetBlender::pool" */);
        i32(0x3CD9F4) = call(f_0012FCF0, 0x16812C, v13, 0x3F7898 /* "TargetBlender::pool" */, 0xC8, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x168140, i32(0x3CD9F4));
    int32_t v28 = i32(0x3CD9F8);
    if (v24 != 0) i32(0x3CD9F8) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3CD9F4), v24);
}
DECOMP_PORT(001680E0, kDiffNoResult)

static void decomp_00168170(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00168170, 0)

static void decomp_00168178(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    Num r66;
    Num r67;
    Num r71;
    Num r80;
    int32_t v21;
    int32_t v24;
    uint64_t v88;
    int32_t v89;
    int32_t v31;
    Num r32;
    int32_t v97;
    int32_t v34;
    uint64_t v39;
    int32_t v105;
    int32_t v49;
    int32_t v111;
    int32_t v115;
    v21 = i32(self + 8);
    if (v21 != 0) {
        r32 = f32(b);
        v34 = i32(self + 4);
        f32(frame.sp) = r32;
        f32(frame.sp + 0x10) = r32;
        u64(frame.sp + 0x14) = u64(c);
        v39 = u64(frame.sp + 0x14);
        u64(frame.sp + 4) = v39;
        i32(frame.sp + 0x30) = 0;
        call_at(i32(i32(v21) + 0xC), 0x168238, v21, frame.sp, frame.sp + 4, d, v34, frame.sp + 0x30, v39);
        v49 = i32(self + 0xC);
        call_at(i32(i32(v49) + 0xC), 0x16825C, v49, frame.sp + 0x10, frame.sp + 0x14, d, e, f);
        r66 = f32(frame.sp + 4);
        r67 = f32(frame.sp + 8);
        r71 = f32(frame.sp);
        r80 = max(0.0f, min((f32(kRaceClock) - f32(self + 0x14)) / f32(self + 0x10), 1.0f));
        f32(frame.sp + 0x20) = r66 + (f32(frame.sp + 0x14) - r66) * r80;
        f32(frame.sp + 0x24) = r67 + (f32(frame.sp + 0x18) - r67) * r80;
        f32(b) = r71 + (f32(frame.sp + 0x10) - r71) * r80;
        v88 = u64(frame.sp + 0x20);
        u64(c) = v88;
        if (!(1.0f <= r80)) {
            v31 = i32(self + 8);
        } else {
            v89 = i32(self + 8);
            if (v89 != 0) {
                if (call_at(i32(i32(v89) + 0x14), 0x168308, v89, kKeep, kKeep, kKeep, kKeep, kKeep, v88) == 0) {
                    i32(self + 8) = 0;
                    goto L168330;
                }
                v97 = i32(self + 8);
                if (v97 == 0) {
                    i32(self + 8) = 0;
                    goto L168330;
                }
                call_at(i32(i32(v97) + 8), 0x16832C, v97, 3);
            }
            i32(self + 8) = 0;
L168330:
            v31 = i32(self + 8);
        }
    } else {
        v24 = i32(self + 0xC);
        call_at(i32(i32(v24) + 0xC), 0x1681D4, v24, b, c, d, e, f);
        v31 = i32(self + 8);
    }
    v105 = v31;
    if (v31 != 0) v31 = call_at(i32(i32(v31) + 0x18), 0x16834C, v105);
    v111 = i32(self + 0xC);
    i32(self + 8) = v31;
    v115 = call_at(i32(i32(v111) + 0x18), 0x168364, v111);
    i32(self + 0xC) = v115;
    return ret(v115);
}
DECOMP_PORT(00168178, 0)

static void decomp_00168398(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v34;
    int32_t v38;
    int32_t v41;
    int32_t v47;
    int32_t v52;
    int32_t v53;
    int32_t v23;
    int32_t v58;
    int32_t v61;
    i32(frame.sp) = self;
    if (self != 0) {
        if (i32(0x3CD9F8) == 0) {
            v23 = call(f_0012E870, 0x1683F0, 0x24, 0x3F7898 /* "TargetBlender::pool" */);
            i32(0x3CD9F4) = call(f_0012FCF0, 0x168404, v23, 0x3F7898 /* "TargetBlender::pool" */, 0xC8, 0x18);
        }
        v34 = call(f_0012FBE0, 0x168410, i32(0x3CD9F4));
        v38 = i32(0x3CD9F8);
        if (v34 != 0) i32(0x3CD9F8) = v38 + 1;
        v41 = i32(0x3CD9F4);
        i32(v34) = 0x3F7CA8;
        call(f_0012FC58, 0x16843C, v41, 0);
        v47 = i32(frame.sp);
        i32(v34 + 4) = b;
        f32(v34 + 0x10) = x0;
        i32(v34 + 0xC) = c;
        i32(v34 + 8) = v47;
        v52 = v34;
        f32(v34 + 0x14) = call_f(f_0016B468, 0x168458);
        if (v52 != 0) return ret(v52);
        v53 = i32(frame.sp);
        if (v53 != 0) {
            v58 = call_at(i32(i32(v53) + 0x14), 0x168480, v53);
            v61 = i32(frame.sp);
            if (v58 != 0) {
                if (v61 == 0) {
                    i32(frame.sp) = 0;
                    goto L1684A4;
                }
                call_at(i32(i32(v61) + 8), 0x1684A0, v61, 3);
            }
        }
        i32(frame.sp) = 0;
    }
L1684A4:
    v52 = c;
    return ret(v52);
}
DECOMP_PORT(00168398, 0)

static void decomp_001684D0(void) {
    Frame frame(0x40);
    if (i32(0x3CD9F0) == 0) {
        int32_t v13 = call(f_0012E870, 0x168508, 0x24, 0x3F7988 /* "SideTG::pool" */);
        i32(0x3CD9EC) = call(f_0012FCF0, 0x16851C, v13, 0x3F7988 /* "SideTG::pool" */, 0x3C, 0xC);
    }
    int32_t v24 = call(f_0012FBE0, 0x168530, i32(0x3CD9EC));
    int32_t v28 = i32(0x3CD9F0);
    if (v24 != 0) i32(0x3CD9F0) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3CD9EC), v24);
}
DECOMP_PORT(001684D0, kDiffNoResult)

static void decomp_00168560(void) {
    Frame frame(0x40);
    if (i32(0x3CD9E8) == 0) {
        int32_t v13 = call(f_0012E870, 0x168598, 0x24, 0x3F79A8 /* "Positioner::pool" */);
        i32(0x3CD9E4) = call(f_0012FCF0, 0x1685AC, v13, 0x3F79A8 /* "Positioner::pool" */, 0x50, 0x1C);
    }
    int32_t v24 = call(f_0012FBE0, 0x1685C0, i32(0x3CD9E4));
    int32_t v28 = i32(0x3CD9E8);
    if (v24 != 0) i32(0x3CD9E8) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3CD9E4), v24);
}
DECOMP_PORT(00168560, kDiffNoResult)

static void decomp_001685F0(void) {
    Frame frame(0x40);
    if (i32(0x3CD9DC) == 0) {
        int32_t v13 = call(f_0012E870, 0x168628, 0x24, 0x3F79F0 /* "Blocker::pool" */);
        i32(0x3CD9D8) = call(f_0012FCF0, 0x16863C, v13, 0x3F79F0 /* "Blocker::pool" */, 0x28, 0x24);
    }
    int32_t v24 = call(f_0012FBE0, 0x168650, i32(0x3CD9D8));
    int32_t v28 = i32(0x3CD9DC);
    if (v24 != 0) i32(0x3CD9DC) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3CD9D8), v24);
}
DECOMP_PORT(001685F0, kDiffNoResult)

static void decomp_00168680(void) {
    Frame frame(0x40);
    if (i32(0x3CD9D4) == 0) {
        int32_t v13 = call(f_0012E870, 0x1686B8, 0x24, 0x3F7A08 /* "Rammer::pool" */);
        i32(0x3CD9D0) = call(f_0012FCF0, 0x1686CC, v13, 0x3F7A08 /* "Rammer::pool" */, 0x50, 0x10);
    }
    int32_t v24 = call(f_0012FBE0, 0x1686E0, i32(0x3CD9D0));
    int32_t v28 = i32(0x3CD9D4);
    if (v24 != 0) i32(0x3CD9D4) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3CD9D0), v24);
}
DECOMP_PORT(00168680, kDiffNoResult)

static void decomp_00168710(void) {
    Frame frame(0x40);
    if (i32(0x3CD9CC) == 0) {
        int32_t v13 = call(f_0012E870, 0x168748, 0x24, 0x3F7A30 /* "Checker::pool" */);
        i32(0x3CD9C8) = call(f_0012FCF0, 0x16875C, v13, 0x3F7A30 /* "Checker::pool" */, 0x100, 0x40);
    }
    int32_t v24 = call(f_0012FBE0, 0x168770, i32(0x3CD9C8));
    int32_t v28 = i32(0x3CD9CC);
    if (v24 != 0) i32(0x3CD9CC) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3CD9C8), v24);
}
DECOMP_PORT(00168710, kDiffNoResult)

static void decomp_001687A0(void) {
    Frame frame(0x40);
    if (i32(0x3CD9C4) == 0) {
        int32_t v13 = call(f_0012E870, 0x1687D8, 0x24, 0x3F7A60 /* "RearEnder::pool" */);
        i32(0x3CD9C0) = call(f_0012FCF0, 0x1687EC, v13, 0x3F7A60 /* "RearEnder::pool" */, 0x28, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x168800, i32(0x3CD9C0));
    int32_t v28 = i32(0x3CD9C4);
    if (v24 != 0) i32(0x3CD9C4) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3CD9C0), v24);
}
DECOMP_PORT(001687A0, kDiffNoResult)

static void decomp_00168830(void) {
    Frame frame(0x40);
    if (i32(0x3CD9BC) == 0) {
        int32_t v13 = call(f_0012E870, 0x168868, 0x24, 0x3F7A88 /* "Spinner::pool" */);
        i32(0x3CD9B8) = call(f_0012FCF0, 0x16887C, v13, 0x3F7A88 /* "Spinner::pool" */, 0x28, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x168890, i32(0x3CD9B8));
    int32_t v28 = i32(0x3CD9BC);
    if (v24 != 0) i32(0x3CD9BC) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3CD9B8), v24);
}
DECOMP_PORT(00168830, kDiffNoResult)

static void decomp_001688C0(void) {
    Frame frame(0x40);
    if (i32(0x3CD964) == 0) {
        int32_t v13 = call(f_0012E870, 0x1688F8, 0x24, 0x3F7AD8 /* "ParkerTG::pool" */);
        i32(0x3CD960) = call(f_0012FCF0, 0x16890C, v13, 0x3F7AD8 /* "ParkerTG::pool" */, 0x14, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x168920, i32(0x3CD960));
    int32_t v28 = i32(0x3CD964);
    if (v24 != 0) i32(0x3CD964) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3CD960), v24);
}
DECOMP_PORT(001688C0, kDiffNoResult)

static void decomp_00168950(void) {
    Frame frame(0x40);
    if (i32(0x3CD954) == 0) {
        int32_t v13 = call(f_0012E870, 0x168988, 0x24, 0x3F7B08 /* "MotiveTG::pool" */);
        i32(0x3CD950) = call(f_0012FCF0, 0x16899C, v13, 0x3F7B08 /* "MotiveTG::pool" */, 0x14, 0x2D0);
    }
    int32_t v24 = call(f_0012FBE0, 0x1689B0, i32(0x3CD950));
    int32_t v28 = i32(0x3CD954);
    if (v24 != 0) i32(0x3CD954) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3CD950), v24);
}
DECOMP_PORT(00168950, kDiffNoResult)

static void decomp_001689E0(void) {
    Frame frame(0x70);
    int32_t v136;
    int32_t v12;
    int32_t v45;
    int32_t v48;
    int32_t v53;
    int32_t v81;
    v12 = call(f_0012E870, 0x168A10, 0x40C, 0x3F7B38 /* "NoRulesSubtaskMgr" */);
    i32(v12) = 0x3F7B50;
    call(f_001680E0, 0x168A24);
    call(f_00168560, 0x168A2C);
    call(f_00168710, 0x168A34);
    call(f_001685F0, 0x168A3C);
    call(f_00168680, 0x168A44);
    call(f_001687A0, 0x168A4C);
    call(f_00168830, 0x168A54);
    call(f_001684D0, 0x168A5C);
    call(f_00168950, 0x168A64);
    v45 = call(f_00176768, 0x168A6C);
    v48 = i32(v45 + 0x14);
    if ((v48 & 0x20000) == 0) {
        if (v48 != 0x9002223) {
            if ((v48 & 0x400000 /* "rdtrdmg.sfx" */) == 0) {
                if (v48 != 0x42119) {
                    i32(0x3CD958) = 0;
                    goto L168AEC;
                }
                v53 = call(f_00172360, 0x168ADC);
            } else {
                v53 = call(f_001714B0, 0x168AC0);
            }
        } else {
            v53 = call(f_00165CE8, 0x168AA4);
        }
    } else {
        v53 = call(f_001DBFF8, 0x168A88);
    }
    i32(0x3CD958) = v53;
L168AEC:
    call(f_001688C0, 0x168AF4);
    i32(0x3CD95C) = 0;
    v81 = call(f_0012E870, 0x168B10, 0x90, 0x3F7B18 /* "Director" */);
    call(f_0016A0A8, 0x168B20, v81);
    call(f_0016A0A8, 0x168B28, v81 + 0x48);
    call(f_0016A070, 0x168B3C, v81, 0x16A1F0, 6);
    call(f_0016A070, 0x168B50, v81, 0x16A370, 0xA);
    call(f_0016A070, 0x168B68, v81, 0x16A4F0, 0xA);
    call(f_0016A070, 0x168B7C, v81 + 0x48, 0x16A7A8, 2);
    call(f_0016A070, 0x168B90, v81 + 0x48, 0x16A7F8, 0xA);
    call(f_0016A070, 0x168BA0, v81 + 0x48, 0x16A4F0, 0xF);
    i32(0x3CD9FC) = v81;
    v136 = call(f_001385F8, 0x168BA8);
    call(f_00168DF8, 0x168BB4, v12 + 8, v136);
    i32(0x3CD94C) = v12;
    return ret(v12);
}
DECOMP_PORT(001689E0, 0)

static void decomp_00168BE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0016B9B0, self, b);
}
DECOMP_PORT(00168BE8, 0)

static void decomp_00168BF0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0016B9B0, self, b);
}
DECOMP_PORT(00168BF0, 0)

static void decomp_00168BF8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0016B9B0, self, b);
}
DECOMP_PORT(00168BF8, 0)

static void decomp_00168C00(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0016B9B0, self, b);
}
DECOMP_PORT(00168C00, 0)

static void decomp_00168C08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0016B9B0, self, b);
}
DECOMP_PORT(00168C08, 0)

static void decomp_00168C10(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0016B9B0, self, b);
}
DECOMP_PORT(00168C10, 0)

static void decomp_00168C18(void) {
    Frame frame(0x10);
    call(f_00168BE8, 0x168C30, 0x3CD948, 2);
    call(f_00168BF0, 0x168C40, 0x3CD940, 2);
    call(f_00168BF8, 0x168C50, 0x3CD938, 2);
    call(f_00168C00, 0x168C60, 0x3CD930, 2);
    call(f_00168C08, 0x168C70, 0x3CD928, 2);
    return tail(frame, f_00168C10, 0x3CD920, 2);
}
DECOMP_PORT(00168C18, 0)

static void decomp_00168C88(void) {
    Frame frame(0x90);
    call(f_00119290, 0x168CBC, 0x4470D0);
    Num r18 = f32(0x3F0FF4);
    i32(0x4470B4) = 0x7F000000;
    i32(0x4470CC) = (int32_t)0xFFFF0000u;
    i32(0x4470A8) = (int32_t)0xFFFF0000u;
    i32(0x4470BC) = 0x7B;
    i32(0x3CD948) = 0x3F7B88;
    i32(0x4470B8) = 0;
    f32(0x4470B0) = r18;
    f32(0x4470AC) = r18;
    i32(0x3CD920) = 0x3F7C78;
    i32(0x3CD928) = 0x3F7C48;
    i32(0x3CD930) = 0x3F7C18;
    i32(0x3CD938) = 0x3F7BE8;
    i32(0x3CD940) = 0x3F7BB8;
    i32(0x4470C8) = 0;
    i32(0x4470C0) = 0;
    i32(0x4470C4) = 0;
    return ret_f(r18, 0x4470B8);
}
DECOMP_PORT(00168C88, kDiffFloatRet)

static void decomp_00168DA0(void) {
    Frame frame(0x20);
    int32_t v5 = i32(0x3CD94C);
    if (v5 != 0) {
        int32_t v8 = call(f_002112E8, 0x168DC4, -1);
        int32_t v15 = i32(v8 * 8 + i32(0x3CD94C) + 0xC);
        v5 = call_at(i32(i32(v15) + 0x28), 0x168DE8, v15, 0xC8, 0xC8);
    }
    return ret(v5);
}
DECOMP_PORT(00168DA0, 0)

static void decomp_00168DF8(void) {
    Frame frame(0x40);
    int32_t v29 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7;
    int32_t v10;
    int32_t v11;
    int32_t v18;
    int32_t v23;
    int32_t v24;
    v7 = 0;
    i32(self + 0x400) = b;
    if (b > 0) {
        v10 = self;
        v11 = b & 3;
        if (b > 0) {
            if (v11 == 0) {
                v24 = v10;
                goto L168E8C;
            }
            if (v11 < 2) {
                v23 = v10;
                goto L168E70;
            }
            if (v11 < 3) {
                v18 = v10;
            } else {
                call(f_00169868, 0x168E50, self, 0);
                v10 += 8;
                v7 = 1;
                v18 = v10;
            }
            call(f_00169868, 0x168E64, v18, v7);
            v10 += 8;
            ++v7;
        }
        v23 = v10;
L168E70:
        call(f_00169868, 0x168E78, v23, v7);
        ++v7;
        v29 = v7 < b;
        v10 += 8;
        if (v29 == 0) return ret(v29);
L168E88:
        for (;;) {
            v24 = v10;
            break;
        }
L168E8C:
        call(f_00169868, 0x168E94, v24, v7);
        call(f_00169868, 0x168EA0, v10 + 8, v7 + 1);
        call(f_00169868, 0x168EAC, v10 + 0x10, v7 + 2);
        call(f_00169868, 0x168EB8, v10 + 0x18, v7 + 3);
        v7 += 4;
        v29 = v7 < b;
        v10 += 0x20;
        if (v29 != 0) goto L168E88;
    }
    return ret(v29);
}
DECOMP_PORT(00168DF8, kDiffNoResult)

static void decomp_00168EE0(void) {
    Frame frame(0x60);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v13 = i32(0x3CD958);
    if (v13 != 0) call_at(i32(i32(v13) + 0x1C), 0x168F28, v13, b, c, d, e);
    int32_t v24 = 0x3D0000;
    int32_t v25 = i32(0x3CD9E0);
    if (v25 != 0) {
        v24 = i32(v25 + 4);
        for (;;) {
            int32_t v27 = v25;
            if (v24 != b) {
                if (v24 != c) {
                    v25 = i32(v25);
                } else {
                    v24 = call_at(i32(i32(v25 + 8) + 0xC), 0x168F8C, v25, b, d, e);
                    v25 = i32(v25);
                }
            } else {
                v24 = call_at(i32(i32(v25 + 8) + 0xC), 0x168F60, v27, c, d, e);
                v25 = i32(v25);
            }
            if (v25 == 0) break;
            v24 = i32(v25 + 4);
        }
    }
    return ret(v24);
}
DECOMP_PORT(00168EE0, 0)

static void decomp_00168FB8(void) {
    Frame frame(0x10);
    int32_t v8;
    int32_t v3 = i32(0x3CD958);
    if (v3 == 0) {
        v8 = 0;
    } else {
        v8 = call_at(i32(i32(v3) + 0x30), 0x168FDC, v3);
    }
    return ret(v8);
}
DECOMP_PORT(00168FB8, 0)

static void decomp_00168FF8(void) {
    Frame frame(0x10);
    int32_t v8;
    int32_t v3 = i32(0x3CD958);
    if (v3 == 0) {
        v8 = 0;
    } else {
        v8 = call_at(i32(i32(v3) + 0x2C), 0x16901C, v3);
    }
    return ret(v8);
}
DECOMP_PORT(00168FF8, 0)

static void decomp_00169038(void) {
    Frame frame(0x10);
    int32_t v8;
    int32_t v3 = i32(0x3CD958);
    if (v3 == 0) {
        v8 = 0;
    } else {
        v8 = call_at(i32(i32(v3) + 0x20), 0x16905C, v3);
    }
    return ret(v8);
}
DECOMP_PORT(00169038, 0)

static void decomp_00169078(void) {
    Frame frame(0x10);
    int32_t v8;
    int32_t v3 = i32(0x3CD958);
    if (v3 == 0) {
        v8 = 1;
    } else {
        v8 = call_at(i32(i32(v3) + 0x14), 0x16909C, v3);
    }
    return ret(v8);
}
DECOMP_PORT(00169078, 0)

static void decomp_001690B8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(0x3CD958);
    int32_t v7 = i32(self + 0x408);
    int32_t v8 = i32(self + 4) + 1;
    i32(self + 4) = modulo(v8, v7);
    if (v4 != 0) v8 = call_at(i32(i32(v4) + 0x24), 0x1690F4, v4, v7, v4);
    return ret(v8);
}
DECOMP_PORT(001690B8, 0)

static void decomp_00169100(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v135;
    int32_t v8;
    int32_t v136;
    int32_t v11;
    int32_t v140;
    int32_t v147;
    int32_t v27;
    int32_t v28;
    int32_t v32;
    int32_t v33;
    Num r160;
    int32_t v162;
    int32_t v37;
    int32_t v40;
    int32_t v168;
    int32_t v47;
    int32_t v53;
    int32_t v54;
    int32_t v183;
    int32_t v59;
    int32_t v187;
    int32_t v190;
    int32_t v67;
    int32_t v68;
    int32_t v71;
    int32_t v85;
    int32_t v93;
    int32_t v97;
    int32_t v111;
    int32_t v121;
    int32_t v126;
    int32_t v127;
    v8 = self + d * 8 + 8;
    v11 = b;
    v27 = i32(v8 + 4);
    v28 = i32(v8);
    v32 = i32(i32(v27 + 0xB0) * 4 + 0xA8200);
    v33 = 0;
    if (v32 != 0) {
        v37 = call_at(i32(i32(v32) + 0x64), 0x169180, v32, b, c, d * 8 + 8, e, f);
        v40 = i32(v27 + 0xB0);
        if (v37 != 0) v33 = 1;
        b = 1;
        v33 = ~i32(i32(v40 * 4 + 0xA8200) + 0x27C) != 0 ? 1 : v33;
    }
    v47 = i32(v27 + 0xC0);
    if (v47 == 1) {
        v121 = i32(v27 + 0x10);
        if (v33 == 0 && i32(v27 + 0x14) == 0) {
            if (v121 == 1) goto L1693D8;
            v126 = v27 + 0x6C;
            if (v121 == 1) goto L1693D8;
            v127 = i32(v27 + 0xC);
            if (v127 != 0) call_at(i32(i32(v127) + 0x1C), 0x16939C, v127, b);
            if (v126 == 0) {
                v136 = i32(v27 + 0xC);
                goto L1693BC;
            }
            v135 = i32(i32(v27 + 0x6C) + 0x1C);
        } else {
            if (v121 == 1) goto L1693D8;
            v126 = 0x3CD920;
            if (v121 == 1) goto L1693D8;
            v140 = i32(v27 + 0xC);
            if (v140 != 0) call_at(i32(i32(v140) + 0x1C), 0x16935C, v140, b);
            v147 = i32(0x3CD920);
            if (v126 == 0) goto L1693B8;
            v135 = i32(v147 + 0x1C);
        }
        call_at(v135, 0x1693B8, v126);
L1693B8:
        v136 = i32(v27 + 0xC);
L1693BC:
        i32(v27 + 0xC) = call(f_00168398, 0x1693D0, v136, i32(v27 + 8), v126, Num(2.0f));
        i32(v27 + 0x10) = v47;
L1693D8:
        r160 = f32(c);
        v162 = i32(f);
        u64(frame.sp) = u64(v11);
        v53 = v27 + 0xB4;
        f32(frame.sp + 0x10) = r160;
        i32(frame.sp + 0x14) = v162;
        v168 = call(f_00169C10, 0x169414, frame.sp, frame.sp + 0x10, v28, v27 + 0xBC, frame.sp + 0x14);
        i32(v53 + 4) = v168;
        if (v168 != 0) i32(v27 + 0xC0) = 3;
    } else {
        if (v47 >= 2) {
            v53 = v27 + 0xB4;
            if (v47 != 3) {
                v54 = i32(v27 + 0xC);
                goto L169430;
            }
            v93 = i32(v27 + 0x10);
            if (v93 == 3) {
                v53 = v27 + 0xB4;
            } else {
                v53 = v27 + 0xB4;
                if (v93 != 3) {
                    v97 = i32(v27 + 0xC);
                    if (v97 != 0) call_at(i32(i32(v97) + 0x1C), 0x1692B8, v97, b);
                    if (v53 == 0) {
                        v111 = i32(v27 + 0xC);
                    } else {
                        call_at(i32(i32(v27 + 0xB4) + 0x1C), 0x1692D0, v53);
                        v111 = i32(v27 + 0xC);
                    }
                    i32(v27 + 0xC) = call(f_00168398, 0x1692E8, v111, i32(v27 + 8), v53, Num(0.5f));
                    i32(v27 + 0x10) = v47;
                }
            }
            if (i32(v53 + 4) != 0) {
                v54 = i32(v27 + 0xC);
                goto L169430;
            }
            i32(v27 + 0xC0) = 1;
        } else {
            v53 = v27 + 0xB4;
            if (v47 != 0) {
                v54 = i32(v27 + 0xC);
                goto L169430;
            }
            if (i32(v27 + 0x10) != 0) {
                v59 = call(f_00169D70, 0x1691FC);
                v67 = call(f_00169E00, 0x169208, v59, v28);
                v68 = i32(v27 + 0xC0);
                if (v67 == 0) v67 = 0x3CD920;
                if (v68 == i32(v27 + 0x10)) {
                    v53 = v27 + 0xB4;
                    goto L16942C;
                }
                v71 = i32(v27 + 0xC);
                if (v71 != 0) call_at(i32(i32(v71) + 0x1C), 0x169248, v71);
                if (v67 == 0) {
                    v85 = i32(v27 + 0xC);
                } else {
                    call_at(i32(i32(v67) + 0x1C), 0x169260, v67);
                    v85 = i32(v27 + 0xC);
                }
                i32(v27 + 0xC) = call(f_00168398, 0x169278, v85, i32(v27 + 8), v67, Num(3.0f));
                i32(v27 + 0x10) = v68;
            }
            v53 = v27 + 0xB4;
        }
    }
L16942C:
    v54 = i32(v27 + 0xC);
L169430:
    call_at(i32(i32(v54) + 0xC), 0x169450, v54, c, v11, v28, i32(v27 + 8), f);
    v183 = i32(v27 + 0xC);
    v187 = call_at(i32(i32(v183) + 0x18), 0x169464, v183);
    v190 = i32(v53 + 8);
    i32(v27 + 0xC) = v187;
    i32(e) = v190;
    return ret(1);
}
DECOMP_PORT(00169100, 0)

static void decomp_001694A8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0xC), 0x1694C0, self));
}
DECOMP_PORT(001694A8, 0)

static void decomp_001694D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0016BD38, 0x1694F4, self + 8, u64(0x3F7B30));
    int32_t v12 = 0x3D0000;
    int32_t v14 = i32(0x3CD958);
    i32(0x3CD95C) = 0;
    if (v14 != 0) v12 = call_at(i32(i32(v14) + 0x28), 0x169518, v14);
    i32(self + 4) = 0;
    return ret(v12);
}
DECOMP_PORT(001694D0, 0)

static void decomp_00169530(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v17 = u64(0x3F7B28);
    i32(self) = 0x3F7B50;
    i32(0x3CD94C) = 0;
    call(f_0016BD38, 0x169584, self + 8, v17, 0x3F0000 /* "driver: Everything is okay.  Verify completed in %2.1f secon" */);
    call(f_0012DC30, 0x16958C, i32(0x3CD9FC));
    int32_t v27 = i32(0x3CD958);
    i32(0x3CD9FC) = 0;
    if (v27 != 0) call_at(i32(i32(v27) + 8), 0x1695A8, v27, 3);
    int32_t v37 = i32(0x3CD960);
    i32(0x3CD958) = 0;
    i32(0x3CD964) = 0;
    if (v37 != 0) call_at(i32(i32(v37 + 0x20) + 8), 0x1695D0, v37, 3);
    int32_t v47 = i32(0x3CD950);
    i32(0x3CD960) = 0;
    i32(0x3CD954) = 0;
    if (v47 != 0) call_at(i32(i32(v47 + 0x20) + 8), 0x1695F8, v47, 3);
    int32_t v57 = i32(0x3CD9F4);
    i32(0x3CD950) = 0;
    i32(0x3CD9F8) = 0;
    if (v57 != 0) call_at(i32(i32(v57 + 0x20) + 8), 0x169620, v57, 3);
    int32_t v67 = i32(0x3CD9E4);
    i32(0x3CD9F4) = 0;
    i32(0x3CD9E8) = 0;
    if (v67 != 0) call_at(i32(i32(v67 + 0x20) + 8), 0x169648, v67, 3);
    int32_t v77 = i32(0x3CD9C8);
    i32(0x3CD9E4) = 0;
    i32(0x3CD9CC) = 0;
    if (v77 != 0) call_at(i32(i32(v77 + 0x20) + 8), 0x169670, v77, 3);
    int32_t v87 = i32(0x3CD9D8);
    i32(0x3CD9C8) = 0;
    i32(0x3CD9DC) = 0;
    if (v87 != 0) call_at(i32(i32(v87 + 0x20) + 8), 0x169698, v87, 3);
    int32_t v97 = i32(0x3CD9D0);
    i32(0x3CD9D8) = 0;
    i32(0x3CD9D4) = 0;
    if (v97 != 0) call_at(i32(i32(v97 + 0x20) + 8), 0x1696C0, v97, 3);
    int32_t v107 = i32(0x3CD9C0);
    i32(0x3CD9D0) = 0;
    i32(0x3CD9C4) = 0;
    if (v107 != 0) call_at(i32(i32(v107 + 0x20) + 8), 0x1696E8, v107, 3);
    int32_t v117 = i32(0x3CD9B8);
    i32(0x3CD9C0) = 0;
    i32(0x3CD9BC) = 0;
    if (v117 != 0) call_at(i32(i32(v117 + 0x20) + 8), 0x169710, v117, 3);
    int32_t v127 = i32(0x3CD9EC);
    i32(0x3CD9B8) = 0;
    i32(0x3CD9F0) = 0;
    if (v127 != 0) call_at(i32(i32(v127 + 0x20) + 8), 0x169738, v127, 3);
    i32(0x3CD9EC) = 0;
    return tail(frame, f_00148E68, self, b);
}
DECOMP_PORT(00169530, 0)

static void decomp_00169768(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v7;
    int32_t v15;
    int32_t v24;
    int32_t v27;
    v7 = i32(self + 4);
    if (v7 != 0) {
        if (call_at(i32(i32(v7) + 0x14), 0x169798, v7) == 0) {
            i32(self + 4) = 0;
            goto L1697C0;
        }
        v15 = i32(self + 4);
        if (v15 == 0) {
            i32(self + 4) = 0;
            goto L1697C0;
        }
        call_at(i32(i32(v15) + 8), 0x1697BC, v15, 3);
    }
    i32(self + 4) = 0;
L1697C0:
    v24 = i32(self);
    v27 = call(f_00169920, 0x1697D4);
    v32 = call(f_001699B0, 0x1697E0, v27, v24);
    i32(self + 4) = v32;
    return ret(v32);
}
DECOMP_PORT(00169768, 0)

static void decomp_001697F8(void) {
    Frame frame(0x30);
    int32_t v12 = result();
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 4);
    if (v7 != 0) {
        v12 = call_at(i32(i32(v7) + 0x14), 0x169828, v7);
        if (v12 == 0) {
            i32(self + 4) = 0;
            return ret(v12);
        }
        int32_t v15 = i32(self + 4);
        if (v15 == 0) {
            i32(self + 4) = 0;
            return ret(v12);
        }
        v12 = call_at(i32(i32(v15) + 8), 0x16984C, v15, 3);
    }
    i32(self + 4) = 0;
    return ret(v12);
}
DECOMP_PORT(001697F8, 0)

static void decomp_00169868(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = b;
    i32(self + 4) = 0;
    return tail(f_00169768, self);
}
DECOMP_PORT(00169868, kDiffNoResult)

static void decomp_00169878(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = i32(0x3CD950);
    i32(0x3CD954) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x1698A8, v6, 3);
    i32(0x3CD950) = 0;
    return ret(v2);
}
DECOMP_PORT(00169878, 0)

static void decomp_001698C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x1698DC, i32(0x3CD950), self);
    int32_t v13 = i32(0x3CD954) - 1;
    i32(0x3CD954) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3CD950);
        if (v14 == 0) {
            i32(0x3CD950) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x16990C, v14, 3);
            i32(0x3CD950) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(001698C0, 0)

static void decomp_00169920(void) {
    Frame frame(0x40);
    if (i32(0x3CD954) == 0) {
        int32_t v13 = call(f_0012E870, 0x169958, 0x24, 0x3F7B08 /* "MotiveTG::pool" */);
        i32(0x3CD950) = call(f_0012FCF0, 0x16996C, v13, 0x3F7B08 /* "MotiveTG::pool" */, 0x14, 0x2D0);
    }
    int32_t v24 = call(f_0012FBE0, 0x169980, i32(0x3CD950));
    int32_t v28 = i32(0x3CD954);
    if (v24 != 0) i32(0x3CD954) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(00169920, 0)

static void decomp_001699B0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r65;
    int32_t v70;
    int32_t v73;
    int32_t v81;
    int32_t v86;
    int32_t v87;
    int32_t v25;
    int32_t v96;
    Num r98;
    int32_t v38;
    int32_t v102;
    int32_t slot;
    int32_t v108;
    int32_t v47;
    int32_t v51;
    int32_t v54;
    i32(self + 0x10) = -1;
    i32(self + 8) = -1;
    i32(self + 4) = -100;
    i32(self + 0x7C) = -1;
    v25 = i32(0x3CD9E0);
    i32(self + 0x6C) = 0x3F7DC8;
    i32(self) = 0x3F7CD8;
    i32(self + 0x70) = -100;
    i32(self + 0x74) = -1;
    i32(self + 0x88) = 0x3F7DB8;
    i32(self + 0xC) = 0;
    i32(self + 0x84) = b;
    i32(self + 0x80) = v25;
    i32(self + 0x88) = 0x3F7D78;
    i32(self + 0x78) = 0;
    i32(self + 0xAC) = self + 0xC4;
    i32(self + 0x8C) = 0;
    i32(self + 0xA0) = b;
    i32(0x3CD9E0) = self + 0x80;
    i32(self + 0x6C) = 0x3F7D88;
    if (call(f_002E2D28, 0x169A78) == 0) {
        i32(self + 0xA4) = -1;
    } else {
        v38 = -2;
        if (i32(self + 0xA0) != 0) {
            slot = call(f_00179920, 0x169A94, -1);
            if (i32(self + 0xA0) == slot) {
                i32(self + 0xA4) = -1;
                goto L169AB4;
            }
            v38 = call(f_00179920, 0x169AB0, -1);
        }
        i32(self + 0xA4) = v38;
L169AB4:
        v47 = call(f_00176768, 0x169ABC);
        v51 = call(f_00125388, 0x169AC4, i32(v47 + 0x40));
        v54 = i32(v51 + 0x20);
        f32(self + 0xA8) = call_f_at(i32(i32(v54) + 0x28), 0x169AE4, v54, 0x3F7AA8 /* "vengeance_idle_t" */, Num(1.0f));
    }
    r65 = 0.0f;
    call(f_00169FD0, 0x169AF4, self + 0x6C);
    v70 = 0;
    v73 = i32(0x3CD950);
    i32(self + 0xBC) = 0;
    i32(self + 0xB4) = 0x3F7D08;
    i32(self + 0xB8) = 0;
    call(f_0012FC58, 0x169B20, v73, 1);
    i32(self + 0xB0) = b;
    i32(self + 0xC0) = 1;
    v81 = call(f_001385F8, 0x169B30);
    i32(self + 0xC4) = 0;
    if (v81 > 0) {
        for (;;) {
            v86 = v70 * 4;
            if (v70 != b) {
                v96 = v70 * 4;
                f32(self + v96 + 0xC8) = call_f(f_0012F3C8, 0x169B6C, 3, Num(0.0f), Num(10000.0f));
                v87 = self + v96 + 0xC8;
            } else {
                v87 = self + v86 + 0xC8;
                i32(v87) = 0;
            }
            r98 = f32(v87);
            if (!(r65 < r98)) {
                ++v70;
            } else {
                i32(self + 0xC4) = v70;
                r65 = r98;
                ++v70;
            }
            if (v70 >= v81) break;
        }
    }
    v102 = call(f_00176768, 0x169BB0);
    if (i32(v102 + 0x14) != 0x9002223) {
        v108 = call(f_00176768, 0x169BCC);
        if (i32(v108 + 0x28) != 0) {
            i32(self + 0x14) = 0;
            return ret(self);
        }
    }
    i32(self + 0x14) = 1;
    return ret(self);
}
DECOMP_PORT(001699B0, 0)

static void decomp_00169C10(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v34;
    int32_t v30;
    int32_t v5 = i32(0x3CD958);
    if (v5 == 0) {
        v30 = 0;
    } else {
        int32_t v19 = i32(c * 4 + 0xA8200);
        if (v19 == 0) {
            v34 = i32(0x3CD958);
        } else if (i32(v19 + 0x238) == 0) {
            v34 = i32(0x3CD958);
        } else {
            if (i32(v19 + 0x1E8) == 1) {
                v30 = call_at(i32(i32(v5) + 0x10), 0x169C8C, v5, self, b, c, d, e, c, self);
                return ret(v30);
            }
            v34 = i32(0x3CD958);
        }
        v30 = call_at(i32(i32(v34) + 0xC), 0x169CB0, v34, self, b, c, d, e, c, self);
    }
    return ret(v30);
}
DECOMP_PORT(00169C10, 0)

static void decomp_00169CC8(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = i32(0x3CD960);
    i32(0x3CD964) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x169CF8, v6, 3);
    i32(0x3CD960) = 0;
    return ret(v2);
}
DECOMP_PORT(00169CC8, 0)

static void decomp_00169D10(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x169D2C, i32(0x3CD960), self);
    int32_t v13 = i32(0x3CD964) - 1;
    i32(0x3CD964) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3CD960);
        if (v14 == 0) {
            i32(0x3CD960) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x169D5C, v14, 3);
            i32(0x3CD960) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00169D10, 0)

static void decomp_00169D70(void) {
    Frame frame(0x40);
    if (i32(0x3CD964) == 0) {
        int32_t v13 = call(f_0012E870, 0x169DA8, 0x24, 0x3F7AD8 /* "ParkerTG::pool" */);
        i32(0x3CD960) = call(f_0012FCF0, 0x169DBC, v13, 0x3F7AD8 /* "ParkerTG::pool" */, 0x14, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x169DD0, i32(0x3CD960));
    int32_t v28 = i32(0x3CD964);
    if (v24 != 0) i32(0x3CD964) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(00169D70, 0)

static void decomp_00169E00(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(0x3CD9E0);
    i32(self) = 0x3F7DF8;
    i32(self + 4) = v8;
    int32_t v17 = i32(0x3CD960);
    i32(self + 0xC) = 0x3F7DB8;
    i32(self + 0xC) = 0x3F7D38;
    i32(self) = 0x3F7D48;
    i32(self + 8) = b;
    i32(0x3CD9E0) = self + 4;
    call(f_0012FC58, 0x169E70, v17, 0);
    i32(self + 0x14) = 0;
    i32(self + 0x10) = i32(i32(b * 4 + 0xA8200) + 0x280);
    return ret(self);
}
DECOMP_PORT(00169E00, 0)

static void decomp_00169EA8(void) {
    return ret(0x3F7AC0 /* "Mentally Ill" */);
}
DECOMP_PORT(00169EA8, 0)

static void decomp_00169EB8(void) {
    Frame frame(0x70);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t f = arg(5);
    i32(b) = 0;
    int32_t car = call(f_00179A08, 0x169EE8, d);
    Num r29 = f32(kRaceClock);
    f32(frame.sp) = f32(car + 0x88) + f32(car + 0x7C) * 10.0f;
    f32(frame.sp + 4) = f32(car + 0x8C) + f32(car + 0x80) * 10.0f;
    f32(frame.sp + 8) = f32(car + 0x90) + f32(car + 0x84) * 10.0f;
    Num r46 = call_f(f_0039C750, 0x169F5C, Num(r29 * 25.0f), Num(50.0f)) - 25.0f;
    Num r47 = f32(car + 0x64);
    Num r48 = f32(frame.sp);
    Num r50 = f32(frame.sp + 4);
    Num r52 = f32(frame.sp + 8);
    i32(f) = 0x10;
    Num r54 = r48 + r47 * r46;
    f32(frame.sp) = r54;
    f32(frame.sp + 4) = r50 + f32(car + 0x68) * r46;
    Num r61 = f32(car + 0x6C);
    f32(c) = r54;
    Num r64 = r52 + r61 * r46;
    f32(c + 4) = r64;
    f32(frame.sp + 8) = r64;
    return ret_f(r46, 0x10);
}
DECOMP_PORT(00169EB8, kDiffFloatRet)

static void decomp_00169FD0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    i32(self + 0x20) = 0;
    if (i32(self + 0x10) != 0) {
        int32_t v11 = i32(self + 0xC);
        if (v11 != 0) call_at(i32(i32(v11) + 0x1C), 0x16A018, v11);
        call_at(i32(i32(0x3CD920) + 0x1C), 0x16A02C, 0x3CD920);
        i32(self + 0xC) = call(f_00168398, 0x16A044, i32(self + 0xC), i32(self + 8), 0x3CD920, Num(3.0f));
        i32(self + 0x10) = 0;
    }
    return tail(frame, f_0016C0B0, self, -1);
}
DECOMP_PORT(00169FD0, kDiffNoResult)

static void decomp_0016A070(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + 0x40) = i32(self + 0x40) + c;
    int32_t v6 = self + i32(self + 0x44) * 8;
    i32(v6 + 4) = c;
    i32(v6) = b;
    int32_t v9 = i32(self + 0x44);
    i32(self + 0x44) = v9 + 1;
    return ret(v9 + 1);
}
DECOMP_PORT(0016A070, kDiffNoResult)

static void decomp_0016A0A8(void) {
    const int32_t self = arg(0);
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    return ret(self);
}
DECOMP_PORT(0016A0A8, kDiffNoResult)

static void decomp_0016A0B8(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = i32(0x3CD9B8);
    i32(0x3CD9BC) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x16A0E8, v6, 3);
    i32(0x3CD9B8) = 0;
    return ret(v2);
}
DECOMP_PORT(0016A0B8, 0)

static void decomp_0016A100(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x16A11C, i32(0x3CD9B8), self);
    int32_t v13 = i32(0x3CD9BC) - 1;
    i32(0x3CD9BC) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3CD9B8);
        if (v14 == 0) {
            i32(0x3CD9B8) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x16A14C, v14, 3);
            i32(0x3CD9B8) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0016A100, 0)

static void decomp_0016A160(void) {
    Frame frame(0x40);
    if (i32(0x3CD9BC) == 0) {
        int32_t v13 = call(f_0012E870, 0x16A198, 0x24, 0x3F7A88 /* "Spinner::pool" */);
        i32(0x3CD9B8) = call(f_0012FCF0, 0x16A1AC, v13, 0x3F7A88 /* "Spinner::pool" */, 0x28, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x16A1C0, i32(0x3CD9B8));
    int32_t v28 = i32(0x3CD9BC);
    if (v24 != 0) i32(0x3CD9BC) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(0016A160, 0)

static void decomp_0016A1F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0016A160, 0x16A210);
    int32_t v14 = call(f_0016C310, 0x16A21C, v9, self);
    if (v14 == 0) v14 = 0x3CD920;
    return ret(v14);
}
DECOMP_PORT(0016A1F0, 0)

static void decomp_0016A238(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = i32(0x3CD9C0);
    i32(0x3CD9C4) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x16A268, v6, 3);
    i32(0x3CD9C0) = 0;
    return ret(v2);
}
DECOMP_PORT(0016A238, 0)

static void decomp_0016A280(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x16A29C, i32(0x3CD9C0), self);
    int32_t v13 = i32(0x3CD9C4) - 1;
    i32(0x3CD9C4) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3CD9C0);
        if (v14 == 0) {
            i32(0x3CD9C0) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x16A2CC, v14, 3);
            i32(0x3CD9C0) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0016A280, 0)

static void decomp_0016A2E0(void) {
    Frame frame(0x40);
    if (i32(0x3CD9C4) == 0) {
        int32_t v13 = call(f_0012E870, 0x16A318, 0x24, 0x3F7A60 /* "RearEnder::pool" */);
        i32(0x3CD9C0) = call(f_0012FCF0, 0x16A32C, v13, 0x3F7A60 /* "RearEnder::pool" */, 0x28, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x16A340, i32(0x3CD9C0));
    int32_t v28 = i32(0x3CD9C4);
    if (v24 != 0) i32(0x3CD9C4) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(0016A2E0, 0)

static void decomp_0016A370(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0016A2E0, 0x16A390);
    int32_t v14 = call(f_0016C370, 0x16A39C, v9, self);
    if (v14 == 0) v14 = 0x3CD920;
    return ret(v14);
}
DECOMP_PORT(0016A370, 0)

static void decomp_0016A3B8(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = i32(0x3CD9C8);
    i32(0x3CD9CC) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x16A3E8, v6, 3);
    i32(0x3CD9C8) = 0;
    return ret(v2);
}
DECOMP_PORT(0016A3B8, 0)

static void decomp_0016A400(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x16A41C, i32(0x3CD9C8), self);
    int32_t v13 = i32(0x3CD9CC) - 1;
    i32(0x3CD9CC) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3CD9C8);
        if (v14 == 0) {
            i32(0x3CD9C8) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x16A44C, v14, 3);
            i32(0x3CD9C8) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0016A400, 0)

static void decomp_0016A460(void) {
    Frame frame(0x40);
    if (i32(0x3CD9CC) == 0) {
        int32_t v13 = call(f_0012E870, 0x16A498, 0x24, 0x3F7A30 /* "Checker::pool" */);
        i32(0x3CD9C8) = call(f_0012FCF0, 0x16A4AC, v13, 0x3F7A30 /* "Checker::pool" */, 0x100, 0x40);
    }
    int32_t v24 = call(f_0012FBE0, 0x16A4C0, i32(0x3CD9C8));
    int32_t v28 = i32(0x3CD9CC);
    if (v24 != 0) i32(0x3CD9CC) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(0016A460, 0)

static void decomp_0016A4F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0016A460, 0x16A510);
    int32_t v14 = call(f_0016C3D0, 0x16A51C, v9, self);
    if (v14 == 0) v14 = 0x3CD920;
    return ret(v14);
}
DECOMP_PORT(0016A4F0, 0)

static void decomp_0016A538(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = i32(0x3CD9D0);
    i32(0x3CD9D4) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x16A568, v6, 3);
    i32(0x3CD9D0) = 0;
    return ret(v2);
}
DECOMP_PORT(0016A538, 0)

static void decomp_0016A580(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x16A59C, i32(0x3CD9D0), self);
    int32_t v13 = i32(0x3CD9D4) - 1;
    i32(0x3CD9D4) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3CD9D0);
        if (v14 == 0) {
            i32(0x3CD9D0) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x16A5CC, v14, 3);
            i32(0x3CD9D0) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0016A580, 0)

static void decomp_0016A5E0(void) {
    Frame frame(0x40);
    if (i32(0x3CD9D4) == 0) {
        int32_t v13 = call(f_0012E870, 0x16A618, 0x24, 0x3F7A08 /* "Rammer::pool" */);
        i32(0x3CD9D0) = call(f_0012FCF0, 0x16A62C, v13, 0x3F7A08 /* "Rammer::pool" */, 0x50, 0x10);
    }
    int32_t v24 = call(f_0012FBE0, 0x16A640, i32(0x3CD9D0));
    int32_t v28 = i32(0x3CD9D4);
    if (v24 != 0) i32(0x3CD9D4) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(0016A5E0, 0)

static void decomp_0016A670(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = i32(0x3CD9D8);
    i32(0x3CD9DC) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x16A6A0, v6, 3);
    i32(0x3CD9D8) = 0;
    return ret(v2);
}
DECOMP_PORT(0016A670, 0)

static void decomp_0016A6B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x16A6D4, i32(0x3CD9D8), self);
    int32_t v13 = i32(0x3CD9DC) - 1;
    i32(0x3CD9DC) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3CD9D8);
        if (v14 == 0) {
            i32(0x3CD9D8) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x16A704, v14, 3);
            i32(0x3CD9D8) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0016A6B8, 0)

static void decomp_0016A718(void) {
    Frame frame(0x40);
    if (i32(0x3CD9DC) == 0) {
        int32_t v13 = call(f_0012E870, 0x16A750, 0x24, 0x3F79F0 /* "Blocker::pool" */);
        i32(0x3CD9D8) = call(f_0012FCF0, 0x16A764, v13, 0x3F79F0 /* "Blocker::pool" */, 0x28, 0x24);
    }
    int32_t v24 = call(f_0012FBE0, 0x16A778, i32(0x3CD9D8));
    int32_t v28 = i32(0x3CD9DC);
    if (v24 != 0) i32(0x3CD9DC) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(0016A718, 0)

static void decomp_0016A7A8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0016A718, 0x16A7C8);
    int32_t v15 = call(f_0016C568, 0x16A7D8, v9, self, 1);
    if (v15 == 0) v15 = 0x3CD920;
    return ret(v15);
}
DECOMP_PORT(0016A7A8, 0)

static void decomp_0016A7F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0016A718, 0x16A818);
    int32_t v15 = call(f_0016C568, 0x16A828, v9, self, 0);
    if (v15 == 0) v15 = 0x3CD920;
    return ret(v15);
}
DECOMP_PORT(0016A7F8, 0)

static void decomp_0016A848(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = i32(0x3CD9E4);
    i32(0x3CD9E8) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x16A878, v6, 3);
    i32(0x3CD9E4) = 0;
    return ret(v2);
}
DECOMP_PORT(0016A848, 0)

static void decomp_0016A890(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x16A8AC, i32(0x3CD9E4), self);
    int32_t v13 = i32(0x3CD9E8) - 1;
    i32(0x3CD9E8) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3CD9E4);
        if (v14 == 0) {
            i32(0x3CD9E4) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x16A8DC, v14, 3);
            i32(0x3CD9E4) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0016A890, 0)

static void decomp_0016A8F0(void) {
    Frame frame(0x40);
    if (i32(0x3CD9E8) == 0) {
        int32_t v13 = call(f_0012E870, 0x16A928, 0x24, 0x3F79A8 /* "Positioner::pool" */);
        i32(0x3CD9E4) = call(f_0012FCF0, 0x16A93C, v13, 0x3F79A8 /* "Positioner::pool" */, 0x50, 0x1C);
    }
    int32_t v24 = call(f_0012FBE0, 0x16A950, i32(0x3CD9E4));
    int32_t v28 = i32(0x3CD9E8);
    if (v24 != 0) i32(0x3CD9E8) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(0016A8F0, 0)

static void decomp_0016A980(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = i32(0x3CD9EC);
    i32(0x3CD9F0) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x16A9B0, v6, 3);
    i32(0x3CD9EC) = 0;
    return ret(v2);
}
DECOMP_PORT(0016A980, 0)

static void decomp_0016A9C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x16A9E4, i32(0x3CD9EC), self);
    int32_t v13 = i32(0x3CD9F0) - 1;
    i32(0x3CD9F0) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3CD9EC);
        if (v14 == 0) {
            i32(0x3CD9EC) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x16AA14, v14, 3);
            i32(0x3CD9EC) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0016A9C8, 0)

static void decomp_0016AA28(void) {
    Frame frame(0x40);
    if (i32(0x3CD9F0) == 0) {
        int32_t v13 = call(f_0012E870, 0x16AA60, 0x24, 0x3F7988 /* "SideTG::pool" */);
        i32(0x3CD9EC) = call(f_0012FCF0, 0x16AA74, v13, 0x3F7988 /* "SideTG::pool" */, 0x3C, 0xC);
    }
    int32_t v24 = call(f_0012FBE0, 0x16AA88, i32(0x3CD9EC));
    int32_t v28 = i32(0x3CD9F0);
    if (v24 != 0) i32(0x3CD9F0) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(0016AA28, 0)

static void decomp_0016AAB8(void) {
    Frame frame(0xD0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v45;
    int32_t v25 = call(f_0013CEC8, 0x16AB08, i32(0x3CD170), d);
    int32_t v31 = i32(v25 + e * 4 + 0x20);
    i32(frame.sp) = v31;
    if (v31 == 0) {
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 4);
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
    } else {
        call(f_0013CD00, 0x16AB30, v31, d, frame.sp + 4);
        call(f_0013CC70, 0x16AB40, v31, d, frame.sp + 0xC);
        int32_t v44 = i32(v31 + 0xC);
        if (d != v44) {
            v45 = i32(v31 + 0x10);
        } else {
            v45 = i32(v31 + 8);
        }
        i32(frame.sp + 0x14) = v45;
        int32_t v46 = v44;
        if (d == v46) v46 = i32(v31 + 0x14);
        i32(frame.sp + 0x18) = v46;
    }
    int32_t v49 = i32(frame.sp);
    int32_t v50 = i32(0x3CD170);
    if (v49 != 0) {
        int32_t v52 = call(f_0013CEC8, 0x16ABA0, v50, e);
        int32_t v58 = call(f_0013CEC8, 0x16ABB0, i32(0x3CD170), e);
        Num r68 = f32(v52) + f32(v58 + 8) * 0.8f;
        int32_t contest_car = call(f_001BBED0, 0x16ABD4, d);
        int32_t v76 = call_at(i32(i32(contest_car) + 0x18), 0x16ABE8, contest_car);
        call(f_0013A080, 0x16AC08, v76, c, frame.sp + 0x20, 0, 0, Num(15.0f));
        v49 = 1;
        Num r90 = f32(frame.sp + 0x24);
        Num r91 = -f32(frame.sp + 0x20);
        Num r92 = f32(c);
        Num r94 = f32(c + 4);
        i32(f) = 1;
        f32(frame.sp + 0x20) = r90;
        f32(frame.sp + 0x24) = r91;
        f32(c) = r92 + r90 * r68;
        f32(c + 4) = r94 + r91 * r68;
        i32(b) = 0;
    }
    return ret(v49);
}
DECOMP_PORT(0016AAB8, 0)

static void decomp_0016AC78(void) {
    return ret(0x3F7970 /* "Danger-Grandma" */);
}
DECOMP_PORT(0016AC78, 0)

static void decomp_0016AC88(void) {
    Frame frame(0xD0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v45;
    int32_t v25 = call(f_0013CEC8, 0x16ACD8, i32(0x3CD170), d);
    int32_t v31 = i32(v25 + e * 4 + 0x20);
    i32(frame.sp) = v31;
    if (v31 == 0) {
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 4);
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
    } else {
        call(f_0013CD00, 0x16AD00, v31, d, frame.sp + 4);
        call(f_0013CC70, 0x16AD10, v31, d, frame.sp + 0xC);
        int32_t v44 = i32(v31 + 0xC);
        if (d != v44) {
            v45 = i32(v31 + 0x10);
        } else {
            v45 = i32(v31 + 8);
        }
        i32(frame.sp + 0x14) = v45;
        int32_t v46 = v44;
        if (d == v46) v46 = i32(v31 + 0x14);
        i32(frame.sp + 0x18) = v46;
    }
    int32_t v49 = i32(frame.sp);
    int32_t v50 = i32(0x3CD170);
    if (v49 != 0) {
        int32_t v52 = call(f_0013CEC8, 0x16AD70, v50, e);
        int32_t v58 = call(f_0013CEC8, 0x16AD80, i32(0x3CD170), e);
        Num r68 = f32(v52) + f32(v58 + 8) * 0.8f;
        int32_t contest_car = call(f_001BBED0, 0x16ADA4, d);
        int32_t v76 = call_at(i32(i32(contest_car) + 0x18), 0x16ADB8, contest_car);
        call(f_0013A080, 0x16ADD8, v76, c, frame.sp + 0x20, 0, 0, Num(15.0f));
        Num r91 = f32(frame.sp + 0x24);
        Num r93 = -f32(frame.sp + 0x20);
        Num r94 = f32(c);
        Num r96 = f32(c + 4);
        i32(f) = 1;
        f32(frame.sp + 0x20) = r91;
        int32_t v99 = i32(0x3CD170);
        f32(frame.sp + 0x24) = r93;
        f32(c) = r94 + r91 * r68;
        f32(c + 4) = r96 + r93 * r68;
        v49 = call(f_0013CEC8, 0x16AE20, v99, e);
        f32(b) = max(f32(v49 + 0xC) - 4.4444447f, 13.333333f);
    }
    return ret(v49);
}
DECOMP_PORT(0016AC88, 0)

static void decomp_0016AE80(void) {
    return ret(0x3F7968 /* "Grandma" */);
}
DECOMP_PORT(0016AE80, 0)

static void decomp_0016AE90(void) {
    Frame frame(0xD0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v45;
    int32_t v25 = call(f_0013CEC8, 0x16AEE0, i32(0x3CD170), d);
    int32_t v31 = i32(v25 + e * 4 + 0x20);
    i32(frame.sp) = v31;
    if (v31 == 0) {
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 4);
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
    } else {
        call(f_0013CD00, 0x16AF08, v31, d, frame.sp + 4);
        call(f_0013CC70, 0x16AF18, v31, d, frame.sp + 0xC);
        int32_t v44 = i32(v31 + 0xC);
        if (d != v44) {
            v45 = i32(v31 + 0x10);
        } else {
            v45 = i32(v31 + 8);
        }
        i32(frame.sp + 0x14) = v45;
        int32_t v46 = v44;
        if (d == v46) v46 = i32(v31 + 0x14);
        i32(frame.sp + 0x18) = v46;
    }
    int32_t v49 = i32(frame.sp);
    int32_t v50 = i32(0x3CD170);
    if (v49 != 0) {
        int32_t v52 = call(f_0013CEC8, 0x16AF78, v50, e);
        Num r55 = f32(v52);
        int32_t contest_car = call(f_001BBED0, 0x16AF84, d);
        int32_t v64 = call_at(i32(i32(contest_car) + 0x18), 0x16AF98, contest_car);
        call(f_0013A080, 0x16AFB8, v64, c, frame.sp + 0x20, 0, 0, Num(15.0f));
        Num r79 = f32(frame.sp + 0x24);
        Num r81 = -f32(frame.sp + 0x20);
        Num r82 = f32(c);
        Num r84 = f32(c + 4);
        i32(f) = 0x2F;
        f32(frame.sp + 0x20) = r79;
        f32(frame.sp + 0x24) = r81;
        f32(c) = r82 + r79 * r55;
        f32(c + 4) = r84 + r81 * r55;
        v49 = call(f_00179A08, 0x16AFFC, e);
        Num r102 = f32(v49 + 0x1B64);
        Num r103 = f32(frame.sp + 8) + f32(frame.sp + 0x10) * 0.8f;
        f32(b) = max(13.333333f, min(r102 + max(-4.4444447f, min((r103 + r103) * 17.777779f, 4.4444447f)), max(r102, 17.777779f) + 4.4444447f));
    }
    return ret(v49);
}
DECOMP_PORT(0016AE90, 0)

static void decomp_0016B0A8(void) {
    return ret(0x3F7960 /* "HitCar" */);
}
DECOMP_PORT(0016B0A8, 0)

static void decomp_0016B0B8(void) {
    Frame frame(0x80);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v37;
    int32_t v17 = call(f_0013CEC8, 0x16B0F0, i32(0x3CD170), d);
    int32_t v23 = i32(v17 + e * 4 + 0x20);
    i32(frame.sp) = v23;
    if (v23 == 0) {
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 4);
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
    } else {
        call(f_0013CD00, 0x16B118, v23, d, frame.sp + 4);
        call(f_0013CC70, 0x16B128, v23, d, frame.sp + 0xC);
        int32_t v36 = i32(v23 + 0xC);
        if (d != v36) {
            v37 = i32(v23 + 0x10);
        } else {
            v37 = i32(v23 + 8);
        }
        i32(frame.sp + 0x14) = v37;
        int32_t v38 = v36;
        if (d == v38) v38 = i32(v23 + 0x14);
        i32(frame.sp + 0x18) = v38;
    }
    int32_t v41 = i32(frame.sp);
    if (v41 != 0) {
        v41 = call(f_00179A08, 0x16B188, e);
        Num r58 = f32(v41 + 0x1B64);
        Num r59 = f32(frame.sp + 8) + f32(frame.sp + 0x10) * 0.8f;
        f32(b) = max(13.333333f, min(r58 + max(-4.4444447f, min((r59 + r59) * 1.7777778f, 4.4444447f)), max(r58, 17.777779f) + 4.4444447f));
    }
    return ret(v41);
}
DECOMP_PORT(0016B0B8, 0)

static void decomp_0016B230(void) {
    return ret(0x3F7958 /* "Catchup" */);
}
DECOMP_PORT(0016B230, 0)

static void decomp_0016B240(void) {
    const int32_t self = arg(0);
    int32_t v1 = self;
    if (v1 == 0) v1 = 0x3CD920;
    return ret(v1);
}
DECOMP_PORT(0016B240, 0)

static void decomp_0016B260(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0016B260, 0)

static void decomp_0016B268(void) {
    return ret(0x3F7920 /* "Pass-through" */);
}
DECOMP_PORT(0016B268, 0)

static void decomp_0016B278(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v9;
    int32_t v10;
    int32_t v15;
    v9 = self;
    if (i32(self + 8) == 0) {
        v10 = i32(self + 0xC);
        i32(self + 0xC) = 0;
        i32(frame.sp) = self;
        if (self != 0) {
            v15 = call_at(i32(i32(self) + 0x14), 0x16B2BC, self);
            v18 = i32(frame.sp);
            if (v15 != 0) {
                if (v18 == 0) {
                    i32(frame.sp) = 0;
                    goto L16B2E0;
                }
                call_at(i32(i32(v18) + 8), 0x16B2DC, v18, 3);
            }
        }
        i32(frame.sp) = 0;
L16B2E0:
        v9 = v10;
    }
    return ret(v9);
}
DECOMP_PORT(0016B278, 0)

static void decomp_0016B2F8(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = i32(0x3CD9F4);
    i32(0x3CD9F8) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x16B328, v6, 3);
    i32(0x3CD9F4) = 0;
    return ret(v2);
}
DECOMP_PORT(0016B2F8, 0)

static void decomp_0016B340(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x16B35C, i32(0x3CD9F4), self);
    int32_t v13 = i32(0x3CD9F8) - 1;
    i32(0x3CD9F8) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3CD9F4);
        if (v14 == 0) {
            i32(0x3CD9F4) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x16B38C, v14, 3);
            i32(0x3CD9F4) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0016B340, 0)

static void decomp_0016B3A0(void) {
    Frame frame(0x40);
    if (i32(0x3CD9F8) == 0) {
        int32_t v13 = call(f_0012E870, 0x16B3D8, 0x24, 0x3F7898 /* "TargetBlender::pool" */);
        i32(0x3CD9F4) = call(f_0012FCF0, 0x16B3EC, v13, 0x3F7898 /* "TargetBlender::pool" */, 0xC8, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x16B400, i32(0x3CD9F4));
    int32_t v28 = i32(0x3CD9F8);
    if (v24 != 0) i32(0x3CD9F8) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(0016B3A0, 0)

static void decomp_0016B430(void) {
    const int32_t self = arg(0);
    return ret_f(max(0.0f, min((f32(kRaceClock) - f32(self + 0x14)) / f32(self + 0x10), 1.0f)), 0x3D0000);
}
DECOMP_PORT(0016B430, kDiffFloatRet | kDiffNoResult)

static void decomp_0016B468(void) {
    return ret_f(f32(kRaceClock), 0x3D0000);
}
DECOMP_PORT(0016B468, kDiffFloatRet | kDiffNoResult)

static void decomp_0016B478(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    int32_t v19 = i32(0x3CD9F4);
    i32(self) = 0x3F7CA8;
    call(f_0012FC58, 0x16B4C4, v19, 0);
    i32(self + 4) = c;
    i32(self + 8) = b;
    i32(self + 0xC) = d;
    f32(self + 0x10) = x0;
    Num r29 = call_f(f_0016B468, 0x16B4DC);
    f32(self + 0x14) = r29;
    return ret_f(r29, self);
}
DECOMP_PORT(0016B478, kDiffFloatRet)

static void decomp_0016B508(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v60;
    if (i32(self + 8) == 0) {
        int32_t v61 = i32(self + 0xC);
        int32_t v67 = call_at(i32(i32(v61) + 0x1C), 0x16B5D8, v61, b, c);
        call(f_003A7068, 0x16B5E4, 0x3F7888 /* "Blend DONE: %s" */, v67);
        call(f_002A0F88, 0x16B5FC, b, c, frame.sp, (int32_t)0xFFC0C0C0u);
        v60 = c + call(f_002A10C0, 0x16B604) + 3;
    } else {
        call(f_002A0F88, 0x16B550, b, c, 0x3F7880 /* "Blend" */, (int32_t)0xFFC0C0C0u);
        call(f_0016B430, 0x16B55C, self);
        call(f_0015DA10, 0x16B57C);
        int32_t v38 = call(f_002A10C0, 0x16B584);
        int32_t v41 = i32(self + 8);
        int32_t v48 = call_at(i32(i32(v41) + 0x28), 0x16B5A0, v41, b + 0x14, c + v38 + 3);
        int32_t v51 = i32(self + 0xC);
        v60 = call_at(i32(i32(v51) + 0x28), 0x16B5B8, v51, b + 0x14, v48);
    }
    return ret(v60);
}
DECOMP_PORT(0016B508, 0)

static void decomp_0016B630(void) {
    Frame frame(0x30);
    int32_t v13 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 8);
    if (v7 != 0) v13 = call_at(i32(i32(v7) + 0x24), 0x16B660, v7, b);
    int32_t v16 = i32(self + 0xC);
    if (v16 != 0) v13 = call_at(i32(i32(v16) + 0x24), 0x16B67C, v16, b);
    return ret(v13);
}
DECOMP_PORT(0016B630, 0)

static void decomp_0016B690(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v22;
    int32_t v7 = i32(self + 8);
    int32_t v8 = 0;
    if (v7 != 0) v8 = call_at(i32(i32(v7) + 0x20), 0x16B6C0, v7);
    int32_t v15 = i32(self + 0xC);
    if (v15 == 0) {
        v22 = 0;
    } else {
        v22 = call_at(i32(i32(v15) + 0x20), 0x16B6E0, v15);
    }
    return ret((v8 >= v22 ? v8 : v22) + 1);
}
DECOMP_PORT(0016B690, 0)

static void decomp_0016B708(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v4 = i32(self + 0xC);
    if (v4 == 0) {
        v9 = 0x3F7878;
    } else {
        v9 = call_at(i32(i32(v4) + 0x1C), 0x16B72C, v4);
    }
    return ret(v9);
}
DECOMP_PORT(0016B708, 0)

static void decomp_0016B748(void) {
    return ret(1);
}
DECOMP_PORT(0016B748, 0)

static void decomp_0016B750(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v5 = 0;
    if (i32(self + 8) == 0) {
        int32_t v6 = i32(self + 0xC);
        v5 = call_at(i32(i32(v6) + 0x10), 0x16B778, v6) != 0;
    }
    return ret(v5);
}
DECOMP_PORT(0016B750, 0)

static void decomp_0016B790(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v36;
    int32_t v12;
    int32_t v49;
    int32_t v20;
    int32_t v28;
    i32(self) = 0x3F7CA8;
    v12 = i32(self + 8);
    if (v12 != 0) {
        if (call_at(i32(i32(v12) + 0x14), 0x16B7D4, v12, b) == 0) {
            i32(self + 8) = 0;
            goto L16B7FC;
        }
        v20 = i32(self + 8);
        if (v20 == 0) {
            i32(self + 8) = 0;
            goto L16B7FC;
        }
        call_at(i32(i32(v20) + 8), 0x16B7F8, v20, 3);
    }
    i32(self + 8) = 0;
L16B7FC:
    v28 = i32(self + 0xC);
    if (v28 != 0) {
        if (call_at(i32(i32(v28) + 0x14), 0x16B818, v28) == 0) {
            i32(self + 0xC) = 0;
            goto L16B840;
        }
        v36 = i32(self + 0xC);
        if (v36 == 0) {
            i32(self + 0xC) = 0;
            goto L16B840;
        }
        call_at(i32(i32(v36) + 8), 0x16B83C, v36, 3);
    }
    i32(self + 0xC) = 0;
L16B840:
    call(f_0016B9B0, 0x16B84C, self, 0);
    v49 = b & 1;
    if (v49 == 0) return ret(v49);
    return tail(frame, f_0016B340, self);
}
DECOMP_PORT(0016B790, 0)

static void decomp_0016B888(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7;
    if (self == 0) {
        v7 = 0;
    } else {
        v7 = call_at(i32(i32(self) + 0x20), 0x16B8A4, self);
    }
    return ret(v7);
}
DECOMP_PORT(0016B888, 0)

static void decomp_0016B8C0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7;
    if (self == 0) {
        v7 = 0x3F7878;
    } else {
        v7 = call_at(i32(i32(self) + 0x1C), 0x16B8DC, self);
    }
    return ret(v7);
}
DECOMP_PORT(0016B8C0, 0)

static void decomp_0016B8F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v13 = call_at(i32(i32(self) + 0x1C), 0x16B91C, self, b, c);
    call(f_002A0F88, 0x16B934, b, c, v13, (int32_t)0xFFC0C0C0u);
    return ret(c + call(f_002A10C0, 0x16B93C) + 3);
}
DECOMP_PORT(0016B8F8, 0)

static void decomp_0016B958(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call_at(i32(i32(self) + 0x1C), 0x16B974, self, b);
    return tail(frame, f_00198B30);
}
DECOMP_PORT(0016B958, 0)

static void decomp_0016B990(void) {
    return ret(1);
}
DECOMP_PORT(0016B990, 0)

static void decomp_0016B998(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(0016B998, 0)

static void decomp_0016B9A0(void) {
    return ret(0);
}
DECOMP_PORT(0016B9A0, 0)

static void decomp_0016B9A8(void) {
    return ret(0);
}
DECOMP_PORT(0016B9A8, 0)

static void decomp_0016B9B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F7DF8;
    if ((b & 1) == 0) return ret(0x3F7DF8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0016B9B0, 0)

static void decomp_0016B9D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r1 = f32(c + 4);
    int32_t v6 = 1;
    Num r11 = f32(d + 4) - r1;
    Num r12 = f32(c);
    Num r13 = f32(self + 4) - r1;
    Num r15 = f32(b + 4) - r1;
    Num r17 = f32(b);
    Num r18 = r12 - f32(d);
    Num r19 = f32(self) - r12;
    f32(frame.sp) = r11;
    Num r20 = r17 - r12;
    Num r24 = r11 * r20 + r18 * r15;
    f32(frame.sp + 4) = r18;
    f32(frame.sp + 0x10) = r19;
    f32(frame.sp + 0x14) = r13;
    f32(frame.sp + 0x20) = r20;
    f32(frame.sp + 0x24) = r15;
    if (!(0.0f < (r11 * r19 + r18 * r13) * r24)) v6 = 0;
    return ret_f(r24, v6 ^ 1);
}
DECOMP_PORT(0016B9D8, kDiffFloatRet)

static void decomp_0016BA60(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t car = call(f_00179A08, 0x16BA8C, self);
    Num r31 = f32(car + 0x1B64);
    Num r42 = f32(b + 8) + f32(b + 0x10) * 0.8f - x1;
    return ret_f(max(13.333333f, min(r31 + max(-4.4444447f, min((r42 + r42) * (x0 * 4.0f * 0.44444445f), 4.4444447f)), max(r31, 17.777779f) + 4.4444447f)), car);
}
DECOMP_PORT(0016BA60, kDiffFloatRet)

static void decomp_0016BB38(void) {
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v5 = 1;
    if (!(0.0f < x0 * x1)) v5 = 0;
    return ret_f(0.0f, v5 ^ 1);
}
DECOMP_PORT(0016BB38, kDiffFloatRet)

static void decomp_0016BB60(void) {
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v5 = 1;
    if (!(0.0f < x0 * x1)) v5 = 0;
    return ret_f(0.0f, v5);
}
DECOMP_PORT(0016BB60, kDiffFloatRet)

static void decomp_0016BB88(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v15 = call(f_0013A080, 0x16BBB4, self, b, frame.sp, 0, 0, x1);
    Num r19 = f32(frame.sp + 4);
    Num r20 = -f32(frame.sp);
    Num r21 = f32(b);
    Num r23 = f32(b + 4);
    f32(frame.sp) = r19;
    f32(frame.sp + 4) = r20;
    f32(b) = r21 + r19 * x0;
    f32(b + 4) = r23 + r20 * x0;
    return ret_f(r20, v15);
}
DECOMP_PORT(0016BB88, kDiffFloatRet)

static void decomp_0016BC00(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t contest_car = call(f_001BBED0, 0x16BC10, self);
    return ret(call_at(i32(i32(contest_car) + 0x18), 0x16BC24, contest_car));
}
DECOMP_PORT(0016BC00, 0)

static void decomp_0016BC30(void) {
    const int32_t self = arg(0);
    if (self < 0) return ret(0x3F7870 /* "INV" */);
    int32_t v5 = i32(self * 4 + 0xA8200);
    if (v5 == 0) return ret(0x3F7868 /* "XXX" */);
    return ret(v5 + 0x25C);
}
DECOMP_PORT(0016BC30, 0)

static void decomp_0016BC70(void) {
    return ret(2);
}
DECOMP_PORT(0016BC70, 0)

static void decomp_0016BC78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F4BA8;
    if ((b & 1) == 0) return ret(0x3F4BA8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0016BC78, 0)

static void decomp_0016BCA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 0x10) + b * i32(self + 0xC));
}
DECOMP_PORT(0016BCA0, 0)

static void decomp_0016BCB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0016C038, self - 4, b);
}
DECOMP_PORT(0016BCB8, 0)

static void decomp_0016BCC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0016BCC0, 0)

static void decomp_0016BCC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0016C2B8, self - 0x14, b);
}
DECOMP_PORT(0016BCC8, 0)

static void decomp_0016BCD0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v2 = i32(self - 0xC);
    if (b != v2) {
        int32_t v5 = i32(self + 0x2C);
        Num r7 = f32(d + 8);
        Num r9 = f32(d);
        int32_t v10 = v5 + b * 4 + 4;
        Num r11 = f32(d + 4);
        Num r17 = f32(v10) + (r9 * r9 + r11 * r11 + r7 * r7);
        v2 = i32(v5) * 4;
        f32(v10) = r17;
        if (f32(v5 + v2 + 4) < r17) i32(v5) = b;
    }
    return ret(v2);
}
DECOMP_PORT(0016BCD0, 0)

static void decomp_0016BD38(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const uint64_t b = arg_pair(1);
    u64(frame.sp) = b;
    int32_t v9 = i32(self + 0x400);
    int32_t i = 0;
    if (v9 > 0) {
        int32_t v11 = self;
        for (;;) {
            ++i;
            call_at(i32(frame.sp + 4), 0x16BD7C, v11 + i16(frame.sp));
            v9 = i < i32(self + 0x400);
            v11 += 8;
            if (v9 == 0) break;
        }
    }
    return ret(v9);
}
DECOMP_PORT(0016BD38, kDiffNoResult)

static void decomp_0016BDA8(void) {
    return ret(1);
}
DECOMP_PORT(0016BDA8, 0)

static void decomp_0016BDB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0016BDB0, 0)

static void decomp_0016BDB8(void) {
    return ret(0x3F7AF8 /* "MotiveTG" */);
}
DECOMP_PORT(0016BDB8, 0)

static void decomp_0016BDC8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0016BEB0, 0x16BDEC, self + 0xB4, 2);
    call(f_0016C2B8, 0x16BDF8, self + 0x6C, 2);
    int32_t v21 = call(f_0016C7C8, 0x16BE04, self, 0);
    if ((b & 1) != 0) {
        call(f_0012FBC0, 0x16BE1C, i32(0x3CD950), self);
        v21 = i32(0x3CD954) - 1;
        i32(0x3CD954) = v21;
        if (v21 == 0) {
            int32_t v34 = i32(0x3CD950);
            if (v34 == 0) {
                i32(0x3CD950) = 0;
            } else {
                v21 = call_at(i32(i32(v34 + 0x20) + 8), 0x16BE4C, v34, 3);
                i32(0x3CD950) = 0;
            }
        }
    }
    return ret(v21);
}
DECOMP_PORT(0016BDC8, 0)

static void decomp_0016BE68(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t f = arg(5);
    int32_t v14 = call(f_00169C10, 0x16BE8C, c, b, d, self + 8, f);
    i32(self + 4) = v14;
    return ret(v14);
}
DECOMP_PORT(0016BE68, 0)

static void decomp_0016BEA0(void) {
    return ret(0x3F7AE8 /* "SubtaskTG" */);
}
DECOMP_PORT(0016BEA0, 0)

static void decomp_0016BEB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0016B9B0, self, b);
}
DECOMP_PORT(0016BEB0, 0)

static void decomp_0016BEB8(void) {
    return ret(1);
}
DECOMP_PORT(0016BEB8, 0)

static void decomp_0016BEC0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t f = arg(5);
    int32_t v62;
    int32_t car = call(f_00179A08, 0x16BEF8, d);
    int32_t v23 = i32(self + 0x14);
    if (v23 == -1) {
        v62 = call(f_001984E8, 0x16BFE0, i32(d * 4 + 0xA8200));
    } else if (v23 == 0) {
        v62 = call(f_0016C900, 0x16BFF8, self, i32(self + 0x10), car, Num(2.0f));
    } else {
        call(f_0016C9C8, 0x16BF20, self, i32(self + 0x10), car);
        int32_t v36 = i32(i32(self + 0x10) + 0x3C);
        int32_t v37 = i32(self + 0x14);
        if (v37 + 1 >= i32(v36 + 0x800) - i32(0x3CD95C)) {
            v62 = call(f_0016CA20, 0x16C008, self);
        } else {
            int32_t v45 = v37 * 8 + v36;
            Num r47 = f32(v45);
            Num r48 = f32(v45 + 4);
            Num r50 = f32(v45 + 8);
            f32(frame.sp + 4) = r48 + (f32(v45 + 0xC) - r48) * 0.5f;
            f32(frame.sp) = r47 + (r50 - r47) * 0.5f;
            u64(c) = u64(frame.sp);
            i32(f) = 0x18;
            f32(b) = 11.111112f;
            v62 = i32(self + 0x14) < 4;
            if (v62 == 0) {
                v62 = 0x1F;
                i32(f) = 0x1F;
            }
        }
    }
    return ret(v62);
}
DECOMP_PORT(0016BEC0, 0)

static void decomp_0016C028(void) {
    return ret(0x3F7AD0 /* "Parker" */);
}
DECOMP_PORT(0016C028, 0)

static void decomp_0016C038(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0xC) = 0x3F7D38;
    i32(self) = 0x3F7D48;
    call(f_0016C608, 0x16C074, self + 4, 0);
    int32_t v20 = call(f_0016B9B0, 0x16C080, self, 0);
    if ((b & 1) == 0) return ret(v20);
    return tail(frame, f_00169D10, self);
}
DECOMP_PORT(0016C038, 0)

static void decomp_0016C0B0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r39;
    Num r15 = f32(kRaceClock);
    i32(i32(self + 0x34) * 4 + kAiChaseTable) = b;
    i32(self + 8) = b;
    f32(self + 0x24) = r15;
    Num chance = call_f(f_0012F3C8, 0x16C108, 3, Num(25.0f), Num(45.0f));
    int32_t v24 = i32(self + 0x38);
    f32(self + 0x28) = chance;
    if (v24 >= 0) {
        Num r68 = f32(self + 0x3C);
        f32(self + 0x2C) = r68;
        f32(self + 0x30) = r68;
    } else {
        f32(self + 0x30) = call_f(f_0012F3C8, 0x16C12C, 3, Num(40.0f), Num(80.0f));
        call(f_0012F3C8, 0x16C148, 3, Num(15.0f), Num(30.0f));
        v24 = result();
        r39 = result_f();
        f32(self + 0x2C) = r39;
        if (b >= 0) {
            int32_t contest_car = call(f_001BBED0, 0x16C158, i32(self + 0x34));
            v24 = call_at(i32(i32(contest_car) + 0x10), 0x16C16C, contest_car);
            Num r65 = 2.0f - max(0.0f, min((to_float(i32(v24 + 4)) - 1.0f) / 7.0f, 1.0f));
            f32(self + 0x2C) = f32(self + 0x2C) * r65;
            f32(self + 0x30) = f32(self + 0x30) * r65;
        }
    }
    return ret(v24);
}
DECOMP_PORT(0016C0B0, kDiffNoResult)

static void decomp_0016C1E8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t f = arg(5);
    int32_t v15 = i32(self + 0x34);
    if (((i32(kRaceTick) + v15 * 2) & 0xE) == 0) {
        if (i32(self + 0x20) == 0) {
            call(f_0016CB10, 0x16C250, self);
            v15 = i32(self + 0x34);
        } else {
            call(f_0016CA40, 0x16C240, self);
            v15 = i32(self + 0x34);
        }
    }
    int32_t v29 = i32(self + 0xC);
    call_at(i32(i32(v29) + 0xC), 0x16C274, v29, b, c, v15, i32(self + 8), f);
    int32_t v40 = i32(self + 0xC);
    int32_t v44 = call_at(i32(i32(v40) + 0x18), 0x16C288, v40);
    i32(self + 0xC) = v44;
    return ret(v44);
}
DECOMP_PORT(0016C1E8, 0)

static void decomp_0016C2A8(void) {
    return ret(0x3F7A98 /* "VengeanceTG" */);
}
DECOMP_PORT(0016C2A8, 0)

static void decomp_0016C2B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x1C) = 0x3F7D78;
    i32(self) = 0x3F7D88;
    call(f_0016C608, 0x16C2F4, self + 0x14, 0);
    return tail(frame, f_0016C7C8, self, b);
}
DECOMP_PORT(0016C2B8, 0)

static void decomp_0016C310(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(0x3CD9B8);
    i32(self + 8) = b;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = -1;
    i32(self + 4) = -100;
    i32(self) = 0x3F7E60;
    call(f_0012FC58, 0x16C358, v8, 0);
    i32(self + 0x14) = 0;
    return ret(self);
}
DECOMP_PORT(0016C310, 0)

static void decomp_0016C370(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(0x3CD9C0);
    i32(self + 8) = b;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = -1;
    i32(self + 4) = -100;
    i32(self) = 0x3F7E90;
    call(f_0012FC58, 0x16C3B8, v8, 0);
    i32(self + 0x14) = 0;
    return ret(self);
}
DECOMP_PORT(0016C370, 0)

static void decomp_0016C3D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = i32(0x3CD9E0);
    i32(self) = 0x3F7DC8;
    i32(self + 0x10) = -1;
    int32_t v18 = i32(0x3CD9C8);
    i32(self + 0x1C) = 0x3F7DB8;
    i32(self + 8) = b;
    i32(self + 4) = -100;
    i32(self + 0x14) = v10;
    i32(self + 0xC) = 0;
    i32(self + 0x1C) = 0x3F7EC0;
    i32(self) = 0x3F7ED0;
    i32(0x3CD9E0) = self + 0x14;
    i32(self + 0x18) = -1;
    call(f_0012FC58, 0x16C460, v18, 0);
    i32(self + 0x20) = 0;
    f32(self + 0x2C) = call_f(f_0012F3C8, 0x16C49C, 3, Num(10.668f), Num(16.002f));
    f32(self + 0x30) = call_f(f_0012F3C8, 0x16C4C0, 3, Num(-3.0500002f), Num(-0.61f));
    f32(self + 0x34) = call_f(f_0012F3C8, 0x16C4DC, 3, Num(3.0500002f), Num(0.61f));
    f32(self + 0x38) = call_f(f_0012F3C8, 0x16C4F8, 3, Num(0.61f), Num(1.5250001f)) + 1.905f;
    f32(self + 0x3C) = call_f(f_0012F3C8, 0x16C518, 3, Num(0.0f), Num(0.305f)) + 1.905f;
    f32(self + 0x28) = call_f(f_0012F3C8, 0x16C53C, 3, Num(0.8f), Num(2.0f));
    f32(self + 0x24) = f32(kRaceClock);
    return ret(self);
}
DECOMP_PORT(0016C3D0, 0)

static void decomp_0016C568(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10 = i32(0x3CD9D8);
    i32(self + 8) = b;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = -1;
    i32(self + 4) = -100;
    i32(self) = 0x3F7F00;
    call(f_0012FC58, 0x16C5B8, v10, 0);
    i32(self + 0x18) = 0;
    i32(self + 0x14) = 0;
    f32(self + 0x1C) = call_f(f_0012F3C8, 0x16C5E0, 3, Num(-8.001f), Num(-10.668f));
    i32(self + 0x20) = c == 1;
    return ret(self);
}
DECOMP_PORT(0016C568, 0)

static void decomp_0016C608(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6;
    int32_t v2 = 0x3F7DB8;
    int32_t v3 = i32(0x3CD9E0);
    i32(self + 8) = 0x3F7DB8;
    if (v3 == 0) {
        v6 = b & 1;
    } else {
        v6 = b & 1;
        if (v3 != self) {
            int32_t v7 = v3;
            for (;;) {
                v2 = i32(v7);
                int32_t v8 = v2;
                if (v2 == 0) break;
                if (v2 == self) {
                    v2 = i32(self);
                    i32(v7) = v2;
                    break;
                }
                v7 = v8;
            }
        } else {
            v2 = i32(self);
            i32(0x3CD9E0) = v2;
        }
    }
    if (v6 == 0) return ret(v2);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0016C608, 0)

static void decomp_0016C678(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15 = call_at(i32(i32(self) + 0x1C), 0x16C6A4, self, b, c);
    call(f_002A0F88, 0x16C6BC, b, c, v15, (int32_t)0xFFC0C0C0u);
    int32_t v26 = call(f_002A10C0, 0x16C6C4);
    int32_t v30 = i32(self + 0xC);
    int32_t v31 = c + v26 + 3;
    if (v30 != 0) v31 = call_at(i32(i32(v30) + 0x28), 0x16C6E8, v30, b + 0xA, v31);
    return ret(v31);
}
DECOMP_PORT(0016C678, 0)

static void decomp_0016C708(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_0016B958, 0x16C724, self, b);
    int32_t v12 = i32(self + 0xC);
    if (v12 != 0) v9 = call_at(i32(i32(v12) + 0x24), 0x16C740, v12, b);
    return ret(v9);
}
DECOMP_PORT(0016C708, 0)

static void decomp_0016C758(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0xC);
    int32_t v5 = 0;
    if (v4 != 0) v5 = call_at(i32(i32(v4) + 0x20), 0x16C77C, v4);
    return ret(v5);
}
DECOMP_PORT(0016C758, 0)

static void decomp_0016C790(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0xC);
    int32_t v5 = 0;
    if (v4 != 0) v5 = call_at(i32(i32(v4) + 0x10), 0x16C7B4, v4) != 0;
    return ret(v5);
}
DECOMP_PORT(0016C790, 0)

static void decomp_0016C7C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F7DC8;
    int32_t v12 = i32(self + 0xC);
    if (v12 != 0) {
        if (call_at(i32(i32(v12) + 0x14), 0x16C80C, v12, b) == 0) {
            i32(self + 0xC) = 0;
            return tail(frame, f_0016B9B0, self, b);
        }
        int32_t v20 = i32(self + 0xC);
        if (v20 == 0) {
            i32(self + 0xC) = 0;
            return tail(frame, f_0016B9B0, self, b);
        }
        call_at(i32(i32(v20) + 8), 0x16C830, v20, 3);
    }
    i32(self + 0xC) = 0;
    return tail(frame, f_0016B9B0, self, b);
}
DECOMP_PORT(0016C7C8, 0)

static void decomp_0016C858(void) {
    return ret(0);
}
DECOMP_PORT(0016C858, 0)

static void decomp_0016C860(void) {
    return ret(0);
}
DECOMP_PORT(0016C860, 0)

static void decomp_0016C868(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0016C868, 0)

static void decomp_0016C870(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0016C870, 0)

static void decomp_0016C878(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0016C878, 0)

static void decomp_0016C880(void) {
    return ret(0);
}
DECOMP_PORT(0016C880, 0)

static void decomp_0016C888(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0016DCC0, self - 0x14, b);
}
DECOMP_PORT(0016C888, 0)

static void decomp_0016C890(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = 1;
    if (i32(self + 0xC) == 1) {
        v2 = i32(self - 0xC);
        if (b == v2) {
            f32(self + 0x10) = f32(kRaceClock);
            v2 = 2;
            f32(self + 0x14) = call_f(f_0012F3C8, 0x16C8E4, 3, Num(0.8f), Num(2.0f));
            i32(self + 0xC) = 2;
        }
    }
    return ret(v2);
}
DECOMP_PORT(0016C890, 0)

static void decomp_0016C900(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    Num r13 = f32(c + 0x7C);
    Num r15 = f32(c + 0x1B64) * x0;
    Num r16 = f32(c + 0x88);
    Num r17 = f32(c + 0x90);
    f32(frame.sp) = r16;
    f32(frame.sp + 4) = r17;
    Num r19 = f32(c + 0x8C);
    Num r20 = r16 + r13 * r15;
    int32_t v22 = i32(b + 0x3C);
    int32_t v23 = i32(self + 0x14);
    f32(frame.sp + 0x20) = r20;
    int32_t v25 = v23 * 8;
    f32(frame.sp + 0x24) = r19 + f32(c + 0x80) * r15;
    Num r32 = f32(c + 0x84);
    f32(frame.sp + 0x10) = r20;
    Num r34 = r17 + r32 * r15;
    f32(frame.sp + 0x14) = r34;
    f32(frame.sp + 0x28) = r34;
    int32_t v39 = 0;
    if (call(f_00167FF0, 0x16C998, frame.sp + 0x10, frame.sp, v22 + v25, v22 + v25 + 8) != 0) {
        i32(self + 0x14) = i32(self + 0x14) + 1;
        v39 = 1;
    }
    return ret(v39);
}
DECOMP_PORT(0016C900, 0)

static void decomp_0016C9C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v17;
    for (;;) {
        v17 = call(f_0016C900, 0x16CA00, self, b, c, Num(0.5f));
        if (v17 == 0) return ret(v17);
    }
}
DECOMP_PORT(0016C9C8, kDiffNoResult)

static void decomp_0016CA20(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(0x3CD95C);
    i32(self + 0x14) = -1;
    i32(0x3CD95C) = v2 + 1;
    return ret(v2 + 1);
}
DECOMP_PORT(0016CA20, 0)

static void decomp_0016CA40(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v26;
    Num r8 = f32(kRaceClock);
    int32_t car = call(f_00179A08, 0x16CA64, i32(self + 0x34));
    if (f32(car + 0x1B64) < 8.888889f) {
        v26 = self;
    } else {
        v26 = self;
        if (call(f_0016E3B8, 0x16CAA0, self, r8) == 0) {
            v26 = self;
            if (call(f_0016E408, 0x16CAB4, self, i32(self + 8)) != 0) {
                v26 = self;
                if (call_at(i32(i32(self) + 0x10), 0x16CACC, self) == 0) {
                    int32_t v40 = call(f_0016E520, 0x16CADC, i32(self + 0x34));
                    v26 = self;
                    if (v40 == 0) return ret(v40);
                }
            }
        }
    }
    return tail(frame, f_00169FD0, v26);
}
DECOMP_PORT(0016CA40, kDiffNoResult)

static void decomp_0016CB10(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v153;
    int32_t v96;
    Num r14 = f32(kRaceClock);
    int32_t v20 = i32(i32(i32(self + 0x34) * 4 + 0xA8200) + 0x1E8) ^ 1;
    if (v20 != 0) {
        v20 = -1;
        if (call(f_0016E2E0, 0x16CB74, self, r14) != 0) {
            int32_t v27 = i32(self + 0x38);
            int32_t v28 = i32(self + 0x40);
            if (v27 != v20) {
                v96 = v27;
            } else {
                int32_t v29 = i32(v28);
                int32_t v37 = -1;
                if (50000.0f < f32(v28 + v29 * 4 + 4)) v37 = v29;
                if (v37 == v27) {
                    Num r39 = f32(self + 0x24);
                    if (call_f(f_0016E2D8, 0x16CBCC, self) < r14 - r39) {
                        int32_t v47 = i32(0x3CD170);
                        int32_t v49 = call(f_0013CEC8, 0x16CBEC, v47, i32(self + 0x34));
                        int32_t v55 = i32(v49 + i32(v47) * 8 + 0x20);
                        if (v55 != 0) {
                            int32_t v57 = i32(v55 + 0xC);
                            if (i32(self + 0x34) == v57) v57 = i32(v55 + 0x14);
                            v37 = v57;
                        }
                    }
                }
                int32_t v58 = 0;
                if (v37 > 0) {
                    int32_t v60 = i32(self + 0x34);
                    v58 = v60 == v37;
                    int32_t v65 = i32(v37 * 4 + kAiChaseTable);
                    if (v58 == 0 && v65 > 0) {
                        v58 = v60 == v65;
                        int32_t v69 = i32(v65 * 4 + kAiChaseTable);
                        if (v58 == 0 && v69 > 0) {
                            v58 = v60 == v69;
                            int32_t v73 = i32(v69 * 4 + kAiChaseTable);
                            if (v58 == 0) {
                                int32_t v74 = 4;
                                if (v73 > 0) {
                                    int32_t v75 = v73 * 4;
                                    for (;;) {
                                        v58 = v60 == v73;
                                        int32_t v78 = i32(v75 + kAiChaseTable);
                                        if (v58 != 0 || v78 <= 0) break;
                                        int32_t v80 = v74 + 1;
                                        v58 = v60 == v78;
                                        int32_t v83 = i32(v78 * 4 + kAiChaseTable);
                                        if (v58 != 0 || v83 <= 0) break;
                                        v58 = v60 == v83;
                                        int32_t v88 = i32(v83 * 4 + kAiChaseTable);
                                        if (v58 != 0 || v88 <= 0) break;
                                        v58 = v60 == v88;
                                        v73 = i32(v88 * 4 + kAiChaseTable);
                                        if (v58 != 0) break;
                                        v74 = v80 + 3;
                                        if (v73 <= 0) break;
                                        v75 = v73 * 4;
                                        if (v74 >= 0x80) break;
                                    }
                                }
                            }
                        }
                    }
                }
                v96 = v58 != 0 ? -1 : v37;
            }
            v20 = 0x3D0000;
            if (v96 >= 0) {
                int32_t v99 = 1;
                int32_t v100 = call(f_0013CEC8, 0x16CD38, i32(v20 - 0x2E90), i32(self + 0x34));
                call(f_0013CD00, 0x16CD50, i32(v100 + v96 * 4 + 0x20), i32(self + 0x34), frame.sp);
                Num r111 = f32(frame.sp + 4);
                if (!(abs(r111) < 32.004f)) v99 = 0;
                v20 = call(f_0016E408, 0x16CD80, self, v96);
                if (v99 != 0) {
                    int32_t v122 = v20 == 0;
                    v20 = 1;
                    if (v122 == 0) {
                        i32(self + 0x20) = v20;
                        int32_t v126 = i32(0x3CD9FC);
                        if (!(0.0f < r111)) v126 += 0x48;
                        int32_t v127 = call(f_0016CE58, 0x16CDB8, v126);
                        int32_t v132 = call_at(v127, 0x16CDC0, v96);
                        int32_t v136 = i32(self + 0x20);
                        int32_t v138 = self;
                        if (v136 != i32(self + 0x10)) {
                            int32_t v139 = i32(self + 0xC);
                            if (v139 != 0) call_at(i32(i32(v139) + 0x1C), 0x16CDF0, v139);
                            if (v132 == 0) {
                                v153 = i32(self + 0xC);
                            } else {
                                call_at(i32(i32(v132) + 0x1C), 0x16CE08, v132);
                                v153 = i32(self + 0xC);
                            }
                            i32(self + 0xC) = call(f_00168398, 0x16CE20, v153, i32(self + 8), v132, Num(3.0f));
                            i32(self + 0x10) = v136;
                            v138 = self;
                        }
                        v20 = call(f_0016C0B0, 0x16CE34, v138, v96);
                    }
                }
            }
        }
    } else {
        f32(self + 0x24) = r14;
    }
    return ret(v20);
}
DECOMP_PORT(0016CB10, kDiffNoResult)

static void decomp_0016CE58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t roll;
    int32_t v11;
    int32_t i;
    int32_t v15;
    int32_t v17;
    int32_t v18;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    roll = call(f_0012F4F0, 0x16CE74, 3, i32(self + 0x40));
    v11 = i32(self + 0x44);
    i = 0;
    if (v11 > 0) {
        v15 = roll - i32(self + 4);
        if (v15 >= 0) {
            v17 = self + 4;
            v18 = 0;
            for (;;) {
                ++i;
                v17 += 8;
                v18 += 8;
                if (i >= v11) {
                    v23 = i * 8;
                    goto L16CED8;
                }
                v15 -= i32(v17);
                v21 = v18;
                if (v15 < 0) {
                    v22 = self + v21;
                    return ret(i32(v22));
                }
            }
        }
    }
    v23 = 0;
L16CED8:
    v22 = self + v23;
    return ret(i32(v22));
}
DECOMP_PORT(0016CE58, kDiffNoResult)

static void decomp_0016CEF0(void) {
    return ret(1);
}
DECOMP_PORT(0016CEF0, 0)

static void decomp_0016CEF8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x14) == 2);
}
DECOMP_PORT(0016CEF8, 0)

static void decomp_0016CF08(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v132;
    int32_t v27;
    int32_t v159;
    int32_t v33;
    int32_t v46;
    int32_t v47;
    int32_t v48;
    int32_t v172;
    int32_t v173;
    int32_t v51;
    Num r52;
    int32_t v176;
    Num r56;
    int32_t v58;
    Num r59;
    int32_t v63;
    int32_t v190;
    int32_t v68;
    int32_t v81;
    int32_t v82;
    int32_t v85;
    int32_t v223;
    int32_t v99;
    int32_t v127;
    v27 = call(f_0013CEC8, 0x16CF5C, i32(0x3CD170), d);
    v33 = i32(v27 + e * 4 + 0x20);
    i32(frame.sp) = v33;
    if (v33 == 0) {
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 4);
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
    } else {
        call(f_0013CD00, 0x16CF84, v33, d, frame.sp + 4);
        call(f_0013CC70, 0x16CF94, v33, d, frame.sp + 0xC);
        v46 = i32(v33 + 0xC);
        if (d != v46) {
            v47 = i32(v33 + 0x10);
        } else {
            v47 = i32(v33 + 8);
        }
        i32(frame.sp + 0x14) = v47;
        v48 = v46;
        if (d == v48) v48 = i32(v33 + 0x14);
        i32(frame.sp + 0x18) = v48;
    }
    v51 = i32(frame.sp);
    r52 = f32(frame.sp + 0x10);
    if (v51 != 0) {
        r56 = f32(frame.sp + 8);
        v58 = i32(self + 0x14);
        r59 = r56 + r52 * 0.5f;
        if (v58 == 1) {
            if (i32(self + 0x10) != 1) {
                v159 = call(f_0016A5E0, 0x16D180);
                v172 = call(f_0016DD38, 0x16D1A0, v159, Num(3.81f), Num(16.002f));
                v173 = i32(self + 0x14);
                if (v172 == 0) v172 = 0x3CD920;
                if (v173 != i32(self + 0x10)) {
                    v176 = i32(self + 0xC);
                    if (v176 != 0) call_at(i32(i32(v176) + 0x1C), 0x16D1E0, v176);
                    if (v172 == 0) {
                        v190 = i32(self + 0xC);
                    } else {
                        call_at(i32(i32(v172) + 0x1C), 0x16D1F8, v172);
                        v190 = i32(self + 0xC);
                    }
                    i32(self + 0xC) = call(f_00168398, 0x16D214, v190, i32(self + 8), v172, Num(0.4f));
                    i32(self + 0x10) = v173;
                }
            }
            if (!(r59 < -5.334f) && !(10.668f < r59)) {
                if (!(5.334f < r59)) {
                    v63 = i32(self + 0xC);
                    goto L16D2F8;
                }
                i32(self + 0x14) = 0;
            } else {
                i32(self + 0x14) = 2;
            }
        } else {
            if (v58 >= 2) {
                if (v58 != 2) {
                    v63 = i32(self + 0xC);
                    goto L16D2F8;
                }
                v127 = i32(self + 0x10);
                if (v127 != 2 && v127 != 2) {
                    v132 = i32(self + 0xC);
                    if (v132 != 0) call_at(i32(i32(v132) + 0x1C), 0x16D2C0, v132);
                    call_at(i32(i32(0x3CD920) + 0x1C), 0x16D2D4, 0x3CD920);
                    i32(self + 0xC) = call(f_00168398, 0x16D2EC, i32(self + 0xC), i32(self + 8), 0x3CD920, Num(2.0f));
                    i32(self + 0x10) = v58;
                }
            } else {
                if (v58 != 0) {
                    v63 = i32(self + 0xC);
                    goto L16D2F8;
                }
                if (i32(self + 0x10) != 0) {
                    v68 = call(f_0016A8F0, 0x16D04C);
                    v81 = call(f_0016E1C8, 0x16D06C, v68, e, Num(3.2004f), Num(-1.0f));
                    v82 = i32(self + 0x14);
                    if (v81 == 0) v81 = 0x3CD920;
                    r56 = f32(frame.sp + 8);
                    if (v82 != i32(self + 0x10)) {
                        v85 = i32(self + 0xC);
                        if (v85 != 0) call_at(i32(i32(v85) + 0x1C), 0x16D0A8, v85);
                        if (v81 == 0) {
                            v99 = i32(self + 0xC);
                        } else {
                            call_at(i32(i32(v81) + 0x1C), 0x16D0C0, v81);
                            v99 = i32(self + 0xC);
                        }
                        i32(self + 0xC) = call(f_00168398, 0x16D0D8, v99, i32(self + 8), v81, Num(2.0f));
                        i32(self + 0x10) = v82;
                        r56 = f32(frame.sp + 8);
                    }
                    r52 = f32(frame.sp + 0x10);
                }
                if (!(abs(r56 + r52 * 0.5f - 3.2004f) < 0.1524f)) {
                    v63 = i32(self + 0xC);
                    goto L16D2F8;
                }
                if (-1.3333334f < r52) i32(self + 0x14) = 1;
            }
        }
        v63 = i32(self + 0xC);
L16D2F8:
        call_at(i32(i32(v63) + 0xC), 0x16D318, v63, b, c, d, i32(self + 8), f);
        v223 = i32(self + 0xC);
        v51 = call_at(i32(i32(v223) + 0x18), 0x16D32C, v223);
        i32(self + 0xC) = v51;
    }
    return ret(v51);
}
DECOMP_PORT(0016CF08, 0)

static void decomp_0016D360(void) {
    return ret(0x3F7A80 /* "Spinner" */);
}
DECOMP_PORT(0016D360, 0)

static void decomp_0016D370(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_0016C7C8, 0x16D390, self, 0);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_0016A100, self);
}
DECOMP_PORT(0016D370, 0)

static void decomp_0016D3C0(void) {
    return ret(1);
}
DECOMP_PORT(0016D3C0, 0)

static void decomp_0016D3C8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x14) == 2);
}
DECOMP_PORT(0016D3C8, 0)

static void decomp_0016D3D8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v129;
    int32_t v26;
    int32_t v156;
    int32_t v32;
    int32_t v166;
    int32_t v167;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    Num r170;
    int32_t v171;
    int32_t v52;
    int32_t v53;
    int32_t v58;
    int32_t v185;
    int32_t v63;
    int32_t v77;
    int32_t v78;
    int32_t v81;
    int32_t v95;
    int32_t v223;
    int32_t v124;
    v26 = call(f_0013CEC8, 0x16D428, i32(0x3CD170), d);
    v32 = i32(v26 + e * 4 + 0x20);
    i32(frame.sp) = v32;
    if (v32 == 0) {
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 4);
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
    } else {
        call(f_0013CD00, 0x16D450, v32, d, frame.sp + 4);
        call(f_0013CC70, 0x16D460, v32, d, frame.sp + 0xC);
        v45 = i32(v32 + 0xC);
        if (d != v45) {
            v46 = i32(v32 + 0x10);
        } else {
            v46 = i32(v32 + 8);
        }
        i32(frame.sp + 0x14) = v46;
        v47 = v45;
        if (d == v47) v47 = i32(v32 + 0x14);
        i32(frame.sp + 0x18) = v47;
    }
    v52 = 1;
    if (i32(frame.sp) != 0) {
        v53 = i32(self + 0x14);
        if (v53 == v52) {
            if (i32(self + 0x10) != 1) {
                v156 = call(f_0016A5E0, 0x16D610);
                v166 = call(f_0016DD38, 0x16D624, v156, Num(0.0f), Num(15.25f));
                v167 = i32(self + 0x14);
                if (v166 == 0) v166 = 0x3CD920;
                r170 = f32(frame.sp + 8);
                if (v167 == i32(self + 0x10)) goto L16D69C;
                v171 = i32(self + 0xC);
                if (v171 != 0) call_at(i32(i32(v171) + 0x1C), 0x16D660, v171);
                if (v166 == 0) {
                    v185 = i32(self + 0xC);
                } else {
                    call_at(i32(i32(v166) + 0x1C), 0x16D678, v166);
                    v185 = i32(self + 0xC);
                }
                i32(self + 0xC) = call(f_00168398, 0x16D690, v185, i32(self + 8), v166, Num(2.0f));
                i32(self + 0x10) = v167;
            }
            r170 = f32(frame.sp + 8);
L16D69C:
            if (r170 < 2.667f) {
                i32(self + 0x14) = 0;
            } else if (r170 < 8.001f && abs(f32(frame.sp + 0x10)) < 1.3333334f) {
                i32(self + 0x14) = 0;
            } else if (21.336f < r170) i32(self + 0x14) = 2;
        } else {
            if (v53 >= 2) {
                if (v53 != 2) {
                    v58 = i32(self + 0xC);
                    goto L16D7A0;
                }
                v124 = i32(self + 0x10);
                if (v124 != 2 && v124 != 2) {
                    v129 = i32(self + 0xC);
                    if (v129 != 0) call_at(i32(i32(v129) + 0x1C), 0x16D764, v129);
                    call_at(i32(i32(0x3CD920) + 0x1C), 0x16D77C, 0x3CD920);
                    i32(self + 0xC) = call(f_00168398, 0x16D794, i32(self + 0xC), i32(self + 8), 0x3CD920, Num(2.0f));
                    i32(self + 0x10) = v53;
                }
            } else {
                if (v53 != 0) {
                    v58 = i32(self + 0xC);
                    goto L16D7A0;
                }
                if (i32(self + 0x10) != 0) {
                    v63 = call(f_0016A8F0, 0x16D500);
                    v77 = call(f_0016E1C8, 0x16D524, v63, e, Num(16.002f), Num(8.001f));
                    v78 = i32(self + 0x14);
                    if (v77 == 0) v77 = 0x3CD920;
                    if (v78 != i32(self + 0x10)) {
                        v81 = i32(self + 0xC);
                        if (v81 != 0) call_at(i32(i32(v81) + 0x1C), 0x16D560, v81);
                        if (v77 == 0) {
                            v95 = i32(self + 0xC);
                        } else {
                            call_at(i32(i32(v77) + 0x1C), 0x16D578, v77);
                            v95 = i32(self + 0xC);
                        }
                        i32(self + 0xC) = call(f_00168398, 0x16D590, v95, i32(self + 8), v77, Num(2.0f));
                        i32(self + 0x10) = v78;
                    }
                }
                if (abs(f32(frame.sp + 8) + f32(frame.sp + 0x10) * 0.5f - 16.002f) < 0.1524f) i32(self + 0x14) = 1;
            }
        }
        v58 = i32(self + 0xC);
L16D7A0:
        call_at(i32(i32(v58) + 0xC), 0x16D7C0, v58, b, c, d, i32(self + 8), f);
        v223 = i32(self + 0xC);
        v52 = call_at(i32(i32(v223) + 0x18), 0x16D7D4, v223);
        i32(self + 0xC) = v52;
    }
    return ret(v52);
}
DECOMP_PORT(0016D3D8, 0)

static void decomp_0016D808(void) {
    return ret(0x3F7A50 /* "RearEnder" */);
}
DECOMP_PORT(0016D808, 0)

static void decomp_0016D818(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_0016C7C8, 0x16D838, self, 0);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_0016A280, self);
}
DECOMP_PORT(0016D818, 0)

static void decomp_0016D868(void) {
    return ret(1);
}
DECOMP_PORT(0016D868, 0)

static void decomp_0016D870(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v128;
    int32_t v129;
    int32_t v134;
    int32_t v148;
    int32_t v25;
    int32_t v26;
    int32_t v32;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v176;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v57;
    int32_t v187;
    int32_t v188;
    int32_t v62;
    int32_t v191;
    int32_t v73;
    int32_t v74;
    int32_t v77;
    int32_t v78;
    int32_t v205;
    int32_t v92;
    int32_t v226;
    int32_t v230;
    int32_t v233;
    int32_t v118;
    v25 = i32(0x3CD170);
    i32(self + 0x18) = d;
    v26 = call(f_0013CEC8, 0x16D8C4, v25, d);
    v32 = i32(v26 + e * 4 + 0x20);
    i32(frame.sp) = v32;
    if (v32 == 0) {
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 4);
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
    } else {
        call(f_0013CD00, 0x16D8EC, v32, d, frame.sp + 4);
        call(f_0013CC70, 0x16D8FC, v32, d, frame.sp + 0xC);
        v45 = i32(v32 + 0xC);
        if (d != v45) {
            v46 = i32(v32 + 0x10);
        } else {
            v46 = i32(v32 + 8);
        }
        i32(frame.sp + 0x14) = v46;
        v47 = v45;
        if (d == v47) v47 = i32(v32 + 0x14);
        i32(frame.sp + 0x18) = v47;
    }
    v50 = i32(frame.sp);
    v51 = 1;
    if (v50 != 0) {
        v52 = i32(self + 0x20);
        if (v52 == v51) {
            if (i32(self + 0x10) != 1) {
                v176 = call(f_0016A5E0, 0x16DA88);
                v187 = call(f_0016DD38, 0x16DAA0, v176, Num(3.0f), Num(15.0f));
                v188 = i32(self + 0x20);
                if (v187 == 0) v187 = 0x3CD920;
                v50 = i32(frame.sp);
                if (v188 != i32(self + 0x10)) {
                    v191 = i32(self + 0xC);
                    if (v191 != 0) call_at(i32(i32(v191) + 0x1C), 0x16DAE0, v191);
                    if (v187 == 0) {
                        v205 = i32(self + 0xC);
                    } else {
                        call_at(i32(i32(v187) + 0x1C), 0x16DAF8, v187);
                        v205 = i32(self + 0xC);
                    }
                    i32(self + 0xC) = call(f_00168398, 0x16DB14, v205, i32(self + 8), v187, Num(0.2f));
                    i32(self + 0x10) = v188;
                    v50 = i32(frame.sp);
                }
            }
            if (i32(v50) != 0) {
                v57 = i32(self + 0xC);
                goto L16DC2C;
            }
            i32(self + 0x20) = 0;
        } else {
            if (v52 >= 2) {
                if (v52 != 2) {
                    v57 = i32(self + 0xC);
                    goto L16DC2C;
                }
                if (i32(self + 0x10) != 2) {
                    v118 = call(f_0016AA28, 0x16DB4C);
                    v128 = call(f_0016E280, 0x16DB60, v118, Num(1.83f));
                    v129 = i32(self + 0x20);
                    if (v128 == 0) v128 = 0x3CD920;
                    if (v129 != i32(self + 0x10)) {
                        v134 = i32(self + 0xC);
                        if (v134 != 0) call_at(i32(i32(v134) + 0x1C), 0x16DBA0, v134);
                        if (v128 == 0) {
                            v148 = i32(self + 0xC);
                        } else {
                            call_at(i32(i32(v128) + 0x1C), 0x16DBB8, v128);
                            v148 = i32(self + 0xC);
                        }
                        i32(self + 0xC) = call(f_00168398, 0x16DBD4, v148, i32(self + 8), v128, Num(0.6f));
                        i32(self + 0x10) = v129;
                    }
                }
                if (f32(self + 0x28) < f32(kRaceClock) - f32(self + 0x24) && call(f_0016E598, 0x16DC08, self, frame.sp) != 0) {
                    i32(self + 0x20) = 1;
                } else if (i32(i32(frame.sp)) == 0) i32(self + 0x20) = 0;
            } else {
                if (v52 != 0) {
                    v57 = i32(self + 0xC);
                    goto L16DC2C;
                }
                if (i32(self + 0x10) != 0) {
                    v62 = call(f_0016A8F0, 0x16D99C);
                    v73 = call(f_0016E1C8, 0x16D9B4, v62, e, Num(0.0f), Num(-1.0f));
                    v74 = i32(self + 0x20);
                    if (v73 == 0) v73 = 0x3CD920;
                    v77 = self;
                    if (v74 == i32(self + 0x10)) goto L16DA2C;
                    v78 = i32(self + 0xC);
                    if (v78 != 0) call_at(i32(i32(v78) + 0x1C), 0x16D9F0, v78);
                    if (v73 == 0) {
                        v92 = i32(self + 0xC);
                    } else {
                        call_at(i32(i32(v73) + 0x1C), 0x16DA08, v73);
                        v92 = i32(self + 0xC);
                    }
                    i32(self + 0xC) = call(f_00168398, 0x16DA20, v92, i32(self + 8), v73, Num(1.0f));
                    i32(self + 0x10) = v74;
                }
                v77 = self;
L16DA2C:
                if (call(f_0016E598, 0x16DA34, v77, frame.sp) != 0 && 1.0f < f32(kRaceClock) - f32(self + 0x24)) i32(self + 0x20) = 1;
            }
        }
        v57 = i32(self + 0xC);
L16DC2C:
        call_at(i32(i32(v57) + 0xC), 0x16DC4C, v57, b, c, d, i32(self + 8), f);
        v226 = i32(self + 0xC);
        v230 = call_at(i32(i32(v226) + 0x18), 0x16DC60, v226);
        v233 = i32(frame.sp);
        i32(self + 0xC) = v230;
        v51 = i32(v233);
        if (v51 != 0) {
            v51 = i32(f) | 1;
            i32(f) = v51;
        }
    }
    return ret(v51);
}
DECOMP_PORT(0016D870, 0)

static void decomp_0016DCB0(void) {
    return ret(0x3F7A28 /* "Checker" */);
}
DECOMP_PORT(0016DCB0, 0)

static void decomp_0016DCC0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x1C) = 0x3F7EC0;
    i32(self) = 0x3F7ED0;
    call(f_0016C608, 0x16DCFC, self + 0x14, 0);
    int32_t v20 = call(f_0016C7C8, 0x16DD08, self, 0);
    if ((b & 1) == 0) return ret(v20);
    return tail(frame, f_0016A400, self);
}
DECOMP_PORT(0016DCC0, 0)

static void decomp_0016DD38(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v13 = i32(0x3CD9D0);
    i32(self) = 0x3F7F30;
    call(f_0012FC58, 0x16DD74, v13, 0);
    f32(self + 4) = x0;
    f32(self + 8) = x1;
    i32(self + 0xC) = 0;
    return ret(self);
}
DECOMP_PORT(0016DD38, 0)

static void decomp_0016DDA0(void) {
    return ret(1);
}
DECOMP_PORT(0016DDA0, 0)

static void decomp_0016DDA8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x14) == 2);
}
DECOMP_PORT(0016DDA8, 0)

static void decomp_0016DDB8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v141;
    int32_t v27;
    Num r159;
    int32_t v33;
    int32_t driver;
    int32_t v170;
    int32_t v46;
    int32_t v47;
    int32_t v48;
    int32_t v51;
    int32_t v53;
    int32_t v55;
    int32_t v57;
    int32_t v187;
    int32_t v61;
    int32_t v62;
    int32_t v69;
    int32_t v70;
    int32_t v74;
    int32_t v81;
    Num r107;
    int32_t v110;
    int32_t v122;
    int32_t v123;
    Num r126;
    int32_t v127;
    v27 = call(f_0013CEC8, 0x16DE0C, i32(0x3CD170), d);
    v33 = i32(v27 + e * 4 + 0x20);
    i32(frame.sp) = v33;
    if (v33 == 0) {
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 4);
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
    } else {
        call(f_0013CD00, 0x16DE34, v33, d, frame.sp + 4);
        call(f_0013CC70, 0x16DE44, v33, d, frame.sp + 0xC);
        v46 = i32(v33 + 0xC);
        if (d != v46) {
            v47 = i32(v33 + 0x10);
        } else {
            v47 = i32(v33 + 8);
        }
        i32(frame.sp + 0x14) = v47;
        v48 = v46;
        if (d == v48) v48 = i32(v33 + 0x14);
        i32(frame.sp + 0x18) = v48;
    }
    v51 = i32(frame.sp);
    if (v51 != 0) {
        v53 = i32(self + 0x14);
        if (v53 == 0) {
            if (i32(self + 0x10) != 0) {
                r107 = f32(self + 0x1C);
                v110 = call(f_0016A8F0, 0x16DED4);
                v122 = call(f_0016E1C8, 0x16DEF0, v110, e, r107, Num(6.6675f));
                v123 = i32(self + 0x14);
                if (v122 == 0) v122 = 0x3CD920;
                r126 = f32(frame.sp + 8);
                if (v123 == i32(self + 0x10)) goto L16DF6C;
                v127 = i32(self + 0xC);
                if (v127 != 0) call_at(i32(i32(v127) + 0x1C), 0x16DF30, v127);
                if (v122 == 0) {
                    v141 = i32(self + 0xC);
                } else {
                    call_at(i32(i32(v122) + 0x1C), 0x16DF48, v122);
                    v141 = i32(self + 0xC);
                }
                i32(self + 0xC) = call(f_00168398, 0x16DF60, v141, i32(self + 8), v122, Num(1.0f));
                i32(self + 0x10) = v123;
            }
            r126 = f32(frame.sp + 8);
L16DF6C:
            if (!(abs(r126 - f32(self + 0x1C)) < 0.61f)) {
                driver = call(f_001BBEE8, 0x16DFBC, d);
                v170 = call_at(i32(i32(driver) + 0x10), 0x16DFD0, driver);
                if (i32(v170 + 4) < 4) i32(self + 0x14) = 2;
            } else {
                r159 = f32(kRaceClock);
                i32(self + 0x14) = 1;
                f32(self + 0x18) = r159 + 1.0f;
            }
        } else {
            if (v53 != 1) {
                v55 = i32(self + 0xC);
                goto L16E0EC;
            }
            v57 = i32(self + 0x10);
            if (i32(self + 0x20) == 0) {
                if (v57 == 1) goto L16E0A4;
                v61 = 0x3CD938;
                if (v57 == 1) goto L16E0A4;
                v74 = i32(self + 0xC);
                if (v74 != 0) call_at(i32(i32(v74) + 0x1C), 0x16E06C, v74);
                v81 = i32(0x3CD938);
                if (v61 == 0) goto L16E084;
                v70 = i32(v81 + 0x1C);
            } else {
                if (v57 == 1) goto L16E0A4;
                v61 = 0x3CD940;
                if (v57 == 1) goto L16E0A4;
                v62 = i32(self + 0xC);
                if (v62 != 0) call_at(i32(i32(v62) + 0x1C), 0x16E024, v62);
                v69 = i32(0x3CD940);
                if (v61 == 0) goto L16E084;
                v70 = i32(v69 + 0x1C);
            }
            call_at(v70, 0x16E084, v61);
L16E084:
            i32(self + 0xC) = call(f_00168398, 0x16E09C, i32(self + 0xC), i32(self + 8), v61, Num(1.0f));
            i32(self + 0x10) = v53;
L16E0A4:
            if (-3.7338f < f32(frame.sp + 8) || f32(self + 0x18) < f32(kRaceClock)) i32(self + 0x14) = 2;
        }
        v55 = i32(self + 0xC);
L16E0EC:
        call_at(i32(i32(v55) + 0xC), 0x16E10C, v55, b, c, d, i32(self + 8), f);
        v187 = i32(self + 0xC);
        v51 = call_at(i32(i32(v187) + 0x18), 0x16E120, v187);
        i32(self + 0xC) = v51;
    }
    return ret(v51);
}
DECOMP_PORT(0016DDB8, 0)

static void decomp_0016E158(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x20) == 0) return ret(0x3F79E0 /* "Slow-Blocker" */);
    return ret(0x3F79D0 /* "Stop-Blocker" */);
}
DECOMP_PORT(0016E158, 0)

static void decomp_0016E178(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_0016C7C8, 0x16E198, self, 0);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_0016A6B8, self);
}
DECOMP_PORT(0016E178, 0)

static void decomp_0016E1C8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v12 = i32(0x3CD9E4);
    i32(self + 8) = b;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = -1;
    i32(self + 4) = -100;
    i32(self) = 0x3F7F60;
    call(f_0012FC58, 0x16E220, v12, 0);
    f32(self + 0x14) = x0;
    f32(self + 0x18) = x1;
    if (x1 < 5.334f) f32(self + 0x18) = call_f(f_0012F3C8, 0x16E260, 3, Num(10.668f), Num(16.002f));
    return ret(self);
}
DECOMP_PORT(0016E1C8, 0)

static void decomp_0016E280(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v10 = i32(0x3CD9EC);
    i32(self) = 0x3F7F90;
    call(f_0012FC58, 0x16E2B4, v10, 0);
    f32(self + 8) = x0;
    i32(self + 4) = 0;
    return ret(self);
}
DECOMP_PORT(0016E280, 0)

static void decomp_0016E2D8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x30));
}
DECOMP_PORT(0016E2D8, kDiffFloatRet | kDiffNoResult)

static void decomp_0016E2E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v17;
    Num r11 = call_f(f_0016EF48, 0x16E2FC, self);
    if (r11 < x0 - f32(self + 0x24)) {
        v17 = 0;
        int32_t v18 = i32(self + 0x34);
        int32_t v23 = i32(v18 * 4 + 0xA8200);
        if (v23 != 0) {
            int32_t v28 = 0;
            if (i32(v23 + 0x238) != 0) {
                if (v23 != 0) if (i32(v23 + 0x238) != 0 && v23 != 0) v28 = i32(v23 + 0x23C) != 0;
                if (v28 == 0) v17 = i32(i32(v18 * 4 + 0xA8200) + 0x1E8) != 1;
            }
        }
    } else {
        v17 = 0;
    }
    return ret(v17);
}
DECOMP_PORT(0016E2E0, 0)

static void decomp_0016E3B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r11 = call_f(f_0016EF50, 0x16E3D4, self);
    int32_t v15 = 1;
    if (!(r11 < x0 - f32(self + 0x24))) v15 = 0;
    return ret(v15);
}
DECOMP_PORT(0016E3B8, 0)

static void decomp_0016E408(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v65;
    int32_t v70;
    int32_t contest_car;
    int32_t v74;
    int32_t v12;
    int32_t car;
    int32_t v47;
    int32_t v52;
    int32_t v55;
    int32_t contest_car2;
    int32_t v31;
    v12 = 0;
    car = call(f_00179A08, 0x16E434, b);
    if (8.888889f < f32(car + 0x1B64)) {
        if (call(f_0016E568, 0x16E460, b) != 0) {
            v31 = i32(b * 4 + 0xA8200);
            v32 = i32(v31);
            v12 = 0;
            if (call_at(i32(v32 + 0x64), 0x16E488, v31, v32) != 0) goto L16E498;
        }
        v12 = 1;
    }
L16E498:
    contest_car = call(f_001BBED0, 0x16E4A0, b);
    v47 = call_at(i32(i32(contest_car) + 0x10), 0x16E4B4, contest_car);
    v52 = call(f_00138E90, 0x16E4C0, b, i32(v47 + 0x74));
    v55 = i32(self + 0x34);
    contest_car2 = call(f_001BBED0, 0x16E4D0, v55);
    v65 = call_at(i32(i32(contest_car2) + 0x10), 0x16E4E4, contest_car2);
    v70 = call(f_00138E90, 0x16E4F0, v55, i32(v65 + 0x74));
    v74 = 0;
    if (v12 != 0) v74 = v52 == v70;
    return ret(v74);
}
DECOMP_PORT(0016E408, 0)

static void decomp_0016E520(void) {
    const int32_t self = arg(0);
    int32_t v4 = 0;
    int32_t v6 = i32(self * 4 + 0xA8200);
    if (v6 != 0) if (i32(v6 + 0x238) != 0 && v6 != 0) v4 = i32(v6 + 0x23C) != 0;
    return ret(v4);
}
DECOMP_PORT(0016E520, 0)

static void decomp_0016E568(void) {
    const int32_t self = arg(0);
    int32_t v5 = i32(self * 4 + 0xA8200);
    int32_t v6 = 0;
    if (v5 != 0) v6 = i32(v5 + 0x238) != 0;
    return ret(v6);
}
DECOMP_PORT(0016E568, 0)

static void decomp_0016E598(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r1 = f32(b + 8);
    int32_t v5 = 0;
    if (f32(self + 0x30) < r1 && r1 < f32(self + 0x34)) v5 = i32(i32(b)) != 0;
    return ret(v5);
}
DECOMP_PORT(0016E598, 0)

static void decomp_0016E5D8(void) {
    return ret(1);
}
DECOMP_PORT(0016E5D8, 0)

static void decomp_0016E5E0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v48;
    int32_t v28 = call(f_0013CEC8, 0x16E638, i32(0x3CD170), d);
    int32_t v34 = i32(v28 + e * 4 + 0x20);
    i32(frame.sp) = v34;
    if (v34 == 0) {
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 4);
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
    } else {
        call(f_0013CD00, 0x16E660, v34, d, frame.sp + 4);
        call(f_0013CC70, 0x16E670, v34, d, frame.sp + 0xC);
        int32_t v47 = i32(v34 + 0xC);
        if (d != v47) {
            v48 = i32(v34 + 0x10);
        } else {
            v48 = i32(v34 + 8);
        }
        i32(frame.sp + 0x14) = v48;
        int32_t v49 = v47;
        if (d == v49) v49 = i32(v34 + 0x14);
        i32(frame.sp + 0x18) = v49;
    }
    int32_t v52 = i32(frame.sp);
    if (v52 != 0) {
        Num r57 = f32(frame.sp + 4);
        if (f32(self + 0xC) == 0.0f) {
            if (!(0.0f < r57)) {
                f32(self + 0xC) = -1.0f;
            } else {
                f32(self + 0xC) = 1.0f;
            }
        }
        Num r63 = f32(frame.sp + 8);
        Num r66 = f32(self + 8);
        int32_t contest_car = call(f_001BBED0, 0x16E72C, d);
        int32_t v76 = call_at(i32(i32(contest_car) + 0x18), 0x16E740, contest_car);
        int32_t v82 = call(f_0013CEC8, 0x16E750, i32(0x3CD170), e);
        Num r95 = f32(v82) + f32(self + 0xC) * f32(self + 4);
        call(f_0013A080, 0x16E780, v76, c, frame.sp + 0x20, 0, 0, Num(r66 - min(r63, 0.0f)));
        Num r101 = f32(frame.sp + 0x24);
        Num r102 = -f32(frame.sp + 0x20);
        Num r103 = f32(c);
        Num r105 = f32(c + 4);
        int32_t v106 = i32(0x3CD170);
        f32(frame.sp + 0x20) = r101;
        f32(frame.sp + 0x24) = r102;
        f32(c) = r103 + r101 * r95;
        f32(c + 4) = r105 + r102 * r95;
        int32_t v110 = call(f_0013CEC8, 0x16E7C0, v106, e);
        Num r113 = f32(v110 + 0xC);
        i32(f) = 0xAC;
        f32(b) = r113 + 8.888889f;
        v52 = 0xAF;
        if (f32(self + 4) < 1.0f) i32(f) = v52;
    }
    return ret(v52);
}
DECOMP_PORT(0016E5E0, 0)

static void decomp_0016E838(void) {
    return ret(0x3F7A00 /* "Rammer" */);
}
DECOMP_PORT(0016E838, 0)

static void decomp_0016E848(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_0016B9B0, 0x16E868, self, 0);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_0016A580, self);
}
DECOMP_PORT(0016E848, 0)

static void decomp_0016E898(void) {
    return ret(1);
}
DECOMP_PORT(0016E898, 0)

static void decomp_0016E8A0(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v133;
    int32_t v137;
    Num r140;
    int32_t v28;
    Num r156;
    int32_t v34;
    Num r167;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    int32_t v52;
    Num r53;
    int32_t v62;
    int32_t v72;
    int32_t v74;
    int32_t v75;
    int32_t v89;
    int32_t v100;
    v28 = call(f_0013CEC8, 0x16E8F8, i32(0x3CD170), d);
    v34 = i32(v28 + e * 4 + 0x20);
    i32(frame.sp) = v34;
    if (v34 == 0) {
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 4);
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
    } else {
        call(f_0013CD00, 0x16E920, v34, d, frame.sp + 4);
        call(f_0013CC70, 0x16E930, v34, d, frame.sp + 0xC);
        v47 = i32(v34 + 0xC);
        if (d != v47) {
            v48 = i32(v34 + 0x10);
        } else {
            v48 = i32(v34 + 8);
        }
        i32(frame.sp + 0x14) = v48;
        v49 = v47;
        if (d == v49) v49 = i32(v34 + 0x14);
        i32(frame.sp + 0x18) = v49;
    }
    v52 = i32(frame.sp);
    r53 = f32(frame.sp + 8);
    if (v52 != 0) {
        if (!(abs(r53) < f32(self + 0x18))) {
            if (i32(self + 0x10) != 1) {
                v100 = i32(self + 0xC);
                if (v100 != 0) call_at(i32(i32(v100) + 0x1C), 0x16EA70, v100);
                call_at(i32(i32(0x3CD928) + 0x1C), 0x16EA84, 0x3CD928);
                i32(self + 0xC) = call(f_00168398, 0x16EA9C, i32(self + 0xC), i32(self + 8), 0x3CD928, Num(2.0f));
                i32(self + 0x10) = 1;
            }
        } else {
            if (i32(self + 0x10) != 0) {
                v62 = call(f_0016AA28, 0x16E9B8);
                v72 = call(f_0016E280, 0x16E9CC, v62, Num(0.915f));
                if (v72 != 0) {
                    v74 = i32(self + 0x10);
                } else {
                    v72 = 0x3CD920;
                    v74 = i32(self + 0x10);
                }
                v75 = i32(self + 0xC);
                if (v74 == 0) goto L16EAA8;
                if (v75 != 0) call_at(i32(i32(v75) + 0x1C), 0x16EA08, v75);
                if (v72 == 0) {
                    v89 = i32(self + 0xC);
                } else {
                    call_at(i32(i32(v72) + 0x1C), 0x16EA20, v72);
                    v89 = i32(self + 0xC);
                }
                i32(self + 0xC) = call(f_00168398, 0x16EA38, v89, i32(self + 8), v72, Num(2.0f));
                i32(self + 0x10) = 0;
            }
        }
        v75 = i32(self + 0xC);
L16EAA8:
        call_at(i32(i32(v75) + 0xC), 0x16EAC8, v75, b, c, d, i32(self + 8), f);
        v133 = i32(self + 0xC);
        v137 = call_at(i32(i32(v133) + 0x18), 0x16EADC, v133);
        r140 = f32(self + 0x14);
        i32(self + 0xC) = v137;
        v52 = call(f_00179A08, 0x16EAEC, e);
        r156 = f32(v52 + 0x1B64);
        r167 = f32(frame.sp + 8) + f32(frame.sp + 0x10) * 0.8f - r140;
        r53 = min((r167 + r167) * 1.7777778f, 4.4444447f);
        f32(b) = max(13.333333f, min(r156 + max(-4.4444447f, r53), max(r156, 17.777779f) + 4.4444447f));
    }
    return ret_f(r53, v52);
}
DECOMP_PORT(0016E8A0, kDiffFloatRet)

static void decomp_0016EBA8(void) {
    return ret(0x3F7998 /* "Positioner" */);
}
DECOMP_PORT(0016EBA8, 0)

static void decomp_0016EBB8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F7F60;
    int32_t v12 = call(f_0016C7C8, 0x16EBE4, self, 0);
    if ((b & 1) == 0) return ret(v12);
    return tail(frame, f_0016A890, self);
}
DECOMP_PORT(0016EBB8, 0)

static void decomp_0016EC18(void) {
    return ret(1);
}
DECOMP_PORT(0016EC18, 0)

static void decomp_0016EC20(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    Num r66;
    int32_t v45;
    int32_t v25 = call(f_0013CEC8, 0x16EC70, i32(0x3CD170), d);
    int32_t v31 = i32(v25 + e * 4 + 0x20);
    i32(frame.sp) = v31;
    if (v31 == 0) {
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 4);
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
    } else {
        call(f_0013CD00, 0x16EC98, v31, d, frame.sp + 4);
        call(f_0013CC70, 0x16ECA8, v31, d, frame.sp + 0xC);
        int32_t v44 = i32(v31 + 0xC);
        if (d != v44) {
            v45 = i32(v31 + 0x10);
        } else {
            v45 = i32(v31 + 8);
        }
        i32(frame.sp + 0x14) = v45;
        int32_t v46 = v44;
        if (d == v46) v46 = i32(v31 + 0x14);
        i32(frame.sp + 0x18) = v46;
    }
    int32_t v49 = i32(frame.sp);
    if (v49 != 0) {
        Num r54 = f32(frame.sp + 0xC);
        if (f32(self + 4) == 0.0f) {
            if (!(0.0f < f32(frame.sp + 4) + r54 * 0.1f)) {
                r66 = 1.0f;
            } else {
                r66 = -1.0f;
            }
            f32(self + 4) = r66;
        }
        int32_t v69 = call(f_0013CEC8, 0x16ED6C, i32(0x3CD170), e);
        int32_t v75 = call(f_0013CEC8, 0x16ED7C, i32(0x3CD170), e);
        Num r93 = f32(v69) + f32(v75 + 8) * 0.2f + f32(self + 4) * (f32(self + 8) + 1.905f);
        int32_t contest_car = call(f_001BBED0, 0x16EDC4, d);
        int32_t v101 = call_at(i32(i32(contest_car) + 0x18), 0x16EDD8, contest_car);
        call(f_0013A080, 0x16EDF8, v101, c, frame.sp + 0x20, 0, 0, Num(15.0f));
        Num r116 = f32(frame.sp + 0x24);
        Num r117 = -f32(frame.sp + 0x20);
        Num r118 = f32(c);
        Num r120 = f32(c + 4);
        f32(frame.sp + 0x20) = r116;
        f32(frame.sp + 0x24) = r117;
        f32(c) = r118 + r116 * r93;
        f32(c + 4) = r120 + r117 * r93;
        v49 = call(f_00179A08, 0x16EE34, e);
        Num r138 = f32(v49 + 0x1B64);
        Num r139 = f32(frame.sp + 8) + f32(frame.sp + 0x10) * 0.8f;
        f32(b) = max(13.333333f, min(r138 + max(-4.4444447f, min((r139 + r139) * 1.7777778f, 4.4444447f)), max(r138, 17.777779f) + 4.4444447f));
    }
    return ret(v49);
}
DECOMP_PORT(0016EC20, 0)

static void decomp_0016EEE8(void) {
    return ret(0x3F7980 /* "Side" */);
}
DECOMP_PORT(0016EEE8, 0)

static void decomp_0016EEF8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_0016B9B0, 0x16EF18, self, 0);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_0016A9C8, self);
}
DECOMP_PORT(0016EEF8, 0)

static void decomp_0016EF48(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x2C));
}
DECOMP_PORT(0016EF48, kDiffFloatRet | kDiffNoResult)

static void decomp_0016EF50(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x28));
}
DECOMP_PORT(0016EF50, kDiffFloatRet | kDiffNoResult)
