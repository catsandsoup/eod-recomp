// The paint shop: brushes, colours, decals, spraying, and how a design is kept.
// Files: vibration.lyt, arenacb.gtx, spectmp~.tex, decalst~.tex, spraypic.tex, arrow7.img, arrow8.img, regions.val, paintkit.res, pkit_paint.lyt,
// pkit_brush.lyt, pkit_color_spec.lyt, foo_font.gtx.
// Names it looks up (settings, widgets, parts): units, #vib, int, Bug, ainting, Back, olor, ere, ize, spray, pray, Accept, foo, alt_decklid_cam,
// car_model, brush, color_test, spectrum, Apply.
// Memory it takes, bytes: "CarLocationControl" 492, "SprayControl" 272, "BaseColor" 4, "ColorChooser" 36, "PKDetailOverlay" 8, "template control"
// 792, "decal control" 900, "model_control" 1316, "spectrum_control" 80, "Painter" 492, "PaintkitSave" 266260.
// State: 0x3D8198, 0x3D81B4, 0x3D81C4, 0x3D819C, 0x41B8D0, 0x41B8D8, 0x41B8C8, 0x41B8E8, 0x41B8E0, 0x3D81BC.
// Called by: race_loop, net_car, lap_rules, town, roster, race_frame, race_session, menu_players, menu_movies.
// Native code around it: hle_dev_career.cpp, hle_paintkit.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/canvas.h"
#include "layout/paint.h"
#include "layout/page.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_00119488(void), f_0012A460(void), f_0012DC30(void), f_0012E870(void), f_00132798(void);
void f_00132890(void), f_00134D60(void), f_00134DD0(void), f_001376A8(void), f_00137750(void), f_0020A810(void), f_0020B078(void);
void f_00270C10(void), f_00271420(void), f_00271490(void), f_00271878(void), f_00271D50(void), f_00279648(void), f_0028D6E8(void);
void f_00294D40(void), f_00297298(void), f_002972C0(void), f_002979A8(void), f_00297A00(void), f_00297B40(void), f_00297BD0(void);
void f_00298900(void), f_00298B00(void), f_0029A698(void), f_0029B0E8(void), f_0029B2C8(void), f_0029B2D0(void), f_002A0AF0(void);
void f_002A0B00(void), f_002A0B38(void), f_002AB8D0(void), f_002AB9C8(void), f_002B0060(void), f_002B38C0(void), f_002B3AF8(void);
void f_002CE258(void), f_002CE538(void), f_002CE5B0(void), f_002CE638(void), f_002CE880(void), f_002CE898(void), f_002CE8B0(void);
void f_002CE8C8(void), f_002CE910(void), f_002CE928(void), f_002CE938(void), f_002CEF50(void), f_002CEFA0(void), f_002CEFF0(void);
void f_002CF040(void), f_002CF090(void), f_002CF0E0(void), f_002CF130(void), f_002CF138(void), f_002CF188(void), f_002CF818(void);
void f_002CFCF8(void), f_002CFED0(void), f_002D01B8(void), f_002D01D8(void), f_002D0448(void), f_002D05C0(void), f_002D05E8(void);
void f_002D0688(void), f_002D0740(void), f_002D0848(void), f_002D0BE0(void), f_002D0CB0(void), f_002D0DB0(void), f_002D0FA8(void);
void f_002D10B0(void), f_002D10E0(void), f_002D1168(void), f_002D11C8(void), f_002D13B8(void), f_002D1410(void), f_002D1420(void);
void f_002D1728(void), f_002D1740(void), f_002D17B8(void), f_002D1808(void), f_002D18C8(void), f_002D1918(void), f_002D1960(void);
void f_002D2570(void), f_002D2650(void), f_002D29A0(void), f_002D2B10(void), f_002D2E28(void), f_002D3048(void), f_002D31B8(void);
void f_002D31F0(void), f_002D3668(void), f_002D3A38(void), f_002D3B30(void), f_002D3B98(void), f_002D4170(void), f_002D4278(void);
void f_002D42B8(void), f_002D4698(void), f_002D47C8(void), f_002D5180(void), f_002D5390(void), f_002D61F0(void), f_002D6240(void);
void f_002D62A0(void), f_002D63D8(void), f_002D64A8(void), f_002D6538(void), f_002D6570(void), f_002D65D8(void), f_002D6608(void);
void f_002D6650(void), f_002D6730(void), f_002D6820(void), f_002D6890(void), f_002D68D8(void), f_002D6960(void), f_002D6A88(void);
void f_002D6AB0(void), f_002D6AF8(void), f_002D6C78(void), f_002D7008(void), f_002D70E8(void), f_002D7100(void), f_002D7208(void);
void f_002D7220(void), f_002D7240(void), f_002D7248(void), f_002D7298(void), f_002D7308(void), f_002D7360(void), f_002D74C0(void);
void f_002D7528(void), f_002D7768(void), f_002D7790(void), f_002D77B8(void), f_002D7AA8(void), f_002D7AD8(void), f_002D7B40(void);
void f_002D7B78(void), f_002D7BC8(void), f_002D7CC8(void), f_002D91E8(void), f_002D9350(void), f_002D9460(void), f_002D96D0(void);
void f_002D97B8(void), f_002D9BA0(void), f_002D9EB8(void), f_002DA160(void), f_002DA200(void), f_002DA338(void), f_002DA408(void);
void f_002DA430(void), f_002DA7C8(void), f_002DA7E0(void), f_002DA810(void), f_002DDFB8(void), f_002DE108(void), f_002DE250(void);
void f_002E0098(void), f_002E06A0(void), f_002E1BB0(void), f_002E1D18(void), f_002E2318(void), f_002E23A8(void), f_002E2EB8(void);
void f_002E2EC8(void), f_002E2ED8(void), f_002E2F58(void), f_002E2F68(void), f_002E2F98(void), f_002E4280(void), f_002E4440(void);
void f_002E44D8(void), f_002E52D0(void), f_002E52E0(void), f_00331DF0(void), f_00331E48(void), f_003353E8(void), f_00335988(void);
void f_00335CF8(void), f_00335D10(void), f_00337718(void), f_00338398(void), f_0033C2C8(void), f_0033EDA8(void), f_0033EE80(void);
void f_0033F258(void), f_0033F260(void), f_0033F330(void), f_0033FCF8(void), f_0033FED0(void), f_00340A30(void), f_00341258(void);
void f_00341458(void), f_00342778(void), f_00342830(void), f_00342A00(void), f_00342E70(void), f_003432C0(void), f_003436E0(void);
void f_003441B0(void), f_003465E8(void), f_00346DC0(void), f_00346F50(void), f_00347368(void), f_00347810(void), f_00347930(void);
void f_00348688(void), f_00348C40(void), f_00348CA8(void), f_00348CC8(void), f_00348D08(void), f_00349078(void), f_00349288(void);
void f_0034A0C8(void), f_0034DB70(void), f_0034F888(void), f_0034F928(void), f_00351320(void), f_003517F0(void), f_00351C10(void);
void f_00351DB0(void), f_00351F20(void), f_00354E28(void), f_00354E78(void), f_00354EE0(void), f_00355290(void), f_003A5FD0(void);
void f_003A7068(void), f_003A70E0(void), f_003A778C(void);
}

using namespace decomp_lang;

// VibrationMenuLoop
static void decomp_002CDD08(void) {
    Frame frame(0x170);
    i32(frame.sp + 0x110) = 0;
    call(f_00137750, 0x2CDD38, 5, 0x41B5D8 /* "units" */, frame.sp + 0x110);
    if (i32(frame.sp + 0x110) == 0) {
        i32(frame.sp + 0x114) = 0;
    } else {
        i32(frame.sp + 0x114) = 1;
    }
    u64(frame.sp) = u64(0x41B658);
    u64(frame.sp + 0x10) = u64(0x41B680);
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x30) = 2;
    i32(frame.sp + 0x20) = 0x4160D0;
    i32(frame.sp + 0x2C) = frame.sp + 0x10;
    i32(frame.sp + 0x34) = frame.sp + 0x114;
    i32(frame.sp + 0x28) = frame.sp;
    if (i32(frame.sp) == i32(frame.sp + 0x114)) i32(frame.sp + 0x24) = 0;
    if (i32(frame.sp + 4) == i32(frame.sp + 0x114)) i32(frame.sp + 0x24) = 1;
    i32(frame.sp + 0x44) = 8;
    i32(frame.sp + 0x48) = 0x2CDF80;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x50) = 0;
    i32(frame.sp + 0x58) = 6;
    i32(frame.sp + 0x64) = 0x1B;
    i32(frame.sp + 0x60) = -1;
    i32(frame.sp + 0x5C) = 0x2CDFD8;
    i32(frame.sp + 0x6C) = 0x10;
    i32(frame.sp + 0x74) = frame.sp + 0x20;
    i32(frame.sp + 0x78) = 0;
    i32(frame.sp + 0x70) = 0;
    i32(frame.sp + 0x68) = 0x41B640 /* "#vib" */;
    i32(frame.sp + 0x80) = 8;
    i32(frame.sp + 0x7C) = 0x41B5B0;
    i32(frame.sp + 0x84) = 0x29FB78;
    i32(frame.sp + 0x88) = 2;
    i32(frame.sp + 0x8C) = 0;
    i32(frame.sp + 0x40) = 0x41B5B0;
    i32(frame.sp + 0x54) = 0x41B5B0;
    uint64_t v60 = u64(0x4A8B88);
    int32_t v61 = i32(0x4A8B90);
    u64(frame.sp + 0x90) = u64(0x4A8B80);
    u64(frame.sp + 0x98) = v60;
    i32(frame.sp + 0xA0) = v61;
    call(f_003A5FD0, 0x2CDEB8, frame.sp + 0xF0, 0, 0x14);
    i32(frame.sp + 0xF4) = frame.sp + 0x40;
    i32(frame.sp + 0xF0) = 0x41B648 /* "vibration.lyt" */;
    u64(frame.sp + 0xD0) = u64(frame.sp + 0xF0);
    u64(frame.sp + 0xD8) = u64(frame.sp + 0xF8);
    i32(frame.sp + 0xE0) = i32(frame.sp + 0x100);
    u64(frame.sp + 0xB0) = u64(frame.sp + 0xD0);
    u64(frame.sp + 0xB8) = u64(frame.sp + 0xD8);
    i32(frame.sp + 0xC0) = i32(frame.sp + 0xE0);
    call(f_002A0AF0, 0x2CDF20);
    call(f_00270C10, 0x2CDF34, frame.sp + 0xB0, -999, -999, 1);
    int32_t v88 = i32(frame.sp + 0x114) == 1;
    i32(frame.sp + 0x110) = v88;
    call(f_001376A8, 0x2CDF54, 5, 0x41B5D8 /* "units" */, v88);
    return ret(call(f_002AB8D0, 0x2CDF60, frame.sp + 0x20, 2));
}
DECOMP_PORT(002CDD08, kDiffNoResult)

// VibrationMenuHideGroup
static void decomp_002CDF80(void) {
    return tail(f_00271420, 1);
}
DECOMP_PORT(002CDF80, 0)

// PaintShopStaticInit
static void decomp_002CDF88(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2CDF9C, 0x4A8B98);
    i32(0x4A8B84) = 0x7B;
    i32(0x4A8B78) = 0x7F000000;
    i32(0x4A8B80) = 0;
    i32(0x4A8B90) = 0;
    i32(0x4A8B88) = 0;
    i32(0x4A8B8C) = 0;
    return ret(0x4A8B80);
}
DECOMP_PORT(002CDF88, 0)

// VibrationMenuAccept
static void decomp_002CDFD8(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2CDFE8);
    return ret(1);
}
DECOMP_PORT(002CDFD8, 0)

// VibrationMenuBack
static void decomp_002CDFF8(void) {
    Frame frame(0x10);
    call(f_002A0B38, 0x2CE008);
    return ret(1);
}
DECOMP_PORT(002CDFF8, 0)

// VibrationMenuKeepIndex
static void decomp_002CE018(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00271878, 0x2CE028);
    i32(0x3D8188) = v3;
    return ret(v3);
}
DECOMP_PORT(002CE018, 0)

// VibrationChoiceWord
static void decomp_002CE040(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 4) * 4 + i32(self + 8)));
}
DECOMP_PORT(002CE040, 0)

// VibrationChoiceValue
static void decomp_002CE058(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 4) * 4 + i32(self + 0xC)));
}
DECOMP_PORT(002CE058, 0)

// VibrationChoiceNext
static void decomp_002CE070(void) {
    const int32_t self = arg(0);
    i32(self + 4) = modulo(i32(self + 4) + 1, i32(self + 0x10));
    return tail(f_002AB9C8, self);
}
DECOMP_PORT(002CE070, 0)

// VibrationChoicePrevious
static void decomp_002CE090(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(self + 0x10);
    i32(self + 4) = modulo(i32(self + 4) + v3 - 1, v3);
    return tail(f_002AB9C8, self);
}
DECOMP_PORT(002CE090, 0)

// WheelChoiceDestroy2
static void decomp_002CE0B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4160D0;
    return tail(f_00279648, self, b);
}
DECOMP_PORT(002CE0B8, 0)

// ChoiceDestroy7
static void decomp_002CE0D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410C48;
    if ((b & 1) == 0) return ret(0x410C48);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002CE0D0, 0)

// VibrationChoiceStore
static void decomp_002CE0F8(void) {
    const int32_t self = arg(0);
    int32_t v5 = i32(self + 4) * 4 + i32(self + 8);
    i32(i32(self + 0x14)) = i32(v5);
    return ret(v5);
}
DECOMP_PORT(002CE0F8, 0)

// RemovedPartNothing1
static void decomp_002CE118(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE118, kDiffNoResult)

// RemovedPartZero1
static void decomp_002CE120(void) {
    return ret(0);
}
DECOMP_PORT(002CE120, 0)

// RemovedPartNothing2
static void decomp_002CE128(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE128, kDiffNoResult)

// RemovedPartNothing3
static void decomp_002CE130(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE130, kDiffNoResult)

// RemovedPartZero2
static void decomp_002CE138(void) {
    return ret(0);
}
DECOMP_PORT(002CE138, 0)

// PaintShopUnusedZero1
static void decomp_002CE140(void) {
    return ret(0);
}
DECOMP_PORT(002CE140, 0)

// RemovedPartNothing4
static void decomp_002CE148(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE148, kDiffNoResult)

// RemovedPartNothing5
static void decomp_002CE150(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE150, kDiffNoResult)

// RemovedPartNothing6
static void decomp_002CE158(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE158, kDiffNoResult)

// RemovedPartNothing7
static void decomp_002CE160(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE160, kDiffNoResult)

// PaintShopUnusedNothing1
static void decomp_002CE168(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE168, 0)

// PaintShopUnusedNothing2
static void decomp_002CE170(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE170, 0)

// RemovedPartZero3
static void decomp_002CE178(void) {
    return ret(0);
}
DECOMP_PORT(002CE178, 0)

// RemovedPartZero4
static void decomp_002CE180(void) {
    return ret(0);
}
DECOMP_PORT(002CE180, 0)

// PaintShopUnusedNothing3
static void decomp_002CE188(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE188, 0)

// RemovedPartNothing8
static void decomp_002CE190(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE190, kDiffNoResult)

// RemovedPartZero5
static void decomp_002CE198(void) {
    return ret(0);
}
DECOMP_PORT(002CE198, 0)

// RemovedPartZero6
static void decomp_002CE1A0(void) {
    return ret(0);
}
DECOMP_PORT(002CE1A0, 0)

// RemovedPartNothing9
static void decomp_002CE1A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE1A8, kDiffNoResult)

// PaintShopUnusedNothing4
static void decomp_002CE1B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE1B0, 0)

// PaintShopUnusedNothing5
static void decomp_002CE1B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE1B8, 0)

// RemovedPartOne
static void decomp_002CE1C0(void) {
    return ret(1);
}
DECOMP_PORT(002CE1C0, 0)

// PaintShopUnusedZero2
static void decomp_002CE1C8(void) {
    return ret(0);
}
DECOMP_PORT(002CE1C8, 0)

// RemovedPartNothing10
static void decomp_002CE1D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE1D0, kDiffNoResult)

// RemovedPartNothing11
static void decomp_002CE1D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE1D8, kDiffNoResult)

// RemovedPartNothing12
static void decomp_002CE1E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE1E0, 0)

// RemovedPartNothing13
static void decomp_002CE1E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE1E8, 0)

// RemovedPartZero7
static void decomp_002CE1F0(void) {
    return ret(0);
}
DECOMP_PORT(002CE1F0, 0)

// PaintShopUnusedZero3
static void decomp_002CE1F8(void) {
    return ret(0);
}
DECOMP_PORT(002CE1F8, 0)

// RemovedPartNothing14
static void decomp_002CE200(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE200, 0)

// PaintShopUnusedNothing6
static void decomp_002CE208(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE208, 0)

// RemovedPartNothing15
static void decomp_002CE210(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE210, kDiffNoResult)

// RemovedPartNothing16
static void decomp_002CE218(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE218, kDiffNoResult)

// RemovedPartNothing17
static void decomp_002CE220(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE220, kDiffNoResult)

// RemovedPartNothing18
static void decomp_002CE228(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE228, kDiffNoResult)

// RemovedPartNothing19
static void decomp_002CE230(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE230, kDiffNoResult)

// RemovedPartNothing20
static void decomp_002CE238(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE238, 0)

// RemovedPartZero8
static void decomp_002CE240(void) {
    return ret(0);
}
DECOMP_PORT(002CE240, 0)

// RemovedPartNothing21
static void decomp_002CE248(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE248, kDiffNoResult)

// RemovedPartNothing22
static void decomp_002CE250(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CE250, kDiffNoResult)

// TemplateControlInit
static void decomp_002CE258(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = paint_page::car_picture();
    page::holder(self) = 0;
    i32(self + 0xB0) = 0;
    paint_page::template_number(self) = 0;
    paint_page::is_changed(self) = 0;
    page::kind(self) = 0x41C660;
    call(f_002E4440, 0x2CE290, v8);
    paint_page::template_count(self) = 0;
    i32(self + 0x2C) = 0;
    paint_page::step(self) = 0;
    paint_page::one_colour(self) = 0;
    paint_page::step_before(self) = 0;
    i32(self + 0xE4) = 0;
    i8(self + 0x158) = 0;
    i8(self + 0x118) = 0;
    i32(self + 0xE8) = 0;
    paint_page::is_applied(self) = 0;
    paint_page::base_colour(self) = -1;
    int32_t v18 = call(f_0012E870, 0x2CE2D4, 0x1EC, 0x41B828 /* "CarLocationControl" */);
    paint_page::car_view(self) = call(f_002D6890, 0x2CE2DC, v18);
    int32_t v28 = call(f_0012E870, 0x2CE2F0, 0x110, 0x41B840 /* "SprayControl" */);
    paint_page::spray(self) = call(f_002D1960, 0x2CE2F8, v28);
    int32_t v38 = call(f_0012E870, 0x2CE30C, 4, 0x41B850 /* "BaseColor" */);
    i32(self + 0x100) = call(f_002D6608, 0x2CE314, v38);
    int32_t v48 = call(f_0012E870, 0x2CE328, 0x24, 0x41B860 /* "ColorChooser" */);
    i32(self + 0x104) = call(f_002D65D8, 0x2CE330, v48);
    int32_t v57 = call(f_00298900, 0x2CE340, 0x41B870 /* "arenacb.gtx" */);
    i32(self + 0x10C) = v57;
    if (v57 == 0) call(f_00331E48, 0x2CE354, 0x41B880 /* "TemplateControl: couldn't get font" */);
    i32(self + 0x110) = 0;
    call(f_002CF188, 0x2CE364, self);
    return ret(self);
}
DECOMP_PORT(002CE258, 0)

// TemplateControlDestroy
static void decomp_002CE378(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x41C660;
    int32_t v11 = i32(self + 0x10C);
    if (v11 != 0) call(f_00298B00, 0x2CE3B4, v11);
    int32_t v17 = paint_page::car_view(self);
    i32(self + 0x10C) = 0;
    if (v17 != 0) call_at(i32(i32(v17 + 0x1E8) + 8), 0x2CE3D0, v17, 3);
    int32_t v25 = i32(self + 0x104);
    paint_page::car_view(self) = 0;
    if (v25 != 0) call_at(i32(i32(v25 + 0x14) + 8), 0x2CE3EC, v25, 3);
    int32_t v33 = i32(self + 0x100);
    i32(self + 0x104) = 0;
    if (v33 != 0) call(f_002D7B40, 0x2CE400, v33, 3);
    int32_t v38 = paint_page::spray(self);
    i32(self + 0x100) = 0;
    if (v38 != 0) call_at(i32(i32(v38 + 0x14) + 8), 0x2CE41C, v38, 3);
    int32_t i = 0;
    paint_page::spray(self) = 0;
    if (paint_page::template_count(self) > 0) {
        int32_t v49 = i * 4;
        for (;;) {
            ++i;
            call(f_00347930, 0x2CE448, i32(self + v49 + 0x2C));
            v49 = i * 4;
            if (i >= paint_page::template_count(self)) break;
        }
    }
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002CE378, 0)

// PaintDrawTemplate
static void decomp_002CE480(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v34;
    call(f_00348CC8, 0x2CE4B0, b, c, d, e, f);
    call(f_002D3668, 0x2CE4BC, i32(self + 0x100), b);
    int32_t v26 = paint_page::spray(self);
    if (v26 == 0) {
        v34 = b;
    } else {
        call_at(i32(i32(v26 + 0x14) + 0x20), 0x2CE4D8, v26, b);
        v34 = b;
    }
    return tail(frame, f_00348CA8, v34);
}
DECOMP_PORT(002CE480, 0)

// TemplateControlOpen
static void decomp_002CE4F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002D77B8, 0x2CE50C, self);
    if (i32(self + 0xE8) == 0) return tail(frame, f_00271490, 1);
    return tail(frame, f_00271420, 1);
}
DECOMP_PORT(002CE4F8, 0)

// PaintSetOutput
static void decomp_002CE538(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v33;
    i32(self + 0xB0) = b;
    int32_t v9 = i32(self + 0xFC);
    call_at(i32(i32(v9 + 0x14) + 0x5C), 0x2CE568, v9, c, c);
    int32_t v18 = i32(self + 0xF8);
    call_at(i32(i32(v18 + 0x1E8) + 0xC), 0x2CE57C, v18, b);
    int32_t v26 = i32(self + 0xFC);
    if (v26 == 0) {
        v33 = self;
    } else {
        call_at(i32(i32(v26 + 0x14) + 0x60), 0x2CE598, v26);
        v33 = self;
    }
    return tail(frame, f_002CE638, v33);
}
DECOMP_PORT(002CE538, kDiffNoResult)

// PaintSetBaseColour
static void decomp_002CE5B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v4 = b * 4;
    if (i32(self + 0xF0) == 0) {
        i32(self + 0xF4) = c;
        return ret(v4);
    }
    i32(self + 0xDC) = 1;
    i32(self + v4 + 0x18) = c;
    return tail(f_002CE638, self);
}
DECOMP_PORT(002CE5B0, 0)

// PaintNextTemplate
static void decomp_002CE5D8(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0xD8);
    i32(self + 0xD8) = v2 + 1;
    if (v2 + 1 >= i32(self + 0xAC)) i32(self + 0xD8) = 0;
    i32(self + 0xDC) = 1;
    return tail(f_002CE638, self);
}
DECOMP_PORT(002CE5D8, 0)

// PaintPreviousTemplate
static void decomp_002CE608(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0xD8);
    i32(self + 0xD8) = v2 - 1;
    if (v2 - 1 < 0) i32(self + 0xD8) = i32(self + 0xAC) - 1;
    i32(self + 0xDC) = 1;
    return tail(f_002CE638, self);
}
DECOMP_PORT(002CE608, 0)

// PaintTemplateChanged
static void decomp_002CE638(void) {
    const int32_t self = arg(0);
    return tail(f_002CF138, self);
}
DECOMP_PORT(002CE638, 0)

// TemplateControlKeyDown
static void decomp_002CE640(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v8 = b & 0xFFFF;
    if (paint_page::step(self) != 0) {
        v17 = 0;
    } else {
        if (v8 != 0x20) {
            if (v8 >= 0x21) {
                if (v8 != 0x126) {
                    v17 = 0;
                    if (v8 != 0x128) return ret(v17);
                }
                if (i32(self + 0x110) != 0) {
                    i32(self + 0x110) = 0;
                } else {
                    i32(self + 0x110) = 1;
                }
                call(f_002CF188, 0x2CE6B8, self, v8);
            } else {
                if (v8 != 0xD) {
                    v17 = 0;
                    if (v8 != 0x1B) return ret(v17);
                    call(f_002D7528, 0x2CE708, self, v8);
                    v17 = 1;
                    i32(self + 0xE4) = 1;
                    return ret(v17);
                }
                if (i32(self + 0xE8) == 0) {
                    if (i32(self + 0x110) != 0) {
                        call(f_002CE910, 0x2CE6F0, self);
                        v17 = 1;
                        return ret(v17);
                    }
                    call(f_002CE8B0, 0x2CE6E0, self);
                    v17 = 1;
                    return ret(v17);
                }
                i32(self + 0xE4) = 1;
            }
        }
        v17 = 1;
    }
    return ret(v17);
}
DECOMP_PORT(002CE640, 0)

// TemplateControlDraw
static void decomp_002CE730(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v12 = paint_page::step(self);
    if (v12 == 0) {
        v12 = i32(self + 0x10C);
        if (v12 != 0) {
            call(f_002979A8, 0x2CE78C, frame.sp, frame.sp + 4, page::left(self), page::top(self));
            int32_t v32 = i32(self + 0x10C);
            f32(frame.sp + 4) = f32(frame.sp + 4) - 10.0f;
            f32(frame.sp) = f32(frame.sp) + 10.0f;
            Num r47 = 24.0f / to_float(call(f_0029B2C8, 0x2CE7CC, v32));
            call(f_0029B0E8, 0x2CE814, 0x41B8A8 /* "Make New Color" */, i32(self + 0x10C), i32(self + 0x110) == 0 ? -12225 : -1, 9, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), r47, Num(0.0f), Num(1.0f));
            int32_t v61 = i32(self + 0x110);
            Num r63 = f32(frame.sp + 4) - 24.0f;
            int32_t v64 = i32(self + 0x10C);
            f32(frame.sp + 4) = r63;
            v12 = call(f_0029B0E8, 0x2CE854, 0x41B8B8 /* "Pick a Color" */, v64, v61 != 0 ? -12225 : -1, 9, Num(f32(frame.sp)), r63, r47, Num(0.0f), Num(1.0f));
        }
    }
    return ret(v12);
}
DECOMP_PORT(002CE730, 0)

// PaintGoStep0
static void decomp_002CE880(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0xE0);
    i32(self + 0xE0) = 0;
    i32(self + 0x114) = v2;
    return tail(f_002D77B8, self);
}
DECOMP_PORT(002CE880, kDiffNoResult)

// PaintGoStep1
static void decomp_002CE898(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(self + 0xE0);
    i32(self + 0xE0) = 1;
    i32(self + 0x114) = v3;
    return tail(f_002D77B8, self, v3);
}
DECOMP_PORT(002CE898, kDiffNoResult)

// PaintGoSprayColour
static void decomp_002CE8B0(void) {
    const int32_t self = arg(0);
    int32_t v3 = paint_page::step(self);
    paint_page::step(self) = 2;
    paint_page::step_before(self) = v3;
    return tail(f_002D77B8, self, v3);
}
DECOMP_PORT(002CE8B0, kDiffNoResult)

// PaintGoSpraying
static void decomp_002CE8C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0xFC);
    int32_t v9 = i32(v7 + 0x14);
    i32(self + 0x114) = i32(self + 0xE0);
    int32_t v10 = i32(v9 + 0x68);
    i32(self + 0xE0) = 3;
    call_at(v10, 0x2CE8F8, v7, v9, 3);
    return tail(frame, f_002D77B8, self);
}
DECOMP_PORT(002CE8C8, kDiffNoResult)

// PaintGoStep4
static void decomp_002CE910(void) {
    const int32_t self = arg(0);
    int32_t v3 = paint_page::step(self);
    paint_page::step(self) = 4;
    paint_page::step_before(self) = v3;
    return tail(f_002D77B8, self, v3);
}
DECOMP_PORT(002CE910, kDiffNoResult)

// PaintGoBackAStep
static void decomp_002CE928(void) {
    const int32_t self = arg(0);
    i32(self + 0xE0) = i32(self + 0x114);
    return tail(f_002D77B8, self);
}
DECOMP_PORT(002CE928, kDiffNoResult)

// PaintLocationRefresh
static void decomp_002CE938(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0xF8);
    call_at(i32(i32(v7 + 0x1E8) + 0x18), 0x2CE960, v7);
    int32_t v16 = call(f_002D6820, 0x2CE968, i32(self + 0xF8));
    return tail(frame, f_003A778C, self + 0x158, v16);
}
DECOMP_PORT(002CE938, kDiffNoResult)

// PaintUseOneColour
static void decomp_002CE988(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    uint64_t v24;
    uint64_t v25;
    uint64_t v27;
    int32_t v30;
    uint64_t v42;
    uint64_t v43;
    uint64_t v45;
    uint64_t v59;
    uint64_t v60;
    uint64_t v62;
    uint64_t v76;
    uint64_t v77;
    uint64_t v79;
    uint64_t v93;
    uint64_t v94;
    uint64_t v96;
    uint64_t v112;
    uint64_t v113;
    uint64_t v115;
    uint64_t v129;
    uint64_t v130;
    uint64_t v132;
    uint64_t v146;
    uint64_t v147;
    uint64_t v149;
    uint64_t v163;
    uint64_t v164;
    uint64_t v166;
    uint64_t v180;
    uint64_t v181;
    uint64_t v183;
    int32_t v188;
    if (i32(self + 0xF0) == 0) {
        i32(self + 0xF0) = 1;
        call(f_002CE638, 0x2CEC78, self);
        i32(self + 0xE0) = 0;
        call(f_002CF188, 0x2CEC84, self);
        v112 = u64(0x41B8D0);
        v113 = u64(0x41B8D8);
        u64(frame.sp) = u64(0x41B8C8);
        u64(frame.sp + 8) = v112;
        u64(frame.sp + 0x10) = v113;
        v115 = u64(0x41B8E8);
        u64(frame.sp + 0x18) = u64(0x41B8E0);
        u64(frame.sp + 0x20) = v115;
        v30 = frame.sp + 4;
        if (i32(self + 0xE0) != i32(frame.sp) && i32(self + 0xE8) == 0) {
            call(f_00271490, 0x2CED10, i32(frame.sp + 4));
        } else {
            call(f_00271420, 0x2CED00, i32(frame.sp + 4));
        }
        v129 = u64(0x41B8D0);
        v130 = u64(0x41B8D8);
        u64(frame.sp) = u64(0x41B8C8);
        u64(frame.sp + 8) = v129;
        u64(frame.sp + 0x10) = v130;
        v132 = u64(0x41B8E8);
        u64(frame.sp + 0x18) = u64(0x41B8E0);
        u64(frame.sp + 0x20) = v132;
        if (i32(self + 0xE0) != i32(frame.sp + 8) && i32(self + 0xE8) == 0) {
            call(f_00271490, 0x2CED98, i32(v30 + 8));
        } else {
            call(f_00271420, 0x2CED88, i32(v30 + 8));
        }
        v146 = u64(0x41B8D0);
        v147 = u64(0x41B8D8);
        u64(frame.sp) = u64(0x41B8C8);
        u64(frame.sp + 8) = v146;
        u64(frame.sp + 0x10) = v147;
        v149 = u64(0x41B8E8);
        u64(frame.sp + 0x18) = u64(0x41B8E0);
        u64(frame.sp + 0x20) = v149;
        if (i32(self + 0xE0) != i32(frame.sp + 0x10) && i32(self + 0xE8) == 0) {
            call(f_00271490, 0x2CEE20, i32(v30 + 0x10));
        } else {
            call(f_00271420, 0x2CEE10, i32(v30 + 0x10));
        }
        v163 = u64(0x41B8D0);
        v164 = u64(0x41B8D8);
        u64(frame.sp) = u64(0x41B8C8);
        u64(frame.sp + 8) = v163;
        u64(frame.sp + 0x10) = v164;
        v166 = u64(0x41B8E8);
        u64(frame.sp + 0x18) = u64(0x41B8E0);
        u64(frame.sp + 0x20) = v166;
        if (i32(self + 0xE0) != i32(frame.sp + 0x18) && i32(self + 0xE8) == 0) {
            call(f_00271490, 0x2CEEA8, i32(v30 + 0x18));
        } else {
            call(f_00271420, 0x2CEE98, i32(v30 + 0x18));
        }
        v180 = u64(0x41B8D0);
        v181 = u64(0x41B8D8);
        u64(frame.sp) = u64(0x41B8C8);
        u64(frame.sp + 8) = v180;
        u64(frame.sp + 0x10) = v181;
        v183 = u64(0x41B8E8);
        u64(frame.sp + 0x18) = u64(0x41B8E0);
        u64(frame.sp + 0x20) = v183;
        if (i32(self + 0xE0) != i32(frame.sp + 0x20) && i32(self + 0xE8) == 0) goto L2CEF28;
    } else {
        i32(self + 0xF0) = 0;
        call(f_002CE638, 0x2CE9BC, self);
        i32(self + 0xE0) = 2;
        call(f_002CF188, 0x2CE9CC, self);
        v24 = u64(0x41B8D0);
        v25 = u64(0x41B8D8);
        u64(frame.sp) = u64(0x41B8C8);
        u64(frame.sp + 8) = v24;
        u64(frame.sp + 0x10) = v25;
        v27 = u64(0x41B8E8);
        u64(frame.sp + 0x18) = u64(0x41B8E0);
        u64(frame.sp + 0x20) = v27;
        v30 = frame.sp + 4;
        if (i32(self + 0xE0) != i32(frame.sp) && i32(self + 0xE8) == 0) {
            call(f_00271490, 0x2CEA58, i32(frame.sp + 4));
        } else {
            call(f_00271420, 0x2CEA48, i32(frame.sp + 4));
        }
        v42 = u64(0x41B8D0);
        v43 = u64(0x41B8D8);
        u64(frame.sp) = u64(0x41B8C8);
        u64(frame.sp + 8) = v42;
        u64(frame.sp + 0x10) = v43;
        v45 = u64(0x41B8E8);
        u64(frame.sp + 0x18) = u64(0x41B8E0);
        u64(frame.sp + 0x20) = v45;
        if (i32(self + 0xE0) != i32(frame.sp + 8) && i32(self + 0xE8) == 0) {
            call(f_00271490, 0x2CEAE0, i32(v30 + 8));
        } else {
            call(f_00271420, 0x2CEAD0, i32(v30 + 8));
        }
        v59 = u64(0x41B8D0);
        v60 = u64(0x41B8D8);
        u64(frame.sp) = u64(0x41B8C8);
        u64(frame.sp + 8) = v59;
        u64(frame.sp + 0x10) = v60;
        v62 = u64(0x41B8E8);
        u64(frame.sp + 0x18) = u64(0x41B8E0);
        u64(frame.sp + 0x20) = v62;
        if (i32(self + 0xE0) != i32(frame.sp + 0x10) && i32(self + 0xE8) == 0) {
            call(f_00271490, 0x2CEB68, i32(v30 + 0x10));
        } else {
            call(f_00271420, 0x2CEB58, i32(v30 + 0x10));
        }
        v76 = u64(0x41B8D0);
        v77 = u64(0x41B8D8);
        u64(frame.sp) = u64(0x41B8C8);
        u64(frame.sp + 8) = v76;
        u64(frame.sp + 0x10) = v77;
        v79 = u64(0x41B8E8);
        u64(frame.sp + 0x18) = u64(0x41B8E0);
        u64(frame.sp + 0x20) = v79;
        if (i32(self + 0xE0) != i32(frame.sp + 0x18) && i32(self + 0xE8) == 0) {
            call(f_00271490, 0x2CEBF0, i32(v30 + 0x18));
        } else {
            call(f_00271420, 0x2CEBE0, i32(v30 + 0x18));
        }
        v93 = u64(0x41B8D0);
        v94 = u64(0x41B8D8);
        u64(frame.sp) = u64(0x41B8C8);
        u64(frame.sp + 8) = v93;
        u64(frame.sp + 0x10) = v94;
        v96 = u64(0x41B8E8);
        u64(frame.sp + 0x18) = u64(0x41B8E0);
        u64(frame.sp + 0x20) = v96;
        if (i32(self + 0xE0) != i32(frame.sp + 0x20) && i32(self + 0xE8) == 0) goto L2CEF28;
    }
    v188 = call(f_00271420, 0x2CEF20, i32(v30 + 0x20));
    return ret(v188);
L2CEF28:
    v188 = call(f_00271490, 0x2CEF30, i32(v30 + 0x20));
    return ret(v188);
}
DECOMP_PORT(002CE988, 0)

// PaintLocationNext
static void decomp_002CEF50(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0xF8);
    call_at(i32(i32(v7 + 0x1E8) + 0x10), 0x2CEF78, v7);
    int32_t v16 = call(f_002D6820, 0x2CEF80, i32(self + 0xF8));
    return tail(frame, f_003A778C, self + 0x158, v16);
}
DECOMP_PORT(002CEF50, kDiffNoResult)

// PaintLocationPrevious
static void decomp_002CEFA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0xF8);
    call_at(i32(i32(v7 + 0x1E8) + 0x14), 0x2CEFC8, v7);
    int32_t v16 = call(f_002D6820, 0x2CEFD0, i32(self + 0xF8));
    return tail(frame, f_003A778C, self + 0x158, v16);
}
DECOMP_PORT(002CEFA0, kDiffNoResult)

// PaintLocationLeft
static void decomp_002CEFF0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0xF8);
    call_at(i32(i32(v7 + 0x1E8) + 0x24), 0x2CF018, v7);
    int32_t v16 = call(f_002D6820, 0x2CF020, i32(self + 0xF8));
    return tail(frame, f_003A778C, self + 0x158, v16);
}
DECOMP_PORT(002CEFF0, kDiffNoResult)

// PaintLocationRight
static void decomp_002CF040(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0xF8);
    call_at(i32(i32(v7 + 0x1E8) + 0x28), 0x2CF068, v7);
    int32_t v16 = call(f_002D6820, 0x2CF070, i32(self + 0xF8));
    return tail(frame, f_003A778C, self + 0x158, v16);
}
DECOMP_PORT(002CF040, kDiffNoResult)

// PaintLocationUp
static void decomp_002CF090(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0xF8);
    call_at(i32(i32(v7 + 0x1E8) + 0x2C), 0x2CF0B8, v7);
    int32_t v16 = call(f_002D6820, 0x2CF0C0, i32(self + 0xF8));
    return tail(frame, f_003A778C, self + 0x158, v16);
}
DECOMP_PORT(002CF090, kDiffNoResult)

// PaintLocationDown
static void decomp_002CF0E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0xF8);
    call_at(i32(i32(v7 + 0x1E8) + 0x30), 0x2CF108, v7);
    int32_t v16 = call(f_002D6820, 0x2CF110, i32(self + 0xF8));
    return tail(frame, f_003A778C, self + 0x158, v16);
}
DECOMP_PORT(002CF0E0, kDiffNoResult)

// PaintHelpUpdateJump
static void decomp_002CF130(void) {
    const int32_t self = arg(0);
    return tail(f_002CF188, self);
}
DECOMP_PORT(002CF130, kDiffNoResult)

// PaintTemplateNameUpdate
static void decomp_002CF138(void) {
    const int32_t self = arg(0);
    if (i32(self + 0xF0) != 0) return tail(f_003A7068, self + 0x118, 0x41B8F0 /* "Template %d" */, i32(self + 0xD8) + 1);
    int32_t v14 = i32(0x41B908 /* "int" */);
    u64(self + 0x118) = u64(0x41B900 /* "Spray Paint" */);
    i32(self + 0x120) = v14;
    return ret(0x420000 /* "Allocated:" */);
}
DECOMP_PORT(002CF138, 0)

// PaintHelpUpdate
static void decomp_002CF188(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = paint_page::step(self);
    int32_t v9 = v7 < 2;
    if (v7 == 1) {
        v9 = 0x420000 /* "Allocated:" */;
        i32(self + 0x198) = i32(0x41B9A0 /* "Bug" */);
        i32(self + 0x298) = i32(0x41B9A0 /* "Bug" */);
        i32(self + 0x2D8) = i32(0x41B9A0 /* "Bug" */);
    } else {
        if (v9 == 0) {
            v9 = 3;
            if (v7 == 2) {
                uint64_t v98 = u64(0x41B9B0 /* "olor for spray-painting" */);
                uint64_t v99 = u64(0x41B9B8 /* " spray-painting" */);
                u64(self + 0x198) = u64(0x41B9A8 /* "Pick a color for spray-painting" */);
                u64(self + 0x1A0) = v98;
                u64(self + 0x1A8) = v99;
                u64(self + 0x1B0) = u64(0x41B9C0 /* "ainting" */);
                int32_t v104 = i8(0x41B9CC);
                i32(self + 0x298) = i32(0x41B9C8 /* "Back" */);
                i8(self + 0x29C) = v104;
                v9 = i32(0x41B9D8 /* "olor" */);
                int32_t v107 = i8(0x41B9DC);
                u64(self + 0x2D8) = u64(0x41B9D0 /* "Accept Color" */);
                i32(self + 0x2E0) = v9;
                i8(self + 0x2E4) = v107;
            } else if (v7 == v9) {
                int32_t v49 = paint_page::spray(self);
                if (call_at(i32(i32(v49 + 0x14) + 0x78), 0x2CF434, v49) == 0) {
                    uint64_t v78 = u64(0x41BA30 /* "ur car- directional buttons to choose where" */);
                    uint64_t v79 = u64(0x41BA38 /* "directional buttons to choose where" */);
                    u64(self + 0x198) = u64(0x41BA28 /* "Paint your car- directional buttons to choose where" */);
                    u64(self + 0x1A0) = v78;
                    u64(self + 0x1A8) = v79;
                    uint64_t v81 = u64(0x41BA48 /* "ons to choose where" */);
                    uint64_t v82 = u64(0x41BA50 /* "hoose where" */);
                    u64(self + 0x1B0) = u64(0x41BA40 /* "nal buttons to choose where" */);
                    u64(self + 0x1B8) = v81;
                    u64(self + 0x1C0) = v82;
                    i32(self + 0x1C8) = i32(0x41BA58 /* "ere" */);
                    v9 = 0x41BA60 /* "Choose another size" */;
                    uint64_t v86 = u64(0x41BA68 /* "nother size" */);
                    int32_t v87 = i32(0x41BA70 /* "ize" */);
                    u64(self + 0x298) = u64(0x41BA60 /* "Choose another size" */);
                    u64(self + 0x2A0) = v86;
                    i32(self + 0x2A8) = v87;
                    int32_t v90 = i32(0x41BA80 /* "spray" */);
                    int32_t v91 = i8(0x41BA84);
                    u64(self + 0x2D8) = u64(0x41BA78 /* "Push to spray" */);
                    i32(self + 0x2E0) = v90;
                    i8(self + 0x2E4) = v91;
                    i8(self + 0x2E5) = i8(0x41BA85);
                } else {
                    uint64_t v61 = u64(0x41B9E8 /* "he size of the spray" */);
                    uint64_t v62 = u64(0x41B9F0 /* "of the spray" */);
                    u64(self + 0x198) = u64(0x41B9E0 /* "Choose the size of the spray" */);
                    u64(self + 0x1A0) = v61;
                    u64(self + 0x1A8) = v62;
                    int32_t v64 = i8(0x41B9FC);
                    i32(self + 0x1B0) = i32(0x41B9F8 /* "pray" */);
                    i8(self + 0x1B4) = v64;
                    uint64_t v68 = u64(0x41BA08 /* "nother color" */);
                    v9 = i32(0x41BA10 /* "olor" */);
                    u64(self + 0x298) = u64(0x41BA00 /* "Choose another color" */);
                    u64(self + 0x2A0) = v68;
                    i32(self + 0x2A8) = v9;
                    i8(self + 0x2AC) = i8(0x41BA14);
                    int32_t v72 = i32(0x41BA20 /* "ize" */);
                    u64(self + 0x2D8) = u64(0x41BA18 /* "Accept Size" */);
                    i32(self + 0x2E0) = v72;
                }
            }
        } else {
            if (v7 == 0) {
                if (i32(self + 0x110) != 0) {
                    uint64_t v27 = u64(0x41B950 /* "ommon or recently used color for spray-painting" */);
                    uint64_t v28 = u64(0x41B958 /* " recently used color for spray-painting" */);
                    u64(self + 0x198) = u64(0x41B948 /* "Pick a common or recently used color for spray-painting" */);
                    u64(self + 0x1A0) = v27;
                    u64(self + 0x1A8) = v28;
                    uint64_t v30 = u64(0x41B968 /* "olor for spray-painting" */);
                    uint64_t v31 = u64(0x41B970 /* " spray-painting" */);
                    u64(self + 0x1B0) = u64(0x41B960 /* "y used color for spray-painting" */);
                    u64(self + 0x1B8) = v30;
                    u64(self + 0x1C0) = v31;
                    u64(self + 0x1C8) = u64(0x41B978 /* "ainting" */);
                } else {
                    uint64_t v18 = u64(0x41B930 /* " new spray-paint color" */);
                    uint64_t v19 = u64(0x41B938 /* "ay-paint color" */);
                    u64(self + 0x198) = u64(0x41B928 /* "Create a new spray-paint color" */);
                    u64(self + 0x1A0) = v18;
                    u64(self + 0x1A8) = v19;
                    int32_t v21 = i8(0x41B944);
                    int32_t v22 = i8(0x41B945);
                    i32(self + 0x1B0) = i32(0x41B940 /* " color" */);
                    i8(self + 0x1B4) = v21;
                    i8(self + 0x1B5) = v22;
                    i8(self + 0x1B6) = i8(0x41B946);
                }
                uint64_t v36 = u64(0x41B988 /* " paintshop" */);
                int32_t v37 = i8(0x41B990);
                u64(self + 0x298) = u64(0x41B980 /* "Exit the paintshop" */);
                u64(self + 0x2A0) = v36;
                i8(self + 0x2A8) = v37;
                int32_t v39 = i8(0x41B992);
                i8(self + 0x2A9) = i8(0x41B991);
                i8(self + 0x2AA) = v39;
                int32_t v42 = i8(0x41B99C);
                v9 = i8(0x41B99D);
                i32(self + 0x2D8) = i32(0x41B998 /* "Accept" */);
                i8(self + 0x2DC) = v42;
                i8(self + 0x2DD) = v9;
                i8(self + 0x2DE) = i8(0x41B99E);
            }
        }
    }
    return ret(v9);
}
DECOMP_PORT(002CF188, kDiffNoResult)

// SpectrumControlOpen
static void decomp_002CF5F0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v101;
    int32_t v11 = 1;
    int32_t v13 = -1;
    i32(self + 0x1C) = call(f_00348D08, 0x2CF634, 0x41BA88 /* "spectrum.cvs" */);
    i32(frame.sp) = -1;
    int32_t v28 = call(f_003517F0, 0x2CF65C, 0x41BA98 /* "spectmp~.tex" */, 0, 0x100, 0x40, 0);
    i32(frame.sp + 4) = -1;
    i32(self + 0x20) = v28;
    call(f_00348CA8, 0x2CF670, i32(self + 0x1C));
    call(f_00348C40, 0x2CF678, i32(self + 0x1C));
    int32_t v40 = i32(self + 0x1C);
    int32_t v43 = v40;
    int32_t v44 = i32(v43 + 0xC);
    f32(self + 0x28) = 1.0f;
    f32(self + 0x2C) = 1.0f;
    if (1 < v44 - 1) {
        int32_t v48 = i32(v43 + 8);
        for (;;) {
            int32_t i = 1;
            int32_t v52 = v11 + 1;
            if (1 >= v48 - 1) {
                v101 = v40;
            } else {
                int32_t v53 = i;
                for (;;) {
                    int32_t v55 = call(f_0033FCF8, 0x2CF6C8, v53, v11);
                    int32_t v61 = v11;
                    int32_t v66 = (int32_t)((uint32_t)(v55 & (int32_t)0xFF000000u) >> 0x18) - (int32_t)((uint32_t)(i32(self + 0x24) & (int32_t)0xFF000000u) >> 0x18);
                    if (v66 < 0) v66 = 0 - v66;
                    int32_t v68 = call(f_0033FCF8, 0x2CF6FC, i, v61);
                    int32_t v73 = i;
                    int32_t v74 = (v68 & 0xFF) - u8(self + 0x24);
                    if (v74 < 0) v74 = 0 - v74;
                    int32_t v76 = call(f_0033FCF8, 0x2CF71C, v73, v11);
                    int32_t v80 = i;
                    int32_t v83 = ((int32_t)((uint32_t)v76 >> 8) & 0xFF) - u8(self + 0x25);
                    if (v83 < 0) v83 = 0 - v83;
                    int32_t v85 = call(f_0033FCF8, 0x2CF740, v80, v11);
                    int32_t v91 = v66 + v74;
                    int32_t v94 = (int32_t)((uint32_t)(v85 & 0xFF0000) >> 0x10) - (int32_t)((uint32_t)(i32(self + 0x24) & 0xFF0000) >> 0x10);
                    if (v94 < 0) v94 = 0 - v94;
                    int32_t v96 = v91 + (v83 + v94);
                    if (v13 >= 0 && v96 >= v13) {
                        v40 = i32(self + 0x1C);
                    } else {
                        i32(frame.sp) = i;
                        v13 = v96;
                        i32(frame.sp + 4) = v11;
                        v40 = i32(self + 0x1C);
                    }
                    ++i;
                    if (i >= i32(v40 + 8) - 1) {
                        v101 = v40;
                        break;
                    }
                    v53 = i;
                }
            }
            v11 = v52;
            if (v11 >= i32(v101 + 0xC) - 1) break;
            v48 = i32(v101 + 8);
        }
    }
    Num r108 = f32(frame.sp + 4);
    f32(self + 0x28) = to_float(i32(frame.sp));
    f32(self + 0x2C) = to_float(bits_of(r108));
    return tail(frame, f_002CF818, self);
}
DECOMP_PORT(002CF5F0, 0)

// SpectrumGrabPicture
static void decomp_002CF818(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    if (call(f_00351C10, 0x2CF83C, i32(self + 0x20), frame.sp, 0) == 0) {
        call(f_00331E48, 0x2CF960, 0x41B760 /* "Can't grab texture!" */);
    } else {
        call(f_00348CA8, 0x2CF854, frame.sp);
        call(f_002DA338, 0x2CF85C, frame.sp);
        call(f_0033F260, 0x2CF868, colours::black());
        call(f_00342778, 0x2CF878, i32(self + 0x1C), 0, 0);
        Num r35 = f32(self + 0x2C);
        int32_t v42 = to_int(f32(self + 0x28) + 0.5f);
        call(f_003465E8, 0x2CF8AC, v42 - 1, to_int(r35 + 0.5f) - 1, v42 + 1, to_int(r35 + 0.5f) - 1);
        Num r50 = f32(self + 0x28);
        int32_t v57 = to_int(f32(self + 0x2C) + 0.5f);
        call(f_003465E8, 0x2CF8E0, to_int(r50 + 0.5f) + 1, v57 - 1, to_int(r50 + 0.5f) + 1, v57 + 1);
        Num r65 = f32(self + 0x2C);
        int32_t v72 = to_int(f32(self + 0x28) + 0.5f);
        call(f_003465E8, 0x2CF914, v72 + 1, to_int(r65 + 0.5f) + 1, v72 - 1, to_int(r65 + 0.5f) + 1);
        Num r80 = f32(self + 0x28);
        int32_t v87 = to_int(f32(self + 0x2C) + 0.5f);
        call(f_003465E8, 0x2CF948, to_int(r80 + 0.5f) - 1, v87 + 1, to_int(r80 + 0.5f) - 1, v87 - 1);
        call(f_00351DB0, 0x2CF950);
    }
    return ret(call(f_0028D6E8, 0x2CF968, self));
}
DECOMP_PORT(002CF818, 0)

// SpectrumControlKeyDown
static void decomp_002CF980(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v57;
    int32_t v3 = b & 0xFFFF;
    Num r10 = f32(self + 0x2C);
    Num r11 = f32(self + 0x28);
    Num r12 = r10;
    if (v3 == 0x126) {
        Num r51 = r10 - 2.0f;
        f32(self + 0x2C) = r51;
        if (!(r51 < 1.0f)) {
            r12 = r51;
        } else {
            r12 = 1.0f;
            f32(self + 0x2C) = 1.0f;
        }
    } else if (v3 >= 0x127) {
        if (v3 == 0x127) {
            Num r44 = r11 + 6.0f;
            Num r45 = to_float(i32(i32(self + 0x1C) + 8)) - 2.0f;
            f32(self + 0x28) = r44;
            if (r45 < r44) f32(self + 0x28) = r45;
        } else if (v3 == 0x128) {
            Num r34 = r10 + 2.0f;
            Num r35 = to_float(i32(i32(self + 0x1C) + 0xC)) - 1.0f;
            f32(self + 0x2C) = r34;
            if (!(r35 < r34)) {
                r12 = r34;
            } else {
                r12 = r35;
                f32(self + 0x2C) = r35;
            }
        }
    } else if (v3 != 0x5D && v3 == 0x125) {
        Num r22 = r11 - 6.0f;
        f32(self + 0x28) = r22;
        if (r22 < 1.0f) f32(self + 0x28) = 1.0f;
    }
    int32_t v54 = self;
    if (r10 == r12) {
        if (r11 == f32(self + 0x28)) {
            v57 = 0;
            return ret(v57);
        }
        v54 = self;
    }
    call(f_002CF818, 0x2CFB0C, v54);
    int32_t v63 = call(f_002D7360, 0x2CFB14, self);
    call(f_002CE5B0, 0x2CFB24, paint_page::page(), i32(self + 0x18), v63);
    v57 = 1;
    return ret(v57);
}
DECOMP_PORT(002CF980, 0)

// SpectrumControlUpdate
static void decomp_002CFB40(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    Num r66;
    int32_t v7;
    int32_t v12;
    Num r15;
    int32_t v80;
    Num r19;
    int32_t v21;
    int32_t v85;
    int32_t v90;
    Num r32;
    Num r36;
    Num r56;
    int32_t v58;
    v7 = call(f_0033C2C8, 0x2CFB58);
    v12 = call(f_003353E8, 0x2CFB64, frame.sp, v7);
    r15 = f32(frame.sp);
    if (v12 != 0) {
        r19 = abs(r15);
        v21 = 0;
        if (0.235f < r19) {
            f32(self + 0x28) = f32(self + 0x28) + r15 * (f32(self + 0x30) * 0.5f);
            if (0.75f < r19) v21 = 1;
        }
        r32 = f32(frame.sp + 4);
        r36 = abs(r32);
        if (0.235f < r36) {
            f32(self + 0x2C) = f32(self + 0x2C) + r32 * (f32(self + 0x30) * 0.5f);
            if (0.75f < r36) goto L2CFC28;
        }
        if (v21 == 0) {
            r56 = 1.0f;
            goto L2CFC5C;
        }
L2CFC28:
        r56 = min(f32(self + 0x30) + 0.04f, 3.0f);
L2CFC5C:
        f32(self + 0x30) = r56;
        v58 = i32(self + 0x1C);
        r66 = f32(v58 + 8);
        f32(self + 0x2C) = max(1.0f, min(f32(self + 0x2C), to_float(i32(v58 + 0xC)) - 1.0f));
        f32(self + 0x28) = max(1.0f, min(f32(self + 0x28), to_float(bits_of(r66)) - 2.0f));
        call(f_002CF818, 0x2CFCB4, self);
        v80 = call(f_002D7360, 0x2CFCBC, self);
        v85 = call(f_002D61F0, 0x2CFCC8, v80);
        v90 = paint_page::page();
        i32(self + 0x4C) = v85;
        v12 = call(f_002CE5B0, 0x2CFCE0, v90, i32(self + 0x18), v80);
    }
    return ret(v12);
}
DECOMP_PORT(002CFB40, 0)

// SpectrumFindColour
static void decomp_002CFCF8(void) {
    Frame frame(0xB0);
    int32_t v22 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v77;
    i32(self + 0x24) = b;
    int32_t v15 = i32(self + 0x1C);
    int32_t v16 = v15;
    if (v16 != 0) {
        int32_t v18 = i32(v16 + 0xC);
        int32_t v19 = 1;
        int32_t v20 = -1;
        i32(frame.sp) = -1;
        v22 = 1 < v18 - 1;
        i32(frame.sp + 4) = -1;
        if (v22 != 0) {
            int32_t v24 = i32(v16 + 8);
            for (;;) {
                int32_t i = 1;
                int32_t v28 = v19 + 1;
                if (1 >= v24 - 1) {
                    v77 = v15;
                } else {
                    int32_t v29 = i;
                    for (;;) {
                        int32_t v31 = call(f_0033FCF8, 0x2CFD88, v29, v19);
                        int32_t v41 = i;
                        int32_t v42 = (int32_t)((uint32_t)(v31 & (int32_t)0xFF000000u) >> 0x18) - (int32_t)((uint32_t)(i32(self + 0x24) & (int32_t)0xFF000000u) >> 0x18);
                        if (v42 < 0) v42 = 0 - v42;
                        int32_t v44 = call(f_0033FCF8, 0x2CFDBC, v41, v19);
                        int32_t v49 = i;
                        int32_t v50 = (v44 & 0xFF) - u8(self + 0x24);
                        if (v50 < 0) v50 = 0 - v50;
                        int32_t v52 = call(f_0033FCF8, 0x2CFDDC, v49, v19);
                        int32_t v56 = i;
                        int32_t v59 = ((int32_t)((uint32_t)v52 >> 8) & 0xFF) - u8(self + 0x25);
                        if (v59 < 0) v59 = 0 - v59;
                        int32_t v61 = call(f_0033FCF8, 0x2CFE00, v56, v19);
                        int32_t v67 = v42 + v50;
                        int32_t v70 = (int32_t)((uint32_t)(v61 & 0xFF0000) >> 0x10) - (int32_t)((uint32_t)(i32(self + 0x24) & 0xFF0000) >> 0x10);
                        if (v70 < 0) v70 = 0 - v70;
                        int32_t v72 = v67 + (v59 + v70);
                        if (v20 >= 0 && v72 >= v20) {
                            v15 = i32(self + 0x1C);
                        } else {
                            i32(frame.sp) = i;
                            v20 = v72;
                            i32(frame.sp + 4) = v19;
                            v15 = i32(self + 0x1C);
                        }
                        ++i;
                        if (i >= i32(v15 + 8) - 1) {
                            v77 = v15;
                            break;
                        }
                        v29 = i;
                    }
                }
                v19 = v28;
                v22 = v19 < i32(v77 + 0xC) - 1;
                if (v22 == 0) break;
                v24 = i32(v77 + 8);
            }
        }
        Num r82 = f32(frame.sp + 4);
        f32(self + 0x28) = to_float(i32(frame.sp));
        f32(self + 0x2C) = to_float(bits_of(r82));
    }
    return ret(v22);
}
DECOMP_PORT(002CFCF8, kDiffNoResult)

// ColourChooserPick
static void decomp_002CFED0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = paint_page::page();
    if (paint_page::one_colour(v9) == 0) {
        i32(self + 0x24) = paint_page::base_colour(v9);
    } else {
        i32(self + 0x18) = b;
        i32(self + 0x24) = i32(v9 + b * 4 + 0x18);
    }
    int32_t v19 = 1;
    call(f_00348C40, 0x2CFF2C, i32(self + 0x1C));
    int32_t v23 = i32(self + 0x1C);
    int32_t v26 = i32(v23 + 0xC);
    f32(self + 0x28) = 1.0f;
    f32(self + 0x2C) = 1.0f;
    if (1 < v26 - 1) {
        int32_t v29 = 1;
        for (;;) {
            int32_t v30 = v19 + 1;
            for (;;) {
                int32_t v34 = v29;
                if (v29 >= i32(v23 + 8) - 1) break;
                int32_t v36 = call(f_0033FCF8, 0x2CFF80, v34, v19);
                v23 = i32(self + 0x1C);
                if (v36 == i32(self + 0x24)) {
                    f32(self + 0x28) = to_float(v29);
                    f32(self + 0x2C) = to_float(v19);
                    break;
                }
                ++v29;
            }
            v19 = v30;
            v29 = 1;
            if (v19 >= i32(v23 + 0xC) - 1) break;
        }
    }
    call(f_002CE8B0, 0x2CFFCC, paint_page::page());
    return tail(frame, f_002CF818, self);
}
DECOMP_PORT(002CFED0, kDiffNoResult)

// DecalPaletteDraw
static void decomp_002CFFF0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v37;
    Num r39;
    call(f_002979A8, 0x2D0024, frame.sp, frame.sp + 4, page::left(self), page::top(self));
    Num r17 = f32(frame.sp);
    Num r19 = f32(self + 0xC);
    Num r22 = f32(self + 8);
    Num r24 = f32(frame.sp + 4);
    int32_t v28 = call(f_002D61F0, 0x2D0054, paint_page::base_colour(paint_page::page()));
    call(f_00297BD0, 0x2D0070, v28, r17, r24, Num(r17 + to_float(bits_of(r22))), Num(r24 - to_float(bits_of(r19))), Num(0.0f));
    v37 = result();
    r39 = result_f();
    return ret_f(r39, v37);
}
DECOMP_PORT(002CFFF0, kDiffFloatRet)

// DecalPaletteKeyDown
static void decomp_002D0090(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    int32_t v12;
    int32_t v19;
    int32_t v25;
    int32_t v28;
    int32_t v42;
    int32_t v54;
    int32_t v55;
    int32_t v56;
    v8 = paint_page::page();
    v12 = b & 0xFFFF;
    if (i32(v8 + 0xE0) != 1) {
        v19 = 0;
    } else {
        if (v12 != 0x1B) {
            if (v12 < 0x1C) {
                v19 = 0;
                if (v12 != 0xD) return ret(v19);
                v25 = call(f_00348688, 0x2D016C, i32(v8 + i32(v8 + 0xD8) * 4 + 0x2C));
                v28 = i32(self + 0x1C);
                v19 = 1;
                if (v25 + 1 < v28) return ret(v19);
                call(f_002CFED0, 0x2D0188, i32(self + 0x18), v28);
                v19 = 1;
                return ret(v19);
            }
            if (v12 == 0x125) {
                v56 = i32(self + 0x1C);
                v55 = v56 - 1;
                if (v56 <= 0) goto L2D0198;
                v54 = self;
            } else {
                v19 = 0;
                if (v12 != 0x127) return ret(v19);
                v42 = i32(self + 0x1C);
                v19 = 1;
                if (call(f_00348688, 0x2D012C, i32(v8 + i32(v8 + 0xD8) * 4 + 0x2C)) + 1 < v42 + 1) return ret(v19);
                v54 = self;
                v55 = i32(self + 0x1C) + 1;
            }
            i32(self + 0x1C) = v55;
            call(f_0028D6E8, 0x2D0150, v54);
            v19 = 1;
            return ret(v19);
        }
        call(f_002CE880, 0x2D0198, v8);
L2D0198:
        v19 = 1;
    }
    return ret(v19);
}
DECOMP_PORT(002D0090, 0)

// PaintDetailDelete
static void decomp_002D01B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    if ((b & 1) == 0) return;
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002D01B8, kDiffNoResult)

// DecalDrawTurned
static void decomp_002D01D8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v22;
    int32_t v26;
    int32_t v38;
    int32_t v40;
    int32_t v41;
    int32_t v45;
    int32_t v78;
    int32_t v84;
    int32_t v91;
    int32_t v92;
    int32_t v98;
    int32_t v99;
    int32_t v101;
    int32_t v108;
    v14 = i32(self);
    if (v14 != -2) {
        v26 = i32(0x3D81B0) + v14 * 0x34;
        v22 = i32(v26 + 4);
        if (v22 > 0) {
            call(f_002D3B30, 0x2D0264, v22, i32(self + 4));
            v38 = i32(v26 + 0x1C);
            goto L2D0268;
        }
    } else {
        v22 = 0;
        v26 = i32(0x3D81B0) + i32(0x3D81B8) * 0x34;
    }
    v38 = i32(v26 + 0x1C);
L2D0268:
    v40 = i32(v26 + 0x20);
    v41 = 0;
    call(f_00348C40, 0x2D0278, b);
    v45 = 0;
    call(f_00348CC8, 0x2D029C, b, v38, v40, v38 + i32(v26 + 0x24), v40 + i32(v26 + 0x28));
    if (v22 != 0) {
        if (v22 != 3) {
            call(f_00331DF0, 0x2D0304, 0x41BAF0 /* "Paintkit: Chris write code to rotate %d" */, v22);
        } else {
            v41 = i32(v26 + 0x1C) - u16(v26 + 2);
            v45 = i32(v26 + 0x20) - (i32(i32(self + 4) + 8) - (u16(v26) + i32(v26 + 0x28)));
        }
    } else {
        v41 = i32(v26 + 0x1C) - u16(v26);
        v45 = i32(v26 + 0x20) - u16(v26 + 2);
    }
    v78 = i32(self + 4);
    if (i32(self) != -2) {
        call(f_00342E70, 0x2D0334, v78, v41, v45);
        v84 = i32(v26 + 0x2C);
    } else {
        call(f_00342778, 0x2D0320, v78, v41, v45);
        v84 = i32(v26 + 0x2C);
    }
    v91 = v84;
    if (v84 != -1) {
        v92 = i32(v26 + 0x30);
        v98 = 0;
        v99 = ~v92 == 0 ? v38 : v92;
        v101 = 0;
        call(f_00348CC8, 0x2D0378, b, v99, v91, v99 + i32(v26 + 0x24), v84 + i32(v26 + 0x28));
        if (v22 != 0) {
            if (v22 == 3) {
                v98 = u16(v26);
                v101 = i32(i32(self + 4) + 0xC) - (u16(v26 + 2) + i32(v26 + 0x24));
            }
        } else {
            v108 = i32(self + 4);
            v98 = i32(v108 + 0xC) - (u16(v26 + 2) + i32(v26 + 0x28));
            v101 = i32(v108 + 8) - (u16(v26) + i32(v26 + 0x24));
        }
        call(f_00346F50, 0x2D03DC, i32(self + 4));
        call(f_00346DC0, 0x2D03E4, i32(self + 4));
        call(f_00342E70, 0x2D03F4, i32(self + 4), v99 - v101, v84 - v98);
        call(f_00346DC0, 0x2D03FC, i32(self + 4));
        call(f_00346F50, 0x2D0404, i32(self + 4));
    }
    if (v22 > 0) call(f_002D3B30, 0x2D0418, 4 - v22, i32(self + 4));
    return tail(frame, f_00348CA8, b);
}
DECOMP_PORT(002D01D8, kDiffNoResult)

// DecalPictureLoad
static void decomp_002D0448(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(self) = c;
    if (d != 0) {
        i32(self + 4) = call(f_00348D08, 0x2D050C, b);
    } else {
        call(f_0033EDA8, 0x2D048C, self + 8, 0x80, 0x80, 5);
        int32_t v24 = call(f_00355290, 0x2D0498, b, 0);
        i32(self + 0x2C) = 1;
        call(f_00348C40, 0x2D04AC, self + 8);
        int32_t v34 = call(f_00354E78, 0x2D04B4, v24);
        if (v34 != 0) {
            call(f_003441B0, 0x2D04EC, v34, 0, 0, 0x7F, 0x7F, -1, Num(0.0f), Num(0.0f), Num(1.0f), Num(1.0f));
            call(f_00354E28, 0x2D04F4);
        }
        call(f_00351320, 0x2D04FC, v24);
        i32(self + 4) = self + 8;
    }
    if (c == -2) return ret(-2);
    return tail(frame, f_002D7298, self, c);
}
DECOMP_PORT(002D0448, kDiffNoResult)

// DecalPreviewOpen
static void decomp_002D0558(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0033EDA8, 0x2D057C, self + 0x68, 0x40, 0x40, 5);
    i32(self + 0x58) = call(f_003517F0, 0x2D0598, 0x41BB18 /* "decalst~.tex" */, 0, 0x40, 0x40, 1);
    return tail(frame, f_002D0BE0, paint_kit::decals());
}
DECOMP_PORT(002D0558, 0)

// DecalPaletteSelect
static void decomp_002D05B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x60) = b;
    return tail(f_002D0688, self);
}
DECOMP_PORT(002D05B8, 0)

// DecalPaletteAdd
static void decomp_002D05C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = i32(self + 0x5C);
    i32(b) = -2;
    i32(self + 0x5C) = v3 + 1;
    i32(self + v3 * 4 + 0x18) = b;
    return tail(f_002D0688, self);
}
DECOMP_PORT(002D05C0, kDiffNoResult)

// DecalPaletteRemove
static void decomp_002D05E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(self + 0x5C);
    int32_t v5 = 0;
    if (v4 > 0 && i32(self + 0x18) != b) {
        int32_t v9 = self + 0x18;
        ++v5;
        for (;;) {
            v9 += 4;
            if (v5 >= v4 || i32(v9) == b) break;
            ++v5;
        }
    }
    int32_t v13 = v5;
    i32(self + 0x5C) = v4 - 1;
    if (v13 < v4 - 1) {
        for (;;) {
            int32_t v17 = v13 + 1;
            int32_t v18 = v13 * 4;
            v13 = v17;
            i32(self + v18 + 0x18) = i32(self + v17 * 4 + 0x18);
            if (v13 >= v4 - 1) break;
        }
    }
    i32(b) = -2;
    return tail(f_002D0688, self);
}
DECOMP_PORT(002D05E8, kDiffNoResult)

// DecalPaletteRedraw
static void decomp_002D0688(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    call(f_00348C40, 0x2D06A8, self + 0x68);
    call(f_0033F330, 0x2D06B0, 0);
    if (call(f_002D7220, 0x2D06B8, self) != 0) call(f_002D01D8, 0x2D06D4, i32(self + i32(self + 0x60) * 4 + 0x18), self + 0x68);
    if (call(f_00351C10, 0x2D06E4, i32(self + 0x58), frame.sp, 0) == 0) {
        call(f_00331E48, 0x2D0724, 0x41B760 /* "Can't grab texture!" */);
    } else {
        call(f_00348C40, 0x2D06F4, frame.sp);
        call(f_0033F260, 0x2D06FC, 0);
        call(f_00342778, 0x2D070C, self + 0x68, 0, 0);
        call(f_00351DB0, 0x2D0714);
    }
    return ret(call(f_0028D6E8, 0x2D072C, self));
}
DECOMP_PORT(002D0688, 0)

// DecalPaletteDropHeld
static void decomp_002D0740(void) {
    const int32_t self = arg(0);
    paint_kit::held_decal() = 0;
    return tail(f_002D0688, self);
}
DECOMP_PORT(002D0740, kDiffNoResult)

// DecalPaletteTake
static void decomp_002D0750(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v10 = i32(self + 0x60);
    int32_t v11 = call(f_002D7220, 0x2D0778, self);
    int32_t v14 = paint_kit::decals();
    if (call(f_002D70E8, 0x2D0788, v14, i32(v14 + 0x34C)) != 0) call(f_002D1168, 0x2D0798, paint_kit::decals());
    if (v11 != 0) {
        paint_kit::held_decal() = i32(self + v10 * 4 + 0x18);
        call(f_002D0688, 0x2D07B8, self);
        call(f_002D05E8, 0x2D07C4, self, paint_kit::held_decal());
        call(f_002D0FA8, 0x2D07CC, paint_kit::decals());
        call(f_002D10E0, 0x2D07D4, paint_kit::decals());
    }
    return tail(frame, f_002D7208, paint_kit::decals());
}
DECOMP_PORT(002D0750, 0)

// DecalPutDownHeld
static void decomp_002D07F8(void) {
    Frame frame(0x20);
    int32_t v5 = paint_kit::decals();
    int32_t v7 = call(f_002D70E8, 0x2D0814, v5, i32(v5 + 0x34C));
    if (v7 == 0) return ret(v7);
    call(f_002D1168, 0x2D0824, paint_kit::decals());
    return tail(frame, f_002D7208, paint_kit::decals());
}
DECOMP_PORT(002D07F8, 0)

// DecalControlInit
static void decomp_002D0848(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    i32(self + 0x14) = 0x41C358;
    i32(self + 0x10) = 0;
    i32(self + 0x18) = -2;
    i32(self + 0x1C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x48) = -2;
    i32(self + 0x4C) = 0;
    i32(self + 0x74) = 0;
    i32(self + 0x78) = -2;
    i32(self + 0x7C) = 0;
    i32(self + 0xA4) = 0;
    i32(self + 0xA8) = -2;
    i32(self + 0xAC) = 0;
    i32(self + 0xD4) = 0;
    i32(self + 0xD8) = -2;
    i32(self + 0xDC) = 0;
    i32(self + 0x104) = 0;
    i32(self + 0x108) = -2;
    i32(self + 0x10C) = 0;
    i32(self + 0x134) = 0;
    i32(self + 0x138) = -2;
    i32(self + 0x13C) = 0;
    i32(self + 0x164) = 0;
    i32(self + 0x168) = -2;
    i32(self + 0x16C) = 0;
    i32(self + 0x194) = 0;
    i32(self + 0x198) = -2;
    i32(self + 0x19C) = 0;
    i32(self + 0x1C4) = 0;
    i32(self + 0x1C8) = -2;
    i32(self + 0x1CC) = 0;
    i32(self + 0x1F4) = 0;
    i32(self + 0x1F8) = -2;
    i32(self + 0x1FC) = 0;
    i32(self + 0x224) = 0;
    i32(self + 0x228) = -2;
    i32(self + 0x254) = 0;
    i32(self + 0x22C) = 0;
    i32(self + 0x258) = -2;
    i32(self + 0x25C) = 0;
    i32(self + 0x284) = 0;
    i32(self + 0x288) = -2;
    i32(self + 0x28C) = 0;
    i32(self + 0x2B4) = 0;
    i32(self + 0x2B8) = -2;
    i32(self + 0x2BC) = 0;
    i32(self + 0x2E4) = 0;
    i32(self + 0x2E8) = -2;
    i32(self + 0x2EC) = 0;
    i32(self + 0x314) = 0;
    i32(self + 0x318) = 0;
    i32(self + 0x31C) = 0;
    i32(self + 0x344) = 0;
    i32(self + 0x348) = 0;
    i32(self + 0x350) = 0;
    i32(self + 0x34C) = -2;
    call(f_0033EDA8, 0x2D09A8, self + 0x320, 0x200, 0x100, 5);
    i32(self + 0x36C) = -1;
    i32(self + 0x354) = -1;
    i32(self + 0x368) = -1;
    i32(self + 0x364) = -1;
    i32(self + 0x360) = -1;
    i32(self + 0x35C) = -1;
    i32(self + 0x358) = -1;
    i32(self + 0x37C) = 0;
    i32(self + 0x370) = 0;
    i32(self + 0x378) = 6;
    i32(self + 0x374) = 6;
    int32_t v39 = call(f_0012E870, 0x2D09E4, 8, 0x41BB28 /* "PKDetailOverlay" */);
    i32(self + 0x380) = call(f_002D7008, 0x2D09EC, v39);
    return ret(self);
}
DECOMP_PORT(002D0848, 0)

// DecalControlDestroy
static void decomp_002D0A10(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v42;
    int32_t v49;
    i32(self + 0x14) = 0x41C358;
    int32_t v12 = i32(self + 0x380);
    if (v12 != 0) call(f_002D1740, 0x2D0A50, v12, 3);
    int32_t v19 = i32(self + 0x37C);
    i32(self + 0x380) = 0;
    if (v19 != 0) {
        call(f_002D13B8, 0x2D0A64, v19, 3);
        i32(self + 0x37C) = 0;
    }
    int32_t i = 0;
    call(f_0033EE80, 0x2D0A74, self + 0x320);
    if (i32(self + 0x344) > 0) {
        for (;;) {
            int32_t v34 = i * 0x30;
            if (i32(v34 + self + 0x44) == 0) {
                call(f_0033F258, 0x2D0AB4, i32(v34 + self + 0x1C));
                v42 = i32(self + 0x344);
            } else {
                call(f_0033EE80, 0x2D0AA4, v34 + self + 0x20);
                v42 = i32(self + 0x344);
            }
            ++i;
            i32(v34 + self + 0x1C) = 0;
            i32(v34 + self + 0x44) = 0;
            if (i >= v42) break;
        }
    }
    if (self != -24) {
        v49 = self;
        if (self + 0x18 == self + 0x318) return tail(frame, f_001111E8, v49, b);
        int32_t v50 = self + 0x2E8;
        for (;;) {
            call(f_002D01B8, 0x2D0AEC, v50, 0);
            int32_t v56 = self + 0x18 != v50;
            v50 -= 0x30;
            if (v56 == 0) break;
        }
    }
    v49 = self;
    return tail(frame, f_001111E8, v49, b);
}
DECOMP_PORT(002D0A10, 0)

// DecalAddPicture
static void decomp_002D0B20(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    int32_t v12 = i32(self + 0x344);
    i32(self + 0x344) = v12 + 1;
    call(f_002D0448, 0x2D0B64, self + v12 * 0x30 + 0x18, 0x41BB38 /* "foo" */, c, 0);
    if (c == -2) return ret(-2);
    return tail(frame, f_002D7100, self, c);
}
DECOMP_PORT(002D0B20, 0)

// DecalOpenPalette
static void decomp_002D0B98(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + 0x31C) = c;
    i32(self + 0x318) = b;
    call(f_002D0CB0, 0x2D0BBC, self);
    i32(c + 0x64) = 1;
    return tail(frame, f_002D0DB0, self, i32(self + 0x378));
}
DECOMP_PORT(002D0B98, 0)

// DecalFillPalette
static void decomp_002D0BE0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = i32(self + 0x31C);
    int32_t v10 = i32(v9 + 0x5C);
    int32_t i = 0;
    if (v10 > 0) {
        for (;;) {
            int32_t v13 = i * 4;
            ++i;
            i32(v9 + v13 + 0x18) = 0;
            if (i >= v10) break;
        }
    }
    i32(v9 + 0x5C) = 0;
    int32_t v16 = i32(self + 0x344);
    int32_t v17 = 0;
    if (v16 > 0) {
        int32_t v19 = self + 0x18;
        for (;;) {
            if (i32(v19) != -2) {
                ++v17;
            } else {
                call(f_002D05C0, 0x2D0C60, i32(self + 0x31C), v19);
                v16 = i32(self + 0x344);
                ++v17;
            }
            v19 += 0x30;
            if (v17 >= v16) break;
        }
    }
    return tail(frame, f_002D7BC8, i32(self + 0x31C));
}
DECOMP_PORT(002D0BE0, 0)

// DecalClosePalette
static void decomp_002D0C98(void) {
    const int32_t self = arg(0);
    i32(self + 0x318) = 0;
    i32(self + 0x31C) = 0;
    i32(self + 0x348) = 0;
    return tail(f_002D0CB0, self);
}
DECOMP_PORT(002D0C98, 0)

// DecalRedraw
static void decomp_002D0CB0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v46;
    int32_t v57;
    call(f_00348C40, 0x2D0CE8, self + 0x320);
    int32_t v19 = paint_page::page();
    int32_t v20 = i32(v19 + 0x14);
    call_at(i32(v20 + 0x20), 0x2D0D00, v19, self + 0x320, v20);
    int32_t v27 = i32(self + 0x344);
    int32_t i = 0;
    if (v27 > 0) {
        int32_t v31 = self + 0x18;
        for (;;) {
            int32_t v34 = paint_kit::held_decal();
            if (i32(v31) != -2) {
                int32_t v35 = v31;
                if (v31 != v34) {
                    call(f_002D01D8, 0x2D0D34, v35, self + 0x320);
                    v27 = i32(self + 0x344);
                }
            }
            ++i;
            v31 += 0x30;
            if (i >= v27) break;
        }
    }
    int32_t v41 = i32(self + 0x37C);
    if (v41 == 0) {
        v46 = i32(self + 0x380);
    } else {
        call(f_002D1728, 0x2D0D5C, v41, self + 0x320);
        v46 = i32(self + 0x380);
    }
    call(f_002D17B8, 0x2D0D68, v46, self + 0x320);
    if (i32(self + 0x370) == 0) {
        v57 = i32(self + 0x318);
    } else {
        call(f_002D18C8, 0x2D0D80, i32(self + 0x380), self + 0x320);
        v57 = i32(self + 0x318);
    }
    return tail(frame, f_002D64A8, v57);
}
DECOMP_PORT(002D0CB0, 0)

// DecalGoToPlace
static void decomp_002D0DB0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = -2;
    if (b != -2) {
        v2 = i32(self + 0x34C);
        if (b != v2) {
            int32_t v11 = i32(self + 0x318);
            v2 = 0x34;
            if (v11 != 0) {
                int32_t v20 = b * v2 + i32(0x3D81B0);
                v2 = call(f_002B0060, 0x2D0E2C, v11, Num(to_float(i32(v20 + 0xC)) * 0.017453294f), Num(to_float(i32(v20 + 8)) * 0.017453294f), Num(f32(v20 + 0x10)), Num(f32(v20 + 0x14)), Num(f32(v20 + 0x18)));
            }
            i32(self + 0x34C) = b;
        }
    }
    return ret(v2);
}
DECOMP_PORT(002D0DB0, 0)

// DecalPreviousPlace
static void decomp_002D0E48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x374);
    int32_t v7 = i32(self + 0x378);
    int32_t v8 = i32(self + 0x34C);
    if (v6 == v7) return ret(v7);
    int32_t v14 = i32(0x3D81B0);
    int32_t v18 = v8 * 0x34 + v14;
    for (;;) {
        v18 -= 0x34;
        if (v8 != 0) {
            --v8;
        } else {
            v18 = v6 * 0x34 + v14;
            v8 = v6;
        }
        if (i32(v18 + 0x24) > 0 || i32(v18 + 0x28) > 0) {
            call(f_002D0DB0, 0x2D0EB8, self, v8);
            int32_t v30 = self;
            if (call(f_002D70E8, 0x2D0EC4, self, i32(self + 0x34C)) != 0) {
                call(f_002D11C8, 0x2D0ED4, self);
                v30 = self;
            }
            return tail(frame, f_002D0CB0, v30);
        }
    }
}
DECOMP_PORT(002D0E48, 0)

// DecalNextPlace
static void decomp_002D0EF8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x374);
    int32_t v7 = i32(self + 0x378);
    int32_t v8 = i32(self + 0x34C);
    if (v6 == v7) return ret(v7);
    int32_t v14 = i32(0x3D81B0);
    int32_t v15 = v8 * 0x34 + v14;
    int32_t v16 = v8 < v6;
    for (;;) {
        v15 += 0x34;
        if (v16 != 0) {
            ++v8;
        } else {
            v15 = v14;
            v8 = 0;
        }
        if (i32(v15 + 0x24) <= 0) {
            v16 = v8 < v6;
            if (i32(v15 + 0x28) <= 0) continue;
        }
        call(f_002D0DB0, 0x2D0F68, self, v8);
        int32_t v29 = self;
        if (call(f_002D70E8, 0x2D0F74, self, i32(self + 0x34C)) != 0) {
            call(f_002D11C8, 0x2D0F84, self);
            v29 = self;
        }
        return tail(frame, f_002D0CB0, v29);
    }
}
DECOMP_PORT(002D0EF8, 0)

// DecalHoldHere
static void decomp_002D0FA8(void) {
    const int32_t self = arg(0);
    i32(paint_kit::held_decal()) = i32(self + 0x34C);
    return tail(f_002D0CB0, self);
}
DECOMP_PORT(002D0FA8, kDiffNoResult)

// DecalDrawAll
static void decomp_002D0FC0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x2D0FE0, b);
    call(f_00342778, 0x2D0FF0, self + 0x320, 0, 0);
    return tail(frame, f_002D1918, i32(self + 0x380), b);
}
DECOMP_PORT(002D0FC0, 0)

// DecalDrawPart
static void decomp_002D1010(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    call(f_00348C40, 0x2D1050, b);
    call(f_00348CC8, 0x2D1068, b, c, d, e, f);
    call(f_00342778, 0x2D1078, self + 0x320, 0, 0);
    call(f_002D1918, 0x2D1084, i32(self + 0x380), b);
    return tail(frame, f_00348CA8, b);
}
DECOMP_PORT(002D1010, 0)

// DecalPickUpHere
static void decomp_002D10B0(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(self + 0x34C);
    paint_kit::held_decal() = i32(self + 0x348);
    i32(self + v3 * 4 + 0x354) = -1;
    i32(self + 0x348) = 0;
    return tail(f_002D0CB0, self);
}
DECOMP_PORT(002D10B0, kDiffNoResult)

// DecalPutDownHere
static void decomp_002D10E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x34C);
    if (~i32(self + v8 * 4 + 0x354) != 0) {
        call(f_00331DF0, 0x2D1120, 0x41BB40 /* "Paintkit: PlaceDecal location is occupied" */, 0x3E0000);
        v8 = i32(self + 0x34C);
    }
    int32_t v23 = i32(self + 0x350);
    i32(self + 0x348) = paint_kit::held_decal();
    i32(self + v8 * 4 + 0x354) = 1;
    paint_kit::held_decal() = 0;
    if (v23 == 0) i32(self + 0x350) = 1;
    return tail(frame, f_002D0CB0, self);
}
DECOMP_PORT(002D10E0, kDiffNoResult)

// DecalReturnToPalette
static void decomp_002D1168(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    if (i32(self + 0x348) == 0) call(f_002D11C8, 0x2D118C, self);
    call(f_002D10B0, 0x2D1194, self);
    call(f_002D7B78, 0x2D119C, self);
    call(f_002D05C0, 0x2D11AC, i32(self + 0x31C), paint_kit::held_decal());
    call(f_002D0740, 0x2D11B4, i32(self + 0x31C));
    return tail(frame, f_002D0CB0, self);
}
DECOMP_PORT(002D1168, kDiffNoResult)

// DecalFindHere
static void decomp_002D11C8(void) {
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v1 = i32(self + 0x344);
    int32_t i = 0;
    if (v1 > 0) {
        int32_t v3 = i32(self + 0x34C);
        int32_t v7 = i * 0x30;
        for (;;) {
            v12 = i * 0x30;
            if (i32(v7 + self + 0x18) == v3) {
                int32_t v17 = self + v12 + 0x18;
                i32(self + 0x348) = v17;
                return ret(v17);
            }
            ++i;
            v7 = i * 0x30;
            if (i >= v1) break;
        }
    }
    return tail(f_00331DF0, 0x41BB70 /* "No decals in panel %d" */, i32(self + 0x34C));
}
DECOMP_PORT(002D11C8, kDiffNoResult)

// DecalSetCarNumber
static void decomp_002D1220(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002D1410, 0x2D1238, i32(self + 0x37C), b);
    return tail(frame, f_002D0CB0, self);
}
DECOMP_PORT(002D1220, 0)

// DecalDrawSpray
static void decomp_002D1250(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v55;
    int32_t i = 0;
    call(f_00348C40, 0x2D12A4, self + 0x320);
    int32_t v31 = paint_page::page();
    call_at(i32(i32(v31 + 0x14) + 0x5C), 0x2D12CC, v31, self + 0x320, b, c, d, e);
    int32_t v42 = i32(self + 0x344);
    if (v42 <= 0) {
        v55 = i32(self + 0x37C);
    } else {
        int32_t v43 = self + 0x18;
        for (;;) {
            if (i32(v43) != -2) {
                int32_t v49 = v43;
                if (v43 != paint_kit::held_decal()) {
                    call(f_002D01D8, 0x2D1304, v49, self + 0x320);
                    v42 = i32(self + 0x344);
                }
            }
            ++i;
            v43 += 0x30;
            if (i >= v42) {
                v55 = i32(self + 0x37C);
                break;
            }
        }
    }
    if (v55 != 0) call(f_002D1420, 0x2D1338, v55, self + 0x320, b, c, d, e);
    call(f_002D1808, 0x2D1354, i32(self + 0x380), self + 0x320, b, c, d, e);
    if (i32(self + 0x370) != 0) call(f_002D18C8, 0x2D136C, i32(self + 0x380), self + 0x320);
    call(f_00335988, 0x2D1374, 3);
    return tail(frame, f_002D63D8, i32(self + 0x318), b, c, d, e);
}
DECOMP_PORT(002D1250, 0)

// CarNumberDecalDestroy
static void decomp_002D13B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00298B00, 0x2D13D8, i32(self + 0x28));
    int32_t v14 = call(f_0033EE80, 0x2D13E0, self + 4);
    if ((b & 1) == 0) return ret(v14);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002D13B8, kDiffNoResult)

// CarNumberDecalSetText
static void decomp_002D1410(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_003A7068, self, 0x41BB88, b);
}
DECOMP_PORT(002D1410, kDiffNoResult)

// CarNumberDecalDraw
static void decomp_002D1420(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v4 = frame.sp;
    int32_t v9 = 0x41BBA0;
    i32(frame.sp + 0x60) = c;
    i32(frame.sp + 0x64) = d;
    i32(frame.sp + 0x68) = e;
    for (;;) {
        uint64_t v39 = u64(v9 + 8);
        uint64_t v40 = u64(v9 + 0x10);
        uint64_t v41 = u64(v9 + 0x18);
        u64(v4) = u64(v9);
        u64(v4 + 8) = v39;
        u64(v4 + 0x10) = v40;
        u64(v4 + 0x18) = v41;
        v9 += 0x20;
        v4 += 0x20;
        if (v9 == 0x41BBE0) {
            uint64_t v43 = u64(v9 + 8);
            uint64_t v44 = u64(v9 + 0x10);
            int32_t v45 = i32(v9 + 0x18);
            u64(v4) = u64(v9);
            u64(v4 + 8) = v43;
            u64(v4 + 0x10) = v44;
            int32_t i = 0;
            i32(v4 + 0x18) = v45;
            int32_t v48 = i32(self + 0x28);
            i32(frame.sp + 0x6C) = i32(paint_page::page() + 0x18);
            int32_t v50 = call(f_0029B2C8, 0x2D1580, v48);
            Num r61 = call_f(f_0029B2D0, 0x2D15A0, i32(self + 0x28), self, Num(1.0f));
            int32_t v62 = i32(frame.sp);
            Num r64 = f32(frame.sp + 4);
            Num r65 = f32(frame.sp + 8);
            if (v62 > 0) {
                int32_t v67 = frame.sp + 0xC;
                for (;;) {
                    int32_t v70 = i32(v67 + 8);
                    int32_t v71 = i32(v67 + 0xC);
                    int32_t v73 = i32(v67);
                    Num r81 = to_float(i32(v67 + 4)) / to_float(v50) * r65;
                    if (call(f_002D62A0, 0x2D1600, i32(frame.sp + 0x60), i32(frame.sp + 0x64), i32(frame.sp + 0x68), f, v70, v71, v70 + 0x80, v71 + 0x80) != 0) {
                        call(f_00348C40, 0x2D1610, self + 4);
                        call(f_0033F330, 0x2D1618, 0);
                        int32_t v95 = 0;
                        int32_t v97 = 0;
                        if (v73 == 2) v95 = 0x80 - to_int(to_float(i32(v67 + 4)) * r64 * r65);
                        int32_t v104 = i32(self + 0x28);
                        if ((v73 & 1) != 0) v97 = 0x80 - to_int(r61 * r81);
                        call(f_0029A698, 0x2D167C, self + 4, v104, v97, v95, i32(frame.sp + 0x6C), self, r81, Num(r64 * r81));
                        if (v73 > 0) call(f_002D3B30, 0x2D1690, v73, self + 4);
                        call(f_00348C40, 0x2D1698, b);
                        call(f_00348CC8, 0x2D16B0, b, i32(frame.sp + 0x60), i32(frame.sp + 0x64), i32(frame.sp + 0x68), f);
                        call(f_00342830, 0x2D16C0, self + 4, i32(v67 + 8), i32(v67 + 0xC));
                        call(f_00348CA8, 0x2D16C8, b);
                    }
                    ++i;
                    v62 = i < i32(frame.sp);
                    v67 += 0x10;
                    if (v62 == 0) break;
                }
            }
            return ret(v62);
        }
    }
}
DECOMP_PORT(002D1420, kDiffNoResult)

// CarNumberDecalDrawWhole
static void decomp_002D1728(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002D1420, self, b, 0, 0, 0x200, 0x100);
}
DECOMP_PORT(002D1728, kDiffNoResult)

// PaintDetailDestroy
static void decomp_002D1740(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) {
        call(f_0033F258, 0x2D1768, v7);
        i32(self) = 0;
    }
    int32_t v13 = i32(self + 4);
    int32_t v14 = b & 1;
    if (v13 != 0) {
        call(f_0033F258, 0x2D1780, v13);
        i32(self + 4) = 0;
        v14 = b & 1;
    }
    if (v14 == 0) return ret(v14);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002D1740, kDiffNoResult)

// PaintDetailDraw
static void decomp_002D17B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = i32(self);
    if (v6 == 0) return ret(v6);
    call(f_00348C40, 0x2D17DC, b);
    return tail(frame, f_00342830, i32(self), 0, 0);
}
DECOMP_PORT(002D17B8, kDiffNoResult)

// PaintDetailDrawPart
static void decomp_002D1808(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v19 = i32(self);
    if (v19 == 0) return ret(v19);
    call(f_00348C40, 0x2D1850, b);
    call(f_00348CC8, 0x2D1868, b, c, d, e, f);
    call(f_00342830, 0x2D1878, i32(self), 0, 0);
    return tail(frame, f_00348CA8, b);
}
DECOMP_PORT(002D1808, kDiffNoResult)

// PaintDetailDrawSecond
static void decomp_002D18C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = i32(self + 4);
    if (v6 == 0) return ret(v6);
    call(f_00348C40, 0x2D18EC, b);
    return tail(frame, f_00342830, i32(self + 4), 0, 0);
}
DECOMP_PORT(002D18C8, kDiffNoResult)

// PaintDetailMask
static void decomp_002D1918(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = i32(self);
    if (v6 == 0) return ret(v6);
    call(f_00348C40, 0x2D193C, b);
    return tail(frame, f_003432C0, i32(self));
}
DECOMP_PORT(002D1918, 0)

// SprayControlInit
static void decomp_002D1960(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    page::holder(self) = 0;
    spray_control::size_choice(self) = 0;
    page::kind(self) = 0x41C2D8;
    spray_control::x(self) = 0.0f;
    spray_control::y(self) = 0.0f;
    call(f_0033EDA8, 0x2D19B4, self + 0x24, 0x200, 0x100, 5);
    call(f_00348C40, 0x2D19BC, self + 0x24);
    call(f_0033F330, 0x2D19C4, 0);
    spray_control::is_pressed(self) = 0;
    spray_control::unknown_4C(self) = 0;
    spray_control::was_released(self) = 0;
    spray_control::is_unchanged(self) = 1;
    i32(self + 0x5C) = 0;
    spray_control::speed_up(self) = 1.0f;
    call(f_0033EDA8, 0x2D19F8, self + 0x78, 0x10, 0x10, 5);
    spray_control::colour_count(self) = 0;
    spray_control::colour(self) = 0;
    spray_control::next_replaced(self) = 0;
    spray_control::changed_bottom(self) = 0;
    spray_control::changed_top(self) = 0;
    spray_control::changed_right(self) = 0;
    spray_control::changed_left(self) = 0;
    spray_control::marked_x(self) = -1.0f;
    spray_control::radius(self) = 4;
    spray_control::marked_y(self) = -1.0f;
    int32_t v43 = call(f_00355290, 0x2D1A3C, 0x41B6E8 /* "spraypic.tex" */, 0);
    spray_control::picture(self) = v43;
    if ((uint32_t)(v43 + 2) < (uint32_t)2) call(f_00331E48, 0x2D1A58, 0x41B6F8 /* "Paintkit: SprayControl: missing spray picture texture" */);
    spray_control::picks_size(self) = 1;
    spray_control::is_done(self) = 0;
    spray_control::left_arrow(self) = call(f_00349078, 0x2D1A6C, 0x41B730 /* "arrow7.img" */);
    spray_control::right_arrow(self) = call(f_00349078, 0x2D1A7C, 0x41B740 /* "arrow8.img" */);
    return ret(self);
}
DECOMP_PORT(002D1960, 0)

// SprayControlDestroy
static void decomp_002D1AA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x41C2D8;
    int32_t v9 = spray_control::left_arrow(self);
    if (v9 != 0) call(f_00349288, 0x2D1AD4, v9);
    int32_t v15 = spray_control::right_arrow(self);
    spray_control::left_arrow(self) = 0;
    if (v15 != 0) call(f_00349288, 0x2D1AE8, v15);
    spray_control::right_arrow(self) = 0;
    call(f_00351320, 0x2D1AF4, spray_control::picture(self));
    spray_control::picture(self) = -1;
    call(f_0033EE80, 0x2D1B04, self + 0x78);
    call(f_0033EE80, 0x2D1B0C, self + 0x24);
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002D1AA0, 0)

// SprayControlSetSize
static void decomp_002D1B28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    spray_control::size_choice(self) = b;
    return tail(f_002D68D8, self);
}
DECOMP_PORT(002D1B28, 0)

// SprayControlSpray
static void decomp_002D1B30(void) {
    const int32_t self = arg(0);
    return tail(f_002D2650, self, 0);
}
DECOMP_PORT(002D1B30, 0)

// SprayControlDrawOnCanvas
static void decomp_002D1B38(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x2D1B50, b);
    return tail(frame, f_00342830, self + 0x24, 0, 0);
}
DECOMP_PORT(002D1B38, 0)

// SprayControlDraw
static void decomp_002D1B70(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    int32_t v17 = paint_page::step(paint_page::page()) ^ 3;
    if (v17 == 0) {
        int32_t v20 = spray_control::picture(self);
        v17 = -2;
        if (v20 != -1 && v20 != -2) {
            call(f_002979A8, 0x2D1BEC, frame.sp + 0x90, frame.sp + 0x94, page::left(self), page::top(self));
            Num r54 = f32(frame.sp + 0x90) + to_float(page::width(self)) * 0.5f;
            Num r55 = f32(frame.sp + 0x94) - to_float(page::height(self)) * 0.5f;
            Num r59 = max(0.0f, min((to_float(spray_control::radius(self)) - 1.0f) / 6.0f, 1.0f)) * 15.0f + 5.0f;
            Num r60 = r55 - r59;
            Num r61 = r54 - r59;
            Num r62 = r55 + r59;
            Num r63 = r54 + r59;
            int32_t v64 = call(f_002D6AB0, 0x2D1C70, self);
            int32_t v68 = call(f_00297A00, 0x2D1C78, v64);
            int32_t v72 = call(f_00294D40, 0x2D1C80);
            call(f_0034F928, 0x2D1C8C, spray_control::picture(self), v72);
            call(f_00297298, 0x2D1CAC, frame.sp, v68, r61, r62, Num(0.0f), Num(0.0f), Num(0.0f));
            call(f_00297298, 0x2D1CCC, frame.sp + 0x20, v68, r63, r62, Num(0.0f), Num(1.0f), Num(0.0f));
            call(f_00297298, 0x2D1CEC, frame.sp + 0x40, v68, r61, r60, Num(0.0f), Num(0.0f), Num(1.0f));
            call(f_00297298, 0x2D1D0C, frame.sp + 0x60, v68, r63, r60, Num(0.0f), Num(1.0f), Num(1.0f));
            int32_t v126 = i32(0x41B758);
            u64(frame.sp + 0x80) = u64(0x41B750);
            i32(frame.sp + 0x88) = v126;
            call(f_0034DB70, 0x2D1D48, frame.sp, kKeep, frame.sp + 0x80, 6);
            call(f_0034F888, 0x2D1D50);
            v17 = spray_control::picks_size(self);
            if (v17 != 0) {
                int32_t v135 = spray_control::left_arrow(self);
                if (v135 != 0) {
                    v17 = spray_control::right_arrow(self);
                    if (v17 != 0) {
                        Num r142 = r55 + 7.5f;
                        call(f_0034A0C8, 0x2D1DA0, v135, 0, Num(r54 - 35.0f), r142, Num(0.0f), Num(15.0f), Num(15.0f));
                        v17 = call(f_0034A0C8, 0x2D1DC8, spray_control::right_arrow(self), 0, Num(r54 + 20.0f), r142, Num(0.0f), Num(15.0f), Num(15.0f));
                    }
                }
            }
        }
    }
    return ret(v17);
}
DECOMP_PORT(002D1B70, 0)

// SprayControlKeyDown
static void decomp_002D1E00(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v21;
    int32_t v35;
    int32_t v36;
    int32_t v8 = paint_page::page();
    int32_t v12 = b & 0xFFFF;
    if (paint_page::step(v8) != 3) {
        v21 = 0;
    } else {
        if (spray_control::picks_size(self) == 0) {
            if (v12 == 0x125) {
                call(f_002D29A0, 0x2D1F70, self, 4);
            } else if (v12 >= 0x126) {
                if (v12 == 0x127) {
                    call(f_002D29A0, 0x2D1F84, self, 5);
                } else if (v12 < 0x127) {
                    call(f_002D29A0, 0x2D1F4C, self, 2);
                } else {
                    v21 = 0;
                    if (v12 != 0x128) return ret(v21);
                    call(f_002D29A0, 0x2D1F5C, self, 3);
                }
            } else if (v12 == 0x1B) {
                spray_control::picks_size(self) = 1;
                call(f_002CF130, 0x2D1F98, v8);
            } else if (v12 >= 0x1C) {
                v21 = 0;
                if (v12 != 0x20) return ret(v21);
                i32(self + 0x5C) = 0;
            } else {
                v21 = 0;
                if (v12 != 0xD) return ret(v21);
                spray_control::is_done(self) = 1;
                i32(self + 0x5C) = 1;
            }
            call(f_002D2570, 0x2D1FBC, self);
            v21 = 1;
        } else {
            if (v12 == 0x1B) {
                call(f_002D2650, 0x2D1EBC, self, 1);
                call(f_002CE928, 0x2D1EC4, paint_page::page());
                call(f_002CE638, 0x2D1ECC, paint_page::page());
                v21 = 1;
            } else {
                if (v12 >= 0x1C) {
                    if (v12 == 0x125) {
                        v35 = self;
                        v36 = -1;
                    } else {
                        v21 = 0;
                        if (v12 != 0x127) return ret(v21);
                        v35 = self;
                        v36 = 1;
                    }
                    call(f_002D6C78, 0x2D1E90, v35, v36);
                    v21 = 1;
                } else {
                    v21 = 0;
                    if (v12 == 0xD) {
                        spray_control::picks_size(self) = 0;
                        call(f_002CE938, 0x2D1EA0, v8, v12);
                        call(f_002CF130, 0x2D1EA8, paint_page::page());
                        v21 = 1;
                    }
                }
            }
        }
    }
    return ret(v21);
}
DECOMP_PORT(002D1E00, 0)

// SprayControlUpdate
static void decomp_002D1FE0(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v10;
    int32_t v13;
    int32_t v21;
    int32_t v25;
    int32_t v30;
    Num r33;
    Num r55;
    Num r58;
    int32_t v61;
    int32_t v64;
    Num r67;
    Num r68;
    Num r71;
    Num r72;
    Num r81;
    Num r84;
    int32_t v89;
    Num r92;
    Num r93;
    Num r96;
    Num r97;
    Num r117;
    int32_t v137;
    int32_t v139;
    int32_t v148;
    int32_t v174;
    int32_t v176;
    int32_t v177;
    int32_t v185;
    int32_t v193;
    int32_t v194;
    int32_t v195;
    int32_t v196;
    int32_t v202;
    v8 = paint_page::page();
    v10 = i32(v8 + 0xE0) ^ 3;
    if (v10 != 0) {
        spray_control::was_released(self) = 0;
    } else {
        v13 = i32(v8 + 0xF8);
        spray_control::is_pressed(self) = 0;
        v21 = 0;
        call_at(i32(i32(v13 + 0x1E8) + 0x1C), 0x2D2038, v13, frame.sp + 0xC4, frame.sp + 0xC8, frame.sp + 0xCC, frame.sp + 0xD0);
        v25 = call(f_0033C2C8, 0x2D2040);
        v30 = call(f_003353E8, 0x2D204C, frame.sp, v25);
        r33 = f32(frame.sp + 0x10);
        if (v30 != 0) {
            if (!(-0.95f < r33)) {
                spray_control::was_released(self) = 1;
            } else {
                spray_control::is_pressed(self) = 1;
                spray_control::speed_up(self) = 1.0f;
                v21 = to_int(max(0.0f, min((r33 - -1.0f) / 2.0f, 1.0f)) * 255.0f) & 0xFF;
            }
            r55 = f32(frame.sp);
            r58 = 0.235f;
            v61 = 0;
            if (0.235f < abs(r55)) {
                v64 = spray_control::is_pressed(self);
                if (0.0f < r55) r58 = -0.235f;
                r67 = r55 + r58;
                r68 = spray_control::speed_up(self);
                r71 = 0.65f;
                r72 = spray_control::x(self);
                if (v64 != 0) r71 = 0.5f;
                spray_control::x(self) = r72 + r68 * (r67 * r71);
                if (0.75f < abs(r55)) v61 = 1;
            }
            r81 = f32(frame.sp + 4);
            r84 = 0.235f;
            if (0.235f < abs(r81)) {
                v89 = spray_control::is_pressed(self);
                if (0.0f < r81) r84 = -0.235f;
                r92 = r81 + r84;
                r93 = spray_control::speed_up(self);
                r96 = 0.65f;
                r97 = spray_control::y(self);
                if (v89 != 0) r96 = 0.5f;
                spray_control::y(self) = r97 + r93 * (r92 * r96);
                if (0.75f < abs(r81)) v61 = 1;
            }
            call(f_002D2570, 0x2D2218, self);
            if (v61 == 0) {
                r117 = 1.0f;
            } else {
                r117 = min(spray_control::speed_up(self) + 0.015f, 3.0f);
            }
            spray_control::speed_up(self) = r117;
        }
        call(f_002D2650, 0x2D2264, self, 1);
        if (spray_control::is_pressed(self) == 0) {
            spray_control::unknown_4C(self) = 0;
        } else {
            if (spray_control::was_released(self) != 0) {
                call(f_002D2B10, 0x2D228C, self, frame.sp + 0xD4, frame.sp + 0xD8);
                call(f_00348C40, 0x2D2294, self + 0x24);
                v137 = i32(frame.sp + 0xC4);
                v139 = i32(frame.sp + 0xC8);
                call(f_00348CC8, 0x2D22B4, self + 0x24, v137, v139, v137 + i32(frame.sp + 0xCC), v139 + i32(frame.sp + 0xD0));
                v148 = call(f_002D6A88, 0x2D22BC, self);
                call(f_00297B40, 0x2D22D4, v148, frame.sp + 0xC0, frame.sp + 0xC1, frame.sp + 0xC2, frame.sp + 0xC3);
                call(f_00340A30, 0x2D2308, i32(frame.sp + 0xD4), i32(frame.sp + 0xD8), (v21 << 0x18) | u8(frame.sp + 0xC3) | ((u8(frame.sp + 0xC2) * 0x100) | (u8(frame.sp + 0xC1) << 0x10)), spray_control::radius(self));
                v174 = spray_control::radius(self);
                v176 = i32(frame.sp + 0xD4);
                v177 = i32(frame.sp + 0xD8);
                call(f_002D6960, 0x2D232C, self, v176 - v174, v177 - v174, v176 + v174, v177 + v174);
                v185 = spray_control::unknown_4C(self);
                spray_control::is_unchanged(self) = 0;
                if (v185 <= 0) {
                    spray_control::unknown_4C(self) = v185 + 1;
                    goto L2D2348;
                }
            }
            spray_control::unknown_4C(self) = 0;
        }
L2D2348:
        call(f_002D2650, 0x2D2354, self, 2);
        v193 = spray_control::changed_bottom(self);
        v194 = spray_control::changed_left(self);
        v195 = spray_control::changed_top(self);
        v196 = spray_control::changed_right(self);
        call(f_002CF138, 0x2D236C, paint_page::page());
        v202 = paint_kit::decals();
        v10 = call_at(i32(i32(v202 + 0x14) + 0x60), 0x2D2390, v202, v194, v195, v196, v193);
    }
    return ret(v10);
}
DECOMP_PORT(002D1FE0, 0)

// SprayControlSetColour
static void decomp_002D23B8(void) {
    const int32_t self = arg(0);
    return tail(f_002D6AF8, self, paint_page::base_colour(paint_page::page()));
}
DECOMP_PORT(002D23B8, 0)

// SprayControlClear
static void decomp_002D23C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    call(f_00348C40, 0x2D23D8, self + 0x24);
    return tail(frame, f_0033F330, 0);
}
DECOMP_PORT(002D23C8, 0)

// SprayControlColourAt
static void decomp_002D23E8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12;
    if (b >= spray_control::colour_count(self)) {
        i32(frame.sp + 0x40) = (int32_t)0xFF0000FFu;
        i32(frame.sp + 0x44) = (int32_t)0xFF00FF00u;
        i32(frame.sp + 0x48) = (int32_t)0xFF00FFFFu;
        i32(frame.sp + 0x4C) = (int32_t)0xFFFF0000u;
        i32(frame.sp + 0x50) = -65281;
        i32(frame.sp + 0x54) = -256;
        i32(frame.sp + 0x58) = -1;
        i32(frame.sp + 0x5C) = (int32_t)0xFF000000u;
        i32(frame.sp + 0x60) = (int32_t)0xFF000080u;
        i32(frame.sp + 0x64) = (int32_t)0xFF008000u;
        i32(frame.sp + 0x68) = (int32_t)0xFF008080u;
        i32(frame.sp + 0x6C) = (int32_t)0xFF800000u;
        i32(frame.sp + 0x70) = (int32_t)0xFF800080u;
        i32(frame.sp + 0x74) = (int32_t)0xFF808000u;
        i32(frame.sp + 0x78) = (int32_t)0xFF808080u;
        i32(frame.sp + 0x7C) = (int32_t)0xFF404040u;
        u64(frame.sp) = u64(frame.sp + 0x40);
        u64(frame.sp + 8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
        u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
        u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
        u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
        u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
        u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
        v12 = i32(frame.sp + b * 4);
    } else {
        v12 = i32(self + b * 4 + 0xA0);
    }
    return ret(v12);
}
DECOMP_PORT(002D23E8, 0)

// SprayControlCentre
static void decomp_002D2570(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v33;
    int32_t v12;
    int32_t v21;
    int32_t v22;
    int32_t v26;
    v12 = paint_page::car_view(paint_page::page());
    call_at(i32(i32(v12 + 0x1E8) + 0x1C), 0x2D25AC, v12, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    v21 = paint_page::car_view(paint_page::page());
    v22 = i32(v21 + 0x1E8);
    v26 = call_at(i32(v22 + 0x20), 0x2D25C4, v21, frame.sp + 0x10, v22);
    if (v26 != 0) {
        v32 = i32(frame.sp + 0xC);
        if (v26 != 2) {
            v33 = i32(frame.sp + 8);
            goto L2D25E8;
        }
    }
    v32 = i32(frame.sp + 8);
    v33 = i32(frame.sp + 0xC);
L2D25E8:
    spray_control::x(self) = max(0.0f, min(spray_control::x(self), to_float(v32) - 0.5f));
    spray_control::y(self) = max(0.0f, min(spray_control::y(self), to_float(v33) - 0.5f));
    return ret(v32);
}
DECOMP_PORT(002D2570, 0)

// SprayControlSprayAt
static void decomp_002D2650(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v35;
    int32_t v15 = spray_control::radius(self);
    int32_t v17 = 1 >= v15 ? 2 : v15;
    if (b == 0 && abs(spray_control::marked_x(self) - spray_control::x(self)) <= 1.1920929e-07f && abs(spray_control::marked_y(self) - spray_control::y(self)) <= 1.1920929e-07f) {
        v35 = 1;
    } else {
        int32_t v45 = paint_page::car_view(paint_page::page());
        call_at(i32(i32(v45 + 0x1E8) + 0x1C), 0x2D271C, v45, frame.sp + 4, frame.sp + 8, frame.sp + 0xC, frame.sp + 0x10);
        int32_t v53 = i32(frame.sp + 4);
        int32_t v55 = i32(frame.sp + 8);
        call(f_00348CC8, 0x2D273C, self + 0x24, v53, v55, v53 + i32(frame.sp + 0xC), v55 + i32(frame.sp + 0x10));
        if (b == 1) {
            int32_t v65 = spray_control::under_left(self);
            int32_t v66 = spray_control::under_top(self);
            int32_t v72 = spray_control::under_right(self) - v65;
            int32_t v74 = spray_control::under_bottom(self) - v66;
            call(f_00341258, 0x2D2780, self + 0x78, 0, 0, v72, v74, self + 0x24, v65, v66);
            int32_t v90 = spray_control::under_left(self);
            int32_t v94 = to_int(spray_control::y(self) + 0.5f);
            int32_t v95 = spray_control::under_top(self);
            int32_t v97 = i32(frame.sp + 4) + to_int(spray_control::x(self) + 0.5f);
            int32_t v98 = i32(frame.sp + 8) + v94;
            spray_control::changed_right(self) = v97;
            spray_control::changed_bottom(self) = v98;
            spray_control::changed_left(self) = v97;
            spray_control::changed_top(self) = v98;
            call(f_002D6960, 0x2D27E0, self, v90, v95, v90 + v72, v95 + v74, v94);
        }
        v35 = 2;
        if (b == 0 || b == 2) {
            call(f_002D2B10, 0x2D2800, self, frame.sp + 0x14, frame.sp + 0x18);
            int32_t v110 = i32(frame.sp + 0x14);
            int32_t v112 = i32(frame.sp + 0x18);
            int32_t v115 = v110 + v17;
            int32_t v117 = v112 + v17;
            int32_t v119 = v110 - v17;
            int32_t v122 = i32(frame.sp + 4) + i32(frame.sp + 0xC);
            int32_t v123 = v112 - v17;
            int32_t v124 = i32(frame.sp + 8) + i32(frame.sp + 0x10);
            int32_t v128 = v122 < v115 ? v122 : v115;
            int32_t v129 = v124 < v117 ? v124 : v117;
            int32_t v130 = -1 >= v119 ? 0 : v119;
            int32_t v131 = -1 >= v123 ? 0 : v123;
            spray_control::under_right(self) = v128;
            spray_control::under_left(self) = v130;
            spray_control::under_top(self) = v131;
            spray_control::under_bottom(self) = v129;
            call(f_00341258, 0x2D2888, self + 0x24, v130, v131, v128, v129, self + 0x78, 0, 0);
            v35 = 2;
            spray_control::marked_x(self) = spray_control::x(self);
            spray_control::marked_y(self) = spray_control::y(self);
            if (b == 2) {
                call(f_002D2B10, 0x2D28B0, self, frame.sp + 0x1C, frame.sp + 0x20);
                call(f_00348C40, 0x2D28B8, self + 0x24);
                int32_t v154 = i32(frame.sp + 0x1C);
                int32_t v156 = i32(frame.sp + 0x20);
                call(f_0033FED0, 0x2D28DC, v154 - 2, v156 - 2, v154 + 2, v156 + 2, colours::black());
                int32_t v166 = call(f_002D6AB0, 0x2D28E4, self);
                call(f_00297B40, 0x2D28FC, v166, frame.sp, frame.sp + 1, frame.sp + 2, frame.sp + 3);
                uint64_t v179 = ((uint64_t)(int64_t)u8(frame.sp + 3) >> 3);
                int32_t v180 = u8(frame.sp + 2);
                uint64_t v182 = ((uint64_t)(int64_t)u8(frame.sp + 1) >> 3);
                int32_t v191 = i32(frame.sp + 0x1C);
                int32_t v193 = i32(frame.sp + 0x20);
                call(f_0033FED0, 0x2D295C, v191 - 1, v193 - 1, v191 + 1, v193 + 1, v182 | (uint64_t)((int64_t)v179 << 0x1B) | ((uint64_t)((int64_t)v182 << 0x10) | (uint64_t)((int64_t)v179 << 0xA)) | ((uint64_t)((int64_t)((uint64_t)(int64_t)v180 >> 3) << 5) | (uint64_t)((int64_t)((uint64_t)(int64_t)v180 >> 2) << 0x15)));
                int32_t v203 = i32(frame.sp + 0x1C);
                int32_t v205 = i32(frame.sp + 0x20);
                v35 = call(f_002D6960, 0x2D297C, self, v203 - 2, v205 - 2, v203 + 2, v205 + 2);
            }
        }
    }
    return ret(v35);
}
DECOMP_PORT(002D2650, 0)

// SprayControlMoveTurned
static void decomp_002D29A0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002D2650, 0x2D29D8, self, 1);
    int32_t v23 = paint_page::car_view(paint_page::page());
    call_at(i32(i32(v23 + 0x1E8) + 0x1C), 0x2D29FC, v23, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v31 = i32(frame.sp);
    int32_t v32 = i32(frame.sp + 4);
    int32_t v33 = i32(frame.sp + 8);
    int32_t v34 = i32(frame.sp + 0xC);
    call(f_002CF138, 0x2D2A1C, paint_page::page());
    int32_t v43 = paint_kit::decals();
    call_at(i32(i32(v43 + 0x14) + 0x60), 0x2D2A40, v43, v31, v32, v31 + v33, v32 + v34);
    if ((uint32_t)b >= (uint32_t)6) {
        call(f_00331DF0, 0x2D2AD4, 0x41B778 /* "PK: SprayControl: Invalid direction %d" */, b);
    } else if (b == 1) {
        call(f_002CEFA0, 0x2D2A7C, paint_page::page());
    } else if (b == 2) {
        call(f_002CEFF0, 0x2D2A8C, paint_page::page());
    } else if (b == 3) {
        call(f_002CF040, 0x2D2A9C, paint_page::page());
    } else if (b == 4) {
        call(f_002CF090, 0x2D2AAC, paint_page::page());
    } else if (b == 5) {
        call(f_002CF0E0, 0x2D2ABC, paint_page::page());
    } else {
        call(f_002CEF50, 0x2D2A6C, paint_page::page());
    }
    call(f_002D68D8, 0x2D2ADC, self);
    return ret(call(f_002D2650, 0x2D2AE8, self, 0));
}
DECOMP_PORT(002D29A0, kDiffNoResult)

// SprayControlToCar
static void decomp_002D2B10(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v32;
    int32_t v41;
    int32_t v59;
    Num r78;
    Num r47;
    Num r79;
    int32_t v18;
    int32_t v82;
    int32_t v27;
    int32_t v28;
    v18 = paint_page::car_view(paint_page::page());
    call_at(i32(i32(v18 + 0x1E8) + 0x1C), 0x2D2B5C, v18, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    v27 = paint_page::car_view(paint_page::page());
    v28 = i32(v27 + 0x1E8);
    v32 = call_at(i32(v28 + 0x20), 0x2D2B74, v27, frame.sp + 0x10, v28);
    if (v32 != 1) {
        if (v32 >= 2) {
            if (v32 == 2) {
                v82 = i32(frame.sp + 8);
                if (i32(frame.sp + 0x10) == 0) {
                    f32(b) = bits(to_int(to_float(i32(frame.sp)) + (to_float(v82) - spray_control::x(self)) + 0.5f));
                    v41 = i32(frame.sp + 0xC);
                } else {
                    f32(b) = bits(to_int(to_float(i32(frame.sp)) + spray_control::x(self) + 0.5f));
                    v41 = i32(frame.sp + 0xC);
                }
                f32(c) = bits(to_int(to_float(i32(frame.sp + 4)) + (to_float(v41) - spray_control::y(self)) + 0.5f));
                return ret(v41);
            }
            v59 = i32(frame.sp + 8);
            if (v32 == 3) {
                v41 = i32(frame.sp + 4);
                r78 = to_float(v41) + spray_control::x(self) + 0.5f;
                r79 = to_float(i32(frame.sp)) + (to_float(v59) - spray_control::y(self)) + 0.5f;
                goto L2D2D54;
            }
            i32(c) = 0;
        } else {
            v41 = i32(frame.sp + 4);
            if (v32 == 0) {
                r47 = spray_control::y(self);
                f32(b) = bits(to_int(to_float(i32(frame.sp)) + spray_control::x(self) + 0.5f));
                f32(c) = bits(to_int(to_float(v41) + r47 + 0.5f));
                return ret(v41);
            }
            i32(c) = 0;
        }
        i32(b) = 0;
        v41 = call(f_00331DF0, 0x2D2D7C, 0x41B7A0 /* "Paintkit: SprayControl: rot %d not supported" */, v32);
        return ret(v41);
    }
    v41 = i32(frame.sp + 4);
    r79 = to_float(i32(frame.sp)) + spray_control::y(self) + 0.5f;
    r78 = to_float(v41) + (to_float(i32(frame.sp + 0xC)) - spray_control::x(self)) + 0.5f;
L2D2D54:
    f32(b) = bits(to_int(r79));
    f32(c) = bits(to_int(r78));
    return ret(v41);
}
DECOMP_PORT(002D2B10, kDiffNoResult)

// CarLocationControlDestroy
static void decomp_002D2D98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x1E8) = 0x41C2A0;
    if ((b & 1) == 0) return ret(0x41C2A0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002D2D98, 0)

// CarLocationNext
static void decomp_002D2DC0(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x16C);
    i32(self + 0x16C) = v1 + 1;
    if (v1 + 1 >= 7) i32(self + 0x16C) = 0;
    return tail(f_002D2E28, self);
}
DECOMP_PORT(002D2DC0, 0)

// CarLocationPrevious
static void decomp_002D2DE0(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x16C);
    i32(self + 0x16C) = v1 - 1;
    if (v1 - 1 < 0) i32(self + 0x16C) = 6;
    return tail(f_002D2E28, self);
}
DECOMP_PORT(002D2DE0, 0)

// CarLocationRefresh
static void decomp_002D2E00(void) {
    const int32_t self = arg(0);
    return tail(f_002D2E28, self);
}
DECOMP_PORT(002D2E00, 0)

// CarLocationLeft
static void decomp_002D2E08(void) {
    const int32_t self = arg(0);
    return tail(f_002D31B8, self, 0);
}
DECOMP_PORT(002D2E08, 0)

// CarLocationRight
static void decomp_002D2E10(void) {
    const int32_t self = arg(0);
    return tail(f_002D31B8, self, 1);
}
DECOMP_PORT(002D2E10, 0)

// CarLocationUp
static void decomp_002D2E18(void) {
    const int32_t self = arg(0);
    return tail(f_002D31B8, self, 2);
}
DECOMP_PORT(002D2E18, 0)

// CarLocationDown
static void decomp_002D2E20(void) {
    const int32_t self = arg(0);
    return tail(f_002D31B8, self, 3);
}
DECOMP_PORT(002D2E20, 0)

// CarLocationTurnCamera
static void decomp_002D2E28(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x170);
    if (v6 == 0) return ret(v6);
    int32_t v8 = call(f_002D6730, 0x2D2E4C, self);
    return tail(frame, f_002B0060, i32(self + 0x170), Num(f32(v8 + 0x1C)), Num(f32(v8 + 0x18)), Num(f32(v8 + 0x20)), Num(f32(v8 + 0x24)), Num(f32(v8 + 0x28)));
}
DECOMP_PORT(002D2E28, 0)

// CarLocationCheckAll
static void decomp_002D2E80(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v16;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v23;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v32;
    int32_t v46;
    int32_t v51;
    int32_t v52;
    int32_t v54;
    int32_t v58;
    int32_t v65;
    int32_t v67;
    int32_t v68;
    int32_t v75;
    int32_t v77;
    int32_t v80;
    int32_t v89;
    v9 = 0;
    v16 = i32(self + 0x16C);
    v19 = 0;
    for (;;) {
        v20 = v9 + 1;
        i32(self + 0x16C) = v9;
        v21 = v20;
        v23 = v19 + self;
        if (v20 < 7) {
            v28 = v20 * 0x34 + self;
            for (;;) {
                i32(self + 0x16C) = v21;
                v29 = i32(v23);
                v30 = i32(v23 + 4);
                v31 = i32(v28);
                v32 = i32(v28 + 4);
                if (call(f_002D62A0, 0x2D2F20, v29, v30, v29 + i32(v23 + 8), v30 + i32(v23 + 0xC), v31, v32, v31 + i32(v28 + 8), v32 + i32(v28 + 0xC)) != 0) {
                    v46 = i32(v28);
                    i32(frame.sp) = i32(v28 + 4);
                    v51 = i32(v23);
                    v52 = i32(v23 + 4);
                    v54 = i32(v23 + 8);
                    i32(frame.sp + 8) = v46 + i32(v28 + 8);
                    v58 = i32(v23 + 0xC);
                    i32(frame.sp + 0x10) = i32(v28 + 4) + i32(v28 + 0xC);
                    call(f_00331DF0, 0x2D2F78, 0x41BCB0 /* "Paintkit: Locations overlap (loc: %d: (%d,%d), (%d,%d) and l" */, v9, v51, v52, v51 + v54, v52 + v58, v21, v46);
                }
                ++v21;
                v28 += 0x34;
                if (v21 >= 7) break;
            }
        }
        v65 = i32(v23 + 8);
        if (v65 > 0) {
            v67 = i32(v23 + 0xC);
            if (v67 > 0) {
                v68 = i32(v23);
                goto L2D2FC0;
            }
        }
        call(f_00331DF0, 0x2D2FB4, 0x41BD08 /* "Paintkit: Location %d invalid wid (%d) or hit (%d)" */, v9, v65, i32(v23 + 0xC));
        v65 = i32(v23 + 8);
        v67 = i32(v23 + 0xC);
        v68 = i32(v23);
L2D2FC0:
        v75 = v68 + v65;
        v77 = i32(v23 + 4);
        if (v75 >= 0x200) {
            v80 = v77 + v67;
        } else {
            if (v77 + v67 < 0x100) {
                v9 = v20;
                goto L2D3008;
            }
            v80 = v77 + v67;
        }
        call(f_00331DF0, 0x2D3004, 0x41BD40 /* "Paintkit: Location %d too large (x2=%d, y2=%d, larger than %" */, v9, v75, v80, 0x200, 0x100);
        v9 = v20;
L2D3008:
        v89 = v9 < 7;
        v19 = v9 * 0x34;
        if (v89 == 0) {
            i32(self + 0x16C) = v16;
            return ret(v89);
        }
    }
}
DECOMP_PORT(002D2E80, 0)

// CarLocationClearNeighbours
static void decomp_002D3048(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t i = 0;
    int32_t v9 = 0;
    for (;;) {
        int32_t v10 = v9 + self + 0x174;
        i32(v10 + 0xC) = 8;
        i32(v10) = 8;
        i32(v10 + 8) = 8;
        i32(v10 + 4) = 8;
        ++i;
        v9 = i * 0x10;
        if (i >= 7) {
            call(f_002D6650, 0x2D30A4, self, 0, 0, 5, 3);
            call(f_002D6650, 0x2D30BC, self, 0, 2, 3, 3);
            call(f_002D6650, 0x2D30D4, self, 0, 3, 4, 2);
            call(f_002D6650, 0x2D30EC, self, 5, 1, 3, 0);
            call(f_002D6650, 0x2D3104, self, 5, 0, 4, 0);
            call(f_002D6650, 0x2D311C, self, 5, 2, 6, 0);
            call(f_002D6650, 0x2D3134, self, 3, 2, 1, 3);
            call(f_002D6650, 0x2D314C, self, 4, 3, 2, 2);
            call(f_002D6650, 0x2D3164, self, 1, 2, 6, 3);
            call(f_002D6650, 0x2D317C, self, 1, 0, 6, 3);
            call(f_002D6650, 0x2D3194, self, 2, 3, 6, 2);
            return tail(frame, f_002D6650, self, 2, 0, 6, 2);
        }
    }
}
DECOMP_PORT(002D3048, kDiffNoResult)

// CarLocationGo
static void decomp_002D31B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self + (b * 4 + i32(self + 0x16C) * 0x10) + 0x174);
    if (v8 == 8) return ret(v8);
    i32(self + 0x16C) = v8;
    return tail(f_002D2E28, self);
}
DECOMP_PORT(002D31B8, 0)

// CarLocationLoadRegions
static void decomp_002D31F0(void) {
    Frame frame(0x310);
    const int32_t self = arg(0);
    int32_t v4;
    int32_t v132;
    int32_t v133;
    int32_t v134;
    int32_t v8;
    int32_t v136;
    int32_t v139;
    int32_t v140;
    int32_t v150;
    uint64_t v28;
    uint64_t v29;
    uint64_t v30;
    int32_t v32;
    int32_t v33;
    uint64_t v36;
    uint64_t v37;
    uint64_t v39;
    uint64_t v40;
    int32_t v168;
    int32_t v43;
    int32_t v46;
    int32_t v48;
    int32_t v59;
    int32_t v68;
    int32_t i;
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v80;
    uint64_t v82;
    uint64_t v83;
    uint64_t v84;
    uint64_t v86;
    int32_t v87;
    uint64_t v92;
    uint64_t v93;
    int32_t v101;
    uint64_t v106;
    uint64_t v107;
    uint64_t v108;
    uint64_t v110;
    int32_t v111;
    int32_t v112;
    int32_t v117;
    v4 = frame.sp;
    v8 = 0x41BDA0;
    for (;;) {
        v28 = u64(v8 + 8);
        v29 = u64(v8 + 0x10);
        v30 = u64(v8 + 0x18);
        u64(v4) = u64(v8);
        u64(v4 + 8) = v28;
        u64(v4 + 0x10) = v29;
        u64(v4 + 0x18) = v30;
        v8 += 0x20;
        v4 += 0x20;
        if (v8 == 0x41BF00) {
            v32 = i32(v8 + 8);
            u64(v4) = u64(v8);
            v33 = 0;
            i32(v4 + 8) = v32;
            v36 = u64(0x41BF18);
            v37 = u64(0x41BF20);
            u64(frame.sp + 0x170) = u64(0x41BF10);
            u64(frame.sp + 0x178) = v36;
            u64(frame.sp + 0x180) = v37;
            v39 = u64(0x41BF30);
            v40 = u64(0x41BF38);
            u64(frame.sp + 0x188) = u64(0x41BF28);
            u64(frame.sp + 0x190) = v39;
            u64(frame.sp + 0x198) = v40;
            i32(frame.sp + 0x1A0) = i32(0x41BF40);
            v43 = call(f_002E4440, 0x2D3374, paint_page::car_picture());
            v46 = i32(v43 + 0xC);
            v48 = call(f_00134DD0, 0x2D3380, 0x41BF48 /* "regions.val" */);
            i32(frame.sp + 0x260) = v48;
            if (call_at(i32(i32(v48) + 0x10), 0x2D3398, v48, v46) == 0) {
                v68 = frame.sp + 0x1D0;
            } else {
                v59 = i32(frame.sp + 0x260);
                v33 = call_at(i32(i32(v59) + 8), 0x2D33B8, v59, v46);
                v68 = frame.sp + 0x1D0;
                if (v33 != 0) goto L2D33D8;
            }
            call(f_00331E48, 0x2D33D4, 0x41BF58 /* "Paintkit: CarLocationControl: no coordinate table for %s" */, v46, v68);
            v68 = frame.sp + 0x1D0;
L2D33D8:
            i32(frame.sp + 0x264) = v68;
            i = 0;
            i32(frame.sp + 0x268) = frame.sp + 0x210;
            v77 = self;
            v78 = 0;
            v79 = frame.sp + 0x1B0;
            v80 = frame.sp;
            for (;;) {
                v82 = u64(v80 + 8);
                v83 = u64(v80 + 0x10);
                v84 = u64(v80 + 0x18);
                u64(v77) = u64(v80);
                u64(v77 + 8) = v82;
                u64(v77 + 0x10) = v83;
                u64(v77 + 0x18) = v84;
                v86 = u64(v80 + 0x28);
                v87 = i32(v80 + 0x30);
                u64(v77 + 0x20) = u64(v80 + 0x20);
                u64(v77 + 0x28) = v86;
                i32(v77 + 0x30) = v87;
                if (v33 != 0) {
                    v92 = u64(0x41BFD8);
                    v93 = u64(0x41BFE0);
                    u64(frame.sp + 0x1B0) = u64(0x41BFD0);
                    u64(frame.sp + 0x1B8) = v92;
                    u64(frame.sp + 0x1C0) = v93;
                    i32(frame.sp + 0x1C8) = i32(0x41BFE8);
                    v101 = i32(v79);
                    if (call_at(i32(i32(v33) + 0x30), 0x2D34C4, v33, 0x41BFF0 /* "alt_decklid_cam" */, 0, 0x41BFD0, 0x420000 /* "Allocated:" */, v86, v87) == 0) {
                        v112 = i32(v33);
                    } else if (i != 0) {
                        v112 = i32(v33);
                    } else {
                        v106 = u64(frame.sp + 0x178);
                        v107 = u64(frame.sp + 0x180);
                        v108 = u64(frame.sp + 0x188);
                        u64(self) = u64(frame.sp + 0x170);
                        u64(self + 8) = v106;
                        u64(self + 0x10) = v107;
                        u64(self + 0x18) = v108;
                        v110 = u64(frame.sp + 0x198);
                        v111 = i32(frame.sp + 0x1A0);
                        u64(self + 0x20) = u64(frame.sp + 0x190);
                        u64(self + 0x28) = v110;
                        i32(self + 0x30) = v111;
                        v112 = i32(v33);
                    }
                    v117 = call_at(i32(v112 + 0x14), 0x2D3550, v33, v101);
                    call(f_003A70E0, 0x2D3570, v117, 0x41C000 /* "%d, %d, %d, %d" */, frame.sp + 0x250, frame.sp + 0x254, frame.sp + 0x258, frame.sp + 0x25C);
                    v132 = i32(frame.sp + 0x250);
                    v133 = self + v78;
                    v134 = i32(frame.sp + 0x254);
                    v136 = i32(frame.sp + 0x258);
                    i32(v77) = v132;
                    v139 = i32(frame.sp + 0x25C);
                    v140 = i32(frame.sp + 0x264);
                    i32(v133 + 4) = v134;
                    i32(v133 + 8) = v136 - v132;
                    i32(v133 + 0xC) = v139 - v134;
                    call(f_003A7068, 0x2D35B8, v140, 0x41C010 /* "%s_mirror" */, v101, 0x420000 /* "Allocated:" */, v133, v133);
                    v150 = self + v78 + 0x14;
                    i32(v150) = call_at(i32(i32(v33) + 0x30), 0x2D35D8, v33, i32(frame.sp + 0x264), i32(v150));
                    call(f_003A7068, 0x2D35F0, i32(frame.sp + 0x268), 0x41C020 /* "%s_rot" */, v101);
                    v168 = self + v78 + 0x10;
                    i32(v168) = call_at(i32(i32(v33) + 0x20), 0x2D3610, v33, i32(frame.sp + 0x268), i32(v168));
                }
                ++i;
                v77 += 0x34;
                v78 += 0x34;
                v79 += 4;
                v80 += 0x34;
                if (i >= 7) return ret(call(f_00134D60, 0x2D3638, i32(frame.sp + 0x260)));
            }
        }
    }
}
DECOMP_PORT(002D31F0, kDiffNoResult)

// BaseColourFill
static void decomp_002D3668(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00348C40, 0x2D3680, b);
    return tail(frame, f_0033F330, i32(self));
}
DECOMP_PORT(002D3668, 0)

// ColorChooserDestroy
static void decomp_002D3698(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x41C240;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002D3698, 0)

// ColorChooserDraw
static void decomp_002D36B0(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    int32_t v25 = paint_page::step(paint_page::page()) ^ 4;
    if (v25 == 0) {
        int32_t v30 = 0;
        for (;;) {
            Num r40 = bits(v30);
            int32_t v42 = v30 + 1;
            int32_t v43 = 0;
            int32_t v44 = v30 * 4;
            int32_t v45 = paint_page::page();
            for (;;) {
                int32_t v48 = v43 + v44;
                call(f_002979A8, 0x2D3788, frame.sp, frame.sp + 4, i32(v45), i32(v45 + 4));
                Num r61 = to_float(bits_of(r40)) * 19.0f + 10.0f;
                Num r64 = f32(frame.sp + 4) - r61;
                Num r65 = f32(frame.sp) + 10.0f + to_float(v43) * 34.0f;
                int32_t v66 = call(f_002D6538, 0x2D37C0, kKeep, v48);
                Num r69 = r64 - 15.0f;
                Num r71 = r65 + 30.0f;
                call(f_00297BD0, 0x2D37E4, v66, r65, r64, r71, r69, Num(0.0f));
                int32_t v82 = paint_page::page();
                if (v48 == i32(self + 0x18)) {
                    call(f_002D3A38, 0x2D3808, r65, r64, r71, r69);
                    v82 = paint_page::page();
                }
                int32_t v95 = v43 + v44 + 1;
                call(f_002979A8, 0x2D3828, frame.sp, frame.sp + 4, i32(v82), i32(v82 + 4));
                Num r108 = f32(frame.sp + 4) - r61;
                Num r109 = f32(frame.sp) + 10.0f + to_float(v43 + 1) * 34.0f;
                Num r110 = r108 - 15.0f;
                int32_t v111 = call(f_002D6538, 0x2D385C, kKeep, v95);
                Num r116 = r109 + 30.0f;
                call(f_00297BD0, 0x2D387C, v111, r109, r108, r116, r110, Num(0.0f));
                if (v95 != i32(self + 0x18)) {
                    v43 += 2;
                } else {
                    call(f_002D3A38, 0x2D38A0, r109, r108, r116, r110);
                    v43 += 2;
                }
                v45 = paint_page::page();
                if (v43 >= 4) {
                    v30 = v42;
                    v25 = v30 < 4;
                    if (v25 != 0) break;
                    return ret(v25);
                }
            }
        }
    }
    return ret(v25);
}
DECOMP_PORT(002D36B0, 0)

// ColorChooserKeyDown
static void decomp_002D3918(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v20;
    int32_t v8 = paint_page::page();
    int32_t v12 = b & 0xFFFF;
    if (paint_page::step(v8) != 4) {
        v20 = 0;
    } else {
        if (v12 == 0x125) {
            i32(self + 0x20) = i32(self + 0x20) - 1;
        } else if (v12 >= 0x126) {
            if (v12 == 0x127) {
                i32(self + 0x20) = i32(self + 0x20) + 1;
            } else if (v12 < 0x127) {
                i32(self + 0x1C) = i32(self + 0x1C) - 1;
            } else {
                v20 = 0;
                if (v12 != 0x128) return ret(v20);
                i32(self + 0x1C) = i32(self + 0x1C) + 1;
            }
        } else if (v12 == 0xD) {
            int32_t v25 = paint_page::spray(v8);
            int32_t v30 = call_at(i32(i32(v25 + 0x14) + 0x7C), 0x2D39F8, v25, i32(self + 0x18));
            call(f_002CE5B0, 0x2D3A08, paint_page::page(), 0, v30);
            call(f_002CE8C8, 0x2D3A10, paint_page::page());
        } else {
            v20 = 0;
            if (v12 != 0x1B) return ret(v20);
            call(f_002CE880, 0x2D39E0, v8);
        }
        call(f_002D6570, 0x2D3A18, self);
        v20 = 1;
    }
    return ret(v20);
}
DECOMP_PORT(002D3918, 0)

// DrawFrameRound
static void decomp_002D3A38(void) {
    Frame frame(0x50);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r15 = x2 + 3.0f;
    Num r19 = x0 - 3.0f;
    call(f_00297BD0, 0x2D3AA4, -12225, r19, Num(x1 + 3.0f), r15, x1, Num(0.0f));
    call(f_00297BD0, 0x2D3AC4, -12225, r19, x3, r15, Num(x3 - 3.0f), Num(0.0f));
    call(f_00297BD0, 0x2D3AE4, -12225, r19, x1, x0, x3, Num(0.0f));
    return tail(frame, f_00297BD0, -12225, x2, x1, r15, x3, Num(0.0f));
}
DECOMP_PORT(002D3A38, kDiffNoResult)

// CanvasTurnQuarters
static void decomp_002D3B30(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if ((self + (int32_t)((uint32_t)self >> 0x1F)) >> 1 != 0) {
        call(f_00346F50, 0x2D3B60, b);
        call(f_00346DC0, 0x2D3B68, b);
    }
    int32_t v20 = self & 1;
    if (v20 == 0) return ret(v20);
    return tail(frame, f_00347368, b);
}
DECOMP_PORT(002D3B30, kDiffNoResult)

// PaintKitLoad
static void decomp_002D3B98(void) {
    Frame frame(0x130);
    int32_t v299;
    i32(0x3D81C0) = call(f_00119488, 0x2D3BD8);
    i32(0x3D81B8) = 6;
    i32(0x3D81B0) = 0x41C738;
    int32_t v29 = call(f_0012E870, 0x2D3C10, 0x318, 0x41C028 /* "template control" */);
    paint_page::page() = call(f_002CE258, 0x2D3C18, v29);
    int32_t v39 = call(f_0012E870, 0x2D3C2C, 0x384, 0x41C040 /* "decal control" */);
    paint_kit::decals() = call(f_002D0848, 0x2D3C38, v39);
    int32_t v50 = call(f_0012E870, 0x2D3C4C, 0x524, 0x41C050 /* "model_control" */);
    paint_kit::model() = call(f_002B3AF8, 0x2D3C64, v50, 0x3D81C0, 0, 0, 4);
    int32_t v65 = call(f_0012E870, 0x2D3C7C, 0x50, 0x41C060 /* "spectrum_control" */);
    i32(v65 + 0x14) = 0x41C5A0;
    i32(v65 + 0x4C) = -1;
    i32(v65 + 0x10) = 0;
    paint_kit::spectrum() = v65;
    i32(v65 + 0x20) = -1;
    i32(v65 + 0x24) = (int32_t)0xFF00FF00u;
    f32(v65 + 0x30) = 1.0f;
    i32(v65 + 0x44) = 0;
    i32(v65 + 0x48) = 0x41C600;
    i32(v65 + 0x18) = -1;
    i32(v65 + 0x1C) = 0;
    f32(v65 + 0x2C) = 1.0f;
    f32(v65 + 0x28) = 1.0f;
    int32_t v81 = call(f_0012E870, 0x2D3CE8, 0x1EC, 0x41C078 /* "Painter" */);
    i32(frame.sp + 0x80) = v81 + 0x1B0;
    i32(frame.sp + 0x88) = v81 + 0x150;
    i32(frame.sp + 0x84) = v81 + 0x12C;
    i32(v81 + 0x14) = 0x41C480;
    i32(v81 + 0x10) = 0;
    i32(v81 + 0x2C) = 0x41C540;
    i32(v81 + 0x28) = 0;
    call(f_002D74C0, 0x2D3D34, v81 + 0x74);
    i32(v81 + 0xDC) = -1;
    i32(frame.sp + 0x44) = (int32_t)0xFF1A1A9Bu;
    i32(frame.sp + 0x40) = (int32_t)0xFF2626EEu;
    i32(frame.sp + 0x48) = (int32_t)0xFF00AC39u;
    i32(frame.sp + 0x4C) = (int32_t)0xFF295C3Du;
    int32_t v135 = v81 + 0x30;
    i32(frame.sp + 0x50) = (int32_t)0xFF2684EEu;
    int32_t v136 = frame.sp;
    i32(frame.sp + 0x54) = (int32_t)0xFF451783u;
    int32_t v137 = 0xF;
    i32(frame.sp + 0x58) = (int32_t)0xFFC9EF1Au;
    i32(frame.sp + 0x5C) = (int32_t)0xFFE5E5E5u;
    i32(frame.sp + 0x60) = (int32_t)0xFF07C0F5u;
    i32(frame.sp + 0x64) = (int32_t)0xFFC862C7u;
    i32(frame.sp + 0x68) = (int32_t)0xFFF6A518u;
    i32(frame.sp + 0x6C) = (int32_t)0xFF777777u;
    i32(frame.sp + 0x70) = (int32_t)0xFF74F5FAu;
    i32(frame.sp + 0x74) = (int32_t)0xFFCF1C81u;
    i32(frame.sp + 0x78) = (int32_t)0xFFC12C05u;
    i32(frame.sp + 0x7C) = (int32_t)0xFF1A1A1Au;
    i32(v81 + 0xD8) = 0x41C600;
    i32(v81 + 0x70) = 0;
    i32(v81 + 0xD4) = 0;
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    for (;;) {
        v137 -= 8;
        int32_t v147 = i32(v136 + 4);
        int32_t v148 = i32(v136 + 8);
        int32_t v149 = i32(v136 + 0xC);
        int32_t v150 = i32(v136 + 0x10);
        int32_t v151 = i32(v136 + 0x14);
        int32_t v152 = i32(v136 + 0x18);
        int32_t v153 = i32(v136 + 0x1C);
        i32(v135) = i32(v136);
        v136 += 0x20;
        i32(v135 + 4) = v147;
        i32(v135 + 8) = v148;
        i32(v135 + 0xC) = v149;
        i32(v135 + 0x10) = v150;
        i32(v135 + 0x14) = v151;
        i32(v135 + 0x18) = v152;
        i32(v135 + 0x1C) = v153;
        v135 += 0x20;
        if (v137 < 0) {
            i32(v81 + 0xF4) = 0x41C4E0;
            i32(v81 + 0x128) = -1;
            i32(v81 + 0xF0) = 0;
            i32(v81 + 0x104) = 4;
            i32(v81 + 0x124) = 0x41C600;
            i32(v81 + 0x108) = -1;
            i32(v81 + 0x120) = 0;
            i32(v81 + 0x10C) = 0;
            int32_t v164 = call(f_00355290, 0x2D3F44, 0x41B6E8 /* "spraypic.tex" */, 0);
            i32(v81 + 0xF8) = v164;
            if ((uint32_t)(v164 + 2) < (uint32_t)2) call(f_00331E48, 0x2D3F60, 0x41B6F8 /* "Paintkit: SprayControl: missing spray picture texture" */);
            i32(v81 + 0xFC) = call(f_00349078, 0x2D3F6C, 0x41B730 /* "arrow7.img" */);
            i32(v81 + 0x100) = call(f_00349078, 0x2D3F7C, 0x41B740 /* "arrow8.img" */);
            call(f_002D7008, 0x2D3F88, i32(frame.sp + 0x88));
            int32_t v190 = call(f_002E4440, 0x2D3F94, paint_page::car_picture());
            int32_t v194 = call(f_0012A460, 0x2D3F9C, i32(v190 + 4));
            int32_t v197 = i32(v194 + 0x3C);
            i32(v81 + 0x158) = 6;
            i32(v81 + 0x1E8) = v197;
            i32(v81 + 0x160) = 0;
            i32(v81 + 0x15C) = 0;
            call(f_0033EDA8, 0x2D3FC8, v81 + 0x164, 0x200, 0x100, 5);
            call(f_00348C40, 0x2D3FD0, v81 + 0x164);
            call(f_0033F330, 0x2D3FD8, 0);
            call(f_0033EDA8, 0x2D3FEC, i32(frame.sp + 0x84), 0x200, 0x100, 5);
            int32_t v224 = i32(frame.sp + 0x80);
            i32(v81 + 0x188) = 0;
            f32(v81 + 0x190) = 1.0f;
            i32(v81 + 0x18C) = 0;
            i32(v81 + 0x194) = 0;
            call(f_0033EDA8, 0x2D4018, v224, 0x10, 0x10, 5);
            i32(v81 + 0x1E0) = 0;
            paint_kit::brush() = v81;
            f32(v81 + 0x198) = -1.0f;
            f32(v81 + 0x19C) = -1.0f;
            i32(v81 + 0x1DC) = 0;
            i32(v81 + 0x1D8) = 0;
            i32(v81 + 0x1D4) = 0;
            i32(v81 + 0x1E4) = 0;
            call(f_002D42B8, 0x2D404C);
            i32(0x3D81C8) = call(f_00335D10, 0x2D4058);
            int32_t v249 = call(f_003517F0, 0x2D407C, i32(0x3D8190), 0, 0x200, 0x100, 0x19);
            int32_t v254 = paint_kit::brush();
            i32(0x3D81AC) = v249;
            int32_t v257 = i32(v254 + 0x134);
            int32_t v259 = i32(v254 + 0x138);
            call(f_002D97B8, 0x2D40B8, v254, v254 + 0x12C, 0, 0, v257 - 1, v259 - 1);
            if (call(f_00351C10, 0x2D40CC, i32(0x3D81AC), frame.sp, 0) == 0) {
                v299 = call(f_00331E48, 0x2D413C, 0x41B760 /* "Can't grab texture!" */);
            } else {
                call(f_002DA338, 0x2D40DC, frame.sp);
                call(f_00348C40, 0x2D40E4, frame.sp);
                call(f_00348CC8, 0x2D40FC, frame.sp, 0, 0, v257 - 1, v259 - 1);
                call(f_003436E0, 0x2D4104, v254 + 0x12C);
                call(f_00348CA8, 0x2D410C, frame.sp);
                v299 = call(f_00351DB0, 0x2D4114);
                int32_t v303 = paint_kit::model();
                if (v303 != 0) v299 = call(f_0028D6E8, 0x2D412C, v303);
            }
            return ret(v299);
        }
    }
}
DECOMP_PORT(002D3B98, kDiffNoResult)

// PaintKitFree
static void decomp_002D4170(void) {
    Frame frame(0x40);
    call(f_00354EE0, 0x2D4198, i32(0x3D81AC));
    i32(0x3D81AC) = -1;
    int32_t v17 = call(f_00335CF8, 0x2D41B0);
    int32_t v20 = paint_page::page();
    i32(0x3D81C8) = 0;
    if (v20 != 0) v17 = call_at(i32(i32(v20 + 0x14) + 8), 0x2D41CC, v20, 3);
    paint_page::page() = 0;
    int32_t v28 = paint_kit::decals();
    if (v28 != 0) v17 = call_at(i32(i32(v28 + 0x14) + 8), 0x2D41F0, v28, 3);
    paint_kit::decals() = 0;
    int32_t v36 = paint_kit::model();
    if (v36 != 0) v17 = call_at(i32(i32(v36 + 0x14) + 8), 0x2D4214, v36, 3);
    paint_kit::model() = 0;
    int32_t v44 = paint_kit::spectrum();
    if (v44 != 0) v17 = call_at(i32(i32(v44 + 0x14) + 8), 0x2D4238, v44, 3);
    paint_kit::spectrum() = 0;
    int32_t v52 = paint_kit::brush();
    if (v52 == 0) {
        paint_kit::brush() = 0;
    } else {
        v17 = call_at(i32(i32(v52 + 0x14) + 8), 0x2D425C, v52, 3);
        paint_kit::brush() = 0;
    }
    return ret(v17);
}
DECOMP_PORT(002D4170, kDiffNoResult)

// PaintKitBegin
static void decomp_002D4278(void) {
    Frame frame(0x10);
    call(f_00132890, 0x2D428C, 0x41C090 /* "paintkit.res" */);
    return tail(frame, f_002D3B98);
}
DECOMP_PORT(002D4278, kDiffNoResult)

// PaintSaveLoaded
static void decomp_002D4298(void) {
    const int32_t self = arg(0);
    ret(2);  // printing leaves it alone
    if (self != 2) return;
    return tail(f_00331E48, 0x41C0F0 /* "PaintKit: load failed" */);
}
DECOMP_PORT(002D4298, 0)

// PaintLoadDesign
static void decomp_002D42B8(void) {
    Frame frame(0xF0);
    int32_t v132;
    int32_t v27;
    int32_t v15 = paint_save::designs();
    i32(frame.sp + 0x48) = paint_kit::brush();
    int32_t i = 0;
    if (i32(v15) > 0) {
        for (;;) {
            int32_t v20 = paint_save::designs();
            v27 = v20 + i * 0x10404 + 4;
            if (i32(v27) != paint_page::car_picture()) {
                ++i;
                if (i >= i32(v20)) break;
            } else {
                call(f_0033EDA8, 0x2D4348, frame.sp, 0x100, 0x100, 5);
                int32_t v37 = i32(frame.sp + 0x48);
                int32_t v44 = 1;
                call(f_0020B078, 0x2D4370, i32(frame.sp + 4), v27 + 0x404, v27 + 4, 0x100, 0x100);
                call(f_002D7AA8, 0x2D43AC, paint_page::page(), 0, frame.sp + 0x30, frame.sp + 0x34, frame.sp + 0x38, frame.sp + 0x3C, frame.sp + 0x40, frame.sp + 0x44);
                int32_t v65 = i32(frame.sp + 0x40);
                int32_t v67 = i32(frame.sp + 0x44);
                call(f_00341258, 0x2D43D8, frame.sp, v65, v67, v65 + i32(frame.sp + 0x38), v67 + i32(frame.sp + 0x3C), v37 + 0x164, i32(frame.sp + 0x30), i32(frame.sp + 0x34));
                int32_t v78 = paint_page::page();
                for (;;) {
                    call(f_002D7AA8, 0x2D4400, v78, v44, frame.sp + 0x30, frame.sp + 0x34, frame.sp + 0x38, frame.sp + 0x3C, frame.sp + 0x40, frame.sp + 0x44);
                    int32_t v89 = i32(frame.sp + 0x40);
                    int32_t v91 = i32(frame.sp + 0x44);
                    call(f_00341258, 0x2D442C, frame.sp, v89, v91, v89 + i32(frame.sp + 0x38), v91 + i32(frame.sp + 0x3C), v37 + 0x164, i32(frame.sp + 0x30), i32(frame.sp + 0x34));
                    call(f_002D7AA8, 0x2D4450, paint_page::page(), v44 + 1, frame.sp + 0x30, frame.sp + 0x34, frame.sp + 0x38, frame.sp + 0x3C, frame.sp + 0x40, frame.sp + 0x44);
                    v44 += 2;
                    int32_t v113 = i32(frame.sp + 0x40);
                    int32_t v115 = i32(frame.sp + 0x44);
                    call(f_00341258, 0x2D4480, frame.sp, v113, v115, v113 + i32(frame.sp + 0x38), v115 + i32(frame.sp + 0x3C), v37 + 0x164, i32(frame.sp + 0x30), i32(frame.sp + 0x34));
                    v78 = paint_page::page();
                    if (v44 >= 7) {
                        call(f_0033EE80, 0x2D4494, frame.sp);
                        i32(i32(frame.sp + 0x48) + 0x1E4) = 0;
                        v132 = 1;
                        return ret(v132);
                    }
                }
            }
        }
    }
    v132 = 0;
    return ret(v132);
}
DECOMP_PORT(002D42B8, kDiffNoResult)

// PaintSaveDesign
static void decomp_002D44E8(void) {
    Frame frame(0xA0);
    int32_t v16;
    int32_t v61;
    int32_t v2 = 0;
    int32_t i = 0;
    if (i32(paint_save::designs()) > 0) {
        v16 = 0x10000;
        for (;;) {
            int32_t v17 = paint_save::designs();
            int32_t v24 = v17 + i * (v16 | 0x404) + 4;
            if (i32(v24) != paint_page::car_picture()) {
                v61 = i32(v17);
            } else {
                int32_t v28 = paint_page::page();
                call(f_0033EDA8, 0x2D4570, frame.sp, 0x100, 0x100, 5);
                call(f_002D3668, 0x2D457C, i32(v28 + 0x100), frame.sp);
                int32_t v40 = paint_page::spray(v28);
                call_at(i32(i32(v40 + 0x14) + 0x64), 0x2D4590, v40, frame.sp);
                call(f_0020A810, 0x2D45A8, i32(frame.sp + 4), v24 + 0x404, v24 + 4, 0x100, 0x100);
                call(f_0033EE80, 0x2D45B0, frame.sp);
                v2 = 1;
                v61 = i32(paint_save::designs());
            }
            ++i;
            v16 = i < v61;
            if (v16 != 0) {
                v16 = 0x10000;
                if (v2 == 0) continue;
            }
            if (v2 != 0) return ret(v16);
            break;
        }
    }
    int32_t v64 = paint_save::designs();
    int32_t v75 = paint_page::page();
    int32_t v80 = v64 + i32(v64) * 0x10404 + 4;
    i32(v80) = paint_page::car_picture();
    call(f_0033EDA8, 0x2D4620, frame.sp, 0x100, 0x100, 5);
    call(f_002D3668, 0x2D462C, i32(v75 + 0x100), frame.sp);
    int32_t v89 = paint_page::spray(v75);
    call_at(i32(i32(v89 + 0x14) + 0x64), 0x2D4640, v89, frame.sp);
    call(f_0020A810, 0x2D4658, i32(frame.sp + 4), v80 + 0x404, v80 + 4, 0x100, 0x100);
    call(f_0033EE80, 0x2D4660, frame.sp);
    int32_t v109 = paint_save::designs();
    v16 = i32(v109) + 1;
    i32(v109) = v16;
    return ret(v16);
}
DECOMP_PORT(002D44E8, 0)

// PaintSprayMenuLoop
static void decomp_002D47C8(void) {
    Frame frame(0xD0);
    int32_t v2 = paint_kit::brush();
    int32_t v5 = paint_kit::model();
    i32(frame.sp + 4) = 5;
    i32(frame.sp + 8) = v5;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x18) = 5;
    i32(frame.sp + 0x1C) = v2 + 0xE0;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x30) = v2 + 0x110;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x2C) = 5;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x44) = v2;
    i32(frame.sp + 0x40) = 5;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x48) = 0;
    i32(frame.sp) = 0x41C138 /* "car_model" */;
    i32(frame.sp + 0x60) = 0x1B;
    i32(frame.sp + 0x14) = 0x41C148 /* "brush" */;
    i32(frame.sp + 0x28) = 0x41C150 /* "color_test" */;
    i32(frame.sp + 0x54) = 6;
    i32(frame.sp + 0x50) = 0x41B6C0;
    i32(frame.sp + 0x5C) = -1;
    i32(frame.sp + 0x3C) = 0;
    i32(frame.sp + 0x58) = 0;
    uint64_t v32 = u64(0x4A8BB0);
    int32_t v33 = i32(0x4A8BB8);
    u64(frame.sp + 0x64) = u64(0x4A8BA8);
    u64(frame.sp + 0x6C) = v32;
    i32(frame.sp + 0x74) = v33;
    i32(v2 + 0x10C) = 0;
    call(f_003A5FD0, 0x2D48D4, frame.sp + 0xA0, 0, 0x14);
    i32(frame.sp + 0xA4) = frame.sp;
    i32(frame.sp + 0xA0) = 0x41C160 /* "pkit_paint.lyt" */;
    u64(frame.sp + 0x80) = u64(frame.sp + 0xA0);
    u64(frame.sp + 0x88) = u64(frame.sp + 0xA8);
    i32(frame.sp + 0x90) = i32(frame.sp + 0xB0);
    return ret(call(f_00270C10, 0x2D4920, frame.sp + 0x80, -999, -999, 1));
}
DECOMP_PORT(002D47C8, kDiffNoResult)

// PaintBrushMenuLoop
static void decomp_002D4930(void) {
    Frame frame(0x110);
    int32_t v62;
    int32_t v4 = paint_kit::brush();
    i32(v4 + 0x108) = call(f_002D61F0, 0x2D4970, i32(v4 + i32(v4 + 0x70) * 4 + 0x30));
    int32_t v20 = paint_kit::model();
    i32(frame.sp + 4) = 5;
    i32(frame.sp + 8) = v20;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x18) = 5;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x1C) = v4 + 0xE0;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x2C) = 5;
    i32(frame.sp + 0x30) = v4 + 0x110;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x4C) = 0x1B;
    i32(frame.sp + 0x48) = -1;
    i32(frame.sp + 0x40) = 6;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp) = 0x41C138 /* "car_model" */;
    i32(frame.sp + 0x60) = 0xD;
    i32(frame.sp + 0x14) = 0x41C148 /* "brush" */;
    i32(frame.sp + 0x28) = 0x41C150 /* "color_test" */;
    i32(frame.sp + 0x54) = 6;
    i32(frame.sp + 0x50) = 0x41B6C0;
    i32(frame.sp + 0x5C) = -2;
    i32(frame.sp + 0x3C) = 0x41B6C0;
    i32(frame.sp + 0x58) = 0;
    uint64_t v46 = u64(0x4A8BB0);
    int32_t v47 = i32(0x4A8BB8);
    u64(frame.sp + 0x64) = u64(0x4A8BA8);
    u64(frame.sp + 0x6C) = v46;
    i32(frame.sp + 0x74) = v47;
    call(f_003A5FD0, 0x2D4A70, frame.sp + 0xA0, 0, 0x14);
    i32(frame.sp + 0xA4) = frame.sp;
    i32(frame.sp + 0xA0) = 0x41C170 /* "pkit_brush.lyt" */;
    u64(frame.sp + 0x80) = u64(frame.sp + 0xA0);
    u64(frame.sp + 0x88) = u64(frame.sp + 0xA8);
    i32(frame.sp + 0x90) = i32(frame.sp + 0xB0);
    i32(v4 + 0x10C) = 1;
    for (;;) {
        v62 = call(f_00270C10, 0x2D4AC4, frame.sp + 0x80, -999, -999, 1);
        if (v62 != -2) return ret(v62);
        call(f_002D47C8, 0x2D4AD4);
        i32(v4 + 0x10C) = 1;
    }
}
DECOMP_PORT(002D4930, 0)

// PaintSpectrumMenuLoop
static void decomp_002D4AF8(void) {
    Frame frame(0x110);
    int32_t v5 = paint_kit::brush();
    call(f_002CFCF8, 0x2D4B38, v5 + 0x74, i32(v5 + i32(v5 + 0x70) * 4 + 0x30));
    int32_t v21 = paint_kit::model();
    i32(frame.sp + 4) = 5;
    i32(frame.sp + 8) = v21;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x18) = 5;
    i32(frame.sp + 0x1C) = v5 + 0x74;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x2C) = 5;
    i32(frame.sp + 0x30) = v5 + 0xA8;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x4C) = 0x1B;
    i32(frame.sp + 0x48) = -1;
    i32(frame.sp + 0x40) = 6;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp) = 0x41C138 /* "car_model" */;
    i32(frame.sp + 0x60) = 0xD;
    i32(frame.sp + 0x14) = 0x41C180 /* "spectrum" */;
    i32(frame.sp + 0x28) = 0x41C150 /* "color_test" */;
    i32(frame.sp + 0x54) = 6;
    i32(frame.sp + 0x50) = 0x41B6C0;
    i32(frame.sp + 0x3C) = 0x41B6C0;
    i32(frame.sp + 0x58) = 0;
    i32(frame.sp + 0x5C) = -2;
    uint64_t v45 = u64(0x4A8BB0);
    int32_t v46 = i32(0x4A8BB8);
    u64(frame.sp + 0x64) = u64(0x4A8BA8);
    u64(frame.sp + 0x6C) = v45;
    i32(frame.sp + 0x74) = v46;
    call(f_003A5FD0, 0x2D4C30, frame.sp + 0xA0, 0, 0x14);
    i32(frame.sp + 0xA4) = frame.sp;
    i32(frame.sp + 0xA0) = 0x41C190 /* "pkit_color_spec.lyt" */;
    u64(frame.sp + 0x80) = u64(frame.sp + 0xA0);
    u64(frame.sp + 0x88) = u64(frame.sp + 0xA8);
    i32(frame.sp + 0x90) = i32(frame.sp + 0xB0);
    int32_t v60 = call(f_00270C10, 0x2D4C7C, frame.sp + 0x80, -999, -999, 1);
    if (v60 == -2) {
        int32_t v64 = paint_kit::brush();
        v60 = call(f_002D7360, 0x2D4C94, v64 + 0x74);
        i32(v64 + i32(v64 + 0x70) * 4 + 0x30) = v60;
    }
    return ret(v60);
}
DECOMP_PORT(002D4AF8, 0)

// PaintApplyDesign
static void decomp_002D4CC0(void) {
    Frame frame(0x110);
    int32_t v257;
    int32_t v259;
    int32_t v271;
    int32_t v282;
    int32_t v24;
    int32_t v284;
    int32_t v25;
    int32_t v26;
    int32_t i;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v51;
    int32_t v54;
    int32_t v57;
    int32_t v73;
    int32_t v75;
    int32_t v86;
    int32_t v105;
    int32_t v107;
    int32_t v130;
    int32_t v132;
    int32_t v144;
    int32_t v155;
    int32_t v157;
    int32_t v182;
    int32_t j;
    int32_t v188;
    int32_t v195;
    int32_t v210;
    int32_t v232;
    int32_t v234;
    if (i32(paint_kit::brush() + 0x1E4) != 0 && call(f_00271D50, 0x2D4D14, 0x41B910 /* "Apply" */, 0x41B918 /* "Apply changes?" */, 0) != 0) {
        v24 = paint_kit::brush();
        v25 = paint_save::designs();
        v26 = -1;
        i = 0;
        if (i32(v25) <= 0) {
            v33 = frame.sp + 0x30;
        } else {
            v33 = frame.sp + 0x30;
            if (i32(v25 + 4) != paint_page::car_picture()) {
                v34 = frame.sp + 0x34;
                v35 = frame.sp + 0x38;
                v36 = frame.sp + 0x3C;
                v37 = frame.sp + 0x40;
                v38 = frame.sp + 0x44;
                v39 = v24 + 0x164;
                v40 = paint_save::designs();
                for (;;) {
                    ++i;
                    if (i >= i32(v40)) goto L2D4DC8;
                    v51 = i32(i * 0x10404 + v40 + 4);
                    v40 = paint_save::designs();
                    if (v51 == paint_page::car_picture()) {
                        v26 = i;
                        goto L2D4DC8;
                    }
                }
            } else {
                v26 = 0;
            }
        }
        v34 = frame.sp + 0x34;
        v35 = frame.sp + 0x38;
        v36 = frame.sp + 0x3C;
        v37 = frame.sp + 0x40;
        v38 = frame.sp + 0x44;
        v39 = v24 + 0x164;
L2D4DC8:
        if (v26 < 0) {
            v54 = paint_save::designs();
            v57 = paint_page::car_picture();
            v26 = i32(v54);
            i32(v54) = v26 + 1;
            i32(v26 * 0x10404 + v54 + 4) = v57;
        }
        v73 = 1;
        v75 = paint_save::designs() + v26 * 0x10404 + 4;
        i32(frame.sp + 0x60) = v75 + 4;
        i32(frame.sp + 0x64) = v75 + 0x404;
        call(f_0033EDA8, 0x2D4E3C, frame.sp, 0x100, 0x100, 5);
        call(f_00348C40, 0x2D4E44, frame.sp);
        v86 = call(f_002D61F0, 0x2D4E4C, i32(v24 + 0x1E8));
        call(f_0033F330, 0x2D4E54, v86);
        call(f_002D7AA8, 0x2D4E7C, paint_page::page(), 0, v33, v34, v35, v36, v37, v38);
        v105 = i32(frame.sp + 0x30);
        v107 = i32(frame.sp + 0x34);
        call(f_00341458, 0x2D4EA8, v39, v105, v107, v105 + i32(frame.sp + 0x38), v107 + i32(frame.sp + 0x3C), frame.sp, i32(frame.sp + 0x40), i32(frame.sp + 0x44));
        for (;;) {
            call(f_002D7AA8, 0x2D4ED4, paint_page::page(), v73, v33, v34, v35, v36, v37, v38);
            v130 = i32(frame.sp + 0x30);
            v132 = i32(frame.sp + 0x34);
            call(f_00341458, 0x2D4F00, v39, v130, v132, v130 + i32(frame.sp + 0x38), v132 + i32(frame.sp + 0x3C), frame.sp, i32(frame.sp + 0x40), i32(frame.sp + 0x44));
            v144 = v73 + 1;
            v73 += 2;
            call(f_002D7AA8, 0x2D4F2C, paint_page::page(), v144, v33, v34, v35, v36, v37, v38);
            v155 = i32(frame.sp + 0x30);
            v157 = i32(frame.sp + 0x34);
            call(f_00341458, 0x2D4F58, v39, v155, v157, v155 + i32(frame.sp + 0x38), v157 + i32(frame.sp + 0x3C), frame.sp, i32(frame.sp + 0x40), i32(frame.sp + 0x44));
            if (v73 >= 7) {
                call(f_0020A810, 0x2D4F7C, i32(frame.sp + 4), i32(frame.sp + 0x64), i32(frame.sp + 0x60), 0x100, 0x100);
                call(f_0033EE80, 0x2D4F84, frame.sp);
                i32(v24 + 0x1E4) = 0;
                break;
            }
        }
    } else {
        v182 = paint_kit::brush();
        j = 0;
        if (i32(paint_save::designs()) > 0) {
            for (;;) {
                v188 = paint_save::designs();
                v195 = v188 + j * 0x10404 + 4;
                if (i32(v195) != paint_page::car_picture()) {
                    ++j;
                    if (j >= i32(v188)) break;
                } else {
                    call(f_0033EDA8, 0x2D4FE8, frame.sp, 0x100, 0x100, 5);
                    v210 = 1;
                    call(f_0020B078, 0x2D5008, i32(frame.sp + 4), v195 + 0x404, v195 + 4, 0x100, 0x100);
                    call(f_002D7AA8, 0x2D5048, paint_page::page(), 0, frame.sp + 0x48, frame.sp + 0x4C, frame.sp + 0x50, frame.sp + 0x54, frame.sp + 0x58, frame.sp + 0x5C);
                    v232 = i32(frame.sp + 0x58);
                    v234 = i32(frame.sp + 0x5C);
                    call(f_00341258, 0x2D5074, frame.sp, v232, v234, v232 + i32(frame.sp + 0x50), v234 + i32(frame.sp + 0x54), v182 + 0x164, i32(frame.sp + 0x48), i32(frame.sp + 0x4C));
                    for (;;) {
                        call(f_002D7AA8, 0x2D509C, paint_page::page(), v210, frame.sp + 0x48, frame.sp + 0x4C, frame.sp + 0x50, frame.sp + 0x54, frame.sp + 0x58, frame.sp + 0x5C);
                        v257 = i32(frame.sp + 0x58);
                        v259 = i32(frame.sp + 0x5C);
                        call(f_00341258, 0x2D50C8, frame.sp, v257, v259, v257 + i32(frame.sp + 0x50), v259 + i32(frame.sp + 0x54), v182 + 0x164, i32(frame.sp + 0x48), i32(frame.sp + 0x4C));
                        v271 = v210 + 1;
                        v210 += 2;
                        call(f_002D7AA8, 0x2D50F4, paint_page::page(), v271, frame.sp + 0x48, frame.sp + 0x4C, frame.sp + 0x50, frame.sp + 0x54, frame.sp + 0x58, frame.sp + 0x5C);
                        v282 = i32(frame.sp + 0x58);
                        v284 = i32(frame.sp + 0x5C);
                        call(f_00341258, 0x2D5120, frame.sp, v282, v284, v282 + i32(frame.sp + 0x50), v284 + i32(frame.sp + 0x54), v182 + 0x164, i32(frame.sp + 0x48), i32(frame.sp + 0x4C));
                        if (v210 >= 7) {
                            call(f_0033EE80, 0x2D5134, frame.sp);
                            i32(v182 + 0x1E4) = 0;
                            return ret(1);
                        }
                    }
                }
            }
        }
    }
    return ret(1);
}
DECOMP_PORT(002D4CC0, 0)

// PaintShopOpenOn
static void decomp_002D5390(void) {
    Frame frame(0x10);
    call(f_002CE538, 0x2D53B8, paint_page::page(), paint_kit::model(), paint_kit::spectrum());
    return tail(frame, f_002D5180);
}
DECOMP_PORT(002D5390, kDiffNoResult)

// TextureShrinkLevels
static void decomp_002D53C8(void) {
    Frame frame(0x250);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v56;
    int32_t v10 = 0;
    int32_t v12 = 1;
    int32_t v18 = call(f_00351C10, 0x2D5408, b, frame.sp, 0);
    if (v18 != 0) {
        for (;;) {
            int32_t v25 = 1 << (v10 & 0x1F);
            int32_t v37 = v10 * 0x24;
            int32_t v38 = frame.sp + v37 + 0x30;
            call(f_0033EDA8, 0x2D5450, v38, quotient(0x200, v25), quotient(0x100, v25), 3);
            call(f_00348C40, 0x2D5458, v38);
            if (v12 == 0) {
                call(f_00342A00, 0x2D5494, frame.sp + v37 + 0xC, 0, 0);
                v56 = self;
            } else {
                v12 = 0;
                call(f_00342778, 0x2D5470, frame.sp, 0, 0);
                call(f_00351DB0, 0x2D5478);
                v56 = self;
            }
            v18 = call(f_00351C10, 0x2D54A4, v56, frame.sp + 0x1A0, v10);
            int32_t v68 = v18;
            if (v68 == 0) {
                ++v10;
            } else {
                call(f_00348C40, 0x2D54B8, frame.sp + 0x1A0);
                call(f_00342778, 0x2D54D0, v10 * 0x24 + frame.sp + 0x30, 0, 0);
                v18 = call(f_00351DB0, 0x2D54D8);
                ++v10;
                if (v68 != 0) continue;
            }
            int32_t i = 0;
            if (v10 <= 0) break;
            for (;;) {
                int32_t v90 = i * 0x24;
                ++i;
                call(f_0033EE80, 0x2D5500, v90 + frame.sp + 0x30);
                v18 = i < v10;
                if (v18 == 0) return ret(v18);
            }
        }
    }
    return ret(v18);
}
DECOMP_PORT(002D53C8, 0)

// PaintStandardColours
static void decomp_002D5538(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp + 0x40) = (int32_t)0xFF000000u;
    i32(frame.sp + 0x48) = (int32_t)0xFF404040u;
    i32(frame.sp + 0x4C) = (int32_t)0xFF00007Fu;
    i32(frame.sp + 0x50) = (int32_t)0xFF007F00u;
    i32(frame.sp + 0x44) = -1;
    u64(frame.sp + 0x20) = u64(frame.sp + 0x40);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x48);
    i32(frame.sp + 0x30) = i32(frame.sp + 0x50);
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    i32(frame.sp + 0x10) = i32(frame.sp + 0x30);
    uint64_t v20 = u64(frame.sp);
    uint64_t v21 = u64(frame.sp + 8);
    int32_t v22 = i32(frame.sp + 0x10);
    u64(self) = v20;
    u64(self + 8) = v21;
    i32(self + 0x10) = v22;
    if (b == 3) i32(self) = -1;
    return ret(v20);
}
DECOMP_PORT(002D5538, 0)

// DrawTextureBox
static void decomp_002D5608(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r19 = x0 + x2;
    Num r21 = x1 - x3;
    int32_t v22 = call(f_00294D40, 0x2D564C);
    call(f_0034F928, 0x2D565C, self, v22);
    call(f_00297298, 0x2D5688, frame.sp, 0xFFFFFF, x0, x1, Num(0.0f), Num(0.0f), Num(0.0f));
    call(f_00297298, 0x2D56AC, frame.sp + 0x20, 0xFFFFFF, r19, x1, Num(0.0f), Num(1.0f), Num(0.0f));
    call(f_00297298, 0x2D56D0, frame.sp + 0x40, 0xFFFFFF, x0, r21, Num(0.0f), Num(0.0f), Num(1.0f));
    call(f_00297298, 0x2D56F4, frame.sp + 0x60, 0xFFFFFF, r19, r21, Num(0.0f), Num(1.0f), Num(1.0f));
    int32_t v83 = i32(0x41B758);
    u64(frame.sp + 0x80) = u64(0x41B750);
    i32(frame.sp + 0x88) = v83;
    call(f_0034DB70, 0x2D5730, frame.sp, kKeep, frame.sp + 0x80, 6);
    return ret(call(f_0034F888, 0x2D5738));
}
DECOMP_PORT(002D5608, 0)

// PaintShopRun
static void decomp_002D5760(void) {
    Frame frame(0x70);
    int32_t v7 = -1;
    int32_t i = 0;
    int32_t v10 = call(f_002E2EC8, 0x2D5788);
    call(f_002DE108, 0x2D5790);
    call(f_002E06A0, 0x2D5798);
    call(f_002E2F68, 0x2D57A0);
    call(f_002E52E0, 0x2D57A8);
    call(f_002E2F98, 0x2D57B0);
    for (;;) {
        if (i >= call(f_002E1BB0, 0x2D57D8) || v7 != -1) {
            call(f_002E2318, 0x2D57F4, v7);
            call(f_002D4278, 0x2D57FC);
            call(f_002D5390, 0x2D5804);
            if (call(f_002D6240, 0x2D5810, paint_page::car_picture(), frame.sp) == 0) {
                call(f_00331E48, 0x2D5830, 0x41C0A0 /* "Paintkit: no texture generated, no car saved.  Did you not a" */);
            } else {
                call(f_002D4698, 0x2D5820, i32(frame.sp));
            }
            call(f_002D4170, 0x2D5838);
            call(f_00132798, 0x2D5840, 0x41C090 /* "paintkit.res" */);
            paint_page::car_picture() = -1;
            call(f_002E2EB8, 0x2D584C);
            call(f_002E23A8, 0x2D5854);
            call(f_002E44D8, 0x2D585C);
            call(f_002E52D0, 0x2D5864);
            call(f_002E2F58, 0x2D586C);
            call(f_002E0098, 0x2D5874);
            call(f_002DDFB8, 0x2D587C);
            return ret(call(f_002E2ED8, 0x2D5884, v10));
        }
        int32_t v38 = call(f_002E1D18, 0x2D57C0, i);
        v7 = v38 == paint_page::car_picture() ? i : v7;
        ++i;
    }
}
DECOMP_PORT_INSIDE(002D5760, kDiffNoResult)

// PaintSaveRegister
static void decomp_002D58A8(void) {
    Frame frame(0x10);
    call(f_002DA430, 0x2D58B8);
    return tail(frame, f_00338398, 0x50616E74, 1, paint_save::designs(), 0x41014, 0x2D4298);
}
DECOMP_PORT(002D58A8, kDiffNoResult)

// CareerFreeRoamRun
static void decomp_002D58E8(void) {
    Frame frame(0xC0);
    i32(0x3D81D0) = 1;
    int32_t v24 = i32(0x3D8194);
    i32(frame.sp + 0x14) = 0x41C108 /* "^paint2.tex" */;
    i32(frame.sp + 0x10) = v24;
    i32(frame.sp + 0x18) = 0x41C118 /* "^paint3.tex" */;
    i32(frame.sp + 0x1C) = 0x41C128 /* "^paint4.tex" */;
    u64(frame.sp) = u64(frame.sp + 0x10);
    u64(frame.sp + 8) = u64(frame.sp + 0x18);
    i32(0x3D81D4) = call(f_003517F0, 0x2D5994, i32(frame.sp), 0, 0x200, 0x100, 0x17);
    int32_t v36 = i32(0x3D8194);
    i32(frame.sp + 0x14) = 0x41C108 /* "^paint2.tex" */;
    i32(frame.sp + 0x10) = v36;
    i32(frame.sp + 0x18) = 0x41C118 /* "^paint3.tex" */;
    i32(frame.sp + 0x1C) = 0x41C128 /* "^paint4.tex" */;
    u64(frame.sp) = u64(frame.sp + 0x10);
    u64(frame.sp + 8) = u64(frame.sp + 0x18);
    i32(0x3D81E4) = -1;
    i32(0x3D81D8) = call(f_003517F0, 0x2D59EC, i32(frame.sp + 4), 0, 0x200, 0x100, 0x17);
    int32_t v48 = i32(0x3D8194);
    i32(frame.sp + 0x14) = 0x41C108 /* "^paint2.tex" */;
    i32(frame.sp + 0x10) = v48;
    i32(frame.sp + 0x18) = 0x41C118 /* "^paint3.tex" */;
    i32(frame.sp + 0x1C) = 0x41C128 /* "^paint4.tex" */;
    u64(frame.sp) = u64(frame.sp + 0x10);
    u64(frame.sp + 8) = u64(frame.sp + 0x18);
    i32(0x3D81E8) = -1;
    i32(0x3D81DC) = call(f_003517F0, 0x2D5A44, i32(frame.sp + 8), 0, 0x200, 0x100, 0x17);
    int32_t v60 = i32(0x3D8194);
    i32(frame.sp + 0x14) = 0x41C108 /* "^paint2.tex" */;
    i32(frame.sp + 0x10) = v60;
    i32(frame.sp + 0x18) = 0x41C118 /* "^paint3.tex" */;
    i32(frame.sp + 0x1C) = 0x41C128 /* "^paint4.tex" */;
    u64(frame.sp) = u64(frame.sp + 0x10);
    u64(frame.sp + 8) = u64(frame.sp + 0x18);
    i32(0x3D81EC) = -1;
    i32(0x3D81E0) = call(f_003517F0, 0x2D5A9C, i32(frame.sp + 0xC), 0, 0x200, 0x100, 0x17);
    i32(0x3D81F0) = -1;
    int32_t v71 = paint_save::designs();
    if (i32(v71) > 0) {
        int32_t i = 0;
        call(f_00132890, 0x2D5AC0, 0x41C090 /* "paintkit.res" */);
        for (;;) {
            if (i >= call(f_002E1BB0, 0x2D5B08)) {
                paint_page::car_picture() = -1;
                v71 = call(f_00132798, 0x2D5B20, 0x41C090 /* "paintkit.res" */);
                break;
            }
            int32_t v90 = call(f_002E1D18, 0x2D5AD0, i);
            paint_page::car_picture() = v90;
            ++i;
            if (call(f_002D6240, 0x2D5AE0, v90, frame.sp + 0x20) != 0) {
                call(f_002D3B98, 0x2D5AF0);
                call(f_002D4698, 0x2D5AF8, i32(frame.sp + 0x20));
                call(f_002D4170, 0x2D5B00);
            }
        }
    }
    return ret(v71);
}
DECOMP_PORT_INSIDE(002D58E8, kDiffNoResult)

// PaintOnlyInCareer
static void decomp_002D5B50(void) {
    return tail(f_00331DF0, 0x41C210 /* "Paintkit only supported in career mode now." */);
}
DECOMP_PORT(002D5B50, kDiffNoResult)

// PaintDeleteDesign
static void decomp_002D5B60(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v37;
    int32_t v3 = paint_save::designs();
    int32_t i = 0;
    if (i32(v3) > 0) {
        int32_t v10 = 0;
        for (;;) {
            if (i32(v3 + v10 + 4) != self) {
                ++i;
                v10 += 0x10404;
                if (i >= i32(v3)) break;
            } else {
                i32(frame.sp) = i;
                int32_t v16 = paint_save::designs();
                int32_t v17 = i32(v16);
                i32(v16) = v17 - 1;
                int32_t v19 = i32(frame.sp);
                v20 = v19 < v17 - 1;
                if (v20 == 0) return ret(v20);
                int32_t v29 = v19 * 0x10404;
                for (;;) {
                    int32_t v31 = v29 + paint_save::designs();
                    int32_t v32 = v31 + 0x10408;
                    int32_t v33 = v31 + 4;
                    if (((v32 | v33) & 7) == 0) {
                        v37 = v19 + 1;
                        int32_t v45 = v32 + 0x10400;
                        for (;;) {
                            uint64_t v47 = u64(v32 + 8);
                            uint64_t v48 = u64(v32 + 0x10);
                            uint64_t v49 = u64(v32 + 0x18);
                            u64(v33) = u64(v32);
                            u64(v33 + 8) = v47;
                            u64(v33 + 0x10) = v48;
                            u64(v33 + 0x18) = v49;
                            v32 += 0x20;
                            v33 += 0x20;
                            if (v32 == v45) break;
                        }
                    } else {
                        v37 = v19 + 1;
                        int32_t v39 = v32 + 0x10400;
                        for (;;) {
                            uint64_t v41 = u64(v32 + 8);
                            uint64_t v42 = u64(v32 + 0x10);
                            uint64_t v43 = u64(v32 + 0x18);
                            u64(v33) = u64(v32);
                            u64(v33 + 8) = v41;
                            u64(v33 + 0x10) = v42;
                            u64(v33 + 0x18) = v43;
                            v32 += 0x20;
                            v33 += 0x20;
                            if (v32 == v39) break;
                        }
                    }
                    i32(v33) = i32(v32);
                    v19 = v37;
                    v20 = v19 < i32(paint_save::designs());
                    v29 = v19 * 0x10404;
                    if (v20 == 0) return ret(v20);
                }
            }
        }
    }
    v20 = 0;
    return ret(v20);
}
DECOMP_PORT(002D5B60, kDiffNoResult)

// PaintDropCarTexture
static void decomp_002D5CF0(void) {
    Frame frame(0x70);
    int32_t v44;
    int32_t v45;
    int32_t v10 = paint_save::designs();
    int32_t v12 = 0;
    if (i32(v10) > 0) {
        for (;;) {
            int32_t v17 = paint_save::designs();
            int32_t v25 = i32(v17 + v12 * 0x10404 + 4);
            int32_t v40 = v25 == i32(0x3D81F0) ? 3 : (v25 == i32(0x3D81EC) ? 2 : (v25 == i32(0x3D81E8) ? 1 : (v25 == i32(0x3D81E4) ? 0 : -1)));
            int32_t v41 = v12 + 1;
            if (v40 != v12) {
                int32_t i = 0;
                if (i32(v17) <= 0) {
                    v44 = v12 * 4;
                    v45 = v40 * 4;
                } else {
                    v44 = v12 * 4;
                    v45 = v40 * 4;
                    for (;;) {
                        ++i;
                        if (i >= i32(paint_save::designs())) break;
                    }
                }
                call(f_00351F20, 0x2D5DF8, i32(v44 + 0x3D81D4), i32(v45 + 0x3D81D4));
                i32(v44 + 0x3D81E4) = i32(v45 + 0x3D81E4);
                i32(v45 + 0x3D81E4) = -1;
            }
            v12 = v41;
            v10 = v12 < i32(paint_save::designs());
            if (v10 == 0) break;
        }
    }
    return ret(v10);
}
DECOMP_PORT(002D5CF0, kDiffNoResult)

// PaintShopStaticInit2
static void decomp_002D5E50(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2D5E64, 0x4A8BC0);
    i32(0x4A8BA4) = 0x7F000000;
    i32(0x4A8BA0) = -1;
    i32(0x4A8BAC) = 0x7B;
    i32(0x4A8BA8) = 0;
    i32(0x4A8BB8) = 0;
    i32(0x4A8BB0) = 0;
    i32(0x4A8BB4) = 0;
    return ret(-1);
}
DECOMP_PORT(002D5E50, 0)

// PaintTextureOfCar
static void decomp_002D5EB0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v9 = -1;
    int32_t i = 0;
    for (;;) {
        if (i >= call(f_002E1BB0, 0x2D5F24) || v9 != -1) {
            int32_t v33 = v9;
            if (v9 != -1) call(f_002D6240, 0x2D5F4C, v33, frame.sp + 0x20);
            i32(frame.sp + 0x10) = i32(0x3D8194);
            i32(frame.sp + 0x14) = 0x41C108 /* "^paint2.tex" */;
            i32(frame.sp + 0x18) = 0x41C118 /* "^paint3.tex" */;
            i32(frame.sp + 0x1C) = 0x41C128 /* "^paint4.tex" */;
            u64(frame.sp) = u64(frame.sp + 0x10);
            u64(frame.sp + 8) = u64(frame.sp + 0x18);
            return ret(i32(frame.sp + i32(frame.sp + 0x20) * 4));
        }
        int32_t v27 = call(f_002E4280, 0x2D5F08, i);
        if (i32(v27 + 4) == self) v9 = i32(v27);
        ++i;
    }
}
DECOMP_PORT(002D5EB0, 0)

// PaintCarHasDesign
static void decomp_002D5FC8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v31;
    if (call(f_002DE250, 0x2D5FEC) == 0) {
        v31 = 0;
    } else {
        int32_t v14 = -1;
        int32_t i = 0;
        for (;;) {
            if (i >= call(f_002E1BB0, 0x2D602C) || v14 != -1) {
                int32_t v29 = v14;
                if (v14 == -1) {
                    v31 = 0;
                    break;
                }
                v31 = call(f_002D6240, 0x2D6050, v29, frame.sp);
                break;
            }
            int32_t v24 = call(f_002E4280, 0x2D6010, i);
            if (i32(v24 + 4) == self) v14 = i32(v24);
            ++i;
        }
    }
    return ret(v31);
}
DECOMP_PORT(002D5FC8, 0)

// PaintForgetDesigns
static void decomp_002D6088(void) {
    i32(paint_save::designs()) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002D6088, kDiffNoResult)

// PaintHasCar
static void decomp_002D6098(void) {
    return ret(~paint_page::car_picture() != 0);
}
DECOMP_PORT(002D6098, 0)

// PaintSetCar
static void decomp_002D60B0(void) {
    const int32_t self = arg(0);
    paint_page::car_picture() = self;
    return ret(0x3E0000);
}
DECOMP_PORT(002D60B0, kDiffNoResult)

// PaintFreeCarTextures
static void decomp_002D60C0(void) {
    Frame frame(0x50);
    int32_t v6 = i32(0x3D81D0);
    if (v6 == 1) {
        call(f_00354EE0, 0x2D60FC, i32(0x3D81D4));
        i32(0x3D81D4) = -1;
        i32(0x3D81E4) = -1;
        call(f_00354EE0, 0x2D6110, i32(0x3D81D8));
        i32(0x3D81D8) = -1;
        i32(0x3D81E8) = -1;
        call(f_00354EE0, 0x2D6124, i32(0x3D81DC));
        i32(0x3D81DC) = -1;
        i32(0x3D81EC) = -1;
        v6 = call(f_00354EE0, 0x2D6138, i32(0x3D81E0));
        i32(0x3D81E0) = -1;
        i32(0x3D81F0) = -1;
    }
    i32(0x3D81D0) = 0;
    return ret(v6);
}
DECOMP_PORT(002D60C0, kDiffNoResult)

// PaintDesignsEnd
static void decomp_002D6160(void) {
    Frame frame(0x20);
    call(f_002DA7E0, 0x2D6174);
    int32_t v9 = call(f_0012DC30, 0x2D617C, paint_save::designs());
    paint_save::designs() = 0;
    return ret(v9);
}
DECOMP_PORT(002D6160, kDiffNoResult)

// PaintDesignsBegin
static void decomp_002D6190(void) {
    Frame frame(0x20);
    call(f_002DA810, 0x2D61A4);
    int32_t v12 = call(f_0012E870, 0x2D61B8, 0x41014, 0x41C200 /* "PaintkitSave" */);
    paint_save::designs() = v12;
    call(f_003A5FD0, 0x2D61D0, v12, 0, 0x41014);
    i32(0x3D81D0) = 0;
    i32(paint_save::designs()) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002D6190, kDiffNoResult)

// ColourSwapBytes
static void decomp_002D61F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00297B40, 0x2D620C, self, frame.sp, frame.sp + 1, frame.sp + 2, frame.sp + 3);
    return ret((u8(frame.sp) << 0x18) | u8(frame.sp + 1) | ((u8(frame.sp + 2) * 0x100) | (u8(frame.sp + 3) << 0x10)));
}
DECOMP_PORT(002D61F0, 0)

// PaintFindDesign
static void decomp_002D6240(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t i = 0;
    if (i32(paint_save::designs()) > 0) {
        int32_t v6 = 0;
        for (;;) {
            int32_t v8 = paint_save::designs();
            if (i32(v8 + v6 + 4) == self) {
                i32(b) = i;
                return ret(1);
            }
            ++i;
            v6 += 0x10404;
            if (i >= i32(v8)) break;
        }
    }
    return ret(0);
}
DECOMP_PORT(002D6240, 0)

// BoxesOverlap
static void decomp_002D62A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v2 = e < self;
    int32_t v3 = 0;
    int32_t v4 = 0;
    if (v2 == 0) v4 = c >= e;
    int32_t v9 = f < b;
    int32_t v10 = self < e;
    if (v9 == 0) v3 = d >= f;
    int32_t v13 = b < f;
    if (v10 == 0) v4 = g >= self ? 1 : v4;
    if (v13 == 0) v3 = h >= b ? 1 : v3;
    if (v2 == 0 && c >= g) {
        v4 = 1;
    } else if (v10 == 0 && g >= c) v4 = 1;
    if (v9 == 0 && d >= h) {
        v3 = 1;
    } else if (v13 == 0 && h >= d) v3 = 1;
    int32_t v24 = 0;
    if (v4 != 0) v24 = v3 != 0;
    return ret(v24);
}
DECOMP_PORT(002D62A0, 0)

// PaintToCarTexture
static void decomp_002D6348(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    call(f_0033EDA8, 0x2D636C, frame.sp, 0x200, 0x100, 5);
    call(f_00348C40, 0x2D6374, frame.sp);
    call(f_002D7CC8, 0x2D6384, paint_kit::brush(), frame.sp);
    int32_t v24 = call(f_00354E78, 0x2D638C, self);
    call(f_00347810, 0x2D639C, v24, frame.sp);
    if (v24 == 0) {
        call(f_00331DF0, 0x2D63BC, 0x41C1C8 /* "Paintkit: Couldn't grab dest texture for palettize" */);
    } else {
        call(f_00354E28, 0x2D63AC);
    }
    return ret(call(f_0033EE80, 0x2D63C4, frame.sp));
}
DECOMP_PORT(002D6348, kDiffNoResult)

// SpectrumWidth
static void decomp_002D63D8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v16 = i32(0x3D81AC);
    int32_t v19 = -1;
    if (v16 != -1) {
        if (call(f_00351C10, 0x2D6424, v16, frame.sp, 0) == 0) {
            v19 = call(f_00331E48, 0x2D6484, 0x41B760 /* "Can't grab texture!" */);
        } else {
            call(f_002DA338, 0x2D6434, frame.sp);
            int32_t v33 = paint_kit::decals();
            call_at(i32(i32(v33 + 0x14) + 0x5C), 0x2D645C, v33, frame.sp, b, c, d, e);
            v19 = call(f_00351DB0, 0x2D6464);
            if (self != 0) v19 = call(f_0028D6E8, 0x2D6474, self);
        }
    }
    return ret(v19);
}
DECOMP_PORT(002D63D8, 0)

// SpectrumHeight
static void decomp_002D64A8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v4 = -1;
    int32_t v8 = i32(0x3D81AC);
    if (v8 != -1) {
        if (call(f_00351C10, 0x2D64D4, v8, frame.sp, 0) == 0) {
            v4 = call(f_00331E48, 0x2D6524, 0x41B760 /* "Can't grab texture!" */);
        } else {
            call(f_002DA338, 0x2D64E4, frame.sp);
            int32_t v20 = paint_kit::decals();
            call_at(i32(i32(v20 + 0x14) + 0x20), 0x2D64FC, v20, frame.sp);
            v4 = call(f_00351DB0, 0x2D6504);
            if (self != 0) v4 = call(f_0028D6E8, 0x2D6514, self);
        }
    }
    return ret(v4);
}
DECOMP_PORT(002D64A8, 0)

// PaintCurrentColour
static void decomp_002D6538(void) {
    Frame frame(0x10);
    int32_t v5 = paint_page::spray(paint_page::page());
    int32_t v9 = call_at(i32(i32(v5 + 0x14) + 0x7C), 0x2D655C, v5);
    return ret(call(f_002D61F0, 0x2D6564, v9));
}
DECOMP_PORT(002D6538, 0)

// ColourChooserKeepInRange
static void decomp_002D6570(void) {
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v1;
    int32_t v4;
    int32_t v6;
    v1 = i32(self + 0x1C);
    if (v1 < 4) {
        if (v1 < 0) {
            v1 = 3;
            i32(self + 0x1C) = 3;
            v4 = i32(self + 0x20);
            goto L2D65A0;
        }
    } else {
        i32(self + 0x1C) = 0;
        v1 = 0;
    }
    v4 = i32(self + 0x20);
L2D65A0:
    if (v4 < 4) {
        v6 = v1 * 4;
        if (v4 < 0) {
            v4 = 3;
            i32(self + 0x20) = 3;
            v6 = v1 * 4;
        }
    } else {
        i32(self + 0x20) = 0;
        v4 = 0;
        v6 = v1 * 4;
    }
    v8 = v6 + v4;
    i32(self + 0x18) = v8;
    return ret(v8);
}
DECOMP_PORT(002D6570, kDiffNoResult)

// ColorChooserInit
static void decomp_002D65D8(void) {
    const int32_t self = arg(0);
    page::holder(self) = 0;
    page::kind(self) = 0x41C240;
    i32(self + 0x18) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x1C) = 0;
    return ret(self);
}
DECOMP_PORT(002D65D8, 0)

// BaseColourGet
static void decomp_002D6600(void) {
    const int32_t self = arg(0);
    return ret(i32(self));
}
DECOMP_PORT(002D6600, 0)

// BaseColourOfCar
static void decomp_002D6608(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = call(f_002E4440, 0x2D6624, paint_page::car_picture());
    int32_t v12 = call(f_0012A460, 0x2D662C, i32(v8 + 4));
    i32(self) = call(f_002D61F0, 0x2D6634, i32(v12 + 0x3C));
    return ret(self);
}
DECOMP_PORT(002D6608, 0)

// CarLocationSetNeighbour
static void decomp_002D6650(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v20;
    int32_t v38;
    v20 = e;
    i32(self + (c * 4 + b * 0x10) + 0x174) = d;
    if (v20 == 5) {
        if (c == 1) {
            v20 = 0;
        } else {
            if (c >= 2) {
                if (c == 2) {
                    v20 = 3;
                    goto L2D66FC;
                }
                if (c == 3) {
                    v20 = 2;
                    goto L2D66FC;
                }
            } else if (c == 0) {
                v20 = 1;
                goto L2D66FC;
            }
            call(f_00331DF0, 0x2D66FC, 0x41BD88 /* "Unknown direction %d" */, c, c, d, e);
        }
    }
L2D66FC:
    v38 = self + (v20 * 4 + d * 0x10) + 0x174;
    i32(v38) = b;
    return ret(v38);
}
DECOMP_PORT(002D6650, kDiffNoResult)

// CarLocationCurrent
static void decomp_002D6730(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x16C) * 0x34 + self);
}
DECOMP_PORT(002D6730, 0)

// CarLocationGetBox
static void decomp_002D6748(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v6 = b * 0x34 + self;
    i32(c) = i32(v6);
    i32(d) = i32(v6 + 4);
    i32(e) = i32(v6 + 8);
    i32(f) = i32(v6 + 0xC);
    i32(g) = i32(v6 + 0x2C);
    int32_t v17 = i32(v6 + 0x30);
    i32(h) = v17;
    return ret(v17);
}
DECOMP_PORT(002D6748, 0)

// CarLocationGetTurn
static void decomp_002D6788(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = call(f_002D6730, 0x2D679C, self);
    int32_t v11 = i32(v7 + 0x10);
    i32(b) = i32(v7 + 0x14);
    return ret(v11);
}
DECOMP_PORT(002D6788, 0)

// CarLocationGetRect
static void decomp_002D67B8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v16 = call(f_002D6730, 0x2D67E4, self);
    i32(b) = i32(v16);
    i32(c) = i32(v16 + 4);
    i32(d) = i32(v16 + 8);
    i32(e) = i32(v16 + 0xC);
    return ret(v16);
}
DECOMP_PORT(002D67B8, 0)

// CarLocationName
static void decomp_002D6820(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    uint64_t v5 = u64(0x41BC98);
    uint64_t v6 = u64(0x41BCA0);
    u64(frame.sp) = u64(0x41BC90);
    u64(frame.sp + 8) = v5;
    u64(frame.sp + 0x10) = v6;
    i32(frame.sp + 0x18) = i32(0x41BCA8);
    return ret(i32(frame.sp + i32(self + 0x16C) * 4));
}
DECOMP_PORT(002D6820, 0)

// CarLocationSetModel
static void decomp_002D6880(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x170) = b;
    i32(self + 0x1E4) = 1;
    return ret(1);
}
DECOMP_PORT(002D6880, 0)

// CarLocationControlInit
static void decomp_002D6890(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x170) = 0;
    i32(self + 0x16C) = 0;
    i32(self + 0x1E8) = 0x41C2A0;
    call(f_002D3048, 0x2D68B8, self);
    call(f_002D31F0, 0x2D68C0, self);
    i32(self + 0x1E4) = 0;
    return ret(self);
}
DECOMP_PORT(002D6890, 0)

// SprayControlRecentre
static void decomp_002D68D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v11 = paint_page::car_view(paint_page::page());
    call_at(i32(i32(v11 + 0x1E8) + 0x1C), 0x2D6910, v11, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v21 = i32(frame.sp + 0xC);
    spray_control::x(self) = to_float(i32(frame.sp + 8)) * 0.5f;
    spray_control::y(self) = to_float(v21) * 0.5f;
    return ret(call(f_002D2570, 0x2D6950, self));
}
DECOMP_PORT(002D68D8, 0)

// SprayControlKeepInside
static void decomp_002D6960(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v23 = paint_page::car_view(paint_page::page());
    call_at(i32(i32(v23 + 0x1E8) + 0x1C), 0x2D69B8, v23, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v31 = spray_control::changed_left(self);
    int32_t v32 = spray_control::changed_top(self);
    int32_t v33 = spray_control::changed_right(self);
    int32_t v35 = spray_control::changed_bottom(self);
    int32_t v37 = i32(frame.sp);
    int32_t v39 = i32(frame.sp + 4);
    int32_t v42 = v33 < d ? d : v33;
    int32_t v44 = v35 < e ? e : v35;
    int32_t v45 = b < v31 ? b : v31;
    int32_t v46 = c < v32 ? c : v32;
    int32_t v47 = v37 + i32(frame.sp + 8);
    int32_t v48 = v39 + i32(frame.sp + 0xC);
    int32_t v54 = v44 >= v48 ? v48 : v44;
    spray_control::changed_bottom(self) = v54;
    spray_control::changed_left(self) = v37 >= v45 ? v37 : v45;
    spray_control::changed_top(self) = v39 >= v46 ? v39 : v46;
    spray_control::changed_right(self) = v42 >= v47 ? v47 : v42;
    return ret(v54);
}
DECOMP_PORT(002D6960, 0)

// SprayControlStepColour
static void decomp_002D6A50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = spray_control::colour_count(self);
    int32_t v4 = spray_control::colour(self) + b;
    int32_t v5 = v4 < v2;
    spray_control::colour(self) = v4;
    if (v5 == 0) {
        spray_control::colour(self) = 0;
        return ret(v5);
    }
    if (v4 < 0) spray_control::colour(self) = v2 - 1;
    return ret(v2 - 1);
}
DECOMP_PORT(002D6A50, 0)

// SprayControlColour
static void decomp_002D6A88(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(page::kind(self) + 0x7C), 0x2D6AA0, self, spray_control::colour(self)));
}
DECOMP_PORT(002D6A88, 0)

// SprayControlColourOrBase
static void decomp_002D6AB0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7;
    if (spray_control::colour_count(self) != 0) {
        v7 = call_at(i32(page::kind(self) + 0x7C), 0x2D6AE0, self, spray_control::colour(self));
    } else {
        v7 = paint_page::base_colour(paint_page::page());
    }
    return ret(call(f_002D61F0, 0x2D6AEC, v7));
}
DECOMP_PORT(002D6AB0, 0)

// SprayControlFindColour
static void decomp_002D6AF8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v63;
    int32_t v7 = 0;
    int32_t v11 = page::kind(self);
    for (;;) {
        v16 = call_at(i32(v11 + 0x7C), 0x2D6B30, self, v7);
        if (v16 == b) break;
        ++v7;
        v16 = call_at(i32(page::kind(self) + 0x7C), 0x2D6B4C, self, v7);
        if (v16 == b) break;
        ++v7;
        v16 = call_at(i32(page::kind(self) + 0x7C), 0x2D6B68, self, v7);
        if (v16 == b) break;
        ++v7;
        v16 = call_at(i32(page::kind(self) + 0x7C), 0x2D6B84, self, v7);
        if (v16 == b) break;
        ++v7;
        v16 = call_at(i32(page::kind(self) + 0x7C), 0x2D6BA0, self, v7);
        if (v16 == b) break;
        ++v7;
        v16 = call_at(i32(page::kind(self) + 0x7C), 0x2D6BBC, self, v7);
        if (v16 == b) break;
        ++v7;
        v16 = call_at(i32(page::kind(self) + 0x7C), 0x2D6BD8, self, v7);
        if (v16 == b) break;
        v63 = v7 + 1;
        v16 = call_at(i32(page::kind(self) + 0x7C), 0x2D6BF4, self, v63);
        if (v16 == b) {
            spray_control::colour(self) = v63;
            return ret(v16);
        }
        v7 = v63 + 1;
        if (v7 >= 0x10) {
            int32_t v70 = spray_control::colour_count(self);
            if (v70 >= 0x10) {
                int32_t v74 = spray_control::next_replaced(self);
                spray_control::colour(self) = v74;
                spray_control::next_replaced(self) = v74 + 1;
                if (v74 == 0xF) spray_control::next_replaced(self) = 0;
            } else {
                spray_control::colour(self) = v70;
                spray_control::colour_count(self) = v70 + 1;
            }
            v16 = self + spray_control::colour(self) * 4;
            i32(v16 + 0xA0) = b;
            return ret(v16);
        }
        v11 = page::kind(self);
    }
    spray_control::colour(self) = v7;
    return ret(v16);
}
DECOMP_PORT(002D6AF8, 0)

// SprayControlStepSize
static void decomp_002D6C78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = spray_control::radius(self) + b;
    int32_t v8 = 1 < v6 ? v6 : 1;
    spray_control::radius(self) = 6 >= v8 ? v8 : 7;
    return ret(v6);
}
DECOMP_PORT(002D6C78, kDiffNoResult)

// SprayControlIsPickingSize
static void decomp_002D6CA8(void) {
    const int32_t self = arg(0);
    return ret(spray_control::picks_size(self));
}
DECOMP_PORT(002D6CA8, 0)

// SprayControlHasPainted
static void decomp_002D6CB0(void) {
    const int32_t self = arg(0);
    return ret(spray_control::is_done(self));
}
DECOMP_PORT(002D6CB0, 0)

// SprayControlCopyFromDesign
static void decomp_002D6CB8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v107;
    int32_t v30 = paint_page::car_view(paint_page::page());
    int32_t v34 = 1;
    call_at(i32(i32(v30 + 0x1E8) + 0x34), 0x2D6D38, v30, 0, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC, frame.sp + 0x10, frame.sp + 0x14);
    int32_t v38 = i32(frame.sp + 0x10);
    int32_t v40 = i32(frame.sp + 0x14);
    call(f_00341258, 0x2D6D64, b, v38, v40, v38 + i32(frame.sp + 8), v40 + i32(frame.sp + 0xC), self + 0x24, i32(frame.sp), i32(frame.sp + 4));
    int32_t v51 = paint_page::page();
    for (;;) {
        int32_t v55 = i32(v51 + 0xF8);
        call_at(i32(i32(v55 + 0x1E8) + 0x34), 0x2D6D94, v55, v34, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC, frame.sp + 0x10, frame.sp + 0x14);
        int32_t v66 = i32(frame.sp + 0x10);
        int32_t v68 = i32(frame.sp + 0x14);
        call(f_00341258, 0x2D6DC0, b, v66, v68, v66 + i32(frame.sp + 8), v68 + i32(frame.sp + 0xC), self + 0x24, i32(frame.sp), i32(frame.sp + 4));
        int32_t v80 = v34 + 1;
        int32_t v83 = paint_page::car_view(paint_page::page());
        v34 += 2;
        call_at(i32(i32(v83 + 0x1E8) + 0x34), 0x2D6DF4, v83, v80, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC, frame.sp + 0x10, frame.sp + 0x14);
        int32_t v94 = i32(frame.sp + 0x10);
        int32_t v96 = i32(frame.sp + 0x14);
        call(f_00341258, 0x2D6E20, b, v94, v96, v94 + i32(frame.sp + 8), v96 + i32(frame.sp + 0xC), self + 0x24, i32(frame.sp), i32(frame.sp + 4));
        v107 = v34 < 7;
        if (v107 == 0) return ret(v107);
        v51 = paint_page::page();
    }
}
DECOMP_PORT(002D6CB8, 0)

// SprayControlCopyToDesign
static void decomp_002D6E60(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v107;
    int32_t v30 = paint_page::car_view(paint_page::page());
    int32_t v34 = 1;
    call_at(i32(i32(v30 + 0x1E8) + 0x34), 0x2D6EE0, v30, 0, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC, frame.sp + 0x10, frame.sp + 0x14);
    int32_t v38 = i32(frame.sp);
    int32_t v40 = i32(frame.sp + 4);
    call(f_00341458, 0x2D6F0C, self + 0x24, v38, v40, v38 + i32(frame.sp + 8), v40 + i32(frame.sp + 0xC), b, i32(frame.sp + 0x10), i32(frame.sp + 0x14));
    int32_t v51 = paint_page::page();
    for (;;) {
        int32_t v55 = i32(v51 + 0xF8);
        call_at(i32(i32(v55 + 0x1E8) + 0x34), 0x2D6F3C, v55, v34, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC, frame.sp + 0x10, frame.sp + 0x14);
        int32_t v66 = i32(frame.sp);
        int32_t v68 = i32(frame.sp + 4);
        call(f_00341458, 0x2D6F68, self + 0x24, v66, v68, v66 + i32(frame.sp + 8), v68 + i32(frame.sp + 0xC), b, i32(frame.sp + 0x10), i32(frame.sp + 0x14));
        int32_t v80 = v34 + 1;
        int32_t v83 = paint_page::car_view(paint_page::page());
        v34 += 2;
        call_at(i32(i32(v83 + 0x1E8) + 0x34), 0x2D6F9C, v83, v80, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC, frame.sp + 0x10, frame.sp + 0x14);
        int32_t v94 = i32(frame.sp);
        int32_t v96 = i32(frame.sp + 4);
        call(f_00341458, 0x2D6FC8, self + 0x24, v94, v96, v94 + i32(frame.sp + 8), v96 + i32(frame.sp + 0xC), b, i32(frame.sp + 0x10), i32(frame.sp + 0x14));
        v107 = v34 < 7;
        if (v107 == 0) return ret(v107);
        v51 = paint_page::page();
    }
}
DECOMP_PORT(002D6E60, 0)

// PaintDetailInit
static void decomp_002D7008(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    int32_t v8 = call(f_002E4440, 0x2D7024, paint_page::car_picture());
    call(f_003A7068, 0x2D7040, frame.sp, 0x41BC00 /* "%suibig.res/%s-o.cvs" */, 0x41BC18, i32(v8 + 0xC));
    i32(self) = call(f_00348D08, 0x2D7048, frame.sp);
    i32(self + 4) = 0;
    return ret(self);
}
DECOMP_PORT(002D7008, 0)

// CarNumberIsValid
static void decomp_002D7068(void) {
    const int32_t b = arg(1);
    return ret((uint32_t)b < (uint32_t)0x3E8);
}
DECOMP_PORT(002D7068, 0)

// CarNumberDecalInit
static void decomp_002D7070(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0033EDA8, 0x2D7094, self + 4, 0x80, 0x80, 5);
    int32_t v14 = call(f_002DA7C8, 0x2D709C, 0);
    call(f_003A7068, 0x2D70B0, self, 0x41BB88, v14);
    i32(self + 0x28) = call(f_00298900, 0x2D70BC, 0x41BB90 /* "foo_font.gtx" */);
    return ret(self);
}
DECOMP_PORT(002D7070, 0)

// DecalSetLoaded
static void decomp_002D70D8(void) {
    const int32_t self = arg(0);
    i32(self + 0x370) = 1;
    return ret(1);
}
DECOMP_PORT(002D70D8, 0)

// DecalPlaceIsTaken
static void decomp_002D70E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(~i32(self + b * 4 + 0x354) != 0);
}
DECOMP_PORT(002D70E8, 0)

// DecalPlaceSetTaken
static void decomp_002D7100(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + b * 4 + 0x354) = 1;
    return ret(1);
}
DECOMP_PORT(002D7100, 0)

// DecalHasPicture
static void decomp_002D7118(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1;
    int32_t v2;
    int32_t v4;
    int32_t v5;
    int32_t v10;
    int32_t v11;
    int32_t v12;
    v1 = i32(self + 0x344);
    v2 = 0;
    if (v1 > 0) {
        v4 = self + 0x18;
        v5 = v1 & 3;
        if (v1 > 0) {
            if (v5 == 0) {
                v12 = i32(v4);
                goto L2D7194;
            }
            if (v5 < 2) {
                v11 = i32(v4);
                goto L2D7178;
            }
            if (v5 < 3) {
                v10 = i32(v4);
            } else {
                v4 = self + 0x48;
                if (i32(self + 0x18) == b) return ret(1);
                v2 = 1;
                v10 = i32(v4);
            }
            v4 += 0x30;
            if (v10 == b) return ret(1);
            ++v2;
        }
        v11 = i32(v4);
L2D7178:
        ++v2;
        if (v11 == b) return ret(1);
        v4 += 0x30;
        if (v2 >= v1) return ret(0);
L2D7190:
        for (;;) {
            v12 = i32(v4);
            break;
        }
L2D7194:
        if (v12 != b && i32(v4 + 0x30) != b && i32(v4 + 0x60) != b) {
            v2 += 4;
            if (i32(v4 + 0x90) != b) {
                v4 += 0xC0;
                if (v2 < v1) goto L2D7190;
                return ret(0);
            }
        }
        return ret(1);
    }
    return ret(0);
}
DECOMP_PORT(002D7118, 0)

// DecalPlaceHasSize
static void decomp_002D71D8(void) {
    const int32_t b = arg(1);
    int32_t v7 = i32(0x3D81B0) + b * 0x34;
    int32_t v9 = 0;
    if (i32(v7 + 0x24) != 0) v9 = i32(v7 + 0x28) != 0;
    return ret(v9);
}
DECOMP_PORT(002D71D8, 0)

// DecalSetChanged
static void decomp_002D7208(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x350) == 0) i32(self + 0x350) = 1;
    return ret(1);
}
DECOMP_PORT(002D7208, 0)

// DecalPaletteHasSelection
static void decomp_002D7220(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x5C);
    int32_t v2 = 0;
    if (v1 > 0) {
        int32_t v3 = i32(self + 0x60);
        if (v3 >= 0) v2 = v3 < v1;
    }
    return ret(v2);
}
DECOMP_PORT(002D7220, 0)

// DecalPaletteLoseFocus
static void decomp_002D7240(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x64) = 0;
    return;
}
DECOMP_PORT(002D7240, 0)

// DecalPaletteTakeFocus
static void decomp_002D7248(void) {
    const int32_t self = arg(0);
    i32(self + 0x64) = 1;
    return ret(1);
}
DECOMP_PORT(002D7248, kDiffNoResult)

// DecalPaletteClear
static void decomp_002D7258(void) {
    int32_t v5 = result();
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x5C);
    int32_t i = 0;
    if (v1 > 0) {
        for (;;) {
            v5 = self + i * 4 + 0x18;
            ++i;
            i32(v5) = 0;
            if (i >= v1) break;
        }
    }
    i32(self + 0x5C) = 0;
    return ret(v5);
}
DECOMP_PORT(002D7258, 0)

// DecalPreviewDraw
static void decomp_002D7290(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002D7290, 0)

// DecalPictureSetKind
static void decomp_002D7298(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self) = b;
    return;
}
DECOMP_PORT(002D7298, kDiffNoResult)

// DecalPictureFree
static void decomp_002D72A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8;
    if (i32(self + 0x2C) == 0) {
        v8 = call(f_0033F258, 0x2D72D4, i32(self + 4));
        i32(self + 4) = 0;
    } else {
        v8 = call(f_0033EE80, 0x2D72C4, self + 8);
        i32(self + 4) = 0;
    }
    i32(self + 0x2C) = 0;
    return ret(v8);
}
DECOMP_PORT(002D72A0, 0)

// DecalPictureInit
static void decomp_002D72F0(void) {
    const int32_t self = arg(0);
    i32(self + 0x2C) = 0;
    i32(self) = -2;
    i32(self + 4) = 0;
    return ret(self);
}
DECOMP_PORT(002D72F0, 0)

// ColourChooserClose
static void decomp_002D7308(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v8 = paint_page::page();
    i32(self + 0x18) = -1;
    if (paint_page::one_colour(v8) == 0) {
        call(f_002CE880, 0x2D734C, v8);
        v13 = self;
    } else {
        call(f_002CE898, 0x2D733C, v8);
        v13 = self;
    }
    return tail(frame, f_002CF818, v13);
}
DECOMP_PORT(002D7308, 0)

// SpectrumDrawCursor
static void decomp_002D7360(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v8 = i32(self + 0x1C);
    if (v8 == 0) {
        v33 = i32(self + 0x24);
    } else {
        Num r11 = f32(self + 0x2C);
        Num r12 = f32(self + 0x28);
        int32_t v19 = call(f_00348C40, 0x2D73B4, v8);
        int32_t v25 = call(f_0033FCF8, 0x2D73C4, to_int(r12 + 0.5f), to_int(r11 + 0.5f));
        call(f_00348C40, 0x2D73D0, v19);
        v33 = v25;
    }
    return ret(v33);
}
DECOMP_PORT(002D7360, 0)

// SpectrumControlDraw
static void decomp_002D73F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_002979A8, 0x2D7414, frame.sp, frame.sp + 4, page::left(self), page::top(self));
    int32_t v13 = i32(self + 0x1C);
    return ret(call(f_002972C0, 0x2D7468, i32(self + 0x20), Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(to_float(page::width(self))), Num(to_float(page::height(self))), Num(0.0f), Num(0.0f), Num(to_float(i32(v13 + 8)) * 0.00390625f), Num(to_float(i32(v13 + 0xC)) * 0.015625f)));
}
DECOMP_PORT(002D73F0, 0)

// SpectrumControlClose
static void decomp_002D7478(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x24) = call(f_002D7360, 0x2D748C, self);
    call(f_0033F258, 0x2D7498, i32(self + 0x1C));
    call(f_00354EE0, 0x2D74A0, i32(self + 0x20));
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = -1;
    return ret(-1);
}
DECOMP_PORT(002D7478, 0)

// ColourBoxInit
static void decomp_002D74C0(void) {
    const int32_t self = arg(0);
    page::kind(self) = 0x41C5A0;
    i32(self + 0x4C) = -1;
    page::holder(self) = 0;
    i32(self + 0x48) = 0x41C600;
    i32(self + 0x20) = -1;
    i32(self + 0x24) = (int32_t)0xFF00FF00u;
    f32(self + 0x30) = 1.0f;
    i32(self + 0x44) = 0;
    i32(self + 0x18) = -1;
    i32(self + 0x1C) = 0;
    f32(self + 0x2C) = 1.0f;
    f32(self + 0x28) = 1.0f;
    return ret(self);
}
DECOMP_PORT(002D74C0, kDiffNoResult)

// PaintAskApply
static void decomp_002D7528(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v16;
    if (paint_page::is_changed(self) == 0 && i32(paint_kit::decals() + 0x350) == 0) {
        int32_t v12 = paint_page::spray(self);
        v16 = call_at(i32(i32(v12 + 0x14) + 0x70), 0x2D756C, v12);
        if (v16 == 0) return ret(v16);
    }
    v16 = 1;
    if (call(f_00271D50, 0x2D7588, 0x41B910 /* "Apply" */, 0x41B918 /* "Apply changes?" */, 0) == 0) {
        paint_page::is_applied(self) = 0;
    } else {
        paint_page::is_applied(self) = v16;
    }
    return ret(v16);
}
DECOMP_PORT(002D7528, kDiffNoResult)

// PaintSprayColour
static void decomp_002D75B0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0xFC);
    return ret(call_at(i32(i32(v4 + 0x14) + 0x7C), 0x2D75CC, v4));
}
DECOMP_PORT(002D75B0, 0)

// PaintClearSpray
static void decomp_002D75D8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0xFC);
    return ret(call_at(i32(i32(v4 + 0x14) + 0x74), 0x2D75F4, v4));
}
DECOMP_PORT(002D75D8, 0)

// PaintLoadDesignPixels
static void decomp_002D7600(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0033EDA8, 0x2D762C, frame.sp, 0x100, 0x100, 5);
    call(f_0020B078, 0x2D7644, i32(frame.sp + 4), b + 0x404, b + 4, 0x100, 0x100);
    int32_t v24 = i32(self + 0xFC);
    call_at(i32(i32(v24 + 0x14) + 0x6C), 0x2D7658, v24, frame.sp);
    return ret(call(f_0033EE80, 0x2D7660, frame.sp));
}
DECOMP_PORT(002D7600, 0)

// PaintSaveDesignPixels
static void decomp_002D7678(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0033EDA8, 0x2D76A4, frame.sp, 0x100, 0x100, 5);
    call(f_002D3668, 0x2D76B0, i32(self + 0x100), frame.sp);
    int32_t v21 = i32(self + 0xFC);
    call_at(i32(i32(v21 + 0x14) + 0x64), 0x2D76C4, v21, frame.sp);
    call(f_0020A810, 0x2D76DC, i32(frame.sp + 4), b + 0x404, b + 4, 0x100, 0x100);
    return ret(call(f_0033EE80, 0x2D76E4, frame.sp));
}
DECOMP_PORT(002D7678, 0)

// PaintDecalSlot60
static void decomp_002D76F8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_002CF138, 0x2D7724, self);
    int32_t v21 = paint_kit::decals();
    return ret(call_at(i32(i32(v21 + 0x14) + 0x60), 0x2D7748, v21, b, c, d, e));
}
DECOMP_PORT(002D76F8, 0)

// PaintLocationTurn
static void decomp_002D7768(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0xF8);
    return ret(call_at(i32(i32(v4 + 0x1E8) + 0x20), 0x2D7784, v4));
}
DECOMP_PORT(002D7768, 0)

// PaintLocationBox
static void decomp_002D7790(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0xF8);
    return ret(call_at(i32(i32(v4 + 0x1E8) + 0x1C), 0x2D77AC, v4));
}
DECOMP_PORT(002D7790, kDiffNoResult)

// PaintStepChanged
static void decomp_002D77B8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v93;
    call(f_002CF188, 0x2D77DC, self);
    uint64_t v16 = u64(0x41B8D0);
    uint64_t v17 = u64(0x41B8D8);
    u64(frame.sp) = u64(0x41B8C8);
    u64(frame.sp + 8) = v16;
    u64(frame.sp + 0x10) = v17;
    uint64_t v19 = u64(0x41B8E8);
    u64(frame.sp + 0x18) = u64(0x41B8E0);
    u64(frame.sp + 0x20) = v19;
    if (paint_page::step(self) != i32(frame.sp) && i32(self + 0xE8) == 0) {
        call(f_00271490, 0x2D7868, i32(frame.sp + 4));
    } else {
        call(f_00271420, 0x2D7858, i32(frame.sp + 4));
    }
    uint64_t v34 = u64(0x41B8D0);
    uint64_t v35 = u64(0x41B8D8);
    u64(frame.sp) = u64(0x41B8C8);
    u64(frame.sp + 8) = v34;
    u64(frame.sp + 0x10) = v35;
    uint64_t v37 = u64(0x41B8E8);
    u64(frame.sp + 0x18) = u64(0x41B8E0);
    u64(frame.sp + 0x20) = v37;
    if (paint_page::step(self) != i32(frame.sp + 8) && i32(self + 0xE8) == 0) {
        call(f_00271490, 0x2D78F0, i32(frame.sp + 0xC));
    } else {
        call(f_00271420, 0x2D78E0, i32(frame.sp + 0xC));
    }
    uint64_t v51 = u64(0x41B8D0);
    uint64_t v52 = u64(0x41B8D8);
    u64(frame.sp) = u64(0x41B8C8);
    u64(frame.sp + 8) = v51;
    u64(frame.sp + 0x10) = v52;
    uint64_t v54 = u64(0x41B8E8);
    u64(frame.sp + 0x18) = u64(0x41B8E0);
    u64(frame.sp + 0x20) = v54;
    if (paint_page::step(self) != i32(frame.sp + 0x10) && i32(self + 0xE8) == 0) {
        call(f_00271490, 0x2D7978, i32(frame.sp + 0x14));
    } else {
        call(f_00271420, 0x2D7968, i32(frame.sp + 0x14));
    }
    uint64_t v68 = u64(0x41B8D0);
    uint64_t v69 = u64(0x41B8D8);
    u64(frame.sp) = u64(0x41B8C8);
    u64(frame.sp + 8) = v68;
    u64(frame.sp + 0x10) = v69;
    uint64_t v71 = u64(0x41B8E8);
    u64(frame.sp + 0x18) = u64(0x41B8E0);
    u64(frame.sp + 0x20) = v71;
    if (paint_page::step(self) != i32(frame.sp + 0x18) && i32(self + 0xE8) == 0) {
        call(f_00271490, 0x2D7A00, i32(frame.sp + 0x1C));
    } else {
        call(f_00271420, 0x2D79F0, i32(frame.sp + 0x1C));
    }
    uint64_t v85 = u64(0x41B8D0);
    uint64_t v86 = u64(0x41B8D8);
    u64(frame.sp) = u64(0x41B8C8);
    u64(frame.sp + 8) = v85;
    u64(frame.sp + 0x10) = v86;
    uint64_t v88 = u64(0x41B8E8);
    u64(frame.sp + 0x18) = u64(0x41B8E0);
    u64(frame.sp + 0x20) = v88;
    if (paint_page::step(self) != i32(frame.sp + 0x20) && i32(self + 0xE8) == 0) {
        v93 = call(f_00271490, 0x2D7A88, i32(frame.sp + 0x24));
    } else {
        v93 = call(f_00271420, 0x2D7A78, i32(frame.sp + 0x24));
    }
    return ret(v93);
}
DECOMP_PORT(002D77B8, kDiffNoResult)

// PaintLocationMirrors
static void decomp_002D7AA8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0xF8);
    return ret(call_at(i32(i32(v4 + 0x1E8) + 0x34), 0x2D7AC4, v4));
}
DECOMP_PORT(002D7AA8, kDiffNoResult)

// PaintWasApplied
static void decomp_002D7AD0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xEC));
}
DECOMP_PORT(002D7AD0, 0)

// SprayBrushNothing
static void decomp_002D7AD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002D7AD8, 0)

// PaintShopUnusedNothing7
static void decomp_002D7AE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002D7AE0, 0)

// PaintForgetOutput
static void decomp_002D7AE8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0xB0) = 0;
    return;
}
DECOMP_PORT(002D7AE8, 0)

// TemplateControlDrawOnCanvas
static void decomp_002D7AF0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_002D3668, 0x2D7B10, i32(self + 0x100), b);
    int32_t v13 = paint_page::spray(self);
    if (v13 != 0) v10 = call_at(i32(i32(v13 + 0x14) + 0x20), 0x2D7B2C, v13, b);
    return ret(v10);
}
DECOMP_PORT(002D7AF0, 0)

// BaseColourDelete
static void decomp_002D7B40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    if ((b & 1) == 0) return;
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002D7B40, kDiffNoResult)

// SprayControlFindColourJump
static void decomp_002D7B60(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002D6AF8, self, b);
}
DECOMP_PORT(002D7B60, 0)

// DecalGetPalette
static void decomp_002D7B68(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x31C));
}
DECOMP_PORT(002D7B68, 0)

// DecalIsChanged
static void decomp_002D7B70(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x350));
}
DECOMP_PORT(002D7B70, 0)

// DecalStopHolding
static void decomp_002D7B78(void) {
    const int32_t self = arg(0);
    i32(self + 0x348) = 0;
    return tail(f_002D7248, i32(self + 0x31C));
}
DECOMP_PORT(002D7B78, kDiffNoResult)

// DecalPaletteLoseFocusJump
static void decomp_002D7B88(void) {
    const int32_t self = arg(0);
    return tail(f_002D7240, i32(self + 0x31C));
}
DECOMP_PORT(002D7B88, 0)

// DecalPaletteHasNoFocus
static void decomp_002D7B90(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x31C);
    int32_t v2 = 0;
    if (v1 == 0 || i32(v1 + 0x64) == 0) v2 = 1;
    return ret(v2);
}
DECOMP_PORT(002D7B90, 0)

// DecalGetPlace
static void decomp_002D7BB8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x34C));
}
DECOMP_PORT(002D7BB8, 0)

// DecalSetHeld
static void decomp_002D7BC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x348) = b;
    return;
}
DECOMP_PORT(002D7BC0, 0)

// DecalPaletteFirst
static void decomp_002D7BC8(void) {
    const int32_t self = arg(0);
    i32(self + 0x60) = 0;
    return tail(f_002D0688, self);
}
DECOMP_PORT(002D7BC8, 0)

// DecalPaletteHasFocus
static void decomp_002D7BD8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x64));
}
DECOMP_PORT(002D7BD8, 0)

// DecalPreviewClose
static void decomp_002D7BE0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0033EE80, 0x2D7BF8, self + 0x68);
    call(f_00354EE0, 0x2D7C00, i32(self + 0x58));
    i32(self + 0x58) = -1;
    return ret(-1);
}
DECOMP_PORT(002D7BE0, 0)

// DecalPreviewInit
static void decomp_002D7C18(void) {
    const int32_t self = arg(0);
    i32(self + 0x58) = -1;
    page::kind(self) = 0x41C3C0;
    page::holder(self) = 0;
    i32(self + 0x5C) = 0;
    i32(self + 0x60) = 0;
    i32(self + 0x64) = 0;
    return ret(self);
}
DECOMP_PORT(002D7C18, 0)

// DecalPreviewDestroy
static void decomp_002D7C48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002D7C48, 0)

// ColourChooserColour
static void decomp_002D7C50(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_002D61F0, 0x2D7C74, i32(paint_page::page() + i32(self + 0x1C) * 4 + 0x18)));
}
DECOMP_PORT(002D7C50, 0)

// DecalPaletteInit
static void decomp_002D7C80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x18) = b;
    page::holder(self) = 0;
    page::kind(self) = 0x41C420;
    i32(self + 0x1C) = 0;
    return ret(self);
}
DECOMP_PORT(002D7C80, 0)

// PaintIsStep1
static void decomp_002D7CA0(void) {
    return ret(paint_page::step(paint_page::page()) == 1);
}
DECOMP_PORT(002D7CA0, 0)

// ColourChooserCloseJump
static void decomp_002D7CB8(void) {
    const int32_t self = arg(0);
    return tail(f_002D7308, i32(self + 0x18));
}
DECOMP_PORT(002D7CB8, 0)

// DecalPaletteDestroy
static void decomp_002D7CC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002D7CC0, 0)

// SprayBrushDrawWhole
static void decomp_002D7CC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002D97B8, self, b, 0, 0, i32(self + 0x134) - 1, i32(self + 0x138) - 1);
}
DECOMP_PORT(002D7CC8, kDiffNoResult)

// SprayBrushClose
static void decomp_002D7CE8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    call(f_002D7790, 0x2D7D28, paint_page::page(), frame.sp + 0x40, frame.sp + 0x44, frame.sp + 0x48, frame.sp + 0x4C);
    int32_t v21 = i32(frame.sp + 0x40);
    int32_t v23 = i32(frame.sp + 0x44);
    call(f_00348CC8, 0x2D7D4C, self + 0x164, v21, v23, v21 + i32(frame.sp + 0x48), v23 + i32(frame.sp + 0x4C));
    int32_t v32 = spray_brush::under_left(self);
    int32_t v33 = spray_brush::under_top(self);
    int32_t v39 = spray_brush::under_right(self) - v32;
    int32_t v41 = spray_brush::under_bottom(self) - v33;
    call(f_00341258, 0x2D7D88, self + 0x1B0, 0, 0, v39, v41, self + 0x164, v32, v33);
    int32_t v57 = spray_brush::under_left(self);
    int32_t v61 = to_int(spray_brush::y(self) + 0.5f);
    int32_t v62 = spray_brush::under_top(self);
    int32_t v64 = i32(frame.sp + 0x40) + to_int(spray_brush::x(self) + 0.5f);
    int32_t v65 = i32(frame.sp + 0x44) + v61;
    spray_brush::changed_right(self) = v64;
    spray_brush::changed_bottom(self) = v65;
    spray_brush::changed_left(self) = v64;
    spray_brush::changed_top(self) = v65;
    call(f_002D96D0, 0x2D7DE8, self, v57, v62, v57 + v39, v62 + v41, v61);
    int32_t v70 = i32(self + 0x134);
    int32_t v72 = i32(self + 0x138);
    call(f_002D97B8, 0x2D7E14, self, self + 0x12C, 0, 0, v70 - 1, v72 - 1);
    if (call(f_00351C10, 0x2D7E28, i32(0x3D81AC), frame.sp + 0x10, 0) == 0) {
        call(f_00331E48, 0x2D7E98, 0x41B760 /* "Can't grab texture!" */);
    } else {
        call(f_002DA338, 0x2D7E38, frame.sp + 0x10);
        call(f_00348C40, 0x2D7E40, frame.sp + 0x10);
        call(f_00348CC8, 0x2D7E58, frame.sp + 0x10, 0, 0, v70 - 1, v72 - 1);
        call(f_003436E0, 0x2D7E60, self + 0x12C);
        call(f_00348CA8, 0x2D7E68, frame.sp + 0x10);
        call(f_00351DB0, 0x2D7E70);
        int32_t v118 = paint_kit::model();
        if (v118 != 0) call(f_0028D6E8, 0x2D7E88, v118);
    }
    return ret(call(f_002D7AD8, 0x2D7EA0));
}
DECOMP_PORT(002D7CE8, 0)

// SprayBrushDraw
static void decomp_002D7EC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002D7EC0, 0)

// SprayBrushKeyDown
static void decomp_002D7EC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    int32_t v1 = b & 0xFFFF;
    if (v1 == 0x126) {
        v8 = 1;
        if (i32(self + 0x158) != 6) return ret(v8);
        i32(self + 0x158) = 2;
    } else if (v1 >= 0x127) {
        if (v1 == 0x127) {
            v8 = 1;
            if (i32(self + 0x158) != 6) return ret(v8);
            i32(self + 0x158) = 5;
        } else {
            v8 = 0;
            if (v1 != 0x128) return ret(v8);
            v8 = 1;
            if (i32(self + 0x158) != 6) return ret(v8);
            i32(self + 0x158) = 3;
        }
    } else {
        v8 = 0;
        if (v1 != 0x125) return ret(v8);
        v8 = 1;
        if (i32(self + 0x158) != 6) return ret(v8);
        i32(self + 0x158) = 4;
    }
    v8 = 1;
    return ret(v8);
}
DECOMP_PORT(002D7EC8, 0)

// SprayBrushUpdate
static void decomp_002D7F88(void) {
    Frame frame(0x2E0);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v25;
    int32_t v30;
    Num r33;
    Num r55;
    Num r59;
    int32_t v61;
    Num r67;
    Num r69;
    Num r72;
    Num r73;
    Num r81;
    Num r85;
    Num r93;
    Num r95;
    Num r98;
    Num r99;
    int32_t v118;
    Num r123;
    Num r125;
    Num r129;
    Num r148;
    int32_t v161;
    int32_t v163;
    int32_t v175;
    int32_t v177;
    int32_t v183;
    int32_t v185;
    int32_t v199;
    int32_t v202;
    int32_t v204;
    int32_t v206;
    int32_t v207;
    int32_t v228;
    Num r238;
    int32_t v245;
    Num r252;
    Num r296;
    int32_t v309;
    int32_t v313;
    int32_t v314;
    int32_t v316;
    int32_t v342;
    int32_t v353;
    int32_t v355;
    int32_t v357;
    int32_t v359;
    int32_t v360;
    int32_t v361;
    int32_t v368;
    int32_t v370;
    int32_t v371;
    int32_t v373;
    int32_t v375;
    int32_t v377;
    int32_t v380;
    int32_t v382;
    int32_t v383;
    int32_t v384;
    int32_t v385;
    int32_t v386;
    int32_t v400;
    int32_t v406;
    int32_t v412;
    int32_t v414;
    int32_t v428;
    int32_t v430;
    int32_t v432;
    int32_t v434;
    int32_t v437;
    int32_t v440;
    int32_t v441;
    int32_t v442;
    int32_t v443;
    int32_t v447;
    int32_t v448;
    int32_t v449;
    int32_t v450;
    int32_t v472;
    int32_t v474;
    int32_t v480;
    int32_t v495;
    uint64_t v508;
    int32_t v509;
    uint64_t v511;
    int32_t v520;
    int32_t v522;
    int32_t v532;
    int32_t v534;
    int32_t v542;
    int32_t v544;
    int32_t v545;
    int32_t v547;
    int32_t v591;
    int32_t v595;
    int32_t v600;
    int32_t v608;
    int32_t v617;
    int32_t v619;
    int32_t v627;
    int32_t v629;
    int32_t v635;
    int32_t v637;
    int32_t v653;
    int32_t v657;
    int32_t v658;
    int32_t v660;
    int32_t v661;
    int32_t v675;
    int32_t v677;
    int32_t v682;
    int32_t v684;
    int32_t v726;
    int32_t v727;
    int32_t v791;
    int32_t v795;
    int32_t v818;
    int32_t v820;
    int32_t v834;
    int32_t v836;
    int32_t v838;
    int32_t v841;
    int32_t v843;
    int32_t v846;
    int32_t v847;
    int32_t v848;
    int32_t v852;
    int32_t v853;
    int32_t v854;
    int32_t v855;
    int32_t v856;
    int32_t v879;
    Num r884;
    Num r886;
    Num r890;
    v15 = 0;
    i32(self + 0x188) = 0;
    call(f_002D7790, 0x2D7FE0, paint_page::page(), frame.sp + 0x150, frame.sp + 0x154, frame.sp + 0x158, frame.sp + 0x15C);
    v25 = call(f_0033C2C8, 0x2D7FE8);
    v30 = call(f_003353E8, 0x2D7FF4, frame.sp, v25);
    r33 = f32(frame.sp + 0x10);
    if (v30 != 0) {
        if (!(-0.95f < r33)) {
            i32(self + 0x18C) = 1;
        } else {
            i32(self + 0x188) = 1;
            f32(self + 0x190) = 1.0f;
            v15 = to_int(max(0.0f, min((r33 - -1.0f) / 2.0f, 1.0f)) * 255.0f) & 0xFF;
        }
        r55 = f32(frame.sp);
        r59 = abs(r55);
        v61 = 0;
        if (0.235f < r59) {
            if (!(0.0f < r55)) {
                r67 = r55 + 0.235f;
            } else {
                r67 = r55 + -0.235f;
            }
            r69 = f32(self + 0x190);
            r72 = 0.65f;
            r73 = spray_brush::x(self);
            if (i32(self + 0x188) != 0) r72 = 0.5f;
            spray_brush::x(self) = r73 + r69 * (r67 * r72);
            if (0.75f < r59) v61 = 1;
        }
        r81 = f32(frame.sp + 4);
        r85 = abs(r81);
        if (0.235f < r85) {
            if (!(0.0f < r81)) {
                r93 = r81 + 0.235f;
            } else {
                r93 = r81 + -0.235f;
            }
            r95 = f32(self + 0x190);
            r98 = 0.65f;
            r99 = spray_brush::y(self);
            if (i32(self + 0x188) != 0) r98 = 0.5f;
            spray_brush::y(self) = r99 + r95 * (r93 * r98);
            if (0.75f < r85) v61 = 1;
        }
        call(f_002D7790, 0x2D81D4, paint_page::page(), frame.sp + 0x160, frame.sp + 0x164, frame.sp + 0x168, frame.sp + 0x16C);
        v118 = call(f_002D7768, 0x2D81E4, paint_page::page(), frame.sp + 0x170);
        if (v118 != 0 && v118 != 2) {
            r123 = spray_brush::x(self);
            r125 = to_float(i32(frame.sp + 0x16C));
            r129 = to_float(i32(frame.sp + 0x168));
        } else {
            r125 = to_float(i32(frame.sp + 0x168));
            r129 = to_float(i32(frame.sp + 0x16C));
            r123 = spray_brush::x(self);
        }
        spray_brush::x(self) = max(0.0f, min(r123, r125 - 0.5f));
        spray_brush::y(self) = max(0.0f, min(spray_brush::y(self), r129 - 0.5f));
        if (v61 == 0) {
            r148 = 1.0f;
        } else {
            r148 = min(f32(self + 0x190) + 0.015f, 3.0f);
        }
        f32(self + 0x190) = r148;
    }
    call(f_002D7790, 0x2D82B4, paint_page::page(), frame.sp + 0x174, frame.sp + 0x178, frame.sp + 0x17C, frame.sp + 0x180);
    v161 = i32(frame.sp + 0x174);
    i32(frame.sp + 0x21C) = self + 0x1B0;
    v163 = i32(frame.sp + 0x178);
    call(f_00348CC8, 0x2D82F0, self + 0x164, v161, v163, v161 + i32(frame.sp + 0x17C), v163 + i32(frame.sp + 0x180));
    v175 = spray_brush::under_left(self);
    v177 = spray_brush::under_top(self);
    v183 = spray_brush::under_right(self) - v175;
    v185 = spray_brush::under_bottom(self) - v177;
    call(f_00341258, 0x2D832C, i32(frame.sp + 0x21C), 0, 0, v183, v185, self + 0x164, v175, v177);
    v199 = spray_brush::under_left(self);
    v202 = spray_brush::under_top(self);
    v204 = to_int(spray_brush::y(self) + 0.5f);
    v206 = i32(frame.sp + 0x174) + to_int(spray_brush::x(self) + 0.5f);
    v207 = i32(frame.sp + 0x178) + v204;
    spray_brush::changed_right(self) = v206;
    spray_brush::changed_bottom(self) = v207;
    spray_brush::changed_left(self) = v206;
    spray_brush::changed_top(self) = v207;
    call(f_002D96D0, 0x2D8384, self, v199, v202, v199 + v183, v202 + v185, v204);
    if (i32(self + 0x188) == 0) {
        v309 = self + 0x18;
        i32(frame.sp + 0x224) = self + 0xE0;
        v313 = self + 0x30;
    } else {
        call(f_002D7790, 0x2D83B0, paint_page::page(), frame.sp + 0x18C, frame.sp + 0x190, frame.sp + 0x194, frame.sp + 0x198);
        v228 = call(f_002D7768, 0x2D83C0, paint_page::page(), frame.sp + 0x19C);
        if (v228 == 1) {
            r296 = spray_brush::x(self);
            f32(frame.sp + 0x184) = bits(to_int(to_float(i32(frame.sp + 0x18C)) + spray_brush::y(self) + 0.5f));
            f32(frame.sp + 0x188) = bits(to_int(to_float(i32(frame.sp + 0x190)) + (to_float(i32(frame.sp + 0x198)) - r296) + 0.5f));
            v245 = self + 0x164;
        } else {
            if (v228 >= 2) {
                if (v228 == 2) {
                    if (i32(frame.sp + 0x19C) == 0) {
                        f32(frame.sp + 0x184) = bits(to_int(to_float(i32(frame.sp + 0x18C)) + (to_float(i32(frame.sp + 0x194)) - spray_brush::x(self)) + 0.5f));
                    } else {
                        f32(frame.sp + 0x184) = bits(to_int(to_float(i32(frame.sp + 0x18C)) + spray_brush::x(self) + 0.5f));
                    }
                    f32(frame.sp + 0x188) = bits(to_int(to_float(i32(frame.sp + 0x190)) + (to_float(i32(frame.sp + 0x198)) - spray_brush::y(self)) + 0.5f));
                    v245 = self + 0x164;
                    goto L2D8570;
                }
                if (v228 == 3) {
                    r252 = spray_brush::y(self);
                    f32(frame.sp + 0x188) = bits(to_int(to_float(i32(frame.sp + 0x190)) + spray_brush::x(self) + 0.5f));
                    f32(frame.sp + 0x184) = bits(to_int(to_float(i32(frame.sp + 0x18C)) + (to_float(i32(frame.sp + 0x194)) - r252) + 0.5f));
                    v245 = self + 0x164;
                    goto L2D8570;
                }
                i32(frame.sp + 0x188) = 0;
            } else {
                if (v228 == 0) {
                    r238 = spray_brush::y(self);
                    f32(frame.sp + 0x184) = bits(to_int(to_float(i32(frame.sp + 0x18C)) + spray_brush::x(self) + 0.5f));
                    f32(frame.sp + 0x188) = bits(to_int(to_float(i32(frame.sp + 0x190)) + r238 + 0.5f));
                    v245 = self + 0x164;
                    goto L2D8570;
                }
                i32(frame.sp + 0x188) = 0;
            }
            i32(frame.sp + 0x184) = 0;
            call(f_00331DF0, 0x2D856C, 0x41B7A0 /* "Paintkit: SprayControl: rot %d not supported" */, v228);
            v245 = self + 0x164;
        }
L2D8570:
        v309 = self + 0x18;
        call(f_00348C40, 0x2D8578, v245);
        v313 = self + 0x30;
        v314 = i32(frame.sp + 0x150);
        v316 = i32(frame.sp + 0x154);
        i32(frame.sp + 0x224) = self + 0xE0;
        call(f_00348CC8, 0x2D85A4, self + 0x164, v314, v316, v314 + i32(frame.sp + 0x158), v316 + i32(frame.sp + 0x15C));
        call(f_00297B40, 0x2D85C8, i32(v313 + i32(v309 + 0x58) * 4), frame.sp + 0xD0, frame.sp + 0xD1, frame.sp + 0xD2, frame.sp + 0xD3);
        v342 = i32(i32(frame.sp + 0x224) + 0x24);
        call(f_00340A30, 0x2D8604, i32(frame.sp + 0x184), i32(frame.sp + 0x188), (v15 << 0x18) | u8(frame.sp + 0xD3) | ((u8(frame.sp + 0xD2) * 0x100) | (u8(frame.sp + 0xD1) << 0x10)), v342);
        v353 = i32(frame.sp + 0x184);
        v355 = i32(frame.sp + 0x188);
        v357 = v353 + v342;
        v359 = v355 + v342;
        v360 = v353 - v342;
        v361 = v355 - v342;
        call(f_002D7790, 0x2D8638, paint_page::page(), frame.sp + 0x1A0, frame.sp + 0x1A4, frame.sp + 0x1A8, frame.sp + 0x1AC);
        v368 = spray_brush::changed_left(self);
        v370 = spray_brush::changed_top(self);
        v371 = spray_brush::changed_right(self);
        v373 = spray_brush::changed_bottom(self);
        v375 = i32(frame.sp + 0x1A0);
        v377 = i32(frame.sp + 0x1A4);
        v380 = v371 < v357 ? v357 : v371;
        v382 = v373 < v359 ? v359 : v373;
        v383 = v360 < v368 ? v360 : v368;
        v384 = v361 < v370 ? v361 : v370;
        v385 = v375 + i32(frame.sp + 0x1A8);
        v386 = v377 + i32(frame.sp + 0x1AC);
        spray_brush::changed_left(self) = v375 >= v383 ? v375 : v383;
        spray_brush::changed_top(self) = v377 >= v384 ? v377 : v384;
        spray_brush::changed_right(self) = v380 >= v385 ? v385 : v380;
        spray_brush::changed_bottom(self) = v382 >= v386 ? v386 : v382;
        i32(self + 0x1E4) = 1;
    }
    v400 = i32(i32(frame.sp + 0x224) + 0x24);
    v406 = 1 < v400 ? v400 : 2;
    call(f_002D7790, 0x2D8700, paint_page::page(), frame.sp + 0x1B0, frame.sp + 0x1B4, frame.sp + 0x1B8, frame.sp + 0x1BC);
    v412 = i32(frame.sp + 0x1B0);
    i32(frame.sp + 0x228) = self + 0x12C;
    i32(frame.sp + 0x220) = self + 0x12C;
    v414 = i32(frame.sp + 0x1B4);
    call(f_00348CC8, 0x2D872C, self + 0x164, v412, v414, v412 + i32(frame.sp + 0x1B8), v414 + i32(frame.sp + 0x1BC));
    call(f_002D9460, 0x2D873C, self, frame.sp + 0x1C0, frame.sp + 0x1C4);
    v428 = i32(frame.sp + 0x1C0);
    v430 = i32(frame.sp + 0x1C4);
    v432 = v428 + v406;
    v434 = v428 - v406;
    v437 = v430 + v406;
    v440 = v430 - v406;
    v441 = -1 >= v434 ? 0 : v434;
    v442 = i32(frame.sp + 0x1B0) + i32(frame.sp + 0x1B8);
    v443 = i32(frame.sp + 0x1B4) + i32(frame.sp + 0x1BC);
    spray_brush::under_left(self) = v441;
    v447 = -1 >= v440 ? 0 : v440;
    v448 = v442 < v432 ? v442 : v432;
    v449 = v443 < v437 ? v443 : v437;
    v450 = i32(frame.sp + 0x21C);
    spray_brush::under_right(self) = v448;
    spray_brush::under_top(self) = v447;
    spray_brush::under_bottom(self) = v449;
    call(f_00341258, 0x2D87C4, self + 0x164, v441, v447, v448, v449, v450, 0, 0);
    spray_brush::marked_x(self) = spray_brush::x(self);
    spray_brush::marked_y(self) = spray_brush::y(self);
    call(f_002D9460, 0x2D87E4, self, frame.sp + 0x1C8, frame.sp + 0x1CC);
    call(f_00348C40, 0x2D87EC, self + 0x164);
    v472 = i32(frame.sp + 0x1C8);
    v474 = i32(frame.sp + 0x1CC);
    v480 = call(f_002D91E8, 0x2D880C);
    call(f_0033FED0, 0x2D8824, v472 - 2, v474 - 2, v472 + 2, v474 + 2, v480);
    v495 = call(f_002D61F0, 0x2D8838, i32(v313 + i32(v309 + 0x58) * 4));
    call(f_00297B40, 0x2D8850, v495, frame.sp + 0xC0, frame.sp + 0xC1, frame.sp + 0xC2, frame.sp + 0xC3);
    v508 = ((uint64_t)(int64_t)u8(frame.sp + 0xC3) >> 3);
    v509 = u8(frame.sp + 0xC2);
    v511 = ((uint64_t)(int64_t)u8(frame.sp + 0xC1) >> 3);
    v520 = i32(frame.sp + 0x1C8);
    v522 = i32(frame.sp + 0x1CC);
    call(f_0033FED0, 0x2D88B0, v520 - 1, v522 - 1, v520 + 1, v522 + 1, v511 | (uint64_t)((int64_t)v508 << 0x1B) | ((uint64_t)((int64_t)v511 << 0x10) | (uint64_t)((int64_t)v508 << 0xA)) | ((uint64_t)((int64_t)((uint64_t)(int64_t)v509 >> 3) << 5) | (uint64_t)((int64_t)((uint64_t)(int64_t)v509 >> 2) << 0x15)));
    v532 = i32(frame.sp + 0x1C8);
    v534 = i32(frame.sp + 0x1CC);
    call(f_002D96D0, 0x2D88D0, self, v532 - 2, v534 - 2, v532 + 2, v534 + 2);
    v542 = spray_brush::changed_left(self);
    v544 = spray_brush::changed_top(self);
    v545 = spray_brush::changed_right(self);
    v547 = spray_brush::changed_bottom(self);
    call(f_002D97B8, 0x2D88FC, self, i32(frame.sp + 0x228), v542, v544, v545, v547);
    if (call(f_00351C10, 0x2D8910, i32(0x3D81AC), frame.sp + 0xE0, 0) == 0) {
        call(f_00331E48, 0x2D8980, 0x41B760 /* "Can't grab texture!" */);
        v595 = i32(self + 0x158);
    } else {
        call(f_002DA338, 0x2D8920, frame.sp + 0xE0);
        call(f_00348C40, 0x2D8928, frame.sp + 0xE0);
        call(f_00348CC8, 0x2D8940, frame.sp + 0xE0, v542, v544, v545, v547);
        call(f_003436E0, 0x2D8948, i32(frame.sp + 0x228));
        call(f_00348CA8, 0x2D8950, frame.sp + 0xE0);
        call(f_00351DB0, 0x2D8958);
        v591 = paint_kit::model();
        if (v591 == 0) {
            v595 = i32(self + 0x158);
        } else {
            call(f_0028D6E8, 0x2D8970, v591);
            v595 = i32(self + 0x158);
        }
    }
    v600 = 6;
    if (v595 != 6) {
        v600 = call(f_002B38C0, 0x2D899C, i32(paint_page::page() + 0xB0));
        if (v600 != 0) {
            v608 = i32(self + 0x158);
            call(f_002D7790, 0x2D89C0, paint_page::page(), frame.sp + 0x1D0, frame.sp + 0x1D4, frame.sp + 0x1D8, frame.sp + 0x1DC);
            v617 = i32(frame.sp + 0x1D0);
            v619 = i32(frame.sp + 0x1D4);
            call(f_00348CC8, 0x2D89E0, self + 0x164, v617, v619, v617 + i32(frame.sp + 0x1D8), v619 + i32(frame.sp + 0x1DC));
            v627 = spray_brush::under_left(self);
            v629 = spray_brush::under_top(self);
            v635 = spray_brush::under_right(self) - v627;
            v637 = spray_brush::under_bottom(self) - v629;
            call(f_00341258, 0x2D8A1C, i32(frame.sp + 0x21C), 0, 0, v635, v637, self + 0x164, v627, v629);
            v653 = spray_brush::under_left(self);
            v657 = to_int(spray_brush::y(self) + 0.5f);
            v658 = spray_brush::under_top(self);
            v660 = i32(frame.sp + 0x1D0) + to_int(spray_brush::x(self) + 0.5f);
            v661 = i32(frame.sp + 0x1D4) + v657;
            spray_brush::changed_right(self) = v660;
            spray_brush::changed_bottom(self) = v661;
            spray_brush::changed_left(self) = v660;
            spray_brush::changed_top(self) = v661;
            call(f_002D96D0, 0x2D8A7C, self, v653, v658, v653 + v635, v658 + v637, v657);
            call(f_002D7790, 0x2D8A98, paint_page::page(), frame.sp + 0x1E0, frame.sp + 0x1E4, frame.sp + 0x1E8, frame.sp + 0x1EC);
            v675 = i32(frame.sp + 0x1E0);
            v677 = i32(frame.sp + 0x1E4);
            v682 = v675 + i32(frame.sp + 0x1E8);
            v684 = v677 + i32(frame.sp + 0x1EC);
            call(f_002D97B8, 0x2D8ACC, self, i32(frame.sp + 0x220), v675, v677, v682, v684);
            if (call(f_00351C10, 0x2D8AE0, i32(0x3D81AC), frame.sp + 0x120, 0) == 0) {
                call(f_00331E48, 0x2D8B50, 0x41B760 /* "Can't grab texture!" */);
                v727 = (uint32_t)v608 < (uint32_t)6;
            } else {
                call(f_002DA338, 0x2D8AF0, frame.sp + 0x120);
                call(f_00348C40, 0x2D8AF8, frame.sp + 0x120);
                call(f_00348CC8, 0x2D8B10, frame.sp + 0x120, v675, v677, v682, v684);
                call(f_003436E0, 0x2D8B18, i32(frame.sp + 0x228));
                call(f_00348CA8, 0x2D8B20, frame.sp + 0x120);
                call(f_00351DB0, 0x2D8B28);
                v726 = paint_kit::model();
                v727 = (uint32_t)v608 < (uint32_t)6;
                if (v726 != 0) {
                    call(f_0028D6E8, 0x2D8B40, v726);
                    v727 = (uint32_t)v608 < (uint32_t)6;
                }
            }
            if (v727 == 0) {
                call(f_00331DF0, 0x2D8BFC, 0x41B778 /* "PK: SprayControl: Invalid direction %d" */, v608);
            } else if (v608 == 1) {
                call(f_002CEFA0, 0x2D8B94, paint_page::page(), kKeep, 0x3E0000);
            } else if (v608 == 2) {
                call(f_002CEFF0, 0x2D8BA8, paint_page::page(), kKeep, kKeep, 0x3E0000);
            } else if (v608 == 3) {
                call(f_002CF040, 0x2D8BBC, paint_page::page());
            } else if (v608 == 4) {
                call(f_002CF090, 0x2D8BD0, paint_page::page());
            } else if (v608 == 5) {
                call(f_002CF0E0, 0x2D8BE4, paint_page::page(), 0x3E0000);
            } else {
                call(f_002CEF50, 0x2D8B80, paint_page::page(), 0x3E0000);
            }
            call(f_002D9350, 0x2D8C04, self);
            v791 = i32(i32(frame.sp + 0x224) + 0x24);
            v795 = 1 >= v791 ? 2 : v791;
            if (!(abs(spray_brush::marked_x(self) - spray_brush::x(self)) <= 1.1920929e-07f) || !(abs(spray_brush::marked_y(self) - spray_brush::y(self)) <= 1.1920929e-07f)) {
                call(f_002D7790, 0x2D8C98, paint_page::page(), frame.sp + 0x1F0, frame.sp + 0x1F4, frame.sp + 0x1F8, frame.sp + 0x1FC);
                v818 = i32(frame.sp + 0x1F0);
                v820 = i32(frame.sp + 0x1F4);
                call(f_00348CC8, 0x2D8CB8, self + 0x164, v818, v820, v818 + i32(frame.sp + 0x1F8), v820 + i32(frame.sp + 0x1FC));
                call(f_002D9460, 0x2D8CC8, self, frame.sp + 0x200, frame.sp + 0x204);
                v834 = i32(frame.sp + 0x200);
                v836 = i32(frame.sp + 0x204);
                v838 = v834 + v795;
                v841 = v836 + v795;
                v843 = v834 - v795;
                v846 = v836 - v795;
                v847 = i32(frame.sp + 0x1F0) + i32(frame.sp + 0x1F8);
                v848 = i32(frame.sp + 0x1F4) + i32(frame.sp + 0x1FC);
                v852 = -1 >= v846 ? 0 : v846;
                v853 = v847 < v838 ? v847 : v838;
                v854 = v848 < v841 ? v848 : v841;
                v855 = i32(frame.sp + 0x21C);
                v856 = -1 >= v843 ? 0 : v843;
                spray_brush::under_right(self) = v853;
                spray_brush::under_left(self) = v856;
                spray_brush::under_top(self) = v852;
                spray_brush::under_bottom(self) = v854;
                call(f_00341258, 0x2D8D50, self + 0x164, v856, v852, v853, v854, v855, 0, 0);
                spray_brush::marked_x(self) = spray_brush::x(self);
                spray_brush::marked_y(self) = spray_brush::y(self);
            }
            call(f_002D7790, 0x2D8D7C, paint_page::page(), frame.sp + 0x208, frame.sp + 0x20C, frame.sp + 0x210, frame.sp + 0x214);
            v879 = call(f_002D7768, 0x2D8D8C, paint_page::page(), frame.sp + 0x218);
            if (v879 != 0 && v879 != 2) {
                r884 = spray_brush::x(self);
                r886 = to_float(i32(frame.sp + 0x214));
                r890 = to_float(i32(frame.sp + 0x210));
            } else {
                r886 = to_float(i32(frame.sp + 0x210));
                r890 = to_float(i32(frame.sp + 0x214));
                r884 = spray_brush::x(self);
            }
            spray_brush::x(self) = max(0.0f, min(r884, r886 - 0.5f));
            spray_brush::y(self) = max(0.0f, min(spray_brush::y(self), r890 - 0.5f));
            v600 = 6;
            i32(self + 0x158) = 6;
        }
    }
    return ret(v600);
}
DECOMP_PORT(002D7F88, 0)

// SprayBrushOpen
static void decomp_002D8E40(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    Num r186;
    Num r188;
    Num r190;
    int32_t v18 = spray_brush::radius(self);
    int32_t v23 = 1 >= v18 ? 2 : v18;
    if (!(abs(spray_brush::marked_x(self) - spray_brush::x(self)) <= 1.1920929e-07f) || !(abs(spray_brush::marked_y(self) - spray_brush::y(self)) <= 1.1920929e-07f)) {
        call(f_002D7790, 0x2D8EF0, paint_page::page(), frame.sp + 0x40, frame.sp + 0x44, frame.sp + 0x48, frame.sp + 0x4C);
        int32_t v43 = i32(frame.sp + 0x40);
        int32_t v45 = i32(frame.sp + 0x44);
        call(f_00348CC8, 0x2D8F14, self + 0x164, v43, v45, v43 + i32(frame.sp + 0x48), v45 + i32(frame.sp + 0x4C));
        call(f_002D9460, 0x2D8F24, self, frame.sp + 0x50, frame.sp + 0x54);
        int32_t v59 = i32(frame.sp + 0x50);
        int32_t v61 = i32(frame.sp + 0x54);
        int32_t v64 = v59 + v23;
        int32_t v66 = v61 + v23;
        int32_t v68 = v59 - v23;
        int32_t v71 = i32(frame.sp + 0x40) + i32(frame.sp + 0x48);
        int32_t v72 = v61 - v23;
        int32_t v73 = i32(frame.sp + 0x44) + i32(frame.sp + 0x4C);
        int32_t v77 = v71 < v64 ? v71 : v64;
        int32_t v78 = v73 < v66 ? v73 : v66;
        int32_t v79 = -1 >= v68 ? 0 : v68;
        int32_t v80 = -1 >= v72 ? 0 : v72;
        spray_brush::under_right(self) = v77;
        spray_brush::under_left(self) = v79;
        spray_brush::under_top(self) = v80;
        spray_brush::under_bottom(self) = v78;
        call(f_00341258, 0x2D8FAC, self + 0x164, v79, v80, v77, v78, self + 0x1B0, 0, 0);
        spray_brush::marked_x(self) = spray_brush::x(self);
        spray_brush::marked_y(self) = spray_brush::y(self);
    }
    int32_t v93 = i32(self + 0x134);
    int32_t v95 = i32(self + 0x138);
    call(f_002D97B8, 0x2D8FEC, self, self + 0x12C, 0, 0, v93 - 1, v95 - 1);
    if (call(f_00351C10, 0x2D9000, i32(0x3D81AC), frame.sp + 0x10, 0) == 0) {
        call(f_00331E48, 0x2D9070, 0x41B760 /* "Can't grab texture!" */);
    } else {
        call(f_002DA338, 0x2D9010, frame.sp + 0x10);
        call(f_00348C40, 0x2D9018, frame.sp + 0x10);
        call(f_00348CC8, 0x2D9030, frame.sp + 0x10, 0, 0, v93 - 1, v95 - 1);
        call(f_003436E0, 0x2D9038, self + 0x12C);
        call(f_00348CA8, 0x2D9040, frame.sp + 0x10);
        call(f_00351DB0, 0x2D9048);
        int32_t v142 = paint_kit::model();
        if (v142 != 0) call(f_0028D6E8, 0x2D9060, v142);
    }
    call(f_002CE938, 0x2D9080, paint_page::page());
    call(f_002D7790, 0x2D9098, paint_page::page(), frame.sp + 0x58, frame.sp + 0x5C, frame.sp + 0x60, frame.sp + 0x64);
    int32_t v167 = paint_page::page();
    Num r168 = f32(frame.sp + 0x64);
    spray_brush::x(self) = to_float(i32(frame.sp + 0x60)) * 0.5f;
    spray_brush::y(self) = to_float(bits_of(r168)) * 0.5f;
    call(f_002D7790, 0x2D90D0, v167, frame.sp + 0x68, frame.sp + 0x6C, frame.sp + 0x70, frame.sp + 0x74);
    int32_t v181 = call(f_002D7768, 0x2D90DC, paint_page::page(), frame.sp + 0x78);
    if (v181 != 0 && v181 != 2) {
        r186 = spray_brush::x(self);
        r188 = to_float(i32(frame.sp + 0x74));
        r190 = to_float(i32(frame.sp + 0x70));
    } else {
        r188 = to_float(i32(frame.sp + 0x70));
        r190 = to_float(i32(frame.sp + 0x74));
        r186 = spray_brush::x(self);
    }
    Num r198 = max(0.0f, min(r186, r188 - 0.5f));
    spray_brush::x(self) = r198;
    spray_brush::y(self) = max(0.0f, min(spray_brush::y(self), r190 - 0.5f));
    return ret_f(r198, 2);
}
DECOMP_PORT(002D8E40, kDiffFloatRet)

// SprayBrushDestroy
static void decomp_002D9168(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x41C480;
    call(f_0033EE80, 0x2D9194, self + 0x1B0);
    call(f_0033EE80, 0x2D919C, self + 0x12C);
    call(f_0033EE80, 0x2D91A4, self + 0x164);
    call(f_002D1740, 0x2D91B0, self + 0x150, 2);
    call(f_002D9BA0, 0x2D91BC, self + 0xE0, 2);
    call(f_002D9EB8, 0x2D91C8, self + 0x18, 2);
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002D9168, 0)

// ColourPulsingGrey
static void decomp_002D91E8(void) {
    Frame frame(0x10);
    Num r13 = 1.0f;
    Num r17 = to_float(modulo(call(f_00337718, 0x2D91F8), 0x7D0)) * 0.001f;
    if (1.0f < r17) r17 = 2.0f - r17;
    if (!(r17 < -1.0f)) {
        if (!(r13 < r17)) {
            Num r27 = r17 * r17;
            if (!(0.0f < r17)) {
                r13 = r27 * (r17 * -2.0f) - r17 * (r17 * 3.0f);
            } else {
                r13 = r27 * (r17 * -2.0f) + r17 * (r17 * 3.0f);
            }
        }
    } else {
        r13 = -1.0f;
    }
    int32_t v53 = to_int(r13 * 135.0f + 60.0f) & 0xFF;
    uint64_t v54 = ((uint64_t)(int64_t)v53 >> 3);
    return ret(v54 | (uint64_t)((int64_t)v54 << 0x1B) | ((uint64_t)((int64_t)v54 << 0x10) | (uint64_t)((int64_t)v54 << 0xA)) | ((uint64_t)((int64_t)v54 << 5) | (uint64_t)((int64_t)((uint64_t)(int64_t)v53 >> 2) << 0x15)));
}
DECOMP_PORT(002D91E8, 0)

// SprayBrushSetSize
static void decomp_002D9350(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    Num r42;
    Num r44;
    Num r46;
    call(f_002D7790, 0x2D938C, paint_page::page(), frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v21 = i32(frame.sp + 0xC);
    int32_t v25 = paint_page::page();
    spray_brush::x(self) = to_float(i32(frame.sp + 8)) * 0.5f;
    spray_brush::y(self) = to_float(v21) * 0.5f;
    call(f_002D7790, 0x2D93D4, v25, frame.sp + 0x10, frame.sp + 0x14, frame.sp + 0x18, frame.sp + 0x1C);
    int32_t v37 = call(f_002D7768, 0x2D93E0, paint_page::page(), frame.sp + 0x20);
    if (v37 != 0 && v37 != 2) {
        r42 = spray_brush::x(self);
        r44 = to_float(i32(frame.sp + 0x1C));
        r46 = to_float(i32(frame.sp + 0x18));
    } else {
        r44 = to_float(i32(frame.sp + 0x18));
        r46 = to_float(i32(frame.sp + 0x1C));
        r42 = spray_brush::x(self);
    }
    spray_brush::x(self) = max(0.0f, min(r42, r44 - 0.5f));
    spray_brush::y(self) = max(0.0f, min(spray_brush::y(self), r46 - 0.5f));
    return ret(2);
}
DECOMP_PORT(002D9350, kDiffNoResult)

// SprayBrushToCar
static void decomp_002D9460(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v33;
    Num r70;
    Num r39;
    Num r71;
    int32_t v74;
    int32_t v51;
    int32_t v24;
    call(f_002D7790, 0x2D94A0, paint_page::page(), frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    v24 = call(f_002D7768, 0x2D94AC, paint_page::page(), frame.sp + 0x10);
    if (v24 != 1) {
        if (v24 >= 2) {
            if (v24 == 2) {
                v74 = i32(frame.sp + 8);
                if (i32(frame.sp + 0x10) == 0) {
                    f32(b) = bits(to_int(to_float(i32(frame.sp)) + (to_float(v74) - spray_brush::x(self)) + 0.5f));
                    v33 = i32(frame.sp + 0xC);
                } else {
                    f32(b) = bits(to_int(to_float(i32(frame.sp)) + spray_brush::x(self) + 0.5f));
                    v33 = i32(frame.sp + 0xC);
                }
                f32(c) = bits(to_int(to_float(i32(frame.sp + 4)) + (to_float(v33) - spray_brush::y(self)) + 0.5f));
                return ret(v33);
            }
            v51 = i32(frame.sp + 8);
            if (v24 == 3) {
                v33 = i32(frame.sp + 4);
                r70 = to_float(v33) + spray_brush::x(self) + 0.5f;
                r71 = to_float(i32(frame.sp)) + (to_float(v51) - spray_brush::y(self)) + 0.5f;
                goto L2D968C;
            }
            i32(c) = 0;
        } else {
            v33 = i32(frame.sp + 4);
            if (v24 == 0) {
                r39 = spray_brush::y(self);
                f32(b) = bits(to_int(to_float(i32(frame.sp)) + spray_brush::x(self) + 0.5f));
                f32(c) = bits(to_int(to_float(v33) + r39 + 0.5f));
                return ret(v33);
            }
            i32(c) = 0;
        }
        i32(b) = 0;
        v33 = call(f_00331DF0, 0x2D96B4, 0x41B7A0 /* "Paintkit: SprayControl: rot %d not supported" */, v24);
        return ret(v33);
    }
    v33 = i32(frame.sp + 4);
    r71 = to_float(i32(frame.sp)) + spray_brush::y(self) + 0.5f;
    r70 = to_float(v33) + (to_float(i32(frame.sp + 0xC)) - spray_brush::x(self)) + 0.5f;
L2D968C:
    f32(b) = bits(to_int(r71));
    f32(c) = bits(to_int(r70));
    return ret(v33);
}
DECOMP_PORT(002D9460, kDiffNoResult)

// SprayBrushMarkChanged
static void decomp_002D96D0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_002D7790, 0x2D971C, paint_page::page(), frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v27 = spray_brush::changed_left(self);
    int32_t v28 = spray_brush::changed_top(self);
    int32_t v29 = spray_brush::changed_right(self);
    int32_t v31 = spray_brush::changed_bottom(self);
    int32_t v33 = i32(frame.sp);
    int32_t v35 = i32(frame.sp + 4);
    int32_t v38 = v29 < d ? d : v29;
    int32_t v40 = v31 < e ? e : v31;
    int32_t v41 = b < v27 ? b : v27;
    int32_t v42 = c < v28 ? c : v28;
    int32_t v43 = v33 + i32(frame.sp + 8);
    int32_t v44 = v35 + i32(frame.sp + 0xC);
    int32_t v50 = v40 >= v44 ? v44 : v40;
    spray_brush::changed_bottom(self) = v50;
    spray_brush::changed_left(self) = v33 >= v41 ? v33 : v41;
    spray_brush::changed_top(self) = v35 >= v42 ? v35 : v42;
    spray_brush::changed_right(self) = v38 >= v43 ? v43 : v38;
    return ret(v50);
}
DECOMP_PORT(002D96D0, kDiffNoResult)

// SprayBrushDrawPart
static void decomp_002D97B8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v43;
    call(f_00348C40, 0x2D97F8, b);
    call(f_00348CC8, 0x2D9810, b, c, d, e, f);
    if (i8(b) != 5) {
        call(f_0033F330, 0x2D9840, i32(self + 0x1E8));
        v43 = self + 0x164;
    } else {
        int32_t v36 = call(f_002D61F0, 0x2D9828, i32(self + 0x1E8));
        call(f_0033F330, 0x2D9830, v36);
        v43 = self + 0x164;
    }
    call(f_00342830, 0x2D9854, v43, 0, 0);
    call(f_00348CA8, 0x2D985C, b);
    call(f_002D1808, 0x2D9878, self + 0x150, b, c, d, e, f);
    return tail(frame, f_002D1918, self + 0x150, b);
}
DECOMP_PORT(002D97B8, kDiffNoResult)

// BrushSizeDraw
static void decomp_002D98A8(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    int32_t v19 = (uint32_t)(i32(self + 0x18) + 2) < (uint32_t)2;
    if (v19 == 0) {
        call(f_002979A8, 0x2D9914, frame.sp + 0x90, frame.sp + 0x94, page::left(self), page::top(self));
        Num r52 = f32(frame.sp + 0x90) + to_float(page::width(self)) * 0.5f;
        Num r53 = f32(frame.sp + 0x94) - to_float(page::height(self)) * 0.5f;
        Num r57 = max(0.0f, min((to_float(i32(self + 0x24)) - 1.0f) / 6.0f, 1.0f)) * 15.0f + 5.0f;
        Num r58 = r53 - r57;
        Num r59 = r52 - r57;
        Num r60 = r53 + r57;
        Num r61 = r52 + r57;
        int32_t v62 = call(f_00297A00, 0x2D9998, i32(self + 0x28));
        int32_t v66 = call(f_00294D40, 0x2D99A0);
        call(f_0034F928, 0x2D99AC, i32(self + 0x18), v66);
        call(f_00297298, 0x2D99CC, frame.sp, v62, r59, r60, Num(0.0f), Num(0.0f), Num(0.0f));
        call(f_00297298, 0x2D99EC, frame.sp + 0x20, v62, r61, r60, Num(0.0f), Num(1.0f), Num(0.0f));
        call(f_00297298, 0x2D9A0C, frame.sp + 0x40, v62, r59, r58, Num(0.0f), Num(0.0f), Num(1.0f));
        call(f_00297298, 0x2D9A2C, frame.sp + 0x60, v62, r61, r58, Num(0.0f), Num(1.0f), Num(1.0f));
        int32_t v120 = i32(0x41B758);
        u64(frame.sp + 0x80) = u64(0x41B750);
        i32(frame.sp + 0x88) = v120;
        call(f_0034DB70, 0x2D9A68, frame.sp, kKeep, frame.sp + 0x80, 6);
        call(f_0034F888, 0x2D9A70);
        v19 = i32(self + 0x2C);
        if (v19 != 0) {
            int32_t v129 = i32(self + 0x1C);
            if (v129 != 0) {
                v19 = i32(self + 0x20);
                if (v19 != 0) {
                    Num r136 = r53 + 7.5f;
                    call(f_0034A0C8, 0x2D9AC0, v129, 0, Num(r52 - 35.0f), r136, Num(0.0f), Num(15.0f), Num(15.0f));
                    v19 = call(f_0034A0C8, 0x2D9AEC, i32(self + 0x20), 0, Num(r52 + 20.0f + 6.0f), r136, Num(0.0f), Num(15.0f), Num(15.0f));
                }
            }
        }
    }
    return ret(v19);
}
DECOMP_PORT(002D98A8, 0)

// BrushSizeKeyDown
static void decomp_002D9B28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = b & 0xFFFF;
    if (i32(self + 0x2C) != 0) {
        if (v4 == 0x125) {
            int32_t v14 = i32(self + 0x24);
            i32(self + 0x24) = 0 < v14 - 1 ? v14 - 1 : 1;
        } else {
            if (v4 != 0x127) return ret(0);
            int32_t v8 = i32(self + 0x24);
            i32(self + 0x24) = 7 >= v8 + 1 ? v8 + 1 : 7;
        }
        return ret(1);
    }
    return ret(0);
}
DECOMP_PORT(002D9B28, 0)

// BrushSizeOpen
static void decomp_002D9B90(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x28);
    i32(self + 0x48) = v1;
    return ret(v1);
}
DECOMP_PORT(002D9B90, 0)

// BrushSizeDestroy
static void decomp_002D9BA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x41C4E0;
    int32_t v9 = i32(self + 0x1C);
    if (v9 != 0) call(f_00349288, 0x2D9BD4, v9);
    int32_t v15 = i32(self + 0x20);
    i32(self + 0x1C) = 0;
    if (v15 != 0) call(f_00349288, 0x2D9BE8, v15);
    i32(self + 0x20) = 0;
    call(f_00351320, 0x2D9BF4, i32(self + 0x18));
    i32(self + 0x18) = -1;
    call(f_002DA200, 0x2D9C08, self + 0x30, 2);
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002D9BA0, 0)

// ColourSwatchesClose
static void decomp_002D9C28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002D9C28, 0)

// ColourSwatchesDraw
static void decomp_002D9C30(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    Num r66;
    Num r67;
    int32_t v75;
    Num r87;
    int32_t v88;
    int32_t i = 0;
    int32_t v15 = self + 0x18;
    call(f_002979A8, 0x2D9C98, frame.sp, frame.sp + 4, page::left(self), page::top(self));
    Num r42 = (to_float(page::width(self)) - 18.0f) * 0.25f;
    Num r43 = (to_float(page::height(self)) - 18.0f) * 0.25f;
    int32_t v46 = 1;
    for (;;) {
        int32_t v50 = (v46 != 0 ? i : i + 3) >> 2;
        Num r64 = f32(frame.sp + 4) - (r43 + 6.0f) * to_float(v50);
        Num r65 = f32(frame.sp) + (r42 + 6.0f) * to_float(i - v50 * 4);
        if (i != i32(self + 0x58)) {
            r66 = r65 + r42;
            r67 = r64 - r43;
            v75 = i32(v15);
        } else {
            r66 = r65 + r42;
            r67 = r64 - r43;
            call(f_00297BD0, 0x2D9D54, (int32_t)0xFFC8C8C8u, Num(r65 - 3.0f), Num(r64 + 3.0f), Num(r66 + 3.0f), Num(r67 - 3.0f), Num(0.0f));
            v75 = i32(v15);
        }
        ++i;
        v15 += 4;
        int32_t v76 = call(f_002D61F0, 0x2D9D74, v75);
        r87 = call_f(f_00297BD0, 0x2D9D90, v76, r65, r64, r66, r67, Num(0.0f));
        v88 = i < 0x10;
        if (v88 == 0) return ret_f(r87, v88);
        v46 = -1 < i;
    }
}
DECOMP_PORT(002D9C30, kDiffFloatRet)

// ColourSwatchesKeyDown
static void decomp_002D9DE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v3 = i32(self + 0x58);
    int32_t v5 = b & 0xFFFF;
    int32_t v11 = (-1 < v3 ? v3 : v3 + 3) >> 2;
    int32_t v13 = v3 - v11 * 4;
    if (v5 == 0x126) {
        --v11;
    } else if (v5 >= 0x127) {
        if (v5 == 0x127) {
            ++v13;
        } else {
            v18 = 0;
            if (v5 != 0x128) return ret(v18);
            ++v11;
        }
    } else {
        v18 = 0;
        if (v5 != 0x125) return ret(v18);
        --v13;
    }
    v18 = 1;
    i32(self + 0x58) = (v13 & 3) + (v11 & 3) * 4;
    return ret(v18);
}
DECOMP_PORT(002D9DE0, 0)

// ColourSwatchesUpdate
static void decomp_002D9E88(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_002DA408, 0x2D9E9C, self);
    i32(self + 0xC4) = v6;
    return ret(v6);
}
DECOMP_PORT(002D9E88, 0)

// ColourSwatchesOpen
static void decomp_002D9EB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002D9EB0, 0)

// ColourSwatchesDestroy
static void decomp_002D9EB8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x41C540;
    call(f_002DA200, 0x2D9EE8, self + 0xAC, 2);
    call(f_002DA160, 0x2D9EF4, self + 0x5C, 2);
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002D9EB8, 0)

// PaintTemplates
static void decomp_002D9F10(void) {
    const int32_t self = arg(0);
    return ret(self + 0x34);
}
DECOMP_PORT(002D9F10, 0)

// PaintIsStep2
static void decomp_002D9F18(void) {
    return ret(paint_page::step(paint_page::page()) == 2);
}
DECOMP_PORT(002D9F18, 0)

// SpectrumFindColourAgain
static void decomp_002D9F30(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v76;
    int32_t v6 = 1;
    int32_t v16 = i32(self + 0x1C);
    i32(frame.sp) = -1;
    i32(frame.sp + 4) = -1;
    int32_t v17 = v16;
    int32_t v20 = 1 < i32(v17 + 0xC) - 1;
    int32_t v21 = -1;
    if (v20 != 0) {
        int32_t v23 = i32(v17 + 8);
        for (;;) {
            int32_t i = 1;
            int32_t v27 = v6 + 1;
            if (1 >= v23 - 1) {
                v76 = v16;
            } else {
                int32_t v28 = i;
                for (;;) {
                    int32_t v30 = call(f_0033FCF8, 0x2D9FB8, v28, v6);
                    int32_t v36 = v6;
                    int32_t v41 = (int32_t)((uint32_t)(v30 & (int32_t)0xFF000000u) >> 0x18) - (int32_t)((uint32_t)(i32(self + 0x24) & (int32_t)0xFF000000u) >> 0x18);
                    if (v41 < 0) v41 = 0 - v41;
                    int32_t v43 = call(f_0033FCF8, 0x2D9FEC, i, v36);
                    int32_t v48 = i;
                    int32_t v49 = (v43 & 0xFF) - u8(self + 0x24);
                    if (v49 < 0) v49 = 0 - v49;
                    int32_t v51 = call(f_0033FCF8, 0x2DA00C, v48, v6);
                    int32_t v55 = i;
                    int32_t v58 = ((int32_t)((uint32_t)v51 >> 8) & 0xFF) - u8(self + 0x25);
                    if (v58 < 0) v58 = 0 - v58;
                    int32_t v60 = call(f_0033FCF8, 0x2DA030, v55, v6);
                    int32_t v66 = v41 + v49;
                    int32_t v69 = (int32_t)((uint32_t)(v60 & 0xFF0000) >> 0x10) - (int32_t)((uint32_t)(i32(self + 0x24) & 0xFF0000) >> 0x10);
                    if (v69 < 0) v69 = 0 - v69;
                    int32_t v71 = v66 + (v58 + v69);
                    if (v21 >= 0 && v71 >= v21) {
                        v16 = i32(self + 0x1C);
                    } else {
                        i32(frame.sp) = i;
                        v21 = v71;
                        i32(frame.sp + 4) = v6;
                        v16 = i32(self + 0x1C);
                    }
                    ++i;
                    if (i >= i32(v16 + 8) - 1) {
                        v76 = v16;
                        break;
                    }
                    v28 = i;
                }
            }
            v6 = v27;
            v20 = v6 < i32(v76 + 0xC) - 1;
            if (v20 == 0) break;
            v23 = i32(v76 + 8);
        }
    }
    Num r80 = to_float(i32(frame.sp));
    Num r82 = f32(frame.sp + 4);
    f32(self + 0x28) = r80;
    f32(self + 0x2C) = to_float(bits_of(r82));
    return ret_f(r80, v20);
}
DECOMP_PORT(002D9F30, kDiffFloatRet)

// SpectrumAddPoint
static void decomp_002DA100(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v12 = call(f_00348C40, 0x2DA124, i32(self + 0x1C));
    int32_t v18 = call(f_0033FCF8, 0x2DA134, b, c);
    call(f_00348C40, 0x2DA140, v12);
    return ret(v18);
}
DECOMP_PORT(002DA100, 0)

// SpectrumControlDestroy
static void decomp_002DA160(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002DA200, 0x2DA184, self + 0x34, 2);
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002DA160, 0)

// ColourBoxDraw
static void decomp_002DA1A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v23;
    Num r25;
    call(f_002979A8, 0x2DA1C4, frame.sp, frame.sp + 4, page::left(self), page::top(self));
    Num r15 = f32(frame.sp);
    Num r18 = f32(frame.sp + 4);
    call(f_00297BD0, 0x2DA1F0, i32(self + 0x18), r15, r18, Num(r15 + to_float(page::width(self))), Num(r18 - to_float(page::height(self))), Num(0.0f));
    v23 = result();
    r25 = result_f();
    return ret_f(r25, v23);
}
DECOMP_PORT(002DA1A0, kDiffFloatRet)

// ColourBoxDestroy
static void decomp_002DA200(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x41C600;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002DA200, 0)

// PaintOutputStatus
static void decomp_002DA218(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_002B38C0, 0x2DA228, i32(self + 0xB0)));
}
DECOMP_PORT(002DA218, 0)

// PaintGet104
static void decomp_002DA238(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x104));
}
DECOMP_PORT(002DA238, 0)

// PaintGetSprayControl
static void decomp_002DA240(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xFC));
}
DECOMP_PORT(002DA240, 0)

// PaintUsesTemplates
static void decomp_002DA248(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xF0) ^ 1);
}
DECOMP_PORT(002DA248, 0)

// PaintUsesOneColour
static void decomp_002DA258(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xF0));
}
DECOMP_PORT(002DA258, 0)

// PaintGetE4
static void decomp_002DA260(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xE4));
}
DECOMP_PORT(002DA260, 0)

// PaintIsStep4Now
static void decomp_002DA268(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xE0) == 4);
}
DECOMP_PORT(002DA268, 0)

// PaintIsSpraying
static void decomp_002DA278(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xE0) == 3);
}
DECOMP_PORT(002DA278, 0)

// PaintIsStep1Now
static void decomp_002DA288(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xE0) == 1);
}
DECOMP_PORT(002DA288, 0)

// PaintIsPickingSprayColour
static void decomp_002DA298(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xE0) == 2);
}
DECOMP_PORT(002DA298, 0)

// PaintTemplateColourCount
static void decomp_002DA2A8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_00348688, 0x2DA2C4, i32(self + i32(self + 0xD8) * 4 + 0x2C)) + 1);
}
DECOMP_PORT(002DA2A8, 0)

// PaintTemplateNumber
static void decomp_002DA2D8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xD8));
}
DECOMP_PORT(002DA2D8, 0)

// PaintIsChanged
static void decomp_002DA2E0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xDC));
}
DECOMP_PORT(002DA2E0, 0)

// PaintBaseColourWord
static void decomp_002DA2E8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xF4));
}
DECOMP_PORT(002DA2E8, 0)

// PaintTemplateColour
static void decomp_002DA2F0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_002D61F0, 0x2DA308, i32(self + b * 4 + 0x18)));
}
DECOMP_PORT(002DA2F0, 0)

// PaintTemplateColourWord
static void decomp_002DA318(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 4 + 0x18));
}
DECOMP_PORT(002DA318, 0)

// PaintIsStep0Now
static void decomp_002DA328(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xE0) == 0);
}
DECOMP_PORT(002DA328, 0)

// CanvasSetTargetJump
static void decomp_002DA338(void) {
    const int32_t self = arg(0);
    return tail(f_00348C40, self);
}
DECOMP_PORT(002DA338, kDiffNoResult)

// PaintShopUnusedZero4
static void decomp_002DA340(void) {
    return ret(0);
}
DECOMP_PORT(002DA340, 0)

// PaintShopUnusedZero5
static void decomp_002DA348(void) {
    return ret(0);
}
DECOMP_PORT(002DA348, 0)

// PaintShopUnusedZero6
static void decomp_002DA350(void) {
    return ret(0);
}
DECOMP_PORT(002DA350, 0)

// PaintShopUnusedNothing8
static void decomp_002DA358(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA358, 0)

// PaintShopUnusedNothing9
static void decomp_002DA360(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA360, 0)

// PaintShopUnusedNothing10
static void decomp_002DA368(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA368, 0)

// PaintShopUnusedNothing11
static void decomp_002DA370(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA370, 0)

// PaintShopUnusedNothing12
static void decomp_002DA378(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA378, 0)

// PaintShopUnusedNothing13
static void decomp_002DA380(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA380, 0)

// PaintShopUnusedNothing14
static void decomp_002DA388(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA388, 0)

// PaintShopUnusedNothing15
static void decomp_002DA390(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA390, 0)

// PaintShopUnusedNothing16
static void decomp_002DA398(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA398, 0)

// PaintShopUnusedNothing17
static void decomp_002DA3A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA3A0, 0)

// PaintShopUnusedNothing18
static void decomp_002DA3A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA3A8, 0)

// PaintShopUnusedNothing19
static void decomp_002DA3B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA3B0, 0)

// PaintShopUnusedNothing20
static void decomp_002DA3B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA3B8, 0)

// PaintShopUnusedRedraw1
static void decomp_002DA3C0(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002DA3C0, 0)

// PaintShopUnusedNothing21
static void decomp_002DA3C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA3C8, 0)

// PaintShopUnusedNothing22
static void decomp_002DA3D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA3D0, 0)

// PaintShopUnusedNothing23
static void decomp_002DA3D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA3D8, 0)

// PageDestroy21
static void decomp_002DA3E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002DA3E0, 0)

// ColourSwatchesColour
static void decomp_002DA408(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_002D61F0, 0x2DA424, i32(self + i32(self + 0x58) * 4 + 0x18)));
}
DECOMP_PORT(002DA408, 0)

// CustomCarSaveRegister
static void decomp_002DA430(void) {
    return tail(f_00338398, 0x43436172, 1, i32(0x3D81F4), 0x10, 0x2DA478);
}
DECOMP_PORT(002DA430, kDiffNoResult)

// PaintShopStaticInit3
static void decomp_002DA458(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2DA46C, 0x4A8BF0));
}
DECOMP_PORT(002DA458, 0)

// CustomCarSaveLoaded
static void decomp_002DA478(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA478, 0)
