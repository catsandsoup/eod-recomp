// Windows of a menu: what is in front, who hears a button.
// Names it looks up (settings, widgets, parts): dialog.
// State: 0x4A1AD4, 0x4A1B38, 0x4A1ACC, 0x4A1AD0, 0x3DC978, 0x3DC97C, 0x4A1AC8, 0x4A1AC0, 0x3D7410, 0x4A1AC4.
// Called by: widgets, ui_layout, widgets_more, widgets_events, town_places, town, career_pages, widgets_scroll, ui_loading.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/canvas.h"
#include "layout/menus.h"
#include "layout/widget.h"
#include "layout/window.h"
#include "layout/view.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012EB60(void), f_001326F8(void), f_0026A798(void), f_0026A9D0(void), f_002718F8(void);
void f_00271930(void), f_00273720(void), f_0027BB68(void), f_0027C2B8(void), f_0027D140(void), f_0027D240(void), f_0027D378(void);
void f_0027D5C8(void), f_0027DA08(void), f_0027DD48(void), f_0027DF08(void), f_0027E328(void), f_0027E418(void), f_0027E568(void);
void f_0027E628(void), f_0027E6E0(void), f_0027E798(void), f_0027E888(void), f_0027EB50(void), f_0027EC08(void), f_0027EC50(void);
void f_0027ED20(void), f_0027ED88(void), f_0027ED98(void), f_0027F3D8(void), f_0027F408(void), f_0027F438(void), f_0027F518(void);
void f_0027F568(void), f_0027F630(void), f_0027F680(void), f_0027F760(void), f_0027F790(void), f_0027F798(void), f_0027F830(void);
void f_0027FBF0(void), f_0027FBF8(void), f_0027FF10(void), f_00291160(void), f_00291208(void), f_00292388(void), f_00292398(void);
void f_00294798(void), f_002947A8(void), f_00294BC8(void), f_00294D40(void), f_00294D68(void), f_002979A8(void), f_00297A88(void);
void f_0029E5D8(void), f_0029E688(void), f_0029E6D0(void), f_002A0BA0(void), f_002A0BC8(void), f_002A0C50(void), f_0032EDA0(void);
void f_00331AB8(void), f_00331B20(void), f_00331DF0(void), f_00331E48(void), f_00335198(void), f_0033C4E8(void), f_0033C4F8(void);
void f_0033EC78(void), f_0033ED98(void), f_0033EE80(void), f_0033F258(void), f_0033F260(void), f_00342778(void), f_00347930(void);
void f_00347948(void), f_00348C40(void), f_00348CA8(void), f_00348CC8(void), f_00349078(void), f_00349288(void), f_003492A8(void);
void f_0034D5C0(void), f_0034D7D0(void), f_0034D8A0(void), f_0034D988(void), f_0034D9A8(void), f_0034DB70(void), f_0034DFE0(void);
void f_0034E120(void), f_0034E198(void), f_0034E530(void), f_0034E8D0(void), f_0034F468(void), f_0034F498(void), f_0034F670(void);
void f_0034F710(void), f_0034F760(void), f_0034F888(void), f_0034FC78(void), f_003A5FD0(void), f_003A6130(void), f_003A72D8(void);
void f_003A7E80(void);
}

using namespace decomp_lang;

// WindowFree
static void decomp_0027B8F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v2 = 0;
    int32_t v7 = 0x4A1AE8;
    for (;;) {
        v9 = v2 * 4;
        if (i32(v7) == self) break;
        v9 = v2 * 4 + 4;
        if (i32(v7 + 4) == self) break;
        v9 = v2 * 4 + 8;
        if (i32(v7 + 8) == self) break;
        v9 = v2 * 4 + 0xC;
        if (i32(v7 + 0xC) == self) break;
        v2 += 4;
        v7 += 0x10;
        if (v2 >= 0x10) return tail(frame, f_00331DF0, 0x411180 /* "Deleting unmanaged window" */, v2, v7);
    }
    if (self != 0) call(f_0027D140, 0x27B964, self, 3, v7);
    i32(v9 + 0x4A1AE8) = 0;
    return ret(v9 + 0x4A1AE8);
}
DECOMP_PORT(0027B8F8, kDiffNoResult)

// WindowHideGroupJump
static void decomp_0027B9B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    return tail(f_0027E888, self, b, x0);
}
DECOMP_PORT(0027B9B8, 0)

// WindowShowGroupJump
static void decomp_0027B9C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    return tail(f_0027E798, self, b, x0);
}
DECOMP_PORT(0027B9C0, 0)

// WindowEnableGroupJump
static void decomp_0027B9C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0027E6E0, self, b);
}
DECOMP_PORT(0027B9C8, 0)

// WindowDisableGroupJump
static void decomp_0027B9D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0027E628, self, b);
}
DECOMP_PORT(0027B9D0, 0)

// WindowMoveGroupJump
static void decomp_0027B9D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    return tail(f_0027E568, self, b, c, d);
}
DECOMP_PORT(0027B9D8, kDiffNoResult)

// WindowMenuUnfocusJump
static void decomp_0027B9E0(void) {
    const int32_t self = arg(0);
    return tail(f_0027ED88, self);
}
DECOMP_PORT(0027B9E0, 0)

// WindowMenuFocusFirstJump
static void decomp_0027B9E8(void) {
    const int32_t self = arg(0);
    return tail(f_0027ED98, self);
}
DECOMP_PORT(0027B9E8, 0)

// WindowAddWidgetJump
static void decomp_0027B9F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_0027E418, self, b, c);
}
DECOMP_PORT(0027B9F0, kDiffNoResult)

// WindowDrawFade
static void decomp_0027B9F8(void) {
    Frame frame(0x80);
    call(f_0034F760, 0x27BA08);
    call(f_0034DFE0, 0x27BA10, 8);
    call(f_0034DFE0, 0x27BA18, 4);
    call(f_0034D9A8, 0x27BA20, -1);
    i32(frame.sp + 0x10) = -1;
    i32(frame.sp + 0x50) = -1;
    f32(frame.sp + 0x1C) = 0.0f;
    f32(frame.sp + 0x18) = 0.0f;
    f32(frame.sp + 8) = 0.0f;
    i32(frame.sp + 0x30) = -1;
    f32(frame.sp + 0x3C) = 0.0f;
    f32(frame.sp + 0x38) = 0.0f;
    f32(frame.sp + 0x5C) = 0.0f;
    f32(frame.sp + 0x58) = 0.0f;
    Num r27 = to_float(ui_state::mouse_x());
    int32_t v36 = view::screen_width();
    Num r38 = to_float(view::screen_height());
    Num r40 = to_float(ui_state::mouse_y());
    f32(frame.sp) = r27;
    f32(frame.sp + 0x48) = 0.0f;
    Num r54 = r40 + r38 * 0.014285714f;
    f32(frame.sp + 4) = r40;
    Num r55 = to_float(0 - v36) * 0.0076923077f;
    f32(frame.sp + 0x28) = 0.0f;
    Num r56 = r27 + to_float(v36) * 0.0125f;
    f32(frame.sp + 0x68) = 0.0f;
    Num r57 = r38 * 0.005f;
    f32(frame.sp + 0x24) = r54;
    f32(frame.sp + 0x60) = r55;
    f32(frame.sp + 0x20) = r56;
    f32(frame.sp + 0x64) = r57;
    f32(frame.sp + 0x40) = r56 + r55;
    f32(frame.sp + 0x44) = r54 + r57;
    int32_t v63 = i16(0x4111A4);
    i32(frame.sp + 0x60) = i32(0x4111A0);
    i16(frame.sp + 0x64) = v63;
    call(f_0034DB70, 0x27BB4C, frame.sp, kKeep, frame.sp + 0x60, 3);
    call(f_0034F888, 0x27BB54);
    return ret(call(f_0034F710, 0x27BB5C));
}
DECOMP_PORT(0027B9F8, 0)

// WindowPump
static void decomp_0027BB68(void) {
    Frame frame(0x130);
    const int32_t d = arg(3);
    int32_t v14;
    int32_t v20;
    int32_t v31;
    int32_t v36;
    int32_t v87;
    int32_t v91;
    int32_t v92;
    int32_t v95;
    int32_t v100;
    int32_t v105;
    int32_t v113;
    int32_t v119;
    int32_t v120;
    int32_t v150;
    Num r156;
    Num r157;
    int32_t v201;
    int32_t v203;
    int32_t v204;
    int32_t v205;
    int32_t v206;
    int32_t v207;
    int32_t v208;
    int32_t v209;
    int32_t v210;
    int32_t v212;
    int32_t v215;
    int32_t v216;
    int32_t v219;
    int32_t v223;
    int32_t v227;
    int32_t v228;
    int32_t v230;
    int32_t v233;
    int32_t v234;
    int32_t v237;
    int32_t v248;
    int32_t v254;
    int32_t v257;
    int32_t v269;
    int32_t v272;
    int32_t v274;
    int32_t v275;
    Num r300;
    Num r305;
    Num r306;
    int32_t v349;
    int32_t v380;
    int32_t v381;
    int32_t v383;
    Num r396;
    Num r398;
    v14 = i32(0x4A1AC8);
    call(f_0026A9D0, 0x27BBA4, kKeep, kKeep, kKeep, d);
    v20 = i32(0x4A1AE0);
    if (v20 != 0) call_at(v20, 0x27BBBC);
    if (call(f_00331B20, 0x27BBC4, frame.sp) != 0) {
        v31 = i32(frame.sp + 8);
        ui_state::mouse_x() = i32(frame.sp + 4);
        ui_state::mouse_y() = v31;
        if (window::active() != 0) {
            v36 = i32(frame.sp);
            if ((uint32_t)v36 < (uint32_t)9) {
                if (v36 == 0) {
                    call(f_0027F680, 0x27BC58, window::active(), ui_state::mouse_x(), ui_state::mouse_y(), 0x4A0000);
                } else if (v36 == 1) {
                    call(f_0027F630, 0x27BC28, window::active(), ui_state::mouse_x(), ui_state::mouse_y(), 0x4A0000);
                } else if (v36 == 2) {
                    call(f_0027F568, 0x27BC70, window::active(), ui_state::mouse_x(), ui_state::mouse_y(), 0x4A0000);
                } else if (v36 == 3) {
                    call(f_0027F518, 0x27BC40, window::active(), ui_state::mouse_x(), ui_state::mouse_y(), 0x4A0000);
                } else if (v36 == 6) {
                    call(f_0027F408, 0x27BCA0, window::active(), ui_state::mouse_x(), ui_state::mouse_y(), 0x4A0000);
                } else if (v36 == 7) {
                    call(f_0027F3D8, 0x27BCB8, window::active(), ui_state::mouse_x(), ui_state::mouse_y(), 0x4A0000);
                } else if (v36 == 8) call(f_0027F438, 0x27BC88, window::active(), ui_state::mouse_x(), ui_state::mouse_y(), 0x4A0000);
            }
        }
    }
    v87 = call(f_0033C4E8, 0x27BCC0);
    v91 = window::active();
    if (v87 != 0) {
        v92 = call(f_0033C4F8, 0x27BCD0);
        v95 = window::active();
        if (v95 == 0) {
            v100 = i32(0x4A1AC8);
            goto L27BD10;
        }
        call(f_0027D240, 0x27BCE4, v95, v92);
        v91 = window::active();
    }
    v100 = i32(0x4A1AC8);
    if (v91 != 0) {
        call(f_00335198, 0x27BCF8);
        v105 = window::active();
        v100 = i32(0x4A1AC8);
        if (v105 != 0) {
            call(f_0027EB50, 0x27BD0C, v105);
            v100 = i32(0x4A1AC8);
        }
    }
L27BD10:
    if (v14 == v100) {
        v100 = window::is_ending();
        if (v100 == 0) {
            v113 = 0x4A1AE8;
            v119 = 0xF;
            for (;;) {
                v120 = i32(v113);
                if (v120 == 0) {
                    --v119;
                } else {
                    --v119;
                    if (i32(v120 + 0x4F0) == 2) {
                        call(f_0034D5C0, 0x27BD70);
                        call(f_0034D8A0, 0x27BD84, 0, 0, view::screen_width(), view::screen_height());
                        call(f_0034D988, 0x27BD8C, 2);
                        call(f_00297A88, 0x27BD94, frame.sp + 0x20);
                        call(f_0034E530, 0x27BDB8, Num(1.0f), Num(1000.0f), Num(1.4398968f));
                        v150 = window::active();
                        i32(frame.sp + 0x58) = 0;
                        r156 = to_float(i32(v150 + 0x458));
                        r157 = -to_float(i32(v150 + 0x454));
                        f32(frame.sp + 0x54) = r156;
                        f32(frame.sp + 0x50) = r157;
                        f32(frame.sp + 0x60) = r157 * f32(frame.sp + 0x20) + r156 * f32(frame.sp + 0x2C) + 0.0f * f32(frame.sp + 0x38);
                        f32(frame.sp + 0x64) = r157 * f32(frame.sp + 0x24) + r156 * f32(frame.sp + 0x30) + 0.0f * f32(frame.sp + 0x3C);
                        f32(frame.sp + 0x68) = f32(frame.sp + 0x50) * f32(frame.sp + 0x28) + f32(frame.sp + 0x54) * f32(frame.sp + 0x34) + f32(frame.sp + 0x58) * f32(frame.sp + 0x40);
                        f32(frame.sp + 0x44) = f32(frame.sp + 0x44) + f32(frame.sp + 0x60);
                        f32(frame.sp + 0x48) = f32(frame.sp + 0x48) + f32(frame.sp + 0x64);
                        f32(frame.sp + 0x4C) = f32(frame.sp + 0x4C) + f32(frame.sp + 0x68);
                        call(f_0034D7D0, 0x27BE74, frame.sp + 0x20);
                        call(f_0027DA08, 0x27BE7C, i32(v113));
                        call(f_0034FC78, 0x27BE84);
                    }
                }
                v113 += 4;
                if (v119 < 0) {
                    v100 = window::is_ending();
                    if (v100 != 0) break;
                    v201 = view::screen_width();
                    v203 = view::screen_height();
                    v204 = 0x4A1B24;
                    v205 = 0;
                    v206 = 0;
                    v207 = 0;
                    v208 = 0xF;
                    for (;;) {
                        v209 = i32(v204);
                        if (v209 == 0) {
                            v223 = i32(v204 - 4);
                        } else {
                            v210 = i32(v209 + 0x454);
                            v212 = i32(v209 + 0x458);
                            v215 = v212 + i32(v209 + 0x460);
                            v216 = v210 + i32(v209 + 0x45C);
                            if (v210 >= v201) {
                                v219 = v201 < v210;
                                if (v212 < v203) goto L27BF1C;
                                v219 = v201 < v210;
                                if (v206 < v216) goto L27BF1C;
                                if (v207 >= v215) {
                                    v223 = i32(v204 - 4);
                                    goto L27BF40;
                                }
                            }
                            v219 = v201 < v210;
L27BF1C:
                            v201 = v219 == 0 ? v210 : v201;
                            v203 = v203 >= v212 ? v212 : v203;
                            v206 = v216 >= v206 ? v216 : v206;
                            v207 = v215 >= v207 ? v215 : v207;
                            v205 = v208;
                            v223 = i32(v204 - 4);
                        }
L27BF40:
                        v227 = v208 - 1;
                        if (v223 != 0) {
                            v228 = i32(v223 + 0x454);
                            v230 = i32(v223 + 0x458);
                            v233 = v230 + i32(v223 + 0x460);
                            v234 = v228 + i32(v223 + 0x45C);
                            if (v228 >= v201) {
                                v237 = v201 < v228;
                                if (v230 < v203) goto L27BF90;
                                v237 = v201 < v228;
                                if (v206 < v234) goto L27BF90;
                                if (v207 >= v233) {
                                    v208 -= 2;
                                    goto L27BFB4;
                                }
                            }
                            v237 = v201 < v228;
L27BF90:
                            v201 = v237 == 0 ? v228 : v201;
                            v203 = v203 >= v230 ? v230 : v203;
                            v206 = v234 >= v206 ? v234 : v206;
                            v207 = v233 >= v207 ? v233 : v207;
                            v205 = v227;
                        }
                        v208 -= 2;
L27BFB4:
                        v204 -= 8;
                        if (v208 < 0) {
                            call(f_0034D5C0, 0x27BFC4);
                            v248 = i32(0x4A1ADC);
                            if (v248 != 0) call_at(v248, 0x27BFDC);
                            v254 = v205;
                            v257 = 0;
                            call(f_0027FBF8, 0x27BFFC, Num(0.0f), Num(0.0f), Num(1.0f));
                            if (v254 < 0x10) {
                                v269 = v254 * 4 + 0x4A1AE8;
                                for (;;) {
                                    v272 = i32(v269);
                                    if (v272 != 0) {
                                        v274 = i32(v272 + 0x4F0);
                                        if (v274 != 1 && v274 != 3) {
                                            ++v254;
                                            goto L27C154;
                                        }
                                        v275 = view::screen_width();
                                        if (v257 == 0) {
                                            v257 = 1;
                                            call(f_0034D8A0, 0x27C05C, 0, 0, v275, view::screen_height());
                                            call(f_0034D988, 0x27C064, 2);
                                        }
                                        call(f_00297A88, 0x27C06C, frame.sp + 0x20);
                                        call(f_0034E530, 0x27C090, Num(1.0f), Num(1000.0f), Num(1.4398968f));
                                        r300 = f32(v272 + 0x454);
                                        i32(frame.sp + 0x58) = 0;
                                        r305 = to_float(i32(v272 + 0x458));
                                        r306 = -to_float(bits_of(r300));
                                        f32(frame.sp + 0x54) = r305;
                                        f32(frame.sp + 0x50) = r306;
                                        f32(frame.sp + 0x70) = r306 * f32(frame.sp + 0x20) + r305 * f32(frame.sp + 0x2C) + 0.0f * f32(frame.sp + 0x38);
                                        f32(frame.sp + 0x74) = r306 * f32(frame.sp + 0x24) + r305 * f32(frame.sp + 0x30) + 0.0f * f32(frame.sp + 0x3C);
                                        f32(frame.sp + 0x78) = f32(frame.sp + 0x50) * f32(frame.sp + 0x28) + f32(frame.sp + 0x54) * f32(frame.sp + 0x34) + f32(frame.sp + 0x58) * f32(frame.sp + 0x40);
                                        f32(frame.sp + 0x44) = f32(frame.sp + 0x44) + f32(frame.sp + 0x70);
                                        f32(frame.sp + 0x48) = f32(frame.sp + 0x48) + f32(frame.sp + 0x74);
                                        f32(frame.sp + 0x4C) = f32(frame.sp + 0x4C) + f32(frame.sp + 0x78);
                                        call(f_0034D7D0, 0x27C148, frame.sp + 0x20);
                                        call(f_0027DA08, 0x27C150, v272);
                                    }
                                    ++v254;
L27C154:
                                    v269 += 4;
                                    if (v254 >= 0x10) break;
                                }
                            }
                            if (i32(0x3D7410) != 0 || i32(0x3D740C) != 0) {
                                v349 = view::screen_width();
                                if (v257 == 0) {
                                    call(f_0034D8A0, 0x27C194, 0, 0, v349, view::screen_height());
                                    call(f_0034D988, 0x27C19C, 2);
                                }
                                call(f_0034E530, 0x27C1C0, Num(1.0f), Num(1000.0f), Num(1.4398968f));
                                call(f_00297A88, 0x27C1CC, frame.sp + 0x20);
                                call(f_0034D7D0, 0x27C1D4, frame.sp + 0x20);
                                v380 = view::screen_width();
                                v381 = i32(0x3D7410);
                                v383 = view::screen_height();
                                r396 = to_float(ui_state::mouse_x() - ((v380 + (int32_t)((uint32_t)v380 >> 0x1F)) >> 1));
                                r398 = to_float(((v383 + (int32_t)((uint32_t)v383 >> 0x1F)) >> 1) - ui_state::mouse_y());
                                if (v381 == 0) {
                                    call(f_003492A8, 0x27C25C, i32(0x3D740C), 0, r396, r398, Num(0.0f));
                                } else {
                                    call(f_003492A8, 0x27C240, v381, 0, r396, r398, Num(0.0f));
                                }
                            }
                            if (call(f_0026A798, 0x27C264) == 0) call(f_0034E8D0, 0x27C274, 1);
                            call(f_0034FC78, 0x27C27C);
                            v100 = call(f_0033EC78, 0x27C284);
                            return ret(v100);
                        }
                    }
                }
            }
        }
    }
    return ret(v100);
}
DECOMP_PORT(0027BB68, kDiffNoResult)

// WindowDrawFrame
static void decomp_0027C2B8(void) {
    Frame frame(0x70);
    int32_t v5 = window::active();
    if (v5 != 0) {
        int32_t v7 = i32(v5 + 0x4F0);
        v5 = 3;
        if (v7 == 1 || v7 == 3) {
            call(f_0034D5C0, 0x27C2F4);
            int32_t v15 = i32(0x4A1ADC);
            if (v15 != 0) call_at(v15, 0x27C30C);
            call(f_0034D8A0, 0x27C328, 0, 0, view::screen_width(), view::screen_height());
            call(f_0034D988, 0x27C330, 2);
            call(f_00297A88, 0x27C338, frame.sp);
            call(f_0034E530, 0x27C35C, Num(1.0f), Num(1000.0f), Num(1.4398968f));
            i32(frame.sp + 0x38) = 0;
            int32_t v48 = window::active();
            Num r50 = f32(frame.sp + 0x38);
            Num r56 = to_float(window::top(v48));
            Num r59 = -to_float(window::left(v48));
            f32(frame.sp + 0x34) = r56;
            f32(frame.sp + 0x40) = r59 * f32(frame.sp) + r56 * f32(frame.sp + 0xC) + r50 * f32(frame.sp + 0x18);
            f32(frame.sp + 0x30) = r59;
            f32(frame.sp + 0x44) = r59 * f32(frame.sp + 4) + r56 * f32(frame.sp + 0x10) + r50 * f32(frame.sp + 0x1C);
            f32(frame.sp + 0x48) = f32(frame.sp + 0x30) * f32(frame.sp + 8) + f32(frame.sp + 0x34) * f32(frame.sp + 0x14) + f32(frame.sp + 0x38) * f32(frame.sp + 0x20);
            f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x40);
            f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x44);
            f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x48);
            call(f_0034D7D0, 0x27C424, frame.sp);
            int32_t v90 = window::active();
            if (v90 != 0) call(f_0027DA08, 0x27C438, v90);
            if (call(f_0026A798, 0x27C440) == 0) call(f_0034E8D0, 0x27C450, 1);
            v5 = call(f_0034FC78, 0x27C458);
        }
    }
    return ret(v5);
}
DECOMP_PORT(0027C2B8, kDiffNoResult)

// WindowAnimateFrame
static void decomp_0027C468(void) {
    Frame frame(0x20);
    call(f_0029E688, 0x27C478);
    int32_t v8 = window::active();
    if (v8 != 0) {
        if (!(ui_state::motion_share() < 1.0f)) {
            call(f_0027F760, 0x27C4C8, v8, 2, 0x4A1B30, Num(1.0f));
        } else {
            call(f_0027F760, 0x27C4B4, v8, 1, 0x4A1B30, Num(ui_state::motion_share()));
        }
    }
    Num r28 = call_f(f_002718F8, 0x27C4D0);
    ui_state::motion_share() = ui_state::motion_share() + r28 * ui_state::motion_speed();
    call(f_0027C2B8, 0x27C4F0);
    call(f_0033EC78, 0x27C4F8);
    return tail(frame, f_0026A9D0);
}
DECOMP_PORT(0027C468, 0)

// WindowRun
static void decomp_0027C508(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v50;
    i32(0x4A1AC8) = i32(0x4A1AC8) + 1;
    int32_t v23 = -1;
    if (call(f_0032EDA0, 0x27C554) == 0) {
        if (window::is_overlay(self) == 0) {
            call(f_0029E5D8, 0x27C580);
        } else {
            call(f_00271930, 0x27C570, 1);
        }
        i32(0x4A1B28) = 1;
        call(f_00331AB8, 0x27C5A4, 0x4A1ACC, 0x4A1AD0, frame.sp);
        if (window::is_overlay(self) != 0 && window::active() != 0) {
            call(f_0027DF08, 0x27C5C4);
            v50 = window::active();
        } else {
            v50 = window::active();
        }
        i32(0x4A1B30) = 0;
        window::active() = self;
        i32(0x4A1B34) = 0;
        call(f_002A0C50, 0x27C5EC);
        call(f_0027F830, 0x27C5F4, self);
        call(f_0027F760, 0x27C608, self, 0, 0x4A1B30, Num(0.0f));
        call(f_0012EB60, 0x27C610);
        window::is_ending() = 0;
        if (v50 != 0) window::result() = 0;
        i32(0x3D7410) = 0;
        call(f_0027F438, 0x27C65C, window::active(), ui_state::mouse_x(), ui_state::mouse_y());
        call(f_0026A9D0, 0x27C664);
        call(f_0026A9D0, 0x27C66C);
        ui_state::motion_speed() = 1.0f / max(0.01f, f32(0x4A1B30));
        i32(0x4A1B38) = 0;
        if (window::is_ending() == 0) {
            for (;;) {
                call(f_0029E688, 0x27C6C0);
                int32_t v109 = window::active();
                if (v109 != 0) {
                    int32_t v110 = window::pump_function(v109);
                    if (v110 != 0) call_at(v110, 0x27C6E0);
                    int32_t v117 = window::active();
                    if (!(ui_state::motion_share() < 1.0f)) {
                        call(f_0027F760, 0x27C720, v117, 2, 0x4A1B30, Num(1.0f));
                    } else {
                        call(f_0027F760, 0x27C704, v117, 1, 0x4A1B30, Num(ui_state::motion_share()));
                    }
                }
                if (ui_state::motion_share() < 0.65f) {
                    for (;;) {
                        if (call(f_0033C4E8, 0x27C750) == 0) break;
                        call(f_0033C4F8, 0x27C748);
                    }
                }
                call(f_0027BB68, 0x27C760);
                Num r145 = call_f(f_002718F8, 0x27C768);
                ui_state::motion_share() = ui_state::motion_share() + r145 * ui_state::motion_speed();
                int32_t v150 = call(f_0032EDA0, 0x27C784);
                int32_t v154 = window::is_ending();
                if (v150 != 0) {
                    window::result() = -1;
                    break;
                }
                if (v154 != 0) break;
            }
        }
        call(f_0032EDA0, 0x27C79C);
        ui_state::motion_share() = 1.0f;
        call(f_0027F760, 0x27C7C4, self, 0, 0x4A1B30, Num(0.0f));
        Num r173 = f32(0x4A1B34);
        for (;;) {
            ui_state::motion_share() = max(ui_state::motion_share(), 0.0f);
            if (call(f_0032EDA0, 0x27C87C) != 0) {
                window::result() = -1;
                break;
            }
            if (0.0f < f32(0x4A1B34)) {
                call(f_0029E688, 0x27C808);
                int32_t v191 = window::active();
                if (v191 != 0) call(f_0027F760, 0x27C824, v191, 3, 0x4A1B30, Num(ui_state::motion_share()));
            }
            call(f_0027C2B8, 0x27C82C);
            call(f_0033EC78, 0x27C834);
            if (ui_state::motion_share() == 0.0f) break;
            Num r208 = call_f(f_002718F8, 0x27C850);
            ui_state::motion_share() = ui_state::motion_share() - r208 * (1.0f / max(0.01f, r173));
            call(f_0026A9D0, 0x27C868);
        }
        call(f_0027DF08, 0x27C890);
        window::is_ending() = 0;
        call(f_0027F798, 0x27C89C, self);
        window::active() = v50;
        i32(0x3D7410) = 0;
        if (v50 != 0) {
            call(f_0027F438, 0x27C8C4, v50, ui_state::mouse_x(), ui_state::mouse_y());
            if (window::is_overlay(self) == 0) call(f_0027F790, 0x27C8D8);
        }
        call(f_002A0BC8, 0x27C8E0);
        if (window::is_overlay(self) == 0) call(f_0029E6D0, 0x27C8F4);
        v23 = window::result();
    }
    return ret(v23);
}
DECOMP_PORT(0027C508, 0)

// WindowShowOnce
static void decomp_0027C938(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0027F830, 0x27C954, self);
    call(f_0027D5C8, 0x27C960, self, b);
    return tail(frame, f_0027F798, self);
}
DECOMP_PORT(0027C938, 0)

// WindowFocusByIdJump
static void decomp_0027C978(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0027E328, self, b);
}
DECOMP_PORT(0027C978, 0)

// WindowInit
static void decomp_0027C980(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    int32_t v46;
    int32_t v52;
    int32_t v54;
    int32_t v57;
    int32_t v58;
    uint64_t v60;
    uint64_t v61;
    uint64_t v62;
    uint64_t v64;
    uint64_t v65;
    uint64_t v67;
    uint64_t v68;
    uint64_t v69;
    uint64_t v71;
    uint64_t v72;
    uint64_t v74;
    uint64_t v75;
    uint64_t v76;
    uint64_t v78;
    uint64_t v79;
    uint64_t v81;
    uint64_t v82;
    uint64_t v83;
    uint64_t v85;
    uint64_t v86;
    uint64_t v88;
    uint64_t v89;
    uint64_t v90;
    uint64_t v92;
    uint64_t v93;
    uint64_t v95;
    uint64_t v96;
    uint64_t v97;
    uint64_t v99;
    uint64_t v100;
    uint64_t v102;
    uint64_t v103;
    uint64_t v104;
    uint64_t v106;
    uint64_t v107;
    uint64_t v109;
    uint64_t v110;
    uint64_t v111;
    uint64_t v113;
    uint64_t v114;
    uint64_t v116;
    uint64_t v117;
    uint64_t v118;
    uint64_t v120;
    uint64_t v121;
    uint64_t v123;
    uint64_t v124;
    uint64_t v125;
    uint64_t v127;
    uint64_t v128;
    uint64_t v130;
    uint64_t v131;
    uint64_t v132;
    uint64_t v134;
    uint64_t v135;
    uint64_t v137;
    uint64_t v138;
    uint64_t v139;
    uint64_t v141;
    uint64_t v142;
    uint64_t v144;
    uint64_t v145;
    uint64_t v146;
    uint64_t v148;
    uint64_t v149;
    uint64_t v151;
    uint64_t v152;
    uint64_t v153;
    uint64_t v155;
    uint64_t v156;
    window::kind(self) = g;
    window::left(self) = c;
    i32(self + 0x46C) = 1;
    window::widget_count(self) = 0;
    window::pump_function(self) = 0;
    window::open_function(self) = 0;
    window::close_function(self) = 0;
    window::fade(self) = 0;
    window::fade_function(self) = 0;
    window::hovered(self) = 0;
    window::held(self) = 0;
    window::focused(self) = 0;
    window::disabled_groups(self) = 0;
    window::hidden_groups(self) = 0;
    window::top(self) = d;
    window::width(self) = e;
    window::height(self) = f;
    call(f_0033ED98, 0x27C9FC, self + 0xC, 4, 4);
    window::is_overlay(self) = 0;
    window::art(self) = 0;
    window::picture(self) = 0;
    window::still_picture(self) = 0;
    if (b != 0 && i8(b) != 0) {
        if (call(f_003A7E80, 0x27CA28, b, 0x4111D8 /* ".img" */) == 0) {
            if (call(f_003A72D8, 0x27CA70, b, 0x411200 /* "dialog" */) == 0) window::is_overlay(self) = 1;
        } else {
            if (call(f_001326F8, 0x27CA38, b) == 0) {
                call(f_00331E48, 0x27CA5C, 0x4111E0 /* "UI: missing background %s" */, b);
                v46 = self + 0x4EC;
                goto L27CA7C;
            }
            window::still_picture(self) = call(f_00349078, 0x27CA48, b);
        }
    }
    v46 = self + 0x4EC;
L27CA7C:
    v52 = 0x1F;
    for (;;) {
        i32(v46) = 0;
        v52 -= 0x10;
        i32(v46 - 4) = 0;
        i32(v46 - 8) = 0;
        i32(v46 - 0xC) = 0;
        i32(v46 - 0x10) = 0;
        i32(v46 - 0x14) = 0;
        i32(v46 - 0x18) = 0;
        i32(v46 - 0x1C) = 0;
        i32(v46 - 0x20) = 0;
        i32(v46 - 0x24) = 0;
        i32(v46 - 0x28) = 0;
        i32(v46 - 0x2C) = 0;
        i32(v46 - 0x30) = 0;
        i32(v46 - 0x34) = 0;
        i32(v46 - 0x38) = 0;
        i32(v46 - 0x3C) = 0;
        v46 -= 0x40;
        if (v52 < 0) {
            window::item_count(self) = 0;
            window::item(self) = -1;
            v54 = call(f_002947A8, 0x27CADC);
            v57 = self + 0x700;
            v58 = 0x1B;
            for (;;) {
                v60 = u64(v54 + 8);
                v61 = u64(v54 + 0x10);
                v62 = u64(v54 + 0x18);
                u64(v57) = u64(v54);
                u64(v57 + 8) = v60;
                u64(v57 + 0x10) = v61;
                u64(v57 + 0x18) = v62;
                v64 = u64(v54 + 0x28);
                v65 = u64(v54 + 0x30);
                u64(v57 + 0x20) = u64(v54 + 0x20);
                u64(v57 + 0x28) = v64;
                u64(v57 + 0x30) = v65;
                v58 -= 0xE;
                v67 = u64(v54 + 8);
                v68 = u64(v54 + 0x10);
                v69 = u64(v54 + 0x18);
                u64(v57 + 0x38) = u64(v54);
                u64(v57 + 0x40) = v67;
                u64(v57 + 0x48) = v68;
                u64(v57 + 0x50) = v69;
                v71 = u64(v54 + 0x28);
                v72 = u64(v54 + 0x30);
                u64(v57 + 0x58) = u64(v54 + 0x20);
                u64(v57 + 0x60) = v71;
                u64(v57 + 0x68) = v72;
                v74 = u64(v54 + 8);
                v75 = u64(v54 + 0x10);
                v76 = u64(v54 + 0x18);
                u64(v57 + 0x70) = u64(v54);
                u64(v57 + 0x78) = v74;
                u64(v57 + 0x80) = v75;
                u64(v57 + 0x88) = v76;
                v78 = u64(v54 + 0x28);
                v79 = u64(v54 + 0x30);
                u64(v57 + 0x90) = u64(v54 + 0x20);
                u64(v57 + 0x98) = v78;
                u64(v57 + 0xA0) = v79;
                v81 = u64(v54 + 8);
                v82 = u64(v54 + 0x10);
                v83 = u64(v54 + 0x18);
                u64(v57 + 0xA8) = u64(v54);
                u64(v57 + 0xB0) = v81;
                u64(v57 + 0xB8) = v82;
                u64(v57 + 0xC0) = v83;
                v85 = u64(v54 + 0x28);
                v86 = u64(v54 + 0x30);
                u64(v57 + 0xC8) = u64(v54 + 0x20);
                u64(v57 + 0xD0) = v85;
                u64(v57 + 0xD8) = v86;
                v88 = u64(v54 + 8);
                v89 = u64(v54 + 0x10);
                v90 = u64(v54 + 0x18);
                u64(v57 + 0xE0) = u64(v54);
                u64(v57 + 0xE8) = v88;
                u64(v57 + 0xF0) = v89;
                u64(v57 + 0xF8) = v90;
                v92 = u64(v54 + 0x28);
                v93 = u64(v54 + 0x30);
                u64(v57 + 0x100) = u64(v54 + 0x20);
                u64(v57 + 0x108) = v92;
                u64(v57 + 0x110) = v93;
                v95 = u64(v54 + 8);
                v96 = u64(v54 + 0x10);
                v97 = u64(v54 + 0x18);
                u64(v57 + 0x118) = u64(v54);
                u64(v57 + 0x120) = v95;
                u64(v57 + 0x128) = v96;
                u64(v57 + 0x130) = v97;
                v99 = u64(v54 + 0x28);
                v100 = u64(v54 + 0x30);
                u64(v57 + 0x138) = u64(v54 + 0x20);
                u64(v57 + 0x140) = v99;
                u64(v57 + 0x148) = v100;
                v102 = u64(v54 + 8);
                v103 = u64(v54 + 0x10);
                v104 = u64(v54 + 0x18);
                u64(v57 + 0x150) = u64(v54);
                u64(v57 + 0x158) = v102;
                u64(v57 + 0x160) = v103;
                u64(v57 + 0x168) = v104;
                v106 = u64(v54 + 0x28);
                v107 = u64(v54 + 0x30);
                u64(v57 + 0x170) = u64(v54 + 0x20);
                u64(v57 + 0x178) = v106;
                u64(v57 + 0x180) = v107;
                v109 = u64(v54 + 8);
                v110 = u64(v54 + 0x10);
                v111 = u64(v54 + 0x18);
                u64(v57 + 0x188) = u64(v54);
                u64(v57 + 0x190) = v109;
                u64(v57 + 0x198) = v110;
                u64(v57 + 0x1A0) = v111;
                v113 = u64(v54 + 0x28);
                v114 = u64(v54 + 0x30);
                u64(v57 + 0x1A8) = u64(v54 + 0x20);
                u64(v57 + 0x1B0) = v113;
                u64(v57 + 0x1B8) = v114;
                v116 = u64(v54 + 8);
                v117 = u64(v54 + 0x10);
                v118 = u64(v54 + 0x18);
                u64(v57 + 0x1C0) = u64(v54);
                u64(v57 + 0x1C8) = v116;
                u64(v57 + 0x1D0) = v117;
                u64(v57 + 0x1D8) = v118;
                v120 = u64(v54 + 0x28);
                v121 = u64(v54 + 0x30);
                u64(v57 + 0x1E0) = u64(v54 + 0x20);
                u64(v57 + 0x1E8) = v120;
                u64(v57 + 0x1F0) = v121;
                v123 = u64(v54 + 8);
                v124 = u64(v54 + 0x10);
                v125 = u64(v54 + 0x18);
                u64(v57 + 0x1F8) = u64(v54);
                u64(v57 + 0x200) = v123;
                u64(v57 + 0x208) = v124;
                u64(v57 + 0x210) = v125;
                v127 = u64(v54 + 0x28);
                v128 = u64(v54 + 0x30);
                u64(v57 + 0x218) = u64(v54 + 0x20);
                u64(v57 + 0x220) = v127;
                u64(v57 + 0x228) = v128;
                v130 = u64(v54 + 8);
                v131 = u64(v54 + 0x10);
                v132 = u64(v54 + 0x18);
                u64(v57 + 0x230) = u64(v54);
                u64(v57 + 0x238) = v130;
                u64(v57 + 0x240) = v131;
                u64(v57 + 0x248) = v132;
                v134 = u64(v54 + 0x28);
                v135 = u64(v54 + 0x30);
                u64(v57 + 0x250) = u64(v54 + 0x20);
                u64(v57 + 0x258) = v134;
                u64(v57 + 0x260) = v135;
                v137 = u64(v54 + 8);
                v138 = u64(v54 + 0x10);
                v139 = u64(v54 + 0x18);
                u64(v57 + 0x268) = u64(v54);
                u64(v57 + 0x270) = v137;
                u64(v57 + 0x278) = v138;
                u64(v57 + 0x280) = v139;
                v141 = u64(v54 + 0x28);
                v142 = u64(v54 + 0x30);
                u64(v57 + 0x288) = u64(v54 + 0x20);
                u64(v57 + 0x290) = v141;
                u64(v57 + 0x298) = v142;
                v144 = u64(v54 + 8);
                v145 = u64(v54 + 0x10);
                v146 = u64(v54 + 0x18);
                u64(v57 + 0x2A0) = u64(v54);
                u64(v57 + 0x2A8) = v144;
                u64(v57 + 0x2B0) = v145;
                u64(v57 + 0x2B8) = v146;
                v148 = u64(v54 + 0x28);
                v149 = u64(v54 + 0x30);
                u64(v57 + 0x2C0) = u64(v54 + 0x20);
                u64(v57 + 0x2C8) = v148;
                u64(v57 + 0x2D0) = v149;
                v151 = u64(v54 + 8);
                v152 = u64(v54 + 0x10);
                v153 = u64(v54 + 0x18);
                u64(v57 + 0x2D8) = u64(v54);
                u64(v57 + 0x2E0) = v151;
                u64(v57 + 0x2E8) = v152;
                u64(v57 + 0x2F0) = v153;
                v155 = u64(v54 + 0x28);
                v156 = u64(v54 + 0x30);
                u64(v57 + 0x2F8) = u64(v54 + 0x20);
                u64(v57 + 0x300) = v155;
                u64(v57 + 0x308) = v156;
                v57 += 0x310;
                if (v58 < 0) {
                    call(f_00294BC8, 0x27D11C, v54);
                    return ret(self);
                }
            }
        }
    }
}
DECOMP_PORT(0027C980, 0)

// WindowDestroy
static void decomp_0027D140(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v36;
    int32_t v15;
    int32_t v11 = window::widget_count(self) - 1;
    if (v11 < 0) {
        v15 = self + 0xC;
    } else {
        v15 = self + 0xC;
        int32_t v16 = v11 * 4;
        for (;;) {
            int32_t v18 = i32(self + v16 + 0x30);
            if (v18 == 0) {
                --v11;
            } else {
                call_at(i32(i32(v18 + 0x248) + 8), 0x27D1A0, v18, 3);
                --v11;
            }
            v16 = v11 * 4;
            if (v11 < 0) break;
        }
    }
    int32_t v27 = call(f_0033EE80, 0x27D1C0, v15);
    int32_t v30 = window::art(self);
    if (v30 == 0) {
        v33 = window::picture(self);
    } else {
        v27 = call(f_00347930, 0x27D1D4, v30);
        v33 = window::picture(self);
    }
    if (v33 == 0) {
        v36 = window::still_picture(self);
    } else {
        v27 = call(f_0033F258, 0x27D1E8, v33);
        v36 = window::still_picture(self);
    }
    if (v36 != 0) v27 = call(f_00349288, 0x27D1FC, v36);
    if ((b & 1) == 0) return ret(v27);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0027D140, kDiffNoResult)

// WindowKeyDown
static void decomp_0027D240(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v2;
    int32_t v34;
    int32_t v37;
    int32_t v12;
    int32_t v13;
    int32_t v45;
    int32_t v31;
    v2 = 0x4A0000;
    i32(0x4A1AD8) = 0;
    v12 = b & 0xFFFF;
    if (window::held(self) == 0) {
        v13 = window::focused(self);
        if (v13 == 0) {
            v31 = window::widget_count(self);
        } else {
            v2 = call_at(i32(i32(v13 + 0x248) + 0x60), 0x27D28C, v13, v12);
            if (v2 != 0) return tail(frame, f_0027DD48, kKeep, v12);
            v31 = window::widget_count(self);
        }
        v32 = 0;
        if (v31 > 0) {
            v34 = v32 * 4;
            for (;;) {
                v37 = i32(self + v34 + 0x30);
                if (v37 == window::focused(self)) {
                    ++v32;
                } else {
                    if (i32(v37 + 0x1C) != 0 || 0.0f <= f32(v37 + 0x28)) {
                        v45 = i32(self + v34 + 0x30);
                        if (i32(v45 + 0x20) == 0) {
                            ++v32;
                            goto L27D350;
                        }
                        if (call_at(i32(i32(v45 + 0x248) + 0x60), 0x27D340, v45, v12, v31) != 0) {
                            v2 = call(f_0027DD48, 0x27D2C0, kKeep, v12);
                            break;
                        }
                        v31 = window::widget_count(self);
                    }
                    ++v32;
                }
L27D350:
                v2 = v32 < v31;
                if (v2 == 0) break;
                v34 = v32 * 4;
            }
        }
    }
    return ret(v2);
}
DECOMP_PORT(0027D240, kDiffNoResult)

// WindowMenuStep
static void decomp_0027D378(void) {
    int32_t v68 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10;
    int32_t v17;
    int32_t v46;
    int32_t v55;
    int32_t v4 = window::item_count(self);
    if (v4 > 0) {
        int32_t v6 = -1;
        int32_t i = 0;
        if (v4 <= 0) {
            v10 = self + 0x504;
            v17 = v6;
        } else {
            int32_t v8 = window::item(self);
            v10 = self + 0x504;
            int32_t v11 = i * 8;
            for (;;) {
                v6 = v8 == i32(self + v11 + 0x500) ? i : v6;
                ++i;
                v11 = i * 8;
                if (i >= v4) {
                    v17 = v6;
                    break;
                }
            }
        }
        int32_t v20 = 0x186A0;
        int32_t v22 = 0;
        int32_t v23 = i32(v10 + v17 * 8);
        int32_t v24 = i32(v23 + 4);
        int32_t v25 = i32(v23);
        if (v4 > 0) {
            int32_t v28 = v10;
            for (;;) {
                if (v22 == v6) {
                    ++v22;
                } else {
                    int32_t v31 = i32(v28);
                    if (i32(v31 + 0x1C) == 0 && !(0.0f <= f32(v31 + 0x28))) {
                        ++v22;
                    } else {
                        int32_t v37 = i32(v28);
                        if (i32(v37 + 0x20) == 0) {
                            ++v22;
                        } else {
                            int32_t v41 = v24 - i32(v37 + 4);
                            int32_t v42 = v25 - i32(v37);
                            if (b == 0) {
                                if (c == 0) {
                                    v46 = v41 < 0xB;
                                } else {
                                    v46 = 0 - v41 < 0xB;
                                }
                            } else if (c == 0) {
                                v46 = v42 < 0xB;
                            } else {
                                v46 = 0 - v42 < 0xB;
                            }
                            if (v46 != 0) {
                                ++v22;
                            } else {
                                if (b == 0) {
                                    int32_t v56 = v42;
                                    if (v42 < 0) v56 = 0 - v56;
                                    int32_t v62 = (-1 >= v56 - 0xA ? 0 : v56 - 0xA) * 0x12C;
                                    if (c == 0) {
                                        v55 = v41 + v62;
                                    } else {
                                        v55 = v62 - v41;
                                    }
                                } else {
                                    int32_t v48 = v41;
                                    if (v41 < 0) v48 = 0 - v48;
                                    int32_t v54 = (-1 >= v48 - 0xA ? 0 : v48 - 0xA) * 0x12C;
                                    if (c == 0) {
                                        v55 = v42 + v54;
                                    } else {
                                        v55 = v54 - v42;
                                    }
                                }
                                int32_t v63 = v55;
                                if (v63 >= v20) {
                                    ++v22;
                                } else {
                                    v20 = v63;
                                    v17 = v22;
                                    ++v22;
                                }
                            }
                        }
                    }
                }
                v28 += 8;
                if (v22 >= v4) break;
            }
        }
        v68 = v17 * 8;
        if (v17 != -1) {
            v68 = self + v68;
            window::item(self) = i32(v68 + 0x500);
        }
    }
    return ret(v68);
}
DECOMP_PORT(0027D378, kDiffNoResult)

// WindowMenuNext
static void decomp_0027D550(void) {
    const int32_t self = arg(0);
    return tail(f_0027D378, self, 1, 0);
}
DECOMP_PORT(0027D550, kDiffNoResult)

// WindowMenuNextRound
static void decomp_0027D560(void) {
    const int32_t self = arg(0);
    return tail(f_0027D378, self, 1, 1);
}
DECOMP_PORT(0027D560, kDiffNoResult)

// WindowMenuPrevious
static void decomp_0027D570(void) {
    const int32_t self = arg(0);
    return tail(f_0027D378, self, 0, 0);
}
DECOMP_PORT(0027D570, kDiffNoResult)

// WindowMenuPreviousRound
static void decomp_0027D580(void) {
    const int32_t self = arg(0);
    return tail(f_0027D378, self, 0, 1);
}
DECOMP_PORT(0027D580, kDiffNoResult)

// SetMenuIndex
// WindowSetMenuIndex
static void decomp_0027D590(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6;
    if (b < 0) {
        v6 = window::item_count(self);
    } else {
        if (b < window::item_count(self)) {
            int32_t v7 = self + b * 8;
            window::item(self) = i32(v7 + 0x500);
            return ret(v7);
        }
        v6 = window::item_count(self);
    }
    return tail(f_00331E48, 0x411220 /* "SetMenuIndex(%d) out of range (%d)" */, b, v6);
}
DECOMP_PORT(0027D590, 0)

// WindowDrawStill
static void decomp_0027D5C8(void) {
    Frame frame(0x4C0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v31;
    int32_t v39;
    int32_t v40;
    int32_t v54;
    int32_t v56;
    int32_t v62;
    int32_t v63;
    int32_t v65;
    int32_t v69;
    int32_t v72;
    int32_t v76;
    int32_t v79;
    int32_t v80;
    int32_t v87;
    int32_t v89;
    int32_t v90;
    int32_t v94;
    int32_t v106;
    int32_t v114;
    int32_t v130;
    int32_t v133;
    int32_t v136;
    int32_t v153;
    int32_t v159;
    int32_t v163;
    int32_t v166;
    int32_t v169;
    int32_t v173;
    int32_t v190;
    int32_t v191;
    int32_t v217;
    i32(frame.sp + 0x400) = b;
    call(f_003A5FD0, 0x27D60C, frame.sp, 0, 0x400);
    if (i32(self + 0x46C) == 0) {
        v39 = window::widget_count(self);
    } else {
        call(f_00348C40, 0x27D620, self + 0xC);
        call(f_00348CA8, 0x27D628, self + 0xC);
        v31 = window::art(self);
        if (v31 == 0) {
            v40 = window::picture(self);
            if (v40 == 0) {
                if (window::still_picture(self) != 0) {
                    v39 = window::widget_count(self);
                } else {
                    call(f_0033F260, 0x27D67C, colours::black());
                    v39 = window::widget_count(self);
                }
            } else {
                call(f_00342778, 0x27D660, v40, 0, 0);
                v39 = window::widget_count(self);
            }
        } else {
            call(f_00347948, 0x27D644, v31, 0, 0, 0, 0);
            v39 = window::widget_count(self);
        }
    }
    i32(frame.sp + 0x404) = 0;
    if (v39 > 0) {
        i32(frame.sp + 0x410) = self + 0x30;
        for (;;) {
            v54 = i32(frame.sp + 0x404) * 4;
            v56 = i32(i32(frame.sp + 0x410) + v54);
            if (call(f_00291208, 0x27D6B4, v56) != 0) {
                v63 = i32(v56 + 0x248);
            } else {
                v62 = i32(frame.sp + 0x404);
                if (i32(self + 0x46C) == 0) {
                    i32(frame.sp + 0x414) = v62 + 1;
                    v65 = window::widget_count(self);
                    goto L27D9AC;
                }
                v63 = i32(v56 + 0x248);
            }
            v69 = call_at(i32(v63 + 0x74), 0x27D6D8, v56);
            v72 = i32(frame.sp + 0x404);
            if (v69 <= 0) {
                i32(frame.sp + 0x414) = v72 + 1;
                v65 = window::widget_count(self);
            } else {
                v76 = frame.sp + v54;
                if (i32(v56 + 0xC) - i32(v56 + 4) <= 0) {
                    i32(frame.sp + 0x414) = i32(frame.sp + 0x404) + 1;
                    v65 = window::widget_count(self);
                } else {
                    v79 = i32(v56);
                    v80 = i32(i32(v56 + 0x248) + 0x74);
                    i32(v76) = 1;
                    i32(frame.sp + 0x408) = v79 + call_at(v80, 0x27D710, v56, 1, v76);
                    v87 = i32(v56 + 4);
                    i32(frame.sp + 0x40C) = v87;
                    v89 = i32(v56 + 0xC);
                    if (i32(self + 0x46C) == 0) {
                        v90 = i32(frame.sp + 0x408);
                        if (v79 < v90) {
                            v94 = i32(frame.sp + 0x40C);
                            if (v87 < v89) call(f_00348CC8, 0x27D758, self + 0xC, v79, v94, v90, v89);
                        }
                        call(f_00348C40, 0x27D760, self + 0xC);
                        v106 = window::art(self);
                        if (v106 == 0) {
                            v114 = window::picture(self);
                            if (v114 == 0) {
                                if (window::still_picture(self) == 0) call(f_0033F260, 0x27D7B0, colours::black());
                            } else {
                                call(f_00342778, 0x27D798, v114, 0, 0);
                            }
                        } else {
                            call(f_00347948, 0x27D77C, v106, 0, 0, 0, 0);
                        }
                        call(f_00348CA8, 0x27D7B8, self + 0xC);
                    }
                    v65 = window::widget_count(self);
                    v130 = 0;
                    if (v65 <= 0) {
                        i32(frame.sp + 0x414) = i32(frame.sp + 0x404) + 1;
                    } else {
                        i32(frame.sp + 0x414) = i32(frame.sp + 0x404) + 1;
                        v133 = i32(frame.sp + 0x410);
                        for (;;) {
                            v136 = i32(v133 + v130 * 4);
                            if (i32(frame.sp + 0x404) != v130) {
                                if (i32(self + 0x46C) != 0) {
                                    ++v130;
                                    goto L27D958;
                                }
                                if (i32(v136 + 0x1C) == 0 && !(0.0f <= f32(v136 + 0x28))) {
                                    ++v130;
                                    goto L27D958;
                                }
                                if (call_at(i32(i32(v136 + 0x248) + 0x74), 0x27D840, v136, v133) <= 0) {
                                    v65 = window::widget_count(self);
                                    goto L27D954;
                                }
                                v153 = i32(v136 + 4);
                                if (i32(v136 + 0xC) - v153 > 0) {
                                    v159 = i32(v136);
                                    v163 = v159 + call_at(i32(i32(v136 + 0x248) + 0x74), 0x27D86C, v136);
                                    v166 = i32(frame.sp + 0x408);
                                    v169 = v153 + (i32(v136 + 0xC) - i32(v136 + 4));
                                    if (v159 < v166 && v153 < v89) {
                                        v173 = i32(frame.sp + 0x40C);
                                        if (v79 < v163 && v173 < v169) {
                                            call(f_00348CC8, 0x27D8DC, self + 0xC, v79 >= v159 ? v79 : v159, v173 < v153 ? v153 : (int32_t)i32(frame.sp + 0x40C), v163 >= v166 ? (int32_t)i32(frame.sp + 0x408) : v163, v169 >= v89 ? v89 : v169);
                                            v190 = i32(v136 + 0x248);
                                            v191 = v136;
                                            goto L27D8E4;
                                        }
                                    }
                                }
                                v65 = window::widget_count(self);
                                goto L27D954;
                            }
                            if (i32(v56 + 0x1C) == 0 && !(0.0f <= f32(v56 + 0x28))) goto L27D954;
                            call(f_00348CC8, 0x27D944, self + 0xC, v79, i32(frame.sp + 0x40C), i32(frame.sp + 0x408), v89);
                            v190 = i32(v56 + 0x248);
                            v191 = v56;
L27D8E4:
                            call_at(i32(v190 + 0x24), 0x27D8F0, v191, self + 0xC);
                            call(f_00348CA8, 0x27D8F8, self + 0xC);
                            v65 = window::widget_count(self);
L27D954:
                            ++v130;
L27D958:
                            v133 = i32(frame.sp + 0x410);
                            if (v130 >= v65) {
                                v217 = i32(frame.sp + 0x414);
                                goto L27D9B0;
                            }
                        }
                    }
                }
            }
L27D9AC:
            v217 = i32(frame.sp + 0x414);
L27D9B0:
            i32(frame.sp + 0x404) = v217;
            if (v217 >= v65) break;
        }
    }
    i32(self + 0x46C) = 0;
    call(f_00348C40, 0x27D9C8, i32(frame.sp + 0x400));
    return ret(call(f_00342778, 0x27D9D8, self + 0xC, window::left(self), window::top(self)));
}
DECOMP_PORT(0027D5C8, kDiffNoResult)

// WindowDrawWidgets
static void decomp_0027DA08(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    int32_t v136;
    int32_t v148;
    int32_t v30;
    int32_t v45;
    int32_t v46;
    int32_t v48;
    int32_t v50;
    int32_t v57;
    int32_t v59;
    Num r72;
    Num r77;
    Num r78;
    Num r81;
    int32_t v87;
    int32_t v89;
    uint64_t v93;
    uint64_t v94;
    uint64_t v95;
    uint64_t v97;
    uint64_t v98;
    int32_t v101;
    int32_t v103;
    int32_t v105;
    int32_t v106;
    Num r109;
    int32_t v112;
    int32_t v113;
    Num r118;
    int32_t v122;
    if (window::still_picture(self) == 0) {
        if (call(f_00273720, 0x27DA7C) == 0) {
            v30 = window::widget_count(self);
        } else if (window::is_overlay(self) != 0) {
            v30 = window::widget_count(self);
        } else {
            call(f_0027FBF8, 0x27DAA4, Num(0.0f), Num(0.0f), Num(0.0f));
            call(f_0034D988, 0x27DAAC, 3);
            v30 = window::widget_count(self);
        }
    } else {
        call(f_002979A8, 0x27DA54, frame.sp + 0x40, frame.sp + 0x44, 0, 0);
        call(f_003492A8, 0x27DA6C, window::still_picture(self), 0, Num(f32(frame.sp + 0x40)), Num(f32(frame.sp + 0x44)), Num(0.0f));
        v30 = window::widget_count(self);
    }
    v45 = -1;
    v46 = 0;
    if (v30 <= 0) {
        v148 = -1;
    } else {
        v48 = v46 * 4;
        for (;;) {
            v50 = i32(self + v48 + 0x30);
            if (i32(v50 + 0x1C) == 0 && !(0.0f <= f32(v50 + 0x28))) {
                ++v46;
            } else {
                v57 = i32(v50 + 0x244);
                if (v57 != v45) {
                    v59 = v45 == -1;
                    v45 = v57;
                    if (v59 == 0) call(f_00294798, 0x27DB20);
                    call(f_00294D68, 0x27DB34, self + v45 * 0x38 + 0x700);
                }
                r72 = f32(v50 + 0x28);
                if (!(0.0f <= r72)) {
                    r78 = f32(v50 + 0x24);
                    r77 = r78;
                    if (!(0.0f <= r78)) {
                        r81 = 0.0f;
                        if (i32(v50 + 0x1C) != 0) r81 = 1.0f;
                        r77 = r81;
                    }
                } else {
                    r77 = 1.0f - r72;
                }
                v87 = 0;
                if (r77 < 0.9f) {
                    if (window::fade_function(self) == 0) {
                        v136 = i32(v50 + 0x248);
                        goto L27DCD0;
                    }
                    v87 = 1;
                    v89 = call(f_00294D40, 0x27DBC0);
                    v93 = u64(v89 + 8);
                    v94 = u64(v89 + 0x10);
                    v95 = u64(v89 + 0x18);
                    u64(frame.sp) = u64(v89);
                    u64(frame.sp + 8) = v93;
                    u64(frame.sp + 0x10) = v94;
                    u64(frame.sp + 0x18) = v95;
                    v97 = u64(v89 + 0x28);
                    v98 = u64(v89 + 0x30);
                    u64(frame.sp + 0x20) = u64(v89 + 0x20);
                    u64(frame.sp + 0x28) = v97;
                    u64(frame.sp + 0x30) = v98;
                    v101 = i32(v50 + 0x240);
                    v103 = i32(v50);
                    v105 = i32(v50 + 4);
                    v106 = call_at(i32(i32(v50 + 0x248) + 0x74), 0x27DC4C, v50, v98, v95);
                    r109 = f32(v50 + 0x28);
                    v112 = i32(v50 + 0xC);
                    v113 = i32(v50 + 4);
                    if (!(0.0f <= r109)) {
                        r118 = f32(v50 + 0x24);
                        if (0.0f <= r118) {
                            v122 = window::fade_function(self);
                            goto L27DCAC;
                        }
                        r118 = 0.0f;
                        if (i32(v50 + 0x1C) != 0) r118 = 1.0f;
                    } else {
                        r118 = 1.0f - r109;
                    }
                    v122 = window::fade_function(self);
L27DCAC:
                    call_at(v122, 0x27DCC4, frame.sp, v101, v103, v105, v106, v112 - v113, 0, r118);
                    call(f_00294D68, 0x27DCCC, frame.sp);
                }
                v136 = i32(v50 + 0x248);
L27DCD0:
                call_at(i32(v136 + 0x28), 0x27DCDC, v50);
                if (v87 == 0) {
                    v30 = window::widget_count(self);
                } else {
                    call(f_00294798, 0x27DCEC);
                    v30 = window::widget_count(self);
                }
                ++v46;
            }
            v48 = v46 * 4;
            if (v46 >= v30) {
                v148 = -1;
                if (v45 == -1) break;
                v148 = call(f_00294798, 0x27DD14);
                break;
            }
        }
    }
    return ret(v148);
}
DECOMP_PORT(0027DA08, kDiffNoResult)

// WindowKeySound
static void decomp_0027DD48(void) {
    const int32_t b = arg(1);
    int32_t v1 = i32(0x4A1AD8);
    int32_t v3 = b & 0xFFFF;
    if (v1 != 0) return ret(v1);
    if (v3 == 0xD || v3 == 0x113) return tail(f_00271930, 2);
    if (v3 != 0x1B) return tail(f_00271930, 0);
    return tail(f_00271930, 3);
}
DECOMP_PORT(0027DD48, kDiffNoResult)

// WindowFocusedUnknown
static void decomp_0027DD98(void) {
    return tail(f_0027FBF0, window::active());
}
DECOMP_PORT(0027DD98, kDiffNoResult)

// DrawWideBars
static void decomp_0027DDA8(void) {
    Frame frame(0x40);
    int32_t v6 = call(f_0034F468, 0x27DDC0);
    if (v6 != 0) {
        Num r13 = call_f(f_0034F498, 0x27DDD0);
        int32_t v14 = view::screen_width();
        int32_t v23 = v14 - to_int(to_float(v14) * r13 + 0.5f);
        v6 = v23 + (int32_t)((uint32_t)v23 >> 0x1F);
        int32_t v25 = v6 >> 1;
        if (v25 >= 2) {
            call(f_00331E48, 0x27DE2C, 0x411280 /* "Drawing bars (%d)" */, v25);
            call(f_0034F760, 0x27DE34);
            call(f_0034DFE0, 0x27DE3C, 4);
            call(f_0034DFE0, 0x27DE44, 8);
            call(f_0034E120, 0x27DE4C);
            call(f_0034E198, 0x27DE64, 0, 0, v25, view::screen_height(), (int32_t)0xFF000000u);
            int32_t v57 = view::screen_width();
            call(f_0034E198, 0x27DE7C, v57 - v25, 0, v57, view::screen_height(), (int32_t)0xFF000000u);
            call(f_0034F670, 0x27DE84);
            return tail(frame, f_0034F710);
        }
    }
    return ret(v6);
}
DECOMP_PORT(0027DDA8, 0)

// WindowStaticInit
static void decomp_0027DEB0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x27DEC4, 0x4A1AB8);
    i32(0x4A1AB4) = (int32_t)0xFFFF0000u;
    i32(0x4A1A98) = 0x7F000000;
    i32(0x4A1AA4) = 0x7B;
    i32(0x4A1AA0) = 0;
    i32(0x4A1AB0) = 0;
    i32(0x4A1AA8) = 0;
    i32(0x4A1AAC) = 0;
    return ret(0x7F000000);
}
DECOMP_PORT(0027DEB0, 0)

// WindowDrawThreeFrames
static void decomp_0027DF08(void) {
    Frame frame(0x10);
    call(f_0027C2B8, 0x27DF18);
    call(f_0033EC78, 0x27DF20);
    call(f_0027C2B8, 0x27DF28);
    call(f_0033EC78, 0x27DF30);
    call(f_0027C2B8, 0x27DF38);
    return ret(call(f_0033EC78, 0x27DF40));
}
DECOMP_PORT(0027DF08, kDiffNoResult)

// TitleBarMouseMove
static void decomp_0027DF50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v4 = i32(self + 0x254);
    if (v4 != 0) {
        int32_t v8 = i32(self + 0x250);
        int32_t v9 = window::active();
        v4 = window::left(v9) + b + i32(self + 0x24C);
        window::left(v9) = v4;
        window::top(v9) = window::top(v9) + c + v8;
    }
    return ret(v4);
}
DECOMP_PORT(0027DF50, 0)

// TitleBarLeftDown
static void decomp_0027DFA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + 0x250) = 0 - c;
    i32(self + 0x254) = 1;
    i32(self + 0x24C) = 0 - b;
    return ret(1);
}
DECOMP_PORT(0027DFA0, 0)

// WindowFocusNext
static void decomp_0027DFC0(void) {
    Frame frame(0x60);
    int32_t v32;
    int32_t v34;
    int32_t v9;
    int32_t v10;
    int32_t v11;
    int32_t v18;
    int32_t v22;
    int32_t v23;
    int32_t i;
    int32_t v26;
    v9 = window::active();
    v10 = i32(v9 + 0x450);
    v11 = 0;
    if (v10 != 0) {
        v11 = call(f_0027EC08, 0x27DFF8, v9, v10);
        if (v11 < 0) {
            v18 = call(f_00331E48, 0x27E0C8, 0x411208 /* "Couldn't find widget" */);
            return ret(v18);
        }
    }
    v22 = i32(v9 + 0x430);
    v23 = v22;
    v18 = v22 - 1;
    i = 0;
    if (v18 > 0) {
        v26 = v11 + 1;
        for (;;) {
            v32 = i32(v9 + modulo(v26, v23) * 4 + 0x30);
            v34 = 0;
            if (i32(v32 + 0x1C) == 0 && !(0.0f <= f32(v32 + 0x28))) {
                v23 = v22;
                if (v34 == 0) goto L27E0A4;
            } else {
                v34 = 1;
            }
            if (call_at(i32(i32(v32 + 0x248) + 0x64), 0x27E078, v32, v34) == 0) {
                v22 = i32(v9 + 0x430);
            } else {
                if (i32(v32 + 0x20) != 0) {
                    v18 = call(f_0027ED20, 0x27E094, v9, v32);
                    break;
                }
                v22 = i32(v9 + 0x430);
            }
            v23 = v22;
L27E0A4:
            ++i;
            v18 = i < v23 - 1;
            ++v26;
            if (v18 == 0) break;
        }
    }
    return ret(v18);
}
DECOMP_PORT(0027DFC0, 0)

// WindowFocusPrevious
static void decomp_0027E0E8(void) {
    Frame frame(0x60);
    int32_t v9;
    int32_t v10;
    int32_t v11;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t i;
    int32_t v21;
    int32_t v28;
    int32_t v30;
    v9 = window::active();
    v10 = i32(v9 + 0x450);
    v11 = 0;
    if (v10 != 0) v11 = call(f_0027EC08, 0x27E120, v9, v10);
    v16 = i32(v9 + 0x430);
    v17 = v16;
    v18 = v17 - 1;
    i = 0;
    if (v18 > 0) {
        v21 = v11 - 1;
        for (;;) {
            v28 = i32(v9 + modulo(v21 + v17, v17) * 4 + 0x30);
            v30 = 0;
            if (i32(v28 + 0x1C) == 0 && !(0.0f <= f32(v28 + 0x28))) {
                v17 = v16;
                if (v30 == 0) goto L27E1C8;
            } else {
                v30 = 1;
            }
            if (call_at(i32(i32(v28 + 0x248) + 0x64), 0x27E19C, v28, v30) == 0) {
                v16 = i32(v9 + 0x430);
            } else {
                if (i32(v28 + 0x20) != 0) {
                    v18 = call(f_0027ED20, 0x27E1B8, v9, v28);
                    break;
                }
                v16 = i32(v9 + 0x430);
            }
            v17 = v16;
L27E1C8:
            ++i;
            v18 = i < v17 - 1;
            --v21;
            if (v18 == 0) break;
        }
    }
    return ret(v18);
}
DECOMP_PORT(0027E0E8, kDiffNoResult)

// WindowFocusNextOther
static void decomp_0027E200(void) {
    Frame frame(0x60);
    int32_t v32;
    int32_t v34;
    int32_t v9;
    int32_t v10;
    int32_t v11;
    int32_t v18;
    int32_t v22;
    int32_t v23;
    int32_t i;
    int32_t v26;
    v9 = window::active();
    v10 = i32(v9 + 0x450);
    v11 = 0;
    if (v10 != 0) {
        v11 = call(f_0027EC08, 0x27E238, v9, v10);
        if (v11 < 0) {
            v18 = call(f_00331E48, 0x27E308, 0x411208 /* "Couldn't find widget" */);
            return ret(v18);
        }
    }
    v22 = i32(v9 + 0x430);
    v23 = v22;
    v18 = v22 - 1;
    i = 0;
    if (v18 > 0) {
        v26 = v11 + 1;
        for (;;) {
            v32 = i32(v9 + modulo(v26, v23) * 4 + 0x30);
            v34 = 0;
            if (i32(v32 + 0x1C) == 0 && !(0.0f <= f32(v32 + 0x28))) {
                v23 = v22;
                if (v34 == 0) goto L27E2E4;
            } else {
                v34 = 1;
            }
            if (call_at(i32(i32(v32 + 0x248) + 0x64), 0x27E2B8, v32, v34) == 0) {
                v22 = i32(v9 + 0x430);
            } else {
                if (i32(v32 + 0x20) != 0) {
                    v18 = call(f_0027ED20, 0x27E2D4, v9, v32);
                    break;
                }
                v22 = i32(v9 + 0x430);
            }
            v23 = v22;
L27E2E4:
            ++i;
            v18 = i < v23 - 1;
            ++v26;
            if (v18 == 0) break;
        }
    }
    return ret(v18);
}
DECOMP_PORT(0027E200, kDiffNoResult)

// WindowFocusById
static void decomp_0027E328(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v44;
    int32_t v15;
    int32_t v12 = window::widget_count(self);
    int32_t i = 0;
    if (v12 > 0) {
        v12 = i * 4;
        for (;;) {
            v15 = self + v12 + 0x30;
            int32_t v16 = i32(v15);
            if (call_at(i32(i32(v16 + 0x248) + 0x64), 0x27E378, v16) == 0) {
                v44 = window::widget_count(self);
            } else {
                int32_t v23 = i32(v15);
                v12 = call_at(i32(i32(v23 + 0x248) + 0x18), 0x27E394, v23);
                if (v12 == b) {
                    int32_t v29 = i32(v15);
                    int32_t v30 = window::focused(self);
                    if (v29 == v30) break;
                    if (v30 != 0) v12 = call_at(i32(widget::kind(v30) + 0x34), 0x27E3C4, v30);
                    window::focused(self) = v29;
                    if (v29 == 0) break;
                    v12 = call_at(i32(i32(v29 + 0x248) + 0x30), 0x27E3DC, v29);
                    break;
                }
                v44 = window::widget_count(self);
            }
            ++i;
            v12 = i * 4;
            if (i >= v44) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(0027E328, 0)

// WindowAddWidget
static void decomp_0027E418(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v33;
    int32_t v12 = window::widget_count(self);
    i32(self + v12 * 4 + 0x30) = b;
    window::widget_count(self) = v12 + 1;
    if (call_at(i32(i32(b + 0x248) + 0x64), 0x27E460, b, v12 + 1, c) != 0 && window::focused(self) == 0 && window::is_overlay(self) != 0 && b != 0) {
        int32_t v25 = i32(b + 0x248);
        window::focused(self) = b;
        call_at(i32(v25 + 0x30), 0x27E49C, b);
    }
    if (c >= 0) {
        v33 = 1 << (c & 0x1F);
    } else {
        v33 = 0;
    }
    i32(b + 0x34) = self;
    int32_t v36 = i32(i32(b + 0x248) + 0x14);
    i32(b + 0x240) = v33;
    return ret(call_at(v36, 0x27E4C8, b, kKeep, v33));
}
DECOMP_PORT(0027E418, kDiffNoResult)

// WindowSetContext
static void decomp_0027E4E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v6 = b * 0x38 + self;
    uint64_t v9 = u64(c + 8);
    uint64_t v10 = u64(c + 0x10);
    uint64_t v11 = u64(c + 0x18);
    u64(v6 + 0x700) = u64(c);
    u64(v6 + 0x708) = v9;
    u64(v6 + 0x710) = v10;
    u64(v6 + 0x718) = v11;
    uint64_t v13 = u64(c + 0x28);
    uint64_t v14 = u64(c + 0x30);
    u64(v6 + 0x720) = u64(c + 0x20);
    u64(v6 + 0x728) = v13;
    u64(v6 + 0x730) = v14;
    return ret(v14);
}
DECOMP_PORT(0027E4E0, kDiffNoResult)

// WindowMoveGroup
static void decomp_0027E568(void) {
    Frame frame(0x70);
    int32_t v17 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v16;
    if (b >= 0) {
        v17 = 1;
        v16 = 1 << (b & 0x1F);
    } else {
        v16 = 0;
    }
    int32_t v18 = window::widget_count(self);
    int32_t v19 = 0;
    if (v18 > 0) {
        v17 = v19 * 4;
        for (;;) {
            int32_t v22 = i32(self + v17 + 0x30);
            if ((i32(v22 + 0x240) & v16) == 0) {
                ++v19;
            } else {
                call_at(i32(i32(v22 + 0x248) + 0x20), 0x27E5EC, v22, c, d);
                v18 = window::widget_count(self);
                ++v19;
            }
            v17 = v19 * 4;
            if (v19 >= v18) break;
        }
    }
    return ret(v17);
}
DECOMP_PORT(0027E568, kDiffNoResult)

// WindowDisableGroup
static void decomp_0027E628(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = 0;
    if (b >= 0) v8 = 1 << (b & 0x1F);
    int32_t v11 = window::disabled_groups(self);
    int32_t v12 = v8 & v11;
    if (v12 == 0) {
        int32_t v14 = 0;
        if (b >= 0) v14 = 1 << (b & 0x1F);
        v12 = v11 | v14;
        int32_t v16 = window::widget_count(self);
        window::disabled_groups(self) = v12;
        int32_t v17 = 0;
        if (v16 > 0) {
            v12 = v17 * 4;
            for (;;) {
                int32_t v21 = i32(self + v12 + 0x30);
                if ((i32(v21 + 0x240) & window::disabled_groups(self)) == 0) {
                    ++v17;
                } else {
                    call(f_00292388, 0x27E6B4, v21);
                    v16 = window::widget_count(self);
                    ++v17;
                }
                v12 = v17 * 4;
                if (v17 >= v16) break;
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(0027E628, 0)

// WindowEnableGroup
static void decomp_0027E6E0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = 0;
    if (b >= 0) v8 = 1 << (b & 0x1F);
    int32_t v11 = window::disabled_groups(self);
    int32_t v12 = v8 & v11;
    if (v12 != 0) {
        int32_t v14 = 0;
        if (b >= 0) v14 = 1 << (b & 0x1F);
        int32_t v17 = window::widget_count(self);
        v12 = v11 & ~v14;
        int32_t v18 = 0;
        window::disabled_groups(self) = v12;
        if (v17 > 0) {
            v12 = v18 * 4;
            for (;;) {
                int32_t v22 = i32(self + v12 + 0x30);
                if ((i32(v22 + 0x240) & window::disabled_groups(self)) != 0) {
                    ++v18;
                } else {
                    call(f_00292398, 0x27E76C, v22);
                    v17 = window::widget_count(self);
                    ++v18;
                }
                v12 = v18 * 4;
                if (v18 >= v17) break;
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(0027E6E0, 0)

// WindowShowGroup
static void decomp_0027E798(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v12 = 0;
    if (b >= 0) v12 = 1 << (b & 0x1F);
    int32_t v15 = window::hidden_groups(self);
    int32_t v16 = v12 & v15;
    int32_t i = 0;
    if (v16 != 0) {
        int32_t v18 = 0;
        if (b >= 0) v18 = 1 << (b & 0x1F);
        int32_t v21 = window::widget_count(self);
        int32_t v23 = 0;
        window::hidden_groups(self) = v15 & ~v18;
        if (v21 > 0) {
            int32_t v25 = v23 * 4;
            for (;;) {
                int32_t v28 = i32(self + v25 + 0x30);
                if ((i32(v28 + 0x240) & window::hidden_groups(self)) != 0) {
                    ++v23;
                } else {
                    call(f_0027FF10, 0x27E838, v28, x0);
                    ++i;
                    v21 = window::widget_count(self);
                    ++v23;
                }
                v25 = v23 * 4;
                if (v23 >= v21) break;
            }
        }
        v16 = i < 8;
        if (v16 == 0) {
            v16 = 1;
            i32(self + 0x46C) = 1;
        }
    }
    return ret(v16);
}
DECOMP_PORT(0027E798, 0)

// WindowHideGroup
static void decomp_0027E888(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v12 = 0;
    if (b >= 0) v12 = 1 << (b & 0x1F);
    int32_t v15 = window::hidden_groups(self);
    int32_t v16 = v12 & v15;
    if (v16 == 0) {
        int32_t v18 = 0;
        if (b >= 0) v18 = 1 << (b & 0x1F);
        int32_t v21 = window::widget_count(self);
        window::hidden_groups(self) = v15 | v18;
        int32_t i = 0;
        int32_t j = 0;
        if (v21 <= 0) {
            v16 = j < 9;
        } else {
            int32_t v25 = i * 4;
            for (;;) {
                int32_t v28 = i32(self + v25 + 0x30);
                if ((i32(v28 + 0x240) & window::hidden_groups(self)) != 0) {
                    call(f_00291160, 0x27E924, v28, x0);
                    ++j;
                    v21 = window::widget_count(self);
                }
                ++i;
                v25 = i * 4;
                if (i >= v21) {
                    v16 = j < 9;
                    if (v16 != 0) break;
                    v16 = 1;
                    i32(self + 0x46C) = 1;
                    break;
                }
            }
        }
    }
    return ret(v16);
}
DECOMP_PORT(0027E888, 0)

// WindowGroupIsVisible
static void decomp_0027E970(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1;
    if (b >= 0) {
        v1 = 1 << (b & 0x1F);
    } else {
        v1 = 0;
    }
    return ret((v1 & window::hidden_groups(self)) == 0);
}
DECOMP_PORT(0027E970, 0)

// CreateGroup
// WindowTakeContext
static void decomp_0027E998(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v10;
    int32_t v12;
    int32_t v14;
    int32_t v16;
    int32_t v18;
    int32_t v20;
    int32_t v22;
    int32_t v3 = self + 0x4EC;
    int32_t v5 = 0x1F;
    for (;;) {
        if (i32(v3) == 0) {
            i32(v3) = 1;
            v8 = v5;
            break;
        }
        v10 = v5 - 1;
        if (i32(v3 - 4) == 0) {
            i32(v3 - 4) = 1;
            v8 = v10;
            break;
        }
        v12 = v5 - 2;
        if (i32(v3 - 8) == 0) {
            i32(v3 - 8) = 1;
            v8 = v12;
            break;
        }
        v14 = v5 - 3;
        if (i32(v3 - 0xC) == 0) {
            i32(v3 - 0xC) = 1;
            v8 = v14;
            break;
        }
        v16 = v5 - 4;
        if (i32(v3 - 0x10) == 0) {
            i32(v3 - 0x10) = 1;
            v8 = v16;
            break;
        }
        v18 = v5 - 5;
        if (i32(v3 - 0x14) == 0) {
            i32(v3 - 0x14) = 1;
            v8 = v18;
            break;
        }
        v20 = v5 - 6;
        if (i32(v3 - 0x18) == 0) {
            i32(v3 - 0x18) = 1;
            v8 = v20;
            break;
        }
        v22 = v5 - 7;
        if (i32(v3 - 0x1C) == 0) {
            i32(v3 - 0x1C) = 1;
            v8 = v22;
            break;
        }
        v5 -= 8;
        v3 -= 0x20;
        if (v5 < 0) {
            call(f_00331DF0, 0x27EA84, 0x411260 /* "CreateGroup--out of groups" */, v5, 1);
            v8 = -1;
            break;
        }
    }
    return ret(v8);
}
DECOMP_PORT(0027E998, 0)

// WindowUpdateWidgets
static void decomp_0027EA98(void) {
    Frame frame(0x50);
    int32_t v14 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v12;
    int32_t v16;
    int32_t v18;
    v11 = window::widget_count(self);
    v12 = 0;
    if (v11 > 0) {
        v14 = v12 * 4;
        for (;;) {
            v16 = i32(self + v14 + 0x30);
            v18 = 0;
            if (i32(v16 + 0x1C) == 0 && !(0.0f <= f32(v16 + 0x28))) {
                if (v18 == 0) {
                    ++v12;
                    goto L27EB24;
                }
            } else {
                v18 = 1;
            }
            call_at(i32(i32(v16 + 0x248) + 0x2C), 0x27EB1C, v16, b, v18);
            v11 = window::widget_count(self);
            ++v12;
L27EB24:
            v14 = v12 * 4;
            if (v12 >= v11) break;
        }
    }
    return ret(v14);
}
DECOMP_PORT(0027EA98, 0)

// WindowCheckWatched
static void decomp_0027EB50(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v24;
    int32_t v25;
    int32_t v9 = window::widget_count(self);
    int32_t i = 0;
    if (v9 <= 0) {
        v24 = window::held(self);
    } else {
        v9 = i * 4;
        for (;;) {
            int32_t v14 = i32(self + v9 + 0x30);
            int32_t v15 = i32(v14 + 0x248);
            ++i;
            call_at(i32(v15 + 0x78), 0x27EBA0, v14, v15);
            v9 = i * 4;
            if (i >= window::widget_count(self)) {
                v24 = window::held(self);
                break;
            }
        }
    }
    if (v24 != 0) {
        v25 = i32(v24 + 0x248);
    } else {
        v24 = window::hovered(self);
        if (v24 == 0) {
            i32(0x3D7410) = 0;
            return ret(v9);
        }
        v25 = i32(v24 + 0x248);
    }
    v9 = call_at(i32(v25 + 0x5C), 0x27EBE4, v24);
    i32(0x3D7410) = v9;
    return ret(v9);
}
DECOMP_PORT(0027EB50, kDiffNoResult)

// WindowIndexOf
static void decomp_0027EC08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = window::widget_count(self);
    int32_t i = 0;
    if (v1 > 0) {
        int32_t v4 = i * 4;
        for (;;) {
            if (i32(self + v4 + 0x30) == b) return ret(i);
            ++i;
            v4 = i * 4;
            if (i >= v1) break;
        }
    }
    return ret(-1);
}
DECOMP_PORT(0027EC08, 0)

// WindowWidgetAt
static void decomp_0027EC50(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v36;
    int32_t v11 = window::widget_count(self) - 1;
    if (v11 >= 0) {
        int32_t v15 = v11 * 4;
        for (;;) {
            int32_t v17 = i32(self + v15 + 0x30);
            if (i32(v17 + 0x20) == 0) {
                --v11;
            } else {
                if (i32(v17 + 0x1C) != 0 || 0.0f <= f32(v17 + 0x28)) {
                    int32_t v27 = i32(self + v15 + 0x30);
                    v36 = v11;
                    if (call_at(i32(i32(v27 + 0x248) + 0x6C), 0x27ECE8, v27, b, c) != 0) return ret(v36);
                }
                --v11;
            }
            v15 = v11 * 4;
            if (v11 < 0) break;
        }
    }
    v36 = -1;
    return ret(v36);
}
DECOMP_PORT(0027EC50, 0)

// WindowSetFocus
static void decomp_0027ED20(void) {
    Frame frame(0x30);
    int32_t v14 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = window::focused(self);
    if (b != v9) {
        if (v9 != 0) v14 = call_at(i32(widget::kind(v9) + 0x34), 0x27ED5C, v9, b);
        window::focused(self) = b;
        if (b != 0) v14 = call_at(i32(i32(b + 0x248) + 0x30), 0x27ED74, b);
    }
    return ret(v14);
}
DECOMP_PORT(0027ED20, 0)

// WindowMenuUnfocus
static void decomp_0027ED88(void) {
    const int32_t self = arg(0);
    window::item(self) = -1;
    return ret(-1);
}
DECOMP_PORT(0027ED88, 0)

// WindowMenuFocusFirst
static void decomp_0027ED98(void) {
    const int32_t self = arg(0);
    int32_t v3;
    int32_t v4;
    int32_t i = 0;
    int32_t v2 = window::item_count(self);
    for (;;) {
        v3 = i < v2;
        v4 = i * 8;
        if (v3 == 0) break;
        int32_t v6 = i32(self + v4 + 0x504);
        if (i32(v6 + 0x1C) != 0 || 0.0f <= f32(v6 + 0x28)) {
            v3 = self + v4;
            window::item(self) = i32(v3 + 0x500);
            break;
        }
        ++i;
    }
    return ret(v3);
}
DECOMP_PORT(0027ED98, 0)

// GetMenuIndex
// WindowGetMenuIndex
static void decomp_0027EE08(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v11;
    int32_t v4 = window::item_count(self);
    int32_t i = 0;
    if (v4 > 0) {
        int32_t v6 = window::item(self);
        int32_t v8 = i * 8;
        for (;;) {
            if (v6 == i32(self + v8 + 0x500)) {
                v11 = i;
                return ret(v11);
            }
            ++i;
            v8 = i * 8;
            if (i >= v4) break;
        }
    }
    call(f_00331E48, 0x27EE58, 0x411248 /* "GetMenuIndex fails" */, i);
    v11 = 0;
    return ret(v11);
}
DECOMP_PORT(0027EE08, 0)

// WindowMenuUp
static void decomp_0027EE68(void) {
    int32_t v28 = result();
    const int32_t self = arg(0);
    int32_t v2 = 0;
    int32_t v3 = window::item_count(self);
    int32_t v4 = v3;
    if (v3 > 0) {
        int32_t v7 = -1;
        for (;;) {
            int32_t i = 0;
            if (v3 > 0) {
                int32_t v9 = window::item(self);
                int32_t v10 = i * 8;
                for (;;) {
                    v7 = v9 == i32(self + v10 + 0x500) ? i : v7;
                    ++i;
                    v10 = i * 8;
                    if (i >= v3) break;
                }
            }
            int32_t v16 = v7 - 1;
            if (v16 < 0) v16 = v4 - 1;
            int32_t v17 = v16 * 8;
            int32_t v21 = i32(self + v17 + 0x504);
            int32_t v23 = i32(v21 + 0x1C);
            window::item(self) = i32(self + v17 + 0x500);
            if (v23 == 0 && !(0.0f <= f32(v21 + 0x28))) {
                ++v2;
            } else {
                ++v2;
                v28 = i32(v21 + 0x20);
                if (v28 != 0) break;
            }
            v3 = v4;
            v28 = v2 < v3;
            v7 = -1;
            if (v28 == 0) break;
        }
    }
    return ret(v28);
}
DECOMP_PORT(0027EE68, kDiffNoResult)

// WindowMenuDown
static void decomp_0027EF38(void) {
    int32_t v30 = result();
    const int32_t self = arg(0);
    int32_t v2 = window::item_count(self);
    int32_t v3 = v2;
    if (v2 > 0) {
        int32_t v4 = 0;
        if (v2 > 0) {
            int32_t v7 = -1;
            for (;;) {
                int32_t i = 0;
                if (v2 > 0) {
                    int32_t v9 = window::item(self);
                    int32_t v10 = i * 8;
                    for (;;) {
                        v7 = v9 == i32(self + v10 + 0x500) ? i : v7;
                        ++i;
                        v10 = i * 8;
                        if (i >= v2) break;
                    }
                }
                int32_t v20 = (v7 + 1 >= v3 ? 0 : v7 + 1) * 8;
                int32_t v23 = i32(self + v20 + 0x504);
                int32_t v25 = i32(v23 + 0x1C);
                window::item(self) = i32(self + v20 + 0x500);
                if (v25 == 0 && !(0.0f <= f32(v23 + 0x28))) {
                    ++v4;
                } else {
                    ++v4;
                    v30 = i32(v23 + 0x20);
                    if (v30 != 0) break;
                }
                v2 = v3;
                v30 = v4 < v2;
                v7 = -1;
                if (v30 == 0) break;
            }
        }
    }
    return ret(v30);
}
DECOMP_PORT(0027EF38, kDiffNoResult)

// WindowMenuAdd
static void decomp_0027F010(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + window::item_count(self) * 8 + 0x500) = b;
    int32_t v14 = window::item_count(self);
    i32(self + v14 * 8 + 0x504) = c;
    window::item_count(self) = v14 + 1;
    call(f_003A6130, 0x27F064, self + 0x500, v14 + 1, 8, 0x27F080);
    window::item(self) = i32(self + 0x500);
    return ret(self + 0x4F8);
}
DECOMP_PORT(0027F010, 0)

// MenuOrderCompare
static void decomp_0027F080(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self) - i32(b));
}
DECOMP_PORT(0027F080, 0)

// WindowFocusBack
static void decomp_0027F090(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v11;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t i;
    int32_t v20;
    int32_t v27;
    int32_t v29;
    v10 = window::focused(self);
    v11 = 0;
    if (v10 != 0) v11 = call(f_0027EC08, 0x27F0C4, self, v10);
    v15 = window::widget_count(self);
    v16 = v15;
    v17 = v16 - 1;
    i = 0;
    if (v17 > 0) {
        v20 = v11 - 1;
        for (;;) {
            v27 = i32(self + modulo(v20 + v16, v16) * 4 + 0x30);
            v29 = 0;
            if (i32(v27 + 0x1C) == 0 && !(0.0f <= f32(v27 + 0x28))) {
                v16 = v15;
                if (v29 == 0) goto L27F170;
            } else {
                v29 = 1;
            }
            if (call_at(i32(i32(v27 + 0x248) + 0x64), 0x27F144, v27, v29) == 0) {
                v15 = window::widget_count(self);
            } else {
                if (i32(v27 + 0x20) != 0) {
                    v17 = call(f_0027ED20, 0x27F160, self, v27);
                    break;
                }
                v15 = window::widget_count(self);
            }
            v16 = v15;
L27F170:
            ++i;
            v17 = i < v16 - 1;
            --v20;
            if (v17 == 0) break;
        }
    }
    return ret(v17);
}
DECOMP_PORT(0027F090, kDiffNoResult)

// WindowFocusForward
static void decomp_0027F1A8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v10;
    int32_t v11;
    int32_t v17;
    int32_t v21;
    int32_t v22;
    int32_t i;
    int32_t v25;
    int32_t v31;
    v10 = window::focused(self);
    v11 = 0;
    if (v10 != 0) {
        v11 = call(f_0027EC08, 0x27F1DC, self, v10);
        if (v11 < 0) {
            v17 = call(f_00331E48, 0x27F2B0, 0x411208 /* "Couldn't find widget" */);
            return ret(v17);
        }
    }
    v21 = window::widget_count(self);
    v22 = v21;
    v17 = v21 - 1;
    i = 0;
    if (v17 > 0) {
        v25 = v11 + 1;
        for (;;) {
            v31 = i32(self + modulo(v25, v22) * 4 + 0x30);
            v33 = 0;
            if (i32(v31 + 0x1C) == 0 && !(0.0f <= f32(v31 + 0x28))) {
                v22 = v21;
                if (v33 == 0) goto L27F28C;
            } else {
                v33 = 1;
            }
            if (call_at(i32(i32(v31 + 0x248) + 0x64), 0x27F260, v31, v33) == 0) {
                v21 = window::widget_count(self);
            } else {
                if (i32(v31 + 0x20) != 0) {
                    v17 = call(f_0027ED20, 0x27F27C, self, v31);
                    break;
                }
                v21 = window::widget_count(self);
            }
            v22 = v21;
L27F28C:
            ++i;
            v17 = i < v22 - 1;
            ++v25;
            if (v17 == 0) break;
        }
    }
    return ret(v17);
}
DECOMP_PORT(0027F1A8, kDiffNoResult)

// WindowHotKey
static void decomp_0027F2D0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v34;
    int32_t v9;
    int32_t v11;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v23;
    int32_t v26;
    v9 = window::focused(self);
    v11 = b & 0xFFFF;
    if (v9 == 0) {
        v20 = window::widget_count(self);
    } else {
        if (call_at(i32(i32(v9 + 0x248) + 0x68), 0x27F308, v9, v11) != 0) {
            v19 = 1;
            return ret(v19);
        }
        v20 = window::widget_count(self);
    }
    v21 = 0;
    if (v20 > 0) {
        v23 = v21 * 4;
        for (;;) {
            v26 = i32(self + v23 + 0x30);
            if (v26 == window::focused(self)) {
                ++v21;
            } else {
                if (i32(v26 + 0x1C) != 0 || 0.0f <= f32(v26 + 0x28)) {
                    v34 = i32(self + v23 + 0x30);
                    if (i32(v34 + 0x20) == 0) {
                        ++v21;
                        goto L27F3A8;
                    }
                    v19 = 1;
                    if (call_at(i32(i32(v34 + 0x248) + 0x68), 0x27F398, v34, v11, v20) != 0) return ret(v19);
                    v20 = window::widget_count(self);
                }
                ++v21;
            }
L27F3A8:
            if (v21 >= v20) break;
            v23 = v21 * 4;
        }
    }
    v19 = 0;
    return ret(v19);
}
DECOMP_PORT(0027F2D0, 0)

// WindowWheelDown
static void decomp_0027F3D8(void) {
    Frame frame(0x10);
    int32_t v9 = result();
    const int32_t self = arg(0);
    int32_t v4 = window::hovered(self);
    if (v4 != 0) v9 = call_at(i32(widget::kind(v4) + 0x50), 0x27F3FC, v4);
    return ret(v9);
}
DECOMP_PORT(0027F3D8, kDiffNoResult)

// WindowWheelUp
static void decomp_0027F408(void) {
    Frame frame(0x10);
    int32_t v9 = result();
    const int32_t self = arg(0);
    int32_t v4 = window::hovered(self);
    if (v4 != 0) v9 = call_at(i32(widget::kind(v4) + 0x4C), 0x27F42C, v4);
    return ret(v9);
}
DECOMP_PORT(0027F408, kDiffNoResult)

// WindowMouseMove
static void decomp_0027F438(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v6;
    int32_t v40;
    int32_t v13;
    int32_t v15;
    int32_t v18;
    int32_t v24;
    int32_t v26;
    int32_t v27;
    v6 = 0;
    v13 = b - window::left(self);
    v15 = c - window::top(self);
    v18 = call(f_0027EC50, 0x27F474, self, v13, v15);
    if (v18 >= 0) v6 = i32(self + v18 * 4 + 0x30);
    v24 = window::held(self);
    v26 = v6 ^ v24;
    if (v24 != 0) v6 = v26 != 0 ? 0 : v6;
    v27 = window::hovered(self);
    if (v6 != v27) {
        if (v27 != 0) v26 = call_at(i32(i32(v27 + 0x248) + 0x58), 0x27F4B8, v27);
        window::hovered(self) = v6;
        if (v6 == 0) goto L27F4D8;
        v26 = call_at(i32(i32(v6 + 0x248) + 0x54), 0x27F4D0, v6);
    }
    if (v6 != 0) {
        v40 = i32(v6 + 0x248);
        goto L27F4E8;
    }
L27F4D8:
    v6 = window::held(self);
    if (v6 == 0) return ret(v26);
    v40 = i32(v6 + 0x248);
L27F4E8:
    v26 = call_at(i32(v40 + 0x48), 0x27F4FC, v6, v13, v15);
    return ret(v26);
}
DECOMP_PORT(0027F438, kDiffNoResult)

// WindowRightUp
static void decomp_0027F518(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v6 = window::left(self);
    int32_t v7 = window::top(self);
    int32_t v8 = window::held(self);
    int32_t v10 = b - v6;
    if (v8 != 0) v6 = call_at(i32(widget::kind(v8) + 0x44), 0x27F550, v8, v10, c - v7);
    window::held(self) = 0;
    return ret(v6);
}
DECOMP_PORT(0027F518, kDiffNoResult)

// WindowRightDown
static void decomp_0027F568(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9 = window::held(self);
    if (v9 == 0) {
        int32_t v13 = 0;
        int32_t v15 = b - window::left(self);
        int32_t v17 = c - window::top(self);
        int32_t v20 = call(f_0027EC50, 0x27F5B0, self, v15, v17);
        v9 = v20 * 4;
        if (v20 >= 0) {
            v9 = self + v9;
            v13 = i32(v9 + 0x30);
        }
        window::held(self) = v13;
        if (v13 != 0) {
            v9 = window::focused(self);
            if (v9 != v13) {
                v9 = call_at(i32(i32(v13 + 0x248) + 0x64), 0x27F5E4, v13);
                if (v9 != 0) v9 = call(f_0027ED20, 0x27F5F4, self, v13);
            }
            int32_t v34 = v13;
            if (v13 != 0) v9 = call_at(i32(i32(v13 + 0x248) + 0x40), 0x27F610, v34, v15, v17);
        }
    }
    return ret(v9);
}
DECOMP_PORT(0027F568, kDiffNoResult)

// WindowLeftUp
static void decomp_0027F630(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v6 = window::left(self);
    int32_t v7 = window::top(self);
    int32_t v8 = window::held(self);
    int32_t v10 = b - v6;
    if (v8 != 0) v6 = call_at(i32(widget::kind(v8) + 0x3C), 0x27F668, v8, v10, c - v7);
    window::held(self) = 0;
    return ret(v6);
}
DECOMP_PORT(0027F630, kDiffNoResult)

// WindowLeftDown
static void decomp_0027F680(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v17;
    int32_t v33;
    int32_t v20;
    int32_t v40;
    int32_t v9;
    int32_t v13;
    int32_t v15;
    v9 = window::held(self);
    if (v9 == 0) {
        v13 = 0;
        v15 = b - window::left(self);
        v17 = c - window::top(self);
        v20 = call(f_0027EC50, 0x27F6C8, self, v15, v17);
        if (v20 >= 0) v13 = i32(self + v20 * 4 + 0x30);
        window::held(self) = v13;
        if (v13 == 0) {
            v33 = self;
        } else {
            v33 = self;
            if (call_at(i32(i32(v13 + 0x248) + 0x64), 0x27F6F0, v13) != 0) {
                v9 = window::focused(self);
                if (v9 == v13) goto L27F720;
                v9 = call(f_0027ED20, 0x27F70C, v33, v13);
                goto L27F720;
            }
        }
        v9 = call(f_0027ED20, 0x27F720, v33, 0);
L27F720:
        v40 = v13;
        if (v13 != 0) v9 = call_at(i32(i32(v13 + 0x248) + 0x38), 0x27F73C, v40, v15, v17);
    }
    return ret(v9);
}
DECOMP_PORT(0027F680, kDiffNoResult)

// AlwaysOne
static void decomp_0027F758(void) {
    return ret(1);
}
DECOMP_PORT(0027F758, 0)

// WindowCallAnimation
static void decomp_0027F760(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v4 = window::fade(self);
    if (v4 != 0) v4 = call_at(v4, 0x27F780, b, c, c);
    return ret(v4);
}
DECOMP_PORT(0027F760, kDiffNoResult)

// WindowNothing
static void decomp_0027F790(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0027F790, kDiffNoResult)

// WindowClose
static void decomp_0027F798(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v8 = window::close_function(self);
    if (v8 == 0) {
        v13 = window::widget_count(self);
    } else {
        call_at(v8, 0x27F7C4, self);
        v13 = window::widget_count(self);
    }
    int32_t v14 = v13 - 1;
    if (v14 >= 0) {
        int32_t v17 = v14 * 4;
        for (;;) {
            int32_t v19 = i32(self + v17 + 0x30);
            --v14;
            call_at(i32(i32(v19 + 0x248) + 0x10), 0x27F7F8, v19);
            v17 = v14 * 4;
            if (v14 < 0) break;
        }
    }
    i32(0x4A1AD8) = 1;
    return ret(1);
}
DECOMP_PORT(0027F798, 0)

// WindowOpen
static void decomp_0027F830(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v26;
    int32_t v9 = window::widget_count(self);
    int32_t i = 0;
    if (v9 > 0) {
        v9 = i * 4;
        for (;;) {
            int32_t v12 = self + v9 + 0x30;
            int32_t v13 = i32(v12);
            call_at(i32(i32(v13 + 0x248) + 0xC), 0x27F878, v13);
            if (window::fade(self) == 0) {
                v26 = window::widget_count(self);
            } else {
                call(f_002A0BA0, 0x27F890, i32(i32(v12) + 0x244));
                v26 = window::widget_count(self);
            }
            ++i;
            v9 = i * 4;
            if (i >= v26) break;
        }
    }
    int32_t v29 = window::open_function(self);
    if (v29 != 0) v9 = call_at(v29, 0x27F8B8, v29);
    return ret(v9);
}
DECOMP_PORT(0027F830, kDiffNoResult)

// WindowSetBackdropFunction
static void decomp_0027F8D8(void) {
    const int32_t self = arg(0);
    i32(0x4A1ADC) = self;
    return ret(0x4A0000);
}
DECOMP_PORT(0027F8D8, 0)

// WindowSetFrameFunction
static void decomp_0027F8E8(void) {
    const int32_t self = arg(0);
    i32(0x4A1AE0) = self;
    return ret(0x4A0000);
}
DECOMP_PORT(0027F8E8, 0)

// WindowSetThird
static void decomp_0027F8F8(void) {
    const int32_t self = arg(0);
    i32(0x3D740C) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(0027F8F8, 0)
