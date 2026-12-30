// Choice of cars and names for several players.
// Files: rollcall.lyt, mitem_cover.art, biglock.art, %snull.tex, %s%d.tex, c-rset.img, e.img, invisible.img, RaceSet.lyt, RaceSetC.lyt,
// opcarset.lyt.
// Names it looks up (settings, widgets, parts): pss, player_1, rollcall, #name_1, #ready_1, #class_1, #is_demo_2, player_3, #name_3, #car_image_3,
// #car_lock_3, #x_door_3, #is_demo_3, player_4, #ready_4, #class_4, #chassis_4, #car_image_4, #car_lock_4, #is_demo_4, accept_control, #is_demo_1,
// player_2, #chassis_1, #car_image_1, #car_lock_1, #x_door_1, #car_image_2, #car_lock_2, #x_door_2, #name_2, #ready_2, #class_2, #chassis_2,
// #ready_3, #class_3, #chassis_3, #name_4, #x_door_4, Knucklehead, uicar_, UNSET, Off, Normal, Best, Manual, Auto, Points, back, race_length,
// mandatory_pit, laps, ai_strength, custom_strength, opt_terrain, ghost_type, flags, wear_factor, damage_mode, season_type and 15 more.
// Memory it takes, bytes: "DynoTex" 24.
// State: 0x3D74D0, 0x3D7BA8, 0x3D74EC, 0x3D74C8, 0x3D74F0, 0x3D74E4, 0x3D7B38, 0x3D74C4, 0x3D7B5C, 0x3D7B80.
// Called by: town_places, career_counters, menu_race, menu_eves, menu_main.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#include "layout/page.h"

extern "C" {
void f_001091D8(void), f_00109D58(void), f_0010A2F8(void), f_0010A358(void), f_0010A520(void), f_0010A860(void), f_0010AAC0(void);
void f_0010B0D8(void), f_0010B3D0(void), f_0010B468(void), f_0010B510(void), f_001111E8(void), f_00119290(void), f_001193B0(void);
void f_00119410(void), f_00119428(void), f_0011C278(void), f_00128AF0(void), f_0012A550(void), f_0012A608(void), f_0012C5D8(void);
void f_0012C828(void), f_0012C898(void), f_0012CD10(void), f_0012DC30(void), f_0012DC38(void), f_0012E870(void), f_001378A8(void);
void f_0013D2B8(void), f_0013D3C8(void), f_0013D448(void), f_0013D460(void), f_0013D480(void), f_0013D4B0(void), f_00270C10(void);
void f_00271420(void), f_00271490(void), f_002715E0(void), f_002718F8(void), f_00271930(void), f_00273790(void), f_00273890(void);
void f_00273988(void), f_00273D80(void), f_002792E8(void), f_00279648(void), f_0028D570(void), f_0028D6E8(void), f_002934F0(void);
void f_002979A8(void), f_0029C778(void), f_0029C968(void), f_0029CA40(void), f_0029CB50(void), f_0029D728(void), f_0029DA78(void);
void f_0029DB50(void), f_0029DB98(void), f_0029DC50(void), f_0029DD80(void), f_002A0B00(void), f_002A0B10(void), f_002A0B38(void);
void f_002A7A38(void), f_002A7AE8(void), f_002A7B10(void), f_002A7E38(void), f_002A8018(void), f_002A80F8(void), f_002A8168(void);
void f_002A81D8(void), f_002A8240(void), f_002A82A0(void), f_002A8300(void), f_002A8360(void), f_002A8508(void), f_002A8518(void);
void f_002A8800(void), f_002A8C28(void), f_002A8C58(void), f_002A8EF0(void), f_002A8EF8(void), f_002A8F28(void), f_002A8F40(void);
void f_002A8F60(void), f_002AB9F8(void), f_002B5E58(void), f_002B6268(void), f_002B76D8(void), f_002B76F0(void), f_002B8268(void);
void f_002B8E70(void), f_002B8F20(void), f_002B9438(void), f_002B94C8(void), f_002B94D0(void), f_002B9520(void), f_002B9568(void);
void f_002B9580(void), f_002B95D8(void), f_002B95F8(void), f_002B96C8(void), f_002B96E0(void), f_002B9980(void), f_002BA0E8(void);
void f_002BA1C0(void), f_002BA388(void), f_002BA498(void), f_002BA518(void), f_002BA580(void), f_002BA830(void), f_002BAA78(void);
void f_002BAAB0(void), f_002BAAF8(void), f_002BBD08(void), f_002BBD38(void), f_002BBD58(void), f_002BBD90(void), f_002BBD98(void);
void f_002BBDC0(void), f_002BBF90(void), f_002BD470(void), f_002BD908(void), f_002BF960(void), f_002CE1A0(void), f_002DA8C8(void);
void f_002DA8D0(void), f_002E03D0(void), f_002E6508(void), f_002E66B8(void), f_002E66D8(void), f_002E66F8(void), f_002E6708(void);
void f_00331DF0(void), f_00331E48(void), f_00335110(void), f_00335518(void), f_003356D0(void), f_0033C2C8(void), f_0034DFE0(void);
void f_0034F710(void), f_0034F760(void), f_003A5ECC(void), f_003A5FD0(void), f_003A6130(void), f_003A7068(void), f_003A72D8(void);
void f_003A7648(void), f_003A778C(void), f_003A7AB8(void), f_003A7C70(void);
}

using namespace decomp_lang;

// AttractMoviePlayAgain
static void decomp_002B7690(void) {
    Frame frame(0x50);
    call(f_003A7068, 0x2B76B0, frame.sp, 0x4177B8 /* "attract.%s" */, 0x4177A0 /* "pss" */);
    call(f_002DA8C8, 0x2B76B8);
    call(f_002DA8D0, 0x2B76C0, frame.sp);
    return ret(call(f_002DA8C8, 0x2B76C8));
}
DECOMP_PORT(002B7690, 0)

// PlayerPicksClear
static void decomp_002B76D8(void) {
    return tail(f_003A5FD0, 0x3D7B18, 0, 0x94);
}
DECOMP_PORT(002B76D8, kDiffNoResult)

// PlayerPicksSort
static void decomp_002B76F0(void) {
    return tail(f_003A6130, 0x3D7B18, 4, 0x24, 0x2B9910);
}
DECOMP_PORT(002B76F0, kDiffNoResult)

// PlayersMenuLoop
static void decomp_002B7710(void) {
    Frame frame(0xF10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp + 0xD20) = self;
    i32(frame.sp + 0xD24) = b;
    call(f_002E6508, 0x2B7748);
    call(f_0012C5D8, 0x2B7750);
    if (i32(0x3D7B0C) != 0) {
        i32(0x3D7B0C) = 0;
        call(f_003A5FD0, 0x2B7774, 0x3D7B18, 0, 0x94);
    }
    i32(frame.sp + 0x14) = 0x418330;
    i32(frame.sp + 0xD98) = frame.sp + 0x930;
    i32(frame.sp + 0xD38) = frame.sp + 0x970;
    i32(frame.sp + 0xE04) = frame.sp + 0x1B4;
    i32(frame.sp + 0xD84) = frame.sp + 0x15C;
    i32(frame.sp + 0xD74) = frame.sp + 0x4C;
    i32(frame.sp + 0xE60) = frame.sp + 0x114;
    i32(frame.sp + 0xD50) = frame.sp + 0x138;
    i32(frame.sp + 0xDC0) = frame.sp + 0x180;
    i32(frame.sp + 0xD3C) = frame.sp + 0x234;
    i32(frame.sp + 0xE18) = frame.sp + 0xA10;
    i32(frame.sp + 0xE54) = frame.sp + 0x210;
    i32(frame.sp + 0xE2C) = frame.sp + 0xA24;
    i32(frame.sp + 0xD68) = frame.sp + 0x254;
    i32(frame.sp + 0xE3C) = frame.sp + 0xA38;
    i32(frame.sp + 0xD9C) = frame.sp + 0x270;
    i32(frame.sp + 0xE4C) = frame.sp + 0xA4C;
    i32(frame.sp + 0xE1C) = frame.sp + 0x3E0;
    i32(frame.sp + 0xE5C) = frame.sp + 0xA60;
    i32(frame.sp + 0xDB0) = frame.sp + 0x388;
    i32(frame.sp + 0xD34) = frame.sp + 0xA74;
    i32(frame.sp + 0xDA8) = frame.sp + 0x278;
    i32(frame.sp + 0xD4C) = frame.sp + 0xA88;
    i32(frame.sp + 0xD44) = frame.sp + 0x340;
    i32(frame.sp + 0xD6C) = frame.sp + 0xA9C;
    i32(frame.sp + 0xD70) = frame.sp + 0x364;
    i32(frame.sp + 0xD88) = frame.sp + 0xAB0;
    i32(frame.sp + 0xDE4) = frame.sp + 0x3AC;
    i32(frame.sp + 0xDAC) = frame.sp + 0xAC4;
    i32(frame.sp + 0xD5C) = frame.sp + 0x460;
    i32(frame.sp + 0xDD0) = frame.sp + 0xAD8;
    i32(frame.sp + 0xD30) = frame.sp + 0x43C;
    i32(frame.sp + 0xDE8) = frame.sp + 0xAEC;
    i32(frame.sp + 0xD94) = frame.sp + 0x480;
    i32(frame.sp + 0xE00) = frame.sp + 0xB00;
    i32(frame.sp + 0xDC4) = frame.sp + 0x49C;
    i32(frame.sp + 0xE14) = frame.sp + 0xB14;
    i32(frame.sp + 0xE34) = frame.sp + 0x60C;
    i32(frame.sp + 0xE28) = frame.sp + 0xB28;
    i32(frame.sp + 0xDD8) = frame.sp + 0x5B4;
    i32(frame.sp + 0xE38) = frame.sp + 0xB3C;
    i32(frame.sp + 0xDD4) = frame.sp + 0x4A4;
    i32(frame.sp + 0xE44) = frame.sp + 0xB50;
    i32(frame.sp + 0xD64) = frame.sp + 0x56C;
    i32(frame.sp + 0xE58) = frame.sp + 0xB64;
    i32(frame.sp + 0xDA0) = frame.sp + 0x590;
    i32(frame.sp + 0xD2C) = frame.sp + 0xB78;
    i32(frame.sp + 0xE08) = frame.sp + 0x5D8;
    i32(frame.sp + 0xD48) = frame.sp + 0xB8C;
    i32(frame.sp + 0xD8C) = frame.sp + 0x68C;
    i32(frame.sp + 0xD60) = frame.sp + 0xBA0;
    i32(frame.sp + 0xD54) = frame.sp + 0x668;
    i32(frame.sp + 0xD80) = frame.sp + 0xBB4;
    i32(frame.sp + 0xDBC) = frame.sp + 0x6AC;
    i32(frame.sp + 0xDA4) = frame.sp + 0xBC8;
    i32(frame.sp + 0xDEC) = frame.sp + 0x6C8;
    i32(frame.sp + 0xDC8) = frame.sp + 0xBDC;
    i32(frame.sp + 0xE48) = frame.sp + 0x838;
    i32(frame.sp + 0xDDC) = frame.sp + 0xBF0;
    i32(frame.sp + 0xDF8) = frame.sp + 0x7E0;
    i32(frame.sp + 0xDFC) = frame.sp + 0xC04;
    i32(frame.sp + 0xDF4) = frame.sp + 0x6D0;
    i32(frame.sp + 0xE10) = frame.sp + 0xC18;
    i32(frame.sp + 0xD90) = frame.sp + 0x798;
    i32(frame.sp + 0xE24) = frame.sp + 0xC2C;
    i32(frame.sp + 0xDCC) = frame.sp + 0x7BC;
    i32(frame.sp + 0xE30) = frame.sp + 0xC40;
    i32(frame.sp + 0xE20) = frame.sp + 0x804;
    i32(frame.sp + 0xE40) = frame.sp + 0xC54;
    i32(frame.sp + 0xDB4) = frame.sp + 0x8B8;
    i32(frame.sp + 0xE50) = frame.sp + 0xC68;
    i32(frame.sp + 0xD78) = frame.sp + 0x894;
    i32(frame.sp + 0xD28) = frame.sp + 0xC7C;
    i32(frame.sp + 0xDE0) = frame.sp + 0x8D8;
    i32(frame.sp + 0xD40) = frame.sp + 0xC90;
    i32(frame.sp + 0xE0C) = frame.sp + 0x8F4;
    i32(frame.sp + 0xD58) = frame.sp + 0xCA4;
    i32(frame.sp + 0xD7C) = frame.sp + 0xCB8;
    i32(frame.sp + 0xDF0) = frame.sp + 0xD00;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0xDB8) = frame.sp + 0xCE0;
    call(f_002B8F20, 0x2B7A28, frame.sp + 0x48);
    call(f_002B8F20, 0x2B7A30, frame.sp + 0x274);
    call(f_002B8F20, 0x2B7A38, frame.sp + 0x4A0);
    call(f_002B8F20, 0x2B7A40, frame.sp + 0x6CC);
    i32(frame.sp + 0x908) = 0;
    i32(frame.sp + 0x90C) = 0x4183F0;
    call(f_002BA1C0, 0x2B7A60, i32(frame.sp + 0xD98), Num(0.2f));
    int32_t v143 = i32(frame.sp + 0xD38);
    i32(v143 + 4) = 5;
    i32(v143 + 0xC) = 0;
    i32(v143 + 0x10) = 0;
    i32(frame.sp + 0x994) = 0;
    i32(i32(frame.sp + 0xD38) + 8) = frame.sp;
    i32(frame.sp + 0x988) = 5;
    i32(frame.sp + 0x990) = 0;
    i32(frame.sp + 0x9A8) = 0;
    i32(frame.sp + 0x98C) = i32(frame.sp + 0xE04);
    i32(frame.sp + 0x99C) = 5;
    i32(frame.sp + 0x9A4) = 0;
    i32(frame.sp + 0x9A0) = i32(frame.sp + 0xD84);
    i32(frame.sp + 0x9BC) = 0;
    i32(frame.sp + 0x9B0) = 2;
    i32(frame.sp + 0x9B4) = i32(frame.sp + 0xD74);
    i32(frame.sp + 0x9B8) = 0;
    i32(frame.sp + 0x90C) = 0x418390;
    i32(frame.sp + 0x984) = 0x418098 /* "player_1" */;
    i32(frame.sp + 0x970) = 0x418088 /* "rollcall" */;
    i32(frame.sp + 0x998) = 0x4180A8 /* "#name_1" */;
    i32(frame.sp + 0x9AC) = 0x4180B0 /* "#ready_1" */;
    i32(frame.sp + 0x9C0) = 0x4180C0 /* "#class_1" */;
    i32(frame.sp + 0xB00) = 0x418198 /* "#is_demo_2" */;
    i32(frame.sp + 0xB14) = 0x4181A8 /* "player_3" */;
    i32(frame.sp + 0x9C8) = i32(frame.sp + 0xE60);
    i32(0x3D7B08) = frame.sp;
    i32(frame.sp + 0xB28) = 0x4181B8 /* "#name_3" */;
    i32(frame.sp + 0x9D0) = 0;
    i32(frame.sp + 0x9C4) = 5;
    i32(frame.sp + 0x91C) = 2;
    i32(frame.sp + 0x910) = 0;
    i32(frame.sp + 0xB78) = 0x4181F0 /* "#car_image_3" */;
    i32(frame.sp + 0x944) = 0;
    i32(frame.sp + 0xB8C) = 0x418200 /* "#car_lock_3" */;
    i32(frame.sp + 0x950) = 0;
    i32(frame.sp + 0xBA0) = 0x418210 /* "#x_door_3" */;
    i32(frame.sp + 0x918) = 0;
    i32(frame.sp + 0xBC8) = 0x418220 /* "#is_demo_3" */;
    i32(frame.sp + 0x938) = 0;
    i32(frame.sp + 0xBDC) = 0x418230 /* "player_4" */;
    i32(frame.sp + 0x9CC) = 0;
    i32(frame.sp + 0x9D8) = 5;
    i32(frame.sp + 0xC04) = 0x418248 /* "#ready_4" */;
    i32(frame.sp + 0x9E4) = 0;
    i32(frame.sp + 0xC18) = 0x418258 /* "#class_4" */;
    i32(frame.sp + 0x9DC) = i32(frame.sp + 0xD50);
    i32(frame.sp + 0xC2C) = 0x418268 /* "#chassis_4" */;
    i32(frame.sp + 0x9E0) = 0;
    i32(frame.sp + 0xC40) = 0x418278 /* "#car_image_4" */;
    i32(frame.sp + 0x9F8) = 0;
    i32(frame.sp + 0xC54) = 0x418288 /* "#car_lock_4" */;
    i32(frame.sp + 0x9EC) = 5;
    i32(frame.sp + 0x9F0) = i32(frame.sp + 0xDC0);
    i32(frame.sp + 0xC90) = 0x4182A8 /* "#is_demo_4" */;
    i32(frame.sp + 0x9F4) = 0;
    i32(frame.sp + 0xCA4) = 0x4182B8 /* "accept_control" */;
    i32(frame.sp + 0xA0C) = 0;
    i32(frame.sp + 0xA04) = i32(frame.sp + 0xD3C);
    i32(frame.sp + 0xA00) = 5;
    i32(frame.sp + 0xA08) = 0;
    int32_t v236 = i32(frame.sp + 0xE18);
    i32(v236 + 0x10) = 0;
    int32_t v237 = i32(frame.sp + 0xE54);
    i32(v236 + 4) = 5;
    i32(v236 + 0xC) = 0;
    i32(v236 + 8) = v237;
    int32_t v238 = i32(frame.sp + 0xE2C);
    i32(v238 + 0x10) = 0;
    int32_t v239 = i32(frame.sp + 0xD68);
    i32(v238 + 4) = 5;
    i32(v238 + 0xC) = 0;
    i32(v238 + 8) = v239;
    int32_t v240 = i32(frame.sp + 0xE3C);
    i32(v240 + 0x10) = 0;
    int32_t v241 = i32(frame.sp + 0xD9C);
    i32(v240 + 4) = 2;
    i32(v240 + 8) = v241;
    i32(v240 + 0xC) = 0;
    i32(frame.sp + 0xA38) = 0x418110 /* "#is_demo_1" */;
    i32(frame.sp + 0xA4C) = 0x418120 /* "player_2" */;
    int32_t v242 = i32(frame.sp + 0xE1C);
    int32_t v243 = i32(frame.sp + 0xE4C);
    i32(frame.sp + 0x9D4) = 0x4180D0 /* "#chassis_1" */;
    i32(frame.sp + 0x9E8) = 0x4180E0 /* "#car_image_1" */;
    i32(frame.sp + 0x9FC) = 0x4180F0 /* "#car_lock_1" */;
    i32(frame.sp + 0xA10) = 0x418100 /* "#x_door_1" */;
    i32(v243 + 4) = 5;
    i32(v243 + 8) = v242;
    i32(frame.sp + 0xA24) = 0;
    i32(v243 + 0xC) = 0;
    i32(v243 + 0x10) = 0;
    int32_t v244 = i32(frame.sp + 0xE5C);
    i32(v244 + 0x10) = 0;
    int32_t v245 = i32(frame.sp + 0xDB0);
    i32(v244 + 4) = 5;
    i32(v244 + 0xC) = 0;
    i32(v244 + 8) = v245;
    int32_t v246 = i32(frame.sp + 0xD34);
    i32(v246 + 0x10) = 0;
    int32_t v247 = i32(frame.sp + 0xDA8);
    i32(v246 + 4) = 2;
    i32(v246 + 0xC) = 0;
    i32(v246 + 8) = v247;
    int32_t v248 = i32(frame.sp + 0xD4C);
    i32(v248 + 0x10) = 0;
    int32_t v249 = i32(frame.sp + 0xD44);
    i32(v248 + 4) = 5;
    i32(v248 + 0xC) = 0;
    i32(v248 + 8) = v249;
    int32_t v250 = i32(frame.sp + 0xD6C);
    i32(v250 + 0x10) = 0;
    int32_t v251 = i32(frame.sp + 0xD70);
    i32(v250 + 4) = 5;
    i32(v250 + 0xC) = 0;
    i32(v250 + 8) = v251;
    int32_t v252 = i32(frame.sp + 0xD88);
    i32(v252 + 0x10) = 0;
    int32_t v253 = i32(frame.sp + 0xDE4);
    i32(v252 + 4) = 5;
    i32(v252 + 8) = v253;
    i32(v252 + 0xC) = 0;
    int32_t v254 = i32(frame.sp + 0xD5C);
    int32_t v255 = i32(frame.sp + 0xDAC);
    i32(v255 + 4) = 5;
    i32(v255 + 8) = v254;
    i32(v255 + 0x10) = 0;
    i32(v255 + 0xC) = 0;
    i32(frame.sp + 0xAB0) = 0x418168 /* "#car_image_2" */;
    int32_t v256 = i32(frame.sp + 0xD30);
    int32_t v257 = i32(frame.sp + 0xDD0);
    i32(frame.sp + 0xAC4) = 0x418178 /* "#car_lock_2" */;
    i32(frame.sp + 0xAD8) = 0x418188 /* "#x_door_2" */;
    i32(frame.sp + 0xA60) = 0x418130 /* "#name_2" */;
    i32(frame.sp + 0xA74) = 0x418138 /* "#ready_2" */;
    i32(frame.sp + 0xA88) = 0x418148 /* "#class_2" */;
    i32(frame.sp + 0xA9C) = 0x418158 /* "#chassis_2" */;
    i32(v257 + 4) = 5;
    i32(v257 + 8) = v256;
    i32(v257 + 0xC) = 0;
    i32(v257 + 0x10) = 0;
    int32_t v258 = i32(frame.sp + 0xDE8);
    i32(v258 + 4) = 5;
    i32(v258 + 0x10) = 0;
    i32(v258 + 0xC) = 0;
    int32_t v259 = i32(frame.sp + 0xE00);
    i32(v259 + 0x10) = 0;
    int32_t v260 = i32(frame.sp + 0xD94);
    i32(v259 + 4) = 2;
    i32(v259 + 0xC) = 0;
    i32(v258 + 8) = v260;
    int32_t v261 = i32(frame.sp + 0xE14);
    i32(v261 + 0x10) = 0;
    int32_t v262 = i32(frame.sp + 0xDC4);
    i32(v261 + 4) = 5;
    i32(v261 + 0xC) = 0;
    i32(v259 + 8) = v262;
    int32_t v263 = i32(frame.sp + 0xE28);
    i32(v263 + 0x10) = 0;
    i32(v261 + 8) = i32(frame.sp + 0xE34);
    i32(v263 + 4) = 5;
    i32(v263 + 0xC) = 0;
    int32_t v265 = i32(frame.sp + 0xE38);
    i32(v265 + 0x10) = 0;
    int32_t v266 = i32(frame.sp + 0xDD8);
    i32(v265 + 4) = 2;
    i32(v265 + 0xC) = 0;
    i32(v263 + 8) = v266;
    i32(v265 + 8) = i32(frame.sp + 0xDD4);
    int32_t v268 = i32(frame.sp + 0xE44);
    i32(v268 + 4) = 5;
    i32(v268 + 0x10) = 0;
    i32(v268 + 0xC) = 0;
    i32(frame.sp + 0xB3C) = 0x4181C0 /* "#ready_3" */;
    i32(frame.sp + 0xB50) = 0x4181D0 /* "#class_3" */;
    i32(frame.sp + 0xB64) = 0x4181E0 /* "#chassis_3" */;
    i32(v268 + 8) = i32(frame.sp + 0xD64);
    int32_t v270 = i32(frame.sp + 0xE58);
    i32(v270 + 4) = 5;
    i32(frame.sp + 0xAEC) = 0;
    i32(v270 + 8) = i32(frame.sp + 0xDA0);
    i32(v270 + 0x10) = 0;
    i32(v270 + 0xC) = 0;
    int32_t v272 = i32(frame.sp + 0xD2C);
    i32(v272 + 4) = 5;
    i32(v272 + 0x10) = 0;
    i32(v272 + 0xC) = 0;
    int32_t v273 = i32(frame.sp + 0xD48);
    i32(v273 + 0x10) = 0;
    i32(v272 + 8) = i32(frame.sp + 0xE08);
    i32(v273 + 4) = 5;
    i32(v273 + 0xC) = 0;
    int32_t v275 = i32(frame.sp + 0xD60);
    i32(v275 + 0x10) = 0;
    int32_t v276 = i32(frame.sp + 0xD8C);
    i32(v275 + 4) = 5;
    i32(v275 + 0xC) = 0;
    i32(v273 + 8) = v276;
    int32_t v277 = i32(frame.sp + 0xD80);
    i32(v277 + 0x10) = 0;
    int32_t v278 = i32(frame.sp + 0xD54);
    i32(v277 + 4) = 5;
    i32(v277 + 0xC) = 0;
    i32(v275 + 8) = v278;
    int32_t v279 = i32(frame.sp + 0xDA4);
    i32(v279 + 0x10) = 0;
    int32_t v280 = i32(frame.sp + 0xDBC);
    i32(v279 + 4) = 2;
    i32(v279 + 0xC) = 0;
    i32(v277 + 8) = v280;
    i32(v279 + 8) = i32(frame.sp + 0xDEC);
    int32_t v282 = i32(frame.sp + 0xDC8);
    i32(v282 + 4) = 5;
    i32(v282 + 0x10) = 0;
    i32(v282 + 0xC) = 0;
    i32(v282 + 8) = i32(frame.sp + 0xE48);
    int32_t v284 = i32(frame.sp + 0xDDC);
    i32(v284 + 4) = 5;
    i32(frame.sp + 0xBB4) = 0;
    i32(frame.sp + 0xBF0) = 0x418240 /* "#name_4" */;
    i32(v284 + 0x10) = 0;
    i32(v284 + 8) = i32(frame.sp + 0xDF8);
    i32(v284 + 0xC) = 0;
    int32_t v286 = i32(frame.sp + 0xDFC);
    i32(v286 + 0x10) = 0;
    int32_t v287 = i32(frame.sp + 0xDF4);
    i32(v286 + 4) = 2;
    i32(v286 + 0xC) = 0;
    i32(v286 + 8) = v287;
    int32_t v288 = i32(frame.sp + 0xE10);
    i32(v288 + 0x10) = 0;
    int32_t v289 = i32(frame.sp + 0xD90);
    i32(v288 + 4) = 5;
    i32(v288 + 0xC) = 0;
    i32(v288 + 8) = v289;
    int32_t v290 = i32(frame.sp + 0xE24);
    i32(v290 + 0x10) = 0;
    int32_t v291 = i32(frame.sp + 0xDCC);
    i32(v290 + 4) = 5;
    i32(v290 + 0xC) = 0;
    i32(v290 + 8) = v291;
    int32_t v292 = i32(frame.sp + 0xE30);
    i32(v292 + 0x10) = 0;
    int32_t v293 = i32(frame.sp + 0xE20);
    i32(v292 + 4) = 5;
    i32(v292 + 0xC) = 0;
    i32(v292 + 8) = v293;
    int32_t v295 = i32(frame.sp + 0xE40);
    i32(v295 + 0x10) = 0;
    int32_t v296 = i32(frame.sp + 0xDB4);
    i32(v295 + 4) = 5;
    i32(v295 + 0xC) = 0;
    i32(v295 + 8) = v296;
    i32(frame.sp + 0xC68) = 0x418298 /* "#x_door_4" */;
    int32_t v297 = i32(frame.sp + 0xE50);
    i32(v297 + 8) = i32(frame.sp + 0xD78);
    i32(v297 + 4) = 5;
    i32(v297 + 0x10) = 0;
    i32(v297 + 0xC) = 0;
    int32_t v299 = i32(frame.sp + 0xD28);
    i32(v299 + 4) = 5;
    i32(v299 + 0x10) = 0;
    int32_t v300 = i32(frame.sp + 0xDE0);
    i32(v299 + 0xC) = 0;
    i32(v299 + 8) = v300;
    int32_t v301 = i32(frame.sp + 0xD40);
    i32(v301 + 0x10) = 0;
    int32_t v302 = i32(frame.sp + 0xE0C);
    i32(v301 + 4) = 2;
    i32(v301 + 0xC) = 0;
    i32(v301 + 8) = v302;
    int32_t v303 = i32(frame.sp + 0xD58);
    i32(v303 + 0x10) = 0;
    i32(v303 + 0xC) = 0;
    i32(v303 + 8) = frame.sp + 0x8F8;
    i32(v303 + 4) = 5;
    int32_t v304 = i32(frame.sp + 0xD7C);
    i32(v304 + 4) = 8;
    i32(frame.sp + 0xCB8) = 0x417870;
    i32(v304 + 0xC) = 2;
    i32(v304 + 8) = 0x29FB78;
    i32(v304 + 0x10) = 0;
    i32(frame.sp + 0xC7C) = 0;
    uint64_t v309 = u64(0x4A82C0);
    int32_t v310 = i32(0x4A82C8);
    u64(frame.sp + 0xCCC) = u64(0x4A82B8);
    u64(frame.sp + 0xCD4) = v309;
    i32(frame.sp + 0xCDC) = v310;
    call(f_003A5FD0, 0x2B80A8, i32(frame.sp + 0xDF0), 0, 0x14);
    i32(frame.sp + 0xD00) = 0x4182C8 /* "rollcall.lyt" */;
    i32(frame.sp + 0xD04) = i32(frame.sp + 0xD38);
    i32(frame.sp + 0xD08) = 0x2B82E8;
    int32_t v323 = i32(0x3D7B10);
    u64(frame.sp + 0xCE0) = u64(frame.sp + 0xD00);
    u64(frame.sp + 0xCE8) = u64(frame.sp + 0xD08);
    i32(frame.sp + 0xCF0) = i32(frame.sp + 0xD10);
    int32_t v327 = i32(frame.sp + 0xDB8);
    if (v323 != 0) {
        call(f_002A0B10, 0x2B8108);
        v327 = i32(frame.sp + 0xDB8);
    }
    int32_t v334 = call(f_00270C10, 0x2B8120, v327, -999, -999, 1);
    i32(0x3D7B10) = v334 != 1;
    if (v334 == 0) {
        call(f_002B76F0, 0x2B8140);
        int32_t i = 0;
        call(f_0013D2B8, 0x2B8150, menu_state::pick_count());
        if (v334 < menu_state::pick_count()) {
            for (;;) {
                int32_t v358 = i * 0x24;
                call(f_0013D448, 0x2B8180, i32(v358 + 0x3D7B18), i);
                call(f_001193B0, 0x2B818C, v358 + 0x3D7B20, i);
                call(f_00119410, 0x2B8198, i32(v358 + 0x3D7B34), i);
                int32_t v376 = i * 4;
                ++i;
                i32(v376 + i32(frame.sp + 0xD24)) = i32(v358 + 0x3D7B1C);
                if (i >= menu_state::pick_count()) break;
            }
        }
        i32(i32(frame.sp + 0xD20)) = menu_state::pick_count();
        int32_t v385 = 0;
        if (call(f_0013D460, 0x2B81E4) == 1) v385 = i32(0x3C39D4) == 0;
        i32(0x3D7AFC) = v385;
        int32_t v393 = call(f_00335110, 0x2B8208);
        i32(0x3D7B04) = 1;
        i32(0x3D7B00) = v393;
    }
    call(f_0012C828, 0x2B8218);
    call(f_002E6708, 0x2B8220);
    call(f_002B8E70, 0x2B822C, frame.sp, 2);
    return ret(v334);
}
DECOMP_PORT(002B7710, 0)

// PlayersMenuStaticInit
static void decomp_002B8260(void) {
    return tail(f_002B76D8);
}
DECOMP_PORT(002B8260, kDiffNoResult)

// PlayersReadyCheckDestroy
static void decomp_002B8268(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002BA0E8, self, b);
}
DECOMP_PORT(002B8268, 0)

// PlayersMenuStaticEnd
static void decomp_002B8270(void) {
    return tail(f_002B8268, 0x3D7AF8, 2);
}
DECOMP_PORT(002B8270, 0)

// MenuPlayersStaticInit
static void decomp_002B8280(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2B8294, 0x4A82D0);
    i32(0x4A82B0) = 0x7F000000;
    i32(0x4A82BC) = 0x7B;
    i32(0x4A82B8) = 0;
    i32(0x4A82C8) = 0;
    i32(0x3D7AF8) = 0x418690;
    i32(0x4A82C0) = 0;
    i32(0x4A82C4) = 0;
    return ret(call(f_002B9980, 0x2B82D8, 0x3D7AF8));
}
DECOMP_PORT(002B8280, 0)

// PlayersMenuCheck
static void decomp_002B82E8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v13 = 0;
    if (call(f_002BAAF8, 0x2B8308, i32(0x3D7B08), self) != 0) {
        int32_t v14 = i32(self);
        if (v14 != 0) {
            v13 = 1;
            if (v14 == 1) {
                call(f_002A0B00, 0x2B833C);
                v13 = 1;
            }
        } else {
            call(f_002A0B38, 0x2B8324);
            v13 = 1;
        }
    }
    return ret(v13);
}
DECOMP_PORT(002B82E8, 0)

// PlayerCarColumnKeyDown
static void decomp_002B8350(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    int32_t v13;
    int32_t v18;
    int32_t v152;
    int32_t v153;
    int32_t v27;
    int32_t v36;
    int32_t v166;
    int32_t v172;
    int32_t v174;
    int32_t v177;
    int32_t v51;
    int32_t v179;
    int32_t v184;
    int32_t v186;
    int32_t v187;
    int32_t v190;
    int32_t v64;
    int32_t v195;
    int32_t v70;
    int32_t v72;
    int32_t v200;
    int32_t v201;
    int32_t v75;
    int32_t v77;
    int32_t v82;
    int32_t v211;
    int32_t v84;
    int32_t v85;
    int32_t v88;
    int32_t v216;
    int32_t v93;
    int32_t v221;
    int32_t v98;
    int32_t v99;
    int32_t v109;
    int32_t v114;
    int32_t v119;
    v8 = b & 0xFFFF;
    v13 = call(f_0033C2C8, 0x2B837C);
    v18 = call(f_002BAAB0, 0x2B8388, self, v13);
    if (v18 >= 0) {
        v27 = self + v18 * 0x22C + 0x48;
        if (i32(v27) == 0) {
            if (v8 == 0xD) {
                call(f_002BA580, 0x2B8964, self, v27);
                v36 = 1;
                return ret(v36);
            }
            v36 = 0;
            if (v8 != 0x1B) return ret(v36);
            i32(self + 0x1C) = 1;
        } else {
            if (i32(v27 + 4) == 0) {
                if (v8 != 0x126) {
                    if (v8 >= 0x127) {
                        if (v8 == 0x127) {
                            v153 = i32(v27 + 0xC8);
                            if (v153 == 0) {
                                call(f_002A8300, 0x2B86B0, v27 + 0xC);
                                goto L2B88D4;
                            }
                            if (v153 == 1) {
                                call(f_002A8240, 0x2B86C8, v27 + 0xC);
                                goto L2B88D4;
                            }
                            if (v153 != 2) goto L2B88D4;
                            v166 = call(f_002E66F8, 0x2B86E0);
                            v172 = menu_state::nickname_choice_count();
                            v174 = 1;
                            for (;;) {
                                v177 = 0;
                                v179 = i32(v27 + 0xC0) + v166 + v174;
                                i32(v27 + 0xC0) = modulo(v179, v166);
                                v184 = 0;
                                if (menu_state::nickname_choice_count() <= 0) goto L2B88D4;
                                v186 = v172 & 3;
                                v187 = 0x3D74F0;
                                if (v172 > 0) {
                                    if (v186 == 0) {
                                        v201 = i32(v187);
                                        goto L2B8804;
                                    }
                                    if (v186 < 2) {
                                        v200 = i32(v187);
                                        goto L2B87C4;
                                    }
                                    if (v186 < 3) {
                                        v195 = i32(v187);
                                    } else {
                                        v190 = i32(0x3D74F0);
                                        if (v190 == 0) {
                                            v187 += 4;
                                        } else {
                                            v187 += 4;
                                            if (v190 != v27 + 0xBC && i32(v190 + 8) != 0) v184 = i32(v190 + 4) == modulo(v179, v166);
                                        }
                                        ++v177;
                                        v195 = i32(v187);
                                    }
                                    if (v195 == 0) {
                                        v187 += 4;
                                    } else {
                                        v187 += 4;
                                        if (v195 != v27 + 0xBC && i32(v195 + 8) != 0) v184 = i32(v195 + 4) == i32(v27 + 0xC0) ? 1 : v184;
                                    }
                                    ++v177;
                                }
                                v200 = i32(v187);
L2B87C4:
                                if (v200 == 0) {
                                    ++v177;
                                } else {
                                    ++v177;
                                    if (v200 != v27 + 0xBC && i32(v200 + 8) != 0) v184 = i32(v200 + 4) == i32(v27 + 0xC0) ? 1 : v184;
                                }
                                v187 += 4;
                                if (v177 >= v172) goto L2B88CC;
L2B8800:
                                for (;;) {
                                    v201 = i32(v187);
                                    break;
                                }
L2B8804:
                                if (v201 == 0) {
                                    v211 = i32(v187 + 4);
                                } else if (v201 == v27 + 0xBC) {
                                    v211 = i32(v187 + 4);
                                } else if (i32(v201 + 8) == 0) {
                                    v211 = i32(v187 + 4);
                                } else {
                                    v184 = i32(v201 + 4) == i32(v27 + 0xC0) ? 1 : v184;
                                    v211 = i32(v187 + 4);
                                }
                                if (v211 == 0) {
                                    v216 = i32(v187 + 8);
                                } else if (v211 == v27 + 0xBC) {
                                    v216 = i32(v187 + 8);
                                } else if (i32(v211 + 8) == 0) {
                                    v216 = i32(v187 + 8);
                                } else {
                                    v184 = i32(v211 + 4) == i32(v27 + 0xC0) ? 1 : v184;
                                    v216 = i32(v187 + 8);
                                }
                                if (v216 == 0) {
                                    v221 = i32(v187 + 0xC);
                                } else if (v216 == v27 + 0xBC) {
                                    v221 = i32(v187 + 0xC);
                                } else if (i32(v216 + 8) == 0) {
                                    v221 = i32(v187 + 0xC);
                                } else {
                                    v184 = i32(v216 + 4) == i32(v27 + 0xC0) ? 1 : v184;
                                    v221 = i32(v187 + 0xC);
                                }
                                if (v221 == 0) {
                                    v177 += 4;
                                } else {
                                    v177 += 4;
                                    if (v221 != v27 + 0xBC && i32(v221 + 8) != 0) v184 = i32(v221 + 4) == i32(v27 + 0xC0) ? 1 : v184;
                                }
                                v187 += 0x10;
                                if (v177 < v172) goto L2B8800;
L2B88CC:
                                v174 = v174 == 0 ? 1 : v174;
                                if (v184 == 0) goto L2B88D4;
                            }
                        } else if (v8 == 0x128) {
                            v152 = i32(v27 + 0xC8) + 1;
                            goto L2B8450;
                        }
                    } else {
                        if (v8 == 0x125) {
                            v51 = i32(v27 + 0xC8);
                            if (v51 == 0) {
                                call(f_002A82A0, 0x2B8474, v27 + 0xC);
                                goto L2B88D4;
                            }
                            if (v51 == 1) {
                                call(f_002A81D8, 0x2B848C, v27 + 0xC);
                                goto L2B88D4;
                            }
                            if (v51 != 2) goto L2B88D4;
                            v64 = call(f_002E66F8, 0x2B84A4);
                            v70 = menu_state::nickname_choice_count();
                            v72 = -1;
                            for (;;) {
                                v75 = 0;
                                v77 = i32(v27 + 0xC0) + v64 + v72;
                                i32(v27 + 0xC0) = modulo(v77, v64);
                                v82 = 0;
                                if (menu_state::nickname_choice_count() <= 0) goto L2B88D4;
                                v84 = v70 & 3;
                                v85 = 0x3D74F0;
                                if (v70 > 0) {
                                    if (v84 == 0) {
                                        v99 = i32(v85);
                                        goto L2B85C4;
                                    }
                                    if (v84 < 2) {
                                        v98 = i32(v85);
                                        goto L2B8584;
                                    }
                                    if (v84 < 3) {
                                        v93 = i32(v85);
                                    } else {
                                        v88 = i32(0x3D74F0);
                                        if (v88 == 0) {
                                            v85 += 4;
                                        } else {
                                            v85 += 4;
                                            if (v88 != v27 + 0xBC && i32(v88 + 8) != 0) v82 = i32(v88 + 4) == modulo(v77, v64);
                                        }
                                        ++v75;
                                        v93 = i32(v85);
                                    }
                                    if (v93 == 0) {
                                        v85 += 4;
                                    } else {
                                        v85 += 4;
                                        if (v93 != v27 + 0xBC && i32(v93 + 8) != 0) v82 = i32(v93 + 4) == i32(v27 + 0xC0) ? 1 : v82;
                                    }
                                    ++v75;
                                }
                                v98 = i32(v85);
L2B8584:
                                if (v98 == 0) {
                                    ++v75;
                                } else {
                                    ++v75;
                                    if (v98 != v27 + 0xBC && i32(v98 + 8) != 0) v82 = i32(v98 + 4) == i32(v27 + 0xC0) ? 1 : v82;
                                }
                                v85 += 4;
                                if (v75 >= v70) goto L2B868C;
L2B85C0:
                                for (;;) {
                                    v99 = i32(v85);
                                    break;
                                }
L2B85C4:
                                if (v99 == 0) {
                                    v109 = i32(v85 + 4);
                                } else if (v99 == v27 + 0xBC) {
                                    v109 = i32(v85 + 4);
                                } else if (i32(v99 + 8) == 0) {
                                    v109 = i32(v85 + 4);
                                } else {
                                    v82 = i32(v99 + 4) == i32(v27 + 0xC0) ? 1 : v82;
                                    v109 = i32(v85 + 4);
                                }
                                if (v109 == 0) {
                                    v114 = i32(v85 + 8);
                                } else if (v109 == v27 + 0xBC) {
                                    v114 = i32(v85 + 8);
                                } else if (i32(v109 + 8) == 0) {
                                    v114 = i32(v85 + 8);
                                } else {
                                    v82 = i32(v109 + 4) == i32(v27 + 0xC0) ? 1 : v82;
                                    v114 = i32(v85 + 8);
                                }
                                if (v114 == 0) {
                                    v119 = i32(v85 + 0xC);
                                } else if (v114 == v27 + 0xBC) {
                                    v119 = i32(v85 + 0xC);
                                } else if (i32(v114 + 8) == 0) {
                                    v119 = i32(v85 + 0xC);
                                } else {
                                    v82 = i32(v114 + 4) == i32(v27 + 0xC0) ? 1 : v82;
                                    v119 = i32(v85 + 0xC);
                                }
                                if (v119 == 0) {
                                    v75 += 4;
                                } else {
                                    v75 += 4;
                                    if (v119 != v27 + 0xBC && i32(v119 + 8) != 0) v82 = i32(v119 + 4) == i32(v27 + 0xC0) ? 1 : v82;
                                }
                                v85 += 0x10;
                                if (v75 < v70) goto L2B85C0;
L2B868C:
                                v72 = v72 == 0 ? 1 : v72;
                                if (v82 == 0) goto L2B88D4;
                            }
                        }
                    }
                    if (v8 != 0xD) {
                        v36 = 0;
                        if (v8 != 0x1B) return ret(v36);
                        call(f_002BA518, 0x2B8938, self, v27);
                        v36 = 1;
                        return ret(v36);
                    }
                    v36 = 1;
                    if (call(f_0012CD10, 0x2B890C, v27 + 0x55) != 0) {
                        i32(v27 + 4) = v36;
                        return ret(v36);
                    }
                    call(f_00271930, 0x2B8924, 1);
                    v36 = 1;
                    return ret(v36);
                }
                v152 = i32(v27 + 0xC8) + 2;
L2B8450:
                i32(v27 + 0xC8) = modulo(v152, 3);
L2B88D4:
                call(f_002B9580, 0x2B88DC, v27 + 0xC);
                v36 = 1;
                return ret(v36);
            }
            if (v8 != 0xD) {
                v36 = 0;
                if (v8 != 0x1B) return ret(v36);
                i32(v27 + 4) = 0;
                goto L2B8978;
            }
            if (call(f_002BA498, 0x2B83D8, self) == 0) goto L2B8978;
            i32(self + 0x1C) = 0;
        }
        i32(self + 0x18) = 1;
    }
L2B8978:
    v36 = 1;
    return ret(v36);
}
DECOMP_PORT(002B8350, 0)

// PlayerCarColumnUpdate
static void decomp_002B89A0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v129;
    int32_t v139;
    int32_t v13;
    int32_t v149;
    int32_t v22;
    int32_t v23;
    int32_t v26;
    int32_t v157;
    int32_t v162;
    int32_t v36;
    int32_t v165;
    int32_t v166;
    int32_t v44;
    int32_t v47;
    int32_t v179;
    int32_t v53;
    int32_t v55;
    int32_t v58;
    int32_t v68;
    int32_t v198;
    int32_t v199;
    int32_t v202;
    int32_t v76;
    int32_t v78;
    int32_t v85;
    int32_t v215;
    int32_t v88;
    int32_t v98;
    int32_t v106;
    int32_t v237;
    int32_t v241;
    int32_t v244;
    int32_t v119;
    v13 = 0;
    i32(frame.sp) = self + 0x48;
    v22 = i32(self + 0x20);
    v23 = call(f_003356D0, 0x2B89FC, 0);
    v26 = i32(self + 0x24);
    if (v26 != v23) {
        i32(self + 0x24) = v26 ^ 1;
        v22 = call(f_00335110, 0x2B8A10);
        v13 = i32(self + 0x20) != v22;
    }
    v36 = call(f_002BAAB0, 0x2B8A2C, self, 0);
    if (v36 >= 0) {
        v44 = self + v36 * 0x22C + 0x48;
        if (i32(v44) == 0) {
            v47 = 1;
            goto L2B8A68;
        }
        if (v13 == 0 && i32(self + 0x24) != 0) {
            v47 = 1;
            goto L2B8A68;
        }
        call(f_002BA518, 0x2B8A64, self, v44);
    }
    v47 = 1;
L2B8A68:
    v53 = self + 0x28;
    if ((uint32_t)v47 < (uint32_t)5) {
        for (;;) {
            v55 = call(f_003356D0, 0x2B8A80, v47);
            v58 = i32(v53);
            if (v58 != v55) {
                i32(v53) = v58 ^ 1;
                v22 = call(f_00335110, 0x2B8A94);
                v13 = i32(self + 0x20) != v22;
            }
            v68 = call(f_002BAAB0, 0x2B8AB0, self, v47);
            if (v68 >= 0) {
                v76 = self + v68 * 0x22C + 0x48;
                v78 = v47 + 1;
                if (i32(v76) == 0 || (v13 == 0 && i32(v53) != 0)) goto L2B8AEC;
                call(f_002BA518, 0x2B8AE8, self, v76);
            }
            v78 = v47 + 1;
L2B8AEC:
            v85 = call(f_003356D0, 0x2B8AF4, v78);
            v88 = i32(v53 + 4);
            if (v88 != v85) {
                i32(v53 + 4) = v88 ^ 1;
                v22 = call(f_00335110, 0x2B8B08);
                v13 = i32(self + 0x20) != v22;
            }
            v98 = call(f_002BAAB0, 0x2B8B24, self, v78);
            if (v98 >= 0) {
                v106 = self + v98 * 0x22C + 0x48;
                if (i32(v106) == 0) {
                    v47 += 2;
                    goto L2B8B60;
                }
                if (v13 == 0 && i32(v53 + 4) != 0) {
                    v47 += 2;
                    goto L2B8B60;
                }
                call(f_002BA518, 0x2B8B5C, self, v106);
            }
            v47 += 2;
L2B8B60:
            v53 += 8;
            if ((uint32_t)v47 >= (uint32_t)5) break;
        }
    }
    i32(self + 0x20) = v22;
    v119 = call(f_002BAA78, 0x2B8B88, self, 0);
    if (v119 >= 0) {
        if (i32(self + v119 * 4 + 0x24) == 0) {
            i32(self + 0x22C) = 1;
            goto L2B8BB4;
        }
        if (i32(self + 0x48) == 0) {
            i32(self + 0x22C) = 0;
            goto L2B8BB4;
        }
    }
    i32(self + 0x22C) = 1;
L2B8BB4:
    v129 = call(f_002BAA78, 0x2B8BC0, self, 1);
    if (v129 >= 0) {
        if (i32(self + v129 * 4 + 0x24) == 0) {
            i32(self + 0x458) = 1;
            goto L2B8BEC;
        }
        if (i32(self + 0x274) == 0) {
            i32(self + 0x458) = 0;
            goto L2B8BEC;
        }
    }
    i32(self + 0x458) = 1;
L2B8BEC:
    v139 = call(f_002BAA78, 0x2B8BF8, self, 2);
    if (v139 >= 0) {
        if (i32(self + v139 * 4 + 0x24) == 0) {
            i32(self + 0x684) = 1;
            goto L2B8C24;
        }
        if (i32(self + 0x4A0) == 0) {
            i32(self + 0x684) = 0;
            goto L2B8C24;
        }
    }
    i32(self + 0x684) = 1;
L2B8C24:
    v149 = call(f_002BAA78, 0x2B8C30, self, 3);
    if (v149 >= 0) {
        if (i32(self + v149 * 4 + 0x24) == 0) {
            i32(self + 0x8B0) = 1;
            goto L2B8C5C;
        }
        if (i32(self + 0x6CC) == 0) {
            i32(self + 0x8B0) = 0;
            goto L2B8C5C;
        }
    }
    i32(self + 0x8B0) = 1;
L2B8C5C:
    v157 = i32(frame.sp);
    v162 = self + 0x54;
    i32(frame.sp + 4) = v157 + 0x8B0;
    for (;;) {
        if (i32(v157) == 0) {
            v198 = i32(v157 + 0x22C);
        } else {
            v165 = v162;
            v166 = call(f_002E66D8, 0x2B8C90, i32(v162 + 0xB4));
            if (call(f_003A7648, 0x2B8CA4, v166, 0x417A48 /* "The Widowmaker" */) != 0) {
                if (call(f_003A7648, 0x2B8CC4, v166, 0x417A60 /* "Wrong Way Willy" */) != 0) {
                    if (call(f_003A7648, 0x2B8CE0, v166, 0x417A80 /* "Knucklehead" */) != 0) {
                        v179 = call(f_003A7AB8, 0x2B8CFC, v166, 0x417A98 /* "The " */, 4) == 0 ? v166 + 4 : v166;
                    } else {
                        v179 = 0x417A90 /* "K-Head" */;
                    }
                } else {
                    v179 = 0x417A70 /* "W W Willy" */;
                }
            } else {
                v179 = 0x417A58 /* "W-Maker" */;
            }
            i32(v165 + 0x124) = v179;
            v198 = i32(v157 + 0x22C);
        }
        v199 = v162 + 0x22C;
        if (v198 != 0) {
            v202 = call(f_002E66D8, 0x2B8D20, i32(v199 + 0xB4));
            if (call(f_003A7648, 0x2B8D34, v202, 0x417A48 /* "The Widowmaker" */) != 0) {
                if (call(f_003A7648, 0x2B8D54, v202, 0x417A60 /* "Wrong Way Willy" */) != 0) {
                    if (call(f_003A7648, 0x2B8D70, v202, 0x417A80 /* "Knucklehead" */) != 0) {
                        v215 = call(f_003A7AB8, 0x2B8D8C, v202, 0x417A98 /* "The " */, 4) == 0 ? v202 + 4 : v202;
                    } else {
                        v215 = 0x417A90 /* "K-Head" */;
                    }
                } else {
                    v215 = 0x417A70 /* "W W Willy" */;
                }
            } else {
                v215 = 0x417A58 /* "W-Maker" */;
            }
            i32(v199 + 0x124) = v215;
        }
        v157 += 0x458;
        v162 += 0x458;
        if ((uint32_t)v157 >= (uint32_t)i32(frame.sp + 4)) {
            v237 = call(f_002BA498, 0x2B8DB4, self);
            v241 = i32(self + 0x960);
            if (v237 == 0) {
                if (v241 != 0) {
                    i32(self + 0x948) = i32(self + 0x954);
                    i32(self + 0x94C) = i32(self + 0x958);
                    i32(self + 0x938) = 1;
                    i32(self + 0x960) = 0;
                    i32(self + 0x950) = 1;
                }
            } else if (v241 == 0) {
                v244 = i32(self + 0x954);
                i32(self + 0x960) = 1;
                i32(self + 0x940) = i32(self + 0x958);
                i32(self + 0x948) = v244;
                i32(self + 0x94C) = i32(self + 0x95C);
                i32(self + 0x944) = 1;
                i32(self + 0x93C) = v244;
                i32(self + 0x918) = 0;
                i32(self + 0x950) = 1;
                i32(self + 0x938) = 0;
            }
            if (call(f_00335518, 0x2B8E24) < 2) {
                i32(self + 0x18) = 1;
                i32(self + 0x1C) = 1;
            }
            return ret(1);
        }
    }
}
DECOMP_PORT(002B89A0, 0)

// PlayerCarColumnOpen
static void decomp_002B8E68(void) {
    const int32_t self = arg(0);
    return tail(f_002BA830, self);
}
DECOMP_PORT(002B8E68, 0)

// PlayerCarColumnDestroy
static void decomp_002B8E70(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x418330;
    i32(0x3D7B08) = 0;
    call(f_002B96C8, 0x2B8EB8, self + 0x8F8, 2);
    int32_t v21 = self;
    if (self != -72) {
        if (self + 0x48 != self + 0x8F8) {
            call(f_002B9438, 0x2B8ED0, self + 0x6CC, 0);
            call(f_002B9438, 0x2B8EDC, self + 0x4A0, 0);
            call(f_002B9438, 0x2B8EE8, self + 0x274, 0);
            call(f_002B9438, 0x2B8EF4, self + 0x48, 0);
        }
        v21 = self;
    }
    return tail(frame, f_001111E8, v21, b);
}
DECOMP_PORT(002B8E70, 0)

// PlayersMenuPageInit
static void decomp_002B8F20(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    int32_t v132;
    int32_t v137;
    int32_t v142;
    int32_t v147;
    int32_t v152;
    int32_t v30;
    int32_t v32;
    int32_t v160;
    int32_t v165;
    int32_t v167;
    int32_t i;
    int32_t v168;
    int32_t v50;
    int32_t v61;
    int32_t v190;
    int32_t v199;
    int32_t v200;
    int32_t v203;
    int32_t v78;
    int32_t v80;
    int32_t v208;
    int32_t v209;
    int32_t v217;
    int32_t v96;
    int32_t v97;
    int32_t v108;
    int32_t v113;
    int32_t v114;
    int32_t v117;
    int32_t v118;
    int32_t v123;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0x415620;
    call(f_002A7AE8, 0x2B8F70, self + 0x98);
    call(f_002A7AE8, 0x2B8F78, self + 0xA4);
    call(f_002A7AE8, 0x2B8F80, self + 0xB0);
    v30 = menu_state::car_page_count();
    v32 = v30 + 1;
    if (v30 == 0) {
        call(f_002A7B10, 0x2B8F94);
        v32 = menu_state::car_page_count() + 1;
    }
    menu_state::car_page_count() = v32;
    i32(self + 0x30) = 0;
    i32(self + 0x2C) = 0;
    i = 0;
    i32(frame.sp) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x24) = v32;
    call(f_002A7E38, 0x2B8FC8, self + 0xC, 1);
    call(f_002A8508, 0x2B8FD0, self + 0xC);
    v50 = menu_state::nickname_choice_count();
    i32(self + 0x20) = 0x4185D0;
    i32(self + 0xBC) = 0x415680;
    menu_state::nickname_choice_count() = v50 + 1;
    i32(self + 0xC0) = 0;
    i32(self + 0xC4) = 0;
    i32(v50 * 4 + 0x3D74F0) = self + 0xBC;
    v61 = call(f_002E66F8, 0x2B9020);
    i32(frame.sp + 0x20) = self + 0x34;
    i32(frame.sp + 0xC) = self + 0xCC;
    i32(frame.sp + 4) = self + 0x55;
    i32(frame.sp + 0x18) = self + 0xF0;
    i32(frame.sp + 0x14) = self + 0x150;
    i32(frame.sp + 0x10) = self + 0x1A4;
    i32(frame.sp + 0x1C) = self + 0x1C8;
    i32(frame.sp + 0x24) = self + 0x1EC;
    i32(frame.sp + 8) = self + 0x20C;
    for (;;) {
        v78 = i32(frame.sp);
        if (i >= v61) break;
        v80 = call(f_002E66D8, 0x2B908C, i);
        if (call(f_003A72D8, 0x2B9098, v80, 0x417EC8 /* "Billy Ray" */) == 0) {
            i32(self + 0xC0) = i;
            i32(frame.sp) = 1;
            v78 = i32(frame.sp);
            break;
        }
        ++i;
    }
    if (v78 == 0) call(f_00331E48, 0x2B90C4, 0x417AA0 /* "NickNameMulti::select_name: name %s was not found!" */, 0x417EC8 /* "Billy Ray" */);
    v96 = 0;
    v97 = call(f_002E66F8, 0x2B90CC);
    for (;;) {
        v108 = i32(self + 0xC0) + v97 + v96;
        i32(self + 0xC0) = modulo(v108, v97);
        v113 = 0;
        if (menu_state::nickname_choice_count() <= 0) break;
        v114 = menu_state::nickname_choice_count();
        v117 = (0 - v114) & 3;
        v118 = 0x3D74F0;
        if (v117 != 0) {
            if (v117 < 3) {
                v123 = i32(v118);
                if (v117 < 2) {
                    if (v123 == 0) {
                        v118 += 4;
                    } else {
                        v118 += 4;
                        if (v123 != self + 0xBC && i32(v123 + 8) != 0) v113 = i32(v123 + 4) == modulo(v108, v97);
                    }
                    --v114;
                    v123 = i32(v118);
                }
                if (v123 == 0) {
                    v118 += 4;
                } else {
                    v118 += 4;
                    if (v123 != self + 0xBC && i32(v123 + 8) != 0) v113 = i32(v123 + 4) == i32(self + 0xC0) ? 1 : v113;
                }
                --v114;
            }
            v132 = i32(v118);
            if (v132 == 0) {
                --v114;
            } else {
                --v114;
                if (v132 != self + 0xBC && i32(v132 + 8) != 0) v113 = i32(v132 + 4) == i32(self + 0xC0) ? 1 : v113;
            }
            v118 += 4;
            if (v114 == 0) goto L2B92A0;
        }
        for (;;) {
            v137 = i32(v118);
            if (v137 == 0) {
                v142 = i32(v118 + 4);
            } else if (v137 == self + 0xBC) {
                v142 = i32(v118 + 4);
            } else if (i32(v137 + 8) == 0) {
                v142 = i32(v118 + 4);
            } else {
                v113 = i32(v137 + 4) == i32(self + 0xC0) ? 1 : v113;
                v142 = i32(v118 + 4);
            }
            if (v142 == 0) {
                v147 = i32(v118 + 8);
            } else if (v142 == self + 0xBC) {
                v147 = i32(v118 + 8);
            } else if (i32(v142 + 8) == 0) {
                v147 = i32(v118 + 8);
            } else {
                v113 = i32(v142 + 4) == i32(self + 0xC0) ? 1 : v113;
                v147 = i32(v118 + 8);
            }
            if (v147 == 0) {
                v152 = i32(v118 + 0xC);
            } else if (v147 == self + 0xBC) {
                v152 = i32(v118 + 0xC);
            } else if (i32(v147 + 8) == 0) {
                v152 = i32(v118 + 0xC);
            } else {
                v113 = i32(v147 + 4) == i32(self + 0xC0) ? 1 : v113;
                v152 = i32(v118 + 0xC);
            }
            if (v152 == 0) {
                v114 -= 4;
            } else {
                v114 -= 4;
                if (v152 != self + 0xBC && i32(v152 + 8) != 0) v113 = i32(v152 + 4) == i32(self + 0xC0) ? 1 : v113;
            }
            v118 += 0x10;
            if (v114 == 0) break;
        }
L2B92A0:
        v96 = v96 == 0 ? 1 : v96;
        if (v113 == 0) break;
    }
    v160 = i32(frame.sp + 0xC);
    i32(v160 + 0x1C) = i32(frame.sp + 0x20);
    i32(v160 + 0x18) = 0;
    i32(i32(frame.sp + 0xC) + 0x10) = 0;
    v165 = i32(frame.sp + 0x18);
    i32(v165 + 0x1C) = i32(frame.sp + 4);
    i32(v165 + 0x18) = 0;
    i32(i32(frame.sp + 0xC) + 0x14) = 0x418630;
    v167 = i32(frame.sp + 0x18);
    i32(self + 0x130) = 0;
    i32(v167 + 0x10) = 0;
    i32(v167 + 0x14) = 0x418630;
    i32(self + 0x124) = 0;
    i32(self + 0x12C) = 0;
    i32(self + 0x128) = 0x418630;
    v168 = call(f_002B95D8, 0x2B9304, self + 0xC);
    i32(self + 0xC8) = 0;
    i32(self + 0x130) = v168;
    call(f_002B9580, 0x2B9314, self + 0xC);
    i32(self + 0x148) = 0;
    i32(self + 0x14C) = 0x4155C0;
    call(f_003A778C, 0x2B9334, i32(frame.sp + 0x14), 0x417ED8 /* "uicar_" */);
    i32(self + 0x164) = 0;
    i32(self + 0x14C) = 0x418570;
    v190 = i32(frame.sp + 0x10);
    i32(self + 0x168) = 0;
    i32(self + 0x17C) = 0;
    i32(self + 0x180) = 0x4183F0;
    call(f_002BA1C0, 0x2B936C, v190, Num(0.2f));
    i32(self + 0x1AC) = 0;
    i32(self + 0x184) = 0;
    i32(self + 0x1B8) = 0;
    i32(self + 0x1C4) = 0;
    i32(self + 0x18C) = 0;
    v199 = i32(frame.sp + 0x1C);
    i32(self + 0x190) = 2;
    i32(v199 + 0x10) = 0;
    i32(v199 + 0x14) = 0x418510;
    v200 = call(f_0029C778, 0x2B93A8, 0x417EE0 /* "mitem_cover.art" */);
    v203 = i32(frame.sp + 0x1C);
    i32(v203 + 0x18) = v200;
    i32(v203 + 0x20) = 0;
    i32(v203 + 0x1C) = 0;
    v208 = i32(frame.sp + 0x24);
    i32(v208 + 0x10) = 0;
    i32(v208 + 0x18) = 0;
    i32(v208 + 0x1C) = 0;
    i32(v208 + 0x14) = 0x4184B0;
    v209 = call(f_0029C778, 0x2B93E0, 0x417EF0 /* "biglock.art" */);
    i32(i32(frame.sp + 0x24) + 0x1C) = v209;
    v217 = i32(frame.sp + 8);
    i32(v217 + 0x14) = 0x418450;
    i32(v217 + 0x18) = 0;
    i32(v217 + 0x10) = 0;
    return ret(self);
}
DECOMP_PORT(002B8F20, kDiffNoResult)

// PlayersMenuPageDestroy
static void decomp_002B9438(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002B94C8, 0x2B945C, self + 0x20C, 2);
    call(f_002B94D0, 0x2B9468, self + 0x1EC, 2);
    call(f_002B9520, 0x2B9474, self + 0x1C8, 2);
    call(f_002BA388, 0x2B9480, self + 0x16C, 2);
    call(f_002B9568, 0x2B948C, self + 0x138, 2);
    int32_t v36 = call(f_002B95F8, 0x2B9498, self + 0xC, 2);
    if ((b & 1) == 0) return ret(v36);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002B9438, kDiffNoResult)

// PlayerJoinPageDestroy
static void decomp_002B94C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002B94C8, 0)

// PlayerCarLockerDestroy
static void decomp_002B94D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x4184B0;
    call(f_0029C968, 0x2B94FC, i32(self + 0x1C));
    i32(self + 0x1C) = 0;
    i32(self + 0x18) = 0;
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002B94D0, 0)

// GrowingLinePageDestroy
static void decomp_002B9520(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x418510;
    call(f_0029C968, 0x2B954C, i32(self + 0x18));
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002B9520, 0)

// PlayerCarPictureDestroy
static void decomp_002B9568(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x418570;
    return tail(f_002A7A38, self, b);
}
DECOMP_PORT(002B9568, 0)

// PlayerCarChoiceShowRow
static void decomp_002B9580(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0xBC);
    if (v1 == 0) {
        i32(self + 0x120) = 0;
        i32(self + 0xD8) = 1;
        i32(self + 0xFC) = 0;
        return ret(1);
    }
    if (v1 == 1) {
        i32(self + 0xFC) = 1;
        i32(self + 0x120) = 0;
        i32(self + 0xD8) = 0;
        return ret(2);
    }
    if (v1 == 2) {
        i32(self + 0x120) = 1;
        i32(self + 0xD8) = 0;
        i32(self + 0xFC) = 0;
    }
    return ret(2);
}
DECOMP_PORT(002B9580, kDiffNoResult)

// PlayerCarChoiceName
static void decomp_002B95D8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_002E66D8, 0x2B95E8, i32(self + 0xB4)));
}
DECOMP_PORT(002B95D8, 0)

// PlayerCarChoiceDestroy
static void decomp_002B95F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x4185D0;
    call(f_002B96E0, 0x2B9628, self + 0x108, 2);
    call(f_002B96E0, 0x2B9634, self + 0xE4, 2);
    call(f_002B96E0, 0x2B9640, self + 0xC0, 2);
    call(f_002A8800, 0x2B964C, self + 0xB0, 2);
    return tail(frame, f_002A8518, self, b);
}
DECOMP_PORT(002B95F8, 0)

// PlayerColumnBaseOpen
static void decomp_002B9668(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(self + 0x18) = 1;
    int32_t v8 = call(f_0028D570, 0x2B9688, self);
    int32_t v11 = page::top(self);
    i32(self + 0x20) = 1;
    i32(self + 0x1C) = v8;
    i32(self + 0x5C) = page::left(self);
    i32(self + 0x60) = v11 + page::height(self);
    i32(self + 0x68) = 0;
    i32(self + 0x64) = v11;
    return ret(v8);
}
DECOMP_PORT(002B9668, 0)

// PlayerColumnBaseDestroy
static void decomp_002B96C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x418390;
    return tail(f_002BA388, self, b);
}
DECOMP_PORT(002B96C8, 0)

// PlayerTextPageDestroy
static void decomp_002B96E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x418630;
    i32(self + 0x1C) = 0;
    i32(self + 0x18) = 0;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002B96E0, 0)

// PlayerPickOfPad
static void decomp_002B9700(void) {
    const int32_t self = arg(0);
    int32_t v1 = 0x3D7B18;
    if (i32(0x3D7B38) == 0) {
        v1 = 0x3D7B3C;
    } else {
        if (i32(0x3D7B18) == self) return ret(v1);
        v1 = 0x3D7B3C;
    }
    if (i32(v1 + 0x20) == 0) {
        v1 = 0x3D7B60;
    } else {
        if (i32(0x3D7B3C) == self) return ret(v1);
        v1 = 0x3D7B60;
    }
    if (i32(v1 + 0x20) == 0) {
        v1 = 0x3D7B84;
    } else {
        if (i32(0x3D7B60) == self) return ret(v1);
        v1 = 0x3D7B84;
    }
    if (i32(v1 + 0x20) == 0 || i32(0x3D7B84) != self) return ret(0);
    return ret(v1);
}
DECOMP_PORT(002B9700, 0)

// PlayerPickAt
static void decomp_002B9788(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7;
    int32_t v10;
    int32_t v12;
    int32_t v13;
    int32_t v15;
    v7 = 0;
    if (i32(0x3D7B38) != 0) {
        if (self == 0) {
            v10 = 0x3D7B18;
            return ret(v10);
        }
        v7 = 1;
    }
    v12 = 0x3D7B3C;
    if (i32(0x3D7B5C) != 0) {
        v13 = v7 == self;
        ++v7;
        if (v13 != 0) goto L2B97FC;
    }
    v12 = 0x3D7B60;
    if (i32(0x3D7B80) != 0) {
        v15 = v7 == self;
        ++v7;
        if (v15 != 0) goto L2B97FC;
    }
    v12 = 0x3D7B84;
    if (i32(0x3D7BA4) == 0 || v7 != self) {
        call(f_00331DF0, 0x2B9818, 0x417E98 /* "get_player_info: should have found entry %d/%d" */, self, menu_state::pick_count(), 0x3D7B38, 0x3D0000);
        v10 = 0;
        return ret(v10);
    }
L2B97FC:
    v10 = v12;
    return ret(v10);
}
DECOMP_PORT(002B9788, 0)

// PlayerPickCount
static void decomp_002B9828(void) {
    return ret(menu_state::pick_count());
}
DECOMP_PORT(002B9828, 0)

// PlayerPickFree
static void decomp_002B9838(void) {
    const int32_t self = arg(0);
    i32(self + 0x20) = 0;
    int32_t v3 = menu_state::pick_count();
    menu_state::pick_count() = v3 - 1;
    return ret(v3 - 1);
}
DECOMP_PORT(002B9838, 0)

// PlayerPickNew
static void decomp_002B9858(void) {
    Frame frame(0x10);
    int32_t v7;
    int32_t v8;
    if (i32(0x3D7B38) != 0) {
        if (i32(0x3D7B5C) != 0) {
            if (i32(0x3D7B80) != 0) {
                if (i32(0x3D7BA4) != 0) {
                    call(f_00331DF0, 0x2B98FC, 0x417E58 /* "alloc_player_info: should have found a free entry (%d/%d tak" */, menu_state::pick_count(), 4);
                    v8 = 0;
                    return ret(v8);
                }
                v7 = menu_state::pick_count();
                v8 = 0x3D7B84;
                i32(0x3D7BA4) = 1;
            } else {
                v7 = menu_state::pick_count();
                v8 = 0x3D7B60;
                i32(0x3D7B80) = 1;
            }
        } else {
            v7 = menu_state::pick_count();
            v8 = 0x3D7B3C;
            i32(0x3D7B5C) = 1;
        }
    } else {
        v7 = menu_state::pick_count();
        v8 = 0x3D7B18;
        i32(0x3D7B38) = 1;
    }
    menu_state::pick_count() = v7 + 1;
    return ret(v8);
}
DECOMP_PORT(002B9858, 0)

// PlayerPickOrder
static void decomp_002B9910(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self + 0x20) == 0) return ret(1);
    if (i32(b + 0x20) == 0) return ret(-1);
    return ret(i32(self) - i32(b));
}
DECOMP_PORT(002B9910, 0)

// PlayersMenuSetMode
static void decomp_002B9948(void) {
    const int32_t self = arg(0);
    i32(0x3D7AFC) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(002B9948, kDiffNoResult)

// PlayersReadyCheckGet
static void decomp_002B9958(void) {
    return ret(i32(0x3D7B04) == 0 ? 0 : 0x3D7AF8);
}
DECOMP_PORT(002B9958, 0)

// PlayersReadyCheckForget
static void decomp_002B9970(void) {
    i32(0x3D7B04) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(002B9970, kDiffNoResult)

// PlayersReadyCheckOff
static void decomp_002B9980(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0xC) = 0;
    return;
}
DECOMP_PORT(002B9980, 0)

// CarPicturePageDestroy2
static void decomp_002B9988(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x4155C0;
    i32(self + 0x2C) = 0;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002B9988, 0)

// CarChoiceInit2
static void decomp_002B99A0(void) {
    const int32_t self = arg(0);
    i32(self) = 0x4156A0;
    i32(self + 8) = 2;
    i32(self + 4) = 0x417E28 /* "UNSET" */;
    return ret(self);
}
DECOMP_PORT(002B99A0, 0)

// CarChoiceTake
static void decomp_002B9CF0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v36;
    int32_t v46;
    int32_t v52;
    int32_t v56;
    int32_t i = 0;
    int32_t v17 = i32(self + 0x1C);
    int32_t v23 = v17;
    if (i32(v17 * 0x6F4 + menu_state::cars() + 0x6F0) > 0) {
        int32_t v24 = i32(self + 0x20);
        for (;;) {
            v32 = b * i;
            int32_t j = 0;
            int32_t v35 = v23 * 0x6F4 + menu_state::cars();
            v36 = i32(v35 + 0x6F0);
            v46 = v35 + modulo(v36 + v32 + v24, v36) * 0x58 + 0x10;
            int32_t v47 = i32(v46 + 0x54);
            if (v47 > 0) {
                int32_t v49 = i32(self + 0x24);
                int32_t v50 = j + v49;
                for (;;) {
                    v52 = modulo(v50, v47);
                    v56 = v46 + v52 * 8 + 4;
                    ++j;
                    if (i32(v56 + 4) == 0) {
                        int32_t v62 = menu_state::cars();
                        i32(v56 + 4) = i32(self + 0x18);
                        i32(self + 0x24) = v52;
                        i32(self + 0x20) = modulo(v36 + v32 + v24, v36);
                        call(f_003A7C70, 0x2B9E60, self + 0x28, v62 + i32(self + 0x1C) * 0x6F4, 0x20);
                        call(f_003A7C70, 0x2B9E70, self + 0x49, i32(v46), 0x20);
                        call(f_003A7068, 0x2B9E88, self + 0x6A, 0x417CE8 /* "Paint %d" */, i32(self + 0x24) + 1);
                        call(f_002A8EF0, 0x2B9E94, self + 0x8C, self + 0x28);
                        call(f_002A8EF0, 0x2B9EA0, self + 0x98, self + 0x49);
                        const Shown widget(19, self), model(20, v46);  // src/arcade_mod_badges.cpp marks the paints of a mod car
                        return ret(call(f_002A8EF0, 0x2B9EAC, self + 0xA4, self + 0x6A));
                    }
                    v50 = j + v49;
                    if (j >= v47) break;
                }
            }
            ++i;
            v23 = v17;
            if (i >= i32(v17 * 0x6F4 + menu_state::cars() + 0x6F0)) break;
        }
    }
    return tail(frame, f_00331DF0, 0x417CF8 /* "CarChooseWidget::take: can't find a free car/chassis combina" */, menu_state::cars() + v17 * 0x6F4, 0x3D0000, v23);
}
DECOMP_PORT(002B9CF0, 0)

// CarChoiceNextCarOfClass
static void decomp_002B9ED0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2B9EE4, self);
    int32_t v21 = i32(i32(self + 0x1C) * 0x6F4 + menu_state::cars() + 0x6F0);
    i32(self + 0x24) = 0;
    i32(self + 0x20) = modulo(i32(self + 0x20) + v21 - 1, v21);
    return tail(frame, f_002A7E38, self, -1);
}
DECOMP_PORT(002B9ED0, 0)

// CarChoicePreviousCarOfClass
static void decomp_002B9F38(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2B9F4C, self);
    int32_t v22 = i32(i32(self + 0x1C) * 0x6F4 + menu_state::cars() + 0x6F0);
    i32(self + 0x24) = 0;
    i32(self + 0x20) = modulo(i32(self + 0x20) + 1, v22);
    return tail(frame, f_002A7E38, self, 1);
}
DECOMP_PORT(002B9F38, 0)

// CarChoicePreviousClass3
static void decomp_002B9F98(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2B9FAC, self);
    int32_t v9 = i32(self + 0x1C);
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x1C) = v9 + 3 - ((-1 < v9 + 3 ? v9 + 3 : v9 + 6) >> 2) * 4;
    return tail(frame, f_002A7E38, self, 1);
}
DECOMP_PORT(002B9F98, 0)

// CarChoiceNextClass3
static void decomp_002B9FF8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2BA00C, self);
    int32_t v9 = i32(self + 0x1C);
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x1C) = v9 + 1 - ((-1 < v9 + 1 ? v9 + 1 : v9 + 4) >> 2) * 4;
    return tail(frame, f_002A7E38, self, 1);
}
DECOMP_PORT(002B9FF8, 0)

// CarChoiceFindDefaultCar
static void decomp_002BA058(void) {
    const int32_t self = arg(0);
    return tail(f_002A8360, self, i32(0x3D74E8));
}
DECOMP_PORT(002BA058, 0)

// CarChoicePageDestroy2
static void decomp_002BA068(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = menu_state::car_page_count();
    i32(self + 0x14) = 0x415620;
    menu_state::car_page_count() = v3 - 1;
    if (v3 == 1) call(f_002A8F40, 0x2BA0A8);
    call(f_002A8F28, 0x2BA0B4, self + 0xA4, 2);
    call(f_002A8F28, 0x2BA0C0, self + 0x98, 2);
    call(f_002A8F28, 0x2BA0CC, self + 0x8C, 2);
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002BA068, 0)

// ReadyCheckDestroy
static void decomp_002BA0E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x418778;
    if ((b & 1) == 0) return ret(0x418778);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002BA0E8, 0)

// DriverChoiceDestroy2
static void decomp_002BA110(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v29;
    i32(self) = 0x415680;
    int32_t i = 0;
    if (menu_state::nickname_choice_count() > 0) {
        for (;;) {
            v17 = i * 4;
            if (i32(v17 + 0x3D74F0) == self) {
                int32_t v20 = menu_state::nickname_choice_count();
                menu_state::nickname_choice_count() = v20 - 1;
                call(f_003A5ECC, 0x2BA184, v17 + 0x3D74F0, v17 + 0x3D74F4, (v20 - 1 - i) * 4);
                v29 = self;
                return tail(frame, f_00279648, v29, b);
            }
            ++i;
            if (i >= menu_state::nickname_choice_count()) break;
        }
    }
    v29 = self;
    return tail(frame, f_00279648, v29, b);
}
DECOMP_PORT(002BA110, 0)

// MotionTimerInit
static void decomp_002BA1C0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    f32(self + 4) = 1.0f;
    f32(self) = 1.0f / x0;
    return ret(self);
}
DECOMP_PORT(002BA1C0, kDiffNoResult)

// SlidingGroupUpdate
static void decomp_002BA1E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v18;
    int32_t v7 = sliding_group::is_hidden(self);
    if (v7 == sliding_group::was_hidden(self)) {
        v18 = sliding_group::has_jump(self);
    } else {
        if (v7 != 0) {
            call(f_00271420, 0x2BA224, sliding_group::group(self));
            v13 = sliding_group::is_hidden(self);
        } else {
            call(f_00271490, 0x2BA214, sliding_group::group(self));
            v13 = sliding_group::is_hidden(self);
        }
        sliding_group::was_hidden(self) = v13;
        v18 = sliding_group::has_jump(self);
    }
    if (v18 != 0) {
        int32_t v20 = sliding_group::jump_left(self);
        int32_t v21 = sliding_group::jump_top(self);
        sliding_group::to_left(self) = v20;
        sliding_group::from_left(self) = v20;
        sliding_group::to_top(self) = v21;
        sliding_group::from_top(self) = v21;
        call(f_002715E0, 0x2BA268, sliding_group::group(self), v20 - page::left(self), v21 - page::top(self));
        call(f_002BBD98, 0x2BA270, self + 0x38);
        sliding_group::has_jump(self) = 0;
    }
    if (sliding_group::has_next(self) != 0) {
        sliding_group::from_left(self) = page::left(self);
        sliding_group::from_top(self) = page::top(self);
        sliding_group::to_left(self) = sliding_group::next_left(self);
        sliding_group::to_top(self) = sliding_group::next_top(self);
        call(f_002BBD90, 0x2BA2A4, self + 0x38);
        sliding_group::has_next(self) = 0;
    }
    call(f_002BBD58, 0x2BA2B0, self + 0x38);
    Num r50 = call_f(f_002BBD38, 0x2BA2B8, self + 0x38);
    Num r52 = to_float(sliding_group::from_left(self));
    Num r58 = to_float(sliding_group::from_top(self));
    call(f_002715E0, 0x2BA318, sliding_group::group(self), to_int(r52 + (to_float(sliding_group::to_left(self)) - r52) * r50) - page::left(self), to_int(r58 + (to_float(sliding_group::to_top(self)) - r58) * r50) - page::top(self));
    int32_t v77 = sliding_group::is_moving(self);
    if (v77 != 0) {
        v77 = 1;
        if (call(f_002BBD08, 0x2BA32C, self + 0x38) != 0) {
            sliding_group::is_moving(self) = 0;
            sliding_group::is_hidden(self) = v77;
        }
    }
    return ret(v77);
}
DECOMP_PORT(002BA1E0, 0)

// SlidingGroupClose
static void decomp_002BA350(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    sliding_group::is_open(self) = 0;
    return;
}
DECOMP_PORT(002BA350, 0)

// SlidingGroupOpen
static void decomp_002BA358(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    sliding_group::is_open(self) = 1;
    int32_t v7 = call(f_0028D570, 0x2BA374, self);
    sliding_group::group(self) = v7;
    return ret(v7);
}
DECOMP_PORT(002BA358, 0)

// SlidingGroupDestroy
static void decomp_002BA388(void) {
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
DECOMP_PORT(002BA388, 0)

// ChoiceDestroy5
static void decomp_002BA3B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410C48;
    if ((b & 1) == 0) return ret(0x410C48);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002BA3B8, 0)

// MenuPlayersUnusedZero1
static void decomp_002BA3E0(void) {
    return ret(0);
}
DECOMP_PORT(002BA3E0, 0)

// MenuPlayersUnusedZero2
static void decomp_002BA3E8(void) {
    return ret(0);
}
DECOMP_PORT(002BA3E8, 0)

// MenuPlayersUnusedZero3
static void decomp_002BA3F0(void) {
    return ret(0);
}
DECOMP_PORT(002BA3F0, 0)

// MenuPlayersUnusedNothing1
static void decomp_002BA3F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA3F8, 0)

// MenuPlayersUnusedNothing2
static void decomp_002BA400(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA400, 0)

// MenuPlayersUnusedNothing3
static void decomp_002BA408(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA408, 0)

// MenuPlayersUnusedNothing4
static void decomp_002BA410(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA410, 0)

// MenuPlayersUnusedNothing5
static void decomp_002BA418(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA418, 0)

// MenuPlayersUnusedNothing6
static void decomp_002BA420(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA420, 0)

// MenuPlayersUnusedNothing7
static void decomp_002BA428(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA428, 0)

// MenuPlayersUnusedNothing8
static void decomp_002BA430(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA430, 0)

// MenuPlayersUnusedNothing9
static void decomp_002BA438(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA438, 0)

// MenuPlayersUnusedNothing10
static void decomp_002BA440(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA440, 0)

// MenuPlayersUnusedNothing11
static void decomp_002BA448(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA448, 0)

// MenuPlayersUnusedNothing12
static void decomp_002BA450(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA450, 0)

// MenuPlayersUnusedRedraw1
static void decomp_002BA458(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002BA458, 0)

// MenuPlayersUnusedNothing13
static void decomp_002BA460(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA460, 0)

// MenuPlayersUnusedNothing14
static void decomp_002BA468(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BA468, 0)

// PageDestroy9
static void decomp_002BA470(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002BA470, 0)

// PlayerCarColumnAllReady
static void decomp_002BA498(void) {
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v10;
    int32_t v0 = 0;
    if (i32(self + 0x48) != 0) {
        v0 = 1;
        if (i32(self + 0x4C) == 0) return ret(0);
    }
    if (i32(self + 0x274) == 0) {
        v8 = i32(self + 0x4A0);
    } else {
        ++v0;
        if (i32(self + 0x278) == 0) return ret(0);
        v8 = i32(self + 0x4A0);
    }
    if (v8 == 0) {
        v10 = i32(self + 0x6CC);
    } else {
        ++v0;
        if (i32(self + 0x4A4) == 0) return ret(0);
        v10 = i32(self + 0x6CC);
    }
    int32_t v12 = v0 < 2;
    if (v10 != 0) {
        int32_t v14 = v0 + 1;
        if (i32(self + 0x6D0) == 0) return ret(0);
        v12 = v14 < 2;
    }
    return ret(v12 ^ 1);
    return ret(0);
}
DECOMP_PORT(002BA498, 0)

// PlayerCarColumnReset
static void decomp_002BA518(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b + 4) = 0;
    int32_t v12 = i32(self + 0x3C);
    int32_t v13 = i32(self + 0x38);
    int32_t v17 = i32(self + 0x44);
    i32(b) = 0;
    i32(b + 0x1AC) = 1;
    i32(b + 0x1C0) = v17;
    i32(b + 0x1C4) = 1;
    i32(b + 0x1BC) = v13 + i32(b + 8) * v12;
    int32_t v19 = call(f_002A8508, 0x2BA56C, b + 0xC);
    i32(b + 0xC4) = 0;
    return ret(v19);
}
DECOMP_PORT(002BA518, kDiffNoResult)

// PlayerCarColumnJoin
static void decomp_002BA580(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v64;
    int32_t v69;
    int32_t v74;
    int32_t v15;
    int32_t v19;
    int32_t v81;
    int32_t v84;
    int32_t v25;
    int32_t v30;
    int32_t v95;
    int32_t v32;
    int32_t v96;
    int32_t v100;
    int32_t v37;
    int32_t v39;
    int32_t v40;
    int32_t v43;
    int32_t v48;
    int32_t v53;
    int32_t v54;
    i32(b) = 1;
    v15 = 0;
    i32(b + 4) = 0;
    call(f_002A8508, 0x2BA5C0, b + 0xC);
    i32(b + 0xC4) = 1;
    v19 = call(f_002E66F8, 0x2BA5C8);
    v25 = menu_state::nickname_choice_count();
    for (;;) {
        v30 = 0;
        v32 = i32(b + 0xC0) + v19 + v15;
        i32(b + 0xC0) = modulo(v32, v19);
        v37 = 0;
        if (menu_state::nickname_choice_count() <= 0) break;
        v39 = v25 & 3;
        v40 = 0x3D74F0;
        if (v25 > 0) {
            if (v39 == 0) {
                v54 = i32(v40);
                goto L2BA6EC;
            }
            if (v39 < 2) {
                v53 = i32(v40);
                goto L2BA6AC;
            }
            if (v39 < 3) {
                v48 = i32(v40);
            } else {
                v43 = i32(0x3D74F0);
                if (v43 == 0) {
                    v40 += 4;
                } else {
                    v40 += 4;
                    if (v43 != b + 0xBC && i32(v43 + 8) != 0) v37 = i32(v43 + 4) == modulo(v32, v19);
                }
                ++v30;
                v48 = i32(v40);
            }
            if (v48 == 0) {
                v40 += 4;
            } else {
                v40 += 4;
                if (v48 != b + 0xBC && i32(v48 + 8) != 0) v37 = i32(v48 + 4) == i32(b + 0xC0) ? 1 : v37;
            }
            ++v30;
        }
        v53 = i32(v40);
L2BA6AC:
        if (v53 == 0) {
            ++v30;
        } else {
            ++v30;
            if (v53 != b + 0xBC && i32(v53 + 8) != 0) v37 = i32(v53 + 4) == i32(b + 0xC0) ? 1 : v37;
        }
        v40 += 4;
        if (v30 >= v25) goto L2BA7B4;
L2BA6E8:
        for (;;) {
            v54 = i32(v40);
            break;
        }
L2BA6EC:
        if (v54 == 0) {
            v64 = i32(v40 + 4);
        } else if (v54 == b + 0xBC) {
            v64 = i32(v40 + 4);
        } else if (i32(v54 + 8) == 0) {
            v64 = i32(v40 + 4);
        } else {
            v37 = i32(v54 + 4) == i32(b + 0xC0) ? 1 : v37;
            v64 = i32(v40 + 4);
        }
        if (v64 == 0) {
            v69 = i32(v40 + 8);
        } else if (v64 == b + 0xBC) {
            v69 = i32(v40 + 8);
        } else if (i32(v64 + 8) == 0) {
            v69 = i32(v40 + 8);
        } else {
            v37 = i32(v64 + 4) == i32(b + 0xC0) ? 1 : v37;
            v69 = i32(v40 + 8);
        }
        if (v69 == 0) {
            v74 = i32(v40 + 0xC);
        } else if (v69 == b + 0xBC) {
            v74 = i32(v40 + 0xC);
        } else if (i32(v69 + 8) == 0) {
            v74 = i32(v40 + 0xC);
        } else {
            v37 = i32(v69 + 4) == i32(b + 0xC0) ? 1 : v37;
            v74 = i32(v40 + 0xC);
        }
        if (v74 == 0) {
            v30 += 4;
        } else {
            v30 += 4;
            if (v74 != b + 0xBC && i32(v74 + 8) != 0) v37 = i32(v74 + 4) == i32(b + 0xC0) ? 1 : v37;
        }
        v40 += 0x10;
        if (v30 < v25) goto L2BA6E8;
L2BA7B4:
        v15 = v15 == 0 ? 1 : v15;
        if (v37 == 0) break;
    }
    v81 = i32(self + 0x3C);
    v84 = i32(self + 0x38);
    i32(b + 0x1B4) = i32(self + 0x44);
    i32(b + 0x1B0) = v84 + i32(b + 8) * v81;
    v95 = i32(self + 0x3C);
    v96 = i32(self + 0x38);
    v100 = i32(self + 0x40);
    i32(b + 0x1C4) = 1;
    i32(b + 0x1AC) = 0;
    i32(b + 0x1B8) = 1;
    i32(b + 0x18C) = 0;
    i32(b + 0x1C0) = v100;
    i32(b + 0x1BC) = v96 + i32(b + 8) * v95;
    return ret(v100);
}
DECOMP_PORT(002BA580, kDiffNoResult)

// PlayerCarColumnBegin
static void decomp_002BA830(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v64;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v75;
    int32_t v77;
    int32_t v14;
    int32_t v15;
    int32_t v79;
    int32_t v80;
    int32_t v82;
    int32_t v84;
    int32_t v86;
    int32_t v87;
    int32_t v47;
    int32_t v49;
    int32_t v50;
    int32_t v51;
    int32_t v53;
    int32_t v61;
    int32_t v63;
    v14 = page::width(self);
    v15 = page::top(self);
    i32(self + 0x38) = page::left(self);
    i32(self + 0x3C) = (-1 < v14 ? v14 : v14 + 3) >> 2;
    i32(self + 0x44) = v15 - 0xA - page::height(self);
    i32(self + 0x40) = v15;
    i32(self + 0x20) = call(f_00335110, 0x2BA89C);
    i32(self + 0x24) = call(f_003356D0, 0x2BA8A8, 0);
    i32(self + 0x28) = call(f_003356D0, 0x2BA8B4, 1);
    i32(self + 0x2C) = call(f_003356D0, 0x2BA8C0, 2);
    i32(self + 0x30) = call(f_003356D0, 0x2BA8CC, 3);
    i32(self + 0x34) = call(f_003356D0, 0x2BA8D8, 4);
    v47 = 0;
    v49 = self + 0x9D;
    v50 = self + 0x254;
    v51 = self + 0x54;
    for (;;) {
        i32(v50 - 0x20C) = 0;
        i32(v50 - 0x208) = 0;
        i32(v50 - 0xA8) = v51;
        i32(v50 - 8) = v51;
        i32(v50 + 0x18) = v51;
        v53 = call(f_0012C898, 0x2BA90C, v49);
        if (v53 == 0) {
            i32(v49 + 0x1D3) = 0;
        } else {
            i32(v49 + 0x1D3) = i32(v53 + 0x10) != 0;
        }
        i32(v49 - 0x4D) = v47;
        v61 = v49 + 0x22C;
        i32(v49 + 0x137) = 1;
        i32(v50 + 0x244) = v51 + 0x22C;
        v63 = v47 + 1;
        i32(v50 + 0x20) = 0;
        i32(v50 + 0x24) = 0;
        i32(v50 + 0x184) = v51 + 0x22C;
        i32(v50 + 0x224) = v51 + 0x22C;
        v64 = call(f_0012C898, 0x2BA958, v61);
        if (v64 == 0) {
            i32(v61 + 0x1D3) = 0;
        } else {
            i32(v61 + 0x1D3) = i32(v64 + 0x10) != 0;
        }
        v47 += 2;
        i32(v61 - 0x4D) = v63;
        i32(v61 + 0x137) = 1;
        v49 += 0x458;
        v50 += 0x458;
        v51 += 0x458;
        if ((uint32_t)v47 >= (uint32_t)4) {
            v72 = 0x3D7B18;
            v73 = menu_state::pick_count();
            v74 = 0;
            if (v73 > 0) {
                v75 = v72;
                v77 = 0;
                for (;;) {
                    v79 = v74 + 1;
                    if (i32(v75 + 0x20) != 0) {
                        v77 = 1;
                        if (v74 == 0) {
                            v80 = v75;
                            goto L2BAA28;
                        }
                    }
                    v80 = v75 + 0x24;
                    if (i32(v80 + 0x20) == 0) {
                        v80 = v75 + 0x48;
                    } else {
                        v82 = v77 == v74;
                        ++v77;
                        if (v82 != 0) goto L2BAA28;
                        v80 = v75 + 0x48;
                    }
                    if (i32(v80 + 0x20) == 0) {
                        v80 = v75 + 0x6C;
                    } else {
                        v84 = v77 == v74;
                        ++v77;
                        if (v84 != 0) goto L2BAA28;
                        v80 = v75 + 0x6C;
                    }
                    if (i32(v80 + 0x20) == 0) {
                        v87 = i32(v75 + 0x90);
                    } else {
                        v86 = self;
                        if (v77 == v74) goto L2BAA2C;
                        v87 = i32(v75 + 0x90);
                    }
                    call(f_00331DF0, 0x2BAA24, 0x417E98 /* "get_player_info: should have found entry %d/%d" */, v74, v87);
                    v80 = 0;
L2BAA28:
                    v86 = self;
L2BAA2C:
                    v74 = v79;
                    call(f_002BBF90, 0x2BAA34, v86, v80);
                    v72 = v74 < v73;
                    v77 = 0;
                    if (v72 == 0) break;
                }
            }
            i32(self + 0x1C) = 0;
            i32(self + 0x18) = 0;
            return ret(v72);
        }
    }
}
DECOMP_PORT(002BA830, 0)

// PlayerCarColumnPadOf
static void decomp_002BAA78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self + 0x20) != 0) return ret(3 >= b ? b : -1);
    if ((uint32_t)b < (uint32_t)2) return ret(b * 4);
    return ret(-1);
}
DECOMP_PORT(002BAA78, 0)

// PlayerCarColumnOfPad
static void decomp_002BAAB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self + 0x20) != 0) return ret(3 >= b ? b : -1);
    if ((b & 3) == 0) return ret((-1 < b ? b : b + 3) >> 2);
    return ret(-1);
}
DECOMP_PORT(002BAAB0, 0)

// PlayersReadyCheckTake
static void decomp_002BAAF8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    if (i32(self + 0x18) == 0) {
        v10 = 0;
    } else {
        i32(b) = i32(self + 0x1C);
        call(f_002BBDC0, 0x2BAB18, self);
        v10 = 1;
    }
    return ret(v10);
}
DECOMP_PORT(002BAAF8, 0)

// PlayerJoinPageUpdate
static void decomp_002BAB28(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = call(f_0012C898, 0x2BAB44, i32(self + 0x18) + 0x49);
    if (v8 == 0) {
        i32(self + 0x1C) = 0;
    } else {
        v8 = i32(v8 + 0x10) != 0;
        i32(self + 0x1C) = v8;
    }
    return ret(v8);
}
DECOMP_PORT(002BAB28, 0)

// PlayerCarLockerDraw
static void decomp_002BAB68(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v12 = call(f_0012CD10, 0x2BAB94, i32(self + 0x18) + 0x49);
    if (v12 == 0) {
        call(f_0034F760, 0x2BABA4);
        call(f_0034DFE0, 0x2BABB4, 4);
        call(f_0034DFE0, 0x2BABBC, 8);
        call(f_002979A8, 0x2BABD0, frame.sp, frame.sp + 4, page::left(self), page::top(self));
        Num r37 = to_float(page::width(self));
        Num r40 = to_float(page::height(self));
        call(f_0011C278, 0x2BABFC, 0x7F7F7F7F, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), r37, r40);
        Num r53 = call_f(f_0029DD80, 0x2BAC08, i32(self + 0x1C), 0);
        Num r55 = f32(frame.sp);
        Num r63 = call_f(f_0029DC50, 0x2BAC28, i32(self + 0x1C), 0);
        call(f_0029CA40, 0x2BAC50, i32(self + 0x1C), 0, Num(r55 + r37 * 0.5f - r53 * 0.5f), Num(f32(frame.sp + 4) - r40 * 0.5f + r63 * 0.5f), Num(0.0f));
        v12 = call(f_0034F710, 0x2BAC58);
    }
    return ret(v12);
}
DECOMP_PORT(002BAB68, 0)

// GrowingLinePageDraw
static void decomp_002BAC78(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0x1C);
    if (v7 != 0 || !(f32(self + 0x20) < 0.001f)) {
        int32_t v16 = page::left(self);
        int32_t v18 = page::top(self);
        f32(frame.sp) = 0.0f;
        f32(frame.sp + 4) = 0.0f;
        call(f_002979A8, 0x2BACDC, frame.sp, frame.sp + 4, v16, v18);
        Num r26 = f32(self + 0xC);
        Num r36 = to_float(page::width(self)) + f32(i32(0x3CD0CC) + 0x3C);
        int32_t v46 = i32(self + 0x18);
        Num r52 = f32(frame.sp) - r36 * 0.5f;
        Num r53 = (r36 - 3.0f) * max(0.0f, min(f32(self + 0x20), 1.0f)) + 3.0f;
        f32(frame.sp) = r52;
        v7 = call(f_0029CB50, 0x2BAD7C, v46, 0, -1, r52, Num(f32(frame.sp + 4)), r53, Num(to_float(bits_of(r26))), Num(max(0.0f, min((r53 - r36) / -r36, 1.0f))), Num(0.0f), Num(1.0f), Num(1.0f));
    }
    return ret(v7);
}
DECOMP_PORT(002BAC78, 0)

// GrowingLinePageUpdate
static void decomp_002BAD90(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r16;
    Num r18;
    int32_t v7;
    Num r9;
    Num r13;
    if (i32(self + 0x1C) != 0) {
        call(f_002718F8, 0x2BADE0);
        v7 = result();
        r18 = result_f();
        r13 = r18 * 5.0f;
        r16 = min(1.0f, f32(self + 0x20) + r13);
    } else {
        call(f_002718F8, 0x2BADB4);
        v7 = result();
        r9 = result_f();
        r13 = r9 * 5.0f;
        r16 = max(0.0f, f32(self + 0x20) - r13);
    }
    f32(self + 0x20) = r16;
    return ret_f(r13, v7);
}
DECOMP_PORT(002BAD90, kDiffFloatRet)

// PlayerCarChoiceUpdate
static void decomp_002BAE18(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v19;
    int32_t v20;
    int32_t v8 = call(f_002E66D8, 0x2BAE34, i32(self + 0xB4));
    if (call(f_003A7648, 0x2BAE48, v8, 0x417A48 /* "The Widowmaker" */) != 0) {
        if (call(f_003A7648, 0x2BAE68, v8, 0x417A60 /* "Wrong Way Willy" */) != 0) {
            if (call(f_003A7648, 0x2BAE88, v8, 0x417A80 /* "Knucklehead" */) != 0) {
                v19 = call(f_003A7AB8, 0x2BAEAC, v8, 0x417A98 /* "The " */, 4);
                v20 = v19 == 0 ? v8 + 4 : v8;
            } else {
                v19 = 0x410000;
                v20 = 0x417A90 /* "K-Head" */;
            }
        } else {
            v19 = 0x410000;
            v20 = 0x417A70 /* "W W Willy" */;
        }
    } else {
        v19 = 0x410000;
        v20 = 0x417A58 /* "W-Maker" */;
    }
    i32(self + 0x124) = v20;
    return ret(v19);
}
DECOMP_PORT(002BAE18, 0)

// PlayerCarChoiceKey
static void decomp_002BAED0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3;
    int32_t v131;
    int32_t v133;
    int32_t v134;
    int32_t v137;
    int32_t v142;
    int32_t v15;
    int32_t v17;
    int32_t v147;
    int32_t v148;
    int32_t v30;
    int32_t v158;
    int32_t v163;
    int32_t v36;
    int32_t v38;
    int32_t v168;
    int32_t v41;
    int32_t v43;
    int32_t v48;
    int32_t v50;
    int32_t v51;
    int32_t v54;
    int32_t v59;
    int32_t v64;
    int32_t v65;
    int32_t v75;
    int32_t v80;
    int32_t v85;
    int32_t v99;
    int32_t v100;
    int32_t v113;
    int32_t v119;
    int32_t v121;
    int32_t v124;
    int32_t v126;
    v3 = b & 0xFFFF;
    if (v3 == 0x126) {
        v99 = i32(self + 0xBC) + 2;
    } else {
        if (v3 >= 0x127) {
            if (v3 == 0x127) {
                v100 = i32(self + 0xBC);
                if (v100 == 0) {
                    call(f_002A8300, 0x2BB1A8, self);
                    goto L2BB3CC;
                }
                if (v100 == 1) {
                    call(f_002A8240, 0x2BB1C0, self);
                    goto L2BB3CC;
                }
                if (v100 != 2) goto L2BB3CC;
                v113 = call(f_002E66F8, 0x2BB1D8);
                v119 = menu_state::nickname_choice_count();
                v121 = 1;
                for (;;) {
                    v124 = 0;
                    v126 = i32(self + 0xB4) + v113 + v121;
                    i32(self + 0xB4) = modulo(v126, v113);
                    v131 = 0;
                    if (menu_state::nickname_choice_count() <= 0) goto L2BB3CC;
                    v133 = v119 & 3;
                    v134 = 0x3D74F0;
                    if (v119 > 0) {
                        if (v133 == 0) {
                            v148 = i32(v134);
                            goto L2BB2FC;
                        }
                        if (v133 < 2) {
                            v147 = i32(v134);
                            goto L2BB2BC;
                        }
                        if (v133 < 3) {
                            v142 = i32(v134);
                        } else {
                            v137 = i32(0x3D74F0);
                            if (v137 == 0) {
                                v134 += 4;
                            } else {
                                v134 += 4;
                                if (v137 != self + 0xB0 && i32(v137 + 8) != 0) v131 = i32(v137 + 4) == modulo(v126, v113);
                            }
                            ++v124;
                            v142 = i32(v134);
                        }
                        if (v142 == 0) {
                            v134 += 4;
                        } else {
                            v134 += 4;
                            if (v142 != self + 0xB0 && i32(v142 + 8) != 0) v131 = i32(v142 + 4) == i32(self + 0xB4) ? 1 : v131;
                        }
                        ++v124;
                    }
                    v147 = i32(v134);
L2BB2BC:
                    if (v147 == 0) {
                        ++v124;
                    } else {
                        ++v124;
                        if (v147 != self + 0xB0 && i32(v147 + 8) != 0) v131 = i32(v147 + 4) == i32(self + 0xB4) ? 1 : v131;
                    }
                    v134 += 4;
                    if (v124 >= v119) goto L2BB3C4;
L2BB2F8:
                    for (;;) {
                        v148 = i32(v134);
                        break;
                    }
L2BB2FC:
                    if (v148 == 0) {
                        v158 = i32(v134 + 4);
                    } else if (v148 == self + 0xB0) {
                        v158 = i32(v134 + 4);
                    } else if (i32(v148 + 8) == 0) {
                        v158 = i32(v134 + 4);
                    } else {
                        v131 = i32(v148 + 4) == i32(self + 0xB4) ? 1 : v131;
                        v158 = i32(v134 + 4);
                    }
                    if (v158 == 0) {
                        v163 = i32(v134 + 8);
                    } else if (v158 == self + 0xB0) {
                        v163 = i32(v134 + 8);
                    } else if (i32(v158 + 8) == 0) {
                        v163 = i32(v134 + 8);
                    } else {
                        v131 = i32(v158 + 4) == i32(self + 0xB4) ? 1 : v131;
                        v163 = i32(v134 + 8);
                    }
                    if (v163 == 0) {
                        v168 = i32(v134 + 0xC);
                    } else if (v163 == self + 0xB0) {
                        v168 = i32(v134 + 0xC);
                    } else if (i32(v163 + 8) == 0) {
                        v168 = i32(v134 + 0xC);
                    } else {
                        v131 = i32(v163 + 4) == i32(self + 0xB4) ? 1 : v131;
                        v168 = i32(v134 + 0xC);
                    }
                    if (v168 == 0) {
                        v124 += 4;
                    } else {
                        v124 += 4;
                        if (v168 != self + 0xB0 && i32(v168 + 8) != 0) v131 = i32(v168 + 4) == i32(self + 0xB4) ? 1 : v131;
                    }
                    v134 += 0x10;
                    if (v124 < v119) goto L2BB2F8;
L2BB3C4:
                    v121 = v121 == 0 ? 1 : v121;
                    if (v131 == 0) goto L2BB3CC;
                }
            } else {
                v15 = 0;
                if (v3 != 0x128) return ret(v15);
                v99 = i32(self + 0xBC) + 1;
            }
        } else {
            v15 = 0;
            if (v3 != 0x125) return ret(v15);
            v17 = i32(self + 0xBC);
            if (v17 == 0) {
                call(f_002A82A0, 0x2BAF6C, self);
                goto L2BB3CC;
            }
            if (v17 == 1) {
                call(f_002A81D8, 0x2BAF84, self);
                goto L2BB3CC;
            }
            if (v17 != 2) goto L2BB3CC;
            v30 = call(f_002E66F8, 0x2BAF9C);
            v36 = menu_state::nickname_choice_count();
            v38 = -1;
            for (;;) {
                v41 = 0;
                v43 = i32(self + 0xB4) + v30 + v38;
                i32(self + 0xB4) = modulo(v43, v30);
                v48 = 0;
                if (menu_state::nickname_choice_count() <= 0) goto L2BB3CC;
                v50 = v36 & 3;
                v51 = 0x3D74F0;
                if (v36 > 0) {
                    if (v50 == 0) {
                        v65 = i32(v51);
                        goto L2BB0BC;
                    }
                    if (v50 < 2) {
                        v64 = i32(v51);
                        goto L2BB07C;
                    }
                    if (v50 < 3) {
                        v59 = i32(v51);
                    } else {
                        v54 = i32(0x3D74F0);
                        if (v54 == 0) {
                            v51 += 4;
                        } else {
                            v51 += 4;
                            if (v54 != self + 0xB0 && i32(v54 + 8) != 0) v48 = i32(v54 + 4) == modulo(v43, v30);
                        }
                        ++v41;
                        v59 = i32(v51);
                    }
                    if (v59 == 0) {
                        v51 += 4;
                    } else {
                        v51 += 4;
                        if (v59 != self + 0xB0 && i32(v59 + 8) != 0) v48 = i32(v59 + 4) == i32(self + 0xB4) ? 1 : v48;
                    }
                    ++v41;
                }
                v64 = i32(v51);
L2BB07C:
                if (v64 == 0) {
                    ++v41;
                } else {
                    ++v41;
                    if (v64 != self + 0xB0 && i32(v64 + 8) != 0) v48 = i32(v64 + 4) == i32(self + 0xB4) ? 1 : v48;
                }
                v51 += 4;
                if (v41 >= v36) goto L2BB184;
L2BB0B8:
                for (;;) {
                    v65 = i32(v51);
                    break;
                }
L2BB0BC:
                if (v65 == 0) {
                    v75 = i32(v51 + 4);
                } else if (v65 == self + 0xB0) {
                    v75 = i32(v51 + 4);
                } else if (i32(v65 + 8) == 0) {
                    v75 = i32(v51 + 4);
                } else {
                    v48 = i32(v65 + 4) == i32(self + 0xB4) ? 1 : v48;
                    v75 = i32(v51 + 4);
                }
                if (v75 == 0) {
                    v80 = i32(v51 + 8);
                } else if (v75 == self + 0xB0) {
                    v80 = i32(v51 + 8);
                } else if (i32(v75 + 8) == 0) {
                    v80 = i32(v51 + 8);
                } else {
                    v48 = i32(v75 + 4) == i32(self + 0xB4) ? 1 : v48;
                    v80 = i32(v51 + 8);
                }
                if (v80 == 0) {
                    v85 = i32(v51 + 0xC);
                } else if (v80 == self + 0xB0) {
                    v85 = i32(v51 + 0xC);
                } else if (i32(v80 + 8) == 0) {
                    v85 = i32(v51 + 0xC);
                } else {
                    v48 = i32(v80 + 4) == i32(self + 0xB4) ? 1 : v48;
                    v85 = i32(v51 + 0xC);
                }
                if (v85 == 0) {
                    v41 += 4;
                } else {
                    v41 += 4;
                    if (v85 != self + 0xB0 && i32(v85 + 8) != 0) v48 = i32(v85 + 4) == i32(self + 0xB4) ? 1 : v48;
                }
                v51 += 0x10;
                if (v41 < v36) goto L2BB0B8;
L2BB184:
                v38 = v38 == 0 ? 1 : v38;
                if (v48 == 0) goto L2BB3CC;
            }
        }
    }
    i32(self + 0xBC) = modulo(v99, 3);
L2BB3CC:
    call(f_002B9580, 0x2BB3D4, self);
    v15 = 1;
    return ret(v15);
}
DECOMP_PORT(002BAED0, 0)

// PlayerTextPageDraw
static void decomp_002BB3F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = i32(self + 0x18);
    int32_t v10 = page::left(self);
    int32_t v11 = page::top(self);
    int32_t v13 = page::width(self);
    int32_t v14 = page::height(self);
    int32_t v15 = i32(self + 0x1C);
    i32(frame.sp) = 0;
    return ret(call(f_002934F0, 0x2BB430, 0, v10, v11, 0, v13, v14, v15, v9 != 0));
}
DECOMP_PORT(002BB3F0, 0)

// PlayersReadyCheckCheck
static void decomp_002BB440(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v39;
    int32_t v44;
    int32_t v17;
    int32_t i;
    int32_t v24;
    if (i32(self + 4) == 0) {
        v17 = i32(self + 8);
    } else {
        if (call(f_002CE1A0, 0x2BB474) == 0) {
            i32(self + 0xC) = 2;
            goto L2BB4EC;
        }
        v17 = i32(self + 8);
    }
    if (v17 != 0 && call(f_00335110, 0x2BB49C) == 0) {
        i32(self + 0xC) = 3;
    } else {
        i = 0;
        v24 = call(f_0013D460, 0x2BB4B4);
        for (;;) {
            if (i >= v24) break;
            v32 = call(f_0013D3C8, 0x2BB4D4, i);
            ++i;
            if (call(f_003356D0, 0x2BB4DC, v32) == 0) {
                i32(self + 0xC) = 3;
                break;
            }
        }
    }
L2BB4EC:
    v39 = i32(self + 0xC);
    i32(b) = -1;
    if (v39 == 1) {
        v44 = 0;
    } else {
        call(f_002A0B00, 0x2BB504);
        v44 = 1;
    }
    return ret(v44);
}
DECOMP_PORT(002BB440, 0)

// CarChoiceDraw
static void decomp_002BB530(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v39;
    call(f_002979A8, 0x2BB55C, frame.sp, frame.sp + 4, i32(self), i32(self + 4));
    int32_t v16 = i32(self + 0x2C);
    if (v16 == 0) {
        v39 = i32(self + 0x30);
    } else {
        call(f_002A8018, 0x2BB574);
        v39 = i32(i32(v16 + 0x1C) * 0x6F4 + menu_state::cars() + (i32(v16 + 0x24) * 8 + i32(v16 + 0x20) * 0x58) + 0x14);
    }
    return ret(call(f_0029D728, 0x2BB5DC, menu_state::car_picture(), v39, to_int(f32(frame.sp)), to_int(f32(frame.sp + 4)), i32(self + 8), i32(self + 0xC)));
}
DECOMP_PORT(002BB530, 0)

// CarPictureRelease
static void decomp_002BB5F8(void) {
    int32_t v1 = menu_state::car_picture_users();
    menu_state::car_picture_users() = v1 - 1;
    if (v1 != 1) return ret(v1 - 1);
    return tail(f_002A8C28);
}
DECOMP_PORT(002BB5F8, 0)

// CarPictureUse
static void decomp_002BB620(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v5 = menu_state::car_picture_users();
    if (v5 == 0) {
        call(f_002A8C58, 0x2BB648, self + 0x18);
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
DECOMP_PORT(002BB620, 0)

// ReadyFlagSetKind
static void decomp_002BB688(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 4) = b;
    return;
}
DECOMP_PORT(002BB688, 0)

// ReadyFlagSet
static void decomp_002BB690(void) {
    const int32_t self = arg(0);
    i32(self + 8) = 1;
    return ret(1);
}
DECOMP_PORT(002BB690, 0)

// ReadyFlagClear
static void decomp_002BB6A0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 8) = 0;
    return;
}
DECOMP_PORT(002BB6A0, 0)

// ReadyFlagGetKind
static void decomp_002BB6A8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(002BB6A8, 0)

// CarChoiceDestroy2
static void decomp_002BB6B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4156A0;
    return tail(f_00279648, self, b);
}
DECOMP_PORT(002BB6B0, 0)

// CarChoiceTableFree
static void decomp_002BB6C8(void) {
    int32_t v1 = menu_state::cars();
    if (v1 == 0) return ret(0x3D0000);
    return tail(f_0012DC38, v1);
}
DECOMP_PORT(002BB6C8, 0)

// CarChoiceGiveBackPaint
static void decomp_002BB6E8(void) {
    const int32_t self = arg(0);
    int32_t v13 = i32(self + 0x24);
    int32_t v19 = menu_state::cars() + i32(self + 0x1C) * 0x6F4 + i32(self + 0x20) * 0x58 + v13 * 8 + 0x14;
    if (i32(v19 + 4) != 0) i32(v19 + 4) = 0;
    return ret(v13 * 8 + 4);
}
DECOMP_PORT(002BB6E8, 0)

// MenuPlayersUnusedNothing15
static void decomp_002BB738(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BB738, 0)

// CarChoiceMouse
static void decomp_002BB740(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_002A8EF8, 0x2BB758, self + 0x8C);
    if (v7 == 0) {
        call(f_002A82A0, 0x2BB77C, self);
    } else if (v7 == 1) call(f_002A8300, 0x2BB78C, self);
    int32_t v21 = call(f_002A8EF8, 0x2BB794, self + 0x98);
    if (v21 == 0) {
        call(f_002A81D8, 0x2BB7B8, self);
    } else if (v21 == 1) call(f_002A8240, 0x2BB7C8, self);
    int32_t v35 = call(f_002A8EF8, 0x2BB7D0, self + 0xA4);
    if (v35 == 0) return tail(frame, f_002A80F8, self);
    if (v35 == 1) return tail(frame, f_002A8168, self);
    return ret(1);
}
DECOMP_PORT(002BB740, 0)

// CarChoicePreviousPaintAll
static void decomp_002BB818(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2BB82C, self);
    int32_t v27 = i32(i32(self + 0x1C) * 0x6F4 + menu_state::cars() + i32(self + 0x20) * 0x58 + 0x64);
    i32(self + 0x24) = modulo(i32(self + 0x24) + v27 - 1, v27);
    return tail(frame, f_002A7E38, self, 1);
}
DECOMP_PORT(002BB818, 0)

// CarChoiceNextPaintAll
static void decomp_002BB888(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2BB89C, self);
    i32(self + 0x24) = modulo(i32(self + 0x24) + 1, i32(i32(self + 0x1C) * 0x6F4 + menu_state::cars() + i32(self + 0x20) * 0x58 + 0x64));
    return tail(frame, f_002A7E38, self, 1);
}
DECOMP_PORT(002BB888, 0)

// CarChoiceTableReset
static void decomp_002BB8F8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3;
    int32_t v4;
    int32_t v6;
    int32_t i;
    int32_t v15;
    int32_t v17;
    int32_t v19;
    int32_t v22;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v35;
    int32_t v36;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    v3 = menu_state::cars();
    v4 = 0x10;
    v6 = 0;
    i = 0;
    v15 = v3 + 0x6F0;
    for (;;) {
        v17 = 0;
        if (i32(v15) > 0) {
            v19 = v3 + v4;
            v22 = i32(v6 + menu_state::cars() + 0x6F0);
            if (v22 <= 0 || (v22 & 1) != 0) {
                v25 = i32(v19 + 0x54);
                v26 = 0;
                if (v25 > 0) {
                    v27 = v19 + 4;
                    v28 = v26 * 8;
                    for (;;) {
                        if (i32(v27 + v28) == b) goto L2BBA60;
                        ++v26;
                        v28 = v26 * 8;
                        if (v26 >= v25) break;
                    }
                }
                ++v17;
                v19 += 0x58;
                if (v17 >= v22) goto L2BBA28;
                goto L2BB9A8;
            }
            v24 = i32(v19 + 0x54);
L2BB9AC:
            for (;;) {
                v26 = 0;
                if (v24 > 0) {
                    v35 = v19 + 4;
                    v36 = v26 * 8;
                    for (;;) {
                        if (i32(v35 + v36) == b) goto L2BBA60;
                        ++v26;
                        v36 = v26 * 8;
                        if (v26 >= v24) break;
                    }
                }
                v41 = i32(v19 + 0xAC);
                ++v17;
                v26 = 0;
                if (v41 > 0) {
                    v42 = v19 + 0x5C;
                    v43 = v26 * 8;
                    for (;;) {
                        if (i32(v42 + v43) == b) goto L2BBA60;
                        ++v26;
                        v43 = v26 * 8;
                        if (v26 >= v41) break;
                    }
                }
                ++v17;
                v19 += 0xB0;
                if (v17 < v22) goto L2BB9A8;
                goto L2BBA28;
            }
L2BBA60:
            call(f_002A8F60, 0x2BBA68, self);
            i32(self + 0x1C) = i;
            i32(self + 0x20) = v17;
            i32(self + 0x24) = v26;
            return ret(call(f_002A7E38, 0x2BBA80, self, 1));
L2BB9A8:
            v24 = i32(v19 + 0x54);
            goto L2BB9AC;
        }
L2BBA28:
        ++i;
        v15 += 0x6F4;
        v4 += 0x6F4;
        v6 += 0x6F4;
        if (i >= 4) return tail(frame, f_002A8508, self);
    }
}
DECOMP_PORT(002BB8F8, 0)

// NicknameNextFree
static void decomp_002BBAA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v26;
    int32_t v7 = 1;
    int32_t v8 = call(f_002E66F8, 0x2BBABC);
    int32_t v14 = menu_state::nickname_choice_count();
    int32_t v18 = i32(self + 4) + v8;
    for (;;) {
        int32_t i = 0;
        int32_t v20 = v18 + v7;
        i32(self + 4) = modulo(v20, v8);
        int32_t v25 = 0;
        if (menu_state::nickname_choice_count() <= 0) {
            v26 = modulo(v20, v8);
            v7 = v7 == 0 ? 1 : v7;
        } else {
            v26 = modulo(v20, v8);
            int32_t v27 = i * 4;
            for (;;) {
                ++i;
                int32_t v29 = i32(v27 + 0x3D74F0);
                int32_t v30 = i < v14;
                if (v29 != 0 && v29 != self && i32(v29 + 8) != 0) v25 = i32(v29 + 4) == v26 ? 1 : v25;
                v27 = i * 4;
                if (v30 == 0) {
                    v7 = v7 == 0 ? 1 : v7;
                    break;
                }
            }
        }
        v18 = v26 + v8;
        if (v25 == 0) return ret(v18);
    }
}
DECOMP_PORT(002BBAA0, 0)

// NicknamePreviousFree
static void decomp_002BBB70(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v26;
    int32_t v7 = -1;
    int32_t v8 = call(f_002E66F8, 0x2BBB8C);
    int32_t v14 = menu_state::nickname_choice_count();
    int32_t v18 = i32(self + 4) + v8;
    for (;;) {
        int32_t i = 0;
        int32_t v20 = v18 + v7;
        i32(self + 4) = modulo(v20, v8);
        int32_t v25 = 0;
        if (menu_state::nickname_choice_count() <= 0) {
            v26 = modulo(v20, v8);
            v7 = v7 == 0 ? 1 : v7;
        } else {
            v26 = modulo(v20, v8);
            int32_t v27 = i * 4;
            for (;;) {
                ++i;
                int32_t v29 = i32(v27 + 0x3D74F0);
                int32_t v30 = i < v14;
                if (v29 != 0 && v29 != self && i32(v29 + 8) != 0) v25 = i32(v29 + 4) == v26 ? 1 : v25;
                v27 = i * 4;
                if (v30 == 0) {
                    v7 = v7 == 0 ? 1 : v7;
                    break;
                }
            }
        }
        v18 = v26 + v8;
        if (v25 == 0) return ret(v18);
    }
}
DECOMP_PORT(002BBB70, 0)

// NicknameChosen
static void decomp_002BBC40(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_002E66D8, 0x2BBC50, i32(self + 4)));
}
DECOMP_PORT(002BBC40, 0)

// NicknameShort
static void decomp_002BBC60(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v6 = call(f_002E66D8, 0x2BBC74, i32(self + 4));
    if (call(f_003A7648, 0x2BBC88, v6, 0x417A48 /* "The Widowmaker" */) != 0) {
        if (call(f_003A7648, 0x2BBCA8, v6, 0x417A60 /* "Wrong Way Willy" */) != 0) {
            if (call(f_003A7648, 0x2BBCC8, v6, 0x417A80 /* "Knucklehead" */) != 0) {
                v18 = call(f_003A7AB8, 0x2BBCEC, v6, 0x417A98 /* "The " */, 4) == 0 ? v6 + 4 : v6;
            } else {
                v18 = 0x417A90 /* "K-Head" */;
            }
        } else {
            v18 = 0x417A70 /* "W W Willy" */;
        }
    } else {
        v18 = 0x417A58 /* "W-Maker" */;
    }
    return ret(v18);
}
DECOMP_PORT(002BBC60, 0)

// MotionTimerIsDone
static void decomp_002BBD08(void) {
    const int32_t self = arg(0);
    int32_t v5 = 1;
    if (!(1.0f <= f32(self + 4))) v5 = 0;
    return ret(v5);
}
DECOMP_PORT(002BBD08, 0)

// MotionTimerSquare
static void decomp_002BBD38(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v6
    Num r4 = min(1.0f, f32(self + 4));
    return ret_f(r4 * r4);
}
DECOMP_PORT(002BBD38, kDiffFloatRet | kDiffNoResult)

// MotionTimerStep
static void decomp_002BBD58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r8;
    int32_t v6;
    call(f_002718F8, 0x2BBD6C);
    v6 = result();
    r8 = result_f();
    f32(self + 4) = f32(self + 4) + r8 * f32(self);
    return ret(v6);
}
DECOMP_PORT(002BBD58, kDiffNoResult)

// MotionTimerRestart
static void decomp_002BBD90(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 4) = 0;
    return;
}
DECOMP_PORT(002BBD90, kDiffNoResult)

// MotionTimerFinish
static void decomp_002BBD98(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v4
    f32(self + 4) = 1.1f;
    return;
}
DECOMP_PORT(002BBD98, kDiffNoResult)

// MenuPlayersUnusedNothing16
static void decomp_002BBDB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BBDB0, 0)

// MenuPlayersUnusedNothing17
static void decomp_002BBDB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002BBDB8, 0)

// PlayersMenuStorePicks
static void decomp_002BBDC0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v11;
    int32_t v83;
    int32_t v25;
    int32_t v31;
    int32_t v32;
    int32_t v96;
    int32_t v34;
    int32_t v44;
    int32_t v48;
    int32_t v56;
    v11 = 0;
    call(f_002B76D8, 0x2BBE00);
    for (;;) {
        v25 = self + v11 * 0x22C + 0x48;
        if (i32(v25) == 0) {
            v31 = v11 + 1;
        } else {
            v31 = v11 + 1;
            v32 = 0;
            v34 = 0x3D7B38;
            if (i32(0x3D7B38) != 0) {
                v32 = 0x24;
                v34 = 0x3D7B5C;
                if (i32(0x3D7B5C) != 0) {
                    v32 = 0x48;
                    v34 = 0x3D7B80;
                    if (i32(0x3D7B80) != 0) {
                        v32 = 0x6C;
                        v34 = 0x3D7BA4;
                        if (i32(0x3D7BA4) != 0) {
                            v44 = 0;
                            call(f_00331DF0, 0x2BBE90, 0x417E58 /* "alloc_player_info: should have found a free entry (%d/%d tak" */, menu_state::pick_count(), 4);
                            goto L2BBE90;
                        }
                    }
                }
            }
            v48 = menu_state::pick_count();
            v44 = v32 + 0x3D7B18;
            i32(v34) = 1;
            menu_state::pick_count() = v48 + 1;
L2BBE90:
            if (i32(self + 0x20) != 0) {
                v56 = 3 >= v11 ? v11 : -1;
            } else {
                v56 = (uint32_t)1 >= (uint32_t)v11 ? v11 * 4 : -1;
            }
            i32(v44) = v56;
            call(f_002A8018, 0x2BBEE4);
            i32(v44 + 4) = i32(i32(v25 + 0x28) * 0x6F4 + menu_state::cars() + (i32(v25 + 0x30) * 8 + i32(v25 + 0x2C) * 0x58) + 0x14);
            v83 = call(f_002E66D8, 0x2BBF28, i32(v25 + 0xC0));
            call(f_003A7C70, 0x2BBF38, v44 + 8, v83, 0x12);
            i32(v44 + 0x1C) = call(f_002E66B8, 0x2BBF40, i32(v25 + 0xC0));
        }
        v11 = v31;
        v96 = v11 < 4;
        if (v96 == 0) return ret(v96);
    }
}
DECOMP_PORT(002BBDC0, kDiffNoResult)

// PlayersMenuPickName
static void decomp_002BBF90(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v17;
    int32_t v22;
    int32_t i;
    int32_t v34;
    int32_t v44;
    int32_t v49;
    int32_t v55;
    int32_t v71;
    int32_t v72;
    int32_t v79;
    int32_t v83;
    int32_t v84;
    int32_t v87;
    int32_t v90;
    int32_t v91;
    int32_t v94;
    int32_t v99;
    int32_t v104;
    int32_t v105;
    int32_t v114;
    int32_t v119;
    int32_t v124;
    v14 = i32(b);
    if (i32(self + 0x20) != 0) {
        v17 = 3 < v14;
        v22 = v17 == 0 ? v14 : -1;
    } else {
        v17 = -1;
        if ((v14 & 3) != 0) return ret(v17);
        v17 = v17 < v14;
        v22 = (v17 != 0 ? v14 : v14 + 3) >> 2;
    }
    if (v22 >= 0) {
        i = 0;
        v34 = self + v22 * 0x22C + 0x48;
        call(f_002BA580, 0x2BC02C, self, v34);
        v44 = i32(b + 4);
        f32(v34 + 0x1E8) = 1.0f;
        i32(v34 + 0x1E4) = 1;
        call(f_002A8360, 0x2BC050, v34 + 0xC, v44);
        v49 = call(f_002E66F8, 0x2BC058);
        for (;;) {
            if (i >= v49) {
                call(f_00331E48, 0x2BC0A4, 0x417AA0 /* "NickNameMulti::select_name: name %s was not found!" */, b + 8);
                break;
            }
            v55 = call(f_002E66D8, 0x2BC074, i);
            if (call(f_003A72D8, 0x2BC080, v55, b + 8) == 0) {
                i32(v34 + 0xC0) = i;
                break;
            }
            ++i;
        }
        v71 = 0;
        v72 = call(f_002E66F8, 0x2BC0AC);
        v79 = menu_state::nickname_choice_count();
        for (;;) {
            v83 = 0;
            v84 = 0;
            v17 = i32(v34 + 0xC0) + v72 + v71;
            v87 = modulo(v17, v72);
            i32(v34 + 0xC0) = v87;
            if (v79 <= 0) break;
            v90 = v79 & 3;
            v91 = 0x3D74F0;
            if (v79 > 0) {
                if (v90 == 0) {
                    v105 = i32(v91);
                    goto L2BC1C4;
                }
                if (v90 < 2) {
                    v104 = i32(v91);
                    goto L2BC188;
                }
                if (v90 < 3) {
                    v99 = i32(v91);
                } else {
                    v94 = i32(0x3D74F0);
                    if (v94 == 0) {
                        v91 += 4;
                    } else {
                        v91 += 4;
                        if (v94 != v34 + 0xBC && i32(v94 + 8) != 0) v84 = i32(v94 + 4) == v87;
                    }
                    ++v83;
                    v99 = i32(v91);
                }
                if (v99 == 0) {
                    v91 += 4;
                } else {
                    v91 += 4;
                    if (v99 != v34 + 0xBC && i32(v99 + 8) != 0) v84 = i32(v99 + 4) == i32(v34 + 0xC0) ? 1 : v84;
                }
                ++v83;
            }
            v104 = i32(v91);
L2BC188:
            if (v104 == 0) {
                ++v83;
            } else {
                ++v83;
                if (v104 != v34 + 0xBC && i32(v104 + 8) != 0) v84 = i32(v104 + 4) == i32(v34 + 0xC0) ? 1 : v84;
            }
            v17 = v83 < v79;
            v91 += 4;
            if (v17 == 0) goto L2BC28C;
L2BC1C0:
            for (;;) {
                v105 = i32(v91);
                break;
            }
L2BC1C4:
            if (v105 == 0) {
                v114 = i32(v91 + 4);
            } else if (v105 == v34 + 0xBC) {
                v114 = i32(v91 + 4);
            } else if (i32(v105 + 8) == 0) {
                v114 = i32(v91 + 4);
            } else {
                v84 = i32(v105 + 4) == i32(v34 + 0xC0) ? 1 : v84;
                v114 = i32(v91 + 4);
            }
            if (v114 == 0) {
                v119 = i32(v91 + 8);
            } else if (v114 == v34 + 0xBC) {
                v119 = i32(v91 + 8);
            } else if (i32(v114 + 8) == 0) {
                v119 = i32(v91 + 8);
            } else {
                v84 = i32(v114 + 4) == i32(v34 + 0xC0) ? 1 : v84;
                v119 = i32(v91 + 8);
            }
            if (v119 == 0) {
                v124 = i32(v91 + 0xC);
            } else if (v119 == v34 + 0xBC) {
                v124 = i32(v91 + 0xC);
            } else if (i32(v119 + 8) == 0) {
                v124 = i32(v91 + 0xC);
            } else {
                v84 = i32(v119 + 4) == i32(v34 + 0xC0) ? 1 : v84;
                v124 = i32(v91 + 0xC);
            }
            if (v124 == 0) {
                v83 += 4;
            } else {
                v83 += 4;
                if (v124 != v34 + 0xBC && i32(v124 + 8) != 0) v84 = i32(v124 + 4) == i32(v34 + 0xC0) ? 1 : v84;
            }
            v17 = v83 < v79;
            v91 += 0x10;
            if (v17 != 0) goto L2BC1C0;
L2BC28C:
            v71 = v71 == 0 ? 1 : v71;
            if (v84 == 0) break;
        }
    }
    return ret(v17);
}
DECOMP_PORT(002BBF90, kDiffNoResult)

// CarPictureTextureFree2
static void decomp_002BC2B8(void) {
    Frame frame(0x10);
    int32_t v0 = 0x3D0000;
    int32_t v3 = menu_state::car_picture();
    if (v3 != 0) v0 = call_at(i32(i32(v3 + 0x14) + 8), 0x2BC2DC, v3, 3);
    return ret(v0);
}
DECOMP_PORT(002BC2B8, 0)

// CarPictureTextureMake2
static void decomp_002BC2E8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v13;
    int32_t v20;
    int32_t v38;
    int32_t v42;
    int32_t v47;
    int32_t v51;
    int32_t v55;
    int32_t v69;
    int32_t v73;
    int32_t v77;
    int32_t v91;
    int32_t v95;
    int32_t v99;
    int32_t v114;
    int32_t v118;
    int32_t v122;
    int32_t v136;
    int32_t v140;
    int32_t v144;
    int32_t v158;
    int32_t v162;
    int32_t v166;
    int32_t v180;
    int32_t v184;
    int32_t v188;
    v10 = 0;
    v13 = call(f_0012A550, 0x2BC318);
    v20 = call(f_0012E870, 0x2BC32C, 0x18, 0x417E30 /* "DynoTex" */);
    menu_state::car_picture() = call(f_0029DB98, 0x2BC33C, v20, v13, 0);
    call(f_003A7068, 0x2BC354, frame.sp, 0x417E38 /* "%snull.tex" */, self);
    v38 = call(f_0029DB50, 0x2BC360, menu_state::car_picture(), frame.sp);
    if (v13 > 0) {
        v42 = v13 & 3;
        if (v13 > 0) {
            if (v42 == 0) goto L2BC458;
            if (v42 >= 2) {
                if (v42 >= 3) {
                    v47 = call(f_0012A608, 0x2BC390, 0);
                    v51 = call(f_00128AF0, 0x2BC398, i32(v47 + 4));
                    v55 = i32(v51 + 4);
                    if (v55 >= 0) {
                        call(f_003A7068, 0x2BC3B4, frame.sp, 0x417E48 /* "%s%d.tex" */, self, v55);
                        call(f_0029DA78, 0x2BC3C4, menu_state::car_picture(), i32(v51 + 4), frame.sp);
                    }
                    v10 = 1;
                }
                v69 = call(f_0012A608, 0x2BC3D0, v10);
                v73 = call(f_00128AF0, 0x2BC3D8, i32(v69 + 4));
                v77 = i32(v73 + 4);
                if (v77 >= 0) {
                    call(f_003A7068, 0x2BC3F4, frame.sp, 0x417E48 /* "%s%d.tex" */, self, v77);
                    call(f_0029DA78, 0x2BC404, menu_state::car_picture(), i32(v73 + 4), frame.sp);
                }
                ++v10;
            }
        }
        v91 = call(f_0012A608, 0x2BC410, v10);
        v95 = call(f_00128AF0, 0x2BC418, i32(v91 + 4));
        v99 = i32(v95 + 4);
        if (v99 >= 0) {
            call(f_003A7068, 0x2BC434, frame.sp, 0x417E48 /* "%s%d.tex" */, self, v99);
            call(f_0029DA78, 0x2BC444, menu_state::car_picture(), i32(v95 + 4), frame.sp);
        }
        ++v10;
        v38 = v10 < v13;
        if (v38 == 0) return ret(v38);
L2BC458:
        for (;;) {
            v114 = call(f_0012A608, 0x2BC460, v10);
            v118 = call(f_00128AF0, 0x2BC468, i32(v114 + 4));
            v122 = i32(v118 + 4);
            if (v122 >= 0) {
                call(f_003A7068, 0x2BC484, frame.sp, 0x417E48 /* "%s%d.tex" */, self, v122);
                call(f_0029DA78, 0x2BC494, menu_state::car_picture(), i32(v118 + 4), frame.sp);
            }
            v136 = call(f_0012A608, 0x2BC49C, v10 + 1);
            v140 = call(f_00128AF0, 0x2BC4A4, i32(v136 + 4));
            v144 = i32(v140 + 4);
            if (v144 >= 0) {
                call(f_003A7068, 0x2BC4C0, frame.sp, 0x417E48 /* "%s%d.tex" */, self, v144);
                call(f_0029DA78, 0x2BC4D0, menu_state::car_picture(), i32(v140 + 4), frame.sp);
            }
            v158 = call(f_0012A608, 0x2BC4D8, v10 + 2);
            v162 = call(f_00128AF0, 0x2BC4E0, i32(v158 + 4));
            v166 = i32(v162 + 4);
            if (v166 >= 0) {
                call(f_003A7068, 0x2BC4FC, frame.sp, 0x417E48 /* "%s%d.tex" */, self, v166);
                call(f_0029DA78, 0x2BC50C, menu_state::car_picture(), i32(v162 + 4), frame.sp);
            }
            v180 = call(f_0012A608, 0x2BC514, v10 + 3);
            v184 = call(f_00128AF0, 0x2BC51C, i32(v180 + 4));
            v188 = i32(v184 + 4);
            if (v188 >= 0) {
                call(f_003A7068, 0x2BC538, frame.sp, 0x417E48 /* "%s%d.tex" */, self, v188);
                call(f_0029DA78, 0x2BC548, menu_state::car_picture(), i32(v184 + 4), frame.sp);
            }
            v10 += 4;
            v38 = v10 < v13;
            if (v38 == 0) break;
        }
    }
    return ret(v38);
}
DECOMP_PORT(002BC2E8, 0)

// ReadyFlagSwap
static void decomp_002BC580(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 8);
    i32(self + 8) = 2;
    return ret(v2);
}
DECOMP_PORT(002BC580, 0)

// RaceOptionsMenuLoop
static void decomp_002BC590(void) {
    Frame frame(0xD40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v514;
    int32_t v518;
    int32_t v519;
    int32_t v522;
    int32_t v524;
    int32_t v525;
    int32_t v529;
    int32_t v532;
    int32_t v534;
    int32_t v536;
    int32_t v539;
    int32_t v541;
    int32_t v542;
    uint64_t v546;
    int32_t v547;
    int32_t v553;
    uint64_t v554;
    int32_t v557;
    int32_t v558;
    int32_t v561;
    int32_t v579;
    int32_t v592;
    int32_t v600;
    int32_t v113;
    int32_t v114;
    int32_t v624;
    Num r625;
    int32_t v119;
    int32_t v634;
    int32_t v636;
    Num r128;
    int32_t v644;
    int32_t v645;
    int32_t v136;
    int32_t v651;
    int32_t v140;
    int32_t v147;
    int32_t v164;
    int32_t v175;
    int32_t v179;
    int32_t v192;
    int32_t v196;
    int32_t v200;
    int32_t v213;
    int32_t v214;
    int32_t v216;
    int32_t v224;
    int32_t v229;
    int32_t v230;
    int32_t v234;
    int32_t v235;
    int32_t v236;
    int32_t v240;
    int32_t v298;
    int32_t v304;
    int32_t v307;
    int32_t v390;
    int32_t v395;
    int32_t v398;
    int32_t v412;
    int32_t v416;
    int32_t v419;
    int32_t v421;
    int32_t v422;
    int32_t v424;
    int32_t v425;
    int32_t v427;
    int32_t v428;
    int32_t v430;
    int32_t v432;
    int32_t v433;
    int32_t v434;
    int32_t v437;
    int32_t v447;
    int32_t v449;
    int32_t v450;
    int32_t v452;
    int32_t v454;
    int32_t v455;
    int32_t v458;
    int32_t v473;
    int32_t v479;
    int32_t v484;
    int32_t v489;
    int32_t v493;
    int32_t v495;
    int32_t v502;
    int32_t v507;
    i32(frame.sp + 0xB98) = self;
    i32(frame.sp + 0xB9C) = c;
    i32(0x3D7BB0) = 0;
    if (d != 3) {
        i32(frame.sp + 0xBA0) = call(f_0010B510, 0x2BC5F4);
    } else {
        i32(frame.sp + 0xBA0) = call(f_0010B468, 0x2BC5E4);
    }
    if ((uint32_t)d >= (uint32_t)2) {
        if (d != 3) {
            i32(frame.sp + 0xBA4) = call(f_0010A860, 0x2BC634);
        } else {
            i32(frame.sp + 0xBA4) = call(f_0010A520, 0x2BC624);
        }
    } else {
        i32(frame.sp + 0xBA4) = call(f_0010A358, 0x2BC60C, i32(b + 0x40));
    }
    i32(frame.sp + 0xBA8) = frame.sp + 0x300;
    call(f_00273D80, 0x2BC664, frame.sp + 0x300, 0x418878 /* "Off" */, 0x418880 /* "Normal" */, 0x418888 /* "Best" */, 0);
    call(f_00273D80, 0x2BC6A0, frame.sp, 0x418890 /* "Normal Wear" */, 0x4188A0 /* "2X Wear" */, 0x4188A8 /* "3X Wear" */, 0x4188B0 /* "4X Wear" */, 0x4188B8 /* "5X Wear" */, 0x4188C0 /* "6X Wear" */, 0);
    i32(frame.sp + 0xBAC) = frame.sp + 0x100;
    call(f_00273D80, 0x2BC6CC, frame.sp + 0x100, 0x4188C8 /* "Full Schedule" */, 0x4188D8 /* "Short Schedule" */, 0x4188E8 /* "Medium Schedule" */, 0);
    i32(frame.sp + 0xBB0) = frame.sp + 0x400;
    call(f_00273D80, 0x2BC6EC, frame.sp + 0x400, 0x4188F8 /* "Manual" */, 0x418900 /* "Auto" */, 0);
    i32(frame.sp + 0xBB4) = frame.sp + 0x500;
    call(f_00273D80, 0x2BC710, i32(frame.sp + 0xBB4), 0x418908 /* "Mandatory Pitting Off" */, 0x418920 /* "Mandatory Pitting On" */, 0);
    v113 = i32(b + 0x1C);
    v114 = v113;
    i32(frame.sp + 0xB84) = v113;
    if (v114 < 0x1F) {
        v114 = 0x21;
        i32(frame.sp + 0xB84) = 0x21;
    }
    v119 = v114 - 0x1F;
    if (d == 3) {
        if (v114 < 0x20) {
            v114 = 0x21;
            i32(frame.sp + 0xB84) = 0x21;
        }
        v119 = v114 - 0x20;
    }
    i32(frame.sp + 0xB84) = v119;
    if (i32(b + 0x34) == 0) {
        i32(frame.sp + 0xB94) = 0;
    } else {
        i32(frame.sp + 0xB94) = 1;
    }
    i32(frame.sp + 0xB90) = i32(b + 8);
    if (d == 1) i32(b + 0x10) = 0;
    r128 = f32(b + 0x30);
    i32(frame.sp + 0xB88) = to_int(r128) - 1;
    if (to_int(r128) - 1 < 0) i32(frame.sp + 0xB88) = 0;
    i32(frame.sp + 0xBB8) = d ^ 3;
    v136 = i32(b + 4) - (i32(frame.sp + 0xBB8) == 0);
    i32(frame.sp + 0xB8C) = v136;
    if (v136 < 0) i32(frame.sp + 0xB8C) = 0;
    if ((uint32_t)i32(b) >= (uint32_t)2) i32(b) = 1;
    i32(frame.sp + 0xBBC) = 0;
    if (d != 1) {
        v140 = call(f_0013D480, 0x2BC7E8, -1);
        if (i32(v140) != 0) goto L2BC800;
    }
    i32(frame.sp + 0xBBC) = 1;
L2BC800:
    if (d != 3) {
        i32(b) = 0;
    } else {
        i32(frame.sp + 0xBBC) = 0;
    }
    v147 = frame.sp + 0x600;
    if (d != 3) {
        if (call(f_0013D4B0, 0x2BC820) == 0) {
            i32(frame.sp + 0xB88) = 0;
        } else {
            v147 = frame.sp + 0x600;
            if (call(f_0013D4B0, 0x2BC830) != 1) goto L2BC848;
            i32(frame.sp + 0xB88) = 0;
        }
        i32(b + 0x10) = 0;
        v147 = frame.sp + 0x600;
    }
L2BC848:
    i32(frame.sp + 0xBC0) = v147;
    i32(frame.sp + 0xB80) = 0;
    i32(frame.sp + 0x608) = 0;
    i32(v147 + 0xC) = 0x10;
    i32(v147 + 0x10) = 0x418938;
    i32(frame.sp + 0xBC8) = frame.sp + 0x650;
    v164 = i32(frame.sp + 0xBC8);
    i32(frame.sp + 0x640) = i32(frame.sp + 0xB98);
    i32(frame.sp + 0xBC4) = frame.sp + 0xB84;
    i32(v164 + 8) = 0x55;
    i32(v164 + 0xC) = 0x69;
    i32(frame.sp + 0x604) = frame.sp + 0xB80;
    i32(v164 + 0x10) = 0x418940 /* "%d%%" */;
    i32(frame.sp + 0xBCC) = frame.sp + 0x670;
    v175 = i32(frame.sp + 0xBCC);
    i32(frame.sp + 0x634) = 0x418BD0;
    i32(frame.sp + 0x654) = b + 0x2C;
    i32(frame.sp + 0x63C) = frame.sp + 0xB84;
    i32(frame.sp + 0xBD0) = frame.sp + 0x690;
    i32(frame.sp + 0x670) = 0x410A38;
    i32(v175 + 0x10) = 0x418938;
    i32(v175 + 4) = 0x4A8304;
    i32(v175 + 8) = 0x10;
    i32(v175 + 0xC) = 0x2B;
    i32(frame.sp + 0x600) = 0x410A38;
    i32(frame.sp + 0x630) = 0;
    i32(frame.sp + 0x638) = b;
    i32(frame.sp + 0x644) = d;
    i32(frame.sp + 0x650) = 0x410A38;
    v179 = call(f_00119428, 0x2BC918, 0);
    call(f_003A778C, 0x2BC924, i32(frame.sp + 0xBD0), v179);
    if (d != 0) {
        v216 = u8(0x418820);
        i32(frame.sp + 0xC30) = frame.sp + 0x6B0;
        i8(frame.sp + 0x6F0) = v216;
        i8(frame.sp + 0x6B0) = v216;
    } else {
        i32(frame.sp + 0xC30) = frame.sp + 0x6B0;
        v192 = call(f_00109D58, 0x2BC944, i32(frame.sp + 0xB98));
        v196 = call(f_002B6268, 0x2BC94C, v192);
        v200 = call(f_002B5E58, 0x2BC954);
        call(f_003A7068, 0x2BC968, i32(frame.sp + 0xC30), 0x418948 /* "%d / %d" */, v196, v200);
        v213 = u8(0x418956);
        v214 = u16(0x418954);
        i32(frame.sp + 0x6F0) = i32(0x418950 /* "Points" */);
        i16(frame.sp + 0x6F4) = v214;
        i8(frame.sp + 0x6F6) = v213;
    }
    if (i32(frame.sp + 0xB98) == 0) {
        i32(frame.sp + 0xC5C) = frame.sp + 0x700;
        v229 = u8(0x418962);
        v230 = u16(0x418960);
        u64(frame.sp + 0x700) = u64(0x418958 /* "c-rset.img" */);
        i16(frame.sp + 0x708) = v230;
        i8(frame.sp + 0x70A) = v229;
        v224 = frame.sp + 0x800;
    } else {
        i32(frame.sp + 0xC5C) = frame.sp + 0x700;
        call(f_001091D8, 0x2BC9BC, frame.sp + 0x700, i32(b + 0x40));
        v224 = frame.sp + 0x800;
    }
    i32(frame.sp + 0xBD4) = v224;
    v234 = u16(0x418974);
    v235 = i32(0x418970 /* "e.img" */);
    u64(frame.sp + 0x780) = u64(0x418968 /* "invisible.img" */);
    i32(frame.sp + 0x788) = v235;
    i16(frame.sp + 0x78C) = v234;
    v236 = call(f_0013D4B0, 0x2BCA18);
    v240 = call(f_002BF960, 0x2BCA20, v236);
    call(f_003A778C, 0x2BCA2C, i32(frame.sp + 0xBD4), v240);
    i32(frame.sp + 0xC18) = d ^ 2;
    i32(frame.sp + 0xC6C) = frame.sp + 0x8A0;
    i32(frame.sp + 0xC74) = frame.sp + 0x8B4;
    i32(frame.sp + 0xC34) = b + 0x28;
    i32(frame.sp + 0xC7C) = frame.sp + 0x8C8;
    i32(frame.sp + 0xC84) = frame.sp + 0x8DC;
    i32(frame.sp + 0xC8C) = frame.sp + 0x8F0;
    i32(frame.sp + 0xC28) = b + 0x24;
    i32(frame.sp + 0xBD8) = frame.sp + 0x904;
    i32(frame.sp + 0xBE4) = frame.sp + 0x918;
    i32(frame.sp + 0xBF0) = frame.sp + 0x92C;
    i32(frame.sp + 0xC24) = b + 0x20;
    i32(frame.sp + 0xBF8) = frame.sp + 0x940;
    i32(frame.sp + 0xBEC) = frame.sp + 0x620;
    i32(frame.sp + 0xC00) = frame.sp + 0x954;
    i32(frame.sp + 0xC1C) = b + 0x10;
    i32(frame.sp + 0xC04) = frame.sp + 0x968;
    i32(frame.sp + 0xC50) = frame.sp + 0xB88;
    i32(frame.sp + 0xC0C) = frame.sp + 0x97C;
    i32(frame.sp + 0xC54) = frame.sp + 0xB8C;
    i32(frame.sp + 0xC14) = frame.sp + 0x990;
    i32(frame.sp + 0xC20) = frame.sp + 0x9A4;
    i32(frame.sp + 0xC60) = frame.sp + 0xB90;
    i32(frame.sp + 0xC2C) = frame.sp + 0x9B8;
    i32(frame.sp + 0xC3C) = frame.sp + 0x9CC;
    i32(frame.sp + 0xC44) = frame.sp + 0x9E0;
    i32(frame.sp + 0xC48) = frame.sp + 0x9F4;
    i32(frame.sp + 0xC4C) = frame.sp + 0x6F0;
    i32(frame.sp + 0xC58) = frame.sp + 0xA08;
    i32(frame.sp + 0xC68) = frame.sp + 0xA1C;
    i32(frame.sp + 0xBDC) = frame.sp + 0x780;
    i32(frame.sp + 0xC70) = frame.sp + 0xA30;
    i32(frame.sp + 0xC78) = frame.sp + 0xA44;
    i32(frame.sp + 0xC80) = frame.sp + 0xA58;
    i32(frame.sp + 0xC64) = frame.sp + 0xB94;
    i32(frame.sp + 0xC88) = frame.sp + 0xA6C;
    i32(frame.sp + 0xC90) = frame.sp + 0xA80;
    i32(frame.sp + 0xBE0) = frame.sp + 0xA94;
    i32(frame.sp + 0xBE8) = frame.sp + 0xAA8;
    i32(frame.sp + 0xBF4) = frame.sp + 0xABC;
    i32(frame.sp + 0xBFC) = frame.sp + 0xAD0;
    i32(frame.sp + 0xC10) = frame.sp + 0xB01;
    i32(frame.sp + 0xC40) = frame.sp + 0xB60;
    i32(frame.sp + 0xC08) = frame.sp + 0xB00;
    i32(frame.sp + 0xC38) = frame.sp + 0xB40;
    for (;;) {
        v298 = i32(frame.sp + 0xC18) != 0 ? 0xA : 9;
        call(f_00273790, 0x2BCBC8, frame.sp + 0x880, v298, 0x20);
        v304 = 0 - v298;
        if (v298 != 0) {
            v307 = v304 & 3;
            if (v307 != 0) {
                if (v307 < 3) {
                    if (v307 < 2) {
                        if (d != 2) {
                            call(f_00273988, 0x2BCC20, frame.sp + 0x880, 0x4189C8 /* "SET UP RACE" */, 0);
                            --v298;
                        } else {
                            call(f_00273988, 0x2BCC0C, frame.sp + 0x880, 0x4189B8 /* "SET UP SEASON" */, 0);
                            --v298;
                        }
                    }
                    if (d != 2) {
                        call(f_00273988, 0x2BCC4C, frame.sp + 0x880, 0x4189C8 /* "SET UP RACE" */, 0);
                        --v298;
                    } else {
                        call(f_00273988, 0x2BCC38, frame.sp + 0x880, 0x4189B8 /* "SET UP SEASON" */, 0);
                        --v298;
                    }
                }
                if (d != 2) {
                    call(f_00273988, 0x2BCC78, frame.sp + 0x880, 0x4189C8 /* "SET UP RACE" */, 0);
                    --v298;
                } else {
                    call(f_00273988, 0x2BCC64, frame.sp + 0x880, 0x4189B8 /* "SET UP SEASON" */, 0);
                    --v298;
                }
                if (v298 == 0) goto L2BCD38;
            }
            for (;;) {
                if (d != 2) {
                    call(f_00273988, 0x2BCCB0, frame.sp + 0x880, 0x4189C8 /* "SET UP RACE" */, 0);
                } else {
                    call(f_00273988, 0x2BCC9C, frame.sp + 0x880, 0x4189B8 /* "SET UP SEASON" */, 0);
                }
                if (d != 2) {
                    call(f_00273988, 0x2BCCD8, frame.sp + 0x880, 0x4189C8 /* "SET UP RACE" */, 0);
                } else {
                    call(f_00273988, 0x2BCCC4, frame.sp + 0x880, 0x4189B8 /* "SET UP SEASON" */, 0);
                }
                if (d != 2) {
                    call(f_00273988, 0x2BCD00, frame.sp + 0x880, 0x4189C8 /* "SET UP RACE" */, 0);
                } else {
                    call(f_00273988, 0x2BCCEC, frame.sp + 0x880, 0x4189B8 /* "SET UP SEASON" */, 0);
                }
                if (d != 2) {
                    call(f_00273988, 0x2BCD28, frame.sp + 0x880, 0x4189C8 /* "SET UP RACE" */, 0);
                    v298 -= 4;
                } else {
                    call(f_00273988, 0x2BCD14, frame.sp + 0x880, 0x4189B8 /* "SET UP SEASON" */, 0);
                    v298 -= 4;
                }
                if (v298 == 0) break;
            }
        }
L2BCD38:
        v390 = i32(frame.sp + 0xC6C);
        i32(frame.sp + 0x8A0) = 0x4189D8 /* "back" */;
        i32(v390 + 4) = 0;
        i32(v390 + 8) = 0;
        i32(v390 + 0xC) = -1;
        i32(v390 + 0x10) = 0;
        v395 = call(f_0010AAC0, 0x2BCD64);
        v398 = i32(frame.sp + 0xC74);
        i32(v398 + 0xC) = v395;
        i32(v398 + 4) = 7;
        i32(v398 + 0x10) = 0;
        i32(v398 + 8) = i32(frame.sp + 0xC34);
        v412 = i32(frame.sp + 0xC7C);
        i32(v412 + 4) = 0xC;
        i32(v412 + 0xC) = 0;
        i32(v412 + 0x10) = 0;
        i32(v412 + 8) = i32(frame.sp + 0xBC8);
        v416 = i32(frame.sp + 0xC84);
        i32(v416 + 4) = 0xC;
        i32(v416 + 0xC) = 0;
        v419 = i32(frame.sp + 0xBBC);
        i32(v416 + 0x10) = 0;
        i32(v416 + 8) = i32(frame.sp + 0xBC0);
        v421 = i32(frame.sp + 0xC8C);
        i32(v421 + 4) = 7;
        v422 = i32(frame.sp + 0xBA8);
        i32(v421 + 0x10) = 0;
        i32(v421 + 0xC) = v422;
        i32(v421 + 8) = i32(frame.sp + 0xC28);
        v424 = i32(frame.sp + 0xBD8);
        i32(v424 + 4) = 7;
        v425 = i32(frame.sp + 0xBA4);
        i32(v424 + 0x10) = 0;
        i32(v424 + 0xC) = v425;
        i32(v424 + 8) = i32(frame.sp + 0xBC4);
        v427 = i32(frame.sp + 0xBE4);
        i32(v427 + 4) = 7;
        i32(v427 + 8) = b;
        v428 = i32(frame.sp + 0xBB4);
        i32(v427 + 0x10) = 0;
        i32(v427 + 0xC) = v428;
        i32(frame.sp + 0x904) = 0x418A20 /* "race_length" */;
        v430 = i32(frame.sp + 0xBF0);
        i32(frame.sp + 0x918) = 0x418A30 /* "mandatory_pit" */;
        i32(frame.sp + 0x92C) = 0x418A40 /* "laps" */;
        i32(frame.sp + 0x8B4) = 0x4189E0 /* "ai_strength" */;
        i32(frame.sp + 0x8C8) = 0x4189F0 /* "custom_strength" */;
        i32(frame.sp + 0x8DC) = 0x418A00 /* "opt_terrain" */;
        i32(frame.sp + 0x8F0) = 0x418A10 /* "ghost_type" */;
        i32(v430 + 4) = 2;
        i32(v430 + 8) = i32(frame.sp + 0xC24);
        i32(v430 + 0xC) = 0;
        i32(v430 + 0x10) = 0;
        v432 = i32(frame.sp + 0xBF8);
        i32(v432 + 4) = 5;
        i32(frame.sp + 0x940) = 0;
        v433 = i32(frame.sp + 0xBEC);
        i32(v432 + 0xC) = 0;
        i32(v432 + 8) = v433;
        i32(v432 + 0x10) = 0;
        v434 = call(f_0010B0D8, 0x2BCE98, v419);
        v437 = i32(frame.sp + 0xC00);
        i32(v437 + 0xC) = v434;
        i32(v437 + 4) = 7;
        i32(v437 + 0x10) = 0;
        i32(v437 + 8) = i32(frame.sp + 0xC1C);
        v447 = i32(frame.sp + 0xC04);
        i32(v447 + 4) = 7;
        i32(v447 + 0xC) = frame.sp;
        i32(v447 + 0x10) = 0;
        i32(v447 + 8) = i32(frame.sp + 0xC50);
        v449 = i32(frame.sp + 0xC0C);
        i32(v449 + 4) = 7;
        v450 = i32(frame.sp + 0xBA0);
        i32(v449 + 0x10) = 0;
        i32(v449 + 0xC) = v450;
        i32(v449 + 8) = i32(frame.sp + 0xC54);
        i32(frame.sp + 0x954) = 0x418A48 /* "flags" */;
        v452 = i32(frame.sp + 0xC14);
        i32(frame.sp + 0x968) = 0x418A50 /* "wear_factor" */;
        i32(frame.sp + 0x97C) = 0x418A60 /* "damage_mode" */;
        i32(frame.sp + 0x990) = 0x418A70 /* "season_type" */;
        i32(v452 + 4) = 7;
        i32(v452 + 8) = i32(frame.sp + 0xB9C);
        v454 = i32(frame.sp + 0xBAC);
        i32(v452 + 0x10) = 0;
        i32(v452 + 0xC) = v454;
        v455 = call(f_0010B3D0, 0x2BCF34);
        v458 = i32(frame.sp + 0xC20);
        i32(v458 + 0xC) = v455;
        i32(v458 + 4) = 7;
        i32(v458 + 0x10) = 0;
        i32(v458 + 8) = i32(frame.sp + 0xC60);
        v473 = i32(frame.sp + 0xC2C);
        i32(v473 + 4) = 0xA;
        i32(v473 + 0xC) = 0;
        i32(v473 + 0x10) = 0;
        i32(v473 + 8) = frame.sp + 0x880;
        v479 = i32(frame.sp + 0xC3C);
        i32(v479 + 0xC) = 0x12;
        i32(v479 + 4) = 3;
        i32(v479 + 0x10) = 0;
        i32(v479 + 8) = i32(frame.sp + 0xBD0);
        v484 = i32(frame.sp + 0xC44);
        i32(v484 + 4) = 3;
        i32(v484 + 0x10) = 0;
        i32(v484 + 0xC) = 0x40;
        i32(v484 + 8) = i32(frame.sp + 0xC30);
        v489 = i32(frame.sp + 0xC48);
        i32(v489 + 0xC) = 8;
        i32(v489 + 4) = 3;
        v493 = i32(frame.sp + 0xC48);
        i32(v493 + 0x10) = 0;
        i32(frame.sp + 0xA30) = 0x418AE0 /* "league_image" */;
        i32(v493 + 8) = i32(frame.sp + 0xC4C);
        v495 = i32(frame.sp + 0xC58);
        i32(v495 + 4) = 3;
        i32(v495 + 8) = i32(frame.sp + 0xC5C);
        v502 = i32(frame.sp + 0xC58);
        i32(v502 + 0xC) = 0x80;
        i32(v502 + 0x10) = 0;
        i32(frame.sp + 0x9F4) = 0x418AB8 /* "label" */;
        v507 = i32(frame.sp + 0xC68);
        i32(frame.sp + 0x9A4) = 0x418A80 /* "random_breakdowns" */;
        i32(frame.sp + 0x9B8) = 0x418A98 /* "circle_list" */;
        i32(frame.sp + 0x9CC) = 0x418AA8 /* "player" */;
        i32(frame.sp + 0x9E0) = 0x418AB0 /* "points" */;
        i32(frame.sp + 0xA08) = 0x418AC0 /* "track_image" */;
        i32(frame.sp + 0xA1C) = 0x418AD0 /* "track_small" */;
        v514 = i32(frame.sp + 0xC10);
        i32(v507 + 4) = 3;
        i32(v507 + 8) = i32(frame.sp + 0xBDC);
        i32(v507 + 0xC) = 0x80;
        i32(v507 + 0x10) = 0;
        v518 = i32(frame.sp + 0xC70);
        i32(v518 + 4) = 3;
        i32(v518 + 0x10) = 0;
        i32(v518 + 0xC) = 0x80;
        v519 = i32(frame.sp + 0xC78);
        i32(v519 + 0xC) = 4;
        i32(v519 + 4) = 3;
        i32(v519 + 0x10) = 0;
        i32(v518 + 8) = i32(frame.sp + 0xBD4);
        v522 = i32(frame.sp + 0xC80);
        i32(v522 + 4) = 7;
        v524 = i32(frame.sp + 0xBB0);
        i32(v519 + 8) = 0x418978 /* "(Press the X button to view)" */;
        i32(v522 + 0xC) = v524;
        i32(v522 + 0x10) = 0;
        v525 = i32(frame.sp + 0xC88);
        i32(v525 + 0xC) = 0x2B;
        i32(v525 + 4) = 0;
        i32(v525 + 0x10) = 0;
        i32(i32(frame.sp + 0xC80) + 8) = i32(frame.sp + 0xC64);
        v529 = i32(frame.sp + 0xC90);
        i32(v529 + 0xC) = 0x2C;
        i32(v529 + 4) = 0;
        i32(v529 + 0x10) = 0;
        i32(i32(frame.sp + 0xC88) + 8) = 0;
        v532 = i32(frame.sp + 0xBE0);
        i32(v532 + 0xC) = 0x2D;
        v534 = i32(frame.sp + 0xC90);
        i32(v532 + 4) = 0;
        i32(v532 + 0x10) = 0;
        i32(v534 + 8) = 0;
        i32(frame.sp + 0xA94) = 0x418B20 /* "reset_career" */;
        i32(frame.sp + 0xA44) = 0x418AF0 /* "instr" */;
        i32(frame.sp + 0xA58) = 0x418AF8 /* "auto_pit" */;
        i32(frame.sp + 0xA6C) = 0x418B08 /* "stats" */;
        i32(frame.sp + 0xA80) = 0x418B10 /* "reset_action" */;
        i32(v532 + 8) = 0;
        v536 = i32(frame.sp + 0xBE8);
        i32(v536 + 4) = 6;
        i32(frame.sp + 0xAA8) = 0x418820;
        i32(v536 + 8) = 0;
        i32(v536 + 0xC) = -1;
        i32(v536 + 0x10) = 0x1B;
        v539 = i32(frame.sp + 0xBF4);
        i32(v539 + 4) = 6;
        i32(v539 + 0xC) = -2;
        i32(v539 + 0x10) = 0xD;
        i32(v539 + 8) = 0x2BD590;
        v541 = i32(frame.sp + 0xBFC);
        v542 = u8(0x418B30);
        i32(v541 + 4) = 8;
        i32(v541 + 8) = 0x29FB78;
        i32(frame.sp + 0xAD0) = 0x418820;
        i32(v541 + 0xC) = 2;
        i32(v541 + 0x10) = 0;
        i32(frame.sp + 0xABC) = 0x418820;
        v546 = u64(0x4A82E8);
        v547 = i32(0x4A82F0);
        u64(frame.sp + 0xAE4) = u64(0x4A82E0);
        u64(frame.sp + 0xAEC) = v546;
        i32(frame.sp + 0xAF4) = v547;
        i8(frame.sp + 0xB00) = v542;
        call(f_003A5FD0, 0x2BD200, v514, 0, 0x3F);
        if (d != 3) {
            if (d != 2) {
                v561 = i32(0x418B60 /* "lyt" */);
                u64(frame.sp + 0xB00) = u64(0x418B58 /* "RaceSet.lyt" */);
                i32(frame.sp + 0xB08) = v561;
                goto L2BD258;
            }
            v553 = 0x418B48 /* "RaceSetC.lyt" */;
            v554 = u64(0x418B48 /* "RaceSetC.lyt" */);
        } else {
            v553 = 0x418B38 /* "opcarset.lyt" */;
            v554 = u64(0x418B38 /* "opcarset.lyt" */);
        }
        v557 = u8(v553 + 0xC);
        v558 = i32(v553 + 8);
        u64(frame.sp + 0xB00) = v554;
        i32(frame.sp + 0xB08) = v558;
        i8(frame.sp + 0xB0C) = v557;
L2BD258:
        call(f_003A5FD0, 0x2BD268, i32(frame.sp + 0xC40), 0, 0x14);
        i32(frame.sp + 0xB60) = i32(frame.sp + 0xC08);
        i32(frame.sp + 0xB68) = 0x2BD5A0;
        i32(frame.sp + 0xB64) = i32(frame.sp + 0xC6C);
        u64(frame.sp + 0xB40) = u64(frame.sp + 0xB60);
        u64(frame.sp + 0xB48) = u64(frame.sp + 0xB68);
        i32(frame.sp + 0xB50) = i32(frame.sp + 0xB70);
        v579 = call(f_00270C10, 0x2BD2C0, i32(frame.sp + 0xC38), -999, -999, 1);
        call(f_00273890, 0x2BD2D0, frame.sp + 0x880, 2);
        if (v579 != 0x2B) {
            if (v579 != 0x2C) {
                v600 = v579 + 2;
                if (v579 == 0x2D) {
                    f32(b + 0x38) = 0.92f;
                    call(f_002E03D0, 0x2BD350, Num(0.92f));
                    v600 = v579 + 2;
                }
            } else {
                f32(b + 0x38) = 0.92f;
                call(f_001378A8, 0x2BD324, 5, 0x418B68 /* "ai_dynamic_skill" */, Num(0.92f));
                v600 = v579 + 2;
            }
        } else {
            v592 = call(f_00109D58, 0x2BD2E4, i32(frame.sp + 0xB98));
            call(f_002AB9F8, 0x2BD2F0, v592, i32(b + 0x40));
            v600 = v579 + 2;
        }
        if ((uint32_t)v600 < (uint32_t)2 || v579 == d) {
            v624 = 0;
            if (v579 == -2 || v579 == d) v624 = 1;
            r625 = f32(frame.sp + 0xB88);
            v634 = i32(frame.sp + 0xBB8) == 0;
            v636 = i32(frame.sp + 0xB84) + v634 + 0x1F;
            i32(b + 4) = i32(frame.sp + 0xB8C) + v634;
            f32(b + 0x30) = to_float(bits_of(r625)) + 1.0f;
            i32(b + 0x1C) = v636;
            if (d != 2) i32(b + 0x20) = call(f_0010A2F8, 0x2BD3C4, v636, i32(b + 0x40));
            v644 = i32(frame.sp + 0xB90);
            v645 = i32(frame.sp + 0xB80);
            i32(b + 0x34) = i32(frame.sp + 0xB94) != 0;
            i32(b + 8) = v644;
            if (v645 != 0) i32(b + 0x3C) = 1 << ((v645 - 1) & 0x1F);
            v651 = i32(frame.sp + 0xBCC);
            if (d != 3) {
                call(f_002BD470, 0x2BD408, b);
                v651 = i32(frame.sp + 0xBCC);
            }
            call(f_002792E8, 0x2BD414, v651, 2);
            call(f_002792E8, 0x2BD420, i32(frame.sp + 0xBC8), 2);
            call(f_002BD908, 0x2BD42C, i32(frame.sp + 0xBEC), 2);
            call(f_002792E8, 0x2BD438, i32(frame.sp + 0xBC0), 2);
            return ret(v624);
        }
    }
}
DECOMP_PORT(002BC590, 0)
