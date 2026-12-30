// The main menu, and what it starts.
// Files: overlay.gtx, bnkg.gtx, main.lyt, options.lyt.
// Names it looks up (settings, widgets, parts): arcade, career, load, options, version, copyright, prev_player, fader, player_name, next_player,
// audio, video, screenadjust, controller, extras, soundtracks, Alert, effects_volume, damage_mode, breakdown_mode, ghost_type, race_type, rules,
// auto_drive, custom_strength, wear_factor, opponent_strength, player_driver.
// Memory it takes, bytes: "AnimeSetStack" 136.
// State: 0x4A7EE0, 0x3D749C, 0x3DC978, 0x3D7470, 0x3DC97C, 0x4A7FF8, 0x4A8028, 0x4A8088, 0x3D7460, 0x4A7EE4.
// Called by: ai_tactics, voices, menu_movies, lap_rules, ui_loading, ui_motion, menu_champion, race_loop, drawing_flat.
// Native code around it: session_start.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#include "layout/page.h"
#include "layout/view.h"

extern "C" {
void f_0010A2F8(void), f_0010BA60(void), f_001111E8(void), f_00112260(void), f_00112270(void), f_00112298(void), f_00112948(void);
void f_00112A70(void), f_00112D10(void), f_00112DD8(void), f_00112E30(void), f_00114860(void), f_00114CE8(void), f_00119290(void);
void f_001192E0(void), f_001193B0(void), f_00119428(void), f_00119488(void), f_001194A8(void), f_0011F9E8(void), f_0011FEE8(void);
void f_00120650(void), f_00120F58(void), f_00120FB8(void), f_00123958(void), f_00123970(void), f_00123978(void), f_00125298(void);
void f_001252F0(void), f_00125558(void), f_001255A0(void), f_00128CB0(void), f_0012A608(void), f_0012A700(void), f_0012DC30(void);
void f_0012E870(void), f_0012EA98(void), f_001326F8(void), f_00134708(void), f_00137750(void), f_00137838(void), f_00137940(void);
void f_0013D2B8(void), f_0013D2C0(void), f_0013D2D0(void), f_0013D448(void), f_0013D460(void), f_0015F550(void), f_0017F5D0(void);
void f_00180A00(void), f_0020EB40(void), f_00210E50(void), f_00211618(void), f_0023BC28(void), f_0023C010(void), f_0023CE80(void);
void f_0023CF80(void), f_0026A6B8(void), f_0026A6F0(void), f_00270C10(void), f_00271420(void), f_00271490(void), f_002715E0(void);
void f_00271808(void), f_00271878(void), f_002718F8(void), f_00271D08(void), f_002726E0(void), f_0028D6E8(void), f_00294D40(void);
void f_00297298(void), f_002979A8(void), f_00297A88(void), f_00298900(void), f_00298B00(void), f_0029A2B8(void), f_0029A9E8(void);
void f_0029AB38(void), f_0029AB48(void), f_0029B0E8(void), f_0029B2C8(void), f_0029B2D0(void), f_002A0B00(void), f_002A0B10(void);
void f_002A0B38(void), f_002A0B88(void), f_002A0DF0(void), f_002A1298(void), f_002A1BB8(void), f_002A1CA8(void), f_002A2260(void);
void f_002A2708(void), f_002A29A0(void), f_002A2A00(void), f_002A2BB0(void), f_002A2C28(void), f_002A3478(void), f_002A34E0(void);
void f_002A3B40(void), f_002A3CF0(void), f_002A4B30(void), f_002A4F78(void), f_002ABA08(void), f_002B6938(void), f_002B6EB0(void);
void f_002B6F20(void), f_002B6F50(void), f_002B75B0(void), f_002B9948(void), f_002BE6C8(void), f_002BEC08(void), f_002C1590(void);
void f_002C18B8(void), f_002C3088(void), f_002C5B38(void), f_002C6068(void), f_002C7340(void), f_002CB2C0(void), f_002CB410(void);
void f_002CBC50(void), f_002CBCB0(void), f_002CC858(void), f_002CD590(void), f_002CE118(void), f_002DBB40(void), f_002DE250(void);
void f_0032EC68(void), f_0032ED90(void), f_0032EDA0(void), f_00330160(void), f_00331BF0(void), f_00331DF0(void), f_00331E48(void);
void f_00335288(void), f_00337718(void), f_003386B8(void), f_0033C2E8(void), f_0033C458(void), f_0034D328(void), f_0034D7D0(void);
void f_0034DB70(void), f_0034DEC0(void), f_0034DFE0(void), f_0034E198(void), f_0034E530(void), f_0034F888(void), f_0034F8D0(void);
void f_0034F928(void), f_003A3CC8(void), f_003A5FD0(void), f_003A7068(void), f_003A778C(void);
}

using namespace decomp_lang;

// AnimationsBegin
static void decomp_002A0CF0(void) {
    Frame frame(0x20);
    if (i32(0x3D7460) != 0) call(f_00331DF0, 0x2A0D14, 0x413DE8 /* "uiAnime: system started twice" */);
    i32(0x3D7460) = 1;
    motion_sets::first() = 0;
    motion_sets::current() = 0;
    i32(0x4A7EC8) = 0;
    return ret(1);
}
DECOMP_PORT(002A0CF0, kDiffNoResult)

// AnimeSetStackFree
static void decomp_002A0D48(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_0012DC30, 0x2A0D58, self));
}
DECOMP_PORT(002A0D48, kDiffNoResult)

// AnimeSetStackNew
static void decomp_002A0D68(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x2A0D80, 0x88, 0x413E08 /* "AnimeSetStack" */);
    int32_t v10 = 0x1B;
    int32_t v11 = v6 + 0x6C;
    for (;;) {
        i32(v11) = 0;
        v10 -= 0xE;
        i32(v11 - 4) = 0;
        i32(v11 - 8) = 0;
        i32(v11 - 0xC) = 0;
        i32(v11 - 0x10) = 0;
        i32(v11 - 0x14) = 0;
        i32(v11 - 0x18) = 0;
        i32(v11 - 0x1C) = 0;
        i32(v11 - 0x20) = 0;
        i32(v11 - 0x24) = 0;
        i32(v11 - 0x28) = 0;
        i32(v11 - 0x2C) = 0;
        i32(v11 - 0x30) = 0;
        i32(v11 - 0x34) = 0;
        v11 -= 0x38;
        if (v10 < 0) {
            i32(v6 + 0x70) = 0;
            i32(v6 + 0x74) = 0;
            i32(v6 + 0x84) = 0;
            return ret(v6);
        }
    }
}
DECOMP_PORT(002A0D68, 0)

// OverlayTextPrint
static void decomp_002A0DF0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    if (call(f_0029AB48, 0x2A0E24) == 0) {
        int32_t v56 = view::screen_width();
        int32_t v58 = view::screen_height();
        return tail(frame, f_0029B0E8, c, i32(0x4A7EE0), d, e, Num(to_float(self - ((v56 + (int32_t)((uint32_t)v56 >> 0x1F)) >> 1))), Num(to_float(((v58 + (int32_t)((uint32_t)v58 >> 0x1F)) >> 1) - b)), Num(0.8f), Num(0.0f), Num(1.0f));
    }
    int32_t v24 = view::screen_width();
    int32_t v26 = view::screen_height();
    return tail(frame, f_0029A9E8, c, d, e, 0, Num(to_float(self - ((v24 + (int32_t)((uint32_t)v24 >> 0x1F)) >> 1))), Num(to_float(((v26 + (int32_t)((uint32_t)v26 >> 0x1F)) >> 1) - b)), Num(0.8f));
}
DECOMP_PORT(002A0DF0, 0)

// OverlayEnd
static void decomp_002A0F40(void) {
    Frame frame(0x10);
    if (call(f_0029AB48, 0x2A0F50) != 0) call(f_0029A2B8, 0x2A0F60);
    call(f_0034DEC0, 0x2A0F68, 8);
    call(f_0034DEC0, 0x2A0F70, 4);
    i32(0x4A7EE4) = 0;
    return tail(frame, f_0029AB38, 0);
}
DECOMP_PORT(002A0F40, 0)

// OverlayTextRight
static void decomp_002A0F88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    return tail(f_002A0DF0, self, b - 3, c, d, 9);
}
DECOMP_PORT(002A0F88, kDiffNoResult)

// OverlayTextCentre
static void decomp_002A0F98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    return tail(f_002A0DF0, self, b - 3, c, d, 0xA);
}
DECOMP_PORT(002A0F98, 0)

// OverlayText
static void decomp_002A0FA8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    return tail(f_002A0DF0, self, b, c, d, 0x14);
}
DECOMP_PORT(002A0FA8, 0)

// OverlayRect
static void decomp_002A0FB0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_0034F8D0, 0x2A0FE8, -1);
    int32_t v24 = view::screen_width();
    int32_t v26 = view::screen_height();
    int32_t v31 = (v24 + (int32_t)((uint32_t)v24 >> 0x1F)) >> 1;
    int32_t v32 = (v26 + (int32_t)((uint32_t)v26 >> 0x1F)) >> 1;
    call(f_0034E198, 0x2A1028, self - v31, v32 - b, c - v31, v32 - d, e);
    return tail(frame, f_0034F888);
}
DECOMP_PORT(002A0FB0, kDiffNoResult)

// MenuMainStaticInit
static void decomp_002A1048(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2A105C, 0x4A7ED8);
    i32(0x4A7ED0) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(002A1048, 0)

// OverlayTextWidth
static void decomp_002A1078(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    Num r16 = call_f(f_0029B2D0, 0x2A109C, i32(0x4A7EE0), self, Num(1.0f)) * 0.8f;
    return ret_f(r16, to_int(r16));
}
DECOMP_PORT(002A1078, kDiffFloatRet)

// OverlayTextHeight
static void decomp_002A10C0(void) {
    Frame frame(0x10);
    return ret(to_int(to_float(call(f_0029B2C8, 0x2A10D8, i32(0x4A7EE0))) * 0.8f));
}
DECOMP_PORT(002A10C0, 0)

// OverlayBegin
static void decomp_002A1108(void) {
    Frame frame(0x40);
    call(f_0034E530, 0x2A1134, Num(1.0f), Num(1000.0f), Num(1.4398968f));
    call(f_00297A88, 0x2A113C, frame.sp);
    int32_t v19 = view::screen_width();
    f32(frame.sp + 0x2C) = to_float(0 - ((v19 + (int32_t)((uint32_t)v19 >> 0x1F)) >> 1)) / view::half_width_copy();
    call(f_0034D7D0, 0x2A1178, frame.sp);
    call(f_0034DFE0, 0x2A1180, 8);
    call(f_0034DFE0, 0x2A1188, 4);
    i32(0x4A7EE4) = 1;
    return ret(call(f_0029AB38, 0x2A119C, 1));
}
DECOMP_PORT(002A1108, kDiffNoResult)

// OverlayFontFree
static void decomp_002A11A8(void) {
    Frame frame(0x20);
    int32_t v2 = 0x4A0000;
    int32_t v6 = i32(0x4A7EE0);
    i32(0x4A7EE8) = 0;
    if (v6 != 0) v2 = call(f_00298B00, 0x2A11D0, v6);
    i32(0x4A7EE0) = 0;
    return ret(v2);
}
DECOMP_PORT(002A11A8, kDiffNoResult)

// OverlayFontLoad
static void decomp_002A11E8(void) {
    Frame frame(0x20);
    i32(0x4A7EE8) = 1;
    int32_t v12 = 0x413F80 /* "overlay.gtx" */;
    if (call(f_001326F8, 0x2A1210, 0x413F80 /* "overlay.gtx" */) == 0) v12 = 0x413F90 /* "bnkg.gtx" */;
    int32_t v14 = call(f_00298900, 0x2A1228, v12);
    i32(0x4A7EE0) = v14;
    return ret(v14);
}
DECOMP_PORT(002A11E8, kDiffNoResult)

// MainMenuEveryFrame
static void decomp_002A1240(void) {
    Frame frame(0x10);
    call(f_00271420, 0x2A1250, 0xA);
    call(f_00271420, 0x2A1258, 2);
    call(f_00271490, 0x2A1260, 1);
    call(f_00271808, 0x2A126C, i32(0x4A7FC4));
    int32_t v21 = i32(0x3D7470);
    if (v21 != 0) {
        int32_t v23 = i32(v21 + 0x18);
        if (v23 != 0) return ret(v23);
    }
    return tail(frame, f_002A0B88);
}
DECOMP_PORT(002A1240, 0)

// MainMenuUpdate
static void decomp_002A1298(void) {
    Frame frame(0x210);
    int32_t v206;
    if (i32(0x3D7478) == 0) {
        call(f_00134708, 0x2A12E0, 0x4A7EF0, 0x414020 /* "Main_Menu:DefaultPlayerName" */);
        i32(0x3D7478) = 1;
    }
    if (i32(0x3D747C) == 0) {
        call(f_00134708, 0x2A130C, 0x4A7F00, 0x414040 /* "Main_Menu:PlayerName" */);
        i32(0x3D747C) = 1;
    }
    if (i32(0x3D7480) == 0) {
        call(f_00134708, 0x2A1338, 0x4A7F10, 0x414058 /* "Main_Menu:SingleRace" */);
        i32(0x3D7480) = 1;
    }
    if (i32(0x3D7484) == 0) {
        call(f_00134708, 0x2A1364, 0x4A7F20, 0x414070 /* "Main_Menu:Career" */);
        i32(0x3D7484) = 1;
    }
    if (i32(0x3D7488) == 0) {
        call(f_00134708, 0x2A1390, 0x4A7F30, 0x414088 /* "Main_Menu:Multiplayer" */);
        i32(0x3D7488) = 1;
    }
    if (i32(0x3D748C) == 0) {
        call(f_00134708, 0x2A13BC, 0x4A7F40, 0x4140A0 /* "Main_Menu:Options" */);
        i32(0x3D748C) = 1;
    }
    if (i32(0x3D7490) == 0) {
        call(f_00134708, 0x2A13E8, 0x4A7F50, 0x4140B8 /* "Main_Menu:Exit" */);
        i32(0x3D7490) = 1;
    }
    int32_t v83 = call(f_00119428, 0x2A13FC, 0);
    call(f_003A778C, 0x2A140C, 0x4A7F80, v83);
    i32(frame.sp + 0x28) = 0x2A1240;
    i32(frame.sp + 0x24) = 8;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x40) = 0x10;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x3C) = 0x2A17B0;
    i32(frame.sp + 0x54) = 0xF;
    i32(frame.sp + 0x58) = 0;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x50) = 0x2A17B0;
    i32(frame.sp + 0x68) = 0x11;
    i32(frame.sp + 0x6C) = 0;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x64) = 0x2A17B0;
    i32(frame.sp + 0x78) = 0x2A17B0;
    i32(frame.sp + 0x7C) = 4;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x14) = 0x414148;
    i32(frame.sp + 0x34) = 0x4140C8 /* "arcade" */;
    i32(frame.sp + 0x48) = 0x4140D0 /* "career" */;
    i32(frame.sp + 0x5C) = 0x4140D8 /* "load" */;
    i32(frame.sp + 0x70) = 0x4140E0 /* "options" */;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x18) = 1;
    i32(frame.sp + 0x20) = 0x413FA0;
    int32_t v121 = call(f_001192E0, 0x2A14F4);
    int32_t v126 = i32(0x3D746C);
    i32(frame.sp + 0x88) = 3;
    i32(frame.sp + 0x8C) = v121;
    i32(frame.sp + 0x94) = 0;
    i32(frame.sp + 0x90) = 0;
    i32(frame.sp + 0x9C) = 3;
    i32(frame.sp + 0xA0) = v126;
    i32(frame.sp + 0xA8) = 0;
    i32(frame.sp + 0xA4) = 0;
    i32(frame.sp + 0xB0) = 3;
    i32(frame.sp + 0xB8) = 0x12;
    i32(frame.sp + 0xB4) = 0x4A7F80;
    i32(frame.sp + 0xBC) = 0;
    i32(frame.sp + 0xC8) = 0x2A1990;
    i32(frame.sp + 0xC4) = 0;
    i32(frame.sp + 0xD0) = 0;
    i32(frame.sp + 0xCC) = 1;
    i32(frame.sp + 0x84) = 0x4140E8 /* "version" */;
    i32(frame.sp + 0xDC) = 0x2A1990;
    i32(frame.sp + 0xE0) = -1;
    i32(frame.sp + 0xD8) = 0;
    i32(frame.sp + 0xE4) = 0;
    i32(frame.sp + 0x98) = 0x4140F0 /* "copyright" */;
    i32(frame.sp + 0xEC) = 5;
    i32(frame.sp + 0xF0) = frame.sp;
    i32(frame.sp + 0xF8) = 0;
    i32(frame.sp + 0xF4) = 0;
    i32(frame.sp + 0xD4) = 0x414120 /* "prev_player" */;
    i32(frame.sp + 0xE8) = 0x414130 /* "fader" */;
    i32(frame.sp + 0xAC) = 0x414100 /* "player_name" */;
    i32(frame.sp + 0xC0) = 0x414110 /* "next_player" */;
    i32(frame.sp + 0x100) = 8;
    i32(frame.sp + 0xFC) = 0x413FA0;
    i32(frame.sp + 0x104) = 0x29FB78;
    i32(frame.sp + 0x108) = 2;
    i32(frame.sp + 0x10C) = 0;
    i32(frame.sp + 0x110) = 0x413FA0;
    i32(frame.sp + 0x114) = 8;
    i32(frame.sp + 0x118) = 0x2A17C8;
    i32(frame.sp + 0x120) = 0;
    i32(frame.sp + 0x11C) = 1;
    uint64_t v161 = u64(0x4A7F68);
    int32_t v162 = i32(0x4A7F70);
    u64(frame.sp + 0x124) = u64(0x4A7F60);
    u64(frame.sp + 0x12C) = v161;
    i32(frame.sp + 0x134) = v162;
    call(f_003A5FD0, 0x2A1654, frame.sp + 0x160, 0, 0x14);
    i32(frame.sp + 0x160) = 0x414138 /* "main.lyt" */;
    i32(frame.sp + 0x164) = frame.sp + 0x20;
    i32(frame.sp + 0x168) = 0x2A17F0;
    u64(frame.sp + 0x140) = u64(frame.sp + 0x160);
    u64(frame.sp + 0x148) = u64(frame.sp + 0x168);
    i32(frame.sp + 0x150) = i32(frame.sp + 0x170);
    i32(0x4A7FC8) = call(f_00337718, 0x2A16A0);
    if (i32(0x3D7474) == 0) {
        i32(frame.sp + 0x18) = 0;
    } else {
        i32(frame.sp + 0x18) = 1;
    }
    i32(0x3D7470) = frame.sp;
    int32_t v184 = call(f_00270C10, 0x2A16D8, frame.sp + 0x140, -999, -999, 3);
    i32(0x3D7470) = 0;
    i32(0x3D7474) = ~v184 != 0;
    int32_t v192 = call(f_00119428, 0x2A16F8, 0);
    call(f_003A778C, 0x2A1704, 0x4A7F80, v192);
    if (v184 < 0 && v184 >= -2) {
        call(f_002A1BB8, 0x2A1720, frame.sp, 2);
        v206 = 0x12;
    } else {
        call(f_002A1BB8, 0x2A1730, frame.sp, 2);
        v206 = v184;
    }
    return ret(v206);
}
DECOMP_PORT_INSIDE(002A1298, 0)

// MenuMainStaticInit2
static void decomp_002A1760(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2A1774, 0x4A7F78);
    i32(0x4A7F64) = 0x7B;
    i32(0x4A7F5C) = 0x7F000000;
    i32(0x4A7F60) = 0;
    i32(0x4A7F70) = 0;
    i32(0x4A7F68) = 0;
    i32(0x4A7F6C) = 0;
    return ret(0x4A7F60);
}
DECOMP_PORT(002A1760, 0)

// MainMenuStartFade
static void decomp_002A17B0(void) {
    i32(i32(0x3D7470) + 0x18) = 1;
    return ret(1);
}
DECOMP_PORT(002A17B0, 0)

// MainMenuKeepIndex
static void decomp_002A17C8(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00271878, 0x2A17D8);
    i32(0x4A7FC4) = v3;
    return ret(v3);
}
DECOMP_PORT(002A17C8, 0)

// MainMenuPickCareer
static void decomp_002A17F0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v9;
    int32_t v13;
    int32_t v18;
    int32_t v28;
    int32_t v30;
    int32_t v41;
    int32_t v53;
    int32_t v55;
    int32_t v66;
    int32_t v77;
    int32_t v88;
    v8 = 0;
    v9 = call(f_002B6F50, 0x2A1810);
    if (v9 <= 0) {
        v53 = 0;
    } else {
        v13 = v9 & 3;
        if (v9 > 0) {
            if (v13 == 0) goto L2A18C0;
            if (v13 >= 2) {
                if (v13 >= 3) {
                    v18 = call(f_002B6F20, 0x2A1844, 0);
                    v8 = 1;
                    if (call(f_0033C2E8, 0x2A184C, v18) != 0) {
                        call(f_0033C458, 0x2A185C);
                        v28 = 0x13;
                        goto L2A195C;
                    }
                }
                v30 = call(f_002B6F20, 0x2A186C, v8);
                if (call(f_0033C2E8, 0x2A1874, v30) != 0) {
                    call(f_0033C458, 0x2A1884);
                    v28 = v8 + 0x13;
                    goto L2A195C;
                }
                ++v8;
            }
        }
        v41 = call(f_002B6F20, 0x2A1894, v8);
        if (call(f_0033C2E8, 0x2A189C, v41) != 0) {
            call(f_0033C458, 0x2A18AC);
            v28 = v8 + 0x13;
            goto L2A195C;
        }
        ++v8;
        v53 = 0;
        if (v8 >= v9) return ret(v53);
L2A18C0:
        for (;;) {
            v55 = call(f_002B6F20, 0x2A18C8, v8);
            if (call(f_0033C2E8, 0x2A18D0, v55) != 0) {
                call(f_0033C458, 0x2A18E0);
                v28 = v8 + 0x13;
                break;
            }
            v66 = call(f_002B6F20, 0x2A18F0, v8 + 1);
            if (call(f_0033C2E8, 0x2A18F8, v66) != 0) {
                call(f_0033C458, 0x2A1908);
                v28 = v8 + 0x14;
                break;
            }
            v77 = call(f_002B6F20, 0x2A1918, v8 + 2);
            if (call(f_0033C2E8, 0x2A1920, v77) != 0) {
                call(f_0033C458, 0x2A1930);
                v28 = v8 + 0x15;
                break;
            }
            v88 = call(f_002B6F20, 0x2A1940, v8 + 3);
            if (call(f_0033C2E8, 0x2A1948, v88) != 0) {
                call(f_0033C458, 0x2A1958);
                v28 = v8 + 0x16;
                break;
            }
            v8 += 4;
            v53 = 0;
            if (v8 >= v9) return ret(v53);
        }
L2A195C:
        v53 = 1;
        i32(self) = v28;
    }
    return ret(v53);
}
DECOMP_PORT(002A17F0, 0)

// MainMenuEnterNickname
static void decomp_002A1990(void) {
    Frame frame(0x30);
    call(f_001193B0, 0x2A19B8, 0x4A7F80, 0);
    call(f_001194A8, 0x2A19C0);
    int32_t v19 = call(f_00119428, 0x2A19C8, 0);
    call(f_003A778C, 0x2A19D4, 0x4A7F80, v19);
    return ret(0);
}
DECOMP_PORT(002A1990, 0)

// FaderDraw
static void decomp_002A19F0(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x18);
    if (v11 != 0) {
        v11 = call(f_00294D40, 0x2A1A28);
        int32_t v15 = v11;
        if (v15 != 0) {
            Num r17 = f32(v15 + 0x30);
            if (!(0.999f <= r17)) {
                int32_t v29 = page::left(self);
                int32_t v31 = page::top(self);
                f32(frame.sp + 0x90) = 0.0f;
                f32(frame.sp + 0x94) = 0.0f;
                int32_t v37 = to_int(max(0.0f, min((1.0f - r17) * 255.0f, 255.0f))) << 0x18;
                call(f_002979A8, 0x2A1AA4, frame.sp + 0x90, frame.sp + 0x94, v29, v31);
                Num r49 = f32(frame.sp + 0x94) - to_float(page::height(self));
                Num r50 = f32(frame.sp + 0x90) + to_float(page::width(self));
                call(f_0034F928, 0x2A1AD0, -1, v15);
                call(f_00297298, 0x2A1AF0, frame.sp, v37, Num(f32(frame.sp + 0x90)), r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2A1B10, frame.sp + 0x20, v37, r50, r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2A1B30, frame.sp + 0x40, v37, Num(f32(frame.sp + 0x90)), Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2A1B50, frame.sp + 0x60, v37, r50, Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                int32_t v100 = i32(0x413FB0);
                u64(frame.sp + 0x80) = u64(0x413FA8);
                i32(frame.sp + 0x88) = v100;
                call(f_0034DB70, 0x2A1B8C, frame.sp, kKeep, frame.sp + 0x80, 6);
                v11 = call(f_0034F888, 0x2A1B94);
            }
        }
    }
    return ret(v11);
}
DECOMP_PORT(002A19F0, 0)

// FaderDestroy
static void decomp_002A1BB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x414148;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002A1BB8, 0)

// MenuMainUnusedZero1
static void decomp_002A1BD0(void) {
    return ret(0);
}
DECOMP_PORT(002A1BD0, 0)

// MenuMainUnusedZero2
static void decomp_002A1BD8(void) {
    return ret(0);
}
DECOMP_PORT(002A1BD8, 0)

// MenuMainUnusedZero3
static void decomp_002A1BE0(void) {
    return ret(0);
}
DECOMP_PORT(002A1BE0, 0)

// MenuMainUnusedNothing1
// MainMenuNothing
static void decomp_002A1BE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1BE8, 0)

// MenuMainUnusedNothing2
static void decomp_002A1BF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1BF0, 0)

// MenuMainUnusedNothing3
static void decomp_002A1BF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1BF8, 0)

// MenuMainUnusedNothing4
static void decomp_002A1C00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C00, 0)

// MenuMainUnusedNothing5
static void decomp_002A1C08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C08, 0)

// MenuMainUnusedNothing6
static void decomp_002A1C10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C10, 0)

// MenuMainUnusedNothing7
static void decomp_002A1C18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C18, 0)

// MenuMainUnusedNothing8
static void decomp_002A1C20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C20, 0)

// MenuMainUnusedNothing9
static void decomp_002A1C28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C28, 0)

// MenuMainUnusedNothing10
static void decomp_002A1C30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C30, 0)

// MenuMainUnusedNothing11
static void decomp_002A1C38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C38, 0)

// MenuMainUnusedNothing12
static void decomp_002A1C40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C40, 0)

// MenuMainUnusedRedraw1
static void decomp_002A1C48(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002A1C48, 0)

// MenuMainUnusedNothing13
static void decomp_002A1C50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C50, 0)

// MenuMainUnusedNothing14
static void decomp_002A1C58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C58, 0)

// MenuMainUnusedNothing15
static void decomp_002A1C60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C60, 0)

// PageDestroy2
static void decomp_002A1C68(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002A1C68, 0)

// MenuMainUnusedNothing16
static void decomp_002A1C90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A1C90, 0)

// OptionsRestoreIndex
static void decomp_002A1C98(void) {
    return tail(f_00271808, i32(0x3D74A0));
}
DECOMP_PORT(002A1C98, 0)

// MenuDoOptions
static void decomp_002A1CA8(void) {
    Frame frame(0x210);
    const int32_t self = arg(0);
    int32_t v128;
    uint64_t v81;
    int32_t v82;
    int32_t v90;
    int32_t v31;
    int32_t v35;
    int32_t v101;
    int32_t v165;
    int32_t v41;
    int32_t v105;
    int32_t v172;
    int32_t v47;
    int32_t v123;
    i32(0x4A7FF8) = self;
    i32(frame.sp + 0x150) = 0;
    i32(frame.sp + 0x158) = frame.sp + 0x34;
    i32(frame.sp + 0x160) = frame.sp + 0x48;
    i32(frame.sp + 0x164) = frame.sp + 0x5C;
    i32(frame.sp + 0x154) = frame.sp + 0x110;
    i32(frame.sp + 0x15C) = frame.sp + 0x130;
    for (;;) {
        i32(frame.sp + 0x2C) = 0;
        i32(frame.sp + 0x24) = 8;
        v31 = i32(frame.sp + 0x15C);
        i32(frame.sp + 0x30) = 0;
        i32(frame.sp + 0x28) = 0x2A1C98;
        v35 = i32(frame.sp + 0x158);
        i32(v35 + 4) = 8;
        i32(v35 + 0xC) = 1;
        i32(v35 + 0x10) = 0;
        i32(v35 + 8) = 0x2A22A8;
        v41 = i32(frame.sp + 0x160);
        i32(v41 + 4) = 6;
        i32(v41 + 0x10) = 0x1B;
        i32(v41 + 0xC) = -1;
        i32(v41 + 8) = 0x2A2300;
        v47 = i32(frame.sp + 0x164);
        i32(v47 + 4) = 0;
        i32(v47 + 0xC) = 0;
        i32(v47 + 0x10) = 0;
        i32(v47 + 8) = 0x2A22D0;
        i32(frame.sp + 0x7C) = 4;
        i32(frame.sp + 0x74) = 0;
        i32(frame.sp + 0x80) = 0;
        i32(frame.sp + 0x78) = 0x2A22D0;
        i32(frame.sp + 0x14) = 0x414148;
        i32(frame.sp + 0x18) = 1;
        i32(frame.sp + 0x20) = 0x414208;
        i32(frame.sp + 0x34) = 0x414208;
        i32(frame.sp + 0x48) = 0x414208;
        i32(frame.sp + 0x5C) = 0x414220 /* "audio" */;
        i32(frame.sp + 0x70) = 0x414228 /* "video" */;
        i32(frame.sp + 0x84) = 0x414230 /* "screenadjust" */;
        i32(frame.sp + 0x10) = 0;
        i32(frame.sp + 0x88) = 0;
        i32(frame.sp + 0x90) = 6;
        i32(frame.sp + 0x94) = 0;
        i32(frame.sp + 0x8C) = 0x2A22D0;
        i32(frame.sp + 0x9C) = 0;
        i32(frame.sp + 0xA0) = 0x2A22D0;
        i32(frame.sp + 0xA4) = 3;
        i32(frame.sp + 0xA8) = 0;
        i32(frame.sp + 0xB4) = 0x2A22D0;
        i32(frame.sp + 0xB8) = 8;
        i32(frame.sp + 0xB0) = 0;
        i32(frame.sp + 0xBC) = 0;
        i32(frame.sp + 0xC8) = 0x2A22D0;
        i32(frame.sp + 0xCC) = 9;
        i32(frame.sp + 0xC4) = 0;
        i32(frame.sp + 0xD0) = 0;
        i32(frame.sp + 0xD8) = 5;
        i32(frame.sp + 0xE0) = 0;
        i32(frame.sp + 0xE4) = 0;
        i32(frame.sp + 0xDC) = frame.sp;
        i32(frame.sp + 0x98) = 0x414240 /* "controller" */;
        i32(frame.sp + 0xAC) = 0x414250 /* "extras" */;
        i32(frame.sp + 0xC0) = 0x414258 /* "soundtracks" */;
        i32(frame.sp + 0xD4) = 0x414268 /* "fader" */;
        i32(frame.sp + 0xEC) = 8;
        i32(frame.sp + 0xE8) = 0x414208;
        i32(frame.sp + 0xF0) = 0x29FB78;
        i32(frame.sp + 0xF4) = 2;
        i32(frame.sp + 0xF8) = 0;
        v81 = u64(0x4A7FE0);
        v82 = i32(0x4A7FE8);
        u64(frame.sp + 0xFC) = u64(0x4A7FD8);
        u64(frame.sp + 0x104) = v81;
        i32(frame.sp + 0x10C) = v82;
        call(f_003A5FD0, 0x2A1F18, v31, 0, 0x14);
        i32(frame.sp + 0x134) = frame.sp + 0x20;
        i32(frame.sp + 0x130) = 0x414270 /* "options.lyt" */;
        v90 = i32(0x3D74A4);
        u64(frame.sp + 0x110) = u64(frame.sp + 0x130);
        u64(frame.sp + 0x118) = u64(frame.sp + 0x138);
        i32(frame.sp + 0x120) = i32(frame.sp + 0x140);
        if (v90 == 0) {
            if (i32(0x4A7FF8) == 0) {
                i32(frame.sp + 0x18) = 0;
            } else {
                i32(frame.sp + 0x18) = 1;
            }
        } else {
            call(f_002A0B10, 0x2A1F68);
            i32(frame.sp + 0x18) = 0;
        }
        v101 = i32(frame.sp + 0x154);
        i32(0x3D749C) = frame.sp;
        v105 = call(f_00270C10, 0x2A1FA4, v101, -999, -999, 1);
        i32(0x3D749C) = 0;
        i32(0x3D74A4) = ~v105 != 0;
        call(f_002A1BB8, 0x2A1FCC, frame.sp, 2);
        if (v105 == 6) {
            v123 = call(f_002A3B40, 0x2A2120);
            v128 = i32(frame.sp + 0x150);
        } else {
            if (v105 >= 7) {
                if (v105 == 0xA) {
                    v123 = call(f_002ABA08, 0x2A2130);
                    v128 = i32(frame.sp + 0x150);
                    goto L2A217C;
                }
                if (v105 < 0xB) {
                    if (v105 == 8) {
                        v123 = call(f_002CC858, 0x2A2150);
                        v128 = i32(frame.sp + 0x150);
                        goto L2A217C;
                    }
                    if (v105 >= 9) {
                        v123 = call(f_002CE118, 0x2A2160);
                        v128 = i32(frame.sp + 0x150);
                        goto L2A217C;
                    }
                    v123 = call(f_002C3088, 0x2A206C);
                    v128 = i32(frame.sp + 0x150);
                    goto L2A217C;
                }
                if (v105 == 0xC) {
                    v172 = call(f_00119488, 0x2A20C4);
                    v123 = call(f_002B6938, 0x2A20D0, v172, -1);
                    v128 = i32(frame.sp + 0x150);
                    goto L2A217C;
                }
                if (v105 < 0xC) {
                    v165 = call(f_00119488, 0x2A20A8);
                    v123 = call(f_002BE6C8, 0x2A20B4, v165, 0);
                    v128 = i32(frame.sp + 0x150);
                    goto L2A217C;
                }
                if (v105 == 0xD) {
                    v123 = call(f_002DBB40, 0x2A2140);
                    v128 = i32(frame.sp + 0x150);
                    goto L2A217C;
                }
                if (v105 == 0xB0D) {
                    v123 = call(f_002A2260, 0x2A2100);
                    v128 = i32(frame.sp + 0x150);
                    goto L2A217C;
                }
            } else {
                if (v105 == 1) {
                    v123 = call(f_002A4F78, 0x2A20E0);
                    v128 = i32(frame.sp + 0x150);
                    goto L2A217C;
                }
                v123 = v105 < -2;
                if (v105 >= 2) {
                    v123 = v105 < 3;
                    if (v105 == 3) {
                        v123 = call(f_002CD590, 0x2A2110);
                        v128 = i32(frame.sp + 0x150);
                        goto L2A217C;
                    }
                    v128 = i32(frame.sp + 0x150);
                    if (v123 != 0) goto L2A217C;
                    if (v105 == 4) {
                        v123 = call(f_002A3CF0, 0x2A20F0);
                        v128 = i32(frame.sp + 0x150);
                        goto L2A217C;
                    }
                    if (v105 == 5) goto L2A217C;
                } else if (v123 == 0) {
                    if (v105 < 0) {
                        i32(frame.sp + 0x150) = 1;
                        goto L2A2178;
                    }
                    v123 = call(f_002A4B30, 0x2A2008);
                    v128 = i32(frame.sp + 0x150);
                    goto L2A217C;
                }
            }
            v123 = call(f_00331DF0, 0x2A2178, 0x414290 /* "bad options return" */);
L2A2178:
            v128 = i32(frame.sp + 0x150);
        }
L2A217C:
        if (v128 != 0) return ret(v123);
    }
}
DECOMP_PORT(002A1CA8, kDiffNoResult)

// OptionsEveryFrame
static void decomp_002A21B8(void) {
    Frame frame(0x10);
    if (i32(0x3D7494) == 0) {
        call(f_00271420, 0x2A21E4, 3);
    } else {
        call(f_00271490, 0x2A21D4, 3);
    }
    if (i32(0x3D7498) == 0) return tail(frame, f_00271420, 5);
    return tail(frame, f_00271490, 5);
}
DECOMP_PORT(002A21B8, 0)

// MenuMainStaticInit3
static void decomp_002A2210(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2A2224, 0x4A7FF0);
    i32(0x4A7FDC) = 0x7B;
    i32(0x4A7FD0) = 0x7F000000;
    i32(0x4A7FD8) = 0;
    i32(0x4A7FE8) = 0;
    i32(0x4A7FE0) = 0;
    i32(0x4A7FE4) = 0;
    return ret(0x4A7FD8);
}
DECOMP_PORT(002A2210, 0)

// MenuDoAttractReplay
static void decomp_002A2260(void) {
    Frame frame(0x10);
    if (call(f_00112E30, 0x2A2270) != 0) {
        call(f_00331E48, 0x2A2290, 0x4142A8 /* "REPLAY IN ATTRACK!  BAD UI ARTIST" */);
    } else {
        call(f_0010BA60, 0x2A2280);
    }
    return ret(0);
}
DECOMP_PORT(002A2260, kDiffNoResult)

// MainMenuEmptyHook
static void decomp_002A22A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A22A0, kDiffNoResult)

// OptionsKeepIndex
static void decomp_002A22A8(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00271878, 0x2A22B8);
    i32(0x3D74A0) = v3;
    return ret(v3);
}
DECOMP_PORT(002A22A8, 0)

// OptionsFadeOut
static void decomp_002A22D0(void) {
    Frame frame(0x10);
    call(f_002A0B38, 0x2A22E0);
    i32(i32(0x3D749C) + 0x18) = 0;
    return ret(1);
}
DECOMP_PORT(002A22D0, 0)

// OptionsFadeIn
static void decomp_002A2300(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2A2310);
    if (i32(0x4A7FF8) == 0) {
        i32(i32(0x3D749C) + 0x18) = 0;
    } else {
        i32(i32(0x3D749C) + 0x18) = 1;
    }
    return ret(1);
}
DECOMP_PORT(002A2300, 0)

// OptionsFaderDraw
static void decomp_002A2348(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x18);
    if (v11 != 0) {
        v11 = call(f_00294D40, 0x2A2380);
        int32_t v15 = v11;
        if (v15 != 0) {
            Num r17 = f32(v15 + 0x30);
            if (!(0.999f <= r17)) {
                int32_t v29 = i32(self);
                int32_t v31 = i32(self + 4);
                f32(frame.sp + 0x90) = 0.0f;
                f32(frame.sp + 0x94) = 0.0f;
                int32_t v37 = to_int(max(0.0f, min((1.0f - r17) * 255.0f, 255.0f))) << 0x18;
                call(f_002979A8, 0x2A23FC, frame.sp + 0x90, frame.sp + 0x94, v29, v31);
                Num r49 = f32(frame.sp + 0x94) - to_float(i32(self + 0xC));
                Num r50 = f32(frame.sp + 0x90) + to_float(i32(self + 8));
                call(f_0034F928, 0x2A2428, -1, v15);
                call(f_00297298, 0x2A2448, frame.sp, v37, Num(f32(frame.sp + 0x90)), r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2A2468, frame.sp + 0x20, v37, r50, r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2A2488, frame.sp + 0x40, v37, Num(f32(frame.sp + 0x90)), Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2A24A8, frame.sp + 0x60, v37, r50, Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                int32_t v100 = i32(0x414218);
                u64(frame.sp + 0x80) = u64(0x414210);
                i32(frame.sp + 0x88) = v100;
                call(f_0034DB70, 0x2A24E4, frame.sp, kKeep, frame.sp + 0x80, 6);
                v11 = call(f_0034F888, 0x2A24EC);
            }
        }
    }
    return ret(v11);
}
DECOMP_PORT(002A2348, 0)

// FaderDestroy2
static void decomp_002A2510(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x414148;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002A2510, 0)

// MenuMainUnusedZero4
static void decomp_002A2528(void) {
    return ret(0);
}
DECOMP_PORT(002A2528, 0)

// MenuMainUnusedZero5
static void decomp_002A2530(void) {
    return ret(0);
}
DECOMP_PORT(002A2530, 0)

// MenuMainUnusedZero6
static void decomp_002A2538(void) {
    return ret(0);
}
DECOMP_PORT(002A2538, 0)

// MenuMainUnusedNothing17
static void decomp_002A2540(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2540, 0)

// MenuMainUnusedNothing18
static void decomp_002A2548(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2548, 0)

// MenuMainUnusedNothing19
static void decomp_002A2550(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2550, 0)

// MenuMainUnusedNothing20
static void decomp_002A2558(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2558, 0)

// MenuMainUnusedNothing21
static void decomp_002A2560(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2560, 0)

// MenuMainUnusedNothing22
static void decomp_002A2568(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2568, 0)

// MenuMainUnusedNothing23
static void decomp_002A2570(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2570, 0)

// MenuMainUnusedNothing24
static void decomp_002A2578(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2578, 0)

// MenuMainUnusedNothing25
static void decomp_002A2580(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2580, 0)

// MenuMainUnusedNothing26
static void decomp_002A2588(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2588, 0)

// MenuMainUnusedNothing27
static void decomp_002A2590(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2590, 0)

// MenuMainUnusedNothing28
static void decomp_002A2598(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A2598, 0)

// MenuMainUnusedRedraw2
static void decomp_002A25A0(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002A25A0, 0)

// MenuMainUnusedNothing29
static void decomp_002A25A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A25A8, 0)

// MenuMainUnusedNothing30
static void decomp_002A25B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A25B0, 0)

// MenuMainUnusedNothing31
static void decomp_002A25B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A25B8, 0)

// PageDestroy3
static void decomp_002A25C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002A25C0, 0)

// MenuMainUnusedNothing32
static void decomp_002A25E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002A25E8, 0)

// MainMenuPumpSounds
static void decomp_002A25F0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v62;
    Num r12 = call_f(f_002718F8, 0x2A2614);
    call(f_0017F5D0, 0x2A2628, r12);
    Num r22 = call_f(f_002718F8, 0x2A2630);
    call(f_00180A00, 0x2A2638, r22);
    int32_t v27 = i32(0x4A8028);
    if (!(0.33f < call_f_at(i32(i32(v27) + 0x10), 0x2A264C, v27))) {
        int32_t v37 = i32(0x4A8028);
        if (!(call_f_at(i32(i32(v37) + 0xC), 0x2A2680, v37, Num(0.0f)) < -0.33f)) {
            int32_t v52 = i32(0x4A8028);
            if (!(0.33f < call_f_at(i32(i32(v52) + 0xC), 0x2A26C0, v52, Num(0.0f)))) {
                v62 = 1;
            } else {
                v62 = 2;
            }
            i32(i32(0x4A802C)) = v62;
        } else {
            i32(i32(0x4A802C)) = 0;
        }
        v36 = 0;
    } else {
        v36 = 1;
        i32(self) = -2;
    }
    return ret(v36);
}
DECOMP_PORT(002A25F0, 0)

// SayNotAvailable
static void decomp_002A2708(void) {
    return tail(f_00271D08, 0x4143A8 /* "Alert" */, 0x4143B0 /* "Not available in this version" */);
}
DECOMP_PORT(002A2708, kDiffNoResult)

// GameMainLoop
static void decomp_002A2720(void) {
    Frame frame(0xD30);
    int32_t v15;
    int32_t v18;
    int32_t v32;
    int32_t v43;
    int32_t v67;
    call(f_0023CE80, 0x2A2738);
    if (call(f_0032EDA0, 0x2A2740) != 0) call(f_0032ED90, 0x2A2750);
    v15 = call(f_002BEC08, 0x2A2758);
    v18 = v15 == 0;
    if (v18 == 0) {
        for (;;) {
            if (call(f_0032EDA0, 0x2A2770) != 0) call(f_0032ED90, 0x2A2780);
            call(f_00335288, 0x2A2788, -1);
            f32(frame.sp + 0xCE0) = 1.0f;
            v32 = call(f_002A1298, 0x2A2798);
            if ((uint32_t)(v32 + 1) < (uint32_t)0x14) {
                v15 = 0x414460;
                v43 = i32(v32 * 4 + 0x414464);
                if (v32 == -1 || v32 == 0x12) break;
                if (v32 == 4) {
                    v15 = call(f_002A1CA8, 0x2A2828, 1);
                    goto L2A2930;
                }
                if (v32 == 6 || v32 == 8 || v32 == 0xA || v32 == 0xB) {
                    v15 = call(f_002A2708, 0x2A2900);
                    goto L2A2930;
                }
                if (v32 == 0xC) {
                    v67 = call(f_00331BF0, 0x2A284C);
                    call(f_003A7068, 0x2A285C, frame.sp, 0x414410 /* "%sstate\\" */, v67);
                    call(f_00330160, 0x2A2864, frame.sp);
                    i8(frame.sp + 0x200) = u8(0x414420);
                    call(f_003A5FD0, 0x2A2880, frame.sp + 0x201, 0, 0xFF);
                    v15 = call(f_002726E0, 0x2A28AC, 0x414428 /* "Load State" */, 0x414438 /* "Go for it" */, 0x414448 /* "*.ste" */, frame.sp + 0x200, 0x100, frame.sp);
                    if (v15 == 0) goto L2A2930;
                    call(f_00211618, 0x2A28C0, frame.sp + 0x300, frame.sp + 0x200);
                    call(f_00112A70, 0x2A28C8, frame.sp + 0x300);
                    call(f_00112260, 0x2A28D0, frame.sp + 0x300);
                    call(f_00114860, 0x2A28DC, frame.sp + 0x300);
                    call(f_00112D10, 0x2A28E4, frame.sp + 0x300);
                    v15 = call(f_0020EB40, 0x2A28F0, frame.sp + 0x300, 2);
                    goto L2A2930;
                }
                if (v32 == 0xD) {
                    v15 = call(f_002B75B0, 0x2A2838);
                    goto L2A2930;
                }
                if (v32 == 0xF) {
                    v15 = call(f_00112298, 0x2A27E4);
                    goto L2A2930;
                }
                if (v32 == 0x10) {
                    v15 = call(f_002C1590, 0x2A27D4);
                    goto L2A2930;
                }
                if (v32 == 0x11) {
                    call(f_003386B8, 0x2A27F4, v43);
                    call(f_00137940, 0x2A2808, 4, 0x4143E0 /* "effects_volume" */, frame.sp + 0xCE0);
                    call(f_0023C010, 0x2A2810, Num(f32(frame.sp + 0xCE0)));
                    v15 = 1;
                    i32(0x3D74B0) = 1;
                    goto L2A2930;
                }
            }
            if ((uint32_t)(v32 - 0x13) >= (uint32_t)0x3C) {
                v15 = call(f_00331DF0, 0x2A2930, 0x414450 /* "Bad race type" */, v32);
            } else {
                v15 = call(f_002B6EB0, 0x2A2920, v32 - 0x13);
            }
L2A2930:
            if (v18 != 0) break;
        }
    }
    return ret(v15);
}
DECOMP_PORT(002A2720, kDiffNoResult)

// MenuMainStaticInit4
static void decomp_002A2950(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2A2964, 0x4A8020);
    i32(0x4A800C) = 0x7B;
    i32(0x4A8000) = 0x7F000000;
    i32(0x4A8008) = 0;
    i32(0x4A8018) = 0;
    i32(0x4A8010) = 0;
    i32(0x4A8014) = 0;
    return ret(0x4A8008);
}
DECOMP_PORT(002A2950, 0)

// PrintMemoryUse
static void decomp_002A29A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0012EA98, 0x2A29C0);
    uint64_t v17 = call_wide(f_003A3CC8, 0x2A29DC, Num(to_float(v9) * 9.536743e-07f));
    return tail(frame, f_00331E48, 0x4144B8 /* "%s: %1.1f MB" */, self, v17);
}
DECOMP_PORT(002A29A0, 0)

// RulesFromSettings
static void decomp_002A2A00(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00137838, 0x2A2A24, 5, 0x4144C8 /* "damage_mode" */, self + 4);
    call(f_00137838, 0x2A2A38, 5, 0x4144D8 /* "breakdown_mode" */, self + 8);
    call(f_00137838, 0x2A2A4C, 5, 0x4144E8 /* "ghost_type" */, self + 0x24);
    call(f_00137838, 0x2A2A60, 5, 0x4144F8 /* "race_type" */, self + 0x1C);
    call(f_00137838, 0x2A2A74, 5, 0x414508 /* "rules" */, self + 0x10);
    call(f_00137750, 0x2A2A88, 5, 0x414510 /* "auto_drive" */, self + 0x34);
    call(f_00137838, 0x2A2A9C, 5, 0x414520 /* "custom_strength" */, self + 0x2C);
    call(f_00137940, 0x2A2AB0, 5, 0x414530 /* "wear_factor" */, self + 0x30);
    return tail(frame, f_00137838, 5, 0x414540 /* "opponent_strength" */, self + 0x28);
}
DECOMP_PORT(002A2A00, kDiffNoResult)

// RaceLoadFromMenus
static void decomp_002A2AD0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_002A29A0, 0x2A2AFC, 0x414558 /* "unloading ui" */);
    call(f_0023CF80, 0x2A2B04);
    call(f_0026A6F0, 0x2A2B0C);
    call(f_002A29A0, 0x2A2B18, 0x414568 /* "unloaded ui" */);
    call(f_00112270, 0x2A2B20, self);
    call(f_00112DD8, 0x2A2B30, self, c, b);
    return tail(frame, f_002A29A0, 0x414578 /* "loaded race" */);
}
DECOMP_PORT(002A2AD0, 0)

// RaceUnloadToMenus
static void decomp_002A2B50(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002A29A0, 0x2A2B6C, 0x414588 /* "unloading race" */);
    call(f_00112D10, 0x2A2B74, self);
    call(f_00112948, 0x2A2B7C, self);
    call(f_002A29A0, 0x2A2B88, 0x414598 /* "unloaded race" */);
    call(f_0026A6B8, 0x2A2B90);
    call(f_0023CE80, 0x2A2B98);
    return tail(frame, f_002A29A0, 0x4145A8 /* "loaded ui" */);
}
DECOMP_PORT(002A2B50, 0)

// RaceRunFromMenus
static void decomp_002A2BB0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_002A29A0, 0x2A2BDC, 0x414558 /* "unloading ui" */);
    call(f_0023CF80, 0x2A2BE4);
    call(f_0026A6F0, 0x2A2BEC);
    call(f_002A29A0, 0x2A2BF8, 0x414568 /* "unloaded ui" */);
    call(f_0013D460, 0x2A2C00);
    return tail(frame, f_0011F9E8, self, b, 1, c);
}
DECOMP_PORT(002A2BB0, kDiffNoResult)

// RaceEndToMenus
static void decomp_002A2C28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002A29A0, 0x2A2C4C, 0x414588 /* "unloading race" */);
    call(f_0011FEE8, 0x2A2C5C, self, b, 0);
    call(f_002A29A0, 0x2A2C68, 0x414598 /* "unloaded race" */);
    call(f_0026A6B8, 0x2A2C70);
    call(f_0023CE80, 0x2A2C78);
    return tail(frame, f_002A29A0, 0x4145A8 /* "loaded ui" */);
}
DECOMP_PORT(002A2C28, 0)

// MenuDoSingleRace
static void decomp_002A30B0(void) {
    Frame frame(0x4580);
    const SetupOwner setup(frame.sp);
    const int32_t c = arg(2);
    call(f_00210E50, 0x2A30D8, frame.sp, kKeep, c);
    i32(frame.sp + 0x4510) = 0;
    call(f_002B9948, 0x2A30E8, 0);
    i32(frame.sp + 0x4514) = 0;
    call(f_002A3478, 0x2A30F8, frame.sp + 0x3C30);
    int32_t v27 = call(f_002C7340, 0x2A3108, frame.sp + 0x4514, frame.sp + 0x4510, frame.sp + 0x3C30);
    int32_t v30 = i32(frame.sp + 0x4514);
    if (v27 != 0) {
        int32_t v34 = call(f_001252F0, 0x2A311C, v30, 0);
        int32_t v37 = i32(frame.sp + 0x4514);
        i32(frame.sp + 0x3C70) = i32(v34);
        int32_t v40 = call(f_00125558, 0x2A3130, v37);
        call(f_003A778C, 0x2A3144, frame.sp + 0xC, v40 + 8);
        int32_t v53 = call(f_001252F0, 0x2A3150, v37, 0);
        Num r57 = f32(v40 + 0x78);
        i32(frame.sp + 0x3C44) = i32(v53 + 8);
        i32(frame.sp + 0x3C3C) = call(f_00125298, 0x2A3164, r57);
        i32(frame.sp + 0x3C70) = i32(v53);
        f32(frame.sp + 0x3C68) = call_f(f_0015F550, 0x2A3178, frame.sp + 0xC);
        i32(frame.sp + 0x3C50) = call(f_0010A2F8, 0x2A3188, i32(frame.sp + 0x3C4C), 0);
        call(f_0012A700, 0x2A3198, frame.sp + 0x3C80, i32(frame.sp + 0x4514));
        call(f_002C18B8, 0x2A31A8, i32(frame.sp + 0x3C70));
        call(f_002A2BB0, 0x2A31BC, frame.sp, frame.sp + 0x3C80, i32(frame.sp + 0x4510));
        for (;;) {
            if (call(f_00120FB8, 0x2A31EC) == 0) {
                v27 = call(f_002A2C28, 0x2A3200, frame.sp, frame.sp + 0x3C80);
                break;
            }
            call(f_00120650, 0x2A31D0, frame.sp, frame.sp + 0x3C80);
            call(f_00114860, 0x2A31DC, frame.sp);
            call(f_00120F58, 0x2A31E4, frame.sp);
        }
    }
    return ret(v27);
}
DECOMP_PORT(002A30B0, kDiffNoResult)

// RulesDefault
static void decomp_002A3478(void) {
    const int32_t self = arg(0);
    i32(self + 0x1C) = 0x21;
    i32(self + 0x20) = 0xA;
    i32(self + 0x28) = 2;
    i32(self + 0x34) = 1;
    f32(self + 0x38) = 1.0f;
    i32(self) = 0;
    i32(self + 4) = 1;
    i32(self + 8) = 0;
    i32(self + 0xC) = 1;
    i32(self + 0x10) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x18) = 1;
    i32(self + 0x24) = 0;
    i32(self + 0x2C) = 0;
    f32(self + 0x30) = 1.0f;
    i32(self + 0x3C) = 0;
    i32(self + 0x40) = 0;
    return tail(f_002A2A00, self);
}
DECOMP_PORT(002A3478, kDiffNoResult)

// GameRunEve
static void decomp_002A34E0(void) {
    Frame frame(0x45D0);
    const SetupOwner setup(frame.sp);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t i;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    uint64_t v27;
    int32_t v28;
    int32_t v37;
    int32_t v40;
    int32_t v42;
    int32_t v45;
    int32_t v51;
    int32_t v60;
    int32_t v79;
    int32_t v91;
    Num r95;
    int32_t v128;
    int32_t v130;
    int32_t v133;
    int32_t v134;
    int32_t v184;
    i = 0;
    call(f_0013D2B8, 0x2A351C, self);
    if (self <= 0) {
        v22 = frame.sp + 0x20;
        v23 = frame.sp + 0x3C50;
        v24 = frame.sp + 0x3CA0;
    } else {
        v22 = frame.sp + 0x20;
        v23 = frame.sp + 0x3C50;
        v24 = frame.sp + 0x3CA0;
        for (;;) {
            v27 = u64(0x414650);
            v28 = i32(0x414658);
            u64(frame.sp) = u64(0x414648);
            u64(frame.sp + 8) = v27;
            i32(frame.sp + 0x10) = v28;
            call(f_0013D448, 0x2A3578, i32(frame.sp + i * 4), i);
            v37 = call(f_0012A608, 0x2A3580, i);
            v40 = i32(v37 + 4);
            v42 = call(f_00125558, 0x2A358C, b);
            v45 = i32(v42 + 0x80);
            v51 = call_at(i32(i32(v45) + 0x20), 0x2A35A4, v45, 0x414660 /* "player_driver" */, v40);
            call(f_0013D2C0, 0x2A35B0, v51, i);
            v60 = call(f_00119428, 0x2A35B8, i);
            call(f_00128CB0, 0x2A35C4, v60, i);
            ++i;
            if (i >= self) break;
        }
    }
    call(f_00210E50, 0x2A35F0, v22);
    call(f_002A3478, 0x2A35F8, v23);
    v79 = call(f_00125558, 0x2A3600, b);
    call(f_003A778C, 0x2A3610, frame.sp + 0x2C, v79 + 8);
    v91 = call(f_001252F0, 0x2A361C, b, 0);
    r95 = f32(v79 + 0x78);
    i32(frame.sp + 0x3C64) = i32(v91 + 8);
    i32(frame.sp + 0x3C5C) = call(f_00125298, 0x2A3630, r95);
    i32(frame.sp + 0x3C90) = i32(v91);
    f32(frame.sp + 0x3C88) = call_f(f_0015F550, 0x2A3644, frame.sp + 0x2C);
    i32(frame.sp + 0x3C70) = call(f_0010A2F8, 0x2A3654, i32(frame.sp + 0x3C6C), 0);
    call(f_002C18B8, 0x2A3660, i32(frame.sp + 0x3C90));
    call(f_0012A700, 0x2A366C, v24, b);
    call(f_002A2BB0, 0x2A367C, v22, v24, 1);
    for (;;) {
        v128 = v22;
        if (call(f_00120FB8, 0x2A36C8) == 0) {
            v130 = call(f_002A2C28, 0x2A36D8, v128, v24);
            v133 = 0;
            if (self > 0) {
                v134 = self & 3;
                if (self > 0) {
                    if (v134 == 0) goto L2A3730;
                    if (v134 >= 2) {
                        if (v134 >= 3) {
                            v133 = 1;
                            call(f_0013D2D0, 0x2A3708, 0);
                        }
                        call(f_0013D2D0, 0x2A3710, v133);
                        ++v133;
                    }
                }
                call(f_0013D2D0, 0x2A371C, v133);
                ++v133;
                v130 = v133 < self;
                if (v130 == 0) return ret(v130);
L2A3730:
                for (;;) {
                    call(f_0013D2D0, 0x2A3738, v133);
                    call(f_0013D2D0, 0x2A3740, v133 + 1);
                    call(f_0013D2D0, 0x2A3748, v133 + 2);
                    call(f_0013D2D0, 0x2A3750, v133 + 3);
                    v133 += 4;
                    v130 = v133 < self;
                    if (v130 == 0) break;
                }
            }
            return ret(v130);
        }
        call(f_00120650, 0x2A3690, v128, v24);
        v184 = v22;
        if (i32(frame.sp + 0x3CA0) < 2) {
            call(f_00114CE8, 0x2A36B8, v22);
        } else {
            call(f_00114860, 0x2A36A8, v184);
        }
        call(f_00120F58, 0x2A36C0, v22);
    }
}
DECOMP_PORT(002A34E0, 0)

// GameDoEve
static void decomp_002A3790(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_00125558, 0x2A37A4, self);
    call(f_00331E48, 0x2A37B8, 0x414680 /* "GameDoEve: "%s" at %s" */, v6 + 0x28, v6 + 8);
    return tail(frame, f_002A34E0, 1, self);
}
DECOMP_PORT(002A3790, 0)

// GameDoOwnEve
static void decomp_002A37D0(void) {
    Frame frame(0x10);
    call(f_001255A0, 0x2A37E0);
    call(f_00123970, 0x2A37E8);
    call(f_002A34E0, 0x2A37F4, 1, 0);
    call(f_001255A0, 0x2A37FC);
    return tail(frame, f_00123958);
}
DECOMP_PORT(002A37D0, kDiffNoResult)

// GameDoCareer
static void decomp_002A3808(void) {
    Frame frame(0x10);
    call(f_001255A0, 0x2A3818);
    call(f_00123978, 0x2A3820);
    call(f_002CB2C0, 0x2A3828);
    call(f_002C6068, 0x2A3830);
    if (call(f_0032EC68, 0x2A3838) == 0) call(f_002BEC08, 0x2A3848);
    call(f_002CBC50, 0x2A3850);
    if (call(f_0032EDA0, 0x2A3858) == 0) call(f_002C5B38, 0x2A3868);
    call(f_002CBCB0, 0x2A3870);
    call(f_001255A0, 0x2A3878);
    return tail(frame, f_00123958);
}
DECOMP_PORT(002A3808, 0)

// GameDoChampion
static void decomp_002A3888(void) {
    Frame frame(0x10);
    call(f_001255A0, 0x2A3898);
    call(f_00123978, 0x2A38A0);
    call(f_002CB2C0, 0x2A38A8);
    call(f_002CB410, 0x2A38B0);
    call(f_002CBCB0, 0x2A38B8);
    call(f_001255A0, 0x2A38C0);
    return tail(frame, f_00123958);
}
DECOMP_PORT(002A3888, kDiffNoResult)

// MenuMainStaticInit5
static void decomp_002A38D0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2A38E4, 0x4A8048);
    i32(0x4A8030) = 0;
    i32(0x4A8034) = 0x7B;
    i32(0x4A8040) = 0;
    i32(0x4A8038) = 0;
    i32(0x4A803C) = 0;
    return ret(0x4A8030);
}
DECOMP_PORT(002A38D0, 0)

// PlainObjectDestroy
static void decomp_002A3910(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    if ((b & 1) == 0) return;
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002A3910, kDiffNoResult)

// AdjustEveryFrame
static void decomp_002A3930(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_002DE250, 0x2A3940);
    if (v3 != 0) return ret(v3);
    return tail(frame, f_00271420, 0x1F);
}
DECOMP_PORT(002A3930, 0)

// VideoVolumeStep
static void decomp_002A3960(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v14;
    if (self != 0) {
        int32_t v4 = call(f_00271878, 0x2A3974);
        int32_t v9 = i32(0x4A8088);
        if (v4 == 2) {
            v14 = -1 < v9 - 5 ? v9 - 5 : 0;
        } else {
            v14 = 0x46 >= v9 + 5 ? v9 + 5 : 0x46;
        }
        int32_t v19 = i32(0x4A8088);
        i32(0x4A8088) = v14;
        int32_t v20 = v14 - v19;
        if (v20 != 0) call(f_002715E0, 0x2A39CC, 7, 0, v20);
    }
    int32_t v28 = i32(0x4A807C);
    if (v28 != i32(0x4A8084)) {
        i32(0x4A8084) = v28;
        call(f_0034D328, 0x2A39EC, v28);
    }
    int32_t v35 = i32(0x4A8078);
    if (v35 != i32(0x4A8080)) {
        i32(0x4A8080) = v35;
        call(f_0023BC28, 0x2A3A0C, v35);
    }
    return ret(0);
}
DECOMP_PORT(002A3960, 0)
