// The page after an Eve: who won it.
// Files: chal.lyt, e3chal.lyt, dd_chsr.lyt, champion.val, chalcat.lyt, chalplate.art.
// Names it looks up (settings, widgets, parts): player_driver, champion_page, uicars_, fader, category, light1, light2, car, challenge1, challenge2,
// challenge3, light3, challenge4, light4, challenge5, light5, challenge6, light6, car_image, track, opt1, photo_opt1, opt2, photo_opt2, opt3,
// photo_opt3, opt4, photo_opt4, photo, in_demo, categories, page%d, lights2, lights1, eve2, eve1, eve3, lights3, eve4, lights4, eve5, lights5.
// State: 0x3D8130, 0x4A8AF9, 0x3D8120, 0x3D8124, 0x4A8AF8, 0x4A8B20, 0x3D8148, 0x3D8144, 0x3D74C4, 0x3D8140.
// Called by: menu_main, cheats, roster, race_loop.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#include "layout/page.h"

extern "C" {
void f_00109C80(void), f_0010A2F8(void), f_001111E8(void), f_00114860(void), f_00119290(void), f_001193B0(void), f_001193F8(void);
void f_00119410(void), f_00119428(void), f_0011F9E8(void), f_0011FEE8(void), f_00120650(void), f_00120F58(void), f_00120FB8(void);
void f_00125298(void), f_001252F0(void), f_00125558(void), f_00125590(void), f_00128AF0(void), f_00128CB0(void), f_00128DB8(void);
void f_00129FA0(void), f_0012A220(void), f_0012A260(void), f_0012A608(void), f_0012A700(void), f_0012D0C0(void), f_0012DC30(void);
void f_0012F4F0(void), f_00134D60(void), f_00134DD0(void), f_0013D2C0(void), f_0013D448(void), f_0015F550(void), f_00205230(void);
void f_002052A8(void), f_00210E50(void), f_0023CE80(void), f_0023CF80(void), f_0026A6B8(void), f_0026A6F0(void), f_00270C10(void);
void f_00271420(void), f_00271490(void), f_00271500(void), f_00271808(void), f_00271878(void), f_00271D08(void), f_0028D6E8(void);
void f_00294D40(void), f_00297298(void), f_002979A8(void), f_0029C778(void), f_0029C968(void), f_0029CA40(void), f_0029D728(void);
void f_0029DC50(void), f_0029DD80(void), f_0029E6E0(void), f_002A0AF0(void), f_002A0B00(void), f_002A0B10(void), f_002A0B20(void);
void f_002A0B38(void), f_002A1BB8(void), f_002A3478(void), f_002A7A38(void), f_002A8018(void), f_002A8C28(void), f_002A8C58(void);
void f_002C18B8(void), f_002C2058(void), f_002C9950(void), f_002C9A60(void), f_002C9C68(void), f_002CA068(void), f_002CADA8(void);
void f_002CAEA0(void), f_002E6508(void), f_002E66B8(void), f_002E66D8(void), f_002E6708(void), f_0032EC18(void), f_0032EC48(void);
void f_0032EC68(void), f_0032EDA0(void), f_00331DF0(void), f_00331E48(void), f_00337718(void), f_00338398(void), f_0033C2C8(void);
void f_0034DB70(void), f_0034F888(void), f_0034F928(void), f_003A5FD0(void), f_003A7068(void), f_003A70E0(void), f_003A778C(void);
void f_003A9130(void);
}

using namespace decomp_lang;

// DareSetPlayer
static void decomp_002C9950(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002E6508, 0x2C9974);
    int32_t v15 = call(f_002E66D8, 0x2C997C, 7);
    call(f_001193B0, 0x2C9988, v15, 0);
    int32_t v24 = call(f_002E66B8, 0x2C9990, 7);
    call(f_00119410, 0x2C999C, v24, 0);
    int32_t v35 = call(f_00119428, 0x2C99AC, 0);
    int32_t v40 = call(f_001193F8, 0x2C99B8, 0);
    call(f_00331E48, 0x2C99C8, 0x41AEF0 /* "champion: player is %s (sid: %d)" */, v35, v40);
    call(f_002E6708, 0x2C99D0);
    int32_t v52 = call(f_0033C2C8, 0x2C99D8);
    call(f_0013D448, 0x2C99E4, v52, self);
    int32_t v61 = call(f_0012A608, 0x2C99EC, self);
    int32_t v64 = i32(v61 + 4);
    int32_t v66 = call(f_00125558, 0x2C99F8, b);
    int32_t v69 = i32(v66 + 0x80);
    int32_t v76 = call_at(i32(i32(v69) + 0x20), 0x2C9A14, v69, 0x41AF18 /* "player_driver" */, v64);
    call(f_0013D2C0, 0x2C9A20, v76, self);
    int32_t v85 = call(f_00119428, 0x2C9A28, self);
    call(f_00128CB0, 0x2C9A34, v85, self);
    int32_t v94 = call(f_001193F8, 0x2C9A3C, self);
    return tail(frame, f_00129FA0, v94, self);
}
DECOMP_PORT(002C9950, kDiffNoResult)

// DareRaceDo
static void decomp_002C9A60(void) {
    Frame frame(0x5240);
    const SetupOwner setup(frame.sp);
    const int32_t self = arg(0);
    int32_t v68;
    int32_t v121;
    call(f_0012A260, 0x2C9A88, 1);
    call(f_002C9950, 0x2C9A94, 0, self);
    call(f_00210E50, 0x2C9A9C, frame.sp);
    call(f_002A3478, 0x2C9AA8, frame.sp + 0x3C30);
    int32_t v30 = call(f_00125558, 0x2C9AB0, self);
    call(f_003A778C, 0x2C9AC4, frame.sp + 0xC, v30 + 8);
    int32_t v43 = call(f_001252F0, 0x2C9AD0, self, 0);
    Num r47 = f32(v30 + 0x78);
    i32(frame.sp + 0x3C44) = i32(v43 + 8);
    i32(frame.sp + 0x3C3C) = call(f_00125298, 0x2C9AE4, r47);
    i32(frame.sp + 0x3C70) = i32(v43);
    f32(frame.sp + 0x3C68) = call_f(f_0015F550, 0x2C9AF8, frame.sp + 0xC);
    i32(frame.sp + 0x3C50) = call(f_0010A2F8, 0x2C9B08, i32(frame.sp + 0x3C4C), 0);
    if (i32(0x3D8144) != 1) {
        call(f_002C18B8, 0x2C9B38, i32(frame.sp + 0x3C70));
        v68 = frame.sp + 0x3C80;
    } else {
        call(f_002C2058, 0x2C9B28);
        v68 = frame.sp + 0x3C80;
    }
    call(f_0012A700, 0x2C9B48, v68, self);
    call(f_0023CF80, 0x2C9B50);
    call(f_0026A6F0, 0x2C9B58);
    call(f_0011F9E8, 0x2C9B6C, frame.sp, v68, 0, 0);
    for (;;) {
        if (call(f_00120FB8, 0x2C9B9C) == 0) {
            call(f_0011FEE8, 0x2C9BB4, frame.sp, v68, frame.sp + 0x4510);
            call(f_0012D0C0, 0x2C9BC4, i32(frame.sp + 0x451C), i32(frame.sp + 0x4520), 0);
            if (i32(frame.sp + 0x4510) == 0) call(f_00331E48, 0x2C9BDC, 0x41AF28 /* "Eve exited early, results faked." */);
            int32_t i = 0;
            int32_t v117 = frame.sp + 0x4528;
            for (;;) {
                v121 = -16;
                if (i >= i32(frame.sp + 0x4514)) break;
                v121 = i * 0x10;
                if (call(f_0012A220, 0x2C9C14, i32(v117), 0) != 0) break;
                v117 += 0x10;
                ++i;
            }
            int32_t v130 = i32(frame.sp + v121 + 0x452C);
            call(f_0026A6B8, 0x2C9C34);
            call(f_0023CE80, 0x2C9C3C);
            call(f_00128DB8, 0x2C9C44, 0);
            return ret(v130 == 1);
        }
        call(f_00120650, 0x2C9B80, frame.sp, v68);
        call(f_00114860, 0x2C9B8C, frame.sp);
        call(f_00120F58, 0x2C9B94, frame.sp);
    }
}
DECOMP_PORT(002C9A60, 0)

// DareChoiceUpdate
static void decomp_002C9C68(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v59;
    int32_t i = 0;
    int32_t v18 = i32(self * 4 + i32(0x3D8140));
    int32_t v19 = call(f_0012A608, 0x2C9CB0, 0);
    int32_t v22 = i32(v19 + 4);
    int32_t v24 = call(f_00125558, 0x2C9CBC, v18);
    int32_t v27 = i32(v24 + 0x80);
    int32_t v34 = call_at(i32(i32(v27) + 0x20), 0x2C9CD8, v27, 0x41AF18 /* "player_driver" */, v22);
    int32_t v38 = i32(0x3D8148);
    int32_t v40 = call(f_00128AF0, 0x2C9CE8, v34);
    call(f_003A778C, 0x2C9CF4, i32(v38), v40 + 8);
    int32_t v49 = i32(i32(0x3D8148));
    int32_t v51 = v49;
    if (i8(v49) == 0) {
        v59 = i32(0x3D8148);
    } else {
        int32_t v53 = i8(v51);
        for (;;) {
            ++i;
            i8(v51) = call(f_003A9130, 0x2C9D18, v53);
            v51 = v49 + i;
            if (i8(v51) == 0) {
                v59 = i32(0x3D8148);
                break;
            }
            v53 = i8(v51);
        }
    }
    int32_t v61 = call(f_00125558, 0x2C9D48, v18);
    int32_t j = 0;
    int32_t v66 = call(f_00109C80, 0x2C9D54, v61 + 8);
    call(f_003A778C, 0x2C9D60, i32(v59 + 4), v66);
    int32_t v75 = i32(i32(0x3D8148) + 4);
    int32_t v77 = v75;
    if (i8(v75) != 0) {
        int32_t v78 = i8(v77);
        for (;;) {
            ++j;
            i8(v77) = call(f_003A9130, 0x2C9D80, v78);
            v77 = v75 + j;
            if (i8(v77) == 0) break;
            v78 = i8(v77);
        }
    }
    int32_t v85 = call(f_00128AF0, 0x2C9DA0, v34);
    i32(i32(0x3D814C) + 0x30) = i32(v85 + 4);
    return ret(v85);
}
DECOMP_PORT(002C9C68, kDiffNoResult)

// DareCheckAllWon
static void decomp_002C9DD8(void) {
    Frame frame(0x230);
    int32_t i;
    int32_t v8;
    int32_t v16;
    int32_t v23;
    int32_t v32;
    int32_t v38;
    int32_t v44;
    int32_t v49;
    int32_t v50;
    int32_t v143;
    int32_t v150;
    int32_t v155;
    i = 0;
    v8 = 0;
    if (dares::line_count() > 0) {
        v16 = dares::page();
        for (;;) {
            v23 = i + 0x1A;
            if (((u8(v16 + 0x4A8AFA) >> (i & 0x1F)) & 1) != 0) {
                v8 = i;
                call(f_00271420, 0x2C9E5C, v23);
                v32 = dares::line_count();
            } else {
                call(f_00271490, 0x2C9E44, i + 0x1A);
                call(f_00271500, 0x2C9E4C, i + 0x14);
                v32 = dares::line_count();
            }
            ++i;
            v38 = i < 6;
            if (i >= v32) break;
            v16 = dares::page();
            if (v38 == 0) break;
        }
    }
    call(f_00271808, 0x2C9E8C, v8);
    v44 = dares::line_count();
    if (v44 < 6) {
        v49 = (6 - v44) & 3;
        v50 = v44 + 0x14;
        if (v49 != 0) {
            if (v49 >= 2) {
                if (v49 >= 3) {
                    call(f_00271500, 0x2C9EC8, v50);
                    call(f_00271420, 0x2C9ED0, v50);
                    call(f_00271420, 0x2C9ED8, v44 + 0x1A);
                    ++v44;
                    v50 = v44 + 0x14;
                }
                call(f_00271500, 0x2C9EE8, v50);
                call(f_00271420, 0x2C9EF0, v50);
                call(f_00271420, 0x2C9EF8, v44 + 0x1A);
                ++v44;
                v50 = v44 + 0x14;
            }
            call(f_00271500, 0x2C9F08, v50);
            call(f_00271420, 0x2C9F10, v50);
            call(f_00271420, 0x2C9F18, v44 + 0x1A);
            ++v44;
            v50 = v44 + 0x14;
            if (v44 >= 6) goto L2C9FA4;
        }
        for (;;) {
            call(f_00271500, 0x2C9F38, v50);
            call(f_00271420, 0x2C9F44, v50);
            call(f_00271420, 0x2C9F4C, v44 + 0x1A);
            call(f_00271500, 0x2C9F54, v44 + 0x15);
            call(f_00271420, 0x2C9F5C, v44 + 0x15);
            call(f_00271420, 0x2C9F64, v44 + 0x1B);
            call(f_00271500, 0x2C9F6C, v44 + 0x16);
            call(f_00271420, 0x2C9F74, v44 + 0x16);
            call(f_00271420, 0x2C9F7C, v44 + 0x1C);
            call(f_00271500, 0x2C9F84, v44 + 0x17);
            call(f_00271420, 0x2C9F8C, v44 + 0x17);
            call(f_00271420, 0x2C9F94, v44 + 0x1D);
            v44 += 4;
            v50 = v44 + 0x14;
            if (v44 >= 6) break;
        }
    }
L2C9FA4:
    v143 = call(f_00271878, 0x2C9FAC);
    call(f_002C9C68, 0x2C9FB4, v143);
    v150 = i32(0x3D8134);
    if (v150 != 0) {
        v155 = call(f_002052A8, 0x2C9FD0, 0);
        call(f_003A7068, 0x2C9FE0, frame.sp + 0xC0, 0x41AF90 /* "You have won Dare mode! %s is now unlocked!" */, v155);
        call(f_00271D08, 0x2C9FF0, 0x41AFC0 /* "Congratulations!" */, frame.sp + 0xC0);
        i32(0x3D8134) = 0;
        v150 = call(f_00205230, 0x2C9FFC, 0);
    }
    return ret(v150);
}
DECOMP_PORT(002C9DD8, 0)

// DareChoiceStep
static void decomp_002CA020(void) {
    Frame frame(0x20);
    int32_t v5 = call(f_00271878, 0x2CA034);
    if (v5 != i32(0x3D8150)) {
        int32_t v10 = call(f_00271878, 0x2CA048);
        i32(0x3D8150) = v10;
        call(f_002C9C68, 0x2CA054, v10);
    }
    return ret(0);
}
DECOMP_PORT(002CA020, 0)

// DarePageLoop
static void decomp_002CA068(void) {
    Frame frame(0xB90);
    int32_t i;
    int32_t v6;
    int32_t v265;
    int32_t v522;
    int32_t v270;
    int32_t v527;
    int32_t v280;
    int32_t v283;
    int32_t v284;
    int32_t v539;
    int32_t v542;
    int32_t v293;
    int32_t v303;
    int32_t v307;
    int32_t v62;
    int32_t v68;
    int32_t v69;
    int32_t v73;
    int32_t v74;
    int32_t v331;
    int32_t roll;
    int32_t v87;
    int32_t v92;
    int32_t v93;
    int32_t v356;
    int32_t v112;
    int32_t v379;
    int32_t v381;
    int32_t v391;
    int32_t v140;
    int32_t v400;
    int32_t v401;
    int32_t v151;
    int32_t v152;
    int32_t v412;
    int32_t v417;
    int32_t v423;
    int32_t v427;
    int32_t v429;
    int32_t v174;
    int32_t v431;
    int32_t v176;
    int32_t v177;
    int32_t v178;
    int32_t v179;
    int32_t v432;
    int32_t v181;
    int32_t v433;
    int32_t v183;
    int32_t v437;
    int32_t v185;
    int32_t v438;
    int32_t v187;
    int32_t v188;
    int32_t v189;
    int32_t v190;
    int32_t v191;
    int32_t v440;
    int32_t v443;
    int32_t v195;
    int32_t v196;
    int32_t v197;
    int32_t v198;
    int32_t j;
    int32_t v200;
    int32_t v201;
    int32_t v202;
    int32_t v203;
    int32_t v453;
    int32_t v456;
    int32_t v462;
    int32_t v207;
    int32_t v209;
    int32_t v211;
    int32_t v213;
    int32_t v218;
    int32_t v474;
    int32_t v475;
    int32_t v222;
    int32_t v224;
    int32_t v225;
    uint64_t v229;
    int32_t v230;
    int32_t v484;
    int32_t v234;
    int32_t v506;
    int32_t v507;
    int32_t v511;
    i = 0;
    v6 = 0;
    i32(frame.sp + 0xAC0) = frame.sp + 0x620;
    i32(frame.sp + 0xAD4) = frame.sp + 0x640;
    i32(frame.sp + 0xA44) = frame.sp + 0x660;
    i32(frame.sp + 0xA58) = frame.sp + 0x680;
    i32(frame.sp + 0xA60) = frame.sp + 0x690;
    i32(frame.sp + 0xA50) = frame.sp + 0x7C0;
    i32(frame.sp + 0xA68) = frame.sp + 0x7FC;
    i32(frame.sp + 0xAE0) = frame.sp + 0x120;
    i32(frame.sp + 0xA74) = frame.sp + 0x810;
    i32(frame.sp + 0xA7C) = frame.sp + 0x824;
    i32(frame.sp + 0xA8C) = frame.sp + 0x6F8;
    i32(frame.sp + 0xA84) = frame.sp + 0x838;
    i32(frame.sp + 0xAB8) = frame.sp + 0x220;
    i32(frame.sp + 0xA90) = frame.sp + 0x84C;
    i32(frame.sp + 0xA9C) = frame.sp + 0x860;
    i32(frame.sp + 0xAA4) = frame.sp + 0x720;
    i32(frame.sp + 0xAA8) = frame.sp + 0x874;
    i32(frame.sp + 0xA98) = frame.sp + 0x320;
    i32(frame.sp + 0xAAC) = frame.sp + 0x888;
    i32(frame.sp + 0xAB4) = frame.sp + 0x89C;
    i32(frame.sp + 0xAB0) = frame.sp + 0x748;
    i32(frame.sp + 0xABC) = frame.sp + 0x8B0;
    i32(frame.sp + 0xA70) = frame.sp + 0x420;
    i32(frame.sp + 0xAC8) = frame.sp + 0x8C4;
    i32(frame.sp + 0xAD0) = frame.sp + 0x8D8;
    i32(frame.sp + 0xAC4) = frame.sp + 0x770;
    i32(frame.sp + 0xADC) = frame.sp + 0x8EC;
    i32(frame.sp + 0xA4C) = frame.sp + 0x520;
    i32(frame.sp + 0xA48) = frame.sp + 0x900;
    i32(frame.sp + 0xA54) = frame.sp + 0x914;
    i32(frame.sp + 0xAD8) = frame.sp + 0x798;
    i32(frame.sp + 0xA5C) = frame.sp + 0x928;
    i32(frame.sp + 0xA64) = frame.sp + 0x93C;
    i32(frame.sp + 0xA6C) = frame.sp + 0x950;
    i32(frame.sp + 0xA78) = frame.sp + 0x964;
    i32(frame.sp + 0xA80) = frame.sp + 0x978;
    i32(frame.sp + 0xA88) = frame.sp + 0x98C;
    i32(frame.sp + 0xA94) = frame.sp + 0x9A0;
    i32(frame.sp + 0xAA0) = frame.sp + 0x9B4;
    i32(frame.sp + 0xACC) = frame.sp + 0xA20;
    for (;;) {
        v62 = i;
        if (i < call(f_00125590, 0x2CA28C)) {
            v506 = 0;
            v507 = call(f_00125558, 0x2CA1F8, v62);
            v511 = i32(v507 + 0x80);
            if (call_at(i32(i32(v511) + 0xC), 0x2CA218, v511, 0x41AFE0 /* "champion_page" */) == 0) {
                call(f_00331E48, 0x2CA258, 0x41AFF0 /* "Eve "%s" at %s does not have a challenge page" */, v507 + 0x28, v507 + 8);
            } else {
                v522 = i32(v507 + 0x80);
                v527 = call_at(i32(i32(v522) + 0x1C), 0x2CA234, v522, 0x41AFE0 /* "champion_page" */);
                v506 = v527 == dares::page();
            }
            v539 = v6 * 4;
            if (v506 != 0) {
                v542 = v6 * 0x100;
                i32(frame.sp + v539) = i32(v507);
                ++v6;
                call(f_003A778C, 0x2CA280, frame.sp + v542 + 0x20, v507 + 0x28);
            }
            ++i;
        } else {
            dares::line_count() = v6;
            if (v6 < 6) {
                v68 = u8(0x41AB58);
                v69 = (6 - v6) & 3;
                v73 = frame.sp + v6 * 0x100 + 0x20;
                v74 = v6 * 4 + frame.sp;
                if (v69 != 0) {
                    i32(v74) = -424;
                    if (v69 >= 2) {
                        if (v69 >= 3) {
                            ++v6;
                            i8(v73) = v68;
                            v74 += 4;
                            v73 += 0x100;
                            i32(v74) = -424;
                        }
                        ++v6;
                        i8(v73) = v68;
                        v74 += 4;
                        v73 += 0x100;
                        i32(v74) = -424;
                    }
                    ++v6;
                    i8(v73) = v68;
                    v74 += 4;
                    v73 += 0x100;
                    if (v6 >= 6) goto L2CA364;
                }
                for (;;) {
                    i32(v74) = -424;
                    v6 += 4;
                    i8(v73) = v68;
                    i32(v74 + 4) = -424;
                    i8(v73 + 0x100) = v68;
                    i32(v74 + 8) = -424;
                    i8(v73 + 0x200) = v68;
                    i32(v74 + 0xC) = -424;
                    i8(v73 + 0x300) = v68;
                    v74 += 0x10;
                    v73 += 0x400;
                    if (v6 >= 6) break;
                }
            }
L2CA364:
            i32(frame.sp + 0x634) = 0x414148;
            v87 = i32(frame.sp + 0xA58);
            i32(frame.sp + 0x6A4) = 0x4155C0;
            i32(i32(frame.sp + 0xAC0) + 0x18) = 1;
            i32(0x3D8148) = v87;
            v92 = i32(frame.sp + 0xAD4);
            v93 = i32(frame.sp + 0xA44);
            i32(0x3D8140) = frame.sp;
            i32(frame.sp + 0x684) = v92;
            i32(frame.sp + 0x680) = v93;
            i32(frame.sp + 0x630) = 0;
            i32(frame.sp + 0x6A0) = 0;
            call(f_003A778C, 0x2CA3C4, frame.sp + 0x6A8, 0x41B020 /* "uicars_" */);
            i32(frame.sp + 0x6BC) = 0;
            i32(0x3D814C) = i32(frame.sp + 0xA60);
            i32(frame.sp + 0x6C0) = 0;
            call(f_002C9C68, 0x2CA3E0, 0);
            i32(frame.sp + 0x6E0) = 0;
            i32(frame.sp + 0x6E4) = 0x41B2C8;
            i32(frame.sp + 0x6F4) = 0;
            i32(frame.sp + 0x71C) = 0;
            i32(frame.sp + 0x708) = 0;
            i32(frame.sp + 0x70C) = 0x41B2C8;
            i32(frame.sp + 0x744) = 0;
            i32(frame.sp + 0x730) = 0;
            i32(frame.sp + 0x734) = 0x41B2C8;
            i32(frame.sp + 0x76C) = 0;
            i32(frame.sp + 0x758) = 0;
            i32(frame.sp + 0x75C) = 0x41B2C8;
            i32(frame.sp + 0x794) = 0;
            i32(frame.sp + 0x780) = 0;
            i32(frame.sp + 0x784) = 0x41B2C8;
            i32(frame.sp + 0x7AC) = 0x41B2C8;
            i32(frame.sp + 0x7BC) = 0;
            i32(frame.sp + 0x7A8) = 0;
            v112 = i32(frame.sp + 0xA50);
            i32(v112 + 4) = 3;
            i32(v112 + 0xC) = 0x100;
            i32(i32(frame.sp + 0xA50) + 0x10) = 0;
            i32(i32(frame.sp + 0xA50) + 8) = frame.sp + 0x20;
            i32(frame.sp + 0x7E4) = 0;
            i32(frame.sp + 0x7E0) = i32(frame.sp);
            i32(frame.sp + 0x7D8) = 0;
            i32(frame.sp + 0x7EC) = 5;
            i32(frame.sp + 0x7F8) = 0;
            i32(frame.sp + 0x7F4) = 0;
            v140 = i32(frame.sp + 0xA68);
            i32(v140 + 4) = 3;
            i32(v140 + 0x10) = 0;
            i32(frame.sp + 0x7DC) = 0x2CC120;
            i32(i32(frame.sp + 0xA68) + 0xC) = 0x100;
            v151 = i32(frame.sp + 4);
            i32(frame.sp + 0x7F0) = frame.sp + 0x6D0;
            v152 = i32(frame.sp + 0xA74);
            i32(v152 + 0x10) = 0;
            i32(v152 + 0xC) = v151;
            i32(i32(frame.sp + 0xA68) + 8) = i32(frame.sp + 0xAE0);
            i32(i32(frame.sp + 0xA74) + 4) = 0;
            i32(i32(frame.sp + 0xA7C) + 0x10) = 0;
            i32(i32(frame.sp + 0xA74) + 8) = 0x2CC120;
            i32(frame.sp + 0x93C) = 0x41B0C8 /* "fader" */;
            i32(i32(frame.sp + 0xA7C) + 4) = 5;
            i32(frame.sp + 0x950) = 0x41B0D0 /* "category" */;
            i32(i32(frame.sp + 0xA7C) + 0xC) = 0;
            i32(frame.sp + 0x7E8) = 0x41B038 /* "light1" */;
            i32(frame.sp + 0x824) = 0x41B050 /* "light2" */;
            i32(frame.sp + 0x964) = 0x41B0E0 /* "car" */;
            i32(frame.sp + 0x7D4) = 0x41B028 /* "challenge1" */;
            i32(frame.sp + 0x810) = 0x41B040 /* "challenge2" */;
            i32(i32(frame.sp + 0xA7C) + 8) = i32(frame.sp + 0xA8C);
            i32(frame.sp + 0x7FC) = 0x41B040 /* "challenge2" */;
            v174 = i32(frame.sp + 0xA84);
            i32(frame.sp + 0x7C0) = 0x41B028 /* "challenge1" */;
            i32(v174 + 4) = 3;
            i32(frame.sp + 0x838) = 0x41B058 /* "challenge3" */;
            i32(v174 + 0xC) = 0x100;
            i32(v174 + 0x10) = 0;
            i32(v174 + 8) = i32(frame.sp + 0xAB8);
            v176 = i32(frame.sp + 0xA90);
            v177 = i32(frame.sp + 8);
            i32(v176 + 0x10) = 0;
            i32(v176 + 4) = 0;
            i32(v176 + 0xC) = v177;
            v178 = i32(frame.sp + 0xA9C);
            i32(v178 + 4) = 5;
            i32(v178 + 0x10) = 0;
            i32(v178 + 0xC) = 0;
            v179 = i32(frame.sp + 0xAA8);
            i32(v179 + 0x10) = 0;
            i32(v179 + 4) = 3;
            i32(v179 + 0xC) = 0x100;
            i32(v176 + 8) = 0x2CC120;
            i32(v178 + 8) = i32(frame.sp + 0xAA4);
            v181 = i32(frame.sp + 0xC);
            i32(v179 + 8) = i32(frame.sp + 0xA98);
            v183 = i32(frame.sp + 0xAAC);
            i32(v183 + 0xC) = v181;
            i32(v183 + 0x10) = 0;
            i32(v183 + 4) = 0;
            i32(v183 + 8) = 0x2CC120;
            v185 = i32(frame.sp + 0xAB4);
            i32(v185 + 8) = i32(frame.sp + 0xAB0);
            i32(v185 + 4) = 5;
            i32(v185 + 0x10) = 0;
            i32(v185 + 0xC) = 0;
            i32(frame.sp + 0x84C) = 0x41B058 /* "challenge3" */;
            v187 = i32(frame.sp + 0xABC);
            i32(frame.sp + 0x860) = 0x41B068 /* "light3" */;
            i32(frame.sp + 0x888) = 0x41B070 /* "challenge4" */;
            i32(frame.sp + 0x89C) = 0x41B080 /* "light4" */;
            i32(v187 + 8) = i32(frame.sp + 0xA70);
            i32(frame.sp + 0x874) = 0x41B070 /* "challenge4" */;
            i32(v187 + 4) = 3;
            i32(frame.sp + 0x8B0) = 0x41B088 /* "challenge5" */;
            i32(v187 + 0xC) = 0x100;
            i32(v187 + 0x10) = 0;
            v188 = i32(frame.sp + 0xAC8);
            i32(v188 + 8) = 0x2CC120;
            v189 = i32(frame.sp + 0x10);
            i32(v188 + 0x10) = 0;
            i32(v188 + 0xC) = v189;
            i32(v188 + 4) = 0;
            v190 = i32(frame.sp + 0xAD0);
            i32(v190 + 4) = 5;
            i32(v190 + 0x10) = 0;
            i32(v190 + 0xC) = 0;
            v191 = i32(frame.sp + 0xADC);
            i32(v191 + 4) = 3;
            i32(v191 + 0xC) = 0x100;
            i32(v191 + 0x10) = 0;
            i32(v190 + 8) = i32(frame.sp + 0xAC4);
            v195 = i32(frame.sp + 0x14);
            i32(i32(frame.sp + 0xADC) + 8) = i32(frame.sp + 0xA4C);
            v196 = i32(frame.sp + 0xA48);
            i32(v196 + 0xC) = v195;
            i32(v196 + 0x10) = 0;
            i32(v196 + 4) = 0;
            i32(v196 + 8) = 0x2CC120;
            v197 = i32(frame.sp + 0xA54);
            i32(v197 + 0x10) = 0;
            v198 = i32(frame.sp + 0xAD8);
            i32(v197 + 4) = 5;
            i32(v197 + 8) = v198;
            i32(v197 + 0xC) = 0;
            i32(frame.sp + 0x8C4) = 0x41B088 /* "challenge5" */;
            v200 = i32(frame.sp + 0xA5C);
            i32(frame.sp + 0x8D8) = 0x41B098 /* "light5" */;
            i32(frame.sp + 0x900) = 0x41B0A0 /* "challenge6" */;
            i32(frame.sp + 0x914) = 0x41B0B0 /* "light6" */;
            i32(frame.sp + 0x928) = 0x41B0B8 /* "car_image" */;
            i32(v200 + 0x10) = 0;
            i32(frame.sp + 0x8EC) = 0x41B0A0 /* "challenge6" */;
            i32(v200 + 4) = 5;
            v201 = i32(frame.sp + 0xA60);
            i32(v200 + 0xC) = 0;
            i32(v200 + 8) = v201;
            v202 = i32(frame.sp + 0xA64);
            i32(v202 + 4) = 5;
            v203 = dares::page();
            i32(v202 + 0x10) = 0;
            i32(v202 + 0xC) = 0;
            i32(v202 + 8) = i32(frame.sp + 0xAC0);
            v207 = i32(frame.sp + 0xA6C);
            i32(v207 + 4) = 3;
            i32(v207 + 0x10) = 0;
            i32(v207 + 8) = v203 * 0x100 + 0x4A85F8;
            i32(v207 + 0xC) = 0x100;
            v209 = i32(frame.sp + 0xA78);
            i32(v209 + 0x10) = 0;
            v211 = i32(frame.sp + 0xA44);
            i32(v209 + 4) = 3;
            i32(v209 + 0xC) = 0x20;
            i32(v209 + 8) = v211;
            v213 = i32(frame.sp + 0xA80);
            i32(v213 + 4) = 3;
            i32(v213 + 0xC) = 0x20;
            i32(v213 + 0x10) = 0;
            i32(v213 + 8) = i32(frame.sp + 0xAD4);
            v218 = i32(frame.sp + 0xA88);
            i32(v218 + 0x10) = 0x1B;
            i32(v218 + 4) = 6;
            i32(v218 + 0xC) = -1;
            i32(v218 + 8) = 0x2CC0D8;
            v222 = i32(frame.sp + 0xA94);
            i32(v222 + 0x10) = 0;
            i32(v222 + 4) = 8;
            i32(v222 + 0xC) = 0;
            i32(v222 + 8) = 0x2C9DD8;
            i32(frame.sp + 0x978) = 0x41B0E8 /* "track" */;
            v224 = i32(frame.sp + 0xAA0);
            i32(v224 + 4) = 8;
            i32(frame.sp + 0x9B4) = 0x41AB58;
            i32(v224 + 8) = 0x29FB78;
            i32(frame.sp + 0x98C) = 0x41AB58;
            i32(frame.sp + 0x9A0) = 0x41AB58;
            i32(v224 + 0xC) = 2;
            i32(v224 + 0x10) = 0;
            v225 = i32(0x3D8144);
            v229 = u64(0x4A85E0);
            v230 = i32(0x4A85E8);
            u64(frame.sp + 0x9C8) = u64(0x4A85D8);
            u64(frame.sp + 0x9D0) = v229;
            i32(frame.sp + 0x9D8) = v230;
            if (v225 != 1) {
                v234 = 0x41B100 /* "chal.lyt" */;
            } else {
                v234 = 0x41B0F0 /* "e3chal.lyt" */;
            }
            call(f_003A5FD0, 0x2CA878, i32(frame.sp + 0xACC), 0, 0x14);
            i32(frame.sp + 0xA20) = v234;
            i32(frame.sp + 0xA40) = 0;
            i32(frame.sp + 0xA28) = 0x2CA020;
            i32(frame.sp + 0xA24) = i32(frame.sp + 0xA50);
            u64(frame.sp + 0xA00) = u64(frame.sp + 0xA20);
            u64(frame.sp + 0xA08) = u64(frame.sp + 0xA28);
            i32(frame.sp + 0xA10) = i32(frame.sp + 0xA30);
            u64(frame.sp + 0x9E0) = u64(frame.sp + 0xA00);
            u64(frame.sp + 0x9E8) = u64(frame.sp + 0xA08);
            i32(frame.sp + 0x9F0) = i32(frame.sp + 0xA10);
            i32(0x3D813C) = i32(frame.sp + 0xAC0);
            for (;;) {
                if (i32(0x3D8154) == 0) {
                    call(f_002A0AF0, 0x2CA928);
                    i32(frame.sp + 0x638) = 0;
                } else {
                    call(f_002A0B10, 0x2CA914);
                    i32(i32(frame.sp + 0xAC0) + 0x18) = 1;
                }
                v265 = 0;
                for (;;) {
                    v270 = dares::line_count();
                    if (v265 >= v270) {
                        v303 = v265 * 0x28;
                        v307 = v303 + frame.sp;
                        call_at(i32(i32(v307 + 0x6E4) + 0x5C), 0x2CA9FC, frame.sp + v303 + 0x6D0, 0, 1, v307);
                        ++v265;
                    } else {
                        if (v265 == v270 - 1) {
                            v280 = v270;
                            if (((dares::beaten_pages() >> (dares::page() & 0x1F)) & 1) != 0) {
                                v283 = v265 * 0x28;
                                v284 = 1;
                                goto L2CA9B8;
                            }
                        }
                        v280 = v265 + 1;
                        v283 = v265 * 0x28;
                        if (((u8(dares::page() + 0x4A8AFA) >> (v280 & 0x1F)) & 1) == 0) {
                            v284 = 0;
                        } else {
                            v284 = 1;
                        }
L2CA9B8:
                        v293 = v283 + frame.sp;
                        call_at(i32(i32(v293 + 0x6E4) + 0x5C), 0x2CA9D0, frame.sp + v283 + 0x6D0, v284, 1, v293, 0x3E0000);
                        v265 = v280;
                    }
                    if ((uint32_t)v265 >= (uint32_t)6) {
                        f32(0x3D8138) = call_f(f_0029E6E0, 0x2CAA14);
                        if (call(f_0032EC68, 0x2CAA20) != 0) {
                            roll = call(f_0012F4F0, 0x2CAA50, 6, dares::line_count());
                            v331 = i32(roll * 4 + i32(0x3D8140));
                        } else {
                            v331 = call(f_00270C10, 0x2CAA3C, frame.sp + 0x9E0, -999, -999, 3);
                        }
                        i32(0x3D8154) = ~v331 != 0;
                        if (v331 != -1 && call(f_0032EDA0, 0x2CAA84) == 0) {
                            if (v331 == -424) {
                                call(f_00331DF0, 0x2CAAAC, 0x41B110 /* "menu_do_challenge_list: Tried to do invalid contest!!" */);
                                v356 = i32(frame.sp + 0xA40);
                                goto L2CAD00;
                            }
                            v379 = i32(frame.sp + 0x14) == v331 ? 5 : (i32(frame.sp + 0x10) == v331 ? 4 : (i32(frame.sp + 0xC) == v331 ? 3 : (i32(frame.sp + 8) == v331 ? 2 : (i32(frame.sp + 4) == v331 ? 1 : (i32(frame.sp) == v331 ? 0 : -1)))));
                            v381 = call(f_002C9A60, 0x2CAB18, v331);
                            v356 = i32(frame.sp + 0xA40);
                            if (v381 != 1) goto L2CAD00;
                            if (v379 >= dares::line_count() - 1) {
                                v400 = dares::page();
                                v401 = dares::page_count();
                                if (v400 == v401 - 1) i32(0x3D8134) = ((dares::beaten_pages() >> ((v401 - 1) & 0x1F)) & 1) ^ 1;
                                i8(0x4A8AF8) = dares::beaten_pages() | (v381 << (v400 & 0x1F));
                                if (v400 != 0) {
                                    if (v400 < v401 - 1) {
                                        j = 1;
                                        if (1 < v401 - 1) {
                                            v453 = dares::beaten_pages() >> 1;
                                            for (;;) {
                                                v456 = dares::page_count();
                                                if ((v453 & 1) == 0) goto L2CACFC;
                                                ++j;
                                                v462 = dares::beaten_pages();
                                                if (j >= v456 - 1) break;
                                                v453 = v462 >> (j & 0x1F);
                                            }
                                        }
                                        i8(0x4A8AF9) = dares::open_pages() | (1 << ((dares::page_count() - 1) & 0x1F));
                                    }
                                } else {
                                    v412 = 1;
                                    if (1 < v401 - 1) {
                                        v417 = dares::page_count();
                                        v423 = (v417 - 2) & 3;
                                        if (v417 - 1 >= 2) {
                                            if (v423 == 0) {
                                                v432 = dares::open_pages();
                                                goto L2CAC4C;
                                            }
                                            if (v423 < 2) {
                                                v431 = dares::open_pages();
                                                goto L2CAC2C;
                                            }
                                            v427 = dares::open_pages();
                                            if (v423 >= 3) {
                                                v412 = 2;
                                                i8(0x4A8AF9) = v427 | 2;
                                                v427 = dares::open_pages();
                                            }
                                            v429 = 1 << (v412 & 0x1F);
                                            ++v412;
                                            i8(0x4A8AF9) = v427 | v429;
                                        }
                                        v431 = dares::open_pages();
L2CAC2C:
                                        v433 = 1 << (v412 & 0x1F);
                                        ++v412;
                                        i8(0x4A8AF9) = v431 | v433;
                                        if (v412 >= v417 - 1) goto L2CACFC;
L2CAC48:
                                        for (;;) {
                                            v432 = dares::open_pages();
                                            break;
                                        }
L2CAC4C:
                                        v437 = v412 + 1;
                                        v438 = v412 + 2;
                                        v440 = v432 | (1 << (v412 & 0x1F));
                                        v443 = v412 + 3;
                                        v412 += 4;
                                        i8(0x4A8AF9) = v440 | (1 << (v437 & 0x1F)) | (1 << (v438 & 0x1F)) | (1 << (v443 & 0x1F));
                                        if (v412 < v417 - 1) goto L2CAC48;
                                        v356 = i32(frame.sp + 0xA40);
                                        goto L2CAD00;
                                    }
                                }
                            } else {
                                v391 = dares::page();
                                i8(v391 + 0x4A8AFA) = u8(v391 + 0x4A8AFA) | (1 << ((v379 + 1) & 0x1F));
                            }
                        } else {
                            i32(frame.sp + 0xA40) = 1;
                        }
L2CACFC:
                        v356 = i32(frame.sp + 0xA40);
L2CAD00:
                        if (v356 == 0) break;
                        v474 = i32(frame.sp + 0xA50);
                        i32(0x3D814C) = 0;
                        i32(0x3D8140) = 0;
                        i32(0x3D8148) = 0;
                        i32(0x3D813C) = 0;
                        dares::line_count() = 0;
                        if (frame.sp + 0x6D0 != v474) {
                            v475 = v474 - 0x28;
                            for (;;) {
                                call_at(i32(i32(v475 + 0x14) + 8), 0x2CAD54, v475, 0);
                                v484 = frame.sp + 0x6D0 != v475;
                                v475 -= 0x28;
                                if (v484 == 0) break;
                            }
                        }
                        call(f_002A7A38, 0x2CAD68, i32(frame.sp + 0xA60), 2);
                        return ret(call(f_002A1BB8, 0x2CAD74, i32(frame.sp + 0xAC0), 2));
                    }
                }
            }
        }
    }
}
DECOMP_PORT(002CA068, kDiffNoResult)

// DareMovePage
static void decomp_002CADA8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v35;
    int32_t v13;
    int32_t v21;
    int32_t v25;
    int32_t v27;
    int32_t v30;
    i32(0x4A8B24) = call(f_00337718, 0x2CADC4);
    if (self <= 0) {
        if (self >= 0) goto L2CADF0;
        v13 = i32(0x4A8B20) - 1;
    } else {
        v13 = i32(0x4A8B20) + 1;
    }
    i32(0x4A8B20) = v13;
L2CADF0:
    if (self != 0) call(f_0032EC18, 0x2CAE00, 0);
    v21 = i32(0x4A8B20);
    v25 = 0 >= v21 ? 0 : v21;
    v27 = 2 >= v25 ? v25 : 3;
    i32(0x4A8B20) = v27;
    v30 = v27 ^ 1;
    v33 = v27 ^ 2;
    v35 = v27 ^ 3;
    i32(0x4A8B00) = v27 != 0;
    i32(0x4A8B1C) = v35 == 0 ? 0 : -1;
    i32(0x4A8B10) = v27 == 0 ? 0 : -1;
    i32(0x4A8B04) = v30 != 0;
    i32(0x4A8B14) = v30 == 0 ? 0 : -1;
    i32(0x4A8B08) = v33 != 0;
    i32(0x4A8B18) = v33 == 0 ? 0 : -1;
    i32(0x4A8B0C) = v35 != 0;
    return ret(0);
}
DECOMP_PORT(002CADA8, 0)

// DareChooserLoop
static void decomp_002CAEA0(void) {
    Frame frame(0x260);
    int32_t v124;
    i32(frame.sp + 0x190) = 0;
    int32_t i = 0;
    i32(frame.sp + 0x194) = frame.sp + 0x20;
    i32(frame.sp + 0x1A4) = frame.sp + 0xAC;
    i32(frame.sp + 0x1A8) = frame.sp + 0xC0;
    i32(frame.sp + 0x1B0) = frame.sp + 0xD4;
    i32(frame.sp + 0x198) = frame.sp + 0xE8;
    i32(frame.sp + 0x19C) = frame.sp + 0xFC;
    i32(frame.sp + 0x1A0) = frame.sp + 0x170;
    i32(frame.sp + 0x1AC) = frame.sp + 0x130;
    for (;;) {
        if (i >= call(f_00125590, 0x2CAF8C)) {
            call(f_003A5FD0, 0x2CAFA8, 0x4A8B00, 0, 0x28);
            i32(0x4A8B20) = 0;
            i32(0x4A8B24) = call(f_00337718, 0x2CAFB0);
            call(f_002CADA8, 0x2CAFBC, 0);
            int32_t v47 = i32(frame.sp + 0x194);
            i32(v47 + 0x10) = 0xD;
            i32(v47 + 0xC) = -2;
            i32(v47 + 4) = 6;
            i32(v47 + 8) = 0;
            i32(frame.sp + 0x44) = 0x126;
            i32(frame.sp + 0x38) = 6;
            i32(frame.sp + 0x40) = -1;
            i32(frame.sp + 0x3C) = 0x2CADA8;
            i32(frame.sp + 0x4C) = 6;
            i32(frame.sp + 0x50) = 0x2CADA8;
            i32(frame.sp + 0x64) = 0x4A8B00;
            i32(frame.sp + 0x58) = 0x128;
            i32(frame.sp + 0x54) = 1;
            i32(frame.sp + 0x78) = 0x4A8B10;
            i32(frame.sp + 0x60) = 2;
            i32(frame.sp + 0x6C) = 0;
            i32(frame.sp + 0x68) = 0;
            i32(frame.sp + 0x8C) = 0x4A8B04;
            i32(frame.sp + 0x74) = 2;
            i32(frame.sp + 0x80) = 0;
            i32(frame.sp + 0x7C) = 0;
            i32(frame.sp + 0x88) = 2;
            i32(frame.sp + 0x94) = 0;
            i32(frame.sp + 0x90) = 0;
            i32(frame.sp + 0x48) = 0x41AB58;
            i32(frame.sp + 0x5C) = 0x41B148 /* "opt1" */;
            i32(frame.sp + 0x70) = 0x41B150 /* "photo_opt1" */;
            i32(frame.sp + 0x84) = 0x41B160 /* "opt2" */;
            i32(frame.sp + 0x98) = 0x41B168 /* "photo_opt2" */;
            int32_t v80 = i32(frame.sp + 0x1A0);
            i32(frame.sp + 0xA0) = 0x4A8B14;
            i32(frame.sp + 0x20) = 0x41AB58;
            i32(frame.sp + 0x34) = 0x41AB58;
            i32(frame.sp + 0x9C) = 2;
            i32(frame.sp + 0xA4) = 0;
            i32(frame.sp + 0xA8) = 0;
            int32_t v88 = i32(frame.sp + 0x1A4);
            i32(v88 + 0x10) = 0;
            i32(v88 + 4) = 2;
            i32(v88 + 0xC) = 0;
            i32(v88 + 8) = 0x4A8B08;
            int32_t v89 = i32(frame.sp + 0x1A8);
            i32(v89 + 0x10) = 0;
            i32(v89 + 4) = 2;
            i32(v89 + 0xC) = 0;
            i32(v89 + 8) = 0x4A8B18;
            int32_t v90 = i32(frame.sp + 0x1B0);
            i32(v90 + 0x10) = 0;
            i32(v90 + 4) = 2;
            i32(v90 + 0xC) = 0;
            i32(v90 + 8) = 0x4A8B0C;
            int32_t v91 = i32(frame.sp + 0x198);
            i32(v91 + 0x10) = 0;
            i32(v91 + 4) = 2;
            i32(v91 + 0xC) = 0;
            i32(v91 + 8) = 0x4A8B1C;
            i32(frame.sp + 0xAC) = 0x41B178 /* "opt3" */;
            int32_t v92 = i32(frame.sp + 0x19C);
            i32(frame.sp + 0xC0) = 0x41B180 /* "photo_opt3" */;
            i32(frame.sp + 0xD4) = 0x41B190 /* "opt4" */;
            i32(frame.sp + 0xE8) = 0x41B198 /* "photo_opt4" */;
            i32(v92 + 4) = 2;
            i32(frame.sp + 0xFC) = 0x41B1A8 /* "photo" */;
            i32(v92 + 8) = 0x4A8B20;
            i32(v92 + 0x10) = 0;
            i32(v92 + 0xC) = 0;
            uint64_t v96 = u64(0x4A85E0);
            int32_t v97 = i32(0x4A85E8);
            u64(frame.sp + 0x110) = u64(0x4A85D8);
            u64(frame.sp + 0x118) = v96;
            i32(frame.sp + 0x120) = v97;
            call(f_003A5FD0, 0x2CB19C, v80, 0, 0x14);
            i32(frame.sp + 0x170) = 0x41B1B0 /* "dd_chsr.lyt" */;
            i32(frame.sp + 0x178) = 0x2CBCD8;
            i32(frame.sp + 0x174) = i32(frame.sp + 0x194);
            u64(frame.sp + 0x150) = u64(frame.sp + 0x170);
            u64(frame.sp + 0x158) = u64(frame.sp + 0x178);
            i32(frame.sp + 0x160) = i32(frame.sp + 0x180);
            u64(frame.sp + 0x130) = u64(frame.sp + 0x150);
            u64(frame.sp + 0x138) = u64(frame.sp + 0x158);
            i32(frame.sp + 0x140) = i32(frame.sp + 0x160);
            if (call(f_0032EC68, 0x2CB214) != 0) {
                i32(0x4A8B20) = -1;
                v124 = i32(0x4A8B20);
            } else {
                call(f_00270C10, 0x2CB230, i32(frame.sp + 0x1AC), -999, -999, 3);
                v124 = i32(0x4A8B20);
            }
            if (v124 >= 0) {
                call(f_0032EC18, 0x2CB26C, 0);
            } else {
                call(f_0032EC18, 0x2CB250, 1);
                v124 = call(f_0012F4F0, 0x2CB25C, 6, i32(frame.sp + 0x190));
            }
            call(f_00331E48, 0x2CB27C, 0x41B1C0 /* "champion: idx = %d" */, v124);
            return ret(call(f_002C9A60, 0x2CB28C, i32(frame.sp + v124 * 4)));
        }
        int32_t v162 = call(f_00125558, 0x2CAF40, i);
        int32_t v167 = i32(v162 + 0x80);
        int32_t v172 = call_at(i32(i32(v167) + 0xC), 0x2CAF5C, v167, 0x41AFD8 /* "in_demo" */);
        int32_t v175 = i32(frame.sp + 0x190);
        if (v172 != 0) {
            int32_t v178 = i32(v162);
            i32(frame.sp + 0x190) = i32(frame.sp + 0x190) + 1;
            i32(frame.sp + v175 * 4) = v178;
        }
        ++i;
    }
}
DECOMP_PORT(002CAEA0, kDiffNoResult)

// DareLoad
static void decomp_002CB2C0(void) {
    Frame frame(0x140);
    int32_t v6 = u8(0x41AB58);
    i32(0x3D8128) = 1;
    i8(0x4A85F8) = v6;
    i8(0x4A89F8) = v6;
    i8(0x4A86F8) = v6;
    i8(0x4A87F8) = v6;
    i8(0x4A88F8) = v6;
    int32_t v17 = call(f_00134DD0, 0x2CB31C, 0x41B1D8 /* "champion.val" */);
    if (v17 != 0 && call_at(i32(i32(v17) + 0x10), 0x2CB340, v17, 0x41B1E8 /* "categories" */) != 0) {
        int32_t i = 0;
        int32_t v37 = call_at(i32(i32(v17) + 8), 0x2CB35C, v17, 0x41B1E8 /* "categories" */);
        for (;;) {
            int32_t v44 = i;
            ++i;
            if (call_at(i32(i32(v37) + 0x10), 0x2CB3D4, v37, v44, frame.sp + 0xC4, frame.sp + 0xC8) == 0) break;
            i32(frame.sp + 0xC0) = -1;
            int32_t v64 = call(f_003A70E0, 0x2CB388, i32(frame.sp + 0xC4), 0x41B1F8 /* "page%d" */, frame.sp + 0xC0);
            int32_t v67 = i32(frame.sp + 0xC0);
            if (v64 != 0) {
                call(f_003A778C, 0x2CB3A4, v67 * 0x100 + 0x4A85F8, i32(frame.sp + 0xC8));
                dares::page_count() = dares::page_count() + 1;
            }
        }
    }
    return ret(call(f_00134D60, 0x2CB3E8, v17));
}
DECOMP_PORT(002CB2C0, kDiffNoResult)

// MenuDoChampionMode
static void decomp_002CB410(void) {
    Frame frame(0x3D0);
    int32_t v128;
    int32_t v7;
    int32_t v266;
    int32_t v268;
    int32_t v144;
    int32_t v146;
    int32_t v147;
    int32_t v148;
    int32_t v149;
    int32_t v276;
    int32_t v158;
    int32_t v165;
    int32_t v166;
    int32_t v171;
    int32_t v173;
    int32_t v175;
    int32_t v178;
    int32_t v180;
    int32_t v181;
    int32_t v183;
    int32_t v61;
    int32_t v195;
    int32_t v197;
    int32_t v210;
    int32_t v214;
    int32_t v224;
    int32_t v248;
    int32_t v99;
    int32_t v100;
    int32_t v103;
    int32_t v104;
    int32_t v105;
    int32_t v106;
    int32_t v109;
    int32_t v111;
    int32_t v112;
    int32_t v114;
    int32_t v115;
    int32_t v116;
    int32_t v117;
    int32_t v118;
    int32_t v242;
    int32_t v245;
    int32_t v121;
    int32_t v122;
    int32_t v124;
    uint64_t v127;
    i32(frame.sp + 0x2FC) = frame.sp + 0xF0;
    v7 = dares::page_count();
    i32(frame.sp + 0x300) = frame.sp + 0x48;
    i32(frame.sp + 0x2DC) = frame.sp + 0x168;
    i32(frame.sp + 0x304) = frame.sp + 0x1A4;
    i32(frame.sp + 0x2E8) = frame.sp + 0x17C;
    i32(frame.sp + 0x2F0) = frame.sp + 0x190;
    i32(frame.sp + 0x310) = frame.sp + 0x70;
    i32(frame.sp + 0x308) = frame.sp + 0x1B8;
    i32(frame.sp + 0x314) = frame.sp + 0x1CC;
    i32(frame.sp + 0x2D8) = frame.sp + 0x208;
    i32(frame.sp + 0x31C) = frame.sp + 0x98;
    i32(frame.sp + 0x318) = frame.sp + 0x1E0;
    i32(frame.sp + 0x320) = frame.sp + 0x1F4;
    i32(frame.sp + 0x2E0) = frame.sp + 0xC0;
    i32(frame.sp + 0x2E4) = frame.sp + 0x21C;
    i32(frame.sp + 0x30C) = frame.sp + 0x270;
    i32(frame.sp + 0x2EC) = frame.sp + 0x230;
    i32(frame.sp + 0x2F8) = frame.sp + 0x244;
    i32(frame.sp + 0x2D4) = frame.sp + 0x2B0;
    i32(frame.sp + 0x2F4) = frame.sp + 0xE8;
    if (v7 <= 0) {
        i32(frame.sp) = -1;
    } else {
        i32(frame.sp) = 0;
    }
    if (1 >= v7) {
        i32(frame.sp + 4) = -1;
    } else {
        i32(frame.sp + 4) = 1;
    }
    if (2 >= v7) {
        i32(frame.sp + 8) = -1;
    } else {
        i32(frame.sp + 8) = 2;
    }
    if (3 >= v7) {
        i32(frame.sp + 0xC) = -1;
    } else {
        i32(frame.sp + 0xC) = 3;
    }
    if (4 >= v7) {
        i32(frame.sp + 0x10) = -1;
    } else {
        i32(frame.sp + 0x10) = 4;
    }
    if (5 >= v7) {
        i32(frame.sp + 0x14) = -1;
    } else {
        i32(frame.sp + 0x14) = 5;
    }
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x34) = 0x41B2C8;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x6C) = 0;
    i32(frame.sp + 0x58) = 0;
    i32(frame.sp + 0x5C) = 0x41B2C8;
    i32(frame.sp + 0x94) = 0;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x84) = 0x41B2C8;
    i32(frame.sp + 0xBC) = 0;
    i32(frame.sp + 0xA8) = 0;
    i32(frame.sp + 0xAC) = 0x41B2C8;
    i32(frame.sp + 0xD4) = 0x41B2C8;
    i32(frame.sp + 0xE4) = 0;
    i32(frame.sp + 0xD0) = 0;
    v61 = i32(frame.sp + 0x2FC);
    i32(v61 + 4) = 3;
    i32(v61 + 0xC) = 0x100;
    i32(v61 + 0x10) = 0;
    i32(v61 + 8) = 0x4A85F8;
    i32(frame.sp + 0x114) = 0;
    i32(frame.sp + 0x110) = i32(frame.sp);
    i32(frame.sp + 0x108) = 0;
    i32(frame.sp + 0x128) = 0;
    i32(frame.sp + 0x11C) = 5;
    i32(frame.sp + 0x124) = 0;
    i32(frame.sp + 0x13C) = 0;
    i32(frame.sp + 0x130) = 3;
    i32(frame.sp + 0x138) = 0x100;
    i32(frame.sp + 0x10C) = 0;
    i32(frame.sp + 0x120) = frame.sp + 0x20;
    i32(frame.sp + 0x14C) = i32(frame.sp + 4);
    i32(frame.sp + 0x150) = 0;
    i32(frame.sp + 0x144) = 0;
    i32(frame.sp + 0x134) = 0x4A86F8;
    i32(frame.sp + 0x164) = 0;
    i32(frame.sp + 0x148) = 0;
    i32(frame.sp + 0x158) = 5;
    i32(frame.sp + 0x160) = 0;
    i32(frame.sp + 0x154) = 0x41B248 /* "lights2" */;
    i32(frame.sp + 0x118) = 0x41B238 /* "lights1" */;
    i32(frame.sp + 0x140) = 0x41B240 /* "eve2" */;
    i32(frame.sp + 0x104) = 0x41B230 /* "eve1" */;
    v99 = i32(frame.sp + 0x2D4);
    i32(frame.sp + 0x2D0) = 0;
    i32(frame.sp + 0x15C) = i32(frame.sp + 0x300);
    v100 = i32(frame.sp + 0x2DC);
    i32(frame.sp + 0x12C) = 0x41B240 /* "eve2" */;
    i32(frame.sp + 0xF0) = 0x41B230 /* "eve1" */;
    i32(v100 + 4) = 3;
    i32(frame.sp + 0x168) = 0x41B250 /* "eve3" */;
    i32(v100 + 0x10) = 0;
    i32(v100 + 0xC) = 0x100;
    i32(v100 + 8) = 0x4A87F8;
    v103 = i32(frame.sp + 8);
    v104 = i32(frame.sp + 0x2E8);
    i32(v104 + 0x10) = 0;
    i32(v104 + 4) = 0;
    i32(v104 + 0xC) = v103;
    v105 = i32(frame.sp + 0x2F0);
    i32(v105 + 0x10) = 0;
    i32(v105 + 4) = 5;
    i32(v105 + 0xC) = 0;
    v106 = i32(frame.sp + 0x304);
    i32(v104 + 8) = 0;
    i32(v106 + 0x10) = 0;
    i32(v106 + 4) = 3;
    i32(v106 + 0xC) = 0x100;
    i32(v105 + 8) = i32(frame.sp + 0x310);
    v109 = i32(frame.sp + 0xC);
    i32(v106 + 8) = 0x4A88F8;
    v111 = i32(frame.sp + 0x308);
    i32(v111 + 0xC) = v109;
    i32(v111 + 0x10) = 0;
    i32(v111 + 4) = 0;
    i32(v111 + 8) = 0;
    v112 = i32(frame.sp + 0x314);
    i32(v112 + 8) = i32(frame.sp + 0x31C);
    i32(v112 + 0x10) = 0;
    i32(v112 + 4) = 5;
    i32(v112 + 0xC) = 0;
    i32(frame.sp + 0x17C) = 0x41B250 /* "eve3" */;
    v114 = i32(frame.sp + 0x318);
    i32(frame.sp + 0x190) = 0x41B258 /* "lights3" */;
    i32(frame.sp + 0x1B8) = 0x41B260 /* "eve4" */;
    i32(frame.sp + 0x1CC) = 0x41B268 /* "lights4" */;
    i32(v114 + 4) = 3;
    i32(v114 + 8) = 0x4A89F8;
    i32(frame.sp + 0x1A4) = 0x41B260 /* "eve4" */;
    i32(frame.sp + 0x1E0) = 0x41B270 /* "eve5" */;
    i32(v114 + 0xC) = 0x100;
    i32(v114 + 0x10) = 0;
    v115 = i32(frame.sp + 0x320);
    i32(v115 + 8) = 0;
    v116 = i32(frame.sp + 0x10);
    i32(v115 + 0x10) = 0;
    i32(v115 + 4) = 0;
    i32(v115 + 0xC) = v116;
    v117 = i32(frame.sp + 0x2D8);
    i32(v117 + 4) = 5;
    i32(v117 + 0x10) = 0;
    v118 = i32(frame.sp + 0x2E0);
    i32(v117 + 0xC) = 0;
    i32(v117 + 8) = v118;
    v121 = i32(frame.sp + 0x2E4);
    i32(v121 + 0x10) = 0;
    i32(v121 + 4) = 8;
    i32(v121 + 0xC) = 0;
    i32(v121 + 8) = 0x2CBF50;
    v122 = i32(frame.sp + 0x2EC);
    i32(v122 + 0x10) = 0x1B;
    i32(v122 + 4) = 6;
    i32(v122 + 0xC) = -1;
    i32(v122 + 8) = 0;
    i32(frame.sp + 0x1F4) = 0x41B270 /* "eve5" */;
    v124 = i32(frame.sp + 0x2F8);
    i32(frame.sp + 0x208) = 0x41B278 /* "lights5" */;
    i32(v124 + 4) = 8;
    i32(frame.sp + 0x244) = 0x41AB58;
    i32(v124 + 8) = 0x29FB78;
    i32(v124 + 0xC) = 2;
    i32(v124 + 0x10) = 0;
    i32(frame.sp + 0x21C) = 0x41AB58;
    i32(frame.sp + 0x230) = 0x41AB58;
    v127 = u64(0x4A85E0);
    v128 = i32(0x4A85E8);
    u64(frame.sp + 0x258) = u64(0x4A85D8);
    u64(frame.sp + 0x260) = v127;
    i32(frame.sp + 0x268) = v128;
    call(f_003A5FD0, 0x2CB878, v99, 0, 0x14);
    i32(frame.sp + 0x2B4) = i32(frame.sp + 0x2FC);
    i32(frame.sp + 0x2B0) = 0x41B280 /* "chalcat.lyt" */;
    u64(frame.sp + 0x290) = u64(frame.sp + 0x2B0);
    u64(frame.sp + 0x298) = u64(frame.sp + 0x2B8);
    i32(frame.sp + 0x2A0) = i32(frame.sp + 0x2C0);
    u64(frame.sp + 0x270) = u64(frame.sp + 0x290);
    u64(frame.sp + 0x278) = u64(frame.sp + 0x298);
    i32(frame.sp + 0x280) = i32(frame.sp + 0x2A0);
    for (;;) {
        v144 = 0;
        if (dares::page_count() > 0) {
            for (;;) {
                v146 = 0;
                v147 = 0;
                dares::page() = v144;
                v148 = 0;
                v149 = v144 + 1;
                for (;;) {
                    if (v148 >= call(f_00125590, 0x2CB964)) {
                        if (((dares::beaten_pages() >> (v144 & 0x1F)) & 1) == 0) {
                            v158 = v146;
                            if (v146 > 0) {
                                v165 = (0 - v146) & 3;
                                v166 = u8(dares::page() + 0x4A8AFA);
                                if (v165 != 0) {
                                    if (v165 < 3) {
                                        v171 = v166 >> (v146 & 0x1F);
                                        if (v165 < 2) {
                                            v158 = v146 - 1;
                                            v147 += v171 & 1;
                                        }
                                        v173 = v166 >> (v158 & 0x1F);
                                        --v158;
                                        v147 += v173 & 1;
                                    }
                                    v175 = v166 >> (v158 & 0x1F);
                                    --v158;
                                    v147 += v175 & 1;
                                    if (v158 <= 0) goto L2CBA44;
                                }
                                for (;;) {
                                    v178 = v158 - 1;
                                    v180 = v158 - 2;
                                    v181 = v147 + ((v166 >> (v158 & 0x1F)) & 1);
                                    v183 = v158 - 3;
                                    v158 -= 4;
                                    v147 = v181 + ((v166 >> (v178 & 0x1F)) & 1) + ((v166 >> (v180 & 0x1F)) & 1) + ((v166 >> (v183 & 0x1F)) & 1);
                                    if (v158 <= 0) break;
                                }
                            }
                        } else {
                            v147 = v146;
                        }
L2CBA44:
                        v195 = v144 * 0x28;
                        v144 = v149;
                        v197 = v195 + frame.sp;
                        call_at(i32(i32(v197 + 0x34) + 0x5C), 0x2CBA6C, frame.sp + v195 + 0x20, v147, v146, v197);
                        dares::page() = -1;
                        if (v144 < dares::page_count()) break;
                        goto L2CBA84;
                    }
                    v210 = call(f_00125558, 0x2CB910, v148);
                    v214 = i32(v210 + 0x80);
                    if (call_at(i32(i32(v214) + 0xC), 0x2CB930, v214, 0x41AFE0 /* "champion_page" */) == 0) {
                        ++v148;
                    } else {
                        v224 = i32(v210 + 0x80);
                        v146 = call_at(i32(i32(v224) + 0x1C), 0x2CB94C, v224, 0x41AFE0 /* "champion_page" */) == v144 ? v146 + 1 : v146;
                        ++v148;
                    }
                }
            }
        }
L2CBA84:
        call(f_002A0AF0, 0x2CBA8C);
        v242 = call(f_00270C10, 0x2CBAA0, i32(frame.sp + 0x30C), -999, -999, 3);
        v245 = v242;
        if (v245 != -1) {
            if (v245 >= 0) {
                v248 = dares::page_count();
                if (v245 < v248) {
                    dares::page() = v245;
                    i32(0x3D812C) = modulo(v245 + 1, v248);
                    v242 = call(f_002CA068, 0x2CBAE8);
                    dares::page() = -1;
                    i32(0x3D812C) = -1;
                    goto L2CBB08;
                }
            }
            v242 = call(f_00331DF0, 0x2CBB08, 0x41B290 /* "MenuDoChampionMode: button %d has no corresponding page" */, v245);
        } else {
            i32(frame.sp + 0x2D0) = 1;
        }
L2CBB08:
        if (i32(frame.sp + 0x2D0) != 0) {
            v266 = i32(frame.sp + 0x2F4);
            if (frame.sp + 0x20 != v266) {
                v268 = v266 - 0x28;
                for (;;) {
                    v242 = call_at(i32(i32(v268 + 0x14) + 8), 0x2CBB3C, v268, 0);
                    v276 = frame.sp + 0x20 != v268;
                    v268 -= 0x28;
                    if (v276 == 0) break;
                }
            }
            return ret(v242);
        }
    }
}
DECOMP_PORT(002CB410, kDiffNoResult)

// DareDefaults
static void decomp_002CBB78(void) {
    i8(0x4A8AF8) = 0;
    i8(0x4A8AF9) = 1;
    i8(0x4A8AFA) = 1;
    i8(0x4A8AFC) = 1;
    i8(0x4A8AFB) = 1;
    i8(0x4A8AFD) = 1;
    i8(0x4A8AFE) = 1;
    return tail(f_00338398, 0x43686D70, 1, 0x4A8AF8, 7, 0x2CC158);
}
DECOMP_PORT(002CBB78, kDiffNoResult)

// MenuChampionStaticInit
static void decomp_002CBBC8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2CBBDC, 0x4A85F0);
    i32(0x4A85DC) = 0x7B;
    i32(0x4A85D0) = 0x7F000000;
    i32(0x4A85D8) = 0;
    i32(0x4A85E8) = 0;
    i32(0x4A85E0) = 0;
    i32(0x4A85E4) = 0;
    return ret(0x4A85D8);
}
DECOMP_PORT(002CBBC8, 0)

// DareUnlockAll
static void decomp_002CBC18(void) {
    i8(0x4A8AF8) = 0xFF;
    i8(0x4A8AF9) = 0xFF;
    i8(0x4A8AFA) = 0xFF;
    i8(0x4A8AFE) = 0xFF;
    i8(0x4A8AFB) = 0xFF;
    i8(0x4A8AFC) = 0xFF;
    i8(0x4A8AFD) = 0xFF;
    return ret(0x4A8AF8);
}
DECOMP_PORT(002CBC18, 0)

// DareNothing
static void decomp_002CBC48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CBC48, kDiffNoResult)

// DareChooserInDemo
static void decomp_002CBC50(void) {
    Frame frame(0x40);
    i32(0x3D812C) = 1;
    i32(0x3D8144) = 1;
    dares::page() = 0;
    call(f_002CAEA0, 0x2CBC88);
    i32(0x3D8144) = 0;
    dares::page() = -1;
    i32(0x3D812C) = -1;
    return ret(-1);
}
DECOMP_PORT(002CBC50, kDiffNoResult)

// DareEnd
static void decomp_002CBCB0(void) {
    i32(0x3D8128) = 0;
    dares::page_count() = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002CBCB0, kDiffNoResult)

// DareIsLoaded
static void decomp_002CBCC8(void) {
    return ret(i32(0x3D8128));
}
DECOMP_PORT(002CBCC8, 0)

// DareIdleCheck
static void decomp_002CBCD8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v23;
    int32_t v7 = call(f_00337718, 0x2CBCF0);
    int32_t v11 = i32(0x4A8B24);
    if (call(f_0032EC48, 0x2CBD00) >= v7 - v11) {
        v23 = 0;
    } else {
        i32(self) = -1;
        call(f_0032EC18, 0x2CBD18, 1);
        v23 = 1;
    }
    return ret(v23);
}
DECOMP_PORT(002CBCD8, 0)

// TextToUpper
static void decomp_002CBD38(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = i8(self);
    int32_t i = 0;
    if (v8 != 0) {
        int32_t v10 = self;
        int32_t v11 = i8(v10);
        for (;;) {
            ++i;
            i8(v10) = call(f_003A9130, 0x2CBD70, v11);
            v8 = self + i;
            v10 = v8;
            if (i8(v10) == 0) break;
            v11 = i8(v10);
        }
    }
    return ret(v8);
}
DECOMP_PORT(002CBD38, 0)

// ChampionStarsPageDraw
static void decomp_002CBDA0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t i = 0;
    call(f_002979A8, 0x2CBDE0, frame.sp, frame.sp + 4, page::left(self), page::top(self));
    int32_t v20 = i32(self + 0x1C);
    Num r21 = f32(self + 8);
    Num r31 = call_f(f_0029DD80, 0x2CBE0C, i32(self + 0x20), 2);
    int32_t v34 = page::height(self);
    int32_t v36 = i32(self + 0x20);
    f32(frame.sp) = f32(frame.sp) - r31 * 0.5f;
    Num r44 = call_f(f_0029DC50, 0x2CBE2C, v36, 2) * 0.5f;
    int32_t v45 = i32(self + 0x1C);
    f32(frame.sp + 4) = f32(frame.sp + 4) - to_float(v34) * 0.5f + r44;
    if (v45 > 0) {
        r44 = f32(frame.sp);
        for (;;) {
            Num r52 = r44 + to_float(bits_of(r21)) / to_float(v20 + 1);
            int32_t v53 = i32(self + 0x20);
            int32_t v54 = i < i32(self + 0x18);
            f32(frame.sp) = r52;
            call(f_0029CA40, 0x2CBE8C, v53, v54 != 0 ? 3 : 2, r52, Num(f32(frame.sp + 4)), Num(0.0f));
            ++i;
            v45 = i < i32(self + 0x1C);
            r44 = f32(frame.sp);
            if (v45 == 0) break;
        }
    }
    return ret_f(r44, v45);
}
DECOMP_PORT(002CBDA0, kDiffFloatRet)

// ChampionStarsPageClose
static void decomp_002CBEC0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_0029C968, 0x2CBED8, i32(self + 0x20));
    i32(self + 0x20) = 0;
    return ret(v7);
}
DECOMP_PORT(002CBEC0, 0)

// ChampionStarsPageOpen
static void decomp_002CBEF0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = call(f_0029C778, 0x2CBF0C, 0x41AF50 /* "chalplate.art" */);
    i32(self + 0x20) = v8;
    return ret(v8);
}
DECOMP_PORT(002CBEF0, 0)

// ChampionStarsPageSet
static void decomp_002CBF20(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + 0x18) = b;
    i32(self + 0x24) = 1;
    i32(self + 0x1C) = c;
    return ret(1);
}
DECOMP_PORT(002CBF20, 0)

// ChampionStarsPageDestroy
static void decomp_002CBF38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x41B2C8;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002CBF38, 0)

// DareMarkEves
static void decomp_002CBF50(void) {
    Frame frame(0x60);
    int32_t v5;
    int32_t v35;
    int32_t v38;
    int32_t v40;
    int32_t v41;
    int32_t v43;
    int32_t v45;
    int32_t v64;
    int32_t v65;
    int32_t v67;
    int32_t v71;
    v5 = 0;
    for (;;) {
        if (v5 >= call(f_00125590, 0x2CBFBC) || v5 >= 5) {
            v35 = call(f_00125590, 0x2CBFD8);
            v38 = 5;
            if (v35 < 5) {
                v40 = (v38 - v35) & 3;
                v41 = v35 + 0x14;
                if (v40 == 0) {
L2CC058:
                    for (;;) {
                        v65 = v35 + 0x15;
                        v67 = v35 + 0x16;
                        call(f_00271500, 0x2CC068, v41);
                        v71 = v35 + 0x17;
                        v35 += 4;
                        call(f_00271420, 0x2CC078, v41);
                        call(f_00271500, 0x2CC080, v65);
                        call(f_00271420, 0x2CC088, v65);
                        call(f_00271500, 0x2CC090, v67);
                        call(f_00271420, 0x2CC098, v67);
                        call(f_00271500, 0x2CC0A0, v71);
                        v64 = v71;
                        break;
                    }
                } else {
                    v43 = v41;
                    if (v40 >= 2) {
                        if (v40 >= 3) {
                            v45 = v35 + 0x14;
                            ++v35;
                            call(f_00271500, 0x2CC020, v45);
                            call(f_00271420, 0x2CC028, v45);
                            v41 = v35 + 0x14;
                            v43 = v41;
                        }
                        ++v35;
                        call(f_00271500, 0x2CC038, v43);
                        call(f_00271420, 0x2CC040, v41);
                        v41 = v35 + 0x14;
                        v43 = v41;
                    }
                    ++v35;
                    call(f_00271500, 0x2CC050, v43);
                    v64 = v41;
                }
                call(f_00271420, 0x2CC0AC, v64);
                v38 = v35 < 5;
                v41 = v35 + 0x14;
                if (v38 != 0) goto L2CC058;
            }
            return ret(v38);
        }
        if (((dares::open_pages() >> (v5 & 0x1F)) & 1) != 0) {
            call(f_00271420, 0x2CBFB0, v5 + 0x19);
            ++v5;
        } else {
            call(f_00271500, 0x2CBF98, v5 + 0x14);
            call(f_00271490, 0x2CBFA0, v5 + 0x19);
            ++v5;
        }
    }
}
DECOMP_PORT(002CBF50, 0)

// DareAccept
static void decomp_002CC0D8(void) {
    Frame frame(0x10);
    int32_t v6;
    if (i32(0x3D8144) != 1) {
        call(f_002A0B00, 0x2CC100);
        v6 = 1;
        i32(i32(0x3D813C) + 0x18) = 0;
    } else {
        v6 = 0;
    }
    return ret(v6);
}
DECOMP_PORT(002CC0D8, 0)

// DareBack
static void decomp_002CC120(void) {
    Frame frame(0x10);
    call(f_002A0B38, 0x2CC130);
    call(f_002A0B20, 0x2CC138);
    i32(i32(0x3D813C) + 0x18) = 1;
    return ret(1);
}
DECOMP_PORT(002CC120, 0)

// DareNothing2
static void decomp_002CC158(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC158, 0)

// DareCarDraw
static void decomp_002CC160(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v39;
    call(f_002979A8, 0x2CC18C, frame.sp, frame.sp + 4, i32(self), i32(self + 4));
    int32_t v16 = i32(self + 0x2C);
    if (v16 == 0) {
        v39 = i32(self + 0x30);
    } else {
        call(f_002A8018, 0x2CC1A4);
        v39 = i32(i32(v16 + 0x1C) * 0x6F4 + menu_state::cars() + (i32(v16 + 0x24) * 8 + i32(v16 + 0x20) * 0x58) + 0x14);
    }
    return ret(call(f_0029D728, 0x2CC20C, menu_state::car_picture(), v39, to_int(f32(frame.sp)), to_int(f32(frame.sp + 4)), i32(self + 8), i32(self + 0xC)));
}
DECOMP_PORT(002CC160, 0)

// CarPicturePageDestroy3
static void decomp_002CC228(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x4155C0;
    i32(self + 0x2C) = 0;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002CC228, 0)

// DareCarPictureRelease
static void decomp_002CC240(void) {
    int32_t v1 = menu_state::car_picture_users();
    menu_state::car_picture_users() = v1 - 1;
    if (v1 != 1) return ret(v1 - 1);
    return tail(f_002A8C28);
}
DECOMP_PORT(002CC240, 0)

// DareCarPictureUse
static void decomp_002CC268(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v5 = menu_state::car_picture_users();
    if (v5 == 0) {
        call(f_002A8C58, 0x2CC290, self + 0x18);
        v5 = menu_state::car_picture_users();
    }
    int32_t v15 = menu_state::car_picture();
    menu_state::car_picture_users() = v5 + 1;
    if (i32(v15 + 8) == 0) {
        v18 = -1;
    } else {
        v18 = i32(i32(v15) + 4);
    }
    i32(self + 0x30) = v18;
    return ret(v18);
}
DECOMP_PORT(002CC268, 0)

// MenuChampionUnusedNothing1
static void decomp_002CC2D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC2D0, 0)

// DareCarArrows
static void decomp_002CC2D8(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x18);
    if (v11 != 0) {
        v11 = call(f_00294D40, 0x2CC310);
        int32_t v15 = v11;
        if (v15 != 0) {
            Num r17 = f32(v15 + 0x30);
            if (!(0.999f <= r17)) {
                int32_t v29 = i32(self);
                int32_t v31 = i32(self + 4);
                f32(frame.sp + 0x90) = 0.0f;
                f32(frame.sp + 0x94) = 0.0f;
                int32_t v37 = to_int(max(0.0f, min((1.0f - r17) * 255.0f, 255.0f))) << 0x18;
                call(f_002979A8, 0x2CC38C, frame.sp + 0x90, frame.sp + 0x94, v29, v31);
                Num r49 = f32(frame.sp + 0x94) - to_float(i32(self + 0xC));
                Num r50 = f32(frame.sp + 0x90) + to_float(i32(self + 8));
                call(f_0034F928, 0x2CC3B8, -1, v15);
                call(f_00297298, 0x2CC3D8, frame.sp, v37, Num(f32(frame.sp + 0x90)), r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2CC3F8, frame.sp + 0x20, v37, r50, r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2CC418, frame.sp + 0x40, v37, Num(f32(frame.sp + 0x90)), Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2CC438, frame.sp + 0x60, v37, r50, Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                int32_t v100 = i32(0x41AB68);
                u64(frame.sp + 0x80) = u64(0x41AB60);
                i32(frame.sp + 0x88) = v100;
                call(f_0034DB70, 0x2CC474, frame.sp, kKeep, frame.sp + 0x80, 6);
                v11 = call(f_0034F888, 0x2CC47C);
            }
        }
    }
    return ret(v11);
}
DECOMP_PORT(002CC2D8, 0)

// FaderDestroy6
static void decomp_002CC4A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x414148;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002CC4A0, 0)

// MenuChampionUnusedZero1
static void decomp_002CC4B8(void) {
    return ret(0);
}
DECOMP_PORT(002CC4B8, 0)

// MenuChampionUnusedZero2
static void decomp_002CC4C0(void) {
    return ret(0);
}
DECOMP_PORT(002CC4C0, 0)

// MenuChampionUnusedZero3
static void decomp_002CC4C8(void) {
    return ret(0);
}
DECOMP_PORT(002CC4C8, 0)

// MenuChampionUnusedNothing2
static void decomp_002CC4D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC4D0, 0)

// MenuChampionUnusedNothing3
static void decomp_002CC4D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC4D8, 0)

// MenuChampionUnusedNothing4
static void decomp_002CC4E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC4E0, 0)

// MenuChampionUnusedNothing5
static void decomp_002CC4E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC4E8, 0)

// MenuChampionUnusedNothing6
static void decomp_002CC4F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC4F0, 0)

// MenuChampionUnusedNothing7
static void decomp_002CC4F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC4F8, 0)

// MenuChampionUnusedNothing8
static void decomp_002CC500(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC500, 0)

// MenuChampionUnusedNothing9
static void decomp_002CC508(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC508, 0)

// MenuChampionUnusedNothing10
static void decomp_002CC510(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC510, 0)

// MenuChampionUnusedNothing11
static void decomp_002CC518(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC518, 0)

// MenuChampionUnusedNothing12
static void decomp_002CC520(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC520, 0)

// MenuChampionUnusedNothing13
static void decomp_002CC528(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC528, 0)

// MenuChampionUnusedRedraw1
static void decomp_002CC530(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002CC530, 0)

// MenuChampionUnusedNothing14
static void decomp_002CC538(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC538, 0)

// MenuChampionUnusedNothing15
static void decomp_002CC540(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC540, 0)

// MenuChampionUnusedNothing16
static void decomp_002CC548(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC548, 0)

// PageDestroy20
static void decomp_002CC550(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002CC550, 0)

// DareCarTextureFree
static void decomp_002CC578(void) {
    Frame frame(0x10);
    int32_t v0 = 0x3D0000;
    int32_t v3 = menu_state::car_picture();
    if (v3 != 0) v0 = call_at(i32(i32(v3 + 0x14) + 8), 0x2CC59C, v3, 3);
    return ret(v0);
}
DECOMP_PORT(002CC578, 0)
