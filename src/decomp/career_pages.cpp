// Replays, repairs and the pages between two events.
// Files: arenacb.gtx, turepair.lyt, tucar.lyt.
// Names it looks up (settings, widgets, parts): Repair, tablist, repair, cancel, repair_bar, perm_damage, repair_amt, cost, left_arrow, right_arrow,
// money, is_demo1, status1, back, car0, is_demo0, status_pct0, is_demo2, status2, car3, is_demo3, status3, speed, handling, durability, event_name,
// status0, car1, status_pct1, car2, status_pct2, status_pct3.
// State: 0x3E5B70, 0x3DC978, 0x3DC97C, 0x4DDAF8, 0x4DDB08, 0x4DDB00, 0x4DDB28, 0x4DDB30, 0x4DDB20, 0x3E5B98.
// Called by: career_results, career_choice.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "panic_guards_141.h"
#ifndef DECOMP_PARITY_TEST
#include "../career_trace.h"
#endif
#include "layout/page.h"
#include <cstdio>
#include "layout/view.h"

extern "C" {
void f_0010AFA0(void), f_00115D28(void), f_00119290(void), f_00120CE0(void), f_00125388(void), f_0012C430(void), f_0012C5D8(void);
void f_0012C828(void), f_0012C898(void), f_0012DC30(void), f_0012ED70(void), f_00175600(void), f_00175648(void), f_00175890(void);
void f_001766E8(void), f_001766F8(void), f_00176710(void), f_00176798(void), f_001767A8(void), f_00179888(void), f_00179898(void);
void f_00179910(void), f_001918D0(void), f_001D41B0(void), f_00203258(void), f_00203280(void), f_0020F768(void), f_0020F780(void);
void f_00210FB8(void), f_002114E0(void), f_002393A8(void), f_002393B8(void), f_00270C10(void), f_00271420(void), f_00271490(void);
void f_00271500(void), f_00271570(void), f_00271790(void), f_00271808(void), f_00271878(void), f_00271930(void), f_00275420(void);
void f_002754E8(void), f_0027F8D8(void), f_0027F8E8(void), f_0028D6E8(void), f_002947A8(void), f_00294BC8(void), f_002979A8(void);
void f_00298900(void), f_00298B00(void), f_0029B0E8(void), f_0029F8F8(void), f_0029FA20(void), f_002DD250(void), f_002DD708(void);
void f_002DD710(void), f_002DD718(void), f_002DE250(void), f_002E1BB0(void), f_002E1D98(void), f_002E25A0(void), f_002E2708(void);
void f_002E2850(void), f_002E2EC8(void), f_002E2ED8(void), f_002E4280(void), f_00331DF0(void), f_00331E48(void), f_00337718(void);
void f_0034E120(void), f_0034E198(void), f_0034F670(void), f_0036DA20(void), f_0036DE90(void), f_0036E3F8(void), f_003742D8(void);
void f_003749C8(void), f_00374B40(void), f_00374B78(void), f_00374BB8(void), f_00374BF8(void), f_00374C40(void), f_00375058(void);
void f_00375470(void), f_003754C8(void), f_00375638(void), f_003A2E28(void), f_003A3CC8(void), f_003A5FD0(void), f_003A7068(void);
void f_003A7C70(void);
}

using namespace decomp_lang;

// ReplayPageOpen
static void decomp_003742F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v9 = call(f_00298900, 0x374310, 0x42C828 /* "arenacb.gtx" */);
    i32(self + 0x24) = 0;
    i32(self + 0x18) = v9;
    i32(self + 0x1C) = 5;
    i32(self + 0x20) = 9;
    int32_t mode_state = call(f_00176798, 0x37432C);
    i32(self + 0x28) = mode_state | call(f_001767A8, 0x374334);
    int32_t v22 = call(f_00179888, 0x374340);
    i32(self + 0x30) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x40) = 1;
    i32(self + 0x2C) = v22;
    call(f_0027F8D8, 0x374364, 0);
    call(f_0027F8E8, 0x37436C, 0);
    call(f_0027F8D8, 0x374378, 0x374220);
    call(f_0027F8E8, 0x374384, 0x3742C0);
    call(f_002114E0, 0x374390, 0, 0);
    call(f_00331E48, 0x37439C, 0x42C838 /* " ==== Starting Replay ==== " */);
    call(f_00203280, 0x3743A4);
    call(f_00179898, 0x3743AC, 0);
    return tail(frame, f_00175648, 2, 0);
}
DECOMP_PORT(003742F0, 0)

// ReplayPageClose
static void decomp_003743C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00298B00, 0x3743E0, i32(self + 0x18));
    i32(self + 0x18) = 0;
    i32(0x3E5B70) = 0;
    call(f_0027F8D8, 0x3743F4, 0);
    call(f_0027F8E8, 0x3743FC, 0);
    call(f_0027F8D8, 0x374408, 0x36E568);
    call(f_0027F8E8, 0x374414, 0x36E790);
    call(f_00203258, 0x37441C);
    call(f_00179898, 0x374424, i32(self + 0x2C));
    return tail(frame, f_00175648, i32(self + 0x28), 0);
}
DECOMP_PORT(003743C8, 0)

// ReplayPageUpdate
static void decomp_00374440(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v37;
    int32_t v7;
    int32_t v42;
    int32_t v17;
    int32_t v46;
    v7 = i32(self + 0x1C);
    if (v7 == 2) {
        if (call(f_001918D0, 0x374468) != 0) {
            call(f_00374B78, 0x374478, self);
            v17 = i32(self + 0x34);
            goto L3744C0;
        }
        v7 = i32(self + 0x1C);
    }
    if (v7 != 4) {
        if (v7 != 5) {
            v17 = i32(self + 0x34);
            goto L3744C0;
        }
        if (call(f_001766E8, 0x3744AC) != 0) {
            v17 = i32(self + 0x34);
            goto L3744C0;
        }
        i32(self + 0x1C) = 2;
    } else {
        i32(self + 0x30) = i32(self + 0x30) + 1;
    }
    v17 = i32(self + 0x34);
L3744C0:
    if (v17 != 0) {
        v37 = i32(self + 0x40);
    } else if (call(f_00210FB8, 0x3744D0) < 0xFB) {
        v37 = i32(self + 0x40);
    } else {
        call(f_001D41B0, 0x3744EC, i32(self + 0x20), 0, 1);
        i32(self + 0x34) = 1;
        v37 = i32(self + 0x40);
    }
    if (v37 == 0) {
        v42 = i32(self + 0x38);
    } else {
        if (call(f_00210FB8, 0x374508) == 0xFF) i32(self + 0x40) = 0;
        v42 = i32(self + 0x38);
    }
    if (v42 == 0) {
        v46 = i32(self + 0x40);
    } else {
        call(f_00115D28, 0x374528);
        v46 = i32(self + 0x40);
    }
    if (v46 == 0 && i32(self + 0x3C) == 0 && call(f_00210FB8, 0x374548) == 0) return tail(frame, f_00271490, 0);
    return tail(frame, f_00271420, 0);
}
DECOMP_PORT(00374440, 0)

// ReplayPageDraw
static void decomp_00374570(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v21;
    int32_t v11 = i32(self + 0x1C);
    if (v11 == 3) {
        int32_t v13 = call(f_00337718, 0x3745A8);
        int32_t v20 = v13 & 0x3FF;
        if (((int32_t)((uint32_t)v13 >> 0xA) & 1) == 0) {
            v21 = 0x7F - (int32_t)((uint32_t)v20 >> 3);
        } else {
            v21 = (int32_t)((uint32_t)v20 >> 3);
        }
        call(f_0034E120, 0x3745D8);
        call(f_0034E198, 0x3745FC, 0, 0, view::screen_width(), view::screen_height(), (v21 << 0x18) | 0xFF0000);
        call(f_0034F670, 0x374608);
        int32_t v43 = view::screen_width();
        int32_t v45 = view::screen_height();
        f32(frame.sp) = 0.0f;
        f32(frame.sp + 4) = 0.0f;
        call(f_002979A8, 0x37463C, frame.sp, frame.sp + 4, (v43 + (int32_t)((uint32_t)v43 >> 0x1F)) >> 1, (v45 + (int32_t)((uint32_t)v45 >> 0x1F)) >> 1);
        v11 = call(f_0029B0E8, 0x374674, 0x42C858 /* "Replay has diverged!" */, i32(self + 0x18), -1, 0x14, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(2.0f), Num(0.0f), Num(1.0f));
    }
    return ret(v11);
}
DECOMP_PORT(00374570, 0)

// ReplayPageKeyDown
static void decomp_00374698(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = call(f_003749C8, 0x3746BC, self, b & 0xFFFF);
    int32_t v15 = 0;
    if (v11 != 0) {
        v15 = 0;
        if (call(f_00210FB8, 0x3746D0) == 0) {
            int32_t v20 = i32(self + 0x1C);
            if (v20 != 4 && v20 != 5) {
                int32_t v24 = i32(self + 0x20);
                int32_t v26 = 0;
                int32_t v28 = v24;
                if ((uint32_t)(v11 - 1) >= (uint32_t)0xC) {
                    call(f_00331DF0, 0x374840, 0x42C870 /* "trackui: invalid replay action %d" */, v11, v20, v20);
                    v28 = i32(self + 0x20);
                } else if (v11 == 2) {
                    v24 = 0xB;
                    v26 = 1;
                } else if (v11 == 3) {
                    v24 = 0xC;
                    v26 = 1;
                } else if (v11 == 4) {
                    v24 = 0xD;
                    v26 = 1;
                } else if (v11 == 5) {
                    v24 = 9;
                    v26 = 1;
                } else if (v11 == 6) {
                    call(f_0020F780, 0x374770, 0);
                    v28 = i32(self + 0x20);
                } else if (v11 == 7) {
                    call(f_0020F768, 0x374780, 0);
                    v28 = i32(self + 0x20);
                } else if (v11 == 8) {
                    v24 = 0xF;
                    i32(self + 0x38) = i32(self + 0x38) ^ 1;
                } else if (v11 == 9) {
                    int32_t v56 = call(f_00337718, 0x3747C4);
                    if (i32(self + 0x24) + 0x7D0 >= v56) {
                        v28 = i32(self + 0x20);
                    } else {
                        call(f_00374B78, 0x3747E0, self);
                        v28 = i32(self + 0x20);
                    }
                } else if (v11 == 0xA) {
                    if (v20 != 1) {
                        if (v20 == 2) {
                            call(f_00374BF8, 0x374818, self, 1);
                            v28 = i32(self + 0x20);
                        }
                    } else {
                        call(f_00374BB8, 0x3747FC, self);
                        v28 = i32(self + 0x20);
                    }
                } else if (v11 == 0xB) {
                    call(f_00175890, 0x374790);
                    call(f_002393B8, 0x374798);
                    v28 = i32(self + 0x20);
                    i32(self + 0x1C) = 4;
                } else if (v11 == 0xC) {
                    i32(self + 0x3C) = i32(self + 0x3C) ^ 1;
                } else {
                    v24 = 0xA;
                    v26 = 1;
                }
                int32_t v82 = v26;
                if (v24 == v28) {
                    v15 = 1;
                    if (v26 == 0) return ret(v15);
                }
                call(f_001D41B0, 0x374860, v24, 0, v82);
                i32(self + 0x20) = v24;
                v15 = 1;
            } else {
                v15 = 0;
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(00374698, 0)

// ReplayGoBack3
static void decomp_00374888(void) {
    const int32_t self = arg(0);
    return tail(f_00374BF8, self, 3);
}
DECOMP_PORT(00374888, 0)

// ReplayKeyToState
static void decomp_00374890(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = b & 0xFFFF;
    if (v1 == 0x122) return ret(9);
    if (v1 >= 0x123) {
        if (v1 == 0x126) return ret(i32(self + 0x38) != 0 ? 0 : 3);
        if (v1 >= 0x127) {
            if (v1 == 0x127) return ret(i32(self + 0x38) != 0 ? 0 : 2);
            if (v1 == 0x128) return ret(i32(self + 0x38) != 0 ? 0 : 4);
            return ret(0);
        }
        if (v1 == 0x123) return ret(0);
        if (v1 == 0x125) return ret(i32(self + 0x38) == 0);
        return ret(0);
    }
    if (v1 == 0x20) return ret(i32(self + 0x38) != 0 ? 0 : 6);
    if (v1 >= 0x21) {
        if (v1 == 0x6F) return ret(i32(self + 0x38) != 0 ? 0 : 7);
        if (v1 == 0x121) return ret(i32(self + 0x38) != 0 ? 0 : 0xA);
        return ret(0);
    }
    if (v1 == 0xD) return ret(i32(self + 0x38) != 0 ? 0 : 5);
    if (v1 == 0x1B) return ret(0xB);
    return ret(0);
}
DECOMP_PORT(00374890, 0)

// ReplayPageKeyToState
static void decomp_003749C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = b & 0xFFFF;
    if (v1 == 0x123) return ret(0);
    if (v1 >= 0x124) {
        if (v1 == 0x126) return ret(i32(self + 0x38) != 0 ? 0 : 3);
        if (v1 >= 0x127) {
            if (v1 == 0x127) return ret(i32(self + 0x38) != 0 ? 0 : 2);
            if (v1 == 0x128) return ret(i32(self + 0x38) != 0 ? 0 : 4);
            return ret(0);
        }
        if (v1 == 0x124) return ret(9);
        if (v1 == 0x125) return ret(i32(self + 0x38) == 0);
        return ret(0);
    }
    if (v1 == 0x6F) return ret(i32(self + 0x38) != 0 ? 0 : 7);
    if (v1 >= 0x70) {
        if (v1 == 0x113) return ret(0xB);
        if (v1 == 0x121) return ret(i32(self + 0x38) != 0 ? 0 : 0xA);
        return ret(0);
    }
    if (v1 == 0xD) return ret(i32(self + 0x38) != 0 ? 0 : 5);
    if (v1 == 0x20) return ret(i32(self + 0x38) != 0 ? 0 : 6);
    return ret(0);
}
DECOMP_PORT(003749C8, 0)

// CareerPagesStaticInit
static void decomp_00374AF0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x374B04, 0x4DDB10);
    i32(0x4DDAFC) = 0x7B;
    i32(0x4DDAF0) = 0x7F000000;
    i32(0x4DDAF8) = 0;
    i32(0x4DDB08) = 0;
    i32(0x4DDB00) = 0;
    i32(0x4DDB04) = 0;
    return ret(0x4DDAF8);
}
DECOMP_PORT(00374AF0, 0)

// ReplayPauseMusic
static void decomp_00374B40(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    call(f_0012ED70, 0x374B58, 0, b);
    return ret(call(f_0012ED70, 0x374B64, 1, b));
}
DECOMP_PORT(00374B40, 0)

// ReplayPageStop
static void decomp_00374B78(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00176710, 0x374B8C);
    call(f_00175600, 0x374B94);
    i32(self + 0x1C) = 5;
    int32_t v13 = call(f_00337718, 0x374BA0);
    i32(self + 0x24) = v13;
    return ret(v13);
}
DECOMP_PORT(00374B78, kDiffNoResult)

// ReplayPagePlay
static void decomp_00374BB8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_001766F8, 0x374BCC);
    call(f_002393A8, 0x374BD4);
    call(f_00374B40, 0x374BE0, kKeep, 1);
    i32(self + 0x1C) = 2;
    return ret(2);
}
DECOMP_PORT(00374BB8, kDiffNoResult)

// ReplayPagePause
static void decomp_00374BF8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00176710, 0x374C14);
    call(f_002393B8, 0x374C1C);
    int32_t v17 = call(f_00374B40, 0x374C28, kKeep, 0);
    i32(self + 0x1C) = b;
    return ret(v17);
}
DECOMP_PORT(00374BF8, 0)

// ReplayPageInit
static void decomp_00374C40(void) {
    const int32_t self = arg(0);
    i32(0x3E5B70) = self;
    page::kind(self) = 0x42C8D0;
    page::holder(self) = 0;
    i32(self + 0x1C) = 0;
    return ret(self);
}
DECOMP_PORT(00374C40, kDiffNoResult)

// ReplayScreen
static void decomp_00374C68(void) {
    Frame frame(0xE0);
    call(f_00374C40, 0x374C7C, frame.sp);
    i32(frame.sp + 0x54) = 5;
    i32(frame.sp + 0x50) = 0;
    i32(frame.sp + 0x58) = frame.sp;
    i32(frame.sp + 0x5C) = 0;
    i32(frame.sp + 0x60) = 0;
    uint64_t v15 = u64(0x4DDB00);
    int32_t v16 = i32(0x4DDB08);
    u64(frame.sp + 0x64) = u64(0x4DDAF8);
    u64(frame.sp + 0x6C) = v15;
    i32(frame.sp + 0x74) = v16;
    call(f_003A5FD0, 0x374CD8, frame.sp + 0xA0, 0, 0x14);
    int32_t v23 = i32(0x3E5B6C);
    i32(frame.sp + 0xA4) = frame.sp + 0x50;
    i32(frame.sp + 0xA0) = v23;
    i32(frame.sp + 0xA8) = 0x374D50;
    u64(frame.sp + 0x80) = u64(frame.sp + 0xA0);
    u64(frame.sp + 0x88) = u64(frame.sp + 0xA8);
    i32(frame.sp + 0x90) = i32(frame.sp + 0xB0);
    call(f_00270C10, 0x374D30, frame.sp + 0x80, -999, -999, 3);
    return ret(call(f_003742D8, 0x374D3C, frame.sp, 2));
}
DECOMP_PORT(00374C68, kDiffNoResult)

// ReplayIsHeldLong
static void decomp_00374D50(void) {
    int32_t v1 = i32(0x3E5B70);
    int32_t v4 = 0;
    if (i32(v1 + 0x1C) == 4) v4 = i32(v1 + 0x30) >= 0x3C;
    return ret(v4);
}
DECOMP_PORT(00374D50, 0)

// ReplayPageIsHeldLong
static void decomp_00374D80(void) {
    const int32_t self = arg(0);
    int32_t v3 = 0;
    if (i32(self + 0x1C) == 4) v3 = i32(self + 0x30) >= 0x3C;
    return ret(v3);
}
DECOMP_PORT(00374D80, 0)

// CareerPagesUnusedZero1
static void decomp_00374DA8(void) {
    return ret(0);
}
DECOMP_PORT(00374DA8, 0)

// CareerPagesUnusedZero2
static void decomp_00374DB0(void) {
    return ret(0);
}
DECOMP_PORT(00374DB0, 0)

// CareerPagesUnusedNothing1
static void decomp_00374DB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374DB8, 0)

// CareerPagesUnusedNothing2
static void decomp_00374DC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374DC0, 0)

// CareerPagesUnusedNothing3
static void decomp_00374DC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374DC8, 0)

// CareerPagesUnusedNothing4
static void decomp_00374DD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374DD0, 0)

// CareerPagesUnusedNothing5
static void decomp_00374DD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374DD8, 0)

// CareerPagesUnusedNothing6
static void decomp_00374DE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374DE0, 0)

// CareerPagesUnusedNothing7
static void decomp_00374DE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374DE8, 0)

// CareerPagesUnusedNothing8
static void decomp_00374DF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374DF0, 0)

// CareerPagesUnusedNothing9
static void decomp_00374DF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374DF8, 0)

// CareerPagesUnusedNothing10
static void decomp_00374E00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374E00, 0)

// CareerPagesUnusedNothing11
static void decomp_00374E08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374E08, 0)

// CareerPagesUnusedRedraw1
static void decomp_00374E10(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(00374E10, 0)

// CareerPagesUnusedNothing12
static void decomp_00374E18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374E18, 0)

// PageDestroy24
static void decomp_00374E20(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00374E20, 0)

// CareerPagesUnusedZero3
static void decomp_00374E48(void) {
    return ret(0);
}
DECOMP_PORT(00374E48, 0)

// CareerPagesUnusedNothing13
static void decomp_00374E50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374E50, 0)

// CareerPagesUnusedNothing14
static void decomp_00374E58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374E58, 0)

// CareerPagesUnusedNothing15
static void decomp_00374E60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374E60, 0)

// CareerPagesUnusedNothing16
static void decomp_00374E68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00374E68, 0)

// RepairMoveIn
static void decomp_00374E70(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v53
    int32_t v12;
    if (self == 0) {
        f32(b + 4) = 0.25f;
        f32(b) = 0.25f;
        return;
    }
    if (self != 2) {
        Num r18 = call_f(f_0029F8F8, 0x374EB4, Num(1.0f - x0));
        v12 = call(f_0029FA20, 0x374EBC, r18);
        uint64_t v24 = call_wide(f_003A3CC8, 0x374EC8, x0);
        if (call(f_003A2E28, 0x374ED8, v24, u64(0x42CBA8)) < 0) i32(v12 + 0x30) = 0;
    } else {
        v12 = call(f_002947A8, 0x374E9C);
    }
    call(f_00271790, 0x374EEC, 0xA, v12);
    return tail(frame, f_00294BC8, v12);
}
DECOMP_PORT(00374E70, 0)

// RepairApply
static void decomp_00374F28(void) {
    Frame frame(0x40);
    const Num x0 = arg_f(0);
    int32_t v26;
    Num r28;
    Num r11 = 1.0f - x0;
    int32_t v12 = call(f_002E2EC8, 0x374F54);
    int32_t v16 = call(f_002E4280, 0x374F5C, v12);
    int32_t v19 = i32(v16 + 4);
    int32_t v21 = call(f_002DD718, 0x374F68, v19);
    if (v21 == 0) {
        int32_t v64 = call(f_002E2EC8, 0x374FDC);
        return tail(frame, f_00331E48, 0x42CE08 /* "Couldn't get CarStateBlock for owned car #%d (vehicle_id %d)" */, v64, v19);
    }
    call(f_002DD710, 0x374F7C, v21);
    v26 = result();
    r28 = result_f();
    if (!(r11 < r28)) return ret(v26);
    call(f_002DD250, 0x374F98, v21, Num(r28 - r11));
    call(f_00179910, 0x374FA0);
    uint64_t v42 = call_wide(f_003A3CC8, 0x374FAC, x0);
    return tail(frame, f_00331E48, 0x42CDD8 /* "Repaired vehicle_id %d to %.1f%% health!" */, v19, v42);
}
DECOMP_PORT(00374F28, kDiffNoResult)

// RepairAfterFrame
static void decomp_00375020(void) {
    return tail(f_00179910);
}
DECOMP_PORT(00375020, kDiffNoResult)

// RepairInCareerOnly
static void decomp_00375028(void) {
    Frame frame(0x10);
    if (call(f_002DE250, 0x375038) == 0) return tail(frame, f_00271420, 0xA);
    return tail(frame, f_00271490, 0xA);
}
DECOMP_PORT(00375028, 0)

// RepairScreen
static void decomp_00375058(void) {
    Frame frame(0x2C0);
    int32_t v11 = call(f_002E2EC8, 0x375084);
    int32_t v15 = call(f_002E4280, 0x37508C, v11);
    int32_t v19 = call(f_002DD718, 0x375094, i32(v15 + 4));
    Num r26 = call_f(f_002DD710, 0x3750A0, v19);
    Num r31 = call_f(f_002DD708, 0x3750AC, v19);
    int32_t v33 = call(f_002E1D98, 0x3750B4);
    call(f_002E2850, 0x3750C8, v33, 0x3E5BD8);
    i32(frame.sp + 0x240) = 0x42CE50 /* "Repair" */;
    call(f_00275420, 0x3750E8, frame.sp, frame.sp + 0x240, 1, 0);
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x64) = 0x42B5E8;
    call(f_0036DA20, 0x375114, frame.sp + 0x50, 1, Num(1.0f - r26), Num(1.0f - r31));
    call(f_003A7068, 0x375148, frame.sp + 0x100, 0x42CE58 /* "%d%% irreparably damaged" */, to_int(r31 * 100.0f + 0.5f));
    i32(frame.sp + 0x124) = 0xF;
    i32(frame.sp + 0x12C) = 0;
    i32(frame.sp + 0x130) = 0;
    i32(frame.sp + 0x128) = frame.sp;
    i32(frame.sp + 0x138) = 0;
    i32(frame.sp + 0x13C) = 0;
    i32(frame.sp + 0x144) = 0;
    i32(frame.sp + 0x140) = -2;
    i32(frame.sp + 0x154) = -1;
    i32(frame.sp + 0x14C) = 0;
    i32(frame.sp + 0x150) = 0;
    i32(frame.sp + 0x158) = 0;
    i32(frame.sp + 0x160) = 5;
    i32(frame.sp + 0x164) = frame.sp + 0x50;
    i32(frame.sp + 0x16C) = 0;
    i32(frame.sp + 0x168) = 0;
    i32(frame.sp + 0x178) = frame.sp + 0x100;
    i32(frame.sp + 0x174) = 3;
    i32(frame.sp + 0x180) = 0;
    i32(frame.sp + 0x17C) = 0x20;
    i32(frame.sp + 0x120) = 0x42CE78 /* "tablist" */;
    i32(frame.sp + 0x18C) = frame.sp + 0x68;
    i32(frame.sp + 0x190) = 0x40;
    i32(frame.sp + 0x188) = 3;
    i32(frame.sp + 0x194) = 0;
    i32(frame.sp + 0x134) = 0x42CE80 /* "repair" */;
    i32(frame.sp + 0x1A0) = frame.sp + 0xA8;
    i32(frame.sp + 0x148) = 0x42CE88 /* "cancel" */;
    i32(frame.sp + 0x15C) = 0x42CE90 /* "repair_bar" */;
    i32(frame.sp + 0x170) = 0x42CEA0 /* "perm_damage" */;
    i32(frame.sp + 0x184) = 0x42CEB0 /* "repair_amt" */;
    i32(frame.sp + 0x198) = 0x42CEC0 /* "cost" */;
    i32(frame.sp + 0x19C) = 3;
    i32(frame.sp + 0x1A4) = 0x20;
    i32(frame.sp + 0x1A8) = 0;
    i32(frame.sp + 0x1AC) = 0x42CEC8 /* "left_arrow" */;
    i32(frame.sp + 0x1B4) = frame.sp + 0xF8;
    i32(frame.sp + 0x1BC) = 0;
    i32(frame.sp + 0x1B0) = 2;
    i32(frame.sp + 0x1B8) = 0;
    i32(frame.sp + 0x1C0) = 0x42CED8 /* "right_arrow" */;
    i32(frame.sp + 0x1C4) = 2;
    i32(frame.sp + 0x1C8) = frame.sp + 0xFC;
    i32(frame.sp + 0x1D0) = 0;
    i32(frame.sp + 0x1CC) = 0;
    i32(frame.sp + 0x1D4) = 0x42CEE8 /* "money" */;
    i32(frame.sp + 0x1D8) = 3;
    i32(frame.sp + 0x1DC) = 0x3E5BD8;
    i32(frame.sp + 0x1E0) = 0x20;
    i32(frame.sp + 0x1E4) = 0;
    uint64_t v125 = u64(0x4DDB28);
    int32_t v126 = i32(0x4DDB30);
    u64(frame.sp + 0x1E8) = u64(0x4DDB20);
    u64(frame.sp + 0x1F0) = v125;
    i32(frame.sp + 0x1F8) = v126;
    call(f_003A5FD0, 0x3752F8, frame.sp + 0x220, 0, 0x14);
    i32(frame.sp + 0x220) = 0x42CEF0 /* "turepair.lyt" */;
    i32(frame.sp + 0x224) = frame.sp + 0x120;
    i32(frame.sp + 0x228) = 0x37A218;
    u64(frame.sp + 0x200) = u64(frame.sp + 0x220);
    u64(frame.sp + 0x208) = u64(frame.sp + 0x228);
    i32(frame.sp + 0x210) = i32(frame.sp + 0x230);
    int32_t v145 = frame.sp + 0x50;
    if (call(f_00270C10, 0x375350, frame.sp + 0x200, -999, -999, 3) == -2) {
        Num r150 = f32(frame.sp + 0xD0) - f32(frame.sp + 0xCC);
        if (!(abs(r150) <= 1.1920929e-07f)) {
            call(f_00271930, 0x375398, 4);
            call(f_002E25A0, 0x3753A4, 1, r150);
            v145 = frame.sp + 0x50;
        } else {
            v145 = frame.sp + 0x50;
        }
    }
    call(f_0036DE90, 0x3753B0, v145, 2);
    return ret(call(f_002754E8, 0x3753BC, frame.sp, 2));
}
DECOMP_PORT(00375058, kDiffNoResult)

// GarageDisableRows
static void decomp_003753E8(void) {
    Frame frame(0x30);
    int32_t i = 1;
    for (;;) {
        call(f_00271500, 0x375408, i);
        call(f_00271420, 0x375410, i);
        int32_t v15 = i < 4;
        ++i;
        if (v15 == 0) {
            int32_t v17 = call(f_002E1BB0, 0x375424);
            int32_t j = 1;
            if (v17 > 0) {
                for (;;) {
                    call(f_00271570, 0x375438, j);
                    call(f_00271490, 0x375440, j);
                    int32_t v30 = j < v17;
                    ++j;
                    if (v30 == 0) break;
                }
            }
            int32_t v31 = call(f_002E2EC8, 0x375454);
            return tail(frame, f_00271808, v31);
        }
    }
}
DECOMP_PORT(003753E8, 0)

// GarageDriveText
static void decomp_00375470(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13 = call(f_002E4280, 0x37549C, self);
    return tail(frame, f_003A7068, b, 0x42CF10 /* "%s %s" */, 0x42CF00 /* "Drive the" */, i32(v13 + 0xC));
}
DECOMP_PORT(00375470, kDiffNoResult)

// GarageRepairText
static void decomp_003754C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13 = call(f_002E4280, 0x3754F4, self);
    return tail(frame, f_003A7068, b, 0x42CF10 /* "%s %s" */, 0x42CF18 /* "Repair the" */, i32(v13 + 0xC));
}
DECOMP_PORT(003754C8, kDiffNoResult)

// GarageCarStep
static void decomp_00375520(void) {
    Frame frame(0x60);
    int32_t v7 = call(f_00271878, 0x37553C);
    if (v7 != i32(0x3E5B98)) {
        if (v7 < 4) {
            call(f_002E2708, 0x37559C, v7, frame.sp);
            call(f_003A7068, 0x3755B8, 0x4DDB40, 0x42CF70 /* "%2d" */, i32(frame.sp + 4));
            call(f_003A7068, 0x3755CC, 0x4DDB48, 0x42CF70 /* "%2d" */, i32(frame.sp + 8));
            call(f_003A7068, 0x3755E0, 0x4DDB50, 0x42CF70 /* "%2d" */, i32(frame.sp + 0xC));
        } else {
            call(f_003A7068, 0x37556C, 0x4DDB40, 0x42CF68);
            call(f_003A7068, 0x37557C, 0x4DDB48, 0x42CF68);
            call(f_003A7068, 0x37558C, 0x4DDB50, 0x42CF68);
        }
        i32(0x3E5B98) = v7;
        i32(0x4DDB58) = v7 == 0;
        i32(0x4DDB5C) = v7 == 1;
        i32(0x4DDB64) = v7 == 3;
        i32(0x4DDB60) = v7 == 2;
    }
    return ret(0);
}
DECOMP_PORT(00375520, 0)

// GarageScreen
static void decomp_00375638(void) {
    Frame frame(0x950);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v522;
    int32_t v526;
    int32_t v17;
    int32_t v18;
    int32_t v28;
    Num r540;
    int32_t v541;
    int32_t v32;
    int32_t v545;
    Num r39;
    Num r44;
    int32_t v55;
    int32_t v59;
    Num r66;
    Num r71;
    int32_t v83;
    int32_t v87;
    Num r94;
    Num r99;
    int32_t v111;
    int32_t v115;
    Num r122;
    Num r127;
    int32_t v191;
    int32_t v197;
    int32_t v198;
    uint64_t v201;
    uint64_t v202;
    int32_t v204;
    int32_t v205;
    int32_t v209;
    int32_t v210;
    int32_t v217;
    int32_t v227;
    int32_t v231;
    int32_t v235;
    int32_t v255;
    int32_t v289;
    int32_t v291;
    int32_t v304;
    int32_t v315;
    int32_t v322;
    int32_t v327;
    int32_t v331;
    int32_t v337;
    int32_t v345;
    int32_t v350;
    int32_t v351;
    int32_t v353;
    int32_t v354;
    int32_t v355;
    int32_t v356;
    int32_t v358;
    int32_t v360;
    int32_t v362;
    int32_t v363;
    int32_t v364;
    int32_t v365;
    int32_t v367;
    int32_t v368;
    int32_t v370;
    int32_t v371;
    int32_t v373;
    int32_t v375;
    int32_t v376;
    int32_t v378;
    int32_t v380;
    int32_t v383;
    int32_t v386;
    int32_t v390;
    int32_t v394;
    int32_t v396;
    int32_t v397;
    int32_t v398;
    int32_t v399;
    uint64_t v402;
    int32_t v403;
    int32_t v420;
    int32_t v437;
    int32_t v458;
    int32_t v468;
    int32_t v469;
    int32_t v477;
    int32_t v487;
    int32_t v510;
    i32(frame.sp + 0x7E0) = b;
    v17 = 0;
    v18 = call(f_002E1BB0, 0x37567C);
    i32(frame.sp + 0x7E4) = frame.sp + 0x190;
    i32(frame.sp + 0x1A0) = 0;
    i32(frame.sp + 0x1A4) = 0x42B5E8;
    v28 = call(f_002E4280, 0x3756A8, 0);
    v32 = call(f_002DD718, 0x3756B0, i32(v28 + 4));
    r39 = call_f(f_002DD710, 0x3756BC, v32);
    r44 = call_f(f_002DD708, 0x3756C8, v32);
    call(f_0036DA20, 0x3756DC, i32(frame.sp + 0x7E4), 0, Num(1.0f - r39), Num(1.0f - r44));
    i32(frame.sp + 0x250) = 0;
    i32(frame.sp + 0x254) = 0x42B5E8;
    v55 = call(f_002E4280, 0x3756F4, v18 >= 2);
    v59 = call(f_002DD718, 0x3756FC, i32(v55 + 4));
    r66 = call_f(f_002DD710, 0x375708, v59);
    r71 = call_f(f_002DD708, 0x375714, v59);
    call(f_0036DA20, 0x375728, frame.sp + 0x240, 0, Num(1.0f - r66), Num(1.0f - r71));
    i32(frame.sp + 0x300) = 0;
    i32(frame.sp + 0x304) = 0x42B5E8;
    v83 = call(f_002E4280, 0x375744, v18 < 3 ? 0 : 2);
    v87 = call(f_002DD718, 0x37574C, i32(v83 + 4));
    r94 = call_f(f_002DD710, 0x375758, v87);
    r99 = call_f(f_002DD708, 0x375764, v87);
    call(f_0036DA20, 0x375778, frame.sp + 0x2F0, 0, Num(1.0f - r94), Num(1.0f - r99));
    i32(frame.sp + 0x3B4) = 0x42B5E8;
    i32(frame.sp + 0x3B0) = 0;
    v111 = call(f_002E4280, 0x375794, v18 < 4 ? 0 : 3);
    v115 = call(f_002DD718, 0x37579C, i32(v111 + 4));
    r122 = call_f(f_002DD710, 0x3757A8, v115);
    r127 = call_f(f_002DD708, 0x3757B4, v115);
    call(f_0036DA20, 0x3757C8, frame.sp + 0x3A0, 0, Num(1.0f - r122), Num(1.0f - r127));
    i32(frame.sp + 0x854) = frame.sp + 0x180;
    i32(frame.sp + 0x7EC) = frame.sp + 0xC0;
    i32(frame.sp + 0x7E8) = frame.sp + 0x480;
    i32(frame.sp + 0x814) = frame.sp + 0x4D0;
    i32(frame.sp + 0x840) = frame.sp + 0x534;
    i32(frame.sp + 0x850) = frame.sp + 0x548;
    i32(frame.sp + 0x868) = frame.sp + 0x55C;
    i32(frame.sp + 0x874) = frame.sp + 0x570;
    i32(frame.sp + 0x87C) = frame.sp + 0x584;
    i32(frame.sp + 0x848) = frame.sp + 0x30;
    i32(frame.sp + 0x884) = frame.sp + 0x598;
    i32(frame.sp + 0x858) = frame.sp + 0x184;
    i32(frame.sp + 0x890) = frame.sp + 0x5AC;
    i32(frame.sp + 0x804) = frame.sp + 0xF0;
    i32(frame.sp + 0x898) = frame.sp + 0x5C0;
    i32(frame.sp + 0x7F4) = frame.sp + 0x5D4;
    i32(frame.sp + 0x7FC) = frame.sp + 0x5E8;
    i32(frame.sp + 0x808) = frame.sp + 0x5FC;
    i32(frame.sp + 0x86C) = frame.sp + 0x60;
    i32(frame.sp + 0x810) = frame.sp + 0x610;
    i32(frame.sp + 0x85C) = frame.sp + 0x188;
    i32(frame.sp + 0x81C) = frame.sp + 0x624;
    i32(frame.sp + 0x820) = frame.sp + 0x120;
    i32(frame.sp + 0x828) = frame.sp + 0x638;
    i32(frame.sp + 0x82C) = frame.sp + 0x64C;
    i32(frame.sp + 0x838) = frame.sp + 0x660;
    i32(frame.sp + 0x83C) = frame.sp + 0x674;
    i32(frame.sp + 0x888) = frame.sp + 0x90;
    i32(frame.sp + 0x84C) = frame.sp + 0x688;
    i32(frame.sp + 0x860) = frame.sp + 0x18C;
    i32(frame.sp + 0x864) = frame.sp + 0x69C;
    i32(frame.sp + 0x830) = frame.sp + 0x150;
    i32(frame.sp + 0x870) = frame.sp + 0x6B0;
    i32(frame.sp + 0x878) = frame.sp + 0x6C4;
    i32(frame.sp + 0x880) = frame.sp + 0x6D8;
    i32(frame.sp + 0x88C) = frame.sp + 0x6EC;
    i32(frame.sp + 0x894) = frame.sp + 0x700;
    i32(frame.sp + 0x7F0) = frame.sp + 0x714;
    i32(frame.sp + 0x7F8) = frame.sp + 0x728;
    i32(frame.sp + 0x800) = frame.sp + 0x73C;
    i32(frame.sp + 0x80C) = frame.sp + 0x750;
    i32(frame.sp + 0x818) = frame.sp + 0x764;
    i32(frame.sp + 0x824) = frame.sp + 0x778;
    i32(frame.sp + 0x834) = frame.sp + 0x7A0;
    i32(frame.sp + 0x844) = frame.sp + 0x7C0;
    for (;;) {
        v191 = (uint32_t)v17 < (uint32_t)4;
        if (v17 >= call(f_002E1BB0, 0x3759F4)) {
            if (v191 != 0) {
                for (;;) {
                    v197 = v17 * 0x30;
                    ++v17;
                    v198 = v197 + frame.sp;
                    v201 = u64(0x42CF80 /* "LD NOT BE SEEING THIS" */);
                    v202 = u64(0x42CF88 /* "E SEEING THIS" */);
                    u64(v198) = u64(0x42CF78 /* "YOU SHOULD NOT BE SEEING THIS" */);
                    u64(v198 + 8) = v201;
                    u64(v198 + 0x10) = v202;
                    v204 = i8(0x42CF94);
                    v205 = i8(0x42CF95);
                    i32(v198 + 0x18) = i32(0x42CF90 /* " THIS" */);
                    i8(v198 + 0x1C) = v204;
                    i8(v198 + 0x1D) = v205;
                    v209 = i8(0x42CFA0);
                    v210 = i8(0x42CFA1);
                    u64(v198 + 0xC0) = u64(0x42CF98 /* "...OR THIS" */);
                    i8(v198 + 0xC8) = v209;
                    i8(v198 + 0xC9) = v210;
                    i8(v198 + 0xCA) = i8(0x42CFA2);
                    if ((uint32_t)v17 >= (uint32_t)4) break;
                }
            }
            call(f_002E2EC8, 0x375AB0);
            v217 = call(f_002E1D98, 0x375AB8);
            call(f_002E2850, 0x375AC8, v217, 0x3E5BD8);
            v227 = call(f_00120CE0, 0x375AD0, i32(frame.sp + 0x7E0));
            v231 = call(f_00125388, 0x375AD8, v227);
            v235 = call(f_0010AFA0, 0x375AE0, i32(v231 + 8));
            call(f_003A7C70, 0x375AF0, frame.sp + 0x450, v235, 0x1F);
            i8(frame.sp + 0x46F) = 0;
            u64(frame.sp + 0x470) = u64(0x42CFC8);
            call(f_00275420, 0x375B24, i32(frame.sp + 0x7E8), frame.sp + 0x470, 2, self != 0);
            v255 = i32(frame.sp + 0x814);
            i32(v255 + 4) = 0xF;
            i32(v255 + 0xC) = 0;
            i32(v255 + 0x10) = 0;
            i32(frame.sp + 0x4F0) = 0xC;
            i32(frame.sp + 0x4F4) = 0;
            i32(frame.sp + 0x4E8) = 0;
            i32(v255 + 8) = i32(frame.sp + 0x7E8);
            i32(frame.sp + 0x504) = self == 0 ? 1 : 6;
            i32(frame.sp + 0x508) = 0;
            i32(frame.sp + 0x4FC) = 0;
            i32(frame.sp + 0x4EC) = 0;
            i32(frame.sp + 0x518) = 0x30;
            i32(frame.sp + 0x510) = 3;
            i32(frame.sp + 0x51C) = 0;
            i32(frame.sp + 0x500) = 0;
            i32(frame.sp + 0x514) = frame.sp;
            i32(frame.sp + 0x530) = 0;
            i32(frame.sp + 0x524) = 2;
            i32(frame.sp + 0x528) = i32(frame.sp + 0x854);
            i32(frame.sp + 0x598) = 0x42D010 /* "is_demo1" */;
            i32(frame.sp + 0x52C) = 0;
            i32(frame.sp + 0x5D4) = 0x42D030 /* "status1" */;
            v289 = i32(frame.sp + 0x840);
            v291 = i32(frame.sp + 0x7EC);
            i32(v289 + 4) = 3;
            i32(v289 + 0x10) = 0;
            i32(v289 + 8) = v291;
            i32(i32(frame.sp + 0x840) + 0xC) = 0x30;
            i32(frame.sp + 0x4D0) = 0x42CE78 /* "tablist" */;
            i32(frame.sp + 0x4E4) = 0x42CFD0 /* "back" */;
            i32(frame.sp + 0x50C) = 0x42CFD8 /* "car0" */;
            i32(frame.sp + 0x520) = 0x42CFE0 /* "is_demo0" */;
            i32(frame.sp + 0x4F8) = 0x42CFD8 /* "car0" */;
            i32(frame.sp + 0x548) = 0x42CFF0 /* "status_pct0" */;
            i32(frame.sp + 0x534) = 0x42CFF0 /* "status_pct0" */;
            v304 = i32(frame.sp + 0x850);
            i32(frame.sp + 0x610) = 0x42D040 /* "is_demo2" */;
            i32(frame.sp + 0x64C) = 0x42D060 /* "status2" */;
            i32(frame.sp + 0x674) = 0x42D068 /* "car3" */;
            i32(v304 + 4) = 2;
            i32(v304 + 8) = 0x4DDB58;
            i32(v304 + 0xC) = 0;
            i32(v304 + 0x10) = 0;
            v315 = i32(frame.sp + 0x868);
            i32(v315 + 4) = 5;
            i32(v315 + 0x10) = 0;
            i32(frame.sp + 0x688) = 0x42D070 /* "is_demo3" */;
            i32(v315 + 0xC) = 0;
            i32(frame.sp + 0x6C4) = 0x42D090 /* "status3" */;
            v322 = i32(frame.sp + 0x874);
            i32(v322 + 0xC) = self == 0 ? 2 : 7;
            i32(v322 + 0x10) = 0;
            i32(v322 + 4) = 0;
            i32(v315 + 8) = i32(frame.sp + 0x7E4);
            v327 = i32(frame.sp + 0x87C);
            i32(v322 + 8) = 0;
            i32(v327 + 0xC) = 0x30;
            i32(v327 + 4) = 3;
            i32(v327 + 0x10) = 0;
            v331 = i32(frame.sp + 0x884);
            i32(v331 + 0x10) = 0;
            i32(v327 + 8) = i32(frame.sp + 0x848);
            i32(v331 + 4) = 2;
            i32(v331 + 0xC) = 0;
            i32(i32(frame.sp + 0x890) + 0x10) = 0;
            i32(v331 + 8) = i32(frame.sp + 0x858);
            v337 = i32(frame.sp + 0x890);
            i32(frame.sp + 0x728) = 0x42CEE8 /* "money" */;
            i32(v337 + 4) = 3;
            i32(frame.sp + 0x73C) = 0x42D098 /* "speed" */;
            i32(v337 + 0xC) = 0x30;
            i32(frame.sp + 0x750) = 0x42D0A0 /* "handling" */;
            i32(v337 + 8) = i32(frame.sp + 0x804);
            v345 = i32(frame.sp + 0x898);
            i32(frame.sp + 0x764) = 0x42D0B0 /* "durability" */;
            i32(v345 + 4) = 2;
            i32(v345 + 0x10) = 0;
            i32(frame.sp + 0x778) = 0x42D0C0 /* "event_name" */;
            i32(v345 + 0xC) = 0;
            i32(frame.sp + 0x55C) = 0x42D000 /* "status0" */;
            i32(frame.sp + 0x584) = 0x42D008 /* "car1" */;
            i32(frame.sp + 0x5C0) = 0x42D020 /* "status_pct1" */;
            v350 = i32(frame.sp + 0x844);
            i32(i32(frame.sp + 0x898) + 8) = 0x4DDB5C;
            i32(frame.sp + 0x5AC) = 0x42D020 /* "status_pct1" */;
            v351 = i32(frame.sp + 0x7F4);
            i32(frame.sp + 0x570) = 0x42D008 /* "car1" */;
            i32(v351 + 4) = 5;
            i32(v351 + 8) = frame.sp + 0x240;
            i32(v351 + 0x10) = 0;
            i32(v351 + 0xC) = 0;
            v353 = i32(frame.sp + 0x7FC);
            i32(v353 + 0xC) = self == 0 ? 3 : 8;
            i32(v353 + 0x10) = 0;
            i32(v353 + 4) = 0;
            v354 = i32(frame.sp + 0x808);
            i32(v353 + 8) = 0;
            i32(v354 + 0xC) = 0x30;
            i32(v354 + 4) = 3;
            i32(v354 + 0x10) = 0;
            v355 = i32(frame.sp + 0x810);
            i32(v355 + 0x10) = 0;
            v356 = i32(frame.sp + 0x86C);
            i32(v355 + 4) = 2;
            i32(v355 + 0xC) = 0;
            i32(v354 + 8) = v356;
            v358 = i32(frame.sp + 0x81C);
            i32(v358 + 0x10) = 0;
            v360 = i32(frame.sp + 0x85C);
            i32(v358 + 0xC) = 0x30;
            i32(v358 + 4) = 3;
            i32(v355 + 8) = v360;
            v362 = i32(frame.sp + 0x828);
            i32(v362 + 0x10) = 0;
            v363 = i32(frame.sp + 0x820);
            i32(v362 + 4) = 2;
            i32(v358 + 8) = v363;
            i32(v362 + 0xC) = 0;
            i32(v362 + 8) = 0x4DDB60;
            v364 = i32(frame.sp + 0x82C);
            i32(v364 + 4) = 5;
            i32(v364 + 0x10) = 0;
            i32(v364 + 0xC) = 0;
            i32(frame.sp + 0x5FC) = 0x42D038 /* "car2" */;
            i32(frame.sp + 0x638) = 0x42D050 /* "status_pct2" */;
            i32(v364 + 8) = frame.sp + 0x2F0;
            i32(frame.sp + 0x5E8) = 0x42D038 /* "car2" */;
            v365 = i32(frame.sp + 0x838);
            i32(frame.sp + 0x624) = 0x42D050 /* "status_pct2" */;
            i32(v365 + 4) = 0;
            i32(frame.sp + 0x660) = i32(frame.sp + 0x674);
            i32(v365 + 0x10) = 0;
            i32(v365 + 8) = 0;
            i32(v365 + 0xC) = self != 0 ? 9 : 4;
            v367 = i32(frame.sp + 0x83C);
            i32(v367 + 0x10) = 0;
            v368 = i32(frame.sp + 0x888);
            i32(v367 + 4) = 3;
            i32(v367 + 0xC) = 0x30;
            i32(v367 + 8) = v368;
            v370 = i32(frame.sp + 0x84C);
            i32(v370 + 0x10) = 0;
            v371 = i32(frame.sp + 0x860);
            i32(v370 + 4) = 2;
            i32(v370 + 0xC) = 0;
            i32(v370 + 8) = v371;
            v373 = i32(frame.sp + 0x864);
            i32(v373 + 0x10) = 0;
            i32(v373 + 0xC) = 0x30;
            v375 = i32(frame.sp + 0x830);
            i32(v373 + 4) = 3;
            i32(v373 + 8) = v375;
            v376 = i32(frame.sp + 0x870);
            i32(v376 + 4) = 2;
            i32(v376 + 0x10) = 0;
            i32(v376 + 0xC) = 0;
            i32(v376 + 8) = 0x4DDB64;
            v378 = i32(frame.sp + 0x878);
            i32(v378 + 4) = 5;
            i32(v378 + 0x10) = 0;
            i32(v378 + 0xC) = 0;
            i32(v378 + 8) = frame.sp + 0x3A0;
            i32(frame.sp + 0x6B0) = 0x42D080 /* "status_pct3" */;
            v380 = i32(frame.sp + 0x880);
            i32(v380 + 0x10) = 0;
            i32(v380 + 8) = 0x3753E8;
            i32(frame.sp + 0x69C) = 0x42D080 /* "status_pct3" */;
            i32(v380 + 4) = 8;
            i32(frame.sp + 0x6D8) = 0x42C990;
            i32(v380 + 0xC) = 0;
            v383 = i32(frame.sp + 0x88C);
            i32(v383 + 4) = 8;
            i32(v383 + 0xC) = 2;
            i32(v383 + 0x10) = 0;
            i32(v383 + 8) = 0x374E70;
            v386 = i32(frame.sp + 0x894);
            i32(v386 + 0x10) = 0x125;
            i32(v386 + 0xC) = self != 0 ? 0xA : 0xB;
            i32(v386 + 4) = 6;
            i32(v386 + 8) = 0;
            v390 = i32(frame.sp + 0x7F0);
            i32(v390 + 0x10) = 0x127;
            i32(v390 + 4) = 6;
            i32(v390 + 0xC) = self == 0 ? 0xB : 0xA;
            i32(v390 + 8) = 0;
            v394 = i32(frame.sp + 0x7F8);
            i32(v394 + 4) = 3;
            i32(v394 + 0xC) = 0x20;
            i32(v394 + 0x10) = 0;
            i32(v394 + 8) = 0x3E5BD8;
            v396 = i32(frame.sp + 0x800);
            i32(v396 + 0x10) = 0;
            i32(v396 + 8) = 0x4DDB40;
            i32(v396 + 4) = 3;
            i32(v396 + 0xC) = 3;
            v397 = i32(frame.sp + 0x80C);
            i32(v397 + 0x10) = 0;
            i32(v397 + 4) = 3;
            i32(v397 + 0xC) = 3;
            i32(v397 + 8) = 0x4DDB48;
            i32(frame.sp + 0x714) = 0x42C990;
            v398 = i32(frame.sp + 0x818);
            i32(v398 + 8) = 0x4DDB50;
            i32(frame.sp + 0x6EC) = 0x42C990;
            i32(frame.sp + 0x700) = 0x42C990;
            i32(v398 + 4) = 3;
            i32(v398 + 0xC) = 3;
            i32(v398 + 0x10) = 0;
            v399 = i32(frame.sp + 0x824);
            i32(v399 + 4) = 3;
            i32(v399 + 0xC) = 0x20;
            i32(v399 + 0x10) = 0;
            i32(v399 + 8) = frame.sp + 0x450;
            v402 = u64(0x4DDB28);
            v403 = i32(0x4DDB30);
            u64(frame.sp + 0x78C) = u64(0x4DDB20);
            u64(frame.sp + 0x794) = v402;
            i32(frame.sp + 0x79C) = v403;
            call(f_003A5FD0, 0x376058, v350, 0, 0x14);
            i32(frame.sp + 0x7C4) = i32(frame.sp + 0x814);
            i32(frame.sp + 0x7C0) = 0x42D0D0 /* "tucar.lyt" */;
            i32(frame.sp + 0x7C8) = 0x375520;
            u64(frame.sp + 0x7A0) = u64(frame.sp + 0x7C0);
            u64(frame.sp + 0x7A8) = u64(frame.sp + 0x7C8);
            i32(frame.sp + 0x7B0) = i32(frame.sp + 0x7D0);
            v420 = call(f_00270C10, 0x3760B4, i32(frame.sp + 0x834), -999, -999, 3);
            if ((uint32_t)(v420 - 1) < (uint32_t)9) {
                if (v420 != 2 && v420 != 7) {
                    if (v420 != 3 && v420 != 8) {
                        if (v420 != 4 && v420 != 9) {
                            if (v420 == 5) goto L376120;
                            call(f_002E2ED8, 0x3760E8, 0);
                            v437 = i32(frame.sp + 0x7E8);
                        } else {
                            call(f_002E2ED8, 0x376118, 3);
                            v437 = i32(frame.sp + 0x7E8);
                        }
                    } else {
                        call(f_002E2ED8, 0x376108, 2);
                        v437 = i32(frame.sp + 0x7E8);
                    }
                } else {
                    call(f_002E2ED8, 0x3760F8, 1);
                    v437 = i32(frame.sp + 0x7E8);
                }
                call(f_002754E8, 0x376178, v437, 2);
                if (i32(frame.sp + 0x7E4) != frame.sp + 0x450) {
                    v458 = frame.sp + 0x3A0;
                    for (;;) {
                        call_at(i32(i32(v458 + 0x14) + 8), 0x37619C, v458, 0);
                        v468 = i32(frame.sp + 0x7E4) != v458;
                        v458 -= 0xB0;
                        if (v468 == 0) break;
                    }
                }
                v469 = self == 0 ? 0 : 5;
                return ret(v469);
            }
L376120:
            call(f_002754E8, 0x376130, i32(frame.sp + 0x7E8), 2);
            v469 = v420;
            if (i32(frame.sp + 0x7E4) != frame.sp + 0x450) {
                v477 = frame.sp + 0x3A0;
                for (;;) {
                    call_at(i32(i32(v477 + 0x14) + 8), 0x376154, v477, 0);
                    v487 = i32(frame.sp + 0x7E4) != v477;
                    v477 -= 0xB0;
                    if (v487 == 0) {
                        v469 = v420;
                        break;
                    }
                }
            }
            return ret(v469);
        }
        if (self == 0) {
            call(f_00375470, 0x375980, v17, v17 * 0x30 + frame.sp);
            v510 = i32(frame.sp + 0x854);
        } else {
            call(f_003754C8, 0x375968, v17, v17 * 0x30 + frame.sp);
            v510 = i32(frame.sp + 0x854);
        }
        v522 = call(f_002E4280, 0x375994, v17);
        v526 = call(f_0012C898, 0x37599C, i32(v522 + 0xC));
        r540 = f32(v17 * 0xB0 + frame.sp + 0x210);
        v541 = i32(frame.sp + 0x7EC);
        i32(v510 + v17 * 4) = i32(v526 + 0x10) != 0;
        v545 = v541 + v17 * 0x30;
        ++v17;
        call(f_003A7068, 0x3759EC, v545, 0x42CC40 /* "Status: %d%%" */, to_int(r540 * 100.0f));
    }
}
DECOMP_PORT(00375638, 0)

// GarageAskRepair
static void decomp_003761E8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("GarageAskRepair", 0x003761E8u, "self=0x%08X", static_cast<uint32_t>(self));
#endif
    int32_t v9;
    int32_t v13;
    int32_t v21;
    int32_t v22;
    int32_t v26;
    int32_t v31;
    int32_t v38;
    int32_t v54;
    int32_t v58;
    int32_t v62;
    v9 = call(f_00120CE0, 0x376208, self);
    v13 = call(f_00125388, 0x376210, v9);
    v21 = 1;
    if (call(f_0012C430, 0x376218, i32(v13 + 8)) == 0) {
        v22 = 0xA;
        call(f_0012C5D8, 0x376228);
L376240:
        for (;;) {
            v31 = v22;
            if (v31 == 0) {
                v54 = call(f_002E2EC8, 0x376260);
                v58 = call(f_002E4280, 0x376268, v54);
                v62 = call(f_002DD718, 0x376270, i32(v58 + 4));
                if (!(0.8f <= call_f(f_002DD710, 0x376278, v62))) {
                    v26 = 1;
                    break;
                }
                v26 = 1;
                if (call(f_0036E3F8, 0x3762A8, 0x42CF28 /* "Your car is very damaged." */, 0x42CF48 /* "Do you want to repair it?" */) == 0) break;
                call(f_00375058, 0x3762C4);
                break;
            }
            if (v31 == 5) {
                v22 = 0xB;
                call(f_00375058, 0x3762D4);
            } else {
                if (v31 == 0xA) {
                    v38 = 0;
                } else {
                    if (v31 != 0xB) {
                        if (v31 != 0xC) goto L376304;
                        v26 = 0;
                        break;
                    }
                    v38 = 1;
                }
                v22 = call(f_00375638, 0x3762F0, v38, self);
#ifndef DECOMP_PARITY_TEST
                if (decomp_guards::classify_choose_car_selection(v22) == decomp_guards::ChooseCarAction::Cancel) {
                    // Cancel / empty / aborted car selection (e.g. -1) returns cleanly instead of panicking.
                    v26 = 0;
                    break;
                }
#endif
            }
#ifdef DECOMP_PARITY_TEST
L376314:
            for (;;) {
                if ((uint32_t)v22 >= (uint32_t)0xD) break;
                goto L376240;
            }
L376304:
            call(f_00331DF0, 0x376314, 0x42D108 /* "tusingle: choose_car(): unhandled selection %d" */, v22);
            goto L376314;
#else
            if (decomp_guards::classify_choose_car_selection(v22) == decomp_guards::ChooseCarAction::ContinueLoop) goto L376240;
L376304:
            std::fprintf(stderr, "[decomp] tusingle: choose_car(): unhandled selection %d, cancelling\n", v22);
            v26 = 0;
            break;
#endif
        }
        call(f_0012C828, 0x376324);
        v21 = v26;
    }
    return ret(v21);
}
DECOMP_PORT(003761E8, 0)
