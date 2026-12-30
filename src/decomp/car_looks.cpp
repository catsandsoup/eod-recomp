// How a car looks: gauges, damage, glass, smoke and its parts (VisualCar).
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "visual_car_list.h"

extern "C" {
void f_001120D8(void), f_00119290(void), f_00120C80(void), f_00125388(void), f_00128AC0(void), f_0012A460(void), f_0012DC30(void);
void f_0012E870(void), f_0012F3C8(void), f_001326F8(void), f_00134D60(void), f_00134DD0(void), f_00137750(void), f_0013AE88(void);
void f_001766E8(void), f_001D4DC8(void), f_001D4E48(void), f_001D4EC8(void), f_001D4F48(void), f_001D9FD8(void), f_001DA018(void);
void f_00205BD8(void), f_00205EA0(void), f_00206738(void), f_002068C0(void), f_00206B60(void), f_002111D0(void), f_00211200(void);
void f_002112B8(void), f_002112E8(void), f_00211318(void), f_00211368(void), f_00211378(void), f_00211420(void), f_002114A8(void);
void f_00212DF0(void), f_00212E00(void), f_00212E20(void), f_00213140(void), f_00213270(void), f_00213578(void), f_00213E80(void);
void f_00213E88(void), f_00213F28(void), f_00213FE0(void), f_00217A50(void), f_00217C88(void), f_00217CE0(void), f_00217DF0(void);
void f_00218038(void), f_00218330(void), f_00218958(void), f_002189C8(void), f_00218E68(void), f_00219608(void), f_00219C48(void);
void f_0021A378(void), f_0021A3B0(void), f_0021ABF8(void), f_0021C3C8(void), f_0021C660(void), f_0021CDF8(void), f_0021D0B0(void);
void f_0021DC18(void), f_0021F228(void), f_0021FD90(void), f_00220698(void), f_002206F8(void), f_00220718(void), f_002214D8(void);
void f_002216B0(void), f_002266F8(void), f_00226700(void), f_00227950(void), f_00234E28(void), f_00235640(void), f_00235D98(void);
void f_002DCCE8(void), f_002DCE40(void), f_0030A5F8(void), f_0030A9F0(void), f_0032BC50(void), f_00331DF0(void), f_00331E48(void);
void f_00337718(void), f_0034B968(void), f_0034BDA8(void), f_0034BF78(void), f_0034CA18(void), f_0034CA70(void), f_0034CB18(void);
void f_0034CE78(void), f_0034CEF0(void), f_0034D060(void), f_0034D988(void), f_0034DB70(void), f_0034DEC0(void), f_0034DFE0(void);
void f_0034E530(void), f_0034E880(void), f_0034F570(void), f_0034F5A0(void), f_0034F620(void), f_0034F710(void), f_0034F760(void);
void f_0034F888(void), f_0034F928(void), f_0034FA48(void), f_0034FA98(void), f_0034FC68(void), f_00351320(void), f_00353470(void);
void f_00355290(void), f_0035DF10(void), f_00361708(void), f_00361BC8(void), f_0039BB28(void), f_0039BD68(void), f_0039C628(void);
void f_0039C750(void), f_003A5FD0(void), f_003A7068(void), f_003A70E0(void), f_003A74B8(void), f_003A778C(void), f_003A7E30(void);
}

using namespace decomp_lang;

static void decomp_00217A50(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    i32(self + 0x50) = e;
    int32_t v33 = call_at(i32(i32(b) + 0xC), 0x217AB8, b, d, c, d, e, x0, x1);
    if (v33 != 0) {
        int32_t v40 = i32(i32(b) + 0x14);
        f32(frame.sp + 0x20) = 0.0f;
        f32(frame.sp + 0x24) = 0.0f;
        int32_t v42 = call_at(v40, 0x217AE4, b, d);
        if (call(f_003A70E0, 0x217AFC, v42, 0x406EF8 /* "%f, %f" */, frame.sp + 0x20, frame.sp + 0x24) != 2) call(f_00331DF0, 0x217B14, 0x406F00 /* "%s: bad format" */, d);
        i32(self) = call(f_00205BD8, 0x217B28, c, d, -1);
        i32(self + 0x4C) = 0;
        for (;;) {
            call(f_003A7068, 0x217B58, frame.sp, 0x406F10 /* "%s%d" */, d, i32(self + 0x4C) + 1);
            if (call_at(i32(i32(b) + 0xC), 0x217B6C, b, frame.sp) == 0) break;
            int32_t v92 = i32(self + 0x4C);
            int32_t v93 = i32(b);
            f32(frame.sp + 0x28) = 0.0f;
            int32_t v97 = i32(v93 + 0x14);
            int32_t v98 = self + v92 * 8 + 0xC;
            f32(frame.sp + 0x2C) = 0.0f;
            int32_t v100 = call_at(v97, 0x217B9C, b, frame.sp, v93);
            if (call(f_003A70E0, 0x217BB4, v100, 0x406F18 /* "%f %f,%f" */, v98, frame.sp + 0x28, frame.sp + 0x2C) != 3) call(f_00331DF0, 0x217BC4, 0x406F28 /* "gauge %s: bad format" */, frame.sp);
            Num r127 = call_f(f_0039C628, 0x217BE0, Num(f32(frame.sp + 0x28) - f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24) - f32(frame.sp + 0x2C)));
            Num r129 = f32(v98);
            int32_t v130 = i32(self + 0x4C);
            f32(v98 + 4) = r127;
            i32(self + 0x4C) = v130 + 1;
            f32(v98) = r129 * (x0 - x1) + x1;
            if (v130 + 1 >= 8) break;
        }
        int32_t v135 = i32(self + 0x4C);
        if (v135 < 2) {
            call(f_00331DF0, 0x217C28, 0x406F40 /* "gauge %s: pair_count < 2" */, d);
            v135 = i32(self + 0x4C);
        }
        f32(self + 4) = f32(self + 0xC);
        v33 = self + v135 * 8 + 4;
        f32(self + 8) = f32(v33);
    } else {
        i32(self) = 0;
    }
    return ret(v33);
}
DECOMP_PORT(00217A50, kDiffNoResult)

static void decomp_00217C88(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call(f_00205EA0, 0x217CB0, v7);
    int32_t v13 = b & 1;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00217C88, kDiffNoResult)

static void decomp_00217CE0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v34;
    int32_t v35;
    Num r37;
    Num r38;
    int32_t v7;
    int32_t v11;
    int32_t v15;
    Num r18;
    int32_t v21;
    int32_t v26;
    v7 = i32(self);
    if (v7 == 0) return ret(v7);
    v11 = 0;
    v15 = i32(self + 0x4C);
    r18 = max(f32(self + 4), min(f32(i32(self + 0x50)), f32(self + 8)));
    if (v15 - 2 > 0) {
        v21 = v11 * 8;
        if (r18 < f32(self + 0x14)) goto L217D78;
        v11 = 1;
        for (;;) {
            v26 = v11 + 1;
            if (v11 >= v15 - 2 || r18 < f32(self + v26 * 8 + 0xC)) break;
            v11 = v26;
        }
    }
    v21 = v11 * 8;
L217D78:
    v34 = self + v21 + 0x14;
    v35 = self + v21 + 0xC;
    r37 = f32(v35);
    r38 = f32(v35 + 4);
    call(f_00206738, 0x217DBC, i32(self), Num(-((r18 - r37) / (f32(v34) - r37) * (f32(v34 + 4) - r38) + r38)));
    return tail(frame, f_002068C0, i32(self), b);
}
DECOMP_PORT(00217CE0, kDiffNoResult)

// VisualCarInit
static void decomp_00217DF0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v40;
    call(f_00213F28, 0x217E20, self);
    int32_t v19 = i32(b + 0xE0);
    i32(self + 0x298) = 0;
    i32(self) = 0x407568;
    i32(self + 0x2E8) = 0;
    i32(self + 0x2EC) = 0;
    i32(self + 0x33C) = 0;
    i32(self + 0x340) = 0;
    i32(self + 0x390) = 0;
    i32(self + 0x394) = 0;
    i32(self + 0x3E4) = 0;
    i32(self + 0x3E8) = 0;
    i32(self + 0x438) = 0;
    i32(self + 0x43C) = 0;
    i32(self + 0x48C) = 0;
    i32(self + 0x490) = 0;
    i32(self + 0x4E0) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x40) = v19;
    if (v19 == 0) {
        int32_t v24 = call(f_001120D8, 0x217E84, 0x406F70 /* "gfx" */, 1);
        if (v24 == 0) {
            v40 = to_int(call_f(f_0013AE88, 0x217EC0) * 0.025f);
        } else {
            int32_t v34 = call_at(i32(i32(v24) + 0x20), 0x217EA4, v24, 0x406F78 /* "night_lights_cnt" */, 0x14);
            v40 = 5 < v34 ? v34 : 5;
        }
        f32(0x3D1C8C) = call_f(f_0013AE88, 0x217EE4) / to_float(v40);
    }
    call(f_003A778C, 0x217F10, self + 0x54, c + 0x44);
    int32_t v66 = call(f_002DCE40, 0x217F20, self + 0x54);
    i32(self + 0x290) = 0;
    i32(self + 0x294) = 0;
    call(f_00213270, 0x217F3C, i32(b + 0xE0), 0, c);
    int32_t v77 = i32(c);
    i32(self + 0x55C) = -1;
    int32_t v86 = i32(c + 0x68);
    int32_t v87 = 0;
    i32(self + 0x544) = v77 == 0x53;
    f32(self + 0x558) = 1.0f;
    i32(self + 0x21C) = self + 0xB4;
    i32(self + 0x220) = self + 0xF8;
    i32(self + 0x224) = self + 0x1F8;
    f32(self + 0x554) = 1.0f;
    if (v86 >= 0) v87 = i32(b + 0xE0);
    call(f_0021ABF8, 0x217FA4, self, c + 0x44, i32(c + 0x6C), v66, v87);
    call(f_0021C3C8, 0x217FB0, self, v66);
    int32_t v100 = i32(self + 0x40);
    i32(self + 0x288) = 0;
    i32(b + 0xE4) = i32(self + 0x78);
    i32(self + 0x28C) = 0;
    eod_visual_car_register(static_cast<uint32_t>(v100 * 4 + 0x3D1C90), static_cast<uint32_t>(self));
    call(f_00213578, 0x217FE4, self, b);
    call(f_002DCCE8, 0x217FEC, v66);
    int32_t v116 = i32(b);
    i32(self + 0x540) = 1;
    if (v116 == 0x50434152) call(f_00137750, 0x218010, 1, 0x406F90 /* "draw_player_wheel" */, self + 0x540);
    return ret(self);
}
DECOMP_PORT(00217DF0, 0)

static void decomp_00218038(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v31;
    int32_t v35;
    int32_t v41;
    int32_t v42;
    int32_t v44;
    int32_t v45;
    int32_t v46;
    int32_t v58;
    int32_t v16 = i32(self + 0x4FC);
    i32(frame.sp) = b;
    i32(self) = 0x407568;
    call(f_00351320, 0x218080, v16);
    call(f_00351320, 0x218088, i32(self + 0x50C));
    if (i32(self + 0x648) == 0) {
        v35 = i32(self + 0x1F8);
    } else {
        int32_t v26 = i32(self + 0x638);
        if (v26 == -1) {
            v31 = i32(self + 0x63C);
        } else {
            call(f_0034B968, 0x2180AC, v26);
            i32(self + 0x638) = -1;
            v31 = i32(self + 0x63C);
        }
        if (v31 == -1) {
            v35 = i32(self + 0x1F8);
        } else {
            call(f_00351320, 0x2180C4, v31);
            i32(self + 0x63C) = -1;
            v35 = i32(self + 0x1F8);
        }
    }
    int32_t i = 0;
    if (v35 <= 0) {
        v41 = self + 0x5E8;
        i32(frame.sp + 8) = self + 0x340;
        v42 = self + 0x490;
        v44 = self + 0x43C;
        i32(frame.sp + 4) = self + 0x2EC;
        v45 = self + 0x3E8;
        v46 = self + 0x394;
        i32(frame.sp + 0xC) = self + 0x298;
        v58 = i32(self + 0x5E0);
    } else {
        i32(frame.sp + 8) = self + 0x340;
        v41 = self + 0x5E8;
        i32(frame.sp + 4) = self + 0x2EC;
        v42 = self + 0x490;
        v44 = self + 0x43C;
        i32(frame.sp + 0xC) = self + 0x298;
        v45 = self + 0x3E8;
        v46 = self + 0x394;
        int32_t v47 = i * 4;
        for (;;) {
            ++i;
            i32(self + v47 + 0xB4) = -1;
            call(f_0034B968, 0x21812C, i32(self + v47 + 0x74));
            v47 = i * 4;
            if (i >= i32(self + 0x1F8)) {
                v58 = i32(self + 0x5E0);
                break;
            }
        }
    }
    int32_t j = 0;
    if (v58 > 0) {
        int32_t v64 = j * 8;
        for (;;) {
            ++j;
            call(f_0034B968, 0x218198, i32(self + v64 + 0x560));
            v64 = j * 8;
            if (j >= i32(self + 0x5E0)) break;
        }
    }
    int32_t v73 = i32(self + 0xF4);
    if (v73 != -1) call(f_0034B968, 0x2181C0, v73);
    call(f_0034B968, 0x2181C8, i32(self + 0x228));
    call(f_00205EA0, 0x2181D0, i32(self + 0x22C));
    call(f_00205EA0, 0x2181D8, i32(self + 0x238));
    call(f_00205EA0, 0x2181E0, i32(self + 0x230));
    call(f_00205EA0, 0x2181E8, i32(self + 0x234));
    call(f_00235640, 0x2181F0, i32(self + 0x23C));
    int32_t v102 = i32(self + 0x26C);
    if (v102 != -1) call(f_0034B968, 0x218204, v102);
    call(f_0034B968, 0x21820C, i32(self + 0x264));
    call(f_0034B968, 0x218214, i32(self + 0x268));
    call(f_0034B968, 0x21821C, i32(self + 0x240));
    call(f_0034B968, 0x218224, i32(self + 0x244));
    call(f_0034B968, 0x21822C, i32(self + 0x248));
    call(f_0034B968, 0x218234, i32(self + 0x24C));
    call(f_0034B968, 0x21823C, i32(self + 0x250));
    call(f_0034B968, 0x218244, i32(self + 0x254));
    call(f_0021F228, 0x21824C, i32(v41));
    i32(v41) = 0;
    call(f_0021F228, 0x218258, i32(v41 + 4));
    i32(v41 + 4) = 0;
    call(f_0021F228, 0x218264, i32(v41 + 8));
    i32(v41 + 8) = 0;
    call(f_0021F228, 0x218270, i32(v41 + 0xC));
    i32(v41 + 0xC) = 0;
    int32_t v157 = i32(self + 0x53C);
    eod_visual_car_unregister(static_cast<uint32_t>(i32(self + 0x40) * 4 + 0x3D1C90), static_cast<uint32_t>(self));
    if (v157 != 0) call(f_0021D0B0, 0x21829C, v157, 3);
    call(f_00217C88, 0x2182AC, v42, 2);
    call(f_00217C88, 0x2182B8, v44, 2);
    call(f_00217C88, 0x2182C4, v45, 2);
    call(f_00217C88, 0x2182D0, v46, 2);
    call(f_00217C88, 0x2182DC, i32(frame.sp + 8), 2);
    call(f_00217C88, 0x2182E8, i32(frame.sp + 4), 2);
    call(f_00217C88, 0x2182F4, i32(frame.sp + 0xC), 2);
    return tail(frame, f_00213FE0, self, i32(frame.sp));
}
DECOMP_PORT(00218038, 0)

static void decomp_00218330(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r153;
    if (self != c && self != b) {
        f32(self) = f32(b) * f32(c) + f32(b + 0xC) * f32(c + 4) + f32(b + 0x18) * f32(c + 8);
        f32(self + 0xC) = f32(b) * f32(c + 0xC) + f32(b + 0xC) * f32(c + 0x10) + f32(b + 0x18) * f32(c + 0x14);
        f32(self + 0x18) = f32(b) * f32(c + 0x18) + f32(b + 0xC) * f32(c + 0x1C) + f32(b + 0x18) * f32(c + 0x20);
        f32(self + 4) = f32(b + 4) * f32(c) + f32(b + 0x10) * f32(c + 4) + f32(b + 0x1C) * f32(c + 8);
        f32(self + 0x10) = f32(b + 4) * f32(c + 0xC) + f32(b + 0x10) * f32(c + 0x10) + f32(b + 0x1C) * f32(c + 0x14);
        f32(self + 0x1C) = f32(b + 4) * f32(c + 0x18) + f32(b + 0x10) * f32(c + 0x1C) + f32(b + 0x1C) * f32(c + 0x20);
        f32(self + 8) = f32(b + 8) * f32(c) + f32(b + 0x14) * f32(c + 4) + f32(b + 0x20) * f32(c + 8);
        f32(self + 0x14) = f32(b + 8) * f32(c + 0xC) + f32(b + 0x14) * f32(c + 0x10) + f32(b + 0x20) * f32(c + 0x14);
        f32(self + 0x20) = f32(b + 8) * f32(c + 0x18) + f32(b + 0x14) * f32(c + 0x1C) + f32(b + 0x20) * f32(c + 0x20);
    } else {
        Num r86 = f32(b + 0xC);
        Num r87 = f32(b + 0x18);
        Num r88 = f32(b);
        Num r89 = f32(c);
        Num r90 = f32(c + 4);
        Num r91 = f32(c + 8);
        Num r92 = f32(c + 0xC);
        Num r96 = f32(c + 0x10);
        Num r97 = f32(c + 0x14);
        Num r98 = f32(c + 0x18);
        Num r102 = f32(c + 0x1C);
        Num r103 = f32(c + 0x20);
        Num r107 = f32(b + 4);
        Num r108 = f32(b + 0x10);
        Num r109 = f32(b + 0x1C);
        Num r110 = f32(b + 8);
        Num r114 = f32(b + 0x14);
        Num r118 = f32(b + 0x20);
        f32(self) = r88 * r89 + r86 * r90 + r87 * r91;
        f32(self + 0xC) = r88 * r92 + r86 * r96 + r87 * r97;
        f32(self + 0x18) = r88 * r98 + r86 * r102 + r87 * r103;
        f32(self + 4) = r107 * r89 + r108 * r90 + r109 * r91;
        f32(self + 0x10) = r107 * r92 + r108 * r96 + r109 * r97;
        f32(self + 0x1C) = r107 * r98 + r108 * r102 + r109 * r103;
        f32(self + 8) = r110 * r89 + r114 * r90 + r118 * r91;
        f32(self + 0x14) = r110 * r92 + r114 * r96 + r118 * r97;
        f32(self + 0x20) = r110 * r98 + r114 * r102 + r118 * r103;
    }
    if (frame.sp != c + 0x24) {
        Num r154 = f32(c + 0x24);
        Num r155 = f32(c + 0x28);
        Num r156 = f32(c + 0x2C);
        Num r164 = f32(b + 4);
        Num r165 = f32(b + 0x10);
        Num r166 = f32(b + 0x1C);
        r153 = r154 * f32(b + 8) + r155 * f32(b + 0x14) + r156 * f32(b + 0x20);
        f32(frame.sp) = r154 * f32(b) + r155 * f32(b + 0xC) + r156 * f32(b + 0x18);
        f32(frame.sp + 4) = r154 * r164 + r155 * r165 + r156 * r166;
    } else {
        Num r135 = f32(frame.sp);
        Num r136 = f32(frame.sp + 4);
        Num r137 = f32(frame.sp + 8);
        Num r142 = f32(b + 4);
        Num r143 = f32(b + 0x1C);
        Num r144 = f32(b + 0x10);
        r153 = r135 * f32(b + 8) + r136 * f32(b + 0x14) + r137 * f32(b + 0x20);
        f32(frame.sp) = r135 * f32(b) + r136 * f32(b + 0xC) + r137 * f32(b + 0x18);
        f32(frame.sp + 4) = r135 * r142 + r136 * r144 + r137 * r143;
    }
    f32(frame.sp + 8) = r153;
    Num r179 = f32(frame.sp + 4);
    f32(self + 0x24) = f32(b + 0x24) + f32(frame.sp);
    f32(self + 0x28) = f32(b + 0x28) + r179;
    f32(self + 0x2C) = f32(b + 0x2C) + f32(frame.sp + 8);
    if (frame.sp != c + 0x24) {
        Num r207 = f32(c + 0x2C);
        Num r208 = f32(c + 0x28);
        Num r209 = f32(c + 0x24);
        Num r218 = f32(self + 4);
        Num r219 = f32(self + 0x1C);
        Num r221 = f32(self + 0x10);
        Num r225 = f32(self + 8);
        Num r226 = f32(self + 0x14);
        Num r227 = f32(self + 0x20);
        f32(frame.sp) = r209 * f32(self) + r208 * f32(self + 0xC) + r207 * f32(self + 0x18);
        f32(frame.sp + 4) = r209 * r218 + r208 * r221 + r207 * r219;
        f32(frame.sp + 8) = r209 * r225 + r208 * r226 + r207 * r227;
    } else {
        Num r188 = f32(frame.sp);
        Num r189 = f32(frame.sp + 4);
        Num r190 = f32(frame.sp + 8);
        Num r195 = f32(self + 4);
        Num r196 = f32(self + 0x1C);
        Num r197 = f32(self + 0x10);
        Num r201 = f32(self + 8);
        Num r202 = f32(self + 0x14);
        Num r203 = f32(self + 0x20);
        f32(frame.sp) = r188 * f32(self) + r189 * f32(self + 0xC) + r190 * f32(self + 0x18);
        f32(frame.sp + 4) = r188 * r195 + r189 * r197 + r190 * r196;
        f32(frame.sp + 8) = r188 * r201 + r189 * r202 + r190 * r203;
    }
    Num r233 = f32(frame.sp + 4);
    f32(self + 0x24) = f32(self + 0x24) - f32(frame.sp);
    f32(self + 0x28) = f32(self + 0x28) - r233;
    f32(self + 0x2C) = f32(self + 0x2C) - f32(frame.sp + 8);
    return ret(b + 0x24);
}
DECOMP_PORT(00218330, 0)

static void decomp_00218798(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r15 = call_f(f_0039BB28, 0x2187C0, x0);
    Num r20 = call_f(f_0039BD68, 0x2187CC, x0);
    f32(frame.sp + 0x20) = r15;
    f32(frame.sp + 0x10) = r15;
    f32(frame.sp) = 1.0f;
    f32(frame.sp + 0x1C) = -r20;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x14) = r20;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x24) = 0;
    f32(frame.sp + 0x2C) = 0.834f;
    f32(frame.sp + 0x28) = 0.802f;
    return ret(call(f_00218330, 0x218834, self, b, frame.sp));
}
DECOMP_PORT(00218798, 0)

static void decomp_00218850(void) {
    Frame frame(0x70);
    const Num x0 = arg_f(0);
    int32_t v8 = call(f_00211368, 0x21886C);
    int32_t v25 = call(f_00211420, 0x218874) + v8 * 0xE4 + 4;
    Num r28 = call_f(f_0039C750, 0x2188A0, Num(x0 / f32(0x3D1C8C)), Num(1.0f));
    Num r45 = f32(v25 + 0x60);
    Num r54 = r28 * 20.0f * ((r28 - 1.0f) * (r28 - 0.5f)) * 0.78539824f;
    Num r55 = (1.0f - abs(r28 + r28 - 1.0f)) * 0.75f + 0.25f;
    f32(frame.sp + 4) = -r55;
    f32(frame.sp) = r45 * r55 * r54;
    f32(frame.sp + 8) = f32(v25 + 0x64) * r55 * r54;
    call(f_0034E880, 0x218938, frame.sp);
    return ret(call(f_002112E8, 0x218940, -1));
}
DECOMP_PORT(00218850, 0)

static void decomp_00218958(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v12 = 0;
    if (i32(i32(self + 0x54C) * 0x10 + i32(self + 0x220) + 8) != 0) v12 = (i32(i32(self + 0x3C) + 0x280) & 0x100) == 0;
    call(f_0034F570, 0x2189A0, Num(f32(self + 0x558)));
    call(f_0034F5A0, 0x2189A8, i32(self + 0x55C));
    return tail(frame, f_00235D98, i32(self + 0x23C), i32(self + 0x3C), v12);
}
DECOMP_PORT(00218958, kDiffNoResult)

// VisualCarSubmitModel
static void decomp_002189C8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    Num r63;
    int32_t v90;
    int32_t v123;
    int32_t v7 = 0;
    call(f_0034F570, 0x2189FC, Num(f32(self + 0x558)));
    call(f_0034F5A0, 0x218A04, i32(self + 0x55C));
    call(f_0021C660, 0x218A10);
    call(f_0034F760, 0x218A18);
    call(f_0034DFE0, 0x218A20, 0x80);
    if (i32(self + 0x200) > 0) {
        for (;;) {
            int32_t v36 = i32(self + 0x3C);
            int32_t i = 0;
            int32_t v44 = self + v7 * 0xC + 0x204;
            int32_t v45 = i32(v44);
            int32_t v52 = i32(v36 + 0x25C) & i32(v44 + 8);
            int32_t v55 = call(f_0034CA18, 0x218A70, 1, v36 + v45 * 0xC + 0x29C, i32(v44 + 4) - v45);
            int32_t v58 = i32(self + 0x3C);
            int32_t v60 = v58;
            int32_t v62 = v7 + 1;
            if (i32(v60 + 0xA28) <= 0) {
                r63 = f32(self + 0x548);
            } else {
                r63 = f32(self + 0x548);
                for (;;) {
                    int32_t v69 = v60 + i * 0x34 + 0xA2C;
                    int32_t v70 = i32(v69 + 0x30);
                    v60 = v58;
                    if ((v70 & v52) != 0) {
                        if (!(r63 < 30.0f)) {
                            call(f_0034BDA8, 0x218B18, i32(i32(self + 0x54C) * 4 + i32(self + 0x21C)), v69, v55, v70);
                            v90 = i32(v69 + 0x30);
                        } else {
                            call(f_0034DEC0, 0x218AD0, 0x400);
                            call(f_0034BDA8, 0x218AF4, i32(i32(self + 0x54C) * 4 + i32(self + 0x21C)), v69, v55, i32(v69 + 0x30));
                            v90 = i32(v69 + 0x30);
                        }
                        v58 = i32(self + 0x3C);
                        r63 = f32(self + 0x548);
                        v52 &= ~v90;
                        v60 = v58;
                    }
                    ++i;
                    if (i >= i32(v60 + 0xA28)) break;
                }
            }
            if (!(r63 < 30.0f)) {
                call(f_0034BDA8, 0x218BC0, i32(i32(self + 0x54C) * 4 + i32(self + 0x21C)), self + 4, v55, v52);
                v123 = i32(self + 0x200);
            } else {
                call(f_0034DEC0, 0x218B74, 0x400);
                call(f_0034BDA8, 0x218B98, i32(i32(self + 0x54C) * 4 + i32(self + 0x21C)), self + 4, v55, v52);
                v123 = i32(self + 0x200);
            }
            v7 = v62;
            if (v7 >= v123) break;
        }
    }
    call(f_0034F710, 0x218BDC);
    int32_t v139 = i32(self + 0xF4);
    if (v139 == -1) return ret(-1);
    return tail(frame, f_0034BF78, v139, self + 4);
}
DECOMP_PORT_INSIDE(002189C8, kDiffNoResult)

// VisualCarSubmitWheelsAndParts
static void decomp_00218C38(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v11;
    int32_t v13;
    int32_t v14;
    int32_t v19;
    int32_t i;
    int32_t v71;
    int32_t v72;
    int32_t v86;
    int32_t j;
    int32_t v93;
    int32_t v94;
    v9 = 0;
    v11 = 1;
    v13 = 1;
    v14 = call(f_002112B8, 0x218C6C, -1);
    v19 = 4;
    if ((uint32_t)v14 < (uint32_t)0xE) {
        if (v14 != 0 && v14 != 1 && v14 != 3) {
            if (v14 == 2) {
                v9 = 1;
                v19 = 2;
                goto L218D44;
            }
            if (v14 == 9) {
                if (i32(0x3CE980) != 0) goto L218CB8;
            } else {
                if (v14 == 0xA || v14 == 0xB || v14 == 0xC || v14 == 0xD) {
                    if (call(f_001D4F48, 0x218CCC) != 0) {
                        v13 = 0;
                        v11 = 0;
                    }
                    if (call(f_001D4E48, 0x218CE4) != 0) {
                        v11 = 1;
                        v9 = 1;
                    }
                }
            }
            if (v13 == 0) goto L218D44;
            goto L218CFC;
        }
L218CB8:
        v11 = 0;
L218D44:
        call(f_0034F570, 0x218D4C, Num(f32(self + 0x558)));
        call(f_0034F5A0, 0x218D54, i32(self + 0x55C));
        goto L218D54;
    }
L218CFC:
    if (call(f_00211378, 0x218D04) == 1) call(f_00353470, 0x218D2C, i32(self + 0x4FC), Num(1.0f), Num(0.01f));
    call(f_00218958, 0x218D34, self);
    call(f_002189C8, 0x218D3C, self);
L218D54:
    if (v9 == 0) {
        if (v11 != 0) {
            v86 = v9 < v19;
            if (i32(i32(self + 0x54C) * 0x10 + i32(self + 0x220) + 4) != 0) {
                j = 0;
                if (v86 != 0) {
                    for (;;) {
                        v93 = j * 0x5C;
                        v94 = j * 4;
                        ++j;
                        call(f_00220698, 0x218E04, i32(self + v94 + 0x5E8), Num(f32(i32(self + 0x3C) + v93 + 0xA4)));
                        if (j >= v19) break;
                    }
                }
            }
        }
    } else {
        i = 0;
        if (v19 != 0) {
            for (;;) {
                v71 = i * 0x5C;
                v72 = i * 4;
                ++i;
                call(f_002206F8, 0x218D94, i32(self + v72 + 0x5E8), Num(f32(i32(self + 0x3C) + v71 + 0xA4)));
                if (i >= v19) break;
            }
        }
    }
    if (v9 == 0 && i32(0x3D1C80) == 0) return ret(0x3D0000);
    return tail(frame, f_0021A378, self);
}
DECOMP_PORT_INSIDE(00218C38, kDiffNoResult)

static void decomp_00219560(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v22;
    if (call(f_002112B8, 0x21957C, -1) != 0 && (call(f_002112B8, 0x21958C, -1) != 9 || i32(0x3CE980) == 0)) {
        v22 = self;
        if (call(f_001D4DC8, 0x2195AC) == 0) return tail(frame, f_00219608, v22);
    }
    int32_t v24 = call(f_002112E8, 0x2195BC, -1);
    v22 = self;
    if (v24 == i32(self + 0x40)) {
        Num r34 = call_f(f_0034F570, 0x2195DC, Num(min(f32(self + 0x554), 1.0f)));
        call(f_00219C48, 0x2195E8, self);
        call(f_0034F570, 0x2195F0, r34);
        v22 = self;
    }
    return tail(frame, f_00219608, v22);
}
DECOMP_PORT(00219560, 0)

static void decomp_00219608(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x648);
    if (v11 != 0) {
        int32_t v14 = call(f_002112E8, 0x219640, -1);
        if (v14 == i32(self + 0x40)) {
            v11 = call(f_002112B8, 0x219654, -1);
            if (v11 == 0) return ret(v11);
        }
        v11 = call(f_001DA018, 0x219664, i32(self + 0x40));
        if (v11 != 0) {
            if (frame.sp + 0x24 != self + 0x620) {
                Num r51 = f32(self + 0x620);
                Num r60 = f32(self + 8);
                f32(frame.sp + 0x24) = r51 * f32(self + 4) + f32(self + 0x624) * f32(self + 0x10) + f32(self + 0x628) * f32(self + 0x1C);
                Num r68 = f32(self + 0xC);
                f32(frame.sp + 0x28) = r51 * r60 + f32(self + 0x624) * f32(self + 0x14) + f32(self + 0x628) * f32(self + 0x20);
                f32(frame.sp + 0x2C) = r51 * r68 + f32(self + 0x624) * f32(self + 0x18) + f32(self + 0x628) * f32(self + 0x24);
            } else {
                Num r30 = f32(self + 0x620);
                Num r31 = f32(frame.sp + 0x28);
                Num r32 = f32(frame.sp + 0x2C);
                Num r39 = f32(self + 0xC);
                Num r40 = f32(self + 0x18);
                Num r41 = f32(self + 0x24);
                Num r42 = f32(self + 0x10);
                Num r46 = f32(self + 0x1C);
                Num r47 = f32(self + 4);
                f32(frame.sp + 0x28) = r30 * f32(self + 8) + r31 * f32(self + 0x14) + r32 * f32(self + 0x20);
                f32(self + 0x620) = r30 * r47 + r31 * r42 + r32 * r46;
                f32(frame.sp + 0x2C) = r30 * r39 + r31 * r40 + r32 * r41;
            }
            f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(self + 0x28);
            f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(self + 0x2C);
            f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(self + 0x30);
            if (frame.sp != self + 0x5FC && frame.sp != self + 4) {
                Num r86 = f32(self + 0x1C);
                Num r87 = f32(self + 4);
                Num r88 = f32(self + 0x5FC);
                Num r89 = f32(self + 0x10);
                Num r92 = f32(self + 8);
                f32(frame.sp) = r87 * r88 + r89 * f32(self + 0x600) + r86 * f32(self + 0x604);
                Num r99 = f32(self + 0x14);
                Num r103 = f32(self + 0x20);
                f32(frame.sp + 0xC) = r87 * f32(self + 0x608) + r89 * f32(self + 0x60C) + r86 * f32(self + 0x610);
                Num r107 = f32(self + 0x24);
                Num r111 = f32(self + 0xC);
                f32(frame.sp + 0x18) = r87 * f32(self + 0x614) + r89 * f32(self + 0x618) + r86 * f32(self + 0x61C);
                Num r114 = f32(self + 0x18);
                f32(frame.sp + 4) = r92 * r88 + r99 * f32(self + 0x600) + r103 * f32(self + 0x604);
                f32(frame.sp + 0x10) = r92 * f32(self + 0x608) + r99 * f32(self + 0x60C) + r103 * f32(self + 0x610);
                f32(frame.sp + 0x1C) = r92 * f32(self + 0x614) + r99 * f32(self + 0x618) + r103 * f32(self + 0x61C);
                f32(frame.sp + 8) = r111 * r88 + r114 * f32(self + 0x600) + r107 * f32(self + 0x604);
                f32(frame.sp + 0x14) = r111 * f32(self + 0x608) + r114 * f32(self + 0x60C) + r107 * f32(self + 0x610);
                f32(frame.sp + 0x20) = r111 * f32(self + 0x614) + r114 * f32(self + 0x618) + r107 * f32(self + 0x61C);
            } else {
                Num r147 = f32(self + 0x10);
                Num r148 = f32(self + 0x1C);
                Num r149 = f32(self + 0x61C);
                Num r150 = f32(self + 0x600);
                Num r151 = f32(self + 0x604);
                Num r152 = f32(self + 0x614);
                Num r153 = f32(self + 0x618);
                Num r154 = f32(self + 4);
                Num r155 = f32(self + 0x5FC);
                Num r159 = f32(self + 0x608);
                Num r163 = f32(self + 0x60C);
                Num r164 = f32(self + 0x610);
                Num r165 = f32(self + 8);
                Num r169 = f32(self + 0x14);
                Num r170 = f32(self + 0x20);
                Num r171 = f32(self + 0x24);
                Num r175 = f32(self + 0xC);
                Num r179 = f32(self + 0x18);
                f32(frame.sp + 0x20) = r175 * r152 + r179 * r153 + r171 * r149;
                f32(frame.sp) = r154 * r155 + r147 * r150 + r148 * r151;
                f32(frame.sp + 0xC) = r154 * r159 + r147 * r163 + r148 * r164;
                f32(frame.sp + 0x18) = r154 * r152 + r147 * r153 + r148 * r149;
                f32(frame.sp + 4) = r165 * r155 + r169 * r150 + r170 * r151;
                f32(frame.sp + 0x10) = r165 * r159 + r169 * r163 + r170 * r164;
                f32(frame.sp + 0x1C) = r165 * r152 + r169 * r153 + r170 * r149;
                f32(frame.sp + 8) = r175 * r155 + r179 * r150 + r171 * r151;
                f32(frame.sp + 0x14) = r175 * r159 + r179 * r163 + r171 * r164;
            }
            int32_t v192 = i32(self + 0x638);
            if (v192 != -1) call(f_0034BF78, 0x21999C, v192, frame.sp);
            v11 = call(f_001D9FD8, 0x2199A4, i32(self + 0x40));
            if (v11 != 0) {
                v11 = call(f_00211200, 0x2199B4, -1);
                Num r207 = f32(frame.sp + 0x24);
                Num r209 = f32(frame.sp + 0x28);
                Num r210 = r207 - f32(v11 + 0x24);
                Num r211 = f32(frame.sp + 0x2C);
                f32(frame.sp + 0x18) = r210;
                Num r218 = r209 - f32(v11 + 0x28);
                f32(frame.sp + 0x1C) = r218;
                Num r220 = r211 - f32(v11 + 0x2C);
                Num r224 = rsqrt(1.0f, r210 * r210 + r218 * r218 + r220 * r220);
                Num r225 = r220 * r224;
                Num r226 = r218 * r224;
                Num r227 = r210 * r224;
                f32(frame.sp + 0x20) = r225;
                f32(frame.sp + 0x1C) = r226;
                f32(frame.sp + 0x18) = r227;
                if (!(f32(v11 + 0x18) * r227 + f32(v11 + 0x1C) * r226 + f32(v11 + 0x20) * r225 <= 0.01f)) {
                    Num r238 = f32(frame.sp + 0x10);
                    Num r239 = f32(frame.sp + 0x14);
                    Num r240 = f32(frame.sp + 0xC);
                    f32(frame.sp) = r238 * r225 - r239 * r226;
                    f32(frame.sp + 4) = r239 * r227 - r240 * r225;
                    f32(frame.sp + 8) = r240 * r226 - r238 * r227;
                    Num r247 = f32(frame.sp + 4);
                    Num r248 = f32(frame.sp + 8);
                    Num r251 = f32(frame.sp);
                    f32(frame.sp + 0x18) = r247 * r239 - r248 * r238;
                    f32(frame.sp + 0x1C) = r248 * r240 - r251 * r239;
                    f32(frame.sp + 0x20) = r251 * r238 - r247 * r240;
                    int32_t v264 = i32(self + 0x63C);
                    f32(frame.sp + 0x24) = r207 + f32(frame.sp + 0x18) * -0.125f;
                    f32(frame.sp + 0x28) = r209 + f32(frame.sp + 0x1C) * -0.125f;
                    f32(frame.sp + 0x2C) = r211 + f32(frame.sp + 0x20) * -0.125f;
                    call(f_0034F928, 0x219AF8, v264, frame.sp);
                    if (call(f_0035DF10, 0x219B00, 4) != 0) {
                        int32_t v276 = call(f_00337718, 0x219B10);
                        if (call(f_001766E8, 0x219B18) == 0) i32(self + 0x644) = i32(self + 0x644) + (v276 - i32(self + 0x640));
                        i32(self + 0x640) = v276;
                        int32_t v308 = to_int(to_float(i32(self + 0x644)) * 255.0f) & 0xFF;
                        int32_t v313 = v308 | (int32_t)0xFF000000u | ((v308 * 0x100) | (v308 << 0x10));
                        call(f_00361708, 0x219BB0, v313, 0, Num(-0.625f), Num(0.0f), Num(0.0f), Num(0.0f), Num(1.0f));
                        call(f_00361708, 0x219BD0, v313, 0, Num(0.625f), Num(0.0f), Num(0.0f), Num(1.0f), Num(1.0f));
                        call(f_00361708, 0x219BF0, v313, 1, Num(-0.625f), Num(0.625f), Num(0.0f), Num(0.0f), Num(0.0f));
                        call(f_00361708, 0x219C10, v313, 1, Num(0.625f), Num(0.625f), Num(0.0f), Num(1.0f), Num(0.0f));
                        call(f_00361BC8, 0x219C18);
                    }
                    v11 = call(f_0034F888, 0x219C20);
                }
            }
        }
    }
    return ret(v11);
}
DECOMP_PORT(00219608, 0)

static void decomp_00219C48(void) {
    Frame frame(0x2B0);
    const int32_t self = arg(0);
    int32_t v298;
    int32_t v61;
    int32_t v62;
    int32_t v63;
    int32_t v64;
    int32_t v65;
    int32_t v69;
    int32_t v74;
    int32_t v172;
    call(f_0034F760, 0x219C7C);
    call(f_0034DFE0, 0x219C84, 0x80);
    Num r24 = call_f(f_002111D0, 0x219C8C, -1);
    call(f_0034E530, 0x219CA8, Num(0.1f), Num(20.0f), r24);
    call(f_0034D988, 0x219CB0, 2);
    int32_t v38 = call(f_002114A8, 0x219CB8);
    if (v38 == -1) {
        v61 = self + 4;
        i32(frame.sp + 0x200) = self + 0x340;
        v62 = self + 0x298;
        v63 = self + 0x2EC;
        v64 = self + 0x394;
        v65 = self + 0x3E8;
        v69 = self + 0x43C;
        v74 = self + 0x490;
    } else {
        f32(frame.sp + 0x80) = -0.09f;
        f32(frame.sp + 0x84) = -0.0225f;
        i32(frame.sp + 0x88) = 0;
        i32(frame.sp + 0x8C) = 0;
        f32(frame.sp + 0x90) = 1.0f;
        v61 = self + 4;
        i32(frame.sp + 0x94) = 0;
        v62 = self + 0x298;
        i32(frame.sp + 0x98) = 0;
        v63 = self + 0x2EC;
        f32(frame.sp + 0x9C) = 0.25f;
        v64 = self + 0x394;
        i32(frame.sp + 0x200) = self + 0x340;
        v65 = self + 0x3E8;
        v69 = self + 0x43C;
        u64(frame.sp) = u64(frame.sp + 0x80);
        u64(frame.sp + 8) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x10) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x18) = u64(frame.sp + 0x98);
        v74 = self + 0x490;
        f32(frame.sp + 0x80) = 0.09f;
        f32(frame.sp + 0x84) = -0.0225f;
        i32(frame.sp + 0x88) = 0;
        i32(frame.sp + 0x8C) = 0;
        f32(frame.sp + 0x90) = 1.0f;
        i32(frame.sp + 0x94) = 0;
        f32(frame.sp + 0x9C) = 0.25f;
        f32(frame.sp + 0x98) = 1.0f;
        u64(frame.sp + 0x20) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x28) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x30) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x38) = u64(frame.sp + 0x98);
        f32(frame.sp + 0x80) = 0.09f;
        f32(frame.sp + 0x84) = 0.0225f;
        i32(frame.sp + 0x88) = 0;
        i32(frame.sp + 0x8C) = 0;
        f32(frame.sp + 0x90) = 1.0f;
        i32(frame.sp + 0x94) = 0;
        f32(frame.sp + 0x98) = 1.0f;
        i32(frame.sp + 0x9C) = 0;
        u64(frame.sp + 0x40) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x48) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x50) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x58) = u64(frame.sp + 0x98);
        f32(frame.sp + 0x80) = -0.09f;
        f32(frame.sp + 0x84) = 0.0225f;
        i32(frame.sp + 0x88) = 0;
        i32(frame.sp + 0x8C) = 0;
        f32(frame.sp + 0x90) = 1.0f;
        i32(frame.sp + 0x94) = 0;
        i32(frame.sp + 0x98) = 0;
        i32(frame.sp + 0x9C) = 0;
        u64(frame.sp + 0x60) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x78) = u64(frame.sp + 0x98);
        int32_t v92 = i32(0x407010);
        u64(frame.sp + 0x80) = u64(0x407008);
        i32(frame.sp + 0x88) = v92;
        i32(frame.sp + 0xC) = 0;
        i32(frame.sp + 0x74) = -1;
        i32(frame.sp + 0x10) = -1;
        i32(frame.sp + 0x14) = -1;
        i32(frame.sp + 0x30) = -1;
        i32(frame.sp + 0x34) = -1;
        i32(frame.sp + 0x50) = -1;
        i32(frame.sp + 0x54) = -1;
        i32(frame.sp + 0x70) = -1;
        i32(frame.sp + 0x2C) = 0;
        i32(frame.sp + 0x4C) = 0;
        i32(frame.sp + 0x6C) = 0;
        uint64_t v94 = u64(self + 0xC);
        uint64_t v95 = u64(self + 0x14);
        uint64_t v96 = u64(self + 0x1C);
        u64(frame.sp + 0xA0) = u64(self + 4);
        u64(frame.sp + 0xA8) = v94;
        u64(frame.sp + 0xB0) = v95;
        u64(frame.sp + 0xB8) = v96;
        uint64_t v98 = u64(self + 0x2C);
        u64(frame.sp + 0xC0) = u64(self + 0x24);
        u64(frame.sp + 0xC8) = v98;
        f32(frame.sp + 0x90) = -0.3f;
        f32(frame.sp + 0x98) = 0.12f;
        f32(frame.sp + 0x94) = 1.1f;
        Num r112 = f32(frame.sp + 0x94);
        Num r113 = f32(frame.sp + 0x98);
        Num r114 = f32(frame.sp + 0x90);
        f32(frame.sp + 0xD0) = r114 * f32(frame.sp + 0xA0) + r112 * f32(frame.sp + 0xAC) + r113 * f32(frame.sp + 0xB8);
        f32(frame.sp + 0xD4) = r114 * f32(frame.sp + 0xA4) + r112 * f32(frame.sp + 0xB0) + r113 * f32(frame.sp + 0xBC);
        f32(frame.sp + 0xD8) = f32(frame.sp + 0x90) * f32(frame.sp + 0xA8) + f32(frame.sp + 0x94) * f32(frame.sp + 0xB4) + f32(frame.sp + 0x98) * f32(frame.sp + 0xC0);
        f32(frame.sp + 0xC4) = f32(frame.sp + 0xC4) + f32(frame.sp + 0xD0);
        f32(frame.sp + 0xC8) = f32(frame.sp + 0xC8) + f32(frame.sp + 0xD4);
        f32(frame.sp + 0xCC) = f32(frame.sp + 0xCC) + f32(frame.sp + 0xD8);
        call(f_0034F928, 0x21A050, v38, frame.sp + 0xA0);
        call(f_0034DB70, 0x21A064, frame.sp, kKeep, frame.sp + 0x80, 6);
        call(f_0034F888, 0x21A06C);
    }
    call(f_00226700, 0x21A0A8);
    if (i32(0x3D1C84) != 0) {
        int32_t v173 = i32(self + 0x3C);
        int32_t v175 = i32(self + 0x4E4);
        i32(frame.sp + 0xE0) = 0;
        int32_t v178 = 0x13;
        i32(frame.sp + 0xE8) = 0;
        i32(frame.sp + 0xE4) = 0;
        i32(frame.sp + 0xEC) = 0;
        i32(frame.sp + 0xF0) = 0;
        i32(frame.sp + 0xF4) = 0;
        i32(frame.sp + 0xF8) = 0;
        i32(frame.sp + 0x100) = 0;
        i32(frame.sp + 0xFC) = 0;
        int32_t v180 = frame.sp + 0x104;
        for (;;) {
            i32(v180) = 0;
            i32(v180 + 4) = 0;
            i32(v180 + 8) = 0;
            int32_t v183 = v180 + 0x24;
            i32(v180 + 0xC) = 0;
            v178 -= 4;
            i32(v180 + 0x14) = 0;
            i32(v180 + 0x10) = 0;
            i32(v180 + 0x18) = 0;
            i32(v180 + 0x20) = 0;
            i32(v180 + 0x1C) = 0;
            i32(v180 + 0x24) = 0;
            i32(v183 + 8) = 0;
            v180 += 0x30;
            i32(v183 + 4) = 0;
            if (v178 < 0) {
                i32(frame.sp) = 0;
                f32(frame.sp + 8) = 0.127f;
                f32(frame.sp + 4) = 0.0254f;
                Num r192 = f32(frame.sp);
                Num r193 = f32(v173 + 0x38);
                f32(frame.sp + 0xEC) = r192;
                Num r198 = f32(self + 0x4E8);
                Num r199 = f32(self + 0x4EC);
                f32(frame.sp + 0xF4) = r193 * 0.127f;
                f32(frame.sp + 0xF0) = r193 * 0.0254f;
                Num r200 = f32(v173 + 0x40);
                Num r201 = f32(self + 0x4F0);
                f32(frame.sp + 0xF8) = r192;
                Num r204 = f32(self + 0x4F4);
                f32(frame.sp + 0x100) = r200 * 0.127f;
                f32(frame.sp + 0xFC) = r200 * 0.0254f;
                Num r205 = f32(v173 + 0x44);
                f32(frame.sp + 0x104) = r192;
                Num r206 = 1.0f - r205;
                f32(frame.sp + 0x10C) = r206 * 0.127f;
                f32(frame.sp + 0x108) = r206 * 0.0254f;
                u64(frame.sp + 0x1D0) = u64(frame.sp + 0xEC);
                i32(frame.sp + 0x1D8) = i32(frame.sp + 0xF4);
                f32(frame.sp + 0x110) = f32(v175) * r198 + r199;
                f32(frame.sp + 0x11C) = f32(v175) * r201 + r204;
                int32_t v217 = call(f_0034CA18, 0x21A230, 1, frame.sp + 0xEC, 0x16);
                call(f_0034BDA8, 0x21A248, i32(self + 0x228), v61, v217, -1);
                call(f_0034BDA8, 0x21A270, i32(i32(self + 0x21C) + 4), v61, 0, i32(i32(self + 0x3C) + 0x25C) & (int32_t)0xFFFDFF9Fu);
                v172 = v62;
                break;
            }
        }
    } else {
        call(f_0034BDA8, 0x21A0CC, i32(self + 0x228), v61, 0, 5);
        v172 = v62;
    }
    call(f_00217CE0, 0x21A27C, v172, v61);
    call(f_00217CE0, 0x21A288, v63, v61);
    call(f_00217CE0, 0x21A294, i32(frame.sp + 0x200), v61);
    call(f_00217CE0, 0x21A2A0, v64, v61);
    call(f_00217CE0, 0x21A2AC, v65, v61);
    call(f_00217CE0, 0x21A2B8, v69, v61);
    call(f_00217CE0, 0x21A2C4, v74, v61);
    if ((u16(i32(self + 0x3C) + 0x6E) & 2) == 0) {
        v298 = i32(self + 0x540);
    } else {
        call(f_0034DFE0, 0x21A2E0, 4);
        call(f_0034DFE0, 0x21A2E8, 8);
        call(f_002068C0, 0x21A2F4, i32(self + 0x234), v61);
        call(f_0034DEC0, 0x21A2FC, 4);
        call(f_0034DEC0, 0x21A304, 8);
        v298 = i32(self + 0x540);
    }
    if (v298 != 0) {
        call(f_00206738, 0x21A32C, i32(self + 0x22C), Num(-f32(0x496268) * f32(i32(self + 0x3C) + 0x3C)));
        call(f_002068C0, 0x21A338, i32(self + 0x22C), v61);
    }
    call(f_002266F8, 0x21A340);
    return ret(call(f_0034F710, 0x21A348));
}
DECOMP_PORT(00219C48, kDiffNoResult)

static void decomp_0021A378(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0034F760, 0x21A38C);
    call(f_0021DC18, 0x21A39C, i32(self + 0x53C), i32(self + 0x3C), self + 0x5E8);
    return tail(frame, f_0034F710);
}
DECOMP_PORT(0021A378, kDiffNoResult)

static void decomp_0021A3B0(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v279;
    Num r281;
    int32_t v220;
    int32_t v221;
    int32_t v222;
    call(f_00213E88, 0x21A3F0, self, i32(self + 0x3C));
    int32_t v22 = call(f_002112E8, 0x21A3F8, -1);
    if (v22 != i32(self + 0x40)) {
        i32(self + 0x64C) = 0;
    } else {
        if (call(f_001766E8, 0x21A40C) == 0) {
            Num r43 = call_f(f_0012F3C8, 0x21A440, 0, Num(-1.0f), Num(1.0f)) * 0.00034906587f;
            Num chance = call_f(f_0012F3C8, 0x21A454, 0, Num(-1.0f), Num(1.0f));
            i32(frame.sp + 4) = 0;
            Num r50 = chance * 0.00034906587f;
            Num r53 = f32(frame.sp + 4);
            f32(frame.sp) = r43;
            f32(frame.sp + 8) = r50;
            Num r57 = call_f(f_0039BB28, 0x21A478, r53);
            Num r62 = call_f(f_0039BD68, 0x21A484, r53);
            f32(frame.sp + 0x10) = r57;
            f32(frame.sp + 0x14) = r53;
            f32(frame.sp + 0x1C) = r53;
            f32(frame.sp + 0x18) = -r62;
            f32(frame.sp + 0x20) = 1.0f;
            f32(frame.sp + 0x30) = r57;
            f32(frame.sp + 0x28) = r62;
            f32(frame.sp + 0x24) = r53;
            f32(frame.sp + 0x2C) = r53;
            Num r67 = call_f(f_0039BB28, 0x21A4B4, r43);
            Num r72 = call_f(f_0039BD68, 0x21A4C0, r43);
            f32(frame.sp + 0x60) = r67;
            f32(frame.sp + 0x50) = r67;
            f32(frame.sp + 0x40) = 1.0f;
            f32(frame.sp + 0x44) = r53;
            f32(frame.sp + 0x48) = r53;
            f32(frame.sp + 0x5C) = -r72;
            f32(frame.sp + 0x4C) = r53;
            f32(frame.sp + 0x54) = r72;
            f32(frame.sp + 0x58) = r53;
            Num r75 = f32(frame.sp + 0x10);
            Num r76 = f32(frame.sp + 0x48);
            Num r77 = f32(frame.sp + 0x50);
            Num r78 = f32(frame.sp + 0x54);
            Num r79 = f32(frame.sp + 0x44);
            Num r80 = f32(frame.sp + 0x4C);
            Num r81 = f32(frame.sp + 0x1C);
            Num r82 = f32(frame.sp + 0x28);
            Num r83 = f32(frame.sp + 0x58);
            Num r87 = f32(frame.sp + 0x5C);
            Num r91 = f32(frame.sp + 0x60);
            Num r95 = f32(frame.sp + 0x20);
            Num r96 = f32(frame.sp + 0x2C);
            Num r97 = f32(frame.sp + 0x14);
            Num r98 = f32(frame.sp + 0x18);
            Num r102 = f32(frame.sp + 0x24);
            Num r106 = f32(frame.sp + 0x30);
            f32(frame.sp + 0x10) = r75 * 1.0f + r81 * r79 + r82 * r76;
            f32(frame.sp + 0x1C) = r75 * r80 + r81 * r77 + r82 * r78;
            f32(frame.sp + 0x28) = r75 * r83 + r81 * r87 + r82 * r91;
            f32(frame.sp + 0x14) = r97 * 1.0f + r95 * r79 + r96 * r76;
            f32(frame.sp + 0x20) = r97 * r80 + r95 * r77 + r96 * r78;
            f32(frame.sp + 0x2C) = r97 * r83 + r95 * r87 + r96 * r91;
            f32(frame.sp + 0x18) = r98 * 1.0f + r102 * r79 + r106 * r76;
            f32(frame.sp + 0x24) = r98 * r80 + r102 * r77 + r106 * r78;
            f32(frame.sp + 0x30) = r98 * r83 + r102 * r87 + r106 * r91;
            Num r121 = call_f(f_0039BB28, 0x21A5C4, r50);
            Num r126 = call_f(f_0039BD68, 0x21A5D0, r50);
            f32(frame.sp + 0x40) = r121;
            f32(frame.sp + 0x50) = r121;
            f32(frame.sp + 0x5C) = r53;
            f32(frame.sp + 0x44) = r126;
            f32(frame.sp + 0x4C) = -r126;
            f32(frame.sp + 0x48) = r53;
            f32(frame.sp + 0x54) = r53;
            f32(frame.sp + 0x58) = r53;
            f32(frame.sp + 0x60) = 1.0f;
            Num r128 = f32(frame.sp + 0x44);
            Num r129 = f32(frame.sp + 0x48);
            Num r130 = f32(frame.sp + 0x50);
            Num r131 = f32(frame.sp + 0x54);
            Num r132 = f32(frame.sp + 0x10);
            Num r133 = f32(frame.sp + 0x4C);
            Num r134 = f32(frame.sp + 0x40);
            Num r135 = f32(frame.sp + 0x1C);
            Num r136 = f32(frame.sp + 0x28);
            Num r137 = f32(frame.sp + 0x5C);
            Num r140 = r132 * r133 + r135 * r130 + r136 * r131;
            Num r141 = f32(frame.sp + 0x58);
            Num r147 = r132 * r141 + r135 * r137 + r136 * 1.0f;
            Num r148 = f32(frame.sp + 0x20);
            Num r149 = f32(frame.sp + 0x2C);
            Num r150 = f32(frame.sp + 0x14);
            Num r153 = r150 * r141 + r148 * r137 + r149 * 1.0f;
            Num r156 = r150 * r134 + r148 * r128 + r149 * r129;
            Num r157 = f32(frame.sp + 0x18);
            Num r160 = r150 * r133 + r148 * r130 + r149 * r131;
            Num r161 = f32(frame.sp + 0x24);
            Num r162 = f32(frame.sp + 0x30);
            Num r165 = r157 * r134 + r161 * r128 + r162 * r129;
            f32(frame.sp + 0x10) = r132 * r134 + r135 * r128 + r136 * r129;
            Num r168 = r157 * r133 + r161 * r130 + r162 * r131;
            f32(frame.sp + 0x28) = r147;
            f32(frame.sp + 0x1C) = r140;
            Num r171 = r157 * r141 + r161 * r137 + r162 * 1.0f;
            f32(frame.sp + 0x14) = r156;
            f32(frame.sp + 0x20) = r160;
            f32(frame.sp + 0x2C) = r153;
            f32(frame.sp + 0x18) = r165;
            f32(frame.sp + 0x24) = r168;
            f32(frame.sp + 0x30) = r171;
            Num r172 = f32(self + 4);
            Num r173 = f32(frame.sp + 0x10);
            Num r174 = f32(self + 0x10);
            Num r175 = f32(self + 0x1C);
            Num r182 = f32(self + 8);
            Num r186 = f32(self + 0x14);
            Num r187 = f32(self + 0x20);
            Num r188 = f32(self + 0xC);
            Num r192 = f32(self + 0x18);
            Num r196 = f32(self + 0x24);
            f32(self + 4) = r172 * r173 + r174 * r156 + r175 * r165;
            f32(self + 0x24) = r188 * r147 + r192 * r153 + r196 * r171;
            f32(self + 0x10) = r172 * r140 + r174 * r160 + r175 * r168;
            f32(self + 0x1C) = r172 * r147 + r174 * r153 + r175 * r171;
            f32(self + 8) = r182 * r173 + r186 * r156 + r187 * r165;
            f32(self + 0x14) = r182 * r140 + r186 * r160 + r187 * r168;
            f32(self + 0x20) = r182 * r147 + r186 * r153 + r187 * r171;
            f32(self + 0xC) = r188 * r173 + r192 * r156 + r196 * r165;
            f32(self + 0x18) = r188 * r140 + r192 * r160 + r196 * r168;
        }
        int32_t v210 = call(f_002112B8, 0x21A78C, -1);
        if (v210 == 0) {
            i32(self + 0x64C) = 1;
        } else if (v210 == 2) {
            i32(self + 0x64C) = v210;
        } else {
            i32(self + 0x64C) = 0;
        }
    }
    int32_t v216 = i32(self + 0x64C);
    if (v216 != 0) {
        v220 = i32(self + 0x3C);
        v221 = self + 0x5E8;
        v222 = self + 0x28;
        i32(self + 0x650) = v216;
    } else {
        if (i32(self + 0x650) == 0) {
            v220 = i32(self + 0x3C);
            v221 = self + 0x5E8;
            v222 = self + 0x28;
        } else {
            v220 = i32(self + 0x3C);
            v221 = self + 0x5E8;
            v222 = self + 0x28;
            i16(v220 + 0x222) = 0;
            i16(v220 + 0x220) = 0;
            i16(v220 + 0x21E) = 0;
            i16(v220 + 0x21C) = 0;
            i16(v220 + 0x21A) = 0;
            i16(v220 + 0x218) = 0;
            i16(v220 + 0x216) = 0;
            i16(v220 + 0x214) = 0;
            i16(v220 + 0x212) = 0;
            i16(v220 + 0x210) = 0;
            i16(v220 + 0x20E) = 0;
            i16(v220 + 0x20C) = 0;
            i16(v220 + 0x20A) = 0;
            i16(v220 + 0x208) = 0;
            i16(v220 + 0x206) = 0;
            i16(v220 + 0x204) = 0;
        }
        int32_t v223 = b + 0x204;
        int32_t v224 = frame.sp;
        int32_t v225 = v220 + 0x204;
        int32_t v226 = 0xF;
        for (;;) {
            v226 -= 8;
            i16(v224) = u16(v223) & ~u16(v225);
            i16(v224 + 2) = u16(v223 + 2) & ~u16(v225 + 2);
            i16(v224 + 4) = u16(v223 + 4) & ~u16(v225 + 4);
            i16(v224 + 6) = u16(v223 + 6) & ~u16(v225 + 6);
            i16(v224 + 8) = u16(v223 + 8) & ~u16(v225 + 8);
            i16(v224 + 0xA) = u16(v223 + 0xA) & ~u16(v225 + 0xA);
            i16(v224 + 0xC) = u16(v223 + 0xC) & ~u16(v225 + 0xC);
            int32_t v255 = u16(v225 + 0xE);
            int32_t v256 = u16(v223 + 0xE);
            v225 += 0x10;
            v223 += 0x10;
            i16(v224 + 0xE) = v256 & ~v255;
            v224 += 0x10;
            if (v226 < 0) {
                i32(self + 0x650) = v216;
                break;
            }
        }
    }
    int32_t i = 0;
    for (;;) {
        int32_t v264 = i * 0x5C;
        int32_t v266 = i32(v221 + i * 4);
        ++i;
        call(f_0021FD90, 0x21A930, v266, v220 + v264 + 0x7C, v220);
        if (i >= 4) {
            Num r277 = f32(self + 0x28);
            int32_t v278 = i16(i32(self + 0x3C) + 0x30);
            f32(frame.sp + 4) = f32(v222 + 8);
            f32(frame.sp) = r277;
            call(f_0032BC50, 0x21A95C, frame.sp, v278);
            v279 = result();
            r281 = result_f();
            Num r282 = f32(self + 0x554);
            Num r290 = (r281 - r282) * 0.15f;
            f32(self + 0x554) = r282 + r290;
            return ret_f(r290, v279);
        }
        v220 = i32(self + 0x3C);
    }
}
DECOMP_PORT(0021A3B0, kDiffFloatRet)

static void decomp_0021A9B0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r33;
    int32_t v8 = call(f_002112E8, 0x21A9CC, -1);
    if (v8 != i32(self + 0x40)) {
        int32_t v13 = i32(self + 0x54C);
        int32_t v14 = i32(self + 0x1FC);
        call(f_0034DFE0, 0x21A9EC, 0x80);
        call(f_0034BDA8, 0x21AA10, i32((v13 < v14 ? v14 : v13) * 4 + i32(self + 0x21C)), self + 4, 0, i32(i32(self + 0x3C) + 0x25C));
        call(f_0034FA48, 0x21AA18, self + 0x28);
        v8 = result();
        r33 = result_f();
        if (r33 < 10000.0f) {
            call(f_00220718, 0x21AA48, i32(self + 0x5E8), Num(f32(i32(self + 0x3C) + 0xA4)));
            call(f_00220718, 0x21AA58, i32(self + 0x5EC), Num(f32(i32(self + 0x3C) + 0x100)));
            call(f_00220718, 0x21AA68, i32(self + 0x5F0), Num(f32(i32(self + 0x3C) + 0x15C)));
            v8 = call(f_00220718, 0x21AA78, i32(self + 0x5F4), Num(f32(i32(self + 0x3C) + 0x1B8)));
        }
    }
    return ret(v8);
}
DECOMP_PORT(0021A9B0, kDiffNoResult)

static void decomp_0021AA90(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v18;
    Num r22;
    Num r62;
    int32_t v8 = call(f_002112E8, 0x21AAAC, -1);
    int32_t v12 = self;
    if (i32(self + 0x40) == v8) {
        int32_t v14 = call(f_002112B8, 0x21AAC0, -1);
        v18 = call(f_001D4EC8, 0x21AAC8, v14);
        if (v18 != 0) {
            r22 = 0.0f;
            return ret_f(r22, v18);
        }
        v12 = self;
    }
    i16(frame.sp + 0x20) = call(f_00213E80, 0x21AAE8, v12);
    int32_t v29 = i32(self + 0x30);
    u64(frame.sp) = u64(self + 0x28);
    i32(frame.sp + 8) = v29;
    i32(frame.sp + 0x10) = 0;
    f32(frame.sp + 0x14) = 1.0f;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x24) = 0;
    v18 = call(f_00227950, 0x21AB34, frame.sp, frame.sp + 0x10, frame.sp + 0x24, frame.sp + 0x20);
    if (v18 == 0) {
        r62 = f32(self + 0x5E4) * 1.5f;
    } else {
        v18 = call(f_0030A9F0, 0x21AB44);
        Num r53 = -(f32(frame.sp + 0x10) * f32(v18) + f32(frame.sp + 0x14) * f32(v18 + 4) + f32(frame.sp + 0x18) * f32(v18 + 8));
        Num r55 = f32(frame.sp + 4);
        if (!(r53 < 0.1f)) {
            r62 = (f32(self + 0x5E4) + f32(self + 0x2C) - f32(frame.sp + 4)) / r53;
        } else {
            r62 = (f32(self + 0x5E4) + f32(self + 0x2C) - r55) * 10.0f;
        }
    }
    r22 = max(r62, 0.0f);
    return ret_f(r22, v18);
}
DECOMP_PORT(0021AA90, kDiffFloatRet)

// VisualCarLoadLodTable
static void decomp_0021ABF8(void) {
    Frame frame(0x630);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v8;
    int32_t v1047;
    int32_t v1062;
    int32_t v48;
    int32_t v56;
    int32_t v61;
    int32_t v1091;
    int32_t v1098;
    int32_t v1099;
    int32_t v78;
    int32_t v1106;
    int32_t v1107;
    int32_t v1110;
    int32_t v92;
    int32_t v93;
    int32_t v1116;
    int32_t v95;
    int32_t v1119;
    int32_t v1124;
    int32_t v1128;
    int32_t v108;
    int32_t v109;
    int32_t v110;
    int32_t v1135;
    int32_t v1140;
    int32_t v1145;
    int32_t v131;
    int32_t v1159;
    int32_t v1165;
    int32_t v146;
    int32_t v1174;
    int32_t v1176;
    int32_t v1179;
    Num r1182;
    int32_t v1184;
    int32_t v173;
    int32_t v178;
    int32_t v194;
    int32_t v197;
    int32_t v212;
    int32_t v244;
    int32_t v254;
    int32_t v261;
    int32_t v278;
    int32_t v288;
    int32_t v305;
    int32_t v306;
    int32_t v307;
    int32_t v309;
    int32_t v330;
    int32_t v353;
    int32_t v356;
    int32_t v357;
    int32_t v362;
    int32_t v395;
    int32_t v398;
    int32_t v408;
    Num r412;
    Num r413;
    Num r415;
    int32_t v435;
    int32_t v444;
    int32_t v449;
    int32_t v451;
    int32_t v453;
    int32_t v454;
    int32_t v464;
    int32_t v469;
    int32_t v471;
    int32_t v495;
    int32_t v502;
    int32_t v508;
    int32_t v513;
    int32_t v517;
    int32_t v518;
    uint64_t v521;
    uint64_t v522;
    uint64_t v523;
    int32_t v525;
    int32_t v533;
    uint64_t v568;
    int32_t v572;
    int32_t v573;
    int32_t v574;
    uint64_t v587;
    int32_t v590;
    int32_t v594;
    int32_t v595;
    int32_t v625;
    int32_t i;
    int32_t v635;
    int32_t v639;
    int32_t v642;
    int32_t v643;
    int32_t v644;
    int32_t v647;
    int32_t v651;
    int32_t v664;
    int32_t v668;
    int32_t v674;
    int32_t v679;
    int32_t v680;
    int32_t v708;
    int32_t v713;
    int32_t v720;
    int32_t v774;
    int32_t v777;
    int32_t v784;
    int32_t v790;
    int32_t v816;
    int32_t v817;
    int32_t v820;
    int32_t v823;
    int32_t v826;
    int32_t v864;
    int32_t v869;
    int32_t v871;
    int32_t v872;
    int32_t v873;
    int32_t v874;
    int32_t v878;
    int32_t v883;
    int32_t v897;
    int32_t v901;
    int32_t v912;
    int32_t v936;
    int32_t v957;
    int32_t v959;
    int32_t v961;
    int32_t v962;
    int32_t v972;
    Num r981;
    Num r982;
    Num r983;
    Num r986;
    Num r987;
    int32_t v988;
    int32_t v993;
    int32_t v997;
    Num r1000;
    int32_t v1015;
    Num r1016;
    Num r1017;
    Num r1018;
    Num r1019;
    Num r1020;
    Num r1023;
    v8 = 0x406FC0;
    i32(frame.sp + 0x514) = b;
    i32(frame.sp + 0x518) = c;
    i32(frame.sp + 0x51C) = d;
    i32(frame.sp + 0x520) = e;
    if (call(f_00212DF0, 0x21AC48) != 0) {
        call(f_003A7068, 0x21AC60, frame.sp, 0x407018 /* "%s.car/lod_hi.val" */, i32(frame.sp + 0x514));
        if (call(f_001326F8, 0x21AC68, frame.sp) != 0) v8 = 0x407030 /* "_hi" */;
    }
    call(f_003A7068, 0x21AC90, frame.sp + 0x30, 0x407038 /* "%s.car/lod%s.val" */, i32(frame.sp + 0x514), v8);
    v48 = call(f_00134DD0, 0x21AC9C, frame.sp + 0x30);
    v56 = call(f_00212E00, 0x21ACA4);
    i32(frame.sp + 0x554) = frame.sp + 0x130;
    i32(frame.sp + 0x558) = frame.sp + 0x170;
    i32(frame.sp + 0x538) = frame.sp + 0x2B0;
    v61 = ~v56 & 3;
    i32(frame.sp + 0x570) = frame.sp + 0x290;
    i32(frame.sp + 0x54C) = frame.sp + 0x310;
    i32(frame.sp + 0x564) = frame.sp + 0x410;
    i32(frame.sp + 0x540) = self + 0x270;
    i32(frame.sp + 0x544) = self + 0x27C;
    i32(frame.sp + 0x55C) = self + 0x510;
    i32(frame.sp + 0x53C) = self + 0x44;
    i32(frame.sp + 0x560) = self + 0x524;
    i32(frame.sp + 0x548) = self + 0x490;
    i32(frame.sp + 0x574) = self + 0x620;
    i32(frame.sp + 0x56C) = self + 0x608;
    i32(frame.sp + 0x568) = self + 0x5FC;
    if (v56 >= 0) {
        if (v61 == 0) {
            v108 = frame.sp + 0x130;
            goto L21ADC8;
        }
        if (v61 < 3) {
            v78 = v56 + 1;
            if (v61 < 2) {
                --v56;
                call(f_003A7068, 0x21AD60, frame.sp + 0x130, 0x407050 /* "detail%d" */, v78, self + 0x524, self + 0x490);
                v92 = call_at(i32(i32(v48) + 8), 0x21AD74, v48, i32(frame.sp + 0x554));
                if (v92 != 0) {
                    v93 = i32(v92);
                    goto L21AEAC;
                }
            }
            v95 = v56 + 1;
            --v56;
            call(f_003A7068, 0x21AD94, i32(frame.sp + 0x554), 0x407050 /* "detail%d" */, v95);
            v92 = call_at(i32(i32(v48) + 8), 0x21ADA8, v48, i32(frame.sp + 0x554));
            if (v92 != 0) {
                v93 = i32(v92);
                goto L21AEAC;
            }
        }
    }
    v109 = v56 + 1;
    v110 = frame.sp + 0x130;
    --v56;
L21AE60:
    for (;;) {
        call(f_003A7068, 0x21AE68, v110, 0x407050 /* "detail%d" */, v109);
        v92 = call_at(i32(i32(v48) + 8), 0x21AE7C, v48, frame.sp + 0x130);
        if (v92 != 0) {
            v93 = i32(v92);
            goto L21AEAC;
        }
        v108 = frame.sp + 0x130;
        if (v56 >= 0) break;
        if (v92 != 0) {
            v93 = i32(v92);
            goto L21AEAC;
        }
        call(f_00331DF0, 0x21AEA8, 0x407060 /* "Can't get detail table for %s" */, i32(frame.sp + 0x514));
        goto L21AEA8;
    }
L21ADC8:
    v131 = v56 - 1;
    call(f_003A7068, 0x21ADD8, v108, 0x407050 /* "detail%d" */, v56 + 1);
    v92 = call_at(i32(i32(v48) + 8), 0x21ADEC, v48, frame.sp + 0x130);
    if (v92 == 0) {
        v146 = v56 - 2;
        call(f_003A7068, 0x21AE08, frame.sp + 0x130, 0x407050 /* "detail%d" */, v56);
        v92 = call_at(i32(i32(v48) + 8), 0x21AE1C, v48, frame.sp + 0x130);
        if (v92 == 0) {
            call(f_003A7068, 0x21AE34, frame.sp + 0x130, 0x407050 /* "detail%d" */, v131);
            v92 = call_at(i32(i32(v48) + 8), 0x21AE48, v48, frame.sp + 0x130);
            v109 = v146;
            if (v92 == 0) {
                v110 = frame.sp + 0x130;
                v56 -= 4;
                goto L21AE60;
            }
        }
    }
L21AEA8:
    v93 = i32(v92);
L21AEAC:
    v173 = i32(v48);
    v178 = call_at(i32(v93 + 0x14), 0x21AEC4, v92, 0x407080 /* "use" */);
    i32(frame.sp + 0x524) = call_at(i32(v173 + 8), 0x21AED4, v48, v178);
    v194 = call_at(i32(i32(v92) + 0x1C), 0x21AEF0, v92, 0x407088 /* "min" */);
    v197 = i32(v92);
    i32(self + 0x550) = v194;
    call_at(i32(v197 + 0x24), 0x21AF0C, v92, 0x407090 /* "scale" */);
    v212 = call_at(i32(i32(v92) + 0x1C), 0x21AF24, v92, 0x407098 /* "mirror" */);
    i32(self + 0x1FC) = v212;
    if (v212 < i32(self + 0x550)) i32(self + 0x550) = v212;
    i32(self + 0x1F8) = 0;
    call(f_003A7068, 0x21AF68, i32(frame.sp + 0x558), 0x4070A0 /* "%s1.tex" */, i32(frame.sp + 0x514));
    i32(frame.sp + 0x528) = call_at(i32(i32(i32(frame.sp + 0x524)) + 0x18), 0x21AF90, i32(frame.sp + 0x524), 0x4070A8 /* "base_tex" */, i32(frame.sp + 0x558));
    v244 = i32(frame.sp + 0x524);
    i32(frame.sp + 0x52C) = call_at(i32(i32(v244) + 0x18), 0x21AFB4, v244, 0x4070B8 /* "base_texa" */, 0, v244);
    v254 = i32(frame.sp + 0x524);
    v261 = call_at(i32(i32(v254) + 0x14), 0x21AFD4, v254, 0x4070D8 /* "model" */, kKeep, kKeep, v254);
    call(f_003A7068, 0x21AFE8, i32(frame.sp + 0x554), 0x4070C8 /* "%s.car/%s" */, i32(frame.sp + 0x514), v261);
    for (;;) {
        call(f_003A7068, 0x21B0B4, frame.sp + 0x270, 0x4070E0 /* "lod%d" */, i32(self + 0x1F8), 0x400000 /* "rdtrdmg.sfx" */);
        v278 = i32(frame.sp + 0x524);
        if (call_at(i32(i32(v278) + 0xC), 0x21B0CC, v278, frame.sp + 0x270, kKeep, kKeep, v278) != 0) {
            i32(frame.sp + 0x510) = 0;
            v1135 = i8(0x4070E9);
            i8(frame.sp + 0x2B0) = i8(0x4070E8);
            i8(frame.sp + 0x2B1) = v1135;
            call(f_003A5FD0, 0x21B014, frame.sp + 0x2B2, 0, 0x1E);
            v1140 = i32(frame.sp + 0x524);
            v1145 = call_at(i32(i32(v1140) + 0x14), 0x21B028, v1140, frame.sp + 0x270);
            if (call(f_003A70E0, 0x21B03C, v1145, 0x4070F0 /* "%f %s" */, frame.sp + 0x510, i32(frame.sp + 0x538)) == 2) {
                v1174 = i32(frame.sp + 0x538);
            } else {
                v1159 = i32(frame.sp + 0x524);
                v1165 = call_at(i32(i32(v1159) + 0x14), 0x21B05C, v1159, frame.sp + 0x270);
                call(f_00331DF0, 0x21B06C, 0x4070F8 /* "Lod table %s: bad value %s" */, i32(frame.sp + 0x514), v1165);
                v1174 = i32(frame.sp + 0x538);
            }
            v1176 = call(f_003A74B8, 0x21B078, v1174, 0x79);
            v1179 = i32(self + 0x1F8);
            r1182 = f32(frame.sp + 0x510);
            v1184 = i32(self + 0x220) + v1179 * 0x10;
            i32(v1184 + 4) = v1176 != 0;
            f32(v1184) = r1182;
            i32(self + 0x1F8) = v1179 + 1;
        } else {
            v288 = i32(self + 0x1F8);
            if (i32(self + 0x1FC) >= v288) i32(self + 0x1FC) = v288 - 1;
            if (call_at(i32(i32(v48) + 0x10), 0x21B10C, v48, 0x407118 /* "shadow" */) == 0) {
                i32(self + 0x5E0) = 0;
            } else {
                v305 = 0;
                v306 = i32(i32(v48) + 8);
                v307 = self + 0x564;
                i32(frame.sp + 0x534) = frame.sp + 0x270;
                v309 = call_at(v306, 0x21B130, v48, 0x407118 /* "shadow" */);
                i32(frame.sp + 0x530) = call_at(i32(i32(v309) + 0x14), 0x21B14C, v309, 0x4070D8 /* "model" */);
                for (;;) {
                    call(f_003A7068, 0x21B16C, i32(frame.sp + 0x534), 0x4070E0 /* "lod%d" */, v305);
                    v330 = v305 + 1;
                    call(f_003A7068, 0x21B18C, frame.sp + 0x280, 0x407120 /* "%s.car/%s%d.mod" */, i32(frame.sp + 0x514), i32(frame.sp + 0x530), v330);
                    if (call_at(i32(i32(v309) + 0xC), 0x21B1A0, v309, i32(frame.sp + 0x534)) == 0 || call(f_001326F8, 0x21B1B0, frame.sp + 0x280) == 0) break;
                    v305 = v330;
                    v353 = call(f_0034CE78, 0x21B1C0, frame.sp + 0x280);
                    v356 = v305 + 1;
                    v357 = i32(v309);
                    i32(v307 - 4) = v353;
                    v362 = v307 + 8;
                    f32(v307) = call_f_at(i32(v357 + 0x24), 0x21B1E0, v309, frame.sp + 0x270);
                    call(f_003A7068, 0x21B1F8, frame.sp + 0x270, 0x4070E0 /* "lod%d" */, v305, 0x400000 /* "rdtrdmg.sfx" */);
                    call(f_003A7068, 0x21B214, frame.sp + 0x280, 0x407120 /* "%s.car/%s%d.mod" */, i32(frame.sp + 0x514), i32(frame.sp + 0x530), v356);
                    if (call_at(i32(i32(v309) + 0xC), 0x21B228, v309, frame.sp + 0x270) == 0 || call(f_001326F8, 0x21B238, frame.sp + 0x280) == 0) break;
                    v305 = v356;
                    v395 = call(f_0034CE78, 0x21B248, frame.sp + 0x280);
                    v398 = i32(v309);
                    i32(v362 - 4) = v395;
                    f32(v307 + 8) = call_f_at(i32(v398 + 0x24), 0x21B260, v309, frame.sp + 0x270);
                    v307 += 0x10;
                    if (v305 >= 0x10) break;
                }
                i32(self + 0x5E0) = v305;
                if (v305 <= 0) {
                    i32(self + 0x5E4) = 0;
                } else {
                    v408 = call(f_0034D060, 0x21B280, i32(self + 0x560));
                    r412 = f32(v408 + 0x1C);
                    r413 = f32(v408 + 0x24);
                    r415 = f32(v408 + 0x20);
                    f32(self + 0x5E4) = sqrt(r412 * r412 + r415 * r415 + r413 * r413) + f32(v408 + 0x18);
                    call(f_0030A5F8, 0x21B2B4, self);
                }
            }
            call(f_00134D60, 0x21B2DC, v48);
            v435 = i32(i32(frame.sp + 0x51C));
            call_at(i32(i32(v435) + 0x34), 0x21B2FC, frame.sp + 0x270, v435, 0x407158 /* "shifter_throw" */);
            v444 = i32(frame.sp + 0x278);
            u64(self + 0x270) = u64(frame.sp + 0x270);
            i32(self + 0x278) = v444;
            v449 = i32(frame.sp + 0x51C);
            v451 = i32(v449);
            f32(self + 0x270) = f32(self + 0x270) * 0.0174f;
            v453 = i32(frame.sp + 0x540);
            v454 = i32(i32(v451) + 0x34);
            f32(v453 + 4) = f32(v453 + 4) * 0.0174f;
            f32(v453 + 8) = f32(v453 + 8) * 0.0174f;
            call_at(v454, 0x21B35C, frame.sp + 0x270, v451, 0x407168 /* "shifter_offset" */, v449, v453);
            v464 = i32(frame.sp + 0x278);
            u64(self + 0x27C) = u64(frame.sp + 0x270);
            i32(self + 0x284) = v464;
            v469 = i32(frame.sp + 0x554);
            f32(self + 0x27C) = f32(self + 0x27C) * 0.0174f;
            v471 = i32(frame.sp + 0x544);
            f32(v471 + 4) = f32(v471 + 4) * 0.0174f;
            f32(v471 + 8) = f32(v471 + 8) * 0.0174f;
            call(f_003A7068, 0x21B3B0, frame.sp, 0x407178 /* "%sb.mod" */, v469, v471);
            if (call(f_001326F8, 0x21B3B8, frame.sp) == 0) {
                i32(self + 0x26C) = -1;
            } else {
                i32(self + 0x26C) = call(f_0034CE78, 0x21B3C8, frame.sp);
            }
            call(f_003A778C, 0x21B3E0, i32(frame.sp + 0x55C), i32(frame.sp + 0x528));
            i32(self + 0x520) = i32(frame.sp + 0x520);
            v495 = i32(frame.sp + 0x53C);
            i32(self + 0x538) = 0;
            i32(self + 0x4FC) = call(f_00128AC0, 0x21B3FC, v495, i32(frame.sp + 0x514), i32(frame.sp + 0x518));
            i32(self + 0x508) = -1;
            v502 = i32(frame.sp + 0x53C);
            i32(self + 0x500) = -1;
            call(f_003A778C, 0x21B418, i32(frame.sp + 0x560), v502);
            i32(self + 0x534) = 0;
            v508 = call(f_0012A460, 0x21B424, i32(frame.sp + 0x518));
            v513 = i32(frame.sp + 0x55C);
            i32(self + 0x4F8) = i32(v508 + 0x3C);
            call(f_0034CA70, 0x21B438, v513, 1);
            v517 = i32(frame.sp + 0x52C);
            v518 = frame.sp + 0x270;
            if (v517 != 0) {
                v521 = u64(self + 0x518);
                v522 = u64(self + 0x520);
                v523 = u64(self + 0x528);
                u64(frame.sp + 0x270) = u64(self + 0x510);
                u64(frame.sp + 0x278) = v521;
                u64(frame.sp + 0x280) = v522;
                u64(frame.sp + 0x288) = v523;
                v525 = i32(self + 0x538);
                u64(frame.sp + 0x290) = u64(self + 0x530);
                i32(frame.sp + 0x298) = v525;
                call(f_003A778C, 0x21B4A8, frame.sp + 0x270, v517);
                v533 = call(f_003A7E30, 0x21B4B8, frame.sp + 0x284, 0x2E);
                if (v533 != 0) i8(v533 - 1) = u8(v533 - 1) + 0x31;
                call(f_00331E48, 0x21B4E0, 0x407198 /* "carwob: using primary texture "%s" --> "%s"" */, i32(frame.sp + 0x55C), i32(frame.sp + 0x560));
                call(f_00331E48, 0x21B4F4, 0x4071C8 /* "carwob: using secondary texture "%s" --> "%s"" */, frame.sp + 0x270, frame.sp + 0x284);
                call(f_0034CA70, 0x21B500, frame.sp + 0x270, 1);
                v518 = frame.sp + 0x270;
            }
            call(f_003A5FD0, 0x21B510, v518, 0, 0x2C);
            v568 = u64(0x407200 /* "01c.tex" */);
            u64(frame.sp + 0x270) = u64(0x4071F8 /* "template01c.tex" */);
            u64(frame.sp + 0x278) = v568;
            v572 = i16(0x407210);
            v573 = i8(0x407212);
            u64(frame.sp + 0x284) = u64(0x407208 /* "pitguy.tex" */);
            i16(frame.sp + 0x28C) = v572;
            i8(frame.sp + 0x28E) = v573;
            v574 = i32(frame.sp + 0x520);
            i32(frame.sp + 0x280) = v574;
            i32(frame.sp + 0x294) = v574;
            call(f_0034CA70, 0x21B568, frame.sp + 0x270, 1);
            call(f_003A5FD0, 0x21B578, frame.sp + 0x270, 0, 0x2C);
            v587 = u64(0x407238 /* "Helmet.tex" */);
            v590 = u8(0x407242);
            i16(frame.sp + 0x278) = u16(0x407240);
            u64(frame.sp + 0x270) = v587;
            i8(frame.sp + 0x27A) = v590;
            v594 = i32(0x407250 /* "tex" */);
            u64(frame.sp + 0x284) = u64(0x407248 /* "helmet1.tex" */);
            i32(frame.sp + 0x28C) = v594;
            v595 = i32(frame.sp + 0x520);
            i32(frame.sp + 0x280) = v595;
            i32(frame.sp + 0x294) = v595;
            call(f_0034CA70, 0x21B5D0, frame.sp + 0x270, 1);
            i32(self + 0xF4) = -1;
            call(f_003A7068, 0x21B5EC, frame.sp + 0x270, 0x407258 /* "%ss.mod" */, i32(frame.sp + 0x554));
            call(f_003A7068, 0x21B600, i32(frame.sp + 0x570), 0x407260 /* "%sc.mod" */, i32(frame.sp + 0x554));
            if (call(f_001326F8, 0x21B608, i32(frame.sp + 0x570)) != 0) {
                v625 = i32(self + 0x1F8);
            } else {
                call(f_003A7068, 0x21B624, i32(frame.sp + 0x570), 0x407268 /* "%s0.mod" */, i32(frame.sp + 0x554));
                v625 = i32(self + 0x1F8);
            }
            i = 0;
            if (v625 > 0) {
                i32(frame.sp + 0x550) = self + 0xB4;
                for (;;) {
                    v635 = i * 4;
                    call(f_003A7068, 0x21B65C, frame.sp + 0x2D0, 0x407270 /* "%s%d.mod" */, i32(frame.sp + 0x554), i, 0x400000 /* "rdtrdmg.sfx" */);
                    v639 = self + v635 + 0x74;
                    v642 = i * 0x10;
                    v643 = 0;
                    v644 = call(f_0034CEF0, 0x21B674, frame.sp + 0x2D0, i32(frame.sp + 0x520));
                    v647 = i32(frame.sp + 0x550);
                    i32(v639) = v644;
                    i32(v647 + v635) = v644;
                    v651 = i32(self + 0x220);
                    if (call(f_00206B60, 0x21B69C, i32(v639), 0x407280 /* "neck" */) != 0) {
                        v643 = 1;
                    } else {
                        v664 = self + v635 + 0x74;
                        if (call(f_00206B60, 0x21B6B4, i32(v639), 0x407288 /* "butt" */) == 0) goto L21B6C4;
                        v643 = 1;
                    }
                    v664 = self + v635 + 0x74;
L21B6C4:
                    i32(v642 + v651 + 8) = v643;
                    ++i;
                    v668 = call(f_00206B60, 0x21B6DC, i32(v664), 0x407290 /* "wheel" */);
                    v674 = i < i32(self + 0x1F8);
                    i32(v642 + i32(self + 0x220) + 0xC) = v668;
                    if (v674 == 0) break;
                }
            }
            v679 = i32(self + 0x78);
            v680 = call(f_0034CEF0, 0x21B70C, i32(frame.sp + 0x570), i32(frame.sp + 0x520));
            i32(self + 0x228) = v680;
            i32(self + 0x22C) = call(f_00205BD8, 0x21B724, v680, 0x407290 /* "wheel" */, -1);
            i32(self + 0x238) = call(f_00205BD8, 0x21B73C, v679, 0x407298 /* "hood" */, -1);
            i32(self + 0x230) = call(f_00205BD8, 0x21B754, i32(self + 0x228), 0x4072A0 /* "shifter" */, -1);
            v708 = call(f_00205BD8, 0x21B76C, i32(self + 0x228), 0x4072A8 /* "shift_light" */, -1);
            v713 = i32(frame.sp + 0x548);
            v720 = i32(i32(frame.sp + 0x51C));
            i32(self + 0x234) = v708;
            call(f_00217A50, 0x21B7A0, v713, v720, i32(self + 0x228), 0x4072B8 /* "volt_gauge" */, 0x3D1C88, Num(1.0f), Num(0.0f));
            i32(self + 0x23C) = call(f_00234E28, 0x21B7B0, i32(frame.sp + 0x514), v679, i32(frame.sp + 0x520));
            i32(self + 0x50C) = call(f_00355290, 0x21B7C4, 0x4072C8 /* "xray.tex" */, 0);
            i32(self + 0x264) = call(f_0034CE78, 0x21B7D4, 0x4072D8 /* "spin_l.mod" */);
            i32(self + 0x268) = call(f_0034CE78, 0x21B7E4, 0x4072E8 /* "spin_r.mod" */);
            i32(self + 0x240) = call(f_0034CE78, 0x21B7F4, 0x4072F8 /* "arm_ul.mod" */);
            i32(self + 0x244) = call(f_0034CE78, 0x21B804, 0x407308 /* "arm_ur.mod" */);
            i32(self + 0x248) = call(f_0034CE78, 0x21B814, 0x407318 /* "arm_ll.mod" */);
            i32(self + 0x24C) = call(f_0034CE78, 0x21B824, 0x407328 /* "arm_lr.mod" */);
            i32(self + 0x250) = call(f_0034CE78, 0x21B834, 0x407338 /* "arm_sl.mod" */);
            v774 = call(f_0034CE78, 0x21B844, 0x407348 /* "arm_sr.mod" */);
            v777 = i32(frame.sp + 0x524);
            i32(self + 0x254) = v774;
            v784 = call_at(i32(i32(v777) + 0x18), 0x21B864, v777, 0x407358 /* "xray_model" */, 0x407368 /* "xray.mod" */);
            v790 = call(f_0012E870, 0x21B874, 4, 0x407358 /* "xray_model" */);
            i32(self + 0x53C) = call(f_0021CDF8, 0x21B880, v790, v784);
            call(f_003A7068, 0x21B898, i32(frame.sp + 0x54C), 0x407378 /* "%s.car/bone.mvl" */, i32(frame.sp + 0x514));
            if (call(f_001326F8, 0x21B8A0, i32(frame.sp + 0x54C)) != 0) {
                i32(self + 0x200) = 0;
            } else {
                call(f_003A7068, 0x21B8BC, i32(frame.sp + 0x54C), 0x407388 /* "%s.car/bone.val" */, i32(frame.sp + 0x514));
                i32(self + 0x200) = 0;
            }
            v816 = 0;
            v817 = 0;
            v820 = call(f_00134DD0, 0x21B8D4, i32(frame.sp + 0x54C));
            v823 = i32(frame.sp + 0x564);
            for (;;) {
                v826 = v817 + 1;
                call(f_003A7068, 0x21B980, v823, 0x407398 /* "bonesurf_%d" */, v826);
                if (call_at(i32(i32(v820) + 0x10), 0x21B994, v820, v823) == 0) {
                    i32(self + 0x20C) = i32(self + 0x20C) | (~v816 & 1);
                    if (i32(self + 0x200) == 0) {
                        i32(self + 0x204) = 0;
                        i32(self + 0x20C) = -1;
                        i32(self + 0x200) = 1;
                        i32(self + 0x208) = i32(i32(frame.sp + 0x51C) + 0x1C);
                    }
                    call(f_00134D60, 0x21B9EC, v820);
                    call(f_003A7068, 0x21BA00, frame.sp, 0x4073D8 /* "%s.car/efx.val" */, i32(frame.sp + 0x514));
                    v864 = i32(frame.sp + 0x538);
                    i32(frame.sp + 0x2B0) = 0;
                    f32(v864 + 4) = 2.0f;
                    i32(frame.sp + 0x2B8) = 0;
                    v869 = i32(frame.sp + 0x2B8);
                    u64(self + 0x620) = u64(frame.sp + 0x2B0);
                    i32(self + 0x628) = v869;
                    i32(frame.sp + 0x2B0) = 0;
                    f32(v864 + 4) = 1.0f;
                    i32(frame.sp + 0x2B8) = 0;
                    v871 = i32(frame.sp + 0x2B8);
                    u64(self + 0x608) = u64(frame.sp + 0x2B0);
                    i32(self + 0x610) = v871;
                    f32(self + 0x5FC) = 1.0f;
                    v872 = i32(frame.sp + 0x568);
                    i32(v872 + 4) = 0;
                    i32(v872 + 8) = 0;
                    i32(v872 + 0xC) = 0;
                    f32(v872 + 0x10) = 1.0f;
                    i32(v872 + 0x14) = 0;
                    i32(v872 + 0x18) = 0;
                    i32(v872 + 0x1C) = 0;
                    f32(v872 + 0x20) = 1.0f;
                    i32(self + 0x620) = 0;
                    v873 = i32(frame.sp + 0x574);
                    i32(self + 0x63C) = -1;
                    i32(v873 + 8) = 0;
                    i32(v873 + 4) = 0;
                    i32(self + 0x638) = -1;
                    v874 = call(f_00337718, 0x21BA9C);
                    i32(self + 0x644) = 0;
                    i32(self + 0x648) = 0;
                    i32(self + 0x640) = v874;
                    v878 = call(f_001326F8, 0x21BAB0, frame.sp);
                    if (v878 != 0) {
                        v883 = call(f_00134DD0, 0x21BAC0, frame.sp);
                        if (call_at(i32(i32(v883) + 0x10), 0x21BAE0, v883, 0x4073E8 /* "siren" */) != 0) {
                            v897 = call(f_00120C80, 0x21BAF0);
                            v901 = call(f_00125388, 0x21BAF8, v897);
                            if (((i32(v901 + 8) >> 0xE) & 1) != 0) {
                                v912 = call_at(i32(i32(v883) + 8), 0x21BB1C, v883, 0x4073E8 /* "siren" */);
                                if (call_at(i32(i32(v912) + 0xC), 0x21BB3C, v912, 0x4073F0 /* "offset" */) != 0) {
                                    call_at(i32(i32(v912) + 0x34), 0x21BB58, i32(frame.sp + 0x538), v912, 0x4073F0 /* "offset" */);
                                    v936 = i32(frame.sp + 0x2B8);
                                    u64(self + 0x620) = u64(frame.sp + 0x2B0);
                                    i32(self + 0x628) = v936;
                                }
                                if (call_at(i32(i32(v912) + 0xC), 0x21BB8C, v912, 0x4073F8 /* "axis" */) != 0) {
                                    call_at(i32(i32(v912) + 0x34), 0x21BBA8, i32(frame.sp + 0x538), v912, 0x4073F8 /* "axis" */);
                                    v957 = i32(frame.sp + 0x2B8);
                                    u64(self + 0x608) = u64(frame.sp + 0x2B0);
                                    i32(self + 0x610) = v957;
                                }
                                i32(self + 0x614) = 0;
                                i32(self + 0x618) = 0;
                                f32(self + 0x61C) = 1.0f;
                                v959 = i32(frame.sp + 0x568);
                                if (v959 == i32(frame.sp + 0x56C)) {
                                    v962 = i32(frame.sp + 0x56C);
                                } else {
                                    v961 = i32(frame.sp + 0x56C);
                                    if (v959 != self + 0x614) {
                                        f32(self + 0x5FC) = f32(v961 + 4) * 1.0f - f32(v961 + 8) * f32(self + 0x618);
                                        v972 = i32(frame.sp + 0x568);
                                        f32(v972 + 4) = f32(v961 + 8) * f32(self + 0x614) - f32(self + 0x608) * f32(self + 0x61C);
                                        f32(v972 + 8) = f32(self + 0x608) * f32(self + 0x618) - f32(v961 + 4) * f32(self + 0x614);
                                        goto L21BC80;
                                    }
                                    v962 = i32(frame.sp + 0x56C);
                                }
                                r981 = f32(self + 0x618);
                                r982 = f32(v962 + 8);
                                r983 = f32(v962 + 4);
                                r986 = f32(self + 0x614);
                                f32(self + 0x5FC) = r983 * 1.0f - r982 * r981;
                                r987 = f32(self + 0x608);
                                v988 = i32(frame.sp + 0x568);
                                f32(v988 + 4) = r982 * r986 - r987 * 1.0f;
                                f32(v988 + 8) = r987 * r981 - r983 * r986;
L21BC80:
                                v993 = i32(frame.sp + 0x568);
                                if (v993 + 0x18 != i32(frame.sp + 0x568)) {
                                    v997 = i32(frame.sp + 0x568);
                                    if (v993 + 0x18 != v993 + 0xC) {
                                        r1000 = f32(v997 + 8);
                                        f32(v997 + 0x18) = f32(v997 + 4) * f32(v993 + 0x14) - r1000 * f32(v993 + 0x10);
                                        f32(v993 + 0x1C) = r1000 * f32(v997 + 0xC) - f32(v997) * f32(v993 + 0x14);
                                        f32(v993 + 0x20) = f32(v997) * f32(v993 + 0x10) - f32(v997 + 4) * f32(v997 + 0xC);
                                        goto L21BD30;
                                    }
                                }
                                v1015 = i32(frame.sp + 0x568);
                                r1016 = f32(v993 + 0x10);
                                r1017 = f32(v993 + 0x14);
                                r1018 = f32(v1015 + 4);
                                r1019 = f32(v1015 + 8);
                                r1020 = f32(v1015 + 0xC);
                                r1023 = f32(v1015);
                                f32(v1015 + 0x18) = r1018 * r1017 - r1019 * r1016;
                                f32(v993 + 0x20) = r1023 * r1016 - r1018 * r1020;
                                f32(v993 + 0x1C) = r1019 * r1020 - r1023 * r1017;
L21BD30:
                                if (call_at(i32(i32(v912) + 0x30), 0x21BD4C, v912, 0x407400 /* "show_model" */, 0) != 0) {
                                    v1047 = call_at(i32(i32(v912) + 0x18), 0x21BD70, v912, 0x407410 /* "mod" */, i32(0x3D1C78));
                                    i32(self + 0x638) = call(f_0034CE78, 0x21BD78, v1047);
                                }
                                v1062 = call_at(i32(i32(v912) + 0x18), 0x21BD9C, v912, 0x407418 /* "flare_texture" */, i32(0x3D1C7C));
                                i32(self + 0x63C) = call(f_00355290, 0x21BDA8, v1062, 0);
                                i32(self + 0x648) = 1;
                            }
                        }
                        v878 = call(f_00134D60, 0x21BDBC, v883);
                    }
                    return ret(v878);
                }
                v1091 = call_at(i32(i32(v820) + 8), 0x21B8F0, v820, i32(frame.sp + 0x564));
                v1098 = v817 * 0xC;
                v1099 = i32(v1091);
                i32(self + 0x200) = v826;
                v817 = v826;
                v1106 = self + v1098 + 0x204;
                v1107 = call_at(i32(v1099 + 0x1C), 0x21B924, v1091, 0x4073A8 /* "first_bone" */, 0x400000 /* "rdtrdmg.sfx" */);
                v1110 = i32(v1091);
                i32(v1106) = v1107;
                v1116 = call_at(i32(v1110 + 0x1C), 0x21B940, v1091, 0x4073B8 /* "last_bone" */, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
                v1119 = i32(v1091);
                i32(v1106 + 4) = v1116;
                v1124 = call_at(i32(v1119 + 0x14), 0x21B958, v1091, 0x4073C8 /* "group_mask" */);
                v1128 = call(f_0034CB18, 0x21B960, v1124);
                i32(v1106 + 8) = v1128;
                v816 |= v1128;
            }
        }
    }
}
DECOMP_PORT_INSIDE(0021ABF8, kDiffNoResult)

static void decomp_0021BDF0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x3C) = b + i32(self + 0x34);
    int32_t v22 = call(f_002DCE40, 0x21BE44, self + 0x54);
    call(f_00213140, 0x21BE54, i32(self + 0x40), i32(self + 0x3C));
    call(f_00217A50, 0x21BE7C, self + 0x298, i32(v22), i32(self + 0x228), 0x407450 /* "speedometer" */, i32(self + 0x3C) + 0x4C, Num(0.44444445f), Num(0.0f));
    int32_t v43 = i32(v22);
    int32_t v47 = i32(v43);
    int32_t v49 = i32(v47 + 0x54);
    i32(self + 0x4E4) = i32(self + 0x3C) + 0x4C;
    int32_t v51 = call_at(v49, 0x21BEA0, v43, 0x407460 /* "speedo_slider" */, v47);
    if (v51 == 0) {
        f32(self + 0x4E8) = 0.0f;
        f32(self + 0x4F4) = 0.0f;
        f32(self + 0x4F0) = 0.0f;
        f32(self + 0x4EC) = 0.0f;
    } else {
        call_at(i32(i32(v51) + 0x34), 0x21BEC4, frame.sp + 0x10, v51, 0x406F60 /* "val1" */);
        u64(frame.sp) = u64(frame.sp + 0x10);
        i32(frame.sp + 8) = i32(frame.sp + 0x18);
        call_at(i32(i32(v51) + 0x34), 0x21BEF8, frame.sp + 0x20, v51, 0x406F68 /* "val2" */);
        u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
        i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
        Num r85 = f32(frame.sp) * 0.44444445f;
        Num r87 = f32(frame.sp + 0x10) * 0.44444445f;
        Num r88 = f32(frame.sp + 4) * 0.0254f;
        Num r90 = f32(frame.sp + 0x14) * 0.0254f;
        f32(frame.sp) = r85;
        f32(frame.sp + 0x10) = r87;
        f32(frame.sp + 4) = r88;
        f32(frame.sp + 0x14) = r90;
        f32(frame.sp + 0x18) = f32(frame.sp + 0x18) * 0.0254f;
        Num r96 = (r90 - r88) / (r87 - r85);
        f32(frame.sp + 8) = f32(frame.sp + 8) * 0.0254f;
        f32(self + 0x4E8) = r96;
        f32(self + 0x4EC) = f32(frame.sp + 4) - r96 * f32(frame.sp);
        Num r107 = (f32(frame.sp + 0x18) - f32(frame.sp + 8)) / (f32(frame.sp + 0x10) - f32(frame.sp));
        f32(self + 0x4F0) = r107;
        f32(self + 0x4F4) = f32(frame.sp + 8) - r107 * f32(frame.sp);
    }
    call(f_00217A50, 0x21C010, self + 0x2EC, i32(v22), i32(self + 0x228), 0x407470 /* "tachometer" */, i32(self + 0x3C) + 0x34, Num(1.0f), Num(0.0f));
    call(f_00217A50, 0x21C044, self + 0x340, i32(v22), i32(self + 0x228), 0x407480 /* "oil_pressure_gauge" */, i32(self + 0x3C) + 0x270, Num(1.0f), Num(0.0f));
    call(f_00217A50, 0x21C06C, self + 0x394, i32(v22), i32(self + 0x228), 0x407498 /* "oil_temp_gauge" */, i32(self + 0x3C) + 0x26C, Num(254.77777f), Num(254.22223f));
    call(f_00217A50, 0x21C094, self + 0x3E8, i32(v22), i32(self + 0x228), 0x4074A8 /* "water_temp_gauge" */, i32(self + 0x3C) + 0x260, Num(254.77777f), Num(254.22223f));
    call(f_00217A50, 0x21C0BC, self + 0x43C, i32(v22), i32(self + 0x228), 0x4074C0 /* "fuel_gauge" */, i32(self + 0x3C) + 0x278, Num(1.0f), Num(0.0f));
    return ret(call(f_002DCCE8, 0x21C0C4, v22));
}
DECOMP_PORT(0021BDF0, kDiffNoResult)

static void decomp_0021C0F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4074D0;
    return tail(f_00218038, self, b);
}
DECOMP_PORT(0021C0F0, 0)

static void decomp_0021C108(void) {
    const int32_t self = arg(0);
    i32(i32(self + 0x3C) + 0x25C) = 1;
    return tail(f_00218E68);
}
DECOMP_PORT(0021C108, 0)

static void decomp_0021C118(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x407530;
    return tail(f_00218038, self, b);
}
DECOMP_PORT(0021C118, 0)

// VisualCarCloneShared
static void decomp_0021C130(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(b + 0xBCC);
    int32_t v8 = visual_car(v1 * 4 + 0x3D1C90);
    i32(self + 0x21C) = v8 + 0x74;
    i32(self + 0x220) = v8 + 0xF8;
    i32(self + 0x224) = v8 + 0x1F8;
    return tail(f_0021A3B0, self, b);
}
DECOMP_PORT(0021C130, 0)

static void decomp_0021C168(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(self + 0x70);
    if (v3 == -1) return ret(-1);
    return tail(f_0034BDA8, v3, self + 4, 0, i32(self + 0x74));
}
DECOMP_PORT(0021C168, 0)

static void decomp_0021C190(void) {
    Frame frame(0x10);
    call(f_00119290, 0x21C1A4, 0x496278);
    i32(0x496270) = (int32_t)0xFFFF0000u;
    f32(0x49626C) = 0.78539824f;
    f32(0x496268) = 1.0471977f;
    return ret_f(1.0471977f, (int32_t)0xFFFF0000u);
}
DECOMP_PORT(0021C190, kDiffFloatRet)

static void decomp_0021C1E8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00213E88, 0x21C204, self, b);
    uint64_t v13 = u64(b + 8);
    uint64_t v14 = u64(b + 0x10);
    uint64_t v15 = u64(b + 0x18);
    u64(self + 0x3C) = u64(b);
    u64(self + 0x44) = v13;
    u64(self + 0x4C) = v14;
    u64(self + 0x54) = v15;
    uint64_t v16 = u64(b + 0x20);
    uint64_t v17 = u64(b + 0x28);
    uint64_t v18 = u64(b + 0x30);
    int32_t v19 = i32(b + 0x38);
    u64(self + 0x5C) = v16;
    u64(self + 0x64) = v17;
    u64(self + 0x6C) = v18;
    i32(self + 0x74) = v19;
    return ret(v16);
}
DECOMP_PORT(0021C1E8, 0)

static void decomp_0021C290(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00213F28, 0x21C2B0, self);
    i32(self) = 0x407500;
    call(f_00213578, 0x21C2CC, self, b);
    call(f_003A5FD0, 0x21C2DC, self + 0x3C, 0, 0x3C);
    return ret(self);
}
DECOMP_PORT(0021C290, 0)

static void decomp_0021C2F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00217DF0, 0x21C30C, self, b, c);
    i32(self) = 0x407530;
    return ret(self);
}
DECOMP_PORT(0021C2F8, 0)

static void decomp_0021C330(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0021C330, 0)

static void decomp_0021C338(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00217DF0, 0x21C34C, self, b, c);
    i32(self) = 0x4074D0;
    return ret(self);
}
DECOMP_PORT(0021C338, 0)

static void decomp_0021C3C8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v42;
    int32_t v45;
    int32_t v59;
    int32_t v9 = 0;
    int32_t v14 = self + 0x5E8;
    int32_t v18 = 1;
    int32_t v20 = v14 + 4;
    for (;;) {
        int32_t v21 = i32(b + 0x10);
        int32_t v26 = call_at(i32(i32(v21) + 0x14), 0x21C430, v21, 0x407440 /* "wheel_class" */);
        int32_t v29 = i32(self + 0x40);
        for (;;) {
            int32_t v30 = v9;
            v9 += 2;
            i32(v14) = call(f_002216B0, 0x21C464, v26, v29, v30);
            v14 += 8;
            if ((uint32_t)v18 >= (uint32_t)2) {
                int32_t v46 = i32(b + 0x14);
                v42 = call_at(i32(i32(v46) + 0x14), 0x21C4B0, v46, 0x407440 /* "wheel_class" */);
                v45 = i32(self + 0x40);
            } else {
                int32_t v37 = i32(b + 0x10);
                v42 = call_at(i32(i32(v37) + 0x14), 0x21C490, v37, 0x407440 /* "wheel_class" */);
                v45 = i32(self + 0x40);
            }
            i32(v20) = call(f_002216B0, 0x21C4C0, v42, v45, v18);
            v59 = v9 < 4;
            if (v59 == 0) return ret(v59);
            v18 = v9 + 1;
            v20 = v14 + 4;
            if ((uint32_t)v9 < (uint32_t)2) break;
            int32_t v70 = i32(b + 0x14);
            v26 = call_at(i32(i32(v70) + 0x14), 0x21C450, v70, 0x407440 /* "wheel_class" */);
            v29 = i32(self + 0x40);
        }
    }
}
DECOMP_PORT(0021C3C8, kDiffNoResult)

static void decomp_0021C4F8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    call(f_003A7068, 0x21C51C, frame.sp, 0x407428 /* "%sd.tex" */, self + 0x54);
    if (call(f_001326F8, 0x21C524, frame.sp) == 0) call(f_003A7068, 0x21C53C, frame.sp, 0x407430 /* "damage.tex" */);
    i32(self + 0x504) = -1;
    return ret(-1);
}
DECOMP_PORT(0021C4F8, 0)

static void decomp_0021C558(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    Num r10;
    call(f_002214D8, 0x21C570, i32(self + b * 4 + 0x5E8));
    v8 = result();
    r10 = result_f();
    return ret_f(r10, v8);
}
DECOMP_PORT(0021C558, kDiffFloatRet | kDiffNoResult)

static void decomp_0021C580(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 4 + 0x5E8) + 0x14);
}
DECOMP_PORT(0021C580, 0)

static void decomp_0021C598(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v26;
    Num r11 = call_f(f_0034FA48, 0x21C5B8, self + 0x28);
    Num r15 = call_f(f_0034F620, 0x21C5C0);
    Num r19 = call_f(f_00211318, 0x21C5C8);
    Num r20 = r15 * r19;
    int32_t v21 = i32(self + 0x5E0);
    int32_t v22 = 0;
    if (v21 - 1 <= 0) {
        v26 = self + 0x560;
        v22 = v21 - 1;
    } else {
        v26 = self + 0x560;
        int32_t v28 = v22 + 1;
        for (;;) {
            Num r31 = f32(self + v28 * 8 + 0x564);
            r19 = r31 * r31;
            if (r11 * (r20 * r20) < r19) break;
            v22 = v28;
            v28 = v22 + 1;
            if (v22 >= v21 - 1) {
                v22 = v21 - 1;
                break;
            }
        }
    }
    return ret_f(r19, i32(v26 + v22 * 8));
}
DECOMP_PORT(0021C598, kDiffFloatRet)

static void decomp_0021C658(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x78));
}
DECOMP_PORT(0021C658, 0)

static void decomp_0021C660(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(0021C660, kDiffNoResult)

static void decomp_0021C670(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0034F570, 0x21C688, Num(f32(self + 0x558)));
    call(f_0034F5A0, 0x21C690, i32(self + 0x55C));
    call(f_00220698, 0x21C6A0, i32(self + 0x5E8), Num(f32(i32(self + 0x3C) + 0xA4)));
    call(f_00220698, 0x21C6B0, i32(self + 0x5EC), Num(f32(i32(self + 0x3C) + 0x100)));
    call(f_00220698, 0x21C6C0, i32(self + 0x5F0), Num(f32(i32(self + 0x3C) + 0x15C)));
    return ret(call(f_00220698, 0x21C6D0, i32(self + 0x5F4), Num(f32(i32(self + 0x3C) + 0x1B8))));
}
DECOMP_PORT(0021C670, 0)

// VisualCarSelectLodIndex
static void decomp_0021C6E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v35;
    int32_t v37;
    int32_t v38;
    Num r13;
    Num r17;
    int32_t v18;
    Num r20;
    Num r22;
    int32_t v24;
    int32_t i;
    int32_t v26;
    int32_t v28;
    int32_t v31;
    f32(self + 0x548) = call_f(f_0034FA98, 0x21C6FC, self + 0x28);
    r13 = call_f(f_0034F620, 0x21C704);
    r17 = call_f(f_00211318, 0x21C70C);
    v18 = i32(self + 0x224);
    r20 = f32(self + 0x548);
    r22 = r20 * (r13 * r17);
    i32(self + 0x54C) = i32(v18) - 1;
    f32(self + 0x548) = r22;
    v24 = i32(v18);
    i = 0;
    if (v24 > 0) {
        v26 = i32(self + 0x220);
        r20 = f32(v26);
        if (!(r22 < r20)) {
            v28 = i32(self + 0x550);
            for (;;) {
                ++i;
                v31 = i * 0x10;
                if (i >= v24) goto L21C790;
                r20 = f32(v31 + v26);
                if (f32(self + 0x548) < r20) {
                    i32(self + 0x54C) = i;
                    goto L21C790;
                }
                v24 = i32(v18);
            }
        } else {
            i32(self + 0x54C) = 0;
        }
    }
    v28 = i32(self + 0x550);
L21C790:
    v35 = i32(self + 0x54C);
    if (v35 >= v28) {
        v37 = i32(v18);
    } else {
        i32(self + 0x54C) = v28;
        v35 = v28;
        v37 = i32(v18);
    }
    v38 = v35 < v37;
    if (v38 == 0) {
        v38 = v37 - 1;
        i32(self + 0x54C) = v38;
    }
    return ret_f(r20, v38);
}
DECOMP_PORT_INSIDE(0021C6E0, kDiffFloatRet)

static void decomp_0021C7D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9;
    if (call(f_00212E20, 0x21C7E4) == 0) {
        int32_t v11 = call(f_002112E8, 0x21C7FC, -1);
        int32_t v19 = i32(self + 0x40);
        if (!(f32(i32(self + 0x3C) + 0x1EC) < 1.0f)) {
            v9 = 0;
            if (v11 == v19) return ret(v9);
        }
        v9 = 1;
    } else {
        v9 = 0;
    }
    return ret(v9);
}
DECOMP_PORT(0021C7D0, 0)

static void decomp_0021C848(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1 = i32(self);
    f32(b) = f32(v1) * f32(self + 4) + f32(self + 8);
    Num r9 = f32(self + 0xC);
    f32(c) = f32(v1) * r9 + f32(self + 0x10);
    return ret_f(r9, v1);
}
DECOMP_PORT(0021C848, kDiffFloatRet)

static void decomp_0021C880(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r68;
    i32(self) = d;
    uint64_t v21 = call_at(i32(i32(b) + 0x54), 0x21C8BC, b, c, c, d, x0, x1);
    uint64_t v24 = v21;
    if (v24 == 0) {
        r68 = 0.0f;
        f32(self + 4) = 0.0f;
        f32(self + 0x10) = 0.0f;
        f32(self + 0xC) = 0.0f;
        f32(self + 8) = 0.0f;
    } else {
        call_at(i32(i32(v24) + 0x34), 0x21C8E0, frame.sp + 0x10, v24, 0x406F60 /* "val1" */);
        u64(frame.sp) = u64(frame.sp + 0x10);
        i32(frame.sp + 8) = i32(frame.sp + 0x18);
        call_at(i32(i32(v24) + 0x34), 0x21C914, frame.sp + 0x20, v24, 0x406F68 /* "val2" */);
        v21 = u64(frame.sp + 0x20);
        u64(frame.sp + 0x10) = v21;
        i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
        Num r58 = f32(frame.sp + 0x18) * 0.0254f;
        Num r60 = f32(frame.sp + 0x10) * x0 - x1;
        Num r61 = f32(frame.sp) * x0 - x1;
        Num r62 = f32(frame.sp + 8) * 0.0254f;
        f32(frame.sp + 0x18) = r58;
        Num r63 = f32(frame.sp + 4) * 0.0254f;
        f32(frame.sp + 0x10) = r60;
        Num r64 = f32(frame.sp + 0x14) * 0.0254f;
        f32(frame.sp) = r61;
        Num r65 = r60 - r61;
        f32(frame.sp + 8) = r62;
        f32(frame.sp + 4) = r63;
        f32(frame.sp + 0x14) = r64;
        r68 = (r58 - r62) / r65;
        Num r69 = (r64 - r63) / r65;
        f32(self + 0xC) = r68;
        f32(self + 4) = r69;
        f32(self + 0x10) = r62 - r68 * r61;
        f32(self + 8) = r63 - r69 * r61;
    }
    return ret_f(r68, v21);
}
DECOMP_PORT(0021C880, kDiffFloatRet)

static void decomp_0021C9F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00213FE0, self, b);
}
DECOMP_PORT(0021C9F8, 0)

static void decomp_0021CA00(void) {
    return ret(1);
}
DECOMP_PORT(0021CA00, 0)

static void decomp_0021CA08(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x554));
}
DECOMP_PORT(0021CA08, kDiffFloatRet)

static void decomp_0021CA10(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x4F8));
}
DECOMP_PORT(0021CA10, 0)

static void decomp_0021CA18(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x4FC));
}
DECOMP_PORT(0021CA18, 0)

static void decomp_0021CA20(void) {
    const int32_t self = arg(0);
    return ret(visual_car(self * 4 + 0x3D1C90));
}
DECOMP_PORT(0021CA20, 0)

static void decomp_0021CA38(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x3C));
}
DECOMP_PORT(0021CA38, 0)

static void decomp_0021CA40(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x40));
}
DECOMP_PORT(0021CA40, 0)

static void decomp_0021CA48(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0034FC68, 0x21CA5C);
    Num r15 = f32(self + 0x28) - f32(v6 + 0x24);
    f32(frame.sp) = r15;
    Num r18 = f32(self + 0x2C) - f32(v6 + 0x28);
    f32(frame.sp + 4) = r18;
    Num r22 = f32(self + 0x30) - f32(v6 + 0x2C);
    f32(frame.sp + 8) = r22;
    return ret_f(r15 * f32(v6 + 0x18) + r18 * f32(v6 + 0x1C) + r22 * f32(v6 + 0x20), v6);
}
DECOMP_PORT(0021CA48, kDiffFloatRet)

static void decomp_0021CAC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0021CAC0, 0)

static void decomp_0021CAC8(void) {
    return ret(0);
}
DECOMP_PORT(0021CAC8, 0)

static void decomp_0021CAD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0021CAD0, 0)

static void decomp_0021CAD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0021CAD8, 0)
