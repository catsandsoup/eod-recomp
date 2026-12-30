// Challenges and gate races of the town.
// Files: gate.lyt, gate_finished.lyt, hc_main.lyt, hc_drive.lyt, hc_conf.lyt, locker.lyt.
// Names it looks up (settings, widgets, parts): tablist, drive, race, money, record, bet, gate2, gate1, hcmain, tab_list, pack, rank, chassis, car1,
// car2, car3, car4, hometown, eventtype, Confirmation, alone, name, back, prompt, laps, Unranked, buypart, Upgrades, hiwayback, locker_bug, Closed,
// text_box.
// State: 0x3E65F8, 0x3E65E0, 0x4DDD68, 0x4DDD70, 0x4DDD60, 0x4DDD80, 0x4DDD48, 0x4DDD50, 0x4DDD40, 0x3E65E4.
// Called by: town, upgrades, career_choice.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0010AFA0(void), f_00119290(void), f_0012A508(void), f_0012A560(void), f_0016F480(void), f_001D2DC8(void), f_00270C10(void);
void f_00271420(void), f_00271500(void), f_00271808(void), f_00271878(void), f_00275420(void), f_002754E8(void), f_002971F8(void);
void f_002E0CA0(void), f_002E0CE0(void), f_002E1D60(void), f_002E1D98(void), f_002E27F8(void), f_002E2850(void), f_002E2A70(void);
void f_002E5128(void), f_002E55B0(void), f_002E6098(void), f_002E60F8(void), f_002E6210(void), f_002E6298(void), f_002E6338(void);
void f_002E6348(void), f_002E6738(void), f_002E6848(void), f_002E6AD0(void), f_002E6AE8(void), f_002E6AF8(void), f_002E6B38(void);
void f_002E6B80(void), f_00331DF0(void), f_00331E48(void), f_003845A0(void), f_00384868(void), f_003849E0(void), f_00384B78(void);
void f_00385278(void), f_003853D8(void), f_00385888(void), f_00385C40(void), f_00385DD8(void), f_003A5FD0(void), f_003A7068(void);
void f_003A778C(void);
}

using namespace decomp_lang;

// GateScreen
static void decomp_003845A0(void) {
    Frame frame(0x1F0);
    const int32_t self = arg(0);
    int32_t v5;
    int32_t v41;
    int32_t v42;
    int32_t v51;
    int32_t v61;
    uint64_t v112;
    int32_t v113;
    v5 = 0;
    call(f_003849E0, 0x3845CC, self, frame.sp + 0x180, frame.sp + 0x184);
    if (call(f_002E6AE8, 0x3845D4) != 0) {
        v5 = 1;
    } else if (call(f_002E6AD0, 0x3845E4) != 0) {
        v5 = 1;
    } else if (v5 == 0) goto L384600;
    call(f_002E6848, 0x3845FC, i32(frame.sp + 0x180));
L384600:
    call(f_001D2DC8, 0x384610, i32(frame.sp + 0x184), v5 == 0);
    if (call(f_002E6AF8, 0x384618, i32(frame.sp + 0x180)) == 0) {
        v42 = call(f_002E1D98, 0x384638);
        call(f_002E2850, 0x384644, v42, frame.sp);
        v51 = call(f_002E6B80, 0x38464C, i32(frame.sp + 0x180));
        call(f_002E2850, 0x38465C, v51, frame.sp + 0x20);
        v61 = call(f_002E6B38, 0x384664, i32(frame.sp + 0x180));
        call(f_002971F8, 0x38468C, frame.sp + 0x40, Num(to_float(v61) * 0.001f));
        i32(frame.sp + 0x188) = 0x42EB08 /* "Time Challenge" */;
        call(f_00275420, 0x3846B0, frame.sp + 0x60, frame.sp + 0x188, 1, 0);
        i32(frame.sp + 0xB4) = 0xF;
        i32(frame.sp + 0xBC) = 0;
        i32(frame.sp + 0xC0) = 0;
        i32(frame.sp + 0xB8) = frame.sp + 0x60;
        i32(frame.sp + 0xD4) = 0;
        i32(frame.sp + 0xC8) = 0;
        i32(frame.sp + 0xCC) = 0;
        i32(frame.sp + 0xD0) = 0;
        i32(frame.sp + 0xE4) = 1;
        i32(frame.sp + 0xE8) = 0;
        i32(frame.sp + 0xDC) = 0;
        i32(frame.sp + 0xE0) = 0;
        i32(frame.sp + 0xF0) = 3;
        i32(frame.sp + 0xFC) = 0;
        i32(frame.sp + 0xF4) = frame.sp;
        i32(frame.sp + 0xF8) = 0x20;
        i32(frame.sp + 0xB0) = 0x42EB18 /* "tablist" */;
        i32(frame.sp + 0x108) = frame.sp + 0x40;
        i32(frame.sp + 0x110) = 0;
        i32(frame.sp + 0x104) = 3;
        i32(frame.sp + 0x10C) = 0x20;
        i32(frame.sp + 0xC4) = 0x42EB20 /* "drive" */;
        i32(frame.sp + 0xD8) = 0x42EB28 /* "race" */;
        i32(frame.sp + 0xEC) = 0x42EB30 /* "money" */;
        i32(frame.sp + 0x100) = 0x42EB38 /* "record" */;
        i32(frame.sp + 0x118) = 3;
        i32(frame.sp + 0x114) = 0x42EB40 /* "bet" */;
        i32(frame.sp + 0x11C) = frame.sp + 0x20;
        i32(frame.sp + 0x120) = 0x20;
        i32(frame.sp + 0x124) = 0;
        v112 = u64(0x4DDD48);
        v113 = i32(0x4DDD50);
        u64(frame.sp + 0x128) = u64(0x4DDD40);
        u64(frame.sp + 0x130) = v112;
        i32(frame.sp + 0x138) = v113;
        call(f_003A5FD0, 0x3847C0, frame.sp + 0x160, 0, 0x14);
        i32(frame.sp + 0x164) = frame.sp + 0xB0;
        i32(frame.sp + 0x160) = 0x42EB48 /* "gate.lyt" */;
        u64(frame.sp + 0x140) = u64(frame.sp + 0x160);
        u64(frame.sp + 0x148) = u64(frame.sp + 0x168);
        i32(frame.sp + 0x150) = i32(frame.sp + 0x170);
        if (call(f_00270C10, 0x38480C, frame.sp + 0x140, -999, -999, 3) != 0) {
            call(f_002E6738, 0x384838, i32(frame.sp + 0x180));
            call(f_002754E8, 0x384844, frame.sp + 0x60, 2);
            v41 = 1;
        } else {
            call(f_0016F480, 0x38481C);
            call(f_002754E8, 0x384828, frame.sp + 0x60, 2);
            v41 = 0;
        }
    } else {
        call(f_00384868, 0x384628);
        v41 = 0;
    }
    return ret(v41);
}
DECOMP_PORT(003845A0, kDiffNoResult)

// GateFinishedScreen
static void decomp_00384868(void) {
    Frame frame(0x100);
    i32(frame.sp + 0xD0) = 0x42EB08 /* "Time Challenge" */;
    call(f_00275420, 0x384894, frame.sp, frame.sp + 0xD0, 1, 0);
    i32(frame.sp + 0x54) = 0xF;
    i32(frame.sp + 0x5C) = 0;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x58) = frame.sp;
    i32(frame.sp + 0x64) = 0x42EB20 /* "drive" */;
    i32(frame.sp + 0x50) = 0x42EB18 /* "tablist" */;
    i32(frame.sp + 0x70) = -2;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x68) = 0;
    i32(frame.sp + 0x6C) = 0;
    uint64_t v26 = u64(0x4DDD48);
    int32_t v27 = i32(0x4DDD50);
    u64(frame.sp + 0x78) = u64(0x4DDD40);
    u64(frame.sp + 0x80) = v26;
    i32(frame.sp + 0x88) = v27;
    call(f_003A5FD0, 0x38491C, frame.sp + 0xB0, 0, 0x14);
    i32(frame.sp + 0xB4) = frame.sp + 0x50;
    i32(frame.sp + 0xB0) = 0x42EB68 /* "gate_finished.lyt" */;
    u64(frame.sp + 0x90) = u64(frame.sp + 0xB0);
    u64(frame.sp + 0x98) = u64(frame.sp + 0xB8);
    i32(frame.sp + 0xA0) = i32(frame.sp + 0xC0);
    call(f_00270C10, 0x384968, frame.sp + 0x90, -999, -999, 3);
    call(f_0016F480, 0x384970);
    return ret(call(f_002754E8, 0x38497C, frame.sp, 2));
}
DECOMP_PORT(00384868, kDiffNoResult)

// HomeChallengesStaticInit
static void decomp_00384990(void) {
    Frame frame(0x10);
    call(f_00119290, 0x3849A4, 0x4DDD58);
    i32(0x4DDD44) = 0x7B;
    i32(0x4DDD38) = 0x7F000000;
    i32(0x4DDD40) = 0;
    i32(0x4DDD50) = 0;
    i32(0x4DDD48) = 0;
    i32(0x4DDD4C) = 0;
    return ret(0x4DDD40);
}
DECOMP_PORT(00384990, 0)

// GateNameOf
static void decomp_003849E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (self != 5) {
        i32(b) = 1;
        i32(c) = 0x42EB60 /* "gate2" */;
        return ret(0x42EB60 /* "gate2" */);
    }
    i32(b) = 0;
    i32(c) = 0x42EB58 /* "gate1" */;
    return ret(0x42EB58 /* "gate1" */);
}
DECOMP_PORT(003849E0, kDiffNoResult)

// GateEnter
static void decomp_00384A18(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v15;
    if (call(f_002E27F8, 0x384A30, 0) == 0) {
        call(f_00385C40, 0x384A58, self != 5 ? 2 : 1);
        v15 = 0;
    } else {
        call(f_003845A0, 0x384A40, self);
        v15 = 1;
    }
    return ret(v15);
}
DECOMP_PORT(00384A18, 0)

// TUHomeChallengeDoMenu
static void decomp_00384A70(void) {
    Frame frame(0x50);
    int32_t v15;
    int32_t v24;
    int32_t v26;
    int32_t v36;
    int32_t v46;
    int32_t v47;
    if (call(f_002E6210, 0x384A8C) == 0) {
        call(f_00385C40, 0x384B54, 3);
        v47 = 0;
    } else {
        if (call(f_002E6098, 0x384A9C) == 0) {
            i32(0x3E65E0) = 0;
            v15 = 0;
        } else {
            v15 = 0;
            call(f_002E55B0, 0x384AAC);
            i32(0x3E65E0) = 1;
        }
        for (;;) {
            v24 = v15 < 2;
            if (v15 == 1) {
                v15 = call(f_00385278, 0x384B20);
            } else {
                v26 = v15 < 4;
                if (v24 == 0) {
                    if (v26 != 0) {
                        call(f_00331DF0, 0x384B00, 0x42EBA0 /* "TUHomeChallengeDoMenu: Shouldn't have looped %d" */, v15);
                        v36 = v15 - 2;
                        goto L384B38;
                    }
                } else if (v15 == 0) {
                    v15 = call(f_00384B78, 0x384B10);
                    goto L384B34;
                }
                call(f_00331DF0, 0x384B34, 0x42EBD0 /* "TUHomeChallengeDoMenu: unrecognized mode %d" */, v15);
            }
L384B34:
            v36 = v15 - 2;
L384B38:
            v46 = v15 ^ 2;
            if ((uint32_t)v36 < (uint32_t)2) {
                v47 = v46 == 0;
                break;
            }
        }
    }
    return ret(v47);
}
DECOMP_PORT(00384A70, 0)

// HomeChallengeScreen
static void decomp_00384B78(void) {
    Frame frame(0x510);
    int32_t v41;
    int32_t v52;
    int32_t v63;
    int32_t v255;
    int32_t v3 = i32(0x3E65E0);
    int32_t i = 0;
    int32_t j = 0;
    i32(0x3E65E0) = 0;
    call(f_001D2DC8, 0x384BC8, 0x42EC00 /* "hcmain" */, v3 == 0);
    int32_t v22 = call(f_002E6338, 0x384BD0);
    if (v22 <= 0) {
        i32(frame.sp + 0x41C) = frame.sp + 0xC0;
        i32(frame.sp + 0x44C) = frame.sp + 0x1C0;
        i32(frame.sp + 0x414) = frame.sp + 0x210;
        i32(frame.sp + 0x42C) = frame.sp + 0x230;
        i32(frame.sp + 0x448) = frame.sp + 0x26C;
        i32(frame.sp + 0x454) = frame.sp + 0x280;
        v41 = frame.sp + 0x244;
        i32(frame.sp + 0x460) = frame.sp + 0x294;
        i32(frame.sp + 0x440) = frame.sp + 0x100;
        i32(frame.sp + 0x408) = frame.sp + 0x2A8;
        i32(frame.sp + 0x404) = frame.sp + 0x140;
        i32(frame.sp + 0x410) = frame.sp + 0x2BC;
        i32(frame.sp + 0x428) = frame.sp + 0x180;
        i32(frame.sp + 0x420) = frame.sp + 0x2D0;
        i32(frame.sp + 0x430) = frame.sp + 0x2E4;
        i32(frame.sp + 0x438) = frame.sp + 0x2F8;
        i32(frame.sp + 0x43C) = frame.sp + 0x30C;
        i32(frame.sp + 0x450) = frame.sp + 0x320;
        v52 = frame.sp + 0x258;
        i32(frame.sp + 0x45C) = frame.sp + 0x334;
        i32(frame.sp + 0x464) = frame.sp + 0x348;
        i32(frame.sp + 0x40C) = frame.sp + 0x35C;
        i32(frame.sp + 0x418) = frame.sp + 0x370;
        i32(frame.sp + 0x424) = frame.sp + 0x384;
        i32(frame.sp + 0x434) = frame.sp + 0x398;
        i32(frame.sp + 0x444) = frame.sp + 0x3C0;
        i32(frame.sp + 0x458) = frame.sp + 0x3E0;
        v63 = 0;
    } else {
        i32(frame.sp + 0x41C) = frame.sp + 0xC0;
        i32(frame.sp + 0x44C) = frame.sp + 0x1C0;
        i32(frame.sp + 0x414) = frame.sp + 0x210;
        i32(frame.sp + 0x42C) = frame.sp + 0x230;
        i32(frame.sp + 0x448) = frame.sp + 0x26C;
        i32(frame.sp + 0x454) = frame.sp + 0x280;
        v41 = frame.sp + 0x244;
        i32(frame.sp + 0x460) = frame.sp + 0x294;
        i32(frame.sp + 0x440) = frame.sp + 0x100;
        i32(frame.sp + 0x408) = frame.sp + 0x2A8;
        i32(frame.sp + 0x404) = frame.sp + 0x140;
        i32(frame.sp + 0x410) = frame.sp + 0x2BC;
        i32(frame.sp + 0x428) = frame.sp + 0x180;
        i32(frame.sp + 0x420) = frame.sp + 0x2D0;
        i32(frame.sp + 0x430) = frame.sp + 0x2E4;
        i32(frame.sp + 0x438) = frame.sp + 0x2F8;
        i32(frame.sp + 0x43C) = frame.sp + 0x30C;
        i32(frame.sp + 0x450) = frame.sp + 0x320;
        v52 = frame.sp + 0x258;
        i32(frame.sp + 0x45C) = frame.sp + 0x334;
        i32(frame.sp + 0x464) = frame.sp + 0x348;
        i32(frame.sp + 0x40C) = frame.sp + 0x35C;
        i32(frame.sp + 0x418) = frame.sp + 0x370;
        i32(frame.sp + 0x424) = frame.sp + 0x384;
        i32(frame.sp + 0x434) = frame.sp + 0x398;
        i32(frame.sp + 0x444) = frame.sp + 0x3C0;
        i32(frame.sp + 0x458) = frame.sp + 0x3E0;
        for (;;) {
            int32_t v58 = j * 4;
            if (call(f_002E6298, 0x384CB0, i) != 0) {
                ++j;
                i32(frame.sp + v58) = i;
            }
            ++i;
            if (i >= v22) {
                v63 = 0;
                break;
            }
        }
    }
    i32(0x3E65F8) = 0;
    if (j > 0) {
        int32_t v90 = frame.sp;
        int32_t v91 = i32(frame.sp);
        for (;;) {
            int32_t v93 = call(f_002E6348, 0x384DD0, v91);
            if (call(f_002E0CA0, 0x384DDC, v91) != 0 && 4 - i32(0x3E65F8) < j - v63) {
                ++v63;
            } else {
                int32_t v107 = i32(0x3E65F8);
                int32_t v108 = i32(frame.sp + 0x41C);
                int32_t v112 = call(f_0012A560, 0x384E18, i32(v93 + 4));
                call(f_003A778C, 0x384E24, v108 + v107 * 0x40, v112 + 8);
                int32_t v120 = i32(0x3E65F8);
                i32(v120 * 4 + 0x3E65E8) = v91;
                i32(0x3E65F8) = v120 + 1;
                ++v63;
            }
            v90 += 4;
            if (v63 >= j || i32(0x3E65F8) >= 4) break;
            v91 = i32(v90);
        }
    }
    call(f_00275420, 0x384E84, i32(frame.sp + 0x44C), 0x3E65D8, 2, 0);
    int32_t v140 = call(f_002E1D98, 0x384E8C);
    i32(frame.sp + 0x400) = 3;
    call(f_002E2850, 0x384EA0, v140, i32(frame.sp + 0x414));
    int32_t v149 = i32(frame.sp + 0x42C);
    i32(v149 + 4) = 8;
    i32(v149 + 0xC) = 0;
    i32(v149 + 0x10) = 0;
    i32(v41 + 4) = 0xF;
    i32(v41 + 0x10) = 0;
    i32(v41 + 0xC) = 0;
    i32(v149 + 8) = 0x385A90;
    int32_t v162 = i32(frame.sp + 0x44C);
    i32(v52 + 0x10) = 0x127;
    i32(v41 + 8) = v162;
    i32(v52 + 4) = 6;
    i32(v52 + 0xC) = 1;
    i32(v52 + 8) = 0;
    int32_t v169 = i32(frame.sp + 0x448);
    i32(v169 + 0x10) = 0x125;
    i32(v169 + 4) = 6;
    i32(v169 + 0xC) = 1;
    i32(v169 + 8) = 0;
    int32_t v179 = i32(frame.sp + 0x454);
    i32(v179 + 0x10) = 0;
    int32_t v185 = i32(frame.sp + 0x41C);
    i32(v179 + 4) = 3;
    i32(v179 + 8) = v185;
    i32(i32(frame.sp + 0x454) + 0xC) = 0x40;
    int32_t v189 = i32(frame.sp + 0x440);
    int32_t v191 = i32(frame.sp + 0x460);
    i32(v191 + 4) = 3;
    i32(v191 + 0xC) = 0x40;
    i32(v191 + 8) = v189;
    i32(v191 + 0x10) = 0;
    i32(frame.sp + 0x244) = 0x42EC08 /* "tab_list" */;
    i32(frame.sp + 0x348) = 0x42EC50 /* "pack" */;
    i32(frame.sp + 0x26C) = 0x42EB80;
    i32(frame.sp + 0x35C) = 0x42EC58 /* "rank" */;
    i32(i32(frame.sp + 0x408) + 8) = i32(frame.sp + 0x404);
    i32(frame.sp + 0x230) = 0x42EB80;
    i32(frame.sp + 0x258) = 0x42EB80;
    i32(frame.sp + 0x370) = 0x42EC60 /* "chassis" */;
    i32(frame.sp + 0x280) = 0x42EC18 /* "car1" */;
    int32_t v204 = i32(frame.sp + 0x458);
    i32(frame.sp + 0x294) = 0x42EC20 /* "car2" */;
    i32(i32(frame.sp + 0x408) + 4) = 3;
    i32(frame.sp + 0x2A8) = 0x42EC28 /* "car3" */;
    int32_t v207 = i32(frame.sp + 0x408);
    i32(v207 + 0xC) = 0x40;
    i32(v207 + 0x10) = 0;
    int32_t v208 = i32(frame.sp + 0x410);
    i32(v208 + 4) = 3;
    i32(v208 + 0x10) = 0;
    i32(v208 + 0xC) = 0x40;
    int32_t v209 = i32(frame.sp + 0x420);
    i32(v209 + 0x10) = 0;
    i32(v209 + 0xC) = 4;
    int32_t v210 = i32(frame.sp + 0x428);
    i32(v209 + 4) = 0;
    i32(v208 + 8) = v210;
    int32_t v211 = i32(frame.sp + 0x430);
    i32(v209 + 8) = 0;
    i32(v211 + 0xC) = 5;
    i32(v211 + 0x10) = 0;
    i32(v211 + 4) = 0;
    int32_t v212 = i32(frame.sp + 0x438);
    i32(v212 + 0xC) = 6;
    i32(v212 + 0x10) = 0;
    i32(v212 + 4) = 0;
    i32(v211 + 8) = 0;
    int32_t v213 = i32(frame.sp + 0x43C);
    i32(v212 + 8) = 0;
    i32(v213 + 0xC) = 7;
    i32(v213 + 0x10) = 0;
    i32(v213 + 4) = 0;
    int32_t v214 = i32(frame.sp + 0x450);
    i32(v213 + 8) = 0;
    i32(v214 + 4) = 3;
    i32(v214 + 0xC) = 0x20;
    i32(v214 + 0x10) = 0;
    i32(frame.sp + 0x334) = 0x42EC48 /* "bet" */;
    i32(frame.sp + 0x2D0) = 0x42EC18 /* "car1" */;
    i32(frame.sp + 0x2E4) = 0x42EC20 /* "car2" */;
    i32(frame.sp + 0x2F8) = 0x42EC28 /* "car3" */;
    i32(frame.sp + 0x30C) = 0x42EC30 /* "car4" */;
    i32(frame.sp + 0x320) = 0x42EC38 /* "hometown" */;
    i32(frame.sp + 0x2BC) = 0x42EC30 /* "car4" */;
    i32(v214 + 8) = 0x4DDD84;
    int32_t v215 = i32(frame.sp + 0x45C);
    i32(v215 + 4) = 3;
    i32(v215 + 8) = 0x4DDDA4;
    i32(v215 + 0xC) = 0x20;
    i32(v215 + 0x10) = 0;
    int32_t v216 = i32(frame.sp + 0x464);
    i32(v216 + 4) = 3;
    i32(v216 + 0xC) = 0x20;
    i32(v216 + 0x10) = 0;
    i32(v216 + 8) = 0x4DDDC4;
    int32_t v218 = i32(frame.sp + 0x40C);
    i32(v218 + 0x10) = 0;
    i32(v218 + 8) = 0x4DDDE4;
    i32(v218 + 0xC) = 0x20;
    i32(v218 + 4) = 3;
    int32_t v221 = i32(frame.sp + 0x418);
    i32(v221 + 4) = i32(frame.sp + 0x400);
    i32(v221 + 0x10) = 0;
    i32(frame.sp + 0x400) = -1;
    i32(v221 + 0xC) = 0x20;
    i32(v221 + 8) = 0x4DDE24;
    int32_t v223 = i32(frame.sp + 0x424);
    i32(v223 + 0xC) = 0x20;
    i32(v223 + 0x10) = 0;
    i32(v223 + 4) = 3;
    i32(v223 + 8) = 0x4DDE44;
    i32(frame.sp + 0x384) = 0x42EC68 /* "eventtype" */;
    int32_t v225 = i32(frame.sp + 0x434);
    i32(v225 + 4) = 3;
    i32(frame.sp + 0x398) = 0x42EC78 /* "money" */;
    int32_t v226 = i32(frame.sp + 0x414);
    i32(v225 + 0xC) = 0x20;
    i32(v225 + 8) = v226;
    i32(v225 + 0x10) = 0;
    uint64_t v230 = u64(0x4DDD68);
    int32_t v231 = i32(0x4DDD70);
    u64(frame.sp + 0x3AC) = u64(0x4DDD60);
    u64(frame.sp + 0x3B4) = v230;
    i32(frame.sp + 0x3BC) = v231;
    call(f_003A5FD0, 0x385190, v204, 0, 0x14);
    i32(frame.sp + 0x3E0) = 0x42EC80 /* "hc_main.lyt" */;
    i32(frame.sp + 0x3E4) = i32(frame.sp + 0x42C);
    i32(frame.sp + 0x3E8) = 0x385C18;
    u64(frame.sp + 0x3C0) = u64(frame.sp + 0x3E0);
    u64(frame.sp + 0x3C8) = u64(frame.sp + 0x3E8);
    i32(frame.sp + 0x3D0) = i32(frame.sp + 0x3F0);
    int32_t v246 = call(f_00270C10, 0x3851E4, i32(frame.sp + 0x444), -999, -999, 3);
    int32_t v249 = i32(frame.sp + 0x400);
    if (v246 != 1) {
        if (v246 != v249) {
            int32_t v271 = call(f_003853D8, 0x385234, v246 - 4);
            call(f_002754E8, 0x385244, i32(frame.sp + 0x44C), 2);
            v255 = v271;
        } else {
            call(f_00331E48, 0x385210, 0x42EC90 /* "HomeChal: Cheating: Give the player $10,000" */);
            call(f_002E1D60, 0x385218, 0x2710);
            call(f_002754E8, 0x385224, i32(frame.sp + 0x44C), 2);
            v255 = 0;
        }
    } else {
        call(f_002754E8, 0x3851F8, i32(frame.sp + 0x44C), 2);
        v255 = 1;
    }
    return ret(v255);
}
DECOMP_PORT(00384B78, 0)

// HomeChallengeDriveScreen
static void decomp_00385278(void) {
    Frame frame(0x120);
    call(f_00275420, 0x38529C, frame.sp, 0x3E65D8, 2, 1);
    i32(frame.sp + 0x54) = 0xF;
    i32(frame.sp + 0x5C) = 0;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x58) = frame.sp;
    i32(frame.sp + 0x74) = 0x127;
    i32(frame.sp + 0x68) = 6;
    i32(frame.sp + 0x6C) = 0;
    i32(frame.sp + 0x70) = 0;
    i32(frame.sp + 0x88) = 0x125;
    i32(frame.sp + 0x7C) = 6;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x84) = 0;
    i32(frame.sp + 0x50) = 0x42EC08 /* "tab_list" */;
    i32(frame.sp + 0x78) = 0x42EB80;
    i32(frame.sp + 0x8C) = 0x42ECC0 /* "drive" */;
    i32(frame.sp + 0x98) = 3;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0x64) = 0x42EB80;
    i32(frame.sp + 0x90) = 0;
    i32(frame.sp + 0x94) = 0;
    uint64_t v32 = u64(0x4DDD68);
    int32_t v33 = i32(0x4DDD70);
    u64(frame.sp + 0xA0) = u64(0x4DDD60);
    u64(frame.sp + 0xA8) = v32;
    i32(frame.sp + 0xB0) = v33;
    call(f_003A5FD0, 0x385368, frame.sp + 0xE0, 0, 0x14);
    i32(frame.sp + 0xE4) = frame.sp + 0x50;
    i32(frame.sp + 0xE0) = 0x42ECC8 /* "hc_drive.lyt" */;
    u64(frame.sp + 0xC0) = u64(frame.sp + 0xE0);
    u64(frame.sp + 0xC8) = u64(frame.sp + 0xE8);
    i32(frame.sp + 0xD0) = i32(frame.sp + 0xF0);
    int32_t v47 = call(f_00270C10, 0x3853B4, frame.sp + 0xC0, -999, -999, 3);
    call(f_002754E8, 0x3853C4, frame.sp, 2);
    return ret(v47);
}
DECOMP_PORT(00385278, 0)

// HomeChallengeAskBet
static void decomp_003853D8(void) {
    Frame frame(0x450);
    const int32_t self = arg(0);
    int32_t v67;
    int32_t v90;
    int32_t v218;
    int32_t v102;
    int32_t v113;
    int32_t v19 = i32(self * 4 + 0x3E65E8);
    i32(0x3E65E4) = self;
    int32_t v20 = call(f_002E6348, 0x385428, v19);
    int32_t v25 = call(f_0012A560, 0x385434, i32(v20 + 4));
    call(f_003A778C, 0x38544C, frame.sp, v25 + 8);
    int32_t v38 = call(f_0012A508, 0x385458, i32(v25 + 0x4C));
    call(f_003A778C, 0x385464, frame.sp + 0x40, v38 + 8);
    int32_t v51 = call(f_002E2850, 0x38547C, i32(v20 + 8), frame.sp + 0x80);
    call(f_003A7068, 0x38548C, frame.sp + 0x80, 0x42ECD8 /* "%s bet" */, v51);
    i32(frame.sp + 0x3A4) = frame.sp + 0xA0;
    int32_t v63 = i32(v20 + 0x30);
    if (v63 != 3) {
        v67 = 0x42ECF0;
    } else {
        v67 = 0x42EB80;
    }
    call(f_003A7068, 0x3854D0, i32(frame.sp + 0x3A4), 0x42ECE0 /* "%d friend%s" */, v63 - 2, v67);
    int32_t v74 = call(f_002E1D98, 0x3854D8);
    call(f_002E2850, 0x3854E8, v74, frame.sp + 0xC0);
    i32(frame.sp + 0x3A8) = frame.sp + 0xE0;
    if (i32(v20 + 0x34) != 1) {
        v90 = 0x42ECF0;
    } else {
        v90 = 0x42EB80;
    }
    call(f_003A7068, 0x385520, i32(frame.sp + 0x3A8), 0x42ECF8 /* "%d lap%s" */, i32(v20 + 0x34), v90);
    int32_t v96 = call(f_002E1D98, 0x385528);
    if (v96 >= i32(v20 + 8)) {
        if (v63 - 2 <= 0) {
            v102 = frame.sp + 0x100;
            call(f_003A7068, 0x3855C4, v102, 0x42ED50 /* "Bet you can beat %s?" */, v25 + 8);
        } else {
            v102 = frame.sp + 0x100;
            int32_t v112 = v102;
            if (v63 != 3) {
                v113 = 0x42ECF0;
            } else {
                v113 = 0x42EB80;
            }
            call(f_003A7068, 0x3855A4, v112, 0x42ED28 /* "Bet you can beat %s and %d friend%s?" */, v25 + 8, v63 - 2, v113);
        }
    } else {
        v102 = frame.sp + 0x100;
        int32_t v105 = u8(0x42ED22);
        uint64_t v106 = u64(0x42ED10 /* "ot afford this bet" */);
        uint64_t v107 = u64(0x42ED18 /* "d this bet" */);
        int32_t v108 = u16(0x42ED20);
        u64(frame.sp + 0x100) = u64(0x42ED08 /* "You cannot afford this bet" */);
        u64(frame.sp + 0x108) = v106;
        u64(frame.sp + 0x110) = v107;
        i16(frame.sp + 0x118) = v108;
        i8(frame.sp + 0x11A) = v105;
    }
    i32(frame.sp + 0x3A0) = 0x42ED68 /* "Confirmation" */;
    call(f_00275420, 0x3855E8, frame.sp + 0x200, frame.sp + 0x3A0, 1, 0);
    i32(frame.sp + 0x254) = 8;
    i32(frame.sp + 0x25C) = 0;
    i32(frame.sp + 0x260) = 0;
    i32(frame.sp + 0x258) = 0x385B68;
    i32(frame.sp + 0x268) = 0xF;
    i32(frame.sp + 0x26C) = frame.sp + 0x200;
    i32(frame.sp + 0x274) = 0;
    i32(frame.sp + 0x270) = 0;
    i32(frame.sp + 0x284) = 6;
    i32(frame.sp + 0x27C) = 0;
    i32(frame.sp + 0x280) = 0;
    i32(frame.sp + 0x288) = 0;
    i32(frame.sp + 0x298) = 4;
    i32(frame.sp + 0x290) = 0;
    i32(frame.sp + 0x294) = 0;
    i32(frame.sp + 0x29C) = 0;
    i32(frame.sp + 0x2AC) = 5;
    i32(frame.sp + 0x2A4) = 0;
    i32(frame.sp + 0x2A8) = 0;
    i32(frame.sp + 0x2B0) = 0;
    i32(frame.sp + 0x250) = 0x42EB80;
    i32(frame.sp + 0x2B8) = 3;
    i32(frame.sp + 0x2BC) = frame.sp;
    i32(frame.sp + 0x2C4) = 0;
    i32(frame.sp + 0x2C0) = 0x40;
    i32(frame.sp + 0x264) = 0x42ED78 /* "tablist" */;
    i32(frame.sp + 0x2D0) = frame.sp + 0x40;
    i32(frame.sp + 0x2A0) = 0x42ED88 /* "alone" */;
    i32(frame.sp + 0x2B4) = 0x42ED90 /* "name" */;
    i32(frame.sp + 0x2C8) = 0x42EC60 /* "chassis" */;
    i32(frame.sp + 0x278) = 0x42ED80 /* "back" */;
    i32(frame.sp + 0x2CC) = 3;
    i32(frame.sp + 0x28C) = 0x42EC50 /* "pack" */;
    i32(frame.sp + 0x2D4) = 0x40;
    i32(frame.sp + 0x2D8) = 0;
    i32(frame.sp + 0x2DC) = 0x42EC48 /* "bet" */;
    i32(frame.sp + 0x2E4) = frame.sp + 0x80;
    i32(frame.sp + 0x2EC) = 0;
    i32(frame.sp + 0x2E0) = 3;
    i32(frame.sp + 0x2E8) = 0x20;
    i32(frame.sp + 0x2F0) = 0x42EC50 /* "pack" */;
    i32(frame.sp + 0x300) = 0;
    i32(frame.sp + 0x2F8) = i32(frame.sp + 0x3A4);
    i32(frame.sp + 0x2F4) = 3;
    i32(frame.sp + 0x2FC) = 0x20;
    i32(frame.sp + 0x304) = 0x42EC78 /* "money" */;
    i32(frame.sp + 0x30C) = frame.sp + 0xC0;
    i32(frame.sp + 0x314) = 0;
    i32(frame.sp + 0x308) = 3;
    i32(frame.sp + 0x310) = 0x20;
    i32(frame.sp + 0x318) = 0x42ED98 /* "prompt" */;
    i32(frame.sp + 0x320) = v102;
    i32(frame.sp + 0x324) = 0x100;
    i32(frame.sp + 0x328) = 0;
    i32(frame.sp + 0x31C) = 3;
    i32(frame.sp + 0x32C) = 0x42EDA0 /* "laps" */;
    i32(frame.sp + 0x330) = 3;
    i32(frame.sp + 0x338) = 0x20;
    i32(frame.sp + 0x334) = i32(frame.sp + 0x3A8);
    i32(frame.sp + 0x33C) = 0;
    uint64_t v188 = u64(0x4DDD68);
    int32_t v189 = i32(0x4DDD70);
    u64(frame.sp + 0x340) = u64(0x4DDD60);
    u64(frame.sp + 0x348) = v188;
    i32(frame.sp + 0x350) = v189;
    call(f_003A5FD0, 0x3857D0, frame.sp + 0x380, 0, 0x14);
    i32(frame.sp + 0x384) = frame.sp + 0x250;
    i32(frame.sp + 0x380) = 0x42EDA8 /* "hc_conf.lyt" */;
    u64(frame.sp + 0x360) = u64(frame.sp + 0x380);
    u64(frame.sp + 0x368) = u64(frame.sp + 0x388);
    i32(frame.sp + 0x370) = i32(frame.sp + 0x390);
    if ((uint32_t)(call(f_00270C10, 0x38581C, frame.sp + 0x360, -999, -999, 3) - 4) >= (uint32_t)2) {
        call(f_002754E8, 0x385850, frame.sp + 0x200, 2);
        v218 = 0;
    } else {
        call(f_002E60F8, 0x385834, i32(v20));
        call(f_002754E8, 0x385840, frame.sp + 0x200, 2);
        v218 = 2;
    }
    return ret(v218);
}
DECOMP_PORT(003853D8, 0)

// HomeChallengeShowRival
static void decomp_00385888(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v46;
    int32_t v105;
    int32_t v123;
    if (self != -1) {
        v46 = i32(0x4DDD80);
        if (self != v46) {
            i32(0x4DDD80) = self;
            int32_t v57 = call(f_002E6348, 0x385948, i32(self * 4 + 0x3E65E8));
            int32_t v62 = call(f_0012A560, 0x385954, i32(v57 + 4));
            call(f_003A778C, 0x385964, 0x4DDD84, v57 + 0xC);
            call(f_002E2850, 0x385970, i32(v57 + 8), 0x4DDDA4);
            call(f_003A7068, 0x385988, 0x4DDDC4, 0x42EDC0, i32(v57 + 0x30) - 2);
            int32_t v86 = call(f_002E5128, 0x385994, v62 + 8, frame.sp);
            int32_t v89 = i32(frame.sp);
            if (v86 == 0) {
                u64(0x4DDDE4) = u64(0x42EDD0 /* "Unranked" */);
                i8(0x4DDDEC) = i8(0x42EDD8);
                v105 = i32(v57);
            } else {
                int32_t v95 = call(f_002E2A70, 0x3859B4, v89 + 1);
                call(f_003A7068, 0x3859C8, 0x4DDDE4, 0x42EDC8 /* "%d%s" */, v89 + 1, v95);
                v105 = i32(v57);
            }
            call(f_002E0CE0, 0x385A04, v105, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
            int32_t v119 = i32(frame.sp + 0xC);
            if (v119 != 1) {
                v123 = 0x42ECF0;
            } else {
                v123 = 0x42EB80;
            }
            call(f_003A7068, 0x385A3C, 0x4DDE04, 0x42EDE0 /* "%d time%s" */, v119, v123);
            int32_t v131 = call(f_0012A508, 0x385A48, i32(v62 + 0x4C));
            call(f_003A778C, 0x385A58, 0x4DDE24, v131 + 8);
            int32_t v141 = call(f_0010AFA0, 0x385A60, i32(v57 + 0x3C));
            v46 = call(f_003A778C, 0x385A6C, 0x4DDE44, v141);
        }
    } else {
        i32(0x4DDD80) = 0;
        call(f_003A778C, 0x3858CC, 0x4DDD84, 0x42EDB8);
        call(f_003A778C, 0x3858D8, 0x4DDDA4, 0x42EDB8);
        call(f_003A778C, 0x3858E4, 0x4DDDC4, 0x42EDB8);
        call(f_003A778C, 0x3858F0, 0x4DDDE4, 0x42EDB8);
        call(f_003A778C, 0x3858FC, 0x4DDE04, 0x42EDB8);
        call(f_003A778C, 0x385908, 0x4DDE24, 0x42EDB8);
        v46 = call(f_003A778C, 0x385914, 0x4DDE44, 0x42EDB8);
    }
    return ret(v46);
}
DECOMP_PORT(00385888, 0)

// HomeChallengeFirstOpen
static void decomp_00385A90(void) {
    Frame frame(0x60);
    int32_t v9;
    int32_t v11;
    int32_t v13;
    int32_t v15;
    int32_t v25;
    v9 = -1;
    v11 = 0;
    v13 = i32(0x3E65F8);
    for (;;) {
        v15 = v11 * 4;
        if (v11 >= v13) {
            v25 = v11 + 1;
            call(f_00271420, 0x385B18, v25);
        } else {
            call(f_002E6348, 0x385AE0, i32(v15 + 0x3E65E8));
            v25 = v11 + 1;
            if (call(f_002E0CA0, 0x385AE8, i32(v15 + 0x3E65E8)) != 0) {
                call(f_00271500, 0x385AF8, v25);
                v11 = v25;
                goto L385B1C;
            }
            v9 = ~v9 == 0 ? v11 : v9;
        }
        v11 = v25;
L385B1C:
        v13 = i32(0x3E65F8);
        if (v11 >= 4) {
            if (v9 != -1) call(f_00271808, 0x385B3C, v9);
            i32(0x4DDD80) = -1;
            return tail(frame, f_00385888, v9);
        }
    }
}
DECOMP_PORT(00385A90, 0)

// HomeChallengeCheckMoney
static void decomp_00385B68(void) {
    Frame frame(0x20);
    int32_t v11 = call(f_002E6348, 0x385B94, i32(i32(0x3E65E4) * 4 + 0x3E65E8));
    int32_t v15 = call(f_002E1D98, 0x385B9C);
    int32_t v19 = v15 < i32(v11 + 8);
    if (v19 == 0) return ret(v19);
    call(f_00271500, 0x385BB4, 1);
    return tail(frame, f_00271808, 1);
}
DECOMP_PORT(00385B68, 0)

// HomeChallengesStaticInit2
static void decomp_00385BD8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x385BEC, 0x4DDD78);
    i32(0x4DDD60) = 0;
    i32(0x4DDD64) = 0x7B;
    i32(0x4DDD70) = 0;
    i32(0x4DDD68) = 0;
    i32(0x4DDD6C) = 0;
    return ret(0x4DDD60);
}
DECOMP_PORT(00385BD8, 0)

// HomeChallengeStep
static void decomp_00385C18(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00271878, 0x385C28);
    call(f_00385888, 0x385C30, v3);
    return ret(0);
}
DECOMP_PORT(00385C18, 0)

// TULockerDisplay
static void decomp_00385C40(void) {
    Frame frame(0x230);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v19;
    int32_t v22;
    int32_t v23;
    int32_t v25;
    uint64_t v27;
    uint64_t v28;
    uint64_t v29;
    int32_t v31;
    int32_t v34;
    int32_t v36;
    uint64_t v38;
    uint64_t v39;
    uint64_t v40;
    int32_t v42;
    int32_t v43;
    int32_t v44;
    int32_t v52;
    if ((uint32_t)self < (uint32_t)5) {
        if (self == 1) {
            v18 = 0x42EE48 /* "gate1" */;
        } else {
            if (self == 2) {
                v18 = 0x42EE60 /* "gate2" */;
            } else {
                if (self == 3) {
                    v34 = 0x42EE70 /* "Troy only arranges races for drivers he knows.  If you had m" */;
                    v23 = 0x42EE68 /* "hcmain" */;
                    v36 = frame.sp;
                    for (;;) {
                        v38 = u64(v34 + 8);
                        v39 = u64(v34 + 0x10);
                        v40 = u64(v34 + 0x18);
                        u64(v36) = u64(v34);
                        u64(v36 + 8) = v38;
                        u64(v36 + 0x10) = v39;
                        u64(v36 + 0x18) = v40;
                        v34 += 0x20;
                        v36 += 0x20;
                        if (v34 == 0x42EED0 /* " let you race." */) {
                            v42 = i32(v34 + 8);
                            v43 = i16(v34 + 0xC);
                            v44 = i8(v34 + 0xE);
                            u64(v36) = u64(v34);
                            i32(v36 + 8) = v42;
                            i16(v36 + 0xC) = v43;
                            i8(v36 + 0xE) = v44;
                            goto L385DB8;
                        }
                    }
                } else {
                    if (self != 4) {
                        v18 = 0x42EE30 /* "buypart" */;
                        v19 = 0x42EE38 /* "Upgrades" */;
                        goto L385CB4;
                    }
                    v22 = 0x42EEF0 /* "Now that you are the best, there are no more eves for you to" */;
                    v23 = 0x42EEE0 /* "hiwayback" */;
                    v25 = frame.sp;
                    for (;;) {
                        v27 = u64(v22 + 8);
                        v28 = u64(v22 + 0x10);
                        v29 = u64(v22 + 0x18);
                        u64(v25) = u64(v22);
                        u64(v25 + 8) = v27;
                        u64(v25 + 0x10) = v28;
                        u64(v25 + 0x18) = v29;
                        v22 += 0x20;
                        v25 += 0x20;
                        if (v22 == 0x42EF30) {
                            v31 = i8(v22 + 2);
                            i16(v25) = i16(v22);
                            i8(v25 + 2) = v31;
                            goto L385DB8;
                        }
                    }
                }
            }
        }
        v19 = 0x42EE50 /* "Time Challenges" */;
L385CB4:
        call(f_003A7068, 0x385CBC, frame.sp, 0x42EDF8 /* "%s are not available until you are a respected driver." */, v19);
        v52 = v18;
        return ret(call(f_00385DD8, 0x385DC4, v52, frame.sp));
    }
    v23 = 0x42EF38 /* "locker_bug" */;
    call(f_003A778C, 0x385DA8, frame.sp, 0x42EF38 /* "locker_bug" */);
    call(f_00331DF0, 0x385DB8, 0x42EF48 /* "TULockerDisplay: unhandled area %d" */, self);
L385DB8:
    v52 = v23;
    return ret(call(f_00385DD8, 0x385DC4, v52, frame.sp));
}
DECOMP_PORT(00385C40, kDiffNoResult)

// LockedPlaceScreen
static void decomp_00385DD8(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_001D2DC8, 0x385DF8, self, 1);
    i32(frame.sp + 0xE0) = 0x42EF88 /* "Closed" */;
    call(f_00275420, 0x385E18, frame.sp, frame.sp + 0xE0, 1, 0);
    i32(frame.sp + 0x54) = 0xF;
    i32(frame.sp + 0x5C) = 0;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x58) = frame.sp;
    i32(frame.sp + 0x68) = 3;
    i32(frame.sp + 0x6C) = b;
    i32(frame.sp + 0x70) = 4;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x84) = -2;
    i32(frame.sp + 0x64) = 0x42EF98 /* "text_box" */;
    i32(frame.sp + 0x78) = 0x42EFA8 /* "drive" */;
    i32(frame.sp + 0x50) = 0x42EF90 /* "tablist" */;
    i32(frame.sp + 0x7C) = 0;
    i32(frame.sp + 0x80) = 0;
    uint64_t v41 = u64(0x4DDE70);
    int32_t v42 = i32(0x4DDE78);
    u64(frame.sp + 0x8C) = u64(0x4DDE68);
    u64(frame.sp + 0x94) = v41;
    i32(frame.sp + 0x9C) = v42;
    call(f_003A5FD0, 0x385ECC, frame.sp + 0xC0, 0, 0x14);
    i32(frame.sp + 0xC4) = frame.sp + 0x50;
    i32(frame.sp + 0xC0) = 0x42EFB0 /* "locker.lyt" */;
    u64(frame.sp + 0xA0) = u64(frame.sp + 0xC0);
    u64(frame.sp + 0xA8) = u64(frame.sp + 0xC8);
    i32(frame.sp + 0xB0) = i32(frame.sp + 0xD0);
    call(f_00270C10, 0x385F18, frame.sp + 0xA0, -999, -999, 3);
    return ret(call(f_002754E8, 0x385F24, frame.sp, 2));
}
DECOMP_PORT(00385DD8, kDiffNoResult)

// HomeChallengesStaticInit3
static void decomp_00385F40(void) {
    Frame frame(0x10);
    call(f_00119290, 0x385F54, 0x4DDE80);
    i32(0x4DDE68) = 0;
    i32(0x4DDE6C) = 0x7B;
    i32(0x4DDE78) = 0;
    i32(0x4DDE70) = 0;
    i32(0x4DDE74) = 0;
    return ret(0x4DDE68);
}
DECOMP_PORT(00385F40, 0)
