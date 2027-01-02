// Hints and directions in the town (infotext.val).
// Files: won.lyt, infotext.val, replayps.art, arenacb.gtx, infotext.lyt.
// Names it looks up (settings, widgets, parts): section_3, rankupdate, Congratulations, tablist, money, rank, rep, unlock_text, hits, kills, raced,
// won, percent, time_spent, equiv, rad, cam_name, infotext_bug, cam_jump, msg, Infotext, Tutorial, tab_list, text, demo_car_icon, Directions.
// State: 0x3E5C70, 0x3E65CC, 0x3E5C68, 0x3E5C64, 0x3E5C78, 0x3E5C6C, 0x3E5C74, 0x3E5C7C, 0x3E65C8, 0x3E65D0.
// Called by: town, bets, town_places, career_saving, upgrades, career_choice, race_screens, dealer.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#ifndef DECOMP_PARITY_TEST
#include "../career_trace.h"
#include "../online_career_state.h"
#endif

extern "C" {
void f_00119290(void), f_0011CA78(void), f_0011E510(void), f_0011E8C0(void), f_001326F8(void), f_00134D60(void), f_00134DD0(void);
void f_001766F8(void), f_00176710(void), f_00179920(void), f_00179A08(void), f_00190508(void), f_001D2DC8(void), f_001F0D88(void);
void f_00205230(void), f_002052A8(void), f_0023BD58(void), f_0023BDE0(void), f_0023BF38(void), f_00270C10(void), f_00275420(void);
void f_002754E8(void), f_00298900(void), f_00298B00(void), f_00299548(void), f_0029C778(void), f_0029C968(void), f_0029CA40(void);
void f_002E0380(void), f_002E0B18(void), f_002E0B50(void), f_002E0C30(void), f_002E0C50(void), f_002E0C80(void), f_002E0C90(void);
void f_002E0F10(void), f_002E1D38(void), f_002E2850(void), f_002E2A70(void), f_002E5238(void), f_002E52B8(void), f_00331DF0(void);
void f_00331E48(void), f_00337718(void), f_0036A2C0(void), f_00381D08(void), f_003821E0(void), f_00382310(void), f_00383738(void);
void f_003A3CC8(void), f_003A5FD0(void), f_003A7068(void), f_003A778C(void), f_003A78A0(void), f_003A7C70(void);
}

using namespace decomp_lang;

// CareerSaveDialogPoll
static void decomp_00383040(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_00337718, 0x38305C);
    int32_t v20 = 0;
    if (to_float(i32(self + 8)) + 500.0f < to_float(v9)) {
        int32_t v22 = i32(i32(self + 4) + 8);
        if (v22 == 0) {
            v20 = 0;
        } else {
            v20 = 0;
            if (call_at(v22, 0x3830A4, frame.sp) == 1) {
                call(f_00331E48, 0x3830C0, 0x42E688 /* "Requested return val of %d" */, i32(frame.sp));
                v20 = 1;
                i32(b) = i32(frame.sp);
            }
        }
    }
    return ret(v20);
}
DECOMP_PORT(00383040, 0)

// CareerWonScreen
static void decomp_003830E0(void) {
    Frame frame(0x460);
    int32_t v121;
    int32_t v122;
    int32_t v123;
    int32_t v124;
    int32_t v125;
    int32_t v142;
    int32_t v195;
    int32_t i = 0;
    int32_t j = 0;
    i32(frame.sp + 0x368) = call(f_00190508, 0x38311C, 1);
    call(f_00205230, 0x383130, 7);
    i32(frame.sp + 0x380) = 0;
    call(f_001F0D88, 0x383140, 0x42E788 /* "section_3" */);
    int32_t v30 = call(f_002E1D38, 0x383148);
    call(f_002E2850, 0x383154, v30, frame.sp);
    i32(frame.sp + 0x36C) = frame.sp + 0x10;
    int32_t v40 = call(f_002E0F10, 0x383164);
    int32_t v44 = call(f_002E0F10, 0x38316C);
    int32_t v48 = call(f_002E2A70, 0x383174, v44 + 1);
    call(f_003A7068, 0x383188, i32(frame.sp + 0x36C), 0x42E798 /* "%d%s" */, v40 + 1, v48);
    i32(frame.sp + 0x370) = frame.sp + 0x20;
    int32_t v59 = call(f_002E0C90, 0x383194);
    call(f_003A7068, 0x3831A4, i32(frame.sp + 0x370), 0x42E7A0, v59);
    i32(frame.sp + 0x374) = frame.sp + 0x30;
    int32_t v69 = call(f_002E0C80, 0x3831B0);
    call(f_003A7068, 0x3831C0, i32(frame.sp + 0x374), 0x42E7A0, v69);
    i32(frame.sp + 0x378) = frame.sp + 0x40;
    int32_t v79 = call(f_002E0B50, 0x3831CC);
    call(f_003A7068, 0x3831DC, i32(frame.sp + 0x378), 0x42E7A0, v79);
    i32(frame.sp + 0x37C) = frame.sp + 0x50;
    int32_t v92 = call(f_002052A8, 0x3831F4, 7, kKeep, kKeep, kKeep, kKeep, frame.sp + 0x50);
    call(f_003A7068, 0x383204, i32(frame.sp + 0x37C), 0x42E7A8 /* "%s is now unlocked" */, v92);
    int32_t v101 = call(f_002E5238, 0x38320C);
    if (v101 <= 0) {
        i32(frame.sp + 0x390) = frame.sp + 0x150;
        i32(frame.sp + 0x39C) = frame.sp + 0x160;
        i32(frame.sp + 0x3A4) = frame.sp + 0x170;
        i32(frame.sp + 0x3A8) = frame.sp + 0x180;
        i32(frame.sp + 0x3AC) = frame.sp + 0x364;
        i32(frame.sp + 0x384) = frame.sp + 0x274;
        i32(frame.sp + 0x38C) = frame.sp + 0x288;
        i32(frame.sp + 0x3BC) = frame.sp + 0x1C0;
        v121 = frame.sp + 0x210;
        i32(frame.sp + 0x394) = frame.sp + 0x29C;
        v122 = frame.sp + 0x224;
        i32(frame.sp + 0x3A0) = frame.sp + 0x2B0;
        v123 = frame.sp + 0x238;
        i32(frame.sp + 0x3B0) = frame.sp + 0x2C4;
        v124 = frame.sp + 0x24C;
        i32(frame.sp + 0x3B4) = frame.sp + 0x2D8;
        v125 = frame.sp + 0x260;
        i32(frame.sp + 0x3B8) = frame.sp + 0x2EC;
        i32(frame.sp + 0x398) = frame.sp + 0x340;
        i32(frame.sp + 0x388) = frame.sp + 0x320;
        v142 = i32(frame.sp + 0x390);
    } else {
        i32(frame.sp + 0x39C) = frame.sp + 0x160;
        i32(frame.sp + 0x3A4) = frame.sp + 0x170;
        i32(frame.sp + 0x3A8) = frame.sp + 0x180;
        i32(frame.sp + 0x3BC) = frame.sp + 0x1C0;
        i32(frame.sp + 0x3AC) = frame.sp + 0x364;
        i32(frame.sp + 0x384) = frame.sp + 0x274;
        i32(frame.sp + 0x38C) = frame.sp + 0x288;
        i32(frame.sp + 0x390) = frame.sp + 0x150;
        i32(frame.sp + 0x394) = frame.sp + 0x29C;
        v121 = frame.sp + 0x210;
        i32(frame.sp + 0x3A0) = frame.sp + 0x2B0;
        v122 = frame.sp + 0x224;
        i32(frame.sp + 0x3B0) = frame.sp + 0x2C4;
        v123 = frame.sp + 0x238;
        i32(frame.sp + 0x3B4) = frame.sp + 0x2D8;
        v124 = frame.sp + 0x24C;
        i32(frame.sp + 0x3B8) = frame.sp + 0x2EC;
        v125 = frame.sp + 0x260;
        i32(frame.sp + 0x398) = frame.sp + 0x340;
        i32(frame.sp + 0x388) = frame.sp + 0x320;
        for (;;) {
            int32_t v127 = call(f_002E52B8, 0x3832B0, i);
            int32_t v132 = call(f_002E0B18, 0x3832BC, i32(v127), frame.sp + 0x360);
            int32_t v135 = i32(frame.sp + 0x380);
            if (v132 != 0) {
                ++j;
                i32(frame.sp + 0x380) = i32(frame.sp + 0x360) == 1 ? v135 + 1 : v135;
            }
            ++i;
            if (i >= v101) {
                v142 = i32(frame.sp + 0x390);
                break;
            }
        }
    }
    call(f_003A7068, 0x383398, v142, 0x42E7A0, j);
    call(f_003A7068, 0x3833A8, i32(frame.sp + 0x39C), 0x42E7A0, i32(frame.sp + 0x380));
    int32_t v170 = i32(frame.sp + 0x380);
    call(f_003A7068, 0x3833CC, i32(frame.sp + 0x3A4), 0x42E7C0 /* "%d%%" */, quotient(v170 * 0x64, j), 0x430000, v170);
    int32_t v185 = call(f_002E0380, 0x3833D4);
    if (v185 >= 0x3C) {
        uint64_t v210 = call_wide(f_003A3CC8, 0x38343C, Num(to_float(v185) * 0.016666668f));
        call(f_003A7068, 0x38344C, i32(frame.sp + 0x3A8), 0x42E7F8 /* "Time Spent in Career: %1.2f hours" */, v210);
    } else {
        if (v185 != 1) {
            v195 = 0x42E7F0;
        } else {
            v195 = 0x42E780;
        }
        call(f_003A7068, 0x38340C, i32(frame.sp + 0x3A8), 0x42E7C8 /* "Time Spent in Career: %d minute%s" */, v185, v195);
    }
    call(f_001D2DC8, 0x38345C, 0x42E820 /* "rankupdate" */, 0);
    i32(frame.sp + 0x364) = 0x42E830 /* "Congratulations" */;
    call(f_00275420, 0x38347C, i32(frame.sp + 0x3BC), i32(frame.sp + 0x3AC), 1, 0);
    i32(v121 + 0xC) = 0;
    i32(v121 + 4) = 0xF;
    i32(v121 + 0x10) = 0;
    int32_t v238 = i32(frame.sp + 0x3BC);
    i32(v122 + 4) = 3;
    i32(v122 + 0xC) = 0x10;
    i32(v122 + 0x10) = 0;
    i32(v121 + 8) = v238;
    i32(v123 + 0x10) = 0;
    i32(v122 + 8) = frame.sp;
    int32_t v248 = i32(frame.sp + 0x36C);
    i32(v123 + 4) = 3;
    i32(v123 + 0xC) = 0x10;
    i32(v124 + 0x10) = 0;
    i32(v123 + 8) = v248;
    int32_t v256 = i32(frame.sp + 0x370);
    i32(v124 + 4) = 3;
    i32(v124 + 0xC) = 0x10;
    i32(v124 + 8) = v256;
    i32(v125 + 0x10) = 0;
    int32_t v264 = i32(frame.sp + 0x374);
    i32(v125 + 4) = 3;
    i32(v125 + 8) = v264;
    int32_t v268 = i32(frame.sp + 0x398);
    i32(v125 + 0xC) = 0x10;
    int32_t v269 = i32(frame.sp + 0x378);
    int32_t v270 = i32(frame.sp + 0x384);
    i32(v270 + 4) = 3;
    i32(v270 + 0xC) = 0x10;
    i32(v270 + 8) = v269;
    i32(v270 + 0x10) = 0;
    i32(frame.sp + 0x210) = 0x42E840 /* "tablist" */;
    i32(frame.sp + 0x224) = 0x42E848 /* "money" */;
    i32(frame.sp + 0x238) = 0x42E850 /* "rank" */;
    i32(frame.sp + 0x274) = 0x42E868 /* "rep" */;
    i32(frame.sp + 0x288) = 0x42E870 /* "unlock_text" */;
    int32_t v271 = i32(frame.sp + 0x37C);
    int32_t v272 = i32(frame.sp + 0x38C);
    i32(frame.sp + 0x24C) = 0x42E858 /* "hits" */;
    i32(frame.sp + 0x260) = 0x42E860 /* "kills" */;
    i32(v272 + 4) = 3;
    i32(v272 + 8) = v271;
    i32(v272 + 0xC) = 0x100;
    i32(v272 + 0x10) = 0;
    int32_t v273 = i32(frame.sp + 0x394);
    i32(v273 + 0x10) = 0;
    int32_t v274 = i32(frame.sp + 0x390);
    i32(v273 + 4) = 3;
    i32(v273 + 0xC) = 0x10;
    i32(v273 + 8) = v274;
    int32_t v275 = i32(frame.sp + 0x3A0);
    i32(v275 + 0x10) = 0;
    int32_t v276 = i32(frame.sp + 0x39C);
    i32(v275 + 4) = 3;
    i32(v275 + 0xC) = 0x10;
    i32(v275 + 8) = v276;
    int32_t v277 = i32(frame.sp + 0x3B0);
    i32(v277 + 0xC) = 0x10;
    i32(v277 + 0x10) = 0;
    int32_t v278 = i32(frame.sp + 0x3A4);
    i32(v277 + 4) = 3;
    i32(v277 + 8) = v278;
    int32_t v280 = i32(frame.sp + 0x3B4);
    i32(v280 + 0xC) = 0x40;
    i32(v280 + 4) = 3;
    i32(v280 + 0x10) = 0;
    i32(v280 + 8) = i32(frame.sp + 0x3A8);
    int32_t v282 = i32(frame.sp + 0x3B8);
    i32(frame.sp + 0x29C) = 0x42E880 /* "raced" */;
    i32(frame.sp + 0x2B0) = 0x42E888 /* "won" */;
    i32(frame.sp + 0x2C4) = 0x42E890 /* "percent" */;
    i32(frame.sp + 0x2D8) = 0x42E898 /* "time_spent" */;
    i32(frame.sp + 0x2EC) = 0x42E8A8;
    i32(v282 + 0xC) = -2;
    i32(v282 + 0x10) = 0;
    i32(v282 + 4) = 0;
    i32(v282 + 8) = 0;
    uint64_t v285 = u64(0x4DDCF0);
    int32_t v286 = i32(0x4DDCF8);
    u64(frame.sp + 0x300) = u64(0x4DDCE8);
    u64(frame.sp + 0x308) = v285;
    i32(frame.sp + 0x310) = v286;
    call(f_003A5FD0, 0x383668, v268, 0, 0x14);
    i32(frame.sp + 0x344) = v121;
    i32(frame.sp + 0x340) = 0x42E8B0 /* "won.lyt" */;
    u64(frame.sp + 0x320) = u64(frame.sp + 0x340);
    u64(frame.sp + 0x328) = u64(frame.sp + 0x348);
    i32(frame.sp + 0x330) = i32(frame.sp + 0x350);
    call(f_00270C10, 0x3836B4, i32(frame.sp + 0x388), -999, -999, 3);
    call(f_00190508, 0x3836BC, i32(frame.sp + 0x368));
    return ret(call(f_002754E8, 0x3836C8, i32(frame.sp + 0x3BC), 2));
}
DECOMP_PORT(003830E0, kDiffNoResult)

// TutorialStaticInit
static void decomp_003836F8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x38370C, 0x4DDD00);
    i32(0x4DDCE8) = 0;
    i32(0x4DDCEC) = 0x7B;
    i32(0x4DDCF8) = 0;
    i32(0x4DDCF0) = 0;
    i32(0x4DDCF4) = 0;
    return ret(0x4DDCE8);
}
DECOMP_PORT(003836F8, 0)

// InfoTextMarkShown
static void decomp_00383738(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_002E0C30, 0x38374C, self);
    if (v6 != 0) return ret(v6);
    return tail(frame, f_002E0C50, self);
}
DECOMP_PORT(00383738, kDiffNoResult)

// InfoTextBegin
static void decomp_00383770(void) {
    Frame frame(0xB0);
    if (call(f_001326F8, 0x3837AC, 0x42E950 /* "infotext.val" */) == 0) {
        call(f_00331DF0, 0x383A14, 0x42EA28 /* "InfoText: Missing data file (infotext.val)" */);
    } else {
        int32_t i = 0;
        int32_t v20 = call(f_00134DD0, 0x3837C0, 0x42E950 /* "infotext.val" */);
        int32_t v32 = call_at(i32(i32(v20) + 0xC), 0x3837D8, v20, 0);
        if (v32 != 0) {
            int32_t v37 = i32(v32);
            for (;;) {
                int32_t v46 = call_at(i32(v37 + 0x4C), 0x383818, v32, 0x42E960, i32(0x3E5C60));
                int32_t v55 = i32(0x3E5C60);
                int32_t v57 = i32(i32(v32) + 0xC);
                i32(i * 0x128 + 0x3E5C88) = v46;
                int32_t v64 = 9;
                if (call_at(v57, 0x383844, v32, 0x42E968 /* "equiv" */, 0x3E5C88, v57) != 0) v64 = call_at(i32(i32(v32) + 0x4C), 0x383864, v32, 0x42E968 /* "equiv" */, v55, kKeep, v64);
                int32_t v78 = i * 0x128;
                int32_t v81 = i32(i32(v32) + 0x3C);
                i32(v78 + 0x3E5C8C) = v64;
                call_at(v81, 0x383898, frame.sp, v32, 0x42E970, v81, v64);
                int32_t v92 = i32(v32);
                Num r94 = f32(frame.sp + 4);
                f32(v78 + 0x3E5C90) = f32(frame.sp);
                int32_t v100 = i32(v92 + 0x28);
                f32(v78 + 0x3E5C94) = r94;
                Num r104 = call_f_at(v100, 0x3838D0, v32, 0x42E978 /* "rad" */, v78 + 0x3E5C88, v78 + 0x3E5C88, Num(2.0f));
                int32_t v105 = i32(v32);
                f32(v78 + 0x3E5C98) = r104;
                int32_t v116 = call_at(i32(v105 + 0x18), 0x383900, v32, 0x42E980 /* "cam_name" */, 0x42E990 /* "infotext_bug" */);
                call(f_003A778C, 0x38390C, v78 + 0x3E5C9C, v116);
                int32_t v131 = call_at(i32(i32(v32) + 0x30), 0x383928, v32, 0x42E9A0 /* "cam_jump" */, 0);
                int32_t v134 = i32(v32);
                i32(v78 + 0x3E5CAC) = v131;
                int32_t v140 = call_at(i32(v134 + 0x14), 0x383944, v32, 0x42E9B0 /* "msg" */);
                if ((uint32_t)(call(f_003A78A0, 0x383950, v140) + 1) >= (uint32_t)0x100) {
                    int32_t length = call(f_003A78A0, 0x383970, v140);
                    call(f_00331DF0, 0x383980, 0x42E9B8 /* "InfoTextBegin: message too long (%d chars) (mess is %s)" */, length, v140);
                }
                call(f_003A7C70, 0x383994, v78 + 0x3E5CB0, v140, 0xFF);
                ++i;
                v32 = call_at(i32(i32(v20) + 0xC), 0x3839AC, v20, i);
                if (v32 == 0) break;
                v37 = i32(v32);
            }
        }
        info_text::count() = i;
        if (i > 0) i32(0x3E5C6C) = 1;
        call(f_00134D60, 0x3839E0, v20);
        int32_t v186 = call(f_0029C778, 0x3839E8, 0x42E9F0 /* "replayps.art" */);
        i32(0x3E5C74) = v186;
        if (v186 == 0) call(f_00331E48, 0x383A04, 0x42EA00 /* "InfoText: Couldn't get button art %s" */, 0x42E9F0 /* "replayps.art" */);
    }
    i32(0x3E5C68) = 0;
    i32(0x3E5C64) = -1;
    i32(0x3E65C8) = call(f_0023BF38, 0x383A34, 0x42EA58 /* "Infotext" */);
    i32(0x3E65CC) = 0;
    i32(0x3E65D0) = call(f_00382310, 0x383A48);
    int32_t v217 = call(f_00298900, 0x383A5C, 0x42EA68 /* "arenacb.gtx" */);
    i32(0x3E5C78) = v217;
    return ret(v217);
}
DECOMP_PORT(00383770, kDiffNoResult)

// InfoTextShowOnce
static void decomp_00383A98(void) {
    Frame frame(0x260);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v21;
    uint64_t v76;
    int32_t v77;
    int32_t j;
    int32_t v105;
    int32_t v108;
    int32_t v111;
    int32_t v115;
    int32_t v121;
    if (call(f_002E0C30, 0x383AB8, self) == 1) {
        v121 = 0;
    } else {
#ifndef DECOMP_PARITY_TEST
        if (online_career::should_suppress_tutorial(self)) {
            return ret(0);
        }
        career_trace::log_ee("InfoTextShowOnce", 0x00383A98u, "infotext_id=%d", self);
#endif
        i = 0;
        if (info_text::count() > 0) {
            for (;;) {
                v21 = i * 0x128;
                ++i;
                if (i32(v21 + 0x3E5C88) == self) {
                    if (v21 == (int32_t)0xFFC1A378u) break;
                    call(f_001D2DC8, 0x383B2C, v21 + 0x3E5C9C, i32(v21 + 0x3E5CAC) == 0);
                    call(f_003A778C, 0x383B38, frame.sp, v21 + 0x3E5CB0);
                    i32(frame.sp + 0x200) = 0x42EA78 /* "Tutorial" */;
                    call(f_00275420, 0x383B5C, frame.sp + 0x100, frame.sp + 0x200, 1, 0);
                    i32(frame.sp + 0x204) = self == 3;
                    i32(frame.sp + 0x154) = 0xF;
                    i32(frame.sp + 0x15C) = 0;
                    i32(frame.sp + 0x160) = 0;
                    i32(frame.sp + 0x158) = frame.sp + 0x100;
                    i32(frame.sp + 0x168) = 3;
                    i32(frame.sp + 0x170) = 0x100;
                    i32(frame.sp + 0x174) = 0;
                    i32(frame.sp + 0x16C) = frame.sp;
                    i32(frame.sp + 0x188) = 0xD;
                    i32(frame.sp + 0x17C) = 6;
                    i32(frame.sp + 0x184) = -2;
                    i32(frame.sp + 0x180) = 0;
                    i32(frame.sp + 0x150) = 0x42EA88 /* "tab_list" */;
                    i32(frame.sp + 0x164) = 0x42EA98 /* "text" */;
                    i32(frame.sp + 0x178) = 0x42E8F0;
                    i32(frame.sp + 0x190) = 2;
                    i32(frame.sp + 0x18C) = 0x42EAA0 /* "demo_car_icon" */;
                    i32(frame.sp + 0x194) = frame.sp + 0x204;
                    i32(frame.sp + 0x19C) = 0;
                    i32(frame.sp + 0x198) = 0;
                    v76 = u64(0x4DDD18);
                    v77 = i32(0x4DDD20);
                    u64(frame.sp + 0x1A0) = u64(0x4DDD10);
                    u64(frame.sp + 0x1A8) = v76;
                    i32(frame.sp + 0x1B0) = v77;
                    call(f_003A5FD0, 0x383C48, frame.sp + 0x1E0, 0, 0x14);
                    i32(frame.sp + 0x1E4) = frame.sp + 0x150;
                    i32(frame.sp + 0x1E0) = 0x42EAB0 /* "infotext.lyt" */;
                    u64(frame.sp + 0x1C0) = u64(frame.sp + 0x1E0);
                    u64(frame.sp + 0x1C8) = u64(frame.sp + 0x1E8);
                    i32(frame.sp + 0x1D0) = i32(frame.sp + 0x1F0);
                    call(f_00270C10, 0x383C94, frame.sp + 0x1C0, -999, -999, 3);
                    call(f_002E0C50, 0x383C9C, self);
                    j = 0;
                    if (info_text::count() > 0) {
                        for (;;) {
                            v105 = j * 0x128;
                            v108 = info_text::count();
                            if (i32(v105 + 0x3E5C88) == self) {
                                v111 = i32(v105 + 0x3E5C8C);
                                if (v111 == 9) {
                                    v115 = frame.sp + 0x100;
                                    goto L383D00;
                                }
                                call(f_002E0C50, 0x383CE4, v111);
                                v115 = frame.sp + 0x100;
                                goto L383D00;
                            }
                            ++j;
                            if (j >= v108) break;
                        }
                    }
                    v115 = frame.sp + 0x100;
L383D00:
                    call(f_002754E8, 0x383D08, v115, 2);
                    v121 = 1;
                    return ret(v121);
                }
                if (i >= info_text::count()) break;
            }
        }
        v121 = 0;
    }
    return ret(v121);
}
DECOMP_PORT(00383A98, kDiffNoResult)

// InfoTextStep
static void decomp_00383D30(void) {
    Frame frame(0xC0);
    int32_t v61;
    int32_t v86;
    if (i32(0x3E5C6C) != 0) {
        if (call(f_0036A2C0, 0x383D70) != 0) {
            if (i32(0x3E5C68) != 0) {
                int32_t v20 = call(f_00337718, 0x383D90);
                Num r36 = to_float(v20 - i32(0x3E65CC)) * 0.001f;
                Num r38 = 1.0f - (r36 + r36);
                f32(0x3E5C7C) = r38;
                call(f_0023BD58, 0x383DDC, i32(0x3E65C8), r38);
            }
            int32_t slot = call(f_00179920, 0x383DE8, -1);
            int32_t i = 0;
            int32_t car = call(f_00179A08, 0x383DF4, slot);
            if (info_text::count() > 0) {
                for (;;) {
                    int32_t v59 = i * 0x128;
                    v61 = i32(v59 + 0x3E5C88);
                    if (call(f_002E0C30, 0x383E20, v61) != 1) {
                        Num r69 = f32(car + 0x88);
                        Num r70 = f32(v59 + 0x3E5C98);
                        Num r73 = f32(v59 + 0x3E5C90);
                        Num r74 = f32(v59 + 0x3E5C94);
                        Num r76 = f32(car + 0x90);
                        Num r77 = r69 - r73;
                        f32(frame.sp) = r69;
                        Num r78 = r76 - r74;
                        f32(frame.sp + 4) = r76;
                        f32(frame.sp + 0x10) = r73;
                        f32(frame.sp + 0x14) = r74;
                        f32(frame.sp + 0x20) = r77;
                        f32(frame.sp + 0x24) = r78;
                        if (r77 * r77 + r78 * r78 < r70 * r70) {
                            v86 = 1;
                            if (i32(0x3E5C64) != -1) return ret(v86);
                            call(f_00176710, 0x383E98);
                            i32(0x3E5C68) = 1;
                            int32_t v91 = call(f_00337718, 0x383EA4);
                            i32(0x3E5C64) = v61;
                            i32(0x3E65CC) = v91;
                            call(f_002E0C50, 0x383EB8, v61);
                            int32_t j = 0;
                            if (info_text::count() > 0) {
                                int32_t v101 = 0x3E5C88;
                                for (;;) {
                                    int32_t v105 = info_text::count();
                                    if (i32(v101) == v61) {
                                        int32_t v106 = i32(v101 + 4);
                                        v86 = 1;
                                        if (v106 == 9) return ret(v86);
                                        call(f_002E0C50, 0x383EF0, v106);
                                        v86 = 1;
                                        return ret(v86);
                                    }
                                    ++j;
                                    v101 += 0x128;
                                    if (j >= v105) break;
                                }
                            }
                            v86 = 1;
                            return ret(v86);
                        }
                    }
                    ++i;
                    if (i >= info_text::count()) break;
                }
            }
            v86 = 0;
            if (i32(0x3E5C68) != 0) return ret(v86);
            i32(0x3E5C64) = -1;
            int32_t v117 = call(f_00337718, 0x383F40);
            Num r124 = f32(0x3E5C80);
            Num r138 = r124 + (1.0f - r124) * (to_float(v117 - i32(0x3E65CC)) * 0.006666667f);
            f32(0x3E5C7C) = r138;
            call(f_0023BD58, 0x383F98, i32(0x3E65C8), r138);
        }
    }
    v86 = 0;
    return ret(v86);
}
DECOMP_PORT(00383D30, kDiffNoResult)

// InfoTextDraw
static void decomp_00383FC8(void) {
    Frame frame(0x2E0);
    int32_t v0;
    int32_t v129;
    int32_t v3;
    int32_t v139;
    Num r144;
    int32_t i;
    int32_t v28;
    int32_t v33;
    int32_t v161;
    int32_t v39;
    int32_t v42;
    int32_t v45;
    int32_t v49;
    int32_t v195;
    Num r69;
    int32_t v123;
    int32_t v124;
    int32_t v125;
    int32_t v126;
    v0 = 0x3E0000;
    v3 = i32(0x3E5C64);
    if (v3 >= 0) {
        i = 0;
        if (info_text::count() <= 0) {
            v28 = frame.sp + 1;
            v39 = 0;
        } else {
            v28 = frame.sp + 1;
            for (;;) {
                v33 = i * 0x128;
                ++i;
                if (i32(v33 + 0x3E5C88) == v3) {
                    v39 = v33 + 0x3E5C88;
                    break;
                }
                if (i >= info_text::count()) {
                    v39 = 0;
                    break;
                }
            }
        }
        v42 = v39 + 0x28;
        v45 = 0;
        v49 = 0;
        call(f_0011E510, 0x3840C4, Num(-192.0f), Num(93.0f), Num(383.0f));
        r69 = 85.0f;
        call(f_0011CA78, 0x384108, 0, 9, Num(-200.0f), Num(150.0f), Num(400.0f), Num(300.0f));
        call(f_003821E0, 0x384154, i32(0x3E65D0), i32(0x3E5C64) != 6 ? 3 : 2, Num(-140.0f), Num(115.0f), Num(32.0f));
        call(f_00299548, 0x384190, i32(0x3E5C78), -1, 9, 0x42EAC0 /* "Directions" */, Num(-110.0f), Num(127.0f), Num(0.0f), Num(1.5f), Num(1.0f));
        i8(frame.sp) = u8(0x42EAD0);
        call(f_003A5FD0, 0x3841A8, v28, 0, 0x1FF);
        v123 = frame.sp - 1;
        v124 = i8(v42);
        for (;;) {
            v125 = u8(v42);
            if (v124 != 0) {
                i8(v123 + 1) = v125;
                ++v42;
                ++v123;
                ++v45;
                i8(v123 + 1) = 0;
                v126 = v45 - 1;
                if (v49 == 0) {
                    v129 = u8(v123);
                    if (i8(v123) == 0x20) {
                        if (310.0f <= call_f(f_0011E8C0, 0x3841FC, frame.sp, Num(1.0f))) goto L384228;
                        v129 = u8(v123);
                    }
                    if ((int8_t)v129 != 0x5E && v45 != 0x1FF) goto L384288;
                }
            } else {
                v49 = 1;
                v126 = v45 - 1;
            }
L384228:
            if (v45 == 0x1FF) i8(frame.sp + 0x1FF) = 0;
            v139 = frame.sp + v126;
            if (i8(v139) == 0x5E) i8(v139) = 0;
            r144 = r69;
            r69 -= 24.0f;
            call(f_00299548, 0x384274, i32(0x3E5C78), -1, 0xC, frame.sp, Num(0.0f), r144, Num(0.0f), Num(1.0f), Num(1.0f));
            v45 = 0;
            v123 = frame.sp - 1;
            i8(frame.sp) = u8(0x42E8F0);
L384288:
            if (v49 != 0) {
                v161 = call(f_00337718, 0x384298);
                v0 = 0x3E0000;
                if (!(1.0f <= to_float(v161 - i32(0x3E65CC)) * 0.001f)) break;
                call(f_00299548, 0x38430C, i32(v0 + 0x5C78), -1, 0xC, 0x42EAD8 /* "Press    to continue." */, Num(0.0f), Num(-106.0f), Num(0.0f), Num(1.0f), Num(1.0f));
                v0 = 0x3E0000;
                v195 = i32(0x3E5C74);
                if (v195 == 0) break;
                v0 = call(f_0029CA40, 0x384334, v195, 4, Num(-49.0f), Num(-98.0f), Num(0.0f));
                break;
            }
            v124 = i8(v42);
        }
    }
    return ret(v0);
}
DECOMP_PORT(00383FC8, 0)

// InfoTextFade
static void decomp_00384380(void) {
    Frame frame(0x20);
    int32_t v5 = call(f_00337718, 0x384394);
    int32_t v12 = v5 - i32(0x3E65CC);
    if (!(1.0f <= to_float(v12) * 0.001f)) return ret(v12);
    Num r22 = f32(0x3E5C7C);
    f32(0x3E5C7C) = 1.0f;
    f32(0x3E5C80) = r22;
    i32(0x3E5C68) = 0;
    i32(0x3E65CC) = call(f_00337718, 0x3843F0);
    return tail(frame, f_001766F8);
}
DECOMP_PORT(00384380, kDiffNoResult)

// TutorialStaticInit2
static void decomp_00384410(void) {
    Frame frame(0x10);
    call(f_00119290, 0x384424, 0x4DDD30);
    Num r10 = f32(0x3F0FF4);
    f32(0x4DDD24) = r10;
    i32(0x4DDD08) = 0x7F000000;
    f32(0x4DDD28) = r10;
    i32(0x4DDD14) = 0x7B;
    i32(0x4DDD10) = 0;
    i32(0x4DDD20) = 0;
    i32(0x4DDD18) = 0;
    i32(0x4DDD1C) = 0;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(00384410, kDiffFloatRet)

// InfoTextMarkFirstThree
static void decomp_00384478(void) {
    Frame frame(0x20);
    int32_t v6 = i32(0x42EAF8);
    u64(frame.sp) = u64(0x42EAF0);
    i32(frame.sp + 8) = v6;
    call(f_00383738, 0x3844A8, i32(frame.sp));
    call(f_00383738, 0x3844B0, i32(frame.sp + 4));
    return ret(call(f_00383738, 0x3844B8, i32(frame.sp + 8)));
}
DECOMP_PORT(00384478, kDiffNoResult)

// InfoTextIsShown
static void decomp_003844C8(void) {
    Frame frame(0x10);
    int32_t v11;
    if (i32(0x3E5C6C) != 0) {
        if (call(f_0036A2C0, 0x3844E8) != 0) {
            v11 = i32(0x3E5C68);
            return ret(v11);
        }
    }
    v11 = 0;
    return ret(v11);
}
DECOMP_PORT(003844C8, 0)

// InfoTextEnd
static void decomp_00384510(void) {
    Frame frame(0x20);
    call(f_00381D08, 0x38452C, i32(0x3E65D0));
    i32(0x3E5C64) = -1;
    i32(0x3E5C6C) = 0;
    info_text::count() = 0;
    i32(0x3E5C68) = 0;
    i32(0x3E65CC) = 0;
    call(f_0023BDE0, 0x384564, 0x3E65C8);
    int32_t v21 = i32(0x3E5C74);
    if (v21 != 0) {
        call(f_0029C968, 0x384578, v21);
        i32(0x3E5C74) = 0;
    }
    int32_t v27 = call(f_00298B00, 0x384588, i32(0x3E5C78));
    i32(0x3E5C78) = 0;
    return ret(v27);
}
DECOMP_PORT(00384510, kDiffNoResult)
