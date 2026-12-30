// What a menu needs in memory: archives, pictures and layouts.
// Files: uiaction.res, uicar.res, homebase.trk, ui3d.res, rd_press.sfx, rd_accept.sfx, repair.sfx, register.sfx, a_accept.sfx, a_press.sfx,
// a_back.sfx, a_error.sfx, accept.sfx, press.sfx, error.sfx, back.sfx.
// Names it looks up (settings, widgets, parts): Option%d, UIBegin, UIBeginLite, cvs, stp, img, art.
// Memory it takes, bytes: "generic_list" 20, "generic_menu_list" 20, "generic_table" 48, "generic_button_list" 28, "generic_tab_list" 72, "aimg" 8,
// "iimg" 16, "cimg" 16, "simg" 8, "StyleImage" 12, "MenuBtn" 636, "IButton" 628, "HotKey" 600, "BButton" 628 and 38 more.
// State: 0x3D739C, 0x3D73A0, 0x3D7384, 0x3D7388, 0x3D738C, 0x3D7390, 0x3D7394, 0x4A1844, 0x3D7408, 0x4A1918.
// Called by: ui_windows, ui_layout, menu_main, town, cheats, menu_champion, widgets_scroll.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"

extern "C" {
void f_0011F430(void), f_0011F538(void), f_0012E870(void), f_0012EA98(void), f_00132798(void), f_00132890(void), f_00238630(void);
void f_0023CE80(void), f_0023CF80(void), f_00269508(void), f_0026A198(void), f_0026ABE8(void), f_0026ADD8(void), f_0026AEE0(void);
void f_00273790(void), f_00273890(void), f_00273988(void), f_00273E88(void), f_002740B0(void), f_00274268(void), f_00274668(void);
void f_00274C80(void), f_00274CF8(void), f_00274E80(void), f_00274F20(void), f_00275420(void), f_002754E8(void), f_002756D0(void);
void f_00278A28(void), f_00278A98(void), f_00278B70(void), f_00278C30(void), f_00278CA8(void), f_00278D60(void), f_00278EA0(void);
void f_00278ED8(void), f_00278F08(void), f_00278F38(void), f_00278F68(void), f_002795D8(void), f_0027A288(void), f_0027A3A8(void);
void f_0027B9F0(void), f_0027F8D8(void), f_0027F8E8(void), f_0027F950(void), f_0027FAC8(void), f_0027FAD0(void), f_00280210(void);
void f_00282650(void), f_00282CD0(void), f_00284098(void), f_00284F98(void), f_00285DC0(void), f_00286B58(void), f_00287390(void);
void f_0028C000(void), f_0028CF50(void), f_0028D140(void), f_0028D2E8(void), f_0028DA20(void), f_0028E018(void), f_0028E1C0(void);
void f_0028E360(void), f_0028E920(void), f_0028EC18(void), f_0028EF50(void), f_0028F0D0(void), f_0028F2D0(void), f_0028F5E8(void);
void f_0028F848(void), f_0028FC28(void), f_0028FD38(void), f_0028FE98(void), f_0028FFE8(void), f_00290100(void), f_00290260(void);
void f_00290408(void), f_002909E0(void), f_00290B78(void), f_00290CD0(void), f_00290D88(void), f_00290E58(void), f_00292538(void);
void f_00294088(void), f_002942A8(void), f_00294398(void), f_002A0AD0(void), f_002A0AE0(void), f_002A11A8(void), f_002A11E8(void);
void f_00331DF0(void), f_00331E48(void), f_00335298(void), f_00335CF8(void), f_00335D10(void), f_00337718(void), f_00349078(void);
void f_00349288(void), f_003552B0(void), f_003A5E1C(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void), f_003A7E30(void);
void f_003A7E80(void);
}

using namespace decomp_lang;

// UiResourcesOpen
static void decomp_00269508(void) {
    Frame frame(0x840);
    const int32_t self = arg(0);
    int32_t v14;
    uint64_t v565;
    uint64_t v566;
    uint64_t v567;
    uint64_t v569;
    uint64_t v574;
    uint64_t v575;
    uint64_t v576;
    uint64_t v578;
    int32_t v591;
    int32_t v94;
    int32_t v609;
    int32_t v109;
    int32_t v633;
    int32_t v128;
    int32_t v143;
    int32_t v151;
    int32_t v170;
    int32_t v174;
    int32_t v244;
    int32_t v245;
    int32_t v478;
    int32_t v480;
    int32_t v486;
    i32(frame.sp) = self;
    i32(0x4A1918) = i32(frame.sp);
    i32(frame.sp + 4) = i32(frame.sp) == 0;
    v14 = 0;
    if (i32(frame.sp + 4) == 0 && i32(0x3D73A0) == 0) v14 = 1;
    i32(frame.sp + 8) = v14;
    i32(0x4A1844) = call(f_0012EA98, 0x269574);
    i32(0x3D7380) = call(f_00335D10, 0x26958C);
    if (i32(frame.sp + 4) == 0) {
        if (i32(frame.sp + 8) != 0) call(f_0011F430, 0x2695B4);
        if (i32(frame.sp) != 1) {
            call(f_00132890, 0x2695FC, 0x40F850 /* "uiaction.res" */);
            call(f_00132890, 0x26960C, 0x40F860 /* "uicar.res" */);
        } else {
            call(f_00132890, 0x2695D4, 0x40F830 /* "homebase.trk" */);
            call(f_00132890, 0x2695E4, 0x40F840 /* "ui3d.res" */);
        }
        if (i32(frame.sp + 8) != 0) call(f_0011F430, 0x269638);
    }
    i32(0x3D7398) = -2;
    if (i32(frame.sp + 4) == 0) call(f_003552B0, 0x26965C, 9);
    if (i32(frame.sp + 4) == 0) call(f_002A11E8, 0x269670);
    i32(frame.sp + 0xC) = 0;
    for (;;) {
        if (i32(frame.sp + 0xC) < 3) {
            i32(frame.sp + 0x10) = 0;
            for (;;) {
                if (i32(frame.sp + 0x10) >= 4) {
                    i32(frame.sp + 0xC) = i32(frame.sp + 0xC) + 1;
                    break;
                }
                v565 = u64(0x40F8E8);
                v566 = u64(0x40F8F0);
                v567 = u64(0x40F8F8);
                u64(frame.sp + 0x20) = u64(0x40F8E0);
                u64(frame.sp + 0x28) = v565;
                u64(frame.sp + 0x30) = v566;
                u64(frame.sp + 0x38) = v567;
                v569 = u64(0x40F908);
                u64(frame.sp + 0x40) = u64(0x40F900);
                u64(frame.sp + 0x48) = v569;
                v574 = u64(0x40F9B0);
                v575 = u64(0x40F9B8);
                v576 = u64(0x40F9C0);
                u64(frame.sp + 0x50) = u64(0x40F9A8);
                u64(frame.sp + 0x58) = v574;
                u64(frame.sp + 0x60) = v575;
                u64(frame.sp + 0x68) = v576;
                v578 = u64(0x40F9D0);
                u64(frame.sp + 0x70) = u64(0x40F9C8);
                u64(frame.sp + 0x78) = v578;
                if (i32(frame.sp) != 2) {
                    v591 = i32(frame.sp + (i32(frame.sp + 0x10) * 4 + i32(frame.sp + 0xC) * 0x10) + 0x20);
                } else {
                    v591 = i32(frame.sp + (i32(frame.sp + 0x10) * 4 + i32(frame.sp + 0xC) * 0x10) + 0x50);
                }
                i32(frame.sp + 0x80) = v591;
                if (i32(frame.sp + 4) == 0) {
                    v633 = call(f_00349078, 0x2698BC, i32(frame.sp + 0x80));
                    i32(i32(frame.sp + 0x10) * 4 + i32(frame.sp + 0xC) * 0x10 + 0x4A1850) = v633;
                } else if (i32(frame.sp + 0xC) == 2 && (i32(frame.sp + 0x10) == 0 || i32(frame.sp + 0x10) == 1)) {
                    v609 = call(f_00349078, 0x269848, i32(frame.sp + 0x80));
                    i32(i32(frame.sp + 0x10) * 4 + i32(frame.sp + 0xC) * 0x10 + 0x4A1850) = v609;
                } else {
                    i32(i32(frame.sp + 0x10) * 4 + i32(frame.sp + 0xC) * 0x10 + 0x4A1850) = 0;
                }
                i32(frame.sp + 0x10) = i32(frame.sp + 0x10) + 1;
            }
        } else {
            call(f_00294398, 0x269918);
            i32(0x4A183C) = 0;
            i32(frame.sp + 0x80) = 0x1A;
            call(f_002756D0, 0x269940, i32(frame.sp), frame.sp + 0x90, 0x1A);
            i32(frame.sp + 0xC) = 0;
            for (;;) {
                if (i32(frame.sp + 0xC) < 0x1A) {
                    call(f_00292538, 0x269984, i32(frame.sp + 0xC), frame.sp + i32(frame.sp + 0xC) * 0x48 + 0x90);
                    i32(frame.sp + 0xC) = i32(frame.sp + 0xC) + 1;
                } else {
                    call(f_0027FAD0, 0x2699A0);
                    i32(frame.sp + 0x10) = 0x20;
                    if (i32(frame.sp + 4) != 0) {
                        i32(0x3D7384) = 0;
                        i32(0x3D7388) = 0;
                    } else {
                        v94 = call(f_0012E870, 0x2699C8, 0x14, 0x40F9D8 /* "generic_list" */);
                        i32(0x3D7384) = call(f_00273790, 0x2699E0, v94, 0x20, 0x40);
                        i32(frame.sp + 0x7E0) = 8;
                        v109 = call(f_0012E870, 0x269A04, 0x14, 0x40F9E8 /* "generic_menu_list" */);
                        i32(0x3D7388) = call(f_00273790, 0x269A1C, v109, 8, 0x40);
                        i32(frame.sp + 0xC) = 0;
                        for (;;) {
                            if (i32(frame.sp + 0xC) < 0x20) {
                                call(f_003A7068, 0x269A64, frame.sp + 0x20, 0x40FA00 /* "Generic %d" */, i32(frame.sp + 0xC) + 1);
                                v244 = i32(frame.sp + 0xC);
                                v245 = v244;
                                if (v245 < 0) v245 += 3;
                                i32(frame.sp + 0x7E4) = v244 - (v245 >> 2) * 4 - 1;
                                if (i32(frame.sp + 0x7E4) < 0) i32(frame.sp + 0x7E4) = 0;
                                call(f_00273988, 0x269ABC, i32(0x3D7384), frame.sp + 0x20, i32(frame.sp + 0x7E4));
                                i32(frame.sp + 0xC) = i32(frame.sp + 0xC) + 1;
                            } else {
                                i32(frame.sp + 0xC) = 0;
                                for (;;) {
                                    if (i32(frame.sp + 0xC) < 8) {
                                        call(f_003A7068, 0x269B0C, frame.sp + 0x20, 0x40FA10 /* "Option%d" */, i32(frame.sp + 0xC));
                                        call(f_00273988, 0x269B30, i32(0x3D7388), frame.sp + 0x20, i32(frame.sp + 0xC) * 4);
                                        i32(frame.sp + 0xC) = i32(frame.sp + 0xC) + 1;
                                    } else {
                                        i32(frame.sp + 0x7E4) = 0x20;
                                        v128 = call(f_0012E870, 0x269B60, 0x30, 0x40FA20 /* "generic_table" */);
                                        i32(0x3D738C) = call(f_00273E88, 0x269B80, v128, 0x14, 1, frame.sp + 0x7E4);
                                        i32(frame.sp + 0xC) = 0;
                                        for (;;) {
                                            v143 = call(f_002795D8, 0x269BA0, i32(0x3D738C));
                                            if (i32(frame.sp + 0xC) >= v143) {
                                                v151 = call(f_0012E870, 0x269C38, 0x1C, 0x40FA80 /* "generic_button_list" */);
                                                i32(0x3D7390) = call(f_00274E80, 0x269C60, v151, 0x3D73A8, 0x3D73C8, 8, 0);
                                                v170 = i32(0x40FAB8);
                                                u64(frame.sp + 0x20) = u64(0x40FAB0);
                                                i32(frame.sp + 0x28) = v170;
                                                v174 = call(f_0012E870, 0x269CA0, 0x48, 0x40FAC0 /* "generic_tab_list" */);
                                                i32(0x3D7394) = call(f_00275420, 0x269CC0, v174, frame.sp + 0x20, 3, 0);
                                                goto L269CE0;
                                            }
                                            call(f_003A7068, 0x269BDC, frame.sp + 0x20, 0x40FA30 /* "Entry %d" */, i32(frame.sp + 0xC) + 1);
                                            call(f_00274268, 0x269C10, i32(0x3D738C), i32(frame.sp + 0xC), 0, frame.sp + 0x20, modulo(i32(frame.sp + 0xC), 3));
                                            i32(frame.sp + 0xC) = i32(frame.sp + 0xC) + 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
L269CE0:
                    call(f_003A5FD0, 0x269CF8, 0x4A1880, 0, 0x90);
                    f32(frame.sp + 0x7E8) = 0.95f;
                    if (i32(frame.sp) != 1) {
                        if (i32(frame.sp) != 2) {
                            call(f_00278A28, 0x269F18, 0x4A1880, 0x40FB58 /* "rd_press.sfx" */, Num(0.95f));
                            call(f_00278A28, 0x269F3C, 0x4A18B0, 0x40FB68 /* "rd_accept.sfx" */, Num(0.95f));
                            call(f_00278A28, 0x269F60, 0x4A18C8, 0x40FB68 /* "rd_accept.sfx" */, Num(0.95f));
                            call(f_00278A28, 0x269F84, 0x4A1898, 0x40FB68 /* "rd_accept.sfx" */, Num(0.95f));
                            call(f_00278A28, 0x269FA8, 0x4A18E0, 0x40FB78 /* "repair.sfx" */, Num(0.95f));
                            call(f_00278A28, 0x269FCC, 0x4A18F8, 0x40FB88 /* "register.sfx" */, Num(0.95f));
                        } else {
                            i32(frame.sp + 0x7E4) = 0x40FB18 /* "a_accept.sfx" */;
                            call(f_00278A28, 0x269E40, 0x4A1880, 0x40FB28 /* "a_press.sfx" */, Num(0.95f));
                            call(f_00278A28, 0x269E64, 0x4A18B0, 0x40FB18 /* "a_accept.sfx" */, Num(0.95f));
                            call(f_00278A28, 0x269E88, 0x4A18C8, 0x40FB38 /* "a_back.sfx" */, Num(0.95f));
                            call(f_00278A28, 0x269EAC, 0x4A1898, 0x40FB48 /* "a_error.sfx" */, Num(0.95f));
                            call(f_00278A28, 0x269ECC, 0x4A18E0, i32(frame.sp + 0x7E4), Num(0.95f));
                            call(f_00278A28, 0x269EEC, 0x4A18F8, i32(frame.sp + 0x7E4), Num(0.95f));
                        }
                    } else {
                        i32(frame.sp + 0x7E4) = 0x40FAD8 /* "accept.sfx" */;
                        call(f_00278A28, 0x269D4C, 0x4A1880, 0x40FAE8 /* "press.sfx" */, Num(0.95f));
                        call(f_00278A28, 0x269D70, 0x4A18B0, 0x40FAD8 /* "accept.sfx" */, Num(0.95f));
                        call(f_00278A28, 0x269D94, 0x4A1898, 0x40FAF8 /* "error.sfx" */, Num(0.95f));
                        call(f_00278A28, 0x269DB8, 0x4A18C8, 0x40FB08 /* "back.sfx" */, Num(0.95f));
                        call(f_00278A28, 0x269DD8, 0x4A18E0, i32(frame.sp + 0x7E4), Num(0.95f));
                        call(f_00278A28, 0x269DF8, 0x4A18F8, i32(frame.sp + 0x7E4), Num(0.95f));
                    }
                    i32(frame.sp + 0xC) = 0;
                    for (;;) {
                        if (i32(frame.sp + 0xC) >= 6) {
                            i32(0x4A1914) = -1;
                            ui_state::layout_value() = -1;
                            if (i32(frame.sp + 8) != 0) call(f_0011F538, 0x26A0E4, 0x40FB98 /* "-UIBegin" */);
                            if (i32(0x3D73A0) == 0 && i32(frame.sp + 4) == 0) i32(0x4A1848) = 1;
                            if (i32(frame.sp + 4) == 0) {
                                v478 = 0x40FBD0 /* "UIBegin" */;
                            } else {
                                v478 = 0x40FBC0 /* "UIBeginLite" */;
                            }
                            v480 = call(f_0012EA98, 0x26A138);
                            v486 = v480 - i32(0x4A1844);
                            if (v486 < 0) v486 += 0x3FF;
                            return ret(call(f_00331E48, 0x26A170, 0x40FBA8 /* "%s: overhead = %dK" */, v478, v486 >> 0xA));
                        }
                        if (i32(i32(frame.sp + 0xC) * 0x18 + 0x4A1880) != 0) {
                            i32(frame.sp + 0x7E4) = 0;
                            for (;;) {
                                if (i32(frame.sp + 0x7E4) >= 4) break;
                                i32(frame.sp + 0x7E0) = call(f_00238630, 0x26A050, i32(i32(frame.sp + 0xC) * 0x18 + 0x4A1880), 0);
                                i32(i32(frame.sp + 0x7E4) * 4 + i32(frame.sp + 0xC) * 0x18 + 0x4A1888) = i32(frame.sp + 0x7E0);
                                i32(frame.sp + 0x7E4) = i32(frame.sp + 0x7E4) + 1;
                            }
                        }
                        i32(frame.sp + 0xC) = i32(frame.sp + 0xC) + 1;
                    }
                }
            }
        }
    }
}
DECOMP_PORT(00269508, 0)

// UiResourcesClose
static void decomp_0026A198(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = i32(frame.sp) == 0;
    i32(frame.sp + 8) = 0;
    for (;;) {
        if (i32(frame.sp + 8) < 6) {
            i32(frame.sp + 0xC) = 0;
            for (;;) {
                if (i32(frame.sp + 0xC) >= 4) {
                    i32(frame.sp + 8) = i32(frame.sp + 8) + 1;
                    break;
                }
                if (i32(i32(frame.sp + 0xC) * 4 + i32(frame.sp + 8) * 0x18 + 0x4A1888) != 0 && i32(i32(frame.sp + 0xC) * 4 + i32(frame.sp + 8) * 0x18 + 0x4A1888) != 0) call_at(i32(i32(i32(i32(frame.sp + 0xC) * 4 + i32(frame.sp + 8) * 0x18 + 0x4A1888) + 0x80) + 8), 0x26A2D8, i32(i32(frame.sp + 0xC) * 4 + i32(frame.sp + 8) * 0x18 + 0x4A1888), 3);
                i32(frame.sp + 0xC) = i32(frame.sp + 0xC) + 1;
            }
        } else {
            call(f_003A5FD0, 0x26A320, 0x4A1880, 0, 0x90);
            if (i32(0x3D7384) != 0) {
                if (i32(0x3D7384) != 0) call(f_00273890, 0x26A354, i32(0x3D7384), 3);
                i32(0x3D7384) = 0;
            }
            if (i32(0x3D7388) != 0) {
                if (i32(0x3D7388) != 0) call(f_00273890, 0x26A398, i32(0x3D7388), 3);
                i32(0x3D7388) = 0;
            }
            if (i32(0x3D738C) != 0) {
                if (i32(0x3D738C) != 0) call(f_002740B0, 0x26A3DC, i32(0x3D738C), 3);
                i32(0x3D738C) = 0;
            }
            if (i32(0x3D7390) != 0) {
                if (i32(0x3D7390) != 0) call(f_00274F20, 0x26A420, i32(0x3D7390), 3);
                i32(0x3D7390) = 0;
            }
            if (i32(0x3D7394) != 0) {
                if (i32(0x3D7394) != 0) call(f_002754E8, 0x26A464, i32(0x3D7394), 3);
                i32(0x3D7394) = 0;
            }
            call(f_0027FAC8, 0x26A47C);
            i32(frame.sp + 0xC) = 0x1A;
            i32(frame.sp + 8) = 0;
            for (;;) {
                if (i32(frame.sp + 8) >= 0x1A) {
                    call(f_002942A8, 0x26A4C8);
                    if (i32(frame.sp + 4) != 0) {
                        call(f_00349288, 0x26A628, i32(0x4A1870));
                        i32(0x4A1870) = 0;
                        call(f_00349288, 0x26A640, i32(0x4A1874));
                        i32(0x4A1874) = 0;
                    } else {
                        i32(0x3D7398) = -2;
                        i32(frame.sp + 8) = 0;
                        for (;;) {
                            if (i32(frame.sp + 8) >= 3) {
                                call(f_002A11A8, 0x26A5B0);
                                if (i32(frame.sp) == 1) {
                                    call(f_00132798, 0x26A5F8, 0x40F840 /* "ui3d.res" */);
                                    break;
                                }
                                call(f_00132798, 0x26A5D0, 0x40F860 /* "uicar.res" */);
                                call(f_00132798, 0x26A5E0, 0x40F850 /* "uiaction.res" */);
                                break;
                            }
                            i32(frame.sp + 0x10) = 0;
                            for (;;) {
                                if (i32(frame.sp + 0x10) >= 4) {
                                    i32(frame.sp + 8) = i32(frame.sp + 8) + 1;
                                    break;
                                }
                                call(f_00349288, 0x26A554, i32(i32(frame.sp + 0x10) * 4 + i32(frame.sp + 8) * 0x10 + 0x4A1850));
                                i32(i32(frame.sp + 0x10) * 4 + i32(frame.sp + 8) * 0x10 + 0x4A1850) = 0;
                                i32(frame.sp + 0x10) = i32(frame.sp + 0x10) + 1;
                            }
                        }
                    }
                    call(f_00335CF8, 0x26A660);
                    i32(frame.sp + 0x10) = call(f_0012EA98, 0x26A668);
                    int32_t v160 = i32(frame.sp + 0x10);
                    if (v160 != i32(0x4A1844)) v160 = call(f_00331E48, 0x26A69C, 0x40FBD8 /* "UI overlap: %d K vs %d K" */, i32(frame.sp + 0x10), i32(0x4A1844));
                    return ret(v160);
                }
                call(f_00294088, 0x26A4AC, i32(frame.sp + 8));
                i32(frame.sp + 8) = i32(frame.sp + 8) + 1;
            }
        }
    }
}
DECOMP_PORT(0026A198, kDiffNoResult)

// UiOpenAgain
static void decomp_0026A6B8(void) {
    Frame frame(0x20);
    return ret(call(f_00269508, 0x26A6D8, ui_state::art_set()));
}
DECOMP_PORT(0026A6B8, 0)

// UiCloseForNow
static void decomp_0026A6F0(void) {
    Frame frame(0x20);
    return ret(call(f_0026A198, 0x26A710, ui_state::art_set()));
}
DECOMP_PORT(0026A6F0, kDiffNoResult)

// UiBeginLite
static void decomp_0026A728(void) {
    Frame frame(0x20);
    return ret(call(f_00269508, 0x26A744, 0));
}
DECOMP_PORT(0026A728, kDiffNoResult)

// UiEndLite
static void decomp_0026A760(void) {
    Frame frame(0x20);
    return ret(call(f_0026A198, 0x26A77C, 0));
}
DECOMP_PORT(0026A760, kDiffNoResult)

// UiIsFull
static void decomp_0026A798(void) {
    return ret(i32(0x4A1918) == 0);
}
DECOMP_PORT(0026A798, 0)

// UiSwitchToHomeBase
static void decomp_0026A7D8(void) {
    Frame frame(0x20);
    i32(0x3D73A0) = 1;
    call(f_0023CF80, 0x26A7FC);
    call(f_0026A198, 0x26A80C, ui_state::art_set());
    ui_state::art_set() = 2;
    call(f_002A0AD0, 0x26A820);
    call(f_00269508, 0x26A830, ui_state::art_set());
    int32_t v25 = call(f_0023CE80, 0x26A838);
    i32(0x3D73A0) = 0;
    return ret(v25);
}
DECOMP_PORT(0026A7D8, 0)

// UiSwitchToMenus
static void decomp_0026A858(void) {
    Frame frame(0x20);
    i32(0x3D73A0) = 1;
    call(f_0023CF80, 0x26A87C);
    call(f_0026A198, 0x26A88C, ui_state::art_set());
    ui_state::art_set() = 1;
    call(f_002A0AE0, 0x26A8A0);
    call(f_00269508, 0x26A8B0, ui_state::art_set());
    int32_t v25 = call(f_0023CE80, 0x26A8B8);
    i32(0x3D73A0) = 0;
    return ret(v25);
}
DECOMP_PORT(0026A858, 0)

// UiReopenAround
static void decomp_0026A8D8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    i32(0x3D73A0) = 1;
    call(f_0023CF80, 0x26A904);
    call(f_0026A198, 0x26A914, ui_state::art_set());
    call_at(i32(frame.sp), 0x26A920);
    call(f_00269508, 0x26A930, ui_state::art_set());
    int32_t v27 = call(f_0023CE80, 0x26A938);
    i32(0x3D73A0) = 0;
    return ret(v27);
}
DECOMP_PORT(0026A8D8, 0)

// UiSetFrameFunction
static void decomp_0026A960(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    return ret(call(f_0027F8E8, 0x26A980, i32(frame.sp)));
}
DECOMP_PORT(0026A960, 0)

// UiSetBackdropFunction
static void decomp_0026A998(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    return ret(call(f_0027F8D8, 0x26A9B8, i32(frame.sp)));
}
DECOMP_PORT(0026A998, 0)

// UiMeasureStep
static void decomp_0026A9D0(void) {
    Frame frame(0x30);
    f32(frame.sp) = 0.25f;
    i32(frame.sp + 4) = call(f_00337718, 0x26A9F8);
    f32(0x4A183C) = call_f(f_0027A3A8, 0x26AA40, Num(0.25f), Num(to_float(i32(frame.sp + 4) - i32(0x4A1840)) * 0.001f));
    int32_t v27 = i32(frame.sp + 4);
    i32(0x4A1840) = v27;
    return ret(v27);
}
DECOMP_PORT(0026A9D0, 0)

// UiAskRunFunction
static void decomp_0026AA70(void) {
    Frame frame(0x30);
    i32(frame.sp) = -2;
    int32_t v7 = i32(0x4A1838);
    if (v7 != 0) {
        v7 = call_at(i32(0x4A1838), 0x26AAAC, frame.sp);
        if (v7 != 0) v7 = call(f_0027F950, 0x26AAC0, i32(frame.sp));
    }
    return ret(v7);
}
DECOMP_PORT(0026AA70, 0)

// NameIsCanvas
static void decomp_0026AAD8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v22;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = call(f_003A7E30, 0x26AAFC, i32(frame.sp), 0x2E);
    if (i32(frame.sp + 4) == 0) {
        v22 = 0;
    } else {
        v22 = call(f_003A72D8, 0x26AB28, i32(frame.sp + 4) + 1, 0x40FBF8 /* "cvs" */) == 0;
    }
    return ret(v22);
}
DECOMP_PORT(0026AAD8, 0)

// NameIsStamp
static void decomp_0026AB60(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v22;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = call(f_003A7E30, 0x26AB84, i32(frame.sp), 0x2E);
    if (i32(frame.sp + 4) == 0) {
        v22 = 0;
    } else {
        v22 = call(f_003A72D8, 0x26ABB0, i32(frame.sp + 4) + 1, 0x40FC00 /* "stp" */) == 0;
    }
    return ret(v22);
}
DECOMP_PORT(0026AB60, 0)

// UiImageFromFile
static void decomp_0026ABE8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v35;
    i32(frame.sp) = self;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = c;
    i32(frame.sp + 0xC) = d;
    i32(frame.sp + 0x10) = call(f_003A7E30, 0x26AC18, i32(frame.sp), 0x2E);
    i32(frame.sp + 0x10) = i32(frame.sp + 0x10) + 1;
    if (call(f_003A72D8, 0x26AC3C, i32(frame.sp + 0x10), 0x40FC00 /* "stp" */) != 0) {
        if (call(f_003A72D8, 0x26AC98, i32(frame.sp + 0x10), 0x40FBF8 /* "cvs" */) != 0) {
            if (call(f_003A72D8, 0x26ACF8, i32(frame.sp + 0x10), 0x40FC18 /* "img" */) != 0) {
                if (call(f_003A72D8, 0x26AD5C, i32(frame.sp + 0x10), 0x40FC28 /* "art" */) != 0) {
                    call(f_00331DF0, 0x26ADB0, 0x40FC38 /* "make_image: unknown extension %s" */, i32(frame.sp + 0x10));
                    v35 = 0;
                } else {
                    int32_t v86 = call(f_0012E870, 0x26AD78, 8, 0x40FC30 /* "aimg" */);
                    v35 = call(f_0028D140, 0x26AD8C, v86, i32(frame.sp));
                }
            } else {
                int32_t v65 = call(f_0012E870, 0x26AD14, 0x10, 0x40FC20 /* "iimg" */);
                v35 = call(f_0028CF50, 0x26AD30, v65, i32(frame.sp), i32(frame.sp + 8), i32(frame.sp + 0xC));
            }
        } else {
            int32_t v45 = call(f_0012E870, 0x26ACB4, 0x10, 0x40FC10 /* "cimg" */);
            v35 = call(f_00278B70, 0x26ACCC, v45, i32(frame.sp), i32(frame.sp + 4));
        }
    } else {
        int32_t v25 = call(f_0012E870, 0x26AC58, 8, 0x40FC08 /* "simg" */);
        v35 = call(f_00278C30, 0x26AC6C, v25, i32(frame.sp));
    }
    return ret(v35);
}
DECOMP_PORT(0026ABE8, 0)

// FloatAsWord
static void decomp_0026ADD8(void) {
    Frame frame(0x30);
    const Num x0 = arg_f(0);
    f32(frame.sp) = x0;
    call(f_003A5E1C, 0x26AE04, frame.sp + 4, frame.sp, 4);
    return ret(i32(frame.sp + 4));
}
DECOMP_PORT(0026ADD8, 0)

// IntAsWord
static void decomp_0026AE30(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    call(f_003A5E1C, 0x26AE5C, frame.sp + 4, frame.sp, 4);
    return ret(i32(frame.sp + 4));
}
DECOMP_PORT(0026AE30, 0)

// WordAsFloat
static void decomp_0026AE88(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    int32_t v10 = call(f_003A5E1C, 0x26AEB4, frame.sp + 4, frame.sp, 4);
    return ret_f(f32(frame.sp + 4), v10);
}
DECOMP_PORT(0026AE88, kDiffFloatRet | kDiffNoResult)

// FloatAsPair
static void decomp_0026AEE0(void) {
    Frame frame(0x30);
    const Num x0 = arg_f(0);
    f32(frame.sp) = x0;
    call(f_003A5E1C, 0x26AF0C, frame.sp + 8, frame.sp, 8);
    return ret(u64(frame.sp + 8));
}
DECOMP_PORT(0026AEE0, 0)

// IntAsPair
static void decomp_0026AF38(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(frame.sp) = self;
    call(f_003A5E1C, 0x26AF64, frame.sp + 8, frame.sp, 8);
    return ret(u64(frame.sp + 8));
}
DECOMP_PORT(0026AF38, 0)

// WindowAddItems
static void decomp_0026AF90(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1024;
    int32_t v2052;
    int32_t v1036;
    int32_t v2061;
    int32_t v1040;
    int32_t v1041;
    int32_t v1042;
    int32_t v1050;
    int32_t v1060;
    int32_t v1072;
    int32_t v49;
    int32_t v1076;
    int32_t v1077;
    int32_t v1078;
    int32_t v1079;
    int32_t v1083;
    int32_t v69;
    int32_t v1093;
    int32_t v1102;
    int32_t v83;
    int32_t v1114;
    int32_t v1118;
    int32_t v95;
    int32_t v1119;
    int32_t v1120;
    int32_t v1121;
    int32_t v1127;
    int32_t v109;
    int32_t v1136;
    int32_t v1148;
    int32_t v126;
    int32_t v1152;
    int32_t v1153;
    int32_t v1154;
    int32_t v1155;
    int32_t v1159;
    int32_t v1169;
    int32_t v146;
    int32_t v1178;
    int32_t v165;
    int32_t v1190;
    int32_t v169;
    int32_t v170;
    int32_t v171;
    int32_t v175;
    int32_t v1206;
    int32_t v187;
    int32_t v1218;
    int32_t v197;
    int32_t v209;
    int32_t v1234;
    int32_t v1246;
    int32_t v235;
    int32_t v1268;
    int32_t v247;
    int32_t v252;
    int32_t v263;
    int32_t v275;
    int32_t v281;
    int32_t v1307;
    int32_t v287;
    int32_t v1323;
    int32_t v1335;
    int32_t v316;
    int32_t v328;
    int32_t v1353;
    int32_t v334;
    int32_t v1363;
    int32_t v358;
    int32_t v1385;
    int32_t v368;
    int32_t v1398;
    int32_t v1425;
    int32_t v414;
    int32_t v1442;
    int32_t v420;
    int32_t v1454;
    int32_t v446;
    int32_t v1473;
    int32_t v458;
    int32_t v1485;
    int32_t v462;
    int32_t v463;
    int32_t v464;
    int32_t v465;
    int32_t v1490;
    int32_t v1493;
    int32_t v471;
    int32_t v1497;
    int32_t v480;
    int32_t v1508;
    int32_t v492;
    int32_t v1520;
    int32_t v1526;
    int32_t v1527;
    int32_t v1531;
    int32_t v510;
    int32_t v1535;
    int32_t v522;
    int32_t v1546;
    int32_t v1558;
    int32_t v538;
    int32_t v1562;
    int32_t v1564;
    int32_t v1566;
    Num r1568;
    Num r1572;
    int32_t v550;
    int32_t v1577;
    int32_t v1588;
    int32_t v568;
    int32_t v580;
    int32_t v1604;
    int32_t v600;
    int32_t v1631;
    int32_t v612;
    int32_t v616;
    int32_t v617;
    int32_t v618;
    int32_t v1643;
    int32_t v624;
    int32_t v1649;
    int32_t v1650;
    int32_t v628;
    int32_t v1654;
    int32_t v1656;
    Num r1658;
    int32_t v637;
    Num r1662;
    int32_t v1667;
    int32_t v649;
    int32_t v1678;
    int32_t v1690;
    int32_t v669;
    int32_t v681;
    int32_t v685;
    int32_t v1710;
    int32_t v687;
    int32_t v689;
    int32_t v692;
    int32_t v1722;
    int32_t v701;
    int32_t v713;
    int32_t v1742;
    int32_t v719;
    int32_t v720;
    int32_t v724;
    int32_t v726;
    int32_t v729;
    int32_t v1754;
    int32_t v738;
    int32_t v1770;
    int32_t v750;
    int32_t v1782;
    int32_t v1794;
    int32_t v771;
    int32_t v783;
    int32_t v787;
    int32_t v788;
    int32_t v789;
    int32_t v1812;
    int32_t v792;
    int32_t v1816;
    int32_t v1817;
    int32_t v1818;
    int32_t v1819;
    int32_t v1820;
    int32_t v801;
    int32_t v1826;
    int32_t v813;
    int32_t v1838;
    int32_t v817;
    int32_t v820;
    int32_t v821;
    int32_t v824;
    int32_t v1850;
    int32_t v827;
    int32_t v1859;
    int32_t v836;
    int32_t v1880;
    int32_t v857;
    int32_t v861;
    int32_t v862;
    int32_t v863;
    int32_t v864;
    int32_t v865;
    int32_t v866;
    int32_t v1895;
    int32_t v877;
    int32_t v1904;
    int32_t v889;
    int32_t v1919;
    int32_t v1928;
    int32_t v914;
    int32_t v1940;
    int32_t v1962;
    int32_t v939;
    int32_t v951;
    int32_t v955;
    int32_t v1980;
    int32_t v957;
    int32_t v959;
    int32_t v960;
    int32_t v961;
    int32_t v963;
    int32_t v964;
    int32_t v967;
    int32_t v1992;
    int32_t v979;
    int32_t v2013;
    int32_t v991;
    int32_t v997;
    int32_t v998;
    int32_t v1002;
    int32_t v1004;
    int32_t v1005;
    int32_t v1006;
    int32_t v2028;
    int32_t v1008;
    int32_t v1009;
    int32_t v1012;
    int32_t v2037;
    i32(frame.sp + 0x40) = self;
    i32(frame.sp + 0x44) = b;
    i32(frame.sp + 0x48) = 0x15;
    i32(frame.sp + 0x4C) = 2;
    i32(frame.sp + 0x50) = 1;
    i32(frame.sp + 0x54) = 0x10;
    i32(frame.sp + 0x58) = -1;
    i32(frame.sp + 0x5C) = 0;
    for (;;) {
        if (i32(i32(frame.sp + 0x5C) * 0x40 + i32(frame.sp + 0x44)) == 0) {
            ui_state::layout_value() = -1;
            return ret(-1);
        }
        i32(frame.sp + 0x60) = i32(frame.sp + 0x44) + i32(frame.sp + 0x5C) * 0x40;
        ui_state::layout_value() = i32(i32(frame.sp + 0x60) + 0x3C);
        v49 = i32(i32(frame.sp + 0x60));
        if ((uint32_t)(v49 - 1) >= (uint32_t)0x25) {
            call(f_00331E48, 0x26D0DC, 0x40FEE8 /* "Unknown item type: %d" */, i32(i32(frame.sp + 0x60)));
        } else {
            if (v49 == 2) {
                v1940 = call(f_0012E870, 0x26B1B8, 0xC, 0x40FC80 /* "StyleImage" */);
                i32(frame.sp + 0x64) = call(f_00278CA8, 0x26B1DC, v1940, i32(i32(frame.sp + 0x60) + 0x28), i32(i32(frame.sp + 0x60) + 0x1C));
                if (i32(i32(frame.sp + 0x60) + 0x20) == 2 && call(f_00335298, 0x26B1FC) != 0) {
                    v1962 = call(f_0012E870, 0x26B2A8, 0x27C, 0x40FC98 /* "MenuBtn" */);
                    v1980 = call(f_0028C000, 0x26B2EC, v1962, i32(i32(frame.sp + 0x60) + 4), i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14), i32(frame.sp + 0x64), i32(i32(frame.sp + 0x60) + 0x24));
                    call(f_0027B9F0, 0x26B300, i32(frame.sp + 0x40), v1980, i32(frame.sp + 0x58));
                } else {
                    v1992 = call(f_0012E870, 0x26B220, 0x274, 0x40FC90 /* "IButton" */);
                    i32(frame.sp) = 0;
                    i32(frame.sp + 8) = i32(i32(frame.sp + 0x60) + 0x20) != 0;
                    v2013 = call(f_0028D2E8, 0x26B278, v1992, i32(i32(frame.sp + 0x60) + 4), i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14), i32(frame.sp + 0x64), i32(i32(frame.sp + 0x60) + 0x24));
                    call(f_0027B9F0, 0x26B28C, i32(frame.sp + 0x40), v2013, i32(frame.sp + 0x58));
                }
                if (i32(i32(frame.sp + 0x60) + 4) == -1) {
                    v2028 = call(f_0012E870, 0x26B328, 0x258, 0x40FCA0 /* "HotKey" */);
                    v2037 = call(f_00278D60, 0x26B348, v2028, -1, 0x1B, i32(i32(frame.sp + 0x60) + 0x24));
                    call(f_0027B9F0, 0x26B35C, i32(frame.sp + 0x40), v2037, i32(frame.sp + 0x58));
                }
                if (i32(i32(frame.sp + 0x60) + 4) == -2) {
                    v2052 = call(f_0012E870, 0x26B384, 0x258, 0x40FCA0 /* "HotKey" */);
                    v2061 = call(f_00278D60, 0x26B3A4, v2052, -2, 0xD, i32(i32(frame.sp + 0x60) + 0x24));
                    call(f_0027B9F0, 0x26B3B8, i32(frame.sp + 0x40), v2061, i32(frame.sp + 0x58));
                }
            } else {
                if (v49 == 3) {
                    if (i32(i32(frame.sp + 0x60) + 0x20) == 2 && call(f_00335298, 0x26B438) != 0) {
                        v1812 = call(f_0012E870, 0x26B504, 0x27C, 0x40FC98 /* "MenuBtn" */);
                        v1816 = i32(frame.sp + 0x60);
                        v1817 = i32(frame.sp + 0x60);
                        v1818 = i32(frame.sp + 0x60);
                        v1819 = i32(frame.sp + 0x60);
                        v1820 = i32(frame.sp + 0x60);
                        v1826 = call(f_0026ABE8, 0x26B538, i32(i32(frame.sp + 0x60) + 0x1C), 2, -1, -1);
                        v1838 = call(f_0028C000, 0x26B564, v1812, i32(v1816 + 4), i32(v1817 + 8), i32(v1818 + 0xC), i32(v1819 + 0x10), i32(v1820 + 0x14), v1826, i32(i32(frame.sp + 0x60) + 0x24));
                        call(f_0027B9F0, 0x26B578, i32(frame.sp + 0x40), v1838, i32(frame.sp + 0x58));
                    } else {
                        v1850 = call(f_0012E870, 0x26B45C, 0x274, 0x40FCA8 /* "BButton" */);
                        v1859 = call(f_0026ABE8, 0x26B47C, i32(i32(frame.sp + 0x60) + 0x1C), 2, -1, -1);
                        i32(frame.sp) = 0;
                        i32(frame.sp + 8) = i32(i32(frame.sp + 0x60) + 0x20) == 1;
                        v1880 = call(f_0028D2E8, 0x26B4D4, v1850, i32(i32(frame.sp + 0x60) + 4), i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14), v1859, i32(i32(frame.sp + 0x60) + 0x24));
                        call(f_0027B9F0, 0x26B4E8, i32(frame.sp + 0x40), v1880, i32(frame.sp + 0x58));
                    }
                    if (i32(i32(frame.sp + 0x60) + 4) == -1) {
                        v1895 = call(f_0012E870, 0x26B5A0, 0x258, 0x40FCA0 /* "HotKey" */);
                        v1904 = call(f_00278D60, 0x26B5C0, v1895, -1, 0x1B, i32(i32(frame.sp + 0x60) + 0x24));
                        call(f_0027B9F0, 0x26B5D4, i32(frame.sp + 0x40), v1904, i32(frame.sp + 0x58));
                    }
                    if (i32(i32(frame.sp + 0x60) + 4) == -2) {
                        v1919 = call(f_0012E870, 0x26B5FC, 0x258, 0x40FCA0 /* "HotKey" */);
                        v1928 = call(f_00278D60, 0x26B61C, v1919, -2, 0xD, i32(i32(frame.sp + 0x60) + 0x24));
                        call(f_0027B9F0, 0x26B630, i32(frame.sp + 0x40), v1928, i32(frame.sp + 0x58));
                    }
                } else {
                    if (v49 == 4) {
                        v1782 = call(f_0012E870, 0x26B3D4, 0x258, 0x40FCA0 /* "HotKey" */);
                        v1794 = call(f_00278D60, 0x26B400, v1782, i32(i32(frame.sp + 0x60) + 4), u16(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0x24));
                        call(f_0027B9F0, 0x26B414, i32(frame.sp + 0x40), v1794, i32(frame.sp + 0x58));
                    } else {
                        if (v49 == 5) {
                            v1754 = call(f_0012E870, 0x26B64C, 0x370, 0x40FCB0 /* "StaticText" */);
                            v1770 = call(f_0028FFE8, 0x26B688, v1754, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x1C), i32(i32(frame.sp + 0x60) + 0x28), 0, 0);
                            call(f_0027B9F0, 0x26B69C, i32(frame.sp + 0x40), v1770, i32(frame.sp + 0x58));
                        } else {
                            if (v49 == 6) {
                                v1722 = call(f_0012E870, 0x26B900, 0x2BC, 0x40FCF8 /* "Numeric" */);
                                v1742 = call(f_0028F848, 0x26B94C, v1722, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x1C), i32(i32(frame.sp + 0x60) + 0x28), Num(f32(i32(frame.sp + 0x60) + 0x2C)), Num(f32(i32(frame.sp + 0x60) + 0x30)));
                                call(f_0027B9F0, 0x26B960, i32(frame.sp + 0x40), v1742, i32(frame.sp + 0x58));
                            } else {
                                if (v49 == 7) {
                                    v1690 = call(f_0012E870, 0x26BC8C, 0x2BC, 0x40FD38 /* "IntNumeric" */);
                                    v1710 = call(f_0028EC18, 0x26BCD8, v1690, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x1C), i32(i32(frame.sp + 0x60) + 0x28), Num(f32(i32(frame.sp + 0x60) + 0x2C)), Num(f32(i32(frame.sp + 0x60) + 0x30)));
                                    call(f_0027B9F0, 0x26BCEC, i32(frame.sp + 0x40), v1710, i32(frame.sp + 0x58));
                                } else {
                                    if (v49 == 8) {
                                        v1558 = call(f_0012E870, 0x26BD08, 0x26C, 0x40FD48 /* "IntArrowBtn" */);
                                        v1562 = i32(frame.sp + 0x60);
                                        v1564 = i32(i32(frame.sp + 0x60) + 0xC);
                                        v1566 = i32(frame.sp + 0x60);
                                        r1568 = f32(i32(frame.sp + 0x60) + 0x2C);
                                        r1572 = f32(i32(frame.sp + 0x60) + 0x30);
                                        v1577 = call(f_00274C80, 0x26BD50, 0, 1);
                                        v1588 = call(f_00290260, 0x26BD78, v1558, i32(v1562 + 8), v1564 + 1, i32(v1566 + 0x24), to_int(r1568), to_int(r1572), -1, v1577);
                                        call(f_0027B9F0, 0x26BD8C, i32(frame.sp + 0x40), v1588, i32(frame.sp + 0x58));
                                        if (i32(i32(frame.sp + 0x60) + 0x10) - 0x25 >= 0xB) {
                                            v1604 = call(f_0012E870, 0x26BDB8, 0x26C, 0x40FD58 /* "IntSlider" */);
                                            v1631 = call(f_0028DA20, 0x26BE20, v1604, i32(i32(frame.sp + 0x60) + 8) + 0x15, i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10) - 0x25, i32(i32(frame.sp + 0x60) + 0x14), i32(i32(frame.sp + 0x60) + 0x24), to_int(f32(i32(frame.sp + 0x60) + 0x2C)), to_int(f32(i32(frame.sp + 0x60) + 0x30)));
                                            call(f_0027B9F0, 0x26BE34, i32(frame.sp + 0x40), v1631, i32(frame.sp + 0x58));
                                        }
                                        v1643 = call(f_0012E870, 0x26BE48, 0x26C, 0x40FD48 /* "IntArrowBtn" */);
                                        v1649 = i32(i32(frame.sp + 0x60) + 8);
                                        v1650 = i32(i32(frame.sp + 0x60) + 0x10);
                                        v1654 = i32(i32(frame.sp + 0x60) + 0xC);
                                        v1656 = i32(frame.sp + 0x60);
                                        r1658 = f32(i32(frame.sp + 0x60) + 0x2C);
                                        r1662 = f32(i32(frame.sp + 0x60) + 0x30);
                                        v1667 = call(f_00274C80, 0x26BEA4, 1, 1);
                                        v1678 = call(f_00290260, 0x26BECC, v1643, v1649 + v1650 - 0xE, v1654 + 1, i32(v1656 + 0x24), to_int(r1658), to_int(r1662), 1, v1667);
                                        call(f_0027B9F0, 0x26BEE0, i32(frame.sp + 0x40), v1678, i32(frame.sp + 0x58));
                                    } else {
                                        if (v49 == 9) {
                                            v1363 = i32(i32(frame.sp + 0x60) + 0x28);
                                            if (v1363 == 4) {
                                                v1454 = call(f_0012E870, 0x26BB08, 0x264, 0x40FD18 /* "SpinSldr" */);
                                                v1473 = call(f_0028EF50, 0x26BB50, v1454, i32(i32(frame.sp + 0x60) + 8) + 0xF, i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10) - 0x1E, i32(i32(frame.sp + 0x60) + 0x14), i32(i32(frame.sp + 0x60) + 0x24));
                                                call(f_0027B9F0, 0x26BB64, i32(frame.sp + 0x40), v1473, i32(frame.sp + 0x58));
                                                v1485 = call(f_0012E870, 0x26BB78, 0x264, 0x40FD28 /* "SpinArrow" */);
                                                v1490 = i32(i32(frame.sp + 0x60) + 8);
                                                v1493 = i32(i32(frame.sp + 0x60) + 0xC);
                                                v1497 = call(f_00274C80, 0x26BBA4, 0, 2);
                                                v1508 = call(f_0028F0D0, 0x26BBCC, v1485, v1490 + 1, v1493 + 2, v1497, -1, i32(i32(frame.sp + 0x60) + 0x24));
                                                call(f_0027B9F0, 0x26BBE0, i32(frame.sp + 0x40), v1508, i32(frame.sp + 0x58));
                                                v1520 = call(f_0012E870, 0x26BBF4, 0x264, 0x40FD28 /* "SpinArrow" */);
                                                v1526 = i32(i32(frame.sp + 0x60) + 8);
                                                v1527 = i32(i32(frame.sp + 0x60) + 0x10);
                                                v1531 = i32(i32(frame.sp + 0x60) + 0xC);
                                                v1535 = call(f_00274C80, 0x26BC2C, 1, 2);
                                                v1546 = call(f_0028F0D0, 0x26BC54, v1520, v1526 + v1527 - 0xF, v1531 + 2, v1535, 1, i32(i32(frame.sp + 0x60) + 0x24));
                                                call(f_0027B9F0, 0x26BC68, i32(frame.sp + 0x40), v1546, i32(frame.sp + 0x58));
                                            } else if (v1363 >= 5 && v1363 == 5) {
                                                call(f_00274CF8, 0x26B9E4, frame.sp + 0x64, frame.sp + 0x68, frame.sp + 0x6C, frame.sp + 0x70, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10));
                                                v1425 = call(f_0012E870, 0x26B9F8, 0x2DC, 0x40FD00 /* "SpinText" */);
                                                i32(frame.sp) = i32(i32(frame.sp + 0x60) + 0x1C);
                                                i32(frame.sp + 8) = i32(i32(frame.sp + 0x60) + 0x20);
                                                v1442 = call(f_0028F2D0, 0x26BA40, v1425, i32(frame.sp + 0x68), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x24), 0xF, i32(frame.sp + 0x64), i32(frame.sp + 0x6C), i32(frame.sp + 0x70));
                                                call(f_0027B9F0, 0x26BA54, i32(frame.sp + 0x40), v1442, i32(frame.sp + 0x58));
                                            } else {
                                                call(f_00274CF8, 0x26BA94, frame.sp + 0x74, frame.sp + 0x78, frame.sp + 0x7C, frame.sp + 0x80, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10));
                                                v1385 = call(f_0012E870, 0x26BAA8, 0x2C4, 0x40FD10 /* "SpinCtl" */);
                                                v1398 = call(f_0028F5E8, 0x26BAD8, v1385, i32(frame.sp + 0x78), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x24), 0xF, i32(frame.sp + 0x74), i32(frame.sp + 0x7C), i32(frame.sp + 0x80));
                                                call(f_0027B9F0, 0x26BAEC, i32(frame.sp + 0x40), v1398, i32(frame.sp + 0x58));
                                            }
                                        } else {
                                            if (v49 == 0xA) {
                                                if (i32(i32(frame.sp + 0x60) + 0x10) <= 0) {
                                                    v1335 = call(f_0012E870, 0x26BFE4, 0x2CC, 0x40FD68 /* "Multi" */);
                                                    i32(frame.sp) = 0;
                                                    v1353 = call(f_0028E920, 0x26C02C, v1335, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x1C), i32(i32(frame.sp + 0x60) + 0x28), 0, 0);
                                                    call(f_0027B9F0, 0x26C040, i32(frame.sp + 0x40), v1353, i32(frame.sp + 0x58));
                                                } else {
                                                    i32(frame.sp + 0x80) = call(f_00274668, 0x26BF08, i32(i32(frame.sp + 0x60) + 0x1C));
                                                    if (i32(i32(frame.sp + 0x60) + 0x10) - 0x25 >= 0xB) {
                                                        call(f_00274CF8, 0x26BF60, frame.sp + 0x7C, frame.sp + 0x78, frame.sp + 0x74, frame.sp + 0x70, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10));
                                                        v1307 = call(f_0012E870, 0x26BF74, 0x2CC, 0x40FD68 /* "Multi" */);
                                                        i32(frame.sp) = i32(frame.sp + 0x70);
                                                        v1323 = call(f_0028E920, 0x26BFB4, v1307, i32(frame.sp + 0x78), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x1C), i32(i32(frame.sp + 0x60) + 0x28), i32(frame.sp + 0x7C), i32(frame.sp + 0x74));
                                                        call(f_0027B9F0, 0x26BFC8, i32(frame.sp + 0x40), v1323, i32(frame.sp + 0x58));
                                                    }
                                                }
                                            } else {
                                                if (v49 == 0xB) {
                                                    v1246 = call(f_0012E870, 0x26C0FC, 0xA6C, 0x40FD80 /* "Input" */);
                                                    i32(frame.sp) = i32(i32(frame.sp + 0x60) + 0x28);
                                                    i32(frame.sp + 8) = 0;
                                                    v1268 = call(f_0028E1C0, 0x26C158, v1246, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x20), i32(i32(frame.sp + 0x60) + 0x1C));
                                                    call(f_0027B9F0, 0x26C16C, i32(frame.sp + 0x40), v1268, i32(frame.sp + 0x58));
                                                } else {
                                                    if (v49 == 0xC) {
                                                        v1218 = call(f_0012E870, 0x26C188, 0x27C, 0x40FD88 /* "CDetect" */);
                                                        v1234 = call(f_0028E018, 0x26C1C4, v1218, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x1C), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x28));
                                                        call(f_0027B9F0, 0x26C1D8, i32(frame.sp + 0x40), v1234, i32(frame.sp + 0x58));
                                                    } else {
                                                        if (v49 == 0xD) {
                                                            v1190 = call(f_0012E870, 0x26C1F4, 0x360, 0x40FD90 /* "CheckBox" */);
                                                            v1206 = call(f_00290E58, 0x26C230, v1190, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x1C), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x28));
                                                            call(f_0027B9F0, 0x26C244, i32(frame.sp + 0x40), v1206, i32(frame.sp + 0x58));
                                                        } else {
                                                            if (v49 == 0xE) {
                                                                v1148 = call(f_0012E870, 0x26C4C8, 0x264, 0x40FDE0 /* "RadioButton" */);
                                                                v1152 = i32(frame.sp + 0x60);
                                                                v1153 = i32(frame.sp + 0x60);
                                                                v1154 = i32(frame.sp + 0x60);
                                                                v1155 = i32(frame.sp + 0x60);
                                                                v1159 = call(f_0012E870, 0x26C4F0, 0xC, 0x40FDF0 /* "rimg" */);
                                                                v1169 = call(f_00278CA8, 0x26C514, v1159, i32(i32(frame.sp + 0x60) + 0x28), i32(i32(frame.sp + 0x60) + 0x1C));
                                                                v1178 = call(f_00290B78, 0x26C534, v1148, i32(v1152 + 8), i32(v1153 + 0xC), i32(v1154 + 0x20), i32(v1155 + 0x24), v1169);
                                                                call(f_0027B9F0, 0x26C548, i32(frame.sp + 0x40), v1178, i32(frame.sp + 0x58));
                                                            } else {
                                                                if (v49 == 0xF) {
                                                                    v1114 = call(f_0012E870, 0x26C680, 0x264, 0x40FE20 /* "BRadioButton" */);
                                                                    v1118 = i32(frame.sp + 0x60);
                                                                    v1119 = i32(frame.sp + 0x60);
                                                                    v1120 = i32(frame.sp + 0x60);
                                                                    v1121 = i32(frame.sp + 0x60);
                                                                    v1127 = call(f_0026ABE8, 0x26C6B0, i32(i32(frame.sp + 0x60) + 0x1C), 2, -1, -1);
                                                                    v1136 = call(f_00290B78, 0x26C6D0, v1114, i32(v1118 + 8), i32(v1119 + 0xC), i32(v1120 + 0x20), i32(v1121 + 0x24), v1127);
                                                                    call(f_0027B9F0, 0x26C6E4, i32(frame.sp + 0x40), v1136, i32(frame.sp + 0x58));
                                                                } else {
                                                                    if (v49 == 0x10) {
                                                                        v1072 = call(f_0012E870, 0x26C564, 0x264, 0x40FDF8 /* "TabButton" */);
                                                                        v1076 = i32(frame.sp + 0x60);
                                                                        v1077 = i32(frame.sp + 0x60);
                                                                        v1078 = i32(frame.sp + 0x60);
                                                                        v1079 = i32(frame.sp + 0x60);
                                                                        v1083 = call(f_0012E870, 0x26C58C, 0xC, 0x40FE08 /* "timg" */);
                                                                        v1093 = call(f_00278CA8, 0x26C5B0, v1083, i32(i32(frame.sp + 0x60) + 0x28), i32(i32(frame.sp + 0x60) + 0x1C));
                                                                        v1102 = call(f_002909E0, 0x26C5D0, v1072, i32(v1076 + 8), i32(v1077 + 0xC), i32(v1078 + 0x20), i32(v1079 + 0x24), v1093);
                                                                        call(f_0027B9F0, 0x26C5E4, i32(frame.sp + 0x40), v1102, i32(frame.sp + 0x58));
                                                                    } else {
                                                                        if (v49 == 0x11) {
                                                                            v1036 = call(f_0012E870, 0x26C260, 0x260, 0x40FDA0 /* "IWidget" */);
                                                                            v1040 = i32(frame.sp + 0x60);
                                                                            v1041 = i32(frame.sp + 0x60);
                                                                            v1042 = i32(frame.sp + 0x60);
                                                                            v1050 = call(f_0026ABE8, 0x26C294, i32(i32(frame.sp + 0x60) + 0x1C), 0, i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14));
                                                                            v1060 = call(f_00290D88, 0x26C2B8, v1036, i32(v1040 + 8), i32(v1041 + 0xC), i32(v1042 + 0x18), v1050, i32(i32(frame.sp + 0x60) + 0x24));
                                                                            call(f_0027B9F0, 0x26C2CC, i32(frame.sp + 0x40), v1060, i32(frame.sp + 0x58));
                                                                        } else {
                                                                            if (v49 == 0x12) {
                                                                                if (call(f_0027A288, 0x26C704, Num(f32(i32(frame.sp + 0x60) + 0x2C)), Num(f32(i32(frame.sp + 0x60) + 0x30))) == 0 && i32(i32(frame.sp + 0x60) + 0x20) != 0) {
                                                                                    if (i32(i32(frame.sp + 0x60) + 0x10) - 0x25 >= 0xB) {
                                                                                        v914 = call(f_0012E870, 0x26C758, 0x284, 0x40FE30 /* "Slider" */);
                                                                                        v939 = call(f_00284098, 0x26C7B8, v914, i32(i32(frame.sp + 0x60) + 8) + 0x15, i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10) - 0x25, i32(i32(frame.sp + 0x60) + 0x14), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x20), Num(f32(i32(frame.sp + 0x60) + 0x2C)), Num(f32(i32(frame.sp + 0x60) + 0x30)));
                                                                                        call(f_0027B9F0, 0x26C7CC, i32(frame.sp + 0x40), v939, i32(frame.sp + 0x58));
                                                                                    }
                                                                                    v951 = call(f_0012E870, 0x26C7E0, 0x270, 0x40FE38 /* "ArrowBtn" */);
                                                                                    v955 = i32(frame.sp + 0x60);
                                                                                    v957 = i32(i32(frame.sp + 0x60) + 0xC);
                                                                                    v959 = i32(frame.sp + 0x60);
                                                                                    v960 = i32(frame.sp + 0x60);
                                                                                    v961 = i32(frame.sp + 0x60);
                                                                                    v963 = i32(i32(frame.sp + 0x60) + 0x20);
                                                                                    v964 = v963;
                                                                                    if (v963 < 0) v964 = 0 - v964;
                                                                                    v967 = call(f_00274C80, 0x26C824, 0, 1);
                                                                                    v979 = call(f_00290408, 0x26C850, v951, i32(v955 + 8), v957 + 1, i32(v959 + 0x24), v964, -1, v967, Num(f32(v960 + 0x2C)), Num(f32(v961 + 0x30)));
                                                                                    call(f_0027B9F0, 0x26C864, i32(frame.sp + 0x40), v979, i32(frame.sp + 0x58));
                                                                                    v991 = call(f_0012E870, 0x26C878, 0x270, 0x40FE38 /* "ArrowBtn" */);
                                                                                    v997 = i32(i32(frame.sp + 0x60) + 8);
                                                                                    v998 = i32(i32(frame.sp + 0x60) + 0x10);
                                                                                    v1002 = i32(i32(frame.sp + 0x60) + 0xC);
                                                                                    v1004 = i32(frame.sp + 0x60);
                                                                                    v1005 = i32(frame.sp + 0x60);
                                                                                    v1006 = i32(frame.sp + 0x60);
                                                                                    v1008 = i32(i32(frame.sp + 0x60) + 0x20);
                                                                                    v1009 = v1008;
                                                                                    if (v1008 < 0) v1009 = 0 - v1009;
                                                                                    v1012 = call(f_00274C80, 0x26C8D0, 1, 1);
                                                                                    v1024 = call(f_00290408, 0x26C8FC, v991, v997 + v998 - 0xE, v1002 + 1, i32(v1004 + 0x24), v1009, 1, v1012, Num(f32(v1005 + 0x2C)), Num(f32(v1006 + 0x30)));
                                                                                    call(f_0027B9F0, 0x26C910, i32(frame.sp + 0x40), v1024, i32(frame.sp + 0x58));
                                                                                }
                                                                            } else {
                                                                                if (v49 == 0x13) {
                                                                                    if (call(f_0027A288, 0x26C930, Num(f32(i32(frame.sp + 0x60) + 0x2C)), Num(f32(i32(frame.sp + 0x60) + 0x30))) == 0 && i32(i32(frame.sp + 0x60) + 0x20) != 0) {
                                                                                        v857 = call(f_0012E870, 0x26C96C, 0x270, 0x40FE38 /* "ArrowBtn" */);
                                                                                        v861 = i32(frame.sp + 0x60);
                                                                                        v862 = i32(frame.sp + 0x60);
                                                                                        v863 = i32(frame.sp + 0x60);
                                                                                        v864 = i32(frame.sp + 0x60);
                                                                                        v865 = i32(frame.sp + 0x60);
                                                                                        v866 = i32(frame.sp + 0x60);
                                                                                        if (i32(i32(frame.sp + 0x60) + 0x28) != 0 && i32(i32(frame.sp + 0x60) + 0x28) != 2) {
                                                                                            i32(frame.sp + 0x84) = 1;
                                                                                        } else {
                                                                                            i32(frame.sp + 0x84) = -1;
                                                                                        }
                                                                                        v877 = call(f_00274C80, 0x26C9E0, i32(i32(frame.sp + 0x60) + 0x28), 2);
                                                                                        v889 = call(f_00290408, 0x26CA0C, v857, i32(v861 + 8), i32(v862 + 0xC), i32(v863 + 0x24), i32(v866 + 0x20), i32(frame.sp + 0x84), v877, Num(f32(v864 + 0x2C)), Num(f32(v865 + 0x30)));
                                                                                        call(f_0027B9F0, 0x26CA20, i32(frame.sp + 0x40), v889, i32(frame.sp + 0x58));
                                                                                    }
                                                                                } else {
                                                                                    if (v49 == 0x14) {
                                                                                        v750 = call(f_0012E870, 0x26CA3C, 0x268, 0x40FE48 /* "VScrollBar" */);
                                                                                        v771 = call(f_00284F98, 0x26CA8C, v750, i32(i32(frame.sp + 0x60) + 8) - 3, i32(i32(frame.sp + 0x60) + 0xC) + 0x15, i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14) - 0x28, i32(i32(frame.sp + 0x60) + 0x24), 0);
                                                                                        call(f_0027B9F0, 0x26CAA0, i32(frame.sp + 0x40), v771, i32(frame.sp + 0x58));
                                                                                        v783 = call(f_0012E870, 0x26CAB4, 0x264, 0x40FE58 /* "ScrollBtn" */);
                                                                                        v787 = i32(frame.sp + 0x60);
                                                                                        v788 = i32(frame.sp + 0x60);
                                                                                        v789 = i32(frame.sp + 0x60);
                                                                                        v792 = call(f_00274C80, 0x26CAD4, 2, 0);
                                                                                        v801 = call(f_00290100, 0x26CAF4, v783, i32(v787 + 8), i32(v788 + 0xC), i32(v789 + 0x24), -1, v792);
                                                                                        call(f_0027B9F0, 0x26CB08, i32(frame.sp + 0x40), v801, i32(frame.sp + 0x58));
                                                                                        v813 = call(f_0012E870, 0x26CB1C, 0x264, 0x40FE58 /* "ScrollBtn" */);
                                                                                        v817 = i32(frame.sp + 0x60);
                                                                                        v820 = i32(i32(frame.sp + 0x60) + 0xC);
                                                                                        v821 = i32(i32(frame.sp + 0x60) + 0x14);
                                                                                        v824 = i32(frame.sp + 0x60);
                                                                                        v827 = call(f_00274C80, 0x26CB50, 3, 0);
                                                                                        v836 = call(f_00290100, 0x26CB70, v813, i32(v817 + 8), v820 + v821 - 0x12, i32(v824 + 0x24), 1, v827);
                                                                                        call(f_0027B9F0, 0x26CB84, i32(frame.sp + 0x40), v836, i32(frame.sp + 0x58));
                                                                                    } else {
                                                                                        if (v49 == 0x15) {
                                                                                            v649 = call(f_0012E870, 0x26CBA0, 0x268, 0x40FE68 /* "HScrollBar" */);
                                                                                            v669 = call(f_00284F98, 0x26CBEC, v649, i32(i32(frame.sp + 0x60) + 8) + 0x15, i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10) - 0x28, i32(i32(frame.sp + 0x60) + 0x14), i32(i32(frame.sp + 0x60) + 0x24), 1);
                                                                                            call(f_0027B9F0, 0x26CC00, i32(frame.sp + 0x40), v669, i32(frame.sp + 0x58));
                                                                                            v681 = call(f_0012E870, 0x26CC14, 0x264, 0x40FE58 /* "ScrollBtn" */);
                                                                                            v685 = i32(frame.sp + 0x60);
                                                                                            v687 = i32(i32(frame.sp + 0x60) + 0xC);
                                                                                            v689 = i32(frame.sp + 0x60);
                                                                                            v692 = call(f_00274C80, 0x26CC3C, 0, 0);
                                                                                            v701 = call(f_00290100, 0x26CC5C, v681, i32(v685 + 8), v687 + 3, i32(v689 + 0x24), -1, v692);
                                                                                            call(f_0027B9F0, 0x26CC70, i32(frame.sp + 0x40), v701, i32(frame.sp + 0x58));
                                                                                            v713 = call(f_0012E870, 0x26CC84, 0x264, 0x40FE58 /* "ScrollBtn" */);
                                                                                            v719 = i32(i32(frame.sp + 0x60) + 8);
                                                                                            v720 = i32(i32(frame.sp + 0x60) + 0x10);
                                                                                            v724 = i32(i32(frame.sp + 0x60) + 0xC);
                                                                                            v726 = i32(frame.sp + 0x60);
                                                                                            v729 = call(f_00274C80, 0x26CCC0, 1, 0);
                                                                                            v738 = call(f_00290100, 0x26CCE0, v713, v719 + v720 - 0x12, v724 + 3, i32(v726 + 0x24), 1, v729);
                                                                                            call(f_0027B9F0, 0x26CCF4, i32(frame.sp + 0x40), v738, i32(frame.sp + 0x58));
                                                                                        } else {
                                                                                            if (v49 == 0x16) {
                                                                                                v612 = call(f_0012E870, 0x26CD10, 0x264, 0x40FE58 /* "ScrollBtn" */);
                                                                                                v616 = i32(frame.sp + 0x60);
                                                                                                v617 = i32(frame.sp + 0x60);
                                                                                                v618 = i32(frame.sp + 0x60);
                                                                                                if (i32(i32(frame.sp + 0x60) + 0x28) != 0 && i32(i32(frame.sp + 0x60) + 0x28) != 2) {
                                                                                                    v624 = 1;
                                                                                                } else {
                                                                                                    v624 = -1;
                                                                                                }
                                                                                                v628 = call(f_00274C80, 0x26CD70, i32(i32(frame.sp + 0x60) + 0x28), 0);
                                                                                                v637 = call(f_00290100, 0x26CD90, v612, i32(v616 + 8), i32(v617 + 0xC), i32(v618 + 0x24), v624, v628);
                                                                                                call(f_0027B9F0, 0x26CDA4, i32(frame.sp + 0x40), v637, i32(frame.sp + 0x58));
                                                                                            } else {
                                                                                                if (v49 == 0x17) {
                                                                                                    v580 = call(f_0012E870, 0x26CDD8, 0x280, 0x40FEA0 /* "ListBox" */);
                                                                                                    v600 = call(f_00282CD0, 0x26CE24, v580, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x34), i32(i32(frame.sp + 0x60) + 0x1C));
                                                                                                    call(f_0027B9F0, 0x26CE38, i32(frame.sp + 0x40), v600, i32(frame.sp + 0x58));
                                                                                                } else {
                                                                                                    if (v49 == 0x18) {
                                                                                                        v550 = call(f_0012E870, 0x26CE54, 0x288, 0x40FEA8 /* "DropList" */);
                                                                                                        v568 = call(f_0028E360, 0x26CE98, v550, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x34));
                                                                                                        call(f_0027B9F0, 0x26CEAC, i32(frame.sp + 0x40), v568, i32(frame.sp + 0x58));
                                                                                                    } else {
                                                                                                        if (v49 == 0x19) {
                                                                                                            v522 = call(f_0012E870, 0x26CFA4, 0x268, 0x40FEC8 /* "Line" */);
                                                                                                            v538 = call(f_0028FE98, 0x26CFE0, v522, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14), i32(i32(frame.sp + 0x60) + 0x20));
                                                                                                            call(f_0027B9F0, 0x26CFF4, i32(frame.sp + 0x40), v538, i32(frame.sp + 0x58));
                                                                                                        } else {
                                                                                                            if (v49 == 0x1A) {
                                                                                                                v492 = call(f_0012E870, 0x26CF30, 0x250, 0x40FEC0 /* "Custom" */);
                                                                                                                v510 = call(f_00278A98, 0x26CF74, v492, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x18), i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14), i32(i32(frame.sp + 0x60) + 0x24));
                                                                                                                call(f_0027B9F0, 0x26CF88, i32(frame.sp + 0x40), v510, i32(frame.sp + 0x58));
                                                                                                            } else {
                                                                                                                if (v49 == 0x1B) {
                                                                                                                    v458 = call(f_0012E870, 0x26C600, 0x264, 0x40FE10 /* "BTabButton" */);
                                                                                                                    v462 = i32(frame.sp + 0x60);
                                                                                                                    v463 = i32(frame.sp + 0x60);
                                                                                                                    v464 = i32(frame.sp + 0x60);
                                                                                                                    v465 = i32(frame.sp + 0x60);
                                                                                                                    v471 = call(f_0026ABE8, 0x26C630, i32(i32(frame.sp + 0x60) + 0x1C), 1, -1, -1);
                                                                                                                    v480 = call(f_002909E0, 0x26C650, v458, i32(v462 + 8), i32(v463 + 0xC), i32(v464 + 0x20), i32(v465 + 0x24), v471);
                                                                                                                    call(f_0027B9F0, 0x26C664, i32(frame.sp + 0x40), v480, i32(frame.sp + 0x58));
                                                                                                                } else {
                                                                                                                    if (v49 == 0x1C) {
                                                                                                                        call(f_003A7E80, 0x26B6BC, i32(i32(frame.sp + 0x60) + 0x24), 0x40FCC0 /* ".gtx" */);
                                                                                                                        v414 = call(f_0012E870, 0x26B6D0, 0x37C, 0x40FCC8 /* "CustomText" */);
                                                                                                                        v420 = call(f_0026AEE0, 0x26B6E4, Num(f32(i32(frame.sp + 0x60) + 0x2C)));
                                                                                                                        u64(frame.sp) = call(f_0026AEE0, 0x26B6F8, Num(f32(i32(frame.sp + 0x60) + 0x30)));
                                                                                                                        i32(frame.sp + 8) = i32(i32(frame.sp + 0x60) + 0x20);
                                                                                                                        v446 = call(f_0028FD38, 0x26B74C, v414, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x18), i32(i32(frame.sp + 0x60) + 0x1C), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x28), v420);
                                                                                                                        call(f_0027B9F0, 0x26B760, i32(frame.sp + 0x40), v446, i32(frame.sp + 0x58));
                                                                                                                    } else {
                                                                                                                        if (v49 == 0x1D) {
                                                                                                                            v368 = i32(i32(frame.sp + 0x60) + 4);
                                                                                                                            if (v368 == 1) {
                                                                                                                                call(f_00278F38, 0x26B144, i32(frame.sp + 0x40), i32(i32(frame.sp + 0x60) + 0x24));
                                                                                                                            } else {
                                                                                                                                if (v368 >= 2) {
                                                                                                                                    if (v368 == 2) {
                                                                                                                                        call(f_00278F08, 0x26B160, i32(frame.sp + 0x40), i32(i32(frame.sp + 0x60) + 0x24));
                                                                                                                                        goto L26D0DC;
                                                                                                                                    }
                                                                                                                                    if (v368 == 3) {
                                                                                                                                        call(f_00278ED8, 0x26B17C, i32(frame.sp + 0x40), i32(i32(frame.sp + 0x60) + 0x24));
                                                                                                                                        goto L26D0DC;
                                                                                                                                    }
                                                                                                                                } else if (v368 == 0) {
                                                                                                                                    call(f_00278F68, 0x26B128, i32(frame.sp + 0x40), i32(i32(frame.sp + 0x60) + 0x24));
                                                                                                                                    goto L26D0DC;
                                                                                                                                }
                                                                                                                                call(f_00331DF0, 0x26B19C, 0x40FC60 /* "_UIAddItemsLegacy: bad func %d" */, i32(i32(frame.sp + 0x60) + 4));
                                                                                                                            }
                                                                                                                        } else if (v49 == 0x1E) {
                                                                                                                            v328 = call(f_0012E870, 0x26C05C, 0x2D0, 0x40FD70 /* "CustomMulti" */);
                                                                                                                            v334 = call(f_0026ADD8, 0x26C070, Num(f32(i32(frame.sp + 0x60) + 0x2C)));
                                                                                                                            u64(frame.sp) = call(f_0026ADD8, 0x26C084, Num(f32(i32(frame.sp + 0x60) + 0x30)));
                                                                                                                            v358 = call(f_00282650, 0x26C0CC, v328, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 4), i32(i32(frame.sp + 0x60) + 0x1C), i32(i32(frame.sp + 0x60) + 0x28), v334);
                                                                                                                            call(f_0027B9F0, 0x26C0E0, i32(frame.sp + 0x40), v358, i32(frame.sp + 0x58));
                                                                                                                        } else if (v49 == 0x1F) {
                                                                                                                            v275 = call(f_0012E870, 0x26B81C, 0x26C, 0x40FCF0 /* "Column" */);
                                                                                                                            v281 = call(f_0026ADD8, 0x26B830, Num(f32(i32(frame.sp + 0x60) + 0x2C)));
                                                                                                                            v287 = call(f_0026ADD8, 0x26B844, Num(f32(i32(frame.sp + 0x60) + 0x30)));
                                                                                                                            i32(frame.sp) = i32(i32(frame.sp + 0x60) + 0x1C);
                                                                                                                            i32(frame.sp + 8) = i32(i32(frame.sp + 0x60) + 4);
                                                                                                                            u64(frame.sp + 0x10) = i32(i32(frame.sp + 0x60) + 0x20);
                                                                                                                            u64(frame.sp + 0x18) = i32(i32(frame.sp + 0x60) + 0x28);
                                                                                                                            u64(frame.sp + 0x20) = v281;
                                                                                                                            u64(frame.sp + 0x28) = v287;
                                                                                                                            i32(frame.sp + 0x30) = i32(i32(frame.sp + 0x60) + 0x34);
                                                                                                                            v316 = call(f_0028FC28, 0x26B8D0, v275, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x18), i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x38));
                                                                                                                            call(f_0027B9F0, 0x26B8E4, i32(frame.sp + 0x40), v316, i32(frame.sp + 0x58));
                                                                                                                        } else if (v49 == 0x20) {
                                                                                                                            v247 = call(f_0012E870, 0x26CEC8, 0x25C, 0x40FEB8 /* "Menu" */);
                                                                                                                            v252 = call(f_00278EA0, 0x26CED8, i32(frame.sp + 0x40));
                                                                                                                            v263 = call(f_00285DC0, 0x26CF00, v247, 0, 0, v252, 0xA, i32(i32(frame.sp + 0x60) + 0x24));
                                                                                                                            call(f_0027B9F0, 0x26CF14, i32(frame.sp + 0x40), v263, i32(frame.sp + 0x58));
                                                                                                                        } else if (v49 == 0x21) {
                                                                                                                            if (call(f_003A7E80, 0x26C368, i32(i32(frame.sp + 0x60) + 0x1C), 0x40FDB8 /* ".img" */) == 0) {
                                                                                                                                v209 = call(f_0012E870, 0x26C428, 0x268, 0x40FDD0 /* "ArtWidget" */);
                                                                                                                                i32(frame.sp) = i32(i32(frame.sp + 0x60) + 0x20);
                                                                                                                                i32(frame.sp + 8) = i32(i32(frame.sp + 0x60) + 0x24);
                                                                                                                                i32(frame.sp + 0x10) = i32(i32(frame.sp + 0x60) + 0x28);
                                                                                                                                v235 = call(f_00280210, 0x26C498, v209, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x18), i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14), i32(i32(frame.sp + 0x60) + 4), i32(i32(frame.sp + 0x60) + 0x1C));
                                                                                                                                call(f_0027B9F0, 0x26C4AC, i32(frame.sp + 0x40), v235, i32(frame.sp + 0x58));
                                                                                                                            } else {
                                                                                                                                v165 = call(f_0012E870, 0x26C384, 0x260, 0x40FDC0);
                                                                                                                                v169 = i32(frame.sp + 0x60);
                                                                                                                                v170 = i32(frame.sp + 0x60);
                                                                                                                                v171 = i32(frame.sp + 0x60);
                                                                                                                                v175 = call(f_0012E870, 0x26C3A8, 0x10, 0x40FDC8 /* "imgimg" */);
                                                                                                                                v187 = call(f_0028CF50, 0x26C3D4, v175, i32(i32(frame.sp + 0x60) + 0x1C), i32(i32(frame.sp + 0x60) + 0x10), i32(i32(frame.sp + 0x60) + 0x14));
                                                                                                                                v197 = call(f_00290D88, 0x26C3F8, v165, i32(v169 + 8), i32(v170 + 0xC), i32(v171 + 0x18), v187, i32(i32(frame.sp + 0x60) + 0x24));
                                                                                                                                call(f_0027B9F0, 0x26C40C, i32(frame.sp + 0x40), v197, i32(frame.sp + 0x58));
                                                                                                                            }
                                                                                                                        } else if (v49 == 0x22) {
                                                                                                                            v126 = call(f_0012E870, 0x26C2E8, 0x264, 0x40FDA8 /* "BackWidget" */);
                                                                                                                            v146 = call(f_00290CD0, 0x26C334, v126, i32(i32(frame.sp + 0x60) + 0x1C), i32(i32(frame.sp + 0x60) + 0x20) != 0, i32(i32(frame.sp + 0x60) + 4) != 0, i32(i32(frame.sp + 0x60) + 8), Num(f32(i32(frame.sp + 0x60) + 0x2C)));
                                                                                                                            call(f_0027B9F0, 0x26C348, i32(frame.sp + 0x40), v146, i32(frame.sp + 0x58));
                                                                                                                        } else if (v49 == 0x23) {
                                                                                                                            call(f_00331DF0, 0x26CDBC, 0x40FE78 /* "Legacy circle list not supported" */);
                                                                                                                        } else if (v49 == 0x24) {
                                                                                                                            v95 = call(f_0012E870, 0x26D010, 0x488, 0x40FED0 /* "BottomBar" */);
                                                                                                                            v109 = call(f_00286B58, 0x26D044, v95, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x34));
                                                                                                                            call(f_0027B9F0, 0x26D058, i32(frame.sp + 0x40), v109, i32(frame.sp + 0x58));
                                                                                                                        } else if (v49 == 0x25) {
                                                                                                                            v69 = call(f_0012E870, 0x26D074, 0x48C, 0x40FEE0 /* "BarTab" */);
                                                                                                                            v83 = call(f_00287390, 0x26D0A8, v69, i32(i32(frame.sp + 0x60) + 8), i32(i32(frame.sp + 0x60) + 0xC), i32(i32(frame.sp + 0x60) + 0x24), i32(i32(frame.sp + 0x60) + 0x34));
                                                                                                                            call(f_0027B9F0, 0x26D0BC, i32(frame.sp + 0x40), v83, i32(frame.sp + 0x58));
                                                                                                                        } else if (i32(i32(frame.sp + 0x60) + 4) != 0) {
                                                                                                                            if (i32(i32(frame.sp + 0x60) + 4) == 1) i32(frame.sp + 0x58) = -1;
                                                                                                                        } else {
                                                                                                                            i32(frame.sp + 0x58) = i32(i32(frame.sp + 0x60) + 0x20);
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
L26D0DC:
        i32(frame.sp + 0x5C) = i32(frame.sp + 0x5C) + 1;
    }
}
DECOMP_PORT(0026AF90, 0)
