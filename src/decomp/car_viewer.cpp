// The car that turns in a menu, controller test, and the page of statistics.
// Files: rating.lyt, trackpoint.lyt, arialbi.gtx, arrow1.img, arrow2.img, race.res, %s.car, %s.car/lod.val, *%s.car/lod.val, stock1.tex, %s1.tex,
// 01c.tex, template01c.tex, empty.tex, Helmet.tex, helmet1.tex, %s.car/low1.mod, *%s.car/low1.mod, paintkit.res/paint.mod, %s.car/physics.val,
// *%s.car/physics.val, shopshad.tex.
// Names it looks up (settings, widgets, parts): Reverse, Brake, Gas, Steering, Look, Back, league, circle_list, player_title, total_points, points1,
// points2, points3, points4, track, points, wins5, track_image, tracks, top51, times1, wins2, times2, top101, top102, top103, top104, top105, key,
// lap5, lap6, lap1, lap2, lap3, lap4, lap7, wins3, lap8, lap9, lap10, wins1, wins4, top55, top52, top53, top54, low, base_tex, base_texa, tex,
// front, wheel_class, rear, Chassis, wheelbase, ftrack, rtrack, ride, tire_diameter, mid.
// Memory it takes, bytes: "ttable" 48.
// State: 0x3D7548, 0x4A8190, 0x3D754C, 0x4A81C0, 0x4A81C8, 0x4A81B8, 0x3D753C, 0x415844, 0x415846, 0x415845.
// Called by: paint_shop, menu_controls, menu_cars, menu_players, menu_movies, menu_extras, menu_main.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/car_view.h"
#include "layout/menus.h"
#include "layout/page.h"

extern "C" {
void f_001091D8(void), f_00109C80(void), f_00109E08(void), f_001111E8(void), f_001125C0(void), f_00119290(void), f_00119428(void);
void f_00119488(void), f_00123A58(void), f_00128940(void), f_00128AF0(void), f_0012A220(void), f_0012A280(void), f_0012A460(void);
void f_0012A508(void), f_0012DC30(void), f_0012E870(void), f_001326F8(void), f_00132798(void), f_00132890(void), f_00133568(void);
void f_00134D60(void), f_00134DD0(void), f_0013D2C0(void), f_0013D2D0(void), f_0013D3E0(void), f_0013D480(void), f_0013D4B0(void);
void f_00181EA0(void), f_001832A8(void), f_0018A938(void), f_00205EA0(void), f_002068C0(void), f_00211230(void), f_0021F1E8(void);
void f_0021F208(void), f_0021F228(void), f_00220740(void), f_00221328(void), f_00221670(void), f_00270C10(void), f_00271420(void);
void f_00271490(void), f_00271500(void), f_00271570(void), f_002718F8(void), f_00273790(void), f_00273890(void), f_00273988(void);
void f_00273D80(void), f_00273E88(void), f_00274048(void), f_002740B0(void), f_002741E0(void), f_00274268(void), f_00274598(void);
void f_00279648(void), f_0028D640(void), f_0028D6E8(void), f_00294798(void), f_002947A8(void), f_00294BC8(void), f_00294D40(void);
void f_00294D68(void), f_002979A8(void), f_00297B60(void), f_00298900(void), f_00298B00(void), f_0029B0E8(void), f_0029B2D0(void);
void f_0029E6E0(void), f_0029FB78(void), f_002A9080(void), f_002AAE80(void), f_002AB540(void), f_002AB9C8(void), f_002AB9F8(void);
void f_002AC210(void), f_002ADA88(void), f_002AFB18(void), f_002B0BC0(void), f_002B0D20(void), f_002B0FB0(void), f_002B0FB8(void);
void f_002B1270(void), f_002B17F8(void), f_002B18A0(void), f_002B1948(void), f_002B1E78(void), f_002B36B0(void), f_002B38F8(void);
void f_002B3900(void), f_002B5AD8(void), f_002B5D88(void), f_002B5D90(void), f_002B5D98(void), f_002B5E58(void), f_002B6008(void);
void f_002B6010(void), f_002B6018(void), f_002B60D0(void), f_002B6188(void), f_002B6240(void), f_002B6268(void), f_002B62C8(void);
void f_002B63C0(void), f_002B6518(void), f_002B6568(void), f_002B65F8(void), f_002B67D0(void), f_002B6848(void), f_002DA480(void);
void f_00331DF0(void), f_00331E48(void), f_00335278(void), f_00349078(void), f_00349288(void), f_0034A080(void), f_0034A098(void);
void f_0034A0C8(void), f_0034B968(void), f_0034BDA8(void), f_0034BF78(void), f_0034C1F8(void), f_0034CA70(void), f_0034CB98(void);
void f_0034CEF0(void), f_0034D988(void), f_0034DB70(void), f_0034E120(void), f_0034E198(void), f_0034E788(void), f_0034E7E8(void);
void f_0034E880(void), f_0034F5A0(void), f_0034F670(void), f_0034F710(void), f_0034F760(void), f_0034F888(void), f_0034F928(void);
void f_00354D08(void), f_00354E08(void), f_0039BB28(void), f_0039BD68(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void);
void f_003A778C(void), f_003A78A0(void), f_003A7E30(void);
}

using namespace decomp_lang;

// WheelTestToggle
static void decomp_002AAC58(void) {
    Frame frame(0x20);
    int32_t v30;
    int32_t v5 = i32(0x3D753C);
    int32_t v6 = i32(v5 + 0x3C);
    int32_t v8 = v6 ^ 1;
    if (v6 == 0) {
        v30 = 0;
    } else {
        i32(v5 + 0x3C) = v8;
        if (v8 == 0) {
            call(f_00271490, 0x2AACE4, 1);
            int32_t v35 = i32(v5 + 0x18);
            int32_t v39 = i32(0x415840 /* " Setup" */);
            int32_t v40 = i8(0x415844);
            u64(v35) = u64(0x415838 /* "X - Test Setup" */);
            i32(v35 + 8) = v39;
            i8(v35 + 0xC) = v40;
            int32_t v42 = i8(0x415846);
            i8(v35 + 0xD) = i8(0x415845);
            i8(v35 + 0xE) = v42;
            v30 = 1;
        } else {
            call(f_00271420, 0x2AAC88, 1);
            call(f_002AAE80, 0x2AAC90, i32(v5 + 0x1C));
            call(f_002A9080, 0x2AAC98, i32(v5 + 0x1C));
            call(f_001832A8, 0x2AACA0);
            int32_t v24 = i32(v5 + 0x18);
            uint64_t v28 = u64(0x415850 /* " Testing" */);
            int32_t v29 = i8(0x415858);
            u64(v24) = u64(0x415848 /* "X - Stop Testing" */);
            u64(v24 + 8) = v28;
            i8(v24 + 0x10) = v29;
            v30 = 1;
        }
    }
    return ret(v30 ^ 1);
}
DECOMP_PORT(002AAC58, 0)

// WheelTestDefaults
static void decomp_002AAD48(void) {
    Frame frame(0x20);
    int32_t v5 = i32(0x4A81AC);
    call(f_003A5FD0, 0x2AAD6C, v5, 0, 0x30);
    f32(v5 + 0xC) = 0.05f;
    f32(v5 + 0x20) = 0.5f;
    f32(v5 + 0x10) = 1.0f;
    f32(v5 + 0x18) = 0.1f;
    f32(v5 + 0x1C) = 0.35f;
    i32(v5 + 0x2C) = 1;
    i32(v5) = 1;
    i32(v5 + 4) = 1;
    i32(v5 + 8) = 1;
    i32(v5 + 0x14) = 0;
    i32(v5 + 0x24) = 0;
    i32(v5 + 0x28) = 0;
    return ret_f(0.5f, 0);
}
DECOMP_PORT(002AAD48, kDiffFloatRet)

// WheelEffectDefaults
static void decomp_002AADE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x2AAE04, self, 0, 0x30);
    f32(self + 0xC) = 0.05f;
    f32(self + 0x20) = 0.5f;
    f32(self + 0x10) = 1.0f;
    f32(self + 0x18) = 0.1f;
    f32(self + 0x1C) = 0.35f;
    i32(self + 0x2C) = 1;
    i32(self) = 1;
    i32(self + 4) = 1;
    i32(self + 8) = 1;
    i32(self + 0x14) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0;
    return ret(1);
}
DECOMP_PORT(002AADE8, kDiffNoResult)

// WheelTestReadPage
static void decomp_002AAE80(void) {
    const int32_t self = arg(0);
    Num r1 = f32(self + 0x20);
    Num r6 = 1.0f - r1;
    int32_t v15 = i32(self + 0x2C) == 1;
    i32(self + 4) = i32(self + 0x28) == 0;
    i32(self + 8) = v15;
    f32(self + 0x10) = max(r6 + r6, 0.0f);
    f32(self + 0x14) = max(0.0f, min(1.0f - (r1 + r1), 1.0f));
    i32(self) = i32(self + 0x24) == 0;
    return ret(v15);
}
DECOMP_PORT(002AAE80, kDiffNoResult)

// WheelTestPageKeyDown
static void decomp_002AAEE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    int32_t v1 = b & 0xFFFF;
    if (v1 != 0x1B) {
        if (v1 >= 0x1C) {
            if (v1 == 0x20 || v1 == 0x6F) return ret(0);
            v8 = i32(self + 0x3C);
        } else {
            if (v1 == 0xD) return ret(0);
            v8 = i32(self + 0x3C);
        }
        return ret(v8 != 0);
    }
    return ret(0);
}
DECOMP_PORT(002AAEE0, 0)

// WheelTestPageUpdate
static void decomp_002AAF30(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0x3C);
    if (v7 == 0) return ret(v7);
    Num r11 = call_f(f_002718F8, 0x2AAF58);
    Num r15 = f32(self + 0x34) + r11;
    f32(self + 0x34) = r15;
    if (0.25f < r15) {
        i32(self + 0x34) = 0;
        call(f_001832A8, 0x2AAF80);
    }
    Num r23 = call_f(f_002718F8, 0x2AAF88);
    call(f_00181EA0, 0x2AAF90, r23);
    int32_t v28 = i32(0x4A8190);
    Num r35 = call_f_at(i32(i32(v28) + 0xC), 0x2AAFA8, v28, Num(0.0f));
    int32_t v36 = i32(0x4A8190);
    f32(self + 0x24) = r35;
    Num r42 = call_f_at(i32(i32(v36) + 0x14), 0x2AAFC0, v36);
    int32_t v43 = i32(0x4A8190);
    f32(self + 0x2C) = r42;
    Num r49 = call_f_at(i32(i32(v43) + 0x10), 0x2AAFD8, v43);
    int32_t v50 = i32(0x4A8190);
    f32(self + 0x28) = r49;
    f32(self + 0x30) = call_f_at(i32(i32(v50) + 0x18), 0x2AAFF0, v50);
    return tail(frame, f_0028D6E8, self);
}
DECOMP_PORT(002AAF30, 0)

// WheelTestPageWatchedChanged
static void decomp_002AB020(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002AB020, 0)

// WheelTestPageDraw
static void decomp_002AB028(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    int32_t v14 = i32(self + 0x38);
    if (v14 != 0) {
        int32_t v16 = call(f_002947A8, 0x2AB06C);
        Num r21 = f32(self + 0x24);
        i32(frame.sp) = 0;
        i32(frame.sp + 4) = 0;
        Num r29 = f32(frame.sp);
        Num r30 = -r21 * 1.2217306f;
        f32(frame.sp + 8) = r30;
        Num r36 = call_f(f_0039BB28, 0x2AB0B8, r29);
        Num r41 = call_f(f_0039BD68, 0x2AB0C4, r29);
        f32(frame.sp + 0x10) = r36;
        f32(frame.sp + 0x14) = r29;
        f32(frame.sp + 0x1C) = r29;
        f32(frame.sp + 0x18) = -r41;
        f32(frame.sp + 0x20) = 1.0f;
        f32(frame.sp + 0x30) = r36;
        f32(frame.sp + 0x28) = r41;
        f32(frame.sp + 0x24) = r29;
        f32(frame.sp + 0x2C) = r29;
        Num r46 = call_f(f_0039BB28, 0x2AB0F4, r29);
        Num r51 = call_f(f_0039BD68, 0x2AB100, r29);
        f32(frame.sp + 0x60) = r46;
        f32(frame.sp + 0x40) = 1.0f;
        f32(frame.sp + 0x50) = r46;
        f32(frame.sp + 0x44) = r29;
        f32(frame.sp + 0x48) = r29;
        f32(frame.sp + 0x5C) = -r51;
        f32(frame.sp + 0x4C) = r29;
        f32(frame.sp + 0x54) = r51;
        f32(frame.sp + 0x58) = r29;
        Num r54 = f32(frame.sp + 0x10);
        Num r55 = f32(frame.sp + 0x48);
        Num r56 = f32(frame.sp + 0x50);
        Num r57 = f32(frame.sp + 0x54);
        Num r58 = f32(frame.sp + 0x44);
        Num r59 = f32(frame.sp + 0x4C);
        Num r60 = f32(frame.sp + 0x1C);
        Num r61 = f32(frame.sp + 0x28);
        Num r62 = f32(frame.sp + 0x58);
        Num r66 = f32(frame.sp + 0x5C);
        Num r70 = f32(frame.sp + 0x60);
        Num r74 = f32(frame.sp + 0x20);
        Num r75 = f32(frame.sp + 0x2C);
        Num r76 = f32(frame.sp + 0x14);
        Num r77 = f32(frame.sp + 0x18);
        Num r81 = f32(frame.sp + 0x24);
        Num r85 = f32(frame.sp + 0x30);
        f32(frame.sp + 0x10) = r54 * 1.0f + r60 * r58 + r61 * r55;
        f32(frame.sp + 0x1C) = r54 * r59 + r60 * r56 + r61 * r57;
        f32(frame.sp + 0x28) = r54 * r62 + r60 * r66 + r61 * r70;
        f32(frame.sp + 0x14) = r76 * 1.0f + r74 * r58 + r75 * r55;
        f32(frame.sp + 0x20) = r76 * r59 + r74 * r56 + r75 * r57;
        f32(frame.sp + 0x2C) = r76 * r62 + r74 * r66 + r75 * r70;
        f32(frame.sp + 0x18) = r77 * 1.0f + r81 * r58 + r85 * r55;
        f32(frame.sp + 0x24) = r77 * r59 + r81 * r56 + r85 * r57;
        f32(frame.sp + 0x30) = r77 * r62 + r81 * r66 + r85 * r70;
        Num r100 = call_f(f_0039BB28, 0x2AB204, r30);
        Num r105 = call_f(f_0039BD68, 0x2AB210, r30);
        f32(frame.sp + 0x40) = r100;
        f32(frame.sp + 0x50) = r100;
        f32(frame.sp + 0x44) = r105;
        f32(frame.sp + 0x48) = r29;
        f32(frame.sp + 0x4C) = -r105;
        f32(frame.sp + 0x54) = r29;
        f32(frame.sp + 0x58) = r29;
        f32(frame.sp + 0x5C) = r29;
        f32(frame.sp + 0x60) = 1.0f;
        Num r109 = f32(frame.sp + 0x44);
        Num r110 = f32(frame.sp + 0x10);
        Num r111 = f32(frame.sp + 0x48);
        Num r112 = f32(frame.sp + 0x50);
        Num r113 = f32(frame.sp + 0x54);
        Num r114 = f32(frame.sp + 0x40);
        Num r115 = f32(frame.sp + 0x4C);
        Num r116 = f32(frame.sp + 0x1C);
        Num r117 = f32(frame.sp + 0x28);
        Num r118 = f32(frame.sp + 0x5C);
        Num r121 = r110 * r115 + r116 * r112 + r117 * r113;
        Num r122 = f32(frame.sp + 0x58);
        Num r128 = r110 * r122 + r116 * r118 + r117 * 1.0f;
        Num r129 = f32(frame.sp + 0x20);
        Num r130 = f32(frame.sp + 0x2C);
        Num r131 = f32(frame.sp + 0x14);
        Num r134 = r131 * r122 + r129 * r118 + r130 * 1.0f;
        Num r137 = r131 * r114 + r129 * r109 + r130 * r111;
        Num r138 = f32(frame.sp + 0x18);
        Num r141 = r131 * r115 + r129 * r112 + r130 * r113;
        Num r142 = f32(frame.sp + 0x24);
        Num r143 = f32(frame.sp + 0x30);
        Num r146 = r138 * r114 + r142 * r109 + r143 * r111;
        f32(frame.sp + 0x10) = r110 * r114 + r116 * r109 + r117 * r111;
        Num r149 = r138 * r115 + r142 * r112 + r143 * r113;
        f32(frame.sp + 0x28) = r128;
        f32(frame.sp + 0x1C) = r121;
        Num r152 = r138 * r122 + r142 * r118 + r143 * 1.0f;
        f32(frame.sp + 0x14) = r137;
        f32(frame.sp + 0x20) = r141;
        f32(frame.sp + 0x2C) = r134;
        f32(frame.sp + 0x18) = r146;
        f32(frame.sp + 0x24) = r149;
        f32(frame.sp + 0x30) = r152;
        int32_t v153 = page::left(self);
        Num r154 = f32(frame.sp + 0x10);
        Num r155 = f32(v16 + 0xC);
        Num r156 = f32(v16 + 0x18);
        Num r157 = f32(v16);
        Num r164 = f32(v16 + 4);
        Num r168 = f32(v16 + 0x10);
        Num r169 = f32(v16 + 0x1C);
        Num r170 = f32(v16 + 8);
        Num r174 = f32(v16 + 0x14);
        Num r178 = f32(v16 + 0x20);
        int32_t v191 = page::top(self);
        f32(v16) = r157 * r154 + r155 * r137 + r156 * r146;
        f32(v16 + 0xC) = r157 * r121 + r155 * r141 + r156 * r149;
        f32(v16 + 0x18) = r157 * r128 + r155 * r134 + r156 * r152;
        f32(v16 + 4) = r164 * r154 + r168 * r137 + r169 * r146;
        f32(v16 + 0x10) = r164 * r121 + r168 * r141 + r169 * r149;
        f32(v16 + 0x1C) = r164 * r128 + r168 * r134 + r169 * r152;
        f32(v16 + 8) = r170 * r154 + r174 * r137 + r178 * r146;
        f32(v16 + 0x14) = r170 * r121 + r174 * r141 + r178 * r149;
        f32(v16 + 0x20) = r170 * r128 + r174 * r134 + r178 * r152;
        f32(frame.sp + 0x70) = r29;
        f32(frame.sp + 0x74) = r29;
        call(f_002979A8, 0x2AB3E0, frame.sp + 0x70, frame.sp + 0x74, v153, v191);
        Num r196 = to_float(page::width(self));
        Num r199 = to_float(page::height(self));
        Num r202 = r199 * 0.5f;
        f32(v16 + 0x24) = f32(frame.sp + 0x70) + r196 * 0.5f;
        f32(v16 + 0x28) = f32(frame.sp + 0x74) - r202;
        call(f_00294D68, 0x2AB418, v16);
        call(f_0034A0C8, 0x2AB43C, i32(self + 0x38), 0, Num(-r196 * 0.5f), r202, r29, r196, r199);
        call(f_00294798, 0x2AB444);
        v14 = call(f_00294BC8, 0x2AB44C, v16);
    }
    return ret(v14);
}
DECOMP_PORT(002AB028, 0)

// WheelTestPageOpen
static void decomp_002AB480(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0028D640, 0x2AB4A0, self, 0, self + 0x24, 4);
    call(f_0028D640, 0x2AB4B4, self, 0, self + 0x2C, 4);
    call(f_0028D640, 0x2AB4C8, self, 0, self + 0x28, 4);
    return tail(frame, f_0028D640, self, 0, self + 0x30, 4);
}
DECOMP_PORT(002AB480, 0)

// WheelTestPageDestroy
static void decomp_002AB4E8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x416010;
    int32_t v9 = i32(self + 0x38);
    if (v9 != 0) call(f_00349288, 0x2AB51C, v9);
    i32(self + 0x38) = 0;
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002AB4E8, 0)

// WheelLayoutTexts
static void decomp_002AB540(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v37;
    i8(i32(self + 0x20)) = 0;
    int32_t v30 = i32(self + 0x18);
    int32_t v32 = i32(v30);
    if (v32 == 1) {
        call(f_003A778C, 0x2AB6A4, i32(self + 0x28), 0x415798 /* "Reverse" */);
        call(f_003A778C, 0x2AB6B0, i32(self + 0x34), 0x415738 /* "Feat Special" */);
        call(f_003A778C, 0x2AB6BC, i32(self + 0x24), 0x415780 /* "Brake" */);
        call(f_003A778C, 0x2AB6CC, i32(self + 0x38), 0x415758 /* "Look Back" */);
        call(f_003A778C, 0x2AB6D8, i32(self + 0x30), 0x415748 /* "Change View" */);
        call(f_003A778C, 0x2AB6E4, i32(self + 0x3C), 0x415798 /* "Reverse" */);
        call(f_003A778C, 0x2AB6F0, i32(self + 0x1C), 0x415778 /* "Gas" */);
        call(f_003A778C, 0x2AB6FC, i32(self + 0x2C), 0x4157F8 /* "Emergency Brake" */);
        call(f_003A778C, 0x2AB708, i32(self + 0x40), 0x4157D0 /* "Steering" */);
        return tail(frame, f_003A778C, i32(self + 0x44), 0x415788 /* "Gas/Brake" */);
    }
    if (v32 >= 2) {
        if (v32 == 2) {
            call(f_003A778C, 0x2AB748, i32(self + 0x28), 0x415798 /* "Reverse" */);
            call(f_003A778C, 0x2AB754, i32(self + 0x34), 0x415738 /* "Feat Special" */);
            call(f_003A778C, 0x2AB760, i32(self + 0x24), 0x415798 /* "Reverse" */);
            call(f_003A778C, 0x2AB76C, i32(self + 0x38), 0x415780 /* "Brake" */);
            call(f_003A778C, 0x2AB778, i32(self + 0x30), 0x415748 /* "Change View" */);
            call(f_003A778C, 0x2AB784, i32(self + 0x3C), 0x415778 /* "Gas" */);
            call(f_003A778C, 0x2AB794, i32(self + 0x1C), 0x415768 /* "Look" */);
            call(f_003A778C, 0x2AB7A4, i32(self + 0x20), 0x415770 /* "Back" */);
            call(f_003A778C, 0x2AB7B0, i32(self + 0x2C), 0x4157F8 /* "Emergency Brake" */);
            call(f_003A778C, 0x2AB7BC, i32(self + 0x40), 0x4157D0 /* "Steering" */);
            return tail(frame, f_003A778C, i32(self + 0x44), 0x415788 /* "Gas/Brake" */);
        }
        v37 = i32(v30);
    } else {
        if (v32 == 0) {
            call(f_003A778C, 0x2AB5FC, i32(self + 0x34), 0x415738 /* "Feat Special" */);
            call(f_003A778C, 0x2AB608, i32(self + 0x30), 0x4157F8 /* "Emergency Brake" */);
            call(f_003A778C, 0x2AB614, i32(self + 0x3C), 0x415798 /* "Reverse" */);
            call(f_003A778C, 0x2AB624, i32(self + 0x38), 0x415758 /* "Look Back" */);
            call(f_003A778C, 0x2AB630, i32(self + 0x2C), 0x415748 /* "Change View" */);
            call(f_003A778C, 0x2AB63C, i32(self + 0x24), 0x415780 /* "Brake" */);
            call(f_003A778C, 0x2AB648, i32(self + 0x1C), 0x415778 /* "Gas" */);
            call(f_003A778C, 0x2AB654, i32(self + 0x28), 0x415798 /* "Reverse" */);
            call(f_003A778C, 0x2AB660, i32(self + 0x40), 0x4157D0 /* "Steering" */);
            return tail(frame, f_003A778C, i32(self + 0x44), 0x415788 /* "Gas/Brake" */);
        }
        v37 = i32(v30);
    }
    return tail(frame, f_00331DF0, 0x415808 /* "Invalid controller layout: %d" */, v37, v32);
}
DECOMP_PORT(002AB540, 0)

// WheelLayoutTextsJump
static void decomp_002AB830(void) {
    const int32_t self = arg(0);
    return tail(f_002AB540, self);
}
DECOMP_PORT(002AB830, 0)

// WheelLayoutWatch
static void decomp_002AB838(void) {
    const int32_t self = arg(0);
    return tail(f_0028D640, self, 0, i32(self + 0x18), 4);
}
DECOMP_PORT(002AB838, 0)

// WheelLayoutNothing
static void decomp_002AB848(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB848, 0)

// CarViewerChoiceDestroy
static void decomp_002AB850(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002AB850, 0)

// WheelChoiceWord
static void decomp_002AB858(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 4) * 4 + i32(self + 8)));
}
DECOMP_PORT(002AB858, 0)

// WheelChoiceGetText
static void decomp_002AB870(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 4) * 4 + i32(self + 0xC)));
}
DECOMP_PORT(002AB870, 0)

// WheelChoiceNext
static void decomp_002AB888(void) {
    const int32_t self = arg(0);
    i32(self + 4) = modulo(i32(self + 4) + 1, i32(self + 0x10));
    return tail(f_002AB9C8, self);
}
DECOMP_PORT(002AB888, 0)

// WheelChoicePrevious
static void decomp_002AB8A8(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(self + 0x10);
    i32(self + 4) = modulo(i32(self + 4) + v3 - 1, v3);
    return tail(f_002AB9C8, self);
}
DECOMP_PORT(002AB8A8, 0)

// WheelChoiceDestroy
static void decomp_002AB8D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4160D0;
    return tail(f_00279648, self, b);
}
DECOMP_PORT(002AB8D0, 0)

// ChoiceDestroy4
static void decomp_002AB8E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410C48;
    if ((b & 1) == 0) return ret(0x410C48);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002AB8E8, 0)

// CarViewerUnusedZero1
static void decomp_002AB910(void) {
    return ret(0);
}
DECOMP_PORT(002AB910, 0)

// CarViewerUnusedZero2
static void decomp_002AB918(void) {
    return ret(0);
}
DECOMP_PORT(002AB918, 0)

// CarViewerUnusedZero3
static void decomp_002AB920(void) {
    return ret(0);
}
DECOMP_PORT(002AB920, 0)

// CarViewerUnusedNothing1
static void decomp_002AB928(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB928, 0)

// CarViewerUnusedNothing2
static void decomp_002AB930(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB930, 0)

// CarViewerUnusedNothing3
static void decomp_002AB938(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB938, 0)

// CarViewerUnusedNothing4
static void decomp_002AB940(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB940, 0)

// CarViewerUnusedNothing5
static void decomp_002AB948(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB948, 0)

// CarViewerUnusedNothing6
static void decomp_002AB950(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB950, 0)

// CarViewerUnusedNothing7
static void decomp_002AB958(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB958, 0)

// CarViewerUnusedNothing8
static void decomp_002AB960(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB960, 0)

// CarViewerUnusedNothing9
static void decomp_002AB968(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB968, 0)

// CarViewerUnusedNothing10
static void decomp_002AB970(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB970, 0)

// CarViewerUnusedNothing11
static void decomp_002AB978(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB978, 0)

// CarViewerUnusedNothing12
static void decomp_002AB980(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB980, 0)

// CarViewerUnusedNothing13
static void decomp_002AB988(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB988, 0)

// CarViewerUnusedNothing14
static void decomp_002AB990(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB990, 0)

// CarViewerUnusedNothing15
static void decomp_002AB998(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB998, 0)

// PageDestroy6
static void decomp_002AB9A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002AB9A0, 0)

// WheelChoiceStore
static void decomp_002AB9C8(void) {
    const int32_t self = arg(0);
    int32_t v5 = i32(self + 4) * 4 + i32(self + 8);
    i32(i32(self + 0x14)) = i32(v5);
    return ret(v5);
}
DECOMP_PORT(002AB9C8, 0)

// CarViewerUnusedRedraw1
static void decomp_002AB9E8(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002AB9E8, 0)

// CarViewerUnusedNothing16
static void decomp_002AB9F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002AB9F0, 0)

// PointsScreenShow
static void decomp_002AB9F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    menu_state::points_shown() = self;
    return tail(f_002AC210, b);
}
DECOMP_PORT(002AB9F8, kDiffNoResult)

// PointsScreenTexts
static void decomp_002ABA08(void) {
    Frame frame(0x610);
    int32_t v31;
    int32_t v12 = call(f_00119488, 0x2ABA38);
    int32_t v16 = call(f_00119428, 0x2ABA40, v12);
    int32_t length = call(f_003A78A0, 0x2ABA54, v16);
    if (i8(v16 + length) != 0x73) {
        v31 = 0x416218;
    } else {
        v31 = 0x416210;
    }
    call(f_003A7068, 0x2ABA8C, frame.sp, 0x4161F8 /* "%s%s Overall Rating" */, v16, v31);
    i32(frame.sp + 0x4F0) = frame.sp + 0x30;
    int32_t v42 = call(f_00119488, 0x2ABAA0);
    int32_t v46 = call(f_002B6568, 0x2ABAA8, v42);
    int32_t v50 = call(f_002B6518, 0x2ABAB0);
    call(f_003A7068, 0x2ABAC4, i32(frame.sp + 0x4F0), 0x416220 /* "%d / %d Pts" */, v46, v50);
    i32(frame.sp + 0x4F4) = frame.sp + 0x70;
    int32_t v63 = call(f_002B6010, 0x2ABAD8);
    int32_t v67 = call(f_002B5D90, 0x2ABAE0);
    call(f_003A7068, 0x2ABAF4, i32(frame.sp + 0x4F4), 0x4161B0 /* "%d / %d" */, v63, v67);
    i32(frame.sp + 0x4F8) = frame.sp + 0x80;
    int32_t v78 = call(f_002B6008, 0x2ABB00);
    int32_t v82 = call(f_002B5D88, 0x2ABB08);
    call(f_003A7068, 0x2ABB1C, i32(frame.sp + 0x4F8), 0x4161B0 /* "%d / %d" */, v78, v82);
    int32_t v96 = call(f_0013D480, 0x2ABB30, 0);
    call(f_003A7068, 0x2ABB40, frame.sp + 0x90, 0x4161B8 /* "%s League" */, v96 + 0x18);
    call(f_00273D80, 0x2ABB54, frame.sp + 0xD0, frame.sp + 0x90, 0);
    i32(frame.sp + 0x53C) = frame.sp + 0x1D0;
    i32(frame.sp + 0x4FC) = frame.sp + 0x210;
    i32(frame.sp + 0x50C) = frame.sp + 0x2E0;
    i32(frame.sp + 0x520) = frame.sp + 0x310;
    i32(frame.sp + 0x508) = frame.sp + 0x394;
    i32(frame.sp + 0x514) = frame.sp + 0x3A8;
    i32(frame.sp + 0x518) = frame.sp + 0x3BC;
    i32(frame.sp + 0x524) = frame.sp + 0x3D0;
    i32(frame.sp + 0x530) = frame.sp + 0x3E4;
    i32(frame.sp + 0x534) = frame.sp + 0x3F8;
    i32(frame.sp + 0x544) = frame.sp + 0x40C;
    i32(frame.sp + 0x54C) = frame.sp + 0x420;
    i32(frame.sp + 0x560) = frame.sp + 0x434;
    i32(frame.sp + 0x500) = frame.sp + 0x448;
    i32(frame.sp + 0x510) = frame.sp + 0x45C;
    i32(frame.sp + 0x538) = frame.sp + 0x4C0;
    i32(frame.sp + 0x52C) = frame.sp + 0x4A0;
    i32(frame.sp + 0x51C) = frame.sp + 0x250;
    i32(frame.sp + 0x528) = frame.sp + 0x258;
    i32(frame.sp + 0x540) = frame.sp + 0x290;
    i32(frame.sp + 0x548) = frame.sp + 0x29A;
    i32(frame.sp + 0x504) = frame.sp + 0x2D0;
    i32(frame.sp + 0x550) = frame.sp + 0x4E0;
    i32(frame.sp + 0x554) = frame.sp + 0x4E4;
    i32(frame.sp + 0x558) = frame.sp + 0x4E8;
    i32(frame.sp + 0x55C) = frame.sp + 0x4EC;
    int32_t v149 = call(f_0013D480, 0x2ABC40, 1);
    call(f_003A7068, 0x2ABC50, frame.sp + 0x90, 0x4161B8 /* "%s League" */, v149 + 0x18);
    call(f_00274598, 0x2ABC5C, frame.sp + 0xD0, frame.sp + 0x90);
    int32_t v164 = call(f_0013D480, 0x2ABC64, 2);
    call(f_003A7068, 0x2ABC74, frame.sp + 0x90, 0x4161B8 /* "%s League" */, v164 + 0x18);
    call(f_00274598, 0x2ABC80, frame.sp + 0xD0, frame.sp + 0x90);
    int32_t v179 = call(f_0013D480, 0x2ABC88, 3);
    call(f_003A7068, 0x2ABC98, frame.sp + 0x90, 0x4161B8 /* "%s League" */, v179 + 0x18);
    call(f_00274598, 0x2ABCA4, frame.sp + 0xD0, frame.sp + 0x90);
    i32(frame.sp + 0x4E0) = 3;
    i32(frame.sp + 0x4E4) = 0;
    uint64_t v200 = u64(0x416238 /* "ldn't see me" */);
    int32_t v201 = i32(0x416240 /* "e me" */);
    u64(frame.sp + 0x1D0) = u64(0x416230 /* "you shouldn't see me" */);
    u64(frame.sp + 0x1D8) = v200;
    i32(frame.sp + 0x1E0) = v201;
    i8(frame.sp + 0x1E4) = i8(0x416244);
    call(f_003A5FD0, 0x2ABD04, frame.sp + 0x1E5, 0, 0x2B);
    uint64_t v214 = u64(0x416250 /* "ldn't see me too" */);
    uint64_t v215 = u64(0x416258 /* "e me too" */);
    u64(frame.sp + 0x210) = u64(0x416248 /* "you shouldn't see me too" */);
    u64(frame.sp + 0x218) = v214;
    u64(frame.sp + 0x220) = v215;
    i8(frame.sp + 0x228) = i8(0x416260);
    call(f_003A5FD0, 0x2ABD5C, frame.sp + 0x229, 0, 0x27);
    u64(frame.sp + 0x250) = u64(0x416268 /* "foo bax" */);
    call(f_003A5FD0, 0x2ABD84, i32(frame.sp + 0x528), 0, 0x38);
    int32_t v235 = i8(0x416278);
    int32_t v236 = i8(0x416279);
    u64(frame.sp + 0x290) = u64(0x416270 /* "foo baxxx" */);
    i8(frame.sp + 0x298) = v235;
    i8(frame.sp + 0x299) = v236;
    call(f_003A5FD0, 0x2ABDBC, i32(frame.sp + 0x548), 0, 0x36);
    u64(frame.sp + 0x2D0) = u64(0x416280);
    call(f_00273E88, 0x2ABDE8, i32(frame.sp + 0x50C), 7, 2, i32(frame.sp + 0x504));
    i32(frame.sp + 0x324) = 0x416440;
    i32(frame.sp + 0x328) = i32(frame.sp + 0x550);
    i32(frame.sp + 0x334) = i32(frame.sp + 0x554);
    i32(frame.sp + 0x33C) = i32(frame.sp + 0x558);
    i32(frame.sp + 0x340) = i32(frame.sp + 0x55C);
    i32(i32(frame.sp + 0x520) + 0x34) = i32(frame.sp + 0x51C);
    int32_t v262 = i32(frame.sp + 0x520);
    i32(v262 + 0x20) = i32(frame.sp + 0x540);
    i32(frame.sp + 0x4E8) = 0;
    i32(frame.sp + 0x4EC) = 0;
    i32(frame.sp + 0x320) = 0;
    i32(v262 + 0x1C) = i32(frame.sp + 0x53C);
    i32(v262 + 0x28) = i32(frame.sp + 0x4FC);
    i32(v262 + 0x38) = i32(frame.sp + 0x50C);
    i32(frame.sp + 0x354) = 0;
    i32(frame.sp + 0x350) = 0;
    i32(frame.sp + 0x34C) = 0;
    i32(frame.sp + 0x358) = 0;
    int32_t v266 = frame.sp + 0x360;
    for (;;) {
        call(f_00273790, 0x2ABE7C, v266, 8, 0x20);
        call(f_00273988, 0x2ABE8C, frame.sp + 0x360, 0x416288 /* "OVERALL RATING" */, 0);
        call(f_00273988, 0x2ABE9C, frame.sp + 0x360, 0x416288 /* "OVERALL RATING" */, 0);
        call(f_00273988, 0x2ABEAC, frame.sp + 0x360, 0x416288 /* "OVERALL RATING" */, 0);
        call(f_00273988, 0x2ABEBC, frame.sp + 0x360, 0x416288 /* "OVERALL RATING" */, 0);
        call(f_00273988, 0x2ABECC, frame.sp + 0x360, 0x416288 /* "OVERALL RATING" */, 0);
        call(f_00273988, 0x2ABEDC, frame.sp + 0x360, 0x416288 /* "OVERALL RATING" */, 0);
        call(f_00273988, 0x2ABEEC, frame.sp + 0x360, 0x416288 /* "OVERALL RATING" */, 0);
        call(f_00273988, 0x2ABEFC, frame.sp + 0x360, 0x416288 /* "OVERALL RATING" */, 0);
        i32(frame.sp + 0x384) = 5;
        i32(frame.sp + 0x38C) = 0;
        int32_t v325 = i32(frame.sp + 0x538);
        i32(frame.sp + 0x390) = 0;
        i32(frame.sp + 0x388) = i32(frame.sp + 0x520);
        int32_t v327 = i32(frame.sp + 0x508);
        i32(v327 + 4) = 0xA;
        i32(v327 + 0xC) = 0;
        i32(v327 + 0x10) = 0;
        i32(v327 + 8) = frame.sp + 0x360;
        int32_t v329 = i32(frame.sp + 0x514);
        i32(v329 + 4) = 3;
        i32(v329 + 0xC) = 0x22;
        i32(v329 + 0x10) = 0;
        i32(v329 + 8) = frame.sp;
        int32_t v330 = i32(frame.sp + 0x518);
        i32(v330 + 4) = 3;
        i32(v330 + 0xC) = 0x40;
        i32(v330 + 0x10) = 0;
        i32(v330 + 8) = i32(frame.sp + 0x4F0);
        int32_t v333 = i32(frame.sp + 0x524);
        i32(v333 + 0xC) = 0x10;
        i32(v333 + 4) = 3;
        i32(v333 + 0x10) = 0;
        i32(v333 + 8) = i32(frame.sp + 0x4F4);
        int32_t v338 = i32(frame.sp + 0x530);
        i32(v338 + 0xC) = 0x10;
        i32(v338 + 4) = 3;
        i32(v338 + 0x10) = 0;
        i32(v338 + 8) = i32(frame.sp + 0x4F8);
        i32(frame.sp + 0x380) = 0x416298 /* "league" */;
        i32(frame.sp + 0x394) = 0x4162A0 /* "circle_list" */;
        int32_t v347 = i32(frame.sp + 0x534);
        i32(frame.sp + 0x3A8) = 0x4162B0 /* "player_title" */;
        i32(frame.sp + 0x3BC) = 0x4162C0 /* "total_points" */;
        i32(frame.sp + 0x3D0) = 0x4162D0 /* "points1" */;
        i32(frame.sp + 0x3E4) = 0x4162D8 /* "points2" */;
        i32(frame.sp + 0x3F8) = 0x4162E0 /* "points3" */;
        i32(v347 + 4) = 3;
        int32_t v352 = i32(frame.sp + 0x53C);
        i32(v347 + 0xC) = 0x40;
        i32(v347 + 8) = v352;
        i32(v347 + 0x10) = 0;
        int32_t v354 = i32(frame.sp + 0x544);
        i32(v354 + 4) = 3;
        i32(v354 + 0xC) = 0x40;
        i32(v354 + 0x10) = 0;
        i32(v354 + 8) = i32(frame.sp + 0x4FC);
        int32_t v357 = i32(frame.sp + 0x54C);
        i32(v357 + 4) = 0xD;
        i32(v357 + 0xC) = 0;
        i32(v357 + 0x10) = 0;
        i32(v357 + 8) = frame.sp + 0x2E0;
        int32_t v359 = i32(frame.sp + 0x560);
        i32(v359 + 0xC) = 1;
        i32(v359 + 4) = 0xD;
        i32(v359 + 0x10) = 0;
        i32(v359 + 8) = frame.sp + 0x2E0;
        int32_t v362 = i32(frame.sp + 0x500);
        i32(v362 + 4) = 6;
        i32(v362 + 0xC) = -1;
        i32(v362 + 0x10) = 0x1B;
        i32(v362 + 8) = 0;
        int32_t v365 = i32(frame.sp + 0x510);
        i32(v365 + 4) = 6;
        i32(v365 + 0xC) = -2;
        i32(v365 + 0x10) = 0xD;
        i32(v365 + 8) = 0;
        i32(frame.sp + 0x40C) = 0x4162E8 /* "points4" */;
        i32(frame.sp + 0x420) = 0x4162F0 /* "track" */;
        i32(frame.sp + 0x434) = 0x4162F8 /* "points" */;
        i32(frame.sp + 0x448) = 0x416168;
        i32(frame.sp + 0x45C) = 0x416168;
        i32(frame.sp + 0x474) = 8;
        i32(frame.sp + 0x470) = 0x416168;
        i32(frame.sp + 0x478) = 0x29FB78;
        i32(frame.sp + 0x47C) = 2;
        i32(frame.sp + 0x480) = 0;
        uint64_t v377 = u64(0x4A81C0);
        int32_t v378 = i32(0x4A81C8);
        u64(frame.sp + 0x484) = u64(0x4A81B8);
        u64(frame.sp + 0x48C) = v377;
        i32(frame.sp + 0x494) = v378;
        call(f_003A5FD0, 0x2AC110, v325, 0, 0x14);
        i32(frame.sp + 0x4C4) = frame.sp + 0x380;
        i32(frame.sp + 0x4C0) = 0x416300 /* "rating.lyt" */;
        u64(frame.sp + 0x4A0) = u64(frame.sp + 0x4C0);
        u64(frame.sp + 0x4A8) = u64(frame.sp + 0x4C8);
        i32(frame.sp + 0x4B0) = i32(frame.sp + 0x4D0);
        int32_t v392 = call(f_00270C10, 0x2AC15C, i32(frame.sp + 0x52C), -999, -999, 1);
        call(f_00273890, 0x2AC16C, frame.sp + 0x360, 2);
        if (v392 != -2) {
            call(f_002ADA88, 0x2AC1C8, i32(frame.sp + 0x520), 2);
            return ret(call(f_002740B0, 0x2AC1D4, i32(frame.sp + 0x50C), 2));
        }
        int32_t v402 = call(f_00119488, 0x2AC180);
        call(f_0013D2C0, 0x2AC18C, 0x6F, v402);
        int32_t v410 = i32(frame.sp + 0x4EC);
        int32_t v412 = call(f_00109E08, 0x2AC198, v410);
        int32_t v416 = call(f_00123A58, 0x2AC1A0, v412);
        call(f_002AB9F8, 0x2AC1AC, v410, v416);
        call(f_0013D2D0, 0x2AC1B4, 0);
        v266 = frame.sp + 0x360;
    }
}
DECOMP_PORT(002ABA08, kDiffNoResult)

// PointsScreenHideKeys
static void decomp_002AC208(void) {
    return tail(f_00271420, 0x1F);
}
DECOMP_PORT(002AC208, 0)

// PointsScreenLoop
static void decomp_002AC210(void) {
    Frame frame(0x6E0);
    const int32_t self = arg(0);
    i32(frame.sp + 0x524) = self;
    u64(frame.sp) = u64(0x416310);
    int32_t v22 = call(f_0012E870, 0x2AC274, 0x30, 0x416318 /* "ttable" */);
    int32_t v29 = call(f_00273E88, 0x2AC288, v22, 5, 2, frame.sp);
    int32_t v32 = menu_state::points_shown();
    i32(frame.sp + 0x528) = v29;
    int32_t v33 = call(f_002B5AD8, 0x2AC294, v32);
    i32(frame.sp + 0x5FC) = frame.sp + 0x14;
    i32(frame.sp + 0x62C) = frame.sp + 0x34;
    i32(frame.sp + 0x548) = frame.sp + 0x54;
    i32(frame.sp + 0x5F8) = frame.sp + 0x10;
    i32(frame.sp + 0x624) = frame.sp + 0x30;
    i32(frame.sp + 0x5AC) = frame.sp + 0xA0;
    i32(frame.sp + 0x5BC) = frame.sp + 0xB0;
    i32(frame.sp + 0x5D4) = frame.sp + 0xD0;
    i32(frame.sp + 0x5E8) = frame.sp + 0xF0;
    i32(frame.sp + 0x5F4) = frame.sp + 0x1F0;
    i32(frame.sp + 0x610) = frame.sp + 0x204;
    i32(frame.sp + 0x628) = frame.sp + 0x218;
    i32(frame.sp + 0x53C) = frame.sp + 0x22C;
    i32(frame.sp + 0x554) = frame.sp + 0x240;
    i32(frame.sp + 0x56C) = frame.sp + 0x254;
    i32(frame.sp + 0x588) = frame.sp + 0x268;
    i32(frame.sp + 0x5A8) = frame.sp + 0x27C;
    i32(frame.sp + 0x5B8) = frame.sp + 0x290;
    i32(frame.sp + 0x570) = frame.sp + 0x74;
    i32(frame.sp + 0x5C8) = frame.sp + 0x2A4;
    i32(frame.sp + 0x574) = frame.sp + 0x78;
    i32(frame.sp + 0x540) = frame.sp + 0x50;
    i32(frame.sp + 0x5D8) = frame.sp + 0x2B8;
    i32(frame.sp + 0x578) = frame.sp + 0x7C;
    i32(frame.sp + 0x5E4) = frame.sp + 0x2CC;
    i32(frame.sp + 0x584) = frame.sp + 0x80;
    i32(frame.sp + 0x5F0) = frame.sp + 0x2E0;
    i32(frame.sp + 0x58C) = frame.sp + 0x84;
    i32(frame.sp + 0x608) = frame.sp + 0x2F4;
    i32(frame.sp + 0x590) = frame.sp + 0x88;
    i32(frame.sp + 0x620) = frame.sp + 0x308;
    i32(frame.sp + 0x594) = frame.sp + 0x8C;
    i32(frame.sp + 0x538) = frame.sp + 0x31C;
    i32(frame.sp + 0x598) = frame.sp + 0x90;
    i32(frame.sp + 0x54C) = frame.sp + 0x330;
    i32(frame.sp + 0x5A4) = frame.sp + 0x94;
    i32(frame.sp + 0x568) = frame.sp + 0x344;
    i32(frame.sp + 0x580) = frame.sp + 0x358;
    i32(frame.sp + 0x5A0) = frame.sp + 0x36C;
    i32(frame.sp + 0x600) = frame.sp + 0x18;
    i32(frame.sp + 0x5B4) = frame.sp + 0x380;
    i32(frame.sp + 0x60C) = frame.sp + 0x1C;
    i32(frame.sp + 0x5C4) = frame.sp + 0x394;
    i32(frame.sp + 0x5D0) = frame.sp + 0x3A8;
    i32(frame.sp + 0x5E0) = frame.sp + 0x3BC;
    i32(frame.sp + 0x614) = frame.sp + 0x20;
    i32(frame.sp + 0x5EC) = frame.sp + 0x3D0;
    i32(frame.sp + 0x630) = frame.sp + 0x38;
    i32(frame.sp + 0x604) = frame.sp + 0x3E4;
    i32(frame.sp + 0x634) = frame.sp + 0x3C;
    i32(frame.sp + 0x61C) = frame.sp + 0x3F8;
    i32(frame.sp + 0x52C) = frame.sp + 0x40;
    i32(frame.sp + 0x530) = frame.sp + 0x40C;
    i32(frame.sp + 0x544) = frame.sp + 0x420;
    i32(frame.sp + 0x564) = frame.sp + 0x434;
    i32(frame.sp + 0x57C) = frame.sp + 0x448;
    i32(frame.sp + 0x558) = frame.sp + 0x5C;
    int32_t v105 = menu_state::points_shown();
    i32(frame.sp + 0x534) = frame.sp + 0x500;
    i32(frame.sp + 0x550) = frame.sp + 0x58;
    i32(frame.sp + 0x59C) = frame.sp + 0x45C;
    i32(frame.sp + 0x55C) = frame.sp + 0x60;
    i32(frame.sp + 0x5B0) = frame.sp + 0x470;
    i32(frame.sp + 0x560) = frame.sp + 0x520;
    i32(frame.sp + 0x5C0) = frame.sp + 0x484;
    i32(frame.sp + 0x5CC) = frame.sp + 0x498;
    i32(frame.sp + 0x5DC) = frame.sp + 0x4AC;
    i32(frame.sp + 0x618) = frame.sp + 0x4E0;
    int32_t v107 = call(f_002B6240, 0x2AC4C0, v105, 0);
    call(f_00274268, 0x2AC4D8, i32(frame.sp + 0x528), 0, 0, v107, 0 < v33);
    int32_t v120 = call(f_002B6240, 0x2AC4E4, menu_state::points_shown(), 5);
    call(f_00274268, 0x2AC4FC, i32(frame.sp + 0x528), 0, 1, v120, 5 < v33);
    int32_t v132 = call(f_002B6188, 0x2AC504, menu_state::points_shown());
    int32_t v136 = menu_state::points_shown();
    i32(frame.sp + 0x10) = 0 < v132;
    int32_t v137 = call(f_002B60D0, 0x2AC514, v136);
    int32_t v141 = menu_state::points_shown();
    i32(frame.sp + 0x30) = 0 < v137;
    int32_t v142 = call(f_002B6018, 0x2AC524, v141);
    int32_t v146 = i32(frame.sp + 0x548);
    i32(frame.sp + 0x50) = 0 < v142;
    int32_t v147 = 1;
    int32_t v148 = i32(frame.sp + 0x62C);
    int32_t v149 = i32(frame.sp + 0x5FC);
    for (;;) {
        int32_t v153 = v147 + 1;
        int32_t v154 = call(f_002B6240, 0x2AC554, menu_state::points_shown(), v147);
        i32(frame.sp + 0x638) = v147 + 6;
        call(f_00274268, 0x2AC574, i32(frame.sp + 0x528), v147, 0, v154, v147 < v33);
        int32_t v168 = call(f_002B6240, 0x2AC580, menu_state::points_shown(), v147 + 5);
        call(f_00274268, 0x2AC598, i32(frame.sp + 0x528), v147, 1, v168, v147 + 5 < v33);
        int32_t v183 = v147 < call(f_002B6188, 0x2AC5A0, menu_state::points_shown());
        int32_t v184 = menu_state::points_shown();
        i32(v149) = v183;
        int32_t v188 = v147 < call(f_002B60D0, 0x2AC5B0, v184);
        int32_t v189 = menu_state::points_shown();
        i32(v148) = v188;
        int32_t v193 = v147 < call(f_002B6018, 0x2AC5C0, v189);
        int32_t v194 = menu_state::points_shown();
        i32(v146) = v193;
        int32_t v196 = call(f_002B6240, 0x2AC5D4, v194, v153);
        v147 += 2;
        call(f_00274268, 0x2AC5F0, i32(frame.sp + 0x528), v153, 0, v196, v153 < v33);
        int32_t v209 = call(f_002B6240, 0x2AC5FC, menu_state::points_shown(), i32(frame.sp + 0x638));
        call(f_00274268, 0x2AC618, i32(frame.sp + 0x528), v153, 1, v209, i32(frame.sp + 0x638) < v33);
        int32_t v222 = call(f_002B6188, 0x2AC620, menu_state::points_shown());
        int32_t v226 = menu_state::points_shown();
        i32(v149 + 4) = v153 < v222;
        int32_t v227 = call(f_002B60D0, 0x2AC630, v226);
        v149 += 8;
        int32_t v231 = menu_state::points_shown();
        i32(v148 + 4) = v153 < v227;
        v148 += 8;
        i32(v146 + 4) = v153 < call(f_002B6018, 0x2AC644, v231);
        v146 += 8;
        if (v147 >= 5) {
            i32(frame.sp + 0x70) = 0 < v33;
            i32(frame.sp + 0x74) = 1 < v33;
            i32(frame.sp + 0x78) = 2 < v33;
            i32(frame.sp + 0x7C) = 3 < v33;
            i32(frame.sp + 0x80) = 4 < v33;
            i32(frame.sp + 0x84) = 5 < v33;
            i32(frame.sp + 0x88) = 6 < v33;
            i32(frame.sp + 0x8C) = 7 < v33;
            i32(frame.sp + 0x90) = 8 < v33;
            i32(frame.sp + 0x94) = 9 < v33;
            int32_t v259 = call(f_002B6268, 0x2AC6E0, menu_state::points_shown());
            call(f_003A7068, 0x2AC6F4, i32(frame.sp + 0x5AC), 0x416320 /* "%d pts" */, v259);
            int32_t v271 = call(f_00109E08, 0x2AC700, menu_state::points_shown());
            int32_t v275 = call(f_00109C80, 0x2AC708, v271);
            call(f_003A778C, 0x2AC714, i32(frame.sp + 0x5BC), v275);
            i32(frame.sp + 0x520) = 1;
            call(f_00273790, 0x2AC728, i32(frame.sp + 0x5D4), 9, 0x20);
            call(f_00273988, 0x2AC740, i32(frame.sp + 0x5D4), 0x416328 /* "TRACK RATING" */, 0);
            call(f_00273988, 0x2AC754, i32(frame.sp + 0x5D4), 0x416328 /* "TRACK RATING" */, 0);
            call(f_00273988, 0x2AC768, i32(frame.sp + 0x5D4), 0x416328 /* "TRACK RATING" */, 0);
            call(f_00273988, 0x2AC77C, i32(frame.sp + 0x5D4), 0x416328 /* "TRACK RATING" */, 0);
            call(f_00273988, 0x2AC790, i32(frame.sp + 0x5D4), 0x416328 /* "TRACK RATING" */, 0);
            call(f_00273988, 0x2AC7A0, i32(frame.sp + 0x5D4), 0x416328 /* "TRACK RATING" */, 0);
            call(f_00273988, 0x2AC7B0, i32(frame.sp + 0x5D4), 0x416328 /* "TRACK RATING" */, 0);
            call(f_00273988, 0x2AC7C0, i32(frame.sp + 0x5D4), 0x416328 /* "TRACK RATING" */, 0);
            call(f_00273988, 0x2AC7D0, i32(frame.sp + 0x5D4), 0x416328 /* "TRACK RATING" */, 0);
            call(f_001091D8, 0x2AC7F0, i32(frame.sp + 0x5E8), i32(frame.sp + 0x524));
            i32(i32(frame.sp + 0x5F4) + 8) = 0x3D7548;
            int32_t v366 = i32(frame.sp + 0x5F4);
            i32(v366 + 4) = 2;
            i32(v366 + 0xC) = 0;
            i32(i32(frame.sp + 0x5F4) + 0x10) = 0;
            int32_t v381 = i32(frame.sp + 0x610);
            i32(v381 + 0xC) = 0x100;
            i32(v381 + 0x10) = 0;
            int32_t v389 = i32(frame.sp + 0x5E8);
            i32(v381 + 4) = 3;
            i32(v381 + 8) = v389;
            int32_t v395 = i32(frame.sp + 0x628);
            i32(v395 + 0xC) = 0x20;
            i32(v395 + 0x10) = 0;
            int32_t v400 = i32(frame.sp + 0x5BC);
            i32(v395 + 4) = 3;
            i32(v395 + 8) = v400;
            int32_t v402 = i32(frame.sp + 0x53C);
            i32(v402 + 4) = 3;
            i32(v402 + 0x10) = 0;
            int32_t v405 = i32(frame.sp + 0x5AC);
            i32(v402 + 0xC) = 8;
            i32(v402 + 8) = v405;
            int32_t v408 = i32(frame.sp + 0x554);
            i32(v408 + 4) = 0xA;
            i32(v408 + 0x10) = 0;
            int32_t v412 = i32(frame.sp + 0x554);
            i32(v412 + 0xC) = 0;
            i32(v412 + 8) = i32(frame.sp + 0x5D4);
            int32_t v415 = i32(frame.sp + 0x56C);
            i32(v415 + 0x10) = 0;
            i32(v415 + 4) = 0xD;
            int32_t v416 = i32(frame.sp + 0x528);
            i32(v415 + 0xC) = 0;
            i32(v415 + 8) = v416;
            i32(frame.sp + 0x22C) = 0x4162F8 /* "points" */;
            i32(frame.sp + 0x1F0) = 0x4162F0 /* "track" */;
            i32(frame.sp + 0x394) = 0x4163D0 /* "wins5" */;
            i32(frame.sp + 0x204) = 0x416338 /* "track_image" */;
            i32(frame.sp + 0x218) = 0x416348 /* "tracks" */;
            i32(frame.sp + 0x3A8) = 0x4163D8 /* "top51" */;
            int32_t v425 = i32(frame.sp + 0x588);
            i32(frame.sp + 0x240) = 0x4162A0 /* "circle_list" */;
            i32(frame.sp + 0x254) = 0x416350 /* "times1" */;
            i32(frame.sp + 0x358) = 0x4163B8 /* "wins2" */;
            i32(v425 + 4) = 0xD;
            i32(frame.sp + 0x268) = 0x416358 /* "times2" */;
            i32(v425 + 8) = v416;
            i32(v425 + 0xC) = 1;
            i32(v425 + 0x10) = 0;
            int32_t v436 = i32(frame.sp + 0x5A8);
            i32(frame.sp + 0x40C) = 0x416400 /* "top101" */;
            i32(v436 + 0x10) = 0;
            i32(frame.sp + 0x420) = 0x416408 /* "top102" */;
            i32(v436 + 4) = 1;
            i32(frame.sp + 0x434) = 0x416410 /* "top103" */;
            i32(v436 + 0xC) = 0;
            int32_t v445 = i32(frame.sp + 0x5B8);
            i32(frame.sp + 0x448) = 0x416418 /* "top104" */;
            i32(v445 + 0x10) = 0;
            i32(frame.sp + 0x45C) = 0x416420 /* "top105" */;
            i32(v436 + 8) = frame.sp + 0x70;
            i32(frame.sp + 0x470) = 0x416428 /* "key" */;
            i32(v445 + 4) = 1;
            i32(v445 + 0xC) = 0;
            int32_t v451 = i32(frame.sp + 0x5C8);
            i32(v451 + 0x10) = 0;
            int32_t v452 = i32(frame.sp + 0x570);
            i32(v451 + 4) = 1;
            i32(v445 + 8) = v452;
            int32_t v453 = i32(frame.sp + 0x534);
            i32(v451 + 0xC) = 0;
            i32(i32(frame.sp + 0x5D8) + 0x10) = 0;
            i32(v451 + 8) = i32(frame.sp + 0x574);
            int32_t v456 = i32(frame.sp + 0x5D8);
            i32(v456 + 4) = 1;
            i32(v456 + 0xC) = 0;
            i32(i32(frame.sp + 0x5E4) + 0x10) = 0;
            i32(v456 + 8) = i32(frame.sp + 0x578);
            int32_t v459 = i32(frame.sp + 0x5E4);
            i32(v459 + 4) = 1;
            i32(v459 + 0xC) = 0;
            i32(v459 + 8) = i32(frame.sp + 0x584);
            int32_t v461 = i32(frame.sp + 0x5F0);
            i32(v461 + 0x10) = 0;
            i32(v461 + 4) = 1;
            i32(v461 + 0xC) = 0;
            i32(frame.sp + 0x2CC) = 0x416380 /* "lap5" */;
            i32(frame.sp + 0x2E0) = 0x416388 /* "lap6" */;
            i32(frame.sp + 0x27C) = 0x416360 /* "lap1" */;
            i32(frame.sp + 0x290) = 0x416368 /* "lap2" */;
            i32(frame.sp + 0x2A4) = 0x416370 /* "lap3" */;
            i32(frame.sp + 0x2B8) = 0x416378 /* "lap4" */;
            i32(frame.sp + 0x2F4) = 0x416390 /* "lap7" */;
            i32(v461 + 8) = i32(frame.sp + 0x58C);
            int32_t v463 = i32(frame.sp + 0x608);
            i32(v463 + 4) = 1;
            i32(v463 + 8) = i32(frame.sp + 0x590);
            i32(v463 + 0x10) = 0;
            i32(v463 + 0xC) = 0;
            int32_t v465 = i32(frame.sp + 0x620);
            i32(v465 + 0x10) = 0;
            i32(v465 + 4) = 1;
            i32(v465 + 0xC) = 0;
            int32_t v466 = i32(frame.sp + 0x538);
            i32(v466 + 0x10) = 0;
            int32_t v467 = i32(frame.sp + 0x594);
            i32(v466 + 4) = 1;
            i32(v466 + 0xC) = 0;
            i32(v465 + 8) = v467;
            int32_t v468 = i32(frame.sp + 0x54C);
            i32(v468 + 0x10) = 0;
            int32_t v469 = i32(frame.sp + 0x598);
            i32(v468 + 4) = 1;
            i32(v468 + 0xC) = 0;
            i32(v466 + 8) = v469;
            int32_t v470 = i32(frame.sp + 0x568);
            i32(v470 + 0x10) = 0;
            int32_t v471 = i32(frame.sp + 0x5A4);
            i32(v470 + 4) = 1;
            i32(v470 + 0xC) = 0;
            i32(v468 + 8) = v471;
            int32_t v472 = i32(frame.sp + 0x580);
            i32(v472 + 0x10) = 0;
            i32(v470 + 8) = i32(frame.sp + 0x5F8);
            i32(v472 + 0xC) = 0;
            i32(v472 + 4) = 1;
            i32(v472 + 8) = i32(frame.sp + 0x5FC);
            int32_t v475 = i32(frame.sp + 0x5A0);
            i32(v475 + 0x10) = 0;
            i32(v475 + 4) = 1;
            i32(v475 + 0xC) = 0;
            i32(frame.sp + 0x36C) = 0x4163C0 /* "wins3" */;
            i32(frame.sp + 0x308) = 0x416398 /* "lap8" */;
            i32(frame.sp + 0x31C) = 0x4163A0 /* "lap9" */;
            i32(frame.sp + 0x330) = 0x4163A8 /* "lap10" */;
            i32(frame.sp + 0x344) = 0x4163B0 /* "wins1" */;
            i32(v475 + 8) = i32(frame.sp + 0x600);
            int32_t v477 = i32(frame.sp + 0x5B4);
            i32(v477 + 4) = 1;
            i32(frame.sp + 0x380) = 0x4163C8 /* "wins4" */;
            i32(v477 + 0x10) = 0;
            int32_t v478 = i32(frame.sp + 0x60C);
            i32(v477 + 0xC) = 0;
            i32(v477 + 8) = v478;
            int32_t v479 = i32(frame.sp + 0x5C4);
            i32(v479 + 0x10) = 0;
            int32_t v480 = i32(frame.sp + 0x614);
            i32(v479 + 4) = 1;
            i32(v479 + 0xC) = 0;
            i32(v479 + 8) = v480;
            int32_t v481 = i32(frame.sp + 0x5D0);
            i32(v481 + 0x10) = 0;
            int32_t v482 = i32(frame.sp + 0x624);
            i32(v481 + 4) = 1;
            i32(v481 + 8) = v482;
            i32(v481 + 0xC) = 0;
            int32_t v483 = i32(frame.sp + 0x5E0);
            i32(v483 + 0x10) = 0;
            int32_t v484 = i32(frame.sp + 0x62C);
            i32(v483 + 4) = 1;
            i32(v483 + 0xC) = 0;
            i32(v483 + 8) = v484;
            int32_t v485 = i32(frame.sp + 0x5EC);
            i32(v485 + 0x10) = 0;
            int32_t v486 = i32(frame.sp + 0x630);
            i32(v485 + 4) = 1;
            i32(v485 + 0xC) = 0;
            i32(v485 + 8) = v486;
            int32_t v487 = i32(frame.sp + 0x604);
            i32(v487 + 0x10) = 0;
            int32_t v488 = i32(frame.sp + 0x634);
            i32(v487 + 4) = 1;
            i32(v487 + 0xC) = 0;
            i32(v487 + 8) = v488;
            i32(frame.sp + 0x3F8) = 0x4163F8 /* "top55" */;
            int32_t v490 = i32(frame.sp + 0x61C);
            i32(frame.sp + 0x3BC) = 0x4163E0 /* "top52" */;
            i32(frame.sp + 0x3D0) = 0x4163E8 /* "top53" */;
            i32(frame.sp + 0x3E4) = 0x4163F0 /* "top54" */;
            i32(v490 + 8) = i32(frame.sp + 0x52C);
            i32(v490 + 0x10) = 0;
            i32(v490 + 4) = 1;
            i32(v490 + 0xC) = 0;
            int32_t v491 = i32(frame.sp + 0x530);
            i32(v491 + 4) = 1;
            i32(v491 + 0x10) = 0;
            i32(v491 + 8) = i32(frame.sp + 0x540);
            i32(v491 + 0xC) = 0;
            int32_t v493 = i32(frame.sp + 0x544);
            i32(v493 + 0x10) = 0;
            int32_t v494 = i32(frame.sp + 0x548);
            i32(v493 + 4) = 1;
            i32(v493 + 0xC) = 0;
            i32(v493 + 8) = v494;
            int32_t v495 = i32(frame.sp + 0x564);
            i32(v495 + 0x10) = 0;
            int32_t v496 = i32(frame.sp + 0x550);
            i32(v495 + 4) = 1;
            i32(v495 + 0xC) = 0;
            i32(v495 + 8) = v496;
            int32_t v498 = i32(frame.sp + 0x57C);
            i32(v498 + 0x10) = 0;
            int32_t v499 = i32(frame.sp + 0x558);
            i32(v498 + 4) = 1;
            i32(v498 + 0xC) = 0;
            i32(v498 + 8) = v499;
            int32_t v501 = i32(frame.sp + 0x59C);
            i32(v501 + 0x10) = 0;
            int32_t v502 = i32(frame.sp + 0x55C);
            i32(v501 + 4) = 1;
            i32(v501 + 0xC) = 0;
            i32(v501 + 8) = v502;
            int32_t v505 = i32(frame.sp + 0x5B0);
            i32(v505 + 4) = 1;
            i32(v505 + 0x10) = 0;
            int32_t v506 = i32(frame.sp + 0x560);
            i32(v505 + 0xC) = 0;
            i32(v505 + 8) = v506;
            int32_t v508 = i32(frame.sp + 0x5C0);
            i32(v508 + 8) = 0x29FB78;
            i32(v508 + 0xC) = 2;
            i32(v508 + 4) = 8;
            i32(frame.sp + 0x484) = 0x416168;
            i32(v508 + 0x10) = 0;
            int32_t v511 = i32(frame.sp + 0x5CC);
            i32(v511 + 0x10) = 0x1B;
            i32(v511 + 4) = 6;
            i32(v511 + 0xC) = -1;
            i32(v511 + 8) = 0;
            int32_t v513 = i32(frame.sp + 0x5DC);
            i32(v513 + 4) = 8;
            i32(frame.sp + 0x4AC) = 0x416168;
            i32(v513 + 8) = 0x2AC208;
            i32(v513 + 0x10) = 0;
            i32(frame.sp + 0x498) = 0x416168;
            i32(v513 + 0xC) = 0;
            uint64_t v516 = u64(0x4A81C0);
            int32_t v517 = i32(0x4A81C8);
            u64(frame.sp + 0x4C0) = u64(0x4A81B8);
            u64(frame.sp + 0x4C8) = v516;
            i32(frame.sp + 0x4D0) = v517;
            call(f_003A5FD0, 0x2ACD60, v453, 0, 0x14);
            i32(frame.sp + 0x504) = i32(frame.sp + 0x5F4);
            i32(frame.sp + 0x500) = 0x416430 /* "trackpoint.lyt" */;
            u64(frame.sp + 0x4E0) = u64(frame.sp + 0x500);
            u64(frame.sp + 0x4E8) = u64(frame.sp + 0x508);
            i32(frame.sp + 0x4F0) = i32(frame.sp + 0x510);
            call(f_00270C10, 0x2ACDB0, i32(frame.sp + 0x618), -999, -999, 1);
            int32_t v535 = i32(frame.sp + 0x528);
            if (v535 != 0) call(f_002740B0, 0x2ACDC4, v535, 3);
            return ret(call(f_00273890, 0x2ACDD4, i32(frame.sp + 0x5D4), 2));
        }
    }
}
DECOMP_PORT(002AC210, kDiffNoResult)

// CarViewerStaticInit
static void decomp_002ACE08(void) {
    Frame frame(0x20);
    call(f_00119290, 0x2ACE24, 0x4A81D0);
    i32(0x4A81BC) = 0x7B;
    i32(0x4A81B4) = 0x7F000000;
    i32(0x4A81B8) = 0;
    i32(0x4A81C8) = 0;
    i32(0x4A81C0) = 0;
    i32(0x4A81C4) = 0;
    int32_t v15 = call(f_002B5E58, 0x2ACE54);
    i32(0x4A81B0) = v15;
    return ret(v15);
}
DECOMP_PORT(002ACE08, 0)

// CareerCarPageKeyDown
static void decomp_002ACE68(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3;
    int32_t v135;
    int32_t v18;
    int32_t v20;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    int32_t v30;
    int32_t v35;
    int32_t v39;
    int32_t v40;
    int32_t v43;
    int32_t v46;
    int32_t v54;
    int32_t v56;
    int32_t v57;
    int32_t v60;
    int32_t v65;
    int32_t v69;
    int32_t v70;
    int32_t v72;
    int32_t v76;
    int32_t v80;
    int32_t v81;
    int32_t v82;
    int32_t v83;
    int32_t v86;
    int32_t v91;
    int32_t v95;
    int32_t v96;
    int32_t v99;
    int32_t v105;
    int32_t v111;
    int32_t v116;
    int32_t v120;
    v3 = b & 0xFFFF;
    if (v3 == 0x126) {
        v99 = i32(self + 0x48);
        if (v99 == 2) {
            v54 = i32(self + 0x2C);
            v56 = i32(v54);
            if (v56 > 0) {
                v57 = i32(i32(self + 0x24));
                i32(v54) = v56 - 1;
                if (v56 - 1 < 0) goto L2ACF14;
                v105 = call(f_002B67D0, 0x2AD098, v57);
                if (i32(v54) >= v105) goto L2ACF34;
                v54 = i32(self + 0x2C);
                goto L2ACF48;
            }
        }
        if (v99 <= 0) goto L2AD258;
        i32(self + 0x48) = v99 - 1;
        goto L2AD258;
    }
    if (v3 >= 0x127) {
        if (v3 == 0x127) {
            v76 = i32(self + 0x48);
            if (v76 == 0) {
                v95 = i32(self + 0x18);
                v96 = i32(v95);
                i32(v95) = v96 + 1;
                if (v96 + 1 < 4) goto L2AD258;
                i32(v95) = 0;
                goto L2AD258;
            }
            v18 = 0;
            if (v76 != 1) return ret(v18);
            v80 = i32(self + 0x24);
            v81 = 0;
            v82 = i32(self + 0x18);
            v83 = 0;
            i32(v80) = i32(v80) + 1;
            v86 = i32(v82);
            if (v86 == v76) {
                v83 = 9;
                v81 = 0xA;
            } else if (v86 >= 2) {
                if (v86 == 2) {
                    v83 = 5;
                    v81 = 8;
                } else {
                    if (v86 != 3) {
                        v91 = i32(v80);
                        goto L2AD178;
                    }
                    v81 = 4;
                }
            } else {
                if (v86 != 0) {
                    v91 = i32(v80);
                    goto L2AD178;
                }
                v83 = 0xB;
                v81 = 0xB;
            }
            v91 = i32(v80);
L2AD178:
            if (v81 < v91) {
                i32(v80) = v83;
                goto L2AD258;
            }
            v18 = 1;
            return ret(v18);
        }
        v18 = 0;
        if (v3 != 0x128) return ret(v18);
        v43 = i32(self + 0x48);
        v46 = v43 < 2;
        if (v43 == 2) {
            v54 = i32(self + 0x2C);
            v56 = i32(v54);
            v57 = i32(i32(self + 0x24));
            i32(v54) = v56 + 1;
            if (v56 + 1 < 0) goto L2ACF14;
            v60 = call(f_002B67D0, 0x2ACF24, v57);
            if (i32(v54) >= v60) goto L2ACF34;
            v54 = i32(self + 0x2C);
            goto L2ACF48;
        }
    } else {
        if (v3 != 0xD) {
            v18 = 0;
            if (v3 != 0x125) return ret(v18);
            v20 = i32(self + 0x48);
            if (v20 == 0) {
                v39 = i32(self + 0x18);
                v40 = i32(v39);
                i32(v39) = v40 - 1;
                if (v40 - 1 >= 0) goto L2AD258;
                i32(v39) = 3;
                goto L2AD258;
            }
            v18 = 0;
            if (v20 != 1) return ret(v18);
            v24 = i32(self + 0x24);
            v25 = 0;
            v26 = i32(self + 0x18);
            v27 = 0;
            i32(v24) = i32(v24) - 1;
            v30 = i32(v26);
            if (v30 == v20) {
                v27 = 9;
                v25 = 0xA;
            } else if (v30 >= 2) {
                if (v30 == 2) {
                    v27 = 5;
                    v25 = 8;
                } else {
                    if (v30 != 3) {
                        v35 = i32(v24);
                        goto L2AD24C;
                    }
                    v27 = 0;
                    v25 = 4;
                }
            } else {
                if (v30 != 0) {
                    v35 = i32(v24);
                    goto L2AD24C;
                }
                v27 = 0xB;
                v25 = 0xB;
            }
            v35 = i32(v24);
L2AD24C:
            if (v35 >= v27) goto L2AD258;
            i32(v24) = v25;
            goto L2AD258;
        }
        v43 = i32(self + 0x48);
        v46 = v43 < 2;
        if (v43 == 2) {
            v18 = 0;
            return ret(v18);
        }
    }
    v65 = v43 + 1;
    if (v46 == 0) goto L2AD258;
    i32(self + 0x48) = v65;
    if (v43 >= v65) goto L2AD258;
    v18 = 1;
    if (v65 != 1) return ret(v18);
    v69 = i32(i32(self + 0x18));
    v70 = 0;
    if (v69 == v65) {
        v70 = 9;
    } else if (v69 >= 2) {
        if (v69 != 2) {
            v72 = i32(self + 0x24);
            goto L2AD054;
        }
        v70 = 5;
    } else {
        if (v69 != 0) {
            v72 = i32(self + 0x24);
            goto L2AD054;
        }
        v70 = 0xB;
    }
    v72 = i32(self + 0x24);
L2AD054:
    i32(v72) = v70;
    goto L2AD258;
L2ACF34:
    v111 = call(f_002B67D0, 0x2ACF3C, v57);
    v54 = i32(self + 0x2C);
    i32(v54) = v111 - 1;
    goto L2ACF48;
L2ACF14:
    i32(v54) = 0;
L2ACF48:
    v116 = v56;
    if (v56 != i32(v54)) {
        v120 = call(f_002741E0, 0x2ACF64, i32(self + 0x38), v116, 0, 0);
        call(f_00274268, 0x2ACF7C, i32(self + 0x38), v56, 0, v120, 0);
        v135 = call(f_002741E0, 0x2ACF90, i32(self + 0x38), v56, 1, 0);
        call(f_00274268, 0x2ACFA8, i32(self + 0x38), v56, 1, v135, 0);
        call(f_00271420, 0x2ACFB0, 0x15);
        call(f_00271420, 0x2ACFB8, 0x16);
        call(f_00271420, 0x2ACFC0, 0x17);
        call(f_00271420, 0x2ACFC8, 0x18);
        call(f_00271420, 0x2ACFD0, 0x19);
        call(f_00271420, 0x2ACFD8, 0x1A);
        call(f_00271420, 0x2ACFE0, 0x1B);
        v18 = 1;
        return ret(v18);
    }
L2AD258:
    v18 = 1;
    return ret(v18);
}
DECOMP_PORT(002ACE68, 0)

// CareerCarPageDraw
static void decomp_002AD278(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v67;
    Num r68;
    Num r69;
    Num r72;
    Num r17;
    Num r81;
    Num r23;
    int32_t v24;
    int32_t v28;
    Num r29;
    int32_t v32;
    Num r96;
    Num r42;
    Num r59;
    Num r62;
    r17 = to_float(call(f_0034A098, 0x2AD2A8, i32(self + 0x3C)));
    r23 = to_float(call(f_0034A080, 0x2AD2BC, i32(self + 0x3C)));
    v24 = call(f_00294D40, 0x2AD2D0);
    v28 = i32(self + 0x48);
    r29 = r23 * f32(v24 + 0x34);
    if (v28 == 0) {
        r81 = 57.0f - (r23 - r29);
        call(f_0034A0C8, 0x2AD330, i32(self + 0x3C), 0, Num(-255.0f - r17), r81, Num(0.0f), r17, r29);
        r96 = call_f(f_0029B2D0, 0x2AD344, i32(self + 0x44), i32(self + 0x20), Num(1.0f));
        r62 = r81;
        v67 = i32(self + 0x40);
        r68 = r17;
        r69 = r29;
        r72 = r96 + -239.0f + 16.0f;
    } else {
        v32 = v28 < 3;
        if (v28 != 1) goto L2AD418;
        r42 = 30.0f - (r23 - r29);
        call(f_0034A0C8, 0x2AD3C0, i32(self + 0x3C), 0, Num(-255.0f - r17 + 15.0f), r42, Num(0.0f), r17, r29);
        r59 = call_f(f_0029B2D0, 0x2AD3D4, i32(self + 0x44), i32(self + 0x34), Num(1.0f));
        r62 = r42;
        v67 = i32(self + 0x40);
        r68 = r17;
        r69 = r29;
        r72 = r59 + -239.0f + 16.0f + 15.0f;
    }
    call(f_0034A0C8, 0x2AD410, v67, 0, r72, r62, Num(0.0f), r68, r69);
    v28 = i32(self + 0x48);
    v32 = v28 < 3;
L2AD418:
    if (v32 == 0 || v28 < 0) return ret(v32);
    call(f_0029B0E8, 0x2AD478, i32(self + 0x34), i32(self + 0x44), v28 == 1 ? -12225 : -1, 9, Num(-224.0f), Num(34.0f), Num(1.0f), Num(0.0f), Num(1.0f));
    return tail(frame, f_0029B0E8, i32(self + 0x20), i32(self + 0x44), i32(self + 0x48) == 0 ? -12225 : -1, 9, Num(-239.0f), Num(62.0f), Num(1.0f), Num(0.0f), Num(1.0f));
}
DECOMP_PORT(002AD278, 0)

// CareerCarPageClose
static void decomp_002AD500(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00349288, 0x2AD518, i32(self + 0x40));
    i32(self + 0x40) = 0;
    call(f_00349288, 0x2AD524, i32(self + 0x3C));
    i32(self + 0x3C) = 0;
    int32_t v15 = call(f_00298B00, 0x2AD530, i32(self + 0x44));
    i32(self + 0x44) = 0;
    return ret(v15);
}
DECOMP_PORT(002AD500, 0)

// CareerCarPageOpen
static void decomp_002AD548(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(self + 0x44) = call(f_00298900, 0x2AD56C, 0x4161C8 /* "arialbi.gtx" */);
    i32(self + 0x3C) = call(f_00349078, 0x2AD57C, 0x4161D8 /* "arrow1.img" */);
    i32(self + 0x40) = call(f_00349078, 0x2AD58C, 0x4161E8 /* "arrow2.img" */);
    call(f_00271420, 0x2AD598, 0x15);
    call(f_00271420, 0x2AD5A0, 0x16);
    call(f_00271420, 0x2AD5A8, 0x17);
    call(f_00271420, 0x2AD5B0, 0x18);
    call(f_00271420, 0x2AD5B8, 0x19);
    call(f_00271420, 0x2AD5C0, 0x1A);
    call(f_00271420, 0x2AD5C8, 0x1B);
    call(f_0028D640, 0x2AD5DC, self, 0, i32(self + 0x18), 4);
    call(f_0028D640, 0x2AD5F0, self, 3, self + 0x48, 4);
    call(f_0028D640, 0x2AD604, self, 1, i32(self + 0x24), 4);
    call(f_0028D640, 0x2AD618, self, 2, i32(self + 0x2C), 4);
    call_at(i32(page::kind(self) + 0x18), 0x2AD630, self, 3, 0);
    call_at(i32(page::kind(self) + 0x18), 0x2AD648, self, 0, 0);
    call_at(i32(page::kind(self) + 0x18), 0x2AD660, self, 1, 0);
    return ret(call_at(i32(page::kind(self) + 0x18), 0x2AD678, self, 2, 0));
}
DECOMP_PORT(002AD548, 0)

// CareerCarPageWatchedChanged
static void decomp_002AD690(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v261;
    int32_t v266;
    int32_t v14;
    int32_t v270;
    int32_t v19;
    int32_t v23;
    int32_t v282;
    int32_t v27;
    int32_t v286;
    int32_t v296;
    int32_t v41;
    int32_t v52;
    int32_t v53;
    int32_t v62;
    int32_t v158;
    int32_t v163;
    int32_t v174;
    int32_t v179;
    int32_t v194;
    int32_t v198;
    int32_t v206;
    int32_t i;
    int32_t v210;
    int32_t v212;
    int32_t v221;
    int32_t v226;
    int32_t v230;
    int32_t v250;
    if (b == 1) {
        if (i32(self + 0x48) != b) {
            v206 = i32(self + 0x24);
        } else {
            i32(i32(self + 0x2C)) = 0;
            v206 = i32(self + 0x24);
        }
        i = 0;
        v210 = i32(v206);
        v212 = call(f_002B6848, 0x2AD8E8, v210);
        call(f_003A778C, 0x2AD8F4, i32(self + 0x34), v212);
        v221 = call(f_002B63C0, 0x2AD8FC, v210);
        v226 = call(f_002B67D0, 0x2AD908, v210);
        v230 = call(f_002B5E58, 0x2AD910);
        call(f_003A7068, 0x2AD928, i32(self + 0x28), 0x4161B0 /* "%d / %d" */, v221, v226 * v230);
        call(f_00274048, 0x2AD930, i32(self + 0x38));
        for (;;) {
            v14 = i < call(f_002B67D0, 0x2AD9B4, v210);
            v250 = i;
            if (v14 == 0) break;
            v261 = call(f_002B65F8, 0x2AD940, v210, v250);
            v266 = call(f_00109E08, 0x2AD94C, v261);
            v270 = call(f_00109C80, 0x2AD954, v266);
            call(f_00274268, 0x2AD96C, i32(self + 0x38), i, 0, v270, 0);
            v282 = call(f_002B6268, 0x2AD974, v261);
            v286 = call(f_002B5E58, 0x2AD97C);
            call(f_003A7068, 0x2AD990, frame.sp, 0x4161B0 /* "%d / %d" */, v282, v286);
            v296 = i;
            ++i;
            call(f_00274268, 0x2AD9AC, i32(self + 0x38), v296, 1, frame.sp, 0);
        }
    } else {
        v14 = b < 2;
        if (v14 == 0) {
            v14 = 3;
            if (b == 2) {
                v14 = i32(self + 0x48);
                if (v14 == b) {
                    v158 = i32(self + 0x2C);
                    v163 = call(f_002741E0, 0x2AD9EC, i32(self + 0x38), i32(v158), 0, 0);
                    call(f_00274268, 0x2ADA04, i32(self + 0x38), i32(v158), 0, v163, 1);
                    v174 = i32(self + 0x2C);
                    v179 = call(f_002741E0, 0x2ADA1C, i32(self + 0x38), i32(v174), 1, 0);
                    call(f_00274268, 0x2ADA34, i32(self + 0x38), i32(v174), 1, v179, 1);
                    v194 = call(f_002B65F8, 0x2ADA48, i32(i32(self + 0x24)), i32(i32(self + 0x2C)));
                    v198 = i32(self + 0x2C);
                    i32(i32(self + 0x30)) = v194;
                    v14 = call(f_00271490, 0x2ADA60, i32(v198) + 0x15);
                }
            } else if (b == v14) {
                v62 = i32(self + 0x48);
                v14 = v62 < 2;
                if (v62 == 1) {
                    call(f_00271500, 0x2AD804, 6);
                    call(f_00271490, 0x2AD80C, 8);
                    call(f_00271500, 0x2AD814, 8);
                    call(f_00271490, 0x2AD81C, 7);
                    call(f_00271570, 0x2AD824, 7);
                    call(f_00271420, 0x2AD82C, 0x15);
                    call(f_00271420, 0x2AD834, 0x16);
                    call(f_00271420, 0x2AD83C, 0x17);
                    call(f_00271420, 0x2AD844, 0x18);
                    call(f_00271420, 0x2AD84C, 0x19);
                    call(f_00271420, 0x2AD854, 0x1A);
                    call(f_00271420, 0x2AD85C, 0x1B);
                    v14 = call_at(i32(page::kind(self) + 0x18), 0x2AD874, self, 1, 0);
                } else if (v14 == 0) {
                    if (v62 == 2) {
                        call(f_00271570, 0x2AD888, 8);
                        call(f_00271500, 0x2AD890, 6);
                        call(f_00271500, 0x2AD898, 7);
                        v14 = call_at(i32(page::kind(self) + 0x18), 0x2AD8B0, self, 2, 0);
                    }
                } else if (v62 == 0) {
                    call(f_00271570, 0x2AD7E4, 6);
                    call(f_00271500, 0x2AD7EC, 8);
                    v14 = call(f_00271500, 0x2AD7F4, 7);
                }
            }
        } else {
            if (b == 0) {
                v19 = call(f_00119488, 0x2AD700);
                v23 = call(f_002B62C8, 0x2AD708, v19);
                v27 = call(f_002B5D98, 0x2AD710);
                call(f_003A7068, 0x2AD724, i32(self + 0x1C), 0x4161B0 /* "%d / %d" */, v23, v27);
                v41 = call(f_0013D480, 0x2AD738, i32(i32(self + 0x18)));
                v14 = call(f_003A7068, 0x2AD748, i32(self + 0x20), 0x4161B8 /* "%s League" */, v41 + 0x18);
                if (i32(self + 0x48) == 0) {
                    v52 = i32(i32(self + 0x18));
                    v53 = 0;
                    if (v52 == 1) {
                        v53 = 9;
                    } else if (v52 >= 2) {
                        if (v52 != 2) {
                            v14 = i32(self + 0x24);
                            goto L2AD7A0;
                        }
                        v53 = 5;
                    } else {
                        if (v52 != 0) {
                            v14 = i32(self + 0x24);
                            goto L2AD7A0;
                        }
                        v53 = 0xB;
                    }
                    v14 = i32(self + 0x24);
L2AD7A0:
                    i32(v14) = v53;
                }
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT(002AD690, 0)

// CareerCarPageDestroy
static void decomp_002ADA88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x416440;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x38) = 0;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002ADA88, 0)

// CarViewerUnusedZero4
static void decomp_002ADAB0(void) {
    return ret(0);
}
DECOMP_PORT(002ADAB0, 0)

// CarViewerUnusedZero5
static void decomp_002ADAB8(void) {
    return ret(0);
}
DECOMP_PORT(002ADAB8, 0)

// CarViewerUnusedNothing17
static void decomp_002ADAC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADAC0, 0)

// CarViewerUnusedNothing18
static void decomp_002ADAC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADAC8, 0)

// CarViewerUnusedNothing19
static void decomp_002ADAD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADAD0, 0)

// CarViewerUnusedNothing20
static void decomp_002ADAD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADAD8, 0)

// CarViewerUnusedNothing21
static void decomp_002ADAE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADAE0, 0)

// CarViewerUnusedNothing22
static void decomp_002ADAE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADAE8, 0)

// CarViewerUnusedNothing23
static void decomp_002ADAF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADAF0, 0)

// CarViewerUnusedNothing24
static void decomp_002ADAF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADAF8, 0)

// CarViewerUnusedNothing25
static void decomp_002ADB00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADB00, 0)

// CarViewerUnusedNothing26
static void decomp_002ADB08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADB08, 0)

// CarViewerUnusedNothing27
static void decomp_002ADB10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADB10, 0)

// CarViewerUnusedNothing28
static void decomp_002ADB18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADB18, 0)

// CarViewerUnusedNothing29
static void decomp_002ADB20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADB20, 0)

// PageDestroy7
static void decomp_002ADB28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002ADB28, 0)

// CarViewerUnusedZero6
static void decomp_002ADB50(void) {
    return ret(0);
}
DECOMP_PORT(002ADB50, 0)

// CarViewerUnusedNothing30
static void decomp_002ADB58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADB58, 0)

// CarViewerUnusedRedraw2
static void decomp_002ADB60(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002ADB60, 0)

// CarViewerUnusedNothing31
static void decomp_002ADB68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADB68, 0)

// CarViewerUnusedNothing32
static void decomp_002ADB70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002ADB70, 0)

// MatrixTurnAbout
static void decomp_002ADB78(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v14 = i32(b + 8);
    u64(frame.sp) = u64(b);
    i32(frame.sp + 8) = v14;
    Num r17 = call_f(f_0039BB28, 0x2ADBB8, x0);
    Num r22 = call_f(f_0039BD68, 0x2ADBC4, x0);
    call(f_003A5FD0, 0x2ADBD8, frame.sp + 0x40, 0, 0x24);
    Num r30 = f32(frame.sp);
    Num r32 = f32(frame.sp + 8);
    Num r33 = f32(frame.sp + 4);
    Num r34 = r30 * r30;
    Num r37 = r32 * r32;
    Num r38 = r33 * r33;
    Num r39 = f32(self);
    Num r41 = f32(self + 4);
    Num r42 = 1.0f - r17;
    Num r43 = f32(self + 8);
    Num r45 = f32(self + 0xC);
    Num r47 = f32(self + 0x10);
    Num r49 = f32(self + 0x14);
    Num r51 = f32(self + 0x1C);
    Num r53 = f32(self + 0x20);
    Num r55 = f32(self + 0x18);
    Num r56 = r30 * r22;
    Num r57 = r32 * r22;
    Num r58 = r33 * r22;
    Num r59 = r33 * r32 * r42;
    Num r61 = r30 * r33 * r42;
    Num r62 = r30 * r32 * r42;
    f32(frame.sp + 0x40) = r34 + r17 * (1.0f - r34);
    f32(frame.sp + 0x4C) = r61 + r57;
    f32(frame.sp + 0x58) = r62 - r58;
    f32(frame.sp + 0x5C) = r59 + r56;
    f32(frame.sp + 0x50) = r38 + r17 * (1.0f - r38);
    f32(frame.sp + 0x44) = r61 - r57;
    f32(frame.sp + 0x48) = r62 + r58;
    f32(frame.sp + 0x54) = r59 - r56;
    f32(frame.sp + 0x60) = r37 + r17 * (1.0f - r37);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x40);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x58);
    i32(frame.sp + 0x30) = i32(frame.sp + 0x60);
    Num r78 = f32(frame.sp + 0x1C);
    Num r79 = f32(frame.sp + 0x28);
    Num r80 = f32(frame.sp + 0x10);
    Num r84 = f32(frame.sp + 0x30);
    f32(self) = r80 * r39 + r78 * r41 + r79 * r43;
    Num r91 = f32(frame.sp + 0x20);
    Num r92 = f32(frame.sp + 0x14);
    Num r93 = f32(frame.sp + 0x2C);
    Num r94 = f32(frame.sp + 0x18);
    Num r98 = f32(frame.sp + 0x24);
    f32(self + 0xC) = r80 * r45 + r78 * r47 + r79 * r49;
    f32(self + 0x20) = r94 * r55 + r98 * r51 + r84 * r53;
    f32(self + 0x18) = r80 * r55 + r78 * r51 + r79 * r53;
    f32(self + 4) = r92 * r39 + r91 * r41 + r93 * r43;
    f32(self + 0x10) = r92 * r45 + r91 * r47 + r93 * r49;
    f32(self + 0x1C) = r92 * r55 + r91 * r51 + r93 * r53;
    f32(self + 8) = r94 * r39 + r98 * r41 + r84 * r43;
    f32(self + 0x14) = r94 * r45 + r98 * r47 + r84 * r49;
    return ret_f(r98, frame.sp + 0x10);
}
DECOMP_PORT(002ADB78, kDiffFloatRet)

// ModelControlInit
static void decomp_002ADDC8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r64;
    int32_t v76;
    Num r91;
    Num r92;
    Num r95;
    Num r99;
    Num r58;
    Num r61;
    i32(self + 0x1B4) = b;
    i32(self + 0x1B8) = c;
    page::holder(self) = 0;
    page::kind(self) = 0x4168E8;
    call(f_002B1E78, 0x2ADE0C, self, self + 0x1B8, 1, 0, d);
    int32_t v22 = self;
    if (d == 5) {
        int32_t v24 = i32(self + 0x1B8);
        i32(self + 0x1DC) = 1;
        if (v24 == 1) {
            f32(self + 0xA4) = 0.213101f;
            f32(self + 0xA8) = -0.8756f;
            f32(self + 0xAC) = -0.433489f;
            Num r150 = f32(self + 0xA4);
            Num r157 = rsqrt(1.0f, r150 * r150 + -0.8756f * -0.8756f + -0.433489f * -0.433489f);
            r58 = -358.25f;
            r61 = -1.1f;
            f32(self + 0xA4) = r150 * r157;
            r64 = -0.44998f;
            f32(self + 0xA8) = f32(self + 0xA8) * r157;
            f32(self + 0xAC) = f32(self + 0xAC) * r157;
            f32(self + 0x40) = 2.482371f;
            f32(self + 0x8C) = 0.08f;
            f32(self + 0x90) = -0.09f;
        } else {
            if (v24 >= 2) {
                if (v24 == 2) {
                    v76 = self + 0xA4;
                    f32(self + 0xA4) = 0.003228f;
                    f32(v76 + 4) = -0.999885f;
                    f32(v76 + 8) = -0.014837f;
                    Num r117 = f32(self + 0xA4);
                    r91 = 92.13933f;
                    r92 = rsqrt(1.0f, r117 * r117 + -0.999885f * -0.999885f + -0.014837f * -0.014837f);
                    r95 = 0.08f;
                    r99 = 0.12f;
                    r58 = -355.59998f;
                    r61 = -0.349998f;
                    r64 = 5.529965f;
                    f32(self + 0xA4) = r117 * r92;
                } else {
                    v22 = self;
                    if (v24 != 3) return ret(v22);
                    v76 = self + 0xA4;
                    f32(self + 0xA4) = -0.058869f;
                    f32(v76 + 4) = -0.996046f;
                    f32(v76 + 8) = -0.066536f;
                    Num r85 = f32(self + 0xA4);
                    r91 = 10.413237f;
                    r92 = rsqrt(1.0f, r85 * r85 + -0.996046f * -0.996046f + -0.066536f * -0.066536f);
                    r95 = 0.135f;
                    r99 = 0.14f;
                    r58 = -353.55f;
                    r61 = -0.015f;
                    f32(self + 0xA4) = r85 * r92;
                    r64 = 3.950007f;
                }
                f32(v76 + 4) = f32(v76 + 4) * r92;
                f32(v76 + 8) = f32(v76 + 8) * r92;
                f32(self + 0x40) = r91;
                f32(self + 0x90) = r95;
                f32(self + 0x8C) = r99;
            } else {
                v22 = self;
                if (v24 != 0) return ret(v22);
                f32(self + 0xA4) = -0.695791f;
                f32(self + 0xA8) = -0.717739f;
                f32(self + 0xAC) = 0.026924f;
                Num r41 = f32(self + 0xA4);
                Num r48 = rsqrt(1.0f, r41 * r41 + -0.717739f * -0.717739f + 0.026924f * 0.026924f);
                r58 = -359.1f;
                r61 = -1.4f;
                f32(self + 0xA4) = r41 * r48;
                r64 = -2.9f;
                f32(self + 0xA8) = f32(self + 0xA8) * r48;
                f32(self + 0xAC) = f32(self + 0xAC) * r48;
                f32(self + 0x40) = 2.3f;
                f32(self + 0x8C) = 0.118f;
                f32(self + 0x90) = -0.107f;
            }
        }
        f32(self + 0xDC) = r58;
        f32(self + 0xD8) = r61;
        f32(self + 0xD4) = r64;
        v22 = self;
    }
    return ret(v22);
}
DECOMP_PORT(002ADDC8, 0)

// ModelControlDestroy
static void decomp_002AE178(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v28;
    page::kind(self) = 0x4168E8;
    int32_t v11 = i32(self + 0x1B0);
    if (v11 != -1) {
        call(f_00354D08, 0x2AE1B4, v11);
        i32(self + 0x1B0) = -1;
    }
    int32_t v18 = i32(0x3D754C);
    i32(0x3D754C) = v18 - 1;
    if (v18 == 1) {
        if (i32(self + 0x508) == 0) {
            v28 = i32(self + 0x28);
        } else {
            int32_t v21 = call(f_001125C0, 0x2AE1E0);
            call(f_00132798, 0x2AE1E8, v21);
            v28 = i32(self + 0x28);
        }
        if (v28 != 5) {
            call(f_002B36B0, 0x2AE204, self, 0x132798);
            v28 = i32(self + 0x28);
        }
        if (v28 != 2) call(f_0021F208, 0x2AE21C);
        call(f_00132798, 0x2AE228, 0x416558 /* "race.res" */);
    }
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002AE178, 0)

// ModelControlWatchedChanged
static void decomp_002AE248(void) {
    const int32_t self = arg(0);
    return tail(f_002AFB18, self);
}
DECOMP_PORT(002AE248, 0)

// ModelControlDraw
static void decomp_002AE250(void) {
    Frame frame(0x1C0);
    const int32_t self = arg(0);
    Num r1034;
    Num r1038;
    int32_t v19;
    int32_t v27;
    Num r1049;
    Num r29;
    Num r1052;
    Num r1056;
    Num r1058;
    Num r1062;
    Num r42;
    Num r45;
    Num r50;
    Num r55;
    Num r1080;
    Num r60;
    Num r63;
    Num r64;
    Num r65;
    Num r66;
    Num r67;
    Num r68;
    Num r69;
    Num r70;
    Num r71;
    Num r75;
    Num r1097;
    Num r79;
    Num r83;
    Num r84;
    Num r85;
    Num r86;
    Num r90;
    Num r94;
    int32_t v1124;
    Num r109;
    Num r114;
    Num r119;
    Num r120;
    Num r121;
    Num r122;
    Num r123;
    Num r124;
    Num r125;
    Num r126;
    Num r127;
    Num r128;
    Num r131;
    Num r132;
    Num r138;
    Num r139;
    Num r140;
    Num r141;
    Num r144;
    Num r147;
    Num r148;
    Num r151;
    Num r152;
    Num r153;
    Num r156;
    Num r159;
    Num r162;
    Num r163;
    Num r164;
    Num r165;
    Num r166;
    Num r170;
    Num r174;
    Num r178;
    Num r179;
    Num r183;
    Num r184;
    Num r188;
    Num r192;
    Num r204;
    Num r209;
    Num r214;
    Num r219;
    Num r222;
    Num r223;
    Num r224;
    Num r225;
    Num r226;
    Num r227;
    Num r228;
    Num r229;
    Num r230;
    Num r234;
    Num r238;
    Num r242;
    Num r243;
    Num r244;
    Num r245;
    Num r246;
    Num r247;
    Num r268;
    Num r273;
    Num r275;
    Num r276;
    Num r277;
    Num r278;
    Num r279;
    Num r280;
    Num r281;
    Num r282;
    Num r283;
    Num r284;
    Num r287;
    Num r288;
    Num r294;
    Num r295;
    Num r296;
    Num r297;
    Num r298;
    Num r299;
    Num r300;
    Num r303;
    Num r306;
    Num r309;
    Num r312;
    Num r315;
    Num r318;
    Num r319;
    Num r323;
    Num r324;
    Num r325;
    Num r326;
    Num r327;
    Num r328;
    Num r332;
    int32_t v333;
    int32_t v334;
    Num r336;
    Num r339;
    Num r342;
    Num r343;
    Num r351;
    Num r354;
    Num r359;
    Num r364;
    Num r369;
    Num r372;
    Num r373;
    Num r374;
    Num r375;
    Num r376;
    Num r377;
    Num r378;
    Num r379;
    Num r380;
    Num r384;
    Num r388;
    Num r392;
    Num r393;
    Num r394;
    Num r395;
    Num r399;
    Num r403;
    Num r418;
    Num r423;
    Num r426;
    Num r427;
    Num r428;
    Num r429;
    Num r430;
    Num r431;
    Num r432;
    Num r433;
    Num r434;
    Num r435;
    Num r438;
    Num r439;
    Num r445;
    Num r446;
    Num r447;
    Num r448;
    Num r451;
    Num r454;
    Num r455;
    Num r458;
    Num r459;
    Num r460;
    Num r463;
    Num r466;
    Num r469;
    Num r470;
    Num r471;
    Num r472;
    Num r473;
    Num r477;
    Num r481;
    Num r482;
    Num r486;
    Num r490;
    Num r491;
    Num r495;
    Num r510;
    Num r515;
    Num r520;
    Num r525;
    Num r528;
    Num r529;
    Num r530;
    Num r531;
    Num r532;
    Num r533;
    Num r534;
    Num r535;
    Num r536;
    Num r540;
    Num r544;
    Num r548;
    Num r549;
    Num r550;
    Num r551;
    Num r552;
    Num r553;
    Num r574;
    Num r579;
    Num r581;
    Num r582;
    Num r583;
    Num r584;
    Num r585;
    Num r586;
    Num r587;
    Num r588;
    Num r589;
    Num r590;
    Num r593;
    Num r599;
    Num r600;
    Num r601;
    Num r602;
    Num r603;
    Num r604;
    Num r620;
    Num r623;
    Num r627;
    Num r630;
    Num r633;
    Num r635;
    Num r636;
    Num r638;
    Num r640;
    Num r642;
    Num r644;
    Num r667;
    Num r668;
    Num r670;
    uint64_t v672;
    uint64_t v673;
    uint64_t v674;
    uint64_t v676;
    Num r680;
    Num r685;
    Num r690;
    Num r695;
    Num r698;
    Num r699;
    Num r700;
    Num r701;
    Num r702;
    Num r703;
    Num r704;
    Num r705;
    Num r706;
    Num r710;
    Num r714;
    Num r718;
    Num r719;
    Num r720;
    Num r721;
    Num r725;
    Num r729;
    Num r744;
    Num r749;
    Num r751;
    Num r752;
    Num r753;
    Num r754;
    Num r755;
    Num r756;
    Num r757;
    Num r758;
    Num r759;
    Num r760;
    Num r763;
    Num r764;
    Num r770;
    Num r771;
    Num r772;
    Num r773;
    Num r776;
    Num r779;
    Num r780;
    Num r783;
    Num r784;
    Num r785;
    Num r788;
    Num r791;
    Num r794;
    Num r795;
    Num r796;
    Num r797;
    Num r798;
    Num r802;
    Num r806;
    Num r807;
    Num r811;
    Num r815;
    Num r816;
    uint64_t v833;
    uint64_t v834;
    uint64_t v835;
    uint64_t v837;
    Num r840;
    Num r842;
    Num r867;
    Num r875;
    Num r878;
    int32_t v892;
    int32_t v895;
    Num r896;
    Num r908;
    Num r912;
    Num r914;
    Num r915;
    Num r919;
    Num r920;
    Num r921;
    Num r922;
    Num r925;
    Num r926;
    Num r932;
    Num r941;
    int32_t v954;
    int32_t v998;
    int32_t v1003;
    v19 = i32(self + 0x44);
    if (v19 != -1) {
        call(f_0018A938, 0x2AE2B0, frame.sp + 0x100);
        v27 = i32(self + 0x28);
        f32(frame.sp) = 1.0f;
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        i32(frame.sp + 0xC) = 0;
        f32(frame.sp + 0x10) = 1.0f;
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = 0;
        i32(frame.sp + 0x1C) = 0;
        f32(frame.sp + 0x20) = 1.0f;
        i32(frame.sp + 0x24) = 0;
        i32(frame.sp + 0x28) = 0;
        i32(frame.sp + 0x2C) = 0;
        if (v27 != 0) {
            if (v27 != 1) {
                if (v27 != 3) {
                    if ((uint32_t)(v27 - 5) >= (uint32_t)5) {
                        v833 = u64(self + 0xB8);
                        v834 = u64(self + 0xC0);
                        v835 = u64(self + 0xC8);
                        u64(frame.sp) = u64(self + 0xB0);
                        u64(frame.sp + 8) = v833;
                        u64(frame.sp + 0x10) = v834;
                        u64(frame.sp + 0x18) = v835;
                        v837 = u64(self + 0xD8);
                        u64(frame.sp + 0x20) = u64(self + 0xD0);
                        u64(frame.sp + 0x28) = v837;
                        goto L2AF410;
                    }
                    r667 = f32(self + 0x8C);
                    r668 = f32(self + 0x40);
                    r670 = f32(self + 0x90);
                    v672 = u64(self + 0xB8);
                    v673 = u64(self + 0xC0);
                    v674 = u64(self + 0xC8);
                    u64(frame.sp) = u64(self + 0xB0);
                    u64(frame.sp + 8) = v672;
                    u64(frame.sp + 0x10) = v673;
                    u64(frame.sp + 0x18) = v674;
                    v676 = u64(self + 0xD8);
                    u64(frame.sp + 0x20) = u64(self + 0xD0);
                    u64(frame.sp + 0x28) = v676;
                    f32(frame.sp + 0x30) = r667;
                    f32(frame.sp + 0x34) = r668;
                    f32(frame.sp + 0x38) = r670;
                    r680 = call_f(f_0039BB28, 0x2AF0A0, r668);
                    r685 = call_f(f_0039BD68, 0x2AF0AC, r668);
                    f32(frame.sp + 0x40) = r680;
                    i32(frame.sp + 0x44) = 0;
                    i32(frame.sp + 0x4C) = 0;
                    f32(frame.sp + 0x48) = -r685;
                    f32(frame.sp + 0x50) = 1.0f;
                    f32(frame.sp + 0x60) = r680;
                    f32(frame.sp + 0x58) = r685;
                    i32(frame.sp + 0x54) = 0;
                    i32(frame.sp + 0x5C) = 0;
                    r690 = call_f(f_0039BB28, 0x2AF0DC, r667);
                    r695 = call_f(f_0039BD68, 0x2AF0E8, r667);
                    f32(frame.sp + 0x90) = r690;
                    f32(frame.sp + 0x80) = r690;
                    f32(frame.sp + 0x70) = 1.0f;
                    i32(frame.sp + 0x74) = 0;
                    i32(frame.sp + 0x78) = 0;
                    f32(frame.sp + 0x8C) = -r695;
                    i32(frame.sp + 0x7C) = 0;
                    f32(frame.sp + 0x84) = r695;
                    i32(frame.sp + 0x88) = 0;
                    r698 = f32(frame.sp + 0x40);
                    r699 = f32(frame.sp + 0x78);
                    r700 = f32(frame.sp + 0x80);
                    r701 = f32(frame.sp + 0x84);
                    r702 = f32(frame.sp + 0x74);
                    r703 = f32(frame.sp + 0x7C);
                    r704 = f32(frame.sp + 0x4C);
                    r705 = f32(frame.sp + 0x58);
                    r706 = f32(frame.sp + 0x88);
                    r710 = f32(frame.sp + 0x8C);
                    r714 = f32(frame.sp + 0x90);
                    r718 = f32(frame.sp + 0x50);
                    r719 = f32(frame.sp + 0x5C);
                    r720 = f32(frame.sp + 0x44);
                    r721 = f32(frame.sp + 0x48);
                    r725 = f32(frame.sp + 0x54);
                    r729 = f32(frame.sp + 0x60);
                    f32(frame.sp + 0x40) = r698 * 1.0f + r704 * r702 + r705 * r699;
                    f32(frame.sp + 0x4C) = r698 * r703 + r704 * r700 + r705 * r701;
                    f32(frame.sp + 0x58) = r698 * r706 + r704 * r710 + r705 * r714;
                    f32(frame.sp + 0x44) = r720 * 1.0f + r718 * r702 + r719 * r699;
                    f32(frame.sp + 0x50) = r720 * r703 + r718 * r700 + r719 * r701;
                    f32(frame.sp + 0x5C) = r720 * r706 + r718 * r710 + r719 * r714;
                    f32(frame.sp + 0x48) = r721 * 1.0f + r725 * r702 + r729 * r699;
                    f32(frame.sp + 0x54) = r721 * r703 + r725 * r700 + r729 * r701;
                    f32(frame.sp + 0x60) = r721 * r706 + r725 * r710 + r729 * r714;
                    r744 = call_f(f_0039BB28, 0x2AF1EC, r670);
                    r749 = call_f(f_0039BD68, 0x2AF1F8, r670);
                    f32(frame.sp + 0x70) = r744;
                    f32(frame.sp + 0x80) = r744;
                    f32(frame.sp + 0x74) = r749;
                    i32(frame.sp + 0x78) = 0;
                    f32(frame.sp + 0x7C) = -r749;
                    i32(frame.sp + 0x84) = 0;
                    i32(frame.sp + 0x88) = 0;
                    i32(frame.sp + 0x8C) = 0;
                    f32(frame.sp + 0x90) = 1.0f;
                    r751 = f32(frame.sp + 0x74);
                    r752 = f32(frame.sp + 0x78);
                    r753 = f32(frame.sp + 0x80);
                    r754 = f32(frame.sp + 0x84);
                    r755 = f32(frame.sp + 0x40);
                    r756 = f32(frame.sp + 0x7C);
                    r757 = f32(frame.sp + 0x70);
                    r758 = f32(frame.sp + 0x4C);
                    r759 = f32(frame.sp + 0x58);
                    r760 = f32(frame.sp + 0x8C);
                    r763 = r755 * r756 + r758 * r753 + r759 * r754;
                    r764 = f32(frame.sp + 0x88);
                    r770 = r755 * r764 + r758 * r760 + r759 * 1.0f;
                    r771 = f32(frame.sp + 0x50);
                    r772 = f32(frame.sp + 0x5C);
                    r773 = f32(frame.sp + 0x44);
                    r776 = r773 * r757 + r771 * r751 + r772 * r752;
                    r779 = r773 * r764 + r771 * r760 + r772 * 1.0f;
                    r780 = f32(frame.sp + 0x48);
                    r783 = r773 * r756 + r771 * r753 + r772 * r754;
                    r784 = f32(frame.sp + 0x54);
                    r785 = f32(frame.sp + 0x60);
                    r788 = r780 * r757 + r784 * r751 + r785 * r752;
                    f32(frame.sp + 0x40) = r755 * r757 + r758 * r751 + r759 * r752;
                    r791 = r780 * r756 + r784 * r753 + r785 * r754;
                    f32(frame.sp + 0x58) = r770;
                    f32(frame.sp + 0x4C) = r763;
                    r794 = r780 * r764 + r784 * r760 + r785 * 1.0f;
                    f32(frame.sp + 0x44) = r776;
                    f32(frame.sp + 0x50) = r783;
                    f32(frame.sp + 0x5C) = r779;
                    f32(frame.sp + 0x48) = r788;
                    f32(frame.sp + 0x54) = r791;
                    f32(frame.sp + 0x60) = r794;
                    r795 = f32(frame.sp);
                    r796 = f32(frame.sp + 0xC);
                    r797 = f32(frame.sp + 0x18);
                    r798 = f32(frame.sp + 4);
                    r802 = f32(frame.sp + 0x10);
                    r806 = f32(frame.sp + 0x1C);
                    r807 = f32(frame.sp + 8);
                    r811 = f32(frame.sp + 0x14);
                    r815 = f32(frame.sp + 0x20);
                    r816 = f32(frame.sp + 0x40);
                    f32(frame.sp) = r795 * r816 + r796 * r776 + r797 * r788;
                    f32(frame.sp + 0xC) = r795 * r763 + r796 * r783 + r797 * r791;
                    f32(frame.sp + 0x18) = r795 * r770 + r796 * r779 + r797 * r794;
                    f32(frame.sp + 4) = r798 * r816 + r802 * r776 + r806 * r788;
                    f32(frame.sp + 0x10) = r798 * r763 + r802 * r783 + r806 * r791;
                    f32(frame.sp + 0x1C) = r798 * r770 + r802 * r779 + r806 * r794;
                    f32(frame.sp + 8) = r807 * r816 + r811 * r776 + r815 * r788;
                    f32(frame.sp + 0x14) = r807 * r763 + r811 * r783 + r815 * r791;
                    f32(frame.sp + 0x20) = r807 * r770 + r811 * r779 + r815 * r794;
                    goto L2AF410;
                }
                r332 = f32(self + 0x40);
                v333 = frame.sp + 0x40;
                i32(frame.sp + 0x30) = 0;
                v334 = frame.sp + 0x70;
                r336 = -360.55f;
                r343 = r332;
                r339 = 0.25f;
                r342 = -0.1f;
            } else {
                r332 = f32(self + 0x40);
                v333 = frame.sp + 0x40;
                i32(frame.sp + 0x30) = 0;
                v334 = frame.sp + 0x70;
                r336 = -360.0f;
                r339 = -1.4f;
                r342 = -0.14f;
                r343 = r332;
            }
            r351 = f32(frame.sp + 0x30);
            f32(frame.sp + 0x34) = r332;
            f32(frame.sp + 0x2C) = r336;
            f32(frame.sp + 0x28) = r339;
            f32(frame.sp + 0x24) = r342;
            i32(frame.sp + 0x38) = 0;
            r354 = call_f(f_0039BB28, 0x2AE98C, r343);
            r359 = call_f(f_0039BD68, 0x2AE998, r332);
            f32(frame.sp + 0x40) = r354;
            f32(frame.sp + 0x44) = r351;
            f32(frame.sp + 0x4C) = r351;
            f32(frame.sp + 0x48) = -r359;
            f32(v333 + 0x10) = 1.0f;
            f32(frame.sp + 0x60) = r354;
            f32(frame.sp + 0x54) = r351;
            f32(frame.sp + 0x5C) = r351;
            f32(frame.sp + 0x58) = r359;
            r364 = call_f(f_0039BB28, 0x2AE9C8, r351);
            r369 = call_f(f_0039BD68, 0x2AE9D4, r351);
            f32(frame.sp + 0x90) = r364;
            f32(frame.sp + 0x74) = r351;
            f32(frame.sp + 0x78) = r351;
            f32(frame.sp + 0x7C) = r351;
            f32(frame.sp + 0x80) = r364;
            f32(frame.sp + 0x88) = r351;
            f32(frame.sp + 0x70) = 1.0f;
            f32(frame.sp + 0x8C) = -r369;
            f32(frame.sp + 0x84) = r369;
            r372 = f32(frame.sp + 0x40);
            r373 = f32(v334 + 8);
            r374 = f32(v334 + 0x10);
            r375 = f32(v334 + 0x14);
            r376 = f32(v334 + 4);
            r377 = f32(v334 + 0xC);
            r378 = f32(v333 + 0xC);
            r379 = f32(v333 + 0x18);
            r380 = f32(v334 + 0x18);
            r384 = f32(v334 + 0x1C);
            r388 = f32(v334 + 0x20);
            r392 = f32(v333 + 0x10);
            r393 = f32(v333 + 0x1C);
            r394 = f32(v333 + 4);
            r395 = f32(v333 + 8);
            r399 = f32(v333 + 0x14);
            r403 = f32(v333 + 0x20);
            f32(frame.sp + 0x40) = r372 * 1.0f + r378 * r376 + r379 * r373;
            f32(v333 + 0xC) = r372 * r377 + r378 * r374 + r379 * r375;
            f32(v333 + 0x18) = r372 * r380 + r378 * r384 + r379 * r388;
            f32(v333 + 4) = r394 * 1.0f + r392 * r376 + r393 * r373;
            f32(v333 + 0x10) = r394 * r377 + r392 * r374 + r393 * r375;
            f32(v333 + 0x1C) = r394 * r380 + r392 * r384 + r393 * r388;
            f32(v333 + 8) = r395 * 1.0f + r399 * r376 + r403 * r373;
            f32(v333 + 0x14) = r395 * r377 + r399 * r374 + r403 * r375;
            f32(v333 + 0x20) = r395 * r380 + r399 * r384 + r403 * r388;
            r418 = call_f(f_0039BB28, 0x2AEAD8, r351);
            r423 = call_f(f_0039BD68, 0x2AEAE4, r351);
            f32(frame.sp + 0x70) = r418;
            f32(frame.sp + 0x80) = r418;
            f32(frame.sp + 0x78) = r351;
            f32(frame.sp + 0x84) = r351;
            f32(frame.sp + 0x88) = r351;
            f32(frame.sp + 0x8C) = r351;
            f32(frame.sp + 0x74) = r423;
            f32(frame.sp + 0x7C) = -r423;
            f32(v334 + 0x20) = 1.0f;
            r426 = f32(v334 + 4);
            r427 = f32(frame.sp + 0x40);
            r428 = f32(v334 + 8);
            r429 = f32(v334 + 0x10);
            r430 = f32(v334 + 0x14);
            r431 = f32(frame.sp + 0x70);
            r432 = f32(v334 + 0xC);
            r433 = f32(v333 + 0xC);
            r434 = f32(v333 + 0x18);
            r435 = f32(v334 + 0x18);
            r438 = r427 * r432 + r433 * r429 + r434 * r430;
            r439 = f32(v334 + 0x1C);
            r445 = r427 * r435 + r433 * r439 + r434 * 1.0f;
            r446 = f32(v333 + 0x10);
            r447 = f32(v333 + 0x1C);
            r448 = f32(v333 + 4);
            r451 = r448 * r431 + r446 * r426 + r447 * r428;
            r454 = r448 * r435 + r446 * r439 + r447 * 1.0f;
            r455 = f32(v333 + 8);
            r458 = r448 * r432 + r446 * r429 + r447 * r430;
            r459 = f32(v333 + 0x14);
            r460 = f32(v333 + 0x20);
            r463 = r455 * r431 + r459 * r426 + r460 * r428;
            f32(frame.sp + 0x40) = r427 * r431 + r433 * r426 + r434 * r428;
            r466 = r455 * r432 + r459 * r429 + r460 * r430;
            f32(v333 + 0x18) = r445;
            f32(v333 + 0xC) = r438;
            r469 = r455 * r435 + r459 * r439 + r460 * 1.0f;
            f32(v333 + 4) = r451;
            f32(v333 + 0x10) = r458;
            f32(v333 + 0x1C) = r454;
            f32(v333 + 8) = r463;
            f32(v333 + 0x14) = r466;
            f32(v333 + 0x20) = r469;
            r470 = f32(frame.sp);
            r471 = f32(frame.sp + 0xC);
            r472 = f32(frame.sp + 0x18);
            r473 = f32(frame.sp + 4);
            r477 = f32(frame.sp + 0x10);
            r481 = f32(frame.sp + 0x1C);
            r482 = f32(frame.sp + 8);
            r486 = f32(frame.sp + 0x14);
            r490 = f32(frame.sp + 0x20);
            r491 = f32(frame.sp + 0x40);
            r495 = f32(self + 0x8C);
            f32(frame.sp + 0xC) = r470 * r438 + r471 * r458 + r472 * r466;
            f32(frame.sp + 0x10) = r473 * r438 + r477 * r458 + r481 * r466;
            f32(frame.sp + 0x30) = r495;
            f32(frame.sp + 0x34) = r351;
            f32(frame.sp + 0x38) = r351;
            f32(frame.sp) = r470 * r491 + r471 * r451 + r472 * r463;
            f32(frame.sp + 0x18) = r470 * r445 + r471 * r454 + r472 * r469;
            f32(frame.sp + 4) = r473 * r491 + r477 * r451 + r481 * r463;
            f32(frame.sp + 0x1C) = r473 * r445 + r477 * r454 + r481 * r469;
            f32(frame.sp + 8) = r482 * r491 + r486 * r451 + r490 * r463;
            f32(frame.sp + 0x14) = r482 * r438 + r486 * r458 + r490 * r466;
            f32(frame.sp + 0x20) = r482 * r445 + r486 * r454 + r490 * r469;
            r510 = call_f(f_0039BB28, 0x2AECB0, r351);
            r515 = call_f(f_0039BD68, 0x2AECBC, r351);
            f32(frame.sp + 0x40) = r510;
            f32(frame.sp + 0x44) = r351;
            f32(frame.sp + 0x4C) = r351;
            f32(frame.sp + 0x48) = -r515;
            f32(v333 + 0x10) = 1.0f;
            f32(frame.sp + 0x60) = r510;
            f32(frame.sp + 0x54) = r351;
            f32(frame.sp + 0x5C) = r351;
            f32(frame.sp + 0x58) = r515;
            r520 = call_f(f_0039BB28, 0x2AECEC, r495);
            r525 = call_f(f_0039BD68, 0x2AECF8, r495);
            f32(frame.sp + 0x90) = r520;
            f32(frame.sp + 0x74) = r351;
            f32(frame.sp + 0x78) = r351;
            f32(frame.sp + 0x7C) = r351;
            f32(frame.sp + 0x80) = r520;
            f32(frame.sp + 0x88) = r351;
            f32(frame.sp + 0x70) = 1.0f;
            f32(frame.sp + 0x8C) = -r525;
            f32(frame.sp + 0x84) = r525;
            r528 = f32(frame.sp + 0x40);
            r529 = f32(v334 + 0x18);
            r530 = f32(v334 + 0x10);
            r531 = f32(v334 + 0x1C);
            r532 = f32(v334 + 0xC);
            r533 = f32(v334 + 4);
            r534 = f32(v333 + 4);
            r535 = f32(v333 + 8);
            r536 = f32(v334 + 0x14);
            r540 = f32(v334 + 0x20);
            r544 = f32(v334 + 8);
            r548 = f32(v333 + 0x10);
            r549 = f32(v333 + 0x18);
            r550 = f32(v333 + 0x1C);
            r551 = f32(v333 + 0xC);
            r552 = f32(v333 + 0x14);
            r553 = f32(v333 + 0x20);
            f32(frame.sp + 0x40) = 1.0f * r528 + r532 * r534 + r529 * r535;
            f32(v333 + 0xC) = 1.0f * r551 + r532 * r548 + r529 * r552;
            f32(v333 + 0x18) = 1.0f * r549 + r532 * r550 + r529 * r553;
            f32(v333 + 4) = r533 * r528 + r530 * r534 + r531 * r535;
            f32(v333 + 0x10) = r533 * r551 + r530 * r548 + r531 * r552;
            f32(v333 + 0x1C) = r533 * r549 + r530 * r550 + r531 * r553;
            f32(v333 + 8) = r544 * r528 + r536 * r534 + r540 * r535;
            f32(v333 + 0x14) = r544 * r551 + r536 * r548 + r540 * r552;
            f32(v333 + 0x20) = r544 * r549 + r536 * r550 + r540 * r553;
            r574 = call_f(f_0039BB28, 0x2AEDFC, r351);
            r579 = call_f(f_0039BD68, 0x2AEE08, r351);
            f32(frame.sp + 0x70) = r574;
            f32(frame.sp + 0x80) = r574;
            f32(frame.sp + 0x8C) = r351;
            f32(frame.sp + 0x78) = r351;
            f32(frame.sp + 0x84) = r351;
            f32(frame.sp + 0x88) = r351;
            f32(frame.sp + 0x74) = r579;
            f32(frame.sp + 0x7C) = -r579;
            f32(v334 + 0x20) = 1.0f;
            r581 = f32(v334 + 0xC);
            r582 = f32(v334 + 0x18);
            r583 = f32(v334 + 0x10);
            r584 = f32(v334 + 0x1C);
            r585 = f32(frame.sp + 0x40);
            r586 = f32(v334 + 4);
            r587 = f32(frame.sp + 0x70);
            r588 = f32(v333 + 4);
            r589 = f32(v333 + 8);
            r590 = f32(v334 + 0x14);
            r287 = r586 * r585 + r583 * r588 + r584 * r589;
            r593 = f32(v334 + 8);
            r294 = r593 * r585 + r590 * r588 + 1.0f * r589;
            r599 = f32(v333 + 0x10);
            r600 = f32(v333 + 0x18);
            r601 = f32(v333 + 0x1C);
            r602 = f32(v333 + 0xC);
            r603 = f32(v333 + 0x14);
            r604 = f32(v333 + 0x20);
            r303 = r587 * r602 + r581 * r599 + r582 * r603;
            r306 = r586 * r600 + r583 * r601 + r584 * r604;
            r309 = r587 * r600 + r581 * r601 + r582 * r604;
            r312 = r586 * r602 + r583 * r599 + r584 * r603;
            f32(frame.sp + 0x40) = r587 * r585 + r581 * r588 + r582 * r589;
            r315 = r593 * r602 + r590 * r599 + 1.0f * r603;
            f32(v333 + 4) = r287;
            f32(v333 + 8) = r294;
            r318 = r593 * r600 + r590 * r601 + 1.0f * r604;
            f32(v333 + 0xC) = r303;
            f32(v333 + 0x18) = r309;
            f32(v333 + 0x10) = r312;
            f32(v333 + 0x1C) = r306;
            f32(v333 + 0x14) = r315;
            r319 = f32(self + 0x1CC);
            r620 = f32(self + 0x1D0) - r319;
            f32(v333 + 0x20) = r318;
            r324 = f32(frame.sp + 0x1C);
            r325 = r620 * 0.5f;
            r326 = f32(frame.sp + 0x18);
            r327 = f32(frame.sp + 0x20);
            r328 = f32(frame.sp + 0x40);
        } else {
            r29 = f32(self + 0x40);
            i32(frame.sp + 0x30) = 0;
            r42 = f32(frame.sp + 0x30);
            f32(frame.sp + 0x34) = r29;
            f32(frame.sp + 0x2C) = -359.95f;
            f32(frame.sp + 0x28) = -0.9f;
            f32(frame.sp + 0x24) = -0.79f;
            i32(frame.sp + 0x38) = 0;
            r45 = call_f(f_0039BB28, 0x2AE340, r29);
            r50 = call_f(f_0039BD68, 0x2AE34C, r29);
            f32(frame.sp + 0x40) = r45;
            f32(frame.sp + 0x44) = r42;
            f32(frame.sp + 0x4C) = r42;
            f32(frame.sp + 0x48) = -r50;
            f32(frame.sp + 0x50) = 1.0f;
            f32(frame.sp + 0x60) = r45;
            f32(frame.sp + 0x54) = r42;
            f32(frame.sp + 0x5C) = r42;
            f32(frame.sp + 0x58) = r50;
            r55 = call_f(f_0039BB28, 0x2AE37C, r42);
            r60 = call_f(f_0039BD68, 0x2AE388, r42);
            f32(frame.sp + 0x90) = r55;
            f32(frame.sp + 0x74) = r42;
            f32(frame.sp + 0x78) = r42;
            f32(frame.sp + 0x7C) = r42;
            f32(frame.sp + 0x80) = r55;
            f32(frame.sp + 0x88) = r42;
            f32(frame.sp + 0x70) = 1.0f;
            f32(frame.sp + 0x8C) = -r60;
            f32(frame.sp + 0x84) = r60;
            r63 = f32(frame.sp + 0x40);
            r64 = f32(frame.sp + 0x78);
            r65 = f32(frame.sp + 0x80);
            r66 = f32(frame.sp + 0x84);
            r67 = f32(frame.sp + 0x74);
            r68 = f32(frame.sp + 0x7C);
            r69 = f32(frame.sp + 0x4C);
            r70 = f32(frame.sp + 0x58);
            r71 = f32(frame.sp + 0x88);
            r75 = f32(frame.sp + 0x8C);
            r79 = f32(frame.sp + 0x90);
            r83 = f32(frame.sp + 0x50);
            r84 = f32(frame.sp + 0x5C);
            r85 = f32(frame.sp + 0x44);
            r86 = f32(frame.sp + 0x48);
            r90 = f32(frame.sp + 0x54);
            r94 = f32(frame.sp + 0x60);
            f32(frame.sp + 0x40) = r63 * 1.0f + r69 * r67 + r70 * r64;
            f32(frame.sp + 0x4C) = r63 * r68 + r69 * r65 + r70 * r66;
            f32(frame.sp + 0x58) = r63 * r71 + r69 * r75 + r70 * r79;
            f32(frame.sp + 0x44) = r85 * 1.0f + r83 * r67 + r84 * r64;
            f32(frame.sp + 0x50) = r85 * r68 + r83 * r65 + r84 * r66;
            f32(frame.sp + 0x5C) = r85 * r71 + r83 * r75 + r84 * r79;
            f32(frame.sp + 0x48) = r86 * 1.0f + r90 * r67 + r94 * r64;
            f32(frame.sp + 0x54) = r86 * r68 + r90 * r65 + r94 * r66;
            f32(frame.sp + 0x60) = r86 * r71 + r90 * r75 + r94 * r79;
            r109 = call_f(f_0039BB28, 0x2AE48C, r42);
            r114 = call_f(f_0039BD68, 0x2AE498, r42);
            f32(frame.sp + 0x70) = r109;
            f32(frame.sp + 0x80) = r109;
            f32(frame.sp + 0x78) = r42;
            f32(frame.sp + 0x84) = r42;
            f32(frame.sp + 0x88) = r42;
            f32(frame.sp + 0x8C) = r42;
            f32(frame.sp + 0x74) = r114;
            f32(frame.sp + 0x7C) = -r114;
            f32(frame.sp + 0x90) = 1.0f;
            r119 = f32(frame.sp + 0x74);
            r120 = f32(frame.sp + 0x40);
            r121 = f32(frame.sp + 0x78);
            r122 = f32(frame.sp + 0x80);
            r123 = f32(frame.sp + 0x84);
            r124 = f32(frame.sp + 0x70);
            r125 = f32(frame.sp + 0x7C);
            r126 = f32(frame.sp + 0x4C);
            r127 = f32(frame.sp + 0x58);
            r128 = f32(frame.sp + 0x8C);
            r131 = r120 * r125 + r126 * r122 + r127 * r123;
            r132 = f32(frame.sp + 0x88);
            r138 = r120 * r132 + r126 * r128 + r127 * 1.0f;
            r139 = f32(frame.sp + 0x50);
            r140 = f32(frame.sp + 0x5C);
            r141 = f32(frame.sp + 0x44);
            r144 = r141 * r124 + r139 * r119 + r140 * r121;
            r147 = r141 * r132 + r139 * r128 + r140 * 1.0f;
            r148 = f32(frame.sp + 0x48);
            r151 = r141 * r125 + r139 * r122 + r140 * r123;
            r152 = f32(frame.sp + 0x54);
            r153 = f32(frame.sp + 0x60);
            r156 = r148 * r124 + r152 * r119 + r153 * r121;
            f32(frame.sp + 0x40) = r120 * r124 + r126 * r119 + r127 * r121;
            r159 = r148 * r125 + r152 * r122 + r153 * r123;
            f32(frame.sp + 0x58) = r138;
            f32(frame.sp + 0x4C) = r131;
            r162 = r148 * r132 + r152 * r128 + r153 * 1.0f;
            f32(frame.sp + 0x44) = r144;
            f32(frame.sp + 0x50) = r151;
            f32(frame.sp + 0x5C) = r147;
            f32(frame.sp + 0x48) = r156;
            f32(frame.sp + 0x54) = r159;
            f32(frame.sp + 0x60) = r162;
            r163 = f32(frame.sp);
            r164 = f32(frame.sp + 0xC);
            r165 = f32(frame.sp + 0x18);
            r166 = f32(frame.sp + 4);
            r170 = f32(frame.sp + 0x10);
            r174 = f32(frame.sp + 0x1C);
            r178 = f32(frame.sp + 8);
            r179 = f32(frame.sp + 0x14);
            r183 = f32(frame.sp + 0x20);
            r184 = f32(frame.sp + 0x40);
            r188 = f32(self + 0x8C);
            r192 = f32(self + 0x90);
            f32(frame.sp + 0xC) = r163 * r131 + r164 * r151 + r165 * r159;
            f32(frame.sp + 0x1C) = r166 * r138 + r170 * r147 + r174 * r162;
            f32(frame.sp + 0x30) = r188;
            f32(frame.sp + 0x34) = r42;
            f32(frame.sp) = r163 * r184 + r164 * r144 + r165 * r156;
            f32(frame.sp + 0x18) = r163 * r138 + r164 * r147 + r165 * r162;
            f32(frame.sp + 4) = r166 * r184 + r170 * r144 + r174 * r156;
            f32(frame.sp + 0x10) = r166 * r131 + r170 * r151 + r174 * r159;
            f32(frame.sp + 8) = r178 * r184 + r179 * r144 + r183 * r156;
            f32(frame.sp + 0x14) = r178 * r131 + r179 * r151 + r183 * r159;
            f32(frame.sp + 0x20) = r178 * r138 + r179 * r147 + r183 * r162;
            f32(frame.sp + 0x38) = r192;
            r204 = call_f(f_0039BB28, 0x2AE670, r42);
            r209 = call_f(f_0039BD68, 0x2AE67C, r42);
            f32(frame.sp + 0xA0) = r204;
            f32(frame.sp + 0xA4) = r42;
            f32(frame.sp + 0xAC) = r42;
            f32(frame.sp + 0xA8) = -r209;
            f32(frame.sp + 0xB0) = 1.0f;
            f32(frame.sp + 0xC0) = r204;
            f32(frame.sp + 0xB4) = r42;
            f32(frame.sp + 0xBC) = r42;
            f32(frame.sp + 0xB8) = r209;
            r214 = call_f(f_0039BB28, 0x2AE6AC, r188);
            r219 = call_f(f_0039BD68, 0x2AE6B8, r188);
            f32(frame.sp + 0xF0) = r214;
            f32(frame.sp + 0xD4) = r42;
            f32(frame.sp + 0xD8) = r42;
            f32(frame.sp + 0xDC) = r42;
            f32(frame.sp + 0xE0) = r214;
            f32(frame.sp + 0xE8) = r42;
            f32(frame.sp + 0xD0) = 1.0f;
            f32(frame.sp + 0xEC) = -r219;
            f32(frame.sp + 0xE4) = r219;
            r222 = f32(frame.sp + 0xA0);
            r223 = f32(frame.sp + 0xE8);
            r224 = f32(frame.sp + 0xE0);
            r225 = f32(frame.sp + 0xEC);
            r226 = f32(frame.sp + 0xDC);
            r227 = f32(frame.sp + 0xD4);
            r228 = f32(frame.sp + 0xA4);
            r229 = f32(frame.sp + 0xA8);
            r230 = f32(frame.sp + 0xE4);
            r234 = f32(frame.sp + 0xF0);
            r238 = f32(frame.sp + 0xD8);
            r242 = f32(frame.sp + 0xB0);
            r243 = f32(frame.sp + 0xB8);
            r244 = f32(frame.sp + 0xBC);
            r245 = f32(frame.sp + 0xAC);
            r246 = f32(frame.sp + 0xB4);
            r247 = f32(frame.sp + 0xC0);
            f32(frame.sp + 0xA0) = 1.0f * r222 + r226 * r228 + r223 * r229;
            f32(frame.sp + 0xAC) = 1.0f * r245 + r226 * r242 + r223 * r246;
            f32(frame.sp + 0xB8) = 1.0f * r243 + r226 * r244 + r223 * r247;
            f32(frame.sp + 0xA4) = r227 * r222 + r224 * r228 + r225 * r229;
            f32(frame.sp + 0xB0) = r227 * r245 + r224 * r242 + r225 * r246;
            f32(frame.sp + 0xBC) = r227 * r243 + r224 * r244 + r225 * r247;
            f32(frame.sp + 0xA8) = r238 * r222 + r230 * r228 + r234 * r229;
            f32(frame.sp + 0xB4) = r238 * r245 + r230 * r242 + r234 * r246;
            f32(frame.sp + 0xC0) = r238 * r243 + r230 * r244 + r234 * r247;
            r268 = call_f(f_0039BB28, 0x2AE7BC, r192);
            r273 = call_f(f_0039BD68, 0x2AE7C8, r192);
            f32(frame.sp + 0xD0) = r268;
            f32(frame.sp + 0xE0) = r268;
            f32(frame.sp + 0xEC) = r42;
            f32(frame.sp + 0xD8) = r42;
            f32(frame.sp + 0xE4) = r42;
            f32(frame.sp + 0xE8) = r42;
            f32(frame.sp + 0xD4) = r273;
            f32(frame.sp + 0xDC) = -r273;
            f32(frame.sp + 0xF0) = 1.0f;
            r275 = f32(frame.sp + 0xDC);
            r276 = f32(frame.sp + 0xE8);
            r277 = f32(frame.sp + 0xE0);
            r278 = f32(frame.sp + 0xEC);
            r279 = f32(frame.sp + 0xA0);
            r280 = f32(frame.sp + 0xD4);
            r281 = f32(frame.sp + 0xD0);
            r282 = f32(frame.sp + 0xA4);
            r283 = f32(frame.sp + 0xA8);
            r284 = f32(frame.sp + 0xE4);
            r287 = r280 * r279 + r277 * r282 + r278 * r283;
            r288 = f32(frame.sp + 0xD8);
            r294 = r288 * r279 + r284 * r282 + 1.0f * r283;
            r295 = f32(frame.sp + 0xB0);
            r296 = f32(frame.sp + 0xB8);
            r297 = f32(frame.sp + 0xBC);
            r298 = f32(frame.sp + 0xAC);
            r299 = f32(frame.sp + 0xB4);
            r300 = f32(frame.sp + 0xC0);
            r303 = r281 * r298 + r275 * r295 + r276 * r299;
            r306 = r280 * r296 + r277 * r297 + r278 * r300;
            r309 = r281 * r296 + r275 * r297 + r276 * r300;
            r312 = r280 * r298 + r277 * r295 + r278 * r299;
            f32(frame.sp + 0xA0) = r281 * r279 + r275 * r282 + r276 * r283;
            r315 = r288 * r298 + r284 * r295 + 1.0f * r299;
            f32(frame.sp + 0xA4) = r287;
            f32(frame.sp + 0xA8) = r294;
            r318 = r288 * r296 + r284 * r297 + 1.0f * r300;
            f32(frame.sp + 0xAC) = r303;
            f32(frame.sp + 0xB8) = r309;
            f32(frame.sp + 0xB0) = r312;
            f32(frame.sp + 0xBC) = r306;
            f32(frame.sp + 0xB4) = r315;
            r319 = f32(self + 0x1CC);
            r323 = f32(self + 0x1D0) - r319;
            f32(frame.sp + 0xC0) = r318;
            r324 = f32(frame.sp + 0x1C);
            r325 = r323 * 0.5f;
            r326 = f32(frame.sp + 0x18);
            r327 = f32(frame.sp + 0x20);
            r328 = f32(frame.sp + 0xA0);
        }
        r623 = r294 * r326 + r315 * r324 + r318 * r327;
        r627 = r328 * r326 + r303 * r324 + r309 * r327;
        r630 = r287 * r326 + r312 * r324 + r306 * r327;
        r633 = -(r319 + r325);
        r635 = f32(frame.sp);
        r636 = f32(frame.sp + 4);
        r638 = f32(frame.sp + 8);
        r640 = f32(frame.sp + 0xC);
        r642 = f32(frame.sp + 0x10);
        r644 = f32(frame.sp + 0x14);
        f32(frame.sp + 8) = r294 * r635 + r315 * r636 + r318 * r638;
        f32(frame.sp) = r328 * r635 + r303 * r636 + r309 * r638;
        f32(frame.sp + 0xC) = r328 * r640 + r303 * r642 + r309 * r644;
        f32(frame.sp + 4) = r287 * r635 + r312 * r636 + r306 * r638;
        f32(frame.sp + 0x10) = r287 * r640 + r312 * r642 + r306 * r644;
        f32(frame.sp + 0x14) = r294 * r640 + r315 * r642 + r318 * r644;
        f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + r627 * r633;
        f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + r630 * r633;
        f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + r623 * r633;
        f32(frame.sp + 0x18) = r627;
        f32(frame.sp + 0x1C) = r630;
        f32(frame.sp + 0x20) = r623;
L2AF410:
        r840 = f32(self + 0x94);
        r842 = f32(self + 0x9C);
        f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(self + 0x98);
        f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + r840;
        f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + r842;
        call(f_0034F5A0, 0x2AF44C, (int32_t)0xFF404040u);
        call(f_0034E880, 0x2AF454, self + 0xA4);
        if (i32(self + 0x34) != 0) {
            call(f_0029FB78, 0x2AF46C, 0, frame.sp + 0x30, Num(0.0f));
            if (i32(self + 0x34) != 3) {
                r878 = call_f(f_002718F8, 0x2AF4B0);
                r875 = f32(self + 0x38) + r878 / max(f32(frame.sp + 0x34), 0.01f);
            } else {
                r867 = call_f(f_002718F8, 0x2AF484);
                r875 = f32(self + 0x38) - r867 / max(f32(frame.sp + 0x34), 0.01f);
            }
            f32(self + 0x38) = r875;
            f32(self + 0x38) = max(0.0f, min(f32(self + 0x38), 1.0f));
        }
        v892 = call(f_00294D40, 0x2AF4FC);
        v895 = i32(self + 0x34);
        r896 = f32(v892 + 0x30);
        if (v895 != 0) {
            f32(frame.sp + 0x30) = -110.0f;
            f32(frame.sp + 0x38) = 100.0f;
            f32(frame.sp + 0x34) = -30.0f;
            r908 = f32(frame.sp + 0x24);
            r912 = f32(frame.sp + 0x30) - r908;
            r914 = f32(frame.sp + 0x34) - f32(frame.sp + 0x28);
            r915 = f32(frame.sp + 0x38) - f32(frame.sp + 0x2C);
            r919 = rsqrt(1.0f, r912 * r912 + r914 * r914 + r915 * r915);
            r920 = r915 * r919;
            r921 = r912 * r919;
            r922 = r914 * r919;
            f32(frame.sp + 0x48) = r920;
            f32(frame.sp + 0x40) = r921;
            f32(frame.sp + 0x44) = r922;
            if (v895 != 3) {
                if (v895 != 1) {
                    r926 = f32(self + 0x38);
                    if (v895 != 2) goto L2AF5F0;
                    r925 = -3.0f;
                } else {
                    r925 = 15.0f;
                    r926 = f32(self + 0x38);
                }
            } else {
                r925 = -2.2f;
                r926 = f32(self + 0x38);
            }
            r932 = r926 * r925;
            f32(frame.sp + 0x48) = r920 * r932;
            f32(frame.sp + 0x40) = r921 * r932;
            f32(frame.sp + 0x44) = r922 * r932;
L2AF5F0:
            r941 = 1.0f - r926;
            f32(frame.sp + 0x24) = r908 + f32(frame.sp + 0x40);
            r896 = r941 * r941;
            f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x44);
            f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x48);
        }
        if (!(r896 < 1.0f)) {
            v954 = i32(self + 0x1AC);
        } else {
            call(f_0034E788, 0x2AF654, r896);
            v954 = i32(self + 0x1AC);
        }
        if (v954 != 0 && 0.2f < r896) {
            call(f_0034BDA8, 0x2AF690, i32(self + 0x44), frame.sp, 0, i32(frame.sp + 0x100));
            call(f_002B1270, 0x2AF69C, self, frame.sp);
            call(f_002B17F8, 0x2AF6A8, self, frame.sp);
            if (i32(self + 0x504) != 0) {
                u64(frame.sp + 0x30) = u64(frame.sp);
                u64(frame.sp + 0x38) = u64(frame.sp + 8);
                u64(frame.sp + 0x40) = u64(frame.sp + 0x10);
                u64(frame.sp + 0x48) = u64(frame.sp + 0x18);
                u64(frame.sp + 0x50) = u64(frame.sp + 0x20);
                u64(frame.sp + 0x58) = u64(frame.sp + 0x28);
                v998 = i32(self + 0x6C);
                f32(frame.sp + 0x54) = f32(frame.sp + 0x54) + f32(frame.sp + 0x3C) * 0.203f;
                f32(frame.sp + 0x58) = f32(frame.sp + 0x58) + f32(frame.sp + 0x40) * 0.203f;
                f32(frame.sp + 0x5C) = f32(frame.sp + 0x5C) + f32(frame.sp + 0x44) * 0.203f;
                call(f_0034BF78, 0x2AF764, v998, frame.sp + 0x30);
            }
            v1003 = i32(self + 0x28);
            if (v1003 != 2) {
                if (v1003 != 0 && v1003 != 7 && v1003 != 8 && v1003 != 1) {
                    call(f_0034F928, 0x2AF7B8, i32(self + 0x1B0), frame.sp);
                    call(f_0034CB98, 0x2AF7C4, i32(self + 0x44), frame.sp + 0x30);
                    r1034 = f32(frame.sp + 0x34) - f32(frame.sp + 0x30);
                    r1038 = f32(frame.sp + 0x44) - f32(frame.sp + 0x40);
                    r1049 = r1034 * -0.5f - 0.6f;
                    r1052 = r1038 * -0.5f - 0.6f;
                    r1056 = r1038 * 0.5f + 0.6f;
                    r1058 = r1034 * 0.5f + 0.6f;
                    call(f_00297B60, 0x2AF848, frame.sp + 0xD0, -1, (int32_t)0xFF000000u, r1049, Num(-f32(self + 0x88)), r1052, Num(0.0f), Num(0.0f));
                    r1062 = f32(self + 0x88);
                    u64(frame.sp + 0x50) = u64(frame.sp + 0xD0);
                    u64(frame.sp + 0x58) = u64(frame.sp + 0xD8);
                    u64(frame.sp + 0x60) = u64(frame.sp + 0xE0);
                    u64(frame.sp + 0x68) = u64(frame.sp + 0xE8);
                    call(f_00297B60, 0x2AF8B8, frame.sp + 0xD0, -1, (int32_t)0xFF000000u, r1049, Num(-r1062), r1056, Num(0.0f), Num(1.0f));
                    r1080 = f32(self + 0x88);
                    u64(frame.sp + 0x70) = u64(frame.sp + 0xD0);
                    u64(frame.sp + 0x78) = u64(frame.sp + 0xD8);
                    u64(frame.sp + 0x80) = u64(frame.sp + 0xE0);
                    u64(frame.sp + 0x88) = u64(frame.sp + 0xE8);
                    call(f_00297B60, 0x2AF924, frame.sp + 0xD0, -1, (int32_t)0xFF000000u, r1058, Num(-r1080), r1052, Num(1.0f), Num(0.0f));
                    r1097 = f32(self + 0x88);
                    u64(frame.sp + 0x90) = u64(frame.sp + 0xD0);
                    u64(frame.sp + 0x98) = u64(frame.sp + 0xD8);
                    u64(frame.sp + 0xA0) = u64(frame.sp + 0xE0);
                    u64(frame.sp + 0xA8) = u64(frame.sp + 0xE8);
                    call(f_00297B60, 0x2AF990, frame.sp + 0xD0, -1, (int32_t)0xFF000000u, r1058, Num(-r1097), r1056, Num(1.0f), Num(1.0f));
                    u64(frame.sp + 0xB0) = u64(frame.sp + 0xD0);
                    u64(frame.sp + 0xB8) = u64(frame.sp + 0xD8);
                    u64(frame.sp + 0xC0) = u64(frame.sp + 0xE0);
                    u64(frame.sp + 0xC8) = u64(frame.sp + 0xE8);
                    v1124 = i32(0x416578);
                    u64(frame.sp + 0xD0) = u64(0x416570);
                    i32(frame.sp + 0xD8) = v1124;
                    call(f_0034DB70, 0x2AFA0C, frame.sp + 0x50, kKeep, frame.sp + 0xD0, 6);
                    call(f_0034F888, 0x2AFA14);
                }
            } else {
                call(f_002B0FB8, 0x2AF780, self, frame.sp, r896);
            }
        }
        call(f_0034E7E8, 0x2AFA1C);
        call(f_0034D988, 0x2AFA24, 2);
        call(f_0034E120, 0x2AFA2C);
        call(f_0034E198, 0x2AFA44, 0, 0, 1, 1, 0);
        v19 = call(f_0034F670, 0x2AFA4C);
    }
    return ret(v19);
}
DECOMP_PORT(002AE250, 0)

// ModelControlKeyDown
static void decomp_002AFA90(void) {
    return ret(0);
}
DECOMP_PORT(002AFA90, 0)

// CarViewFree
static void decomp_002AFA98(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = car_view::model(self);
    if (v8 == -1) return tail(frame, f_002B38F8);
    call(f_0034B968, 0x2AFAC4, v8);
    car_view::model(self) = -1;
    call(f_002B38F8, 0x2AFAD0);
    int32_t v16 = i8(self + 0x48);
    if (v16 != 0) {
        v16 = call(f_00132798, 0x2AFAE4, self + 0x48);
        i8(self + 0x48) = 0;
    }
    return ret(v16);
}
DECOMP_PORT(002AFA98, 0)

// CarViewLoad
static void decomp_002AFB18(void) {
    Frame frame(0x510);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v25;
    int32_t v40;
    int32_t v44;
    int32_t v48;
    int32_t v64;
    int32_t v67;
    int32_t v68;
    int32_t v72;
    int32_t v77;
    int32_t v83;
    int32_t v125;
    int32_t v132;
    int32_t v138;
    int32_t v139;
    int32_t v149;
    int32_t v150;
    int32_t v156;
    int32_t v158;
    int32_t v179;
    int32_t v190;
    int32_t v201;
    int32_t v237;
    int32_t v240;
    uint64_t v261;
    int32_t v283;
    int32_t v285;
    int32_t v289;
    int32_t v318;
    int32_t v339;
    if (car_view::use(self) != 2) {
        call(f_002B0BC0, 0x2AFBF0, self, frame.sp + 0x40, self + 0x68, frame.sp + 0x484);
        v64 = car_view::use(self);
        v67 = 1;
        if (v64 < 2) {
            if (v64 < 0) {
                car_view::is_on(self) = v67;
                goto L2AFC30;
            }
            v68 = call(f_0013D4B0, 0x2AFC10);
            v72 = call(f_002DA480, 0x2AFC18, v68);
            v67 = 1;
            if (i32(frame.sp + 0x484) == v72) {
                car_view::is_on(self) = 0;
                return ret(v67);
            }
        }
        car_view::is_on(self) = v67;
L2AFC30:
        v77 = car_view::model(self);
        if (v77 == -1) {
            v83 = self + 0x48;
        } else {
            call(f_0034B968, 0x2AFC48, v77);
            car_view::model(self) = -1;
            if (i8(self + 0x48) == 0) {
                v83 = self + 0x48;
            } else {
                v83 = self + 0x48;
                call(f_00132798, 0x2AFC60, v83);
                i8(self + 0x48) = 0;
            }
        }
        call(f_003A7068, 0x2AFC80, v83, 0x416648 /* "%s.car" */, frame.sp + 0x40);
        call(f_00132890, 0x2AFC88, v83);
        call(f_003A7068, 0x2AFCA0, frame.sp + 0x140, 0x416650 /* "%s.car/lod.val" */, frame.sp + 0x40);
        if (call(f_001326F8, 0x2AFCA8, frame.sp + 0x140) == 0) {
            call(f_00331E48, 0x2AFCBC, 0x416660 /* "CarModelView: %s not resident!" */, frame.sp + 0x140);
            call(f_003A7068, 0x2AFCD0, frame.sp + 0x140, 0x416680 /* "*%s.car/lod.val" */, frame.sp + 0x40);
        }
        v125 = call(f_00134DD0, 0x2AFCD8, frame.sp + 0x140);
        if (car_view::is_painted(self) == 0) {
            v139 = car_view::use(self);
            if (v139 != 5) {
                if (v139 != 0) {
                    v158 = call(f_00128AF0, 0x2AFD6C, i32(frame.sp + 0x484));
                    v156 = i32(v158 + 4);
                } else {
                    v156 = i32(i32(car_view::choice(self)) * 4 + car_view::cars(self));
                }
                v132 = frame.sp + 0x30;
                call(f_00128940, 0x2AFD80, v132, frame.sp + 0x40, v156);
            } else {
                call(f_00331DF0, 0x2AFD18, 0x416690 /* "CarModelView: CMV Carshop not supported anymore" */);
                v132 = frame.sp + 0x30;
                v149 = u8(0x4166CA);
                v150 = u16(0x4166C8);
                u64(frame.sp + 0x30) = u64(0x4166C0 /* "stock1.tex" */);
                i16(frame.sp + 0x38) = v150;
                i8(frame.sp + 0x3A) = v149;
            }
            v138 = frame.sp + 0x240;
        } else {
            v132 = frame.sp + 0x30;
            call(f_003A778C, 0x2AFCF8, v132, i32(0x3D8190));
            v138 = frame.sp + 0x240;
        }
        call(f_003A7068, 0x2AFD98, v138, 0x4166D0 /* "%s1.tex" */, frame.sp + 0x40);
        v179 = call_at(i32(i32(v125) + 8), 0x2AFDB0, v125, 0x4166D8 /* "low" */);
        v190 = call_at(i32(i32(v179) + 0x18), 0x2AFDD0, v179, 0x4166E0 /* "base_tex" */, v138);
        v201 = call_at(i32(i32(v179) + 0x18), 0x2AFDF0, v179, 0x4166F0 /* "base_texa" */, 0);
        call(f_003A778C, 0x2AFE00, frame.sp, v190);
        i32(frame.sp + 0x10) = 0;
        call(f_003A778C, 0x2AFE10, frame.sp + 0x14, v132);
        i32(frame.sp + 0x24) = 0;
        i32(frame.sp + 0x28) = 0;
        u64(frame.sp + 0x80) = u64(frame.sp);
        u64(frame.sp + 0x88) = u64(frame.sp + 8);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x10);
        u64(frame.sp + 0x98) = u64(frame.sp + 0x18);
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x20);
        i32(frame.sp + 0xA8) = i32(frame.sp + 0x28);
        if (v201 != 0) call(f_003A778C, 0x2AFE84, frame.sp + 0x80, v201);
        call(f_00134D60, 0x2AFE8C, v125);
        call(f_0034CA70, 0x2AFE98, frame.sp, 1);
        v237 = frame.sp + 0xB0;
        if (v201 != 0) {
            v240 = call(f_003A7E30, 0x2AFEAC, frame.sp + 0x94, 0x2E);
            if (v240 != 0) i8(v240 - 1) = u8(v240 - 1) + 0x31;
            call(f_0034CA70, 0x2AFECC, frame.sp + 0x80, 1);
            v237 = frame.sp + 0xB0;
        }
        call(f_003A5FD0, 0x2AFEE0, v237, 0, 0x2C);
        v261 = u64(0x416708 /* "01c.tex" */);
        u64(frame.sp + 0xB0) = u64(0x416700 /* "template01c.tex" */);
        u64(frame.sp + 0xB8) = v261;
        i32(frame.sp + 0xC0) = 0;
        i32(frame.sp + 0xD4) = 0;
        call(f_003A7068, 0x2AFF10, frame.sp + 0xC4, 0x416710 /* "empty.tex" */, v261);
        call(f_0034CA70, 0x2AFF1C, v237, 1);
        call(f_003A5FD0, 0x2AFF30, frame.sp + 0xE0, 0, 0x2C);
        v283 = u8(0x41672A);
        v285 = u16(0x416728);
        u64(frame.sp + 0xE0) = u64(0x416720 /* "Helmet.tex" */);
        i16(frame.sp + 0xE8) = v285;
        i8(frame.sp + 0xEA) = v283;
        v289 = i32(0x416738 /* "tex" */);
        u64(frame.sp + 0xF4) = u64(0x416730 /* "helmet1.tex" */);
        i32(frame.sp + 0xFC) = v289;
        i32(frame.sp + 0xF0) = 0;
        i32(frame.sp + 0x104) = 0;
        call(f_0034CA70, 0x2AFF84, frame.sp + 0xE0, 1);
        call(f_003A7068, 0x2AFF9C, frame.sp + 0x340, 0x416638 /* "%s.car/low1.mod" */, frame.sp + 0x40);
        if (call(f_001326F8, 0x2AFFA4, frame.sp + 0x340) != 0) {
            v318 = frame.sp + 0x340;
        } else {
            call(f_00331E48, 0x2AFFBC, 0x416660 /* "CarModelView: %s not resident!" */, frame.sp + 0x340);
            call(f_003A7068, 0x2AFFD0, frame.sp + 0x340, 0x416740 /* "*%s.car/low1.mod" */, frame.sp + 0x40);
            v318 = frame.sp + 0x340;
        }
        car_view::model(self) = call(f_0034CEF0, 0x2AFFDC, v318, 0);
        call(f_0034C1F8, 0x2AFFE4);
        if (car_view::is_painted(self) != 0) {
            call(f_003A7068, 0x2B0000, frame.sp + 0x440, 0x416758 /* "paintkit.res/paint.mod" */);
            i32(self + 0x6C) = call(f_0034CEF0, 0x2B000C, frame.sp + 0x440, 0);
        }
    } else {
        v15 = car_view::model(self);
        if (v15 == -1) {
            v25 = self;
        } else {
            call(f_0034B968, 0x2AFB68, v15);
            car_view::model(self) = -1;
            if (i8(self + 0x48) != 0) {
                call(f_00132798, 0x2AFB7C, self + 0x48);
                i8(self + 0x48) = 0;
            }
            v25 = self;
        }
        call(f_002B0BC0, 0x2AFB94, v25, frame.sp, self + 0x68, frame.sp + 0x480);
        call(f_003A7068, 0x2AFBAC, frame.sp + 0x40, 0x416638 /* "%s.car/low1.mod" */, frame.sp);
        v40 = call(f_00335278, 0x2AFBB4);
        v44 = call(f_0013D3E0, 0x2AFBBC, v40);
        v48 = call(f_00211230, 0x2AFBC4, v44);
        car_view::model(self) = call(f_0034CEF0, 0x2AFBD0, frame.sp + 0x40, v48);
    }
    v339 = car_view::model(self);
    if (v339 != 0) call(f_0034CB98, 0x2B0024, v339, self + 0x1BC);
    call(f_002B0D20, 0x2B002C, self);
    v67 = call(f_002B0FB0, 0x2B0034, self);
    return ret(v67);
}
DECOMP_PORT(002AFB18, 0)

// CarViewMoveTo
static void decomp_002B0060(void) {
    Frame frame(0x1A0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t v282;
    Num r284;
    u64(self + 0xE0) = u64(self + 0xB0);
    u64(self + 0xE8) = u64(self + 0xB8);
    u64(self + 0xF0) = u64(self + 0xC0);
    u64(self + 0xF8) = u64(self + 0xC8);
    u64(self + 0x100) = u64(self + 0xD0);
    u64(self + 0x108) = u64(self + 0xD8);
    f32(self + 0x110) = 1.0f;
    i32(self + 0x114) = 0;
    i32(self + 0x118) = 0;
    i32(self + 0x11C) = 0;
    f32(self + 0x120) = 1.0f;
    i32(self + 0x124) = 0;
    i32(self + 0x128) = 0;
    i32(self + 0x12C) = 0;
    f32(self + 0x130) = 1.0f;
    i32(self + 0x134) = 0;
    i32(self + 0x13C) = 0;
    i32(self + 0x138) = 0;
    i32(frame.sp) = 0;
    f32(self + 0x13C) = -358.3f;
    f32(self + 0x138) = -0.65f;
    f32(self + 0x134) = 1.2f;
    f32(frame.sp + 4) = x1;
    Num r55 = f32(frame.sp);
    i32(frame.sp + 8) = 0;
    Num r58 = call_f(f_0039BB28, 0x2B01B8, x1);
    Num r63 = call_f(f_0039BD68, 0x2B01C4, x1);
    f32(frame.sp + 0x10) = r58;
    f32(frame.sp + 0x14) = r55;
    f32(frame.sp + 0x1C) = r55;
    f32(frame.sp + 0x18) = -r63;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp + 0x28) = r63;
    f32(frame.sp + 0x30) = r58;
    f32(frame.sp + 0x24) = r55;
    f32(frame.sp + 0x2C) = r55;
    Num r68 = call_f(f_0039BB28, 0x2B01F4, r55);
    Num r73 = call_f(f_0039BD68, 0x2B0200, r55);
    f32(frame.sp + 0x60) = r68;
    f32(frame.sp + 0x50) = r68;
    f32(frame.sp + 0x40) = 1.0f;
    f32(frame.sp + 0x44) = r55;
    f32(frame.sp + 0x48) = r55;
    f32(frame.sp + 0x5C) = -r73;
    f32(frame.sp + 0x4C) = r55;
    f32(frame.sp + 0x54) = r73;
    f32(frame.sp + 0x58) = r55;
    Num r76 = f32(frame.sp + 0x10);
    Num r77 = f32(frame.sp + 0x48);
    Num r78 = f32(frame.sp + 0x50);
    Num r79 = f32(frame.sp + 0x54);
    Num r80 = f32(frame.sp + 0x44);
    Num r81 = f32(frame.sp + 0x4C);
    Num r82 = f32(frame.sp + 0x1C);
    Num r83 = f32(frame.sp + 0x28);
    Num r84 = f32(frame.sp + 0x58);
    Num r88 = f32(frame.sp + 0x5C);
    Num r92 = f32(frame.sp + 0x60);
    Num r96 = f32(frame.sp + 0x20);
    Num r97 = f32(frame.sp + 0x2C);
    Num r98 = f32(frame.sp + 0x14);
    Num r99 = f32(frame.sp + 0x18);
    Num r103 = f32(frame.sp + 0x24);
    Num r107 = f32(frame.sp + 0x30);
    f32(frame.sp + 0x10) = r76 * 1.0f + r82 * r80 + r83 * r77;
    f32(frame.sp + 0x1C) = r76 * r81 + r82 * r78 + r83 * r79;
    f32(frame.sp + 0x28) = r76 * r84 + r82 * r88 + r83 * r92;
    f32(frame.sp + 0x14) = r98 * 1.0f + r96 * r80 + r97 * r77;
    f32(frame.sp + 0x20) = r98 * r81 + r96 * r78 + r97 * r79;
    f32(frame.sp + 0x2C) = r98 * r84 + r96 * r88 + r97 * r92;
    f32(frame.sp + 0x18) = r99 * 1.0f + r103 * r80 + r107 * r77;
    f32(frame.sp + 0x24) = r99 * r81 + r103 * r78 + r107 * r79;
    f32(frame.sp + 0x30) = r99 * r84 + r103 * r88 + r107 * r92;
    Num r122 = call_f(f_0039BB28, 0x2B0304, r55);
    Num r127 = call_f(f_0039BD68, 0x2B0310, r55);
    f32(frame.sp + 0x40) = r122;
    f32(frame.sp + 0x50) = r122;
    f32(frame.sp + 0x44) = r127;
    f32(frame.sp + 0x48) = r55;
    f32(frame.sp + 0x4C) = -r127;
    f32(frame.sp + 0x54) = r55;
    f32(frame.sp + 0x58) = r55;
    f32(frame.sp + 0x5C) = r55;
    f32(frame.sp + 0x60) = 1.0f;
    Num r132 = f32(frame.sp + 0x44);
    Num r133 = f32(frame.sp + 0x10);
    Num r134 = f32(frame.sp + 0x48);
    Num r135 = f32(frame.sp + 0x50);
    Num r136 = f32(frame.sp + 0x54);
    Num r137 = f32(frame.sp + 0x40);
    Num r138 = f32(frame.sp + 0x4C);
    Num r139 = f32(frame.sp + 0x1C);
    Num r140 = f32(frame.sp + 0x28);
    Num r141 = f32(frame.sp + 0x5C);
    Num r144 = r133 * r138 + r139 * r135 + r140 * r136;
    Num r145 = f32(frame.sp + 0x58);
    Num r151 = r133 * r145 + r139 * r141 + r140 * 1.0f;
    Num r152 = f32(frame.sp + 0x20);
    Num r153 = f32(frame.sp + 0x2C);
    Num r154 = f32(frame.sp + 0x14);
    Num r157 = r154 * r137 + r152 * r132 + r153 * r134;
    Num r160 = r154 * r145 + r152 * r141 + r153 * 1.0f;
    Num r161 = f32(frame.sp + 0x18);
    Num r164 = r154 * r138 + r152 * r135 + r153 * r136;
    Num r165 = f32(frame.sp + 0x24);
    Num r166 = f32(frame.sp + 0x30);
    Num r169 = r161 * r137 + r165 * r132 + r166 * r134;
    f32(frame.sp + 0x10) = r133 * r137 + r139 * r132 + r140 * r134;
    Num r172 = r161 * r138 + r165 * r135 + r166 * r136;
    f32(frame.sp + 0x28) = r151;
    f32(frame.sp + 0x1C) = r144;
    Num r175 = r161 * r145 + r165 * r141 + r166 * 1.0f;
    f32(frame.sp + 0x14) = r157;
    f32(frame.sp + 0x20) = r164;
    f32(frame.sp + 0x2C) = r160;
    f32(frame.sp + 0x18) = r169;
    f32(frame.sp + 0x24) = r172;
    f32(frame.sp + 0x30) = r175;
    Num r176 = f32(self + 0x110);
    Num r177 = f32(frame.sp + 0x10);
    Num r178 = f32(self + 0x11C);
    Num r179 = f32(self + 0x128);
    Num r186 = f32(self + 0x114);
    Num r190 = f32(self + 0x120);
    Num r191 = f32(self + 0x12C);
    Num r192 = f32(self + 0x118);
    Num r196 = f32(self + 0x124);
    Num r200 = f32(self + 0x130);
    f32(self + 0x110) = r176 * r177 + r178 * r157 + r179 * r169;
    f32(self + 0x128) = r176 * r151 + r178 * r160 + r179 * r175;
    f32(self + 0x11C) = r176 * r144 + r178 * r164 + r179 * r172;
    f32(self + 0x114) = r186 * r177 + r190 * r157 + r191 * r169;
    f32(self + 0x120) = r186 * r144 + r190 * r164 + r191 * r172;
    f32(self + 0x12C) = r186 * r151 + r190 * r160 + r191 * r175;
    f32(self + 0x118) = r192 * r177 + r196 * r157 + r200 * r169;
    f32(self + 0x124) = r192 * r144 + r196 * r164 + r200 * r172;
    f32(self + 0x130) = r192 * r151 + r196 * r160 + r200 * r175;
    f32(frame.sp) = x0;
    f32(frame.sp + 4) = r55;
    f32(frame.sp + 8) = r55;
    Num r215 = call_f(f_0039BB28, 0x2B04E0, r55);
    Num r220 = call_f(f_0039BD68, 0x2B04EC, r55);
    f32(frame.sp + 0x70) = r215;
    f32(frame.sp + 0x74) = r55;
    f32(frame.sp + 0x7C) = r55;
    f32(frame.sp + 0x78) = -r220;
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x90) = r215;
    f32(frame.sp + 0x88) = r220;
    f32(frame.sp + 0x84) = r55;
    f32(frame.sp + 0x8C) = r55;
    Num r225 = call_f(f_0039BB28, 0x2B051C, x0);
    Num r230 = call_f(f_0039BD68, 0x2B0528, x0);
    f32(frame.sp + 0xC0) = r225;
    f32(frame.sp + 0xB0) = r225;
    f32(frame.sp + 0xA0) = 1.0f;
    f32(frame.sp + 0xA4) = r55;
    f32(frame.sp + 0xA8) = r55;
    f32(frame.sp + 0xBC) = -r230;
    f32(frame.sp + 0xAC) = r55;
    f32(frame.sp + 0xB4) = r230;
    f32(frame.sp + 0xB8) = r55;
    Num r233 = f32(frame.sp + 0x70);
    Num r234 = f32(frame.sp + 0xB8);
    Num r235 = f32(frame.sp + 0xB0);
    Num r236 = f32(frame.sp + 0xBC);
    Num r237 = f32(frame.sp + 0xAC);
    Num r238 = f32(frame.sp + 0xA4);
    Num r239 = f32(frame.sp + 0x74);
    Num r240 = f32(frame.sp + 0x78);
    Num r241 = f32(frame.sp + 0xB4);
    Num r245 = f32(frame.sp + 0xC0);
    Num r249 = f32(frame.sp + 0xA8);
    Num r253 = f32(frame.sp + 0x80);
    Num r254 = f32(frame.sp + 0x88);
    Num r255 = f32(frame.sp + 0x8C);
    Num r256 = f32(frame.sp + 0x7C);
    Num r257 = f32(frame.sp + 0x84);
    Num r258 = f32(frame.sp + 0x90);
    f32(frame.sp + 0x70) = 1.0f * r233 + r237 * r239 + r234 * r240;
    f32(frame.sp + 0x7C) = 1.0f * r256 + r237 * r253 + r234 * r257;
    f32(frame.sp + 0x88) = 1.0f * r254 + r237 * r255 + r234 * r258;
    f32(frame.sp + 0x74) = r238 * r233 + r235 * r239 + r236 * r240;
    f32(frame.sp + 0x80) = r238 * r256 + r235 * r253 + r236 * r257;
    f32(frame.sp + 0x8C) = r238 * r254 + r235 * r255 + r236 * r258;
    f32(frame.sp + 0x78) = r249 * r233 + r241 * r239 + r245 * r240;
    f32(frame.sp + 0x84) = r249 * r256 + r241 * r253 + r245 * r257;
    f32(frame.sp + 0x90) = r249 * r254 + r241 * r255 + r245 * r258;
    Num r279 = call_f(f_0039BB28, 0x2B062C, r55);
    call(f_0039BD68, 0x2B0638, r55);
    v282 = result();
    r284 = result_f();
    f32(frame.sp + 0xA0) = r279;
    f32(frame.sp + 0xB0) = r279;
    f32(frame.sp + 0xA4) = r284;
    f32(frame.sp + 0xA8) = r55;
    f32(frame.sp + 0xAC) = -r284;
    f32(frame.sp + 0xB4) = r55;
    f32(frame.sp + 0xB8) = r55;
    f32(frame.sp + 0xBC) = r55;
    f32(frame.sp + 0xC0) = 1.0f;
    Num r288 = f32(frame.sp + 0xAC);
    Num r289 = f32(frame.sp + 0xB8);
    Num r290 = f32(frame.sp + 0xB0);
    Num r291 = f32(frame.sp + 0xBC);
    Num r292 = f32(frame.sp + 0x70);
    Num r293 = f32(frame.sp + 0xA4);
    Num r294 = f32(frame.sp + 0xA0);
    Num r295 = f32(frame.sp + 0x74);
    Num r296 = f32(frame.sp + 0x78);
    Num r297 = f32(frame.sp + 0xB4);
    Num r300 = r293 * r292 + r290 * r295 + r291 * r296;
    Num r301 = f32(frame.sp + 0xA8);
    Num r307 = r301 * r292 + r297 * r295 + 1.0f * r296;
    Num r308 = f32(frame.sp + 0x80);
    Num r309 = f32(frame.sp + 0x88);
    Num r310 = f32(frame.sp + 0x8C);
    Num r311 = f32(frame.sp + 0x7C);
    Num r312 = f32(frame.sp + 0x84);
    Num r313 = f32(frame.sp + 0x90);
    Num r316 = r294 * r311 + r288 * r308 + r289 * r312;
    Num r319 = r293 * r309 + r290 * r310 + r291 * r313;
    Num r322 = r294 * r309 + r288 * r310 + r289 * r313;
    Num r325 = r293 * r311 + r290 * r308 + r291 * r312;
    f32(frame.sp + 0x70) = r294 * r292 + r288 * r295 + r289 * r296;
    Num r328 = r301 * r311 + r297 * r308 + 1.0f * r312;
    f32(frame.sp + 0x74) = r300;
    f32(frame.sp + 0x78) = r307;
    Num r331 = r301 * r309 + r297 * r310 + 1.0f * r313;
    f32(frame.sp + 0x7C) = r316;
    f32(frame.sp + 0x88) = r322;
    f32(frame.sp + 0x80) = r325;
    f32(frame.sp + 0x8C) = r319;
    f32(frame.sp + 0x84) = r328;
    f32(frame.sp + 0x90) = r331;
    Num r332 = f32(frame.sp + 0x70);
    Num r333 = f32(self + 0x110);
    Num r334 = f32(self + 0x114);
    Num r335 = f32(self + 0x118);
    Num r336 = f32(self + 0x124);
    Num r340 = f32(self + 0x11C);
    Num r344 = f32(self + 0x120);
    Num r354 = f32(self + 0x128);
    Num r358 = f32(self + 0x12C);
    Num r359 = f32(self + 0x130);
    f32(self + 0x110) = r332 * r333 + r316 * r334 + r322 * r335;
    f32(self + 0x11C) = r332 * r340 + r316 * r344 + r322 * r336;
    f32(self + 0x128) = r332 * r354 + r316 * r358 + r322 * r359;
    f32(self + 0x114) = r300 * r333 + r325 * r334 + r319 * r335;
    f32(self + 0x120) = r300 * r340 + r325 * r344 + r319 * r336;
    f32(self + 0x12C) = r300 * r354 + r325 * r358 + r319 * r359;
    f32(self + 0x118) = r307 * r333 + r328 * r334 + r331 * r335;
    f32(self + 0x124) = r307 * r340 + r328 * r344 + r331 * r336;
    f32(self + 0x130) = r307 * r354 + r328 * r358 + r331 * r359;
    Num r374 = f32(self + 0xE0);
    f32(self + 0x134) = f32(self + 0x134) + x2;
    f32(self + 0x138) = f32(self + 0x138) + x3;
    f32(self + 0x13C) = f32(self + 0x13C) + x4;
    Num r376 = f32(self + 0xF0);
    Num r377 = f32(self + 0x100);
    Num r379 = r374 + r376 + r377;
    if (!(r55 < r379)) {
        int32_t v400 = 0;
        if (r374 < r376) v400 = 1;
        int32_t v401 = v400 * 0x10;
        if (f32(v401 + self + 0xE0) < r377) {
            v400 = 2;
            v401 = 0x20;
        }
        int32_t v412 = v400 * 4;
        int32_t v423 = v400 * 0xC + self + 0xE0;
        v282 = modulo(modulo(v400 + 1, 3) + 1, 3) * 0x10 + self + 0xE0;
        int32_t v432 = modulo(v400 + 1, 3) * 4;
        int32_t v438 = modulo(modulo(v400 + 1, 3) + 1, 3) * 4;
        int32_t v440 = modulo(v400 + 1, 3) * 0xC + self + 0xE0;
        int32_t v443 = modulo(modulo(v400 + 1, 3) + 1, 3) * 0xC + self + 0xE0;
        Num r451 = sqrt(f32(v401 + self + 0xE0) - (f32(modulo(v400 + 1, 3) * 0x10 + self + 0xE0) + f32(v282)) + 1.0f);
        Num r453 = 0.5f / r451;
        f32(v412 + self + 0x140) = r451 * 0.5f;
        f32(self + 0x14C) = (f32(v438 + v440) - f32(v432 + v443)) * r453;
        f32(v432 + self + 0x140) = (f32(v432 + v423) + f32(v412 + v440)) * r453;
        f32(v438 + self + 0x140) = (f32(v438 + v423) + f32(v412 + v443)) * r453;
    } else {
        Num r384 = sqrt(r379 + 1.0f);
        Num r386 = 0.5f / r384;
        f32(self + 0x14C) = r384 * 0.5f;
        f32(self + 0x140) = (f32(self + 0xF4) - f32(self + 0xFC)) * r386;
        f32(self + 0x144) = (f32(self + 0xF8) - f32(self + 0xE8)) * r386;
        f32(self + 0x148) = (f32(self + 0xE4) - f32(self + 0xEC)) * r386;
    }
    Num r466 = f32(self + 0x110);
    Num r467 = f32(self + 0x120);
    Num r468 = f32(self + 0x130);
    Num r471 = r466 + r467 + r468;
    if (!(0.0f < r471)) {
        int32_t v495 = 0;
        if (r466 < r467) v495 = 1;
        int32_t v496 = v495 * 0x10;
        if (f32(v496 + self + 0x110) < r468) {
            v495 = 2;
            v496 = 0x20;
        }
        int32_t v507 = v495 * 4;
        int32_t v520 = v495 * 0xC + self + 0x110;
        v282 = modulo(modulo(v495 + 1, 3) + 1, 3) * 0x10 + self + 0x110;
        int32_t v529 = modulo(v495 + 1, 3) * 4;
        int32_t v535 = modulo(modulo(v495 + 1, 3) + 1, 3) * 4;
        int32_t v537 = modulo(v495 + 1, 3) * 0xC + self + 0x110;
        int32_t v540 = modulo(modulo(v495 + 1, 3) + 1, 3) * 0xC + self + 0x110;
        Num r548 = sqrt(f32(v496 + self + 0x110) - (f32(modulo(v495 + 1, 3) * 0x10 + self + 0x110) + f32(v282)) + 1.0f);
        Num r550 = 0.5f / r548;
        f32(v507 + self + 0x150) = r548 * 0.5f;
        f32(self + 0x15C) = (f32(v535 + v537) - f32(v529 + v540)) * r550;
        f32(v529 + self + 0x150) = (f32(v529 + v520) + f32(v507 + v537)) * r550;
        f32(v535 + self + 0x150) = (f32(v535 + v520) + f32(v507 + v540)) * r550;
    } else {
        Num r479 = sqrt(r471 + 1.0f);
        Num r481 = 0.5f / r479;
        f32(self + 0x15C) = r479 * 0.5f;
        f32(self + 0x150) = (f32(self + 0x124) - f32(self + 0x12C)) * r481;
        f32(self + 0x154) = (f32(self + 0x128) - f32(self + 0x118)) * r481;
        f32(self + 0x158) = (f32(self + 0x114) - f32(self + 0x11C)) * r481;
    }
    car_view::move_share(self) = 0.0f;
    return ret(v282);
}
DECOMP_PORT(002B0060, 0)

// CarViewPickNames
static void decomp_002B0BC0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v16;
    int32_t v85;
    int32_t v32;
    int32_t v34;
    int32_t v36;
    int32_t v41;
    int32_t v42;
    int32_t v54;
    int32_t v55;
    v16 = call(f_0013D4B0, 0x2B0BF0);
    if (i32(self + 0x1B4) != v16) return tail(frame, f_00331DF0, 0x4167B8 /* "carmodelview: Mode Carshop no longer supported" */);
    v32 = car_view::use(self);
    v34 = 0;
    if (v32 != 2) {
        if ((uint32_t)(v32 - 3) >= (uint32_t)3) {
            if (v32 != 9) {
                v41 = car_view::choice(self);
                v42 = i32(v41);
                if (v42 < 0) {
                    v55 = i32(v41);
                } else {
                    if (v42 < car_view::car_count(self)) {
                        if (call(f_0012A220, 0x2B0C88, i32(v42 * 4 + car_view::cars(self)), 0) != 0) goto L2B0C90;
                        v54 = car_view::choice(self);
                        goto L2B0CA0;
                    }
                    v55 = i32(v41);
                }
                call(f_00331E48, 0x2B0CD8, 0x4167E8 /* "CarModelViewer: %d not in (0, %d)!" */, v55, car_view::car_count(self));
                call(f_0012A508, 0x2B0CE0, 0);
                goto L2B0CE0;
            }
            v54 = car_view::choice(self);
L2B0CA0:
            v36 = i32(i32(v54) * 4 + car_view::cars(self));
            goto L2B0CB4;
        }
L2B0C90:
        v34 = call(f_0012A280, 0x2B0C98, 0);
        goto L2B0CE0;
    }
    v36 = i32(car_view::choice(self));
L2B0CB4:
    v34 = call(f_0012A460, 0x2B0CBC, v36);
L2B0CE0:
    call(f_003A778C, 0x2B0CEC, b, v34 + 8);
    i32(c) = i32(v34 + 0x38);
    v85 = i32(v34 + 4);
    i32(d) = v85;
    return ret(v85);
}
DECOMP_PORT(002B0BC0, kDiffNoResult)

// CarViewLoadSizes
static void decomp_002B0D20(void) {
    Frame frame(0x1C0);
    const int32_t self = arg(0);
    int32_t v96;
    call(f_002B0BC0, 0x2B0D5C, self, frame.sp + 0x100, frame.sp + 0x140, frame.sp + 0x144);
    call(f_003A7068, 0x2B0D70, frame.sp, 0x416810 /* "%s.car/physics.val" */, frame.sp + 0x100);
    if (call(f_001326F8, 0x2B0D78, frame.sp) == 0) {
        call(f_00331E48, 0x2B0D8C, 0x416660 /* "CarModelView: %s not resident!" */, frame.sp);
        call(f_003A7068, 0x2B0DA0, frame.sp, 0x416828 /* "*%s.car/physics.val" */, frame.sp + 0x100);
    }
    int32_t v44 = call(f_00134DD0, 0x2B0DA8, frame.sp);
    if (car_view::use(self) == 2) {
        v96 = i32(v44);
    } else {
        int32_t v57 = call_at(i32(i32(v44) + 8), 0x2B0DD4, v44, 0x416840 /* "front" */);
        int32_t v67 = call_at(i32(i32(v57) + 0x14), 0x2B0DF0, v57, 0x416848 /* "wheel_class" */);
        call(f_00221328, 0x2B0DFC, car_view::front_wheels(self), v67);
        int32_t v80 = call_at(i32(i32(v44) + 8), 0x2B0E10, v44, 0x416858 /* "rear" */);
        int32_t v88 = call_at(i32(i32(v80) + 0x14), 0x2B0E24, v80, 0x416848 /* "wheel_class" */);
        call(f_00221328, 0x2B0E30, car_view::rear_wheels(self), v88);
        v96 = i32(v44);
    }
    int32_t v106 = call_at(i32(v96 + 8), 0x2B0E60, v44, 0x416860 /* "Chassis" */);
    Num r119 = call_f_at(i32(i32(v106) + 0x24), 0x2B0E80, v106, 0x416868 /* "wheelbase" */);
    int32_t v124 = i32(i32(v106) + 0x24);
    car_view::wheelbase(self) = r119 * 0.0254f;
    Num r129 = call_f_at(v124, 0x2B0EA0, v106, 0x416878 /* "ftrack" */);
    int32_t v134 = i32(i32(v106) + 0x24);
    car_view::front_track(self) = r129 * 0.0254f;
    Num r139 = call_f_at(v134, 0x2B0EC0, v106, 0x416880 /* "rtrack" */);
    int32_t v144 = i32(i32(v44) + 8);
    car_view::rear_track(self) = r139 * 0.0254f;
    int32_t v146 = call_at(v144, 0x2B0EDC, v44, 0x416858 /* "rear" */);
    Num r159 = call_f_at(i32(i32(v146) + 0x50), 0x2B0EFC, v146, 0x416888 /* "ride" */, Num(0.0f));
    int32_t v164 = i32(i32(v44) + 8);
    car_view::rear_ride(self) = r159 * 0.0254f;
    int32_t v166 = call_at(v164, 0x2B0F18, v44, 0x416858 /* "rear" */);
    Num r177 = call_f_at(i32(i32(v166) + 0x24), 0x2B0F30, v166, 0x416890 /* "tire_diameter" */);
    int32_t v184 = call_at(i32(i32(v44) + 8), 0x2B0F48, v44, 0x416858 /* "rear" */);
    car_view::rear_wheel_height(self) = r177 * 0.0127f - call_f_at(i32(i32(v184) + 0x50), 0x2B0F60, v184, 0x416888 /* "ride" */, Num(0.0f)) * 0.0254f;
    return ret(call(f_00134D60, 0x2B0F88, v44));
}
DECOMP_PORT(002B0D20, kDiffNoResult)

// CarViewDriverStepJump
static void decomp_002B0FB0(void) {
    const int32_t self = arg(0);
    return tail(f_002B18A0, self);
}
DECOMP_PORT(002B0FB0, 0)

// CarViewDrawWheel
static void decomp_002B0FB8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r24;
    call(f_0018A938, 0x2B0FF0, frame.sp + 0x50);
    int32_t v20 = car_view::use(self);
    if (v20 != 2) {
        int32_t v26 = i32(b + 0x14);
        u64(frame.sp + 0x30) = u64(b + 0xC);
        i32(frame.sp + 0x38) = v26;
        r24 = f32(frame.sp + 0x30);
    } else {
        int32_t v23 = i32(self + 0x1A8);
        u64(frame.sp + 0x30) = u64(self + 0x1A0);
        i32(frame.sp + 0x38) = v23;
        r24 = f32(frame.sp + 0x30);
    }
    Num r28 = f32(frame.sp + 0x38);
    Num r29 = f32(frame.sp + 0x34);
    Num r30 = r24 * r24;
    Num r31 = r28 * r28;
    Num r34 = r29 * r29;
    Num r38 = f32(b + 0x20);
    Num r40 = f32(b + 0x18);
    Num r41 = r24 * -2.0f;
    Num r42 = f32(b + 0x1C);
    Num r43 = r29 * -2.0f;
    Num r44 = f32(b);
    Num r46 = f32(b + 4);
    Num r47 = r28 * -2.0f;
    Num r48 = f32(b + 8);
    Num r49 = 1.0f - (r31 + r31);
    Num r50 = f32(b + 0xC);
    Num r51 = 1.0f - (r30 + r30);
    Num r52 = f32(b + 0x10);
    Num r53 = 1.0f - (r34 + r34);
    Num r54 = f32(b + 0x14);
    Num r55 = r29 * r47;
    Num r56 = r28 * r43;
    Num r57 = r28 * r41;
    Num r58 = r24 * r43;
    Num r62 = r24 * r47;
    Num r69 = r29 * r41;
    f32(frame.sp + 0x18) = r51 * r40 + r58 * r42 + r62 * r38;
    f32(frame.sp) = r51 * r44 + r58 * r46 + r62 * r48;
    f32(frame.sp + 0xC) = r51 * r50 + r58 * r52 + r62 * r54;
    f32(frame.sp + 4) = r69 * r44 + r53 * r46 + r55 * r48;
    f32(frame.sp + 0x10) = r69 * r50 + r53 * r52 + r55 * r54;
    f32(frame.sp + 0x1C) = r69 * r40 + r53 * r42 + r55 * r38;
    f32(frame.sp + 8) = r57 * r44 + r56 * r46 + r49 * r48;
    f32(frame.sp + 0x14) = r57 * r50 + r56 * r52 + r49 * r54;
    f32(frame.sp + 0x20) = r57 * r40 + r56 * r42 + r49 * r38;
    if (v20 != 2) {
        Num r90 = f32(b + 0x28);
        i32(frame.sp + 0x40) = 0;
        i32(frame.sp + 0x48) = 0;
        f32(frame.sp + 0x44) = -r90 - 1.54f;
    } else {
        int32_t v89 = i32(self + 0x184);
        u64(frame.sp + 0x40) = u64(self + 0x17C);
        i32(frame.sp + 0x48) = v89;
        r24 = f32(frame.sp + 0x30);
        r29 = f32(frame.sp + 0x34);
        r28 = f32(frame.sp + 0x38);
    }
    Num r102 = f32(frame.sp + 0x40) * r24 + f32(frame.sp + 0x44) * r29 + f32(frame.sp + 0x48) * r28;
    Num r103 = f32(b + 0x24);
    Num r104 = r102 + r102;
    Num r106 = r104 * r28;
    Num r107 = r104 * r29;
    f32(frame.sp + 0x2C) = r106;
    f32(frame.sp + 0x28) = r107;
    f32(frame.sp + 0x24) = r104 * r24 + r103;
    f32(frame.sp + 0x28) = r107 + f32(b + 0x28);
    f32(frame.sp + 0x2C) = r106 + f32(b + 0x2C);
    call(f_0034F760, 0x2B1204);
    call(f_0034E788, 0x2B1218, Num(x0 * 0.3f));
    call(f_0034BDA8, 0x2B122C, car_view::model(self), frame.sp, 0, i32(frame.sp + 0x50));
    call(f_002B1270, 0x2B1238, self, frame.sp);
    call(f_0034E7E8, 0x2B1240);
    return ret(call(f_0034F710, 0x2B1248));
}
DECOMP_PORT(002B0FB8, kDiffNoResult)

// CarViewDrawWheels
static void decomp_002B1270(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2;
    int32_t v26;
    uint64_t v35;
    uint64_t v36;
    uint64_t v37;
    uint64_t v39;
    int32_t v40;
    Num r43;
    int32_t v44;
    Num r48;
    Num r49;
    Num r60;
    Num r64;
    Num r66;
    Num r73;
    Num r89;
    Num r90;
    Num r94;
    Num r99;
    Num r104;
    Num r109;
    Num r112;
    Num r113;
    Num r114;
    Num r115;
    Num r116;
    Num r117;
    Num r118;
    Num r119;
    Num r120;
    Num r124;
    Num r128;
    Num r132;
    Num r133;
    Num r134;
    Num r135;
    Num r139;
    Num r143;
    Num r158;
    Num r163;
    Num r165;
    Num r166;
    Num r167;
    Num r168;
    Num r169;
    Num r170;
    Num r171;
    Num r172;
    Num r173;
    Num r174;
    Num r177;
    Num r178;
    Num r184;
    Num r185;
    Num r186;
    Num r187;
    Num r190;
    Num r193;
    Num r194;
    Num r197;
    Num r198;
    Num r199;
    Num r202;
    Num r205;
    Num r208;
    Num r209;
    Num r210;
    Num r211;
    Num r212;
    Num r219;
    Num r223;
    Num r224;
    Num r225;
    Num r229;
    Num r233;
    v2 = 2;
    if (car_view::use(self) != 2) {
        v26 = 0;
        for (;;) {
            v35 = u64(b + 8);
            v36 = u64(b + 0x10);
            v37 = u64(b + 0x18);
            u64(frame.sp) = u64(b);
            u64(frame.sp + 8) = v35;
            u64(frame.sp + 0x10) = v36;
            u64(frame.sp + 0x18) = v37;
            v39 = u64(b + 0x28);
            u64(frame.sp + 0x20) = u64(b + 0x20);
            u64(frame.sp + 0x28) = v39;
            v40 = 0;
            if (v26 != 0 && v26 != 2) {
                r43 = 0.5f;
                v44 = (uint32_t)v26 < (uint32_t)2;
                if (v40 == 0) goto L2B1380;
            } else {
                v40 = 1;
                v44 = (uint32_t)v26 < (uint32_t)2;
            }
            r43 = -0.5f;
L2B1380:
            if (v44 == 0) {
                r48 = car_view::rear_track(self);
            } else {
                r48 = car_view::front_track(self);
            }
            r49 = r43 * r48;
            r60 = car_view::wheelbase(self);
            f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp) * r49;
            f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 4) * r49;
            r64 = -0.5f;
            f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 8) * r49;
            if (v44 != 0) r64 = 0.5f;
            r66 = r60 * r64;
            r73 = car_view::rear_wheel_height(self);
            f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x18) * r66 + f32(frame.sp + 0xC) * r73;
            f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x1C) * r66 + f32(frame.sp + 0x10) * r73;
            f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x20) * r66 + f32(frame.sp + 0x14) * r73;
            if (v40 == 0) {
                i32(frame.sp + 0x30) = 0;
                f32(frame.sp + 0x34) = 3.1415927f;
                i32(frame.sp + 0x38) = 0;
                r89 = f32(frame.sp + 0x34);
                r90 = f32(frame.sp + 0x30);
                r94 = call_f(f_0039BB28, 0x2B1470, r89);
                r99 = call_f(f_0039BD68, 0x2B147C, r89);
                f32(frame.sp + 0x40) = r94;
                f32(frame.sp + 0x44) = 0.0f;
                f32(frame.sp + 0x4C) = 0.0f;
                f32(frame.sp + 0x48) = -r99;
                f32(frame.sp + 0x50) = 1.0f;
                f32(frame.sp + 0x58) = r99;
                f32(frame.sp + 0x60) = r94;
                f32(frame.sp + 0x54) = 0.0f;
                f32(frame.sp + 0x5C) = 0.0f;
                r104 = call_f(f_0039BB28, 0x2B14AC, r90);
                r109 = call_f(f_0039BD68, 0x2B14B8, r90);
                f32(frame.sp + 0x90) = r104;
                f32(frame.sp + 0x80) = r104;
                f32(frame.sp + 0x70) = 1.0f;
                f32(frame.sp + 0x74) = 0.0f;
                f32(frame.sp + 0x78) = 0.0f;
                f32(frame.sp + 0x8C) = -r109;
                f32(frame.sp + 0x7C) = 0.0f;
                f32(frame.sp + 0x84) = r109;
                f32(frame.sp + 0x88) = 0.0f;
                r112 = f32(frame.sp + 0x40);
                r113 = f32(frame.sp + 0x78);
                r114 = f32(frame.sp + 0x80);
                r115 = f32(frame.sp + 0x84);
                r116 = f32(frame.sp + 0x74);
                r117 = f32(frame.sp + 0x7C);
                r118 = f32(frame.sp + 0x4C);
                r119 = f32(frame.sp + 0x58);
                r120 = f32(frame.sp + 0x88);
                r124 = f32(frame.sp + 0x8C);
                r128 = f32(frame.sp + 0x90);
                r132 = f32(frame.sp + 0x50);
                r133 = f32(frame.sp + 0x5C);
                r134 = f32(frame.sp + 0x44);
                r135 = f32(frame.sp + 0x48);
                r139 = f32(frame.sp + 0x54);
                r143 = f32(frame.sp + 0x60);
                f32(frame.sp + 0x40) = r112 * 1.0f + r118 * r116 + r119 * r113;
                f32(frame.sp + 0x4C) = r112 * r117 + r118 * r114 + r119 * r115;
                f32(frame.sp + 0x58) = r112 * r120 + r118 * r124 + r119 * r128;
                f32(frame.sp + 0x44) = r134 * 1.0f + r132 * r116 + r133 * r113;
                f32(frame.sp + 0x50) = r134 * r117 + r132 * r114 + r133 * r115;
                f32(frame.sp + 0x5C) = r134 * r120 + r132 * r124 + r133 * r128;
                f32(frame.sp + 0x48) = r135 * 1.0f + r139 * r116 + r143 * r113;
                f32(frame.sp + 0x54) = r135 * r117 + r139 * r114 + r143 * r115;
                f32(frame.sp + 0x60) = r135 * r120 + r139 * r124 + r143 * r128;
                r158 = call_f(f_0039BB28, 0x2B15BC, Num(0.0f));
                r163 = call_f(f_0039BD68, 0x2B15C8, Num(0.0f));
                f32(frame.sp + 0x70) = r158;
                f32(frame.sp + 0x80) = r158;
                f32(frame.sp + 0x74) = r163;
                f32(frame.sp + 0x78) = 0.0f;
                f32(frame.sp + 0x7C) = -r163;
                f32(frame.sp + 0x84) = 0.0f;
                f32(frame.sp + 0x88) = 0.0f;
                f32(frame.sp + 0x8C) = 0.0f;
                f32(frame.sp + 0x90) = 1.0f;
                r165 = f32(frame.sp + 0x74);
                r166 = f32(frame.sp + 0x78);
                r167 = f32(frame.sp + 0x80);
                r168 = f32(frame.sp + 0x84);
                r169 = f32(frame.sp + 0x40);
                r170 = f32(frame.sp + 0x7C);
                r171 = f32(frame.sp + 0x70);
                r172 = f32(frame.sp + 0x4C);
                r173 = f32(frame.sp + 0x58);
                r174 = f32(frame.sp + 0x88);
                r177 = r169 * r170 + r172 * r167 + r173 * r168;
                r178 = f32(frame.sp + 0x8C);
                r184 = r169 * r174 + r172 * r178 + r173 * 1.0f;
                r185 = f32(frame.sp + 0x50);
                r186 = f32(frame.sp + 0x5C);
                r187 = f32(frame.sp + 0x44);
                r190 = r187 * r174 + r185 * r178 + r186 * 1.0f;
                r193 = r187 * r171 + r185 * r165 + r186 * r166;
                r194 = f32(frame.sp + 0x48);
                r197 = r187 * r170 + r185 * r167 + r186 * r168;
                r198 = f32(frame.sp + 0x54);
                r199 = f32(frame.sp + 0x60);
                f32(frame.sp + 0x40) = r169 * r171 + r172 * r165 + r173 * r166;
                r202 = r194 * r171 + r198 * r165 + r199 * r166;
                r205 = r194 * r170 + r198 * r167 + r199 * r168;
                f32(frame.sp + 0x58) = r184;
                f32(frame.sp + 0x4C) = r177;
                r208 = r194 * r174 + r198 * r178 + r199 * 1.0f;
                f32(frame.sp + 0x44) = r193;
                f32(frame.sp + 0x50) = r197;
                f32(frame.sp + 0x5C) = r190;
                f32(frame.sp + 0x48) = r202;
                f32(frame.sp + 0x54) = r205;
                f32(frame.sp + 0x60) = r208;
                r209 = f32(frame.sp + 0x40);
                r210 = f32(frame.sp + 0xC);
                r211 = f32(frame.sp + 0x18);
                r212 = f32(frame.sp);
                r219 = f32(frame.sp + 4);
                r223 = f32(frame.sp + 0x10);
                r224 = f32(frame.sp + 0x1C);
                r225 = f32(frame.sp + 8);
                r229 = f32(frame.sp + 0x14);
                r233 = f32(frame.sp + 0x20);
                f32(frame.sp) = r212 * r209 + r210 * r193 + r211 * r202;
                f32(frame.sp + 0xC) = r212 * r177 + r210 * r197 + r211 * r205;
                f32(frame.sp + 0x18) = r212 * r184 + r210 * r190 + r211 * r208;
                f32(frame.sp + 4) = r219 * r209 + r223 * r193 + r224 * r202;
                f32(frame.sp + 0x10) = r219 * r177 + r223 * r197 + r224 * r205;
                f32(frame.sp + 0x1C) = r219 * r184 + r223 * r190 + r224 * r208;
                f32(frame.sp + 8) = r225 * r209 + r229 * r193 + r233 * r202;
                f32(frame.sp + 0x14) = r225 * r177 + r229 * r197 + r233 * r205;
                f32(frame.sp + 0x20) = r225 * r184 + r229 * r190 + r233 * r208;
            }
            if (v44 == 0) {
                call(f_00220740, 0x2B17A0, car_view::rear_wheels(self), frame.sp);
                ++v26;
            } else {
                call(f_00220740, 0x2B1790, car_view::front_wheels(self), frame.sp);
                ++v26;
            }
            v2 = v26 < 4;
            if (v2 == 0) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(002B1270, kDiffNoResult)

// CarViewAttachDriver
static void decomp_002B17F8(void) {
    Frame frame(0x30);
    int32_t v10 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v29;
    int32_t v21;
    int32_t v25;
    int32_t v7 = car_view::driver_parts(self);
    if (v7 != 0) v10 = call(f_002068C0, 0x2B1820, v7, b);
    int32_t v13 = i32(self + 0x510);
    if (v13 == 0) {
        v17 = i32(self + 0x514);
    } else {
        v10 = call(f_002068C0, 0x2B1834, v13, b);
        v17 = i32(self + 0x514);
    }
    if (v17 == 0) {
        v21 = i32(self + 0x518);
    } else {
        v10 = call(f_002068C0, 0x2B1848, v17, b);
        v21 = i32(self + 0x518);
    }
    if (v21 == 0) {
        v25 = i32(self + 0x51C);
    } else {
        v10 = call(f_002068C0, 0x2B185C, v21, b);
        v25 = i32(self + 0x51C);
    }
    if (v25 == 0) {
        v29 = i32(self + 0x520);
    } else {
        v10 = call(f_002068C0, 0x2B1870, v25, b);
        v29 = i32(self + 0x520);
    }
    if (v29 == 0) return ret(v10);
    return tail(frame, f_002068C0, v29, b);
}
DECOMP_PORT(002B17F8, kDiffNoResult)

// CarViewFreeParts
static void decomp_002B18A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v14;
    int32_t v18;
    int32_t v22;
    int32_t v26;
    int32_t v30;
    int32_t v6 = car_view::driver_parts(self);
    if (v6 == 0) {
        v10 = i32(self + 0x510);
    } else {
        call(f_00205EA0, 0x2B18C4, v6);
        v10 = i32(self + 0x510);
    }
    if (v10 == 0) {
        v14 = i32(self + 0x514);
    } else {
        call(f_00205EA0, 0x2B18D8, v10);
        v14 = i32(self + 0x514);
    }
    if (v14 == 0) {
        v18 = i32(self + 0x518);
    } else {
        call(f_00205EA0, 0x2B18EC, v14);
        v18 = i32(self + 0x518);
    }
    if (v18 == 0) {
        v22 = i32(self + 0x51C);
    } else {
        call(f_00205EA0, 0x2B1900, v18);
        v22 = i32(self + 0x51C);
    }
    if (v22 == 0) {
        v26 = i32(self + 0x520);
    } else {
        call(f_00205EA0, 0x2B1914, v22);
        v26 = i32(self + 0x520);
    }
    if (v26 == 0) {
        v30 = self + 0x50C;
    } else {
        call(f_00205EA0, 0x2B1928, v26);
        v30 = self + 0x50C;
    }
    return tail(frame, f_003A5FD0, v30, 0, 0x18);
}
DECOMP_PORT(002B18A0, 0)

// CarViewStep
static void decomp_002B1948(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    Num r132;
    Num r135;
    int32_t v8;
    Num r136;
    uint64_t v12;
    int32_t v141;
    Num r142;
    int32_t v144;
    Num r17;
    Num r150;
    Num r31;
    Num r33;
    Num r35;
    Num r38;
    Num r168;
    Num r169;
    Num r170;
    Num r44;
    Num r180;
    Num r181;
    int32_t v186;
    Num r187;
    Num r189;
    Num r65;
    Num r67;
    Num r68;
    Num r69;
    Num r70;
    Num r71;
    Num r72;
    Num r195;
    Num r75;
    Num r78;
    Num r79;
    Num r80;
    Num r81;
    Num r83;
    Num r84;
    Num r85;
    Num r86;
    Num r214;
    Num r215;
    Num r216;
    Num r224;
    Num r225;
    Num r98;
    Num r100;
    int32_t v229;
    Num r104;
    Num r123;
    Num r124;
    Num r125;
    v8 = car_view::use(self);
    if (car_view::is_held_still(self) == 0 && car_view::is_stopped(self) == 0) {
        v12 = 4;
        if (v8 == 2) goto L2B19BC;
        if (v8 != v12) {
            r17 = call_f(f_0029E6E0, 0x2B1990);
            v8 = car_view::use(self);
            car_view::turn(self) = car_view::turn_speed(self) * (r17 - car_view::turn_began(self));
        }
    }
    v12 = 4;
    if (v8 != 2 && v8 != 4) return ret(v12);
L2B19BC:
    if (car_view::move_share(self) < 1.0f) {
        r31 = call_f(f_002718F8, 0x2B19E4);
        r33 = car_view::move_share(self) + r31;
        car_view::move_share(self) = r33;
        if (1.0f < r33) car_view::move_share(self) = 1.0f;
        r35 = car_view::move_share(self);
        r38 = -1.0f;
        if (!(r35 < -1.0f)) {
            r38 = 1.0f;
            if (!(1.0f < r35)) {
                r44 = r35 * r35;
                if (!(0.0f < r35)) {
                    r38 = r44 * (r35 * -2.0f) - r35 * (r35 * 3.0f);
                } else {
                    r38 = r44 * (r35 * -2.0f) + r35 * (r35 * 3.0f);
                }
            }
        }
        call(f_00133568, 0x2B1AA8, frame.sp, self + 0x140, self + 0x150, r38);
        r65 = f32(frame.sp + 4);
        r67 = f32(frame.sp + 8);
        r68 = f32(frame.sp);
        r69 = r65 + r65;
        r70 = r67 + r67;
        r71 = f32(frame.sp + 0xC);
        r72 = r68 + r68;
        r75 = r65 * r69;
        r78 = r67 * r70;
        r79 = r68 * r72;
        r80 = r68 * r70;
        r81 = r71 * r70;
        r83 = r71 * r72;
        r84 = r65 * r70;
        r85 = r71 * r69;
        r86 = r68 * r69;
        f32(self + 0xB0) = 1.0f - (r75 + r78);
        f32(self + 0xB8) = r80 - r85;
        f32(self + 0xB4) = r86 + r81;
        f32(self + 0xC4) = r84 + r83;
        f32(self + 0xC0) = 1.0f - (r79 + r78);
        f32(self + 0xD0) = 1.0f - (r79 + r75);
        f32(self + 0xBC) = r86 - r81;
        f32(self + 0xC8) = r80 + r85;
        f32(self + 0xCC) = r84 - r83;
        r98 = car_view::move_share(self);
        r100 = -1.0f;
        if (!(r98 < -1.0f)) {
            r100 = 1.0f;
            if (!(1.0f < r98)) {
                r104 = r98 * r98;
                if (!(0.0f < r98)) {
                    r100 = r104 * (r98 * -2.0f) - r98 * (r98 * 3.0f);
                } else {
                    r100 = r104 * (r98 * -2.0f) + r98 * (r98 * 3.0f);
                }
            }
        }
        r123 = f32(self + 0x10C);
        r124 = f32(self + 0x108);
        r125 = f32(self + 0x104);
        r132 = -1.0f;
        r135 = (f32(self + 0x138) - r124) * r100;
        r136 = (f32(self + 0x134) - r125) * r100;
        f32(frame.sp + 0x18) = r123 + (f32(self + 0x13C) - r123) * r100;
        f32(frame.sp + 0x14) = r124 + r135;
        f32(frame.sp + 0x10) = r125 + r136;
        v141 = i32(frame.sp + 0x18);
        u64(self + 0xD4) = u64(frame.sp + 0x10);
        i32(self + 0xDC) = v141;
        r142 = car_view::move_share(self);
        v144 = self + 0x164;
        if (!(r142 < -1.0f)) {
            r132 = 1.0f;
            if (!(1.0f < r142)) {
                r150 = r142 * r142;
                if (!(0.0f < r142)) {
                    r132 = r150 * (r142 * -2.0f) - r142 * (r142 * 3.0f);
                    v144 = self + 0x164;
                } else {
                    r132 = r150 * (r142 * -2.0f) + r142 * (r142 * 3.0f);
                }
            }
        }
        r168 = f32(v144 + 8);
        r169 = f32(v144 + 4);
        r170 = f32(self + 0x164);
        r180 = (f32(self + 0x174) - r169) * r132;
        r181 = (f32(self + 0x170) - r170) * r132;
        f32(frame.sp + 0x18) = r168 + (f32(self + 0x178) - r168) * r132;
        f32(frame.sp + 0x14) = r169 + r180;
        f32(frame.sp + 0x10) = r170 + r181;
        v186 = i32(frame.sp + 0x18);
        u64(self + 0x17C) = u64(frame.sp + 0x10);
        i32(self + 0x184) = v186;
        r187 = car_view::move_share(self);
        r189 = -1.0f;
        if (!(r187 < -1.0f)) {
            r189 = 1.0f;
            if (!(1.0f < r187)) {
                r195 = r187 * r187;
                if (!(0.0f < r187)) {
                    r189 = r195 * (r187 * -2.0f) - r187 * (r187 * 3.0f);
                } else {
                    r189 = r195 * (r187 * -2.0f) + r187 * (r187 * 3.0f);
                }
            }
        }
        r214 = f32(self + 0x190);
        r215 = f32(self + 0x18C);
        r216 = f32(self + 0x188);
        r224 = (f32(self + 0x198) - r215) * r189;
        r225 = (f32(self + 0x194) - r216) * r189;
        f32(frame.sp + 0x18) = r214 + (f32(self + 0x19C) - r214) * r189;
        f32(frame.sp + 0x14) = r215 + r224;
        f32(frame.sp + 0x10) = r216 + r225;
        v12 = u64(frame.sp + 0x10);
        v229 = i32(frame.sp + 0x18);
        u64(self + 0x1A0) = v12;
        i32(self + 0x1A8) = v229;
    }
    return ret(v12);
}
DECOMP_PORT(002B1948, kDiffNoResult)

// CarViewInit
static void decomp_002B1E78(void) {
    Frame frame(0x180);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v1037;
    int32_t v1050;
    int32_t v30;
    int32_t v1072;
    Num r59;
    Num r63;
    Num r1095;
    Num r84;
    Num r87;
    Num r95;
    int32_t v1122;
    Num r100;
    Num r105;
    Num r108;
    Num r109;
    Num r110;
    Num r111;
    Num r112;
    Num r113;
    Num r114;
    Num r115;
    Num r116;
    Num r120;
    Num r124;
    Num r128;
    Num r129;
    Num r130;
    Num r131;
    Num r135;
    Num r139;
    Num r154;
    Num r159;
    Num r164;
    Num r165;
    Num r166;
    Num r167;
    Num r168;
    Num r169;
    Num r170;
    Num r171;
    Num r172;
    Num r173;
    Num r176;
    Num r177;
    Num r183;
    Num r184;
    Num r185;
    Num r186;
    Num r189;
    Num r192;
    Num r193;
    Num r196;
    Num r197;
    Num r198;
    Num r201;
    Num r204;
    Num r207;
    Num r208;
    Num r209;
    Num r210;
    Num r211;
    Num r218;
    Num r222;
    Num r223;
    Num r224;
    Num r228;
    Num r232;
    Num r247;
    Num r252;
    Num r257;
    Num r262;
    Num r265;
    Num r266;
    Num r267;
    Num r268;
    Num r269;
    Num r270;
    Num r271;
    Num r272;
    Num r273;
    Num r277;
    Num r281;
    Num r285;
    Num r286;
    Num r287;
    Num r288;
    Num r289;
    Num r290;
    Num r311;
    Num r316;
    Num r318;
    Num r319;
    Num r320;
    Num r321;
    Num r322;
    Num r323;
    Num r324;
    Num r325;
    Num r326;
    Num r327;
    Num r330;
    Num r331;
    Num r337;
    Num r338;
    Num r339;
    Num r340;
    Num r341;
    Num r342;
    Num r343;
    Num r346;
    Num r349;
    Num r352;
    Num r355;
    Num r358;
    Num r361;
    Num r362;
    Num r363;
    Num r364;
    Num r365;
    Num r366;
    Num r370;
    Num r374;
    Num r384;
    Num r388;
    Num r389;
    Num r427;
    Num r428;
    Num r432;
    Num r437;
    Num r442;
    Num r447;
    Num r450;
    Num r451;
    Num r452;
    Num r453;
    Num r454;
    Num r455;
    Num r456;
    Num r457;
    Num r458;
    Num r462;
    Num r466;
    Num r470;
    Num r471;
    Num r472;
    Num r473;
    Num r477;
    Num r481;
    Num r496;
    Num r501;
    Num r504;
    Num r505;
    Num r506;
    Num r507;
    Num r508;
    Num r509;
    Num r510;
    Num r511;
    Num r512;
    Num r513;
    Num r516;
    Num r517;
    Num r523;
    Num r524;
    Num r525;
    Num r526;
    Num r529;
    Num r532;
    Num r533;
    Num r536;
    Num r537;
    Num r538;
    Num r541;
    Num r544;
    Num r547;
    Num r548;
    Num r549;
    Num r550;
    Num r551;
    Num r558;
    Num r562;
    Num r563;
    Num r564;
    Num r568;
    Num r572;
    Num r585;
    Num r588;
    Num r593;
    Num r598;
    Num r603;
    Num r606;
    Num r607;
    Num r608;
    Num r609;
    Num r610;
    Num r611;
    Num r612;
    Num r613;
    Num r614;
    Num r618;
    Num r622;
    Num r626;
    Num r627;
    Num r628;
    Num r629;
    Num r630;
    Num r631;
    Num r652;
    Num r657;
    Num r659;
    Num r660;
    Num r661;
    Num r662;
    Num r663;
    Num r664;
    Num r665;
    Num r666;
    Num r667;
    Num r668;
    Num r671;
    Num r672;
    Num r678;
    Num r679;
    Num r680;
    Num r681;
    Num r682;
    Num r683;
    Num r684;
    Num r687;
    Num r690;
    Num r693;
    Num r696;
    Num r699;
    Num r702;
    Num r703;
    Num r704;
    Num r705;
    Num r706;
    Num r707;
    Num r711;
    Num r715;
    Num r725;
    Num r729;
    Num r730;
    Num r772;
    Num r775;
    Num r778;
    Num r781;
    Num r784;
    Num r835;
    Num r836;
    Num r837;
    Num r839;
    Num r847;
    Num r849;
    int32_t v863;
    int32_t v864;
    int32_t v875;
    int32_t v888;
    int32_t v898;
    int32_t v904;
    int32_t v906;
    int32_t v909;
    Num r917;
    Num r919;
    Num r933;
    Num r934;
    Num r935;
    Num r938;
    Num r946;
    Num r948;
    int32_t v962;
    int32_t v963;
    int32_t v974;
    int32_t v987;
    int32_t v997;
    int32_t v1003;
    int32_t v1005;
    int32_t v1008;
    Num r1016;
    Num r1018;
    car_view::car_count(self) = c;
    i8(self + 0x48) = 0;
    v30 = i32(b);
    car_view::is_painted(self) = (uint32_t)(e - 3) < (uint32_t)2;
    car_view::cars(self) = d;
    f32(self + 0x30) = 10000.0f;
    i32(self + 0x2C) = v30;
    car_view::size(self) = 1.0f;
    car_view::turn_speed(self) = 0.18f;
    car_view::turn(self) = 3.1415927f;
    i32(self + 0x1B0) = -1;
    f32(self + 0x8C) = 0.12f;
    f32(self + 0x94) = 0.0f;
    car_view::choice(self) = b;
    car_view::use(self) = e;
    i32(self + 0x34) = 0;
    car_view::model(self) = -1;
    i32(self + 0x68) = 0;
    car_view::rear_wheel_height(self) = 0.0f;
    car_view::rear_track(self) = 0.0f;
    car_view::front_track(self) = 0.0f;
    car_view::wheelbase(self) = 0.0f;
    f32(self + 0x90) = 0.0f;
    f32(self + 0x9C) = 0.0f;
    f32(self + 0x98) = 0.0f;
    car_view::is_held_still(self) = 0;
    if ((uint32_t)(e - 6) >= (uint32_t)4) {
        car_view::is_stopped(self) = 0;
    } else {
        car_view::is_stopped(self) = 1;
    }
    car_view::light_x(self) = -0.38f;
    car_view::light_y(self) = -0.39f;
    car_view::light_z(self) = 0.83f;
    r59 = car_view::light_x(self);
    r63 = rsqrt(1.0f, r59 * r59 + -0.39f * -0.39f + 0.83f * 0.83f);
    car_view::light_x(self) = r59 * r63;
    car_view::light_y(self) = car_view::light_y(self) * r63;
    car_view::light_z(self) = car_view::light_z(self) * r63;
    f32(self + 0xB0) = 1.0f;
    i32(self + 0xB4) = 0;
    i32(self + 0xB8) = 0;
    i32(self + 0xBC) = 0;
    f32(self + 0xC0) = 1.0f;
    i32(self + 0xC4) = 0;
    i32(self + 0xC8) = 0;
    i32(self + 0xCC) = 0;
    f32(self + 0xD0) = 1.0f;
    car_view::x(self) = 0.0f;
    car_view::z(self) = 0.0f;
    car_view::y(self) = 0.0f;
    if (e != 2) {
        if (e != 4) {
            if (e != 3) {
                if (e != 6) {
                    if (e != 7) {
                        if (e != 8) {
                            if (e == 0) {
                                f32(self + 0x8C) = -0.12f;
                                car_view::turn(self) = 29.111403f;
                                f32(self + 0x90) = -0.045f;
                                i32(self + 0x34) = 0;
                                goto L2B2FA0;
                            }
                            if (e == 1) {
                                i32(self + 0x34) = 0;
                                goto L2B2FA0;
                            }
                            if (e != 9) goto L2B2FA0;
                            r772 = -2.75f;
                            r775 = 2.8f;
                            r778 = 0.02f;
                            r781 = -2.13f;
                            r784 = -0.08f;
                            car_view::z(self) = -357.75f;
                        } else {
                            r772 = -0.81f;
                            r775 = -0.34f;
                            r778 = 0.08f;
                            r781 = 3.606f;
                            r784 = 0.055f;
                            car_view::z(self) = -360.0f;
                        }
                    } else {
                        r772 = -2.16f;
                        r775 = 2.86f;
                        r778 = 0.12f;
                        r781 = 4.005788f;
                        r784 = 0.075f;
                        car_view::z(self) = -357.55f;
                    }
                    car_view::y(self) = r772;
                    car_view::x(self) = r775;
                    f32(self + 0x8C) = r778;
                    car_view::turn(self) = r781;
                    f32(self + 0x90) = r784;
                } else {
                    f32(self + 0x8C) = -0.06f;
                    car_view::turn(self) = 3.5416f;
                    car_view::x(self) = -4.05f;
                    car_view::y(self) = -2.9f;
                    car_view::z(self) = -353.15f;
                    i32(self + 0x90) = 0;
                }
            } else {
                f32(self + 0x8C) = -0.5418f;
                car_view::turn(self) = 26.58258f;
            }
        } else {
            i32(self + 0x8C) = 0;
            r427 = car_view::turn(self);
            r428 = f32(self + 0x8C);
            car_view::z(self) = -360.0f;
            car_view::y(self) = -1.15f;
            car_view::x(self) = -0.8f;
            f32(frame.sp + 4) = r427;
            i32(frame.sp) = 0;
            i32(frame.sp + 8) = 0;
            r432 = call_f(f_0039BB28, 0x2B277C, r427);
            r437 = call_f(f_0039BD68, 0x2B2788, r427);
            f32(frame.sp + 0x10) = r432;
            f32(frame.sp + 0x14) = r428;
            f32(frame.sp + 0x1C) = r428;
            f32(frame.sp + 0x18) = -r437;
            f32(frame.sp + 0x20) = 1.0f;
            f32(frame.sp + 0x30) = r432;
            f32(frame.sp + 0x28) = r437;
            f32(frame.sp + 0x24) = r428;
            f32(frame.sp + 0x2C) = r428;
            r442 = call_f(f_0039BB28, 0x2B27B8, r428);
            r447 = call_f(f_0039BD68, 0x2B27C4, r428);
            f32(frame.sp + 0x60) = r442;
            f32(frame.sp + 0x50) = r442;
            f32(frame.sp + 0x40) = 1.0f;
            f32(frame.sp + 0x44) = r428;
            f32(frame.sp + 0x48) = r428;
            f32(frame.sp + 0x5C) = -r447;
            f32(frame.sp + 0x4C) = r428;
            f32(frame.sp + 0x54) = r447;
            f32(frame.sp + 0x58) = r428;
            r450 = f32(frame.sp + 0x10);
            r451 = f32(frame.sp + 0x48);
            r452 = f32(frame.sp + 0x50);
            r453 = f32(frame.sp + 0x54);
            r454 = f32(frame.sp + 0x44);
            r455 = f32(frame.sp + 0x4C);
            r456 = f32(frame.sp + 0x1C);
            r457 = f32(frame.sp + 0x28);
            r458 = f32(frame.sp + 0x58);
            r462 = f32(frame.sp + 0x5C);
            r466 = f32(frame.sp + 0x60);
            r470 = f32(frame.sp + 0x20);
            r471 = f32(frame.sp + 0x2C);
            r472 = f32(frame.sp + 0x14);
            r473 = f32(frame.sp + 0x18);
            r477 = f32(frame.sp + 0x24);
            r481 = f32(frame.sp + 0x30);
            f32(frame.sp + 0x10) = r450 * 1.0f + r456 * r454 + r457 * r451;
            f32(frame.sp + 0x1C) = r450 * r455 + r456 * r452 + r457 * r453;
            f32(frame.sp + 0x28) = r450 * r458 + r456 * r462 + r457 * r466;
            f32(frame.sp + 0x14) = r472 * 1.0f + r470 * r454 + r471 * r451;
            f32(frame.sp + 0x20) = r472 * r455 + r470 * r452 + r471 * r453;
            f32(frame.sp + 0x2C) = r472 * r458 + r470 * r462 + r471 * r466;
            f32(frame.sp + 0x18) = r473 * 1.0f + r477 * r454 + r481 * r451;
            f32(frame.sp + 0x24) = r473 * r455 + r477 * r452 + r481 * r453;
            f32(frame.sp + 0x30) = r473 * r458 + r477 * r462 + r481 * r466;
            r496 = call_f(f_0039BB28, 0x2B28C8, r428);
            r501 = call_f(f_0039BD68, 0x2B28D4, r428);
            f32(frame.sp + 0x40) = r496;
            f32(frame.sp + 0x50) = r496;
            f32(frame.sp + 0x44) = r501;
            f32(frame.sp + 0x48) = r428;
            f32(frame.sp + 0x4C) = -r501;
            f32(frame.sp + 0x54) = r428;
            f32(frame.sp + 0x58) = r428;
            f32(frame.sp + 0x5C) = r428;
            f32(frame.sp + 0x60) = 1.0f;
            r504 = f32(frame.sp + 0x44);
            r505 = f32(frame.sp + 0x10);
            r506 = f32(frame.sp + 0x48);
            r507 = f32(frame.sp + 0x50);
            r508 = f32(frame.sp + 0x54);
            r509 = f32(frame.sp + 0x40);
            r510 = f32(frame.sp + 0x4C);
            r511 = f32(frame.sp + 0x1C);
            r512 = f32(frame.sp + 0x28);
            r513 = f32(frame.sp + 0x58);
            r516 = r505 * r510 + r511 * r507 + r512 * r508;
            r517 = f32(frame.sp + 0x5C);
            r523 = r505 * r513 + r511 * r517 + r512 * 1.0f;
            r524 = f32(frame.sp + 0x20);
            r525 = f32(frame.sp + 0x2C);
            r526 = f32(frame.sp + 0x14);
            r529 = r526 * r513 + r524 * r517 + r525 * 1.0f;
            r532 = r526 * r509 + r524 * r504 + r525 * r506;
            r533 = f32(frame.sp + 0x18);
            r536 = r526 * r510 + r524 * r507 + r525 * r508;
            r537 = f32(frame.sp + 0x24);
            r538 = f32(frame.sp + 0x30);
            r541 = r533 * r509 + r537 * r504 + r538 * r506;
            f32(frame.sp + 0x10) = r505 * r509 + r511 * r504 + r512 * r506;
            r544 = r533 * r510 + r537 * r507 + r538 * r508;
            f32(frame.sp + 0x28) = r523;
            f32(frame.sp + 0x1C) = r516;
            r547 = r533 * r513 + r537 * r517 + r538 * 1.0f;
            f32(frame.sp + 0x14) = r532;
            f32(frame.sp + 0x20) = r536;
            f32(frame.sp + 0x2C) = r529;
            f32(frame.sp + 0x18) = r541;
            f32(frame.sp + 0x24) = r544;
            f32(frame.sp + 0x30) = r547;
            r548 = f32(self + 0xB0);
            r549 = f32(frame.sp + 0x10);
            r550 = f32(self + 0xBC);
            r551 = f32(self + 0xC8);
            r558 = f32(self + 0xB4);
            r562 = f32(self + 0xC0);
            r563 = f32(self + 0xCC);
            r564 = f32(self + 0xB8);
            r568 = f32(self + 0xC4);
            r572 = f32(self + 0xD0);
            f32(self + 0xB0) = r548 * r549 + r550 * r532 + r551 * r541;
            f32(self + 0xBC) = r548 * r516 + r550 * r536 + r551 * r544;
            f32(self + 0xC8) = r548 * r523 + r550 * r529 + r551 * r547;
            f32(self + 0xB4) = r558 * r549 + r562 * r532 + r563 * r541;
            f32(self + 0xC0) = r558 * r516 + r562 * r536 + r563 * r544;
            f32(self + 0xCC) = r558 * r523 + r562 * r529 + r563 * r547;
            f32(self + 0xB8) = r564 * r549 + r568 * r532 + r572 * r541;
            f32(self + 0xC4) = r564 * r516 + r568 * r536 + r572 * r544;
            f32(self + 0xD0) = r564 * r523 + r568 * r529 + r572 * r547;
            f32(frame.sp + 4) = r428;
            r585 = f32(self + 0x8C);
            f32(frame.sp + 8) = r428;
            f32(frame.sp) = r585;
            r588 = call_f(f_0039BB28, 0x2B2AA0, r428);
            r593 = call_f(f_0039BD68, 0x2B2AAC, r428);
            f32(frame.sp + 0x10) = r588;
            f32(frame.sp + 0x14) = r428;
            f32(frame.sp + 0x1C) = r428;
            f32(frame.sp + 0x18) = -r593;
            f32(frame.sp + 0x20) = 1.0f;
            f32(frame.sp + 0x30) = r588;
            f32(frame.sp + 0x28) = r593;
            f32(frame.sp + 0x24) = r428;
            f32(frame.sp + 0x2C) = r428;
            r598 = call_f(f_0039BB28, 0x2B2ADC, r585);
            r603 = call_f(f_0039BD68, 0x2B2AE8, r585);
            f32(frame.sp + 0x60) = r598;
            f32(frame.sp + 0x40) = 1.0f;
            f32(frame.sp + 0x44) = r428;
            f32(frame.sp + 0x48) = r428;
            f32(frame.sp + 0x5C) = -r603;
            f32(frame.sp + 0x4C) = r428;
            f32(frame.sp + 0x50) = r598;
            f32(frame.sp + 0x54) = r603;
            f32(frame.sp + 0x58) = r428;
            r606 = f32(frame.sp + 0x10);
            r607 = f32(frame.sp + 0x58);
            r608 = f32(frame.sp + 0x50);
            r609 = f32(frame.sp + 0x5C);
            r610 = f32(frame.sp + 0x4C);
            r611 = f32(frame.sp + 0x44);
            r612 = f32(frame.sp + 0x14);
            r613 = f32(frame.sp + 0x18);
            r614 = f32(frame.sp + 0x54);
            r618 = f32(frame.sp + 0x60);
            r622 = f32(frame.sp + 0x48);
            r626 = f32(frame.sp + 0x20);
            r627 = f32(frame.sp + 0x28);
            r628 = f32(frame.sp + 0x2C);
            r629 = f32(frame.sp + 0x1C);
            r630 = f32(frame.sp + 0x24);
            r631 = f32(frame.sp + 0x30);
            f32(frame.sp + 0x10) = 1.0f * r606 + r610 * r612 + r607 * r613;
            f32(frame.sp + 0x1C) = 1.0f * r629 + r610 * r626 + r607 * r630;
            f32(frame.sp + 0x28) = 1.0f * r627 + r610 * r628 + r607 * r631;
            f32(frame.sp + 0x14) = r611 * r606 + r608 * r612 + r609 * r613;
            f32(frame.sp + 0x20) = r611 * r629 + r608 * r626 + r609 * r630;
            f32(frame.sp + 0x2C) = r611 * r627 + r608 * r628 + r609 * r631;
            f32(frame.sp + 0x18) = r622 * r606 + r614 * r612 + r618 * r613;
            f32(frame.sp + 0x24) = r622 * r629 + r614 * r626 + r618 * r630;
            f32(frame.sp + 0x30) = r622 * r627 + r614 * r628 + r618 * r631;
            r652 = call_f(f_0039BB28, 0x2B2BEC, r428);
            r657 = call_f(f_0039BD68, 0x2B2BF8, r428);
            f32(frame.sp + 0x40) = r652;
            f32(frame.sp + 0x50) = r652;
            f32(frame.sp + 0x5C) = r428;
            f32(frame.sp + 0x44) = r657;
            f32(frame.sp + 0x4C) = -r657;
            f32(frame.sp + 0x48) = r428;
            f32(frame.sp + 0x54) = r428;
            f32(frame.sp + 0x58) = r428;
            f32(frame.sp + 0x60) = 1.0f;
            r659 = f32(frame.sp + 0x4C);
            r660 = f32(frame.sp + 0x58);
            r661 = f32(frame.sp + 0x50);
            r662 = f32(frame.sp + 0x5C);
            r663 = f32(frame.sp + 0x10);
            r664 = f32(frame.sp + 0x44);
            r665 = f32(frame.sp + 0x40);
            r666 = f32(frame.sp + 0x14);
            r667 = f32(frame.sp + 0x18);
            r668 = f32(frame.sp + 0x54);
            r671 = r664 * r663 + r661 * r666 + r662 * r667;
            r672 = f32(frame.sp + 0x48);
            r678 = r672 * r663 + r668 * r666 + 1.0f * r667;
            r679 = f32(frame.sp + 0x20);
            r680 = f32(frame.sp + 0x28);
            r681 = f32(frame.sp + 0x2C);
            r682 = f32(frame.sp + 0x1C);
            r683 = f32(frame.sp + 0x24);
            r684 = f32(frame.sp + 0x30);
            r687 = r665 * r682 + r659 * r679 + r660 * r683;
            r690 = r664 * r680 + r661 * r681 + r662 * r684;
            r693 = r665 * r680 + r659 * r681 + r660 * r684;
            r696 = r664 * r682 + r661 * r679 + r662 * r683;
            f32(frame.sp + 0x10) = r665 * r663 + r659 * r666 + r660 * r667;
            r699 = r672 * r682 + r668 * r679 + 1.0f * r683;
            f32(frame.sp + 0x14) = r671;
            f32(frame.sp + 0x18) = r678;
            r702 = r672 * r680 + r668 * r681 + 1.0f * r684;
            f32(frame.sp + 0x1C) = r687;
            f32(frame.sp + 0x28) = r693;
            f32(frame.sp + 0x20) = r696;
            f32(frame.sp + 0x2C) = r690;
            f32(frame.sp + 0x24) = r699;
            f32(frame.sp + 0x30) = r702;
            r703 = f32(self + 0xB0);
            r704 = f32(frame.sp + 0x10);
            r705 = f32(self + 0xB4);
            r706 = f32(self + 0xB8);
            r707 = f32(self + 0xBC);
            r711 = f32(self + 0xC0);
            r715 = f32(self + 0xC4);
            r725 = f32(self + 0xC8);
            r729 = f32(self + 0xCC);
            r730 = f32(self + 0xD0);
            f32(self + 0xB0) = r704 * r703 + r687 * r705 + r693 * r706;
            f32(self + 0xD0) = r678 * r725 + r699 * r729 + r702 * r730;
            f32(self + 0xBC) = r704 * r707 + r687 * r711 + r693 * r715;
            f32(self + 0xC8) = r704 * r725 + r687 * r729 + r693 * r730;
            f32(self + 0xB4) = r671 * r703 + r696 * r705 + r690 * r706;
            f32(self + 0xC0) = r671 * r707 + r696 * r711 + r690 * r715;
            f32(self + 0xCC) = r671 * r725 + r696 * r729 + r690 * r730;
            f32(self + 0xB8) = r678 * r703 + r699 * r705 + r702 * r706;
            f32(self + 0xC4) = r678 * r707 + r699 * r711 + r702 * r715;
        }
    } else {
        i32(frame.sp) = 0;
        car_view::z(self) = -358.3f;
        car_view::y(self) = -0.65f;
        car_view::x(self) = 1.2f;
        f32(frame.sp + 4) = 4.766f;
        r84 = f32(frame.sp);
        i32(frame.sp + 8) = 0;
        r87 = call_f(f_0039BB28, 0x2B2090, Num(4.766f));
        r95 = call_f(f_0039BD68, 0x2B20A8, Num(4.766f));
        f32(frame.sp + 0x10) = r87;
        f32(frame.sp + 0x14) = r84;
        f32(frame.sp + 0x1C) = r84;
        f32(frame.sp + 0x18) = -r95;
        f32(frame.sp + 0x20) = 1.0f;
        f32(frame.sp + 0x28) = r95;
        f32(frame.sp + 0x30) = r87;
        f32(frame.sp + 0x24) = r84;
        f32(frame.sp + 0x2C) = r84;
        r100 = call_f(f_0039BB28, 0x2B20D8, r84);
        r105 = call_f(f_0039BD68, 0x2B20E4, r84);
        f32(frame.sp + 0x60) = r100;
        f32(frame.sp + 0x50) = r100;
        f32(frame.sp + 0x40) = 1.0f;
        f32(frame.sp + 0x44) = r84;
        f32(frame.sp + 0x48) = r84;
        f32(frame.sp + 0x5C) = -r105;
        f32(frame.sp + 0x4C) = r84;
        f32(frame.sp + 0x54) = r105;
        f32(frame.sp + 0x58) = r84;
        r108 = f32(frame.sp + 0x10);
        r109 = f32(frame.sp + 0x48);
        r110 = f32(frame.sp + 0x50);
        r111 = f32(frame.sp + 0x54);
        r112 = f32(frame.sp + 0x44);
        r113 = f32(frame.sp + 0x4C);
        r114 = f32(frame.sp + 0x1C);
        r115 = f32(frame.sp + 0x28);
        r116 = f32(frame.sp + 0x58);
        r120 = f32(frame.sp + 0x5C);
        r124 = f32(frame.sp + 0x60);
        r128 = f32(frame.sp + 0x20);
        r129 = f32(frame.sp + 0x2C);
        r130 = f32(frame.sp + 0x14);
        r131 = f32(frame.sp + 0x18);
        r135 = f32(frame.sp + 0x24);
        r139 = f32(frame.sp + 0x30);
        f32(frame.sp + 0x10) = r108 * 1.0f + r114 * r112 + r115 * r109;
        f32(frame.sp + 0x1C) = r108 * r113 + r114 * r110 + r115 * r111;
        f32(frame.sp + 0x28) = r108 * r116 + r114 * r120 + r115 * r124;
        f32(frame.sp + 0x14) = r130 * 1.0f + r128 * r112 + r129 * r109;
        f32(frame.sp + 0x20) = r130 * r113 + r128 * r110 + r129 * r111;
        f32(frame.sp + 0x2C) = r130 * r116 + r128 * r120 + r129 * r124;
        f32(frame.sp + 0x18) = r131 * 1.0f + r135 * r112 + r139 * r109;
        f32(frame.sp + 0x24) = r131 * r113 + r135 * r110 + r139 * r111;
        f32(frame.sp + 0x30) = r131 * r116 + r135 * r120 + r139 * r124;
        r154 = call_f(f_0039BB28, 0x2B21E8, r84);
        r159 = call_f(f_0039BD68, 0x2B21F4, r84);
        f32(frame.sp + 0x40) = r154;
        f32(frame.sp + 0x50) = r154;
        f32(frame.sp + 0x44) = r159;
        f32(frame.sp + 0x48) = r84;
        f32(frame.sp + 0x4C) = -r159;
        f32(frame.sp + 0x54) = r84;
        f32(frame.sp + 0x58) = r84;
        f32(frame.sp + 0x5C) = r84;
        f32(frame.sp + 0x60) = 1.0f;
        r164 = f32(frame.sp + 0x44);
        r165 = f32(frame.sp + 0x10);
        r166 = f32(frame.sp + 0x48);
        r167 = f32(frame.sp + 0x50);
        r168 = f32(frame.sp + 0x54);
        r169 = f32(frame.sp + 0x40);
        r170 = f32(frame.sp + 0x4C);
        r171 = f32(frame.sp + 0x1C);
        r172 = f32(frame.sp + 0x28);
        r173 = f32(frame.sp + 0x5C);
        r176 = r165 * r170 + r171 * r167 + r172 * r168;
        r177 = f32(frame.sp + 0x58);
        r183 = r165 * r177 + r171 * r173 + r172 * 1.0f;
        r184 = f32(frame.sp + 0x20);
        r185 = f32(frame.sp + 0x2C);
        r186 = f32(frame.sp + 0x14);
        r189 = r186 * r169 + r184 * r164 + r185 * r166;
        r192 = r186 * r177 + r184 * r173 + r185 * 1.0f;
        r193 = f32(frame.sp + 0x18);
        r196 = r186 * r170 + r184 * r167 + r185 * r168;
        r197 = f32(frame.sp + 0x24);
        r198 = f32(frame.sp + 0x30);
        r201 = r193 * r169 + r197 * r164 + r198 * r166;
        f32(frame.sp + 0x10) = r165 * r169 + r171 * r164 + r172 * r166;
        r204 = r193 * r170 + r197 * r167 + r198 * r168;
        f32(frame.sp + 0x28) = r183;
        f32(frame.sp + 0x1C) = r176;
        r207 = r193 * r177 + r197 * r173 + r198 * 1.0f;
        f32(frame.sp + 0x14) = r189;
        f32(frame.sp + 0x20) = r196;
        f32(frame.sp + 0x2C) = r192;
        f32(frame.sp + 0x18) = r201;
        f32(frame.sp + 0x24) = r204;
        f32(frame.sp + 0x30) = r207;
        r208 = f32(self + 0xB0);
        r209 = f32(frame.sp + 0x10);
        r210 = f32(self + 0xBC);
        r211 = f32(self + 0xC8);
        r218 = f32(self + 0xB4);
        r222 = f32(self + 0xC0);
        r223 = f32(self + 0xCC);
        r224 = f32(self + 0xB8);
        r228 = f32(self + 0xC4);
        r232 = f32(self + 0xD0);
        f32(self + 0xB0) = r208 * r209 + r210 * r189 + r211 * r201;
        f32(self + 0xC8) = r208 * r183 + r210 * r192 + r211 * r207;
        f32(self + 0xBC) = r208 * r176 + r210 * r196 + r211 * r204;
        f32(self + 0xB4) = r218 * r209 + r222 * r189 + r223 * r201;
        f32(self + 0xC0) = r218 * r176 + r222 * r196 + r223 * r204;
        f32(self + 0xCC) = r218 * r183 + r222 * r192 + r223 * r207;
        f32(self + 0xB8) = r224 * r209 + r228 * r189 + r232 * r201;
        f32(self + 0xC4) = r224 * r176 + r228 * r196 + r232 * r204;
        f32(self + 0xD0) = r224 * r183 + r228 * r192 + r232 * r207;
        f32(frame.sp) = -0.14f;
        f32(frame.sp + 4) = r84;
        f32(frame.sp + 8) = r84;
        r247 = call_f(f_0039BB28, 0x2B23C4, r84);
        r252 = call_f(f_0039BD68, 0x2B23D0, r84);
        f32(frame.sp + 0x70) = r247;
        f32(frame.sp + 0x74) = r84;
        f32(frame.sp + 0x7C) = r84;
        f32(frame.sp + 0x78) = -r252;
        f32(frame.sp + 0x80) = 1.0f;
        f32(frame.sp + 0x90) = r247;
        f32(frame.sp + 0x88) = r252;
        f32(frame.sp + 0x84) = r84;
        f32(frame.sp + 0x8C) = r84;
        r257 = call_f(f_0039BB28, 0x2B2400, Num(-0.14f));
        r262 = call_f(f_0039BD68, 0x2B240C, Num(-0.14f));
        f32(frame.sp + 0xC0) = r257;
        f32(frame.sp + 0xB0) = r257;
        f32(frame.sp + 0xA0) = 1.0f;
        f32(frame.sp + 0xA4) = r84;
        f32(frame.sp + 0xA8) = r84;
        f32(frame.sp + 0xBC) = -r262;
        f32(frame.sp + 0xAC) = r84;
        f32(frame.sp + 0xB4) = r262;
        f32(frame.sp + 0xB8) = r84;
        r265 = f32(frame.sp + 0x70);
        r266 = f32(frame.sp + 0xB8);
        r267 = f32(frame.sp + 0xB0);
        r268 = f32(frame.sp + 0xBC);
        r269 = f32(frame.sp + 0xAC);
        r270 = f32(frame.sp + 0xA4);
        r271 = f32(frame.sp + 0x74);
        r272 = f32(frame.sp + 0x78);
        r273 = f32(frame.sp + 0xB4);
        r277 = f32(frame.sp + 0xC0);
        r281 = f32(frame.sp + 0xA8);
        r285 = f32(frame.sp + 0x80);
        r286 = f32(frame.sp + 0x88);
        r287 = f32(frame.sp + 0x8C);
        r288 = f32(frame.sp + 0x7C);
        r289 = f32(frame.sp + 0x84);
        r290 = f32(frame.sp + 0x90);
        f32(frame.sp + 0x70) = 1.0f * r265 + r269 * r271 + r266 * r272;
        f32(frame.sp + 0x7C) = 1.0f * r288 + r269 * r285 + r266 * r289;
        f32(frame.sp + 0x88) = 1.0f * r286 + r269 * r287 + r266 * r290;
        f32(frame.sp + 0x74) = r270 * r265 + r267 * r271 + r268 * r272;
        f32(frame.sp + 0x80) = r270 * r288 + r267 * r285 + r268 * r289;
        f32(frame.sp + 0x8C) = r270 * r286 + r267 * r287 + r268 * r290;
        f32(frame.sp + 0x78) = r281 * r265 + r273 * r271 + r277 * r272;
        f32(frame.sp + 0x84) = r281 * r288 + r273 * r285 + r277 * r289;
        f32(frame.sp + 0x90) = r281 * r286 + r273 * r287 + r277 * r290;
        r311 = call_f(f_0039BB28, 0x2B2510, r84);
        r316 = call_f(f_0039BD68, 0x2B251C, r84);
        f32(frame.sp + 0xA0) = r311;
        f32(frame.sp + 0xB0) = r311;
        f32(frame.sp + 0xBC) = r84;
        f32(frame.sp + 0xA4) = r316;
        f32(frame.sp + 0xAC) = -r316;
        f32(frame.sp + 0xA8) = r84;
        f32(frame.sp + 0xB4) = r84;
        f32(frame.sp + 0xB8) = r84;
        f32(frame.sp + 0xC0) = 1.0f;
        r318 = f32(frame.sp + 0xAC);
        r319 = f32(frame.sp + 0xB8);
        r320 = f32(frame.sp + 0xB0);
        r321 = f32(frame.sp + 0xBC);
        r322 = f32(frame.sp + 0x70);
        r323 = f32(frame.sp + 0xA4);
        r324 = f32(frame.sp + 0xA0);
        r325 = f32(frame.sp + 0x74);
        r326 = f32(frame.sp + 0x78);
        r327 = f32(frame.sp + 0xB4);
        r330 = r323 * r322 + r320 * r325 + r321 * r326;
        r331 = f32(frame.sp + 0xA8);
        r337 = r331 * r322 + r327 * r325 + 1.0f * r326;
        r338 = f32(frame.sp + 0x80);
        r339 = f32(frame.sp + 0x88);
        r340 = f32(frame.sp + 0x8C);
        r341 = f32(frame.sp + 0x7C);
        r342 = f32(frame.sp + 0x84);
        r343 = f32(frame.sp + 0x90);
        r346 = r324 * r341 + r318 * r338 + r319 * r342;
        r349 = r323 * r339 + r320 * r340 + r321 * r343;
        r352 = r324 * r339 + r318 * r340 + r319 * r343;
        r355 = r323 * r341 + r320 * r338 + r321 * r342;
        f32(frame.sp + 0x70) = r324 * r322 + r318 * r325 + r319 * r326;
        r358 = r331 * r341 + r327 * r338 + 1.0f * r342;
        f32(frame.sp + 0x74) = r330;
        f32(frame.sp + 0x78) = r337;
        r361 = r331 * r339 + r327 * r340 + 1.0f * r343;
        f32(frame.sp + 0x7C) = r346;
        f32(frame.sp + 0x88) = r352;
        f32(frame.sp + 0x80) = r355;
        f32(frame.sp + 0x8C) = r349;
        f32(frame.sp + 0x84) = r358;
        f32(frame.sp + 0x90) = r361;
        r362 = f32(frame.sp + 0x70);
        r363 = f32(self + 0xB0);
        r364 = f32(self + 0xB4);
        r365 = f32(self + 0xB8);
        r366 = f32(self + 0xC0);
        r370 = f32(self + 0xC4);
        r374 = f32(self + 0xBC);
        r384 = f32(self + 0xC8);
        r388 = f32(self + 0xCC);
        r389 = f32(self + 0xD0);
        f32(self + 0xB0) = r362 * r363 + r346 * r364 + r352 * r365;
        f32(self + 0xD0) = r337 * r384 + r358 * r388 + r361 * r389;
        f32(self + 0xBC) = r362 * r374 + r346 * r366 + r352 * r370;
        f32(self + 0xC8) = r362 * r384 + r346 * r388 + r352 * r389;
        f32(self + 0xB4) = r330 * r363 + r355 * r364 + r349 * r365;
        f32(self + 0xC0) = r330 * r374 + r355 * r366 + r349 * r370;
        f32(self + 0xCC) = r330 * r384 + r355 * r388 + r349 * r389;
        f32(self + 0xB8) = r337 * r363 + r358 * r364 + r361 * r365;
        f32(self + 0xC4) = r337 * r374 + r358 * r366 + r361 * r370;
        car_view::x(self) = car_view::x(self) - 1.45f;
        car_view::y(self) = car_view::y(self) + 0.35f;
        car_view::z(self) = car_view::z(self) - 2.949998f;
    }
L2B2FA0:
    u64(self + 0x110) = u64(self + 0xB0);
    u64(self + 0x118) = u64(self + 0xB8);
    u64(self + 0x120) = u64(self + 0xC0);
    u64(self + 0x128) = u64(self + 0xC8);
    u64(self + 0x130) = u64(self + 0xD0);
    u64(self + 0x138) = u64(self + 0xD8);
    u64(self + 0xE0) = u64(self + 0x110);
    u64(self + 0xE8) = u64(self + 0x118);
    u64(self + 0xF0) = u64(self + 0x120);
    u64(self + 0xF8) = u64(self + 0x128);
    u64(self + 0x100) = u64(self + 0x130);
    u64(self + 0x108) = u64(self + 0x138);
    r835 = f32(self + 0xE0);
    r836 = f32(self + 0xF0);
    r837 = f32(self + 0x100);
    r839 = r835 + r836 + r837;
    if (!(0.0f < r839)) {
        v863 = 0;
        if (r835 < r836) v863 = 1;
        v864 = v863 * 0x10;
        if (f32(v864 + self + 0xE0) < r837) {
            v863 = 2;
            v864 = 0x20;
        }
        v875 = v863 * 4;
        v888 = v863 * 0xC + self + 0xE0;
        v898 = modulo(v863 + 1, 3) * 4;
        v904 = modulo(modulo(v863 + 1, 3) + 1, 3) * 4;
        v906 = modulo(v863 + 1, 3) * 0xC + self + 0xE0;
        v909 = modulo(modulo(v863 + 1, 3) + 1, 3) * 0xC + self + 0xE0;
        r917 = sqrt(f32(v864 + self + 0xE0) - (f32(modulo(v863 + 1, 3) * 0x10 + self + 0xE0) + f32(modulo(modulo(v863 + 1, 3) + 1, 3) * 0x10 + self + 0xE0)) + 1.0f);
        r919 = 0.5f / r917;
        f32(v875 + self + 0x140) = r917 * 0.5f;
        f32(self + 0x14C) = (f32(v904 + v906) - f32(v898 + v909)) * r919;
        f32(v898 + self + 0x140) = (f32(v898 + v888) + f32(v875 + v906)) * r919;
        f32(v904 + self + 0x140) = (f32(v904 + v888) + f32(v875 + v909)) * r919;
    } else {
        r847 = sqrt(r839 + 1.0f);
        r849 = 0.5f / r847;
        f32(self + 0x14C) = r847 * 0.5f;
        f32(self + 0x140) = (f32(self + 0xF4) - f32(self + 0xFC)) * r849;
        f32(self + 0x144) = (f32(self + 0xF8) - f32(self + 0xE8)) * r849;
        f32(self + 0x148) = (f32(self + 0xE4) - f32(self + 0xEC)) * r849;
    }
    r933 = f32(self + 0x110);
    r934 = f32(self + 0x120);
    r935 = f32(self + 0x130);
    r938 = r933 + r934 + r935;
    if (!(0.0f < r938)) {
        v962 = 0;
        if (r933 < r934) v962 = 1;
        v963 = v962 * 0x10;
        if (f32(v963 + self + 0x110) < r935) {
            v962 = 2;
            v963 = 0x20;
        }
        v974 = v962 * 4;
        v987 = v962 * 0xC + self + 0x110;
        v997 = modulo(v962 + 1, 3) * 4;
        v1003 = modulo(modulo(v962 + 1, 3) + 1, 3) * 4;
        v1005 = modulo(v962 + 1, 3) * 0xC + self + 0x110;
        v1008 = modulo(modulo(v962 + 1, 3) + 1, 3) * 0xC + self + 0x110;
        r1016 = sqrt(f32(v963 + self + 0x110) - (f32(modulo(v962 + 1, 3) * 0x10 + self + 0x110) + f32(modulo(modulo(v962 + 1, 3) + 1, 3) * 0x10 + self + 0x110)) + 1.0f);
        r1018 = 0.5f / r1016;
        f32(v974 + self + 0x150) = r1016 * 0.5f;
        f32(self + 0x15C) = (f32(v1003 + v1005) - f32(v997 + v1008)) * r1018;
        f32(v997 + self + 0x150) = (f32(v997 + v987) + f32(v974 + v1005)) * r1018;
        f32(v1003 + self + 0x150) = (f32(v1003 + v987) + f32(v974 + v1008)) * r1018;
    } else {
        r946 = sqrt(r938 + 1.0f);
        r948 = 0.5f / r946;
        f32(self + 0x15C) = r946 * 0.5f;
        f32(self + 0x150) = (f32(self + 0x124) - f32(self + 0x12C)) * r948;
        f32(self + 0x154) = (f32(self + 0x128) - f32(self + 0x118)) * r948;
        f32(self + 0x158) = (f32(self + 0x114) - f32(self + 0x11C)) * r948;
    }
    if (e != 2 && e != 4) {
        car_view::move_share(self) = 1.0f;
    } else {
        car_view::move_share(self) = 0.0f;
    }
    v1037 = 0;
    car_view::is_on(self) = 1;
    if ((uint32_t)e < (uint32_t)2 || e == 6 || e == 7 || e == 8 || e == 9 || e == 4) v1037 = 1;
    i32(self + 0x508) = v1037;
    v1050 = i32(0x3D754C);
    i32(0x3D754C) = v1050 + 1;
    if (v1050 == 0) {
        call(f_00132890, 0x2B346C, 0x416558 /* "race.res" */);
        if (e != 2) call(f_0021F1E8, 0x2B3480);
        if (e != 5) call(f_002B36B0, 0x2B3498, self, 0x132890);
        if (i32(self + 0x508) != 0) {
            v1072 = call(f_001125C0, 0x2B34AC);
            call(f_00132890, 0x2B34B4, v1072);
        }
    }
    car_view::front_wheels(self) = 0;
    i32(self + 0x6C) = -1;
    car_view::rear_wheels(self) = 0;
    u64(self + 0x1A0) = u64(self + 0xBC);
    i32(self + 0x1A8) = i32(self + 0xC4);
    i32(self + 0x17C) = 0;
    car_view::target(self) = 0;
    f32(self + 0x180) = -0.09f;
    i32(self + 0x184) = 0;
    u64(self + 0x164) = u64(self + 0x17C);
    i32(self + 0x16C) = i32(self + 0x184);
    u64(self + 0x188) = u64(self + 0x1A0);
    i32(self + 0x190) = i32(self + 0x1A8);
    if (car_view::target(self) == 0) {
        u64(self + 0x194) = u64(self + 0x11C);
        i32(self + 0x19C) = i32(self + 0x124);
        r1095 = -0.1f;
        i32(self + 0x170) = 0;
    } else {
        u64(self + 0x194) = u64(self + 0x128);
        i32(self + 0x19C) = i32(self + 0x130);
        r1095 = -4.0f;
        i32(self + 0x170) = 0;
    }
    f32(self + 0x174) = r1095;
    i32(self + 0x178) = 0;
    if (e >= 3 && (e < 7 || e == 9)) {
        i32(self + 0x1B0) = call(f_00354E08, 0x2B35CC, 0x4168D8 /* "shopshad.tex" */, 0);
    } else {
        i32(self + 0x1B0) = -1;
    }
    call(f_003A5FD0, 0x2B35E8, self + 0x1BC, 0, 0x18);
    v1122 = call(f_003A5FD0, 0x2B35F8, self + 0x50C, 0, 0x18);
    car_view::turn_stopped(self) = 0.0f;
    car_view::turn_began(self) = 0.0f;
    return ret(v1122);
}
DECOMP_PORT(002B1E78, kDiffNoResult)

// CarViewerStaticInit2
static void decomp_002B3640(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2B3654, 0x4A8208);
    Num r10 = f32(0x3F0FF4);
    i32(0x4A8204) = (int32_t)0xFFFF0000u;
    i32(0x4A81E8) = 0x7F000000;
    f32(0x4A81E0) = r10;
    i32(0x4A81F4) = 0x7B;
    i32(0x4A81F0) = 0;
    i32(0x4A8200) = 0;
    f32(0x4A81E4) = r10;
    i32(0x4A81F8) = 0;
    i32(0x4A81FC) = 0;
    return ret_f(r10, 0x4B0000);
}
DECOMP_PORT(002B3640, kDiffFloatRet)

// CarViewNextCar
static void decomp_002B36B0(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v42;
    int32_t v2 = 0x410000;
    int32_t v8 = 0x416500;
    int32_t i = 0;
    if (car_view::car_count(self) > 0) {
        int32_t v18 = car_view::cars(self);
        for (;;) {
            int32_t v22 = call(f_0012A460, 0x2B3708, i32(i * 4 + v18));
            if (call(f_003A72D8, 0x2B3718, v22 + 8, v8) == 0) {
                v42 = car_view::car_count(self);
            } else {
                v8 = v22 + 8;
                call(f_003A7068, 0x2B3734, frame.sp, 0x416648 /* "%s.car" */, v8);
                call_at(b, 0x2B373C, frame.sp);
                v42 = car_view::car_count(self);
            }
            ++i;
            v2 = i < v42;
            if (v2 == 0) break;
            v18 = car_view::cars(self);
        }
    }
    return ret(v2);
}
DECOMP_PORT(002B36B0, kDiffNoResult)

// CarViewSpinGo
static void decomp_002B3778(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r9;
    int32_t v7;
    call(f_0029E6E0, 0x2B3790);
    v7 = result();
    r9 = result_f();
    Num r14 = car_view::turn_began(self) + (r9 - car_view::turn_stopped(self));
    car_view::turn_began(self) = r14;
    if (r14 < 0.0f) {
        v7 = call(f_00331E48, 0x2B37C0, 0x416770 /* "CarModelViewer: spinning stopped for negative time?  Was tim" */);
        car_view::turn_began(self) = 0.0f;
    }
    car_view::is_stopped(self) = 0;
    return ret(v7);
}
DECOMP_PORT(002B3778, 0)

// CarViewSpinStop
static void decomp_002B37E0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r8 = call_f(f_0029E6E0, 0x2B37F4);
    car_view::turn_stopped(self) = r8;
    car_view::is_stopped(self) = 1;
    return ret_f(r8, 1);
}
DECOMP_PORT(002B37E0, kDiffFloatRet)

// CarViewCameraFinish
static void decomp_002B3810(void) {
    const int32_t self = arg(0);
    Num r11;
    u64(self + 0x164) = u64(self + 0x17C);
    i32(self + 0x16C) = i32(self + 0x184);
    u64(self + 0x188) = u64(self + 0x1A0);
    i32(self + 0x190) = i32(self + 0x1A8);
    if (car_view::target(self) == 0) {
        u64(self + 0x194) = u64(self + 0x11C);
        i32(self + 0x19C) = i32(self + 0x124);
        r11 = -0.1f;
        i32(self + 0x170) = 0;
    } else {
        u64(self + 0x194) = u64(self + 0x128);
        i32(self + 0x19C) = i32(self + 0x130);
        r11 = -4.0f;
        i32(self + 0x170) = 0;
    }
    f32(self + 0x174) = r11;
    i32(self + 0x178) = 0;
    return ret_f(r11, self + 0x170);
}
DECOMP_PORT(002B3810, kDiffFloatRet)

// CarViewTurnOn
static void decomp_002B38A8(void) {
    const int32_t self = arg(0);
    car_view::is_on(self) = 1;
    return ret(1);
}
DECOMP_PORT(002B38A8, 0)

// CarViewTurnOff
static void decomp_002B38B8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    car_view::is_on(self) = 0;
    return;
}
DECOMP_PORT(002B38B8, 0)

// CarViewIsThere
static void decomp_002B38C0(void) {
    const int32_t self = arg(0);
    int32_t v9 = 0;
    if (abs(car_view::move_share(self) - 1.0f) <= 1.1920929e-07f) v9 = 1;
    return ret(v9);
}
DECOMP_PORT(002B38C0, 0)

// CarViewNothing
static void decomp_002B38F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B38F8, 0)

// CarViewClose
static void decomp_002B3900(void) {
    Frame frame(0x30);
    int32_t v13 = result();
    const int32_t self = arg(0);
    int32_t v8 = car_view::model(self);
    if (v8 != -1) {
        call(f_0034B968, 0x2B392C, v8);
        v13 = i8(self + 0x48);
        car_view::model(self) = -1;
        if (v13 != 0) {
            v13 = call(f_00132798, 0x2B3940, self + 0x48);
            i8(self + 0x48) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(002B3900, 0)

// ModelControlUpdate
static void decomp_002B3958(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v16;
    call(f_002B1948, 0x2B396C, self);
    int32_t v11 = i32(i32(self + 0x1C));
    if (i32(self + 0x2C) == v11) {
        v16 = i32(self + 0x34);
    } else {
        i32(self + 0x2C) = v11;
        call(f_0028D6E8, 0x2B398C, self);
        v16 = i32(self + 0x34);
    }
    if (v16 == 3 && f32(self + 0x38) == 0.0f) i32(self + 0x34) = 0;
    return ret(3);
}
DECOMP_PORT(002B3958, 0)

// CarViewCallUpdate
static void decomp_002B39C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(car_view::methods(self) + 0x1C), 0x2B39E0, self));
}
DECOMP_PORT(002B39C8, 0)

// CarViewSet34
static void decomp_002B39F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x34) = b;
    return;
}
DECOMP_PORT(002B39F0, kDiffNoResult)

// ModelControlClose
static void decomp_002B39F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v18;
    call(f_002B18A0, 0x2B3A10, self);
    int32_t v12 = call(f_002B3900, 0x2B3A1C, self);
    int32_t v15 = i32(self + 0x6C);
    if (v15 == -1) {
        v18 = i32(self + 0x74);
    } else {
        v12 = call(f_0034B968, 0x2B3A30, v15);
        v18 = i32(self + 0x74);
    }
    i32(self + 0x6C) = -1;
    if (v18 != 0) {
        v12 = call(f_0021F228, 0x2B3A44, v18);
        i32(self + 0x74) = 0;
    }
    int32_t v21 = i32(self + 0x70);
    if (v21 != 0) {
        v12 = call(f_0021F228, 0x2B3A5C, v21);
        i32(self + 0x70) = 0;
    }
    return ret(v12);
}
DECOMP_PORT(002B39F8, 0)

// ModelControlOpen
static void decomp_002B3A78(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    if (i32(self + 0x28) != 2) {
        i32(self + 0x70) = call(f_00221670, 0x2B3AA8, 0x416568 /* "mid" */);
        i32(self + 0x74) = call(f_00221670, 0x2B3AB4, 0x416568 /* "mid" */);
    }
    call(f_0028D640, 0x2B3ACC, self, 0, i32(self + 0x1C), 4);
    return ret(call_at(i32(page::kind(self) + 0x18), 0x2B3AE4, self, 0, i32(self + 0x1C)));
}
DECOMP_PORT(002B3A78, 0)

// ModelControlInit2
static void decomp_002B3AF8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    page::holder(self) = 0;
    page::kind(self) = 0x4168E8;
    i32(self + 0x1B4) = call(f_0013D4B0, 0x2B3B3C);
    i32(self + 0x1B8) = 2;
    i32(0x3D7550) = 2;
    call(f_002B1E78, 0x2B3B68, self, b, c, d, e);
    return ret(self);
}
DECOMP_PORT(002B3AF8, 0)

// CarViewSetTarget
static void decomp_002B3B90(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    car_view::target(self) = b;
    return;
}
DECOMP_PORT(002B3B90, 0)

// CarViewSetFullSize
static void decomp_002B3B98(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    car_view::size(self) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002B3B98, kDiffFloatRet)

// CarViewerUnusedZero7
static void decomp_002B3BA8(void) {
    return ret(0);
}
DECOMP_PORT(002B3BA8, 0)

// ModelControlDrawOnCanvas
static void decomp_002B3BB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3BB0, 0)

// CarViewerUnusedZero8
static void decomp_002B3BB8(void) {
    return ret(0);
}
DECOMP_PORT(002B3BB8, 0)

// CarViewerUnusedZero9
static void decomp_002B3BC0(void) {
    return ret(0);
}
DECOMP_PORT(002B3BC0, 0)

// CarViewerUnusedNothing33
static void decomp_002B3BC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3BC8, 0)

// CarViewerUnusedNothing34
static void decomp_002B3BD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3BD0, 0)

// CarViewerUnusedNothing35
static void decomp_002B3BD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3BD8, 0)

// CarViewerUnusedNothing36
static void decomp_002B3BE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3BE0, 0)

// CarViewerUnusedNothing37
static void decomp_002B3BE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3BE8, 0)

// CarViewerUnusedNothing38
static void decomp_002B3BF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3BF0, 0)

// CarViewerUnusedNothing39
static void decomp_002B3BF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3BF8, 0)

// CarViewerUnusedNothing40
static void decomp_002B3C00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3C00, 0)

// CarViewerUnusedNothing41
static void decomp_002B3C08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3C08, 0)

// CarViewerUnusedNothing42
static void decomp_002B3C10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3C10, 0)

// CarViewerUnusedNothing43
static void decomp_002B3C18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3C18, 0)

// PageDestroy8
static void decomp_002B3C20(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002B3C20, 0)

// CarViewerUnusedZero10
static void decomp_002B3C48(void) {
    return ret(0);
}
DECOMP_PORT(002B3C48, 0)

// CarViewerUnusedNothing44
static void decomp_002B3C50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3C50, 0)

// CarViewerUnusedNothing45
static void decomp_002B3C58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3C58, 0)

// CarViewerUnusedNothing46
static void decomp_002B3C60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3C60, 0)

// CarViewerUnusedRedraw3
static void decomp_002B3C68(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002B3C68, 0)

// CarViewerUnusedNothing47
static void decomp_002B3C70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3C70, 0)

// CarViewerUnusedNothing48
static void decomp_002B3C78(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B3C78, 0)
