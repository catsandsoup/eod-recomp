// Pages to choose a car to drive, repair or paint.
// Files: buy_first.lyt, cecar.lyt, damagemeter.art, tumainchoose.lyt, tuleave.lyt.
// Names it looks up (settings, widgets, parts): current, msg1, msg2.
// State: 0x4DD348, 0x4DD350, 0x4DD340, 0x42B4C0, 0x42B4C1, 0x42B48C, 0x4DD2B0, 0x4DD298, 0x4DD2A0, 0x4DD290.
// Called by: town, career_results, career_counters, career_pages, bets, dealer, career_choice.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/career_pages.h"
#include "layout/page.h"
#include "layout/view.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_0011F8B0(void), f_0011F8C0(void), f_00120BE8(void), f_00120C28(void), f_00120C50(void);
void f_00120D78(void), f_0012DC30(void), f_0013D448(void), f_0013D460(void), f_00175648(void), f_001D3D80(void), f_001D40C0(void);
void f_001D41B0(void), f_0020EEC0(void), f_0020F168(void), f_00210FB8(void), f_00270C10(void), f_00271420(void), f_00271490(void);
void f_00271500(void), f_00271570(void), f_00271878(void), f_002718F8(void), f_00275420(void), f_002754E8(void), f_0027F8D8(void);
void f_0027F8E8(void), f_0028D6E8(void), f_002979A8(void), f_00297BD0(void), f_00298B00(void), f_0029B0E8(void), f_0029B2C8(void);
void f_0029C778(void), f_0029C968(void), f_0029CA40(void), f_0029CB50(void), f_0029DD80(void), f_002D60B0(void), f_002DD708(void);
void f_002DD710(void), f_002DD718(void), f_002DE1F8(void), f_002DE250(void), f_002E1BB0(void), f_002E1D18(void), f_002E1D98(void);
void f_002E2420(void), f_002E27F8(void), f_002E2850(void), f_002E2E40(void), f_002E2EC8(void), f_002E2ED8(void), f_002E4048(void);
void f_002E4280(void), f_00331E48(void), f_00335288(void), f_00337718(void), f_0033C2C8(void), f_0033EC78(void), f_0034D5C0(void);
void f_0034E120(void), f_0034E198(void), f_0034E530(void), f_0034E8D0(void), f_0034F670(void), f_0034FC78(void), f_0036A330(void);
void f_0036BB20(void), f_0036C0E8(void), f_0036D7B0(void), f_0036D828(void), f_0036D938(void), f_0036D9C8(void), f_0036E1D8(void);
void f_0036E248(void), f_0036E310(void), f_0036E3F8(void), f_0036E568(void), f_0036E798(void), f_00379CA8(void), f_003A3CC8(void);
void f_003A5FD0(void), f_003A7068(void), f_003A7C70(void);
}

using namespace decomp_lang;

// CareerGoalText
static void decomp_0036D0B0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = -1;
    int32_t i = 0;
    for (;;) {
        v9 = call(f_002E27F8, 0x36D0E0, i) == 0 ? i : v9;
        ++i;
        if (i >= 3 || v9 != -1) {
            int32_t v17 = 0x430000;
            if (v9 == 0) {
                uint64_t v41 = u64(v17 - 0x4B68);
                u64(self) = u64(v17 - 0x4B70);
                u64(self + 8) = v41;
            } else if (v9 > 0) {
                v17 = 2;
                if (v9 == 1) {
                    v17 = 0x430000;
                    uint64_t v37 = u64(0x42B4A8 /* "rank 50" */);
                    u64(self) = u64(0x42B4A0 /* "Achieve rank 50" */);
                    u64(self + 8) = v37;
                } else if (v9 == v17) {
                    v17 = 0x430000;
                    uint64_t v32 = u64(0x42B4B8 /* "best rank" */);
                    int32_t v33 = i8(0x42B4C0);
                    u64(self) = u64(0x42B4B0 /* "Win the best rank" */);
                    u64(self + 8) = v32;
                    i8(self + 0x10) = v33;
                    i8(self + 0x11) = i8(0x42B4C1);
                }
            } else {
                v17 = -1;
                if (v9 == -1) {
                    v17 = 0x430000;
                    uint64_t v23 = u64(0x42B480 /* "on, have fun" */);
                    int32_t v24 = i32(0x42B488 /* " fun" */);
                    u64(self) = u64(0x42B478 /* "You've won, have fun" */);
                    u64(self + 8) = v23;
                    i32(self + 0x10) = v24;
                    i8(self + 0x14) = i8(0x42B48C);
                }
            }
            return ret(v17);
        }
    }
}
DECOMP_PORT(0036D0B0, kDiffNoResult)

// HomeBasePickPaint
static void decomp_0036D230(void) {
    Frame frame(0x20);
    int32_t v20;
    if (call(f_0036E1D8, 0x36D248, 0x42B368 /* "Paint which car?" */, frame.sp) == 0) {
        v20 = i32(frame.sp);
    } else {
        int32_t v9 = call(f_002E2EC8, 0x36D258);
        int32_t v13 = call(f_002E1D18, 0x36D260, v9);
        call(f_002D60B0, 0x36D268, v13);
        v20 = 0xB;
    }
    return ret(v20);
}
DECOMP_PORT(0036D230, 0)

// HomeBasePickRepair
static void decomp_0036D278(void) {
    Frame frame(0x40);
    int32_t v5 = call(f_002E2EC8, 0x36D28C);
    int32_t v12 = call(f_0036E1D8, 0x36D2A0, 0x42B350 /* "Repair which car?" */, frame.sp);
    int32_t v16 = i32(frame.sp);
    if (v12 != 0) {
        call(f_0036BB20, 0x36D2B0);
        if (v5 == call(f_002E2EC8, 0x36D2B8)) {
            v16 = 9;
        } else {
            int32_t v24 = call(f_002E4280, 0x36D2C8, v5);
            int32_t v27 = i32(v24 + 4);
            call(f_002E2ED8, 0x36D2D4, v5);
            call(f_002E2420, 0x36D2E4, v27, 1, 0);
            v16 = 9;
        }
    }
    return ret(v16);
}
DECOMP_PORT(0036D278, 0)

// HomeBasePickUse
static void decomp_0036D300(void) {
    Frame frame(0x20);
    int32_t v10 = 9;
    if (call(f_0036E1D8, 0x36D318, 0x42B340 /* "Use which car?" */, frame.sp) == 0) v10 = i32(frame.sp);
    return ret(v10);
}
DECOMP_PORT(0036D300, 0)

// HomeBaseConditionText
static void decomp_0036D330(void) {
    Frame frame(0x20);
    int32_t v4 = call(f_002E2EC8, 0x36D344);
    int32_t v8 = call(f_002E4280, 0x36D34C, v4);
    int32_t v12 = call(f_002DD718, 0x36D354, i32(v8 + 4));
    call(f_002DD708, 0x36D360, v12);
    int32_t v36 = to_int(100.5f - call_f(f_002DD710, 0x36D368, v12) * 100.0f);
    i32(0x4DD2B0) = v36;
    call(f_003A7068, 0x36D3AC, 0x4DD2B4, 0x42B338 /* "%d%%" */, v36);
    int32_t v41 = call(f_002E1D98, 0x36D3B4);
    return ret(call(f_002E2850, 0x36D3C0, v41, 0x4DD2F4));
}
DECOMP_PORT(0036D330, kDiffNoResult)

// HomeBaseCarDamage
static void decomp_0036D3D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v24;
    Num r26;
    int32_t v7 = call(f_002E2EC8, 0x36D3E8);
    int32_t v11 = call(f_002E4280, 0x36D3F0, v7);
    int32_t v15 = call(f_002DD718, 0x36D3F8, i32(v11 + 4));
    f32(self) = call_f(f_002DD708, 0x36D404, v15);
    call(f_002DD710, 0x36D410, v15);
    v24 = result();
    r26 = result_f();
    return ret_f(r26, v24);
}
DECOMP_PORT(0036D3D0, kDiffFloatRet | kDiffNoResult)

// HomeBaseShowFirst
static void decomp_0036D428(void) {
    Frame frame(0x10);
    if (call(f_00271878, 0x36D438) == 0) {
        call(f_00271490, 0x36D458, 1);
    } else {
        call(f_00271420, 0x36D448, 1);
    }
    return ret(0);
}
DECOMP_PORT(0036D428, 0)

// HomeBaseHideRows
static void decomp_0036D468(void) {
    Frame frame(0x30);
    int32_t v29;
    int32_t v5 = call(f_002E1BB0, 0x36D47C);
    int32_t v9 = 0;
    int32_t v10 = 1;
    for (;;) {
        int32_t v12 = v10;
        if (v9 >= v5) {
            call(f_00271420, 0x36D4B8, v9 + 1);
            call(f_00271500, 0x36D4C0, v9 + 1);
            ++v9;
        } else {
            call(f_00271490, 0x36D49C, v12);
            call(f_00271570, 0x36D4A4, v10);
            v9 = v10;
        }
        v29 = v9 < 4;
        v10 = v9 + 1;
        if (v29 == 0) return ret(v29);
    }
}
DECOMP_PORT(0036D468, 0)

// BuyFirstScreen
static void decomp_0036D4E8(void) {
    Frame frame(0x90);
    i32(frame.sp + 0x10) = 0x1B;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 0xC) = -2;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x18) = 6;
    i32(frame.sp + 0x24) = 0xD;
    i32(frame.sp + 0x14) = 0x42AE50;
    i32(frame.sp + 0x20) = -2;
    i32(frame.sp) = 0x42AE50;
    i32(frame.sp + 0x1C) = 0;
    uint64_t v15 = u64(0x4DD298);
    int32_t v16 = i32(0x4DD2A0);
    u64(frame.sp + 0x28) = u64(0x4DD290);
    u64(frame.sp + 0x30) = v15;
    i32(frame.sp + 0x38) = v16;
    call(f_003A5FD0, 0x36D574, frame.sp + 0x60, 0, 0x14);
    i32(frame.sp + 0x64) = frame.sp;
    i32(frame.sp + 0x60) = 0x42B208 /* "buy_first.lyt" */;
    u64(frame.sp + 0x40) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x48) = u64(frame.sp + 0x68);
    i32(frame.sp + 0x50) = i32(frame.sp + 0x70);
    call(f_00270C10, 0x36D5C0, frame.sp + 0x40, -999, -999, 3);
    return ret(0);
}
DECOMP_PORT(0036D4E8, kDiffNoResult)

// PickCarForEve
static void decomp_0036D5D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v14 = 0;
    if (call(f_0036C0E8, 0x36D5F4, 0x42AFD8 /* "Drive which car?" */, 0x42AFF0 /* "cecar.lyt" */, self, frame.sp) == 0) {
        int32_t v15 = i32(frame.sp);
        if (v15 != 0) {
            v14 = 1;
            if (v15 != 2) return ret(v14);
        }
        v14 = 2;
    }
    return ret(v14);
}
DECOMP_PORT(0036D5D0, 0)

// HomeBaseMode
static void decomp_0036D620(void) {
    return ret(i32(0x3E5B18));
}
DECOMP_PORT(0036D620, 0)

// GoalBarDraw
static void decomp_0036D630(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_0036D938, 0x36D654, self);
    Num r15 = f32(self + 0x4C);
    Num r22 = f32(self + 0x48) + 10.0f;
    call(f_00297BD0, 0x36D690, (int32_t)0xFF000000u, Num(r15 - 1.0f), r22, Num(r15 + 1.0f), Num(f32(self + 0x50)), Num(0.0f));
    Num r43 = 20.0f / to_float(call(f_0029B2C8, 0x36D698, i32(self + 0x40)));
    Num r45 = r22 + 2.0f;
    call(f_0029B0E8, 0x36D6E8, i32(self + 0x54), i32(self + 0x40), -1, 0x24, Num(f32(self + 0x4C)), r45, r43, Num(0.0f), Num(1.0f));
    return tail(frame, f_0029B0E8, 0x42AF28 /* "current" */, i32(self + 0x40), -1, 0x24, Num(f32(self + 0x4C)), Num(r45 + 18.0f), r43, Num(0.0f), Num(1.0f));
}
DECOMP_PORT(0036D630, 0)

// GoalBarDestroy
static void decomp_0036D740(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0036D9C8, self, b);
}
DECOMP_PORT(0036D740, 0)

// ProgressBarWithLossDraw
static void decomp_0036D748(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0036D828, 0x36D75C, self);
    Num r10 = to_float(page::width(self));
    Num r12 = f32(self + 0x44);
    call(f_00297BD0, 0x36D790, (int32_t)0xFF808C8Cu, Num(r12 + r10 * f32(self + 0x54)), Num(f32(self + 0x48)), Num(r12 + r10), Num(f32(self + 0x50)), Num(0.0f));
    return tail(frame, f_0036D7B0, self);
}
DECOMP_PORT(0036D748, 0)

// ProgressBarWithLossDestroy
static void decomp_0036D7A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0036D9C8, self, b);
}
DECOMP_PORT(0036D7A8, 0)

// ProgressBarDrawText
static void decomp_0036D7B0(void) {
    int32_t v9 = result();
    const int32_t self = arg(0);
    Num r1 = f32(self + 8);
    Num r5 = f32(self + 0x44);
    int32_t v6 = i32(self + 0x40);
    if (v6 != 0) {
        v9 = i32(self + 0x18);
        if (v9 != 0) return tail(f_0029B0E8, self + 0x20, v6, (int32_t)0xFFC8C8C8u, 0x14, Num(r5 + to_float(bits_of(r1)) * 0.5f), Num(f32(self + 0x48) - to_float(page::height(self)) * 0.5f), Num(0.85f), Num(0.0f), Num(1.0f));
    }
    return ret(v9);
}
DECOMP_PORT(0036D7B0, 0)

// ProgressBarDrawFrame
static void decomp_0036D828(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    Num r13 = f32(self + 0x44);
    Num r16 = f32(self + 0x48);
    Num r18 = r13 + to_float(page::width(self));
    Num r22 = r18 + 2.0f;
    call(f_00297BD0, 0x36D888, (int32_t)0xFF000000u, Num(r13 - 2.0f), Num(r16 + 2.0f), r22, r16, Num(0.0f));
    Num r28 = f32(self + 0x44);
    call(f_00297BD0, 0x36D8A8, (int32_t)0xFF000000u, Num(r28 - 2.0f), Num(f32(self + 0x48)), r28, Num(f32(self + 0x50) - 2.0f), Num(0.0f));
    Num r38 = f32(self + 0x50);
    call(f_00297BD0, 0x36D8C4, (int32_t)0xFF000000u, Num(f32(self + 0x44)), r38, r22, Num(r38 - 2.0f), Num(0.0f));
    call(f_00297BD0, 0x36D8E0, (int32_t)0xFF000000u, r18, Num(f32(self + 0x48)), r22, Num(f32(self + 0x50)), Num(0.0f));
    call(f_00297BD0, 0x36D900, (int32_t)0x9CD29E00u, Num(f32(self + 0x44)), Num(f32(self + 0x48)), Num(f32(self + 0x4C)), Num(f32(self + 0x50)), Num(0.0f));
    return tail(frame, f_00297BD0, 0x55000000, Num(f32(self + 0x4C)), Num(f32(self + 0x48)), r18, Num(f32(self + 0x50)), Num(0.0f));
}
DECOMP_PORT(0036D828, kDiffNoResult)

// ProgressBarDraw
static void decomp_0036D938(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0036D828, 0x36D94C, self);
    return tail(frame, f_0036D7B0, self);
}
DECOMP_PORT(0036D938, 0)

// ProgressBarOpen
static void decomp_0036D960(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10 = call(f_002979A8, 0x36D984, self + 0x44, self + 0x48, page::left(self), page::top(self));
    Num r22 = f32(self + 0x48) - to_float(page::height(self));
    f32(self + 0x50) = r22;
    f32(self + 0x4C) = f32(self + 0x44) + to_float(page::width(self)) * f32(self + 0x1C);
    return ret_f(r22, v10);
}
DECOMP_PORT(0036D960, kDiffFloatRet)

// ProgressBarDestroy
static void decomp_0036D9C8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42B588;
    int32_t v9 = i32(self + 0x40);
    if (v9 != 0) {
        call(f_00298B00, 0x36D9FC, v9);
        i32(self + 0x40) = 0;
    }
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(0036D9C8, 0)

// RepairBarSetHome
static void decomp_0036DA20(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    repair_bar::best(self) = x1;
    repair_bar::can_choose(self) = b;
    repair_bar::chosen(self) = x0;
    repair_bar::width(self) = 0.0f;
    repair_bar::health(self) = x0;
    repair_bar::y(self) = 0.0f;
    repair_bar::x(self) = 0.0f;
    repair_bar::height(self) = 0.0f;
    repair_bar::car_slot(self) = call(f_002E2EC8, 0x36DA58);
    call(f_0036E248, 0x36DA64, self);
    int32_t v19 = call(f_0029C778, 0x36DA70, 0x42AE60 /* "damagemeter.art" */);
    repair_bar::picture(self) = v19;
    if (v19 == 0) call(f_00331E48, 0x36DA84, 0x42AE70 /* "RepairBar: didn't load damagemeter.art!" */);
    int32_t v27 = call(f_00337718, 0x36DA8C);
    repair_bar::left_time(self) = v27 - 0xFA;
    repair_bar::right_time(self) = v27 - 0xFA;
    return ret(v27 - 0xFA);
}
DECOMP_PORT(0036DA20, kDiffNoResult)

// RepairBarDraw
static void decomp_0036DAA8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v39;
    int32_t v42;
    Num r49;
    Num r10 = repair_bar::health(self);
    Num r12 = repair_bar::x(self);
    Num r14 = repair_bar::y(self);
    Num r17 = r14 - repair_bar::height(self);
    Num r18 = r12 + repair_bar::width(self) * r10;
    if (repair_bar::can_choose(self) == 0) {
        int32_t v48 = (int32_t)0xFF278F27u;
        if (!(r10 < 0.4f)) {
            r49 = repair_bar::x(self);
            if (r10 < 0.7f) v48 = (int32_t)0xFFE5A703u;
        } else {
            v48 = (int32_t)0xFFF70000u;
            r49 = repair_bar::x(self);
        }
        v39 = call(f_00297BD0, 0x36DBAC, v48, r49, Num(repair_bar::y(self)), r18, r17, Num(0.0f));
        v42 = repair_bar::picture(self);
    } else {
        call(f_00297BD0, 0x36DB0C, (int32_t)0xFF278F27u, r12, r14, r18, r17, Num(0.0f));
        v39 = call(f_00297BD0, 0x36DB3C, (int32_t)0xFF00009Cu, r18, Num(repair_bar::y(self)), Num(repair_bar::x(self) + repair_bar::width(self) * repair_bar::chosen(self)), r17, Num(0.0f));
        v42 = repair_bar::picture(self);
    }
    if (v42 != 0) {
        Num r65 = call_f(f_0029DD80, 0x36DBC0, v42, 3);
        Num r71 = call_f(f_0029DD80, 0x36DBD0, repair_bar::picture(self), 4);
        Num r76 = repair_bar::width(self);
        Num r80 = r76 * (1.0f - repair_bar::best(self));
        Num r82 = repair_bar::x(self) + r76 - r80;
        if (r80 <= r65) return tail(frame, f_0029CB50, repair_bar::picture(self), 3, -1, r82, Num(repair_bar::y(self)), r80, Num(repair_bar::height(self)), Num(0.0f), Num(0.0f), Num(r80 / r65), Num(1.0f));
        Num r104 = r80 - r65;
        Num r110 = r82 + r65;
        v39 = call(f_0029CA40, 0x36DC70, repair_bar::picture(self), 3, r82, Num(repair_bar::y(self)), Num(0.0f));
        if (r71 < r104) {
            int32_t v114 = repair_bar::picture(self);
            for (;;) {
                r104 -= r71;
                Num r116 = r110;
                r110 += r71;
                v39 = call(f_0029CA40, 0x36DCA4, v114, 4, r116, Num(repair_bar::y(self)), Num(0.0f));
                if (!(r71 < r104)) break;
                v114 = repair_bar::picture(self);
            }
        }
        if (0.0f < r104) return tail(frame, f_0029CB50, repair_bar::picture(self), 4, -1, r110, Num(repair_bar::y(self)), r104, Num(repair_bar::height(self)), Num(0.0f), Num(0.0f), Num(r104 / r71), Num(1.0f));
    }
    return ret(v39);
}
DECOMP_PORT(0036DAA8, 0)

// RepairBarUpdate
static void decomp_0036DD38(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9;
    Num r11;
    call(f_0036E248, 0x36DD4C, self);
    call(f_00337718, 0x36DD54);
    v9 = result();
    r11 = result_f();
    repair_bar::left_arrow(self) = 0xF9 >= v9 - repair_bar::left_time(self) ? 2 : 1;
    repair_bar::right_arrow(self) = 0xF9 < v9 - repair_bar::right_time(self) ? 1 : 2;
    return ret_f(r11, 1);
}
DECOMP_PORT(0036DD38, kDiffFloatRet)

// RepairBarKeyDown
static void decomp_0036DDA0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v8;
    v8 = b & 0xFFFF;
    if (repair_bar::can_choose(self) != 0) {
        if (v8 == 0x125) {
            repair_bar::chosen(self) = repair_bar::chosen(self) - 0.05f;
            repair_bar::left_time(self) = call(f_00337718, 0x36DDF8);
        } else {
            if (v8 != 0x127) goto L36DDD0;
            repair_bar::chosen(self) = repair_bar::chosen(self) + 0.05f;
            repair_bar::right_time(self) = call(f_00337718, 0x36DE1C);
        }
        call(f_0036E310, 0x36DE28, self);
        v32 = 1;
        return ret(v32);
    }
L36DDD0:
    v32 = 0;
    return ret(v32);
}
DECOMP_PORT(0036DDA0, 0)

// RepairBarOpen
static void decomp_0036DE40(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10 = call(f_002979A8, 0x36DE64, self + 0x84, self + 0x88, page::left(self), page::top(self));
    Num r14 = to_float(page::width(self));
    repair_bar::width(self) = r14;
    repair_bar::height(self) = to_float(page::height(self));
    return ret_f(r14, v10);
}
DECOMP_PORT(0036DE40, kDiffFloatRet)

// RepairBarDestroy
static void decomp_0036DE90(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42B5E8;
    int32_t v9 = i32(self + 0x9C);
    if (v9 != 0) call(f_0029C968, 0x36DEC4, v9);
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(0036DE90, 0)

// StatNumberDrawFrame
static void decomp_0036DEE0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v14 = -21504;
    if (10.0f < stat_number::shown(self)) v14 = (int32_t)0xFFD6003Cu;
    call(f_00297BD0, 0x36DF48, v14, Num(stat_number::x0(self)), Num(stat_number::y0(self)), Num(stat_number::x1(self)), Num(stat_number::y1(self)), Num(0.0f));
    Num r28 = to_float(stat_number::width(self));
    Num r29 = stat_number::x0(self);
    Num r30 = stat_number::y0(self);
    call(f_00297BD0, 0x36DF78, (int32_t)0xFF000000u, Num(r29 - 2.0f), Num(r30 + 2.0f), Num(r29 + r28 + 2.0f), r30, Num(0.0f));
    Num r41 = stat_number::x0(self);
    call(f_00297BD0, 0x36DF94, (int32_t)0xFF000000u, Num(r41 - 2.0f), Num(stat_number::y0(self)), r41, Num(stat_number::y1(self)), Num(0.0f));
    Num r50 = stat_number::x0(self);
    Num r52 = stat_number::y1(self);
    call(f_00297BD0, 0x36DFB8, (int32_t)0xFF000000u, Num(r50 - 2.0f), r52, Num(r50 + r28 + 2.0f), Num(r52 - 2.0f), Num(0.0f));
    Num r65 = stat_number::x0(self) + r28;
    return tail(frame, f_00297BD0, (int32_t)0xFF000000u, r65, Num(stat_number::y0(self)), Num(r65 + 2.0f), Num(stat_number::y1(self)), Num(0.0f));
}
DECOMP_PORT(0036DEE0, 0)

// StatNumberStepHome
static void decomp_0036DFF0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r20;
    if (!(stat_number::shown(self) < to_float(stat_number::goal(self)))) {
        Num r23 = call_f(f_002718F8, 0x36E050);
        r20 = max(to_float(stat_number::goal(self)), stat_number::shown(self) - r23 * 20.0f);
    } else {
        Num r12 = call_f(f_002718F8, 0x36E024);
        r20 = min(to_float(stat_number::goal(self)), stat_number::shown(self) + r12 * 20.0f);
    }
    stat_number::shown(self) = r20;
    call(f_003A7068, 0x36E088, self + 0x30, 0x42AE58 /* "%2d" */, stat_number::goal(self));
    int32_t v42 = call(f_002979A8, 0x36E09C, self + 0x18, self + 0x1C, stat_number::left(self), stat_number::top(self));
    Num r62 = stat_number::y0(self) - to_float(stat_number::height(self));
    stat_number::y1(self) = r62;
    stat_number::x1(self) = stat_number::x0(self) + to_float(stat_number::width(self)) * max(0.0f, min(stat_number::shown(self), 10.0f)) * 0.1f;
    return ret_f(r62, v42);
}
DECOMP_PORT(0036DFF0, kDiffFloatRet)

// StatNumberClearHome
static void decomp_0036E108(void) {
    const int32_t self = arg(0);
    return tail(f_003A5FD0, self + 0x30, 0, 3);
}
DECOMP_PORT(0036E108, 0)

// TownPagesChoiceDestroy
static void decomp_0036E118(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(0036E118, 0)

// TownPagesUnusedZero1
static void decomp_0036E120(void) {
    return ret(0);
}
DECOMP_PORT(0036E120, 0)

// TownPagesUnusedZero2
static void decomp_0036E128(void) {
    return ret(0);
}
DECOMP_PORT(0036E128, 0)

// TownPagesUnusedZero3
static void decomp_0036E130(void) {
    return ret(0);
}
DECOMP_PORT(0036E130, 0)

// TownPagesUnusedNothing1
static void decomp_0036E138(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E138, 0)

// TownPagesUnusedNothing2
static void decomp_0036E140(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E140, 0)

// TownPagesUnusedNothing3
static void decomp_0036E148(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E148, 0)

// TownPagesUnusedNothing4
static void decomp_0036E150(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E150, 0)

// TownPagesUnusedNothing5
static void decomp_0036E158(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E158, 0)

// TownPagesUnusedNothing6
static void decomp_0036E160(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E160, 0)

// TownPagesUnusedNothing7
static void decomp_0036E168(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E168, 0)

// TownPagesUnusedNothing8
static void decomp_0036E170(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E170, 0)

// TownPagesUnusedNothing9
static void decomp_0036E178(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E178, 0)

// TownPagesUnusedNothing10
static void decomp_0036E180(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E180, 0)

// TownPagesUnusedNothing11
static void decomp_0036E188(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E188, 0)

// TownPagesUnusedNothing12
static void decomp_0036E190(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E190, 0)

// TownPagesUnusedRedraw1
static void decomp_0036E198(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(0036E198, 0)

// TownPagesUnusedNothing13
static void decomp_0036E1A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E1A0, 0)

// TownPagesUnusedNothing14
static void decomp_0036E1A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E1A8, 0)

// PageDestroy22
static void decomp_0036E1B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0036E1B0, 0)

// HomeBasePickCar
static void decomp_0036E1D8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00275420, 0x36E208, frame.sp, 0x3E5B20, 3, 1);
    int32_t v22 = call(f_0036C0E8, 0x36E220, self, 0x42B380 /* "tumainchoose.lyt" */, frame.sp, b);
    call(f_002754E8, 0x36E230, frame.sp, 2);
    return ret(v22);
}
DECOMP_PORT(0036E1D8, 0)

// RepairBarTextHome
static void decomp_0036E248(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v35;
    uint64_t v16 = call_wide(f_003A3CC8, 0x36E284, Num(repair_bar::chosen(self) * 100.0f));
    call(f_003A7068, 0x36E294, self + 0x18, 0x42AE98 /* "Repair car to %.0f%%" */, v16);
    int32_t v26 = 0;
    Num r30 = repair_bar::chosen(self) - repair_bar::health(self);
    if (!(abs(r30) <= 1.1920929e-07f)) {
        int32_t v37 = call(f_0036A330, 0x36E2D8);
        v26 = call(f_002E4048, 0x36E2E8, repair_bar::car_slot(self), v37 == 0, r30);
        v35 = self + 0x58;
    } else {
        v35 = self + 0x58;
    }
    return tail(frame, f_002E2850, v26, v35);
}
DECOMP_PORT(0036E248, kDiffNoResult)

// RepairBarKeepInRangeHome
static void decomp_0036E310(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v6
    repair_bar::chosen(self) = max(repair_bar::health(self), min(repair_bar::chosen(self), repair_bar::best(self)));
    return;
}
DECOMP_PORT(0036E310, kDiffNoResult)

// TownPagesUnusedNothing15
static void decomp_0036E330(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E330, 0)

// TownPagesUnusedNothing16
static void decomp_0036E338(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E338, 0)

// RaceDayStartEvent
static void decomp_0036E340(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v22;
    v10 = i32(self);
    call(f_002DE250, 0x36E364);
    if (call(f_002E2E40, 0x36E36C) != 0) {
        if (call(f_0011F8B0, 0x36E37C) == 4) {
            v22 = 2;
            goto L36E398;
        }
    }
    call(f_00120BE8, 0x36E394, v10);
    v22 = 2;
L36E398:
    if (call(f_002E2E40, 0x36E3A0) != 0) {
        if (call(f_0011F8B0, 0x36E3B0) == 4) {
            v22 = 0x1C02;
            i32(b) = 1;
            return tail(frame, f_0011F8C0, v22);
        }
    }
    call(f_00175648, 0x36E3D8, 2, 0);
    return tail(frame, f_0011F8C0, v22);
}
DECOMP_PORT(0036E340, kDiffNoResult)

// AskLeaveEve
static void decomp_0036E3F8(void) {
    Frame frame(0x2E0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A7C70, 0x36E41C, frame.sp, self, 0xFF);
    call(f_003A7C70, 0x36E430, frame.sp + 0x100, b, 0xFF);
    i32(frame.sp + 0x20C) = 0x100;
    i32(frame.sp + 0x204) = 3;
    i32(frame.sp + 0x210) = 0;
    i32(frame.sp + 0x208) = frame.sp;
    i32(frame.sp + 0x218) = 3;
    i32(frame.sp + 0x21C) = frame.sp + 0x100;
    i32(frame.sp + 0x220) = 0x100;
    i32(frame.sp + 0x224) = 0;
    i32(frame.sp + 0x238) = 0x1B;
    i32(frame.sp + 0x234) = 1;
    i32(frame.sp + 0x22C) = 6;
    i32(frame.sp + 0x230) = 0;
    i32(frame.sp + 0x200) = 0x42B890 /* "msg1" */;
    i32(frame.sp + 0x24C) = 0xD;
    i32(frame.sp + 0x214) = 0x42B898 /* "msg2" */;
    i32(frame.sp + 0x240) = 6;
    i32(frame.sp + 0x23C) = 0x42B708;
    i32(frame.sp + 0x228) = 0x42B708;
    i32(frame.sp + 0x244) = 0;
    i32(frame.sp + 0x248) = 0;
    uint64_t v42 = u64(0x4DD348);
    int32_t v43 = i32(0x4DD350);
    u64(frame.sp + 0x250) = u64(0x4DD340);
    u64(frame.sp + 0x258) = v42;
    i32(frame.sp + 0x260) = v43;
    call(f_003A5FD0, 0x36E500, frame.sp + 0x290, 0, 0x14);
    i32(frame.sp + 0x294) = frame.sp + 0x200;
    i32(frame.sp + 0x290) = 0x42B8A0 /* "tuleave.lyt" */;
    u64(frame.sp + 0x270) = u64(frame.sp + 0x290);
    u64(frame.sp + 0x278) = u64(frame.sp + 0x298);
    i32(frame.sp + 0x280) = i32(frame.sp + 0x2A0);
    return ret(call(f_00270C10, 0x36E54C, frame.sp + 0x270, -999, -999, 3) == 0);
}
DECOMP_PORT(0036E3F8, 0)

// RaceDayDrawBehind
static void decomp_0036E568(void) {
    Frame frame(0x60);
    call(f_001D3D80, 0x36E580, frame.sp, frame.sp + 0x30);
    call(f_001D40C0, 0x36E590, frame.sp, 0, Num(f32(frame.sp + 0x30)));
    call(f_001D41B0, 0x36E5A0, 0x13, 0, 0);
    call(f_0020EEC0, 0x36E5A8);
    call(f_0020F168, 0x36E5B4, kKeep, 0);
    call(f_0034E8D0, 0x36E5BC, 0);
    call(f_0034E530, 0x36E5E0, Num(1.0f), Num(1000.0f), Num(1.4398968f));
    int32_t v43 = call(f_00210FB8, 0x36E5E8);
    if (v43 != 0) {
        if (call(f_002DE1F8, 0x36E5F8) != 0) {
            v43 = call(f_002E2E40, 0x36E608);
            if (v43 == 0) return ret(v43);
            v43 = call(f_0011F8B0, 0x36E618) ^ 4;
            if (v43 != 0) return ret(v43);
        }
        call(f_0034E120, 0x36E630);
        int32_t v63 = call(f_00210FB8, 0x36E638);
        call(f_0034E198, 0x36E654, 0, 0, view::screen_width(), view::screen_height(), v63 << 0x18);
        v43 = call(f_0034F670, 0x36E65C);
    }
    return ret(v43);
}
DECOMP_PORT(0036E568, 0)

// RaceDayDrawOnce
static void decomp_0036E670(void) {
    Frame frame(0x10);
    call(f_0034D5C0, 0x36E680);
    call(f_0036E568, 0x36E688);
    call(f_0034FC78, 0x36E690);
    return tail(frame, f_0033EC78);
}
DECOMP_PORT(0036E670, kDiffNoResult)

// TownPagesStaticInit
static void decomp_0036E6A0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x36E6B4, 0x4DD358);
    i32(0x4DD344) = 0x7B;
    i32(0x4DD338) = 0x7F000000;
    i32(0x4DD340) = 0;
    i32(0x4DD350) = 0;
    i32(0x4DD348) = 0;
    i32(0x4DD34C) = 0;
    return ret(0x4DD340);
}
DECOMP_PORT(0036E6A0, 0)

// RaceDayRunMenu
static void decomp_0036E6F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0027F8D8, 0x36E710, 0x36E568);
    call(f_0027F8E8, 0x36E71C, 0x36E790);
    int32_t v21 = call(f_0013D460, 0x36E724) == 1;
    if (v21 != 0) call(f_00335288, 0x36E73C, -1);
    int32_t v27 = call(f_00379CA8, 0x36E744, self);
    call(f_0027F8E8, 0x36E750, 0);
    call(f_0027F8D8, 0x36E758, 0);
    int32_t v39 = v27;
    if (v21 != 0) {
        int32_t v40 = call(f_0033C2C8, 0x36E768);
        call(f_0013D448, 0x36E774, v40, 0);
        v39 = v27;
    }
    return ret(v39);
}
DECOMP_PORT(0036E6F0, 0)

// RaceDayAfterFrame
static void decomp_0036E790(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036E790, 0)

// RaceDayIsLastEvent
static void decomp_0036E798(void) {
    Frame frame(0x20);
    int32_t v9 = 0;
    if (call(f_00120C28, 0x36E7AC) != 0) {
        int32_t v10 = call(f_00120C50, 0x36E7BC);
        v9 = v10 >= call(f_00120D78, 0x36E7C4);
    }
    return ret(v9);
}
DECOMP_PORT(0036E798, 0)

// AskRestartEve
static void decomp_0036E7E0(void) {
    Frame frame(0x10);
    return ret(call(f_0036E3F8, 0x36E7FC, 0x42B8B0 /* "This will abandon the eve!" */, 0x42B8F0 /* "Are you sure you want to restart?" */));
}
DECOMP_PORT(0036E7E0, 0)

// AskExitEve
static void decomp_0036E808(void) {
    Frame frame(0x10);
    return ret(call(f_0036E3F8, 0x36E824, 0x42B8B0 /* "This will abandon the eve!" */, 0x42B8D0 /* "Are you sure you want to exit?" */));
}
DECOMP_PORT(0036E808, 0)

// RaceDayMayLeave
static void decomp_0036E830(void) {
    Frame frame(0x10);
    int32_t v7 = 1;
    if (call(f_00120C28, 0x36E840) != 0) v7 = call(f_0036E798, 0x36E850);
    return ret(v7);
}
DECOMP_PORT(0036E830, 0)

// RaceDayEventIsKind4
static void decomp_0036E868(void) {
    Frame frame(0x20);
    int32_t v9 = 0;
    if (call(f_002E2E40, 0x36E87C) != 0) v9 = call(f_0011F8B0, 0x36E88C) == 4;
    return ret(v9);
}
DECOMP_PORT(0036E868, 0)
