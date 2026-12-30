// The page to choose an Eve in a Career, and the car for it.
// Files: choose_eve.lyt, chchoose_eve.lyt, tuevedrive.lyt, rank_update.lyt, rank_display.lyt, saveprompt.lyt, endsection.lyt, last_eve.lyt.
// Names it looks up (settings, widgets, parts): Town, eve3, buttons, min_rank, max_rank, your_rank, purse, visited4, best_finish, tablist, msg,
// eve2, visited1, eve1, visited2, visited3, eve4, drive, rankupdate, message, opened, money, excite_winnings, winnings, new_hits, hit_eq, kill_eq,
// total_hits, kills, total_rep, bank, rtt, rank, rank_list, yes, Congratulations, endsection, bullet1, bullet2, bullet3, congrats, title, bullet4,
// money_won, time, home, eves_raced, eves_won, nge, place, name.
// State: 0x3E5B54, 0x4DDAB8, 0x4DDAC0, 0x4DDAB0, 0x3E5B68, 0x3E5B50, 0x4DD6C0, 0x4DD6C8, 0x4DD6B8, 0x4DDAA8.
// Called by: town, career_pages.
// Native code around it: hle_career.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/page.h"
#include "layout/view.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_0011D750(void), f_001237B0(void), f_001252F0(void), f_00125558(void), f_00125590(void);
void f_0012A560(void), f_001D2DC8(void), f_0020EEC0(void), f_0020F168(void), f_00210FB8(void), f_00270C10(void), f_00271420(void);
void f_00271490(void), f_00271500(void), f_00271878(void), f_00273E88(void), f_002740B0(void), f_00274268(void), f_002743F0(void);
void f_00274E80(void), f_00274F20(void), f_00274FC8(void), f_00275420(void), f_002754E8(void), f_002CD3F8(void), f_002E0380(void);
void f_002E0568(void), f_002E0B18(void), f_002E0B50(void), f_002E0BF0(void), f_002E0C70(void), f_002E0C80(void), f_002E0C90(void);
void f_002E0CA0(void), f_002E0CE0(void), f_002E0D50(void), f_002E0F10(void), f_002E0F30(void), f_002E1710(void), f_002E1BB0(void);
void f_002E1D38(void), f_002E1D98(void), f_002E27E8(void), f_002E27F0(void), f_002E27F8(void), f_002E2838(void), f_002E2850(void);
void f_002E2A70(void), f_002E2F38(void), f_002E5038(void), f_002E5068(void), f_002E5088(void), f_002E51E0(void), f_002E51F8(void);
void f_002E5200(void), f_002E5238(void), f_002E5248(void), f_002E52B8(void), f_002E6338(void), f_00331DF0(void), f_00331E48(void);
void f_0034E120(void), f_0034E198(void), f_0034E530(void), f_0034E8D0(void), f_0034F670(void), f_0036D5D0(void), f_003712D0(void);
void f_00371C50(void), f_00371DC8(void), f_00372000(void), f_00372160(void), f_003721D0(void), f_003722F8(void), f_003724C8(void);
void f_00372FD8(void), f_00373008(void), f_00373200(void), f_00373A30(void), f_00373AC0(void), f_00374888(void), f_00382380(void);
void f_003830E0(void), f_00385C40(void), f_003A3CC8(void), f_003A5FD0(void), f_003A6130(void), f_003A7068(void), f_003A778C(void);
}

using namespace decomp_lang;

// ChooseEve
static void decomp_003711E8(void) {
    Frame frame(0x80);
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v30;
    i32(0x3E5B54) = 0;
    if (call(f_002E27F8, 0x371218, 2) == 0) {
        v21 = 0;
        i32(frame.sp) = -500;
        v22 = -500;
        for (;;) {
            if (v22 != -500) {
                call(f_00331DF0, 0x3712A0, 0x42BF58 /* "TUChooseEveDo: unexpected mode %d" */, v22);
            } else {
                v30 = call(f_003712D0, 0x371268, frame.sp, frame.sp + 4);
                v22 = i32(frame.sp);
                v21 = v30;
                if (v22 != -502) goto L3712A4;
                v21 = call(f_003721D0, 0x371280, i32(frame.sp + 4), frame.sp);
            }
L3712A0:
            for (;;) {
                v22 = i32(frame.sp);
                break;
            }
L3712A4:
            v20 = v21;
            if (v22 == -1) break;
            if (v22 == -501) {
                v21 = call(f_003724C8, 0x371290, frame.sp);
                goto L3712A0;
            }
        }
    } else {
        call(f_00385C40, 0x371228, 4);
        v20 = 0;
    }
    return ret(v20);
}
DECOMP_PORT_INSIDE(003711E8, 0)

// ChooseEveScreen
static void decomp_003712D0(void) {
    Frame frame(0xF10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v256;
    int32_t v257;
    int32_t v259;
    int32_t v260;
    int32_t v262;
    int32_t v263;
    int32_t v264;
    int32_t v265;
    int32_t v267;
    int32_t v270;
    int32_t v16;
    int32_t v17;
    int32_t v273;
    int32_t v274;
    int32_t v276;
    int32_t i;
    int32_t v26;
    int32_t v278;
    int32_t v280;
    int32_t v281;
    int32_t v282;
    int32_t v283;
    uint64_t v286;
    int32_t v287;
    int32_t v303;
    int32_t v309;
    int32_t v311;
    int32_t v68;
    int32_t v324;
    int32_t v71;
    int32_t v77;
    int32_t v78;
    int32_t v338;
    int32_t v339;
    int32_t v89;
    int32_t v350;
    int32_t v354;
    int32_t v104;
    int32_t v105;
    int32_t v107;
    int32_t v111;
    int32_t v112;
    int32_t v113;
    int32_t v114;
    int32_t v115;
    int32_t v120;
    int32_t v121;
    int32_t v125;
    int32_t v126;
    int32_t v128;
    int32_t v129;
    int32_t v384;
    int32_t v137;
    int32_t v138;
    int32_t v394;
    int32_t v152;
    int32_t v172;
    int32_t v174;
    int32_t v184;
    int32_t v194;
    int32_t v202;
    int32_t v208;
    int32_t v216;
    int32_t v222;
    int32_t v230;
    int32_t v246;
    int32_t v249;
    int32_t v250;
    int32_t v251;
    int32_t v254;
    int32_t v255;
    i32(frame.sp + 0xDE4) = self;
    i32(frame.sp + 0xDE8) = b;
    v16 = 0;
    v17 = call(f_003722F8, 0x371314, 0, frame.sp);
    call(f_001D2DC8, 0x371320, v17, 1);
    i = 0;
    v26 = call(f_002E0F10, 0x371328);
    i32(frame.sp + 0xE20) = frame.sp + 0x20;
    i32(frame.sp + 0xE50) = frame.sp + 0xB30;
    i32(frame.sp + 0xE18) = frame.sp + 0xBC0;
    i32(frame.sp + 0xE28) = frame.sp + 0xBD4;
    i32(frame.sp + 0xE30) = frame.sp + 0xBE8;
    i32(frame.sp + 0xE38) = frame.sp + 0xBFC;
    i32(frame.sp + 0xE44) = frame.sp + 0xC10;
    i32(frame.sp + 0xE4C) = frame.sp + 0xC24;
    i32(frame.sp + 0xE58) = frame.sp + 0xC38;
    i32(frame.sp + 0xE60) = frame.sp + 0xC4C;
    i32(frame.sp + 0xDF4) = frame.sp + 0xC60;
    i32(frame.sp + 0xDFC) = frame.sp + 0xC74;
    i32(frame.sp + 0xE04) = frame.sp + 0xC88;
    i32(frame.sp + 0xE40) = frame.sp + 0x60;
    i32(frame.sp + 0xE0C) = frame.sp + 0xC9C;
    i32(frame.sp + 0xE14) = frame.sp + 0xCB0;
    i32(frame.sp + 0xE1C) = frame.sp + 0xCC4;
    i32(frame.sp + 0xE64) = frame.sp + 0xA0;
    i32(frame.sp + 0xE2C) = frame.sp + 0xCD8;
    i32(frame.sp + 0xE34) = frame.sp + 0xCEC;
    i32(frame.sp + 0xE3C) = frame.sp + 0xD00;
    i32(frame.sp + 0xE08) = frame.sp + 0xE0;
    i32(frame.sp + 0xE48) = frame.sp + 0xD14;
    i32(frame.sp + 0xE54) = frame.sp + 0xD28;
    i32(frame.sp + 0xE5C) = frame.sp + 0xD3C;
    i32(frame.sp + 0xDF0) = frame.sp + 0xD50;
    i32(frame.sp + 0xDF8) = frame.sp + 0xD64;
    i32(frame.sp + 0xE00) = frame.sp + 0xD78;
    i32(frame.sp + 0xE10) = frame.sp + 0xDA0;
    i32(frame.sp + 0xE24) = frame.sp + 0xDC0;
    for (;;) {
        if (i >= call(f_002E5238, 0x371474)) {
            i32(0x4DDAA8) = v16;
            v68 = 0;
            if (v16 > 0) {
                for (;;) {
                    v71 = v68 * 4;
                    v77 = i32(frame.sp + 0xE20) + v68 * 0x40;
                    ++v68;
                    v78 = call(f_00125558, 0x3714B8, i32(v71 + 0x4DD6D8));
                    call(f_003A778C, 0x3714C4, v77, v78 + 0x28);
                    v89 = i32(v71 + 0x4DD6D8);
                    i32(frame.sp + v71 + 0xA60) = v77;
                    i32(v71 + 0x4DD780) = call(f_002E0B18, 0x3714E4, v89, frame.sp + 0xDE0) != 0;
                    if (v68 >= v16) {
                        if (v68 >= 0x29) goto L371610;
                        break;
                    }
                }
            }
            v104 = v68 * 4;
            v105 = v68 * 0x40;
            v107 = (0x29 - v68) & 3;
            v111 = frame.sp + v105 + 0x20;
            v112 = v104 + 0x4DD780;
            v113 = u8(0x42BF28);
            v114 = v104 + frame.sp + 0xA60;
            v115 = v105 + i32(frame.sp + 0xE20);
            if (v107 != 0) {
                i8(v111) = v113;
                if (v107 >= 2) {
                    if (v107 >= 3) {
                        ++v68;
                        i32(v114) = v115;
                        v111 += 0x40;
                        i32(v112) = 0;
                        v114 += 4;
                        v112 += 4;
                        v115 += 0x40;
                        i8(v111) = v113;
                    }
                    ++v68;
                    i32(v114) = v115;
                    v111 += 0x40;
                    i32(v112) = 0;
                    v114 += 4;
                    v112 += 4;
                    v115 += 0x40;
                    i8(v111) = v113;
                }
                ++v68;
                i32(v114) = v115;
                v111 += 0x40;
                i32(v112) = 0;
                v114 += 4;
                v112 += 4;
                v115 += 0x40;
                if (v68 >= 0x29) goto L371610;
            }
            for (;;) {
                i8(v111) = v113;
                i32(v114) = v115;
                v120 = v115 + 0x80;
                i8(v111 + 0x40) = v113;
                v121 = v115 + 0xC0;
                i32(v114 + 4) = v115 + 0x40;
                v68 += 4;
                i8(v111 + 0x80) = v113;
                v115 += 0x100;
                i32(v114 + 8) = v120;
                i8(v111 + 0xC0) = v113;
                i32(v114 + 0xC) = v121;
                v111 += 0x100;
                i32(v112) = 0;
                v114 += 0x10;
                i32(v112 + 4) = 0;
                i32(v112 + 8) = 0;
                i32(v112 + 0xC) = 0;
                v112 += 0x10;
                if (v68 >= 0x29) break;
            }
L371610:
            v125 = i32(frame.sp + 0xE20);
            if (i32(0x3E5B54) != 0) {
                v126 = v16 * 0x40;
                v128 = v16 * 4;
                v129 = v126 + frame.sp;
                v137 = i32(0x42BF88 /* "Town" */);
                v138 = i8(0x42BF8C);
                u64(v129 + 0x20) = u64(0x42BF80 /* "Back to Town" */);
                i32(v129 + 0x28) = v137;
                i8(v129 + 0x2C) = v138;
                i32(v128 + 0x4DD6D8) = -1;
                ++v16;
                i32(frame.sp + v128 + 0xA60) = v125 + v126;
            }
            call(f_00274E80, 0x3716A4, frame.sp + 0xB10, frame.sp + 0xA60, 0x4DD6D8, v16, 0);
            i32(0x3E5B50) = frame.sp + 0xB10;
            v152 = call(f_002E0F10, 0x3716B0);
            call(f_003A7068, 0x3716C0, i32(frame.sp + 0xE50), 0x42BF90 /* "Current Rank: %d" */, v152 + 1);
            call(f_00275420, 0x3716D8, frame.sp + 0xB70, 0x3E5B58, 2, 0);
            if (i32(0x3E5B54) == 0) {
                v172 = 0x42BFC0 /* "choose_eve.lyt" */;
            } else {
                v172 = 0x42BFA8 /* "chchoose_eve.lyt" */;
            }
            i32(frame.sp + 0xDEC) = v172;
            v174 = i32(frame.sp + 0xE18);
            i32(v174 + 4) = 0xE;
            i32(v174 + 0xC) = 0;
            i32(v174 + 0x10) = 0;
            i32(v174 + 8) = frame.sp + 0xB10;
            v184 = i32(frame.sp + 0xE28);
            i32(v184 + 4) = 3;
            i32(v184 + 0xC) = 0x20;
            i32(v184 + 0x10) = 0;
            i32(v184 + 8) = 0x4DD828;
            v194 = i32(frame.sp + 0xE30);
            i32(v194 + 4) = 3;
            i32(v194 + 0xC) = 0x20;
            i32(v194 + 0x10) = 0;
            i32(v194 + 8) = 0x4DD848;
            v202 = i32(frame.sp + 0xE38);
            i32(v202 + 0x10) = 0;
            v208 = i32(frame.sp + 0xE50);
            i32(v202 + 4) = 3;
            i32(v202 + 0xC) = 0x40;
            i32(v202 + 8) = v208;
            i32(i32(frame.sp + 0xE44) + 0x10) = 0;
            i32(i32(frame.sp + 0xE44) + 8) = 0x4DD868;
            v216 = i32(frame.sp + 0xE44);
            i32(v216 + 4) = 3;
            i32(v216 + 0xC) = 0x20;
            i32(i32(frame.sp + 0xE4C) + 8) = 0x4DD888;
            v222 = i32(frame.sp + 0xE4C);
            i32(v222 + 0xC) = 0x20;
            i32(v222 + 0x10) = 0;
            i32(v222 + 4) = 3;
            i32(frame.sp + 0xCC4) = 0x42C058 /* "eve3" */;
            v230 = i32(frame.sp + 0xE58);
            i32(frame.sp + 0xBC0) = 0x42BFD0 /* "buttons" */;
            i32(frame.sp + 0xBD4) = 0x42BFD8 /* "min_rank" */;
            i32(frame.sp + 0xBE8) = 0x42BFE8 /* "max_rank" */;
            i32(frame.sp + 0xBFC) = 0x42BFF8 /* "your_rank" */;
            i32(frame.sp + 0xC10) = 0x42C008 /* "purse" */;
            i32(frame.sp + 0xD14) = 0x42C078 /* "visited4" */;
            i32(frame.sp + 0xC24) = 0x42C010 /* "best_finish" */;
            i32(frame.sp + 0xD3C) = 0x42C088 /* "tablist" */;
            i32(frame.sp + 0xC38) = 0x42C020 /* "msg" */;
            i32(v230 + 4) = 3;
            i32(v230 + 8) = 0x4DD8A8;
            i32(v230 + 0xC) = 0x200;
            i32(v230 + 0x10) = 0;
            v246 = i32(frame.sp + 0xE60);
            i32(v246 + 0x10) = 0;
            i32(v246 + 8) = i32(frame.sp + 0xE20);
            v249 = i32(frame.sp + 0xE60);
            v250 = i32(0x4DD6D8);
            i32(v249 + 4) = 3;
            v251 = i32(frame.sp + 0xE24);
            i32(v249 + 0xC) = 0x40;
            i32(i32(frame.sp + 0xDF4) + 0x10) = 0;
            v254 = i32(frame.sp + 0xDF4);
            i32(v254 + 4) = 2;
            i32(v254 + 0xC) = 0;
            i32(v254 + 8) = 0x4DD780;
            v255 = i32(frame.sp + 0xDFC);
            i32(v255 + 0xC) = v250;
            i32(v255 + 0x10) = 0;
            i32(v255 + 4) = 0;
            i32(v255 + 8) = 0;
            v256 = i32(frame.sp + 0xE04);
            i32(v256 + 0x10) = 0;
            v257 = i32(frame.sp + 0xE40);
            i32(v256 + 4) = 3;
            i32(v256 + 0xC) = 0x40;
            i32(v256 + 8) = v257;
            v259 = i32(0x4DD6DC);
            v260 = i32(frame.sp + 0xE0C);
            i32(v260 + 4) = 2;
            i32(v260 + 0x10) = 0;
            i32(v260 + 0xC) = 0;
            i32(v260 + 8) = 0x4DD784;
            v262 = i32(frame.sp + 0xE14);
            i32(frame.sp + 0xCB0) = 0x42C040 /* "eve2" */;
            i32(frame.sp + 0xC60) = 0x42C030 /* "visited1" */;
            i32(frame.sp + 0xC74) = 0x42C028 /* "eve1" */;
            i32(frame.sp + 0xC9C) = 0x42C048 /* "visited2" */;
            i32(v262 + 0xC) = v259;
            i32(v262 + 0x10) = 0;
            i32(frame.sp + 0xC88) = 0x42C040 /* "eve2" */;
            i32(frame.sp + 0xC4C) = 0x42C028 /* "eve1" */;
            i32(v262 + 4) = 0;
            i32(v262 + 8) = 0;
            v263 = i32(frame.sp + 0xE1C);
            i32(v263 + 4) = 3;
            i32(v263 + 0xC) = 0x40;
            i32(v263 + 0x10) = 0;
            v264 = i32(frame.sp + 0xE2C);
            v265 = i32(0x4DD6E0);
            i32(v264 + 0x10) = 0;
            i32(v263 + 8) = i32(frame.sp + 0xE64);
            i32(v264 + 4) = 2;
            i32(v264 + 0xC) = 0;
            v267 = i32(frame.sp + 0xE34);
            i32(v267 + 0xC) = v265;
            i32(v267 + 0x10) = 0;
            i32(v267 + 4) = 0;
            i32(v264 + 8) = 0x4DD788;
            v270 = i32(frame.sp + 0xE3C);
            i32(v267 + 8) = 0;
            i32(v270 + 4) = 3;
            i32(v270 + 0x10) = 0;
            i32(v270 + 0xC) = 0x40;
            v273 = i32(frame.sp + 0xE48);
            v274 = i32(0x4DD6E4);
            i32(v273 + 4) = 2;
            i32(v273 + 0x10) = 0;
            v276 = i32(frame.sp + 0xE08);
            i32(v273 + 0xC) = 0;
            i32(v270 + 8) = v276;
            i32(v273 + 8) = 0x4DD78C;
            v278 = i32(frame.sp + 0xE54);
            i32(v278 + 0x10) = 0;
            i32(v278 + 4) = 0;
            i32(v278 + 0xC) = v274;
            v280 = i32(frame.sp + 0xE5C);
            i32(frame.sp + 0xCEC) = i32(frame.sp + 0xCC4);
            i32(frame.sp + 0xCD8) = 0x42C060 /* "visited3" */;
            i32(frame.sp + 0xD28) = 0x42C070 /* "eve4" */;
            i32(v280 + 4) = 0xF;
            i32(frame.sp + 0xD00) = 0x42C070 /* "eve4" */;
            i32(v278 + 8) = 0;
            i32(v280 + 8) = frame.sp + 0xB70;
            i32(v280 + 0x10) = 0;
            i32(v280 + 0xC) = 0;
            v281 = i32(frame.sp + 0xDF0);
            i32(v281 + 0x10) = 0x125;
            i32(v281 + 4) = 6;
            i32(v281 + 0xC) = -501;
            i32(v281 + 8) = 0;
            v282 = i32(frame.sp + 0xDF8);
            i32(v282 + 0x10) = 0x127;
            i32(v282 + 4) = 6;
            i32(v282 + 0xC) = -501;
            i32(v282 + 8) = 0;
            v283 = i32(frame.sp + 0xE00);
            i32(v283 + 4) = 8;
            i32(frame.sp + 0xD78) = 0x42BF28;
            i32(v283 + 8) = 0x3723A8;
            i32(v283 + 0x10) = 0;
            i32(frame.sp + 0xD50) = 0x42BF28;
            i32(frame.sp + 0xD64) = 0x42BF28;
            i32(v283 + 0xC) = 0;
            v286 = u64(0x4DD6C0);
            v287 = i32(0x4DD6C8);
            u64(frame.sp + 0xD8C) = u64(0x4DD6B8);
            u64(frame.sp + 0xD94) = v286;
            i32(frame.sp + 0xD9C) = v287;
            call(f_003A5FD0, 0x371AB4, v251, 0, 0x14);
            i32(frame.sp + 0xDC0) = i32(frame.sp + 0xDEC);
            i32(frame.sp + 0xDC4) = i32(frame.sp + 0xE18);
            i32(frame.sp + 0xDC8) = 0x371DC8;
            u64(frame.sp + 0xDA0) = u64(frame.sp + 0xDC0);
            u64(frame.sp + 0xDA8) = u64(frame.sp + 0xDC8);
            i32(frame.sp + 0xDB0) = i32(frame.sp + 0xDD0);
            v303 = call(f_00270C10, 0x371B0C, i32(frame.sp + 0xE10), -999, -999, 3);
            i32(0x3E5B50) = 0;
            if (v303 != -1) {
                if (v303 == -2) {
                    i32(0x3E5B54) = 1;
                    call(f_00331E48, 0x371B60, 0x42C090 /* "chooseve: Cheating! Unlocking all eves" */);
                    v324 = call(f_003712D0, 0x371B6C, i32(frame.sp + 0xDE4), i32(frame.sp + 0xDE8));
                    call(f_002754E8, 0x371B7C, frame.sp + 0xB70, 2);
                    call(f_00274F20, 0x371B88, frame.sp + 0xB10, 2);
                    v338 = v324;
                    return ret(v338);
                }
                v339 = i32(frame.sp + 0xDE8);
                if (v303 != -501) {
                    i32(0x3E5B54) = 0;
                    i32(v339) = v303;
                    v350 = call(f_002E1BB0, 0x371BD4);
                    v354 = i32(frame.sp + 0xDE4);
                    if (v350 < 2) {
                        call(f_00372160, 0x371BF4, v303);
                        i32(i32(frame.sp + 0xDE4)) = -1;
                    } else {
                        i32(v354) = -502;
                    }
                    call(f_002754E8, 0x371C0C, frame.sp + 0xB70, 2);
                    call(f_00274F20, 0x371C18, frame.sp + 0xB10, 2);
                    v338 = 1;
                    return ret(v338);
                }
                v311 = frame.sp + 0xB70;
                i32(i32(frame.sp + 0xDE4)) = v303;
            } else {
                v309 = i32(frame.sp + 0xDE4);
                i32(0x3E5B54) = 0;
                i32(v309) = -1;
                v311 = frame.sp + 0xB70;
            }
            call(f_002754E8, 0x371BB0, v311, 2);
            call(f_00274F20, 0x371BBC, frame.sp + 0xB10, 2);
            v338 = 0;
            return ret(v338);
        }
        v384 = call(f_002E52B8, 0x371438, i);
        if (call(f_002E5200, 0x371448, v26, i) != 0) {
            v394 = v16 * 4;
            ++v16;
            i32(v394 + 0x4DD6D8) = i32(v384);
        }
        ++i;
    }
}
DECOMP_PORT(003712D0, 0)

// ChooseEveDrive
static void decomp_00371C50(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15 = call(f_003722F8, 0x371C80, 1, frame.sp);
    call(f_001D2DC8, 0x371C8C, v15, 1);
    i32(frame.sp + 0x24) = 0xF;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x28) = self;
    i32(frame.sp + 0x40) = -1;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x3C) = 0;
    i32(frame.sp + 0x58) = 0x125;
    i32(frame.sp + 0x54) = b;
    i32(frame.sp + 0x4C) = 6;
    i32(frame.sp + 0x50) = 0;
    i32(frame.sp + 0x20) = 0x42C088 /* "tablist" */;
    i32(frame.sp + 0x6C) = 0x127;
    i32(frame.sp + 0x34) = 0x42C0B8 /* "drive" */;
    i32(frame.sp + 0x60) = 6;
    i32(frame.sp + 0x5C) = 0x42BF28;
    i32(frame.sp + 0x68) = b;
    i32(frame.sp + 0x48) = 0x42BF28;
    i32(frame.sp + 0x64) = 0;
    uint64_t v43 = u64(0x4DD6C0);
    int32_t v44 = i32(0x4DD6C8);
    u64(frame.sp + 0x70) = u64(0x4DD6B8);
    u64(frame.sp + 0x78) = v43;
    i32(frame.sp + 0x80) = v44;
    call(f_003A5FD0, 0x371D58, frame.sp + 0xB0, 0, 0x14);
    i32(frame.sp + 0xB4) = frame.sp + 0x20;
    i32(frame.sp + 0xB0) = 0x42C0C0 /* "tuevedrive.lyt" */;
    u64(frame.sp + 0x90) = u64(frame.sp + 0xB0);
    u64(frame.sp + 0x98) = u64(frame.sp + 0xB8);
    i32(frame.sp + 0xA0) = i32(frame.sp + 0xC0);
    i32(c) = call(f_00270C10, 0x371DA4, frame.sp + 0x90, -999, -999, 3);
    return ret(0);
}
DECOMP_PORT(00371C50, 0)

// ChooseEveUpdate
static void decomp_00371DC8(void) {
    Frame frame(0xD0);
    int32_t v19;
    int32_t v63;
    if (i32(0x3E5B54) == 0) {
        int32_t v20 = call(f_00271878, 0x371E1C);
        v19 = i32(v20 * 4 + 0x4DD6D8);
    } else {
        v19 = call(f_00274FC8, 0x371E0C, i32(0x3E5B50));
    }
    int32_t v28 = v19;
    if (v19 == -1) {
        int32_t v140 = u8(0x42BF28);
        i8(0x4DD868) = v140;
        i8(0x4DD828) = v140;
        i8(0x4DD848) = v140;
    } else {
        int32_t i = 0;
        int32_t v30 = call(f_002E5248, 0x371E44, v28);
        int32_t v33 = 0;
        call(f_003A7068, 0x371E6C, 0x4DD828, 0x42C0D0, i32(v30 + 4) + 1);
        call(f_003A7068, 0x371E84, 0x4DD848, 0x42C0D0, i32(v30 + 8) + 1);
        int32_t v54 = call(f_00125558, 0x371E8C, i32(v30));
        if (i32(v54 + 0x70) <= 0) {
            v63 = frame.sp + 0x20;
        } else {
            v63 = frame.sp + 0x20;
            for (;;) {
                int32_t v65 = i;
                ++i;
                int32_t v67 = call(f_001252F0, 0x371EC0, i32(v54), v65);
                v33 += call(f_001237B0, 0x371ECC, i32(v67), 1);
                if (i >= i32(v54 + 0x70)) break;
            }
        }
        int32_t v78 = call(f_002E0F10, 0x371EFC);
        int32_t v87 = call(f_002E2850, 0x371F18, v33, frame.sp);
        call(f_003A7068, 0x371F30, 0x4DD868, 0x42C0D8, v87);
        int32_t v101 = call(f_002E2850, 0x371F40, v33, frame.sp);
        call(f_003A7068, 0x371F54, 0x4DD8A8, 0x42C0E0 /* "Win this eve for rank %d. The most money you can win in this" */, 1 < v78 - 4 ? v78 - 4 : 1, v101);
        if (call(f_002E0B18, 0x371F60, v19, v63) == 0) {
            call(f_003A7068, 0x371FA0, 0x4DD888, 0x42C128);
        } else {
            int32_t v121 = call(f_0011D750, 0x371F78, i32(frame.sp + 0x20), frame.sp + 0x10);
            call(f_003A7068, 0x371F88, 0x4DD888, 0x42C0D8, v121);
        }
    }
    return ret(0);
}
DECOMP_PORT(00371DC8, 0)

// ChooseEveCarScreen
static void decomp_00372000(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v69;
    int32_t v75;
    int32_t v18;
    int32_t v27;
    int32_t v51;
    v18 = 2;
    if (call(f_002E27F8, 0x372030, 1) == 0) v18 = call(f_002E27F8, 0x372040, 0) != 0;
    v27 = i32(0x42C150);
    u64(frame.sp + 0x20) = u64(0x42C148);
    i32(frame.sp + 0x28) = v27;
    call(f_003A7068, 0x372080, frame.sp, 0x42C158 /* "%sroad" */, i32(frame.sp + v18 * 4 + 0x20), 0x42C148);
    call(f_001D2DC8, 0x37208C, frame.sp, 1);
    call(f_00275420, 0x3720A8, frame.sp + 0x30, 0x3E5B60, 2, 0);
    v51 = call(f_0036D5D0, 0x3720B0, frame.sp + 0x30);
    if (v51 == 1) {
        v75 = frame.sp + 0x30;
        i32(b) = -500;
    } else {
        if (v51 >= 2) {
            if (v51 == 2) {
                v75 = frame.sp + 0x30;
                i32(b) = -501;
                goto L372138;
            }
        } else if (v51 == 0) {
            i32(b) = -1;
            call(f_00372160, 0x372118, self);
            call(f_002754E8, 0x372124, frame.sp + 0x30, 2);
            v69 = 1;
            return ret(v69);
        }
        call(f_00331DF0, 0x372134, 0x42C1A0 /* "Chooseve:do_choose_car_menu: unexpected return %d" */, v51);
        v75 = frame.sp + 0x30;
    }
L372138:
    call(f_002754E8, 0x372140, v75, 2);
    v69 = 0;
    return ret(v69);
}
DECOMP_PORT(00372000, 0)

// ChooseEveGo
static void decomp_00372160(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    call(f_002E2F38, 0x372170, self);
    return tail(frame, f_002E0D50);
}
DECOMP_PORT(00372160, kDiffNoResult)

// CareerChoiceStaticInit
static void decomp_00372180(void) {
    Frame frame(0x10);
    call(f_00119290, 0x372194, 0x4DD6D0);
    i32(0x4DD6BC) = 0x7B;
    i32(0x4DD6B0) = 0x7F000000;
    i32(0x4DD6B8) = 0;
    i32(0x4DD6C8) = 0;
    i32(0x4DD6C0) = 0;
    i32(0x4DD6C4) = 0;
    return ret(0x4DD6B8);
}
DECOMP_PORT(00372180, 0)

// ChooseEveLoop
static void decomp_003721D0(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v37;
    int32_t v17;
    int32_t v18;
    int32_t v25;
    int32_t v27;
    v17 = i32(b);
    v18 = 0;
    if (v17 != -1) {
        for (;;) {
            v25 = v17 < -500;
            if (v17 == -501) {
                call(f_00275420, 0x372284, frame.sp, 0x3E5B60, 2, 1);
                v18 = call(f_00371C50, 0x372294, frame.sp, -502, b);
                call(f_002754E8, 0x3722A4, frame.sp, 2);
                v37 = i32(b);
            } else {
                if (v25 == 0) {
                    v32 = 0;
                    if (v17 == -500) return ret(v32);
                    v27 = i32(b);
                } else {
                    if (v17 == -502) {
                        v18 = call(f_00372000, 0x372268, self, b);
                        goto L3722B4;
                    }
                    v27 = i32(b);
                }
                call(f_00331DF0, 0x3722B4, 0x42C168 /* "Chooseve: do_choose_car_loop: unexpected mode %d" */, v27);
L3722B4:
                v37 = i32(b);
            }
            v17 = v37;
            if (v37 == -1) break;
        }
    }
    v32 = v18;
    return ret(v32);
}
DECOMP_PORT(003721D0, 0)

// ChooseEveCameraTrack
static void decomp_003722F8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v31;
    int32_t v13 = 2;
    if (call(f_002E27F8, 0x372318, 1) == 0) v13 = call(f_002E27F8, 0x372328, 0) != 0;
    int32_t v21 = i32(0x42C150);
    u64(frame.sp) = u64(0x42C148);
    i32(frame.sp + 8) = v21;
    int32_t v22 = v13 * 4;
    if (self != 0) {
        call(f_003A7068, 0x37238C, b, 0x42C160 /* "%sback" */, i32(frame.sp + v22), 0x42C148);
        v31 = b;
    } else {
        call(f_003A7068, 0x37236C, b, 0x42C158 /* "%sroad" */, i32(frame.sp + v22), 0x42C148);
        v31 = b;
    }
    return ret(v31);
}
DECOMP_PORT(003722F8, 0)

// ChooseEveHideRows
static void decomp_003723A8(void) {
    Frame frame(0x70);
    int32_t v13;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v20;
    int32_t v39;
    int32_t v40;
    int32_t v42;
    int32_t v46;
    call(f_00371DC8, 0x3723CC);
    v13 = i32(0x4DDAA8);
    v16 = 0 - v13;
    if (v13 < 4) {
        v17 = v16 & 3;
        v18 = v13 + 0x15;
        if (v17 == 0) {
L372448:
            for (;;) {
                v40 = v13 + 0x16;
                v42 = v13 + 0x17;
                call(f_00271500, 0x372458, v18);
                v46 = v13 + 0x18;
                v13 += 4;
                call(f_00271420, 0x372468, v18);
                call(f_00271500, 0x372470, v40);
                call(f_00271420, 0x372478, v40);
                call(f_00271500, 0x372480, v42);
                call(f_00271420, 0x372488, v42);
                call(f_00271500, 0x372490, v46);
                v39 = v46;
                break;
            }
        } else {
            v20 = v18;
            if (v17 >= 2) {
                if (v17 >= 3) {
                    ++v13;
                    call(f_00271500, 0x37240C, v20);
                    call(f_00271420, 0x372414, v18);
                    v18 = v13 + 0x15;
                    v20 = v18;
                }
                ++v13;
                call(f_00271500, 0x372424, v20);
                call(f_00271420, 0x37242C, v18);
                v18 = v13 + 0x15;
                v20 = v18;
            }
            ++v13;
            call(f_00271500, 0x37243C, v20);
            v39 = v18;
        }
        call(f_00271420, 0x37249C, v39);
        v16 = v13 < 4;
        v18 = v13 + 0x15;
        if (v16 != 0) goto L372448;
    }
    return ret(v16);
}
DECOMP_PORT(003723A8, 0)

// ChooseEveDriveStep
static void decomp_003724C8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    call(f_00275420, 0x3724F0, frame.sp, 0x3E5B58, 2, 1);
    int32_t v17 = call(f_00371C50, 0x372500, frame.sp, -500, self);
    call(f_002754E8, 0x372510, frame.sp, 2);
    return ret(v17);
}
DECOMP_PORT(003724C8, 0)

// RankUpdateAfterEve
static void decomp_00372528(void) {
    Frame frame(0x11B0);
    int32_t v256;
    int32_t v260;
    int32_t v271;
    int32_t v18;
    int32_t v19;
    int32_t v275;
    int32_t v26;
    int32_t v287;
    int32_t v297;
    int32_t v301;
    int32_t v313;
    int32_t v324;
    int32_t v332;
    int32_t v96;
    int32_t v102;
    int32_t v109;
    int32_t v124;
    int32_t v127;
    int32_t v132;
    int32_t v144;
    int32_t v149;
    int32_t v151;
    int32_t v153;
    uint64_t v412;
    int32_t v157;
    int32_t v413;
    int32_t v177;
    uint64_t v178;
    uint64_t v179;
    int32_t v180;
    int32_t v182;
    int32_t v189;
    int32_t v195;
    int32_t v207;
    int32_t v220;
    int32_t v241;
    int32_t v245;
    v18 = 0;
    if (call(f_002E0F30, 0x372560, frame.sp + 0x10E0, frame.sp) != 0) {
        v19 = call(f_002E5088, 0x372570);
        i32(frame.sp + 0x10E4) = 0;
        call(f_002E5068, 0x37257C);
        v26 = call(f_002E0F10, 0x372584);
        call(f_002CD3F8, 0x37258C, v26);
        if (call(f_002E2838, 0x372594, 0) < v19 && call(f_002E27F8, 0x3725AC, 0) != 0) {
            if (call(f_002E5038, 0x3725BC) != 0) goto L3727B0;
            i32(frame.sp + 0x10E4) = 1;
            call(f_00373200, 0x3725D0, 0);
        }
        if (call(f_002E2838, 0x3725D8, 1) < v19 && call(f_002E27F8, 0x3725F0, 1) != 0) {
            if (call(f_002E5038, 0x372600) != 0) goto L3727B0;
            i32(frame.sp + 0x10E4) = 1;
            call(f_00373200, 0x372614, 1);
        }
        if (call(f_002E2838, 0x37261C, 2) < v19 && call(f_002E27F8, 0x372634, 2) != 0) {
            if (call(f_002E5038, 0x372644) != 0) goto L3727B0;
            i32(frame.sp + 0x10E4) = 1;
            call(f_00373200, 0x372658, 2);
        }
        v96 = call(f_002E0F10, 0x372660);
        v102 = call(f_00373AC0, 0x372670, v19, v96);
        v109 = u8(0x42C218);
        i8(frame.sp + 0xCD0) = v109;
        call(f_003A5FD0, 0x372690, frame.sp + 0xCD1, 0, 0x3F);
        i8(frame.sp + 0xD10) = v109;
        call(f_003A5FD0, 0x3726A4, frame.sp + 0xD11, 0, 0xFF);
        if (v19 >= v96) {
            if (v96 >= v19) {
                v124 = frame.sp + 0xD10;
                v177 = u16(0x42C2BC);
                v144 = frame.sp + 0xCD0;
                v178 = u64(0x42C2A8 /* "k remained unchanged." */);
                v179 = u64(0x42C2B0 /* "ed unchanged." */);
                v180 = i32(0x42C2B8 /* "nged." */);
                u64(frame.sp + 0xD10) = u64(0x42C2A0 /* "Your rank remained unchanged." */);
                u64(frame.sp + 0xD18) = v178;
                u64(frame.sp + 0xD20) = v179;
                i32(frame.sp + 0xD28) = v180;
                i16(frame.sp + 0xD2C) = v177;
            } else {
                v124 = frame.sp + 0xD10;
                v149 = v19 - v96;
                v151 = v124;
                if (v149 != 1) {
                    v153 = 0x42C298;
                } else {
                    v153 = 0x42C1D8;
                }
                v157 = call(f_002E2A70, 0x37273C, v96 + 1);
                call(f_003A7068, 0x372758, v151, 0x42C250 /* "Congratulations, you moved up %d spot%s.  You are now ranked" */, v149, v153, v96 + 1, v157);
                v144 = frame.sp + 0xCD0;
                if (v102 > 0) call(f_00372FD8, 0x37276C, v144, v102);
            }
        } else {
            v124 = frame.sp + 0xD10;
            v127 = call(f_002E2A70, 0x3726C8, v19 + 1);
            v132 = call(f_002E2A70, 0x3726D4, v96 + 1);
            call(f_003A7068, 0x3726F0, v124, 0x42C220 /* "Sorry, your rank slipped from %d%s to %d%s." */, v19 + 1, v127, v96 + 1, v132);
            v144 = frame.sp + 0xCD0;
        }
        v182 = call(f_00373A30, 0x3727D4, frame.sp);
        i32(frame.sp + 0x10E8) = frame.sp + 0xE10;
        v189 = call(f_002E1D98, 0x3727EC);
        v195 = call(f_002E2850, 0x3727FC, v189, frame.sp + 0xF40);
        call(f_003A7068, 0x37280C, i32(frame.sp + 0x10E8), 0x42C2C0, v195);
        v207 = call(f_002E2850, 0x37281C, i32(frame.sp + 8), frame.sp + 0xF40);
        call(f_003A7068, 0x37282C, frame.sp + 0xE50, 0x42C2C0, v207);
        i32(frame.sp + 0x10EC) = frame.sp + 0xE90;
        v220 = call(f_002E2850, 0x372844, i32(frame.sp + 8) + v182, frame.sp + 0xF40);
        call(f_003A7068, 0x372854, i32(frame.sp + 0x10EC), 0x42C2C0, v220);
        i32(frame.sp + 0x10F0) = frame.sp + 0xED0;
        call(f_003A7068, 0x372874, frame.sp + 0xED0, 0x42C2C8, i32(frame.sp + 0xC));
        i32(frame.sp + 0x10F4) = frame.sp + 0xEE0;
        v241 = call(f_002E0C90, 0x372888);
        v245 = call(f_002E27E8, 0x372890);
        call(f_003A7068, 0x3728A4, i32(frame.sp + 0x10F4), 0x42C2D0 /* "%d x %d pts =" */, v241, v245);
        i32(frame.sp + 0x10F8) = frame.sp + 0xEF0;
        v256 = call(f_002E0C80, 0x3728B0);
        v260 = call(f_002E27F0, 0x3728B8);
        call(f_003A7068, 0x3728CC, i32(frame.sp + 0x10F8), 0x42C2D0 /* "%d x %d pts =" */, v256, v260);
        i32(frame.sp + 0x10FC) = frame.sp + 0xF00;
        v271 = call(f_002E0C90, 0x3728D8);
        v275 = call(f_002E27E8, 0x3728E0);
        call(f_003A7068, 0x3728F4, i32(frame.sp + 0x10FC), 0x42C2C8, v271 * v275);
        i32(frame.sp + 0x1100) = frame.sp + 0xF50;
        v287 = call(f_002E0C70, 0x372900);
        call(f_003A7068, 0x372910, i32(frame.sp + 0x1100), 0x42C2C8, v287);
        i32(frame.sp + 0x1104) = frame.sp + 0xF10;
        v297 = call(f_002E0C80, 0x37291C);
        v301 = call(f_002E27F0, 0x372924);
        call(f_003A7068, 0x372938, i32(frame.sp + 0x1104), 0x42C2C8, v297 * v301);
        v313 = call(f_002E0B50, 0x372940);
        i32(frame.sp + 0x1108) = frame.sp + 0xF20;
        call(f_003A7068, 0x372958, frame.sp + 0xF20, 0x42C2C8, v313);
        v324 = call(f_002E1D98, 0x372960);
        v332 = call(f_002E2850, 0x372978, v324 - (i32(frame.sp + 8) + v182), frame.sp + 0xF40);
        call(f_003A7068, 0x372988, frame.sp + 0xF30, 0x42C2C0, v332);
        call(f_001D2DC8, 0x372998, 0x42C2E0 /* "rankupdate" */, i32(frame.sp + 0x10E4));
        i32(frame.sp + 0xF6C) = 0x100;
        i32(frame.sp + 0xF64) = 3;
        i32(frame.sp + 0xF70) = 0;
        i32(frame.sp + 0xF68) = v124;
        i32(frame.sp + 0xF78) = 3;
        i32(frame.sp + 0xF80) = 0x40;
        i32(frame.sp + 0xF7C) = v144;
        i32(frame.sp + 0xF84) = 0;
        i32(frame.sp + 0xF8C) = 3;
        i32(frame.sp + 0xF90) = i32(frame.sp + 0x10E8);
        i32(frame.sp + 0xF94) = 0x40;
        i32(frame.sp + 0xF98) = 0;
        i32(frame.sp + 0xFA0) = 3;
        i32(frame.sp + 0xFA8) = 0x40;
        i32(frame.sp + 0xFA4) = frame.sp + 0xE50;
        i32(frame.sp + 0xFAC) = 0;
        i32(frame.sp + 0xF60) = 0x42C2F0 /* "message" */;
        i32(frame.sp + 0xFB4) = 3;
        i32(frame.sp + 0xFB8) = i32(frame.sp + 0x10EC);
        i32(frame.sp + 0xFBC) = 0x40;
        i32(frame.sp + 0xFC0) = 0;
        i32(frame.sp + 0xF74) = 0x42C2F8 /* "opened" */;
        i32(frame.sp + 0xFC8) = 3;
        i32(frame.sp + 0xFCC) = i32(frame.sp + 0x10F0);
        i32(frame.sp + 0xFD0) = 0x10;
        i32(frame.sp + 0xFD4) = 0;
        i32(frame.sp + 0xF88) = 0x42C300 /* "money" */;
        i32(frame.sp + 0xF9C) = 0x42C308 /* "excite_winnings" */;
        i32(frame.sp + 0xFB0) = 0x42C318 /* "winnings" */;
        i32(frame.sp + 0xFC4) = 0x42C328 /* "new_hits" */;
        i32(frame.sp + 0xFD8) = 0x42C338 /* "hit_eq" */;
        i32(frame.sp + 0xFDC) = 3;
        i32(frame.sp + 0xFE0) = i32(frame.sp + 0x10F4);
        i32(frame.sp + 0xFE4) = 0x10;
        i32(frame.sp + 0xFE8) = 0;
        i32(frame.sp + 0xFEC) = 0x42C340 /* "kill_eq" */;
        i32(frame.sp + 0xFF0) = 3;
        i32(frame.sp + 0xFF4) = i32(frame.sp + 0x10F8);
        i32(frame.sp + 0xFF8) = 0x10;
        i32(frame.sp + 0xFFC) = 0;
        i32(frame.sp + 0x1000) = 0x42C348 /* "total_hits" */;
        i32(frame.sp + 0x1004) = 3;
        i32(frame.sp + 0x1008) = i32(frame.sp + 0x10FC);
        i32(frame.sp + 0x100C) = 0x10;
        i32(frame.sp + 0x1010) = 0;
        i32(frame.sp + 0x1014) = 0x42C358 /* "kills" */;
        i32(frame.sp + 0x1018) = 3;
        i32(frame.sp + 0x1020) = 0x10;
        i32(frame.sp + 0x1024) = 0;
        i32(frame.sp + 0x101C) = i32(frame.sp + 0x1104);
        i32(frame.sp + 0x1028) = 0x42C360 /* "total_rep" */;
        i32(frame.sp + 0x102C) = 3;
        i32(frame.sp + 0x1030) = i32(frame.sp + 0x1108);
        i32(frame.sp + 0x1034) = 0x10;
        i32(frame.sp + 0x1038) = 0;
        i32(frame.sp + 0x103C) = 0x42C370 /* "bank" */;
        i32(frame.sp + 0x1040) = 3;
        i32(frame.sp + 0x1044) = frame.sp + 0xF30;
        i32(frame.sp + 0x104C) = 0;
        i32(frame.sp + 0x1048) = 0x10;
        i32(frame.sp + 0x1050) = 0x42C378 /* "rtt" */;
        i32(frame.sp + 0x105C) = 0x10;
        i32(frame.sp + 0x1054) = 3;
        i32(frame.sp + 0x1060) = 0;
        i32(frame.sp + 0x1058) = i32(frame.sp + 0x1100);
        i32(frame.sp + 0x1064) = 0x42C1D8;
        i32(frame.sp + 0x1068) = 6;
        i32(frame.sp + 0x106C) = 0;
        i32(frame.sp + 0x1074) = 0x1B;
        i32(frame.sp + 0x1070) = -1;
        i32(frame.sp + 0x1078) = 0x42C1D8;
        i32(frame.sp + 0x1088) = 0xD;
        i32(frame.sp + 0x107C) = 6;
        i32(frame.sp + 0x1084) = -2;
        i32(frame.sp + 0x1080) = 0;
        v412 = u64(0x4DDAB8);
        v413 = i32(0x4DDAC0);
        u64(frame.sp + 0x108C) = u64(0x4DDAB0);
        u64(frame.sp + 0x1094) = v412;
        i32(frame.sp + 0x109C) = v413;
        call(f_003A5FD0, 0x372BF4, frame.sp + 0x10C0, 0, 0x14);
        i32(frame.sp + 0x10C4) = frame.sp + 0xF60;
        i32(frame.sp + 0x10C0) = 0x42C380 /* "rank_update.lyt" */;
        u64(frame.sp + 0x10A0) = u64(frame.sp + 0x10C0);
        u64(frame.sp + 0x10A8) = u64(frame.sp + 0x10C8);
        i32(frame.sp + 0x10B0) = i32(frame.sp + 0x10D0);
        call(f_00270C10, 0x372C40, frame.sp + 0x10A0, -999, -999, 3);
        call(f_00373008, 0x372C48);
        v18 = 1;
        return ret(v18);
L3727B0:
        call(f_003830E0, 0x3727B8);
        call(f_00331E48, 0x3727C4, 0x42C1E0 /* "rank: aborting TURankUpdateDo because finished career" */);
        v18 = 1;
    }
    return ret(v18);
}
DECOMP_PORT(00372528, 0)

// RankScreen
static void decomp_00372C80(void) {
    Frame frame(0x210);
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t v65;
    int32_t v90;
    int32_t v6 = 0;
    int32_t v13 = call(f_002E0F10, 0x372CB4);
    i32(frame.sp + 0x144) = v13;
    i32(frame.sp + 0x14C) = 0;
    i32(frame.sp + 0x148) = v13 + 1;
    int32_t v20 = call(f_002E2A70, 0x372CD4, v13 + 1);
    call(f_003A7068, 0x372CE8, frame.sp, 0x42C390 /* "You are ranked %d%s" */, i32(frame.sp + 0x148), v20);
    i32(frame.sp + 0x140) = 0x40;
    int32_t v31 = call(f_002E51F8, 0x372CF4);
    call(f_00273E88, 0x372D10, frame.sp + 0x40, v31 + 1, 1, frame.sp + 0x140);
    if (v31 + 1 <= 0) {
        i32(frame.sp + 0x154) = frame.sp + 0xD8;
        i32(frame.sp + 0x15C) = frame.sp + 0xEC;
        v48 = frame.sp + 0x70;
        i32(frame.sp + 0x160) = frame.sp + 0x100;
        v49 = frame.sp + 0xB0;
        i32(frame.sp + 0x150) = frame.sp + 0x114;
        v50 = frame.sp + 0xC4;
        i32(frame.sp + 0x158) = frame.sp + 0x90;
        v90 = i32(frame.sp + 0x144);
    } else {
        i32(frame.sp + 0x154) = frame.sp + 0xD8;
        i32(frame.sp + 0x15C) = frame.sp + 0xEC;
        v48 = frame.sp + 0x70;
        i32(frame.sp + 0x160) = frame.sp + 0x100;
        v49 = frame.sp + 0xB0;
        i32(frame.sp + 0x150) = frame.sp + 0x114;
        v50 = frame.sp + 0xC4;
        i32(frame.sp + 0x158) = frame.sp + 0x90;
        int32_t v51 = i32(frame.sp + 0x144);
        for (;;) {
            int32_t v52 = 0;
            if (v51 != v6) {
                v65 = v6 + 1;
                int32_t v69 = call(f_002E51E0, 0x372D98, i32(frame.sp + 0x14C));
                call(f_003A7068, 0x372DAC, v48, 0x42C3A8 /* "%d   %s" */, v65, v69);
                i32(frame.sp + 0x14C) = i32(frame.sp + 0x14C) + 1;
            } else {
                v52 = 1;
                int32_t v53 = call(f_002E0568, 0x372D60);
                call(f_003A7068, 0x372D78, v48, 0x42C3A8 /* "%d   %s" */, i32(frame.sp + 0x148), v53 + 0x24);
                v65 = i32(frame.sp + 0x144) + 1;
            }
            int32_t v81 = v6;
            v6 = v65;
            call(f_00274268, 0x372DD4, frame.sp + 0x40, v81, 0, v48, v52);
            v51 = i32(frame.sp + 0x144);
            if (v6 >= v31 + 1) {
                v90 = i32(frame.sp + 0x144);
                break;
            }
        }
    }
    call(f_002743F0, 0x372E28, frame.sp + 0x40, v90);
    i32(v49 + 4) = 3;
    i32(v49 + 0xC) = 0x40;
    i32(v49 + 0x10) = 0;
    i32(v49 + 8) = frame.sp;
    i32(v50 + 0x10) = 0;
    i32(v50 + 4) = 0xD;
    i32(v50 + 0xC) = 0;
    i32(v50 + 8) = frame.sp + 0x40;
    int32_t v112 = i32(frame.sp + 0x154);
    i32(v112 + 8) = 0x274460;
    i32(v112 + 0x10) = 0x126;
    i32(v112 + 4) = 6;
    i32(i32(frame.sp + 0x154) + 0xC) = frame.sp + 0x40;
    i32(i32(frame.sp + 0x15C) + 0x10) = 0x128;
    int32_t v123 = i32(frame.sp + 0x158);
    i32(i32(frame.sp + 0x15C) + 8) = 0x2744D0;
    i32(i32(frame.sp + 0x15C) + 4) = 6;
    i32(i32(frame.sp + 0x15C) + 0xC) = frame.sp + 0x40;
    int32_t v127 = i32(frame.sp + 0x160);
    i32(v127 + 0x10) = 0x1B;
    i32(v127 + 4) = 6;
    i32(v127 + 8) = 0;
    i32(v127 + 0xC) = -1;
    int32_t v128 = i32(frame.sp + 0x150);
    i32(v128 + 0x10) = 0xD;
    i32(frame.sp + 0xB0) = 0x42C3B0 /* "rank" */;
    i32(frame.sp + 0xC4) = 0x42C3B8 /* "rank_list" */;
    i32(v128 + 4) = 6;
    i32(frame.sp + 0x114) = 0x42C1D8;
    i32(v128 + 0xC) = -2;
    i32(frame.sp + 0xD8) = 0x42C1D8;
    i32(frame.sp + 0xEC) = 0x42C1D8;
    i32(frame.sp + 0x100) = 0x42C1D8;
    i32(v128 + 8) = 0;
    uint64_t v132 = u64(0x4DDAB8);
    int32_t v133 = i32(0x4DDAC0);
    u64(frame.sp + 0x128) = u64(0x4DDAB0);
    u64(frame.sp + 0x130) = v132;
    i32(frame.sp + 0x138) = v133;
    call(f_003A5FD0, 0x372F4C, v123, 0, 0x14);
    i32(frame.sp + 0x94) = v49;
    i32(frame.sp + 0x90) = 0x42C3C8 /* "rank_display.lyt" */;
    u64(frame.sp + 0x70) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x78) = u64(frame.sp + 0x98);
    i32(frame.sp + 0x80) = i32(frame.sp + 0xA0);
    call(f_00270C10, 0x372F98, v48, -999, -999, 3);
    return ret(call(f_002740B0, 0x372FA4, frame.sp + 0x40, 2));
}
DECOMP_PORT(00372C80, kDiffNoResult)

// NewEvesText
static void decomp_00372FD8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    if (b != 1) {
        v8 = 0x42C298;
    } else {
        v8 = 0x42C1D8;
    }
    return tail(f_003A7068, self, 0x42C420 /* "%d New Eve%s Available!" */, b, v8);
}
DECOMP_PORT(00372FD8, kDiffNoResult)

// CareerAskSave
static void decomp_00373008(void) {
    Frame frame(0x180);
    uint64_t v13 = u64(0x42C440 /* "u like to save your progress?" */);
    uint64_t v14 = u64(0x42C448 /* "o save your progress?" */);
    u64(frame.sp) = u64(0x42C438 /* "Would you like to save your progress?" */);
    u64(frame.sp + 8) = v13;
    u64(frame.sp + 0x10) = v14;
    int32_t v16 = i32(0x42C458 /* "ress?" */);
    int32_t v17 = i8(0x42C45C);
    u64(frame.sp + 0x18) = u64(0x42C450 /* "our progress?" */);
    i32(frame.sp + 0x20) = v16;
    i8(frame.sp + 0x24) = v17;
    i8(frame.sp + 0x25) = i8(0x42C45D);
    i32(frame.sp + 0x130) = 0x42C460 /* "Save?" */;
    call(f_00275420, 0x3730AC, frame.sp + 0x30, frame.sp + 0x130, 1, 0);
    i32(frame.sp + 0x84) = 0;
    i32(frame.sp + 0x8C) = -2;
    i32(frame.sp + 0x90) = 0;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0xA0) = -1;
    i32(frame.sp + 0xA4) = 0;
    i32(frame.sp + 0x98) = 0;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0xAC) = 3;
    i32(frame.sp + 0xB4) = 0x26;
    i32(frame.sp + 0xB8) = 0;
    i32(frame.sp + 0xB0) = frame.sp;
    i32(frame.sp + 0x80) = 0x42C468 /* "yes" */;
    i32(frame.sp + 0x94) = 0x42C470;
    i32(frame.sp + 0xA8) = 0x42C2F0 /* "message" */;
    i32(frame.sp + 0xC0) = 0xF;
    i32(frame.sp + 0xBC) = 0x42C478 /* "tablist" */;
    i32(frame.sp + 0xCC) = 0;
    i32(frame.sp + 0xC4) = frame.sp + 0x30;
    i32(frame.sp + 0xC8) = 0;
    uint64_t v47 = u64(0x4DDAB8);
    int32_t v48 = i32(0x4DDAC0);
    u64(frame.sp + 0xD0) = u64(0x4DDAB0);
    u64(frame.sp + 0xD8) = v47;
    i32(frame.sp + 0xE0) = v48;
    call(f_003A5FD0, 0x37317C, frame.sp + 0x110, 0, 0x14);
    i32(frame.sp + 0x114) = frame.sp + 0x80;
    i32(frame.sp + 0x110) = 0x42C480 /* "saveprompt.lyt" */;
    u64(frame.sp + 0xF0) = u64(frame.sp + 0x110);
    u64(frame.sp + 0xF8) = u64(frame.sp + 0x118);
    i32(frame.sp + 0x100) = i32(frame.sp + 0x120);
    int32_t v65 = frame.sp + 0x30;
    if (call(f_00270C10, 0x3731C8, frame.sp + 0xF0, -999, -999, 3) == -2) {
        call(f_00382380, 0x3731D8);
        v65 = frame.sp + 0x30;
    }
    return ret(call(f_002754E8, 0x3731E4, v65, 2));
}
DECOMP_PORT(00373008, kDiffNoResult)

// RankWonScreen
static void decomp_00373200(void) {
    Frame frame(0x3C0);
    const int32_t self = arg(0);
    int32_t v263;
    int32_t v285;
    int32_t v36;
    int32_t v292;
    int32_t v299;
    int32_t v301;
    int32_t v303;
    int32_t v304;
    int32_t v51;
    int32_t v308;
    int32_t v309;
    int32_t v310;
    int32_t v311;
    int32_t v312;
    int32_t v60;
    int32_t v313;
    int32_t v315;
    int32_t v316;
    int32_t v317;
    int32_t v318;
    int32_t v319;
    uint64_t v325;
    int32_t v326;
    int32_t v72;
    int32_t v77;
    uint64_t v87;
    int32_t v361;
    int32_t v121;
    int32_t v126;
    int32_t v130;
    int32_t v131;
    int32_t v132;
    int32_t v141;
    int32_t v150;
    int32_t v159;
    int32_t v168;
    int32_t v177;
    int32_t v187;
    int32_t i;
    int32_t v196;
    int32_t v200;
    int32_t j;
    int32_t k;
    int32_t v204;
    int32_t v208;
    int32_t v214;
    int32_t v219;
    int32_t v223;
    if (self != 0) {
        if (self != 1) {
            i32(0x3E5B68) = 1;
            i32(frame.sp + 0x2C8) = 0x42C1D8;
            i32(frame.sp + 0x2B4) = 0x42C5A0 /* "Congratulations: You are now the" */;
            i32(frame.sp + 0x2B8) = 0x42C5C8 /* "BEST RANKED DRIVER" */;
            i32(frame.sp + 0x2BC) = 0x42C5E0 /* "You've completed the career" */;
            i32(frame.sp + 0x2C0) = 0x42C600 /* "Home Challenges are still open" */;
            i32(frame.sp + 0x2C4) = 0x42C1D8;
        } else {
            i32(frame.sp + 0x2C8) = 0x42C1D8;
            i32(frame.sp + 0x2B4) = 0x42C490 /* "Congratulations: You are now" */;
            v36 = i32(frame.sp + 0x2C8);
            i32(frame.sp + 0x2B8) = 0x42C550 /* "RANKED 50th" */;
            i32(frame.sp + 0x2BC) = 0x42C560 /* "The best cars are for sale" */;
            i32(frame.sp + 0x2C0) = 0x42C580 /* "The top racers are at T.J.'s" */;
            i32(0x3E5B68) = self;
            i32(frame.sp + 0x2C4) = v36;
        }
    } else {
        i32(frame.sp + 0x2B4) = 0x42C490 /* "Congratulations: You are now" */;
        i32(frame.sp + 0x2B8) = 0x42C4B0 /* "RANKED 80th" */;
        i32(frame.sp + 0x2BC) = 0x42C4C0 /* "The Infield Racing Area is open" */;
        i32(frame.sp + 0x2C0) = 0x42C4E0 /* "Car Upgrades are available" */;
        i32(frame.sp + 0x2C4) = 0x42C500 /* "Challengers are waiting at Troy's Place" */;
        i32(frame.sp + 0x2C8) = 0x42C528 /* "More challengers have arrived at T.J.'s" */;
        i32(0x3E5B68) = 0;
    }
    v51 = call(f_002E1D38, 0x373330);
    call(f_002E2850, 0x37333C, v51, frame.sp);
    v60 = call(f_002E0380, 0x373344);
    if (v60 >= 0x3C) {
        i32(frame.sp + 0x310) = frame.sp + 0x20;
        v87 = call_wide(f_003A3CC8, 0x3733C0, Num(to_float(v60) * 0.016666668f));
        call(f_003A7068, 0x3733D0, i32(frame.sp + 0x310), 0x42C630 /* "%1.2f hours" */, v87);
        v77 = frame.sp + 0x40;
    } else {
        i32(frame.sp + 0x310) = frame.sp + 0x20;
        if (v60 != 1) {
            v72 = 0x42C298;
        } else {
            v72 = 0x42C1D8;
        }
        call(f_003A7068, 0x373388, frame.sp + 0x20, 0x42C620 /* "%d minute%s" */, v60, v72);
        v77 = frame.sp + 0x40;
    }
    i32(frame.sp + 0x2D0) = v77;
    i32(frame.sp + 0x2F4) = frame.sp + 0xA0;
    i32(frame.sp + 0x2D8) = frame.sp + 0x60;
    i32(frame.sp + 0x30C) = frame.sp + 0xE0;
    i32(frame.sp + 0x2E0) = frame.sp + 0x130;
    i32(frame.sp + 0x2F8) = frame.sp + 0x16C;
    i32(frame.sp + 0x300) = frame.sp + 0x180;
    i32(frame.sp + 0x304) = frame.sp + 0x194;
    i32(frame.sp + 0x314) = frame.sp + 0x1A8;
    i32(frame.sp + 0x318) = frame.sp + 0x1BC;
    i32(frame.sp + 0x2E8) = self ^ 2;
    i32(frame.sp + 0x2D4) = frame.sp + 0x1D0;
    i32(frame.sp + 0x2DC) = frame.sp + 0x1E4;
    i32(frame.sp + 0x2E4) = frame.sp + 0x1F8;
    i32(frame.sp + 0x2EC) = frame.sp + 0x20C;
    i32(frame.sp + 0x2F0) = frame.sp + 0x220;
    i32(frame.sp + 0x2FC) = frame.sp + 0x234;
    i32(frame.sp + 0x2CC) = frame.sp + 0x280;
    i32(frame.sp + 0x308) = frame.sp + 0x260;
    v121 = call(f_002E0BF0, 0x373488, 0);
    v126 = call(f_002E0BF0, 0x373494, 1);
    v130 = 0;
    v131 = 0;
    v132 = 0;
    for (;;) {
        call(f_002E0CE0, 0x3734B8, v132, frame.sp + 0x2A0, frame.sp + 0x2A4, frame.sp + 0x2A8);
        if (i32(frame.sp + 0x2A4) != 0) {
            ++v130;
        } else {
            v141 = v131 + 1;
            if (i32(frame.sp + 0x2A0) == 0) goto L3734D8;
            ++v130;
        }
        v141 = v131 + 1;
L3734D8:
        call(f_002E0CE0, 0x3734E8, v141, frame.sp + 0x2A0, frame.sp + 0x2A4, frame.sp + 0x2A8);
        if (i32(frame.sp + 0x2A4) != 0) {
            ++v130;
        } else {
            v150 = v131 + 2;
            if (i32(frame.sp + 0x2A0) == 0) goto L373508;
            ++v130;
        }
        v150 = v131 + 2;
L373508:
        call(f_002E0CE0, 0x373518, v150, frame.sp + 0x2A0, frame.sp + 0x2A4, frame.sp + 0x2A8);
        if (i32(frame.sp + 0x2A4) != 0) {
            ++v130;
        } else {
            v159 = v131 + 3;
            if (i32(frame.sp + 0x2A0) == 0) goto L373538;
            ++v130;
        }
        v159 = v131 + 3;
L373538:
        call(f_002E0CE0, 0x373548, v159, frame.sp + 0x2A0, frame.sp + 0x2A4, frame.sp + 0x2A8);
        if (i32(frame.sp + 0x2A4) != 0) {
            ++v130;
        } else {
            v168 = v131 + 4;
            if (i32(frame.sp + 0x2A0) == 0) goto L373568;
            ++v130;
        }
        v168 = v131 + 4;
L373568:
        call(f_002E0CE0, 0x373578, v168, frame.sp + 0x2A0, frame.sp + 0x2A4, frame.sp + 0x2A8);
        if (i32(frame.sp + 0x2A4) != 0) {
            ++v130;
        } else {
            v177 = v131 + 5;
            if (i32(frame.sp + 0x2A0) == 0) goto L373598;
            ++v130;
        }
        v177 = v131 + 5;
L373598:
        call(f_002E0CE0, 0x3735A8, v177, frame.sp + 0x2A0, frame.sp + 0x2A4, frame.sp + 0x2A8);
        if (i32(frame.sp + 0x2A4) != 0) {
            ++v130;
        } else {
            if (i32(frame.sp + 0x2A0) == 0) {
                v131 += 6;
                goto L3735C8;
            }
            ++v130;
        }
        v131 += 6;
L3735C8:
        v132 = v131;
        if (v131 >= 0x30) {
            v187 = 0;
            i = 0;
            for (;;) {
                if (i >= call(f_002E6338, 0x3735FC)) {
                    v196 = v187 + v130 + (v121 + v126);
                    if (v196 != 1) {
                        v200 = 0x42C298;
                    } else {
                        v200 = 0x42C1D8;
                    }
                    j = 0;
                    k = 0;
                    v204 = 0;
                    call(f_003A7068, 0x373644, i32(frame.sp + 0x2D0), 0x42C640 /* "%d win%s" */, v196, v200);
                    v208 = call(f_002E5238, 0x37364C);
                    if (v208 > 0) {
                        for (;;) {
                            v214 = call(f_002E52B8, 0x373660, k);
                            v219 = call(f_002E0B18, 0x37366C, i32(v214), frame.sp + 0x2AC);
                            v223 = i32(frame.sp + 0x2AC);
                            if (v219 != 0) {
                                ++j;
                                v204 = v223 == 1 ? v204 + 1 : v204;
                            }
                            ++k;
                            if (k >= v208) break;
                        }
                    }
                    call(f_003A7068, 0x3736B0, i32(frame.sp + 0x2F4), 0x42C650 /* "Eves Raced: %d/%d" */, j, v208);
                    call(f_003A7068, 0x3736D0, i32(frame.sp + 0x2D8), 0x42C668 /* "Eves Won: %d/%d" */, v204, v208);
                    i32(frame.sp + 0x2B0) = 0x42C678 /* "Congratulations" */;
                    call(f_00275420, 0x3736F4, i32(frame.sp + 0x30C), frame.sp + 0x2B0, 1, 0);
                    call(f_001D2DC8, 0x373708, 0x42C688 /* "endsection" */, i32(frame.sp + 0x2E8) == 0);
                    v263 = i32(frame.sp + 0x2E0);
                    i32(v263 + 8) = 0x3739D0;
                    i32(v263 + 4) = 8;
                    i32(v263 + 0xC) = 0;
                    i32(v263 + 0x10) = 0;
                    i32(frame.sp + 0x154) = 0xD;
                    i32(frame.sp + 0x148) = 6;
                    i32(frame.sp + 0x150) = -2;
                    i32(frame.sp + 0x168) = 0;
                    i32(frame.sp + 0x14C) = 0;
                    i32(frame.sp + 0x15C) = 3;
                    i32(frame.sp + 0x164) = 4;
                    i32(frame.sp + 0x160) = i32(frame.sp + 0x2B4);
                    v285 = i32(frame.sp + 0x2F8);
                    i32(v285 + 0x10) = 0;
                    v292 = i32(frame.sp + 0x2B8);
                    i32(v285 + 4) = 3;
                    i32(v285 + 0xC) = 4;
                    i32(v285 + 8) = v292;
                    v299 = i32(frame.sp + 0x300);
                    i32(v299 + 0x10) = 0;
                    v301 = i32(frame.sp + 0x2BC);
                    i32(v299 + 4) = 3;
                    i32(v299 + 0xC) = 4;
                    i32(v299 + 8) = v301;
                    v303 = i32(frame.sp + 0x304);
                    i32(v303 + 8) = i32(frame.sp + 0x2C0);
                    i32(v303 + 0x10) = 0;
                    v304 = i32(frame.sp + 0x2CC);
                    i32(v303 + 4) = 3;
                    i32(i32(frame.sp + 0x304) + 0xC) = 4;
                    i32(frame.sp + 0x180) = 0x42C6B0 /* "bullet1" */;
                    i32(frame.sp + 0x194) = 0x42C6B8 /* "bullet2" */;
                    v308 = i32(frame.sp + 0x314);
                    i32(frame.sp + 0x144) = 0x42C1D8;
                    i32(frame.sp + 0x1A8) = 0x42C6C0 /* "bullet3" */;
                    i32(frame.sp + 0x158) = 0x42C698 /* "congrats" */;
                    i32(frame.sp + 0x16C) = 0x42C6A8 /* "title" */;
                    i32(v308 + 8) = i32(frame.sp + 0x2C4);
                    i32(frame.sp + 0x130) = 0x42C1D8;
                    i32(v308 + 4) = 3;
                    i32(v308 + 0xC) = 4;
                    i32(v308 + 0x10) = 0;
                    v309 = i32(frame.sp + 0x318);
                    i32(v309 + 4) = 3;
                    i32(v309 + 0x10) = 0;
                    i32(v309 + 0xC) = 4;
                    v310 = i32(frame.sp + 0x2D4);
                    i32(v310 + 0x10) = 0;
                    v311 = i32(frame.sp + 0x2C8);
                    i32(v310 + 4) = 3;
                    i32(v310 + 0xC) = 0x20;
                    i32(v309 + 8) = v311;
                    v312 = i32(frame.sp + 0x2DC);
                    i32(v310 + 8) = frame.sp;
                    i32(v312 + 4) = 3;
                    i32(v312 + 0xC) = 0x20;
                    i32(v312 + 0x10) = 0;
                    v313 = i32(frame.sp + 0x2E4);
                    i32(v313 + 0xC) = 0x20;
                    i32(v313 + 0x10) = 0;
                    i32(v312 + 8) = i32(frame.sp + 0x310);
                    i32(v313 + 4) = 3;
                    v315 = i32(frame.sp + 0x2EC);
                    i32(v315 + 0x10) = 0;
                    v316 = i32(frame.sp + 0x2D0);
                    i32(v315 + 0xC) = 0x40;
                    i32(v315 + 4) = 3;
                    i32(v313 + 8) = v316;
                    v317 = i32(frame.sp + 0x2F0);
                    i32(v317 + 0xC) = 0x40;
                    i32(v317 + 4) = 3;
                    v318 = i32(frame.sp + 0x2F4);
                    i32(v317 + 0x10) = 0;
                    i32(v315 + 8) = v318;
                    v319 = i32(frame.sp + 0x2FC);
                    i32(frame.sp + 0x1BC) = 0x42C6C8 /* "bullet4" */;
                    i32(frame.sp + 0x1D0) = 0x42C6D0 /* "money_won" */;
                    i32(frame.sp + 0x1E4) = 0x42C6E0 /* "time" */;
                    i32(frame.sp + 0x1F8) = 0x42C6E8 /* "home" */;
                    i32(frame.sp + 0x20C) = 0x42C6F0 /* "eves_raced" */;
                    i32(frame.sp + 0x220) = 0x42C700 /* "eves_won" */;
                    i32(v319 + 4) = 0xF;
                    i32(frame.sp + 0x234) = 0x42C478 /* "tablist" */;
                    i32(v317 + 8) = i32(frame.sp + 0x2D8);
                    i32(v319 + 8) = i32(frame.sp + 0x30C);
                    i32(v319 + 0x10) = 0;
                    i32(v319 + 0xC) = 0;
                    v325 = u64(0x4DDAB8);
                    v326 = i32(0x4DDAC0);
                    u64(frame.sp + 0x248) = u64(0x4DDAB0);
                    u64(frame.sp + 0x250) = v325;
                    i32(frame.sp + 0x258) = v326;
                    call(f_003A5FD0, 0x373944, v304, 0, 0x14);
                    i32(frame.sp + 0x284) = i32(frame.sp + 0x2E0);
                    i32(frame.sp + 0x280) = 0x42C710 /* "endsection.lyt" */;
                    u64(frame.sp + 0x260) = u64(frame.sp + 0x280);
                    u64(frame.sp + 0x268) = u64(frame.sp + 0x288);
                    i32(frame.sp + 0x270) = i32(frame.sp + 0x290);
                    call(f_00270C10, 0x373994, i32(frame.sp + 0x308), -999, -999, 3);
                    return ret(call(f_002754E8, 0x3739A0, i32(frame.sp + 0x30C), 2));
                }
                v361 = call(f_002E0CA0, 0x3735E8, i);
                ++i;
                v187 = v361 != 0 ? v187 + 1 : v187;
            }
        }
    }
}
DECOMP_PORT(00373200, kDiffNoResult)

// RankWonStep
static void decomp_003739D0(void) {
    if (i32(0x3E5B68) == 0) return tail(f_00271490, 1);
    return tail(f_00271420, 1);
}
DECOMP_PORT(003739D0, 0)

// CareerChoiceStaticInit2
static void decomp_003739F0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x373A04, 0x4DDAC8);
    i32(0x4DDAB0) = 0;
    i32(0x4DDAB4) = 0x7B;
    i32(0x4DDAC0) = 0;
    i32(0x4DDAB8) = 0;
    i32(0x4DDABC) = 0;
    return ret(0x4DDAB0);
}
DECOMP_PORT(003739F0, 0)

// CareerLastWinnings
static void decomp_00373A30(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v19;
    int32_t v12;
    int32_t i = 0;
    if (i32(self + 4) > 0) {
        for (;;) {
            v12 = i * 0x10;
            int32_t v13 = call(f_002E1710, 0x373A68);
            if (i32(self + v12 + 0x18) == v13) {
                v19 = i32(self + v12 + 0x24);
                return ret(v19);
            }
            ++i;
            if (i >= i32(self + 4)) break;
        }
    }
    call(f_00331DF0, 0x373AA0, 0x42C3E0 /* "rank: calc_money_won_last: player not found in last results" */);
    v19 = 0;
    return ret(v19);
}
DECOMP_PORT(00373A30, 0)

// CareerNewEvesCount
static void decomp_00373AC0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v66;
    int32_t v11;
    int32_t v13;
    int32_t v78;
    int32_t v15;
    int32_t v19;
    int32_t v20;
    int32_t v55;
    int32_t v90;
    v11 = 0;
    v13 = 0;
    v15 = call(f_002E5238, 0x373AF4);
    if (v15 <= 0) {
        v55 = v13;
    } else {
        v19 = v15 & 3;
        if (v15 > 0) {
            v20 = b;
            if (v19 == 0) goto L373BA8;
            if (v19 < 2) goto L373B70;
            if (v19 >= 3) {
                if (call(f_002E5200, 0x373B2C, v20, 0) != 0) v13 = call(f_002E5200, 0x373B3C, self, 0) == 0;
                v11 = 1;
                v20 = b;
            }
            if (call(f_002E5200, 0x373B50, v20, v11) != 0) v13 = call(f_002E5200, 0x373B60, self, v11) == 0 ? v13 + 1 : v13;
            ++v11;
        }
        v20 = b;
L373B70:
        if (call(f_002E5200, 0x373B78, v20, v11) != 0) v13 = call(f_002E5200, 0x373B88, self, v11) == 0 ? v13 + 1 : v13;
        ++v11;
        v55 = v13;
        if (v11 >= v15) return ret(v55);
        v20 = b;
L373BA8:
        for (;;) {
            if (call(f_002E5200, 0x373BB0, v20, v11) != 0) v13 = call(f_002E5200, 0x373BC0, self, v11) == 0 ? v13 + 1 : v13;
            v66 = v11 + 1;
            if (call(f_002E5200, 0x373BD8, b, v66) != 0) v13 = call(f_002E5200, 0x373BE8, self, v66) == 0 ? v13 + 1 : v13;
            v78 = v11 + 2;
            if (call(f_002E5200, 0x373C00, b, v78) != 0) v13 = call(f_002E5200, 0x373C10, self, v78) == 0 ? v13 + 1 : v13;
            v90 = v11 + 3;
            if (call(f_002E5200, 0x373C28, b, v90) != 0) v13 = call(f_002E5200, 0x373C38, self, v90) == 0 ? v13 + 1 : v13;
            v11 += 4;
            if (v11 >= v15) {
                v55 = v13;
                break;
            }
            v20 = b;
        }
    }
    return ret(v55);
}
DECOMP_PORT(00373AC0, 0)

// LastEveScreen
static void decomp_00373C78(void) {
    Frame frame(0xF00);
    int32_t v14;
    int32_t v20;
    int32_t v22;
    int32_t v25;
    int32_t v27;
    int32_t v29;
    int32_t i;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    int32_t v46;
    int32_t v54;
    int32_t v55;
    int32_t v70;
    uint64_t v71;
    uint64_t v72;
    int32_t v73;
    int32_t v76;
    uint64_t v77;
    uint64_t v78;
    int32_t v82;
    int32_t v94;
    int32_t v97;
    uint64_t v99;
    int32_t v101;
    int32_t j;
    int32_t v124;
    int32_t v126;
    int32_t v127;
    int32_t v131;
    int32_t v147;
    int32_t v168;
    int32_t v184;
    int32_t v192;
    int32_t v201;
    int32_t v207;
    int32_t v208;
    int32_t v209;
    uint64_t v213;
    int32_t v214;
    v14 = call(f_002E0F30, 0x373CB0, frame.sp + 0xE20, frame.sp);
    v20 = i32(0x42C730);
    u64(frame.sp + 0xD10) = u64(0x42C728);
    i32(frame.sp + 0xD18) = v20;
    if (v14 == 0) {
        i32(frame.sp + 0xE24) = 0;
        v97 = u16(0x42C79C);
        i32(frame.sp + 0xE3C) = frame.sp + 0xCD0;
        v38 = frame.sp + 0xD20;
        v99 = u64(0x42C788 /* "No Eves Completed Yet" */);
        v39 = frame.sp + 0xD10;
        v40 = frame.sp + 0xD50;
        v101 = i32(0x42C798 /* "d Yet" */);
        v41 = frame.sp + 0xDA4;
        u64(frame.sp + 0xCD8) = u64(0x42C790 /* "Completed Yet" */);
        i32(frame.sp + 0xCE0) = v101;
        v94 = frame.sp + 0xD70;
        u64(frame.sp + 0xCD0) = v99;
        i32(frame.sp + 0xE34) = frame.sp + 0xD90;
        v42 = frame.sp + 0xDE0;
        i16(frame.sp + 0xCE4) = v97;
        v43 = frame.sp + 0xDF4;
        i32(frame.sp + 0xE38) = frame.sp + 0xDB8;
        i32(frame.sp + 0xE40) = frame.sp + 0xDCC;
    } else {
        v22 = call(f_00125590, 0x373CE0);
        v25 = i32(frame.sp + 0xE20);
        v27 = i32(frame.sp + 4);
        if (v25 >= v22) {
            v29 = -1;
            i = 0;
            if (i32(frame.sp + 4) <= 0) {
                i32(frame.sp + 0xE30) = frame.sp + 0x1C;
                v38 = frame.sp + 0xD20;
                i32(frame.sp + 0xE3C) = frame.sp + 0xCD0;
                v39 = frame.sp + 0xD10;
                i32(frame.sp + 0xE34) = frame.sp + 0xD90;
                v40 = frame.sp + 0xD50;
                i32(frame.sp + 0xE38) = frame.sp + 0xDB8;
                v41 = frame.sp + 0xDA4;
                i32(frame.sp + 0xE40) = frame.sp + 0xDCC;
                v42 = frame.sp + 0xDE0;
                i32(frame.sp + 0xE2C) = frame.sp + 0xD70;
                v43 = frame.sp + 0xDF4;
            } else {
                i32(frame.sp + 0xE30) = frame.sp + 0x1C;
                i32(frame.sp + 0xE3C) = frame.sp + 0xCD0;
                v38 = frame.sp + 0xD20;
                i32(frame.sp + 0xE34) = frame.sp + 0xD90;
                v39 = frame.sp + 0xD10;
                i32(frame.sp + 0xE38) = frame.sp + 0xDB8;
                v40 = frame.sp + 0xD50;
                i32(frame.sp + 0xE40) = frame.sp + 0xDCC;
                v41 = frame.sp + 0xDA4;
                i32(frame.sp + 0xE2C) = frame.sp + 0xD70;
                v42 = frame.sp + 0xDE0;
                v43 = frame.sp + 0xDF4;
                for (;;) {
                    i32(frame.sp + 0xE50) = v39;
                    v46 = call(f_002E1710, 0x373D60);
                    v29 = i32(frame.sp + i * 0x10 + 0x18) == v46 ? i : v29;
                    ++i;
                    v39 = i32(frame.sp + 0xE50);
                    if (i >= i32(frame.sp + 4)) break;
                    v54 = i32(frame.sp + 0xE30);
                    if (v29 != -1) {
                        v55 = v29 * 0x10;
                        goto L373DE4;
                    }
                }
            }
            v54 = i32(frame.sp + 0xE30);
            v55 = v29 * 0x10;
L373DE4:
            i32(frame.sp + 0xE24) = 0;
            if (i32(v54 + v55) != 1) {
                v76 = i32(0x42C770 /* "nge" */);
                v77 = u64(0x42C760 /* " the last challenge" */);
                v78 = u64(0x42C768 /* "t challenge" */);
                u64(frame.sp + 0xCD0) = u64(0x42C758 /* "You lost the last challenge" */);
                u64(frame.sp + 0xCD8) = v77;
                u64(frame.sp + 0xCE0) = v78;
                i32(frame.sp + 0xCE8) = v76;
                goto L373F20;
            }
            v70 = u8(0x42C752);
            v71 = u64(0x42C740 /* "the last challenge" */);
            v72 = u64(0x42C748 /* " challenge" */);
            v73 = u16(0x42C750);
            u64(frame.sp + 0xCD0) = u64(0x42C738 /* "You won the last challenge" */);
            u64(frame.sp + 0xCD8) = v71;
            u64(frame.sp + 0xCE0) = v72;
            i16(frame.sp + 0xCE8) = v73;
            i8(frame.sp + 0xCEA) = v70;
            goto L373F20;
        }
        i32(frame.sp + 0xE3C) = frame.sp + 0xCD0;
        i32(frame.sp + 0xE24) = v27;
        v82 = call(f_00125558, 0x373E70, v25);
        call(f_003A7068, 0x373E80, i32(frame.sp + 0xE3C), 0x42C778 /* "%s Results" */, v82 + 0x28);
        v94 = frame.sp + 0xD70;
        v38 = frame.sp + 0xD20;
        v39 = frame.sp + 0xD10;
        v40 = frame.sp + 0xD50;
        i32(frame.sp + 0xE34) = frame.sp + 0xD90;
        v41 = frame.sp + 0xDA4;
        i32(frame.sp + 0xE38) = frame.sp + 0xDB8;
        i32(frame.sp + 0xE40) = frame.sp + 0xDCC;
        v42 = frame.sp + 0xDE0;
        v43 = frame.sp + 0xDF4;
    }
    i32(frame.sp + 0xE2C) = v94;
L373F20:
    call(f_00273E88, 0x373F34, v38, i32(frame.sp + 0xE24), 3, v39);
    if (i32(frame.sp + 0xE24) > 0) {
        i32(frame.sp + 0xE28) = -1;
        j = 0;
        call(f_003A6130, 0x373F60, frame.sp + 0x18, i32(frame.sp + 4), 0x10, 0x374210, -1);
        if (i32(frame.sp + 0xE24) > 0) {
            v124 = j * 0x10;
            for (;;) {
                v126 = frame.sp + v124 + 0x18;
                v127 = call(f_002E1710, 0x373F7C);
                v131 = 0;
                if (i32(v126) == v127) {
                    v131 = 1;
                    i32(frame.sp + 0xE28) = j;
                }
                call(f_003A7068, 0x373FA0, v40, 0x42C7A0, i32(v126 + 4));
                call(f_00274268, 0x373FB8, v38, j, 0, v40, v131);
                v147 = call(f_0012A560, 0x373FC0, i32(v126));
                call(f_003A778C, 0x373FCC, v40, v147 + 8);
                call(f_00274268, 0x373FE4, v38, j, 1, v40, v131);
                call(f_002E2850, 0x373FF0, i32(v126 + 0xC), v40);
                v168 = j;
                ++j;
                call(f_00274268, 0x37400C, v38, v168, 2, v40, v131);
                v124 = j * 0x10;
                if (j >= i32(frame.sp + 0xE24)) break;
            }
        }
        call(f_002743F0, 0x374028, v38, i32(frame.sp + 0xE28));
    }
    v184 = i32(frame.sp + 0xE34);
    i32(v184 + 4) = 3;
    i32(v184 + 0xC) = 0x40;
    v192 = i32(frame.sp + 0xE3C);
    i32(v184 + 0x10) = 0;
    i32(v184 + 8) = v192;
    i32(v41 + 4) = 0xD;
    i32(v41 + 0x10) = 0;
    i32(v41 + 0xC) = 0;
    i32(v41 + 8) = v38;
    v201 = i32(frame.sp + 0xE38);
    i32(v201 + 0xC) = 1;
    i32(v201 + 4) = 0xD;
    i32(v201 + 0x10) = 0;
    i32(v201 + 8) = v38;
    v207 = i32(frame.sp + 0xE40);
    i32(v207 + 0xC) = 2;
    v208 = i32(frame.sp + 0xE2C);
    i32(v207 + 4) = 0xD;
    i32(v207 + 0x10) = 0;
    v209 = i32(frame.sp + 0xE40);
    i32(v42 + 0x10) = 0x1B;
    i32(v209 + 8) = v38;
    i32(v42 + 0xC) = -1;
    i32(v42 + 4) = 6;
    i32(v42 + 8) = 0;
    i32(v43 + 0x10) = 0xD;
    i32(frame.sp + 0xD90) = 0x42C7A8 /* "title" */;
    i32(frame.sp + 0xDA4) = 0x42C7B0 /* "place" */;
    i32(frame.sp + 0xDB8) = 0x42C7B8 /* "name" */;
    i32(frame.sp + 0xDCC) = 0x42C7C0 /* "winnings" */;
    i32(v43 + 4) = 6;
    i32(frame.sp + 0xDF4) = 0x42C720;
    i32(v43 + 0xC) = -2;
    i32(frame.sp + 0xDE0) = 0x42C720;
    i32(v43 + 8) = 0;
    v213 = u64(0x4DDAD8);
    v214 = i32(0x4DDAE0);
    u64(frame.sp + 0xE08) = u64(0x4DDAD0);
    u64(frame.sp + 0xE10) = v213;
    i32(frame.sp + 0xE18) = v214;
    call(f_003A5FD0, 0x374140, v208, 0, 0x14);
    i32(frame.sp + 0xD74) = i32(frame.sp + 0xE34);
    i32(frame.sp + 0xD70) = 0x42C7D0 /* "last_eve.lyt" */;
    u64(frame.sp + 0xD50) = u64(frame.sp + 0xD70);
    u64(frame.sp + 0xD58) = u64(frame.sp + 0xD78);
    i32(frame.sp + 0xD60) = i32(frame.sp + 0xD80);
    call(f_00270C10, 0x374190, v40, -999, -999, 3);
    return ret(call(f_002740B0, 0x37419C, v38, 2));
}
DECOMP_PORT(00373C78, kDiffNoResult)

// CareerChoiceStaticInit3
static void decomp_003741D0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x3741E4, 0x4DDAE8);
    i32(0x4DDAD0) = 0;
    i32(0x4DDAD4) = 0x7B;
    i32(0x4DDAE0) = 0;
    i32(0x4DDAD8) = 0;
    i32(0x4DDADC) = 0;
    return ret(0x4DDAD0);
}
DECOMP_PORT(003741D0, 0)

// OrderSmallFirst4
static void decomp_00374210(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 4) - i32(b + 4));
}
DECOMP_PORT(00374210, 0)

// ReplayDrawScene
static void decomp_00374220(void) {
    Frame frame(0x20);
    call(f_0020F168, 0x374238, kKeep, 0);
    call(f_0034E8D0, 0x374240, 0);
    call(f_0034E530, 0x374264, Num(1.0f), Num(1000.0f), Num(1.4398968f));
    int32_t v23 = call(f_00210FB8, 0x37426C);
    if (v23 == 0) return ret(v23);
    call(f_0034E120, 0x37427C);
    int32_t v31 = call(f_00210FB8, 0x374284);
    call(f_0034E198, 0x3742A0, 0, 0, view::screen_width(), view::screen_height(), v31 << 0x18);
    return tail(frame, f_0034F670);
}
DECOMP_PORT(00374220, 0)

// ReplayAfterFrame
static void decomp_003742C0(void) {
    return tail(f_0020EEC0);
}
DECOMP_PORT(003742C0, 0)

// ReplayGoBack3Jump
static void decomp_003742C8(void) {
    return tail(f_00374888, i32(0x3E5B70));
}
DECOMP_PORT(003742C8, 0)

// ReplayPageDestroy
static void decomp_003742D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3E5B70) = 0;
    page::kind(self) = 0x42C8D0;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(003742D8, 0)
