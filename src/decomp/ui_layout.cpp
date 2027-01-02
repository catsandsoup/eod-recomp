// Menus: one run of a menu, its layout file, its groups of widgets.
// A .lyt file lists widgets: class (Title, StaticText, IButton ...), name, place, size, colours, text and what they send when pressed. A menu gives
// a table of functions; a run ends when one returns a number.
// Files: back.lyt.
// Memory it takes, bytes: "Title" 880, "TitleBar" 600, "StyleImage" 12, "MenuBtn" 636, "IButton" 628, "StaticText" 880, "Multi" 716, "Numeric" 700,
// "IntNumeric" 700, "IntArrowBtn" 620, "IntSlider" 620, "SpinCtl" 708, "SpinSldr" 612, "SpinArrow" 612 and 44 more.
// State: 0x3D7408, 0x4A1838, 0x3D73FC, 0x3DC978, 0x3DC97C, 0x3D73F8, 0x4A1848, 0x3D7384, 0x3D7388, 0x3D7390.
// Called by: menu_race, career_results, career_pages, car_viewer, bets, menu_main, dealer, town_places, paint_shop.
// Native code around it: decomp_hud_audio_cam.cpp, netplay_session.cpp, session_start.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#include "layout/view.h"
#ifndef DECOMP_PARITY_TEST
#include "../career_trace.h"
#endif

extern "C" {
void f_0012E870(void), f_0012EA98(void), f_00132548(void), f_00132638(void), f_001326F8(void), f_001347D0(void), f_001D2DC8(void);
void f_002393D0(void), f_002395E8(void), f_00239660(void), f_0023C0C0(void), f_0026ABE8(void), f_0026AE30(void), f_0026AE88(void);
void f_0026AF90(void), f_0026D3D8(void), f_0026D568(void), f_0026D5E8(void), f_00270430(void), f_00270F10(void), f_00271028(void);
void f_00274668(void), f_00274C80(void), f_00274CF8(void), f_002789B8(void), f_00278A98(void), f_00278CA8(void), f_00278D60(void);
void f_00278E68(void), f_00278ED8(void), f_00278F08(void), f_00278F38(void), f_00278F68(void), f_00278F98(void), f_0027A288(void);
void f_0027B8E0(void), f_0027B8F8(void), f_0027B9B8(void), f_0027B9C0(void), f_0027B9C8(void), f_0027B9D0(void), f_0027B9D8(void);
void f_0027B9E0(void), f_0027B9E8(void), f_0027B9F0(void), f_0027C980(void), f_0027D140(void), f_0027D590(void), f_0027E328(void);
void f_0027E4E0(void), f_0027EE08(void), f_0027F2D0(void), f_0027F920(void), f_0027F930(void), f_0027F968(void), f_0027FB58(void);
void f_0027FB88(void), f_0027FBA0(void), f_00280210(void), f_00280CE8(void), f_00282650(void), f_00282CD0(void), f_00284098(void);
void f_00284F98(void), f_00286B58(void), f_00287390(void), f_00287930(void), f_00287E68(void), f_00288928(void), f_00289730(void);
void f_00289D40(void), f_0028A460(void), f_0028BB78(void), f_0028BD08(void), f_0028C000(void), f_0028C510(void), f_0028C688(void);
void f_0028C810(void), f_0028CC48(void), f_0028CF50(void), f_0028D298(void), f_0028D2E8(void), f_0028DA20(void), f_0028DC60(void);
void f_0028E018(void), f_0028E1C0(void), f_0028E6C8(void), f_0028E920(void), f_0028EC18(void), f_0028EF50(void), f_0028F0D0(void);
void f_0028F2D0(void), f_0028F5E8(void), f_0028F848(void), f_0028FB50(void), f_0028FFE8(void), f_00290100(void), f_00290260(void);
void f_00290408(void), f_002909E0(void), f_00290B78(void), f_00290CD0(void), f_00290D88(void), f_00290E58(void), f_0032EF80(void);
void f_0032F118(void), f_00330268(void), f_00330390(void), f_003305A8(void), f_00330790(void), f_00331BE0(void), f_00331DF0(void);
void f_00331E48(void), f_00335298(void), f_0033C150(void), f_00349078(void), f_00349288(void), f_0034A080(void), f_0034A098(void);
void f_003A5E1C(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void), f_003A7648(void), f_003A7E80(void);
}

using namespace decomp_lang;

// UiRunItems
static void decomp_0026D148(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = d;
    i32(frame.sp + 0x10) = e;
    i32(frame.sp + 0x14) = f;
    call(f_00331BE0, 0x26D178);
    call(f_0033C150, 0x26D180);
    i32(frame.sp + 0x18) = i32(0x4A1838);
    i32(frame.sp + 0x1C) = i32(frame.sp + 0xC);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x10);
    if (i32(frame.sp + 0x1C) == -999) {
        int32_t v26 = view::screen_width() - i32(frame.sp + 4);
        i32(frame.sp + 0x1C) = (v26 + (int32_t)((uint32_t)(v26 >> 0x1F) >> 0x1F)) >> 1;
    }
    if (i32(frame.sp + 0x20) == -999) {
        int32_t v36 = view::screen_height() - i32(frame.sp + 8);
        i32(frame.sp + 0x20) = (v36 + (int32_t)((uint32_t)(v36 >> 0x1F) >> 0x1F)) >> 1;
    }
    i32(frame.sp + 0x24) = call(f_0027F968, 0x26D228, i32(i32(frame.sp) + 4), i32(frame.sp + 0x1C), i32(frame.sp + 0x20), i32(frame.sp + 4), i32(frame.sp + 8), i32(frame.sp + 0x14));
    i32(frame.sp + 0x28) = 4;
    i32(frame.sp + 0x2C) = 0x22;
    i32(frame.sp + 0x30) = 1;
    if (call(f_00278E68, 0x26D250, i32(frame.sp + 0x24)) != 0) {
        ui_state::layout_value() = 0;
        if (i32(i32(frame.sp)) != 0 && i8(i32(i32(frame.sp))) != 0) {
            int32_t v67 = call(f_0012E870, 0x26D298, 0x370, 0x40FF98 /* "Title" */);
            int32_t v79 = call(f_0028FFE8, 0x26D2C4, v67, 5, 2, i32(i32(frame.sp)), 8, 0, 0);
            call(f_0027B9F0, 0x26D2D8, i32(frame.sp + 0x24), v79, -1);
        }
        int32_t v91 = call(f_0012E870, 0x26D2EC, 0x258, 0x40FFA0 /* "TitleBar" */);
        int32_t v102 = call(f_0027FBA0, 0x26D314, v91, 4, 1, i32(frame.sp + 4) - 8, 0x22);
        call(f_0027B9F0, 0x26D328, i32(frame.sp + 0x24), v102, -1);
        ui_state::layout_value() = -1;
    }
    call(f_0026AF90, 0x26D348, i32(frame.sp + 0x24), i32(i32(frame.sp) + 0xC));
    call(f_0027E328, 0x26D35C, i32(frame.sp + 0x24), i32(i32(frame.sp) + 8));
    i32(0x4A1838) = i32(i32(frame.sp) + 0x10);
    call(f_00278F98, 0x26D380, i32(frame.sp + 0x24), 0x26AA70);
    i32(frame.sp + 0x34) = call(f_002789B8, 0x26D38C, i32(frame.sp + 0x24));
    call(f_0027B8F8, 0x26D39C, i32(frame.sp + 0x24));
    i32(0x4A1838) = i32(frame.sp + 0x18);
    i32(0x4A1848) = 0;
    return ret(i32(frame.sp + 0x34));
}
DECOMP_PORT(0026D148, 0)

// LayoutFindValue
static void decomp_0026D3D8(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v25;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    if (i8(i32(frame.sp + 4)) == 0x23) i32(frame.sp + 4) = i32(frame.sp + 4) + 1;
    call(f_003A7068, 0x26D430, frame.sp + 0x10, 0x40FFB0 /* "#%s" */, i32(frame.sp + 4));
    i32(frame.sp + 0x110) = i32(frame.sp);
    for (;;) {
        if (i32(i32(frame.sp + 0x110) + 4) == 0x7B) {
            v25 = 0;
            break;
        }
        if (i32(i32(frame.sp + 0x110) + 4) == i32(frame.sp + 8) && i32(i32(frame.sp + 0x110)) != 0 && (call(f_003A72D8, 0x26D48C, i32(i32(frame.sp + 0x110)), i32(frame.sp + 4)) == 0 || call(f_003A72D8, 0x26D4AC, i32(i32(frame.sp + 0x110)), frame.sp + 0x10) == 0)) {
            v25 = i32(frame.sp + 0x110);
            break;
        }
        i32(frame.sp + 0x110) = i32(frame.sp + 0x110) + 0x14;
    }
    return ret(v25);
}
DECOMP_PORT(0026D3D8, 0)

// LayoutDefaultValues
static void decomp_0026D508(void) {
    return ret(0x4A191C);
}
DECOMP_PORT(0026D508, 0)

// LayoutNothing
static void decomp_0026D538(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    return ret(0);
}
DECOMP_PORT(0026D538, 0)

// LayoutRunFree
static void decomp_0026D568(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    if (i32(i32(frame.sp) + 0x10) != 0) {
        call(f_00271028, 0x26D59C, i32(i32(frame.sp) + 0x10));
        i32(i32(frame.sp) + 0x10) = 0;
    }
    int32_t v14 = i32(frame.sp);
    if (i32(v14) != 0) {
        call(f_00271028, 0x26D5C4, i32(i32(frame.sp) + 0xC));
        v14 = i32(frame.sp);
        i32(v14 + 0xC) = 0;
    }
    return ret(v14);
}
DECOMP_PORT(0026D568, kDiffNoResult)

// WindowAddLayoutWidget
static void decomp_0026D5E8(void) {
    Frame frame(0x150);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1024;
    int32_t v1026;
    int32_t v1029;
    int32_t v2053;
    int32_t v2058;
    int32_t v1036;
    int32_t v2061;
    int32_t v2065;
    int32_t v24;
    int32_t v1049;
    int32_t v2074;
    int32_t v1053;
    int32_t v1055;
    int32_t v36;
    int32_t v2087;
    int32_t v1064;
    int32_t v42;
    int32_t v2093;
    int32_t v2094;
    int32_t v1073;
    int32_t v2098;
    int32_t v2102;
    int32_t v1086;
    int32_t v2111;
    int32_t v1092;
    int32_t v1093;
    int32_t v71;
    int32_t v1097;
    int32_t v78;
    int32_t v82;
    int32_t v1106;
    int32_t v86;
    int32_t v1115;
    int32_t v2139;
    int32_t v2152;
    int32_t v1136;
    int32_t v1142;
    int32_t v1145;
    int32_t v122;
    int32_t v1147;
    int32_t v1149;
    int32_t v127;
    int32_t v128;
    int32_t v129;
    int32_t v130;
    int32_t v131;
    int32_t v1153;
    int32_t v134;
    int32_t v1159;
    int32_t v142;
    int32_t v1172;
    int32_t v1176;
    int32_t v1177;
    int32_t v2199;
    int32_t v2203;
    int32_t v2205;
    int32_t v1185;
    int32_t v2209;
    int32_t v1194;
    int32_t v2220;
    int32_t v176;
    int32_t v183;
    int32_t v1207;
    int32_t v1211;
    int32_t v188;
    int32_t v2237;
    int32_t v1214;
    int32_t v1215;
    int32_t v201;
    int32_t v1225;
    int32_t v207;
    int32_t v2257;
    int32_t v1234;
    int32_t v220;
    int32_t v2270;
    int32_t v226;
    int32_t v2276;
    int32_t v2277;
    int32_t v2281;
    int32_t v2285;
    int32_t v239;
    int32_t v245;
    int32_t v2296;
    int32_t v1279;
    int32_t v1285;
    int32_t v1287;
    int32_t v1289;
    int32_t v266;
    int32_t v1291;
    int32_t v2317;
    int32_t v1294;
    int32_t v273;
    int32_t v2322;
    int32_t v2323;
    int32_t v278;
    int32_t v2326;
    int32_t v1304;
    int32_t v2338;
    int32_t v1317;
    int32_t v1321;
    int32_t v299;
    int32_t v1323;
    int32_t v306;
    int32_t v1331;
    int32_t v1332;
    int32_t v310;
    int32_t v1335;
    int32_t v2359;
    int32_t v2364;
    int32_t v2365;
    int32_t v2368;
    int32_t v1347;
    int32_t v2380;
    int32_t v1360;
    int32_t v339;
    int32_t v342;
    int32_t v1366;
    int32_t v1367;
    int32_t v346;
    int32_t v1371;
    int32_t v350;
    int32_t v1379;
    int32_t v1380;
    int32_t v359;
    int32_t v1383;
    int32_t v2410;
    int32_t v2415;
    int32_t v2416;
    int32_t v1395;
    int32_t v372;
    int32_t v2417;
    int32_t v2418;
    int32_t v2421;
    int32_t v378;
    int32_t v2428;
    int32_t v1410;
    int32_t v400;
    int32_t v2450;
    int32_t v408;
    int32_t v1438;
    int32_t v1442;
    int32_t v2468;
    int32_t v421;
    int32_t v428;
    int32_t v1454;
    int32_t v1458;
    int32_t v1459;
    int32_t v1464;
    int32_t v2489;
    int32_t v2493;
    int32_t v2494;
    int32_t v449;
    int32_t v1473;
    int32_t v2498;
    int32_t v2501;
    int32_t v456;
    int32_t v2504;
    int32_t v1483;
    int32_t v461;
    int32_t v2511;
    int32_t v1496;
    int32_t v490;
    int32_t v2542;
    int32_t v495;
    int32_t v496;
    int32_t v1520;
    int32_t v499;
    int32_t v2548;
    int32_t v503;
    int32_t v2551;
    int32_t v508;
    int32_t v2560;
    int32_t v1541;
    int32_t v2565;
    int32_t v1545;
    int32_t v1546;
    int32_t v1556;
    int32_t v537;
    int32_t v2585;
    int32_t v542;
    int32_t v543;
    int32_t v1566;
    int32_t v546;
    int32_t v550;
    int32_t v1576;
    int32_t v2600;
    int32_t v555;
    int32_t v2613;
    int32_t v1597;
    int32_t v576;
    int32_t v1601;
    int32_t v1602;
    int32_t v583;
    int32_t v2631;
    int32_t v588;
    int32_t v1615;
    int32_t v601;
    int32_t v1625;
    int32_t v617;
    int32_t v1646;
    int32_t v1650;
    int32_t v1651;
    int32_t v1661;
    int32_t v638;
    int32_t v645;
    int32_t v1671;
    int32_t v649;
    int32_t v653;
    int32_t v1681;
    int32_t v1702;
    int32_t v1707;
    int32_t v1708;
    int32_t v1709;
    int32_t v687;
    int32_t v1713;
    int32_t v693;
    int32_t v1720;
    int32_t v717;
    int32_t v1741;
    int32_t v1746;
    int32_t v1747;
    int32_t v1750;
    int32_t v1754;
    int32_t v1760;
    int32_t v738;
    int32_t v755;
    int32_t v1789;
    int32_t v769;
    int32_t v782;
    int32_t v1807;
    int32_t v788;
    int32_t v798;
    int32_t v819;
    int32_t v823;
    int32_t v824;
    int32_t v837;
    int32_t v1863;
    int32_t v847;
    int32_t v1877;
    int32_t v1890;
    int32_t v869;
    int32_t v1905;
    int32_t v887;
    int32_t v1925;
    int32_t v1928;
    int32_t v905;
    int32_t v1951;
    int32_t v930;
    int32_t v1964;
    int32_t v967;
    int32_t v1992;
    int32_t v972;
    int32_t v973;
    int32_t v974;
    int32_t v975;
    int32_t v978;
    int32_t v982;
    int32_t v2009;
    int32_t v986;
    int32_t v993;
    int32_t v2022;
    int32_t v1014;
    int32_t v2040;
    int32_t v1020;
    int32_t v1022;
    i32(frame.sp + 0x20) = self;
    i32(frame.sp + 0x24) = b;
    i32(frame.sp + 0x28) = c;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x34) = 0;
    ui_state::layout_value() = i32(i32(frame.sp + 0x24) + 0x8C);
    i32(frame.sp + 0x38) = 0x15;
    i32(frame.sp + 0x3C) = 2;
    i32(frame.sp + 0x40) = 1;
    i32(frame.sp + 0x44) = 0x10;
    v24 = i32(i32(frame.sp + 0x24));
    if ((uint32_t)(v24 - 2) < (uint32_t)0x32) {
        if (v24 == 2) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26DC14, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0);
            if (i8(i32(frame.sp + 0x24) + 0x40) != 0x23) {
                v2542 = 0;
            } else {
                v2542 = call(f_0026D3D8, 0x26DC48, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x41, 3);
            }
            i32(frame.sp + 0x30) = v2542;
            if (i32(frame.sp + 0x2C) == 0) {
                v2548 = 0;
            } else {
                v2548 = i32(i32(frame.sp + 0x2C) + 0xC);
            }
            i32(frame.sp + 0x48) = v2548;
            if (i32(frame.sp + 0x30) == 0) {
                v2551 = call(f_001347D0, 0x26DCB0, i32(frame.sp + 0x24) + 0x40);
            } else {
                v2551 = i32(i32(frame.sp + 0x30) + 8);
            }
            i32(frame.sp + 0x4C) = v2551;
            if (i32(frame.sp + 0x2C) == 0) {
                v2560 = 0x26D538;
            } else {
                v2560 = i32(i32(frame.sp + 0x2C) + 8);
            }
            i32(frame.sp + 0x50) = v2560;
            v2565 = call(f_0012E870, 0x26DCF4, 0xC, 0x40FC80 /* "StyleImage" */);
            i32(frame.sp + 0x54) = call(f_00278CA8, 0x26DD10, v2565, i32(i32(frame.sp + 0x24) + 4), i32(frame.sp + 0x4C));
            if (i32(i32(frame.sp + 0x24) + 0x9C) != 1 && call(f_00335298, 0x26DD30) != 0) {
                v2585 = call(f_0012E870, 0x26DDD4, 0x27C, 0x40FC98 /* "MenuBtn" */);
                v2600 = call(f_0028C000, 0x26DE0C, v2585, i32(frame.sp + 0x48), i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x14), i32(i32(frame.sp + 0x24) + 0x18), i32(frame.sp + 0x54), i32(frame.sp + 0x50));
                call(f_0027B9F0, 0x26DE24, i32(frame.sp + 0x20), v2600, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            v2613 = call(f_0012E870, 0x26DD54, 0x274, 0x40FC90 /* "IButton" */);
            i32(frame.sp) = 0;
            i32(frame.sp + 8) = i32(i32(frame.sp + 0x24) + 0x9C) != 0;
            v2631 = call(f_0028D2E8, 0x26DDA0, v2613, i32(frame.sp + 0x48), i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x14), i32(i32(frame.sp + 0x24) + 0x18), i32(frame.sp + 0x54), i32(frame.sp + 0x50));
            call(f_0027B9F0, 0x26DDB8, i32(frame.sp + 0x20), v2631, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 3) {
            call(f_00331E48, 0x26DF44, 0x410008 /* "BButtons aren't supported anymore.  If you want one, talk to" */, b, c);
            goto L2703DC;
        }
        if (v24 == 5) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26D6B0, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 3);
            if (i32(frame.sp + 0x2C) != 0) {
                i32(frame.sp + 0x30) = call(f_0026D3D8, 0x26D6DC, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
                v2410 = call(f_0012E870, 0x26D6F4, 0x370, 0x40FCB0 /* "StaticText" */);
                v2415 = i32(frame.sp + 0x24);
                v2416 = i32(frame.sp + 0x24);
                v2417 = i32(frame.sp + 0x2C);
                v2418 = i32(frame.sp + 0x24);
                if (i32(frame.sp + 0x30) == 0) {
                    v2421 = 0;
                } else {
                    v2421 = i32(i32(frame.sp + 0x30) + 8);
                }
                v2428 = call(f_0028FFE8, 0x26D74C, v2410, i32(v2415 + 8), i32(v2416 + 0xC), i32(v2417 + 8), i32(v2418 + 4), v2421, 0);
                call(f_0027B9F0, 0x26D764, i32(frame.sp + 0x20), v2428, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26D788, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 7);
            if (i32(frame.sp + 0x2C) != 0) {
                v2450 = call(f_0012E870, 0x26D7AC, 0x2CC, 0x40FD68 /* "Multi" */);
                i32(frame.sp) = 0;
                v2468 = call(f_0028E920, 0x26D7F4, v2450, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x2C) + 8), i32(i32(frame.sp + 0x2C) + 0xC), i32(i32(frame.sp + 0x24) + 4), 0, 0);
                call(f_0027B9F0, 0x26D80C, i32(frame.sp + 0x20), v2468, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            i32(frame.sp + 0x30) = call(f_0026D3D8, 0x26D830, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
            v2489 = call(f_0012E870, 0x26D848, 0x370, 0x40FCB0 /* "StaticText" */);
            v2493 = i32(frame.sp + 0x24);
            v2494 = i32(frame.sp + 0x24);
            v2498 = call(f_001347D0, 0x26D868, i32(frame.sp + 0x24) + 0x40);
            v2501 = i32(frame.sp + 0x24);
            if (i32(frame.sp + 0x30) == 0) {
                v2504 = 0;
            } else {
                v2504 = i32(i32(frame.sp + 0x30) + 8);
            }
            v2511 = call(f_0028FFE8, 0x26D8AC, v2489, i32(v2493 + 8), i32(v2494 + 0xC), v2498, i32(v2501 + 4), v2504, 0);
            call(f_0027B9F0, 0x26D8C4, i32(frame.sp + 0x20), v2511, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 6) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26EA04, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 9);
            v2359 = call(f_0012E870, 0x26EA1C, 0x2BC, 0x40FCF8 /* "Numeric" */);
            v2364 = i32(frame.sp + 0x24);
            v2365 = i32(frame.sp + 0x24);
            if (i32(frame.sp + 0x2C) == 0) {
                v2368 = 0x3D73F0;
            } else {
                v2368 = i32(i32(frame.sp + 0x2C) + 8);
            }
            v2380 = call(f_0028F848, 0x26EA80, v2359, i32(v2364 + 8), i32(v2365 + 0xC), v2368, i32(frame.sp + 0x24) + 0x40, i32(i32(frame.sp + 0x24) + 4), Num(100.0f), Num(0.0f));
            call(f_0027B9F0, 0x26EA98, i32(frame.sp + 0x20), v2380, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 7) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26EABC, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
            v2317 = call(f_0012E870, 0x26EAD4, 0x2BC, 0x40FD38 /* "IntNumeric" */);
            v2322 = i32(frame.sp + 0x24);
            v2323 = i32(frame.sp + 0x24);
            if (i32(frame.sp + 0x2C) == 0) {
                v2326 = 0x3D73EC;
            } else {
                v2326 = i32(i32(frame.sp + 0x2C) + 8);
            }
            v2338 = call(f_0028EC18, 0x26EB38, v2317, i32(v2322 + 8), i32(v2323 + 0xC), v2326, i32(frame.sp + 0x24) + 0x40, i32(i32(frame.sp + 0x24) + 4), Num(1.0f), Num(0.0f));
            call(f_0027B9F0, 0x26EB50, i32(frame.sp + 0x20), v2338, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 8) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26E4AC, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
            if (i32(frame.sp + 0x2C) == 0) {
                i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26E504, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 7);
                if (i32(frame.sp + 0x2C) == 0) {
                    i32(frame.sp + 0x54) = 0x3D73EC;
                    i32(frame.sp + 0x50) = 0;
                    i32(frame.sp + 0x4C) = 5;
                } else {
                    i32(frame.sp + 0x54) = i32(i32(frame.sp + 0x2C) + 8);
                    i32(frame.sp + 0x50) = 0;
                    i32(frame.sp + 0x4C) = call(f_00274668, 0x26E534, i32(i32(frame.sp + 0x2C) + 0xC));
                }
            } else {
                i32(frame.sp + 0x54) = i32(i32(frame.sp + 0x2C) + 8);
                i32(frame.sp + 0x50) = i32(i32(frame.sp + 0x2C) + 0xC);
                i32(frame.sp + 0x4C) = i32(i32(frame.sp + 0x2C) + 0x10);
            }
            v2199 = call(f_0012E870, 0x26E56C, 0x26C, 0x40FD48 /* "IntArrowBtn" */);
            v2203 = i32(frame.sp + 0x24);
            v2205 = i32(i32(frame.sp + 0x24) + 0xC);
            v2209 = call(f_00274C80, 0x26E590, 0, 1);
            v2220 = call(f_00290260, 0x26E5B8, v2199, i32(v2203 + 8), v2205 + 1, i32(frame.sp + 0x54), i32(frame.sp + 0x50), i32(frame.sp + 0x4C), -1, v2209);
            call(f_0027B9F0, 0x26E5D0, i32(frame.sp + 0x20), v2220, i32(i32(frame.sp + 0x24) + 0x88));
            if (i32(i32(frame.sp + 0x24) + 0x14) - 0x25 >= 0xB) {
                v2237 = call(f_0012E870, 0x26E5FC, 0x26C, 0x40FD58 /* "IntSlider" */);
                v2257 = call(f_0028DA20, 0x26E648, v2237, i32(i32(frame.sp + 0x24) + 8) + 0x15, i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x14) - 0x25, i32(i32(frame.sp + 0x24) + 0x18), i32(frame.sp + 0x54), i32(frame.sp + 0x50), i32(frame.sp + 0x4C));
                call(f_0027B9F0, 0x26E660, i32(frame.sp + 0x20), v2257, i32(i32(frame.sp + 0x24) + 0x88));
            }
            v2270 = call(f_0012E870, 0x26E674, 0x26C, 0x40FD48 /* "IntArrowBtn" */);
            v2276 = i32(i32(frame.sp + 0x24) + 8);
            v2277 = i32(i32(frame.sp + 0x24) + 0x14);
            v2281 = i32(i32(frame.sp + 0x24) + 0xC);
            v2285 = call(f_00274C80, 0x26E6AC, 1, 1);
            v2296 = call(f_00290260, 0x26E6D4, v2270, v2276 + v2277 - 0xE, v2281 + 1, i32(frame.sp + 0x54), i32(frame.sp + 0x50), i32(frame.sp + 0x4C), 1, v2285);
            call(f_0027B9F0, 0x26E6EC, i32(frame.sp + 0x20), v2296, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 9) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26EB74, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0xC);
            if (i32(frame.sp + 0x2C) == 0) {
                v1925 = 0x4A1798;
            } else {
                v1925 = i32(i32(frame.sp + 0x2C) + 8);
            }
            i32(frame.sp + 0x54) = v1925;
            v1928 = i32(i32(frame.sp + 0x24) + 4);
            if (v1928 == 1) {
                call(f_00274CF8, 0x26ECC4, frame.sp + 0x50, frame.sp + 0x4C, frame.sp + 0x48, frame.sp + 0x60, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x14));
                v2139 = call(f_0012E870, 0x26ECD8, 0x2C4, 0x40FD10 /* "SpinCtl" */);
                v2152 = call(f_0028F5E8, 0x26ED08, v2139, i32(frame.sp + 0x4C), i32(i32(frame.sp + 0x24) + 0xC), i32(frame.sp + 0x54), 0x14, i32(frame.sp + 0x50), i32(frame.sp + 0x48), i32(frame.sp + 0x60));
                call(f_0027B9F0, 0x26ED20, i32(frame.sp + 0x20), v2152, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            if (v1928 >= 2) {
                if (v1928 == 4) {
                    v2022 = call(f_0012E870, 0x26ED3C, 0x264, 0x40FD18 /* "SpinSldr" */);
                    v2040 = call(f_0028EF50, 0x26ED80, v2022, i32(i32(frame.sp + 0x24) + 8) + 0xF, i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x14) - 0x1E, i32(i32(frame.sp + 0x24) + 0x18), i32(frame.sp + 0x54));
                    call(f_0027B9F0, 0x26ED98, i32(frame.sp + 0x20), v2040, i32(i32(frame.sp + 0x24) + 0x88));
                    v2053 = call(f_0012E870, 0x26EDAC, 0x264, 0x40FD28 /* "SpinArrow" */);
                    v2058 = i32(i32(frame.sp + 0x24) + 8);
                    v2061 = i32(i32(frame.sp + 0x24) + 0xC);
                    v2065 = call(f_00274C80, 0x26EDD8, 0, 2);
                    v2074 = call(f_0028F0D0, 0x26EDF8, v2053, v2058 + 1, v2061 + 2, v2065, -1, i32(frame.sp + 0x54));
                    call(f_0027B9F0, 0x26EE10, i32(frame.sp + 0x20), v2074, i32(i32(frame.sp + 0x24) + 0x88));
                    v2087 = call(f_0012E870, 0x26EE24, 0x264, 0x40FD28 /* "SpinArrow" */);
                    v2093 = i32(i32(frame.sp + 0x24) + 8);
                    v2094 = i32(i32(frame.sp + 0x24) + 0x14);
                    v2098 = i32(i32(frame.sp + 0x24) + 0xC);
                    v2102 = call(f_00274C80, 0x26EE5C, 1, 2);
                    v2111 = call(f_0028F0D0, 0x26EE7C, v2087, v2093 + v2094 - 0xF, v2098 + 2, v2102, 1, i32(frame.sp + 0x54));
                    call(f_0027B9F0, 0x26EE94, i32(frame.sp + 0x20), v2111, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v1928 == 5) {
                    call(f_00274CF8, 0x26EED4, frame.sp + 0x50, frame.sp + 0x4C, frame.sp + 0x48, frame.sp + 0x60, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x14));
                    v1992 = call(f_0012E870, 0x26EEE8, 0x2DC, 0x40FD00 /* "SpinText" */);
                    i32(frame.sp) = i32(frame.sp + 0x24) + 0x40;
                    i32(frame.sp + 8) = i32(i32(frame.sp + 0x24) + 0x9C);
                    v2009 = call(f_0028F2D0, 0x26EF30, v1992, i32(frame.sp + 0x4C), i32(i32(frame.sp + 0x24) + 0xC), i32(frame.sp + 0x54), 0xF, i32(frame.sp + 0x50), i32(frame.sp + 0x48), i32(frame.sp + 0x60));
                    call(f_0027B9F0, 0x26EF48, i32(frame.sp + 0x20), v2009, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
            }
            call(f_00274CF8, 0x26EC28, frame.sp + 0x50, frame.sp + 0x4C, frame.sp + 0x48, frame.sp + 0x60, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x14));
            v1951 = call(f_0012E870, 0x26EC3C, 0x2C4, 0x40FD10 /* "SpinCtl" */);
            v1964 = call(f_0028F5E8, 0x26EC6C, v1951, i32(frame.sp + 0x4C), i32(i32(frame.sp + 0x24) + 0xC), i32(frame.sp + 0x54), 0xF, i32(frame.sp + 0x50), i32(frame.sp + 0x48), i32(frame.sp + 0x60));
            call(f_0027B9F0, 0x26EC84, i32(frame.sp + 0x20), v1964, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 0xA) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26F060, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 7);
            i32(frame.sp + 0x60) = 0x3D73EC;
            i32(frame.sp + 0x54) = i32(0x3D73F4);
            if (i32(frame.sp + 0x2C) != 0) {
                i32(frame.sp + 0x60) = i32(i32(frame.sp + 0x2C) + 8);
                i32(frame.sp + 0x54) = i32(i32(frame.sp + 0x2C) + 0xC);
            }
            if (i32(i32(frame.sp + 0x24) + 0x14) <= 0) {
                v1890 = call(f_0012E870, 0x26F194, 0x2CC, 0x40FD68 /* "Multi" */);
                i32(frame.sp) = 0;
                v1905 = call(f_0028E920, 0x26F1D0, v1890, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(frame.sp + 0x60), i32(frame.sp + 0x54), i32(i32(frame.sp + 0x24) + 4), 0, 0);
                call(f_0027B9F0, 0x26F1E8, i32(frame.sp + 0x20), v1905, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            i32(frame.sp + 0x50) = call(f_00274668, 0x26F0BC, i32(frame.sp + 0x54));
            if (i32(i32(frame.sp + 0x24) + 0x14) - 0x25 < 0xB) goto L2703DC;
            call(f_00274CF8, 0x26F114, frame.sp + 0x4C, frame.sp + 0x48, frame.sp + 0x64, frame.sp + 0x68, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x14));
            v1863 = call(f_0012E870, 0x26F128, 0x2CC, 0x40FD68 /* "Multi" */);
            i32(frame.sp) = i32(frame.sp + 0x68);
            v1877 = call(f_0028E920, 0x26F160, v1863, i32(frame.sp + 0x48), i32(i32(frame.sp + 0x24) + 0xC), i32(frame.sp + 0x60), i32(frame.sp + 0x54), i32(i32(frame.sp + 0x24) + 4), i32(frame.sp + 0x4C), i32(frame.sp + 0x64));
            call(f_0027B9F0, 0x26F178, i32(frame.sp + 0x20), v1877, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 0xB) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26F3D4, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 3);
            i32(frame.sp + 0x68) = 0x4A1920;
            i32(frame.sp + 0x64) = 0x40;
            if (i32(frame.sp + 0x2C) != 0) {
                i32(frame.sp + 0x68) = i32(i32(frame.sp + 0x2C) + 8);
                i32(frame.sp + 0x64) = i32(i32(frame.sp + 0x2C) + 0xC);
            }
            v1789 = call(f_0012E870, 0x26F424, 0xA6C, 0x40FD80 /* "Input" */);
            i32(frame.sp) = i32(i32(frame.sp + 0x24) + 4);
            i32(frame.sp + 8) = 0;
            v1807 = call(f_0028E1C0, 0x26F470, v1789, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x14), 0xA, i32(frame.sp + 0x68), i32(frame.sp + 0x64), 1);
            call(f_0027B9F0, 0x26F488, i32(frame.sp + 0x20), v1807, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 0xC) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26FBC0, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 4);
            v1741 = call(f_0012E870, 0x26FBD8, 0x27C, 0x40FD88 /* "CDetect" */);
            v1746 = i32(frame.sp + 0x24);
            v1747 = i32(frame.sp + 0x24);
            if (i32(frame.sp + 0x2C) == 0) {
                v1750 = 0x4100D0 /* "Unmapped control" */;
            } else {
                v1750 = i32(i32(frame.sp + 0x2C) + 0xC);
            }
            if (i32(frame.sp + 0x2C) == 0) {
                v1754 = 0x4A1780;
            } else {
                v1754 = i32(i32(frame.sp + 0x2C) + 8);
            }
            v1760 = call(f_0028E018, 0x26FC48, v1741, i32(v1746 + 8), i32(v1747 + 0xC), v1750, v1754, 6);
            call(f_0027B9F0, 0x26FC60, i32(frame.sp + 0x20), v1760, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 0xD) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26E238, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 1);
            v1702 = call(f_0012E870, 0x26E250, 0x360, 0x40FD90 /* "CheckBox" */);
            v1707 = i32(frame.sp + 0x24);
            v1708 = i32(frame.sp + 0x24);
            v1709 = i32(frame.sp + 0x24);
            if (i32(frame.sp + 0x2C) == 0) {
                v1713 = 0x3D73E8;
            } else {
                v1713 = i32(i32(frame.sp + 0x2C) + 8);
            }
            v1720 = call(f_00290E58, 0x26E2A8, v1702, i32(v1707 + 8), i32(v1708 + 0xC), v1709 + 0x40, v1713, i32(i32(frame.sp + 0x24) + 4));
            call(f_0027B9F0, 0x26E2C0, i32(frame.sp + 0x20), v1720, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 0xE) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26E2E4, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
            v1646 = call(f_0012E870, 0x26E2FC, 0x264, 0x40FDE0 /* "RadioButton" */);
            v1650 = i32(frame.sp + 0x24);
            v1651 = i32(frame.sp + 0x24);
            i32(frame.sp + 0x70) = i32(frame.sp + 0x24);
            if (i32(frame.sp + 0x2C) == 0) {
                i32(frame.sp + 0x74) = 0x3D73EC;
            } else {
                i32(frame.sp + 0x74) = i32(i32(frame.sp + 0x2C) + 8);
            }
            v1661 = call(f_0012E870, 0x26E350, 0xC, 0x40FDF0 /* "rimg" */);
            v1671 = call(f_00278CA8, 0x26E374, v1661, i32(i32(frame.sp + 0x24) + 4), i32(frame.sp + 0x24) + 0x40);
            v1681 = call(f_00290B78, 0x26E398, v1646, i32(v1650 + 8), i32(v1651 + 0xC), i32(i32(frame.sp + 0x70) + 0x9C), i32(frame.sp + 0x74), v1671);
            call(f_0027B9F0, 0x26E3B0, i32(frame.sp + 0x20), v1681, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 0xF) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26E3D4, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
            v1597 = call(f_0012E870, 0x26E3EC, 0x264, 0x40FE20 /* "BRadioButton" */);
            v1601 = i32(frame.sp + 0x24);
            v1602 = i32(frame.sp + 0x24);
            i32(frame.sp + 0x78) = i32(frame.sp + 0x24);
            if (i32(frame.sp + 0x2C) == 0) {
                i32(frame.sp + 0x7C) = 0x3D73EC;
            } else {
                i32(frame.sp + 0x7C) = i32(i32(frame.sp + 0x2C) + 8);
            }
            v1615 = call(f_0026ABE8, 0x26E44C, i32(frame.sp + 0x24) + 0x40, 2, -1, -1);
            v1625 = call(f_00290B78, 0x26E470, v1597, i32(v1601 + 8), i32(v1602 + 0xC), i32(i32(frame.sp + 0x78) + 0x9C), i32(frame.sp + 0x7C), v1615);
            call(f_0027B9F0, 0x26E488, i32(frame.sp + 0x20), v1625, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 0x10) {
            i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26F20C, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
            v1541 = call(f_0012E870, 0x26F224, 0x264, 0x40FDF8 /* "TabButton" */);
            v1545 = i32(frame.sp + 0x24);
            v1546 = i32(frame.sp + 0x24);
            i32(frame.sp + 0x90) = i32(frame.sp + 0x24);
            if (i32(frame.sp + 0x2C) == 0) {
                i32(frame.sp + 0x94) = 0x4A191C;
            } else {
                i32(frame.sp + 0x94) = i32(i32(frame.sp + 0x2C) + 8);
            }
            v1556 = call(f_0012E870, 0x26F278, 0xC, 0x40FE08 /* "timg" */);
            v1566 = call(f_00278CA8, 0x26F29C, v1556, i32(i32(frame.sp + 0x24) + 4), i32(frame.sp + 0x24) + 0x40);
            v1576 = call(f_002909E0, 0x26F2C0, v1541, i32(v1545 + 8), i32(v1546 + 0xC), i32(i32(frame.sp + 0x90) + 0x9C), i32(frame.sp + 0x94), v1566);
            call(f_0027B9F0, 0x26F2D8, i32(frame.sp + 0x20), v1576, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        if (v24 == 0x11) {
            call(f_00331E48, 0x26DFCC, 0x410050 /* "Stamprolls are not supported anymore, talk to Chris if you t" */, b, c);
        } else {
            if (v24 == 0x12) {
                i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26E710, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 9);
                i32(frame.sp + 0x58) = 0;
                f32(frame.sp + 0x5C) = 1.0f;
                if (i32(frame.sp + 0x2C) != 0) {
                    f32(frame.sp + 0x58) = call_f(f_0026AE88, 0x26E744, i32(i32(frame.sp + 0x2C) + 0xC));
                    f32(frame.sp + 0x5C) = call_f(f_0026AE88, 0x26E758, i32(i32(frame.sp + 0x2C) + 0x10));
                }
                if (call(f_0027A288, 0x26E76C, Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x5C))) != 0 || i32(i32(frame.sp + 0x24) + 0x9C) == 0) goto L2703DC;
                if (i32(i32(frame.sp + 0x24) + 0x14) - 0x25 >= 0xB) {
                    v1279 = call(f_0012E870, 0x26E7C0, 0x284, 0x40FE30 /* "Slider" */);
                    v1285 = i32(i32(frame.sp + 0x24) + 8);
                    v1287 = i32(frame.sp + 0x24);
                    v1289 = i32(i32(frame.sp + 0x24) + 0x14);
                    v1291 = i32(frame.sp + 0x24);
                    if (i32(frame.sp + 0x2C) == 0) {
                        v1294 = 0x3D73F0;
                    } else {
                        v1294 = i32(i32(frame.sp + 0x2C) + 8);
                    }
                    v1304 = call(f_00284098, 0x26E834, v1279, v1285 + 0x15, i32(v1287 + 0xC), v1289 - 0x25, i32(v1291 + 0x18), v1294, i32(i32(frame.sp + 0x24) + 0x9C), Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x5C)));
                    call(f_0027B9F0, 0x26E84C, i32(frame.sp + 0x20), v1304, i32(i32(frame.sp + 0x24) + 0x88));
                }
                v1317 = call(f_0012E870, 0x26E860, 0x270, 0x40FE38 /* "ArrowBtn" */);
                v1321 = i32(frame.sp + 0x24);
                v1323 = i32(i32(frame.sp + 0x24) + 0xC);
                if (i32(frame.sp + 0x2C) == 0) {
                    i32(frame.sp + 0x80) = 0x3D73F0;
                } else {
                    i32(frame.sp + 0x80) = i32(i32(frame.sp + 0x2C) + 8);
                }
                v1331 = i32(i32(frame.sp + 0x24) + 0x9C);
                v1332 = v1331;
                if (v1331 < 0) v1332 = 0 - v1332;
                i32(frame.sp + 0x84) = v1332;
                v1335 = call(f_00274C80, 0x26E8C8, 0, 1);
                v1347 = call(f_00290408, 0x26E8F4, v1317, i32(v1321 + 8), v1323 + 1, i32(frame.sp + 0x80), i32(frame.sp + 0x84), -1, v1335, Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x5C)));
                call(f_0027B9F0, 0x26E90C, i32(frame.sp + 0x20), v1347, i32(i32(frame.sp + 0x24) + 0x88));
                v1360 = call(f_0012E870, 0x26E920, 0x270, 0x40FE38 /* "ArrowBtn" */);
                v1366 = i32(i32(frame.sp + 0x24) + 8);
                v1367 = i32(i32(frame.sp + 0x24) + 0x14);
                v1371 = i32(i32(frame.sp + 0x24) + 0xC);
                if (i32(frame.sp + 0x2C) == 0) {
                    i32(frame.sp + 0x88) = 0x3D73F0;
                } else {
                    i32(frame.sp + 0x88) = i32(i32(frame.sp + 0x2C) + 8);
                }
                v1379 = i32(i32(frame.sp + 0x24) + 0x9C);
                v1380 = v1379;
                if (v1379 < 0) v1380 = 0 - v1380;
                i32(frame.sp + 0x8C) = v1380;
                v1383 = call(f_00274C80, 0x26E99C, 1, 1);
                v1395 = call(f_00290408, 0x26E9C8, v1360, v1366 + v1367 - 0xE, v1371 + 1, i32(frame.sp + 0x88), i32(frame.sp + 0x8C), 1, v1383, Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x5C)));
                call(f_0027B9F0, 0x26E9E0, i32(frame.sp + 0x20), v1395, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            if (v24 == 0x14) {
                i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26F7BC, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0xB);
                v1136 = call(f_0012E870, 0x26F7D4, 0x268, 0x40FE48 /* "VScrollBar" */);
                v1142 = i32(i32(frame.sp + 0x24) + 8);
                v1145 = i32(i32(frame.sp + 0x24) + 0xC);
                v1147 = i32(frame.sp + 0x24);
                v1149 = i32(i32(frame.sp + 0x24) + 0x18);
                if (i32(frame.sp + 0x2C) == 0) {
                    v1153 = 0x4A15F0;
                } else {
                    v1153 = i32(i32(frame.sp + 0x2C) + 8);
                }
                v1159 = call(f_00284F98, 0x26F840, v1136, v1142 - 3, v1145 + 0x15, i32(v1147 + 0x14), v1149 - 0x28, v1153, 0);
                call(f_0027B9F0, 0x26F858, i32(frame.sp + 0x20), v1159, i32(i32(frame.sp + 0x24) + 0x88));
                v1172 = call(f_0012E870, 0x26F86C, 0x264, 0x40FE58 /* "ScrollBtn" */);
                v1176 = i32(frame.sp + 0x24);
                v1177 = i32(frame.sp + 0x24);
                if (i32(frame.sp + 0x2C) == 0) {
                    i32(frame.sp + 0xA0) = 0x4A15F0;
                } else {
                    i32(frame.sp + 0xA0) = i32(i32(frame.sp + 0x2C) + 8);
                }
                v1185 = call(f_00274C80, 0x26F8B4, 2, 0);
                v1194 = call(f_00290100, 0x26F8D4, v1172, i32(v1176 + 8), i32(v1177 + 0xC), i32(frame.sp + 0xA0), -1, v1185);
                call(f_0027B9F0, 0x26F8EC, i32(frame.sp + 0x20), v1194, i32(i32(frame.sp + 0x24) + 0x88));
                v1207 = call(f_0012E870, 0x26F900, 0x264, 0x40FE58 /* "ScrollBtn" */);
                v1211 = i32(frame.sp + 0x24);
                v1214 = i32(i32(frame.sp + 0x24) + 0xC);
                v1215 = i32(i32(frame.sp + 0x24) + 0x18);
                if (i32(frame.sp + 0x2C) == 0) {
                    i32(frame.sp + 0xA4) = 0x4A15F0;
                } else {
                    i32(frame.sp + 0xA4) = i32(i32(frame.sp + 0x2C) + 8);
                }
                v1225 = call(f_00274C80, 0x26F95C, 3, 0);
                v1234 = call(f_00290100, 0x26F97C, v1207, i32(v1211 + 8), v1214 + v1215 - 0x12, i32(frame.sp + 0xA4), 1, v1225);
                call(f_0027B9F0, 0x26F994, i32(frame.sp + 0x20), v1234, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            if (v24 == 0x15) {
                i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26F9B8, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0xB);
                v1014 = call(f_0012E870, 0x26F9D0, 0x268, 0x40FE68 /* "HScrollBar" */);
                v1020 = i32(i32(frame.sp + 0x24) + 8);
                v1022 = i32(frame.sp + 0x24);
                v1024 = i32(i32(frame.sp + 0x24) + 0x14);
                v1026 = i32(frame.sp + 0x24);
                if (i32(frame.sp + 0x2C) == 0) {
                    v1029 = 0x4A15F0;
                } else {
                    v1029 = i32(i32(frame.sp + 0x2C) + 8);
                }
                v1036 = call(f_00284F98, 0x26FA38, v1014, v1020 + 0x15, i32(v1022 + 0xC), v1024 - 0x28, i32(v1026 + 0x18), v1029, 1);
                call(f_0027B9F0, 0x26FA50, i32(frame.sp + 0x20), v1036, i32(i32(frame.sp + 0x24) + 0x88));
                v1049 = call(f_0012E870, 0x26FA64, 0x264, 0x40FE58 /* "ScrollBtn" */);
                v1053 = i32(frame.sp + 0x24);
                v1055 = i32(i32(frame.sp + 0x24) + 0xC);
                if (i32(frame.sp + 0x2C) == 0) {
                    i32(frame.sp + 0xA8) = 0x4A15F0;
                } else {
                    i32(frame.sp + 0xA8) = i32(i32(frame.sp + 0x2C) + 8);
                }
                v1064 = call(f_00274C80, 0x26FAB4, 0, 0);
                v1073 = call(f_00290100, 0x26FAD4, v1049, i32(v1053 + 8), v1055 + 3, i32(frame.sp + 0xA8), -1, v1064);
                call(f_0027B9F0, 0x26FAEC, i32(frame.sp + 0x20), v1073, i32(i32(frame.sp + 0x24) + 0x88));
                v1086 = call(f_0012E870, 0x26FB00, 0x264, 0x40FE58 /* "ScrollBtn" */);
                v1092 = i32(i32(frame.sp + 0x24) + 8);
                v1093 = i32(i32(frame.sp + 0x24) + 0x14);
                v1097 = i32(i32(frame.sp + 0x24) + 0xC);
                if (i32(frame.sp + 0x2C) == 0) {
                    i32(frame.sp + 0xAC) = 0x4A15F0;
                } else {
                    i32(frame.sp + 0xAC) = i32(i32(frame.sp + 0x2C) + 8);
                }
                v1106 = call(f_00274C80, 0x26FB64, 1, 0);
                v1115 = call(f_00290100, 0x26FB84, v1086, v1092 + v1093 - 0x12, v1097 + 3, i32(frame.sp + 0xAC), 1, v1106);
                call(f_0027B9F0, 0x26FB9C, i32(frame.sp + 0x20), v1115, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            if (v24 == 0x17) {
                i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26F688, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
                i32(frame.sp + 0x30) = call(f_0026D3D8, 0x26F6A8, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0xA);
                i32(frame.sp + 0x34) = call(f_0026D3D8, 0x26F6C8, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0xB);
                v967 = call(f_0012E870, 0x26F6E0, 0x280, 0x40FEA0 /* "ListBox" */);
                v972 = i32(frame.sp + 0x24);
                v973 = i32(frame.sp + 0x24);
                v974 = i32(frame.sp + 0x24);
                v975 = i32(frame.sp + 0x24);
                if (i32(frame.sp + 0x30) == 0) {
                    v978 = i32(0x3D7384);
                } else {
                    v978 = i32(i32(frame.sp + 0x30) + 8);
                }
                if (i32(frame.sp + 0x2C) == 0) {
                    v982 = 0x3D73EC;
                } else {
                    v982 = i32(i32(frame.sp + 0x2C) + 8);
                }
                if (i32(frame.sp + 0x34) == 0) {
                    v986 = 0x4A15F0;
                } else {
                    v986 = i32(i32(frame.sp + 0x34) + 8);
                }
                v993 = call(f_00282CD0, 0x26F780, v967, i32(v972 + 8), i32(v973 + 0xC), i32(v974 + 0x14), i32(v975 + 0x18), v978, v982, v986);
                call(f_0027B9F0, 0x26F798, i32(frame.sp + 0x20), v993, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            if (v24 == 0x1A) {
                i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26F4AC, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 5);
                if (i32(frame.sp + 0x2C) != 0) {
                    v869 = call(f_0012E870, 0x26F4D0, 0x250, 0x40FEC0 /* "Custom" */);
                    v887 = call(f_00278A98, 0x26F514, v869, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x10), i32(i32(frame.sp + 0x24) + 0x14), i32(i32(frame.sp + 0x24) + 0x18), i32(i32(frame.sp + 0x2C) + 8));
                    call(f_0027B9F0, 0x26F52C, i32(frame.sp + 0x20), v887, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                i32(0x3D73F8) = (i32(0x3D73F8) + 1) & 0xF;
                v905 = call(f_0012E870, 0x26F560, 0x250, 0x40FEC0 /* "Custom" */);
                v930 = call(f_00278A98, 0x26F5B8, v905, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x10), i32(i32(frame.sp + 0x24) + 0x14), i32(i32(frame.sp + 0x24) + 0x18), i32(0x3D73F8) * 0x18 + 0x4A1600);
                call(f_0027B9F0, 0x26F5D0, i32(frame.sp + 0x20), v930, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            if (v24 == 0x1B) {
                i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26F2FC, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
                v819 = call(f_0012E870, 0x26F314, 0x264, 0x40FE10 /* "BTabButton" */);
                v823 = i32(frame.sp + 0x24);
                v824 = i32(frame.sp + 0x24);
                i32(frame.sp + 0x98) = i32(frame.sp + 0x24);
                if (i32(frame.sp + 0x2C) == 0) {
                    i32(frame.sp + 0x9C) = 0x4A191C;
                } else {
                    i32(frame.sp + 0x9C) = i32(i32(frame.sp + 0x2C) + 8);
                }
                v837 = call(f_0026ABE8, 0x26F374, i32(frame.sp + 0x24) + 0x40, 1, -1, -1);
                v847 = call(f_002909E0, 0x26F398, v819, i32(v823 + 8), i32(v824 + 0xC), i32(i32(frame.sp + 0x98) + 0x9C), i32(frame.sp + 0x9C), v837);
                call(f_0027B9F0, 0x26F3B0, i32(frame.sp + 0x20), v847, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            if (v24 == 0x1C) {
                if (i8(i32(frame.sp + 0x24) + 0x40) != 0x23) {
                    i32(frame.sp + 0x2C) = 0;
                } else {
                    i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26D8FC, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x41, 3);
                    if (i32(frame.sp + 0x2C) == 0) {
                        i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26D928, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x41, 7);
                        if (i32(frame.sp + 0x2C) != 0) {
                            v687 = call(f_0012E870, 0x26D94C, 0x2D0, 0x40FD70 /* "CustomMulti" */);
                            v693 = call(f_0026AE30, 0x26D960, i32(i32(frame.sp + 0x24) + 0x9C));
                            u64(frame.sp) = call(f_0026AE30, 0x26D974, i32(i32(frame.sp + 0x24) + 0xA0));
                            v717 = call(f_00282650, 0x26D9BC, v687, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x2C) + 8), i32(i32(frame.sp + 0x2C) + 0xC), i32(frame.sp + 0x24) + 0x20, i32(i32(frame.sp + 0x24) + 4), v693);
                            call(f_0027B9F0, 0x26D9D4, i32(frame.sp + 0x20), v717, i32(i32(frame.sp + 0x24) + 0x88));
                            goto L2703DC;
                        }
                    }
                }
                if (i32(frame.sp + 0x2C) != 0 && call(f_003A7E80, 0x26DA0C, i32(i32(frame.sp + 0x2C) + 8), 0x40FCC0 /* ".gtx" */) != 0) {
                    v738 = call(f_0012E870, 0x26DAB0, 0xC, 0x40FCD8 /* "gTextImage" */);
                    i32(frame.sp + 0x48) = call(f_0028D298, 0x26DAD8, v738, i32(frame.sp + 0x24) + 0x20, i32(i32(frame.sp + 0x2C) + 8));
                    v755 = call(f_0012E870, 0x26DAF0, 0x260, 0x40FCE8 /* "gText" */);
                    v769 = call(f_00290D88, 0x26DB24, v755, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x10), i32(frame.sp + 0x48), 0);
                    call(f_0027B9F0, 0x26DB3C, i32(frame.sp + 0x20), v769, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                v782 = call(f_0012E870, 0x26DA30, 0x37C, 0x40FCC8 /* "CustomText" */);
                if (i32(frame.sp + 0x2C) == 0) {
                    v788 = call(f_001347D0, 0x26DA64, i32(frame.sp + 0x24) + 0x40);
                } else {
                    v788 = i32(i32(frame.sp + 0x2C) + 8);
                }
                v798 = call(f_00280CE8, 0x26DA7C, v782, i32(frame.sp + 0x24), v788);
                call(f_0027B9F0, 0x26DA94, i32(frame.sp + 0x20), v798, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            if (v24 == 0x1F) {
                i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26DB60, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x40, 0xD);
                v638 = call(f_0012E870, 0x26DB78, 0x26C, 0x40FCF0 /* "Column" */);
                if (i32(frame.sp + 0x2C) == 0) {
                    v645 = i32(0x3D738C);
                } else {
                    v645 = i32(i32(frame.sp + 0x2C) + 8);
                }
                if (i32(frame.sp + 0x2C) == 0) {
                    v649 = 0;
                } else {
                    v649 = i32(i32(frame.sp + 0x2C) + 0xC);
                }
                v653 = call(f_0028FB50, 0x26DBD8, v638, i32(frame.sp + 0x24), v645, v649);
                call(f_0027B9F0, 0x26DBF0, i32(frame.sp + 0x20), v653, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
            if (v24 != 0x21) {
                if (v24 == 0x22) {
                    v601 = call(f_0012E870, 0x26DF60, 0x264, 0x40FDA8 /* "BackWidget" */);
                    v617 = call(f_00290CD0, 0x26DF9C, v601, i32(frame.sp + 0x24) + 0x40, 1, 1, 1, Num(to_float(i32(i32(frame.sp + 0x24) + 0x10))));
                    call(f_0027B9F0, 0x26DFB4, i32(frame.sp + 0x20), v617, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x23) {
                    i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26F5F4, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0xA);
                    v576 = call(f_0012E870, 0x26F60C, 0x260, 0x4100C0 /* "CircleList" */);
                    if (i32(frame.sp + 0x2C) == 0) {
                        v583 = i32(0x3D7384);
                    } else {
                        v583 = i32(i32(frame.sp + 0x2C) + 8);
                    }
                    v588 = call(f_0028CC48, 0x26F64C, v576, i32(frame.sp + 0x24), v583);
                    call(f_0027B9F0, 0x26F664, i32(frame.sp + 0x20), v588, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x24) {
                    i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26FC84, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
                    i32(frame.sp + 0x30) = call(f_0026D3D8, 0x26FCA4, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0xA);
                    v537 = call(f_0012E870, 0x26FCBC, 0x488, 0x40FED0 /* "BottomBar" */);
                    v542 = i32(frame.sp + 0x24);
                    v543 = i32(frame.sp + 0x24);
                    if (i32(frame.sp + 0x30) == 0) {
                        v546 = i32(0x3D7388);
                    } else {
                        v546 = i32(i32(frame.sp + 0x30) + 8);
                    }
                    if (i32(frame.sp + 0x2C) == 0) {
                        v550 = 0x3D73EC;
                    } else {
                        v550 = i32(i32(frame.sp + 0x2C) + 8);
                    }
                    v555 = call(f_00286B58, 0x26FD28, v537, i32(v542 + 8), i32(v543 + 0xC), v546, v550);
                    call(f_0027B9F0, 0x26FD40, i32(frame.sp + 0x20), v555, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x25) {
                    i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26FD64, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
                    i32(frame.sp + 0x30) = call(f_0026D3D8, 0x26FD84, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0xA);
                    v490 = call(f_0012E870, 0x26FD9C, 0x48C, 0x40FEE0 /* "BarTab" */);
                    v495 = i32(frame.sp + 0x24);
                    v496 = i32(frame.sp + 0x24);
                    if (i32(frame.sp + 0x30) == 0) {
                        v499 = i32(0x3D7388);
                    } else {
                        v499 = i32(i32(frame.sp + 0x30) + 8);
                    }
                    if (i32(frame.sp + 0x2C) == 0) {
                        v503 = 0x4A191C;
                    } else {
                        v503 = i32(i32(frame.sp + 0x2C) + 8);
                    }
                    v508 = call(f_00287390, 0x26FE08, v490, i32(v495 + 8), i32(v496 + 0xC), v499, v503);
                    call(f_0027B9F0, 0x26FE20, i32(frame.sp + 0x20), v508, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x26) {
                    i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26FE44, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0xE);
                    v449 = call(f_0012E870, 0x26FE5C, 0x270, 0x4100E8 /* "MenuImage" */);
                    if (i32(frame.sp + 0x2C) == 0) {
                        v456 = i32(0x3D7390);
                    } else {
                        v456 = i32(i32(frame.sp + 0x2C) + 8);
                    }
                    v461 = call(f_0028C810, 0x26FE9C, v449, i32(frame.sp + 0x24), v456);
                    call(f_0027B9F0, 0x26FEB4, i32(frame.sp + 0x20), v461, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x27) {
                    i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26FED8, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 3);
                    if (i32(frame.sp + 0x2C) == 0) {
                        v421 = call(f_0012E870, 0x26FF4C, 0x264, 0x4100F8 /* "MovieWidget" */);
                        v428 = call(f_0028C688, 0x26FF64, v421, i32(frame.sp + 0x24), 0);
                        call(f_0027B9F0, 0x26FF7C, i32(frame.sp + 0x20), v428, i32(i32(frame.sp + 0x24) + 0x88));
                        goto L2703DC;
                    }
                    v400 = call(f_0012E870, 0x26FEFC, 0x264, 0x4100F8 /* "MovieWidget" */);
                    v408 = call(f_0028C688, 0x26FF18, v400, i32(frame.sp + 0x24), i32(i32(frame.sp + 0x2C) + 8));
                    call(f_0027B9F0, 0x26FF30, i32(frame.sp + 0x20), v408, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x29) {
                    v372 = call(f_0012E870, 0x26FF98, 0x260, 0x410108 /* "DynamicLoadBackground" */);
                    v378 = call(f_0028C510, 0x26FFAC, v372, i32(frame.sp + 0x24));
                    call(f_0027B9F0, 0x26FFC4, i32(frame.sp + 0x20), v378, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x2A) {
                    i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26DE48, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0);
                    i32(frame.sp + 0x30) = call(f_0026D3D8, 0x26DE68, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
                    if (i32(frame.sp + 0x2C) == 0) {
                        v339 = 0;
                    } else {
                        v339 = i32(i32(frame.sp + 0x2C) + 0xC);
                    }
                    i32(frame.sp + 0x54) = v339;
                    if (i32(frame.sp + 0x2C) == 0) {
                        v342 = 0x26D538;
                    } else {
                        v342 = i32(i32(frame.sp + 0x2C) + 8);
                    }
                    i32(frame.sp + 0x50) = v342;
                    if (i32(frame.sp + 0x30) == 0) {
                        v346 = 0;
                    } else {
                        v346 = i32(i32(frame.sp + 0x30) + 8);
                    }
                    i32(frame.sp + 0x4C) = v346;
                    v350 = call(f_0012E870, 0x26DEF4, 0x298, 0x40FFF8 /* "FadeButton" */);
                    v359 = call(f_00287930, 0x26DF14, v350, i32(frame.sp + 0x54), i32(frame.sp + 0x24), i32(frame.sp + 0x50), i32(frame.sp + 0x4C));
                    call(f_0027B9F0, 0x26DF2C, i32(frame.sp + 0x20), v359, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x2B) {
                    i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26FFE8, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 3);
                    v299 = call(f_0012E870, 0x270000, 0x2AC, 0x410120 /* "TextBox" */);
                    if (i32(frame.sp + 0x2C) == 0) {
                        v306 = 0;
                    } else {
                        v306 = i32(i32(frame.sp + 0x2C) + 8);
                    }
                    v310 = call(f_00287E68, 0x27003C, v299, v306, i32(frame.sp + 0x24));
                    call(f_0027B9F0, 0x270054, i32(frame.sp + 0x20), v310, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x2C) {
                    i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x270078, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0xE);
                    v266 = call(f_0012E870, 0x270090, 0x28C, 0x410128 /* "ButtonList" */);
                    if (i32(frame.sp + 0x2C) == 0) {
                        v273 = i32(0x3D7390);
                    } else {
                        v273 = i32(i32(frame.sp + 0x2C) + 8);
                    }
                    v278 = call(f_00288928, 0x2700D0, v266, v273, i32(frame.sp + 0x24));
                    call(f_0027B9F0, 0x2700E8, i32(frame.sp + 0x20), v278, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x2D) {
                    v239 = call(f_0012E870, 0x270104, 0x268, 0x410138 /* "RotImage" */);
                    v245 = call(f_00289730, 0x270118, v239, i32(frame.sp + 0x24));
                    call(f_0027B9F0, 0x270130, i32(frame.sp + 0x20), v245, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x2E) {
                    v220 = call(f_0012E870, 0x27014C, 0x26C, 0x410148 /* "ControlButton" */);
                    v226 = call(f_00289D40, 0x270160, v220, i32(frame.sp + 0x24));
                    call(f_0027B9F0, 0x270178, i32(frame.sp + 0x20), v226, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x2F) {
                    v201 = call(f_0012E870, 0x270194, 0x27C, 0x410158 /* "ColorBackground" */);
                    v207 = call(f_0028A460, 0x2701A8, v201, i32(frame.sp + 0x24));
                    call(f_0027B9F0, 0x2701C0, i32(frame.sp + 0x20), v207, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x30) {
                    i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x2701E4, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0xF);
                    i32(frame.sp + 0x30) = call(f_0026D3D8, 0x270204, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 3);
                    if (i32(frame.sp + 0x2C) == 0) {
                        i32(frame.sp + 0x68) = i32(0x3D7394);
                    } else {
                        i32(frame.sp + 0x68) = i32(i32(frame.sp + 0x2C) + 8);
                    }
                    v176 = call(f_0012E870, 0x270248, 0x264, 0x410168 /* "TopTabDisplay" */);
                    if (i32(frame.sp + 0x30) == 0) {
                        v183 = 0;
                    } else {
                        v183 = i32(i32(frame.sp + 0x30) + 8);
                    }
                    v188 = call(f_0028BB78, 0x270288, v176, i32(frame.sp + 0x68), i32(frame.sp + 0x24), v183);
                    call(f_0027B9F0, 0x2702A0, i32(frame.sp + 0x20), v188, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 == 0x31) {
                    i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26EF74, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 0x10);
                    call(f_00274CF8, 0x26EFB0, frame.sp + 0x60, frame.sp + 0x54, frame.sp + 0x50, frame.sp + 0x4C, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x14));
                    v122 = call(f_0012E870, 0x26EFC4, 0x270, 0x4100B0 /* "MutableMulti" */);
                    v127 = i32(frame.sp + 0x24);
                    v128 = i32(frame.sp + 0x24);
                    v129 = i32(frame.sp + 0x24);
                    v130 = i32(frame.sp + 0x24);
                    v131 = i32(frame.sp + 0x24);
                    if (i32(frame.sp + 0x2C) == 0) {
                        v134 = 0x4A1790;
                    } else {
                        v134 = i32(i32(frame.sp + 0x2C) + 0xC);
                    }
                    v142 = call(f_0028E6C8, 0x26F024, v122, i32(v127 + 8), i32(v128 + 0xC), i32(v129 + 0x14), i32(v130 + 0x18), i32(v131 + 4), v134);
                    call(f_0027B9F0, 0x26F03C, i32(frame.sp + 0x20), v142, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                if (v24 != 0x32) {
                    if (v24 != 0x33) goto L2703C4;
                    v36 = call(f_0012E870, 0x2702BC, 0x250, 0x410178 /* "TabBox" */);
                    v42 = call(f_0028BD08, 0x2702D0, v36, i32(frame.sp + 0x24));
                    call(f_0027B9F0, 0x2702E8, i32(frame.sp + 0x20), v42, i32(i32(frame.sp + 0x24) + 0x88));
                    goto L2703DC;
                }
                i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x27030C, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 9);
                i32(frame.sp + 0x30) = call(f_0026D3D8, 0x27032C, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
                v71 = call(f_0012E870, 0x270344, 0x268, 0x410180 /* "SimpleSlider" */);
                if (i32(frame.sp + 0x2C) == 0) {
                    v78 = 0;
                } else {
                    v78 = i32(i32(frame.sp + 0x2C) + 8);
                }
                if (i32(frame.sp + 0x30) == 0) {
                    v82 = 0xA;
                } else {
                    v82 = i32(i32(i32(frame.sp + 0x30) + 8));
                }
                v86 = call(f_0028DC60, 0x2703A4, v71, i32(frame.sp + 0x24), v78, v82);
                call(f_0027B9F0, 0x2703BC, i32(frame.sp + 0x20), v86, i32(i32(frame.sp + 0x24) + 0x88));
                goto L2703DC;
            }
        }
        v1410 = 0;
        if (i32(i32(frame.sp + 0x24) + 4) == 2 || i32(i32(frame.sp + 0x24) + 4) == 4 || i32(i32(frame.sp + 0x24) + 4) == 5) v1410 = 1;
        i32(frame.sp + 0x54) = v1410;
        i32(frame.sp + 0x2C) = call(f_0026D3D8, 0x26E038, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 2);
        i32(frame.sp + 0x30) = call(f_0026D3D8, 0x26E058, i32(frame.sp + 0x28), i32(frame.sp + 0x24) + 0x20, 3);
        if (i32(frame.sp + 0x30) == 0) {
            v1438 = i32(frame.sp + 0x24) + 0x40;
        } else {
            v1438 = i32(i32(frame.sp + 0x30) + 8);
        }
        i32(frame.sp + 0x50) = v1438;
        if (i32(frame.sp + 0x54) == 0) {
            if (i32(frame.sp + 0x2C) == 0) {
                v1442 = 0;
            } else {
                v1442 = i32(i32(frame.sp + 0x2C) + 8);
            }
        } else {
            v1442 = i32(frame.sp + 0x24) + 0x20;
        }
        i32(frame.sp + 0x4C) = v1442;
        if (call(f_003A7E80, 0x26E0D8, i32(frame.sp + 0x50), 0x40FDB8 /* ".img" */) == 0) {
            v1496 = call(f_0012E870, 0x26E194, 0x268, 0x40FDD0 /* "ArtWidget" */);
            i32(frame.sp) = i32(i32(frame.sp + 0x24) + 0x9C);
            i32(frame.sp + 8) = i32(frame.sp + 0x4C);
            i32(frame.sp + 0x10) = i32(i32(frame.sp + 0x24) + 0xA0);
            v1520 = call(f_00280210, 0x26E1FC, v1496, i32(i32(frame.sp + 0x24) + 8), i32(i32(frame.sp + 0x24) + 0xC), i32(i32(frame.sp + 0x24) + 0x10), i32(i32(frame.sp + 0x24) + 0x14), i32(i32(frame.sp + 0x24) + 0x18), i32(i32(frame.sp + 0x24) + 4), i32(frame.sp + 0x50));
            call(f_0027B9F0, 0x26E214, i32(frame.sp + 0x20), v1520, i32(i32(frame.sp + 0x24) + 0x88));
            goto L2703DC;
        }
        v1454 = call(f_0012E870, 0x26E0F4, 0x260, 0x4100A0 /* "imgstamproll" */);
        v1458 = i32(frame.sp + 0x24);
        v1459 = i32(frame.sp + 0x24);
        i32(frame.sp + 0x6C) = i32(frame.sp + 0x24);
        v1464 = call(f_0012E870, 0x26E11C, 0x10, 0x40FDC8 /* "imgimg" */);
        v1473 = call(f_0028CF50, 0x26E13C, v1464, i32(frame.sp + 0x50), i32(i32(frame.sp + 0x24) + 0x14), i32(i32(frame.sp + 0x24) + 0x18));
        v1483 = call(f_00290D88, 0x26E160, v1454, i32(v1458 + 8), i32(v1459 + 0xC), i32(i32(frame.sp + 0x6C) + 0x10), v1473, i32(frame.sp + 0x4C));
        call(f_0027B9F0, 0x26E178, i32(frame.sp + 0x20), v1483, i32(i32(frame.sp + 0x24) + 0x88));
        goto L2703DC;
    }
L2703C4:
    call(f_00331DF0, 0x2703DC, 0x410190 /* "Unknown type: %d" */, i32(i32(frame.sp + 0x24)), c);
L2703DC:
    ui_state::layout_value() = -1;
    return ret(-1);
}
DECOMP_PORT(0026D5E8, kDiffNoResult)

// LayoutBuildWindow
static void decomp_00270430(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = d;
    i32(frame.sp + 0x10) = e;
    i32(frame.sp + 0x14) = f;
    i32(frame.sp + 0x18) = i32(i32(frame.sp + 4) + 4);
    i32(frame.sp + 0x20) = 0;
    if (i32(i32(frame.sp + 4)) == 0) {
        i32(frame.sp + 0x20) = i32(i32(frame.sp + 4) + 0xC);
    } else {
        i32(frame.sp + 0x20) = call(f_00270F10, 0x270488, i32(i32(frame.sp + 4)));
        i32(0x3D73A4) = i32(i32(frame.sp + 4));
        i32(i32(frame.sp + 4) + 0xC) = i32(frame.sp + 0x20);
    }
    i32(i32(frame.sp + 4) + 0x10) = 0;
    if (i8(i32(frame.sp + 0x20) + 0x25) != 0) {
        if (i32(0x4A1918) != 0) {
            call(f_00331E48, 0x270520, 0x410278 /* "UI: Not in Lite Mode, can't use camera %s" */, i32(frame.sp + 0x20) + 0x28);
        } else {
            call(f_001D2DC8, 0x2704FC, i32(frame.sp + 0x20) + 0x28, 1);
        }
    }
    i32(frame.sp + 0x24) = view::screen_width();
    i32(frame.sp + 0x28) = view::screen_height();
    i32(frame.sp + 0x2C) = i32(i32(frame.sp + 4) + 0xC) + 4;
    if (i32(frame.sp + 0x2C) != 0 && call(f_003A7E80, 0x270568, i32(frame.sp + 0x2C), 0x40FDB8 /* ".img" */) != 0 && call(f_001326F8, 0x27057C, i32(frame.sp + 0x2C)) != 0) {
        i32(frame.sp + 0x30) = call(f_00349078, 0x270590, i32(frame.sp + 0x2C));
        if (call(f_0034A098, 0x2705A0, i32(frame.sp + 0x30)) > 0 && call(f_0034A080, 0x2705B4, i32(frame.sp + 0x30)) > 0) {
            i32(frame.sp + 0x24) = call(f_0034A098, 0x2705C8, i32(frame.sp + 0x30));
            i32(frame.sp + 0x28) = call(f_0034A080, 0x2705D8, i32(frame.sp + 0x30));
        }
        call(f_00349288, 0x2705E8, i32(frame.sp + 0x30));
    }
    if (i32(frame.sp + 8) == -999) {
        int32_t v94 = view::screen_width() - i32(frame.sp + 0x24);
        i32(frame.sp + 8) = (v94 + (int32_t)((uint32_t)(v94 >> 0x1F) >> 0x1F)) >> 1;
    }
    if (i32(frame.sp + 0xC) == -999) {
        int32_t v104 = view::screen_height() - i32(frame.sp + 0x28);
        i32(frame.sp + 0xC) = (v104 + (int32_t)((uint32_t)(v104 >> 0x1F) >> 0x1F)) >> 1;
    }
    if (i32(frame.sp + 0x14) == 0) {
        i32(frame.sp + 0x30) = call(f_0027F968, 0x2706D4, i32(i32(frame.sp + 4) + 0xC) + 4, i32(frame.sp + 8), i32(frame.sp + 0xC), i32(frame.sp + 0x24), i32(frame.sp + 0x28), i32(frame.sp + 0x10));
    } else {
        int32_t v113 = call(f_0012E870, 0x270670, 0xD24, 0x4102A8 /* "WidgetTWindow" */);
        i32(frame.sp + 0x30) = call(f_0027C980, 0x27069C, v113, 0x40F820, i32(frame.sp + 8), i32(frame.sp + 0xC), i32(frame.sp + 0x24), i32(frame.sp + 0x28), i32(frame.sp + 0x10));
    }
    i32(i32(frame.sp)) = i32(frame.sp + 0x30);
    i32(frame.sp + 0x34) = i32(i32(frame.sp + 0x20) + 0x64);
    for (;;) {
        if (i32(i32(frame.sp + 0x34)) != 0) {
            i32(frame.sp + 0x34) = i32(frame.sp + 0x34) + 0x134;
        } else {
            if (i8(i32(frame.sp + 0x20) + 0x24) != 0) {
                int32_t v150 = call(f_00270F10, 0x27073C, 0x4102B8 /* "back.lyt" */);
                i32(i32(frame.sp + 4) + 0x10) = v150;
                i32(frame.sp + 0x34) = i32(i32(i32(frame.sp + 4) + 0x10) + 0x64);
                for (;;) {
                    if (i32(i32(frame.sp + 0x34)) == 0) break;
                    i32(frame.sp + 0x34) = i32(frame.sp + 0x34) + 0x134;
                }
            }
            i32(frame.sp + 0x1C) = 0;
            for (;;) {
                if (i32(i32(frame.sp + 0x1C) * 0x14 + i32(frame.sp + 0x18) + 4) != 0x7B) {
                    i32(frame.sp + 0x38) = i32(frame.sp + 0x18) + i32(frame.sp + 0x1C) * 0x14;
                    if (i32(i32(frame.sp + 0x38) + 4) == 5 && i32(i32(frame.sp + 0x38)) != 0 && call(f_003A7648, 0x270828, i32(i32(frame.sp + 0x38)), 0x4102C8 /* "__first" */) == 0) {
                        ui_state::layout_value() = 0;
                        int32_t v344 = call(f_0012E870, 0x27084C, 0x250, 0x40FEC0 /* "Custom" */);
                        int32_t v356 = call(f_00278A98, 0x270878, v344, 0, 0, 0, 0, 0, i32(i32(frame.sp + 0x38) + 8));
                        call(f_0027B9F0, 0x27088C, i32(frame.sp + 0x30), v356, -1);
                        ui_state::layout_value() = -1;
                    }
                    i32(frame.sp + 0x1C) = i32(frame.sp + 0x1C) + 1;
                } else {
                    if (i8(i32(frame.sp + 0x20) + 0x24) != 0) {
                        i32(frame.sp + 0x34) = i32(i32(i32(frame.sp + 4) + 0x10) + 0x64);
                        for (;;) {
                            if (i32(i32(frame.sp + 0x34)) == 0) break;
                            call(f_0026D5E8, 0x27090C, i32(frame.sp + 0x30), i32(frame.sp + 0x34), i32(frame.sp + 0x18));
                            i32(frame.sp + 0x34) = i32(frame.sp + 0x34) + 0x134;
                        }
                    }
                    i32(frame.sp + 0x34) = i32(i32(frame.sp + 0x20) + 0x64);
                    for (;;) {
                        if (i32(i32(frame.sp + 0x34)) != 0) {
                            call(f_0026D5E8, 0x27095C, i32(frame.sp + 0x30), i32(frame.sp + 0x34), i32(frame.sp + 0x18));
                            i32(frame.sp + 0x34) = i32(frame.sp + 0x34) + 0x134;
                        } else {
                            i32(frame.sp + 0x1C) = 0;
                            for (;;) {
                                if (i32(i32(frame.sp + 0x1C) * 0x14 + i32(frame.sp + 0x18) + 4) == 0x7B) return ret(0x7B);
                                i32(frame.sp + 0x38) = i32(frame.sp + 0x18) + i32(frame.sp + 0x1C) * 0x14;
                                int32_t v213 = i32(i32(frame.sp + 0x38) + 4);
                                if (v213 == 6) {
                                    ui_state::layout_value() = 0;
                                    int32_t v288 = call(f_0012E870, 0x270A20, 0x258, 0x40FCA0 /* "HotKey" */);
                                    int32_t v300 = call(f_00278D60, 0x270A4C, v288, i32(i32(frame.sp + 0x38) + 0xC), u16(i32(frame.sp + 0x38) + 0x10), i32(i32(frame.sp + 0x38) + 8));
                                    call(f_0027B9F0, 0x270A60, i32(frame.sp + 0x30), v300, -1);
                                    ui_state::layout_value() = -1;
                                } else if (v213 >= 7) {
                                    if (v213 == 8) {
                                        int32_t v248 = i32(i32(frame.sp + 0x38) + 0xC);
                                        if (v248 == 1) {
                                            call(f_00278F38, 0x270AE4, i32(frame.sp + 0x30), i32(i32(frame.sp + 0x38) + 8));
                                        } else if (v248 == 0) {
                                            call(f_00278F68, 0x270AC8, i32(frame.sp + 0x30), i32(i32(frame.sp + 0x38) + 8));
                                        } else if (v248 == 2) {
                                            call(f_00278F08, 0x270B00, i32(frame.sp + 0x30), i32(i32(frame.sp + 0x38) + 8));
                                        } else if (v248 == 3) {
                                            call(f_00278ED8, 0x270B1C, i32(frame.sp + 0x30), i32(i32(frame.sp + 0x38) + 8));
                                        } else {
                                            call(f_00331DF0, 0x270B3C, 0x4102D0 /* "UIMAP_FUNC: bad func %d" */, i32(i32(frame.sp + 0x38) + 0xC));
                                        }
                                    }
                                } else if (v213 == 5 && i32(i32(frame.sp + 0x38)) == 0) {
                                    ui_state::layout_value() = 0;
                                    int32_t v223 = call(f_0012E870, 0x270B78, 0x250, 0x40FEC0 /* "Custom" */);
                                    int32_t v235 = call(f_00278A98, 0x270BA4, v223, 0, 0, 0, 0, 0, i32(i32(frame.sp + 0x38) + 8));
                                    call(f_0027B9F0, 0x270BB8, i32(frame.sp + 0x30), v235, -1);
                                    ui_state::layout_value() = -1;
                                }
                                i32(frame.sp + 0x1C) = i32(frame.sp + 0x1C) + 1;
                            }
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(00270430, kDiffNoResult)

// MenuRun
// UiRunLayout
static void decomp_00270C10(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
#ifndef DECOMP_PARITY_TEST
    char lyt_name[64] = "";
    if (career_trace::enabled()) {
        career_trace::safe_cstr(career_trace::safe_u32(static_cast<uint32_t>(self)), lyt_name, sizeof(lyt_name));
        career_trace::log_ee("UiRunLayout:enter", 0x00270C10u, "layout=%s", lyt_name);
    }
#endif
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = d;
    i32(frame.sp + 0x10) = call(f_0012EA98, 0x270C38);
    i32(frame.sp + 0x14) = 0;
    call(f_00270430, 0x270C64, frame.sp + 0x18, i32(frame.sp), i32(frame.sp + 4), i32(frame.sp + 8), i32(frame.sp + 0xC), 0);
    call(f_00331BE0, 0x270C6C);
    call(f_0033C150, 0x270C74);
    i32(frame.sp + 0x1C) = i32(0x4A1838);
    call(f_0027E328, 0x270C90, i32(frame.sp + 0x18), 0);
    i32(0x4A1838) = i32(i32(frame.sp) + 8);
    call(f_00278F98, 0x270CB4, i32(frame.sp + 0x18), 0x26AA70);
    i32(frame.sp + 0x20) = call(f_002789B8, 0x270CC0, i32(frame.sp + 0x18));
    call(f_0027B8F8, 0x270CD0, i32(frame.sp + 0x18));
    i32(0x4A1838) = i32(frame.sp + 0x1C);
    i32(0x4A1848) = 0;
    call(f_0026D568, 0x270CF0, i32(frame.sp));
    i32(frame.sp + 0x24) = call(f_0012EA98, 0x270CF8);
    if (i32(frame.sp + 0x24) != i32(frame.sp + 0x10)) call(f_00331E48, 0x270D2C, 0x4102E8 /* "UIDoMappedDialog overlap %s, %d != %d" */, i32(i32(frame.sp)), i32(frame.sp + 0x24), i32(frame.sp + 0x10));
#ifndef DECOMP_PARITY_TEST
    if (career_trace::enabled()) {
        career_trace::log_ee("UiRunLayout:exit", 0x00270C10u, "layout=%s ret=%d", lyt_name, i32(frame.sp + 0x20));
    }
#endif
    return ret(i32(frame.sp + 0x20));
}
DECOMP_PORT_INSIDE(00270C10, 0)

// LayoutOpenKept
static void decomp_00270D58(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    int32_t v6 = i32(frame.sp);
    uint64_t v10 = u64(v6 + 8);
    int32_t v11 = i32(v6 + 0x10);
    u64(0x4A1960) = u64(v6);
    u64(0x4A1968) = v10;
    i32(0x4A1970) = v11;
    i32(frame.sp + 4) = 0;
    call(f_00270430, 0x270DCC, frame.sp + 4, 0x4A1960, 0, 0, 1, 1);
    return ret(i32(frame.sp + 4));
}
DECOMP_PORT(00270D58, 0)

// LayoutCloseKept
static void decomp_00270DF8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    if (i32(frame.sp) != 0) call(f_0027D140, 0x270E28, i32(frame.sp), 3);
    call(f_0026D568, 0x270E40, 0x4A1960);
    return ret(call(f_003A5FD0, 0x270E58, 0x4A1960, 0, 0x14));
}
DECOMP_PORT(00270DF8, 0)

// UiFocusedWindowValue
static void decomp_00270E70(void) {
    Frame frame(0x20);
    int32_t v5 = call(f_0027FB88, 0x270E88);
    return ret(i32(v5));
}
DECOMP_PORT(00270E70, 0)

// UiWindowDraw
static void decomp_00270EB0(void) {
    Frame frame(0x20);
    return ret(call(f_0027FB58, 0x270EC8));
}
DECOMP_PORT(00270EB0, 0)

// UiWindowFocusFirst
static void decomp_00270EE0(void) {
    Frame frame(0x20);
    return ret(call(f_0027B8E0, 0x270EF8));
}
DECOMP_PORT(00270EE0, 0)

// LayoutLoad
static void decomp_00270F10(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    i32(frame.sp + 0x10) = call(f_00132638, 0x270F50, i32(frame.sp), 0x4C415954, frame.sp + 4, frame.sp + 0xC, 0, frame.sp + 8);
    if (i32(frame.sp + 0x10) == 0) {
        call(f_00331DF0, 0x271000, 0x410338 /* "Can't get layout %s" */, i32(frame.sp));
    } else {
        if (i32(frame.sp + 4) != 5) call(f_00331DF0, 0x270F8C, 0x410310 /* "Wrong layout version in %s: %x != %x" */, i32(frame.sp), i32(frame.sp + 4), 5);
        if (i32(frame.sp + 8) != 0) {
            i32(i32(frame.sp + 0x10) + 0x64) = i32(frame.sp + 0x10) + 0x68;
            i32(frame.sp + 0x14) = i32(i32(frame.sp + 0x10) + 0x64);
            for (;;) {
                if (i32(i32(frame.sp + 0x14)) == 0) break;
                i32(frame.sp + 0x14) = i32(frame.sp + 0x14) + 0x134;
            }
        }
    }
    return ret(i32(frame.sp + 0x10));
}
DECOMP_PORT(00270F10, 0)

// LayoutFree
static void decomp_00271028(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    return ret(call(f_00132548, 0x271048, i32(frame.sp)));
}
DECOMP_PORT(00271028, kDiffNoResult)

// LayoutSave
static void decomp_00271060(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v55;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = call(f_0032EF80, 0x271084, i32(frame.sp + 4));
    if (i32(frame.sp + 8) == -1) {
        call(f_00331E48, 0x271190, 0x410350 /* "Can't write %s" */, i32(frame.sp + 4));
        v55 = 0;
    } else {
        i32(frame.sp + 0x10) = 0x52455330;
        i32(frame.sp + 0x14) = 0x4C415954;
        i32(frame.sp + 0x18) = 5;
        i32(frame.sp + 0x20) = 0;
        i32(frame.sp + 0x24) = 0x4D474921;
        call(f_00330268, 0x2710E0, i32(frame.sp + 8), frame.sp + 0x10, 0xC);
        call(f_00330268, 0x2710F8, i32(frame.sp + 8), frame.sp + 0x20, 8);
        call(f_00330268, 0x27110C, i32(frame.sp + 8), i32(frame.sp), 0x68);
        i32(frame.sp + 0x30) = i32(i32(frame.sp) + 0x64);
        for (;;) {
            call(f_00330268, 0x27112C, i32(frame.sp + 8), i32(frame.sp + 0x30), 0x134);
            if (i32(i32(frame.sp + 0x30)) == 0) {
                call(f_00330790, 0x271168, frame.sp + 8);
                v55 = 1;
                break;
            }
            i32(frame.sp + 0x30) = i32(frame.sp + 0x30) + 0x134;
        }
    }
    return ret(v55);
}
DECOMP_PORT(00271060, 0)

// LayoutRead
static void decomp_002711B8(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v83;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = call(f_0032F118, 0x2711DC, i32(frame.sp + 4));
    if (i32(frame.sp + 8) == -1) {
        call(f_00331E48, 0x271370, 0x410350 /* "Can't write %s" */, i32(frame.sp + 4));
        v83 = 0;
    } else {
        i32(frame.sp + 0xC) = 0;
        call(f_003A5E1C, 0x271210, frame.sp + 0x30, i32(frame.sp), 0x68);
        if (call(f_00330390, 0x271228, i32(frame.sp + 8), frame.sp + 0x10, 0xC) != 0 && i32(frame.sp + 0x14) == 0x4C415954 && i32(frame.sp + 0x18) == 5 && call(f_00330390, 0x27126C, i32(frame.sp + 8), frame.sp + 0x20, 8) != 0 && call(f_00330390, 0x27128C, i32(frame.sp + 8), frame.sp + 0x30, 0x68) != 0) {
            i32(frame.sp + 0x94) = i32(i32(frame.sp) + 0x64);
            i32(frame.sp + 0xA0) = i32(i32(frame.sp) + 0x64);
            for (;;) {
                call(f_003305A8, 0x2712C4, i32(frame.sp + 8), i32(frame.sp + 0xA0), 0x134);
                if (i32(i32(frame.sp + 0xA0)) == 0) {
                    i32(frame.sp + 0xC) = 1;
                    call(f_003A5E1C, 0x271318, i32(frame.sp), frame.sp + 0x30, 0x68);
                    break;
                }
                i32(frame.sp + 0xA0) = i32(frame.sp + 0xA0) + 0x134;
            }
        } else {
            call(f_00331E48, 0x271334, 0x410360 /* "Corrupt layout %s" */, i32(frame.sp + 4));
        }
        call(f_00330790, 0x271344, frame.sp + 8);
        v83 = i32(frame.sp + 0xC);
    }
    return ret(v83);
}
DECOMP_PORT(002711B8, 0)

// UIGroupIsVisible
static void decomp_00271398(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = call(f_0027F920, 0x2713B8);
    if (i32(frame.sp + 8) == 0) {
        call(f_00331DF0, 0x2713F4, 0x410378 /* "UIGroupIsVisible(): No active window" */);
    } else {
        i32(frame.sp + 4) = call(f_0027F930, 0x2713D8, i32(frame.sp + 8), i32(frame.sp));
    }
    return ret(i32(frame.sp + 4));
}
DECOMP_PORT(00271398, 0)

// UIHideGroup
static void decomp_00271420(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = call(f_0027F920, 0x27143C);
    if (i32(frame.sp + 4) == 0) {
        v13 = call(f_00331DF0, 0x271478, 0x4103A0 /* "UIHideGroup(): No active window" */);
    } else {
        v13 = call(f_0027B9B8, 0x271460, i32(frame.sp + 4), i32(frame.sp), Num(0.0f));
    }
    return ret(v13);
}
DECOMP_PORT(00271420, 0)

// UIShowGroup
static void decomp_00271490(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = call(f_0027F920, 0x2714AC);
    if (i32(frame.sp + 4) == 0) {
        v13 = call(f_00331DF0, 0x2714E8, 0x4103C0 /* "UIShowGroup(): No active window" */);
    } else {
        v13 = call(f_0027B9C0, 0x2714D0, i32(frame.sp + 4), i32(frame.sp), Num(0.0f));
    }
    return ret(v13);
}
DECOMP_PORT(00271490, 0)

// UIDisableGroup
static void decomp_00271500(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v12;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = call(f_0027F920, 0x27151C);
    if (i32(frame.sp + 4) == 0) {
        v12 = call(f_00331DF0, 0x271554, 0x4103E0 /* "UIDisableGroup(): No active window" */);
    } else {
        v12 = call(f_0027B9D0, 0x27153C, i32(frame.sp + 4), i32(frame.sp));
    }
    return ret(v12);
}
DECOMP_PORT(00271500, 0)

// UIEnableGroup
static void decomp_00271570(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v12;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = call(f_0027F920, 0x27158C);
    if (i32(frame.sp + 4) == 0) {
        v12 = call(f_00331DF0, 0x2715C4, 0x410408 /* "UIEnableGroup(): No active window" */);
    } else {
        v12 = call(f_0027B9C8, 0x2715AC, i32(frame.sp + 4), i32(frame.sp));
    }
    return ret(v12);
}
DECOMP_PORT(00271570, 0)

// UIMoveGroup
static void decomp_002715E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v16;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = call(f_0027F920, 0x271604);
    if (i32(frame.sp + 0xC) == 0) {
        v16 = call(f_00331DF0, 0x271644, 0x410430 /* "UIMoveGroup(): No active window" */);
    } else {
        v16 = call(f_0027B9D8, 0x27162C, i32(frame.sp + 0xC), i32(frame.sp), i32(frame.sp + 4), i32(frame.sp + 8));
    }
    return ret(v16);
}
DECOMP_PORT(002715E0, kDiffNoResult)

// UIUnfocus
static void decomp_00271660(void) {
    Frame frame(0x30);
    int32_t v10;
    i32(frame.sp) = call(f_0027F920, 0x271678);
    if (i32(frame.sp) == 0) {
        v10 = call(f_00331DF0, 0x2716AC, 0x410450 /* "UIUnfocus(): No active window" */);
    } else {
        v10 = call(f_0027B9E0, 0x271694, i32(frame.sp));
    }
    return ret(v10);
}
DECOMP_PORT(00271660, 0)

// UIRefocus
static void decomp_002716C8(void) {
    Frame frame(0x30);
    int32_t v10;
    i32(frame.sp) = call(f_0027F920, 0x2716E0);
    if (i32(frame.sp) == 0) {
        v10 = call(f_00331DF0, 0x271714, 0x410470 /* "UIRefocus(): No active window" */);
    } else {
        v10 = call(f_0027B9E8, 0x2716FC, i32(frame.sp));
    }
    return ret(v10);
}
DECOMP_PORT(002716C8, 0)

// UIPressKey
static void decomp_00271730(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i16(frame.sp) = self;
    i32(frame.sp + 4) = call(f_0027F920, 0x271750);
    return ret(call(f_0027F2D0, 0x271768, i32(frame.sp + 4), u16(frame.sp)));
}
DECOMP_PORT(00271730, 0)

// UIUpdateAnimeContext
static void decomp_00271790(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = call(f_0027F920, 0x2717B0);
    if (i32(frame.sp + 8) == 0) {
        v14 = call(f_00331DF0, 0x2717EC, 0x410490 /* "UIUpdateAnimeContext: No active Window" */);
    } else {
        v14 = call(f_0027E4E0, 0x2717D4, i32(frame.sp + 8), i32(frame.sp), i32(frame.sp + 4));
    }
    return ret(v14);
}
DECOMP_PORT(00271790, kDiffNoResult)

// UISetMenuIndex
static void decomp_00271808(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v12;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = call(f_0027F920, 0x271824);
    if (i32(frame.sp + 4) == 0) {
        v12 = call(f_00331DF0, 0x27185C, 0x4104B8 /* "UISetMenuIndex: No active window" */);
    } else {
        v12 = call(f_0027D590, 0x271844, i32(frame.sp + 4), i32(frame.sp));
    }
    return ret(v12);
}
DECOMP_PORT(00271808, 0)

// UIGetMenuIndex
static void decomp_00271878(void) {
    Frame frame(0x30);
    int32_t v14;
    i32(frame.sp) = call(f_0027F920, 0x271890);
    if (i32(frame.sp) == 0) {
        call(f_00331DF0, 0x2718D4, 0x4104E0 /* "UIGetMenuIndex: No active window" */);
        v14 = 0;
    } else {
        v14 = call(f_0027EE08, 0x2718AC, i32(frame.sp));
    }
    return ret(v14);
}
DECOMP_PORT(00271878, 0)

// UiStepSeconds
static void decomp_002718F8(void) {
    // reads register 2 on entry: v10
    return ret_f(f32(0x4A183C));
}
DECOMP_PORT(002718F8, kDiffFloatRet)

// UiPlaySound
static void decomp_00271930(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    int32_t v6 = call(f_002393D0, 0x27194C);
    if (v6 != 0) {
        i32(0x3D73FC) = i32(0x3D73FC) + 1;
        if (i32(0x3D73FC) >= 4) i32(0x3D73FC) = 0;
        i32(frame.sp + 4) = i32(i32(0x3D73FC) * 4 + i32(frame.sp) * 0x18 + 0x4A1888);
        v6 = i32(frame.sp + 4);
        if (v6 != 0) {
            Num r33 = call_f(f_0023C0C0, 0x2719D4);
            call(f_002395E8, 0x271A04, i32(frame.sp + 4), Num(r33 * f32(i32(frame.sp) * 0x18 + 0x4A1884)));
            v6 = call(f_00239660, 0x271A10, i32(frame.sp + 4));
        }
    }
    return ret(v6);
}
DECOMP_PORT(00271930, kDiffNoResult)
