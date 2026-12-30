// Numbers that count up, bars and moving words on the result pages.
// Files: damagemeter.art, awards.lyt, awardlist.gtx, awardlistfinal.gtx.
// Names it looks up (settings, widgets, parts): awards3, player3, pnts3, dpnts3, player_info_1, awards1, player1, standings, pnts1, player4, dpnts1,
// pnts4, place1, dpnts4, player_info_2, awards2, player2, pnts2, dpnts2, place2, player_info_3, player_info_4, place3, awards4, place4, title.
// State: 0x3E5C10, 0x4DDB78, 0x4DDB80, 0x4DDB70, 0x4DDB74, 0x4DDB68, 0x4DDB7C.
// Called by: career_results.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#include "layout/career_pages.h"
#include "layout/page.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_00120C50(void), f_00120CB0(void), f_00120D10(void), f_00120D40(void), f_0012A220(void);
void f_0012A270(void), f_0012A2D8(void), f_0012A560(void), f_0012DC30(void), f_00201FF0(void), f_00202100(void), f_002021C0(void);
void f_00270C10(void), f_00271420(void), f_00271490(void), f_002715E0(void), f_002718F8(void), f_0028D570(void), f_0028D6E8(void);
void f_002979A8(void), f_00297BD0(void), f_00298900(void), f_00298B00(void), f_0029AD68(void), f_0029B0E8(void), f_0029B2C8(void);
void f_0029C778(void), f_0029C968(void), f_0029CA40(void), f_0029CB50(void), f_0029DD80(void), f_0029E6E0(void), f_002BA1C0(void);
void f_002BA388(void), f_002BBD08(void), f_002BBD38(void), f_002BBD58(void), f_002BBD90(void), f_002BBD98(void), f_002E2850(void);
void f_002E2EC8(void), f_002E4048(void), f_00331DF0(void), f_00331E48(void), f_00337718(void), f_0036A330(void), f_0036E248(void);
void f_0036E310(void), f_0036E798(void), f_0037B7F8(void), f_0037C7E0(void), f_0037C7F0(void), f_0037DF50(void), f_0037DFE0(void);
void f_0037E300(void), f_0037E368(void), f_0037E3C8(void), f_0037E630(void), f_0039BD68(void), f_003A3CC8(void), f_003A5FD0(void);
void f_003A6130(void), f_003A7068(void), f_003A7C70(void);
}

using namespace decomp_lang;

// CoolTextDraw
static void decomp_0037B8B8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t i;
    Num r22;
    int32_t v90;
    Num r27;
    Num r28;
    int32_t v29;
    int32_t v30;
    int32_t v91;
    int32_t v92;
    int32_t v38;
    int32_t v56;
    int32_t v62;
    int32_t v63;
    i = 1;
    r22 = call_f(f_0029E6E0, 0x37B904);
    r27 = r22 - f32(self + 0x3C);
    r28 = f32(self + 0x30);
    v29 = i32(self + 0x34);
    v30 = self;
    for (;;) {
        if (call(f_0037C7E0, 0x37B930, v30, i) != 0) {
            v38 = i < 3;
            if (i != 2) {
                if (v38 == 0) {
                    if (i == 3) {
                        v56 = v29 & 0xFF;
                        v63 = v29 & 0xFFFF00;
                        v62 = to_int(to_float((int32_t)((uint32_t)(v29 & (int32_t)0xFF000000u) >> 0x18)) * max(0.0f, min(1.0f - r27 * 1.3333334f, 1.0f)));
                        goto L37BA30;
                    }
                    if (i == 4) goto L37B9CC;
                } else if (i == 1) {
                    v56 = v29 & 0xFF;
                    v62 = to_int((call_f(f_0039BD68, 0x37B98C, Num(r27 * 4.0f)) * 0.25f + 0.75f) * to_float((int32_t)((uint32_t)(v29 & (int32_t)0xFF000000u) >> 0x18)));
                    v63 = v29 & 0xFFFF00;
                    goto L37BA30;
                }
                call(f_00331DF0, 0x37BA48, 0x42CB88 /* "Unhandled CoolText mode %d" */, i);
                goto L37BA48;
L37BA30:
                v29 = (v62 << 0x18) | v56 | v63;
                goto L37BA48;
            }
L37B9CC:
            r28 += r27 * 2.5f;
        }
L37BA48:
        ++i;
        v90 = i < 5;
        v30 = self;
        if (v90 == 0) {
            v91 = i32(self + 0x18);
            v92 = v29;
            if (v91 != 0) {
                call(f_0029B0E8, 0x37BA90, i32(self + 0x20), v91, v92, i32(self + 0x2C), Num(f32(self + 0x24)), Num(f32(self + 0x28)), r28, Num(0.0f), Num(1.0f));
                v90 = call(f_0037C7E0, 0x37BA9C, self, 4);
                if (v90 != 0) return tail(frame, f_0029B0E8, i32(self + 0x20), i32(self + 0x18), i32(self + 0x34), i32(self + 0x2C), Num(f32(self + 0x24)), Num(f32(self + 0x28)), Num(f32(self + 0x30)), Num(0.0f), Num(1.0f));
            }
            return ret(v90);
        }
    }
}
DECOMP_PORT(0037B8B8, 0)

// CoolTextClose
static void decomp_0037BB38(void) {
    Frame frame(0x20);
    int32_t v8 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x18);
    if (v6 != 0) {
        v8 = call(f_00298B00, 0x37BB5C, v6);
        i32(self + 0x18) = 0;
    }
    return ret(v8);
}
DECOMP_PORT(0037BB38, 0)

// CoolTextOpen
static void decomp_0037BB70(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_00298900, 0x37BB88, i32(self + 0x1C));
    i32(self + 0x18) = v7;
    if (v7 == 0) call(f_00331E48, 0x37BBA0, 0x42CB68 /* "CoolText couldn't get font %s!" */, i32(self + 0x1C));
    f32(self + 0x3C) = call_f(f_0029E6E0, 0x37BBA8);
    return tail(frame, f_002979A8, self + 0x24, self + 0x28, page::left(self), page::top(self));
}
DECOMP_PORT(0037BB70, 0)

// CoolTextDestroy
static void decomp_0037BBD0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42D810;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(0037BBD0, 0)

// RepairBarSet
static void decomp_0037BBE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v27;
    Num r29;
    repair_bar::best(self) = x1;
    repair_bar::can_choose(self) = b;
    repair_bar::chosen(self) = x0;
    repair_bar::width(self) = 0.0f;
    repair_bar::health(self) = x0;
    repair_bar::y(self) = 0.0f;
    repair_bar::x(self) = 0.0f;
    repair_bar::height(self) = 0.0f;
    repair_bar::car_slot(self) = call(f_002E2EC8, 0x37BC20);
    call(f_0036E248, 0x37BC2C, self);
    int32_t v19 = call(f_0029C778, 0x37BC38, 0x42CB18 /* "damagemeter.art" */);
    repair_bar::picture(self) = v19;
    if (v19 == 0) call(f_00331E48, 0x37BC4C, 0x42CB28 /* "RepairBar: didn't load damagemeter.art!" */);
    call(f_00337718, 0x37BC54);
    v27 = result();
    r29 = result_f();
    repair_bar::left_time(self) = v27 - 0xFA;
    repair_bar::right_time(self) = v27 - 0xFA;
    return ret_f(r29, v27 - 0xFA);
}
DECOMP_PORT(0037BBE8, kDiffFloatRet)

// RepairBarDrawPart
static void decomp_0037BC70(void) {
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
        v39 = call(f_00297BD0, 0x37BD74, v48, r49, Num(repair_bar::y(self)), r18, r17, Num(0.0f));
        v42 = repair_bar::picture(self);
    } else {
        call(f_00297BD0, 0x37BCD4, (int32_t)0xFF278F27u, r12, r14, r18, r17, Num(0.0f));
        v39 = call(f_00297BD0, 0x37BD04, (int32_t)0xFF00009Cu, r18, Num(repair_bar::y(self)), Num(repair_bar::x(self) + repair_bar::width(self) * repair_bar::chosen(self)), r17, Num(0.0f));
        v42 = repair_bar::picture(self);
    }
    if (v42 != 0) {
        Num r65 = call_f(f_0029DD80, 0x37BD88, v42, 3);
        Num r71 = call_f(f_0029DD80, 0x37BD98, repair_bar::picture(self), 4);
        Num r76 = repair_bar::width(self);
        Num r80 = r76 * (1.0f - repair_bar::best(self));
        Num r82 = repair_bar::x(self) + r76 - r80;
        if (r80 <= r65) return tail(frame, f_0029CB50, repair_bar::picture(self), 3, -1, r82, Num(repair_bar::y(self)), r80, Num(repair_bar::height(self)), Num(0.0f), Num(0.0f), Num(r80 / r65), Num(1.0f));
        Num r104 = r80 - r65;
        Num r110 = r82 + r65;
        v39 = call(f_0029CA40, 0x37BE38, repair_bar::picture(self), 3, r82, Num(repair_bar::y(self)), Num(0.0f));
        if (r71 < r104) {
            int32_t v114 = repair_bar::picture(self);
            for (;;) {
                r104 -= r71;
                Num r116 = r110;
                r110 += r71;
                v39 = call(f_0029CA40, 0x37BE6C, v114, 4, r116, Num(repair_bar::y(self)), Num(0.0f));
                if (!(r71 < r104)) break;
                v114 = repair_bar::picture(self);
            }
        }
        if (0.0f < r104) return tail(frame, f_0029CB50, repair_bar::picture(self), 4, -1, r110, Num(repair_bar::y(self)), r104, Num(repair_bar::height(self)), Num(0.0f), Num(0.0f), Num(r104 / r71), Num(1.0f));
    }
    return ret(v39);
}
DECOMP_PORT(0037BC70, 0)

// RepairBarOpenResults
static void decomp_0037BF00(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9;
    Num r11;
    call(f_0036E248, 0x37BF14, self);
    call(f_00337718, 0x37BF1C);
    v9 = result();
    r11 = result_f();
    repair_bar::left_arrow(self) = 0xF9 >= v9 - repair_bar::left_time(self) ? 2 : 1;
    repair_bar::right_arrow(self) = 0xF9 < v9 - repair_bar::right_time(self) ? 1 : 2;
    return ret_f(r11, 1);
}
DECOMP_PORT(0037BF00, kDiffFloatRet)

// RepairBarKey
static void decomp_0037BF68(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v8;
    v8 = b & 0xFFFF;
    if (repair_bar::can_choose(self) != 0) {
        if (v8 == 0x125) {
            repair_bar::chosen(self) = repair_bar::chosen(self) - 0.05f;
            repair_bar::left_time(self) = call(f_00337718, 0x37BFC0);
        } else {
            if (v8 != 0x127) goto L37BF98;
            repair_bar::chosen(self) = repair_bar::chosen(self) + 0.05f;
            repair_bar::right_time(self) = call(f_00337718, 0x37BFE4);
        }
        call(f_0036E310, 0x37BFF0, self);
        v32 = 1;
        return ret(v32);
    }
L37BF98:
    v32 = 0;
    return ret(v32);
}
DECOMP_PORT(0037BF68, 0)

// RepairBarPlace
static void decomp_0037C008(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10 = call(f_002979A8, 0x37C02C, self + 0x84, self + 0x88, page::left(self), page::top(self));
    Num r14 = to_float(page::width(self));
    repair_bar::width(self) = r14;
    repair_bar::height(self) = to_float(page::height(self));
    return ret_f(r14, v10);
}
DECOMP_PORT(0037C008, kDiffFloatRet)

// RepairBarDestroy2
static void decomp_0037C058(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42B5E8;
    int32_t v9 = i32(self + 0x9C);
    if (v9 != 0) call(f_0029C968, 0x37C08C, v9);
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(0037C058, 0)

// CareerCountersUnusedZero1
static void decomp_0037C0A8(void) {
    return ret(0);
}
DECOMP_PORT(0037C0A8, 0)

// CareerCountersUnusedZero2
static void decomp_0037C0B0(void) {
    return ret(0);
}
DECOMP_PORT(0037C0B0, 0)

// CareerCountersUnusedZero3
static void decomp_0037C0B8(void) {
    return ret(0);
}
DECOMP_PORT(0037C0B8, 0)

// CareerCountersUnusedNothing1
static void decomp_0037C0C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C0C0, 0)

// CareerCountersUnusedNothing2
static void decomp_0037C0C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C0C8, 0)

// CareerCountersUnusedNothing3
static void decomp_0037C0D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C0D0, 0)

// CareerCountersUnusedNothing4
static void decomp_0037C0D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C0D8, 0)

// CareerCountersUnusedNothing5
static void decomp_0037C0E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C0E0, 0)

// CareerCountersUnusedNothing6
static void decomp_0037C0E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C0E8, 0)

// CareerCountersUnusedNothing7
static void decomp_0037C0F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C0F0, 0)

// CareerCountersUnusedNothing8
static void decomp_0037C0F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C0F8, 0)

// CareerCountersUnusedNothing9
static void decomp_0037C100(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C100, 0)

// CareerCountersUnusedNothing10
static void decomp_0037C108(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C108, 0)

// CareerCountersUnusedNothing11
static void decomp_0037C110(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C110, 0)

// CareerCountersUnusedNothing12
static void decomp_0037C118(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C118, 0)

// CareerCountersUnusedNothing13
static void decomp_0037C120(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C120, 0)

// CareerCountersUnusedRedraw1
static void decomp_0037C128(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(0037C128, 0)

// CareerCountersUnusedNothing14
static void decomp_0037C130(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C130, 0)

// CareerCountersUnusedNothing15
static void decomp_0037C138(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C138, 0)

// PageDestroy25
static void decomp_0037C140(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0037C140, 0)

// PointsUpdaterSetState
static void decomp_0037C168(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12;
    int32_t v16;
    int32_t v17;
    int32_t v19;
    int32_t v21;
    int32_t v26;
    int32_t v27;
    if ((uint32_t)b >= (uint32_t)7) {
        call(f_00331DF0, 0x37C21C, 0x42CD10 /* "tusingle.cpp: PointsUpdater: Unhandled StateType %d to play_" */, b);
        v12 = b * 4;
    } else {
        v12 = b * 4;
        v16 = v12;
        if (b == 1 || b == 3 || b == 5) {
            v21 = i32(self + 0x44);
            i32(v21 + 0x60) = 0;
            i32(v21 + 0x58) = 1;
            v26 = self + v12 + 0x28;
            if (i32(self + v16 + 0x28) != 0) goto L37C22C;
            v27 = i32(self + 0x48);
            if (i32(v27 + 0x14) != 0) goto L37C22C;
            i32(v27 + 0x54) = 1;
            i32(v27 + 0x58) = 0;
            i32(v27 + 0x5C) = 0;
            goto L37C22C;
        }
        if (b != 6) {
            v17 = i32(self + 0x44);
            v19 = self + 0x28;
            if (i32(v17 + 0x14) != 0) goto L37C224;
            i32(v17 + 0x58) = 0;
            i32(v17 + 0x54) = 1;
            i32(v17 + 0x5C) = 0;
            goto L37C224;
        }
    }
    v19 = self + 0x28;
L37C224:
    v26 = v19 + v12;
L37C22C:
    i32(v26) = 1;
    return ret(1);
}
DECOMP_PORT(0037C168, 0)

// PointsUpdaterStateCount
static void decomp_0037C248(void) {
    return ret(6);
}
DECOMP_PORT(0037C248, 0)

// PointsUpdaterDimAll
static void decomp_0037C250(void) {
    Frame frame(0x30);
    int32_t v15 = result();
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v24;
    int32_t v7 = i32(self + 0x1C);
    if (v7 == 0) {
        v16 = i32(self + 0x20);
    } else {
        call(f_0037C7F0, 0x37C278, v7);
        v15 = 0xA;
        i32(v7 + 0x2C) = 0xA;
        f32(v7 + 0x30) = 0.6f;
        v16 = i32(self + 0x20);
    }
    if (v16 == 0) {
        v24 = i32(self + 0x24);
    } else {
        call(f_0037C7F0, 0x37C2A4, v16);
        v15 = 0xA;
        i32(v16 + 0x2C) = 0xA;
        f32(v16 + 0x30) = 0.6f;
        v24 = i32(self + 0x24);
    }
    if (v24 != 0) {
        call(f_0037C7F0, 0x37C2D0, v24);
        v15 = 0xA;
        i32(v24 + 0x2C) = 0xA;
        f32(v24 + 0x30) = 0.6f;
    }
    return ret(v15);
}
DECOMP_PORT(0037C250, kDiffNoResult)

// PointsUpdaterDimOthers
static void decomp_0037C300(void) {
    Frame frame(0x40);
    int32_t v18 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    int32_t v27;
    int32_t v10 = i32(self + 0x1C);
    if (b == v10) {
        v19 = i32(self + 0x20);
    } else {
        call(f_0037C7F0, 0x37C330, v10);
        v18 = 0xA;
        i32(v10 + 0x2C) = 0xA;
        f32(v10 + 0x30) = 0.6f;
        v19 = i32(self + 0x20);
    }
    if (b == v19) {
        v27 = i32(self + 0x24);
    } else {
        call(f_0037C7F0, 0x37C35C, v19);
        v18 = 0xA;
        i32(v19 + 0x2C) = 0xA;
        f32(v19 + 0x30) = 0.6f;
        v27 = i32(self + 0x24);
    }
    if (b != v27) {
        call(f_0037C7F0, 0x37C388, v27);
        v18 = 0xA;
        i32(v27 + 0x2C) = 0xA;
        f32(v27 + 0x30) = 0.6f;
    }
    return ret(v18);
}
DECOMP_PORT(0037C300, kDiffNoResult)

// CareerRankPagePrevious
static void decomp_0037C3B8(void) {
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v9;
    int32_t v10;
    int32_t v1 = i32(self + 0xC0);
    int32_t v5 = v1 - 1;
    for (;;) {
        i32(self + 0xC0) = v5;
        if (v5 < 0) i32(self + 0xC0) = i32(self + 0x20) - 1;
        v8 = i32(self + 0xC0);
        v9 = v8 * 4;
        v10 = self + v9 + 0x28;
        if (i32(v10) == 0) {
            v5 = v8 - 1;
            if (v8 != v1) continue;
            v10 = self + v9 + 0x28;
            if (i32(v10) == 0) return tail(f_00331DF0, 0x42CC68 /* "No valid entries in menu!" */, v8, v9, v8, v1, self + 0x28, self + 0x28);
        }
        return ret(v10);
    }
}
DECOMP_PORT(0037C3B8, kDiffNoResult)

// CareerRankPageNext
static void decomp_0037C428(void) {
    const int32_t self = arg(0);
    int32_t v5;
    int32_t v11;
    int32_t v1 = i32(self + 0xC0);
    int32_t v3 = i32(self + 0x20);
    int32_t v4 = v1;
    for (;;) {
        v5 = v4 + 1;
        i32(self + 0xC0) = modulo(v5, v3);
        v11 = i32(self + modulo(v5, v3) * 4 + 0x28);
        if (v11 != 0) return ret(v11);
        v4 = modulo(v5, v3);
        if (modulo(v5, v3) == v1) return tail(f_00331DF0, 0x42CC68 /* "No valid entries in menu!" */, modulo(v5, v3), v3, v1, self + 0x28);
    }
}
DECOMP_PORT(0037C428, kDiffNoResult)

// CareerRankPageColour
static void decomp_0037C478(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    if (i32(self + b * 4 + 0x28) != 0) {
        if (b != i32(self + 0xC0)) {
            v10 = -1;
        } else {
            int32_t v12 = i32(self + 0xBC);
            int32_t v17 = 0xFF;
            int32_t v18 = v12 != 0 ? -12225 : (int32_t)0xFFB4702Du;
            if (v12 != 0) v17 = to_int((call_f(f_0039BD68, 0x37C4E4, Num(f32(kRaceClock) * 4.0f)) * 0.25f + 0.75f) * to_float((int32_t)((uint32_t)v18 >> 0x18))) & 0xFF;
            v10 = (v17 << 0x18) | (v18 & 0x3F) | (v18 & 0xFFF000);
        }
    } else {
        v10 = (int32_t)0xE6969696u;
    }
    return ret(v10);
}
DECOMP_PORT(0037C478, 0)

// CareerMoneyPagePrevious
static void decomp_0037C558(void) {
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v9;
    int32_t v10;
    int32_t v1 = i32(self + 0xC8);
    int32_t v5 = v1 - 1;
    for (;;) {
        i32(self + 0xC8) = v5;
        if (v5 < 0) i32(self + 0xC8) = i32(self + 0x28) - 1;
        v8 = i32(self + 0xC8);
        v9 = v8 * 4;
        v10 = self + v9 + 0x30;
        if (i32(v10) == 0) {
            v5 = v8 - 1;
            if (v8 != v1) continue;
            v10 = self + v9 + 0x30;
            if (i32(v10) == 0) return tail(f_00331DF0, 0x42CC68 /* "No valid entries in menu!" */, v8, v9, v8, v1, self + 0x30, self + 0x30);
        }
        return ret(v10);
    }
}
DECOMP_PORT(0037C558, kDiffNoResult)

// CareerMoneyPageNext
static void decomp_0037C5C8(void) {
    const int32_t self = arg(0);
    int32_t v5;
    int32_t v11;
    int32_t v1 = i32(self + 0xC8);
    int32_t v3 = i32(self + 0x28);
    int32_t v4 = v1;
    for (;;) {
        v5 = v4 + 1;
        i32(self + 0xC8) = modulo(v5, v3);
        v11 = i32(self + modulo(v5, v3) * 4 + 0x30);
        if (v11 != 0) return ret(v11);
        v4 = modulo(v5, v3);
        if (modulo(v5, v3) == v1) return tail(f_00331DF0, 0x42CC68 /* "No valid entries in menu!" */, modulo(v5, v3), v3, v1, self + 0x30);
    }
}
DECOMP_PORT(0037C5C8, kDiffNoResult)

// CareerMoneyPageColour
static void decomp_0037C618(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    if (i32(self + b * 4 + 0x30) != 0) {
        if (b != i32(self + 0xC8)) {
            v10 = -1;
        } else {
            int32_t v12 = i32(self + 0xC4);
            int32_t v17 = 0xFF;
            int32_t v18 = v12 != 0 ? -12225 : (int32_t)0xFFB4702Du;
            if (v12 != 0) v17 = to_int((call_f(f_0039BD68, 0x37C684, Num(f32(kRaceClock) * 4.0f)) * 0.25f + 0.75f) * to_float((int32_t)((uint32_t)v18 >> 0x18))) & 0xFF;
            v10 = (v17 << 0x18) | (v18 & 0x3F) | (v18 & 0xFFF000);
        }
    } else {
        v10 = (int32_t)0xE6969696u;
    }
    return ret(v10);
}
DECOMP_PORT(0037C618, 0)

// ReplayPageHide
static void decomp_0037C6F8(void) {
    Frame frame(0x10);
    call(f_00271420, 0x37C708, 3);
    call(f_00271490, 0x37C710, 4);
    call(f_00271490, 0x37C718, 5);
    return tail(frame, f_00271490, 6);
}
DECOMP_PORT(0037C6F8, kDiffNoResult)

// ReplayPageShowMode
static void decomp_0037C728(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v17;
    call(f_00271490, 0x37C740, 3);
    int32_t v10 = i32(self + 0x1C);
    if (v10 == 1) return tail(frame, f_00271420, 5);
    if (v10 >= 2) {
        if (v10 == 2) return tail(frame, f_00271420, 6);
        v17 = i32(self + 0x1C);
    } else {
        if (v10 == 0) return tail(frame, f_00271420, 4);
        v17 = i32(self + 0x1C);
    }
    return tail(frame, f_00331DF0, 0x42CBD8 /* "CameraMover is somehow in mode %d!" */, v17);
}
DECOMP_PORT(0037C728, 0)

// CoolTextSetFlag
static void decomp_0037C7C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = 1 << (b & 0x1F);
    i32(self + 0x38) = i32(self + 0x38) | v4;
    return ret(v4);
}
DECOMP_PORT(0037C7C8, kDiffNoResult)

// CoolTextHasFlag
static void decomp_0037C7E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret((i32(self + 0x38) >> (b & 0x1F)) & 1);
}
DECOMP_PORT(0037C7E0, 0)

// CoolTextRestart
static void decomp_0037C7F0(void) {
    const int32_t self = arg(0);
    return tail(f_0037B7F8, self);
}
DECOMP_PORT(0037C7F0, kDiffNoResult)

// RepairBarText
static void decomp_0037C7F8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v35;
    uint64_t v16 = call_wide(f_003A3CC8, 0x37C834, Num(repair_bar::chosen(self) * 100.0f));
    call(f_003A7068, 0x37C844, self + 0x18, 0x42CB50 /* "Repair car to %.0f%%" */, v16);
    int32_t v26 = 0;
    Num r30 = repair_bar::chosen(self) - repair_bar::health(self);
    if (!(abs(r30) <= 1.1920929e-07f)) {
        int32_t v37 = call(f_0036A330, 0x37C888);
        v26 = call(f_002E4048, 0x37C898, repair_bar::car_slot(self), v37 == 0, r30);
        v35 = self + 0x58;
    } else {
        v35 = self + 0x58;
    }
    return tail(frame, f_002E2850, v26, v35);
}
DECOMP_PORT(0037C7F8, 0)

// RepairBarKeepInRange
static void decomp_0037C8C0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v6
    Num r5 = max(repair_bar::health(self), min(repair_bar::chosen(self), repair_bar::best(self)));
    repair_bar::chosen(self) = r5;
    return ret_f(r5);
}
DECOMP_PORT(0037C8C0, kDiffFloatRet)

// CareerCountersUnusedNothing16
static void decomp_0037C8E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037C8E0, 0)

// CareerPointsMenuLoop
static void decomp_0037C8E8(void) {
    Frame frame(0xA20);
    int32_t v83;
    int32_t v98;
    int32_t v106;
    int32_t v112;
    int32_t v120;
    int32_t v126;
    int32_t v142;
    int32_t v145;
    int32_t v146;
    int32_t v147;
    int32_t v148;
    int32_t v149;
    int32_t v150;
    int32_t v156;
    int32_t v160;
    int32_t v185;
    int32_t v193;
    int32_t v194;
    int32_t v198;
    int32_t v199;
    int32_t v208;
    int32_t v211;
    int32_t v212;
    int32_t v213;
    int32_t v216;
    int32_t v219;
    int32_t v220;
    int32_t v221;
    int32_t v222;
    int32_t v223;
    int32_t i;
    int32_t v227;
    int32_t v228;
    int32_t v245;
    int32_t v246;
    int32_t v247;
    int32_t j;
    int32_t v251;
    int32_t v252;
    int32_t v253;
    int32_t k;
    int32_t v271;
    int32_t v274;
    int32_t v277;
    int32_t v280;
    int32_t v287;
    int32_t v291;
    int32_t m;
    int32_t v295;
    int32_t v296;
    int32_t v297;
    int32_t n;
    int32_t v303;
    int32_t v304;
    int32_t v311;
    int32_t v318;
    int32_t v319;
    int32_t v320;
    int32_t v321;
    int32_t v322;
    int32_t v324;
    int32_t v329;
    int32_t v339;
    int32_t v340;
    int32_t v346;
    int32_t v347;
    int32_t v352;
    int32_t v368;
    int32_t v377;
    int32_t v385;
    int32_t v391;
    int32_t v399;
    int32_t v414;
    int32_t v431;
    int32_t v432;
    int32_t v433;
    int32_t v435;
    int32_t v438;
    int32_t v441;
    int32_t v444;
    int32_t v447;
    int32_t v448;
    int32_t v451;
    int32_t v452;
    int32_t v454;
    int32_t v456;
    int32_t v458;
    int32_t v460;
    int32_t v461;
    int32_t v462;
    int32_t v465;
    int32_t v467;
    int32_t v470;
    int32_t v473;
    int32_t v475;
    int32_t v476;
    uint64_t v480;
    int32_t v481;
    int32_t v495;
    int32_t v502;
    i32(frame.sp + 0x960) = frame.sp + 0x70;
    i32(frame.sp + 0x87C) = frame.sp + 0x94;
    i32(frame.sp + 0x8DC) = frame.sp + 0x12C;
    i32(frame.sp + 0x8E4) = frame.sp + 0x130;
    i32(frame.sp + 0x8E8) = frame.sp + 0x134;
    i32(frame.sp + 0x8F8) = frame.sp + 0x138;
    i32(frame.sp + 0x8FC) = frame.sp + 0x13C;
    i32(frame.sp + 0x904) = frame.sp + 0x140;
    i32(frame.sp + 0x94C) = frame.sp + 0x680;
    i32(frame.sp + 0x8B4) = frame.sp + 0x490;
    i32(frame.sp + 0x958) = frame.sp + 0x688;
    i32(frame.sp + 0x8BC) = frame.sp + 0x4A4;
    i32(frame.sp + 0x8A8) = frame.sp + 0xD0;
    i32(frame.sp + 0x8C4) = frame.sp + 0x4B8;
    i32(frame.sp + 0x920) = frame.sp + 0x15C;
    i32(frame.sp + 0x8D0) = frame.sp + 0x4CC;
    i32(frame.sp + 0x884) = frame.sp + 0x98;
    i32(frame.sp + 0x8E0) = frame.sp + 0x4E0;
    i32(frame.sp + 0x894) = frame.sp + 0xB6;
    i32(frame.sp + 0x908) = frame.sp + 0x4F4;
    i32(frame.sp + 0x8A0) = frame.sp + 0xC1;
    i32(frame.sp + 0x91C) = frame.sp + 0x508;
    i32(frame.sp + 0x8A4) = frame.sp + 0xCC;
    i32(frame.sp + 0x928) = frame.sp + 0x51C;
    i32(frame.sp + 0x874) = frame.sp + 0x1CC;
    i32(frame.sp + 0x938) = frame.sp + 0x530;
    i32(frame.sp + 0x8D4) = frame.sp + 0x258;
    i32(frame.sp + 0x948) = frame.sp + 0x544;
    i32(frame.sp + 0x950) = frame.sp + 0x194;
    i32(frame.sp + 0x95C) = frame.sp + 0x558;
    i32(frame.sp + 0x968) = frame.sp + 0x1B2;
    i32(frame.sp + 0x96C) = frame.sp + 0x56C;
    i32(frame.sp + 0x970) = frame.sp + 0x1BD;
    i32(frame.sp + 0x880) = frame.sp + 0x580;
    i32(frame.sp + 0x974) = frame.sp + 0x1C8;
    i32(frame.sp + 0x890) = frame.sp + 0x594;
    i32(frame.sp + 0x944) = frame.sp + 0x2C8;
    i32(frame.sp + 0x89C) = frame.sp + 0x5A8;
    i32(frame.sp + 0x8B0) = frame.sp + 0x354;
    i32(frame.sp + 0x8AC) = frame.sp + 0x5BC;
    i32(frame.sp + 0x918) = frame.sp + 0x290;
    i32(frame.sp + 0x8B8) = frame.sp + 0x5D0;
    i32(frame.sp + 0x930) = frame.sp + 0x2AE;
    i32(frame.sp + 0x8C0) = frame.sp + 0x5E4;
    i32(frame.sp + 0x934) = frame.sp + 0x2B9;
    i32(frame.sp + 0x8C8) = frame.sp + 0x5F8;
    i32(frame.sp + 0x940) = frame.sp + 0x2C4;
    i32(frame.sp + 0x8D8) = frame.sp + 0x60C;
    i32(frame.sp + 0x914) = frame.sp + 0x3C4;
    i32(frame.sp + 0x8F0) = frame.sp + 0x620;
    i32(frame.sp + 0x88C) = frame.sp + 0x450;
    i32(frame.sp + 0x90C) = frame.sp + 0x634;
    i32(frame.sp + 0x8CC) = frame.sp + 0x38C;
    i32(frame.sp + 0x924) = frame.sp + 0x648;
    i32(frame.sp + 0x8F4) = frame.sp + 0x3AA;
    i32(frame.sp + 0x92C) = frame.sp + 0x65C;
    i32(frame.sp + 0x900) = frame.sp + 0x3B5;
    i32(frame.sp + 0x93C) = frame.sp + 0x670;
    i32(frame.sp + 0x910) = frame.sp + 0x3C0;
    i32(frame.sp + 0x954) = frame.sp + 0x684;
    i32(frame.sp + 0x964) = frame.sp + 0x698;
    i32(frame.sp + 0x888) = frame.sp + 0x6C0;
    i32(frame.sp + 0x898) = frame.sp + 0x6E0;
    for (;;) {
        call(f_003A7068, 0x37CB20, frame.sp, 0x42DC48 /* "Eve Standings" */, 0x430000);
        v83 = i32(frame.sp + 0x87C);
        i32(frame.sp + 0x84) = 0x42DD60;
        i32(frame.sp + 0x80) = 0;
        i32(v83 + 0x4C) = 0;
        i32(v83 + 0x50) = 0x4183F0;
        call(f_002BA1C0, 0x37CB64, v83 + 0x74, Num(0.2f));
        i32(v83 + 0x60) = 2;
        i32(v83 + 0xDC) = 0x42DDC0;
        i32(v83 + 0x54) = 0;
        i32(v83 + 0x88) = 0;
        i32(v83 + 0x94) = 0;
        i32(v83 + 0x5C) = 0;
        i32(v83 + 0x7C) = 0;
        i32(v83 + 0xD8) = 0;
        v98 = i32(frame.sp + 0x87C);
        call(f_0037E3C8, 0x37CB94, v83 + 0xC8);
        i32(v98 + 0x14C) = 0x4183F0;
        v106 = i32(frame.sp + 0x87C);
        i32(v98 + 0x148) = 0;
        call(f_002BA1C0, 0x37CBB4, v106 + 0x170, Num(0.2f));
        i32(v98 + 0x15C) = 2;
        i32(v98 + 0x1D8) = 0x42DDC0;
        i32(v98 + 0x150) = 0;
        i32(v98 + 0x184) = 0;
        i32(v98 + 0x190) = 0;
        i32(v98 + 0x158) = 0;
        i32(v98 + 0x178) = 0;
        i32(v98 + 0x1D4) = 0;
        v112 = i32(frame.sp + 0x87C);
        call(f_0037E3C8, 0x37CBE4, v98 + 0x1C4);
        i32(v112 + 0x248) = 0x4183F0;
        v120 = i32(frame.sp + 0x87C);
        i32(v112 + 0x244) = 0;
        call(f_002BA1C0, 0x37CC04, v120 + 0x26C, Num(0.2f));
        i32(v112 + 0x258) = 2;
        i32(v112 + 0x2D4) = 0x42DDC0;
        i32(v112 + 0x24C) = 0;
        i32(v112 + 0x280) = 0;
        i32(v112 + 0x28C) = 0;
        i32(v112 + 0x254) = 0;
        i32(v112 + 0x274) = 0;
        i32(v112 + 0x2D0) = 0;
        v126 = i32(frame.sp + 0x87C);
        call(f_0037E3C8, 0x37CC30, v112 + 0x2C0);
        i32(v126 + 0x344) = 0x4183F0;
        i32(v126 + 0x340) = 0;
        call(f_002BA1C0, 0x37CC50, v126 + 0x368, Num(0.2f));
        i32(v126 + 0x354) = 2;
        i32(v126 + 0x3D0) = 0x42DDC0;
        i32(v126 + 0x348) = 0;
        i32(v126 + 0x37C) = 0;
        i32(v126 + 0x388) = 0;
        i32(v126 + 0x350) = 0;
        i32(v126 + 0x370) = 0;
        i32(v126 + 0x3CC) = 0;
        call(f_0037E3C8, 0x37CC78, v126 + 0x3BC);
        v142 = i32(frame.sp + 0x960);
        i32(0x3E5C10) = v142;
        i32(frame.sp + 0x488) = 0;
        i32(v126) = 0;
        i8(v142 + 0x28) = 0;
        i8(v142 + 0x46) = 0;
        i8(v142 + 0x51) = 0;
        i8(v142 + 0x5C) = 0;
        v145 = i32(frame.sp + 0x8DC);
        i32(v145) = 0;
        v146 = i32(frame.sp + 0x8F8);
        i32(v146) = 0;
        v147 = i32(frame.sp + 0x8E8);
        i32(v147) = 0;
        v148 = i32(frame.sp + 0x8E4);
        i32(v148) = 0;
        v149 = i32(frame.sp + 0x904);
        i32(v126 + 0xFC) = 0;
        i32(v149) = 0;
        v150 = i32(frame.sp + 0x8FC);
        i32(v150) = 0;
        i8(v142 + 0x158) = 0;
        i8(v142 + 0x124) = 0;
        i8(v142 + 0x142) = 0;
        i8(v142 + 0x14D) = 0;
        i32(v145 + 0xFC) = 0;
        i32(v146 + 0xFC) = 0;
        i32(v147 + 0xFC) = 0;
        i32(v148 + 0xFC) = 0;
        i32(v149 + 0xFC) = 0;
        i32(v126 + 0x1F8) = 0;
        i32(v150 + 0xFC) = 0;
        i8(v142 + 0x254) = 0;
        i8(v142 + 0x220) = 0;
        i8(v142 + 0x23E) = 0;
        i8(v142 + 0x249) = 0;
        i32(v145 + 0x1F8) = 0;
        i32(v146 + 0x1F8) = 0;
        i32(v147 + 0x1F8) = 0;
        i32(v148 + 0x1F8) = 0;
        i32(v149 + 0x1F8) = 0;
        i32(v126 + 0x2F4) = 0;
        i32(v150 + 0x1F8) = 0;
        i8(v142 + 0x31C) = 0;
        i8(v142 + 0x350) = 0;
        i8(v142 + 0x33A) = 0;
        i8(v142 + 0x345) = 0;
        i32(v145 + 0x2F4) = 0;
        i32(v146 + 0x2F4) = 0;
        i32(v147 + 0x2F4) = 0;
        i32(v149 + 0x2F4) = 0;
        i32(v148 + 0x2F4) = 0;
        i32(v150 + 0x2F4) = 0;
        if (call(f_00120C50, 0x37CD60, kKeep, v148, v149, v150) <= 0) {
            i32(frame.sp + 0x484) = 0;
            v329 = 0;
        } else {
            v156 = 0;
            i32(frame.sp + 0x484) = call(f_0012A270, 0x37CD70);
            v160 = call(f_00120C50, 0x37CD78);
            call(f_00120CB0, 0x37CD84, v160 - 1);
            call(f_00120D40, 0x37CD90, v160 - 1, frame.sp + 0x490);
            call(f_00120D10, 0x37CD98, frame.sp + 0x680);
            call(f_003A6130, 0x37CDB0, frame.sp + 0x680, i32(frame.sp + 0x860), 0x10, 0x37E2E0, 0x380000);
            v185 = i32(frame.sp + 0x484);
            if (v185 <= 0) {
                v329 = v185;
            } else {
                for (;;) {
                    v193 = i32(frame.sp + 0x960) + v156 * 0xFC + 0x24;
                    v194 = call(f_0012A2D8, 0x37CDDC, v156);
                    v198 = i32(v194 + 4);
                    i8(v193 + 4) = 0;
                    i32(v193) = v198;
                    if (v198 >= 0) {
                        v199 = call(f_0012A560, 0x37CDF8, v198);
                        call(f_003A7C70, 0x37CE08, v193 + 4, v199 + 8, 0x1E);
                        i8(v193 + 0x22) = 0;
                    }
                    v208 = i32(v193);
                    i32(frame.sp + 0x870) = v193 + 0xA4;
                    i32(v193 + 0xA4) = 0;
                    v211 = v208;
                    i32(v193 + 0xA0) = 0;
                    if (v208 < 0) {
                        i32(frame.sp + 0x878) = v156 + 1;
                        v220 = v193 + 0xB4;
                        i32(frame.sp + 0x8EC) = v193 + 0x3C;
                        v221 = v193 + 0xB0;
                        v222 = v193 + 0xC8;
                    } else {
                        v212 = i32(frame.sp + 0x860);
                        v213 = -1;
                        if (v212 <= 0) {
                            i32(frame.sp + 0x878) = v156 + 1;
                            i32(frame.sp + 0x8EC) = v193 + 0x3C;
                            v219 = i32(frame.sp + 0x8B4) + 8;
                            v220 = v193 + 0xB4;
                            v221 = v193 + 0xB0;
                            v222 = v193 + 0xC8;
                        } else {
                            v216 = v156 + 1;
                            if (i32(frame.sp + 0x680) == v208) {
                                i32(frame.sp + 0x878) = v216;
                                v213 = 0;
                                v219 = i32(frame.sp + 0x8B4) + 8;
                                v220 = v193 + 0xB4;
                                v221 = v193 + 0xB0;
                                v222 = v193 + 0xC8;
                                i32(frame.sp + 0x8EC) = v193 + 0x3C;
                                v223 = i32(frame.sp + 0x958);
                                goto L37CEFC;
                            }
                            i32(frame.sp + 0x878) = v216;
                            v219 = i32(frame.sp + 0x8B4) + 8;
                            i32(frame.sp + 0x8EC) = v193 + 0x3C;
                            v220 = v193 + 0xB4;
                            v221 = v193 + 0xB0;
                            v222 = v193 + 0xC8;
                            i = 1;
                            v227 = i32(frame.sp + 0x94C);
                            for (;;) {
                                v228 = i * 0x10;
                                if (i >= v212) break;
                                if (i32(v227 + v228) == v211) {
                                    v213 = i;
                                    break;
                                }
                                ++i;
                            }
                        }
                        v223 = i32(frame.sp + 0x958);
                        if (v213 < 0) {
                            call(f_00331DF0, 0x37CEF8, 0x42DAF8 /* "fill_driver_points: didn't find driver %d in EVE results" */, v211);
                            v223 = i32(frame.sp + 0x958);
                        }
L37CEFC:
                        i32(v193 + 0xA0) = i32(v223 + v213 * 0x10);
                        v245 = i32(frame.sp + 0x8B4);
                        v246 = i32(v245 + 0x1E0);
                        v247 = -1;
                        if (v246 > 0) {
                            j = 1;
                            if (i32(v245) == v211) {
                                v251 = 0;
                                goto L37CF78;
                            }
                            v252 = i32(frame.sp + 0x8B4);
                            for (;;) {
                                v253 = j * 0x10;
                                if (j >= v246) break;
                                if (i32(v252 + v253) == v211) {
                                    v247 = j;
                                    break;
                                }
                                ++j;
                            }
                            v251 = v247 * 0x10;
                            if (v247 >= 0) goto L37CF78;
                        }
                        call(f_00331DF0, 0x37CF74, 0x42DB38 /* "fill_driver_points: didn't find driver %d in CONTEST results" */, v211);
                        v251 = v247 * 0x10;
L37CF78:
                        i32(i32(frame.sp + 0x870)) = i32(v219 + v251);
                        v208 = i32(v193);
                    }
                    i32(v193 + 0xB0) = 0;
                    if (v208 >= 0) {
                        k = 0;
                        v271 = call(f_002021C0, 0x37CFC0, v208);
                        i32(v193 + 0xB0) = v271;
                        if (v271 > 0) {
                            v274 = v220;
                            for (;;) {
                                v277 = call(f_00202100, 0x37CFDC, k, v208);
                                ++k;
                                v280 = i32(v221);
                                i32(v274) = v277;
                                i32(v274 + 4) = v277 + 0x19;
                                v274 += 8;
                                if (k >= v280) break;
                            }
                        }
                        v208 = i32(v193);
                    }
                    if (v208 >= 0) i32(v193 + 0xC4) = call(f_00201FF0, 0x37D010, v208);
                    v287 = call(f_0036E798, 0x37D01C);
                    v291 = i32(frame.sp + 0x860);
                    if (v287 == 0) {
                        v320 = i32(v193 + 0xB0);
                        i32(v222 + 0x18) = v220;
                        i32(v222 + 0x1C) = v320;
                        i32(v222 + 0x28) = 0;
                    } else {
                        m = 0;
                        if (v291 > 0) {
                            v295 = i32(frame.sp + 0x94C);
                            if (i32(frame.sp + 0x680) != i32(v193)) {
                                v296 = i32(frame.sp + 0x958);
                                v297 = v295;
                                for (;;) {
                                    n = 0;
                                    for (;;) {
                                        v303 = n;
                                        v304 = n < call(f_0012A270, 0x37D058);
                                        ++n;
                                        if (v304 == 0) {
                                            v311 = i32(frame.sp + 0x860);
                                            break;
                                        }
                                        if (call(f_0012A220, 0x37D070, i32(v297), v303) != 0) {
                                            v311 = i32(frame.sp + 0x860);
                                            if (i32(v296) == i32(v193 + 0xA0)) goto L37D0BC;
                                            break;
                                        }
                                    }
                                    ++m;
                                    v295 += 0x10;
                                    v296 += 0x10;
                                    v297 += 0x10;
                                    if (m >= v311 || i32(v295) == i32(v193)) break;
                                }
                            }
                        }
L37D0BC:
                        v318 = i32(v193 + 0xB0);
                        v319 = i32(v193 + 0xC4);
                        i32(v222 + 0x18) = v220;
                        i32(v222 + 0x28) = v319;
                        i32(v222 + 0x1C) = v318;
                    }
                    v321 = i32(v193 + 0xA4);
                    v322 = i32(v193 + 0xA0);
                    v156 = i32(frame.sp + 0x878);
                    v324 = i32(frame.sp + 0x484);
                    i32(i32(frame.sp + 0x8EC) + 0x20) = 0;
                    f32(v193 + 0xA8) = to_float(v322 - v321);
                    if (v156 >= v324) {
                        v329 = v324;
                        break;
                    }
                }
            }
            if (v329 >= 4) goto L37D1EC;
        }
        v339 = v329 * 0xFC;
        v340 = (0 - v329) & 3;
        v346 = v339 + i32(frame.sp + 0x87C);
        v347 = v339 + i32(frame.sp + 0x960) + 0x60;
        if (v340 != 0) {
            i32(v346) = -1;
            if (v340 >= 2) {
                if (v340 >= 3) {
                    ++v329;
                    i32(v347 + 0x20) = 1;
                    v346 += 0xFC;
                    v347 += 0xFC;
                    i32(v346) = -1;
                }
                ++v329;
                i32(v347 + 0x20) = 1;
                v346 += 0xFC;
                v347 += 0xFC;
                i32(v346) = -1;
            }
            ++v329;
            i32(v347 + 0x20) = 1;
            v346 += 0xFC;
            v347 += 0xFC;
            if (v329 >= 4) goto L37D1EC;
        }
        for (;;) {
            i32(v346) = -1;
            v329 += 4;
            i32(v347 + 0x20) = 1;
            i32(v346 + 0xFC) = -1;
            i32(v347 + 0x11C) = 1;
            i32(v346 + 0x1F8) = -1;
            i32(v347 + 0x218) = 1;
            i32(v346 + 0x2F4) = -1;
            i32(v347 + 0x314) = 1;
            v346 += 0x3F0;
            v347 += 0x3F0;
            if (v329 >= 4) break;
        }
L37D1EC:
        v352 = i32(frame.sp + 0x8B4);
        i32(v352 + 4) = 5;
        i32(v352 + 0xC) = 0;
        i32(v352 + 0x10) = 0;
        i32(v352 + 8) = i32(frame.sp + 0x960);
        v368 = i32(frame.sp + 0x8BC);
        i32(v368 + 4) = 5;
        i32(v368 + 0xC) = 0;
        i32(v368 + 0x10) = 0;
        i32(v368 + 8) = i32(frame.sp + 0x8A8);
        v377 = i32(frame.sp + 0x8C4);
        i32(v377 + 4) = 5;
        i32(v377 + 0xC) = 0;
        i32(v377 + 0x10) = 0;
        i32(v377 + 8) = i32(frame.sp + 0x920);
        v385 = i32(frame.sp + 0x8D0);
        i32(v385 + 0xC) = 0x1E;
        i32(v385 + 4) = 3;
        i32(v385 + 0x10) = 0;
        i32(v385 + 8) = i32(frame.sp + 0x884);
        v391 = i32(frame.sp + 0x8E0);
        i32(v391 + 0xC) = 0xA;
        i32(v391 + 4) = 3;
        i32(v391 + 0x10) = 0;
        i32(v391 + 8) = i32(frame.sp + 0x894);
        v399 = i32(frame.sp + 0x908);
        i32(frame.sp + 0x5A8) = 0x42DCE8 /* "awards3" */;
        i32(v399 + 4) = 3;
        i32(frame.sp + 0x5BC) = 0x42DCF0 /* "player3" */;
        i32(v399 + 0xC) = 0xA;
        i32(frame.sp + 0x5D0) = 0x42DCF8 /* "pnts3" */;
        i32(v399 + 8) = i32(frame.sp + 0x8A0);
        i32(frame.sp + 0x5E4) = 0x42DD00 /* "dpnts3" */;
        i32(i32(frame.sp + 0x908) + 0x10) = 0;
        i32(frame.sp + 0x4A4) = 0x42DC68 /* "player_info_1" */;
        i32(frame.sp + 0x4B8) = 0x42DC78 /* "awards1" */;
        i32(frame.sp + 0x4CC) = 0x42DC80 /* "player1" */;
        v414 = i32(frame.sp + 0x91C);
        i32(frame.sp + 0x490) = 0x42DC58 /* "standings" */;
        i32(frame.sp + 0x4E0) = 0x42DC88 /* "pnts1" */;
        i32(frame.sp + 0x634) = 0x42DD28 /* "player4" */;
        i32(frame.sp + 0x4F4) = 0x42DC90 /* "dpnts1" */;
        i32(frame.sp + 0x648) = 0x42DD30 /* "pnts4" */;
        i32(frame.sp + 0x508) = 0x42DC98 /* "place1" */;
        i32(frame.sp + 0x65C) = 0x42DD38 /* "dpnts4" */;
        i32(v414 + 4) = 3;
        i32(v414 + 8) = i32(frame.sp + 0x8A4);
        i32(v414 + 0xC) = 2;
        i32(v414 + 0x10) = 0;
        i32(i32(frame.sp + 0x928) + 4) = 5;
        v431 = i32(frame.sp + 0x928);
        i32(v431 + 0xC) = 0;
        v432 = i32(frame.sp + 0x898);
        i32(v431 + 0x10) = 0;
        v433 = i32(frame.sp + 0x938);
        i32(v433 + 4) = 5;
        i32(v433 + 0xC) = 0;
        i32(v433 + 0x10) = 0;
        i32(v431 + 8) = i32(frame.sp + 0x874);
        v435 = i32(frame.sp + 0x948);
        i32(v435 + 0xC) = 0x1E;
        i32(v435 + 4) = 3;
        i32(v435 + 0x10) = 0;
        i32(i32(frame.sp + 0x938) + 8) = i32(frame.sp + 0x8D4);
        v438 = i32(frame.sp + 0x95C);
        i32(v438 + 0xC) = 0xA;
        i32(v438 + 4) = 3;
        i32(v438 + 0x10) = 0;
        i32(i32(frame.sp + 0x948) + 8) = i32(frame.sp + 0x950);
        v441 = i32(frame.sp + 0x96C);
        i32(v441 + 0xC) = 0xA;
        i32(v441 + 4) = 3;
        i32(v441 + 0x10) = 0;
        i32(i32(frame.sp + 0x95C) + 8) = i32(frame.sp + 0x968);
        v444 = i32(frame.sp + 0x880);
        i32(v444 + 0xC) = 2;
        i32(v444 + 4) = 3;
        i32(i32(frame.sp + 0x96C) + 8) = i32(frame.sp + 0x970);
        v447 = i32(frame.sp + 0x880);
        i32(v447 + 0x10) = 0;
        i32(frame.sp + 0x51C) = 0x42DCA0 /* "player_info_2" */;
        i32(frame.sp + 0x530) = 0x42DCB0 /* "awards2" */;
        i32(frame.sp + 0x544) = 0x42DCB8 /* "player2" */;
        i32(frame.sp + 0x558) = 0x42DCC0 /* "pnts2" */;
        i32(frame.sp + 0x56C) = 0x42DCC8 /* "dpnts2" */;
        v448 = i32(frame.sp + 0x890);
        i32(frame.sp + 0x580) = 0x42DCD0 /* "place2" */;
        i32(frame.sp + 0x594) = 0x42DCD8 /* "player_info_3" */;
        i32(v448 + 4) = 5;
        i32(v447 + 8) = i32(frame.sp + 0x974);
        i32(v448 + 8) = i32(frame.sp + 0x944);
        i32(v448 + 0xC) = 0;
        i32(v448 + 0x10) = 0;
        v451 = i32(frame.sp + 0x89C);
        i32(v451 + 4) = 5;
        i32(v451 + 0xC) = 0;
        i32(v451 + 0x10) = 0;
        v452 = i32(frame.sp + 0x8AC);
        i32(v452 + 0xC) = 0x1E;
        i32(v452 + 4) = 3;
        i32(v452 + 0x10) = 0;
        i32(v451 + 8) = i32(frame.sp + 0x8B0);
        v454 = i32(frame.sp + 0x8B8);
        i32(v454 + 0xC) = 0xA;
        i32(v454 + 4) = 3;
        i32(v454 + 0x10) = 0;
        i32(v452 + 8) = i32(frame.sp + 0x918);
        v456 = i32(frame.sp + 0x8C0);
        i32(v456 + 0xC) = 0xA;
        i32(v456 + 4) = 3;
        i32(v456 + 0x10) = 0;
        i32(v454 + 8) = i32(frame.sp + 0x930);
        v458 = i32(frame.sp + 0x8C8);
        i32(v458 + 4) = 3;
        i32(v458 + 0xC) = 2;
        i32(v458 + 0x10) = 0;
        i32(v456 + 8) = i32(frame.sp + 0x934);
        v460 = i32(frame.sp + 0x8D8);
        i32(v460 + 4) = 5;
        v461 = i32(frame.sp + 0x940);
        i32(v460 + 0xC) = 0;
        i32(v460 + 0x10) = 0;
        i32(v458 + 8) = v461;
        v462 = i32(frame.sp + 0x8F0);
        i32(frame.sp + 0x60C) = 0x42DD10 /* "player_info_4" */;
        i32(frame.sp + 0x5F8) = 0x42DD08 /* "place3" */;
        i32(v462 + 4) = 5;
        i32(v460 + 8) = i32(frame.sp + 0x914);
        i32(frame.sp + 0x620) = 0x42DD20 /* "awards4" */;
        i32(v462 + 0xC) = 0;
        i32(v462 + 0x10) = 0;
        i32(v462 + 8) = i32(frame.sp + 0x88C);
        v465 = i32(frame.sp + 0x90C);
        i32(v465 + 0xC) = 0x1E;
        i32(v465 + 4) = 3;
        i32(v465 + 0x10) = 0;
        i32(v465 + 8) = i32(frame.sp + 0x8CC);
        v467 = i32(frame.sp + 0x924);
        i32(v467 + 0xC) = 0xA;
        i32(v467 + 4) = 3;
        i32(v467 + 0x10) = 0;
        i32(v467 + 8) = i32(frame.sp + 0x8F4);
        v470 = i32(frame.sp + 0x92C);
        i32(v470 + 0xC) = 0xA;
        i32(v470 + 4) = 3;
        i32(v470 + 0x10) = 0;
        i32(v470 + 8) = i32(frame.sp + 0x900);
        v473 = i32(frame.sp + 0x93C);
        i32(v473 + 0xC) = 2;
        i32(v473 + 4) = 3;
        i32(v473 + 0x10) = 0;
        i32(v473 + 8) = i32(frame.sp + 0x910);
        v475 = i32(frame.sp + 0x954);
        i32(v475 + 4) = 3;
        i32(v475 + 0xC) = 0x64;
        i32(v475 + 0x10) = 0;
        i32(v475 + 8) = frame.sp;
        i32(frame.sp + 0x670) = 0x42DD40 /* "place4" */;
        v476 = i32(frame.sp + 0x964);
        i32(frame.sp + 0x684) = 0x42DD48 /* "title" */;
        i32(v476 + 4) = 6;
        i32(frame.sp + 0x698) = 0x42D970;
        i32(v476 + 0x10) = 0xD;
        i32(v476 + 8) = 0;
        i32(v476 + 0xC) = -2;
        v480 = u64(0x4DDB78);
        v481 = i32(0x4DDB80);
        u64(frame.sp + 0x6AC) = u64(0x4DDB70);
        u64(frame.sp + 0x6B4) = v480;
        i32(frame.sp + 0x6BC) = v481;
        call(f_003A5FD0, 0x37D634, v432, 0, 0x14);
        i32(frame.sp + 0x6E0) = 0x42DD50 /* "awards.lyt" */;
        i32(frame.sp + 0x6E4) = i32(frame.sp + 0x8B4);
        u64(frame.sp + 0x6C0) = u64(frame.sp + 0x6E0);
        u64(frame.sp + 0x6C8) = u64(frame.sp + 0x6E8);
        i32(frame.sp + 0x6D0) = i32(frame.sp + 0x6F0);
        v495 = call(f_00270C10, 0x37D680, i32(frame.sp + 0x888), -999, -999, 1);
        v502 = call(f_0037DF50, 0x37D694, i32(frame.sp + 0x960), 2);
        if (v495 == -2) return ret(v502);
    }
}
DECOMP_PORT(0037C8E8, kDiffNoResult)

// CareerCountersStaticInit
static void decomp_0037D6D0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x37D6E4, 0x4DDB88);
    i32(0x4DDB74) = 0x7B;
    i32(0x4DDB68) = 0x7F000000;
    i32(0x4DDB70) = 0;
    i32(0x4DDB80) = 0;
    i32(0x4DDB78) = 0;
    i32(0x4DDB7C) = 0;
    return ret(0x4DDB70);
}
DECOMP_PORT(0037D6D0, 0)

// CareerPointsPageKeyDown
static void decomp_0037D720(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13;
    int32_t v14;
    int32_t i;
    int32_t v21;
    if ((b & 0xFFFF) != 0xD) {
        v13 = 0;
    } else {
        v13 = 0;
        if (call(f_0036E798, 0x37D744) != 0) {
            v14 = i32(self + 0x414);
            i = 0;
            if (v14 <= 0) {
                if (v13 == 0) goto L1;
            } else {
                for (;;) {
                    v21 = i * 0xFC;
                    ++i;
                    if (to_int(f32(self + v21 + 0xCC)) != i32(self + v21 + 0xC4)) break;
                    if (i >= v14) goto L1;
                }
            }
            call(f_0037E300, 0x37D7B0, self);
            v13 = 1;
            return ret(v13);
L1:
            if (i32(self + 0x418) != 0) {
                v13 = 0;
            } else {
                i32(self + 0x418) = 1;
                call(f_0037DFE0, 0x37D7DC, self, 0);
                v13 = 1;
            }
        }
    }
    return ret(v13);
}
DECOMP_PORT(0037D720, 0)

// CareerPointsPageUpdate
static void decomp_0037D7F8(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    uint64_t v135;
    int32_t v16;
    int32_t i;
    int32_t v145;
    int32_t v147;
    int32_t v149;
    int32_t k;
    int32_t v24;
    int32_t v25;
    int32_t v154;
    int32_t v158;
    Num r33;
    int32_t v167;
    Num r42;
    int32_t v170;
    Num r44;
    int32_t v171;
    Num r48;
    int32_t v180;
    int32_t v186;
    int32_t v187;
    int32_t v80;
    int32_t v84;
    Num r90;
    int32_t v98;
    int32_t v101;
    int32_t v102;
    int32_t v103;
    int32_t v109;
    int32_t v111;
    Num r112;
    int32_t v116;
    int32_t v118;
    int32_t v119;
    int32_t v120;
    int32_t j;
    int32_t v123;
    v16 = i32(self + 0x414);
    i = 0;
    if (v16 <= 0) {
        v80 = 0;
    } else {
        for (;;) {
            v24 = self + i * 0xFC + 0x24;
            v25 = i32(v24 + 0xA4);
            if (v25 <= 0) {
                f32(v24 + 0xAC) = 1.0f;
                f32(v24 + 0xA8) = to_float(i32(v24 + 0xA0));
            } else {
                r33 = call_f(f_002718F8, 0x37D87C);
                r42 = min(1.0f, f32(v24 + 0xAC) + r33 * (1.0f / to_float(v25) * 25.0f));
                f32(v24 + 0xAC) = r42;
                if (!(r42 < -1.0f)) {
                    if (!(1.0f < r42)) {
                        r48 = r42 * r42;
                        if (!(0.0f < r42)) {
                            r44 = r48 * (r42 * -2.0f) - r42 * (r42 * 3.0f);
                        } else {
                            r44 = r48 * (r42 * -2.0f) + r42 * (r42 * 3.0f);
                        }
                    } else {
                        r44 = 1.0f;
                    }
                } else {
                    r44 = -1.0f;
                }
                v16 = i32(self + 0x414);
                f32(v24 + 0xA8) = to_float(i32(v24 + 0xA0)) + to_float(i32(v24 + 0xA4)) * (r44 - 1.0f);
            }
            ++i;
            if (i >= v16) {
                v80 = 0;
                break;
            }
        }
    }
    if (v16 > 0) {
        for (;;) {
            v84 = v80 * 8;
            r90 = f32(v80 * 0xFC + self + 0xCC);
            i32(frame.sp + v84) = v80;
            ++v80;
            f32(frame.sp + v84 + 4) = bits(to_int(r90));
            if (v80 >= v16) break;
        }
    }
    v98 = call(f_003A6130, 0x37DA08, frame.sp, i32(self + 0x414), 8, 0x37E2F0);
    v101 = i32(self + 0x414);
    v102 = v101;
    v103 = 0;
    if (v102 > 0) {
        for (;;) {
            v109 = 0;
            v111 = self + v103 * 0xFC + 0x24;
            if (v102 <= 0) {
                v116 = v103 + 1;
            } else {
                r112 = f32(v111 + 0xA8);
                v116 = v103 + 1;
                if (i32(frame.sp + 4) != to_int(r112)) {
                    v118 = v111 + 0x22;
                    v119 = v111 + 0x2D;
                    v120 = v111 + 0x38;
                    j = 1;
                    for (;;) {
                        v123 = j * 8;
                        if (j >= v101) goto L37DAB8;
                        if (i32(frame.sp + v123 + 4) == to_int(r112)) {
                            i32(v111 + 0x9C) = j + 1;
                            goto L1;
                        }
                        ++j;
                    }
                } else {
                    v109 = 1;
                    i32(v111 + 0x9C) = 1;
                }
            }
            v118 = v111 + 0x22;
            v119 = v111 + 0x2D;
            v120 = v111 + 0x38;
L37DAB8:
            if (v109 == 0) {
                v135 = call_wide(f_003A3CC8, 0x37DAD4, Num(f32(v111 + 0xA8)));
                call(f_00331DF0, 0x37DAE8, 0x42DBD8 /* "Didn't find '%s' (player %d) in POINTS list (%d points)" */, v111 + 4, v116, v135);
                v145 = i32(self + 0x414);
                goto L37DAEC;
            }
L1:
            v145 = i32(self + 0x414);
L37DAEC:
            v147 = i32(v111 + 0x98);
            v149 = v145;
            if (v145 > 0) {
                k = 1;
                if (i32(frame.sp) != v103) {
                    for (;;) {
                        v154 = k * 8;
                        if (k >= v149) goto L37DB44;
                        if (i32(frame.sp + v154) == v103) {
                            i32(v111 + 0x98) = k;
                            break;
                        }
                        ++k;
                    }
                } else {
                    i32(v111 + 0x98) = 0;
                }
                v158 = i32(v111 + 0x98);
                goto L37DB5C;
            }
L37DB44:
            call(f_00331DF0, 0x37DB58, 0x42DC10 /* "Didn't find '%s' (player %d) in PLACE list" */, v111 + 4, v116, v145, v149);
            v158 = i32(v111 + 0x98);
L37DB5C:
            v167 = i32(self + 0x1C);
            v170 = v158 * i32(self + 0x20);
            v171 = i32(self + 0x18);
            if (v147 != v158) {
                i32(v111 + 0x94) = 1;
                i32(v111 + 0x8C) = v171;
                i32(v111 + 0x90) = v167 + v170;
                i32(v111 + 0x7C) = 0;
            }
            v180 = to_int(f32(v111 + 0xA8));
            call(f_003A7068, 0x37DBB0, v118, 0x42DC40, v180);
            v186 = i32(v111 + 0xA0);
            v187 = v186 - v180;
            if (v180 == v186) v187 = i32(v111 + 0xA4);
            call(f_003A7068, 0x37DBCC, v119, 0x42DC40, v187);
            call(f_003A7068, 0x37DBDC, v120, 0x42DC40, i32(v111 + 0x9C));
            if (i32(self + 0x418) != 0) i32(v111 + 0xF8) = 1;
            v102 = i32(self + 0x414);
            v103 = v116;
            v98 = v103 < v102;
            v101 = v102;
            if (v98 == 0) break;
        }
    }
    return ret(v98);
}
DECOMP_PORT(0037D7F8, 0)

// CareerPointsPageOpen
static void decomp_0037DC38(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    int32_t v128;
    int32_t v133;
    int32_t v134;
    int32_t i;
    int32_t v16;
    int32_t v23;
    int32_t v28;
    Num r34;
    int32_t v38;
    int32_t v42;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v55;
    Num r56;
    int32_t v64;
    int32_t v66;
    int32_t v67;
    int32_t v68;
    int32_t j;
    int32_t v71;
    uint64_t v84;
    int32_t v94;
    int32_t v97;
    int32_t k;
    int32_t v102;
    int32_t v106;
    int32_t v121;
    int32_t v122;
    int32_t v124;
    int32_t v125;
    i = 0;
    v16 = page::height(self);
    v23 = i32(self + 0x414);
    i32(self + 0x18) = page::left(self);
    i32(self + 0x1C) = page::top(self);
    i32(self + 0x20) = (-1 < v16 ? v16 : v16 + 3) >> 2;
    if (v23 <= 0) {
        v38 = i32(self + 0x414);
    } else {
        for (;;) {
            v28 = i * 8;
            r34 = f32(i * 0xFC + self + 0xCC);
            i32(frame.sp + v28) = i;
            ++i;
            f32(frame.sp + v28 + 4) = bits(to_int(r34));
            if (i >= v23) {
                v38 = i32(self + 0x414);
                break;
            }
        }
    }
    v42 = call(f_003A6130, 0x37DD04, frame.sp, v38, 8, 0x37E2F0, v23);
    v45 = i32(self + 0x414);
    v46 = v45;
    v47 = 0;
    if (v46 > 0) {
        for (;;) {
            v55 = self + v47 * 0xFC + 0x24;
            if (v46 > 0) {
                r56 = f32(v55 + 0xA8);
                if (i32(frame.sp + 4) != to_int(r56)) {
                    v64 = v47 + 1;
                    i32(frame.sp + 0x20) = v55 + 0x38;
                    v66 = v55 + 0x3C;
                    v67 = v55 + 0x22;
                    v68 = v55 + 0x2D;
                    j = 1;
                    for (;;) {
                        v71 = j * 8;
                        if (j >= v45) goto L37DDE8;
                        if (i32(frame.sp + v71 + 4) == to_int(r56)) {
                            i32(v55 + 0x9C) = j + 1;
                            break;
                        }
                        ++j;
                    }
                } else {
                    i32(v55 + 0x9C) = 1;
                    v64 = v47 + 1;
                    v66 = v55 + 0x3C;
                    v67 = v55 + 0x22;
                    v68 = v55 + 0x2D;
                    i32(frame.sp + 0x20) = v55 + 0x38;
                }
                v94 = i32(self + 0x414);
                goto L37DE14;
            }
            v64 = v47 + 1;
            i32(frame.sp + 0x20) = v55 + 0x38;
            v66 = v55 + 0x3C;
            v67 = v55 + 0x22;
            v68 = v55 + 0x2D;
L37DDE8:
            v84 = call_wide(f_003A3CC8, 0x37DDFC, Num(f32(v55 + 0xA8)));
            call(f_00331DF0, 0x37DE10, 0x42DBD8 /* "Didn't find '%s' (player %d) in POINTS list (%d points)" */, v55 + 4, v64, v84);
            v94 = i32(self + 0x414);
L37DE14:
            v97 = v94;
            if (v94 > 0) {
                k = 1;
                if (i32(frame.sp) != v47) {
                    for (;;) {
                        v102 = k * 8;
                        if (k >= v97) goto L37DE64;
                        if (i32(frame.sp + v102) == v47) {
                            i32(v55 + 0x98) = k;
                            break;
                        }
                        ++k;
                    }
                } else {
                    i32(v55 + 0x98) = 0;
                }
                v106 = i32(self + 0x20);
                goto L37DE7C;
            }
L37DE64:
            call(f_00331DF0, 0x37DE78, 0x42DC10 /* "Didn't find '%s' (player %d) in PLACE list" */, v55 + 4, v64, v94, v97);
            v106 = i32(self + 0x20);
L37DE7C:
            v121 = i32(v55 + 0x98) * v106;
            v122 = i32(self + 0x1C);
            v124 = to_int(f32(v55 + 0xA8));
            i32(v66 + 0x40) = 0;
            v125 = i32(self + 0x18);
            i32(v66 + 0x4C) = 1;
            v128 = v122 + v121;
            i32(v66 + 0x58) = 1;
            i32(v66 + 0x50) = v125;
            i32(v66 + 0x54) = v128;
            i32(v66 + 0x44) = v125;
            i32(v66 + 0x48) = v128;
            call(f_003A7068, 0x37DED4, v67, 0x42DC40, v124);
            v133 = i32(v55 + 0xA0);
            v134 = v133 - v124;
            if (v124 == v133) v134 = i32(v55 + 0xA4);
            call(f_003A7068, 0x37DEF0, v68, 0x42DC40, v134);
            call(f_003A7068, 0x37DF00, i32(frame.sp + 0x20), 0x42DC40, i32(v55 + 0x9C));
            if (i32(self + 0x418) != 0) i32(v55 + 0xF8) = 1;
            v46 = i32(self + 0x414);
            v47 = v64;
            v42 = v47 < v46;
            v45 = v46;
            if (v42 == 0) break;
        }
    }
    return ret(v42);
}
DECOMP_PORT(0037DC38, 0)

// CareerPointsPageDestroy
static void decomp_0037DF50(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42DD60;
    i32(0x3E5C10) = 0;
    if (self != -36 && self + 0x24 != self + 0x414) {
        call(f_0037E368, 0x37DF9C, self + 0x318, 0);
        call(f_0037E368, 0x37DFA8, self + 0x21C, 0);
        call(f_0037E368, 0x37DFB4, self + 0x120, 0);
        call(f_0037E368, 0x37DFC0, self + 0x24, 0);
    }
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(0037DF50, 0)

// CareerPointsPageSort
static void decomp_0037DFE0(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v15;
    int32_t i;
    int32_t v21;
    Num r27;
    int32_t v31;
    int32_t v35;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v46;
    int32_t v48;
    Num r49;
    int32_t v53;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t j;
    int32_t v60;
    uint64_t v72;
    int32_t v82;
    int32_t v84;
    int32_t v86;
    int32_t k;
    int32_t v91;
    int32_t v95;
    int32_t v108;
    int32_t v110;
    int32_t v120;
    int32_t v126;
    int32_t v127;
    i32(frame.sp + 0x20) = b;
    v15 = i32(self + 0x414);
    i = 0;
    if (v15 <= 0) {
        v31 = i32(self + 0x414);
    } else {
        for (;;) {
            v21 = i * 8;
            r27 = f32(i * 0xFC + self + 0xCC);
            i32(frame.sp + v21) = i;
            ++i;
            f32(frame.sp + v21 + 4) = bits(to_int(r27));
            if (i >= v15) {
                v31 = i32(self + 0x414);
                break;
            }
        }
    }
    v35 = call(f_003A6130, 0x37E084, frame.sp, v31, 8, 0x37E2F0, v15);
    v38 = i32(self + 0x414);
    v39 = v38;
    v40 = 0;
    if (v39 > 0) {
        for (;;) {
            v46 = 0;
            v48 = self + v40 * 0xFC + 0x24;
            if (v39 <= 0) {
                v53 = v40 + 1;
            } else {
                r49 = f32(v48 + 0xA8);
                v53 = v40 + 1;
                if (i32(frame.sp + 4) != to_int(r49)) {
                    v55 = v48 + 0x22;
                    v56 = v48 + 0x2D;
                    v57 = v48 + 0x38;
                    j = 1;
                    for (;;) {
                        v60 = j * 8;
                        if (j >= v38) goto L37E138;
                        if (i32(frame.sp + v60 + 4) == to_int(r49)) {
                            i32(v48 + 0x9C) = j + 1;
                            goto L1;
                        }
                        ++j;
                    }
                } else {
                    v46 = 1;
                    i32(v48 + 0x9C) = 1;
                }
            }
            v55 = v48 + 0x22;
            v56 = v48 + 0x2D;
            v57 = v48 + 0x38;
L37E138:
            if (v46 == 0) {
                v72 = call_wide(f_003A3CC8, 0x37E154, Num(f32(v48 + 0xA8)));
                call(f_00331DF0, 0x37E168, 0x42DBD8 /* "Didn't find '%s' (player %d) in POINTS list (%d points)" */, v48 + 4, v53, v72);
                v82 = i32(self + 0x414);
                goto L37E16C;
            }
L1:
            v82 = i32(self + 0x414);
L37E16C:
            v84 = i32(v48 + 0x98);
            v86 = v82;
            if (v82 > 0) {
                k = 1;
                if (i32(frame.sp) != v40) {
                    for (;;) {
                        v91 = k * 8;
                        if (k >= v86) goto L37E1C4;
                        if (i32(frame.sp + v91) == v40) {
                            i32(v48 + 0x98) = k;
                            break;
                        }
                        ++k;
                    }
                } else {
                    i32(v48 + 0x98) = 0;
                }
                v95 = i32(v48 + 0x98);
                goto L37E1DC;
            }
L37E1C4:
            call(f_00331DF0, 0x37E1D8, 0x42DC10 /* "Didn't find '%s' (player %d) in PLACE list" */, v48 + 4, v53, v82, v86);
            v95 = i32(v48 + 0x98);
L37E1DC:
            v108 = i32(self + 0x1C) + v95 * i32(self + 0x20);
            v110 = i32(self + 0x18);
            if (i32(frame.sp + 0x20) == 0) {
                if (v84 != v95) {
                    i32(v48 + 0x94) = 1;
                    i32(v48 + 0x8C) = v110;
                    i32(v48 + 0x90) = v108;
                    i32(v48 + 0x7C) = 0;
                }
            } else {
                i32(v48 + 0x94) = 1;
                i32(v48 + 0x8C) = v110;
                i32(v48 + 0x90) = v108;
                i32(v48 + 0x7C) = 0;
                i32(v48 + 0x88) = 1;
                i32(v48 + 0x80) = v110;
                i32(v48 + 0x84) = v108;
            }
            v120 = to_int(f32(v48 + 0xA8));
            call(f_003A7068, 0x37E260, v55, 0x42DC40, v120);
            v126 = i32(v48 + 0xA0);
            v127 = v126 - v120;
            if (v120 == v126) v127 = i32(v48 + 0xA4);
            call(f_003A7068, 0x37E27C, v56, 0x42DC40, v127);
            call(f_003A7068, 0x37E28C, v57, 0x42DC40, i32(v48 + 0x9C));
            if (i32(self + 0x418) != 0) i32(v48 + 0xF8) = 1;
            v39 = i32(self + 0x414);
            v40 = v53;
            v35 = v40 < v39;
            v38 = v39;
            if (v35 == 0) break;
        }
    }
    return ret(v35);
}
DECOMP_PORT(0037DFE0, kDiffNoResult)

// OrderSmallFirst
static void decomp_0037E2E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 4) - i32(b + 4));
}
DECOMP_PORT(0037E2E0, 0)

// OrderBigFirst
static void decomp_0037E2F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(b + 4) - i32(self + 4));
}
DECOMP_PORT(0037E2F0, 0)

// CareerPointsPageRestart
static void decomp_0037E300(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0x414);
    int32_t i = 0;
    if (v2 > 0) {
        for (;;) {
            int32_t v12 = i * 0xFC;
            ++i;
            f32(self + v12 + 0xD0) = 1.0f;
            f32(self + v12 + 0xCC) = to_float(i32(self + v12 + 0xC4));
            if (i >= v2) break;
        }
    }
    return tail(f_0037DFE0, self, 0, kKeep, kKeep, kKeep, kKeep, kKeep, v2);
}
DECOMP_PORT(0037E300, kDiffNoResult)

// AwardScreenDestroy
static void decomp_0037E368(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0037E630, 0x37E38C, self + 0xC8, 2);
    int32_t v16 = call(f_002BA388, 0x37E398, self + 0x3C, 2);
    if ((b & 1) == 0) return ret(v16);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0037E368, kDiffNoResult)

// AwardListPageClear
static void decomp_0037E3C8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x30) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    return;
}
DECOMP_PORT(0037E3C8, kDiffNoResult)

// AwardListPageDraw
static void decomp_0037E3E8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v72;
    int32_t v19;
    Num r23;
    Num r24;
    Num r26;
    Num r27;
    int32_t v28;
    Num r39;
    Num r40;
    int32_t v55;
    int32_t i;
    Num r60;
    v19 = i32(self + 0x28);
    r23 = to_float(page::width(self));
    r24 = f32(self + 0xC);
    r26 = to_float(page::left(self)) - 320.0f;
    r27 = 240.0f - to_float(page::top(self));
    if (v19 != 0) {
        v28 = i32(self + 0x2C);
        if (v28 == 0) {
            v55 = i32(self + 0x1C);
            goto L37E4D4;
        }
        if (i32(self + 0x30) != 0) {
            r39 = r27 - to_float(bits_of(r24)) * 0.5f;
            r40 = r26 + r23 * 0.5f;
            call(f_0029AD68, 0x37E4A4, v19, v28, (int32_t)0xFF000000u, 0x14, Num(r40 + 2.0f), Num(r39 - 2.0f), Num(0.0f));
            v55 = call(f_0029AD68, 0x37E4C8, i32(self + 0x28), i32(self + 0x2C), -12225, 0x14, r40, r39, Num(0.0f));
            return ret(v55);
        }
    }
    v55 = i32(self + 0x1C);
L37E4D4:
    i = 0;
    if (v55 != 0) {
        r60 = bits(v55);
        if (v55 > 0) {
            for (;;) {
                v72 = i32(i * 8 + i32(self + 0x18));
                ++i;
                call(f_0029AD68, 0x37E534, v72, i32(self + 0x20), (int32_t)0xFF000000u, 9, Num(r26 + 2.0f), Num(r27 - 2.0f), Num(0.0f));
                call(f_0029AD68, 0x37E558, v72, i32(self + 0x20), -1, 9, r26, r27, Num(0.0f));
                v55 = i < i32(self + 0x1C);
                r26 += r23 / to_float(bits_of(r60));
                if (v55 == 0) break;
            }
        }
    }
    return ret(v55);
}
DECOMP_PORT(0037E3E8, 0)

// AwardListPageClose
static void decomp_0037E598(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_00298B00, 0x37E5B0, i32(self + 0x20));
    int32_t v10 = i32(self + 0x2C);
    i32(self + 0x20) = 0;
    if (v10 != 0) v7 = call(f_00298B00, 0x37E5C4, v10);
    i32(self + 0x2C) = 0;
    return ret(v7);
}
DECOMP_PORT(0037E598, 0)

// AwardListPageOpen
static void decomp_0037E5D8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x20) = call(f_00298900, 0x37E5F4, 0x42DB78 /* "awardlist.gtx" */);
    if (i32(self + 0x28) != 0) i32(self + 0x2C) = call(f_00298900, 0x37E60C, 0x42DB88 /* "awardlistfinal.gtx" */);
    int32_t v18 = call(f_0029B2C8, 0x37E618, i32(self + 0x20));
    i32(self + 0x24) = v18;
    return ret(v18);
}
DECOMP_PORT(0037E5D8, 0)

// AwardListPageDestroy
static void decomp_0037E630(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42DDC0;
    call(f_0037E3C8, 0x37E658, self);
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(0037E630, 0)

// PointFromWhole
static void decomp_0037E678(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    // reads register 2 on entry: v8
    Num r2 = to_float(self);
    f32(c) = r2;
    f32(d) = to_float(b);
    return ret_f(r2);
}
DECOMP_PORT(0037E678, kDiffFloatRet)

// PointFromCorner
static void decomp_0037E6A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    // reads register 2 on entry: v14
    Num r11 = 240.0f - to_float(b);
    f32(c) = to_float(self) - 320.0f;
    f32(d) = r11;
    return ret_f(r11);
}
DECOMP_PORT(0037E6A0, kDiffFloatRet)

// CareerPointsOfDriver
static void decomp_0037E6E0(void) {
    Frame frame(0x80);
    int32_t v59 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v19;
    int32_t v20;
    int32_t v23;
    int32_t v24;
    int32_t i;
    int32_t v28;
    int32_t v31;
    int32_t v41;
    int32_t v42;
    int32_t j;
    int32_t v46;
    int32_t v49;
    i32(b) = 0;
    i32(self) = 0;
    if (c >= 0) {
        v19 = i32(e + 0x1E0);
        v20 = -1;
        if (v19 <= 0) {
            v23 = e + 8;
        } else {
            v23 = e + 8;
            if (i32(e) != c) {
                v24 = f + 8;
                i = 1;
                for (;;) {
                    v28 = i * 0x10;
                    if (i >= v19) goto L37E77C;
                    if (i32(e + v28) == c) {
                        v20 = i;
                        goto L37E77C;
                    }
                    ++i;
                }
            } else {
                v20 = 0;
            }
        }
        v24 = f + 8;
L37E77C:
        v31 = v20 * 0x10;
        if (v20 < 0) {
            call(f_00331DF0, 0x37E794, 0x42DAF8 /* "fill_driver_points: didn't find driver %d in EVE results" */, c, c);
            v31 = v20 * 0x10;
        }
        i32(self) = i32(v23 + v31);
        v41 = i32(f + 0x1E0);
        v42 = -1;
        if (v41 > 0) {
            j = 1;
            if (i32(f) == c) {
                v46 = 0;
                goto L37E804;
            }
            for (;;) {
                v49 = j * 0x10;
                if (j >= v41) break;
                if (i32(f + v49) == c) {
                    v42 = j;
                    break;
                }
                ++j;
            }
            v46 = v42 * 0x10;
            if (v42 >= 0) goto L37E804;
        }
        call(f_00331DF0, 0x37E800, 0x42DB38 /* "fill_driver_points: didn't find driver %d in CONTEST results" */, c);
        v46 = v42 * 0x10;
L37E804:
        v59 = v24 + v46;
        i32(b) = i32(v59);
    }
    return ret(v59);
}
DECOMP_PORT(0037E6E0, 0)

// CareerDriverName
static void decomp_0037E838(void) {
    Frame frame(0x30);
    int32_t v17 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i8(self) = 0;
    if (c >= 0) {
        int32_t v11 = call(f_0012A560, 0x37E864, c);
        v17 = call(f_003A7C70, 0x37E874, self, v11 + 8, b);
        i8(self + b) = 0;
    }
    return ret(v17);
}
DECOMP_PORT(0037E838, 0)

// CareerRankOfDriver
static void decomp_0037E890(void) {
    Frame frame(0x20);
    int32_t v8 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b >= 0) {
        v8 = call(f_00201FF0, 0x37E8B0, b);
        i32(self) = v8;
    }
    return ret(v8);
}
DECOMP_PORT(0037E890, 0)

// CareerAwardsOfDriver
static void decomp_0037E8C8(void) {
    Frame frame(0x50);
    int32_t v15 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11 = self;
    i32(b) = 0;
    if (c >= 0) {
        int32_t i = 0;
        v15 = call(f_002021C0, 0x37E900, c);
        i32(b) = v15;
        if (v15 > 0) {
            for (;;) {
                v15 = call(f_00202100, 0x37E914, i, c);
                ++i;
                int32_t v22 = i32(b);
                i32(v11) = v15;
                i32(v11 + 4) = v15 + 0x19;
                v11 += 8;
                if (i >= v22) break;
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(0037E8C8, 0)

// MotionTimerInit2
static void decomp_0037E950(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    f32(self + 4) = 1.0f;
    f32(self) = 1.0f / x0;
    return ret_f(1.0f, self);
}
DECOMP_PORT(0037E950, kDiffFloatRet)

// GroupVisiblePageStep
static void decomp_0037E970(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v18;
    int32_t v7 = i32(self + 0x20);
    if (v7 == i32(self + 0x24)) {
        v18 = i32(self + 0x4C);
    } else {
        if (v7 != 0) {
            call(f_00271420, 0x37E9B4, i32(self + 0x1C));
            v13 = i32(self + 0x20);
        } else {
            call(f_00271490, 0x37E9A4, i32(self + 0x1C));
            v13 = i32(self + 0x20);
        }
        i32(self + 0x24) = v13;
        v18 = i32(self + 0x4C);
    }
    if (v18 != 0) {
        int32_t v20 = i32(self + 0x44);
        int32_t v21 = i32(self + 0x48);
        i32(self + 0x30) = v20;
        i32(self + 0x28) = v20;
        i32(self + 0x34) = v21;
        i32(self + 0x2C) = v21;
        call(f_002715E0, 0x37E9F8, i32(self + 0x1C), v20 - i32(self), v21 - i32(self + 4));
        call(f_002BBD98, 0x37EA00, self + 0x38);
        i32(self + 0x4C) = 0;
    }
    if (i32(self + 0x58) != 0) {
        i32(self + 0x28) = i32(self);
        i32(self + 0x2C) = i32(self + 4);
        i32(self + 0x30) = i32(self + 0x50);
        i32(self + 0x34) = i32(self + 0x54);
        call(f_002BBD90, 0x37EA34, self + 0x38);
        i32(self + 0x58) = 0;
    }
    call(f_002BBD58, 0x37EA40, self + 0x38);
    Num r50 = call_f(f_002BBD38, 0x37EA48, self + 0x38);
    Num r52 = to_float(i32(self + 0x28));
    Num r58 = to_float(i32(self + 0x2C));
    call(f_002715E0, 0x37EAA8, i32(self + 0x1C), to_int(r52 + (to_float(i32(self + 0x30)) - r52) * r50) - i32(self), to_int(r58 + (to_float(i32(self + 0x34)) - r58) * r50) - i32(self + 4));
    int32_t v77 = i32(self + 0x40);
    if (v77 != 0) {
        v77 = 1;
        if (call(f_002BBD08, 0x37EABC, self + 0x38) != 0) {
            i32(self + 0x40) = 0;
            i32(self + 0x20) = v77;
        }
    }
    return ret(v77);
}
DECOMP_PORT(0037E970, 0)

// GroupVisiblePageOff
static void decomp_0037EAE0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x18) = 0;
    return;
}
DECOMP_PORT(0037EAE0, 0)

// GroupVisiblePageOn
static void decomp_0037EAE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x18) = 1;
    int32_t v7 = call(f_0028D570, 0x37EB04, self);
    i32(self + 0x1C) = v7;
    return ret(v7);
}
DECOMP_PORT(0037EAE8, 0)

// SlidingGroupDestroy2
static void decomp_0037EB18(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x4183F0;
    sliding_group::was_hidden(self) = 1;
    sliding_group::is_open(self) = 0;
    sliding_group::has_jump(self) = 0;
    sliding_group::has_next(self) = 0;
    sliding_group::is_hidden(self) = 0;
    sliding_group::is_moving(self) = 0;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(0037EB18, 0)

// CareerCountersUnusedZero4
static void decomp_0037EB48(void) {
    return ret(0);
}
DECOMP_PORT(0037EB48, 0)

// CareerCountersUnusedZero5
static void decomp_0037EB50(void) {
    return ret(0);
}
DECOMP_PORT(0037EB50, 0)

// CareerCountersUnusedZero6
static void decomp_0037EB58(void) {
    return ret(0);
}
DECOMP_PORT(0037EB58, 0)

// CareerCountersUnusedNothing17
static void decomp_0037EB60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EB60, 0)

// CareerCountersUnusedNothing18
static void decomp_0037EB68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EB68, 0)

// CareerCountersUnusedNothing19
static void decomp_0037EB70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EB70, 0)

// CareerCountersUnusedNothing20
static void decomp_0037EB78(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EB78, 0)

// CareerCountersUnusedNothing21
static void decomp_0037EB80(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EB80, 0)

// CareerCountersUnusedNothing22
static void decomp_0037EB88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EB88, 0)

// CareerCountersUnusedNothing23
static void decomp_0037EB90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EB90, 0)

// CareerCountersUnusedNothing24
static void decomp_0037EB98(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EB98, 0)

// CareerCountersUnusedNothing25
static void decomp_0037EBA0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EBA0, 0)

// CareerCountersUnusedNothing26
static void decomp_0037EBA8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EBA8, 0)

// CareerCountersUnusedNothing27
static void decomp_0037EBB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EBB0, 0)

// CareerCountersUnusedNothing28
static void decomp_0037EBB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EBB8, 0)

// CareerCountersUnusedNothing29
static void decomp_0037EBC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EBC0, 0)

// CareerCountersUnusedRedraw2
static void decomp_0037EBC8(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(0037EBC8, 0)

// CareerCountersUnusedNothing30
static void decomp_0037EBD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EBD0, 0)

// CareerCountersUnusedNothing31
static void decomp_0037EBD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037EBD8, 0)

// PageDestroy26
static void decomp_0037EBE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0037EBE0, 0)

// MotionTimerIsDone2
static void decomp_0037EC08(void) {
    const int32_t self = arg(0);
    int32_t v5 = 1;
    if (!(1.0f <= f32(self + 4))) v5 = 0;
    return ret_f(1.0f, v5);
}
DECOMP_PORT(0037EC08, kDiffFloatRet)

// MotionTimerSquare2
static void decomp_0037EC38(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v6
    Num r4 = min(1.0f, f32(self + 4));
    return ret_f(r4 * r4);
}
DECOMP_PORT(0037EC38, kDiffFloatRet)

// MotionTimerStep2
static void decomp_0037EC58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r8;
    int32_t v6;
    call(f_002718F8, 0x37EC6C);
    v6 = result();
    r8 = result_f();
    Num r11 = r8 * f32(self);
    f32(self + 4) = f32(self + 4) + r11;
    return ret_f(r11, v6);
}
DECOMP_PORT(0037EC58, kDiffFloatRet)

// MotionTimerRestart2
static void decomp_0037EC90(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 4) = 0;
    return;
}
DECOMP_PORT(0037EC90, 0)

// MotionTimerFinish2
static void decomp_0037EC98(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v4
    f32(self + 4) = 1.1f;
    return ret_f(1.1f);
}
DECOMP_PORT(0037EC98, kDiffFloatRet)

// CareerCountersUnusedNothing32
static void decomp_0037ECB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0037ECB0, 0)
