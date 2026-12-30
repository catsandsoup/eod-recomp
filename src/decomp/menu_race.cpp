// Settings of a race: laps, opponents, damage, driving aids.
// Files: opdrive.lyt, imgtest.lyt, aids.lyt.
// Names it looks up (settings, widgets, parts): opponent_strength, custom_strength, damage_mode, breakdown_mode, rules, race_type, ghost_type,
// wear_factor, auto_drive, Yes, auto_shifting, arc_stability_help, arcade_braking_help, hardcore_mode, draft_meter, force_feedback, vibration,
// stability_help, braking_help, pure_mode, circle_list, advanced, change_name, controller, name, player, instr, instr2.
// State: 0x3D7BB4, 0x3D7BAC, 0x4A8328, 0x4A8310, 0x4A8318, 0x4A8308, 0x4A82E4, 0x4A82D8, 0x4A82E0, 0x4A82F0.
// Called by: menu_players, menu_main.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/page.h"

extern "C" {
void f_0010A2F8(void), f_001111E8(void), f_00119290(void), f_001192E0(void), f_00119428(void), f_00119488(void), f_0012DC30(void);
void f_001376A8(void), f_00137750(void), f_001377C0(void), f_00137838(void), f_001378A8(void), f_0013D3C8(void), f_0013D448(void);
void f_0013D4B0(void), f_00183C28(void), f_00183FB0(void), f_00184098(void), f_00270C10(void), f_00271420(void), f_00271490(void);
void f_00271500(void), f_00271570(void), f_00271878(void), f_00273790(void), f_00273890(void), f_00273988(void), f_00273D80(void);
void f_0028D640(void), f_0028D6E8(void), f_002A9890(void), f_002A9928(void), f_002AABD8(void), f_002B6938(void), f_002B9958(void);
void f_002BA0E8(void), f_002BC590(void), f_002BDA50(void), f_002BE4B8(void), f_002BE740(void), f_002BE748(void), f_002BEA28(void);
void f_002DE250(void), f_00331DF0(void), f_00335288(void), f_0033C2C8(void), f_0033C2E8(void), f_003A5FD0(void), f_003A7068(void);
void f_003A7648(void), f_003A778C(void);
}

using namespace decomp_lang;

// RulesToSettings
static void decomp_002BD470(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_001377C0, 0x2BD494, 5, 0x418B80 /* "opponent_strength" */, i32(self + 0x28));
    call(f_001377C0, 0x2BD4A8, 5, 0x4189F0 /* "custom_strength" */, i32(self + 0x2C));
    call(f_001377C0, 0x2BD4BC, 5, 0x418A60 /* "damage_mode" */, i32(self + 4));
    call(f_001377C0, 0x2BD4D0, 5, 0x418B98 /* "breakdown_mode" */, i32(self + 8));
    call(f_001377C0, 0x2BD4E4, 5, 0x418BA8 /* "rules" */, i32(self + 0x10));
    call(f_001377C0, 0x2BD4F8, 5, 0x418BB0 /* "race_type" */, i32(self + 0x1C));
    call(f_001377C0, 0x2BD50C, 5, 0x418A10 /* "ghost_type" */, i32(self + 0x24));
    call(f_001378A8, 0x2BD520, 5, 0x418A50 /* "wear_factor" */, Num(f32(self + 0x30)));
    return tail(frame, f_001376A8, 5, 0x418BC0 /* "auto_drive" */, i32(self + 0x34));
}
DECOMP_PORT(002BD470, kDiffNoResult)

// MenuRaceStaticInit
static void decomp_002BD540(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2BD554, 0x4A82F8);
    i32(0x4A82E4) = 0x7B;
    i32(0x4A82D8) = 0x7F000000;
    i32(0x4A82E0) = 0;
    i32(0x4A82F0) = 0;
    i32(0x4A82E8) = 0;
    i32(0x4A82EC) = 0;
    return ret(0x4A82E0);
}
DECOMP_PORT(002BD540, 0)

// RulesMenuInOptions
static void decomp_002BD590(void) {
    return ret(i32(0x3D7BAC) == 0);
}
DECOMP_PORT(002BD590, 0)

// RulesMenuEveryFrame
static void decomp_002BD5A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v37;
    int32_t v7 = call(f_00271878, 0x2BD5B8);
    if (v7 != 7) {
        call(f_00271420, 0x2BD5E0, 0xA);
    } else {
        call(f_00271490, 0x2BD5D0, 0xA);
    }
    if (v7 != 8) {
        call(f_00271420, 0x2BD604, 0xB);
    } else {
        call(f_00271490, 0x2BD5F4, 0xB);
    }
    int32_t v29 = call(f_002B9958, 0x2BD60C);
    if (v29 == 0) {
        v37 = 0;
    } else {
        v37 = call_at(i32(i32(v29) + 0xC), 0x2BD624, v29, self);
    }
    return ret(v37);
}
DECOMP_PORT(002BD5A0, 0)

// MenuDoRulesInRace
static void decomp_002BD648(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(0x3D7BAC) = 1;
    i32(frame.sp) = 0;
    int32_t v11 = call(f_002BC590, 0x2BD678, 0, self, frame.sp, 3);
    i32(0x3D7BAC) = 0;
    return ret(v11);
}
DECOMP_PORT(002BD648, 0)

// MenuDoRules
static void decomp_002BD690(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp) = 0;
    return ret(call(f_002BC590, 0x2BD6A8, self, b, frame.sp, c != 0));
}
DECOMP_PORT(002BD690, 0)

// StrengthPageChanged
static void decomp_002BD6B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    if (b != 0) {
        v8 = 1;
        if (b == 1) {
            if (i32(0x4A8300) != 5) return tail(frame, f_00271420, 2);
            return tail(frame, f_00271490, 2);
        }
    } else {
        v8 = (uint32_t)i32(self + 0x24) < (uint32_t)2;
        if (v8 != 0) {
            v8 = call(f_0010A2F8, 0x2BD6F4, i32(i32(self + 0x1C)) + 0x1F, i32(i32(self + 0x18) + 0x40));
            i32(i32(self + 0x18) + 0x20) = v8;
        }
    }
    return ret(v8);
}
DECOMP_PORT(002BD6B8, 0)

// StrengthPageWatch
static void decomp_002BD750(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0028D640, 0x2BD770, self, 0, i32(self + 0x1C), 4);
    return tail(frame, f_0028D640, self, 1, i32(self + 0x18) + 0x28, 4);
}
DECOMP_PORT(002BD750, 0)

// RaceSetShowMode
static void decomp_002BD798(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v50;
    int32_t v61;
    int32_t v64;
    call_at(i32(i32(self + 0x14) + 0x18), 0x2BD7BC, self, 0, 0);
    call_at(i32(i32(self + 0x14) + 0x18), 0x2BD7D4, self, 1, 0);
    call(f_00271500, 0x2BD7DC, 0x1B);
    call(f_00271420, 0x2BD7E4, 0x1B);
    call(f_00271490, 0x2BD7EC, 7);
    call(f_00271420, 0x2BD7F4, 0x17);
    call(f_00271500, 0x2BD7FC, 0x17);
    if (call(f_0013D4B0, 0x2BD804) != 0 && call(f_0013D4B0, 0x2BD814) != 1) {
        v50 = i32(self + 0x24);
    } else {
        call(f_00271500, 0x2BD828, 7);
        call(f_00271500, 0x2BD830, 0x12);
        v50 = i32(self + 0x24);
    }
    v61 = v50 < 2;
    if (v50 != 1) {
        if (v61 == 0) {
            if (v50 == 2) {
                call(f_00271490, 0x2BD878, 4);
                call(f_00271420, 0x2BD880, 6);
                return tail(frame, f_00271420, 0x1E);
            }
            if (v50 == 3) {
                call(f_00271420, 0x2BD8D0, 4);
                call(f_00271420, 0x2BD8D8, 6);
                return tail(frame, f_00271420, 0x1E);
            }
            v64 = i32(self + 0x24);
        } else {
            if (v50 == 0) {
                call(f_00271490, 0x2BD89C, 0x17);
                call(f_00271570, 0x2BD8A4, 0x17);
                goto L2BD8A4;
            }
            v64 = i32(self + 0x24);
        }
        return tail(frame, f_00331DF0, 0x418828 /* "RaceSet: Unknown mode %d" */, v64);
    }
L2BD8A4:
    call(f_00271420, 0x2BD8AC, 4);
    call(f_00271490, 0x2BD8B4, 6);
    return tail(frame, f_00271420, 0x1E);
}
DECOMP_PORT(002BD798, 0)

// MenuRaceChoiceDestroy
static void decomp_002BD908(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002BD908, 0)

// MenuRaceUnusedZero1
static void decomp_002BD910(void) {
    return ret(0);
}
DECOMP_PORT(002BD910, 0)

// MenuRaceUnusedZero2
static void decomp_002BD918(void) {
    return ret(0);
}
DECOMP_PORT(002BD918, 0)

// MenuRaceUnusedZero3
static void decomp_002BD920(void) {
    return ret(0);
}
DECOMP_PORT(002BD920, 0)

// MenuRaceUnusedNothing1
static void decomp_002BD928(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD928, 0)

// MenuRaceUnusedNothing2
static void decomp_002BD930(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD930, 0)

// MenuRaceUnusedNothing3
static void decomp_002BD938(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD938, 0)

// MenuRaceUnusedNothing4
static void decomp_002BD940(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD940, 0)

// MenuRaceUnusedNothing5
static void decomp_002BD948(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD948, 0)

// MenuRaceUnusedNothing6
static void decomp_002BD950(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD950, 0)

// MenuRaceUnusedNothing7
static void decomp_002BD958(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD958, 0)

// MenuRaceUnusedNothing8
static void decomp_002BD960(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD960, 0)

// MenuRaceUnusedNothing9
static void decomp_002BD968(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD968, 0)

// MenuRaceUnusedNothing10
static void decomp_002BD970(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD970, 0)

// MenuRaceUnusedNothing11
static void decomp_002BD978(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD978, 0)

// MenuRaceUnusedNothing12
static void decomp_002BD980(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD980, 0)

// MenuRaceUnusedNothing13
static void decomp_002BD988(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD988, 0)

// MenuRaceUnusedNothing14
static void decomp_002BD990(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD990, 0)

// PageDestroy10
static void decomp_002BD998(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002BD998, 0)

// MenuRaceUnusedRedraw1
static void decomp_002BD9C0(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002BD9C0, 0)

// MenuRaceUnusedNothing15
static void decomp_002BD9C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD9C8, 0)

// MenuRaceUnusedNothing16
static void decomp_002BD9D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BD9D0, 0)

// AidsMenuEveryFrame
static void decomp_002BD9D8(void) {
    Frame frame(0x10);
    if (i32(0x3D7BB4) == 0) {
        call(f_00271500, 0x2BDA24, 0x14);
        call(f_00271420, 0x2BDA2C, 0x14);
        int32_t v35 = call(f_002DE250, 0x2BDA34);
        if (v35 != 0) return ret(v35);
        return tail(frame, f_00271420, 0x1F);
    }
    call(f_00271500, 0x2BD9F4, 0xA);
    call(f_00271420, 0x2BD9FC, 0xA);
    call(f_00271500, 0x2BDA04, 0x16);
    call(f_00271420, 0x2BDA0C, 0x16);
    return tail(frame, f_00271420, 0x17);
}
DECOMP_PORT(002BD9D8, 0)

// MenuDoAids
static void decomp_002BDA50(void) {
    Frame frame(0xB20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v521;
    int32_t v17;
    int32_t v535;
    int32_t v549;
    int32_t v563;
    int32_t v577;
    int32_t v591;
    int32_t v611;
    int32_t v127;
    int32_t v129;
    int32_t v131;
    int32_t v133;
    int32_t v147;
    int32_t v161;
    int32_t v176;
    int32_t v191;
    int32_t v205;
    int32_t v220;
    int32_t v260;
    uint64_t v339;
    int32_t v340;
    int32_t v355;
    int32_t v356;
    int32_t v357;
    int32_t v359;
    int32_t v360;
    int32_t v362;
    int32_t v363;
    int32_t v366;
    int32_t v367;
    int32_t v371;
    int32_t v374;
    int32_t v381;
    int32_t v388;
    int32_t v390;
    int32_t v391;
    int32_t v392;
    int32_t v396;
    int32_t v402;
    int32_t v418;
    int32_t v421;
    int32_t v424;
    uint64_t v441;
    int32_t v442;
    int32_t v457;
    int32_t v469;
    int32_t v473;
    int32_t v476;
    int32_t v511;
    i32(frame.sp + 0x9E8) = self;
    i32(frame.sp + 0x9EC) = c;
    i32(0x4A8328) = b;
    v17 = call(f_0013D3C8, 0x2BDA94, self);
    i32(frame.sp + 0x9F0) = v17;
    call(f_00335288, 0x2BDAA8, v17);
    call(f_00273D80, 0x2BDAC4, frame.sp, 0x418D18 /* "Hardcore Mode Off" */, 0x418D30 /* "Hardcore Mode On" */, 0);
    call(f_00273D80, 0x2BDAE0, frame.sp + 0x100, 0x418D48, 0x418D50 /* "Yes" */, 0);
    i32(frame.sp + 0x9F4) = frame.sp + 0x200;
    call(f_00273D80, 0x2BDB08, frame.sp + 0x200, 0x418D58 /* "Manual Transmission" */, 0x418D70 /* "Automatic Transmission" */, 0, 0x420000 /* "Allocated:" */);
    i32(frame.sp + 0x9F8) = frame.sp + 0x300;
    call(f_00273D80, 0x2BDB2C, frame.sp + 0x300, 0x418D88 /* "Stability Help Off" */, 0x418DA0 /* "Stability Help On" */, 0, kKeep, frame.sp + 0x300);
    i32(frame.sp + 0x9FC) = frame.sp + 0x400;
    call(f_00273D80, 0x2BDB50, frame.sp + 0x400, 0x418DB8 /* "Braking Help Off" */, 0x418DD0 /* "Braking Help On" */, 0);
    i32(frame.sp + 0xA00) = frame.sp + 0x500;
    call(f_00273D80, 0x2BDB74, frame.sp + 0x500, 0x418DE0 /* "Draft Meter Disabled" */, 0x418DF8 /* "Draft Meter Enabled" */, 0);
    i32(frame.sp + 0xA04) = frame.sp + 0x600;
    call(f_00273D80, 0x2BDB94, frame.sp + 0x600, 0x418E40 /* "Vibration Disabled" */, 0x418E58 /* "Vibration Enabled" */, 0);
    call(f_00184098, 0x2BDB9C);
    v127 = call(f_00183C28, 0x2BDBA4, i32(frame.sp + 0x9E8));
    v129 = i32(v127);
    i32(frame.sp + 0x9E4) = 1;
    v131 = i32(v129 + 0x60);
    i32(frame.sp + 0x9D0) = 1;
    i32(frame.sp + 0x9D4) = 1;
    i32(frame.sp + 0x9D8) = 0;
    i32(frame.sp + 0x9DC) = 0;
    i32(frame.sp + 0x9E0) = 1;
    v133 = call_at(v131, 0x2BDBD4, v127, v129);
    i32(frame.sp + 0xA08) = frame.sp + 0x9D0;
    call(f_00137838, 0x2BDBEC, v133, 0x418C98 /* "auto_shifting" */, i32(frame.sp + 0xA08));
    v147 = call_at(i32(i32(v127) + 0x60), 0x2BDBFC, v127);
    i32(frame.sp + 0xA0C) = frame.sp + 0x9D4;
    call(f_00137838, 0x2BDC14, v147, 0x418CA8 /* "arc_stability_help" */, frame.sp + 0x9D4);
    v161 = call_at(i32(i32(v127) + 0x60), 0x2BDC24, v127);
    i32(frame.sp + 0xA10) = frame.sp + 0x9D8;
    call(f_00137838, 0x2BDC40, v161, 0x418CC0 /* "arcade_braking_help" */, frame.sp + 0x9D8);
    v176 = call_at(i32(i32(v127) + 0x60), 0x2BDC50, v127);
    i32(frame.sp + 0xA14) = frame.sp + 0x9DC;
    call(f_00137838, 0x2BDC6C, v176, 0x418CD8 /* "hardcore_mode" */, frame.sp + 0x9DC);
    v191 = call_at(i32(i32(v127) + 0x60), 0x2BDC7C, v127);
    i32(frame.sp + 0xA18) = frame.sp + 0x9E0;
    call(f_00137838, 0x2BDC94, v191, 0x418CE8 /* "draft_meter" */, frame.sp + 0x9E0);
    v205 = call_at(i32(i32(v127) + 0x64), 0x2BDCA4, v127);
    i32(frame.sp + 0xA1C) = frame.sp + 0x9E4;
    call(f_00137838, 0x2BDCC0, v205, 0x418E70 /* "force_feedback" */, frame.sp + 0x9E4);
    i32(frame.sp + 0xA20) = frame.sp + 0x700;
    v220 = call(f_00119428, 0x2BDCD8, i32(frame.sp + 0x9E8));
    call(f_003A7068, 0x2BDCE8, i32(frame.sp + 0xA20), 0x418E80 /* "Choose Driving Aids for %s" */, v220);
    i32(frame.sp + 0xA70) = frame.sp + 0x828;
    i32(frame.sp + 0xA24) = frame.sp + 0x83C;
    i32(frame.sp + 0xA28) = frame.sp + 0x850;
    i32(frame.sp + 0xA2C) = frame.sp + 0x864;
    i32(frame.sp + 0xA50) = frame.sp + 0x7B0;
    i32(frame.sp + 0xA60) = frame.sp + 0x7F0;
    i32(frame.sp + 0xA40) = frame.sp + 0x780;
    i32(frame.sp + 0xA6C) = frame.sp + 0x814;
    i32(frame.sp + 0xA4C) = frame.sp + 0x8C8;
    i32(frame.sp + 0xA54) = frame.sp + 0x8DC;
    i32(frame.sp + 0xA58) = frame.sp + 0x8F0;
    i32(frame.sp + 0xA5C) = frame.sp + 0x904;
    i32(frame.sp + 0xA34) = frame.sp + 0x878;
    i32(frame.sp + 0xA38) = frame.sp + 0x88C;
    i32(frame.sp + 0xA44) = frame.sp + 0x8A0;
    i32(frame.sp + 0xA48) = frame.sp + 0x8B4;
    i32(frame.sp + 0xA64) = frame.sp + 0x918;
    i32(frame.sp + 0xA68) = frame.sp + 0x92C;
    i32(frame.sp + 0xA30) = frame.sp + 0x990;
    i32(frame.sp + 0xA3C) = frame.sp + 0x9B0;
    i32(frame.sp + 0x794) = 0x418FC0;
    i32(frame.sp + 0x790) = 0;
    i32(frame.sp + 0x798) = i32(frame.sp + 0xA14);
    i32(frame.sp + 0x79C) = i32(frame.sp + 0xA0C);
    i32(frame.sp + 0x7A0) = i32(frame.sp + 0xA10);
    for (;;) {
        v260 = call(f_00119428, 0x2BDDD0, i32(frame.sp + 0x9E8));
        call(f_003A778C, 0x2BDDDC, i32(frame.sp + 0xA50), v260);
        call(f_00273790, 0x2BDDEC, frame.sp + 0x7D0, 0xA, 0x20);
        call(f_00273988, 0x2BDDFC, frame.sp + 0x7D0, 0x418ED0 /* "DRIVING AIDS" */, 0);
        call(f_00273988, 0x2BDE0C, frame.sp + 0x7D0, 0x418ED0 /* "DRIVING AIDS" */, 0);
        call(f_00273988, 0x2BDE1C, frame.sp + 0x7D0, 0x418ED0 /* "DRIVING AIDS" */, 0);
        call(f_00273988, 0x2BDE2C, frame.sp + 0x7D0, 0x418ED0 /* "DRIVING AIDS" */, 0);
        call(f_00273988, 0x2BDE3C, frame.sp + 0x7D0, 0x418ED0 /* "DRIVING AIDS" */, 0);
        call(f_00273988, 0x2BDE4C, frame.sp + 0x7D0, 0x418ED0 /* "DRIVING AIDS" */, 0);
        call(f_00273988, 0x2BDE5C, frame.sp + 0x7D0, 0x418ED0 /* "DRIVING AIDS" */, 0);
        call(f_00273988, 0x2BDE6C, frame.sp + 0x7D0, 0x418ED0 /* "DRIVING AIDS" */, 0);
        call(f_00273988, 0x2BDE7C, frame.sp + 0x7D0, 0x418ED0 /* "DRIVING AIDS" */, 0);
        call(f_00273988, 0x2BDE8C, frame.sp + 0x7D0, 0x418ED0 /* "DRIVING AIDS" */, 0);
        v339 = u64(0x418F08);
        u64(frame.sp + 0x7F0) = u64(0x418F00);
        u64(frame.sp + 0x7F8) = v339;
        v340 = 0x418EE0 /* "Cup and Truck Leagues only" */;
        if (call(f_0033C2E8, 0x2BDEC4, i32(frame.sp + 0xA60)) != 0) v340 = call(f_001192E0, 0x2BDED4);
        i32(frame.sp + 0x80C) = 0;
        i32(frame.sp + 0x804) = 5;
        i32(frame.sp + 0x810) = 0;
        i32(frame.sp + 0x808) = i32(frame.sp + 0xA40);
        v355 = i32(frame.sp + 0xA6C);
        i32(v355 + 4) = 7;
        v356 = i32(frame.sp + 0xA3C);
        v357 = i32(frame.sp + 0xA04);
        i32(v355 + 0x10) = 0;
        i32(v355 + 0xC) = v357;
        i32(v355 + 8) = i32(frame.sp + 0xA1C);
        v359 = i32(frame.sp + 0xA70);
        i32(v359 + 4) = 7;
        v360 = i32(frame.sp + 0x9F4);
        i32(v359 + 0x10) = 0;
        i32(v359 + 0xC) = v360;
        i32(v359 + 8) = i32(frame.sp + 0xA08);
        v362 = i32(frame.sp + 0xA24);
        i32(v362 + 4) = 7;
        v363 = i32(frame.sp + 0x9F8);
        i32(v362 + 0x10) = 0;
        i32(v362 + 0xC) = v363;
        i32(v362 + 8) = i32(frame.sp + 0xA0C);
        v366 = i32(frame.sp + 0xA28);
        i32(v366 + 4) = 7;
        v367 = i32(frame.sp + 0x9FC);
        i32(v366 + 0x10) = 0;
        i32(v366 + 0xC) = v367;
        i32(v366 + 8) = i32(frame.sp + 0xA10);
        v371 = i32(frame.sp + 0xA2C);
        i32(v371 + 0xC) = frame.sp;
        i32(v371 + 4) = 7;
        v374 = i32(frame.sp + 0xA14);
        i32(v371 + 0x10) = 0;
        i32(v371 + 8) = v374;
        i32(frame.sp + 0x814) = 0x418F10 /* "vibration" */;
        i32(frame.sp + 0x828) = 0x418C98 /* "auto_shifting" */;
        i32(frame.sp + 0x83C) = 0x418F20 /* "stability_help" */;
        i32(frame.sp + 0x850) = 0x418F30 /* "braking_help" */;
        v381 = i32(frame.sp + 0xA34);
        i32(frame.sp + 0x864) = 0x418F40 /* "pure_mode" */;
        i32(frame.sp + 0x878) = 0x418CE8 /* "draft_meter" */;
        i32(frame.sp + 0x800) = 0;
        i32(v381 + 4) = 7;
        i32(v381 + 8) = i32(frame.sp + 0xA18);
        i32(v381 + 0xC) = i32(frame.sp + 0xA00);
        i32(v381 + 0x10) = 0;
        v388 = i32(frame.sp + 0xA38);
        i32(v388 + 4) = 0xA;
        i32(v388 + 0xC) = 0;
        i32(v388 + 0x10) = 0;
        v390 = i32(frame.sp + 0xA44);
        i32(v388 + 8) = frame.sp + 0x7D0;
        i32(v390 + 4) = 0;
        i32(v390 + 0xC) = 0;
        i32(v390 + 0x10) = 0;
        v391 = i32(frame.sp + 0xA48);
        i32(v391 + 0xC) = 1;
        i32(v391 + 4) = 0;
        i32(v391 + 0x10) = 0;
        i32(v390 + 8) = 0;
        v392 = i32(frame.sp + 0xA4C);
        i32(v391 + 8) = 0;
        i32(v392 + 0xC) = 2;
        i32(v392 + 4) = 0;
        i32(v392 + 0x10) = 0;
        v396 = i32(frame.sp + 0xA54);
        i32(v392 + 8) = 0;
        i32(v396 + 0xC) = 0x80;
        i32(v396 + 4) = 3;
        i32(v396 + 0x10) = 0;
        i32(v396 + 8) = i32(frame.sp + 0xA20);
        v402 = i32(frame.sp + 0xA58);
        i32(v402 + 0xC) = 0x12;
        i32(v402 + 4) = 3;
        i32(v402 + 0x10) = 0;
        i32(frame.sp + 0x88C) = 0x418F50 /* "circle_list" */;
        i32(frame.sp + 0x8A0) = 0x418F60 /* "advanced" */;
        i32(frame.sp + 0x8B4) = 0x418F70 /* "change_name" */;
        i32(frame.sp + 0x8C8) = 0x418F80 /* "controller" */;
        i32(frame.sp + 0x8DC) = 0x418F90 /* "name" */;
        i32(frame.sp + 0x8F0) = 0x418F98 /* "player" */;
        i32(frame.sp + 0x904) = 0x418FA0 /* "instr" */;
        i32(i32(frame.sp + 0xA58) + 8) = i32(frame.sp + 0xA50);
        v418 = i32(frame.sp + 0xA5C);
        i32(v418 + 4) = 3;
        i32(v418 + 8) = 0x418EA0 /* "(Press the X button)" */;
        i32(v418 + 0xC) = 4;
        i32(v418 + 0x10) = 0;
        v421 = i32(frame.sp + 0xA64);
        i32(v421 + 8) = v340;
        i32(v421 + 4) = 3;
        i32(v421 + 0xC) = 4;
        i32(v421 + 0x10) = 0;
        v424 = i32(frame.sp + 0xA68);
        i32(v424 + 4) = 6;
        i32(v424 + 0xC) = -1;
        i32(v424 + 0x10) = 0x1B;
        i32(frame.sp + 0x944) = 6;
        i32(v424 + 8) = 0;
        i32(frame.sp + 0x94C) = -2;
        i32(frame.sp + 0x950) = 0xD;
        i32(frame.sp + 0x948) = 0x2BE5E0;
        i32(frame.sp + 0x958) = 8;
        i32(frame.sp + 0x960) = 0;
        i32(frame.sp + 0x964) = 0;
        i32(frame.sp + 0x95C) = 0x2BD9D8;
        i32(frame.sp + 0x918) = 0x418FA8 /* "instr2" */;
        i32(frame.sp + 0x92C) = 0x418C90;
        i32(frame.sp + 0x940) = 0x418C90;
        i32(frame.sp + 0x954) = 0x418C90;
        i32(frame.sp + 0x96C) = 8;
        i32(frame.sp + 0x968) = 0x418C90;
        i32(frame.sp + 0x970) = 0x29FB78;
        i32(frame.sp + 0x974) = 2;
        i32(frame.sp + 0x978) = 0;
        v441 = u64(0x4A8310);
        v442 = i32(0x4A8318);
        u64(frame.sp + 0x97C) = u64(0x4A8308);
        u64(frame.sp + 0x984) = v441;
        i32(frame.sp + 0x98C) = v442;
        call(f_003A5FD0, 0x2BE1F8, v356, 0, 0x14);
        i32(frame.sp + 0x9B4) = frame.sp + 0x800;
        i32(frame.sp + 0x9B0) = i32(frame.sp + 0x9EC);
        i32(frame.sp + 0x9B8) = 0x2BE5A0;
        u64(frame.sp + 0x990) = u64(frame.sp + 0x9B0);
        u64(frame.sp + 0x998) = u64(frame.sp + 0x9B8);
        i32(frame.sp + 0x9A0) = i32(frame.sp + 0x9C0);
        v457 = call(f_00270C10, 0x2BE24C, i32(frame.sp + 0xA30), -999, -999, 1);
        call(f_00273890, 0x2BE25C, frame.sp + 0x7D0, 2);
        if (v457 == 1) {
            call(f_002B6938, 0x2BE2E8, i32(frame.sp + 0x9E8), -1);
        } else if (v457 >= 2) {
            if (v457 == 2) {
                call(f_00183FB0, 0x2BE2F8);
                call(f_002AABD8, 0x2BE300, i32(frame.sp + 0x9F0));
                call(f_00184098, 0x2BE308);
                v127 = call(f_00183C28, 0x2BE310, i32(frame.sp + 0x9E8));
            } else if (v457 == 3) call(f_002BE4B8, 0x2BE298);
        } else {
            if (v457 != 0) {
                v469 = i32(0x3D7BB4);
                goto L2BE31C;
            }
            v473 = call(f_003A7648, 0x2BE2B0, i32(frame.sp + 0x9EC), 0x418D08 /* "opdrive.lyt" */);
            v476 = i32(frame.sp + 0x9F0);
            if (v473 != 0) {
                call(f_002A9928, 0x2BE2D4, v476);
            } else {
                call(f_002A9890, 0x2BE2C4, kKeep, v127);
            }
        }
        v469 = i32(0x3D7BB4);
L2BE31C:
        v511 = v457 + 2;
        if (v469 != 0) {
            call(f_00335288, 0x2BE32C, i32(frame.sp + 0x9F0));
            v511 = v457 + 2;
        }
        if ((uint32_t)v511 < (uint32_t)2) {
            v521 = call_at(i32(i32(v127) + 0x60), 0x2BE34C, v127);
            call(f_001377C0, 0x2BE360, v521, 0x418C98 /* "auto_shifting" */, i32(frame.sp + 0x9D0));
            v535 = call_at(i32(i32(v127) + 0x64), 0x2BE370, v127);
            call(f_001377C0, 0x2BE384, v535, 0x418E70 /* "force_feedback" */, i32(frame.sp + 0x9E4));
            v549 = call_at(i32(i32(v127) + 0x60), 0x2BE394, v127);
            call(f_001377C0, 0x2BE3A8, v549, 0x418CE8 /* "draft_meter" */, i32(frame.sp + 0x9E0));
            v563 = call_at(i32(i32(v127) + 0x60), 0x2BE3B8, v127);
            call(f_001377C0, 0x2BE3CC, v563, 0x418CA8 /* "arc_stability_help" */, i32(frame.sp + 0x9D4));
            v577 = call_at(i32(i32(v127) + 0x60), 0x2BE3DC, v127);
            call(f_001377C0, 0x2BE3F0, v577, 0x418CC0 /* "arcade_braking_help" */, i32(frame.sp + 0x9D8));
            v591 = call_at(i32(i32(v127) + 0x60), 0x2BE400, v127);
            call(f_001377C0, 0x2BE414, v591, 0x418CD8 /* "hardcore_mode" */, i32(frame.sp + 0x9DC));
            call(f_00183FB0, 0x2BE41C);
            call(f_00335288, 0x2BE424, -1);
            v611 = i32(frame.sp + 0xA40);
            i32(0x4A8328) = 0;
            call(f_002BEA28, 0x2BE440, v611, 2);
            return ret(v457 == -2);
        }
    }
}
DECOMP_PORT(002BDA50, 0)

// MenuRaceStaticInit2
static void decomp_002BE478(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2BE48C, 0x4A8320);
    i32(0x4A8308) = 0;
    i32(0x4A830C) = 0x7B;
    i32(0x4A8318) = 0;
    i32(0x4A8310) = 0;
    i32(0x4A8314) = 0;
    return ret(0x4A8308);
}
DECOMP_PORT(002BE478, 0)

// MenuDoImageTest
static void decomp_002BE4B8(void) {
    Frame frame(0x90);
    i32(frame.sp + 0x10) = 0x1B;
    i32(frame.sp + 0xC) = -1;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x18) = 6;
    i32(frame.sp + 0x24) = 0xD;
    i32(frame.sp + 0x14) = 0x418C90;
    i32(frame.sp + 0x20) = -2;
    i32(frame.sp) = 0x418C90;
    i32(frame.sp + 0x1C) = 0;
    uint64_t v16 = u64(0x4A8310);
    int32_t v17 = i32(0x4A8318);
    u64(frame.sp + 0x28) = u64(0x4A8308);
    u64(frame.sp + 0x30) = v16;
    i32(frame.sp + 0x38) = v17;
    call(f_003A5FD0, 0x2BE548, frame.sp + 0x60, 0, 0x14);
    i32(frame.sp + 0x64) = frame.sp;
    i32(frame.sp + 0x60) = 0x418FB0 /* "imgtest.lyt" */;
    u64(frame.sp + 0x40) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x48) = u64(frame.sp + 0x68);
    i32(frame.sp + 0x50) = i32(frame.sp + 0x70);
    return ret(call(f_00270C10, 0x2BE594, frame.sp + 0x40, -999, -999, 1));
}
DECOMP_PORT(002BE4B8, kDiffNoResult)

// AidsMenuCheckReady
static void decomp_002BE5A0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v5 = i32(0x4A8328);
    if (v5 == 0) {
        v10 = 0;
    } else {
        v10 = call_at(i32(i32(v5) + 0xC), 0x2BE5C8, v5, self);
    }
    return ret(v10);
}
DECOMP_PORT(002BE5A0, 0)

// AidsMenuInRace
static void decomp_002BE5E0(void) {
    return ret(i32(0x3D7BB4) != 0);
}
DECOMP_PORT(002BE5E0, 0)

// MenuDoAidsInRace
static void decomp_002BE5F0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3D7BB4) = 1;
    i32(frame.sp) = 0x419020;
    int32_t v14 = call(f_002BDA50, 0x2BE628, self, b == 0 ? frame.sp : b, 0x418CF8 /* "aids.lyt" */);
    i32(0x3D7BB4) = 0;
    call(f_002BE740, 0x2BE63C, frame.sp, 2);
    return ret(v14);
}
DECOMP_PORT(002BE5F0, 0)

// MenuDoAidsInOptions
static void decomp_002BE658(void) {
    Frame frame(0x30);
    i32(frame.sp) = 0x419030;
    int32_t v6 = call(f_0033C2C8, 0x2BE674);
    int32_t v10 = call(f_00119488, 0x2BE67C);
    call(f_0013D448, 0x2BE688, v6, v10);
    int32_t v18 = call(f_00119488, 0x2BE690);
    int32_t v25 = call(f_002BDA50, 0x2BE6A4, v18, frame.sp, 0x418D08 /* "opdrive.lyt" */);
    call(f_002BE748, 0x2BE6B4, frame.sp, 2);
    return ret(v25);
}
DECOMP_PORT(002BE658, 0)

// MenuDoAidsForPlayer
static void decomp_002BE6C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = 0x419020;
    int32_t v12 = call(f_0033C2C8, 0x2BE6F4);
    call(f_0013D448, 0x2BE700, v12, self);
    int32_t v24 = call(f_002BDA50, 0x2BE714, self, b != 0 ? b : frame.sp, 0x418CF8 /* "aids.lyt" */);
    call(f_002BE740, 0x2BE724, frame.sp, 2);
    return ret(v24);
}
DECOMP_PORT(002BE6C8, kDiffNoResult)

// ReadyCheckDestroyJump1
static void decomp_002BE740(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002BA0E8, self, b);
}
DECOMP_PORT(002BE740, 0)

// ReadyCheckDestroyJump2
static void decomp_002BE748(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002BA0E8, self, b);
}
DECOMP_PORT(002BE748, 0)

// AidsFromSettings
static void decomp_002BE750(void) {
    Frame frame(0xC0);
    int32_t v132;
    int32_t v22 = 1;
    i32(frame.sp) = 1;
    i32(frame.sp + 4) = 1;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x10) = 1;
    call(f_00137750, 0x2BE7C0, 0xD, 0x418C98 /* "auto_shifting" */, frame.sp);
    call(f_00137750, 0x2BE7D4, 0xD, 0x418CA8 /* "arc_stability_help" */, frame.sp + 4);
    call(f_00137750, 0x2BE7E8, 0xD, 0x418CC0 /* "arcade_braking_help" */, frame.sp + 8);
    call(f_00137750, 0x2BE7FC, 0xD, 0x418CD8 /* "hardcore_mode" */, frame.sp + 0xC);
    call(f_00137750, 0x2BE80C, 0xD, 0x418CE8 /* "draft_meter" */, frame.sp + 0x10);
    for (;;) {
        int32_t v57 = 3 >= v22 ? v22 + 0xD : 0x11;
        i32(frame.sp) = 1;
        i32(frame.sp + 4) = 1;
        i32(frame.sp + 8) = 0;
        i32(frame.sp + 0xC) = 0;
        i32(frame.sp + 0x10) = 1;
        call(f_00137750, 0x2BE848, v57, 0x418C98 /* "auto_shifting" */, frame.sp);
        call(f_00137750, 0x2BE860, v57, 0x418CA8 /* "arc_stability_help" */, frame.sp + 4);
        call(f_00137750, 0x2BE874, v57, 0x418CC0 /* "arcade_braking_help" */, frame.sp + 8);
        call(f_00137750, 0x2BE888, v57, 0x418CD8 /* "hardcore_mode" */, frame.sp + 0xC);
        call(f_00137750, 0x2BE898, v57, 0x418CE8 /* "draft_meter" */, frame.sp + 0x10);
        int32_t v97 = 3 >= v22 + 1 ? v22 + 0xE : 0x11;
        i32(frame.sp) = 1;
        i32(frame.sp + 4) = 1;
        i32(frame.sp + 8) = 0;
        i32(frame.sp + 0xC) = 0;
        i32(frame.sp + 0x10) = 1;
        call(f_00137750, 0x2BE8D4, v97, 0x418C98 /* "auto_shifting" */, frame.sp);
        v22 += 2;
        call(f_00137750, 0x2BE8EC, v97, 0x418CA8 /* "arc_stability_help" */, frame.sp + 4);
        call(f_00137750, 0x2BE900, v97, 0x418CC0 /* "arcade_braking_help" */, frame.sp + 8);
        call(f_00137750, 0x2BE914, v97, 0x418CD8 /* "hardcore_mode" */, frame.sp + 0xC);
        call(f_00137750, 0x2BE924, v97, 0x418CE8 /* "draft_meter" */, frame.sp + 0x10);
        v132 = v22 < 5;
        if (v132 == 0) return ret(v132);
    }
}
DECOMP_PORT(002BE750, kDiffNoResult)

// HardcorePageUpdate
static void decomp_002BE960(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    if (i32(i32(self + 0x18)) == 0) {
        call(f_00271570, 0x2BE9A8, 2);
        return tail(frame, f_00271570, 3);
    }
    int32_t v9 = i32(self + 0x20);
    i32(i32(self + 0x1C)) = 0;
    i32(v9) = 0;
    call(f_00271500, 0x2BE990, 2);
    return tail(frame, f_00271500, 3);
}
DECOMP_PORT(002BE960, 0)

// HardcorePageWatch
static void decomp_002BE9B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0028D640, 0x2BE9D8, self, 0, i32(self + 0x18), 4);
    call(f_0028D640, 0x2BE9EC, self, 0, i32(self + 0x1C), 4);
    call(f_0028D640, 0x2BEA00, self, 0, i32(self + 0x20), 4);
    return ret(call_at(i32(i32(self + 0x14) + 0x18), 0x2BEA18, self, 0, 0));
}
DECOMP_PORT(002BE9B8, 0)

// MenuRaceChoiceDestroy2
static void decomp_002BEA28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002BEA28, 0)

// ReadyCheckDestroy2
static void decomp_002BEA30(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x418778;
    if ((b & 1) == 0) return ret(0x418778);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002BEA30, 0)

// MenuRaceUnusedZero4
static void decomp_002BEA58(void) {
    return ret(0);
}
DECOMP_PORT(002BEA58, 0)

// MenuRaceUnusedZero5
static void decomp_002BEA60(void) {
    return ret(0);
}
DECOMP_PORT(002BEA60, 0)

// MenuRaceUnusedZero6
static void decomp_002BEA68(void) {
    return ret(0);
}
DECOMP_PORT(002BEA68, 0)

// MenuRaceUnusedNothing17
static void decomp_002BEA70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEA70, 0)

// MenuRaceUnusedNothing18
static void decomp_002BEA78(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEA78, 0)

// MenuRaceUnusedNothing19
static void decomp_002BEA80(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEA80, 0)

// MenuRaceUnusedNothing20
static void decomp_002BEA88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEA88, 0)

// MenuRaceUnusedNothing21
static void decomp_002BEA90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEA90, 0)

// MenuRaceUnusedNothing22
static void decomp_002BEA98(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEA98, 0)

// MenuRaceUnusedNothing23
static void decomp_002BEAA0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEAA0, 0)

// MenuRaceUnusedNothing24
static void decomp_002BEAA8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEAA8, 0)

// MenuRaceUnusedNothing25
static void decomp_002BEAB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEAB0, 0)

// MenuRaceUnusedNothing26
static void decomp_002BEAB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEAB8, 0)

// MenuRaceUnusedNothing27
static void decomp_002BEAC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEAC0, 0)

// MenuRaceUnusedNothing28
static void decomp_002BEAC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEAC8, 0)

// MenuRaceUnusedNothing29
static void decomp_002BEAD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEAD0, 0)

// MenuRaceUnusedNothing30
static void decomp_002BEAD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEAD8, 0)

// MenuRaceUnusedNothing31
static void decomp_002BEAE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEAE0, 0)

// PageDestroy11
static void decomp_002BEAE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002BEAE8, 0)

// AidsMenuShowHelp
static void decomp_002BEB10(void) {
    Frame frame(0x10);
    call(f_00271420, 0x2BEB20, 0x17);
    call(f_00271420, 0x2BEB28, 0xA);
    if (call(f_00271878, 0x2BEB30) != 4) {
        if (call(f_00271878, 0x2BEB54) == 0x63) call(f_00271490, 0x2BEB68, 0x17);
    } else {
        call(f_00271490, 0x2BEB44, 0xA);
    }
    return ret(0);
}
DECOMP_PORT(002BEB10, 0)

// AidsMenuShowHelpOptions
static void decomp_002BEB78(void) {
    Frame frame(0x20);
    call(f_00271420, 0x2BEB90, 0x17);
    call(f_00271420, 0x2BEB98, 0xA);
    if (call(f_00271878, 0x2BEBA0) != 4) {
        if (call(f_00271878, 0x2BEBC0) == 4) call(f_00271490, 0x2BEBD0, 0x17);
    } else {
        call(f_00271490, 0x2BEBB0, 0xA);
    }
    return ret(0);
}
DECOMP_PORT(002BEB78, 0)

// MenuRaceUnusedRedraw2
// AidsPageRedraw
static void decomp_002BEBE8(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002BEBE8, 0)

// MenuRaceUnusedNothing32
// AidsPageNothing
static void decomp_002BEBF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BEBF0, 0)

// MenuRaceUnusedZero7
// AidsPageZero
static void decomp_002BEBF8(void) {
    return ret(0);
}
DECOMP_PORT(002BEBF8, 0)
