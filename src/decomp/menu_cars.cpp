// Choice of a car for one player.
// Files: red_leds.img, carchoose.lyt, drivers.lyt, %s.car, %s/physics.val, %snull.tex, %s%d.tex.
// Names it looks up (settings, widgets, parts): uicar_, car_speed, is_demo, car_image, car_handling, car_durability, car_speed_num,
// car_handling_num, car_durability_num, #class, #chassis, #paint, #nickname, CarNo, enable_car%d_%d, label_list, ret_vals, exit, back, select,
// approve, paintkit, options, buttons, carmod, driver, before, name, after, player, mass, power, torque, torque_bal, pSA, PSA, Chassis,
// EngineNormal, power_max, torque_max, Transmission, torque_balance, UNSET, Knucklehead.
// Memory it takes, bytes: "label" 64, "UIButtonList" 28, "DynoTex" 24.
// State: 0x3D74EC, 0x3D74D0, 0x3D74C8, 0x3D74E4, 0x4A8128, 0x4A8130, 0x4A8120, 0x3D74BC, 0x3D74C4, 0x3D74D4.
// Called by: menu_players, menu_champion, menu_settings.
// Native code around it: arcade_mod_badges.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#include "layout/page.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_001193B0(void), f_00119410(void), f_00119428(void), f_00119488(void), f_00128AF0(void);
void f_0012A1A0(void), f_0012A220(void), f_0012A2D8(void), f_0012A450(void), f_0012A460(void), f_0012A508(void), f_0012A550(void);
void f_0012A608(void), f_0012C5D8(void), f_0012C828(void), f_0012C898(void), f_0012CD10(void), f_0012DC30(void), f_0012DC38(void);
void f_0012E7D0(void), f_0012E870(void), f_00132798(void), f_00132890(void), f_00134D60(void), f_00134DD0(void), f_00137750(void);
void f_001377C0(void), f_00137838(void), f_0013D2C0(void), f_0013D2C8(void), f_0013D2D0(void), f_0013D3C8(void), f_0013D480(void);
void f_0013D4B0(void), f_00164050(void), f_00164218(void), f_00164318(void), f_00270C10(void), f_00271420(void), f_00271490(void);
void f_00271500(void), f_00271570(void), f_00271878(void), f_00274E80(void), f_00274F20(void), f_002750A0(void), f_00279648(void);
void f_0028D640(void), f_0028D6E8(void), f_002979A8(void), f_0029D728(void), f_0029DA78(void), f_0029DB50(void), f_0029DB98(void);
void f_002A0B00(void), f_002A0B10(void), f_002A0B38(void), f_002A1CA8(void), f_002A4FC8(void), f_002A59E0(void), f_002A6C38(void);
void f_002A7168(void), f_002A71E0(void), f_002A7568(void), f_002A76A0(void), f_002A7968(void), f_002A7A38(void), f_002A7AE0(void);
void f_002A7AE8(void), f_002A7B10(void), f_002A7E38(void), f_002A8018(void), f_002A80F8(void), f_002A8168(void), f_002A81D8(void);
void f_002A8240(void), f_002A82A0(void), f_002A8300(void), f_002A8360(void), f_002A8508(void), f_002A8518(void), f_002A8800(void);
void f_002A89A0(void), f_002A8A28(void), f_002A8AB0(void), f_002A8C28(void), f_002A8C58(void), f_002A8EF0(void), f_002A8EF8(void);
void f_002A8F28(void), f_002A8F40(void), f_002A8F60(void), f_002AE178(void), f_002B39F0(void), f_002B3AF8(void), f_002B6938(void);
void f_002C9930(void), f_002DA480(void), f_002DA500(void), f_002DA578(void), f_002DA5F0(void), f_002DA700(void), f_002DA720(void);
void f_002DA7B0(void), f_002DA7C8(void), f_002E6508(void), f_002E66B8(void), f_002E66D8(void), f_002E66F8(void), f_002E6708(void);
void f_00331DF0(void), f_00331E48(void), f_00335288(void), f_00349078(void), f_00349288(void), f_003492A8(void), f_0034A098(void);
void f_003A3CC8(void), f_003A5ECC(void), f_003A5FD0(void), f_003A6130(void), f_003A7068(void), f_003A72D8(void), f_003A7648(void);
void f_003A778C(void), f_003A7AB8(void), f_003A7C70(void);
}

using namespace decomp_lang;

// MenuDoCarChoice
static void decomp_002A4FC8(void) {
    Frame frame(0x4F0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v37;
    int32_t v39;
    int32_t v89;
    int32_t v109;
    int32_t i;
    int32_t v117;
    int32_t v122;
    int32_t v132;
    int32_t v167;
    int32_t v169;
    int32_t v184;
    int32_t v185;
    int32_t v192;
    int32_t v196;
    int32_t v198;
    int32_t v202;
    int32_t v206;
    int32_t v207;
    int32_t v212;
    int32_t v220;
    int32_t v224;
    int32_t v228;
    int32_t v232;
    int32_t v236;
    int32_t v248;
    int32_t v286;
    int32_t v289;
    int32_t v292;
    int32_t v293;
    int32_t v295;
    int32_t v297;
    int32_t v299;
    int32_t v300;
    int32_t v301;
    int32_t v302;
    int32_t v303;
    int32_t v304;
    int32_t v305;
    int32_t v306;
    int32_t v308;
    int32_t v309;
    int32_t v311;
    int32_t v314;
    int32_t v317;
    int32_t v319;
    int32_t v324;
    int32_t v325;
    uint64_t v328;
    int32_t v329;
    int32_t v338;
    int32_t v348;
    int32_t v353;
    int32_t v362;
    int32_t v364;
    int32_t v365;
    int32_t v374;
    int32_t v401;
    int32_t v405;
    i32(frame.sp + 0x3C0) = b;
    i32(frame.sp + 0x3C4) = c;
    call(f_002E6508, 0x2A5004);
    call(f_0012C5D8, 0x2A500C);
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x3C8) = frame.sp + 0x8C;
    i32(frame.sp + 0x14) = 0x415620;
    call(f_002A7AE8, 0x2A502C, i32(frame.sp + 0x3C8));
    i32(frame.sp + 0x3CC) = frame.sp + 0x98;
    call(f_002A7AE8, 0x2A503C, frame.sp + 0x98);
    i32(frame.sp + 0x3D0) = frame.sp + 0xA4;
    call(f_002A7AE8, 0x2A5048, frame.sp + 0xA4);
    v37 = menu_state::car_page_count();
    v39 = v37 + 1;
    if (v37 == 0) {
        call(f_002A7B10, 0x2A505C);
        v39 = menu_state::car_page_count() + 1;
    }
    i32(frame.sp + 0x24) = 0;
    menu_state::car_page_count() = v39;
    i32(frame.sp + 0x18) = v39;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x1C) = 0;
    call(f_002A7E38, 0x2A5088, frame.sp, 1);
    call(f_002A8508, 0x2A5090, frame.sp);
    i32(frame.sp + 0xC4) = 0x4155C0;
    i32(frame.sp + 0xC0) = 0;
    call(f_003A778C, 0x2A50B0, frame.sp + 0xC8, 0x4150E0 /* "uicar_" */);
    i32(frame.sp + 0xDC) = 0;
    call(f_002A7AE0, 0x2A50C0, frame.sp + 0xB0, frame.sp);
    i32(frame.sp + 0xE0) = 0;
    i32(frame.sp + 0x100) = 0;
    i32(frame.sp + 0x104) = 0x4154A0;
    i32(frame.sp + 0x10C) = 0;
    i32(frame.sp + 0x108) = frame.sp;
    call(f_003A5FD0, 0x2A50EC, frame.sp + 0x110, 0, 0xA);
    i32(frame.sp + 0x11C) = call(f_00349078, 0x2A50FC, 0x4150A0 /* "red_leds.img" */);
    i32(frame.sp + 0x440) = frame.sp + 0x120;
    i32(frame.sp + 0x130) = 0;
    i32(frame.sp + 0x134) = 0x4154A0;
    i32(frame.sp + 0x13C) = 1;
    i32(frame.sp + 0x138) = frame.sp;
    call(f_003A5FD0, 0x2A5128, frame.sp + 0x140, 0, 0xA);
    v89 = call(f_00349078, 0x2A5130, 0x4150A0 /* "red_leds.img" */);
    i32(frame.sp + 0x3E4) = frame.sp + 0x150;
    i32(frame.sp + 0x14C) = v89;
    i32(frame.sp + 0x164) = 0x4154A0;
    i32(frame.sp + 0x16C) = 2;
    i32(frame.sp + 0x160) = 0;
    i32(frame.sp + 0x168) = frame.sp;
    call(f_003A5FD0, 0x2A5160, frame.sp + 0x170, 0, 0xA);
    i32(frame.sp + 0x17C) = call(f_00349078, 0x2A5168, 0x4150A0 /* "red_leds.img" */);
    i32(frame.sp + 0x194) = 0x4153E0;
    i32(frame.sp + 0x1B4) = 0x415440;
    i32(frame.sp + 0x190) = 0;
    i32(frame.sp + 0x198) = frame.sp;
    i32(frame.sp + 0x1B0) = 0;
    i32(frame.sp + 0x1B8) = frame.sp;
    v109 = call(f_0012C898, 0x2A519C, frame.sp + 0x49);
    if (v109 == 0) {
        i32(frame.sp + 0x1BC) = 0;
    } else {
        i32(frame.sp + 0x1BC) = i32(v109 + 0x10) != 0;
    }
    i = 0;
    i32(frame.sp + 0x3D4) = 0;
    v117 = call(f_00119428, 0x2A51C4, i32(frame.sp + 0x3C4));
    v122 = menu_state::nickname_choice_count();
    menu_state::nickname_choice_count() = v122 + 1;
    i32(frame.sp + 0x1C0) = 0x415680;
    i32(frame.sp + 0x420) = frame.sp + 0x1C0;
    i32(v122 * 4 + 0x3D74F0) = frame.sp + 0x1C0;
    i32(frame.sp + 0x1C4) = 0;
    i32(frame.sp + 0x1C8) = 0;
    v132 = call(f_002E66F8, 0x2A5210);
    i32(frame.sp + 0x428) = frame.sp + 0x1D0;
    i32(frame.sp + 0x3FC) = frame.sp + 0x180;
    i32(frame.sp + 0x41C) = frame.sp + 0x1BC;
    i32(frame.sp + 0x3E8) = frame.sp + 0x248;
    i32(frame.sp + 0x410) = frame.sp + 0xB0;
    i32(frame.sp + 0x3F0) = frame.sp + 0x25C;
    i32(frame.sp + 0x430) = frame.sp + 0xF0;
    i32(frame.sp + 0x3F8) = frame.sp + 0x270;
    i32(frame.sp + 0x400) = frame.sp + 0x284;
    i32(frame.sp + 0x40C) = frame.sp + 0x298;
    i32(frame.sp + 0x43C) = frame.sp + 0x110;
    i32(frame.sp + 0x418) = frame.sp + 0x2AC;
    i32(frame.sp + 0x3DC) = frame.sp + 0x140;
    i32(frame.sp + 0x424) = frame.sp + 0x2C0;
    i32(frame.sp + 0x3F4) = frame.sp + 0x170;
    i32(frame.sp + 0x408) = frame.sp + 0x1A0;
    i32(frame.sp + 0x42C) = frame.sp + 0x2D4;
    i32(frame.sp + 0x434) = frame.sp + 0x2E8;
    i32(frame.sp + 0x438) = frame.sp + 0x2FC;
    i32(frame.sp + 0x444) = frame.sp + 0x310;
    i32(frame.sp + 0x3D8) = frame.sp + 0x324;
    i32(frame.sp + 0x3E0) = frame.sp + 0x338;
    i32(frame.sp + 0x3EC) = frame.sp + 0x34C;
    i32(frame.sp + 0x414) = frame.sp + 0x3A0;
    i32(frame.sp + 0x404) = frame.sp + 0x380;
    for (;;) {
        v167 = i32(frame.sp + 0x3D4);
        if (i >= v132) break;
        v169 = call(f_002E66D8, 0x2A5304, i);
        if (call(f_003A72D8, 0x2A5310, v169, v117) == 0) {
            i32(frame.sp + 0x1C4) = i;
            i32(frame.sp + 0x3D4) = 1;
            v167 = i32(frame.sp + 0x3D4);
            break;
        }
        ++i;
    }
    if (v167 == 0) call(f_00331E48, 0x2A533C, 0x414AE0 /* "NickNameMulti::select_name: name %s was not found!" */, v117, v167);
    v184 = 0;
    v185 = call(f_002E66F8, 0x2A5344);
    v192 = menu_state::nickname_choice_count();
    for (;;) {
        v196 = 0;
        v198 = i32(frame.sp + 0x1C4) + v185 + v184;
        i32(frame.sp + 0x1C4) = modulo(v198, v185);
        if (v192 <= 0) break;
        v202 = menu_state::nickname_choice_count();
        v206 = (0 - v202) & 3;
        v207 = 0x3D74F0;
        if (v206 != 0) {
            if (v206 < 3) {
                v212 = i32(v207);
                if (v206 < 2) {
                    if (v212 == 0) {
                        v207 += 4;
                    } else {
                        v207 += 4;
                        if (v212 != frame.sp + 0x1C0 && i32(v212 + 8) != 0) v196 = i32(v212 + 4) == modulo(v198, v185);
                    }
                    --v202;
                    v212 = i32(v207);
                }
                if (v212 == 0) {
                    v207 += 4;
                } else {
                    v207 += 4;
                    if (v212 != frame.sp + 0x1C0 && i32(v212 + 8) != 0) v196 = i32(v212 + 4) == modulo(v198, v185) ? 1 : v196;
                }
                --v202;
            }
            v220 = i32(v207);
            if (v220 == 0) {
                --v202;
            } else {
                --v202;
                if (v220 != frame.sp + 0x1C0 && i32(v220 + 8) != 0) v196 = i32(v220 + 4) == modulo(v198, v185) ? 1 : v196;
            }
            v207 += 4;
            if (v202 == 0) goto L2A5500;
        }
        for (;;) {
            v224 = i32(v207);
            if (v224 == 0) {
                v228 = i32(v207 + 4);
            } else if (v224 == frame.sp + 0x1C0) {
                v228 = i32(v207 + 4);
            } else if (i32(v224 + 8) == 0) {
                v228 = i32(v207 + 4);
            } else {
                v196 = i32(v224 + 4) == modulo(v198, v185) ? 1 : v196;
                v228 = i32(v207 + 4);
            }
            if (v228 == 0) {
                v232 = i32(v207 + 8);
            } else if (v228 == frame.sp + 0x1C0) {
                v232 = i32(v207 + 8);
            } else if (i32(v228 + 8) == 0) {
                v232 = i32(v207 + 8);
            } else {
                v196 = i32(v228 + 4) == modulo(v198, v185) ? 1 : v196;
                v232 = i32(v207 + 8);
            }
            if (v232 == 0) {
                v236 = i32(v207 + 0xC);
            } else if (v232 == frame.sp + 0x1C0) {
                v236 = i32(v207 + 0xC);
            } else if (i32(v232 + 8) == 0) {
                v236 = i32(v207 + 0xC);
            } else {
                v196 = i32(v232 + 4) == modulo(v198, v185) ? 1 : v196;
                v236 = i32(v207 + 0xC);
            }
            if (v236 == 0) {
                v202 -= 4;
            } else {
                v202 -= 4;
                if (v236 != frame.sp + 0x1C0 && i32(v236 + 8) != 0) v196 = i32(v236 + 4) == modulo(v198, v185) ? 1 : v196;
            }
            v207 += 0x10;
            if (v202 == 0) break;
        }
L2A5500:
        v184 = v184 == 0 ? 1 : v184;
        if (v196 == 0) break;
    }
    i32(i32(frame.sp + 0x428) + 8) = 0x2A4FB8;
    v248 = i32(frame.sp + 0x428);
    i32(frame.sp + 0x1EC) = 0x2A70A8;
    i32(v248 + 4) = 8;
    i32(v248 + 0xC) = 0;
    i32(v248 + 0x10) = 0;
    i32(frame.sp + 0x1F0) = 1;
    i32(frame.sp + 0x1E8) = 8;
    i32(frame.sp + 0x1F4) = 0;
    i32(frame.sp + 0x1FC) = 5;
    i32(frame.sp + 0x208) = 0;
    i32(frame.sp + 0x25C) = 0x415100 /* "car_speed" */;
    i32(frame.sp + 0x204) = 0;
    i32(frame.sp + 0x210) = 5;
    i32(frame.sp + 0x21C) = 0;
    i32(frame.sp + 0x218) = 0;
    i32(frame.sp + 0x200) = i32(frame.sp + 0x3FC);
    i32(frame.sp + 0x230) = 0;
    i32(frame.sp + 0x214) = i32(frame.sp + 0x408);
    i32(frame.sp + 0x224) = 2;
    i32(frame.sp + 0x22C) = 0;
    i32(frame.sp + 0x228) = i32(frame.sp + 0x41C);
    i32(frame.sp + 0x238) = 5;
    i32(frame.sp + 0x23C) = frame.sp;
    i32(frame.sp + 0x244) = 0;
    i32(frame.sp + 0x240) = 0;
    i32(frame.sp + 0x220) = 0x4150E8 /* "is_demo" */;
    i32(frame.sp + 0x248) = 0x4150F0 /* "car_image" */;
    i32(frame.sp + 0x1D0) = 0x414A30;
    i32(frame.sp + 0x1E4) = 0x414A30;
    v286 = i32(frame.sp + 0x3E8);
    i32(frame.sp + 0x1F8) = 0;
    v289 = i32(frame.sp + 0x414);
    i32(frame.sp + 0x20C) = 0;
    i32(frame.sp + 0x234) = 0;
    i32(v286 + 4) = 5;
    i32(v286 + 8) = i32(frame.sp + 0x410);
    i32(v286 + 0xC) = 0;
    i32(v286 + 0x10) = 0;
    v292 = i32(frame.sp + 0x3F0);
    i32(v292 + 4) = 5;
    i32(v292 + 0x10) = 0;
    i32(v292 + 0xC) = 0;
    v293 = i32(frame.sp + 0x3F8);
    i32(v293 + 4) = 5;
    i32(v293 + 0x10) = 0;
    i32(v293 + 0xC) = 0;
    i32(v292 + 8) = i32(frame.sp + 0x430);
    v295 = i32(frame.sp + 0x400);
    i32(v295 + 0x10) = 0;
    i32(v295 + 4) = 5;
    v297 = i32(frame.sp + 0x3F8);
    i32(v295 + 0xC) = 0;
    i32(v297 + 8) = frame.sp + 0x120;
    v299 = i32(frame.sp + 0x40C);
    i32(v299 + 0x10) = 0;
    v300 = i32(frame.sp + 0x400);
    i32(v299 + 4) = 3;
    i32(v300 + 8) = frame.sp + 0x150;
    i32(v299 + 0xC) = 9;
    v301 = i32(frame.sp + 0x418);
    i32(v301 + 0x10) = 0;
    v302 = i32(frame.sp + 0x43C);
    v303 = i32(frame.sp + 0x40C);
    i32(v301 + 4) = 3;
    i32(v303 + 8) = v302;
    i32(v301 + 0xC) = 9;
    v304 = i32(frame.sp + 0x424);
    i32(v304 + 4) = 3;
    i32(v304 + 0xC) = 9;
    v305 = i32(frame.sp + 0x3DC);
    v306 = i32(frame.sp + 0x418);
    i32(v304 + 0x10) = 0;
    i32(v306 + 8) = v305;
    i32(frame.sp + 0x270) = 0x415110 /* "car_handling" */;
    i32(frame.sp + 0x284) = 0x415120 /* "car_durability" */;
    i32(frame.sp + 0x298) = 0x415130 /* "car_speed_num" */;
    i32(frame.sp + 0x2AC) = 0x415140 /* "car_handling_num" */;
    i32(frame.sp + 0x2C0) = 0x415158 /* "car_durability_num" */;
    i32(frame.sp + 0x2D4) = 0x415170 /* "#class" */;
    i32(v304 + 8) = i32(frame.sp + 0x3F4);
    v308 = i32(frame.sp + 0x42C);
    i32(v308 + 4) = 0x10;
    i32(v308 + 8) = 0;
    v309 = i32(frame.sp + 0x3C8);
    i32(v308 + 0x10) = 0;
    i32(v308 + 0xC) = v309;
    v311 = i32(frame.sp + 0x434);
    i32(v311 + 0xC) = i32(frame.sp + 0x3CC);
    i32(v311 + 4) = 0x10;
    i32(v311 + 0x10) = 0;
    i32(v311 + 8) = 0;
    v314 = i32(frame.sp + 0x438);
    i32(v314 + 0xC) = i32(frame.sp + 0x3D0);
    i32(v314 + 0x10) = 0;
    i32(v314 + 4) = 0x10;
    i32(v314 + 8) = 0;
    v317 = i32(frame.sp + 0x444);
    i32(v317 + 0xC) = frame.sp + 0x1C0;
    i32(v317 + 0x10) = 0;
    i32(v317 + 8) = 0;
    i32(v317 + 4) = 0x10;
    v319 = i32(frame.sp + 0x3D8);
    i32(v319 + 0x10) = 0x1B;
    i32(v319 + 0xC) = -1;
    i32(v319 + 4) = 6;
    i32(v319 + 8) = 0x2A7180;
    v324 = i32(frame.sp + 0x3E0);
    i32(v324 + 0x10) = 0xD;
    i32(v324 + 4) = 6;
    i32(v324 + 0xC) = -2;
    i32(v324 + 8) = 0x2A70D0;
    i32(frame.sp + 0x2E8) = 0x415178 /* "#chassis" */;
    v325 = i32(frame.sp + 0x3EC);
    i32(frame.sp + 0x2FC) = 0x415188 /* "#paint" */;
    i32(frame.sp + 0x310) = 0x415190 /* "#nickname" */;
    i32(v325 + 4) = 8;
    i32(frame.sp + 0x34C) = 0x414A30;
    i32(v325 + 8) = 0x29FB78;
    i32(v325 + 0xC) = 2;
    i32(v325 + 0x10) = 0;
    i32(frame.sp + 0x324) = 0x414A30;
    i32(frame.sp + 0x338) = 0x414A30;
    v328 = u64(0x4A8128);
    v329 = i32(0x4A8130);
    u64(frame.sp + 0x360) = u64(0x4A8120);
    u64(frame.sp + 0x368) = v328;
    i32(frame.sp + 0x370) = v329;
    call(f_003A5FD0, 0x2A5820, v289, 0, 0x14);
    i32(frame.sp + 0x3A4) = i32(frame.sp + 0x428);
    i32(frame.sp + 0x3A0) = 0x4151A0 /* "carchoose.lyt" */;
    v338 = i32(0x3D74DC);
    u64(frame.sp + 0x380) = u64(frame.sp + 0x3A0);
    u64(frame.sp + 0x388) = u64(frame.sp + 0x3A8);
    i32(frame.sp + 0x390) = i32(frame.sp + 0x3B0);
    call(f_002A8360, 0x2A586C, frame.sp, v338);
    v348 = i32(frame.sp + 0x3FC);
    if (i32(0x3D74E0) != 0) {
        call(f_002A0B10, 0x2A5884);
        v348 = i32(frame.sp + 0x3FC);
    }
    v353 = i32(frame.sp + 0x404);
    i32(0x3D74D4) = v348;
    v362 = ~call(f_00270C10, 0x2A58A4, v353, -999, -999, 1) != 0;
    v364 = i32(frame.sp + 0x1C4);
    i32(0x3D74D4) = 0;
    i32(0x3D74E0) = v362;
    v365 = call(f_002E66D8, 0x2A58C4, v364);
    call(f_001193B0, 0x2A58D0, v365, i32(frame.sp + 0x3C4));
    v374 = call(f_002E66B8, 0x2A58D8, i32(frame.sp + 0x1C4));
    call(f_00119410, 0x2A58E4, v374, i32(frame.sp + 0x3C4));
    call(f_002A8018, 0x2A58EC);
    v401 = i32(frame.sp + 0x3C0);
    v405 = i32(i32(frame.sp + 0x1C) * 0x6F4 + menu_state::cars() + (i32(frame.sp + 0x24) * 8 + i32(frame.sp + 0x20) * 0x58) + 0x14);
    i32(0x3D74DC) = v405;
    if (v401 != 0) i32(v401) = v405;
    call(f_0012C828, 0x2A5940);
    call(f_002E6708, 0x2A5948);
    call(f_002A8800, 0x2A5954, i32(frame.sp + 0x420), 2);
    call(f_002A71E0, 0x2A5960, i32(frame.sp + 0x408), 2);
    call(f_002A7168, 0x2A596C, i32(frame.sp + 0x3FC), 2);
    call(f_002A7568, 0x2A5978, i32(frame.sp + 0x3E4), 2);
    call(f_002A7568, 0x2A5984, i32(frame.sp + 0x440), 2);
    call(f_002A7568, 0x2A5990, i32(frame.sp + 0x430), 2);
    call(f_002A7A38, 0x2A599C, i32(frame.sp + 0x410), 2);
    call(f_002A8518, 0x2A59A8, frame.sp, 2);
    return ret(v362);
}
DECOMP_PORT(002A4FC8, 0)

// MenuDoCarList
static void decomp_002A59E0(void) {
    Frame frame(0x2F60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v512;
    int32_t v516;
    int32_t v9;
    int32_t v522;
    int32_t v528;
    int32_t v529;
    int32_t v531;
    int32_t v536;
    int32_t v538;
    int32_t v28;
    int32_t v29;
    int32_t v544;
    int32_t v547;
    int32_t v36;
    int32_t v548;
    int32_t v549;
    int32_t v40;
    int32_t v552;
    int32_t v554;
    int32_t v555;
    int32_t v556;
    int32_t v557;
    int32_t v558;
    int32_t v559;
    int32_t v560;
    int32_t v56;
    int32_t v57;
    int32_t v566;
    int32_t v570;
    int32_t v572;
    int32_t v574;
    int32_t v576;
    int32_t v579;
    int32_t v583;
    uint64_t v587;
    int32_t v76;
    int32_t v588;
    int32_t v84;
    int32_t v600;
    int32_t v604;
    int32_t v615;
    int32_t v634;
    int32_t v127;
    int32_t v640;
    int32_t v646;
    int32_t v135;
    int32_t v136;
    int32_t i;
    int32_t m;
    int32_t v139;
    int32_t v648;
    int32_t v649;
    int32_t v651;
    int32_t v652;
    int32_t j;
    int32_t v146;
    int32_t v658;
    int32_t v150;
    int32_t v659;
    int32_t v158;
    int32_t v162;
    int32_t v673;
    int32_t v179;
    int32_t v181;
    int32_t v186;
    int32_t v193;
    int32_t v194;
    int32_t v198;
    int32_t v201;
    int32_t v202;
    int32_t v203;
    int32_t v205;
    int32_t v208;
    int32_t k;
    int32_t v280;
    int32_t v317;
    int32_t v318;
    int32_t v323;
    int32_t v328;
    int32_t v329;
    int32_t v330;
    int32_t v340;
    int32_t v341;
    int32_t v343;
    int32_t v344;
    int32_t v348;
    int32_t v349;
    int32_t v354;
    int32_t v358;
    int32_t v359;
    int32_t v364;
    int32_t v369;
    int32_t v374;
    int32_t v378;
    int32_t v379;
    int32_t v384;
    int32_t v388;
    int32_t v398;
    int32_t v402;
    int32_t v417;
    int32_t v443;
    int32_t v445;
    int32_t v455;
    int32_t v456;
    int32_t v458;
    int32_t v467;
    int32_t v477;
    int32_t v485;
    int32_t v498;
    i32(frame.sp + 0x2DE0) = self;
    i32(0x3D74C0) = self;
    v9 = 0;
    i32(frame.sp + 0x2DE4) = b;
    i32(frame.sp + 0x2DE8) = c;
    i32(0x3D74B8) = d;
    i32(frame.sp + 0x2DEC) = 0;
    i32(frame.sp + 0x2DDC) = 0;
    i32(frame.sp + 0x2DF0) = 0;
    i32(frame.sp + 0x2DD8) = 0;
    if (self == 0 || self == 2) i32(frame.sp + 0x2DF0) = 1;
    i32(frame.sp + 0x2DF4) = 1;
    v28 = i8(0x4151E4);
    v29 = i8(0x4151E5);
    i32(frame.sp + 0xA40) = i32(0x4151E0 /* "CarNo" */);
    i8(frame.sp + 0xA44) = v28;
    i8(frame.sp + 0xA45) = v29;
    if (i32(frame.sp + 0x2DF0) != 0) {
        v36 = call(f_0013D4B0, 0x2A5AB0);
        v40 = call(f_0013D480, 0x2A5AB8, v36);
        call(f_003A7068, 0x2A5ACC, frame.sp + 0xA50, 0x4151E8 /* "%s%s" */, frame.sp + 0xA40, v40 + 0x18);
        i32(frame.sp + 0x2DD0) = -1;
        call(f_00137838, 0x2A5AE0, 0, frame.sp + 0xA50, frame.sp + 0x2DD0);
        v56 = i32(frame.sp + 0x2DD0);
        v57 = i32(frame.sp + 0x2DE8);
        if (v56 != -1) {
            i32(v57) = v56;
            i32(frame.sp + 0x2DF4) = 0;
        }
    }
    call(f_0013D2C0, 0x2A5B04, i32(i32(frame.sp + 0x2DE8)), d);
    call(f_00164050, 0x2A5B0C);
    if (i32(frame.sp + 0x2DE0) != 4) {
        i32(frame.sp + 0x2DF8) = call(f_0012A550, 0x2A5B34);
    } else {
        i32(frame.sp + 0x2DF8) = call(f_0012A450, 0x2A5B24);
    }
    v76 = 0;
    if (i32(frame.sp + 0x2DF8) <= 0) {
        i32(frame.sp + 0x2E54) = frame.sp + 0xB50;
        i32(frame.sp + 0x2E04) = frame.sp + 0x520;
        v84 = i32(frame.sp + 0x2DEC) * 4;
        i32(frame.sp + 0x2E58) = frame.sp + 0xB51;
        i32(frame.sp + 0x2E7C) = frame.sp + 0xB91;
        i32(frame.sp + 0x2E9C) = frame.sp + 0xBD1;
        i32(frame.sp + 0x2E78) = frame.sp + 0xB90;
        i32(frame.sp + 0x2E98) = frame.sp + 0xBD0;
        i32(frame.sp + 0x2EB8) = frame.sp + 0xC30;
        i32(frame.sp + 0x2E80) = frame.sp + 0x1150;
        i32(frame.sp + 0x2E84) = frame.sp + 0x2DD8;
        i32(frame.sp + 0x2E2C) = frame.sp + 0x1681;
        i32(frame.sp + 0x2E38) = frame.sp + 0x1691;
        i32(frame.sp + 0x2E44) = frame.sp + 0x16A1;
        i32(frame.sp + 0x2E50) = frame.sp + 0x16B1;
        i32(frame.sp + 0x2E60) = frame.sp + 0x16C0;
        i32(frame.sp + 0x2E28) = frame.sp + 0x1680;
        i32(frame.sp + 0x2E34) = frame.sp + 0x1690;
        i32(frame.sp + 0x2E40) = frame.sp + 0x16A0;
        i32(frame.sp + 0x2E4C) = frame.sp + 0x16B0;
        i32(frame.sp + 0x2E8C) = frame.sp + 0x2DDC;
        i32(frame.sp + 0x2EA8) = frame.sp + 0x2B50;
        i32(frame.sp + 0x2EBC) = frame.sp + 0x2B90;
        i32(frame.sp + 0x2E0C) = frame.sp + 0x2BA4;
        i32(frame.sp + 0x2E14) = frame.sp + 0x2BB8;
        i32(frame.sp + 0x2E1C) = frame.sp + 0x2BCC;
        i32(frame.sp + 0x2E24) = frame.sp + 0x2BE0;
        i32(frame.sp + 0x2E3C) = frame.sp + 0x2BF4;
        i32(frame.sp + 0x2E48) = frame.sp + 0x2C08;
        i32(frame.sp + 0x2E5C) = frame.sp + 0x2C1C;
        i32(frame.sp + 0x2E68) = frame.sp + 0x2C30;
        i32(frame.sp + 0x2E70) = frame.sp + 0x2C44;
        i32(frame.sp + 0x2E74) = frame.sp + 0x2C58;
        i32(frame.sp + 0x2E88) = frame.sp + 0x2C6C;
        i32(frame.sp + 0x2E90) = frame.sp + 0x2C80;
        i32(frame.sp + 0x2E94) = frame.sp + 0x2C94;
        i32(frame.sp + 0x2EA0) = frame.sp + 0x2CA8;
        i32(frame.sp + 0x2EA4) = frame.sp + 0x2CBC;
        i32(frame.sp + 0x2EAC) = frame.sp + 0x2CD0;
        i32(frame.sp + 0x2EB0) = frame.sp + 0x2CE4;
        i32(frame.sp + 0x2EB4) = frame.sp + 0x2CF8;
        i32(frame.sp + 0x2E08) = frame.sp + 0x2D0C;
        i32(frame.sp + 0x2E10) = frame.sp + 0x2D20;
        i32(frame.sp + 0x2E18) = frame.sp + 0x2D34;
        i32(frame.sp + 0x2E20) = frame.sp + 0x2D48;
        i32(frame.sp + 0x2E30) = frame.sp + 0x2D5C;
        i32(frame.sp + 0x2E6C) = frame.sp + 0x2DB0;
        i32(frame.sp + 0x2E64) = frame.sp + 0x2D90;
    } else {
        i32(frame.sp + 0x2E54) = frame.sp + 0xB50;
        i32(frame.sp + 0x2E04) = frame.sp + 0x520;
        v84 = i32(frame.sp + 0x2DEC) * 4;
        i32(frame.sp + 0x2E58) = frame.sp + 0xB51;
        i32(frame.sp + 0x2E7C) = frame.sp + 0xB91;
        i32(frame.sp + 0x2E9C) = frame.sp + 0xBD1;
        i32(frame.sp + 0x2E78) = frame.sp + 0xB90;
        i32(frame.sp + 0x2E98) = frame.sp + 0xBD0;
        i32(frame.sp + 0x2EB8) = frame.sp + 0xC30;
        i32(frame.sp + 0x2E80) = frame.sp + 0x1150;
        i32(frame.sp + 0x2E84) = frame.sp + 0x2DD8;
        i32(frame.sp + 0x2E2C) = frame.sp + 0x1681;
        i32(frame.sp + 0x2E38) = frame.sp + 0x1691;
        i32(frame.sp + 0x2E44) = frame.sp + 0x16A1;
        i32(frame.sp + 0x2E50) = frame.sp + 0x16B1;
        i32(frame.sp + 0x2E60) = frame.sp + 0x16C0;
        i32(frame.sp + 0x2E28) = frame.sp + 0x1680;
        i32(frame.sp + 0x2E34) = frame.sp + 0x1690;
        i32(frame.sp + 0x2E40) = frame.sp + 0x16A0;
        i32(frame.sp + 0x2E4C) = frame.sp + 0x16B0;
        i32(frame.sp + 0x2E8C) = frame.sp + 0x2DDC;
        i32(frame.sp + 0x2EA8) = frame.sp + 0x2B50;
        i32(frame.sp + 0x2EBC) = frame.sp + 0x2B90;
        i32(frame.sp + 0x2E0C) = frame.sp + 0x2BA4;
        i32(frame.sp + 0x2E14) = frame.sp + 0x2BB8;
        i32(frame.sp + 0x2E1C) = frame.sp + 0x2BCC;
        i32(frame.sp + 0x2E24) = frame.sp + 0x2BE0;
        i32(frame.sp + 0x2E3C) = frame.sp + 0x2BF4;
        i32(frame.sp + 0x2E48) = frame.sp + 0x2C08;
        i32(frame.sp + 0x2E5C) = frame.sp + 0x2C1C;
        i32(frame.sp + 0x2E68) = frame.sp + 0x2C30;
        i32(frame.sp + 0x2E70) = frame.sp + 0x2C44;
        i32(frame.sp + 0x2E74) = frame.sp + 0x2C58;
        i32(frame.sp + 0x2E88) = frame.sp + 0x2C6C;
        i32(frame.sp + 0x2E90) = frame.sp + 0x2C80;
        i32(frame.sp + 0x2E94) = frame.sp + 0x2C94;
        i32(frame.sp + 0x2EA0) = frame.sp + 0x2CA8;
        i32(frame.sp + 0x2EA4) = frame.sp + 0x2CBC;
        i32(frame.sp + 0x2EAC) = frame.sp + 0x2CD0;
        i32(frame.sp + 0x2EB0) = frame.sp + 0x2CE4;
        i32(frame.sp + 0x2EB4) = frame.sp + 0x2CF8;
        i32(frame.sp + 0x2E08) = frame.sp + 0x2D0C;
        i32(frame.sp + 0x2E10) = frame.sp + 0x2D20;
        i32(frame.sp + 0x2E18) = frame.sp + 0x2D34;
        i32(frame.sp + 0x2E20) = frame.sp + 0x2D48;
        i32(frame.sp + 0x2E30) = frame.sp + 0x2D5C;
        i32(frame.sp + 0x2E6C) = frame.sp + 0x2DB0;
        i32(frame.sp + 0x2E64) = frame.sp + 0x2D90;
        for (;;) {
            v127 = call(f_0012A508, 0x2A5CD0, v76);
            if (i32(frame.sp + 0x2DE0) == 4) {
                v135 = v76 + 1;
                if (i32(v127 + 4) < 0x320) goto L2A5E64;
            }
            v136 = 0;
            if (d <= 0) {
                v135 = v76 + 1;
            } else {
                i = 0;
                v135 = v76 + 1;
                for (;;) {
                    v139 = i;
                    ++i;
                    v136 = call(f_0012A220, 0x2A5D18, i32(v127 + 4), v139) != 0 ? 1 : v136;
                    if (i >= d) break;
                }
            }
            if (v136 != 0) {
                v208 = i32(frame.sp + 0x2DF8);
                goto L2A5E68;
            }
            j = 0;
            v146 = frame.sp;
            for (;;) {
                if (j >= i32(frame.sp + 0x2DEC)) {
                    v158 = i32(v127 + 4);
                    break;
                }
                v150 = call(f_0012A508, 0x2A5D64, i32(v146));
                if (call(f_003A72D8, 0x2A5D70, v150 + 8, v127 + 8) == 0) {
                    v136 = 1;
                    v158 = i32(v127 + 4);
                    break;
                }
                v146 += 4;
                ++j;
            }
            if (v158 != 0x3AF) {
                v179 = v127 + 8;
            } else {
                v162 = call(f_00119488, 0x2A5D98);
                call(f_003A7068, 0x2A5DAC, i32(frame.sp + 0x2E54), 0x4151F0 /* "enable_car%d_%d" */, i32(v127 + 4), v162);
                i32(frame.sp + 0x2DD4) = 0;
                call(f_00137750, 0x2A5DC0, 5, i32(frame.sp + 0x2E54), frame.sp + 0x2DD4);
                v179 = v127 + 8;
                if (i32(frame.sp + 0x2DD4) == 0) goto L2A5E64;
            }
            v181 = call(f_00164218, 0x2A5DD4, v179);
            v186 = i32(frame.sp + 0x2DE4);
            if (v181 == 5) {
                call(f_00331E48, 0x2A5DF4, 0x415200 /* "Couldn't find a car class for chassis %s" */, v179);
                v186 = i32(frame.sp + 0x2DE4);
            }
            if (v181 != v186) {
                v208 = i32(frame.sp + 0x2DF8);
                goto L2A5E68;
            }
            v193 = i32(frame.sp + 0x2E04);
            if (v136 == 0) {
                v198 = call(f_0012A1A0, 0x2A5E28, i32(v127 + 4), d);
                v201 = i32(frame.sp + 0x2DEC);
                if (v198 != 0) {
                    i32(frame.sp + 0x2DD8) = v9;
                    i32(frame.sp + 0x2DDC) = v201;
                }
                v202 = i32(frame.sp + 0x2DEC);
                v203 = v9 * 4;
                v205 = frame.sp + v84;
                ++v9;
                i32(frame.sp + 0x2DEC) = v202 + 1;
                i32(i32(frame.sp + 0x2E04) + v203) = v76;
                v84 = v202 * 4 + 4;
                i32(v205) = v76;
            } else {
                v194 = v9 * 4;
                ++v9;
                i32(v193 + v194) = v76;
            }
L2A5E64:
            v208 = i32(frame.sp + 0x2DF8);
L2A5E68:
            v76 = v135;
            if (v76 >= v208) break;
        }
    }
    k = 0;
    call(f_00164318, 0x2A6008);
    call(f_003A6130, 0x2A6024, frame.sp, i32(frame.sp + 0x2DEC), 4, 0x2A6F58);
    call(f_003A6130, 0x2A6038, i32(frame.sp + 0x2E04), v9, 4, 0x2A6F58);
    v280 = u8(0x415230);
    i8(frame.sp + 0xB50) = v280;
    call(f_003A5FD0, 0x2A6054, i32(frame.sp + 0x2E58), 0, 0x3F);
    i8(frame.sp + 0xB90) = v280;
    call(f_003A5FD0, 0x2A6068, i32(frame.sp + 0x2E7C), 0, 0x3F);
    i8(frame.sp + 0xBD0) = v280;
    call(f_003A5FD0, 0x2A607C, i32(frame.sp + 0x2E9C), 0, 0x3F);
    i32(frame.sp + 0xC20) = i32(frame.sp + 0x2E54);
    i32(frame.sp + 0xC24) = i32(frame.sp + 0x2E78);
    i32(frame.sp + 0xC28) = i32(frame.sp + 0x2E98);
    u64(frame.sp + 0xC10) = u64(frame.sp + 0xC20);
    i32(frame.sp + 0xC18) = i32(frame.sp + 0xC28);
    i32(frame.sp + 0x2DFC) = call(f_0012E7D0, 0x2A60BC, v84, 0x415238 /* "label_list" */);
    i32(frame.sp + 0x2E00) = call(f_0012E7D0, 0x2A60D0, v84, 0x415248 /* "ret_vals" */);
    if (i32(frame.sp + 0x2DEC) > 0) {
        v317 = i32(frame.sp + 0x2E00);
        for (;;) {
            v318 = k * 4;
            ++k;
            i32(v318 + v317) = -2;
            v323 = call(f_0012E7D0, 0x2A6108, 0x40, 0x415258 /* "label" */);
            v328 = i32(frame.sp + v318);
            v329 = v318 + i32(frame.sp + 0x2DFC);
            i32(v329) = v323;
            v330 = call(f_0012A508, 0x2A6120, v328);
            call(f_003A778C, 0x2A612C, i32(v329), v330 + 8);
            v317 = i32(frame.sp + 0x2E00);
            if (k >= i32(frame.sp + 0x2DEC)) break;
        }
    }
    v340 = v9;
    if (v9 > 0) {
        v341 = i32(frame.sp + 0x2EB8);
        v343 = (0 - v340) & 3;
        v344 = i32(frame.sp + 0x2E04);
        if (v343 != 0) {
            if (v343 < 3) {
                v348 = i32(v344);
                if (v343 < 2) {
                    v341 += 4;
                    v344 += 4;
                    --v340;
                    v349 = call(f_0012A508, 0x2A617C, v348);
                    i32(i32(frame.sp + 0x2EB8)) = i32(v349 + 4);
                    v348 = i32(v344);
                }
                --v340;
                v344 += 4;
                v354 = call(f_0012A508, 0x2A6198, v348);
                i32(v341) = i32(v354 + 4);
                v341 += 4;
            }
            v358 = i32(v344);
            --v340;
            v344 += 4;
            v359 = call(f_0012A508, 0x2A61B4, v358);
            i32(v341) = i32(v359 + 4);
            v341 += 4;
            if (v340 == 0) goto L2A6218;
        }
        for (;;) {
            v340 -= 4;
            v364 = call(f_0012A508, 0x2A61D4, i32(v344));
            i32(v341) = i32(v364 + 4);
            v369 = call(f_0012A508, 0x2A61E4, i32(v344 + 4));
            i32(v341 + 4) = i32(v369 + 4);
            v374 = call(f_0012A508, 0x2A61F4, i32(v344 + 8));
            i32(v341 + 8) = i32(v374 + 4);
            v378 = i32(v344 + 0xC);
            v344 += 0x10;
            v379 = call(f_0012A508, 0x2A6208, v378);
            i32(v341 + 0xC) = i32(v379 + 4);
            v341 += 0x10;
            if (v340 == 0) break;
        }
    }
L2A6218:
    v384 = i32(frame.sp + 0x2DE8);
    if (i32(frame.sp + 0x2DF4) != 0) {
        i32(frame.sp + 0x2DDC) = 0;
        i32(v384) = 0;
    }
    v388 = call(f_0012E870, 0x2A623C, 0x1C, 0x415260 /* "UIButtonList" */);
    v398 = call(f_00274E80, 0x2A625C, v388, i32(frame.sp + 0x2DFC), i32(frame.sp + 0x2E00), i32(frame.sp + 0x2DEC), 0x2A6FA0);
    v402 = i32(frame.sp + 0x2DDC);
    i32(0x3D74BC) = v398;
    call(f_002750A0, 0x2A6270, v398, v402);
    call(f_002B3AF8, 0x2A6288, i32(frame.sp + 0x2E80), i32(frame.sp + 0x2E84), v9, i32(frame.sp + 0x2EB8), 0);
    v417 = u8(0x415230);
    i8(frame.sp + 0x1680) = v417;
    call(f_003A5FD0, 0x2A62A4, i32(frame.sp + 0x2E2C), 0, 0xF);
    i8(frame.sp + 0x1690) = v417;
    call(f_003A5FD0, 0x2A62B8, i32(frame.sp + 0x2E38), 0, 0xF);
    i8(frame.sp + 0x16A0) = v417;
    call(f_003A5FD0, 0x2A62CC, i32(frame.sp + 0x2E44), 0, 0xF);
    i8(frame.sp + 0x16B0) = v417;
    call(f_003A5FD0, 0x2A62E0, i32(frame.sp + 0x2E50), 0, 0xF);
    v443 = i32(frame.sp + 0x2E60);
    v445 = i32(frame.sp + 0x2DDC);
    i32(frame.sp + 0x2B6C) = frame.sp;
    i32(v443 + 0x1468) = i32(frame.sp + 0x2E28);
    i32(v443 + 0x146C) = i32(frame.sp + 0x2E34);
    i32(v443 + 0x1470) = i32(frame.sp + 0x2E40);
    i32(v443 + 0x1474) = i32(frame.sp + 0x2E4C);
    i32(i32(frame.sp + 0x2EA8) + 0x28) = i32(frame.sp + 0x2E04);
    i32(frame.sp + 0x16D4) = 0x415560;
    i32(frame.sp + 0x2B64) = 0x415500;
    i32(frame.sp + 0x2B80) = v445;
    v455 = i32(frame.sp + 0x2E8C);
    v456 = i32(frame.sp + 0x2DEC);
    i32(frame.sp + 0x2B7C) = v9;
    i32(frame.sp + 0x2B74) = i32(frame.sp + 0x2E84);
    i32(frame.sp + 0x16D0) = 0;
    i32(frame.sp + 0x2B38) = frame.sp;
    i32(frame.sp + 0x2B40) = v455;
    i32(frame.sp + 0x2B3C) = v456;
    i32(frame.sp + 0x2B60) = 0;
    i32(frame.sp + 0x2B68) = v455;
    i32(frame.sp + 0x2B70) = v456;
    i32(frame.sp + 0x2B84) = 0;
    v458 = call(f_00119428, 0x2A6374, d);
    call(f_003A778C, 0x2A6384, 0x4A8140, v458);
    v467 = i32(frame.sp + 0x2EBC);
    i32(v467 + 4) = 8;
    i32(v467 + 0xC) = 0;
    i32(v467 + 0x10) = 0;
    i32(v467 + 8) = 0x2A6950;
    v477 = i32(frame.sp + 0x2E0C);
    i32(v477 + 0xC) = -1;
    i32(v477 + 0x10) = 0;
    i32(v477 + 4) = 0;
    i32(v477 + 8) = 0;
    v485 = i32(frame.sp + 0x2E14);
    i32(v485 + 0xC) = -1;
    i32(v485 + 0x10) = 0;
    i32(v485 + 4) = 0;
    i32(i32(frame.sp + 0x2E14) + 8) = 0;
    v498 = i32(frame.sp + 0x2E1C);
    i32(v498 + 0xC) = -2;
    i32(v498 + 0x10) = 0;
    i32(v498 + 4) = 0;
    i32(v498 + 8) = 0;
    i32(i32(frame.sp + 0x2E24) + 0x10) = 0;
    i32(i32(frame.sp + 0x2E24) + 0xC) = -2;
    i32(i32(frame.sp + 0x2E24) + 4) = 0;
    i32(i32(frame.sp + 0x2E24) + 8) = 0;
    v512 = i32(frame.sp + 0x2E3C);
    i32(v512 + 8) = 0x2A6FA8;
    i32(v512 + 0x10) = 0;
    v516 = i32(frame.sp + 0x2E3C);
    i32(v516 + 4) = 0;
    i32(v516 + 0xC) = 0;
    i32(frame.sp + 0x2BA4) = 0x415270 /* "exit" */;
    v522 = i32(frame.sp + 0x2E48);
    i32(frame.sp + 0x2BB8) = 0x415278 /* "back" */;
    i32(frame.sp + 0x2BCC) = 0x415280 /* "select" */;
    i32(frame.sp + 0x2BE0) = 0x415288 /* "approve" */;
    i32(frame.sp + 0x2BF4) = 0x415290 /* "paintkit" */;
    i32(frame.sp + 0x2C08) = 0x4152A0 /* "options" */;
    i32(v522 + 8) = 0x2A6FD0;
    i32(frame.sp + 0x2B90) = 0x414A30;
    i32(v522 + 4) = 0;
    i32(v522 + 0xC) = 0;
    i32(v522 + 0x10) = 0;
    v528 = i32(0x3D74BC);
    v529 = i32(frame.sp + 0x2E5C);
    v531 = i32(frame.sp + 0x2E6C);
    i32(v529 + 0x10) = 0;
    i32(v529 + 4) = 0xE;
    i32(i32(frame.sp + 0x2E5C) + 0xC) = 0;
    i32(i32(frame.sp + 0x2E68) + 0x10) = 0;
    i32(i32(frame.sp + 0x2E5C) + 8) = v528;
    v536 = i32(frame.sp + 0x2E68);
    i32(v536 + 4) = 5;
    i32(v536 + 0xC) = 0;
    v538 = i32(frame.sp + 0x2E70);
    i32(v538 + 0x10) = 0;
    i32(v538 + 0xC) = 0;
    i32(v538 + 4) = 2;
    i32(i32(frame.sp + 0x2E68) + 8) = i32(frame.sp + 0x2E80);
    i32(i32(frame.sp + 0x2E74) + 0x10) = 0;
    i32(i32(frame.sp + 0x2E70) + 8) = i32(frame.sp + 0x2E8C);
    v544 = i32(frame.sp + 0x2E74);
    i32(v544 + 4) = 3;
    i32(v544 + 0xC) = 0x40;
    i32(i32(frame.sp + 0x2E88) + 0x10) = 0;
    i32(v544 + 8) = i32(frame.sp + 0x2E54);
    v547 = i32(frame.sp + 0x2E88);
    i32(v547 + 4) = 3;
    i32(v547 + 0xC) = 0x40;
    v548 = i32(frame.sp + 0x2E90);
    i32(v548 + 0xC) = 0x40;
    v549 = i32(frame.sp + 0x2E78);
    i32(v548 + 4) = 3;
    i32(v548 + 0x10) = 0;
    i32(v547 + 8) = v549;
    i32(frame.sp + 0x2C1C) = 0x4152A8 /* "buttons" */;
    i32(frame.sp + 0x2C30) = 0x4152B0 /* "carmod" */;
    i32(frame.sp + 0x2C44) = 0x4152B8 /* "driver" */;
    i32(frame.sp + 0x2C58) = 0x4152C0 /* "before" */;
    i32(frame.sp + 0x2C6C) = 0x4152C8 /* "name" */;
    i32(frame.sp + 0x2C80) = 0x4152D0 /* "after" */;
    i32(v548 + 8) = i32(frame.sp + 0x2E98);
    v552 = i32(frame.sp + 0x2E94);
    i32(v552 + 4) = 3;
    i32(frame.sp + 0x2C94) = 0x4152D8 /* "player" */;
    i32(v552 + 0xC) = 0x12;
    i32(v552 + 0x10) = 0;
    i32(v552 + 8) = 0x4A8140;
    v554 = i32(frame.sp + 0x2EA0);
    i32(v554 + 0x10) = 0;
    v555 = i32(frame.sp + 0x2E28);
    i32(v554 + 4) = 3;
    i32(v554 + 0xC) = 0x10;
    i32(v554 + 8) = v555;
    v556 = i32(frame.sp + 0x2EA4);
    i32(v556 + 0x10) = 0;
    v557 = i32(frame.sp + 0x2E34);
    i32(v556 + 4) = 3;
    i32(v556 + 0xC) = 0x10;
    i32(v556 + 8) = v557;
    v558 = i32(frame.sp + 0x2EAC);
    i32(v558 + 0x10) = 0;
    v559 = i32(frame.sp + 0x2E40);
    i32(v558 + 4) = 3;
    i32(v558 + 0xC) = 0x10;
    i32(v558 + 8) = v559;
    v560 = i32(frame.sp + 0x2EB0);
    i32(v560 + 4) = 3;
    i32(v560 + 0x10) = 0;
    i32(v560 + 0xC) = 0x10;
    i32(v560 + 8) = i32(frame.sp + 0x2E4C);
    v566 = i32(frame.sp + 0x2EB4);
    i32(v566 + 4) = 5;
    i32(v566 + 0x10) = 0;
    i32(v566 + 0xC) = 0;
    i32(v566 + 8) = i32(frame.sp + 0x2E60);
    i32(frame.sp + 0x2CA8) = 0x415048 /* "mass" */;
    i32(frame.sp + 0x2CBC) = 0x4152E0 /* "power" */;
    i32(frame.sp + 0x2CD0) = 0x4152E8 /* "torque" */;
    v570 = i32(frame.sp + 0x2E08);
    i32(frame.sp + 0x2CE4) = 0x4152F0 /* "torque_bal" */;
    i32(v570 + 4) = 5;
    i32(v570 + 0x10) = 0;
    i32(frame.sp + 0x2CF8) = 0;
    v572 = i32(frame.sp + 0x2EA8);
    i32(frame.sp + 0x2D0C) = 0;
    i32(v570 + 0xC) = 0;
    i32(v570 + 8) = v572;
    v574 = i32(frame.sp + 0x2E10);
    i32(v574 + 4) = 6;
    i32(v574 + 0x10) = 0xD;
    i32(v574 + 0xC) = -2;
    i32(v574 + 8) = 0x2A6FA0;
    v576 = i32(frame.sp + 0x2E18);
    i32(v576 + 0x10) = 0x1B;
    i32(v576 + 4) = 6;
    i32(v576 + 0xC) = -1;
    i32(v576 + 8) = 0x2A6FA0;
    v579 = i32(frame.sp + 0x2E20);
    i32(v579 + 0xC) = 2;
    i32(v579 + 0x10) = 0;
    i32(v579 + 4) = 8;
    i32(v579 + 8) = 0x29FB78;
    v583 = i32(frame.sp + 0x2E30);
    i32(v583 + 4) = 8;
    i32(frame.sp + 0x2D5C) = 0x414A30;
    i32(v583 + 0xC) = 1;
    i32(v583 + 8) = 0x2A6FF0;
    i32(v583 + 0x10) = 0;
    i32(frame.sp + 0x2D20) = 0x414A30;
    i32(frame.sp + 0x2D34) = 0x414A30;
    i32(frame.sp + 0x2D48) = 0x414A30;
    v587 = u64(0x4A8128);
    v588 = i32(0x4A8130);
    u64(frame.sp + 0x2D70) = u64(0x4A8120);
    u64(frame.sp + 0x2D78) = v587;
    i32(frame.sp + 0x2D80) = v588;
    call(f_003A5FD0, 0x2A6770, v531, 0, 0x14);
    i32(frame.sp + 0x2DB0) = 0x415300 /* "drivers.lyt" */;
    i32(frame.sp + 0x2DB4) = i32(frame.sp + 0x2EBC);
    i32(frame.sp + 0x2DB8) = 0x2A6FF8;
    u64(frame.sp + 0x2D90) = u64(frame.sp + 0x2DB0);
    u64(frame.sp + 0x2D98) = u64(frame.sp + 0x2DB8);
    i32(frame.sp + 0x2DA0) = i32(frame.sp + 0x2DC0);
    v600 = i32(frame.sp + 0x2E64);
    for (;;) {
        v604 = call(f_00270C10, 0x2A67C8, v600, -999, -999, 3);
        if (v604 != 1) {
            v634 = call(f_0012A508, 0x2A6824, i32(i32(frame.sp + 0x2E04) + i32(frame.sp + 0x2DD8) * 4));
            i32(i32(frame.sp + 0x2DE8)) = i32(v634 + 4);
            v640 = i32(0x3D74BC);
            if (v640 != 0) call(f_00274F20, 0x2A6848, v640, 3);
            v646 = i32(frame.sp + 0x2DEC);
            i32(0x3D74BC) = 0;
            m = 0;
            if (v646 <= 0) {
                v648 = ~v604;
                v658 = i32(frame.sp + 0x2E00);
            } else {
                v648 = ~v604;
                v649 = i32(frame.sp + 0x2DFC);
                for (;;) {
                    v651 = m * 4 + v649;
                    v652 = i32(v651);
                    if (v652 == 0) {
                        i32(v651) = 0;
                    } else {
                        call(f_0012DC38, 0x2A6884, v652);
                        i32(v651) = 0;
                    }
                    ++m;
                    v649 = i32(frame.sp + 0x2DFC);
                    if (m >= i32(frame.sp + 0x2DEC)) {
                        v658 = i32(frame.sp + 0x2E00);
                        break;
                    }
                }
            }
            v659 = i32(frame.sp + 0x2DFC);
            if (v658 != 0) {
                call(f_0012DC38, 0x2A68BC, v658);
                v659 = i32(frame.sp + 0x2DFC);
            }
            if (v659 != 0) call(f_0012DC38, 0x2A68D0, v659);
            call(f_0013D2D0, 0x2A68D8, d);
            v673 = i32(frame.sp + 0x2DE8);
            if (i32(frame.sp + 0x2DF0) != 0) call(f_001377C0, 0x2A68F4, 0, frame.sp + 0xA50, i32(v673));
            call(f_002A76A0, 0x2A6904, i32(frame.sp + 0x2EA8), 2);
            call(f_002A7968, 0x2A6910, i32(frame.sp + 0x2E60), 2);
            call(f_002AE178, 0x2A691C, i32(frame.sp + 0x2E80), 2);
            return ret(v648 != 0);
        }
        call(f_002B6938, 0x2A67E0, d, -1);
        v615 = call(f_0012A2D8, 0x2A67E8, d);
        call(f_003A778C, 0x2A67F8, 0x4A8140, v615 + 8);
        call(f_002B39F0, 0x2A6804, i32(frame.sp + 0x2E80), 0);
        v600 = i32(frame.sp + 0x2E64);
    }
}
DECOMP_PORT(002A59E0, 0)

// CarMenuEveryFrame
static void decomp_002A6950(void) {
    Frame frame(0x10);
    if (i32(0x3D74C0) != 3) {
        call(f_00271420, 0x2A6990, 7);
        call(f_00271420, 0x2A6998, 8);
        return tail(frame, f_00271490, 6);
    }
    call(f_00271490, 0x2A6970, 8);
    call(f_00271490, 0x2A6978, 7);
    return tail(frame, f_00271420, 6);
}
DECOMP_PORT(002A6950, 0)

// PaintKitForPlayer
static void decomp_002A69A8(void) {
    Frame frame(0x160);
    int32_t v96;
    int32_t v120;
    int32_t v11 = 0;
    int32_t v12 = call(f_0013D4B0, 0x2A69D8);
    int32_t v17 = call(f_002DA480, 0x2A69E4, v12);
    int32_t v21 = call(f_0012A460, 0x2A69EC, v17);
    int32_t v26 = call(f_002DA7C8, 0x2A69F8, v12);
    call(f_0013D2C8, 0x2A6A0C, v26, i32(0x3D74B8), v21 + 8, i32(v21 + 0x38));
    int32_t v40 = i32(0x415388 /* "pSA" */);
    u64(frame.sp) = u64(0x415380 /* "PSA" */);
    i32(frame.sp + 8) = v40;
    int32_t v48 = i32(0x415398);
    u64(frame.sp + 0x10) = u64(0x415390);
    i32(frame.sp + 0x18) = v48;
    call(f_00274E80, 0x2A6A68, frame.sp + 0x20, frame.sp, frame.sp + 0x10, 3, 0);
    i32(frame.sp + 0x44) = 0xE;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x50) = 0;
    i32(frame.sp + 0x48) = frame.sp + 0x20;
    i32(frame.sp + 0x58) = 3;
    i32(frame.sp + 0x5C) = 0x4A8140;
    i32(frame.sp + 0x60) = 0x12;
    i32(frame.sp + 0x64) = 0;
    i32(frame.sp + 0x78) = 0x1B;
    i32(frame.sp + 0x6C) = 6;
    i32(frame.sp + 0x74) = -1;
    i32(frame.sp + 0x70) = 0;
    i32(frame.sp + 0x40) = 0x4152A8 /* "buttons" */;
    i32(frame.sp + 0x54) = 0x4152D8 /* "player" */;
    i32(frame.sp + 0x80) = 8;
    i32(frame.sp + 0x7C) = 0x414A30;
    i32(frame.sp + 0x84) = 0x29FB78;
    i32(frame.sp + 0x88) = 2;
    i32(frame.sp + 0x8C) = 0;
    i32(frame.sp + 0x68) = 0x414A30;
    uint64_t v80 = u64(0x4A8128);
    int32_t v81 = i32(0x4A8130);
    u64(frame.sp + 0x90) = u64(0x4A8120);
    u64(frame.sp + 0x98) = v80;
    i32(frame.sp + 0xA0) = v81;
    call(f_003A5FD0, 0x2A6B50, frame.sp + 0xD0, 0, 0x14);
    i32(frame.sp + 0xD4) = frame.sp + 0x40;
    i32(frame.sp + 0xD0) = 0x415300 /* "drivers.lyt" */;
    u64(frame.sp + 0xB0) = u64(frame.sp + 0xD0);
    u64(frame.sp + 0xB8) = u64(frame.sp + 0xD8);
    i32(frame.sp + 0xC0) = i32(frame.sp + 0xE0);
    int32_t v92 = frame.sp + 0xB0;
    for (;;) {
        v96 = call(f_00270C10, 0x2A6BA0, v92, -999, -999, 1);
        if (v96 != 0) {
            if (v96 != 1) {
                v11 = (uint32_t)1 >= (uint32_t)(v96 + 2) ? 1 : v11;
            } else {
                call(f_002A6C38, 0x2A6BCC);
            }
        } else {
            call(f_00331DF0, 0x2A6BB4, 0x4153A0 /* "mdriver: do_paintkit: Paintkit not available from here anymo" */);
        }
        v92 = frame.sp + 0xB0;
        if (v11 != 0) {
            call(f_0013D2D0, 0x2A6BEC, i32(0x3D74B8));
            if (v96 != -2) {
                call(f_00274F20, 0x2A6C10, frame.sp + 0x20, 2);
                v120 = 0;
            } else {
                call(f_00274F20, 0x2A6C00, frame.sp + 0x20, 2);
                v120 = 1;
            }
            return ret(v120);
        }
    }
}
DECOMP_PORT(002A69A8, 0)

// MenuDoDrivers
static void decomp_002A6C38(void) {
    Frame frame(0x640);
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t i = 0;
    int32_t j = 0;
    int32_t v14 = call(f_0013D4B0, 0x2A6C70);
    i32(frame.sp + 0x580) = v14;
    i32(frame.sp + 0x584) = call(f_002DA578, 0x2A6C7C, v14);
    int32_t v22 = call(f_002DA500, 0x2A6C88, i32(frame.sp + 0x580));
    int32_t v25 = i32(frame.sp + 0x584);
    call(f_002DA720, 0x2A6C9C, i32(frame.sp + 0x580));
    if (v22 - v25 + 1 <= 0) {
        i32(frame.sp + 0x58C) = frame.sp + 0x4B0;
        i32(frame.sp + 0x590) = frame.sp + 0x4F8;
        v37 = frame.sp + 0x190;
        i32(frame.sp + 0x598) = frame.sp + 0x50C;
        v38 = frame.sp + 0x320;
        i32(frame.sp + 0x588) = frame.sp + 0x560;
        v39 = frame.sp + 0x4D0;
        i32(frame.sp + 0x594) = frame.sp + 0x540;
        v40 = frame.sp + 0x4E4;
    } else {
        i32(frame.sp + 0x58C) = frame.sp + 0x4B0;
        i32(frame.sp + 0x590) = frame.sp + 0x4F8;
        v37 = frame.sp + 0x190;
        i32(frame.sp + 0x598) = frame.sp + 0x50C;
        v38 = frame.sp + 0x320;
        i32(frame.sp + 0x588) = frame.sp + 0x560;
        v39 = frame.sp + 0x4D0;
        i32(frame.sp + 0x594) = frame.sp + 0x540;
        v40 = frame.sp + 0x4E4;
        int32_t v41 = i32(frame.sp + 0x584);
        for (;;) {
            int32_t v42 = i * 4;
            int32_t v43 = v41 + i;
            i32(v37 + v42) = frame.sp + v42;
            int32_t v50 = j * 4;
            if (call(f_002DA5F0, 0x2A6CFC, v43) != 0) {
                ++j;
                call(f_003A7068, 0x2A6D1C, frame.sp + v50, 0x415018, v43);
                i32(v38 + v50) = v43;
            }
            ++i;
            v41 = i32(frame.sp + 0x584);
            if (i >= v22 - v25 + 1) break;
        }
    }
    call(f_002DA700, 0x2A6D78);
    call(f_00274E80, 0x2A6D90, i32(frame.sp + 0x58C), v37, v38, j, 0);
    i32(v39 + 0xC) = 0;
    i32(v39 + 4) = 0xE;
    i32(v39 + 0x10) = 0;
    int32_t v81 = i32(frame.sp + 0x58C);
    i32(v40 + 4) = 3;
    i32(v40 + 0xC) = 0x12;
    i32(v40 + 0x10) = 0;
    i32(v39 + 8) = v81;
    i32(v40 + 8) = 0x4A8140;
    int32_t v88 = i32(frame.sp + 0x590);
    i32(v88 + 4) = 6;
    i32(v88 + 0xC) = -1;
    i32(v88 + 0x10) = 0x1B;
    int32_t v95 = i32(frame.sp + 0x588);
    i32(v88 + 8) = 0;
    i32(frame.sp + 0x4E4) = 0x4152D8 /* "player" */;
    int32_t v97 = i32(frame.sp + 0x598);
    i32(frame.sp + 0x4D0) = 0x4152A8 /* "buttons" */;
    i32(v97 + 4) = 8;
    i32(frame.sp + 0x50C) = 0x414A30;
    i32(v97 + 8) = 0x29FB78;
    i32(v97 + 0xC) = 2;
    i32(v97 + 0x10) = 0;
    i32(frame.sp + 0x4F8) = 0x414A30;
    uint64_t v101 = u64(0x4A8128);
    int32_t v102 = i32(0x4A8130);
    u64(frame.sp + 0x520) = u64(0x4A8120);
    u64(frame.sp + 0x528) = v101;
    i32(frame.sp + 0x530) = v102;
    call(f_003A5FD0, 0x2A6E70, v95, 0, 0x14);
    i32(frame.sp + 0x564) = v39;
    i32(frame.sp + 0x560) = 0x415300 /* "drivers.lyt" */;
    u64(frame.sp + 0x540) = u64(frame.sp + 0x560);
    u64(frame.sp + 0x548) = u64(frame.sp + 0x568);
    i32(frame.sp + 0x550) = i32(frame.sp + 0x570);
    int32_t v116 = call(f_00270C10, 0x2A6EBC, i32(frame.sp + 0x594), -999, -999, 1);
    int32_t v119 = i32(frame.sp + 0x580);
    if (v116 != -1) call(f_002DA7B0, 0x2A6ECC, v119, v116);
    return ret(call(f_00274F20, 0x2A6ED8, i32(frame.sp + 0x58C), 2));
}
DECOMP_PORT(002A6C38, kDiffNoResult)

// MenuCarsStaticInit
static void decomp_002A6F08(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2A6F1C, 0x4A8138);
    i32(0x4A8124) = 0x7B;
    i32(0x4A8118) = 0x7F000000;
    i32(0x4A8120) = 0;
    i32(0x4A8130) = 0;
    i32(0x4A8128) = 0;
    i32(0x4A812C) = 0;
    return ret(0x4A8120);
}
DECOMP_PORT(002A6F08, 0)

// CarOrderByName
static void decomp_002A6F58(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = i32(b);
    int32_t v9 = call(f_0012A508, 0x2A6F74, i32(self));
    int32_t v14 = call(f_0012A508, 0x2A6F80, v6);
    return ret(call(f_003A72D8, 0x2A6F8C, v9 + 8, v14 + 8));
}
DECOMP_PORT(002A6F58, 0)

// CarMenuAlwaysOne
static void decomp_002A6FA0(void) {
    return ret(1);
}
DECOMP_PORT(002A6FA0, 0)

// SayNoPaintKit
static void decomp_002A6FA8(void) {
    Frame frame(0x10);
    call(f_00331DF0, 0x2A6FBC, 0x415320 /* "Paintkit isn't working right now" */);
    return ret(0);
}
DECOMP_PORT(002A6FA8, 0)

// CarMenuDoOptions
static void decomp_002A6FD0(void) {
    Frame frame(0x10);
    call(f_002A1CA8, 0x2A6FE0, 0);
    return ret(0);
}
DECOMP_PORT(002A6FD0, 0)

// CarMenuNothing
static void decomp_002A6FF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A6FF0, 0)

// CarMenuCheckChoice
static void decomp_002A6FF8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v5 = i32(0x4A8154);
    if (v5 == 0) {
        v10 = 0;
    } else {
        v10 = call_at(i32(i32(v5) + 0xC), 0x2A7020, v5, self);
    }
    return ret(v10);
}
DECOMP_PORT(002A6FF8, 0)

// MenuDoCarWithCheck
static void decomp_002A7038(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(0x4A8154) = c;
    int32_t v13 = call(f_0013D3C8, 0x2A7064, b);
    call(f_00335288, 0x2A706C, v13);
    int32_t v23 = call(f_002A89A0, 0x2A707C, 3, self, b);
    call(f_00335288, 0x2A7088, -1);
    i32(0x4A8154) = 0;
    return ret(v23);
}
DECOMP_PORT(002A7038, 0)

// CarMenuKeepIndex
static void decomp_002A70A8(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00271878, 0x2A70B8);
    i32(0x3D74D8) = v3;
    return ret(v3);
}
DECOMP_PORT(002A70A8, 0)

// CarMenuTryAccept
static void decomp_002A70D0(void) {
    Frame frame(0x10);
    int32_t v6 = 0;
    if (i32(i32(0x3D74D4) + 0x1C) == 0) {
        call(f_002A0B38, 0x2A70F4);
        v6 = 1;
    }
    return ret(v6);
}
DECOMP_PORT(002A70D0, 0)

// CarLockedPageUpdate
static void decomp_002A7108(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v11 = call(f_0012CD10, 0x2A7124, i32(self + 0x18) + 0x49) ^ 1;
    i32(self + 0x1C) = v11;
    if (v11 == 0) {
        call(f_00271420, 0x2A7154, 1);
        return tail(frame, f_00271570, 2);
    }
    call(f_00271490, 0x2A7138, 1);
    return tail(frame, f_00271500, 2);
}
DECOMP_PORT(002A7108, 0)

// CarLockedPageDestroy
static void decomp_002A7168(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x4153E0;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002A7168, 0)

// CarMenuFadeIn
static void decomp_002A7180(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2A7190);
    return ret(1);
}
DECOMP_PORT(002A7180, 0)

// DemoMarkUpdate
static void decomp_002A71A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = call(f_0012C898, 0x2A71BC, i32(self + 0x18) + 0x49);
    if (v8 == 0) {
        i32(self + 0x1C) = 0;
    } else {
        v8 = i32(v8 + 0x10) != 0;
        i32(self + 0x1C) = v8;
    }
    return ret(v8);
}
DECOMP_PORT(002A71A0, 0)

// MenuCarsChoiceDestroy
// DemoMarkDestroy
static void decomp_002A71E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002A71E0, 0)

// CarPricePageDraw
static void decomp_002A71E8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v13;
    Num r23;
    int32_t v30;
    int32_t v34;
    int32_t v35;
    int32_t v37;
    Num r38;
    int32_t v61;
    Num r63;
    int32_t v73;
    Num r74;
    int32_t v83;
    Num r84;
    Num r92;
    Num r97;
    int32_t v100;
    int32_t v106;
    Num r107;
    int32_t v111;
    int32_t v128;
    Num r130;
    int32_t v140;
    Num r141;
    int32_t v150;
    Num r151;
    Num r159;
    v12 = page::left(self);
    v13 = page::top(self);
    f32(frame.sp + 4) = 0.0f;
    f32(frame.sp) = 0.0f;
    call(f_002979A8, 0x2A7224, frame.sp, frame.sp + 4, v12, v13);
    r23 = to_float(call(f_0034A098, 0x2A722C, i32(self + 0x2C)));
    if (call(f_0012CD10, 0x2A7244, i32(self + 0x18) + 0x49) == 0) {
        v34 = 0;
        v100 = 0xA;
    } else {
        v30 = call(f_002A8A28, 0x2A7254, self);
        v34 = 0;
        if (v30 <= 0) {
            v100 = 0xA;
        } else {
            v35 = v30;
            v37 = (0 - v35) & 3;
            r38 = f32(frame.sp + 4);
            if (v37 == 0) {
L2A72F4:
                for (;;) {
                    v35 -= 4;
                    call(f_003492A8, 0x2A730C, i32(self + 0x2C), 1, Num(f32(frame.sp)), r38, Num(0.0f));
                    v73 = i32(self + 0x2C);
                    r74 = f32(frame.sp) + r23;
                    f32(frame.sp) = r74;
                    call(f_003492A8, 0x2A7330, v73, 1, r74, Num(f32(frame.sp + 4)), Num(0.0f));
                    v83 = i32(self + 0x2C);
                    r84 = f32(frame.sp) + r23;
                    f32(frame.sp) = r84;
                    call(f_003492A8, 0x2A7354, v83, 1, r84, Num(f32(frame.sp + 4)), Num(0.0f));
                    v61 = i32(self + 0x2C);
                    r92 = f32(frame.sp) + r23;
                    r38 = f32(frame.sp + 4);
                    r63 = r92;
                    f32(frame.sp) = r92;
                    break;
                }
            } else {
                if (v37 < 3) {
                    if (v37 < 2) {
                        --v35;
                        call(f_003492A8, 0x2A729C, i32(self + 0x2C), 1, Num(f32(frame.sp)), r38, Num(0.0f));
                        f32(frame.sp) = f32(frame.sp) + r23;
                        r38 = f32(frame.sp + 4);
                    }
                    --v35;
                    call(f_003492A8, 0x2A72C4, i32(self + 0x2C), 1, Num(f32(frame.sp)), r38, Num(0.0f));
                    f32(frame.sp) = f32(frame.sp) + r23;
                    r38 = f32(frame.sp + 4);
                }
                v61 = i32(self + 0x2C);
                --v35;
                r63 = f32(frame.sp);
            }
            call(f_003492A8, 0x2A737C, v61, 1, r63, r38, Num(0.0f));
            r97 = f32(frame.sp) + r23;
            f32(frame.sp) = r97;
            if (v35 != 0) {
                r38 = f32(frame.sp + 4);
                goto L2A72F4;
            }
            v34 = v30;
            v100 = 0xA;
            if (v34 >= 0xA) return ret_f(r97, v100);
        }
    }
    v106 = (v100 - v34) & 3;
    r107 = f32(frame.sp + 4);
    if (v106 == 0) {
L2A7434:
        for (;;) {
            v34 += 4;
            call(f_003492A8, 0x2A744C, i32(self + 0x2C), 0, Num(f32(frame.sp)), r107, Num(0.0f));
            v140 = i32(self + 0x2C);
            r141 = f32(frame.sp) + r23;
            f32(frame.sp) = r141;
            call(f_003492A8, 0x2A7470, v140, 0, r141, Num(f32(frame.sp + 4)), Num(0.0f));
            v150 = i32(self + 0x2C);
            r151 = f32(frame.sp) + r23;
            f32(frame.sp) = r151;
            call(f_003492A8, 0x2A7494, v150, 0, r151, Num(f32(frame.sp + 4)), Num(0.0f));
            v128 = i32(self + 0x2C);
            r159 = f32(frame.sp) + r23;
            r107 = f32(frame.sp + 4);
            r130 = r159;
            f32(frame.sp) = r159;
            break;
        }
    } else {
        if (v106 >= 2) {
            v111 = i32(self + 0x2C);
            if (v106 >= 3) {
                ++v34;
                call(f_003492A8, 0x2A73DC, v111, 0, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(0.0f));
                f32(frame.sp) = f32(frame.sp) + r23;
                r107 = f32(frame.sp + 4);
                v111 = i32(self + 0x2C);
            }
            ++v34;
            call(f_003492A8, 0x2A7404, v111, 0, Num(f32(frame.sp)), r107, Num(0.0f));
            f32(frame.sp) = f32(frame.sp) + r23;
            r107 = f32(frame.sp + 4);
        }
        v128 = i32(self + 0x2C);
        ++v34;
        r130 = f32(frame.sp);
    }
    call(f_003492A8, 0x2A74BC, v128, 0, r130, r107, Num(0.0f));
    v100 = v34 < 0xA;
    r97 = f32(frame.sp) + r23;
    f32(frame.sp) = r97;
    if (v100 != 0) {
        r107 = f32(frame.sp + 4);
        goto L2A7434;
    }
    return ret_f(r97, v100);
}
DECOMP_PORT(002A71E8, kDiffFloatRet)

// CarPricePageUpdate
static void decomp_002A74F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    if (call(f_0012CD10, 0x2A7510, i32(self + 0x18) + 0x49) == 0) return tail(frame, f_003A7068, self + 0x20, 0x4150B0);
    int32_t v17 = call(f_002A8A28, 0x2A752C, self);
    return tail(frame, f_003A7068, self + 0x20, 0x415018, v17);
}
DECOMP_PORT(002A74F0, 0)

// CarPricePageDestroy
static void decomp_002A7568(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x4154A0;
    call(f_00349288, 0x2A7594, i32(self + 0x2C));
    i32(self + 0x18) = 0;
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002A7568, 0)

// CarMenuPickOne
static void decomp_002A75B8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_002A89A0, 0x2A75D0, 1, self, 0));
}
DECOMP_PORT(002A75B8, 0)

// SinglePlayerCarSelectUpdate
static void decomp_002A75E0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_002A4FC8, 0x2A75F8, kKeep, self, b));
}
DECOMP_PORT_INSIDE(002A75E0, 0)

// CarTurnKeyDown
static void decomp_002A7608(void) {
    Frame frame(0x10);
    int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9;
    int32_t v15;
    int32_t v3 = self;
    int32_t v5 = b & 0xFFFF;
    if (v5 != 0x125) {
        if (v5 != 0x127) {
            v15 = 0;
            return ret(v15);
        }
        self = v3;
        v9 = i32(v3 + 0x34) + 1;
    } else {
        v9 = i32(v3 + 0x34) - 1;
    }
    i32(v3 + 0x34) = v9;
    call(f_002A8AB0, 0x2A764C, self);
    v15 = 1;
    return ret(v15);
}
DECOMP_PORT(002A7608, 0)

// CarPictureUpdate
static void decomp_002A7660(void) {
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x18);
    int32_t v5 = i32(i32(0x3D74BC) + 0xC);
    i32(v4) = v5;
    int32_t v6 = i32(self + 0x30);
    if (v6 == v5) return ret(v6);
    i32(self + 0x34) = 0;
    i32(self + 0x30) = i32(v4);
    return tail(f_002A8AB0, self);
}
DECOMP_PORT(002A7660, 0)

// MenuCarsChoiceDestroy2
// CarPictureDestroy
static void decomp_002A76A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002A76A0, 0)

// CarChoiceReadCars
static void decomp_002A76A8(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    int32_t i = 0;
    if (i32(self + 0x147C) > 0) {
        i32(frame.sp + 0x60) = self + 0x18;
        int32_t v21 = i32(self + 0x1478);
        for (;;) {
            int32_t v23 = i * 0x10;
            int32_t v24 = i * 4 + v21;
            ++i;
            int32_t v26 = call(f_0012A508, 0x2A7718, i32(v24));
            call(f_003A7068, 0x2A772C, frame.sp, 0x415028 /* "%s.car" */, v26 + 8);
            call(f_00132890, 0x2A7734, frame.sp);
            call(f_003A7068, 0x2A7748, frame.sp + 0x20, 0x415030 /* "%s/physics.val" */, frame.sp);
            int32_t v48 = call(f_00134DD0, 0x2A7750, frame.sp + 0x20);
            int32_t v58 = call_at(i32(i32(v48) + 8), 0x2A776C, v48, 0x415040 /* "Chassis" */);
            int32_t v68 = call_at(i32(i32(v58) + 0x1C), 0x2A7788, v58, 0x415048 /* "mass" */);
            int32_t v72 = i32(v48);
            i32(i32(frame.sp + 0x60) + v23) = v68;
            int32_t v79 = call_at(i32(v72 + 8), 0x2A77AC, v48, 0x415050 /* "EngineNormal" */);
            int32_t v89 = call_at(i32(i32(v79) + 0x1C), 0x2A77C8, v79, 0x415060 /* "power_max" */);
            int32_t v92 = i32(v79);
            i32(self + v23 + 0x1C) = v89;
            int32_t v99 = call_at(i32(v92 + 0x1C), 0x2A77E8, v79, 0x415070 /* "torque_max" */);
            int32_t v102 = i32(v48);
            i32(self + v23 + 0x20) = v99;
            int32_t v109 = call_at(i32(v102 + 8), 0x2A7808, v48, 0x415080 /* "Transmission" */);
            f32(self + v23 + 0x24) = call_f_at(i32(i32(v109) + 0x24), 0x2A7824, v109, 0x415090 /* "torque_balance" */);
            call(f_00134D60, 0x2A7834, v48);
            call(f_00132798, 0x2A783C, frame.sp);
            if (i >= i32(self + 0x147C)) break;
            v21 = i32(self + 0x1478);
        }
    }
    call(f_0028D640, 0x2A7860, self, 0, i32(self + 0x1480), 4);
    return ret(call_at(i32(i32(self + 0x14) + 0x18), 0x2A7878, self, 0, 0));
}
DECOMP_PORT(002A76A8, 0)

// CarChoiceShowNumbers
static void decomp_002A78A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_003A7068, 0x2A78E4, i32(self + 0x1468), 0x415018, i32(self + i32(i32(self + 0x1480)) * 0x10 + 0x18));
    call(f_003A7068, 0x2A7904, i32(self + 0x146C), 0x415018, i32(self + i32(i32(self + 0x1480)) * 0x10 + 0x1C));
    call(f_003A7068, 0x2A7924, i32(self + 0x1470), 0x415018, i32(self + i32(i32(self + 0x1480)) * 0x10 + 0x20));
    uint64_t v46 = call_wide(f_003A3CC8, 0x2A7944, Num(f32(self + i32(i32(self + 0x1480)) * 0x10 + 0x24)));
    return tail(frame, f_003A7068, i32(self + 0x1474), 0x415020 /* "%.2f" */, v46);
}
DECOMP_PORT(002A78A8, 0)

// MenuCarsChoiceDestroy3
// CarChoiceDestroyJump
static void decomp_002A7968(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002A7968, 0)

// CarPicturePageDraw
static void decomp_002A7970(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v39;
    call(f_002979A8, 0x2A799C, frame.sp, frame.sp + 4, page::left(self), page::top(self));
    int32_t v16 = i32(self + 0x2C);
    if (v16 == 0) {
        v39 = i32(self + 0x30);
    } else {
        call(f_002A8018, 0x2A79B4);
        v39 = i32(i32(v16 + 0x1C) * 0x6F4 + menu_state::cars() + (i32(v16 + 0x24) * 8 + i32(v16 + 0x20) * 0x58) + 0x14);
    }
    return ret(call(f_0029D728, 0x2A7A1C, menu_state::car_picture(), v39, to_int(f32(frame.sp)), to_int(f32(frame.sp + 4)), page::width(self), page::height(self)));
}
DECOMP_PORT(002A7970, 0)

// CarPicturePageDestroy
static void decomp_002A7A38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x4155C0;
    i32(self + 0x2C) = 0;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002A7A38, 0)

// CarPicturePageClose
static void decomp_002A7A50(void) {
    int32_t v1 = menu_state::car_picture_users();
    menu_state::car_picture_users() = v1 - 1;
    if (v1 != 1) return ret(v1 - 1);
    return tail(f_002A8C28);
}
DECOMP_PORT(002A7A50, 0)

// CarPicturePageOpen
static void decomp_002A7A78(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v5 = menu_state::car_picture_users();
    if (v5 == 0) {
        call(f_002A8C58, 0x2A7AA0, self + 0x18);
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
DECOMP_PORT(002A7A78, 0)

// CarPictureSetSpeed
static void decomp_002A7AE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x2C) = b;
    return;
}
DECOMP_PORT(002A7AE0, kDiffNoResult)

// CarChoiceInit
static void decomp_002A7AE8(void) {
    const int32_t self = arg(0);
    i32(self) = 0x4156A0;
    i32(self + 8) = 2;
    i32(self + 4) = 0x414FE8 /* "UNSET" */;
    return ret(self);
}
DECOMP_PORT(002A7AE8, kDiffNoResult)

// CarChoiceTakeFree
static void decomp_002A7E38(void) {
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
                        call(f_003A7C70, 0x2A7FA8, self + 0x28, v62 + i32(self + 0x1C) * 0x6F4, 0x20);
                        call(f_003A7C70, 0x2A7FB8, self + 0x49, i32(v46), 0x20);
                        call(f_003A7068, 0x2A7FD0, self + 0x6A, 0x414EA8 /* "Paint %d" */, i32(self + 0x24) + 1);
                        call(f_002A8EF0, 0x2A7FDC, self + 0x8C, self + 0x28);
                        call(f_002A8EF0, 0x2A7FE8, self + 0x98, self + 0x49);
                        const Shown widget(19, self), model(20, v46);  // src/arcade_mod_badges.cpp marks the paints of a mod car
                        return ret(call(f_002A8EF0, 0x2A7FF4, self + 0xA4, self + 0x6A));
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
    return tail(frame, f_00331DF0, 0x414EB8 /* "CarChooseWidget::take: can't find a free car/chassis combina" */, menu_state::cars() + v17 * 0x6F4, 0x3D0000, v23);
}
DECOMP_PORT(002A7E38, 0)

// CarChoiceNothing
static void decomp_002A8018(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8018, kDiffNoResult)

// CarChoiceReadPad
static void decomp_002A8020(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = call(f_002A8EF8, 0x2A8038, self + 0x8C);
    if (v7 == 0) {
        call(f_002A82A0, 0x2A805C, self);
    } else if (v7 == 1) call(f_002A8300, 0x2A806C, self);
    int32_t v21 = call(f_002A8EF8, 0x2A8074, self + 0x98);
    if (v21 == 0) {
        call(f_002A81D8, 0x2A8098, self);
    } else if (v21 == 1) call(f_002A8240, 0x2A80A8, self);
    int32_t v35 = call(f_002A8EF8, 0x2A80B0, self + 0xA4);
    if (v35 == 0) return tail(frame, f_002A80F8, self);
    if (v35 == 1) return tail(frame, f_002A8168, self);
    return ret(1);
}
DECOMP_PORT(002A8020, 0)

// CarChoicePreviousPaint
static void decomp_002A80F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2A810C, self);
    int32_t v27 = i32(i32(self + 0x1C) * 0x6F4 + menu_state::cars() + i32(self + 0x20) * 0x58 + 0x64);
    i32(self + 0x24) = modulo(i32(self + 0x24) + v27 - 1, v27);
    return tail(frame, f_002A7E38, self, 1);
}
DECOMP_PORT(002A80F8, 0)

// CarChoiceNextPaint
static void decomp_002A8168(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2A817C, self);
    i32(self + 0x24) = modulo(i32(self + 0x24) + 1, i32(i32(self + 0x1C) * 0x6F4 + menu_state::cars() + i32(self + 0x20) * 0x58 + 0x64));
    return tail(frame, f_002A7E38, self, 1);
}
DECOMP_PORT(002A8168, 0)

// CarChoicePreviousCar
static void decomp_002A81D8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2A81EC, self);
    int32_t v21 = i32(i32(self + 0x1C) * 0x6F4 + menu_state::cars() + 0x6F0);
    i32(self + 0x24) = 0;
    i32(self + 0x20) = modulo(i32(self + 0x20) + v21 - 1, v21);
    return tail(frame, f_002A7E38, self, -1);
}
DECOMP_PORT(002A81D8, kDiffNoResult)

// CarChoiceNextCar
static void decomp_002A8240(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2A8254, self);
    int32_t v22 = i32(i32(self + 0x1C) * 0x6F4 + menu_state::cars() + 0x6F0);
    i32(self + 0x24) = 0;
    i32(self + 0x20) = modulo(i32(self + 0x20) + 1, v22);
    return tail(frame, f_002A7E38, self, 1);
}
DECOMP_PORT(002A8240, kDiffNoResult)

// CarChoicePreviousClass
static void decomp_002A82A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2A82B4, self);
    int32_t v9 = i32(self + 0x1C);
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x1C) = v9 + 3 - ((-1 < v9 + 3 ? v9 + 3 : v9 + 6) >> 2) * 4;
    return tail(frame, f_002A7E38, self, 1);
}
DECOMP_PORT(002A82A0, kDiffNoResult)

// CarChoiceNextClass
static void decomp_002A8300(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A8F60, 0x2A8314, self);
    int32_t v9 = i32(self + 0x1C);
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x1C) = v9 + 1 - ((-1 < v9 + 1 ? v9 + 1 : v9 + 4) >> 2) * 4;
    return tail(frame, f_002A7E38, self, 1);
}
DECOMP_PORT(002A8300, kDiffNoResult)

// CarChoiceFindCar
static void decomp_002A8360(void) {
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
                        if (i32(v27 + v28) == b) goto L2A84C8;
                        ++v26;
                        v28 = v26 * 8;
                        if (v26 >= v25) break;
                    }
                }
                ++v17;
                v19 += 0x58;
                if (v17 >= v22) goto L2A8490;
                goto L2A8410;
            }
            v24 = i32(v19 + 0x54);
L2A8414:
            for (;;) {
                v26 = 0;
                if (v24 > 0) {
                    v35 = v19 + 4;
                    v36 = v26 * 8;
                    for (;;) {
                        if (i32(v35 + v36) == b) goto L2A84C8;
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
                        if (i32(v42 + v43) == b) goto L2A84C8;
                        ++v26;
                        v43 = v26 * 8;
                        if (v26 >= v41) break;
                    }
                }
                ++v17;
                v19 += 0xB0;
                if (v17 < v22) goto L2A8410;
                goto L2A8490;
            }
L2A84C8:
            call(f_002A8F60, 0x2A84D0, self);
            i32(self + 0x1C) = i;
            i32(self + 0x20) = v17;
            i32(self + 0x24) = v26;
            return ret(call(f_002A7E38, 0x2A84E8, self, 1));
L2A8410:
            v24 = i32(v19 + 0x54);
            goto L2A8414;
        }
L2A8490:
        ++i;
        v15 += 0x6F4;
        v4 += 0x6F4;
        v6 += 0x6F4;
        if (i >= 4) return tail(frame, f_002A8508, self);
    }
}
DECOMP_PORT(002A8360, 0)

// CarChoiceFindDefault
static void decomp_002A8508(void) {
    const int32_t self = arg(0);
    return tail(f_002A8360, self, i32(0x3D74E8));
}
DECOMP_PORT(002A8508, 0)

// CarChoicePageDestroy
static void decomp_002A8518(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = menu_state::car_page_count();
    i32(self + 0x14) = 0x415620;
    menu_state::car_page_count() = v3 - 1;
    if (v3 == 1) call(f_002A8F40, 0x2A8558);
    call(f_002A8F28, 0x2A8564, self + 0xA4, 2);
    call(f_002A8F28, 0x2A8570, self + 0x98, 2);
    call(f_002A8F28, 0x2A857C, self + 0x8C, 2);
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002A8518, 0)

// DriverChoiceNext
static void decomp_002A8598(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v26;
    int32_t v7 = 1;
    int32_t v8 = call(f_002E66F8, 0x2A85B4);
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
DECOMP_PORT(002A8598, 0)

// DriverChoicePrevious
static void decomp_002A8668(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v26;
    int32_t v7 = -1;
    int32_t v8 = call(f_002E66F8, 0x2A8684);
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
DECOMP_PORT(002A8668, 0)

// DriverChoiceGetFullText
static void decomp_002A8738(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_002E66D8, 0x2A8748, i32(self + 4)));
}
DECOMP_PORT(002A8738, 0)

// DriverChoiceGetText
static void decomp_002A8758(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v6 = call(f_002E66D8, 0x2A876C, i32(self + 4));
    if (call(f_003A7648, 0x2A8780, v6, 0x414A88 /* "The Widowmaker" */) != 0) {
        if (call(f_003A7648, 0x2A87A0, v6, 0x414AA0 /* "Wrong Way Willy" */) != 0) {
            if (call(f_003A7648, 0x2A87C0, v6, 0x414AC0 /* "Knucklehead" */) != 0) {
                v18 = call(f_003A7AB8, 0x2A87E4, v6, 0x414AD8 /* "The " */, 4) == 0 ? v6 + 4 : v6;
            } else {
                v18 = 0x414AD0 /* "K-Head" */;
            }
        } else {
            v18 = 0x414AB0 /* "W W Willy" */;
        }
    } else {
        v18 = 0x414A98 /* "W-Maker" */;
    }
    return ret(v18);
}
DECOMP_PORT(002A8758, 0)

// DriverChoiceDestroy
static void decomp_002A8800(void) {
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
                call(f_003A5ECC, 0x2A8874, v17 + 0x3D74F0, v17 + 0x3D74F4, (v20 - 1 - i) * 4);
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
DECOMP_PORT(002A8800, 0)

// ChoiceDestroy3
static void decomp_002A88B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410C48;
    if ((b & 1) == 0) return ret(0x410C48);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002A88B0, 0)

// MenuCarsUnusedZero1
static void decomp_002A88D8(void) {
    return ret(0);
}
DECOMP_PORT(002A88D8, 0)

// MenuCarsUnusedZero2
static void decomp_002A88E0(void) {
    return ret(0);
}
DECOMP_PORT(002A88E0, 0)

// MenuCarsUnusedZero3
static void decomp_002A88E8(void) {
    return ret(0);
}
DECOMP_PORT(002A88E8, 0)

// MenuCarsUnusedNothing1
static void decomp_002A88F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A88F0, 0)

// MenuCarsUnusedNothing2
static void decomp_002A88F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A88F8, 0)

// MenuCarsUnusedNothing3
static void decomp_002A8900(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8900, 0)

// MenuCarsUnusedNothing4
static void decomp_002A8908(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8908, 0)

// MenuCarsUnusedNothing5
static void decomp_002A8910(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8910, 0)

// MenuCarsUnusedNothing6
static void decomp_002A8918(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8918, 0)

// MenuCarsUnusedNothing7
static void decomp_002A8920(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8920, 0)

// MenuCarsUnusedNothing8
static void decomp_002A8928(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8928, 0)

// MenuCarsUnusedNothing9
static void decomp_002A8930(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8930, 0)

// MenuCarsUnusedNothing10
static void decomp_002A8938(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8938, 0)

// MenuCarsUnusedNothing11
static void decomp_002A8940(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8940, 0)

// MenuCarsUnusedNothing12
static void decomp_002A8948(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8948, 0)

// MenuCarsUnusedNothing13
static void decomp_002A8950(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8950, 0)

// MenuCarsUnusedRedraw1
static void decomp_002A8958(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002A8958, 0)

// MenuCarsUnusedNothing14
static void decomp_002A8960(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8960, 0)

// MenuCarsUnusedNothing15
static void decomp_002A8968(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8968, 0)

// MenuCarsUnusedNothing16
static void decomp_002A8970(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A8970, 0)

// PageDestroy5
static void decomp_002A8978(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002A8978, 0)

// MenuDoClassAndCar
static void decomp_002A89A0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v23;
    int32_t v17 = call(f_002C9930, 0x2A89CC, c);
    if (v17 != -1) {
        int32_t v20 = self;
        for (;;) {
            v23 = call(f_002A59E0, 0x2A89EC, v20, v17, b, c);
            if (v23 != 0) return ret(v23);
            v17 = call(f_002C9930, 0x2A89FC, c);
            if (v17 == -1) break;
            v20 = self;
        }
    }
    v23 = 0;
    return ret(v23);
}
DECOMP_PORT(002A89A0, 0)

// CarStatOf
static void decomp_002A8A28(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v19;
    int32_t v8 = call(f_0012C898, 0x2A8A44, i32(self + 0x18) + 0x49);
    if (v8 != 0) {
        int32_t v13 = i32(self + 0x1C);
        if (v13 == 1) {
            v19 = i32(v8 + 8);
            return ret(v19);
        }
        if (v13 >= 2) {
            if (v13 == 2) {
                v19 = i32(v8 + 0xC);
                return ret(v19);
            }
            v18 = i32(self + 0x1C);
        } else {
            if (v13 == 0) {
                v19 = i32(v8 + 4);
                return ret(v19);
            }
            v18 = i32(self + 0x1C);
        }
        call(f_00331DF0, 0x2A8A98, 0x4150B8 /* "CarStatSlider: unknown type flag %d" */, v18);
    }
    v19 = 0;
    return ret(v19);
}
DECOMP_PORT(002A8A28, 0)

// CarPictureLoadWanted
static void decomp_002A8AB0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v68;
    int32_t v39;
    int32_t v11;
    int32_t v22;
    for (;;) {
        v11 = i32(self + 0x18);
        if (i32(self + 0x34) >= 0) {
            int32_t j = 0;
            int32_t k = 0;
            int32_t v45 = 0;
            int32_t v49 = call(f_0012A508, 0x2A8B88, i32(i32(v11) * 4 + i32(self + 0x1C)));
            if (i32(self + 0x2C) > 0) {
                int32_t v54 = i32(self + 0x28);
                for (;;) {
                    int32_t v58 = call(f_0012A508, 0x2A8BB0, i32(k * 4 + v54));
                    if (call(f_003A72D8, 0x2A8BBC, v49 + 8, v58 + 8) != 0) {
                        v68 = i32(self + 0x2C);
                    } else {
                        if (j != i32(self + 0x34)) {
                            ++j;
                        } else {
                            v45 = 1;
                            i32(i32(self + 0x24)) = k;
                        }
                        v68 = i32(self + 0x2C);
                    }
                    ++k;
                    v22 = k < v68;
                    if (v22 == 0 || v45 != 0) {
                        if (v45 != 0) return ret(v22);
                        break;
                    }
                    v54 = i32(self + 0x28);
                }
            }
            i32(self + 0x34) = 0;
        } else {
            int32_t i = 0;
            int32_t v18 = call(f_0012A508, 0x2A8AF8, i32(i32(v11) * 4 + i32(self + 0x1C)));
            v22 = i32(self + 0x2C);
            if (v22 <= 0) break;
            int32_t v24 = i32(self + 0x28);
            for (;;) {
                int32_t v28 = call(f_0012A508, 0x2A8B20, i32(i * 4 + v24));
                if (call(f_003A72D8, 0x2A8B2C, v18 + 8, v28 + 8) != 0) {
                    v39 = i32(self + 0x2C);
                } else {
                    i32(i32(self + 0x24)) = i;
                    i32(self + 0x34) = i32(self + 0x34) + 1;
                    v39 = i32(self + 0x2C);
                }
                ++i;
                v22 = i < v39;
                if (v22 == 0) return ret(v22);
                v24 = i32(self + 0x28);
            }
        }
    }
    return ret(v22);
}
DECOMP_PORT(002A8AB0, 0)

// CarPictureTextureFree
static void decomp_002A8C28(void) {
    Frame frame(0x10);
    int32_t v0 = 0x3D0000;
    int32_t v3 = menu_state::car_picture();
    if (v3 != 0) v0 = call_at(i32(i32(v3 + 0x14) + 8), 0x2A8C4C, v3, 3);
    return ret(v0);
}
DECOMP_PORT(002A8C28, 0)

// CarPictureTextureMake
static void decomp_002A8C58(void) {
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
    v13 = call(f_0012A550, 0x2A8C88);
    v20 = call(f_0012E870, 0x2A8C9C, 0x18, 0x414FF0 /* "DynoTex" */);
    menu_state::car_picture() = call(f_0029DB98, 0x2A8CAC, v20, v13, 0);
    call(f_003A7068, 0x2A8CC4, frame.sp, 0x414FF8 /* "%snull.tex" */, self);
    v38 = call(f_0029DB50, 0x2A8CD0, menu_state::car_picture(), frame.sp);
    if (v13 > 0) {
        v42 = v13 & 3;
        if (v13 > 0) {
            if (v42 == 0) goto L2A8DC8;
            if (v42 >= 2) {
                if (v42 >= 3) {
                    v47 = call(f_0012A608, 0x2A8D00, 0);
                    v51 = call(f_00128AF0, 0x2A8D08, i32(v47 + 4));
                    v55 = i32(v51 + 4);
                    if (v55 >= 0) {
                        call(f_003A7068, 0x2A8D24, frame.sp, 0x415008 /* "%s%d.tex" */, self, v55);
                        call(f_0029DA78, 0x2A8D34, menu_state::car_picture(), i32(v51 + 4), frame.sp);
                    }
                    v10 = 1;
                }
                v69 = call(f_0012A608, 0x2A8D40, v10);
                v73 = call(f_00128AF0, 0x2A8D48, i32(v69 + 4));
                v77 = i32(v73 + 4);
                if (v77 >= 0) {
                    call(f_003A7068, 0x2A8D64, frame.sp, 0x415008 /* "%s%d.tex" */, self, v77);
                    call(f_0029DA78, 0x2A8D74, menu_state::car_picture(), i32(v73 + 4), frame.sp);
                }
                ++v10;
            }
        }
        v91 = call(f_0012A608, 0x2A8D80, v10);
        v95 = call(f_00128AF0, 0x2A8D88, i32(v91 + 4));
        v99 = i32(v95 + 4);
        if (v99 >= 0) {
            call(f_003A7068, 0x2A8DA4, frame.sp, 0x415008 /* "%s%d.tex" */, self, v99);
            call(f_0029DA78, 0x2A8DB4, menu_state::car_picture(), i32(v95 + 4), frame.sp);
        }
        ++v10;
        v38 = v10 < v13;
        if (v38 == 0) return ret(v38);
L2A8DC8:
        for (;;) {
            v114 = call(f_0012A608, 0x2A8DD0, v10);
            v118 = call(f_00128AF0, 0x2A8DD8, i32(v114 + 4));
            v122 = i32(v118 + 4);
            if (v122 >= 0) {
                call(f_003A7068, 0x2A8DF4, frame.sp, 0x415008 /* "%s%d.tex" */, self, v122);
                call(f_0029DA78, 0x2A8E04, menu_state::car_picture(), i32(v118 + 4), frame.sp);
            }
            v136 = call(f_0012A608, 0x2A8E0C, v10 + 1);
            v140 = call(f_00128AF0, 0x2A8E14, i32(v136 + 4));
            v144 = i32(v140 + 4);
            if (v144 >= 0) {
                call(f_003A7068, 0x2A8E30, frame.sp, 0x415008 /* "%s%d.tex" */, self, v144);
                call(f_0029DA78, 0x2A8E40, menu_state::car_picture(), i32(v140 + 4), frame.sp);
            }
            v158 = call(f_0012A608, 0x2A8E48, v10 + 2);
            v162 = call(f_00128AF0, 0x2A8E50, i32(v158 + 4));
            v166 = i32(v162 + 4);
            if (v166 >= 0) {
                call(f_003A7068, 0x2A8E6C, frame.sp, 0x415008 /* "%s%d.tex" */, self, v166);
                call(f_0029DA78, 0x2A8E7C, menu_state::car_picture(), i32(v162 + 4), frame.sp);
            }
            v180 = call(f_0012A608, 0x2A8E84, v10 + 3);
            v184 = call(f_00128AF0, 0x2A8E8C, i32(v180 + 4));
            v188 = i32(v184 + 4);
            if (v188 >= 0) {
                call(f_003A7068, 0x2A8EA8, frame.sp, 0x415008 /* "%s%d.tex" */, self, v188);
                call(f_0029DA78, 0x2A8EB8, menu_state::car_picture(), i32(v184 + 4), frame.sp);
            }
            v10 += 4;
            v38 = v10 < v13;
            if (v38 == 0) break;
        }
    }
    return ret(v38);
}
DECOMP_PORT(002A8C58, kDiffNoResult)

// CarChooseSetLabel
static void decomp_002A8EF0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 4) = b;
    return;
}
DECOMP_PORT_INSIDE(002A8EF0, 0)

// ButtonTakePress
static void decomp_002A8EF8(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 8);
    i32(self + 8) = 2;
    return ret(v2);
}
DECOMP_PORT(002A8EF8, 0)

// CarChoiceNext
static void decomp_002A8F08(void) {
    const int32_t self = arg(0);
    i32(self + 8) = 1;
    return ret(1);
}
DECOMP_PORT(002A8F08, 0)

// CarChoicePrevious
static void decomp_002A8F18(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 8) = 0;
    return;
}
DECOMP_PORT(002A8F18, 0)

// CarChoiceGetText
static void decomp_002A8F20(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(002A8F20, 0)

// CarChoiceDestroy
static void decomp_002A8F28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4156A0;
    return tail(f_00279648, self, b);
}
DECOMP_PORT(002A8F28, 0)

// CarChoiceListFree
static void decomp_002A8F40(void) {
    int32_t v1 = menu_state::cars();
    if (v1 == 0) return ret(0x3D0000);
    return tail(f_0012DC38, v1);
}
DECOMP_PORT(002A8F40, kDiffNoResult)

// CarChoiceGiveBack
static void decomp_002A8F60(void) {
    const int32_t self = arg(0);
    int32_t v13 = i32(self + 0x24);
    int32_t v19 = menu_state::cars() + i32(self + 0x1C) * 0x6F4 + i32(self + 0x20) * 0x58 + v13 * 8 + 0x14;
    if (i32(v19 + 4) != 0) i32(v19 + 4) = 0;
    return ret(v13 * 8 + 4);
}
DECOMP_PORT(002A8F60, kDiffNoResult)
