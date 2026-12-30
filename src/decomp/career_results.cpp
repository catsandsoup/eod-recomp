// Results of an event and of an Eve in a Career.
// Files: uifnt.gtx, evesum.lyt, endeve.lyt, endevemp.lyt, tustand_mp.lyt, tustand.lyt, tuexit.lyt, turaceday.lyt, tuevent_mp.lyt, event_desc.val,
// counter.sfx, fcount.sfx, arenacb.gtx.
// Names it looks up (settings, widgets, parts): eve_win, eve_lose, kmult, exit, kill_pts, hits, hmult, standings, restart, hit_pts, rep_pts, kills,
// eve_name, tot_pts, eve_winnings, hit_bonus, tot_winnings, finish, pos_column, name_column, points_column, summary, #place4, #place1, #name1,
// #title1, #points1, #place2, #name2, #title3, #points3, #title2, #points2, #place3, #name3, #points4, #name4, #title4, replay,
// last_contest_points_column, tablist, last_contest_money_column, menu, events, pos1, skip, race, pts1, pts_last1, winnings1, friendly_name,
// event_desc, event_desc_xb, rdrace, house.
// State: 0x4DDB28, 0x4DDB30, 0x4DDB20, 0x3E5B7C, 0x3E5B90, 0x3E5B80, 0x3E5B94, 0x3E5BA0, 0x3E5BB0, 0x42D3E8.
// Called by: career_counters, town_pages.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/draw_state.h"
#include "layout/page.h"

extern "C" {
void f_0010AEE0(void), f_0010AFA0(void), f_0010B000(void), f_001111E8(void), f_00119290(void), f_00119428(void), f_0011D750(void);
void f_0011F8B0(void), f_0011F8C0(void), f_001207A8(void), f_00120B88(void), f_00120C50(void), f_00120C80(void), f_00120CE0(void);
void f_00120D10(void), f_00120D40(void), f_00120D78(void), f_00120DA8(void), f_001237B0(void), f_00123980(void), f_00125388(void);
void f_00125558(void), f_0012A220(void), f_0012A270(void), f_0012A280(void), f_0012A2D8(void), f_0012A560(void), f_0012D018(void);
void f_00134D60(void), f_00134DD0(void), f_0013D460(void), f_00175890(void), f_00176768(void), f_00176798(void), f_00190508(void);
void f_001918B0(void), f_001D2BF0(void), f_001D3A98(void), f_001EFBF8(void), f_001F0D88(void), f_00201728(void), f_00201FA0(void);
void f_00201FF0(void), f_002040E0(void), f_00210FB8(void), f_00211160(void), f_002156E0(void), f_0022DA38(void), f_0022DA48(void);
void f_00238630(void), f_002690E0(void), f_00270C10(void), f_00271420(void), f_00271490(void), f_00271500(void), f_00271570(void);
void f_00271808(void), f_00271878(void), f_00273E88(void), f_002740B0(void), f_00274268(void), f_002743B0(void), f_002744D0(void);
void f_00274E80(void), f_00274F20(void), f_00274FC8(void), f_002750A0(void), f_00275420(void), f_002754E8(void), f_00298900(void);
void f_00298B00(void), f_0029AD68(void), f_0029B0E8(void), f_0029B2C8(void), f_0029B2D0(void), f_0029E6E0(void), f_002DD710(void);
void f_002DD718(void), f_002DE1F8(void), f_002DE250(void), f_002E27E8(void), f_002E27F0(void), f_002E2850(void), f_002E2D28(void);
void f_002E2EC8(void), f_002E4280(void), f_00331E48(void), f_0033C150(void), f_0036E340(void), f_0036E670(void), f_0036E798(void);
void f_0036E7E0(void), f_0036E808(void), f_0036E830(void), f_0036E868(void), f_00374C68(void), f_00374F28(void), f_00375020(void);
void f_003761E8(void), f_00376348(void), f_00376F00(void), f_00377600(void), f_00378060(void), f_00378808(void), f_00378C00(void);
void f_00378E50(void), f_00379728(void), f_0037A178(void), f_0037AC30(void), f_0037AC48(void), f_0037B128(void), f_0037B178(void);
void f_0037B688(void), f_0037B770(void), f_0037B7F8(void), f_0037B850(void), f_0037B8B0(void), f_0037BBD0(void), f_0037C168(void);
void f_0037C248(void), f_0037C250(void), f_0037C300(void), f_0037C3B8(void), f_0037C428(void), f_0037C478(void), f_0037C558(void);
void f_0037C5C8(void), f_0037C618(void), f_0037C6F8(void), f_0037C728(void), f_0037C7C8(void), f_0037C7E0(void), f_0037C8E8(void);
void f_003A0B28(void), f_003A5FD0(void), f_003A6130(void), f_003A7068(void), f_003A778C(void), f_003A78A0(void), f_003A7C70(void);
}

using namespace decomp_lang;

// EveResultsChallenge
static void decomp_00376348(void) {
    Frame frame(0xBB0);
    int32_t v17;
    int32_t v25;
    int32_t v28;
    int32_t v30;
    int32_t v67;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v75;
    int32_t v76;
    int32_t i;
    int32_t v115;
    int32_t v160;
    int32_t v168;
    int32_t v173;
    int32_t v193;
    int32_t v229;
    int32_t v233;
    int32_t v237;
    int32_t v249;
    int32_t v266;
    int32_t v271;
    int32_t v272;
    int32_t v278;
    int32_t v302;
    int32_t v310;
    int32_t v311;
    int32_t v316;
    int32_t v319;
    int32_t v321;
    int32_t j;
    int32_t v327;
    int32_t v331;
    int32_t v337;
    int32_t v350;
    int32_t v363;
    int32_t v371;
    int32_t v384;
    int32_t v392;
    int32_t v397;
    int32_t v402;
    int32_t v412;
    int32_t v415;
    int32_t v416;
    int32_t v417;
    int32_t v418;
    int32_t v419;
    int32_t v421;
    int32_t v422;
    int32_t v423;
    int32_t v424;
    int32_t v425;
    int32_t v426;
    int32_t v428;
    int32_t v432;
    int32_t v433;
    int32_t v434;
    uint64_t v437;
    int32_t v438;
    int32_t v451;
    int32_t v456;
    int32_t v459;
    int32_t v460;
    int32_t v465;
    int32_t v468;
    int32_t v470;
    int32_t k;
    int32_t v474;
    int32_t v479;
    int32_t v485;
    v17 = 0x28;
    if (call(f_0012A270, 0x376378) == 1) {
        i32(frame.sp + 0xA70) = 0;
        i32(frame.sp + 0xA74) = -1;
        call(f_00120D10, 0x37639C, frame.sp + 0x30);
        v25 = call(f_0012A2D8, 0x3763A4, 0);
        v28 = i32(frame.sp + 0x210);
        v30 = i32(v25 + 4);
        if (v28 <= 0) {
            i32(frame.sp + 0xAD4) = frame.sp + 0x220;
            i32(frame.sp + 0xAE0) = frame.sp + 0x230;
            i32(frame.sp + 0xAF0) = frame.sp + 0x240;
            i32(frame.sp + 0xB0C) = frame.sp + 0x260;
            i32(frame.sp + 0xAEC) = frame.sp + 0x38;
            i32(frame.sp + 0xA80) = frame.sp + 0x270;
            i32(frame.sp + 0xA8C) = frame.sp + 0x280;
            i32(frame.sp + 0xA94) = frame.sp + 0x290;
            i32(frame.sp + 0xAFC) = frame.sp + 0x250;
            i32(frame.sp + 0xAA4) = frame.sp + 0x2A0;
            i32(frame.sp + 0xB08) = frame.sp + 0x360;
            i32(frame.sp + 0xAE4) = frame.sp + 0x34;
            i32(frame.sp + 0xABC) = frame.sp + 0x2E0;
            i32(frame.sp + 0xAB8) = frame.sp + 0x3E0;
            i32(frame.sp + 0xAD0) = frame.sp + 0x420;
            i32(frame.sp + 0xACC) = frame.sp + 0x10;
            i32(frame.sp + 0xAD8) = frame.sp + 0x20;
            i32(frame.sp + 0xAA0) = frame.sp + 0x4A0;
            i32(frame.sp + 0xAF4) = frame.sp + 0x54C;
            i32(frame.sp + 0xB00) = frame.sp + 0x560;
            i32(frame.sp + 0xA84) = frame.sp + 0x574;
            i32(frame.sp + 0xB04) = frame.sp + 0x460;
            i32(frame.sp + 0xA90) = frame.sp + 0x588;
            v67 = frame.sp + 0xA70;
            i32(frame.sp + 0xA98) = frame.sp + 0x59C;
            i32(frame.sp + 0xAA8) = frame.sp + 0x5B0;
            i32(frame.sp + 0xAB0) = frame.sp + 0x5C4;
            i32(frame.sp + 0xAB4) = frame.sp + 0x5D8;
            v72 = frame.sp + 0x3C;
            i32(frame.sp + 0xAC0) = frame.sp + 0x5EC;
            v73 = frame.sp + 0x4C8;
            i32(frame.sp + 0xAC4) = frame.sp + 0x600;
            v74 = frame.sp + 0x510;
            i32(frame.sp + 0xAC8) = frame.sp + 0x614;
            v75 = frame.sp + 0x524;
            i32(frame.sp + 0xADC) = frame.sp + 0x628;
            v76 = frame.sp + 0x538;
            i32(frame.sp + 0xAE8) = frame.sp + 0x63C;
            i32(frame.sp + 0xAF8) = frame.sp + 0x650;
            i32(frame.sp + 0xA9C) = frame.sp + 0x6A0;
            i32(frame.sp + 0xA88) = frame.sp + 0x680;
            i32(frame.sp + 0xAAC) = frame.sp + 0x7C0;
        } else {
            if (i32(frame.sp + 0x30) != v30) {
                i32(frame.sp + 0xAF0) = frame.sp + 0x240;
                i32(frame.sp + 0xAFC) = frame.sp + 0x250;
                i32(frame.sp + 0xB0C) = frame.sp + 0x260;
                i32(frame.sp + 0xAEC) = frame.sp + 0x38;
                i32(frame.sp + 0xA80) = frame.sp + 0x270;
                i32(frame.sp + 0xA8C) = frame.sp + 0x280;
                i32(frame.sp + 0xA94) = frame.sp + 0x290;
                i32(frame.sp + 0xAA4) = frame.sp + 0x2A0;
                i32(frame.sp + 0xB08) = frame.sp + 0x360;
                i32(frame.sp + 0xABC) = frame.sp + 0x2E0;
                i32(frame.sp + 0xAB8) = frame.sp + 0x3E0;
                i32(frame.sp + 0xAD0) = frame.sp + 0x420;
                i32(frame.sp + 0xACC) = frame.sp + 0x10;
                i32(frame.sp + 0xAE0) = frame.sp + 0x230;
                i32(frame.sp + 0xB04) = frame.sp + 0x460;
                i32(frame.sp + 0xAD8) = frame.sp + 0x20;
                i32(frame.sp + 0xAA0) = frame.sp + 0x4A0;
                i32(frame.sp + 0xAF4) = frame.sp + 0x54C;
                i32(frame.sp + 0xB00) = frame.sp + 0x560;
                i32(frame.sp + 0xA84) = frame.sp + 0x574;
                i32(frame.sp + 0xA90) = frame.sp + 0x588;
                i32(frame.sp + 0xA98) = frame.sp + 0x59C;
                i32(frame.sp + 0xAA8) = frame.sp + 0x5B0;
                i32(frame.sp + 0xAD4) = frame.sp + 0x220;
                i32(frame.sp + 0xAE4) = frame.sp + 0x34;
                v67 = frame.sp + 0xA70;
                i32(frame.sp + 0xAB0) = frame.sp + 0x5C4;
                i32(frame.sp + 0xAB4) = frame.sp + 0x5D8;
                i32(frame.sp + 0xAC0) = frame.sp + 0x5EC;
                i32(frame.sp + 0xAC4) = frame.sp + 0x600;
                v72 = frame.sp + 0x3C;
                i32(frame.sp + 0xAC8) = frame.sp + 0x614;
                v73 = frame.sp + 0x4C8;
                i32(frame.sp + 0xADC) = frame.sp + 0x628;
                v74 = frame.sp + 0x510;
                i32(frame.sp + 0xAE8) = frame.sp + 0x63C;
                v75 = frame.sp + 0x524;
                i32(frame.sp + 0xAF8) = frame.sp + 0x650;
                v76 = frame.sp + 0x538;
                i32(frame.sp + 0xA9C) = frame.sp + 0x6A0;
                i32(frame.sp + 0xA88) = frame.sp + 0x680;
                i32(frame.sp + 0xAAC) = frame.sp + 0x7C0;
                i = 1;
                for (;;) {
                    v115 = i * 0x10;
                    if (i >= v28) break;
                    if (i32(frame.sp + v115 + 0x30) == v30) {
                        i32(frame.sp + 0xA74) = i;
                        break;
                    }
                    ++i;
                }
            } else {
                i32(frame.sp + 0xAD4) = frame.sp + 0x220;
                i32(frame.sp + 0xAE0) = frame.sp + 0x230;
                i32(frame.sp + 0xAF0) = frame.sp + 0x240;
                i32(frame.sp + 0xAFC) = frame.sp + 0x250;
                i32(frame.sp + 0xB0C) = frame.sp + 0x260;
                i32(frame.sp + 0xAEC) = frame.sp + 0x38;
                i32(frame.sp + 0xA80) = frame.sp + 0x270;
                i32(frame.sp + 0xA8C) = frame.sp + 0x280;
                i32(frame.sp + 0xA94) = frame.sp + 0x290;
                i32(frame.sp + 0xAA4) = frame.sp + 0x2A0;
                i32(frame.sp + 0xB08) = frame.sp + 0x360;
                i32(frame.sp + 0xABC) = frame.sp + 0x2E0;
                i32(frame.sp + 0xAB8) = frame.sp + 0x3E0;
                i32(frame.sp + 0xAD0) = frame.sp + 0x420;
                i32(frame.sp + 0xACC) = frame.sp + 0x10;
                i32(frame.sp + 0xB04) = frame.sp + 0x460;
                i32(frame.sp + 0xAD8) = frame.sp + 0x20;
                i32(frame.sp + 0xAA0) = frame.sp + 0x4A0;
                i32(frame.sp + 0xAF4) = frame.sp + 0x54C;
                i32(frame.sp + 0xB00) = frame.sp + 0x560;
                i32(frame.sp + 0xAE4) = frame.sp + 0x34;
                i32(frame.sp + 0xA84) = frame.sp + 0x574;
                v67 = frame.sp + 0xA70;
                i32(frame.sp + 0xA90) = frame.sp + 0x588;
                i32(frame.sp + 0xA98) = frame.sp + 0x59C;
                i32(frame.sp + 0xA74) = 0;
                i32(frame.sp + 0xAA8) = frame.sp + 0x5B0;
                i32(frame.sp + 0xAB0) = frame.sp + 0x5C4;
                v72 = frame.sp + 0x3C;
                i32(frame.sp + 0xAB4) = frame.sp + 0x5D8;
                v73 = frame.sp + 0x4C8;
                i32(frame.sp + 0xAC0) = frame.sp + 0x5EC;
                v74 = frame.sp + 0x510;
                i32(frame.sp + 0xAC4) = frame.sp + 0x600;
                v75 = frame.sp + 0x524;
                i32(frame.sp + 0xAC8) = frame.sp + 0x614;
                v76 = frame.sp + 0x538;
                i32(frame.sp + 0xADC) = frame.sp + 0x628;
                i32(frame.sp + 0xAE8) = frame.sp + 0x63C;
                i32(frame.sp + 0xAF8) = frame.sp + 0x650;
                i32(frame.sp + 0xA9C) = frame.sp + 0x6A0;
                i32(frame.sp + 0xA88) = frame.sp + 0x680;
                i32(frame.sp + 0xAAC) = frame.sp + 0x7C0;
            }
        }
        i32(frame.sp + 0xA78) = call(f_00201728, 0x3767B0, 0);
        v160 = call(f_002040E0, 0x3767BC, v67);
        v168 = i32(frame.sp + 0xA74) * 0x10;
        call(f_003A7068, 0x3767DC, i32(frame.sp + 0xAD4), 0x42CC50, i32(frame.sp + 0xA70));
        i32(frame.sp + 0xA7C) = v72 + v168;
        v173 = call(f_002E27E8, 0x3767E4);
        call(f_003A7068, 0x376800, i32(frame.sp + 0xAE0), 0x42D178 /* "x %d" */, v173);
        call(f_003A7068, 0x376818, i32(frame.sp + 0xAF0), 0x42CC50, i32(frame.sp + 0xA78));
        v193 = call(f_002E27F0, 0x376820);
        call(f_003A7068, 0x376834, i32(frame.sp + 0xAFC), 0x42D178 /* "x %d" */, v193);
        call(f_003A7068, 0x37684C, i32(frame.sp + 0xB0C), 0x42CC50, i32(i32(frame.sp + 0xAEC) + v168));
        call(f_002E2850, 0x376858, v160, i32(frame.sp + 0xA80));
        call(f_002E2850, 0x376868, i32(i32(frame.sp + 0xA7C)), i32(frame.sp + 0xA8C));
        call(f_002E2850, 0x37687C, i32(i32(frame.sp + 0xA7C)) + v160, i32(frame.sp + 0xA94));
        v229 = call(f_00176768, 0x376884);
        v233 = call(f_00125388, 0x37688C, i32(v229 + 0x40));
        v237 = call(f_00125558, 0x376894, i32(v233 + 4));
        call(f_003A778C, 0x3768A0, i32(frame.sp + 0xAA4), v237 + 0x28);
        v249 = call(f_0011D750, 0x3768B4, i32(i32(frame.sp + 0xAE4) + v168), i32(frame.sp + 0xABC));
        call(f_003A7068, 0x3768C8, i32(frame.sp + 0xB08), 0x42D180 /* "You Finished %s in the Eve" */, v249);
        i32(i32(frame.sp + 0xAB8) + 0x1C) = 0x42D1A0 /* "uifnt.gtx" */;
        i32(frame.sp + 0x3F4) = 0x42D810;
        i32(frame.sp + 0x3F0) = 0;
        i32(frame.sp + 0x400) = frame.sp;
        i32(frame.sp + 0x3F8) = 0;
        call(f_0037B7F8, 0x3768E8, i32(frame.sp + 0xAB8));
        i32(i32(frame.sp + 0xAD0) + 0x20) = i32(frame.sp + 0xACC);
        v266 = i32(frame.sp + 0xAD0);
        i32(v266 + 0x1C) = 0x42D1A0 /* "uifnt.gtx" */;
        i32(frame.sp + 0x434) = 0x42D810;
        i32(frame.sp + 0x430) = 0;
        i32(frame.sp + 0x438) = 0;
        call(f_0037B7F8, 0x37690C, v266);
        v271 = i32(frame.sp + 0xB04);
        i32(v271 + 0x20) = i32(frame.sp + 0xAD8);
        v272 = i32(frame.sp + 0xB04);
        i32(v271 + 0x1C) = 0x42D1A0 /* "uifnt.gtx" */;
        i32(frame.sp + 0x474) = 0x42D810;
        i32(frame.sp + 0x470) = 0;
        i32(frame.sp + 0x478) = 0;
        call(f_0037B7F8, 0x376930, v272);
        v278 = i32(frame.sp + 0xAA0);
        i32(v278 + 0x1C) = i32(frame.sp + 0xAB8);
        i32(v278 + 0x20) = i32(frame.sp + 0xAD0);
        i32(v278 + 0x24) = i32(frame.sp + 0xB04);
        i32(frame.sp + 0x4B4) = 0x42D690;
        i32(frame.sp + 0x4FC) = i32(frame.sp + 0xA70);
        i32(frame.sp + 0x500) = i32(frame.sp + 0xA78);
        i32(frame.sp + 0x4B0) = 0;
        call(f_0037B8B0, 0x37697C, i32(frame.sp + 0x4BC), 0x42C990);
        call(f_0037B8B0, 0x37698C, i32(frame.sp + 0x4C0), 0x42C990);
        call(f_0037B8B0, 0x37699C, i32(frame.sp + 0x4C4), 0x42C990);
        v302 = i32(frame.sp + 0xAA0);
        i32(frame.sp + 0x4F4) = 0;
        f32(v302 + 0x50) = 9999.0f;
        i32(v302 + 0x58) = 0x3E7;
        i32(v73 + 0x18) = 0;
        i32(v73) = 0;
        i32(v73 + 0x14) = 0;
        i32(v73 + 0x10) = 0;
        i32(v73 + 0xC) = 0;
        i32(v73 + 8) = 0;
        i32(v73 + 4) = 0;
        v310 = v74;
        if (call(f_002DE250, 0x3769DC) != 0) {
            v311 = -1;
            call(f_00120D10, 0x3769EC, v310);
            v316 = call(f_0012A2D8, 0x3769F4, 0);
            v319 = i32(frame.sp + 0x6F0);
            v321 = i32(v316 + 4);
            if (v319 > 0) {
                if (i32(frame.sp + 0x510) != v321) {
                    j = 1;
                    for (;;) {
                        v327 = j * 0x10;
                        if (j >= v319) break;
                        if (i32(v74 + v327) == v321) {
                            v311 = j;
                            break;
                        }
                        ++j;
                    }
                } else {
                    v311 = 0;
                }
            }
            v331 = call(f_0012A270, 0x376A4C);
            v337 = v311 * 0x10;
            if (v331 == 1) {
                if ((i32(frame.sp + v337 + 0x514) != 1 ? 0 : v331) != 0) {
                    i32(0x3E5B7C) = call(f_00190508, 0x376A80, 1);
                    v350 = 0x42CDB0 /* "eve_win" */;
                    goto L376A98;
                }
            }
            v350 = 0x42CDB8 /* "eve_lose" */;
L376A98:
            call(f_001F0D88, 0x376AA0, v350);
            call(f_0022DA48, 0x376AA8);
        }
        i32(v74 + 0xC) = 0;
        i32(v74 + 4) = 5;
        i32(v74 + 0x10) = 0;
        v363 = i32(frame.sp + 0xAA0);
        i32(v75 + 4) = 5;
        i32(v75 + 0x10) = 0;
        i32(v75 + 0xC) = 0;
        i32(v74 + 8) = v363;
        v371 = i32(frame.sp + 0xAB8);
        i32(v76 + 4) = 5;
        i32(v76 + 0x10) = 0;
        i32(v76 + 0xC) = 0;
        i32(v75 + 8) = v371;
        i32(v76 + 8) = i32(frame.sp + 0xAD0);
        v384 = i32(frame.sp + 0xAF4);
        i32(v384 + 4) = 5;
        i32(frame.sp + 0x59C) = 0x42D1E8 /* "kmult" */;
        i32(v384 + 0x10) = 0;
        i32(v384 + 0xC) = 0;
        i32(v384 + 8) = i32(frame.sp + 0xB04);
        v392 = i32(frame.sp + 0xB00);
        i32(v392 + 0x10) = 0;
        i32(v392 + 8) = i32(frame.sp + 0xAD4);
        v397 = i32(frame.sp + 0xB00);
        i32(v397 + 4) = 3;
        i32(v397 + 0xC) = 8;
        i32(i32(frame.sp + 0xA84) + 8) = i32(frame.sp + 0xAE0);
        v402 = i32(frame.sp + 0xA84);
        i32(v402 + 0x10) = 0;
        i32(v402 + 4) = 3;
        i32(frame.sp + 0x628) = 0x42D240 /* "exit" */;
        i32(i32(frame.sp + 0xA84) + 0xC) = 0x10;
        i32(frame.sp + 0x524) = 0x42D1B0 /* "kill_pts" */;
        i32(frame.sp + 0x560) = 0x42D1D0 /* "hits" */;
        i32(frame.sp + 0x574) = 0x42D1D8 /* "hmult" */;
        i32(frame.sp + 0x650) = 0x42D250 /* "standings" */;
        v412 = i32(frame.sp + 0xA90);
        i32(frame.sp + 0x63C) = 0x42D248 /* "restart" */;
        i32(frame.sp + 0x538) = 0x42D1C0 /* "hit_pts" */;
        i32(frame.sp + 0x54C) = 0x42D1C8 /* "rep_pts" */;
        i32(frame.sp + 0x588) = 0x42D1E0 /* "kills" */;
        v415 = i32(frame.sp + 0xA9C);
        i32(v412 + 8) = i32(frame.sp + 0xAF0);
        i32(frame.sp + 0x510) = 0;
        i32(v412 + 4) = 3;
        i32(v412 + 0xC) = 8;
        i32(v412 + 0x10) = 0;
        v416 = i32(frame.sp + 0xA98);
        i32(v416 + 4) = 3;
        i32(v416 + 0xC) = 0x10;
        i32(v416 + 0x10) = 0;
        v417 = i32(frame.sp + 0xAA8);
        i32(v417 + 0x10) = 0;
        v418 = i32(frame.sp + 0xAFC);
        i32(v417 + 4) = 3;
        i32(v417 + 0xC) = 8;
        i32(v416 + 8) = v418;
        v419 = i32(frame.sp + 0xAB0);
        i32(v419 + 0x10) = 0;
        i32(v417 + 8) = i32(frame.sp + 0xB0C);
        i32(v419 + 4) = 3;
        i32(v419 + 0xC) = 8;
        v421 = i32(frame.sp + 0xAB4);
        i32(v421 + 0xC) = 8;
        i32(v421 + 0x10) = 0;
        v422 = i32(frame.sp + 0xA8C);
        i32(v421 + 4) = 3;
        i32(v419 + 8) = v422;
        v423 = i32(frame.sp + 0xAC0);
        i32(v423 + 0xC) = 0xA;
        i32(v423 + 0x10) = 0;
        v424 = i32(frame.sp + 0xA80);
        i32(v423 + 4) = 3;
        i32(v421 + 8) = v424;
        v425 = i32(frame.sp + 0xAC4);
        i32(v425 + 0xC) = 0x40;
        v426 = i32(frame.sp + 0xA94);
        i32(v425 + 4) = 3;
        i32(v423 + 8) = v426;
        i32(v425 + 0x10) = 0;
        i32(frame.sp + 0x600) = 0x42D228 /* "eve_name" */;
        v428 = i32(frame.sp + 0xAC8);
        i32(frame.sp + 0x5B0) = 0x42D1F0 /* "tot_pts" */;
        i32(frame.sp + 0x5C4) = 0x42D1F8 /* "eve_winnings" */;
        i32(frame.sp + 0x5D8) = 0x42D208 /* "hit_bonus" */;
        i32(frame.sp + 0x5EC) = 0x42D218 /* "tot_winnings" */;
        i32(v428 + 4) = 3;
        i32(frame.sp + 0x614) = 0x42D238 /* "finish" */;
        i32(v425 + 8) = i32(frame.sp + 0xAA4);
        i32(v428 + 8) = i32(frame.sp + 0xB08);
        i32(v428 + 0xC) = 0x80;
        i32(v428 + 0x10) = 0;
        v432 = i32(frame.sp + 0xADC);
        i32(v432 + 0xC) = 0x28;
        i32(v432 + 0x10) = 0;
        i32(v432 + 4) = 0;
        i32(v432 + 8) = 0;
        v433 = i32(frame.sp + 0xAE8);
        i32(v433 + 0xC) = 0x27;
        i32(v433 + 0x10) = 0;
        i32(v433 + 4) = 0;
        i32(v433 + 8) = 0;
        v434 = i32(frame.sp + 0xAF8);
        i32(v434 + 0xC) = 0x2E;
        i32(v434 + 0x10) = 0;
        i32(v434 + 4) = 0;
        i32(v434 + 8) = 0;
        v437 = u64(0x4DDB28);
        v438 = i32(0x4DDB30);
        u64(frame.sp + 0x664) = u64(0x4DDB20);
        u64(frame.sp + 0x66C) = v437;
        i32(frame.sp + 0x674) = v438;
        call(f_003A5FD0, 0x376D64, v415, 0, 0x14);
        i32(frame.sp + 0x6A0) = 0x42D260 /* "evesum.lyt" */;
        i32(frame.sp + 0x6A4) = v74;
        u64(frame.sp + 0x680) = u64(frame.sp + 0x6A0);
        u64(frame.sp + 0x688) = u64(frame.sp + 0x6A8);
        i32(frame.sp + 0x690) = i32(frame.sp + 0x6B0);
        v451 = call(f_00270C10, 0x376DAC, i32(frame.sp + 0xA88), -999, -999, 3);
        i32(0x3E5BF8) = 0;
        v456 = call(f_002DE250, 0x376DBC);
        v459 = i32(frame.sp + 0xAAC);
        if (v456 != 0) {
            v460 = -1;
            call(f_00120D10, 0x376DCC, v459);
            v465 = call(f_0012A2D8, 0x376DD4, 0);
            v468 = i32(frame.sp + 0x9A0);
            v470 = i32(v465 + 4);
            if (v468 > 0) {
                k = 1;
                if (i32(frame.sp + 0x7C0) != v470) {
                    for (;;) {
                        v474 = i32(frame.sp + 0xAAC);
                        if (k >= v468) break;
                        if (i32(v474 + k * 0x10) == v470) {
                            v460 = k;
                            break;
                        }
                        ++k;
                    }
                } else {
                    v460 = 0;
                }
            }
            v479 = call(f_0012A270, 0x376E24);
            v485 = v460 * 0x10;
            if (v479 == 1) if ((i32(frame.sp + v485 + 0x7C4) != 1 ? 0 : v479) != 0) call(f_00190508, 0x376E58, i32(0x3E5B7C));
            call(f_0022DA38, 0x376E60);
        }
        call(f_0037AC30, 0x376E6C, i32(frame.sp + 0xAA0), 2);
        call(f_0037BBD0, 0x376E78, i32(frame.sp + 0xB04), 2);
        call(f_0037BBD0, 0x376E84, i32(frame.sp + 0xAD0), 2);
        call(f_0037BBD0, 0x376E90, i32(frame.sp + 0xAB8), 2);
        v17 = v451;
    }
    return ret(v17);
}
DECOMP_PORT(00376348, 0)

// ResultsRestartCheck
static void decomp_00376EC8(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_002DE250, 0x376ED8);
    if (v3 != 0) return ret(v3);
    call(f_00271420, 0x376EE8, 1);
    return tail(frame, f_00271500, 1);
}
DECOMP_PORT(00376EC8, 0)

// EveResultsScreen
static void decomp_00376F00(void) {
    Frame frame(0x9C0);
    int32_t v256;
    int32_t v260;
    int32_t i;
    int32_t v8;
    int32_t v264;
    int32_t v265;
    int32_t v267;
    int32_t v268;
    int32_t v269;
    uint64_t v272;
    int32_t v273;
    int32_t v31;
    int32_t v290;
    int32_t v294;
    int32_t v297;
    int32_t v298;
    int32_t v43;
    int32_t v303;
    int32_t v306;
    int32_t v308;
    int32_t k;
    int32_t v312;
    int32_t v317;
    int32_t v62;
    int32_t v63;
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    int32_t v323;
    int32_t v81;
    int32_t v82;
    int32_t v339;
    int32_t v85;
    int32_t v90;
    int32_t v108;
    int32_t v133;
    int32_t v142;
    int32_t v161;
    uint64_t v162;
    int32_t v166;
    int32_t v175;
    int32_t v178;
    int32_t v179;
    int32_t v184;
    int32_t v187;
    int32_t v189;
    int32_t j;
    int32_t v194;
    int32_t v199;
    int32_t v205;
    int32_t v218;
    int32_t v233;
    int32_t v240;
    int32_t v249;
    int32_t v255;
    i = 0;
    v8 = 0;
    call(f_00120D10, 0x376F3C, frame.sp);
    call(f_003A6130, 0x376F54, frame.sp, i32(frame.sp + 0x1E0), 0x10, 0x37A258);
    i32(frame.sp + 0x8E4) = 0;
    i32(frame.sp + 0x8E0) = frame.sp + 0x200;
    v31 = i32(0x42D278);
    u64(frame.sp + 0x1F0) = u64(0x42D270);
    i32(frame.sp + 0x1F8) = v31;
    call(f_00273E88, 0x376F94, i32(frame.sp + 0x8E0), i32(frame.sp + 0x1E0), 3, frame.sp + 0x1F0);
    i32(0x3E5B90) = i32(frame.sp + 0x8E0);
    f32(0x3E5B94) = f32(kRaceClock);
    v43 = call(f_0013D460, 0x376FB4);
    if (i32(frame.sp + 0x1E0) <= 0) {
        i32(frame.sp + 0x914) = frame.sp + 0x270;
        i32(frame.sp + 0x8F8) = frame.sp + 0x370;
        i32(frame.sp + 0x8FC) = frame.sp + 0x380;
        i32(frame.sp + 0x8F4) = v43 < 2;
        i32(frame.sp + 0x904) = frame.sp + 0x398;
        v62 = frame.sp + 0x384;
        i32(frame.sp + 0x908) = frame.sp + 0x3AC;
        i32(frame.sp + 0x910) = frame.sp + 0x3C0;
        i32(frame.sp + 0x918) = frame.sp + 0x3D4;
        i32(frame.sp + 0x91C) = frame.sp + 0x3E8;
        i32(frame.sp + 0x8E8) = frame.sp + 0x3FC;
        i32(frame.sp + 0x8EC) = frame.sp + 0x410;
        i32(frame.sp + 0x90C) = frame.sp + 0x460;
        i32(frame.sp + 0x900) = frame.sp + 0x440;
        i32(frame.sp + 0x8F0) = frame.sp + 0x630;
        v142 = i32(frame.sp + 0x8F4);
    } else {
        i32(frame.sp + 0x8F4) = v43 < 2;
        i32(frame.sp + 0x914) = frame.sp + 0x270;
        i32(frame.sp + 0x8F8) = frame.sp + 0x370;
        i32(frame.sp + 0x8FC) = frame.sp + 0x380;
        i32(frame.sp + 0x904) = frame.sp + 0x398;
        i32(frame.sp + 0x908) = frame.sp + 0x3AC;
        i32(frame.sp + 0x910) = frame.sp + 0x3C0;
        v62 = frame.sp + 0x384;
        i32(frame.sp + 0x918) = frame.sp + 0x3D4;
        i32(frame.sp + 0x91C) = frame.sp + 0x3E8;
        i32(frame.sp + 0x8E8) = frame.sp + 0x3FC;
        i32(frame.sp + 0x8EC) = frame.sp + 0x410;
        i32(frame.sp + 0x90C) = frame.sp + 0x460;
        i32(frame.sp + 0x900) = frame.sp + 0x440;
        i32(frame.sp + 0x8F0) = frame.sp + 0x630;
        v63 = 0;
        for (;;) {
            v64 = 0;
            if (v43 <= 0) {
                v66 = v8 + 1;
            } else {
                v65 = v8 * 0x10;
                v66 = v8 + 1;
                v67 = frame.sp + v65;
                for (;;) {
                    if (call(f_0012A220, 0x37705C, i32(v67), v63) != 0) {
                        v64 = 1;
                        i32(frame.sp + 0x8E4) = i32(frame.sp + v65 + 4);
                    }
                    ++v63;
                    v67 = frame.sp + v65;
                    if (v63 >= v43) break;
                }
            }
            if (v43 == 1) {
                v82 = v8 * 0x10;
            } else {
                v81 = i32(frame.sp + 0x1E0);
                if (v64 != 1) goto L377160;
                v82 = v8 * 0x10;
            }
            v85 = i32(frame.sp + 0x8F4);
            v90 = v85 == 0 ? 0 : v64;
            call(f_003A7068, 0x3770D4, frame.sp + 0x230, 0x42CC50, i32(frame.sp + v82 + 4), v85);
            call(f_00274268, 0x3770EC, i32(frame.sp + 0x8E0), i, 0, frame.sp + 0x230, v90);
            v108 = call(f_0012A560, 0x377100, i32(frame.sp + v82));
            call(f_003A7068, 0x377110, frame.sp + 0x230, 0x42D280, v108 + 8);
            call(f_00274268, 0x377128, i32(frame.sp + 0x8E0), i, 1, frame.sp + 0x230, v90);
            call(f_003A7068, 0x377140, frame.sp + 0x230, 0x42CC50, i32(frame.sp + v82 + 8));
            v133 = i;
            ++i;
            call(f_00274268, 0x37715C, i32(frame.sp + 0x8E0), v133, 2, frame.sp + 0x230, v90);
            v81 = i32(frame.sp + 0x1E0);
L377160:
            v8 = v66;
            v63 = 0;
            if (v8 >= v81) {
                v142 = i32(frame.sp + 0x8F4);
                break;
            }
        }
    }
    if (v142 != 0) {
        v166 = call(f_0011D750, 0x37722C, i32(frame.sp + 0x8E4), i32(frame.sp + 0x8F8));
        call(f_003A7068, 0x37723C, i32(frame.sp + 0x914), 0x42D180 /* "You Finished %s in the Eve" */, v166);
    } else {
        v161 = u16(0x42D298);
        v162 = u64(0x42D290 /* "e Results" */);
        u64(frame.sp + 0x270) = u64(0x42D288 /* "Final Eve Results" */);
        u64(frame.sp + 0x278) = v162;
        i16(frame.sp + 0x280) = v161;
    }
    v175 = call(f_002DE250, 0x377244);
    v178 = i32(frame.sp + 0x8FC);
    if (v175 != 0) {
        v179 = -1;
        call(f_00120D10, 0x377254, v178);
        v184 = call(f_0012A2D8, 0x37725C, 0);
        v187 = i32(frame.sp + 0x560);
        v189 = i32(v184 + 4);
        if (v187 > 0) {
            if (i32(frame.sp + 0x380) != v189) {
                j = 1;
                for (;;) {
                    v194 = i32(frame.sp + 0x8FC);
                    if (j >= v187) break;
                    if (i32(v194 + j * 0x10) == v189) {
                        v179 = j;
                        break;
                    }
                    ++j;
                }
            } else {
                v179 = 0;
            }
        }
        v199 = call(f_0012A270, 0x3772B8);
        v205 = v179 * 0x10;
        if (v199 == 1) {
            if ((i32(v62 + v205) != 1 ? 0 : v199) != 0) {
                i32(0x3E5B7C) = call(f_00190508, 0x3772EC, 1);
                v218 = 0x42CDB0 /* "eve_win" */;
                goto L377304;
            }
        }
        v218 = 0x42CDB8 /* "eve_lose" */;
L377304:
        call(f_001F0D88, 0x37730C, v218);
        call(f_0022DA48, 0x377314);
    }
    i32(i32(frame.sp + 0x8F8) + 4) = 3;
    v233 = i32(frame.sp + 0x8F8);
    i32(v233 + 0xC) = 0x100;
    v240 = i32(frame.sp + 0x914);
    i32(v233 + 0x10) = 0;
    i32(v62 + 4) = 0xD;
    i32(v62 + 0x10) = 0;
    i32(v62 + 0xC) = 0;
    i32(v233 + 8) = v240;
    i32(v62 + 8) = i32(frame.sp + 0x8E0);
    v249 = i32(frame.sp + 0x904);
    i32(v249 + 0xC) = 1;
    i32(v249 + 4) = 0xD;
    i32(v249 + 0x10) = 0;
    v255 = i32(frame.sp + 0x8E0);
    i32(v249 + 8) = v255;
    v256 = i32(frame.sp + 0x908);
    i32(v256 + 4) = 0xD;
    i32(v256 + 0xC) = 2;
    i32(v256 + 0x10) = 0;
    i32(v256 + 8) = v255;
    v260 = i32(frame.sp + 0x910);
    i32(v260 + 0xC) = 0x2F;
    i32(v260 + 0x10) = 0;
    v264 = i32(frame.sp + 0x90C);
    i32(v260 + 4) = 0;
    i32(v260 + 8) = 0;
    v265 = i32(frame.sp + 0x918);
    i32(v265 + 0xC) = 0x27;
    i32(v265 + 0x10) = 0;
    i32(v265 + 4) = 0;
    i32(v265 + 8) = 0;
    i32(frame.sp + 0x3E8) = 0x42D240 /* "exit" */;
    v267 = i32(frame.sp + 0x91C);
    i32(frame.sp + 0x3D4) = 0x42D248 /* "restart" */;
    i32(frame.sp + 0x370) = 0x42D238 /* "finish" */;
    i32(frame.sp + 0x384) = 0x42D2A0 /* "pos_column" */;
    i32(frame.sp + 0x398) = 0x42D2B0 /* "name_column" */;
    i32(frame.sp + 0x3AC) = 0x42D2C0 /* "points_column" */;
    i32(frame.sp + 0x3C0) = 0x42D2D0 /* "summary" */;
    i32(v267 + 4) = 0;
    i32(v267 + 8) = 0;
    i32(v267 + 0xC) = 0x28;
    i32(v267 + 0x10) = 0;
    v268 = i32(frame.sp + 0x8E8);
    i32(v268 + 0x10) = 0;
    i32(v268 + 4) = 8;
    i32(v268 + 0xC) = 0;
    i32(v268 + 8) = 0x376EC8;
    v269 = i32(frame.sp + 0x8EC);
    i32(v269 + 4) = 8;
    i32(frame.sp + 0x410) = 0x42C990;
    i32(v269 + 0xC) = 2;
    i32(v269 + 8) = 0x374E70;
    i32(v269 + 0x10) = 0;
    i32(frame.sp + 0x3FC) = 0x42C990;
    v272 = u64(0x4DDB28);
    v273 = i32(0x4DDB30);
    u64(frame.sp + 0x424) = u64(0x4DDB20);
    u64(frame.sp + 0x42C) = v272;
    i32(frame.sp + 0x434) = v273;
    call(f_003A5FD0, 0x3774AC, v264, 0, 0x14);
    i32(frame.sp + 0x460) = 0x42D2D8 /* "endeve.lyt" */;
    i32(frame.sp + 0x464) = i32(frame.sp + 0x8F8);
    i32(frame.sp + 0x468) = 0x37A268;
    u64(frame.sp + 0x440) = u64(frame.sp + 0x460);
    u64(frame.sp + 0x448) = u64(frame.sp + 0x468);
    i32(frame.sp + 0x450) = i32(frame.sp + 0x470);
    v290 = call(f_00270C10, 0x377508, i32(frame.sp + 0x900), -999, -999, 3);
    v294 = call(f_002DE250, 0x377510);
    v297 = i32(frame.sp + 0x8F0);
    if (v294 != 0) {
        v298 = -1;
        call(f_00120D10, 0x377520, v297);
        v303 = call(f_0012A2D8, 0x377528, 0);
        v306 = i32(frame.sp + 0x810);
        v308 = i32(v303 + 4);
        if (v306 > 0) {
            k = 1;
            if (i32(frame.sp + 0x630) != v308) {
                for (;;) {
                    v312 = i32(frame.sp + 0x8F0);
                    if (k >= v306) break;
                    if (i32(v312 + k * 0x10) == v308) {
                        v298 = k;
                        break;
                    }
                    ++k;
                }
            } else {
                v298 = 0;
            }
        }
        v317 = call(f_0012A270, 0x37757C);
        v323 = v298 * 0x10;
        if (v317 == 1) if ((i32(frame.sp + v323 + 0x634) != 1 ? 0 : v317) != 0) call(f_00190508, 0x3775B0, i32(0x3E5B7C));
        call(f_0022DA38, 0x3775B8);
    }
    v339 = i32(frame.sp + 0x8E0);
    i32(0x3E5B90) = 0;
    call(f_002740B0, 0x3775CC, v339, 2);
    return ret(v290);
}
DECOMP_PORT(00376F00, 0)

// EveResultsPodium
static void decomp_00377600(void) {
    Frame frame(0x730);
    int32_t v259;
    int32_t v265;
    int32_t v266;
    int32_t v267;
    int32_t v13;
    int32_t v270;
    int32_t v273;
    int32_t v276;
    int32_t v279;
    int32_t v281;
    int32_t v283;
    int32_t v285;
    int32_t v286;
    int32_t v287;
    int32_t v288;
    int32_t v289;
    int32_t v290;
    int32_t v291;
    int32_t v292;
    int32_t v293;
    int32_t v294;
    int32_t v295;
    int32_t v299;
    int32_t v301;
    int32_t v302;
    int32_t v303;
    uint64_t v307;
    int32_t v308;
    int32_t v323;
    int32_t v326;
    int32_t v329;
    int32_t v330;
    int32_t v75;
    int32_t v76;
    int32_t v77;
    int32_t v78;
    int32_t v86;
    int32_t v344;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    int32_t i;
    int32_t v94;
    int32_t v95;
    int32_t v106;
    int32_t v362;
    int32_t v108;
    int32_t v109;
    int32_t v377;
    int32_t v140;
    int32_t v143;
    int32_t v144;
    int32_t v145;
    int32_t v157;
    int32_t v163;
    int32_t v165;
    int32_t v170;
    int32_t v172;
    int32_t v175;
    int32_t v182;
    int32_t v183;
    int32_t v186;
    int32_t v189;
    int32_t v190;
    int32_t v191;
    int32_t v193;
    int32_t v195;
    int32_t v196;
    int32_t v199;
    int32_t v201;
    int32_t v203;
    int32_t v213;
    int32_t v220;
    int32_t v233;
    int32_t v239;
    int32_t v242;
    int32_t v245;
    int32_t v247;
    int32_t v252;
    v13 = 0;
    call(f_00120D10, 0x377638, frame.sp);
    call(f_003A6130, 0x377650, frame.sp, i32(frame.sp + 0x1E0), 0x10, 0x37A258);
    i32(frame.sp + 0x5CC) = frame.sp + 0x370;
    i32(frame.sp + 0x630) = frame.sp + 0x310;
    i32(frame.sp + 0x65C) = frame.sp + 0x330;
    i32(frame.sp + 0x678) = frame.sp + 0x350;
    i32(frame.sp + 0x614) = frame.sp + 0x2F0;
    i32(frame.sp + 0x5EC) = frame.sp + 0x1F0;
    i32(frame.sp + 0x634) = frame.sp + 0x240;
    i32(frame.sp + 0x650) = frame.sp + 0x250;
    i32(frame.sp + 0x670) = frame.sp + 0x270;
    i32(frame.sp + 0x5D8) = frame.sp + 0x380;
    i32(frame.sp + 0x5E8) = frame.sp + 0x394;
    i32(frame.sp + 0x5FC) = frame.sp + 0x3A8;
    i32(frame.sp + 0x608) = frame.sp + 0x3BC;
    i32(frame.sp + 0x618) = frame.sp + 0x3D0;
    i32(frame.sp + 0x62C) = frame.sp + 0x3E4;
    i32(frame.sp + 0x63C) = frame.sp + 0x244;
    i32(frame.sp + 0x64C) = frame.sp + 0x3F8;
    i32(frame.sp + 0x600) = frame.sp + 0x203;
    i32(frame.sp + 0x664) = frame.sp + 0x40C;
    i32(frame.sp + 0x684) = frame.sp + 0x28F;
    i32(frame.sp + 0x674) = frame.sp + 0x420;
    i32(frame.sp + 0x658) = frame.sp + 0x256;
    i32(frame.sp + 0x680) = frame.sp + 0x434;
    i32(frame.sp + 0x5D0) = frame.sp + 0x448;
    i32(frame.sp + 0x640) = frame.sp + 0x248;
    i32(frame.sp + 0x5E0) = frame.sp + 0x45C;
    i32(frame.sp + 0x60C) = frame.sp + 0x216;
    i32(frame.sp + 0x5F0) = frame.sp + 0x470;
    i32(frame.sp + 0x5DC) = frame.sp + 0x2AE;
    i32(frame.sp + 0x604) = frame.sp + 0x484;
    i32(frame.sp + 0x660) = frame.sp + 0x25C;
    i32(frame.sp + 0x610) = frame.sp + 0x498;
    i32(frame.sp + 0x624) = frame.sp + 0x4AC;
    i32(frame.sp + 0x644) = frame.sp + 0x24C;
    i32(frame.sp + 0x5D4) = frame.sp + 0x524;
    i32(frame.sp + 0x5E4) = frame.sp + 0x538;
    i32(frame.sp + 0x638) = frame.sp + 0x4C0;
    i32(frame.sp + 0x61C) = frame.sp + 0x229;
    i32(frame.sp + 0x654) = frame.sp + 0x4D4;
    i32(frame.sp + 0x5F4) = frame.sp + 0x2CD;
    i32(frame.sp + 0x66C) = frame.sp + 0x4E8;
    i32(frame.sp + 0x668) = frame.sp + 0x262;
    i32(frame.sp + 0x67C) = frame.sp + 0x4FC;
    i32(frame.sp + 0x688) = frame.sp + 0x510;
    i32(frame.sp + 0x5F8) = frame.sp + 0x54C;
    i32(frame.sp + 0x648) = frame.sp + 0x5A0;
    i32(frame.sp + 0x620) = frame.sp + 0x580;
    v75 = i32(frame.sp + 0x614);
    i32(v75 + 0x10) = 0;
    i32(v75 + 0x14) = 0x42D630;
    i32(v75 + 0x18) = -1;
    i32(v75 + 0x1C) = 0;
    v76 = i32(frame.sp + 0x630);
    i32(v76 + 0x14) = 0x42D630;
    i32(v76 + 0x18) = -1;
    i32(v76 + 0x10) = 0;
    i32(v76 + 0x1C) = 0;
    v77 = i32(frame.sp + 0x65C);
    i32(v77 + 0x14) = 0x42D630;
    i32(v77 + 0x18) = -1;
    i32(v77 + 0x10) = 0;
    i32(v77 + 0x1C) = 0;
    v78 = i32(frame.sp + 0x678);
    i32(v78 + 0x14) = 0x42D630;
    i32(v78 + 0x18) = -1;
    i32(v78 + 0x10) = 0;
    i32(v78 + 0x1C) = 0;
    call(f_003A5FD0, 0x377834, i32(frame.sp + 0x5CC), 0, 0x10);
    v86 = 0;
    if (i32(frame.sp + 0x1E0) <= 0) {
        v163 = v13;
        v165 = v163 * 0x20;
    } else {
        i32(frame.sp + 0x5C4) = frame.sp + 8;
        i32(frame.sp + 0x5C0) = frame.sp + 0x202;
        i32(frame.sp + 0x5C8) = frame.sp + 0x28E;
        v90 = i32(frame.sp + 0x5C4);
        for (;;) {
            v91 = v86 * 0x10;
            v92 = i32(frame.sp + 0x5CC);
            i = 0;
            v94 = v90 + v91;
            v95 = frame.sp + v91;
            i32(frame.sp + 0x628) = v86 + 1;
            for (;;) {
                if (call(f_0012A220, 0x37788C, i32(v95), i) != 0) {
                    i32(v92) = 1;
                    v106 = v13 * 0x13;
                    v108 = v13 + 1;
                    v109 = call(f_00119428, 0x3778AC, i);
                    call(f_003A7C70, 0x3778C0, i32(frame.sp + 0x5EC) + v106, v109, 0x12);
                    i8(i32(frame.sp + 0x5C0) + v106) = 0;
                    call(f_0011D750, 0x3778E0, v108, i32(frame.sp + 0x634) + v13 * 4);
                    call(f_003A7068, 0x377900, i32(frame.sp + 0x650) + v13 * 6, 0x42CC50, i32(v94));
                    v140 = call(f_00201FF0, 0x377908, i32(v95));
                    v143 = i32(frame.sp + 0x670);
                    if (v140 == 0) {
                        v144 = v13 * 0x20;
                        i8(i32(frame.sp + 0x670) + (v144 - v13)) = 0;
                    } else {
                        v144 = v13 * 0x20;
                        v145 = v144 - v13;
                        call(f_003A7C70, 0x377928, v143 + v145, v140, 0x1E);
                        i8(i32(frame.sp + 0x5C8) + v145) = 0;
                    }
                    v157 = v144 + frame.sp;
                    v13 = v108;
                    i32(v157 + 0x308) = v86;
                    i32(v157 + 0x30C) = 1;
                }
                ++i;
                v92 += 4;
                if (i >= 4) {
                    v86 = i32(frame.sp + 0x628);
                    if (v86 < i32(frame.sp + 0x1E0)) {
                        v90 = i32(frame.sp + 0x5C4);
                        break;
                    }
                    v163 = v13;
                    v165 = v163 * 0x20;
                    if (v163 >= 4) goto L377B3C;
                    goto L377998;
                }
            }
        }
    }
L377998:
    v170 = frame.sp + v165 + 0x2F0;
    v172 = (0 - v163) & 3;
    v175 = v163 * 4 + i32(frame.sp + 0x634);
    v182 = i32(frame.sp + 0x5EC) + v163 * 0x13;
    v183 = v165 - v163 + i32(frame.sp + 0x670);
    v186 = i32(frame.sp + 0x650) + v163 * 6;
    if (v172 != 0) {
        i8(v183) = 0;
        if (v172 >= 2) {
            if (v172 >= 3) {
                v189 = v163 + 1;
                i8(v186) = 0;
                v163 = v189;
                i8(v175) = 0;
                v186 += 6;
                i8(v182) = 0;
                v175 += 4;
                i32(v170 + 0x1C) = 0;
                v182 += 0x13;
                i32(v170 + 0x18) = v189;
                v183 += 0x1F;
                v170 += 0x20;
                i8(v183) = 0;
            }
            v190 = v163 + 1;
            i8(v186) = 0;
            v163 = v190;
            i8(v175) = 0;
            v186 += 6;
            i8(v182) = 0;
            v175 += 4;
            i32(v170 + 0x1C) = 0;
            v182 += 0x13;
            i32(v170 + 0x18) = v190;
            v183 += 0x1F;
            v170 += 0x20;
            i8(v183) = 0;
        }
        v191 = v163 + 1;
        i8(v186) = 0;
        v163 = v191;
        i8(v175) = 0;
        v186 += 6;
        i8(v182) = 0;
        v175 += 4;
        i32(v170 + 0x1C) = 0;
        v182 += 0x13;
        i32(v170 + 0x18) = v191;
        v183 += 0x1F;
        v170 += 0x20;
        if (v163 >= 4) goto L377B3C;
    }
    for (;;) {
        i8(v183) = 0;
        v193 = v163 + 1;
        i8(v186) = 0;
        i8(v175) = 0;
        v195 = v170 + 0x20;
        i8(v182) = 0;
        v196 = v170 + 0x40;
        i32(v170 + 0x18) = v193;
        i32(v170 + 0x1C) = 0;
        i8(v183 + 0x1F) = 0;
        v199 = v170 + 0x60;
        i8(v186 + 6) = 0;
        v163 = v193 + 3;
        i8(v175 + 4) = 0;
        v170 += 0x80;
        i8(v182 + 0x13) = 0;
        i32(v195 + 0x18) = v193 + 1;
        i32(v195 + 0x1C) = 0;
        i8(v183 + 0x3E) = 0;
        i8(v186 + 0xC) = 0;
        i8(v175 + 8) = 0;
        i8(v182 + 0x26) = 0;
        i32(v196 + 0x18) = v193 + 2;
        i32(v196 + 0x1C) = 0;
        i8(v183 + 0x5D) = 0;
        i8(v186 + 0x12) = 0;
        v183 += 0x7C;
        i8(v175 + 0xC) = 0;
        v186 += 0x18;
        i8(v182 + 0x39) = 0;
        v175 += 0x10;
        i32(v199 + 0x18) = v193 + 3;
        v182 += 0x4C;
        i32(v199 + 0x1C) = 0;
        if (v163 >= 4) break;
    }
L377B3C:
    v201 = i32(frame.sp + 0x634);
    v203 = i32(frame.sp + 0x5D8);
    i32(v203 + 4) = 3;
    i32(v203 + 0xC) = 3;
    i32(v203 + 0x10) = 0;
    i32(v203 + 8) = v201;
    v213 = i32(frame.sp + 0x5E8);
    i32(v213 + 0x10) = 0;
    v220 = i32(frame.sp + 0x5EC);
    i32(v213 + 4) = 3;
    i32(v213 + 8) = v220;
    i32(i32(frame.sp + 0x5E8) + 0xC) = 0x12;
    v233 = i32(frame.sp + 0x5FC);
    i32(v233 + 0x10) = 0;
    v239 = i32(frame.sp + 0x670);
    i32(v233 + 4) = 3;
    i32(v233 + 0xC) = 0x1E;
    i32(v233 + 8) = v239;
    v242 = i32(frame.sp + 0x608);
    i32(v242 + 0x10) = 0;
    v245 = i32(frame.sp + 0x650);
    i32(v242 + 4) = 3;
    i32(v242 + 0xC) = 5;
    i32(v242 + 8) = v245;
    v247 = i32(frame.sp + 0x618);
    i32(v247 + 0x10) = 0;
    i32(frame.sp + 0x4AC) = 0x42D360 /* "#place4" */;
    i32(v247 + 4) = 5;
    i32(v247 + 0xC) = 0;
    i32(v247 + 8) = i32(frame.sp + 0x614);
    v252 = i32(frame.sp + 0x62C);
    i32(v252 + 8) = i32(frame.sp + 0x63C);
    i32(v252 + 0x10) = 0;
    i32(v252 + 4) = 3;
    i32(v252 + 0xC) = 3;
    i32(frame.sp + 0x524) = 0x42D248 /* "restart" */;
    v259 = i32(frame.sp + 0x64C);
    i32(frame.sp + 0x380) = 0x42D2E8 /* "#place1" */;
    i32(frame.sp + 0x394) = 0x42D2F0 /* "#name1" */;
    i32(frame.sp + 0x3A8) = 0x42D2F8 /* "#title1" */;
    i32(frame.sp + 0x3BC) = 0x42D300 /* "#points1" */;
    i32(frame.sp + 0x3E4) = 0x42D310 /* "#place2" */;
    i32(frame.sp + 0x3F8) = 0x42D318 /* "#name2" */;
    i32(v259 + 8) = i32(frame.sp + 0x600);
    i32(frame.sp + 0x3D0) = 0;
    v265 = i32(frame.sp + 0x648);
    i32(v259 + 4) = 3;
    i32(v259 + 0xC) = 0x12;
    v266 = i32(frame.sp + 0x5CC);
    i32(v259 + 0x10) = 0;
    v267 = i32(frame.sp + 0x664);
    i32(v267 + 4) = 3;
    i32(v267 + 0xC) = 0x1E;
    i32(v267 + 0x10) = 0;
    i32(i32(frame.sp + 0x674) + 0x10) = 0;
    i32(v267 + 8) = i32(frame.sp + 0x684);
    v270 = i32(frame.sp + 0x674);
    i32(v270 + 4) = 3;
    i32(v270 + 0xC) = 5;
    i32(i32(frame.sp + 0x680) + 0x10) = 0;
    i32(v270 + 8) = i32(frame.sp + 0x658);
    v273 = i32(frame.sp + 0x680);
    i32(v273 + 4) = 5;
    i32(v273 + 0xC) = 0;
    i32(i32(frame.sp + 0x5D0) + 0x10) = 0;
    i32(v273 + 8) = i32(frame.sp + 0x630);
    v276 = i32(frame.sp + 0x5D0);
    i32(v276 + 4) = 3;
    i32(v276 + 0xC) = 3;
    i32(i32(frame.sp + 0x5E0) + 0x10) = 0;
    i32(v276 + 8) = i32(frame.sp + 0x640);
    v279 = i32(frame.sp + 0x5E0);
    i32(v279 + 4) = 3;
    i32(v279 + 0xC) = 0x12;
    i32(v279 + 8) = i32(frame.sp + 0x60C);
    v281 = i32(frame.sp + 0x5F0);
    i32(v281 + 4) = 3;
    i32(v281 + 0xC) = 0x1E;
    i32(v281 + 0x10) = 0;
    i32(frame.sp + 0x470) = 0x42D348 /* "#title3" */;
    i32(frame.sp + 0x484) = 0x42D350 /* "#points3" */;
    i32(frame.sp + 0x40C) = 0x42D320 /* "#title2" */;
    i32(frame.sp + 0x420) = 0x42D328 /* "#points2" */;
    i32(frame.sp + 0x448) = 0x42D338 /* "#place3" */;
    i32(frame.sp + 0x45C) = 0x42D340 /* "#name3" */;
    i32(v281 + 8) = i32(frame.sp + 0x5DC);
    i32(frame.sp + 0x434) = 0;
    v283 = i32(frame.sp + 0x604);
    i32(v283 + 4) = 3;
    i32(v283 + 8) = i32(frame.sp + 0x660);
    i32(v283 + 0xC) = 5;
    i32(v283 + 0x10) = 0;
    v285 = i32(frame.sp + 0x610);
    i32(v285 + 4) = 5;
    i32(v285 + 0x10) = 0;
    i32(v285 + 0xC) = 0;
    v286 = i32(frame.sp + 0x624);
    i32(v286 + 0x10) = 0;
    v287 = i32(frame.sp + 0x65C);
    i32(v286 + 4) = 3;
    i32(v286 + 0xC) = 3;
    i32(v285 + 8) = v287;
    v288 = i32(frame.sp + 0x638);
    i32(v288 + 0xC) = 0x12;
    i32(v288 + 0x10) = 0;
    v289 = i32(frame.sp + 0x644);
    i32(v288 + 4) = 3;
    i32(v286 + 8) = v289;
    v290 = i32(frame.sp + 0x654);
    i32(v290 + 0xC) = 0x1E;
    i32(v290 + 0x10) = 0;
    v291 = i32(frame.sp + 0x61C);
    i32(v290 + 4) = 3;
    i32(v288 + 8) = v291;
    v292 = i32(frame.sp + 0x66C);
    i32(v292 + 4) = 3;
    i32(v292 + 0x10) = 0;
    v293 = i32(frame.sp + 0x5F4);
    i32(v292 + 0xC) = 5;
    i32(v290 + 8) = v293;
    v294 = i32(frame.sp + 0x67C);
    i32(v294 + 4) = 5;
    v295 = i32(frame.sp + 0x668);
    i32(v294 + 0x10) = 0;
    i32(v294 + 0xC) = 0;
    i32(v292 + 8) = v295;
    i32(frame.sp + 0x4E8) = 0x42D378 /* "#points4" */;
    i32(frame.sp + 0x4C0) = 0x42D368 /* "#name4" */;
    i32(frame.sp + 0x4D4) = 0x42D370 /* "#title4" */;
    i32(v294 + 8) = i32(frame.sp + 0x678);
    i32(frame.sp + 0x498) = 0;
    v299 = i32(frame.sp + 0x688);
    i32(frame.sp + 0x4FC) = 0;
    i32(v299 + 4) = 0;
    i32(frame.sp + 0x510) = 0x42D388 /* "replay" */;
    i32(v299 + 0xC) = 0x2C;
    i32(v299 + 0x10) = 0;
    i32(v299 + 8) = 0;
    v301 = i32(frame.sp + 0x5D4);
    i32(v301 + 0xC) = 0x27;
    i32(v301 + 0x10) = 0;
    i32(v301 + 4) = 0;
    i32(v301 + 8) = 0;
    v302 = i32(frame.sp + 0x5E4);
    i32(v302 + 0xC) = 0x28;
    i32(v302 + 0x10) = 0;
    i32(v302 + 4) = 0;
    i32(v302 + 8) = 0;
    i32(frame.sp + 0x538) = 0x42D240 /* "exit" */;
    v303 = i32(frame.sp + 0x5F8);
    i32(v303 + 4) = 8;
    i32(frame.sp + 0x54C) = 0x42C990;
    i32(v303 + 8) = 0x374E70;
    i32(v303 + 0xC) = 2;
    i32(v303 + 0x10) = 0;
    v307 = u64(0x4DDB28);
    v308 = i32(0x4DDB30);
    u64(frame.sp + 0x560) = u64(0x4DDB20);
    u64(frame.sp + 0x568) = v307;
    i32(frame.sp + 0x570) = v308;
    call(f_003A5FD0, 0x377EF0, v265, 0, 0x14);
    i32(frame.sp + 0x5A4) = i32(frame.sp + 0x5D8);
    i32(frame.sp + 0x5A0) = 0x42D390 /* "endevemp.lyt" */;
    u64(frame.sp + 0x580) = u64(frame.sp + 0x5A0);
    u64(frame.sp + 0x588) = u64(frame.sp + 0x5A8);
    i32(frame.sp + 0x590) = i32(frame.sp + 0x5B0);
    v323 = call(f_00270C10, 0x377F40, i32(frame.sp + 0x620), -999, -999, 3);
    v326 = i32(frame.sp + 0x614);
    if (v326 != v266) {
        v329 = (v326 - v266) & 0x7F;
        v330 = v266 - 0x20;
        if (v329 != 0) {
            if (v329 < 0x60) {
                if (v329 < 0x40) {
                    if (v329 < 0x20) {
                        v344 = i32(v330 + 0x14);
                        goto L377FD4;
                    }
                    v266 -= 0x20;
                    call_at(i32(i32(v266 + 0x14) + 8), 0x377F90, v266, 0);
                }
                v266 -= 0x20;
                call_at(i32(i32(v266 + 0x14) + 8), 0x377FA8, v266, 0);
            }
            v266 -= 0x20;
            call_at(i32(i32(v266 + 0x14) + 8), 0x377FC0, v266, 0);
            v362 = v323;
            if (i32(frame.sp + 0x614) == v266) return ret(v362);
            v330 = v266 - 0x20;
        }
L377FD0:
        for (;;) {
            v344 = i32(v330 + 0x14);
            break;
        }
L377FD4:
        call_at(i32(v344 + 8), 0x377FE0, v330, 0);
        call_at(i32(i32(v266 - 0x2C) + 8), 0x377FF4, v266 - 0x40, 0);
        v377 = v266 - 0x60;
        v266 -= 0x80;
        call_at(i32(i32(v377 + 0x14) + 8), 0x37800C, v377, 0);
        call_at(i32(i32(v266 + 0x14) + 8), 0x378020, v266, 0);
        v330 = v266 - 0x20;
        if (i32(frame.sp + 0x614) != v266) goto L377FD0;
    }
    v362 = v323;
    return ret(v362);
}
DECOMP_PORT(00377600, 0)

// StandingsScreen
static void decomp_00378060(void) {
    Frame frame(0x570);
    int32_t v7;
    int32_t v269;
    int32_t v274;
    uint64_t v29;
    int32_t v30;
    int32_t v290;
    int32_t v42;
    int32_t v300;
    int32_t v303;
    int32_t v306;
    int32_t v311;
    int32_t v313;
    int32_t v316;
    int32_t v62;
    int32_t v63;
    int32_t v64;
    int32_t v318;
    int32_t v66;
    int32_t v319;
    int32_t v68;
    int32_t v320;
    uint64_t v323;
    int32_t v324;
    int32_t v77;
    int32_t v78;
    int32_t v334;
    int32_t v82;
    int32_t v84;
    int32_t v87;
    int32_t v346;
    int32_t v350;
    int32_t v109;
    int32_t v151;
    int32_t v177;
    int32_t v181;
    int32_t v182;
    int32_t v183;
    int32_t v188;
    int32_t v189;
    int32_t v190;
    int32_t v191;
    int32_t v192;
    int32_t v194;
    int32_t v202;
    int32_t v203;
    int32_t v204;
    int32_t i;
    int32_t v206;
    int32_t v207;
    int32_t v208;
    int32_t v209;
    int32_t v235;
    int32_t v242;
    v7 = 0;
    call(f_00120D10, 0x378098, frame.sp);
    i32(frame.sp + 0x480) = 0;
    call(f_003A6130, 0x3780B4, frame.sp, i32(frame.sp + 0x1E0), 0x10, 0x37A258);
    v29 = u64(0x42D3A8);
    v30 = i32(0x42D3B0);
    u64(frame.sp + 0x1F0) = u64(0x42D3A0);
    u64(frame.sp + 0x1F8) = v29;
    i32(frame.sp + 0x200) = v30;
    call(f_00273E88, 0x3780FC, frame.sp + 0x210, i32(frame.sp + 0x1E0), 5, frame.sp + 0x1F0);
    i32(0x3E5B90) = frame.sp + 0x210;
    f32(0x3E5B94) = f32(kRaceClock);
    v42 = call(f_0013D460, 0x378118);
    if (i32(frame.sp + 0x1E0) <= 0) {
        i32(frame.sp + 0x4A0) = frame.sp + 0x280;
        i32(frame.sp + 0x4AC) = frame.sp + 0x2A0;
        i32(frame.sp + 0x4B0) = frame.sp + 0x2B0;
        i32(frame.sp + 0x488) = frame.sp + 0x300;
        i32(frame.sp + 0x48C) = frame.sp + 0x314;
        i32(frame.sp + 0x494) = frame.sp + 0x328;
        i32(frame.sp + 0x49C) = frame.sp + 0x33C;
        i32(frame.sp + 0x4A4) = frame.sp + 0x350;
        i32(frame.sp + 0x4A8) = frame.sp + 0x364;
        i32(frame.sp + 0x4B4) = frame.sp + 0x378;
        i32(frame.sp + 0x4B8) = frame.sp + 0x38C;
        i32(frame.sp + 0x4C0) = frame.sp + 0x3A0;
        i32(frame.sp + 0x484) = frame.sp + 0x3B4;
        i32(frame.sp + 0x498) = frame.sp + 0x400;
        i32(frame.sp + 0x490) = frame.sp + 0x3E0;
    } else {
        i32(frame.sp + 0x4A0) = frame.sp + 0x280;
        i32(frame.sp + 0x4AC) = frame.sp + 0x2A0;
        i32(frame.sp + 0x4B0) = frame.sp + 0x2B0;
        i32(frame.sp + 0x488) = frame.sp + 0x300;
        i32(frame.sp + 0x48C) = frame.sp + 0x314;
        i32(frame.sp + 0x494) = frame.sp + 0x328;
        v62 = v42 < 3;
        i32(frame.sp + 0x49C) = frame.sp + 0x33C;
        i32(frame.sp + 0x4A4) = frame.sp + 0x350;
        i32(frame.sp + 0x4A8) = frame.sp + 0x364;
        i32(frame.sp + 0x4B4) = frame.sp + 0x378;
        i32(frame.sp + 0x4B8) = frame.sp + 0x38C;
        i32(frame.sp + 0x4C0) = frame.sp + 0x3A0;
        i32(frame.sp + 0x484) = frame.sp + 0x3B4;
        i32(frame.sp + 0x498) = frame.sp + 0x400;
        i32(frame.sp + 0x490) = frame.sp + 0x3E0;
        v63 = 0;
        for (;;) {
            v64 = 0;
            if (v42 <= 0) {
                i32(frame.sp + 0x4BC) = v7 + 1;
            } else {
                v66 = v7 * 0x10;
                i32(frame.sp + 0x4BC) = v7 + 1;
                for (;;) {
                    v68 = v63;
                    ++v63;
                    v64 = call(f_0012A220, 0x3781D4, i32(frame.sp + v66), v68) != 0 ? 1 : v64;
                    if (v63 >= v42) break;
                }
            }
            v77 = v7 * 0x10;
            if (v64 != 1) {
                v78 = i32(frame.sp + 0x1E0);
                if (v62 == 0) goto L378328;
            }
            v82 = v62 == 0 ? 0 : v64;
            if (i32(frame.sp + v77 + 8) != 0) {
                v84 = frame.sp + 0x240;
                call(f_003A7068, 0x378260, v84, 0x42CC50, i32(frame.sp + v77 + 4));
            } else {
                v84 = frame.sp + 0x240;
                v87 = u8(0x42CF6A);
                i16(frame.sp + 0x240) = u16(0x42CF68);
                i8(frame.sp + 0x242) = v87;
            }
            call(f_00274268, 0x378278, frame.sp + 0x210, i32(frame.sp + 0x480), 0, v84, v82);
            v109 = call(f_0012A560, 0x37828C, i32(frame.sp + v77));
            call(f_003A7068, 0x37829C, v84, 0x42D280, v109 + 8);
            call(f_00274268, 0x3782B4, frame.sp + 0x210, i32(frame.sp + 0x480), 1, v84, v82);
            call(f_003A7068, 0x3782C8, v84, 0x42CC50, i32(frame.sp + v77 + 8));
            call(f_00274268, 0x3782E0, frame.sp + 0x210, i32(frame.sp + 0x480), 2, v84, v82);
            call(f_00274268, 0x378300, frame.sp + 0x210, i32(frame.sp + 0x480), 3, 0x42CC58, v82);
            v151 = i32(frame.sp + 0x480);
            i32(frame.sp + 0x480) = v151 + 1;
            call(f_00274268, 0x378324, frame.sp + 0x210, v151, 4, 0x42CC58, v82);
            v78 = i32(frame.sp + 0x1E0);
L378328:
            v7 = i32(frame.sp + 0x4BC);
            v63 = 0;
            if (v7 >= v78) break;
        }
    }
    v177 = call(f_00120C50, 0x3783C0);
    v181 = i32(frame.sp + 0x4A0);
    if (v177 - 1 >= 0) {
        v182 = 0;
        v183 = 0;
        call(f_00120D40, 0x3783D8, v177 - 1, v181);
        v188 = v42 < 3;
        if (i32(frame.sp + 0x1E0) > 0) {
            v189 = 0;
            for (;;) {
                v190 = 0;
                if (v42 <= 0) {
                    v192 = v183 + 1;
                } else {
                    v191 = v183 * 0x10;
                    v192 = v183 + 1;
                    for (;;) {
                        v194 = v189;
                        ++v189;
                        v190 = call(f_0012A220, 0x37840C, i32(frame.sp + v191), v194) != 0 ? 1 : v190;
                        if (v189 >= v42) break;
                    }
                }
                v202 = i32(frame.sp + 0x460);
                if (v190 != 1) {
                    v203 = i32(frame.sp + 0x1E0);
                    if (v188 == 0) goto L37851C;
                }
                v204 = v188 == 0 ? 0 : v190;
                i = 0;
                if (v202 <= 0) {
                    ++v182;
                } else {
                    v206 = v183 * 0x10;
                    v207 = v182 + 1;
                    v208 = i32(frame.sp + 0x4A0);
                    for (;;) {
                        v209 = i * 0x10;
                        ++i;
                        if (i32(v208 + v209) == i32(frame.sp + v206)) {
                            call(f_003A7068, 0x3784A4, frame.sp + 0x240, 0x42CC60 /* "+%d" */, i32(frame.sp + v209 + 0x288), v202);
                            call(f_00274268, 0x3784BC, frame.sp + 0x210, v182, 3, frame.sp + 0x240, v204);
                            v235 = call(f_001237B0, 0x3784CC, i32(frame.sp + 0x464), i32(frame.sp + v209 + 0x284));
                            v242 = call(f_002E2850, 0x3784E0, v235, frame.sp + 0x470);
                            call(f_003A7068, 0x3784F0, frame.sp + 0x240, 0x42D3B8 /* "+%s" */, v242);
                            call(f_00274268, 0x378508, frame.sp + 0x210, v182, 4, frame.sp + 0x240, v204);
                            v182 = v207;
                            break;
                        }
                        v208 = i32(frame.sp + 0x4A0);
                        if (i >= v202) {
                            v182 = v207;
                            break;
                        }
                    }
                }
                v203 = i32(frame.sp + 0x1E0);
L37851C:
                v183 = v192;
                v189 = 0;
                if (v183 >= v203) break;
            }
        }
    }
    i32(frame.sp + 0x290) = 0;
    i32(frame.sp + 0x294) = 0x42D7B0;
    i32(frame.sp + 0x29C) = 0;
    v269 = i32(0x42D3E8);
    u64(frame.sp + 0x2A0) = u64(0x42D3E0);
    i32(frame.sp + 0x2A8) = v269;
    call(f_00275420, 0x378574, i32(frame.sp + 0x4B0), i32(frame.sp + 0x4AC), 3, 0);
    v274 = i32(frame.sp + 0x488);
    i32(v274 + 4) = 5;
    i32(v274 + 0xC) = 0;
    i32(v274 + 0x10) = 0;
    i32(v274 + 8) = i32(frame.sp + 0x4A0);
    v290 = i32(frame.sp + 0x48C);
    i32(v290 + 4) = 0xF;
    i32(v290 + 0x10) = 0;
    i32(v290 + 0xC) = 0;
    i32(v290 + 8) = i32(frame.sp + 0x4B0);
    v300 = i32(frame.sp + 0x494);
    i32(v300 + 4) = 0xD;
    i32(v300 + 0x10) = 0;
    i32(v300 + 0xC) = 0;
    i32(v300 + 8) = frame.sp + 0x210;
    v303 = i32(frame.sp + 0x49C);
    i32(v303 + 0xC) = 1;
    i32(v303 + 4) = 0xD;
    i32(v303 + 0x10) = 0;
    i32(v303 + 8) = frame.sp + 0x210;
    v306 = i32(frame.sp + 0x4A4);
    i32(v306 + 4) = 0xD;
    i32(v306 + 0x10) = 0;
    i32(v306 + 0xC) = 2;
    i32(i32(frame.sp + 0x4A4) + 8) = frame.sp + 0x210;
    v311 = i32(frame.sp + 0x4A8);
    i32(v311 + 0x10) = 0;
    i32(v311 + 0xC) = 3;
    v313 = i32(frame.sp + 0x498);
    i32(i32(frame.sp + 0x4A8) + 4) = 0xD;
    i32(i32(frame.sp + 0x4A8) + 8) = frame.sp + 0x210;
    i32(frame.sp + 0x364) = 0x42D3F0 /* "last_contest_points_column" */;
    v316 = i32(frame.sp + 0x4B4);
    i32(frame.sp + 0x314) = 0x42CE78 /* "tablist" */;
    i32(frame.sp + 0x328) = 0x42D2A0 /* "pos_column" */;
    i32(frame.sp + 0x33C) = 0x42D2B0 /* "name_column" */;
    i32(frame.sp + 0x350) = 0x42D2C0 /* "points_column" */;
    i32(v316 + 4) = 0xD;
    i32(frame.sp + 0x378) = 0x42D410 /* "last_contest_money_column" */;
    i32(frame.sp + 0x300) = 0;
    i32(v316 + 8) = frame.sp + 0x210;
    i32(v316 + 0xC) = 4;
    i32(v316 + 0x10) = 0;
    v318 = i32(frame.sp + 0x4B8);
    i32(v318 + 0x10) = 0x127;
    i32(v318 + 4) = 6;
    i32(v318 + 8) = 0;
    i32(v318 + 0xC) = 0x21;
    v319 = i32(frame.sp + 0x4C0);
    i32(v319 + 0x10) = 0x125;
    i32(v319 + 4) = 6;
    i32(v319 + 0xC) = 0x25;
    i32(v319 + 8) = 0;
    v320 = i32(frame.sp + 0x484);
    i32(v320 + 4) = 8;
    i32(frame.sp + 0x3B4) = 0x42C990;
    i32(v320 + 8) = 0x374E70;
    i32(v320 + 0xC) = 2;
    i32(v320 + 0x10) = 0;
    i32(frame.sp + 0x38C) = 0x42C990;
    i32(frame.sp + 0x3A0) = 0x42C990;
    v323 = u64(0x4DDB28);
    v324 = i32(0x4DDB30);
    u64(frame.sp + 0x3C8) = u64(0x4DDB20);
    u64(frame.sp + 0x3D0) = v323;
    i32(frame.sp + 0x3D8) = v324;
    call(f_003A5FD0, 0x37872C, v313, 0, 0x14);
    if (call(f_002DE250, 0x378734) == 0) {
        v334 = 0x42D440 /* "tustand_mp.lyt" */;
    } else {
        v334 = 0x42D430 /* "tustand.lyt" */;
    }
    i32(frame.sp + 0x400) = v334;
    i32(frame.sp + 0x404) = i32(frame.sp + 0x488);
    i32(frame.sp + 0x408) = 0x37A268;
    u64(frame.sp + 0x3E0) = u64(frame.sp + 0x400);
    u64(frame.sp + 0x3E8) = u64(frame.sp + 0x408);
    i32(frame.sp + 0x3F0) = i32(frame.sp + 0x410);
    v346 = call(f_00270C10, 0x3787A0, i32(frame.sp + 0x490), -999, -999, 3);
    v350 = i32(frame.sp + 0x4B0);
    i32(0x3E5B90) = 0;
    call(f_002754E8, 0x3787B8, v350, 2);
    call(f_0037B770, 0x3787C4, i32(frame.sp + 0x4A0), 2);
    call(f_002740B0, 0x3787D0, frame.sp + 0x210, 2);
    return ret(v346);
}
DECOMP_PORT(00378060, 0)

// ExitScreen
static void decomp_00378808(void) {
    Frame frame(0x310);
    int32_t v129;
    uint64_t v20;
    int32_t v23;
    int32_t v36;
    int32_t v49;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    int32_t v55;
    int32_t v62;
    int32_t v74;
    int32_t v77;
    int32_t v80;
    int32_t v90;
    int32_t v101;
    int32_t v105;
    uint64_t v110;
    int32_t v111;
    int32_t v125;
    v20 = u64(0x42D458);
    u64(frame.sp) = u64(0x42D450);
    u64(frame.sp + 8) = v20;
    v23 = i32(0x42D480);
    u64(frame.sp + 0x10) = u64(0x42D478);
    i32(frame.sp + 0x18) = v23;
    i32(frame.sp + 0x34) = 0x42D6F0;
    i32(0x3E5B8C) = frame.sp + 0x20;
    i32(frame.sp + 0x30) = 0;
    call(f_0037AC48, 0x3788A4, frame.sp + 0x20);
    i32(frame.sp + 0x40) = 3;
    i32(frame.sp + 0x44) = frame.sp != 0;
    i32(frame.sp + 0xD4) = 0;
    i32(frame.sp + 0x38) = frame.sp + 0x10;
    i32(frame.sp + 0xDC) = 1;
    i32(frame.sp + 0x3C) = frame.sp;
    i32(frame.sp + 0xD8) = 0;
    i32(frame.sp + 0xE0) = 0;
    i32(frame.sp + 0xE4) = 0;
    v36 = 0;
    if (call(f_0011F8B0, 0x3788D8) == 2) {
        if (!(call_f(f_001918B0, 0x3788EC) < 5.0f)) {
            i32(frame.sp + 0x250) = frame.sp + 0xF0;
            i32(frame.sp + 0x258) = frame.sp + 0x110;
            i32(frame.sp + 0x25C) = frame.sp + 0x120;
            v49 = frame.sp + 0x170;
            i32(frame.sp + 0x254) = frame.sp + 0x210;
            v50 = frame.sp + 0x184;
            i32(frame.sp + 0x260) = frame.sp + 0x230;
            v51 = frame.sp + 0x198;
            v52 = frame.sp + 0x1AC;
            v53 = frame.sp + 0x1C0;
            v54 = frame.sp + 0x1D4;
            v55 = frame.sp + 0x1E8;
            goto L3789D4;
        }
        v36 = 0;
    }
    i32(frame.sp + 0x250) = frame.sp + 0xF0;
    i32(frame.sp + 0x258) = frame.sp + 0x110;
    v49 = frame.sp + 0x170;
    i32(frame.sp + 0x25C) = frame.sp + 0x120;
    v50 = frame.sp + 0x184;
    v51 = frame.sp + 0x198;
    v52 = frame.sp + 0x1AC;
    v53 = frame.sp + 0x1C0;
    v54 = frame.sp + 0x1D4;
    v55 = frame.sp + 0x1E8;
    i32(frame.sp + 0x254) = frame.sp + 0x210;
    i32(frame.sp + 0x260) = frame.sp + 0x230;
    for (;;) {
        v62 = v36 * 4;
        if (v36 >= 3) break;
        if (i32(frame.sp + v62) == 0x2C) {
            call(f_0037A178, 0x378984, frame.sp + 0x20, v36);
            break;
        }
        ++v36;
    }
L3789D4:
    i32(frame.sp + 0x104) = 0x42D7B0;
    v74 = i32(frame.sp + 0x258);
    i32(frame.sp + 0x100) = 0;
    v77 = i32(frame.sp + 0x25C);
    i32(i32(frame.sp + 0x250) + 0x1C) = 2;
    v80 = i32(0x42D3E8);
    u64(frame.sp + 0x110) = u64(0x42D3E0);
    i32(frame.sp + 0x118) = v80;
    call(f_00275420, 0x378A1C, v77, v74, 3, 2);
    i32(v49 + 0xC) = 0;
    i32(v49 + 4) = 5;
    i32(v49 + 0x10) = 0;
    v90 = i32(frame.sp + 0x250);
    i32(v50 + 4) = 5;
    i32(v50 + 0x10) = 0;
    i32(v50 + 0xC) = 0;
    i32(v51 + 4) = 0xF;
    i32(v49 + 8) = v90;
    i32(v51 + 0x10) = 0;
    i32(v51 + 0xC) = 0;
    i32(v50 + 8) = frame.sp + 0x20;
    v101 = i32(frame.sp + 0x25C);
    i32(v52 + 0x10) = 0x127;
    i32(v52 + 0xC) = 0x23;
    i32(v51 + 8) = v101;
    v105 = i32(frame.sp + 0x260);
    i32(v52 + 4) = 6;
    i32(v53 + 0xC) = 0x21;
    i32(v52 + 8) = 0;
    i32(v53 + 0x10) = 0x125;
    i32(v53 + 4) = 6;
    i32(v53 + 8) = 0;
    i32(v54 + 4) = 6;
    i32(v54 + 0x10) = 0xD;
    i32(v54 + 0xC) = 0x2A;
    i32(v54 + 8) = 0;
    i32(frame.sp + 0x198) = 0x42CE78 /* "tablist" */;
    i32(frame.sp + 0x184) = 0x42D488 /* "menu" */;
    i32(v55 + 4) = 8;
    i32(frame.sp + 0x1E8) = 0x42C990;
    i32(v55 + 8) = 0x374E70;
    i32(frame.sp + 0x170) = 0;
    i32(frame.sp + 0x1AC) = 0x42C990;
    i32(frame.sp + 0x1C0) = 0x42C990;
    i32(frame.sp + 0x1D4) = 0x42C990;
    i32(v55 + 0xC) = 2;
    i32(v55 + 0x10) = 0;
    v110 = u64(0x4DDB28);
    v111 = i32(0x4DDB30);
    u64(frame.sp + 0x1FC) = u64(0x4DDB20);
    u64(frame.sp + 0x204) = v110;
    i32(frame.sp + 0x20C) = v111;
    call(f_003A5FD0, 0x378B38, v105, 0, 0x14);
    i32(frame.sp + 0x234) = v49;
    i32(frame.sp + 0x230) = 0x42D490 /* "tuexit.lyt" */;
    u64(frame.sp + 0x210) = u64(frame.sp + 0x230);
    u64(frame.sp + 0x218) = u64(frame.sp + 0x238);
    i32(frame.sp + 0x220) = i32(frame.sp + 0x240);
    v125 = call(f_00270C10, 0x378B84, i32(frame.sp + 0x254), -999, -999, 3);
    v129 = v125;
    if (v125 == 0x2A) v129 = i32(i32(frame.sp + 0xE0) * 4 + i32(frame.sp + 0x3C));
    call(f_002754E8, 0x378BB0, i32(frame.sp + 0x25C), 2);
    call(f_0037B770, 0x378BBC, i32(frame.sp + 0x250), 2);
    call(f_0037B128, 0x378BC8, frame.sp + 0x20, 2);
    return ret(v129);
}
DECOMP_PORT(00378808, 0)

// RaceDayCheckSkip
static void decomp_00378C00(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00120DA8, 0x378C10);
    if (i32(0x3E5B80) < v3 - 1) return ret(v3 - 1);
    call(f_00271500, 0x378C30, 0xB);
    return tail(frame, f_00271808, 0);
}
DECOMP_PORT(00378C00, 0)

// RaceDaySkip
static void decomp_00378C48(void) {
    Frame frame(0x440);
    int32_t v23;
    int32_t v25;
    int32_t v32;
    int32_t v56;
    int32_t v97;
    int32_t v107;
    call(f_00120B88, 0x378C6C, i32(0x3E5B80));
    int32_t v12 = call(f_00120DA8, 0x378C74);
    int32_t v15 = i32(0x3E5B80);
    int32_t v17 = i32(0x3E5B88);
    int32_t i = 0;
    int32_t v22 = v12 < v15 + 1 ? v12 : v15 + 1;
    i32(0x3E5B80) = v22;
    i32(v17 + 0xBC) = 1;
    i32(v17 + 0xC0) = v22;
    if (v22 <= 0) {
        v23 = i32(v17 + 0xC8);
        v25 = v22;
        v32 = v23 < v25;
    } else {
        v23 = i32(v17 + 0xC8);
        v25 = v22;
        for (;;) {
            int32_t v29 = i * 4;
            ++i;
            i32(v17 + v29 + 0x30) = 0;
            if (i >= v22) {
                v32 = v23 < v25;
                break;
            }
        }
    }
    int32_t v33 = 0;
    int32_t v34 = v32 == 0 ? v23 : v25;
    i32(v17 + 0xC8) = v34;
    call(f_00378C00, 0x378D0C, kKeep, v34, v22, v17, kKeep, v23);
    int32_t v38 = i32(0x3E5B84);
    call(f_00120D10, 0x378D18, frame.sp);
    int32_t v44 = call(f_0012A2D8, 0x378D20, 0);
    int32_t v47 = i32(frame.sp + 0x1E0);
    int32_t v48 = i32(v44 + 4);
    if (0 < v47) {
        if (i32(frame.sp) != v48) {
            int32_t j = 1;
            for (;;) {
                int32_t v55 = j * 0x10;
                if (j >= v47) break;
                v56 = frame.sp + v55;
                if (i32(v56) == v48) {
                    v33 = v56;
                    break;
                }
                ++j;
            }
        } else {
            v33 = frame.sp;
        }
    }
    call(f_0011D750, 0x378D74, i32(v33 + 4), frame.sp + 0x1F0);
    call(f_003A778C, 0x378D80, i32(v38), frame.sp + 0x1F0);
    call(f_003A7068, 0x378D90, frame.sp + 0x1F0, 0x42CC50, i32(v33 + 8));
    call(f_003A778C, 0x378D9C, i32(v38 + 4), frame.sp + 0x1F0);
    call(f_003A7068, 0x378DA8, frame.sp + 0x1F0, 0x42CC58);
    int32_t v84 = call(f_00120C50, 0x378DB0);
    if (v84 - 1 < 0) {
        v107 = i32(v38 + 8);
    } else {
        call(f_00120D40, 0x378DC4, v84 - 1, frame.sp + 0x200);
        int32_t k = 0;
        int32_t v93 = i32(frame.sp + 0x3E0);
        for (;;) {
            int32_t v95 = k * 0x10;
            if (k >= v93) break;
            v97 = frame.sp + v95;
            ++k;
            if (i32(v97 + 0x200) == i32(v33)) {
                call(f_003A7068, 0x378E08, frame.sp + 0x1F0, 0x42CC60 /* "+%d" */, i32(v97 + 0x208), v93);
                break;
            }
        }
        v107 = i32(v38 + 8);
    }
    call(f_003A778C, 0x378E14, v107, frame.sp + 0x1F0);
    call(f_002E2850, 0x378E20, i32(v33 + 0xC), frame.sp + 0x1F0);
    call(f_003A778C, 0x378E2C, i32(v38 + 0xC), frame.sp + 0x1F0);
    return ret(0);
}
DECOMP_PORT(00378C48, 0)

// RaceDayScreen
static void decomp_00378E50(void) {
    Frame frame(0x18E0);
    int32_t v56;
    int32_t v57;
    int32_t v339;
    int32_t v95;
    int32_t v136;
    int32_t v140;
    int32_t v165;
    int32_t v208;
    int32_t v218;
    int32_t i = 0;
    int32_t v14 = call(f_00120DA8, 0x378E88);
    int32_t v18 = call(f_00120C80, 0x378E90);
    int32_t v22 = call(f_00125388, 0x378E98, v18);
    int32_t v26 = call(f_00125558, 0x378EA0, i32(v22 + 4));
    Num r29 = f32(v26 + 0x78);
    if (v14 <= 0) {
        i32(frame.sp + 0x1820) = frame.sp + 0x1220;
        i32(frame.sp + 0x17F4) = frame.sp + 0x12B0;
        i32(frame.sp + 0x17D8) = frame.sp != 0;
        i32(frame.sp + 0x17C0) = frame.sp + 0x13C0;
        i32(frame.sp + 0x17F8) = frame.sp + 0x1380;
        i32(frame.sp + 0x1804) = frame.sp + 0x1390;
        i32(frame.sp + 0x1810) = frame.sp + 0x13A0;
        i32(frame.sp + 0x181C) = frame.sp + 0x13B0;
        i32(frame.sp + 0x17D4) = frame.sp + 0x13F0;
        i32(frame.sp + 0x17E4) = frame.sp + 0x1400;
        i32(frame.sp + 0x1800) = frame.sp + 0x1450;
        i32(frame.sp + 0x180C) = frame.sp + 0x1464;
        i32(frame.sp + 0x1818) = frame.sp + 0x1478;
        i32(frame.sp + 0x17C4) = frame.sp + 0x148C;
        i32(frame.sp + 0x17C8) = frame.sp + 0x14A0;
        i32(frame.sp + 0x17D0) = frame.sp + 0x14B4;
        v56 = frame.sp + 0x1190;
        i32(frame.sp + 0x17E0) = frame.sp + 0x14C8;
        v57 = frame.sp + 0x13D0;
        i32(frame.sp + 0x17E8) = frame.sp + 0x14DC;
        i32(frame.sp + 0x17EC) = frame.sp + 0x14F0;
        i32(frame.sp + 0x17F0) = frame.sp + 0x1504;
        i32(frame.sp + 0x17FC) = frame.sp + 0x1518;
        i32(frame.sp + 0x1808) = frame.sp + 0x152C;
        i32(frame.sp + 0x1814) = frame.sp + 0x1540;
        i32(frame.sp + 0x17DC) = frame.sp + 0x1590;
        i32(frame.sp + 0x17CC) = frame.sp + 0x1570;
        v95 = i32(frame.sp + 0x17F4);
    } else {
        i32(frame.sp + 0x1820) = frame.sp + 0x1220;
        i32(frame.sp + 0x17F4) = frame.sp + 0x12B0;
        i32(frame.sp + 0x17D8) = frame.sp != 0;
        i32(frame.sp + 0x17C0) = frame.sp + 0x13C0;
        i32(frame.sp + 0x17F8) = frame.sp + 0x1380;
        i32(frame.sp + 0x1804) = frame.sp + 0x1390;
        i32(frame.sp + 0x1810) = frame.sp + 0x13A0;
        i32(frame.sp + 0x181C) = frame.sp + 0x13B0;
        i32(frame.sp + 0x17D4) = frame.sp + 0x13F0;
        i32(frame.sp + 0x17E4) = frame.sp + 0x1400;
        i32(frame.sp + 0x1800) = frame.sp + 0x1450;
        i32(frame.sp + 0x180C) = frame.sp + 0x1464;
        i32(frame.sp + 0x1818) = frame.sp + 0x1478;
        i32(frame.sp + 0x17C4) = frame.sp + 0x148C;
        i32(frame.sp + 0x17C8) = frame.sp + 0x14A0;
        i32(frame.sp + 0x17D0) = frame.sp + 0x14B4;
        i32(frame.sp + 0x17E0) = frame.sp + 0x14C8;
        v56 = frame.sp + 0x1190;
        i32(frame.sp + 0x17E8) = frame.sp + 0x14DC;
        v57 = frame.sp + 0x13D0;
        i32(frame.sp + 0x17EC) = frame.sp + 0x14F0;
        i32(frame.sp + 0x17F0) = frame.sp + 0x1504;
        i32(frame.sp + 0x17FC) = frame.sp + 0x1518;
        i32(frame.sp + 0x1808) = frame.sp + 0x152C;
        i32(frame.sp + 0x1814) = frame.sp + 0x1540;
        i32(frame.sp + 0x17DC) = frame.sp + 0x1590;
        i32(frame.sp + 0x17CC) = frame.sp + 0x1570;
        int32_t v58 = i;
        for (;;) {
            int32_t v59 = i * 4;
            int32_t v60 = call(f_00120CE0, 0x378F88, v58);
            int32_t v63 = v56 + v59;
            int32_t v65 = call(f_00125388, 0x378F94, v60);
            int32_t v68 = i32(v65 + 8);
            int32_t v70 = frame.sp + i * 0x80 + 0x90;
            i32(frame.sp + v59) = i;
            ++i;
            call(f_00123980, 0x378FB8, v70, r29);
            Num r80 = call_f(f_0010AEE0, 0x378FC0);
            i32(v63) = v70;
            r29 += r80;
            int32_t v82 = call(f_0010AFA0, 0x378FD0, v68);
            i32(i32(frame.sp + 0x1820) + v59) = v82;
            call(f_00331E48, 0x378FF0, 0x42D4A0 /* "Time: %s, Event: %s" */, i32(v63), v82, 0x430000);
            v58 = i;
            if (i >= v14) {
                v95 = i32(frame.sp + 0x17F4);
                break;
            }
        }
    }
    i32(0x3E5B88) = v95;
    i32(frame.sp + 0x12C4) = 0x42D750;
    i32(frame.sp + 0x12C0) = 0;
    call(f_0037B178, 0x3790F8, v95);
    int32_t v130 = i32(frame.sp + 0x17F4);
    i32(frame.sp + 0x1370) = 0;
    int32_t j = 0;
    i32(frame.sp + 0x12DC) = i32(frame.sp + 0x17D8);
    i32(frame.sp + 0x12D8) = i;
    i32(frame.sp + 0x136C) = 0;
    i32(frame.sp + 0x1374) = 0;
    i32(frame.sp + 0x12D4) = frame.sp;
    i32(frame.sp + 0x12D0) = 0;
    i32(frame.sp + 0x1378) = 0;
    i32(frame.sp + 0x137C) = 0;
    i32(v130 + 0x18) = v56;
    int32_t v133 = i32(0x3E5B80);
    int32_t v134 = i32(frame.sp + 0x1820);
    i32(v130 + 0xBC) = 1;
    i32(v130 + 0x1C) = v134;
    i32(frame.sp + 0x1370) = v133;
    if (v133 <= 0) {
        v136 = v133;
        v140 = i32(frame.sp + 0x17F8);
    } else {
        v130 = frame.sp + 0x12E0;
        v136 = v133;
        for (;;) {
            int32_t v138 = v130 + j * 4;
            ++j;
            i32(v138) = 0;
            if (j >= v133) {
                v140 = i32(frame.sp + 0x17F8);
                break;
            }
        }
    }
    int32_t v142 = i32(frame.sp + 0x1804);
    int32_t v143 = 0 >= v136 ? 0 : v136;
    int32_t v144 = i32(frame.sp + 0x17C0);
    i32(frame.sp + 0x13C0) = v140;
    int32_t v146 = 0;
    i32(v144 + 4) = v142;
    i32(v144 + 8) = i32(frame.sp + 0x1810);
    i32(v144 + 0xC) = i32(frame.sp + 0x181C);
    i32(frame.sp + 0x1378) = v143;
    call(f_00120D10, 0x3791C0, v57, kKeep, v130, v143, 0, v140, v144, v142);
    int32_t v153 = call(f_0012A2D8, 0x3791C8, 0);
    int32_t v156 = i32(frame.sp + 0x15B0);
    int32_t v157 = i32(v153 + 4);
    if (0 < v156) {
        if (i32(frame.sp + 0x13D0) != v157) {
            int32_t k = 1;
            for (;;) {
                int32_t v164 = k * 0x10;
                if (k >= v156) break;
                v165 = v57 + v164;
                if (i32(v165) == v157) {
                    v146 = v165;
                    break;
                }
                ++k;
            }
        } else {
            v146 = v57;
        }
    }
    call(f_0011D750, 0x37921C, i32(v146 + 4), frame.sp + 0x15C0);
    call(f_003A778C, 0x379228, i32(frame.sp + 0x13C0), frame.sp + 0x15C0);
    call(f_003A7068, 0x37923C, frame.sp + 0x15C0, 0x42CC50, i32(v146 + 8));
    call(f_003A778C, 0x379248, i32(frame.sp + 0x13C4), frame.sp + 0x15C0);
    call(f_003A7068, 0x379258, frame.sp + 0x15C0, 0x42CC58);
    int32_t v195 = call(f_00120C50, 0x379260);
    if (v195 - 1 < 0) {
        v218 = i32(frame.sp + 0x13C8);
    } else {
        call(f_00120D40, 0x379274, v195 - 1, frame.sp + 0x15D0);
        int32_t m = 0;
        int32_t v204 = i32(frame.sp + 0x17B0);
        for (;;) {
            int32_t v206 = m * 0x10;
            if (m >= v204) break;
            v208 = frame.sp + v206;
            if (i32(v208 + 0x15D0) == i32(v146)) {
                call(f_003A7068, 0x3792B8, frame.sp + 0x15C0, 0x42CC60 /* "+%d" */, i32(v208 + 0x15D8), v204);
                break;
            }
            ++m;
        }
        v218 = i32(frame.sp + 0x13C8);
    }
    call(f_003A778C, 0x3792C4, v218, frame.sp + 0x15C0);
    call(f_002E2850, 0x3792D0, i32(v146 + 0xC), frame.sp + 0x15C0);
    call(f_003A778C, 0x3792DC, i32(frame.sp + 0x13CC), frame.sp + 0x15C0);
    int32_t v234 = i32(frame.sp + 0x17C0);
    int32_t v236 = i32(frame.sp + 0x17E4);
    int32_t v237 = i32(frame.sp + 0x17D4);
    i32(frame.sp + 0x13E4) = 0x42D7B0;
    i32(v57 + 0x1C) = 1;
    i32(0x3E5B84) = v234;
    i32(frame.sp + 0x13E0) = 0;
    int32_t v244 = i32(0x42D3E8);
    u64(frame.sp + 0x13F0) = u64(0x42D3E0);
    i32(frame.sp + 0x13F8) = v244;
    call(f_00275420, 0x379334, v236, v237, 3, 1);
    int32_t v249 = i32(frame.sp + 0x1800);
    i32(v249 + 0xC) = 0;
    i32(v249 + 4) = 0xF;
    int32_t v255 = i32(frame.sp + 0x1800);
    i32(v255 + 0x10) = 0;
    i32(v255 + 8) = i32(frame.sp + 0x17E4);
    int32_t v265 = i32(frame.sp + 0x180C);
    i32(v265 + 4) = 5;
    i32(v265 + 0x10) = 0;
    int32_t v267 = i32(frame.sp + 0x180C);
    i32(v267 + 0xC) = 0;
    i32(v267 + 8) = v57;
    int32_t v269 = i32(frame.sp + 0x1818);
    i32(v269 + 4) = 5;
    i32(v269 + 0x10) = 0;
    int32_t v272 = i32(frame.sp + 0x1818);
    i32(v272 + 0xC) = 0;
    i32(v272 + 8) = i32(frame.sp + 0x17F4);
    int32_t v274 = i32(frame.sp + 0x17C4);
    i32(v274 + 0x10) = 0x127;
    i32(v274 + 0xC) = 0x25;
    i32(v274 + 4) = 6;
    i32(i32(frame.sp + 0x17C4) + 8) = 0;
    int32_t v283 = i32(frame.sp + 0x17C8);
    i32(v283 + 4) = 6;
    i32(v283 + 0xC) = 0x23;
    i32(v283 + 8) = 0;
    i32(v283 + 0x10) = 0x125;
    int32_t v287 = i32(frame.sp + 0x17D0);
    i32(v287 + 4) = 8;
    i32(v287 + 8) = 0x374E70;
    i32(v287 + 0xC) = 2;
    i32(v287 + 0x10) = 0;
    i32(frame.sp + 0x1450) = 0x42CE78 /* "tablist" */;
    i32(frame.sp + 0x1478) = 0x42D4B8 /* "events" */;
    int32_t v299 = i32(frame.sp + 0x17E0);
    i32(frame.sp + 0x14C8) = 0x42D4C0 /* "pos1" */;
    int32_t v302 = i32(frame.sp + 0x17DC);
    i32(v299 + 8) = i32(frame.sp + 0x17F8);
    i32(frame.sp + 0x1464) = 0;
    i32(frame.sp + 0x148C) = 0x42C990;
    i32(frame.sp + 0x14A0) = 0x42C990;
    i32(frame.sp + 0x14B4) = 0x42C990;
    i32(v299 + 4) = 3;
    i32(v299 + 0xC) = 8;
    i32(v299 + 0x10) = 0;
    int32_t v303 = i32(frame.sp + 0x17E8);
    i32(v303 + 0x10) = 0;
    int32_t v304 = i32(frame.sp + 0x1804);
    i32(v303 + 4) = 3;
    i32(v303 + 0xC) = 0xA;
    i32(v303 + 8) = v304;
    int32_t v305 = i32(frame.sp + 0x17EC);
    i32(v305 + 0x10) = 0;
    int32_t v306 = i32(frame.sp + 0x1810);
    i32(v305 + 4) = 3;
    i32(v305 + 0xC) = 0xA;
    i32(v305 + 8) = v306;
    int32_t v307 = i32(frame.sp + 0x17F0);
    i32(v307 + 4) = 3;
    i32(v307 + 0xC) = 0xA;
    i32(v307 + 0x10) = 0;
    i32(v307 + 8) = i32(frame.sp + 0x181C);
    int32_t v309 = i32(frame.sp + 0x17FC);
    i32(v309 + 0xC) = 0x2A;
    i32(v309 + 0x10) = 0;
    i32(v309 + 4) = 0;
    i32(v309 + 8) = 0;
    int32_t v310 = i32(frame.sp + 0x1808);
    i32(v310 + 0xC) = 0x2B;
    i32(v310 + 0x10) = 0;
    i32(v310 + 4) = 0;
    i32(v310 + 8) = 0x378C48;
    i32(frame.sp + 0x152C) = 0x42D4F8 /* "skip" */;
    int32_t v311 = i32(frame.sp + 0x1814);
    i32(frame.sp + 0x1518) = 0x42D4F0 /* "race" */;
    i32(frame.sp + 0x14DC) = 0x42D4C8 /* "pts1" */;
    i32(frame.sp + 0x14F0) = 0x42D4D0 /* "pts_last1" */;
    i32(frame.sp + 0x1504) = 0x42D4E0 /* "winnings1" */;
    i32(v311 + 4) = 8;
    i32(frame.sp + 0x1540) = 0x42C990;
    i32(v311 + 8) = 0x378C00;
    i32(v311 + 0x10) = 0;
    i32(v311 + 0xC) = 0;
    uint64_t v315 = u64(0x4DDB28);
    int32_t v316 = i32(0x4DDB30);
    u64(frame.sp + 0x1554) = u64(0x4DDB20);
    u64(frame.sp + 0x155C) = v315;
    i32(frame.sp + 0x1564) = v316;
    call(f_003A5FD0, 0x37956C, v302, 0, 0x14);
    i32(frame.sp + 0x1594) = i32(frame.sp + 0x1800);
    i32(frame.sp + 0x1590) = 0x42D500 /* "turaceday.lyt" */;
    u64(frame.sp + 0x1570) = u64(frame.sp + 0x1590);
    u64(frame.sp + 0x1578) = u64(frame.sp + 0x1598);
    i32(frame.sp + 0x1580) = i32(frame.sp + 0x15A0);
    if (call(f_0036E868, 0x3795B0) != 0) {
        v339 = 0;
    } else {
        int32_t v334 = call(f_00270C10, 0x3795CC, i32(frame.sp + 0x17CC), -999, -999, 3);
        v339 = v334 != 0x2A ? v334 : (int32_t)i32(frame.sp + 0x1378);
    }
    int32_t v341 = i32(frame.sp + 0x17E4);
    i32(0x3E5B84) = 0;
    call(f_002754E8, 0x3795EC, v341, 2);
    call(f_0037B770, 0x3795F8, v57, 2);
    call(f_0037B688, 0x379604, i32(frame.sp + 0x17F4), 2);
    return ret(v339);
}
DECOMP_PORT(00378E50, 0)

// EventListUpdate
static void decomp_00379640(void) {
    Frame frame(0x40);
    int32_t v8 = call(f_00274FC8, 0x379660, i32(0x3E5BA8));
    if (v8 != i32(0x3E5BAC)) {
        int32_t v16 = call(f_00120CE0, 0x37967C, v8);
        int32_t v20 = call(f_00125388, 0x379684, v16);
        int32_t v23 = i32(v20 + 8);
        int32_t v26 = i32(i32(0x3E5BA0));
        int32_t v27 = call(f_0010B000, 0x379698, v23);
        int32_t v36 = call_at(i32(v26 + 0x18), 0x3796B0, i32(0x3E5BA0), v27, 0x42D510 /* "EVENT DESCRIPTION NOT FOUND" */);
        if (call(f_003A78A0, 0x3796BC, v36) >= 0x400) {
            call(f_003A7068, 0x3796EC, i32(0x3E5B9C), 0x42D530 /* "EVENT DESCRIPTION IS TOO LONG!" */);
            int32_t v62 = call(f_0010B000, 0x3796FC, v23);
            call(f_00331E48, 0x37970C, 0x42D550, v62, v36);
        } else {
            call(f_003A778C, 0x3796D4, i32(0x3E5B9C), v36);
        }
    }
    return ret(0);
}
DECOMP_PORT(00379640, 0)

// EventListScreen
static void decomp_00379728(void) {
    Frame frame(0x1910);
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v75;
    if (call(f_00120C50, 0x379758) == 0) i32(0x3E5BB0) = 0;
    int32_t i = 0;
    int32_t v18 = call(f_00120DA8, 0x37976C);
    if (v18 <= 0) {
        i32(frame.sp + 0x1840) = frame.sp + 0x1220;
        i32(frame.sp + 0x1854) = frame.sp + 0x1240;
        i32(frame.sp + 0x1834) = frame.sp + 0x16B0;
        i32(frame.sp + 0x183C) = frame.sp + 0x16C0;
        i32(frame.sp + 0x1864) = frame.sp + 0x1710;
        v37 = frame.sp + 0x1190;
        i32(frame.sp + 0x1844) = frame.sp + 0x1758;
        v38 = frame.sp + 0x1730;
        i32(frame.sp + 0x1850) = frame.sp + 0x176C;
        v39 = frame.sp + 0x1744;
        i32(frame.sp + 0x1858) = frame.sp + 0x1780;
        i32(frame.sp + 0x1848) = frame.sp + 0x12B0;
        i32(frame.sp + 0x1860) = frame.sp + 0x1794;
        i32(frame.sp + 0x1830) = frame.sp + 0x17A8;
        i32(frame.sp + 0x1838) = frame.sp + 0x17BC;
        i32(frame.sp + 0x185C) = frame.sp + 0x1810;
        i32(frame.sp + 0x184C) = frame.sp + 0x17F0;
        v75 = i32(frame.sp + 0x1840);
    } else {
        i32(frame.sp + 0x1840) = frame.sp + 0x1220;
        i32(frame.sp + 0x1854) = frame.sp + 0x1240;
        i32(frame.sp + 0x1834) = frame.sp + 0x16B0;
        i32(frame.sp + 0x183C) = frame.sp + 0x16C0;
        i32(frame.sp + 0x1864) = frame.sp + 0x1710;
        i32(frame.sp + 0x1844) = frame.sp + 0x1758;
        v37 = frame.sp + 0x1190;
        i32(frame.sp + 0x1850) = frame.sp + 0x176C;
        v38 = frame.sp + 0x1730;
        i32(frame.sp + 0x1858) = frame.sp + 0x1780;
        v39 = frame.sp + 0x1744;
        i32(frame.sp + 0x1848) = frame.sp + 0x12B0;
        i32(frame.sp + 0x1860) = frame.sp + 0x1794;
        i32(frame.sp + 0x1830) = frame.sp + 0x17A8;
        i32(frame.sp + 0x1838) = frame.sp + 0x17BC;
        i32(frame.sp + 0x185C) = frame.sp + 0x1810;
        i32(frame.sp + 0x184C) = frame.sp + 0x17F0;
        for (;;) {
            int32_t v40 = i * 4;
            int32_t v43 = frame.sp + i * 0x80 + 0x90;
            i32(frame.sp + v40) = i;
            int32_t v45 = call(f_00120CE0, 0x379814, i);
            ++i;
            int32_t v49 = call(f_00125388, 0x379820, v45);
            int32_t v54 = call(f_0010AFA0, 0x37982C, i32(v49 + 8));
            int32_t v57 = i32(v49 + 0x20);
            int32_t v64 = call_at(i32(i32(v57) + 0x18), 0x379848, v57, 0x42D578 /* "friendly_name" */, v54, 0x430000);
            call(f_003A7C70, 0x379858, v43, v64, 0x80);
            i8(v43 + 0x7F) = 0;
            i32(v37 + v40) = v43;
            if (i >= v18) {
                v75 = i32(frame.sp + 0x1840);
                break;
            }
        }
    }
    call(f_00274E80, 0x379908, v75, v37, frame.sp, i, 0);
    int32_t v98 = i32(0x3E5BB0);
    if (v98 < 0 || v98 >= i) i32(0x3E5BB0) = 0;
    call(f_002750A0, 0x37994C, i32(frame.sp + 0x1840), i32(0x3E5BB0));
    int32_t v114 = call(f_00120C50, 0x379954);
    int32_t v118 = call(f_00120D78, 0x37995C);
    call(f_003A7068, 0x379970, i32(frame.sp + 0x1854), 0x42D588 /* "Event %d of %d" */, v114 + 1, v118);
    i8(frame.sp + 0x12B0) = 0;
    int32_t v134 = i32(0x42D3E8);
    u64(frame.sp + 0x16B0) = u64(0x42D3E0);
    i32(frame.sp + 0x16B8) = v134;
    call(f_00275420, 0x3799A8, i32(frame.sp + 0x183C), i32(frame.sp + 0x1834), 3, 1);
    i32(i32(frame.sp + 0x1864) + 0x1C) = 1;
    i32(v38 + 4) = 5;
    i32(v38 + 0xC) = 0;
    i32(v38 + 0x10) = 0;
    int32_t v150 = i32(frame.sp + 0x1864);
    i32(v39 + 0x10) = 0;
    i32(v39 + 0xC) = 0;
    i32(v38 + 8) = v150;
    i32(v39 + 4) = 0xF;
    i32(v39 + 8) = i32(frame.sp + 0x183C);
    i32(i32(frame.sp + 0x1844) + 0xC) = 0x64;
    int32_t v164 = i32(frame.sp + 0x1844);
    i32(v164 + 0x10) = 0;
    int32_t v165 = i32(frame.sp + 0x1854);
    i32(v164 + 4) = 3;
    i32(v164 + 8) = v165;
    int32_t v167 = i32(frame.sp + 0x1850);
    i32(v167 + 4) = 0xE;
    i32(v167 + 0x10) = 0;
    i32(v167 + 0xC) = 0;
    i32(v167 + 8) = i32(frame.sp + 0x1840);
    i32(i32(frame.sp + 0x1858) + 4) = 3;
    int32_t v172 = i32(frame.sp + 0x185C);
    i32(i32(frame.sp + 0x1858) + 0xC) = 0x400;
    i32(i32(frame.sp + 0x1858) + 0x10) = 0;
    i32(i32(frame.sp + 0x1858) + 8) = i32(frame.sp + 0x1848);
    int32_t v179 = i32(frame.sp + 0x1860);
    i32(v179 + 0x10) = 0x127;
    i32(frame.sp + 0x1724) = 0x42D7B0;
    i32(frame.sp + 0x1758) = 0x42CE78 /* "tablist" */;
    i32(frame.sp + 0x176C) = 0x42D4B8 /* "events" */;
    i32(v179 + 0xC) = 0x25;
    i32(frame.sp + 0x1720) = 0;
    i32(frame.sp + 0x1730) = 0;
    i32(frame.sp + 0x1744) = 0x42CE78 /* "tablist" */;
    i32(frame.sp + 0x1780) = 0x42D598 /* "event_desc" */;
    i32(v179 + 4) = 6;
    i32(frame.sp + 0x1794) = 0x42C990;
    i32(v179 + 8) = 0;
    int32_t v181 = i32(frame.sp + 0x1830);
    i32(v181 + 4) = 6;
    i32(v181 + 0x10) = 0x125;
    i32(v181 + 0xC) = 0x23;
    i32(v181 + 8) = 0;
    int32_t v182 = i32(frame.sp + 0x1838);
    i32(v182 + 4) = 8;
    i32(frame.sp + 0x17BC) = 0x42C990;
    i32(v182 + 8) = 0x374E70;
    i32(v182 + 0xC) = 2;
    i32(v182 + 0x10) = 0;
    i32(frame.sp + 0x17A8) = 0x42C990;
    uint64_t v185 = u64(0x4DDB28);
    int32_t v186 = i32(0x4DDB30);
    u64(frame.sp + 0x17D0) = u64(0x4DDB20);
    u64(frame.sp + 0x17D8) = v185;
    i32(frame.sp + 0x17E0) = v186;
    call(f_003A5FD0, 0x379B38, v172, 0, 0x14);
    i32(frame.sp + 0x1810) = 0x42D5A8 /* "tuevent_mp.lyt" */;
    i32(frame.sp + 0x1814) = v38;
    i32(frame.sp + 0x1818) = 0x379640;
    u64(frame.sp + 0x17F0) = u64(frame.sp + 0x1810);
    u64(frame.sp + 0x17F8) = u64(frame.sp + 0x1818);
    i32(frame.sp + 0x1800) = i32(frame.sp + 0x1820);
    int32_t v199 = call(f_00134DD0, 0x379B84, 0x42D5B8 /* "event_desc.val" */);
    i32(0x3E5BA0) = 0;
    i32(0x3E5BA4) = 0;
    if (v199 != 0) {
        int32_t v211 = call_at(i32(i32(v199) + 8), 0x379BB4, v199, 0x42D598 /* "event_desc" */, kKeep, kKeep, kKeep, kKeep, 0x3E0000, 0x3E0000);
        int32_t v214 = i32(v199);
        i32(0x3E5BA0) = v211;
        i32(0x3E5BA4) = call_at(i32(v214 + 8), 0x379BD0, v199, 0x42D5C8 /* "event_desc_xb" */);
    }
    int32_t v226 = i32(frame.sp + 0x1840);
    i32(0x3E5B9C) = i32(frame.sp + 0x1848);
    i32(0x3E5BA8) = v226;
    int32_t v230 = i32(frame.sp + 0x184C);
    i32(0x3E5BAC) = -1;
    int32_t v233 = call(f_00270C10, 0x379C0C, v230, -999, -999, 1);
    i32(0x3E5BAC) = -1;
    i32(0x3E5BA0) = 0;
    i32(0x3E5BA4) = 0;
    i32(0x3E5BA8) = 0;
    i32(0x3E5B9C) = 0;
    if (v199 != 0) call(f_00134D60, 0x379C44, v199);
    int32_t v248 = i32(frame.sp + 0x1864);
    i32(0x3E5BB0) = i32(frame.sp + 0x122C);
    call(f_0037B770, 0x379C5C, v248, 2);
    call(f_002754E8, 0x379C68, i32(frame.sp + 0x183C), 2);
    call(f_00274F20, 0x379C74, i32(frame.sp + 0x1840), 2);
    return ret(v233);
}
DECOMP_PORT(00379728, 0)

// RaceDayLoop
static void decomp_00379CA8(void) {
    Frame frame(0x150);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v20;
    int32_t v30;
    int32_t v37;
    int32_t v55;
    int32_t v62;
    int32_t v63;
    int32_t v64;
    int32_t v65;
    int32_t v69;
    int32_t v104;
    int32_t mode_state;
    int32_t v153;
    v12 = call(f_00120C50, 0x379CD4);
    v20 = v12 == call(f_00120D78, 0x379CDC);
    i32(0x3E5B80) = call(f_00120C50, 0x379CE8);
    if (call(f_002E2D28, 0x379CF4) != 0) {
        v30 = 0;
        if (v20 != 0) return ret(v30);
    }
    i32(0x3E5BF8) = 1;
    i32(frame.sp + 0xC0) = 0x21;
    if (v20 == 0) {
        if (call(f_0013D460, 0x379D3C) < 2) goto L379D5C;
        v37 = 0x24;
        if (call(f_00120C50, 0x379D50) <= 0) goto L379D5C;
    } else {
        v37 = 0x2F;
        if (call(f_002DE250, 0x379D24) == 0) v37 = 0x2E;
    }
    i32(frame.sp + 0xC0) = v37;
L379D5C:
    if (call(f_0036E868, 0x379D64) == 0) {
        call(f_001D2BF0, 0x379D90, 0x42CBB8 /* "rdrace" */, 0);
        v55 = 0;
    } else {
        call(f_001D2BF0, 0x379D78, 0x42D5D8 /* "house" */, 0);
        v55 = 0;
    }
    v62 = 0;
    v63 = 0;
    v64 = 0;
    for (;;) {
        v65 = call(f_00210FB8, 0x379DB8);
        v69 = i32(frame.sp + 0xC0);
        if (v65 > 0) {
            call(f_0036E670, 0x379DB0);
        } else {
            if ((uint32_t)(v69 - 0x20) < (uint32_t)0x10) {
                if (v69 == 0x20 || v69 == 0x2A) goto L37A074;
                if (v69 == 0x21) {
                    if (call(f_002DE250, 0x379E48) == 0) {
                        i32(frame.sp + 0xC0) = call(f_00379728, 0x379E68);
                        goto L37A074;
                    }
                    i32(frame.sp + 0xC0) = call(f_00378E50, 0x379E58);
                    goto L37A074;
                }
                if (v69 == 0x23) {
                    i32(frame.sp + 0xC0) = call(f_00378060, 0x379E38);
                    goto L37A074;
                }
                if (v69 == 0x24) {
                    call(f_0037C8E8, 0x379E24);
                    i32(frame.sp + 0xC0) = 0x21;
                    goto L37A074;
                }
                if (v69 == 0x25) {
                    i32(frame.sp + 0xC0) = call(f_00378808, 0x379E78);
                    goto L37A074;
                }
                if (v69 != 0x26) {
                    if (v69 == 0x27) {
                        if (call(f_0036E7E0, 0x379E98) != 0) {
                            v62 = 1;
                            call(f_001207A8, 0x379EA8);
                            call(f_00201FA0, 0x379EB0);
                            v63 = 0;
                            call(f_00175890, 0x379EB8);
                            call(f_0011F8C0, 0x379EC0, 4);
                            goto L37A090;
                        }
                        if (v20 == 0) goto L379FE4;
                    } else {
                        if (v69 == 0x28) {
                            if (call(f_0036E830, 0x379EE0) == 0) {
                                if (call(f_0036E808, 0x379EF0) == 0) {
                                    v104 = 0x2E;
                                    if (v20 == 0) v104 = 0x25;
                                    i32(frame.sp + 0xC0) = v104;
                                    goto L379F48;
                                }
                            }
                            call(f_001EFBF8, 0x379F04);
                            if (call(f_002DE250, 0x379F0C) != 0) call(f_00374F28, 0x379F28, Num(0.05f));
                            v62 = 1;
                            call(f_00175890, 0x379F30);
                            v55 = 1;
L379F48:
                            v63 = 0;
                            mode_state = call(f_00176798, 0x379F50);
                            call(f_0011F8C0, 0x379F58, mode_state);
                            goto L37A074;
                        }
                        if (v69 != 0x2C) {
                            if (v69 != 0x2E) {
                                if (v69 != 0x2F) goto L379FEC;
                                i32(frame.sp + 0xC0) = call(f_00376348, 0x379E88);
                                goto L37A074;
                            }
                            if (call(f_0013D460, 0x379DF0) != 1) {
                                i32(frame.sp + 0xC0) = call(f_00377600, 0x379E14);
                                goto L37A074;
                            }
                            i32(frame.sp + 0xC0) = call(f_00376F00, 0x379E04);
                            goto L37A074;
                        }
                        call(f_00374C68, 0x379FD0);
                        if (v20 == 0) goto L379FE4;
                    }
                    i32(frame.sp + 0xC0) = 0x2E;
                    goto L37A074;
                }
                i8(frame.sp) = u8(0x42CE48);
                call(f_003A5FD0, 0x379F7C, frame.sp + 1, 0, 0x1F);
                v153 = call(f_0012A280, 0x379F84, 0);
                call(f_003A778C, 0x379F90, frame.sp, v153 + 8);
                call(f_00211160, 0x379F98);
                call(f_003A0B28, 0x379FA8);
                call(f_002156E0, 0x379FB0);
                call(f_0033C150, 0x379FB8);
                call(f_00375020, 0x379FC0);
L379FE4:
                i32(frame.sp + 0xC0) = 0x25;
                goto L37A074;
            }
L379FEC:
            v62 = 1;
            v55 = 1;
            v64 = 1;
            if (call(f_0036E868, 0x379FFC) == 0) {
                if (call(f_002DE250, 0x37A018) != 0 && call(f_003761E8, 0x37A028, i32(frame.sp + 0xC0)) == 0) {
                    i32(frame.sp + 0xC0) = 0x21;
                    v55 = 0;
                    v62 = 0;
                    v64 = 0;
                    v63 = 0;
                    call(f_001D2BF0, 0x37A074, 0x42CBB8 /* "rdrace" */, 1);
                    continue;
                }
                if (call(f_002DE1F8, 0x37A038) != 0) {
                    v62 = 0;
                    call(f_002690E0, 0x37A048);
                }
            } else {
                v63 = 1;
                v62 = 0;
            }
L37A074:
            if (v55 == 0) continue;
L37A090:
            for (;;) {
                if (!(0.0f <= call_f(f_001D3A98, 0x37A098, 0))) {
                    if (v64 != 0) call(f_0036E340, 0x37A0B8, frame.sp + 0xC0, self);
                    if (v62 != 0) {
                        for (;;) {
                            if (call(f_00210FB8, 0x37A0D8) >= 0xFF) break;
                            call(f_0036E670, 0x37A0D0);
                        }
                    }
                    call(f_0036E670, 0x37A0EC);
                    call(f_0036E670, 0x37A0F4);
                    call(f_0036E670, 0x37A0FC);
                    v30 = v63;
                    return ret(v30);
                }
                call(f_0036E670, 0x37A090);
            }
        }
    }
    return ret(v30);
}
DECOMP_PORT(00379CA8, 0)

// CareerResultsStaticInit
static void decomp_0037A128(void) {
    Frame frame(0x10);
    call(f_00119290, 0x37A13C, 0x4DDB38);
    i32(0x4DDB24) = 0x7B;
    i32(0x4DDB18) = 0x7F000000;
    i32(0x4DDB20) = 0;
    i32(0x4DDB30) = 0;
    i32(0x4DDB28) = 0;
    i32(0x4DDB2C) = 0;
    return ret(0x4DDB20);
}
DECOMP_PORT(0037A128, 0)

// PointsUpdaterClear
static void decomp_0037A178(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v4
    i32(self + b * 4 + 0x28) = 0;
    return;
}
DECOMP_PORT(0037A178, kDiffNoResult)

// RaceDayScreenOfMode
static void decomp_0037A188(void) {
    Frame frame(0x10);
    int32_t v6;
    if (call(f_002DE250, 0x37A198) == 0) {
        v6 = call(f_00379728, 0x37A1B8);
    } else {
        v6 = call(f_00378E50, 0x37A1A8);
    }
    return ret(v6);
}
DECOMP_PORT(0037A188, 0)

// GroupVisiblePageOpen
static void decomp_0037A1C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v3 = self;
    int32_t v5 = i32(v3 + 0x18);
    if (v5 >= 0) {
        if (i32(v3 + 0x1C) == 0) {
            v3 = call(f_00271420, 0x37A204, v5);
        } else {
            v3 = call(f_00271490, 0x37A1F4, v5);
        }
    }
    return ret(v3);
}
DECOMP_PORT(0037A1C8, 0)

// GroupVisiblePageDestroy
static void decomp_0037A210(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(0037A210, 0)

// ResultsShowFirst
static void decomp_0037A218(void) {
    Frame frame(0x10);
    if (call(f_00271878, 0x37A228) == 0) {
        call(f_00271490, 0x37A248, 1);
    } else {
        call(f_00271420, 0x37A238, 1);
    }
    return ret(0);
}
DECOMP_PORT(0037A218, 0)

// OrderByPoints
static void decomp_0037A258(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(b + 8) - i32(self + 8));
}
DECOMP_PORT(0037A258, 0)

// StandingsTurnPage
static void decomp_0037A268(void) {
    Frame frame(0x50);
    Num r6 = f32(kRaceClock);
    if (5.0f <= r6 - f32(0x3E5B94)) {
        int32_t v16 = i32(0x3E5B90);
        int32_t v18 = i32(v16 + 0x20);
        call(f_002744D0, 0x37A2C0, v16);
        int32_t v22 = i32(0x3E5B90);
        if (v18 != i32(v22 + 0x20)) {
            f32(0x3E5B94) = r6;
        } else {
            call(f_002743B0, 0x37A2D8, v22, 0);
            f32(0x3E5B94) = r6;
        }
    }
    return ret(0);
}
DECOMP_PORT(0037A268, 0)

// CareerCarDamage
static void decomp_0037A300(void) {
    Frame frame(0x10);
    Num r17;
    int32_t v15;
    int32_t v3 = call(f_002E2EC8, 0x37A310);
    int32_t v7 = call(f_002E4280, 0x37A318, v3);
    int32_t v11 = call(f_002DD718, 0x37A320, i32(v7 + 4));
    call(f_002DD710, 0x37A328, v11);
    v15 = result();
    r17 = result_f();
    return ret_f(r17, v15);
}
DECOMP_PORT(0037A300, kDiffFloatRet)

// RaceDayMayRestart
static void decomp_0037A338(void) {
    Frame frame(0x10);
    return ret(call(f_0036E798, 0x37A348) ^ 1);
}
DECOMP_PORT(0037A338, 0)

// EveResultsPlayerWon
static void decomp_0037A358(void) {
    Frame frame(0x2E0);
    int32_t v5 = call(f_002DE250, 0x37A36C);
    if (v5 != 0) {
        int32_t v9 = -1;
        call(f_00120D10, 0x37A37C, frame.sp);
        int32_t v14 = call(f_0012A2D8, 0x37A384, 0);
        int32_t v17 = i32(frame.sp + 0x1E0);
        int32_t v19 = i32(v14 + 4);
        if (v17 > 0) {
            int32_t i = 1;
            if (i32(frame.sp) != v19) {
                for (;;) {
                    int32_t v24 = i * 0x10;
                    if (i >= v17) break;
                    if (i32(frame.sp + v24) == v19) {
                        v9 = i;
                        break;
                    }
                    ++i;
                }
            } else {
                v9 = 0;
            }
        }
        int32_t v28 = call(f_0012A270, 0x37A3D0);
        int32_t v34 = v9 * 0x10;
        if (v28 == 1) if ((i32(frame.sp + v34 + 4) != 1 ? 0 : v28) != 0) call(f_00190508, 0x37A408, i32(0x3E5B7C));
        v5 = call(f_0022DA38, 0x37A410);
    }
    return ret(v5);
}
DECOMP_PORT(0037A358, 0)

// EveResultsShowWon
static void decomp_0037A428(void) {
    Frame frame(0x2F0);
    int32_t v6;
    int32_t v11;
    int32_t v16;
    int32_t v19;
    int32_t v21;
    int32_t i;
    int32_t v27;
    int32_t v31;
    int32_t v37;
    int32_t v51;
    v6 = call(f_002DE250, 0x37A440);
    if (v6 != 0) {
        v11 = -1;
        call(f_00120D10, 0x37A454, frame.sp);
        v16 = call(f_0012A2D8, 0x37A45C, 0);
        v19 = i32(frame.sp + 0x1E0);
        v21 = i32(v16 + 4);
        if (v19 > 0) {
            if (i32(frame.sp) != v21) {
                i = 1;
                for (;;) {
                    v27 = i * 0x10;
                    if (i >= v19) break;
                    if (i32(frame.sp + v27) == v21) {
                        v11 = i;
                        break;
                    }
                    ++i;
                }
            } else {
                v11 = 0;
            }
        }
        v31 = call(f_0012A270, 0x37A4B4);
        v37 = v11 * 0x10;
        if (v31 == 1) {
            if ((i32(frame.sp + v37 + 4) != 1 ? 0 : v31) != 0) {
                i32(0x3E5B7C) = call(f_00190508, 0x37A4EC, 1);
                v51 = 0x42CDB0 /* "eve_win" */;
                goto L37A504;
            }
        }
        v51 = 0x42CDB8 /* "eve_lose" */;
L37A504:
        call(f_001F0D88, 0x37A50C, v51);
        v6 = call(f_0022DA48, 0x37A514);
    }
    return ret(v6);
}
DECOMP_PORT(0037A428, 0)

// EveResultsPlayerPlace
static void decomp_0037A530(void) {
    Frame frame(0x2E0);
    int32_t v5 = -1;
    call(f_00120D10, 0x37A54C, frame.sp);
    int32_t v11 = call(f_0012A2D8, 0x37A554, 0);
    int32_t v14 = i32(frame.sp + 0x1E0);
    int32_t v16 = i32(v11 + 4);
    if (v14 > 0) {
        int32_t i = 1;
        if (i32(frame.sp) != v16) {
            for (;;) {
                int32_t v21 = i * 0x10;
                if (i >= v14) break;
                if (i32(frame.sp + v21) == v16) {
                    v5 = i;
                    break;
                }
                ++i;
            }
        } else {
            v5 = 0;
        }
    }
    int32_t v25 = call(f_0012A270, 0x37A5A0);
    int32_t v31 = 0;
    if (v25 == 1) v31 = i32(frame.sp + v5 * 0x10 + 4) != 1 ? 0 : v25;
    return ret(v31);
}
DECOMP_PORT(0037A530, 0)

// CareerResultsUnusedZero1
static void decomp_0037A5E8(void) {
    return ret(0);
}
DECOMP_PORT(0037A5E8, 0)

// PointsUpdaterKeyDown
static void decomp_0037A5F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v3 = b & 0xFFFF;
    if (v3 != 0xD) {
        v11 = 0;
        if (v3 != 0x1B) return ret(v11);
    }
    int32_t v13 = call(f_0037C248, 0x37A628);
    if (i32(self + 0x18) >= v13) {
        v11 = 0;
    } else {
        i32(self + 0x18) = call(f_0037C248, 0x37A640);
        v11 = 1;
    }
    return ret(v11);
}
DECOMP_PORT(0037A5F8, 0)

// PointsUpdaterUpdate
static void decomp_0037A658(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    Num r13;
    Num r16;
    Num r20;
    int32_t v23;
    int32_t v32;
    int32_t v35;
    int32_t v38;
    int32_t v47;
    int32_t v53;
    int32_t v54;
    int32_t v60;
    int32_t v61;
    int32_t v64;
    int32_t v65;
    int32_t v68;
    int32_t v98;
    int32_t v188;
    int32_t v334;
    r13 = f32(kRaceClock);
    r16 = r13 - f32(self + 0x4C);
    r20 = r16 / f32(self + 0x50);
    f32(self + 0x54) = bits(to_int(r16 * 650.0f));
    v23 = call(f_0037C248, 0x37A6B8);
    if (!(1.0f <= r20)) {
        if (r20 < 0.0f) {
            v35 = i32(self + 0x18);
            goto L37A70C;
        }
        v32 = i32(self + 0x58);
        if (v32 < 0 || i32(self + 0x54) < v32) goto L37A738;
    }
    v35 = i32(self + 0x18);
L37A70C:
    v38 = v35 + 1;
    if (v35 >= v23) {
        call(f_00271490, 0x37A730, 1);
        call(f_00271570, 0x37A738, 1);
    } else {
        f32(self + 0x4C) = r13;
        i32(self + 0x18) = v38;
        i32(self + 0x54) = 0;
    }
L37A738:
    v47 = call(f_002E27F0, 0x37A740);
    v53 = i32(self + 0x60) * v47;
    v54 = call(f_002E27E8, 0x37A74C);
    v60 = i32(self + 0x5C) * v54;
    v61 = call(f_0012D018, 0x37A758);
    v64 = i32(self + 0x18);
    v65 = v60 + v53;
    v68 = v61 < v65 ? v61 : v65;
    if ((uint32_t)v64 < (uint32_t)7) {
        if (v64 == 1) {
            call(f_0037C300, 0x37A7F0, self, i32(self + 0x20));
            call(f_0037B850, 0x37A7FC, i32(self + 0x20), 3);
            call(f_0037B850, 0x37A808, i32(self + 0x20), 4);
            i32(self + 0x58) = -1;
            f32(self + 0x50) = 0.75f;
            call(f_003A7068, 0x37A830, frame.sp, 0x42CC50, v60);
            v98 = i32(self + 0x20);
        } else {
            if (v64 == 2) {
                call(f_0037C300, 0x37A844, self, i32(self + 0x1C));
                call(f_0037B850, 0x37A850, i32(self + 0x1C), 1);
                i32(i32(self + 0x1C) + 0x34) = -12225;
                i32(self + 0x58) = v53;
                f32(self + 0x50) = 9999.0f;
                call(f_003A7068, 0x37A88C, frame.sp, 0x42CC50, v60);
                call(f_0037B8B0, 0x37A898, i32(self + 0x20), frame.sp);
                call(f_003A7068, 0x37A8A8, frame.sp, 0x42CC50, i32(self + 0x54));
                v98 = i32(self + 0x1C);
            } else {
                if (v64 == 3) {
                    call(f_0037C300, 0x37A8BC, self, i32(self + 0x1C));
                    call(f_0037B850, 0x37A8C8, i32(self + 0x1C), 3);
                    call(f_0037B850, 0x37A8D4, i32(self + 0x1C), 4);
                    f32(self + 0x50) = 0.75f;
                    i32(self + 0x58) = -1;
                    call(f_003A7068, 0x37A900, frame.sp, 0x42CC50, v60);
                    call(f_0037B8B0, 0x37A90C, i32(self + 0x20), frame.sp);
                    call(f_003A7068, 0x37A91C, frame.sp, 0x42CC50, v53);
                    v98 = i32(self + 0x1C);
                } else {
                    if (v64 == 4) {
                        call(f_0037C300, 0x37A930, self, i32(self + 0x24));
                        call(f_0037B850, 0x37A93C, i32(self + 0x24), 1);
                        i32(i32(self + 0x24) + 0x34) = -12225;
                        i32(self + 0x58) = v68;
                        f32(self + 0x50) = 9999.0f;
                        call(f_003A7068, 0x37A978, frame.sp, 0x42CC50, v53);
                        call(f_0037B8B0, 0x37A984, i32(self + 0x1C), frame.sp);
                        call(f_003A7068, 0x37A994, frame.sp, 0x42CC50, v60);
                        call(f_0037B8B0, 0x37A9A0, i32(self + 0x20), frame.sp);
                        v188 = i32(self + 0x54);
                    } else {
                        if (v64 != 5) {
                            if (v64 == 6) {
                                call(f_0037C250, 0x37AA78, self);
                                call(f_003A7068, 0x37AA90, frame.sp, 0x42CC50, v53);
                                call(f_0037B8B0, 0x37AA9C, i32(self + 0x1C), frame.sp);
                                call(f_003A7068, 0x37AAAC, frame.sp, 0x42CC50, v60);
                                call(f_0037B8B0, 0x37AAB8, i32(self + 0x20), frame.sp);
                                call(f_003A7068, 0x37AAC8, frame.sp, 0x42CC50, v68);
                                call(f_0037B8B0, 0x37AAD4, i32(self + 0x24), frame.sp);
                                goto L37AAD4;
                            }
                            call(f_0037C300, 0x37A798, self, i32(self + 0x20));
                            call(f_0037B850, 0x37A7A4, i32(self + 0x20), 1);
                            i32(i32(self + 0x20) + 0x34) = -12225;
                            i32(self + 0x58) = v60;
                            f32(self + 0x50) = 9999.0f;
                            call(f_003A7068, 0x37A7DC, frame.sp, 0x42CC50, i32(self + 0x54));
                            v98 = i32(self + 0x20);
                            goto L37AA60;
                        }
                        if (!(1.0f <= r20)) {
                            call(f_0037C300, 0x37A9E0, self, i32(self + 0x24));
                            call(f_0037B850, 0x37A9EC, i32(self + 0x24), 3);
                            call(f_0037B850, 0x37A9F8, i32(self + 0x24), 4);
                        } else {
                            call(f_0037C250, 0x37A9D0, self);
                        }
                        f32(self + 0x50) = 0.75f;
                        i32(self + 0x58) = -1;
                        call(f_003A7068, 0x37AA24, frame.sp, 0x42CC50, v53);
                        call(f_0037B8B0, 0x37AA30, i32(self + 0x1C), frame.sp);
                        call(f_003A7068, 0x37AA40, frame.sp, 0x42CC50, v60);
                        call(f_0037B8B0, 0x37AA4C, i32(self + 0x20), frame.sp);
                        v188 = v68;
                    }
                    call(f_003A7068, 0x37AA5C, frame.sp, 0x42CC50, v188);
                    v98 = i32(self + 0x24);
                }
            }
        }
L37AA60:
        call(f_0037B8B0, 0x37AA68, v98, frame.sp);
        v334 = self;
        return ret(call(f_0037C168, 0x37AAE0, v334, i32(v334 + 0x18)));
    }
L37AAD4:
    v334 = self;
    return ret(call(f_0037C168, 0x37AAE0, v334, i32(v334 + 0x18)));
}
DECOMP_PORT(0037A658, 0)

// PointsUpdaterClose
static void decomp_0037AB08(void) {
    Frame frame(0x20);
    int32_t v11 = result();
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v6 = i32(self + 0x44);
    if (v6 == 0) {
        v14 = i32(self + 0x48);
    } else {
        v11 = call_at(i32(i32(v6 + 0x80) + 8), 0x37AB34, v6, 3);
        v14 = i32(self + 0x48);
    }
    i32(self + 0x44) = 0;
    if (v14 != 0) v11 = call_at(i32(i32(v14 + 0x80) + 8), 0x37AB50, v14, 3);
    i32(self + 0x48) = 0;
    return ret(v11);
}
DECOMP_PORT(0037AB08, 0)

// PointsUpdaterOpen
static void decomp_0037AB68(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v3 = i32(0x3E5BF8);
    Num r12 = f32(kRaceClock);
    i32(self + 0x54) = 0;
    i32(self + 0x18) = v3 == 0 ? 6 : 0;
    f32(self + 0x4C) = r12;
    int32_t v17 = call(f_00238630, 0x37ABB4, 0x42CC88 /* "counter.sfx" */, 0);
    i32(self + 0x44) = v17;
    if (v17 == 0) call(f_00331E48, 0x37ABC8, 0x42CC98 /* "PointsUpdater: Couldn't get sound counter.sfx!!!" */);
    int32_t v28 = call(f_00238630, 0x37ABD8, 0x42CCD0 /* "fcount.sfx" */, 0);
    i32(self + 0x48) = v28;
    if (v28 == 0) call(f_00331E48, 0x37ABEC, 0x42CCE0 /* "PointsUpdater: Couldn't get sound fcount.sfx!!!" */);
    call(f_0037C250, 0x37ABF4, self);
    int32_t v40 = i32(self + 0x18);
    if (v40 == 6) return ret(v40);
    call(f_00271420, 0x37AC08, 1);
    return tail(frame, f_00271500, 1);
}
DECOMP_PORT(0037AB68, 0)

// PointsUpdaterDestroy
static void decomp_0037AC30(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42D690;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(0037AC30, 0)

// CareerRankPageClear
static void decomp_0037AC48(void) {
    const int32_t self = arg(0);
    int32_t v5;
    i32(self + 0x18) = 0;
    i32(self + 0xB8) = -1;
    int32_t v2 = self + 0x28;
    i32(self + 0x1C) = 0;
    int32_t v3 = 0;
    i32(self + 0x20) = 0;
    i32(self + 0xB4) = 0;
    i32(self + 0xBC) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0xC0) = -1;
    for (;;) {
        i32(v2) = 1;
        v3 += 0x10;
        i32(v2 + 4) = 1;
        v5 = (uint32_t)v3 < (uint32_t)0x20;
        i32(v2 + 8) = 1;
        i32(v2 + 0xC) = 1;
        i32(v2 + 0x10) = 1;
        i32(v2 + 0x14) = 1;
        i32(v2 + 0x18) = 1;
        i32(v2 + 0x1C) = 1;
        i32(v2 + 0x20) = 1;
        i32(v2 + 0x24) = 1;
        i32(v2 + 0x28) = 1;
        i32(v2 + 0x2C) = 1;
        i32(v2 + 0x30) = 1;
        i32(v2 + 0x34) = 1;
        i32(v2 + 0x38) = 1;
        i32(v2 + 0x3C) = 1;
        v2 += 0x40;
        if (v5 == 0) return ret(v5);
    }
}
DECOMP_PORT(0037AC48, kDiffNoResult)

// CareerRankPageKeyDown
static void decomp_0037ACD0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v23;
    int32_t v5 = b & 0xFFFF;
    if (v5 == 0x126) {
        if (i32(self + 0xBC) != 0) {
            call(f_0037C3B8, 0x37AD10, self);
            return ret(0);
        }
        int32_t v30 = i32(self + 0xC4);
        v23 = -1 >= v30 - 1 ? 0 : v30 - 1;
    } else {
        if (v5 != 0x128) return ret(0);
        if (i32(self + 0xBC) != 0) {
            call(f_0037C428, 0x37AD40, self);
            return ret(0);
        }
        int32_t v17 = i32(self + 0xC4);
        int32_t v21 = i32(self + 0x20) - i32(self + 0xB0);
        v23 = v21 >= v17 + 1 ? v17 + 1 : v21;
    }
    i32(self + 0xC4) = v23;
    return ret(0);
}
DECOMP_PORT(0037ACD0, 0)

// CareerRankPageDraw
static void decomp_0037AD78(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v129;
    Num r130;
    int32_t v131;
    Num r151;
    int32_t v152;
    Num r25;
    Num r28;
    Num r29;
    int32_t v31;
    int32_t v32;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v42;
    Num r44;
    int32_t v46;
    int32_t v47;
    int32_t v172;
    int32_t v52;
    int32_t v71;
    int32_t v90;
    int32_t v107;
    int32_t v110;
    int32_t v124;
    r25 = to_float(draw_state::screen_height()) * 0.5f;
    r28 = to_float(page::left(self)) - to_float(draw_state::screen_width()) * 0.5f;
    r29 = r25 - to_float(page::top(self));
    if (i32(self + 0xBC) == 0) {
        v36 = i32(self + 0xC4);
        v31 = i32(self + 0xB0);
    } else {
        v31 = i32(self + 0xB0);
        v32 = i32(self + 0xC0) - v31;
        v36 = 0 >= v32 + 1 ? 0 : v32 + 1;
    }
    v37 = i32(self + 0x20);
    v38 = v36 + v31;
    v39 = v36;
    v40 = v37 < v38;
    v42 = v40 == 0 ? v38 : v37;
    r44 = r29;
    if (v39 < v42) {
        v46 = (v42 - v39) & 3;
        v47 = v39;
        if (v46 == 0) {
L37AF2C:
            for (;;) {
                v107 = call(f_0037C478, 0x37AF34, self, v47);
                v110 = v39 + 1;
                call(f_0029AD68, 0x37AF64, i32(v39 * 4 + i32(self + 0x18)), i32(self + 0xA8), v107, 9, r28, r44, Num(0.0f));
                v124 = v39 + 2;
                v129 = v39 + 3;
                v39 += 4;
                r130 = r44 - to_float(i32(self + 0xAC));
                v131 = call(f_0037C478, 0x37AF88, self, v110);
                call(f_0029AD68, 0x37AFB4, i32(v110 * 4 + i32(self + 0x18)), i32(self + 0xA8), v131, 9, r28, r130, Num(0.0f));
                r151 = r130 - to_float(i32(self + 0xAC));
                v152 = call(f_0037C478, 0x37AFCC, self, v124);
                call(f_0029AD68, 0x37AFF8, i32(v124 * 4 + i32(self + 0x18)), i32(self + 0xA8), v152, 9, r28, r151, Num(0.0f));
                r44 = r151 - to_float(i32(self + 0xAC));
                v172 = call(f_0037C478, 0x37B010, self, v129);
                call(f_0029AD68, 0x37B03C, i32(v129 * 4 + i32(self + 0x18)), i32(self + 0xA8), v172, 9, r28, r44, Num(0.0f));
                break;
            }
        } else {
            if (v46 >= 2) {
                if (v46 >= 3) {
                    v52 = call(f_0037C478, 0x37AE64, self, v47);
                    call(f_0029AD68, 0x37AE90, i32(v39 * 4 + i32(self + 0x18)), i32(self + 0xA8), v52, 9, r28, r44, Num(0.0f));
                    ++v39;
                    r44 -= to_float(i32(self + 0xAC));
                    v47 = v39;
                }
                v71 = call(f_0037C478, 0x37AEAC, self, v47);
                call(f_0029AD68, 0x37AED8, i32(v39 * 4 + i32(self + 0x18)), i32(self + 0xA8), v71, 9, r28, r44, Num(0.0f));
                ++v39;
                r44 -= to_float(i32(self + 0xAC));
                v47 = v39;
            }
            v90 = call(f_0037C478, 0x37AEF4, self, v47);
            call(f_0029AD68, 0x37AF20, i32(v39 * 4 + i32(self + 0x18)), i32(self + 0xA8), v90, 9, r28, r44, Num(0.0f));
            ++v39;
        }
        r25 = to_float(i32(self + 0xAC));
        v40 = v39 < v42;
        r44 -= r25;
        if (v40 != 0) {
            v47 = v39;
            goto L37AF2C;
        }
    }
    return ret_f(r25, v40);
}
DECOMP_PORT(0037AD78, kDiffFloatRet)

// CareerRankPageClose
static void decomp_0037B080(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_00298B00, 0x37B098, i32(self + 0xA8));
    i32(self + 0xA8) = 0;
    return ret(v7);
}
DECOMP_PORT(0037B080, 0)

// CareerRankPageOpen
static void decomp_0037B0B0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = call(f_00298900, 0x37B0CC, 0x42CC00 /* "arenacb.gtx" */);
    i32(self + 0xA8) = v8;
    int32_t v12 = call(f_0029B2C8, 0x37B0D8, v8);
    i32(self + 0xAC) = v12;
    int32_t v19 = i32(self + 0x20);
    i32(self + 0xC4) = 0;
    Num r21 = to_float(page::height(self)) / to_float(v12);
    int32_t v23 = to_int(r21);
    int32_t v24 = v19 < v23;
    i32(self + 0xB0) = v24 == 0 ? v23 : v19;
    return ret_f(r21, v24);
}
DECOMP_PORT(0037B0B0, kDiffFloatRet)

// CareerRankPageDestroy
static void decomp_0037B128(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42D6F0;
    call(f_0037AC48, 0x37B150, self);
    i32(0x3E5B8C) = 0;
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(0037B128, 0)

// CareerMoneyPageClear
static void decomp_0037B178(void) {
    const int32_t self = arg(0);
    int32_t v5;
    i32(self + 0x18) = 0;
    i32(self + 0xC0) = -1;
    int32_t v2 = self + 0x30;
    i32(self + 0x1C) = 0;
    int32_t v3 = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0xBC) = 0;
    i32(self + 0xC4) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0xC8) = -1;
    for (;;) {
        i32(v2) = 1;
        v3 += 0x10;
        i32(v2 + 4) = 1;
        v5 = (uint32_t)v3 < (uint32_t)0x20;
        i32(v2 + 8) = 1;
        i32(v2 + 0xC) = 1;
        i32(v2 + 0x10) = 1;
        i32(v2 + 0x14) = 1;
        i32(v2 + 0x18) = 1;
        i32(v2 + 0x1C) = 1;
        i32(v2 + 0x20) = 1;
        i32(v2 + 0x24) = 1;
        i32(v2 + 0x28) = 1;
        i32(v2 + 0x2C) = 1;
        i32(v2 + 0x30) = 1;
        i32(v2 + 0x34) = 1;
        i32(v2 + 0x38) = 1;
        i32(v2 + 0x3C) = 1;
        v2 += 0x40;
        if (v5 == 0) return ret(v5);
    }
}
DECOMP_PORT(0037B178, kDiffNoResult)

// CareerMoneyPageKeyDown
static void decomp_0037B208(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v23;
    int32_t v5 = b & 0xFFFF;
    if (v5 == 0x126) {
        if (i32(self + 0xC4) != 0) {
            call(f_0037C558, 0x37B248, self);
            return ret(0);
        }
        int32_t v30 = i32(self + 0xCC);
        v23 = -1 >= v30 - 1 ? 0 : v30 - 1;
    } else {
        if (v5 != 0x128) return ret(0);
        if (i32(self + 0xC4) != 0) {
            call(f_0037C5C8, 0x37B278, self);
            return ret(0);
        }
        int32_t v17 = i32(self + 0xCC);
        int32_t v21 = i32(self + 0x28) - i32(self + 0xB8);
        v23 = v21 >= v17 + 1 ? v17 + 1 : v21;
    }
    i32(self + 0xCC) = v23;
    return ret(0);
}
DECOMP_PORT(0037B208, 0)

// CareerMoneyPageDraw
static void decomp_0037B2B0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v130;
    Num r32;
    Num r34;
    Num r35;
    int32_t v37;
    int32_t v38;
    int32_t v42;
    int32_t v43;
    int32_t v44;
    int32_t v45;
    int32_t v46;
    int32_t v48;
    Num r50;
    int32_t v61;
    int32_t v63;
    int32_t v66;
    Num r83;
    int32_t v84;
    Num r85;
    int32_t v87;
    int32_t v88;
    int32_t v90;
    int32_t v93;
    Num r109;
    int32_t v121;
    int32_t v125;
    r32 = to_float(draw_state::screen_height()) * 0.5f;
    r34 = r32 - to_float(page::top(self));
    r35 = to_float(page::left(self)) - to_float(draw_state::screen_width()) * 0.5f + f32(self + 0x20);
    if (i32(self + 0xC4) == 0) {
        v42 = i32(self + 0xCC);
        v37 = i32(self + 0xB8);
    } else {
        v37 = i32(self + 0xB8);
        v38 = i32(self + 0xC8) - v37;
        v42 = 0 >= v38 + 1 ? 0 : v38 + 1;
    }
    v43 = i32(self + 0x28);
    v44 = v42 + v37;
    v45 = v42;
    v46 = v43 < v44;
    v48 = v46 == 0 ? v44 : v43;
    r50 = r34;
    if (v45 < v48) {
        v61 = v45;
        if (((v48 - v45) & 1) == 0) {
L37B424:
            for (;;) {
                v90 = call(f_0037C618, 0x37B42C, self, v61);
                v93 = v45 * 4;
                call(f_0029B0E8, 0x37B464, i32(v93 + i32(self + 0x18)), i32(self + 0xB0), v90, 0xA, r35, r50, Num(0.95f), Num(0.0f), Num(1.0f));
                r109 = r35 + 10.0f;
                v121 = v45 + 1;
                call(f_0029B0E8, 0x37B49C, i32(v93 + i32(self + 0x1C)), i32(self + 0xB0), v90, 9, r109, r50, Num(0.95f), Num(0.0f), Num(1.0f));
                v125 = v121 * 4;
                v45 += 2;
                r50 -= to_float(i32(self + 0xB4));
                v130 = call(f_0037C618, 0x37B4BC, self, v121);
                call(f_0029B0E8, 0x37B4F0, i32(v125 + i32(self + 0x18)), i32(self + 0xB0), v130, 0xA, r35, r50, Num(0.95f), Num(0.0f), Num(1.0f));
                r85 = r50;
                v84 = i32(self + 0xB0);
                r83 = r109;
                v87 = v130;
                v88 = i32(v125 + i32(self + 0x1C));
                break;
            }
        } else {
            v63 = call(f_0037C618, 0x37B3C0, self, v61);
            v66 = v45 * 4;
            call(f_0029B0E8, 0x37B3F8, i32(v66 + i32(self + 0x18)), i32(self + 0xB0), v63, 0xA, r35, r50, Num(0.95f), Num(0.0f), Num(1.0f));
            ++v45;
            r83 = r35 + 10.0f;
            v84 = i32(self + 0xB0);
            r85 = r50;
            v87 = v63;
            v88 = i32(v66 + i32(self + 0x1C));
        }
        call(f_0029B0E8, 0x37B520, v88, v84, v87, 9, r83, r85, Num(0.95f), Num(0.0f), Num(1.0f));
        r32 = to_float(i32(self + 0xB4));
        v46 = v45 < v48;
        r50 -= r32;
        if (v46 != 0) {
            v61 = v45;
            goto L37B424;
        }
    }
    return ret_f(r32, v46);
}
DECOMP_PORT(0037B2B0, kDiffFloatRet)

// CareerMoneyPageClose
static void decomp_0037B570(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_00298B00, 0x37B588, i32(self + 0xB0));
    i32(self + 0xB0) = 0;
    return ret(v7);
}
DECOMP_PORT(0037B570, 0)

// CareerMoneyPageOpen
static void decomp_0037B5A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t i = 0;
    int32_t v10 = call(f_00298900, 0x37B5C4, 0x42CC00 /* "arenacb.gtx" */);
    i32(self + 0xB0) = v10;
    int32_t v14 = call(f_0029B2C8, 0x37B5D0, v10);
    int32_t v22 = i32(self + 0x28);
    i32(self + 0x20) = 0;
    f32(self + 0xB4) = bits(to_int(to_float(v14) * 0.95f));
    if (v22 > 0) {
        for (;;) {
            int32_t v26 = i * 4;
            ++i;
            Num r34 = call_f(f_0029B2D0, 0x37B62C, i32(self + 0xB0), i32(v26 + i32(self + 0x18)), Num(1.0f));
            v22 = i32(self + 0x28);
            f32(self + 0x20) = max(r34, f32(self + 0x20));
            if (i >= v22) break;
        }
    }
    i32(self + 0xCC) = 0;
    Num r44 = to_float(page::height(self)) / to_float(i32(self + 0xB4));
    int32_t v46 = to_int(r44);
    int32_t v47 = v22 < v46;
    i32(self + 0xB8) = v47 == 0 ? v46 : v22;
    return ret_f(r44, v47);
}
DECOMP_PORT(0037B5A0, kDiffFloatRet)

// CareerMoneyPageDestroy
static void decomp_0037B688(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42D750;
    call(f_0037B178, 0x37B6B0, self);
    i32(0x3E5B88) = 0;
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(0037B688, 0)

// ReplayPageMoveChoice
static void decomp_0037B6D8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = b & 0xFFFF;
    int32_t v8 = i32(self + 0x1C);
    int32_t v11 = i32(0x42CBD0);
    u64(frame.sp) = u64(0x42CBC8);
    i32(frame.sp + 8) = v11;
    int32_t v12 = v8;
    if (v5 == 0x125) {
        v8 = -1 >= v8 - 1 ? 2 : v8 - 1;
    } else if (v5 == 0x127) v8 = v8 + 1 >= 3 ? 0 : v8 + 1;
    if (v8 != v12) call(f_0037C6F8, 0x37B758);
    return ret(0);
}
DECOMP_PORT(0037B6D8, 0)

// ReplayPageShowModeJump
static void decomp_0037B768(void) {
    const int32_t self = arg(0);
    return tail(f_0037C728, self);
}
DECOMP_PORT(0037B768, 0)

// CareerResultsChoiceDestroy
static void decomp_0037B770(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(0037B770, 0)

// PointFromWhole2
static void decomp_0037B778(void) {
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
DECOMP_PORT(0037B778, kDiffFloatRet)

// PointFromMiddle
static void decomp_0037B7A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    f32(c) = to_float(self) - to_float(draw_state::screen_width()) * 0.5f;
    Num r18 = to_float(draw_state::screen_height()) * 0.5f - to_float(b);
    f32(d) = r18;
    return ret_f(r18, 0x3E0000);
}
DECOMP_PORT(0037B7A0, kDiffFloatRet)

// CoolTextStart
static void decomp_0037B7F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r13;
    int32_t v10 = -1;
    i32(self + 0x2C) = 9;
    f32(self + 0x30) = 1.0f;
    i32(self + 0x34) = -1;
    if (i32(self + 0x38) != 0) {
        call(f_0029E6E0, 0x37B838);
        v10 = result();
        r13 = result_f();
        f32(self + 0x3C) = r13;
        i32(self + 0x38) = 0;
    }
    return ret(v10);
}
DECOMP_PORT(0037B7F8, kDiffNoResult)

// CoolTextStartOnce
static void decomp_0037B850(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_0037C7E0, 0x37B86C, self, b);
    if (v9 != 0) return ret(v9);
    f32(self + 0x3C) = call_f(f_0029E6E0, 0x37B87C);
    return tail(frame, f_0037C7C8, self, b);
}
DECOMP_PORT(0037B850, kDiffNoResult)

// CoolTextSetText
static void decomp_0037B8B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_003A778C, i32(self + 0x20), b);
}
DECOMP_PORT(0037B8B0, kDiffNoResult)
