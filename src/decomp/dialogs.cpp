// Boxes that ask yes, no or OK, and the lists of saved files.
// Files: ok.lyt, yesno.lyt, yesnocan.lyt, input.lyt, OpenFile.lyt, NamedSaveFile.lyt.
// Names it looks up (settings, widgets, parts): buttonok, title, message, yes, buttonyes, buttonno, cancel, input, load, prompt, file, Save, Delete,
// save.
// State: 0x4A1A88, 0x4A1A80, 0x4A1A90, 0x4A1820, 0x4A1828, 0x4A1818, 0x4A1A7C, 0x4A1A8C, 0x4A1A84, 0x3D7400.
// Called by: widgets_events, widgets_more, widgets, menu_save_names, widgets_scroll, menu_movies, paint_shop, menu_main, town.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#ifndef DECOMP_PARITY_TEST
#include "../career_trace.h"
#endif

extern "C" {
void f_00270C10(void), f_00271420(void), f_00271490(void), f_00271A28(void), f_00271D08(void), f_00271D50(void), f_00272548(void);
void f_00272668(void), f_00273790(void), f_00273890(void), f_00273988(void), f_00273A88(void), f_00273D20(void), f_00274E00(void);
void f_00279CB0(void), f_00279D58(void), f_00279DA0(void), f_00279E18(void), f_00279E90(void), f_00279F10(void), f_00279FA0(void);
void f_0027A028(void), f_0027A318(void), f_0027F920(void), f_0032F118(void), f_0032FD58(void), f_00330030(void), f_003300A8(void);
void f_003301A8(void), f_00330668(void), f_003306B0(void), f_003306F8(void), f_00330790(void), f_00331BD8(void), f_00331E48(void);
void f_003A5FD0(void), f_003A7068(void), f_003A738C(void), f_003A74B8(void), f_003A778C(void), f_003A78A0(void), f_003A7E30(void);
}

using namespace decomp_lang;

// DialogOkWithFlag
static void decomp_00271A28(void) {
    Frame frame(0x150);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x10) = 0x410508 /* "button - OK" */;
    i32(frame.sp + 0x14) = call(f_0027F920, 0x271A84);
    if (i32(frame.sp + 0x14) != 0) call(f_00271420, 0x271AA0, 0x1F);
    call(f_00279F10, 0x271AD8, frame.sp + 0x20, 0x410528, frame.sp + 0xC, 0, 0);
    call(f_00279FA0, 0x271AFC, frame.sp + 0x34, 0x410528, -2, 0);
    call(f_0027A028, 0x271B1C, frame.sp + 0x48, 0x1B, -1, 0);
    call(f_0027A028, 0x271B3C, frame.sp + 0x5C, 0xD, -2, 0);
    call(f_00279E90, 0x271B60, frame.sp + 0x70, 0x410530 /* "buttonok" */, i32(frame.sp + 0x10), 4);
    call(f_00279E90, 0x271B84, frame.sp + 0x84, 0x410540 /* "title" */, i32(frame.sp), 0x20);
    call(f_00279E90, 0x271BA8, frame.sp + 0x98, 0x410548 /* "message" */, i32(frame.sp + 4), 4);
    uint64_t v100 = u64(0x4A1820);
    int32_t v101 = i32(0x4A1828);
    u64(frame.sp + 0xAC) = u64(0x4A1818);
    u64(frame.sp + 0xB4) = v100;
    i32(frame.sp + 0xBC) = v101;
    call(f_003A5FD0, 0x271C04, frame.sp + 0xE0, 0, 0x14);
    i32(frame.sp + 0xE0) = 0x410550 /* "ok.lyt" */;
    i32(frame.sp + 0xE4) = frame.sp + 0x20;
    int32_t v114 = i32(frame.sp + 8);
    if (i32(frame.sp + 8) == 0) v114 = 0x274E40;
    i32(frame.sp + 0xE8) = v114;
    u64(frame.sp + 0xC0) = u64(frame.sp + 0xE0);
    u64(frame.sp + 0xC8) = u64(frame.sp + 0xE8);
    i32(frame.sp + 0xD0) = i32(frame.sp + 0xF0);
    call(f_00270C10, 0x271C80, frame.sp + 0xC0, -999, -999, 1);
    int32_t v130 = i32(frame.sp + 0x14);
    if (v130 != 0) v130 = call(f_00271490, 0x271C98, 0x1F);
    return ret(v130);
}
DECOMP_PORT(00271A28, 0)

// DialogOkAndFlag
static void decomp_00271CC0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    return ret(call(f_00271A28, 0x271CF0, i32(frame.sp), i32(frame.sp + 4), i32(frame.sp + 8)));
}
DECOMP_PORT(00271CC0, 0)

// DialogOk
static void decomp_00271D08(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
#ifndef DECOMP_PARITY_TEST
    if (career_trace::enabled()) {
        char title[64], msg[96];
        career_trace::safe_cstr(static_cast<uint32_t>(self), title, sizeof(title));
        career_trace::safe_cstr(static_cast<uint32_t>(b), msg, sizeof(msg));
        career_trace::log_ee("DialogOk", 0x00271D08u, "title=\"%s\" msg=\"%s\"", title, msg);
    }
#endif
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    return ret(call(f_00271A28, 0x271D34, i32(frame.sp), i32(frame.sp + 4), 0));
}
DECOMP_PORT(00271D08, 0)

// DialogYesNo
static void decomp_00271D50(void) {
    Frame frame(0x1A0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
#ifndef DECOMP_PARITY_TEST
    if (career_trace::enabled()) {
        char title[64], msg[96];
        career_trace::safe_cstr(static_cast<uint32_t>(self), title, sizeof(title));
        career_trace::safe_cstr(static_cast<uint32_t>(b), msg, sizeof(msg));
        career_trace::log_ee("DialogYesNo", 0x00271D50u, "title=\"%s\" msg=\"%s\"", title, msg);
    }
#endif
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x10) = 1;
    i32(frame.sp + 0x14) = 0x410558 /* "button - Yes" */;
    i32(frame.sp + 0x18) = 0x410568 /* "button - No" */;
    i32(frame.sp + 0x1C) = call(f_0027F920, 0x271DD4);
    if (i32(frame.sp + 0x1C) != 0) call(f_00271420, 0x271DF0, 0x1F);
    call(f_00279FA0, 0x271E20, frame.sp + 0x20, 0x410598 /* "yes" */, -2, 0);
    call(f_00279FA0, 0x271E44, frame.sp + 0x34, 0x4105A0, -3, 0);
    call(f_00279E90, 0x271E68, frame.sp + 0x48, 0x410540 /* "title" */, i32(frame.sp), 4);
    call(f_00279E90, 0x271E8C, frame.sp + 0x5C, 0x410548 /* "message" */, i32(frame.sp + 4), 4);
    call(f_00279E90, 0x271EB0, frame.sp + 0x70, 0x4105A8 /* "buttonyes" */, i32(frame.sp + 0x14), 4);
    call(f_00279E90, 0x271ED4, frame.sp + 0x84, 0x4105B8 /* "buttonno" */, i32(frame.sp + 0x18), 4);
    call(f_00279F10, 0x271F00, frame.sp + 0x98, 0x410598 /* "yes" */, frame.sp + 0xC, 0, 0);
    call(f_00279F10, 0x271F2C, frame.sp + 0xAC, 0x4105A0, frame.sp + 0x10, 0, 0);
    call(f_0027A028, 0x271F4C, frame.sp + 0xC0, 0xD, -2, 0);
    call(f_0027A028, 0x271F6C, frame.sp + 0xD4, 0x1B, -3, 0);
    uint64_t v135 = u64(0x4A1820);
    int32_t v136 = i32(0x4A1828);
    u64(frame.sp + 0xE8) = u64(0x4A1818);
    u64(frame.sp + 0xF0) = v135;
    i32(frame.sp + 0xF8) = v136;
    call(f_003A5FD0, 0x271FC8, frame.sp + 0x120, 0, 0x14);
    i32(frame.sp + 0x120) = 0x4105C8 /* "yesno.lyt" */;
    i32(frame.sp + 0x124) = frame.sp + 0x20;
    i32(frame.sp + 0x128) = i32(frame.sp + 8);
    u64(frame.sp + 0x100) = u64(frame.sp + 0x120);
    u64(frame.sp + 0x108) = u64(frame.sp + 0x128);
    i32(frame.sp + 0x110) = i32(frame.sp + 0x130);
    i32(frame.sp + 0x140) = call(f_00270C10, 0x272030, frame.sp + 0x100, -999, -999, 1) == -2;
    if (i32(frame.sp + 0x1C) != 0) call(f_00271490, 0x272058, 0x1F);
    return ret(i32(frame.sp + 0x140));
}
DECOMP_PORT(00271D50, 0)

// DialogYesNoCancel
static void decomp_00272090(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    call(f_00279E90, 0x2720E4, frame.sp + 0x10, 0x410540 /* "title" */, i32(frame.sp), 0x20);
    call(f_00279E90, 0x272108, frame.sp + 0x24, 0x410548 /* "message" */, i32(frame.sp + 4), 0x20);
    call(f_00279FA0, 0x27212C, frame.sp + 0x38, 0x410598 /* "yes" */, -2, 0);
    call(f_0027A028, 0x27214C, frame.sp + 0x4C, 0x79, -2, 0);
    call(f_00279FA0, 0x272170, frame.sp + 0x60, 0x4105A0, -3, 0);
    call(f_0027A028, 0x272190, frame.sp + 0x74, 0x6E, -3, 0);
    call(f_00279FA0, 0x2721B4, frame.sp + 0x88, 0x4105D8 /* "cancel" */, -1, 0);
    uint64_t v87 = u64(0x4A1820);
    int32_t v88 = i32(0x4A1828);
    u64(frame.sp + 0x9C) = u64(0x4A1818);
    u64(frame.sp + 0xA4) = v87;
    i32(frame.sp + 0xAC) = v88;
    call(f_003A5FD0, 0x272210, frame.sp + 0xD0, 0, 0x14);
    i32(frame.sp + 0xD0) = 0x4105E0 /* "yesnocan.lyt" */;
    i32(frame.sp + 0xD4) = frame.sp + 0x10;
    u64(frame.sp + 0xB0) = u64(frame.sp + 0xD0);
    u64(frame.sp + 0xB8) = u64(frame.sp + 0xD8);
    i32(frame.sp + 0xC0) = i32(frame.sp + 0xE0);
    return ret(call(f_00270C10, 0x272270, frame.sp + 0xB0, -999, -999, 1));
}
DECOMP_PORT(00272090, 0)

// DialogInputDone
static void decomp_002722A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    call(f_00331BD8, 0x2722D4);
    return ret(0);
}
DECOMP_PORT(002722A8, 0)

// DialogInput
static void decomp_002722F8(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v124;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = d;
    call(f_003A778C, 0x272338, 0x4A1978, i32(frame.sp + 8));
    i32(0x4A1A78) = i32(frame.sp + 0xC);
    call(f_0027A028, 0x272374, frame.sp + 0x10, 0x16, 0, 0x2722A8);
    call(f_00279E90, 0x272398, frame.sp + 0x24, 0x410540 /* "title" */, i32(frame.sp), 0x20);
    call(f_00279E90, 0x2723BC, frame.sp + 0x38, 0x410548 /* "message" */, i32(frame.sp + 4), 0x20);
    call(f_00279FA0, 0x2723E0, frame.sp + 0x4C, 0x410598 /* "yes" */, -2, 0);
    call(f_00279FA0, 0x272404, frame.sp + 0x60, 0x4105A0, -1, 0);
    call(f_00279E90, 0x27242C, frame.sp + 0x74, 0x4105F0 /* "input" */, 0x4A1978, i32(frame.sp + 0xC));
    uint64_t v90 = u64(0x4A1820);
    int32_t v91 = i32(0x4A1828);
    u64(frame.sp + 0x88) = u64(0x4A1818);
    u64(frame.sp + 0x90) = v90;
    i32(frame.sp + 0x98) = v91;
    call(f_003A5FD0, 0x272488, frame.sp + 0xC0, 0, 0x14);
    i32(frame.sp + 0xC0) = 0x4105F8 /* "input.lyt" */;
    i32(frame.sp + 0xC4) = frame.sp + 0x10;
    u64(frame.sp + 0xA0) = u64(frame.sp + 0xC0);
    u64(frame.sp + 0xA8) = u64(frame.sp + 0xC8);
    i32(frame.sp + 0xB0) = i32(frame.sp + 0xD0);
    if (call(f_00270C10, 0x2724E8, frame.sp + 0xA0, -999, -999, 1) != -2) {
        v124 = 0;
    } else {
        call(f_003A778C, 0x272508, i32(frame.sp + 8), 0x4A1978);
        v124 = 1;
    }
    return ret(v124);
}
DECOMP_PORT(002722F8, 0)

// FileDialogFollowList
static void decomp_00272548(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    call(f_00274E00, 0x272564);
    if (i32(0x4A1A7C) != file_dialog::row()) {
        if (file_dialog::row() >= 0) {
            i32(frame.sp + 4) = call(f_00273A88, 0x2725A8, i32(0x4A1A84), file_dialog::row(), 0);
            if (i32(frame.sp + 4) == 0) {
                file_dialog::row() = -1;
            } else {
                call(f_003A778C, 0x2725CC, file_dialog::name(), i32(frame.sp + 4));
            }
        }
        i32(0x4A1A7C) = file_dialog::row();
    }
    return ret(0);
}
DECOMP_PORT(00272548, 0)

// FileDialogHasChoice
static void decomp_00272618(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7;
    i32(frame.sp) = self;
    if (file_dialog::row() < 0) {
        v7 = 0;
    } else {
        v7 = 1;
    }
    return ret(v7);
}
DECOMP_PORT(00272618, 0)

// FileExists
static void decomp_00272668(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v17;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = call(f_0032F118, 0x272688, i32(frame.sp));
    if (i32(frame.sp + 4) == -1) {
        v17 = 0;
    } else {
        call(f_00330790, 0x2726AC, frame.sp + 4);
        v17 = 1;
    }
    return ret(v17);
}
DECOMP_PORT(00272668, 0)

// DialogOpenFile
static void decomp_002726E0(void) {
    Frame frame(0x550);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v329;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = d;
    i32(frame.sp + 0x10) = e;
    i32(frame.sp + 0x14) = f;
    file_dialog::row() = -1;
    i32(0x4A1A7C) = -1;
    i8(frame.sp + 0x20) = u8(0x410608);
    call(f_003A5FD0, 0x272750, frame.sp + 0x21, 0, 0x12B);
    call(f_003A7068, 0x272770, frame.sp + 0x150, 0x410610 /* "%s%s" */, i32(frame.sp + 0x14), i32(frame.sp + 8));
    call(f_003A778C, 0x272784, frame.sp + 0x20, i32(frame.sp + 0xC));
    i32(frame.sp + 0x260) = call(f_003A7E30, 0x272798, frame.sp + 0x20, 0x2E);
    if (i32(frame.sp + 0x260) != 0) i8(i32(frame.sp + 0x260)) = 0;
    i32(frame.sp + 0x264) = 0x20;
    call(f_00273790, 0x2727D0, frame.sp + 0x270, 0x100, 0x20);
    call(f_00279CB0, 0x2727EC, frame.sp + 0x290, 0x100, 0x10, 0);
    i32(0x4A1A84) = frame.sp + 0x270;
    file_dialog::name() = frame.sp + 0x20;
    i32(0x4A1A8C) = i32(frame.sp + 0x14);
    i32(0x4A1A90) = call(f_003A7E30, 0x272820, i32(frame.sp + 8), 0x2E);
    i32(frame.sp + 0x3B0) = call(f_003300A8, 0x272844, frame.sp + 0x150, frame.sp + 0x2A0, 0x104);
    if (i32(frame.sp + 0x3B0) == -1) {
        call(f_00331E48, 0x272998, 0x410618 /* "Couldn't find any files matching "%s"" */, i32(frame.sp + 8));
    } else {
        for (;;) {
            call(f_003A7068, 0x272884, frame.sp + 0x3C0, 0x410610 /* "%s%s" */, i32(frame.sp + 0x14), frame.sp + 0x2A0);
            i32(frame.sp + 0x4D0) = call(f_00330668, 0x272894, frame.sp + 0x3C0);
            i32(frame.sp + 0x4D0) = i32(frame.sp + 0x4D0) ^ 1;
            i32(frame.sp + 0x4D4) = call(f_003A7E30, 0x2728B8, frame.sp + 0x2A0, 0x2E);
            if (i32(frame.sp + 0x4D4) != 0) i8(i32(frame.sp + 0x4D4)) = 0;
            i32(frame.sp + 0x4D4) = call(f_003A7E30, 0x2728E4, frame.sp + 0x2A0, 0x5C);
            if (i32(frame.sp + 0x4D4) != 0) {
                i32(frame.sp + 0x4D4) = i32(frame.sp + 0x4D4) + 1;
            } else {
                i32(frame.sp + 0x4D4) = frame.sp + 0x2A0;
            }
            call(f_00273988, 0x272928, frame.sp + 0x270, i32(frame.sp + 0x4D4), 0);
            if (call(f_00330030, 0x272940, i32(frame.sp + 0x3B0), frame.sp + 0x2A0, 0x104) == 0) {
                call(f_0032FD58, 0x272964, i32(frame.sp + 0x3B0));
                call(f_00273D20, 0x272974, frame.sp + 0x270);
                file_dialog::row() = 0;
                break;
            }
        }
    }
    call(f_00279FA0, 0x2729C8, frame.sp + 0x3C0, 0x4105D8 /* "cancel" */, -1, 0);
    call(f_00279FA0, 0x2729EC, frame.sp + 0x3D4, 0x410640 /* "load" */, -2, 0);
    call(f_0027A028, 0x272A0C, frame.sp + 0x3E8, 0x1B, -1, 0);
    call(f_0027A028, 0x272A2C, frame.sp + 0x3FC, 0xD, -2, 0);
    call(f_00279E90, 0x272A50, frame.sp + 0x410, 0x410648 /* "prompt" */, i32(frame.sp + 4), 0);
    call(f_00279E90, 0x272A74, frame.sp + 0x424, 0x410540 /* "title" */, i32(frame.sp), 0);
    call(f_00279E90, 0x272A9C, frame.sp + 0x438, 0x410650 /* "file" */, frame.sp + 0x20, 0);
    call(f_00279E18, 0x272AC0, frame.sp + 0x44C, 0x410650 /* "file" */, frame.sp + 0x270);
    call(f_00279DA0, 0x272AE4, frame.sp + 0x460, 0x410650 /* "file" */, frame.sp + 0x290);
    call(f_00279F10, 0x272B10, frame.sp + 0x474, 0x410650 /* "file" */, 0x4A1A80, 0, 0);
    uint64_t v264 = u64(0x4A1820);
    int32_t v265 = i32(0x4A1828);
    u64(frame.sp + 0x488) = u64(0x4A1818);
    u64(frame.sp + 0x490) = v264;
    i32(frame.sp + 0x498) = v265;
    call(f_003A5FD0, 0x272B6C, frame.sp + 0x4E0, 0, 0x14);
    i32(frame.sp + 0x4E0) = 0x410658 /* "OpenFile.lyt" */;
    i32(frame.sp + 0x4E4) = frame.sp + 0x3C0;
    i32(frame.sp + 0x4E8) = 0x272548;
    u64(frame.sp + 0x4A0) = u64(frame.sp + 0x4E0);
    u64(frame.sp + 0x4A8) = u64(frame.sp + 0x4E8);
    i32(frame.sp + 0x4B0) = i32(frame.sp + 0x4F0);
    i32(frame.sp + 0x4D4) = call(f_00270C10, 0x272BD8, frame.sp + 0x4A0, -999, -999, 1) == -2;
    if (i32(frame.sp + 0x4D4) != 0 && i8(frame.sp + 0x20) != 0) {
        call(f_003A7068, 0x272C20, i32(frame.sp + 0xC), 0x410610 /* "%s%s" */, i32(frame.sp + 0x14), frame.sp + 0x20);
        i32(frame.sp + 0x4D0) = call(f_003A7E30, 0x272C30, i32(frame.sp + 8), 0x2E);
        if (i32(frame.sp + 0x4D0) != 0) call(f_003A738C, 0x272C50, i32(frame.sp + 0xC), i32(frame.sp + 0x4D0));
        int32_t v319 = call(f_00272668, 0x272C5C, i32(frame.sp + 0xC));
        call(f_00273890, 0x272C74, frame.sp + 0x270, 2);
        v329 = v319;
    } else {
        call(f_00273890, 0x272C94, frame.sp + 0x270, 2);
        v329 = 0;
    }
    return ret(v329);
}
DECOMP_PORT(002726E0, 0)

// FileDialogSaveCheck
static void decomp_00272CC8(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    int32_t v58;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = file_dialog::name();
    for (;;) {
        if (i8(i32(frame.sp + 8)) == 0) {
            if (i32(frame.sp + 4) == 0) i32(frame.sp + 4) = call(f_003306B0, 0x272D64, file_dialog::name());
            if (i32(frame.sp + 4) == 0) {
                int32_t v19 = i32(0x4A1A90);
                if (i32(0x4A1A90) == 0) v19 = 0x40F820;
                call(f_003A7068, 0x272DC0, frame.sp + 0x10, 0x410680 /* "%s%s%s" */, i32(0x4A1A8C), file_dialog::name(), v19);
                if (call(f_003306F8, 0x272DD0, frame.sp + 0x10) != 0 && call(f_00330668, 0x272DE8, frame.sp + 0x10) == 0) {
                    call(f_00331E48, 0x272E08, 0x410688 /* "Save: %s is not writable" */, frame.sp + 0x10);
                    call(f_00271D08, 0x272E20, 0x4106A8 /* "Save" */, 0x4106B0 /* "Can't save over!" */);
                    v58 = 0;
                    return ret(v58);
                }
            }
            if (i8(file_dialog::name()) == 0) i32(frame.sp + 4) = 1;
            if (i32(frame.sp + 4) == 0) {
                v58 = 1;
            } else {
                call(f_00331E48, 0x272E6C, 0x4106C8 /* "Save: Bad filename %s" */, file_dialog::name());
                call(f_00271D08, 0x272E84, 0x4106A8 /* "Save" */, 0x4106E0 /* "Bad filename" */);
                v58 = 0;
            }
            return ret(v58);
        }
        if (call(f_003A74B8, 0x272D24, i32(0x3D7400), i8(i32(frame.sp + 8))) != 0) i32(frame.sp + 4) = 1;
        i32(frame.sp + 8) = i32(frame.sp + 8) + 1;
    }
}
DECOMP_PORT(00272CC8, 0)

// FileDialogDelete
static void decomp_00272EB8(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    int32_t v42;
    i32(frame.sp) = self;
    int32_t v8 = i32(0x4A1A90);
    if (i32(0x4A1A90) == 0) v8 = 0x40F820;
    call(f_003A7068, 0x272F18, frame.sp + 0x10, 0x410680 /* "%s%s%s" */, i32(0x4A1A8C), file_dialog::name(), v8);
    if (call(f_00330668, 0x272F28, frame.sp + 0x10) != 0) {
        if (call(f_00271D50, 0x272F88, 0x410710 /* "Delete" */, 0x410728 /* "Really delete?" */, 0) == 0) {
            v42 = 0;
        } else {
            if (call(f_003301A8, 0x272FA0, frame.sp + 0x10) == 0) call(f_00271D08, 0x272FC0, 0x410710 /* "Delete" */, 0x410738 /* "Couldn't delete!" */);
            v42 = 1;
        }
    } else {
        call(f_00331E48, 0x272F48, 0x4106F0 /* "Delete: %s is not writable" */, frame.sp + 0x10);
        call(f_00271D08, 0x272F60, 0x410710 /* "Delete" */, 0x410718 /* "Can't delete!" */);
        v42 = 0;
    }
    return ret(v42);
}
DECOMP_PORT(00272EB8, 0)

// FileDialogCleanName
static void decomp_00272FF0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = 0;
    for (;;) {
        int32_t length = call(f_003A78A0, 0x273018, file_dialog::name());
        if ((uint32_t)i32(frame.sp + 4) >= (uint32_t)length) return ret(call(f_00272548, 0x273098, i32(frame.sp)));
        if (call(f_003A74B8, 0x273058, i32(0x3D7400), i8(file_dialog::name() + i32(frame.sp + 4))) != 0) i8(file_dialog::name() + i32(frame.sp + 4)) = 0x5F;
        i32(frame.sp + 4) = i32(frame.sp + 4) + 1;
    }
}
DECOMP_PORT(00272FF0, 0)

// DialogSaveFile
static void decomp_002730C0(void) {
    Frame frame(0x770);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v344;
    int32_t v124;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = d;
    i32(frame.sp + 0x10) = e;
    i32(frame.sp + 0x14) = f;
    file_dialog::row() = 0;
    i32(0x4A1A7C) = -1;
    call(f_003A7068, 0x27312C, frame.sp + 0x150, 0x410610 /* "%s%s" */, i32(frame.sp + 0x14), i32(frame.sp + 8), e, f);
    call(f_003A778C, 0x273140, frame.sp + 0x20, i32(frame.sp + 0xC));
    i32(frame.sp + 0x260) = call(f_003A7E30, 0x273154, frame.sp + 0x20, 0x2E);
    if (i32(frame.sp + 0x260) != 0) i8(i32(frame.sp + 0x260)) = 0;
    i32(frame.sp + 0x264) = 0x20;
    i32(frame.sp + 0x268) = 0x10;
    call(f_00273790, 0x273194, frame.sp + 0x270, 0x100, 0x20);
    call(f_00279CB0, 0x2731B0, frame.sp + 0x290, 0x100, 0x10, 0);
    i32(0x4A1A84) = frame.sp + 0x270;
    file_dialog::name() = frame.sp + 0x20;
    i32(0x4A1A8C) = i32(frame.sp + 0x14);
    i32(0x4A1A90) = call(f_003A7E30, 0x2731E4, i32(frame.sp + 8), 0x2E);
    i32(frame.sp + 0x2A0) = 0;
    i32(frame.sp + 0x2A4) = 0x21;
    for (;;) {
        call(f_00279D58, 0x273208, frame.sp + 0x270);
        i32(frame.sp + 0x3C0) = call(f_003300A8, 0x273224, frame.sp + 0x150, frame.sp + 0x2B0, 0x104);
        if (i32(frame.sp + 0x3C0) == -1) {
            call(f_00331E48, 0x273390, 0x410618 /* "Couldn't find any files matching "%s"" */, frame.sp + 0x150);
        } else {
            for (;;) {
                call(f_003A7068, 0x273264, frame.sp + 0x3D0, 0x410610 /* "%s%s" */, i32(frame.sp + 0x14), frame.sp + 0x2B0);
                i32(frame.sp + 0x4E0) = call(f_00330668, 0x273274, frame.sp + 0x3D0);
                i32(frame.sp + 0x4E0) = i32(frame.sp + 0x4E0) ^ 1;
                i32(frame.sp + 0x4E4) = call(f_003A7E30, 0x273298, frame.sp + 0x2B0, 0x2E);
                if (i32(frame.sp + 0x4E4) != 0) i8(i32(frame.sp + 0x4E4)) = 0;
                i32(frame.sp + 0x4E4) = call(f_003A7E30, 0x2732C4, frame.sp + 0x2B0, 0x5C);
                if (i32(frame.sp + 0x4E4) != 0) {
                    i32(frame.sp + 0x4E4) = i32(frame.sp + 0x4E4) + 1;
                } else {
                    i32(frame.sp + 0x4E4) = frame.sp + 0x2B0;
                }
                if (i32(frame.sp + 0x4E0) == 0) {
                    v124 = 0;
                } else {
                    v124 = -1;
                }
                call(f_00273988, 0x273324, frame.sp + 0x270, i32(frame.sp + 0x4E4), v124);
                if (call(f_00330030, 0x27333C, i32(frame.sp + 0x3C0), frame.sp + 0x2B0, 0x104) == 0) {
                    call(f_0032FD58, 0x273360, i32(frame.sp + 0x3C0));
                    call(f_00273D20, 0x273370, frame.sp + 0x270);
                    break;
                }
            }
        }
        call(f_00279FA0, 0x2733C0, frame.sp + 0x3D0, 0x4105D8 /* "cancel" */, -1, 0);
        call(f_00279FA0, 0x2733E8, frame.sp + 0x3E4, 0x410750 /* "save" */, -2, 0x272CC8);
        call(f_0027A028, 0x27340C, frame.sp + 0x3F8, 0xD, -2, 0x272CC8);
        call(f_0027A028, 0x27342C, frame.sp + 0x40C, 0x1B, -1, 0);
        call(f_00279E90, 0x273450, frame.sp + 0x420, 0x410648 /* "prompt" */, i32(frame.sp + 4), 0);
        call(f_00279E90, 0x273474, frame.sp + 0x434, 0x410540 /* "title" */, i32(frame.sp), 0);
        int32_t v222 = call(f_0027A318, 0x273490, 0x20, 0x10);
        call(f_00279E90, 0x2734AC, frame.sp + 0x448, 0x410650 /* "file" */, frame.sp + 0x20, v222);
        call(f_00279F10, 0x2734D8, frame.sp + 0x45C, 0x410650 /* "file" */, 0x4A1A80, 0, 0);
        call(f_00279E18, 0x2734FC, frame.sp + 0x470, 0x410650 /* "file" */, frame.sp + 0x270);
        call(f_00279DA0, 0x273520, frame.sp + 0x484, 0x410650 /* "file" */, frame.sp + 0x290);
        uint64_t v271 = u64(0x4A1820);
        int32_t v272 = i32(0x4A1828);
        u64(frame.sp + 0x498) = u64(0x4A1818);
        u64(frame.sp + 0x4A0) = v271;
        i32(frame.sp + 0x4A8) = v272;
        call(f_003A5FD0, 0x27357C, frame.sp + 0x4F0, 0, 0x14);
        i32(frame.sp + 0x4F0) = 0x410758 /* "NamedSaveFile.lyt" */;
        i32(frame.sp + 0x4F4) = frame.sp + 0x3D0;
        i32(frame.sp + 0x4F8) = 0x272FF0;
        u64(frame.sp + 0x4B0) = u64(frame.sp + 0x4F0);
        u64(frame.sp + 0x4B8) = u64(frame.sp + 0x4F8);
        i32(frame.sp + 0x4C0) = i32(frame.sp + 0x500);
        i32(frame.sp + 0x2A0) = call(f_00270C10, 0x2735E8, frame.sp + 0x4B0, -999, -999, 1);
        if (i32(frame.sp + 0x2A0) != 0x21) {
            if (i32(frame.sp + 0x2A0) == -2) {
                int32_t v307 = i32(0x4A1A90);
                if (i32(0x4A1A90) == 0) v307 = 0x40F820;
                call(f_003A7068, 0x273660, frame.sp + 0x510, 0x410680 /* "%s%s%s" */, i32(frame.sp + 0x14), frame.sp + 0x20, v307);
                if (call(f_00272668, 0x273670, frame.sp + 0x510) == 0 || call(f_00271D50, 0x273694, 0x4106A8 /* "Save" */, 0x410770 /* "Overwrite file?" */, 0) != 0) {
                    call(f_003A778C, 0x2736B8, i32(frame.sp + 0xC), frame.sp + 0x510);
                    call(f_00273890, 0x2736CC, frame.sp + 0x270, 2);
                    v344 = 1;
                    return ret(v344);
                }
            }
            call(f_00273890, 0x2736EC, frame.sp + 0x270, 2);
            v344 = 0;
            return ret(v344);
        }
    }
}
DECOMP_PORT(002730C0, 0)

// UiInLayout
static void decomp_00273720(void) {
    return ret(i32(0x4A1848));
}
DECOMP_PORT(00273720, 0)

// UiLayoutItemValue
static void decomp_00273758(void) {
    return ret(ui_state::layout_value());
}
DECOMP_PORT(00273758, 0)
