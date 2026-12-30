// Widgets that scroll, slide and show movies.
// Files: hscroll.img, hthumb.img, vscroll.img, vthumb.img, arialbd.gtx, button_list.gtx, ps2tbutns.img, ps2butns.img.
// Names it looks up (settings, widgets, parts): button_info.
// Memory it takes, bytes: "WidgetNotify::old_data" 12, "WidgetNotify::old_data" 4.
// State: 0x3DD628, 0x3DD5F0, 0x3DD5E8, 0x3DC980, 0x3DC984, 0x3DD5B0, 0x411320, 0x3DD5F8, 0x3DD620, 0x4116F8.
// Called by: ui_layout, ui_loading, widgets_events, widgets_more, widgets.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/canvas.h"
#include "layout/draw_state.h"
#include "layout/widget.h"

extern "C" {
void f_0012DC38(void), f_0012E7D0(void), f_0012F470(void), f_001347D0(void), f_0026AF90(void), f_00273758(void), f_00273A88(void);
void f_00274938(void), f_00274FC8(void), f_00275010(void), f_00275058(void), f_00275218(void), f_0027B6A8(void), f_0027B7E8(void);
void f_0027ED88(void), f_0027EE68(void), f_0027EF38(void), f_0027FB88(void), f_0027FC80(void), f_0027FD30(void), f_0027FF90(void);
void f_00286B58(void), f_00286E68(void), f_002880C8(void), f_00288C58(void), f_0028A048(void), f_0028BA68(void), f_0028BA78(void);
void f_0028BAF8(void), f_0028C0F8(void), f_0028CA38(void), f_0028CA70(void), f_002912F8(void), f_00294798(void), f_002947A8(void);
void f_002948E8(void), f_00294BC8(void), f_00294C28(void), f_00294D40(void), f_00294D68(void), f_002979A8(void), f_00297BD0(void);
void f_00298900(void), f_00298B00(void), f_00298B08(void), f_0029AD68(void), f_0029B0E8(void), f_0029B2C8(void), f_0029B2D0(void);
void f_0029C968(void), f_0029E6E0(void), f_00331E48(void), f_0033FED0(void), f_00348130(void), f_00348C40(void), f_00349078(void);
void f_00349288(void), f_0034A080(void), f_0034A098(void), f_0034A0B0(void), f_0034A0C8(void), f_0034DFE0(void), f_0034F710(void);
void f_0034F760(void), f_003883B8(void), f_00388538(void), f_003886B0(void), f_00388720(void), f_0039BB28(void), f_0039BD68(void);
void f_003A5E1C(void), f_003A5FD0(void), f_003A7068(void), f_003A778C(void), f_003A78A0(void), f_003A7E80(void);
}

using namespace decomp_lang;

// ScrollBarInit
static void decomp_00284F98(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    int32_t v37;
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x284FDC, self, b, c, b + d, c + e, 0);
    widget::animation(self) = call(f_00273758, 0x284FE4);
    widget::kind(self) = 0x412180;
    if (g != 0) {
        scroll_bar::bar_picture(self) = call(f_00349078, 0x285020, 0x411528 /* "hscroll.img" */);
        v37 = 0x411538 /* "hthumb.img" */;
    } else {
        scroll_bar::bar_picture(self) = call(f_00349078, 0x285004, 0x411508 /* "vscroll.img" */);
        v37 = 0x411518 /* "vthumb.img" */;
    }
    scroll_bar::thumb_picture(self) = call(f_00349078, 0x285034, v37);
    int32_t v49 = widget::left(self);
    int32_t v52 = widget::top(self);
    int32_t v56 = v49 + call_at(i32(widget::kind(self) + 0x74), 0x285050, self);
    int32_t v57 = widget::top(self);
    widget::left(self) = v49;
    widget::right(self) = v56;
    widget::top(self) = v52;
    widget::bottom(self) = v52 + (widget::bottom(self) - v57);
    if (g != 0) {
        int32_t v69 = call(f_0034A080, 0x28509C, scroll_bar::bar_picture(self));
        widget::right(self) = widget::left(self) + (v56 - v49);
        widget::bottom(self) = widget::top(self) + v69;
    } else {
        int32_t v62 = call(f_0034A098, 0x285080, scroll_bar::bar_picture(self));
        widget::right(self) = widget::left(self) + v62;
    }
    scroll_bar::is_level(self) = g;
    scroll_bar::scroll(self) = f;
    int32_t v80 = call(f_0012E7D0, 0x2850D0, 0xC, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
    int32_t v91 = self + widget::watched_count(self) * 0x10;
    i32(v91 + 0x40) = 0xC;
    i32(v91 + 0x38) = f;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v80;
    call(f_003A5E1C, 0x285118, v80, f, 0xC);
    i32(self + 0x258) = 0;
    widget::watched_count(self) = widget::watched_count(self) + 1;
    return ret(self);
}
DECOMP_PORT(00284F98, 0)

// ScrollBarLeftDown
static void decomp_00285150(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r29;
    int32_t v101;
    int32_t v43;
    int32_t v47;
    i32(self + 0x258) = 1;
    if (scroll_bar::is_level(self) != 0) {
        int32_t v67 = call_at(i32(widget::kind(self) + 0x74), 0x2852AC, self, b, c);
        int32_t v70 = scroll_bar::scroll(self);
        int32_t v73 = widget::left(self);
        int32_t v74 = i32(v70);
        int32_t v75 = i32(v70 + 8);
        int32_t v78 = i32(v70 + 4);
        Num r80 = to_float(v75);
        Num r82 = to_float(v67) / to_float(v74);
        r29 = r82 * to_float(v75 + v78);
        int32_t v87 = to_int(r82 * r80);
        Num r88 = bits(to_int(r29));
        if (b < v73 + v87 + 5) {
            v101 = v74 - v78;
            r29 = r80 - to_float(v73 + bits_of(r88) - 5 - (v73 + v87 + 5) + 5) * (1.0f / r82);
        } else {
            if (v73 + bits_of(r88) - 5 >= b) {
                v43 = v87 - b;
                i32(self + 0x260) = v43;
                return ret_f(r29, v43);
            }
            v101 = v74 - v78;
            r29 = r80 + to_float(v73 + bits_of(r88) - 5 - (v73 + v87 + 5) + 5) * (1.0f / r82);
        }
        int32_t v115 = to_int(r29);
        i32(v70 + 8) = v115;
        if (v101 < v115) i32(v70 + 8) = v101;
        v43 = i32(v70 + 8);
        if (v43 < 0) i32(v70 + 8) = 0;
    } else {
        int32_t v11 = scroll_bar::scroll(self);
        int32_t v12 = widget::top(self);
        int32_t v14 = i32(v11);
        int32_t v16 = i32(v11 + 8);
        int32_t v19 = i32(v11 + 4);
        Num r24 = to_float(v16);
        Num r27 = to_float(widget::bottom(self) - v12) / to_float(v14);
        r29 = r27 * to_float(v16 + v19);
        int32_t v31 = to_int(r27 * r24);
        Num r32 = bits(to_int(r29));
        if (c < v12 + v31 + 5) {
            v47 = v14 - v19;
            r29 = r24 - to_float(v12 + bits_of(r32) - 5 - (v12 + v31 + 5) + 5) * (1.0f / r27);
        } else {
            if (v12 + bits_of(r32) - 5 >= c) {
                v43 = v31 - c;
                i32(self + 0x264) = v43;
                return ret_f(r29, v43);
            }
            v47 = v14 - v19;
            r29 = r24 + to_float(v12 + bits_of(r32) - 5 - (v12 + v31 + 5) + 5) * (1.0f / r27);
        }
        int32_t v61 = to_int(r29);
        i32(v11 + 8) = v61;
        if (v47 < v61) i32(v11 + 8) = v47;
        v43 = i32(v11 + 8);
        if (v43 >= 0) {
            i32(self + 0x258) = 0;
            return ret_f(r29, v43);
        }
        i32(v11 + 8) = 0;
    }
    i32(self + 0x258) = 0;
    return ret_f(r29, v43);
}
DECOMP_PORT(00285150, kDiffFloatRet)

// ScrollBarDrawOnCanvas
static void decomp_002853D8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v31;
    i32(frame.sp) = b;
    call(f_00348C40, 0x285418, b);
    if (scroll_bar::is_level(self) != 0) {
        call_at(i32(widget::kind(self) + 0x74), 0x285460, self);
        call(f_0028BAF8, 0x28547C, i32(frame.sp), scroll_bar::bar_picture(self));
        v31 = scroll_bar::scroll(self);
    } else {
        call(f_0028BA78, 0x285444, i32(frame.sp), scroll_bar::bar_picture(self));
        v31 = scroll_bar::scroll(self);
    }
    int32_t v50 = i32(v31);
    int32_t v52 = i32(v31 + 4) < v50;
    if (v52 != 0) {
        if (scroll_bar::is_level(self) != 0) {
            int32_t v192 = call_at(i32(widget::kind(self) + 0x74), 0x285698, self);
            int32_t v195 = scroll_bar::scroll(self);
            int32_t v198 = widget::left(self);
            int32_t v201 = i32(v195 + 8);
            int32_t v205 = widget::top(self);
            Num r206 = to_float(v192) / to_float(i32(v195));
            int32_t v210 = widget::bottom(self);
            int32_t v219 = v198 + to_int(r206 * to_float(v201 + i32(v195 + 4)));
            int32_t v220 = v198 + to_int(r206 * to_float(v201));
            i32(frame.sp + 8) = v220 + 6;
            v52 = v220 + 6 < v219 - 6;
            if (v52 != 0) {
                v52 = v205 + 2 < v210 - 2;
                if (v52 != 0) {
                    if (scroll_bar::thumb_picture(self) != 0) {
                        call(f_0034A080, 0x285750, scroll_bar::bar_picture(self));
                        call(f_0034A080, 0x28575C, scroll_bar::thumb_picture(self));
                        return tail(frame, f_0028BAF8, i32(frame.sp), scroll_bar::thumb_picture(self));
                    }
                    call(f_0033FED0, 0x2857D0, v220 + 5, v205 + 1, v219 - 5, v210 - 1, colours::grey());
                    call(f_0033FED0, 0x2857F0, v220 + 5, v210 - 2, v219 - 5, v210 - 1, colours::dark_grey());
                    call(f_0033FED0, 0x285808, v219 - 6, v205 + 1, v219 - 5, v210 - 1, colours::dark_grey());
                    call(f_0033FED0, 0x285820, v220 + 5, v205 + 1, v219 - 5, v205 + 2, colours::white());
                    return tail(frame, f_0033FED0, v220 + 5, v205 + 1, i32(frame.sp + 8), v210 - 1, colours::white());
                }
            }
        } else {
            int32_t v60 = widget::kind(self);
            int32_t v62 = widget::left(self);
            Num r68 = to_float(widget::bottom(self) - widget::top(self)) / to_float(v50);
            int32_t v69 = call_at(i32(v60 + 0x74), 0x2854E0, self, v60);
            int32_t v72 = scroll_bar::scroll(self);
            int32_t v73 = v62 + v69;
            int32_t v74 = widget::top(self);
            int32_t v76 = i32(v72 + 8);
            int32_t v89 = v74 + to_int(r68 * to_float(v76));
            int32_t v92 = v74 + to_int(r68 * to_float(v76 + i32(v72 + 4)));
            v52 = v89 + 6 < v92 - 6;
            if (v52 != 0) {
                v52 = v62 + 2 < v73 - 2;
                i32(frame.sp + 4) = v62 + 2;
                if (v52 != 0) {
                    if (scroll_bar::thumb_picture(self) != 0) {
                        call(f_0034A098, 0x285574, scroll_bar::bar_picture(self));
                        call(f_0034A098, 0x285580, scroll_bar::thumb_picture(self));
                        return tail(frame, f_0028BA78, i32(frame.sp), scroll_bar::thumb_picture(self));
                    }
                    call(f_0033FED0, 0x2855F4, v62 + 1, v89 + 5, v73 - 1, v92 - 5, colours::grey());
                    call(f_0033FED0, 0x285614, v62 + 1, v92 - 6, v73 - 1, v92 - 5, colours::dark_grey());
                    call(f_0033FED0, 0x28562C, v73 - 2, v89 + 5, v73 - 1, v92 - 5, colours::dark_grey());
                    call(f_0033FED0, 0x285644, v62 + 1, v89 + 5, v73 - 1, v89 + 6, colours::white());
                    return tail(frame, f_0033FED0, v62 + 1, v89 + 5, i32(frame.sp + 4), v92 - 5, colours::white());
                }
            }
        }
    }
    return ret(v52);
}
DECOMP_PORT(002853D8, 0)

// ScrollBarDraw
static void decomp_002858A0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    Num r136;
    Num r138;
    int32_t v139;
    Num r140;
    Num r141;
    int32_t v2 = draw_state::screen_width();
    int32_t v5 = draw_state::screen_height();
    int32_t v14 = (int32_t)((uint32_t)v5 >> 0x1F);
    int32_t v30 = widget::top(self);
    int32_t v31 = widget::left(self) - ((v2 + (int32_t)((uint32_t)v2 >> 0x1F)) >> 1);
    int32_t v38 = i32(widget::kind(self) + 0x74);
    f32(frame.sp + 4) = to_float(((v5 + v14) >> 1) - v30);
    f32(frame.sp) = to_float(v31);
    int32_t v40 = call_at(v38, 0x285948, self, v14, v31, v30);
    call(f_0034A0C8, 0x285984, scroll_bar::bar_picture(self), 0, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(0.0f), Num(to_float(v40)), Num(to_float(widget::bottom(self) - widget::top(self))));
    int32_t v58 = scroll_bar::scroll(self);
    int32_t v59 = i32(v58);
    int32_t v61 = i32(v58 + 4) < v59;
    if (v61 != 0) {
        if (scroll_bar::is_level(self) != 0) {
            int32_t v195 = call_at(i32(widget::kind(self) + 0x74), 0x285B98, self);
            int32_t v198 = scroll_bar::scroll(self);
            int32_t v201 = widget::left(self);
            int32_t v204 = i32(v198 + 8);
            int32_t v208 = widget::top(self);
            Num r209 = to_float(v195) / to_float(i32(v198));
            int32_t v213 = widget::bottom(self);
            int32_t v222 = v201 + to_int(r209 * to_float(v204 + i32(v198 + 4)));
            int32_t v223 = v201 + to_int(r209 * to_float(v204));
            i32(frame.sp + 0x14) = v223 + 6;
            v61 = v223 + 6 < v222 - 6;
            if (v61 == 0) return ret(v61);
            v61 = v208 + 2 < v213 - 2;
            if (v61 == 0) return ret(v61);
            if (scroll_bar::thumb_picture(self) == 0) {
                call(f_00331E48, 0x285CE8, 0x411548 /* "_wid: ScrollBar, no slider(thumb), using 2D Draw" */, v204, v213, v208);
                call(f_0033FED0, 0x285D04, v223 + 5, v208 + 1, v222 - 5, v213 - 1, colours::grey());
                call(f_0033FED0, 0x285D1C, v223 + 5, v213 - 2, v222 - 5, v213 - 1, colours::dark_grey());
                call(f_0033FED0, 0x285D34, v222 - 6, v208 + 1, v222 - 5, v213 - 1, colours::dark_grey());
                call(f_0033FED0, 0x285D4C, v223 + 5, v208 + 1, v222 - 5, v208 + 2, colours::white());
                v61 = call(f_0033FED0, 0x285D64, v223 + 5, v208 + 1, i32(frame.sp + 0x14), v213 - 1, colours::white());
                return ret(v61);
            }
            int32_t v233 = scroll_bar::bar_picture(self);
            i32(frame.sp + 0x18) = frame.sp + 4;
            int32_t v234 = call(f_0034A080, 0x285C54, v233);
            int32_t v242 = v234 - call(f_0034A080, 0x285C60, scroll_bar::thumb_picture(self));
            call(f_002979A8, 0x285C84, frame.sp, i32(frame.sp + 0x18), v223 + 5, v208 + ((v242 + (int32_t)((uint32_t)v242 >> 0x1F)) >> 1) + 1);
            Num r257 = f32(frame.sp);
            Num r258 = f32(frame.sp + 4);
            r138 = to_float(call(f_0034A080, 0x285CA4, scroll_bar::thumb_picture(self)));
            v139 = scroll_bar::thumb_picture(self);
            r140 = r257;
            r141 = r258;
            r136 = to_float(v222 - 5 - (v223 + 5));
        } else {
            int32_t v69 = widget::kind(self);
            int32_t v71 = widget::left(self);
            Num r77 = to_float(widget::bottom(self) - widget::top(self)) / to_float(v59);
            int32_t v78 = call_at(i32(v69 + 0x74), 0x2859E8, self, v69);
            int32_t v81 = scroll_bar::scroll(self);
            int32_t v82 = v71 + v78;
            int32_t v83 = widget::top(self);
            int32_t v85 = i32(v81 + 8);
            int32_t v98 = v83 + to_int(r77 * to_float(v85));
            int32_t v100 = v83 + to_int(r77 * to_float(v85 + i32(v81 + 4)));
            i32(frame.sp + 8) = v98 + 6;
            v61 = v98 + 6 < v100 - 6;
            if (v61 == 0) return ret(v61);
            v61 = v71 + 2 < v82 - 2;
            i32(frame.sp + 0xC) = v71 + 2;
            if (v61 == 0) return ret(v61);
            if (scroll_bar::thumb_picture(self) == 0) {
                call(f_00331E48, 0x285B08, 0x411548 /* "_wid: ScrollBar, no slider(thumb), using 2D Draw" */, frame.sp + 4, v82);
                call(f_0033FED0, 0x285B24, v71 + 1, v98 + 5, v82 - 1, v100 - 5, colours::grey());
                call(f_0033FED0, 0x285B3C, v71 + 1, v100 - 6, v82 - 1, v100 - 5, colours::dark_grey());
                call(f_0033FED0, 0x285B54, v82 - 2, v98 + 5, v82 - 1, v100 - 5, colours::dark_grey());
                call(f_0033FED0, 0x285B6C, v71 + 1, v98 + 5, v82 - 1, i32(frame.sp + 8), colours::white());
                v61 = call(f_0033FED0, 0x285B84, v71 + 1, v98 + 5, i32(frame.sp + 0xC), v100 - 5, colours::white());
                return ret(v61);
            }
            int32_t v108 = scroll_bar::bar_picture(self);
            i32(frame.sp + 0x10) = frame.sp + 4;
            int32_t v109 = call(f_0034A098, 0x285A84, v108);
            int32_t v117 = v109 - call(f_0034A098, 0x285A90, scroll_bar::thumb_picture(self));
            call(f_002979A8, 0x285AB4, frame.sp, i32(frame.sp + 0x10), v71 + ((v117 + (int32_t)((uint32_t)v117 >> 0x1F)) >> 1) + 1, v98 + 5);
            Num r129 = f32(frame.sp);
            Num r130 = f32(frame.sp + 4);
            r136 = to_float(call(f_0034A098, 0x285AC4, scroll_bar::thumb_picture(self)));
            r138 = to_float(v100 - 5 - (v98 + 5));
            v139 = scroll_bar::thumb_picture(self);
            r140 = r129;
            r141 = r130;
        }
        v61 = call(f_0034A0C8, 0x285CCC, v139, 0, r140, r141, Num(0.0f), r136, r138);
    }
    return ret(v61);
}
DECOMP_PORT(002858A0, 0)

// PageForgetWatched
static void decomp_00285DA8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0027FF90, i32(self + 0x10), b);
}
DECOMP_PORT(00285DA8, 0)

// PageAddItems
static void decomp_00285DB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0026AF90, i32(i32(self + 0x10) + 0x34), b);
}
DECOMP_PORT(00285DB0, 0)

// MenuInit
static void decomp_00285DC0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x285E20, self, b, c, b + d, c + e + 0x64, 0);
    int32_t v33 = call(f_00273758, 0x285E28);
    i32(self + 0x24C) = f;
    i32(self + 0x250) = 0;
    widget::animation(self) = v33;
    widget::kind(self) = 0x412000;
    int32_t v43 = call(f_0012E7D0, 0x285E58, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 0;
    int32_t v55 = widget::watched_count(self) * 0x10;
    i32(self + v55 + 0x40) = 4;
    i32(self + v55 + 0x38) = f + 0x124;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v43;
    call(f_003A5E1C, 0x285EA8, v43, f + 0x124, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    int32_t v68 = call(f_0012E7D0, 0x285EC0, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 1;
    int32_t v79 = widget::watched_count(self) * 0x10;
    i32(self + v79 + 0x40) = 4;
    i32(self + v79 + 0x38) = self + 0x254;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v68;
    call(f_003A5E1C, 0x285F0C, v68, self + 0x254, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    int32_t v92 = call(f_0012E7D0, 0x285F24, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(self + widget::watched_count(self) * 0x10 + 0x3C) = 2;
    int32_t v103 = widget::watched_count(self) * 0x10;
    i32(self + v103 + 0x40) = 4;
    i32(self + v103 + 0x38) = self + 0x258;
    i32(self + widget::watched_count(self) * 0x10 + 0x44) = v92;
    call(f_003A5E1C, 0x285F70, v92, self + 0x258, 4);
    i32(self + 0x254) = -1;
    i32(self + 0x258) = -1;
    widget::watched_count(self) = widget::watched_count(self) + 1;
    return ret(self);
}
DECOMP_PORT(00285DC0, 0)

// MenuDrawOnCanvas
static void decomp_00285FC0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v22;
    int32_t v25;
    int32_t v26;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    int32_t v51;
    int32_t v53;
    int32_t v60;
    int32_t v71;
    int32_t v78;
    int32_t v79;
    int32_t v80;
    int32_t v103;
    int32_t v107;
    uint64_t v114;
    v11 = 0;
    call(f_00348C40, 0x285FFC, b);
    v22 = widget::left(self);
    v25 = widget::top(self);
    v26 = call_at(i32(widget::kind(self) + 0x74), 0x286014, self);
    call(f_0033FED0, 0x286034, v22, v25, v22 + v26, widget::top(self) + 0xA, colours::red());
    v39 = i32(self + 0x24C);
    v40 = widget::top(self);
    v41 = i32(v39 + 0x120);
    v42 = widget::left(self);
    if (v41 > 0) {
        i32(frame.sp + 4) = v40 + 2;
        for (;;) {
            i32(frame.sp) = v42 + 2;
            v51 = v11 * 0x24 + v39;
            v53 = i32(v51);
            call(f_00348130, 0x286080, i32(frame.sp), i32(frame.sp + 4), v51 + 4, colours::black());
            v60 = v42 + 0x32;
            if (v11 == i32(self + 0x254)) {
                v71 = 0;
                call(f_0033FED0, 0x2860BC, v42, v40 + 0xA, v60, v40 + i32(v53 + 8) * 0xA + 0xA, colours::white());
                v78 = v11 + 1;
                if (i32(v53 + 8) > 0) {
                    v79 = i32(self + 0x258);
                    for (;;) {
                        v80 = v71 + 1;
                        if (v71 == v79) call(f_0033FED0, 0x286108, v42 + 1, v71 * 0xA + v40 + 0xB, v42 + 0x31, v80 * 0xA + v40 + 9, colours::black());
                        v103 = v71 * 0xA;
                        v107 = call(f_00274938, 0x28612C, v53, v71);
                        if (v71 == i32(self + 0x258)) {
                            v114 = colours::cyan();
                        } else {
                            v114 = colours::black();
                        }
                        v71 = v80;
                        call(f_00348130, 0x28615C, i32(frame.sp), v103 + v40 + 0xC, v107, v114);
                        if (v71 >= i32(v53 + 8)) {
                            v39 = i32(self + 0x24C);
                            goto L28617C;
                        }
                        v79 = i32(self + 0x258);
                    }
                }
            }
            v78 = v11 + 1;
            v39 = i32(self + 0x24C);
L28617C:
            v11 = v78;
            v41 = v11 < i32(v39 + 0x120);
            v42 = v60;
            if (v41 == 0) break;
        }
    }
    return ret(v41);
}
DECOMP_PORT(00285FC0, 0)

// MenuMouseMove
static void decomp_002861C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v8;
    int32_t v2 = i32(self + 0x250);
    if (v2 != 0) {
        int32_t v3 = i32(self + 0x24C);
        if (i32(self + 0x254) < i32(v3 + 0x120)) {
            v8 = widget::top(self);
        } else {
            i32(self + 0x254) = -1;
            v8 = widget::top(self);
        }
        v2 = c < v8 + 0xA;
        if (v2 == 0) {
            int32_t v20 = i32(self + 0x254);
            if (v20 >= 0) {
                int32_t v22 = widget::left(self);
                v2 = -1;
                if (b >= v22 + v20 * 0x32) {
                    if (v22 + v20 * 0x32 + 0x32 < b) {
                        v2 = -1;
                    } else {
                        int32_t v35 = c - v8;
                        int32_t v46 = i32(v20 * 0x24 + v3);
                        if (quotient(v35 - 0xA, 0xA) < 0) {
                            v2 = -1;
                        } else {
                            v2 = -1;
                            if (quotient(v35 - 0xA, 0xA) < i32(v46 + 8)) {
                                i32(self + 0x258) = quotient(v35 - 0xA, 0xA);
                                return ret(v2);
                            }
                        }
                    }
                }
                i32(self + 0x258) = v2;
            }
        } else {
            v2 = b - widget::left(self);
            int32_t v14 = quotient(v2, 0x32);
            if (v14 >= 0) {
                v2 = -1;
                if (v14 < i32(v3 + 0x120)) {
                    i32(self + 0x254) = v14;
                    i32(self + 0x258) = v2;
                    return ret(v2);
                }
            }
        }
    }
    return ret(v2);
}
DECOMP_PORT(002861C0, 0)

// ImageWidgetDestroy
static void decomp_002862C8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x4131F8;
    int32_t v9 = i32(self + 0x24C);
    if (v9 != 0) call_at(i32(i32(v9) + 8), 0x286304, v9, 3);
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(002862C8, 0)

// ImageWidgetMarkChanged
static void decomp_00286320(void) {
    const int32_t self = arg(0);
    if (widget::is_shown(self) != 0) widget::needs_draw(self) = 1;
    return ret(1);
}
DECOMP_PORT(00286320, 0)

// TextImageDestroy
static void decomp_00286338(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4132D0;
    call(f_00298B00, 0x286364, i32(self + 4));
    return tail(frame, f_0027B6A8, self, b);
}
DECOMP_PORT(00286338, 0)

// ArtImageDestroy
static void decomp_00286380(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4132A8;
    int32_t v9 = i32(self + 4);
    if (v9 != 0) call(f_0029C968, 0x2863B4, v9);
    return tail(frame, f_0027B6A8, self, b);
}
DECOMP_PORT(00286380, 0)

// PictureImageDestroy
static void decomp_002863D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x413280;
    call(f_00349288, 0x2863FC, i32(self + 4));
    return tail(frame, f_0027B6A8, self, b);
}
DECOMP_PORT(002863D0, 0)

// CircleListDestroy
static void decomp_00286418(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411F80;
    call(f_00298B00, 0x286444, i32(self + 0x250));
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00286418, 0)

// CircleListDraw
static void decomp_00286460(void) {
    Frame frame(0x1B0);
    const int32_t self = arg(0);
    Num r256;
    Num r257;
    Num r258;
    Num r259;
    Num r260;
    Num r263;
    Num r264;
    Num r270;
    Num r271;
    Num r272;
    Num r273;
    Num r276;
    Num r279;
    Num r280;
    int32_t v25;
    int32_t v26;
    Num r28;
    Num r29;
    Num r283;
    Num r284;
    Num r32;
    int32_t i;
    Num r285;
    Num r35;
    int32_t v36;
    int32_t v37;
    Num r288;
    int32_t v39;
    Num r291;
    int32_t v41;
    Num r294;
    Num r295;
    Num r296;
    Num r297;
    Num r298;
    Num r305;
    Num r52;
    Num r309;
    Num r310;
    Num r311;
    Num r315;
    int32_t j;
    Num r319;
    Num r66;
    Num r68;
    Num r70;
    int32_t v75;
    int32_t v80;
    Num r91;
    int32_t k;
    int32_t v96;
    int32_t v106;
    int32_t v116;
    Num r118;
    uint64_t v120;
    uint64_t v121;
    uint64_t v122;
    uint64_t v124;
    int32_t v134;
    int32_t v137;
    Num r138;
    Num r139;
    Num r140;
    Num r174;
    Num r175;
    Num r179;
    Num r184;
    Num r189;
    Num r194;
    Num r197;
    Num r198;
    Num r199;
    Num r200;
    Num r201;
    Num r202;
    Num r203;
    Num r204;
    Num r205;
    Num r209;
    Num r213;
    Num r217;
    Num r218;
    Num r219;
    Num r220;
    Num r224;
    Num r228;
    Num r243;
    Num r248;
    Num r251;
    Num r252;
    Num r253;
    Num r254;
    Num r255;
    v25 = i32(i32(self + 0x24C) + 8);
    call(f_0029E6E0, 0x2864C4);
    v26 = result();
    r28 = result_f();
    r29 = f32(self + 0x25C);
    if (v25 > 0) {
        r32 = 0.0f;
        i = 0;
        if (v25 <= 0) {
            r35 = to_float(v25);
            v36 = frame.sp + 0xA0;
            v37 = frame.sp + 0xA4;
            r52 = f32(self + 0x258);
        } else {
            r35 = to_float(v25);
            v36 = frame.sp + 0xA0;
            v37 = frame.sp + 0xA4;
            for (;;) {
                v39 = i;
                ++i;
                v41 = call(f_00273A88, 0x28650C, i32(self + 0x24C), v39, 0);
                r32 += call_f(f_0029B2D0, 0x286520, i32(self + 0x250), v41, Num(1.0f));
                if (i >= v25) {
                    r52 = f32(self + 0x258);
                    break;
                }
            }
        }
        j = 0;
        r66 = 0.0f;
        r68 = (r52 * 6.2831855f - r32) / r35;
        r70 = r32 + r68 * r35;
        call(f_002979A8, 0x286598, v36, v37, widget::left(self), widget::top(self));
        v75 = call(f_00294D40, 0x2865A0);
        i32(frame.sp + 0xA8) = v75;
        v80 = call(f_00294C28, 0x2865B0, v75, Num(f32(v75 + 0x30)));
        if (v25 > 0) {
            i32(frame.sp + 0xAC) = frame.sp + 0x20;
            i32(frame.sp + 0xB0) = frame.sp + 0x30;
            r91 = r66;
            for (;;) {
                k = 0;
                v96 = call(f_00273A88, 0x2865F4, i32(self + 0x24C), j, 0);
                ++j;
                for (;;) {
                    v106 = v96 + k;
                    if (k >= call(f_003A78A0, 0x286AE0, v96)) {
                        r66 += r68;
                        if (j < v25) break;
                        goto L286AF8;
                    }
                    call(f_003A7068, 0x286618, frame.sp, 0x4115E8, i8(v106), 0x410000);
                    ++k;
                    v116 = i32(frame.sp + 0xA8);
                    r118 = -6.2831855f / r70 * r66 + -r29 * r28;
                    v120 = u64(v116 + 8);
                    v121 = u64(v116 + 0x10);
                    v122 = u64(v116 + 0x18);
                    u64(v80) = u64(v116);
                    u64(v80 + 8) = v120;
                    u64(v80 + 0x10) = v121;
                    u64(v80 + 0x18) = v122;
                    v124 = u64(v116 + 0x28);
                    u64(v80 + 0x20) = u64(v116 + 0x20);
                    u64(v80 + 0x28) = v124;
                    call(f_003A5FD0, 0x286694, i32(frame.sp + 0xAC), 0, 0xC);
                    f32(frame.sp + 0x20) = f32(frame.sp + 0xA0);
                    f32(frame.sp + 0x24) = f32(frame.sp + 0xA4);
                    v134 = i32(frame.sp + 0xAC);
                    u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
                    i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
                    v137 = i32(frame.sp + 0xB0);
                    r138 = f32(frame.sp + 0x14);
                    r139 = f32(frame.sp + 0x18);
                    r140 = f32(frame.sp + 0x10);
                    f32(frame.sp + 0x30) = r140 * f32(v80) + r138 * f32(v80 + 0xC) + r139 * f32(v80 + 0x18);
                    f32(v137 + 4) = r140 * f32(v80 + 4) + r138 * f32(v80 + 0x10) + r139 * f32(v80 + 0x1C);
                    f32(v137 + 8) = f32(frame.sp + 0x10) * f32(v80 + 8) + f32(frame.sp + 0x14) * f32(v80 + 0x14) + f32(frame.sp + 0x18) * f32(v80 + 0x20);
                    f32(v80 + 0x24) = f32(v80 + 0x24) + f32(frame.sp + 0x30);
                    f32(v80 + 0x28) = f32(v80 + 0x28) + f32(frame.sp + 0x34);
                    f32(v80 + 0x2C) = f32(v80 + 0x2C) + f32(frame.sp + 0x38);
                    call(f_003A5FD0, 0x28676C, v134, 0, 0xC);
                    r174 = f32(frame.sp + 0x24);
                    r175 = f32(frame.sp + 0x20);
                    f32(frame.sp + 0x28) = r118;
                    r179 = call_f(f_0039BB28, 0x286780, r174);
                    r184 = call_f(f_0039BD68, 0x28678C, r174);
                    f32(frame.sp + 0x40) = r179;
                    i32(frame.sp + 0x44) = 0;
                    i32(frame.sp + 0x4C) = 0;
                    f32(frame.sp + 0x48) = -r184;
                    f32(frame.sp + 0x50) = 1.0f;
                    f32(frame.sp + 0x58) = r184;
                    f32(frame.sp + 0x60) = r179;
                    i32(frame.sp + 0x54) = 0;
                    i32(frame.sp + 0x5C) = 0;
                    r189 = call_f(f_0039BB28, 0x2867BC, r175);
                    r194 = call_f(f_0039BD68, 0x2867C8, r175);
                    f32(frame.sp + 0x90) = r189;
                    f32(frame.sp + 0x80) = r189;
                    f32(frame.sp + 0x70) = 1.0f;
                    i32(frame.sp + 0x74) = 0;
                    i32(frame.sp + 0x78) = 0;
                    f32(frame.sp + 0x8C) = -r194;
                    i32(frame.sp + 0x7C) = 0;
                    f32(frame.sp + 0x84) = r194;
                    i32(frame.sp + 0x88) = 0;
                    r197 = f32(frame.sp + 0x40);
                    r198 = f32(frame.sp + 0x78);
                    r199 = f32(frame.sp + 0x80);
                    r200 = f32(frame.sp + 0x84);
                    r201 = f32(frame.sp + 0x74);
                    r202 = f32(frame.sp + 0x7C);
                    r203 = f32(frame.sp + 0x4C);
                    r204 = f32(frame.sp + 0x58);
                    r205 = f32(frame.sp + 0x88);
                    r209 = f32(frame.sp + 0x8C);
                    r213 = f32(frame.sp + 0x90);
                    r217 = f32(frame.sp + 0x50);
                    r218 = f32(frame.sp + 0x5C);
                    r219 = f32(frame.sp + 0x44);
                    r220 = f32(frame.sp + 0x48);
                    r224 = f32(frame.sp + 0x54);
                    r228 = f32(frame.sp + 0x60);
                    f32(frame.sp + 0x40) = r197 * 1.0f + r203 * r201 + r204 * r198;
                    f32(frame.sp + 0x4C) = r197 * r202 + r203 * r199 + r204 * r200;
                    f32(frame.sp + 0x58) = r197 * r205 + r203 * r209 + r204 * r213;
                    f32(frame.sp + 0x44) = r219 * 1.0f + r217 * r201 + r218 * r198;
                    f32(frame.sp + 0x50) = r219 * r202 + r217 * r199 + r218 * r200;
                    f32(frame.sp + 0x5C) = r219 * r205 + r217 * r209 + r218 * r213;
                    f32(frame.sp + 0x48) = r220 * 1.0f + r224 * r201 + r228 * r198;
                    f32(frame.sp + 0x54) = r220 * r202 + r224 * r199 + r228 * r200;
                    f32(frame.sp + 0x60) = r220 * r205 + r224 * r209 + r228 * r213;
                    r243 = call_f(f_0039BB28, 0x2868CC, r118);
                    r248 = call_f(f_0039BD68, 0x2868D8, r118);
                    f32(frame.sp + 0x70) = r243;
                    f32(frame.sp + 0x80) = r243;
                    f32(frame.sp + 0x74) = r248;
                    i32(frame.sp + 0x78) = 0;
                    f32(frame.sp + 0x7C) = -r248;
                    i32(frame.sp + 0x84) = 0;
                    i32(frame.sp + 0x88) = 0;
                    i32(frame.sp + 0x8C) = 0;
                    f32(frame.sp + 0x90) = 1.0f;
                    r251 = f32(frame.sp + 0x74);
                    r252 = f32(frame.sp + 0x40);
                    r253 = f32(frame.sp + 0x78);
                    r254 = f32(frame.sp + 0x80);
                    r255 = f32(frame.sp + 0x84);
                    r256 = f32(frame.sp + 0x70);
                    r257 = f32(frame.sp + 0x7C);
                    r258 = f32(frame.sp + 0x4C);
                    r259 = f32(frame.sp + 0x58);
                    r260 = f32(frame.sp + 0x88);
                    r263 = r252 * r257 + r258 * r254 + r259 * r255;
                    r264 = f32(frame.sp + 0x8C);
                    r270 = r252 * r260 + r258 * r264 + r259 * 1.0f;
                    r271 = f32(frame.sp + 0x50);
                    r272 = f32(frame.sp + 0x5C);
                    r273 = f32(frame.sp + 0x44);
                    r276 = r273 * r260 + r271 * r264 + r272 * 1.0f;
                    r279 = r273 * r256 + r271 * r251 + r272 * r253;
                    r280 = f32(frame.sp + 0x48);
                    r283 = r273 * r257 + r271 * r254 + r272 * r255;
                    r284 = f32(frame.sp + 0x54);
                    r285 = f32(frame.sp + 0x60);
                    f32(frame.sp + 0x40) = r252 * r256 + r258 * r251 + r259 * r253;
                    r288 = r280 * r256 + r284 * r251 + r285 * r253;
                    r291 = r280 * r257 + r284 * r254 + r285 * r255;
                    f32(frame.sp + 0x58) = r270;
                    f32(frame.sp + 0x4C) = r263;
                    r294 = r280 * r260 + r284 * r264 + r285 * 1.0f;
                    f32(frame.sp + 0x44) = r279;
                    f32(frame.sp + 0x50) = r283;
                    f32(frame.sp + 0x5C) = r276;
                    f32(frame.sp + 0x48) = r288;
                    f32(frame.sp + 0x54) = r291;
                    f32(frame.sp + 0x60) = r294;
                    r295 = f32(frame.sp + 0x40);
                    r296 = f32(v80 + 0xC);
                    r297 = f32(v80 + 0x18);
                    r298 = f32(v80);
                    r305 = f32(v80 + 4);
                    r309 = f32(v80 + 0x10);
                    r310 = f32(v80 + 0x1C);
                    r311 = f32(v80 + 8);
                    r315 = f32(v80 + 0x14);
                    r319 = f32(v80 + 0x20);
                    f32(v80) = r298 * r295 + r296 * r279 + r297 * r288;
                    f32(v80 + 0xC) = r298 * r263 + r296 * r283 + r297 * r291;
                    f32(v80 + 0x18) = r298 * r270 + r296 * r276 + r297 * r294;
                    f32(v80 + 4) = r305 * r295 + r309 * r279 + r310 * r288;
                    f32(v80 + 0x10) = r305 * r263 + r309 * r283 + r310 * r291;
                    f32(v80 + 0x1C) = r305 * r270 + r309 * r276 + r310 * r294;
                    f32(v80 + 8) = r311 * r295 + r315 * r279 + r319 * r288;
                    f32(v80 + 0x14) = r311 * r263 + r315 * r283 + r319 * r291;
                    f32(v80 + 0x20) = r311 * r270 + r315 * r276 + r319 * r294;
                    call(f_00294D68, 0x286A94, v80);
                    call(f_0029B0E8, 0x286ABC, frame.sp, i32(self + 0x250), i32(self + 0x254), 9, r91, Num(f32(self + 0x258)), Num(1.0f), r91, Num(1.0f));
                    call(f_00294798, 0x286AC4);
                    r66 += call_f(f_0029B2D0, 0x286AD4, i32(self + 0x250), frame.sp, Num(1.0f));
                }
            }
        }
L286AF8:
        v26 = call(f_00294BC8, 0x286B00, v80);
    }
    return ret(v26);
}
DECOMP_PORT(00286460, 0)

// BottomBarInit
static void decomp_00286B58(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    widget::kind(self) = 0x413380;
    call(f_002912F8, 0x286BC0, self, b, c, 0, 0, 0);
    widget::animation(self) = call(f_00273758, 0x286BD0);
    i32(self + 0x2D4) = e;
    int32_t v41 = i32(d + 8);
    widget::kind(self) = 0x411F00;
    i32(self + 0x2D0) = v41;
    i32(self + 0x464) = call(f_00298900, 0x286BFC, 0x4115F0 /* "arialbd.gtx" */);
    f32(self + 0x468) = 18.0f;
    f32(self + 0x46C) = 1.0f;
    i32(self + 0x2D8) = 0;
    if (i32(self + 0x2D0) <= 0) {
        i32(self + 0x24C) = 0;
        i32(self + 0x35C) = 0;
        i32(self + 0x3E0) = -1;
    } else {
        i32(frame.sp) = 0;
        int32_t v54 = call(f_00273A88, 0x286C30, d, 0, frame.sp);
        int32_t v57 = i32(frame.sp);
        if ((v57 & 3) != 1) i32(self + 0x2D8) = 1;
        i32(self + 0x3E0) = (v57 & 0xFC) >> 2;
        Num r68 = call_f(f_0029B2D0, 0x286C64, i32(self + 0x464), v54, Num(1.0f));
        i32(self + 0x24C) = v54;
        f32(self + 0x35C) = f32(self + 0x46C) * r68;
    }
    int32_t v71 = 1;
    int32_t v72 = self + 0x3E4;
    int32_t v73 = self + 0x360;
    int32_t v74 = self + 0x250;
    int32_t v76 = self + 0x2DC;
    for (;;) {
        int32_t v78 = v71 < i32(self + 0x2D0);
        i32(v76) = 0;
        if (v78 == 0) {
            i32(v74) = 0;
            i32(v73) = 0;
            i32(v72) = -1;
        } else {
            i32(frame.sp) = 0;
            int32_t v82 = call(f_00273A88, 0x286CC4, d, v71, frame.sp);
            int32_t v85 = i32(frame.sp);
            if ((v85 & 3) != 1) i32(v76) = 1;
            int32_t v90 = i32(self + 0x464);
            i32(v72) = (v85 & 0xFC) >> 2;
            Num r97 = call_f(f_0029B2D0, 0x286CFC, v90, v82, Num(1.0f));
            Num r98 = f32(self + 0x46C);
            i32(v74) = v82;
            f32(v73) = r98 * r97;
        }
        int32_t v100 = i32(self + 0x2D0);
        int32_t v101 = v71 + 1;
        i32(v76 + 4) = 0;
        if (v101 >= v100) {
            i32(v74 + 4) = 0;
            i32(v73 + 4) = 0;
            i32(v72 + 4) = -1;
        } else {
            i32(frame.sp) = 0;
            int32_t v105 = call(f_00273A88, 0x286D40, d, v101, frame.sp);
            int32_t v108 = i32(frame.sp);
            if ((v108 & 3) != 1) i32(v76 + 4) = 1;
            int32_t v113 = i32(self + 0x464);
            i32(v72 + 4) = (v108 & 0xFC) >> 2;
            Num r120 = call_f(f_0029B2D0, 0x286D78, v113, v105, Num(1.0f));
            Num r121 = f32(self + 0x46C);
            i32(v74 + 4) = v105;
            f32(v73 + 4) = r121 * r120;
        }
        v71 += 2;
        v72 += 8;
        v73 += 8;
        v74 += 8;
        v76 += 8;
        if (v71 >= 0x21) {
            i32(self + 0x484) = 0;
            f32(self + 0x474) = 0.0f;
            f32(self + 0x470) = -240.0f;
            f32(self + 0x47C) = 0.0f;
            f32(self + 0x478) = 0.0f;
            call(f_0028CA38, 0x286DDC);
            return ret(self);
        }
    }
}
DECOMP_PORT(00286B58, 0)

// BottomBarDestroy
static void decomp_00286E18(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411F00;
    call(f_00298B00, 0x286E44, i32(self + 0x464));
    i32(self + 0x464) = 0;
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00286E18, 0)

// BottomBarDraw
static void decomp_00286E68(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    int32_t v7;
    Num r39;
    int32_t v40;
    Num r41;
    int32_t v42;
    Num r43;
    int32_t v44;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v48;
    Num r53;
    int32_t v55;
    int32_t v59;
    int32_t v62;
    int32_t v80;
    int32_t v105;
    int32_t v110;
    int32_t v113;
    Num r116;
    int32_t v118;
    Num r123;
    Num r129;
    int32_t v130;
    Num r146;
    Num r147;
    Num r149;
    int32_t v208;
    v7 = 0;
    call(f_0034F760, 0x286EC4);
    call(f_0034DFE0, 0x286ECC, 8);
    call(f_0034DFE0, 0x286ED4, 4);
    r39 = f32(self + 0x470);
    v40 = i32(self + 0x2D0);
    r41 = 240.0f - to_float(widget::top(self));
    v42 = v40;
    r43 = r39;
    if (v42 <= 0) {
        v45 = self + 0x35C;
        r53 = f32(self + 0x468);
        v46 = self + 0x24C;
        v105 = i32(i32(self + 0x2D4));
    } else {
        v44 = i32(self + 0x2D4);
        v45 = self + 0x35C;
        v46 = self + 0x24C;
        v47 = i32(v44);
        for (;;) {
            v48 = v7 * 4;
            if (v7 != v47) {
                v62 = v46 + v48;
                call(f_0029B0E8, 0x286F94, i32(v62), i32(self + 0x464), (int32_t)0xFF000000u, 0xC, Num(r39 + 2.0f), Num(r41 - 2.0f), Num(f32(self + 0x46C)), Num(0.0f), Num(1.0f));
                v80 = call(f_0028CA70, 0x286FA0, self, v7);
                call(f_0029B0E8, 0x286FC8, i32(v62), i32(self + 0x464), v80, 0xC, r39, r41, Num(f32(self + 0x46C)), Num(0.0f), Num(1.0f));
                v55 = v7 + 1;
                r53 = f32(self + 0x468);
                v40 = i32(self + 0x2D0);
                r39 += f32(v45 + v48) * 0.5f + r53;
                if (v55 >= v40) {
                    v44 = i32(self + 0x2D4);
                    goto L287018;
                }
                v59 = v55 * 4;
                v44 = i32(self + 0x2D4);
            } else {
                r53 = f32(self + 0x468);
                v55 = v7 + 1;
                r43 = r39;
                r39 += f32(v45 + v7 * 4) * 0.5f + r53;
                if (v55 >= v42) goto L287018;
                v59 = v55 * 4;
            }
            r39 += f32(v45 + v59) * 0.5f;
L287018:
            v7 = v55;
            v42 = v40;
            if (v7 >= v42) {
                v105 = i32(v44);
                break;
            }
            v47 = i32(v44);
        }
    }
    v110 = v105 * 4;
    v113 = v45 + v110;
    r116 = r41 - 4.0f;
    v118 = v46 + v110;
    r123 = r41 - 2.0f;
    r129 = r43 - f32(v113) * 0.5f - r53 * 0.5f + 4.0f;
    v130 = call(f_0029B2C8, 0x2870AC, i32(self + 0x464));
    r146 = r129 + (f32(v113) + f32(self + 0x468));
    r147 = r41 - (to_float(v130) * f32(self + 0x46C) + 2.0f);
    r149 = r147 - 4.0f;
    call(f_00297BD0, 0x2870FC, (int32_t)0x96646464u, r129, r123, r146, r149, Num(0.0f));
    call(f_00297BD0, 0x28711C, (int32_t)0x96282828u, r129, r123, Num(r129 + 2.0f), r149, Num(0.0f));
    call(f_00297BD0, 0x28713C, (int32_t)0x96282828u, r129, r123, r146, r116, Num(0.0f));
    call(f_00297BD0, 0x28715C, (int32_t)0x96AAAAAAu, r129, Num(r147 - 2.0f), r146, r149, Num(0.0f));
    call(f_00297BD0, 0x28717C, (int32_t)0x96AAAAAAu, Num(r146 - 2.0f), r123, r146, r149, Num(0.0f));
    call(f_0029B0E8, 0x2871A4, i32(v118), i32(self + 0x464), (int32_t)0xFF000000u, 0xC, Num(r43 + 4.0f), r116, Num(f32(self + 0x46C)), Num(0.0f), Num(1.0f));
    v208 = call(f_0028CA70, 0x2871B0, self, v105);
    call(f_0029B0E8, 0x2871D8, i32(v118), i32(self + 0x464), v208, 0xC, Num(r43 + 2.0f), r123, Num(f32(self + 0x46C)), Num(0.0f), Num(1.0f));
    return tail(frame, f_0034F710);
}
DECOMP_PORT(00286E68, 0)

// BottomBarKeyDown
static void decomp_00287230(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6;
    int32_t v10;
    int32_t i;
    int32_t v12;
    int32_t v16;
    int32_t v18;
    int32_t v19;
    int32_t v25;
    int32_t v26;
    int32_t v28;
    int32_t j;
    int32_t v35;
    int32_t v37;
    int32_t v45;
    int32_t v47;
    v6 = b & 0xFFFF;
    if (i32(self + 0x484) == 0) {
        if (v6 == 0x125) {
            v16 = i32(self + 0x2D4);
            j = 1;
            v35 = v16;
            if (i32(v16) - 1 >= 0) {
                v37 = i32(v35);
                v19 = v37 - j;
                for (;;) {
                    ++j;
                    if (i32(self + v19 * 4 + 0x2D8) != 0) goto L2872F0;
                    if (v37 - j < 0) break;
                    v19 = v37 - j;
                }
            }
            v45 = i32(self + 0x2D0) - i32(v35) - 1;
            v26 = 1;
            if (v45 <= 0) return ret(v26);
            v47 = i32(v35);
            for (;;) {
                v19 = v47 + v45;
                --v45;
                if (i32(self + v19 * 4 + 0x2D8) != 0) break;
                if (v45 <= 0) {
                    v26 = 1;
                    return ret(v26);
                }
                v47 = i32(v35);
            }
        } else {
            if (v6 != 0x127) goto L287258;
            v10 = i32(self + 0x2D4);
            i = 1;
            v12 = i32(self + 0x2D0);
            v16 = v10;
            if (i32(v10) + 1 < v12) {
                v18 = i32(v10);
                v19 = v18 + i;
                for (;;) {
                    ++i;
                    if (i32(self + v19 * 4 + 0x2D8) != 0) goto L2872F0;
                    if (v18 + i >= v12) break;
                    v19 = v18 + i;
                }
            }
            v25 = i32(v10);
            v26 = 1;
            if (v25 <= 0) return ret(v26);
            v28 = i32(v10);
            for (;;) {
                v19 = v28 - v25;
                --v25;
                if (i32(self + v19 * 4 + 0x2D8) != 0) break;
                if (v25 <= 0) {
                    v26 = 1;
                    return ret(v26);
                }
                v28 = i32(v10);
            }
        }
L2872F0:
        i32(v16) = v19;
        call(f_0028CA38, 0x2872F8);
        v26 = 1;
        return ret(v26);
    }
L287258:
    v26 = 0;
    return ret(v26);
}
DECOMP_PORT(00287230, 0)

// BarTabInit
static void decomp_00287390(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v26;
    int32_t v30;
    int32_t v33;
    int32_t v34;
    call(f_00286B58, 0x2873C4, self, b, c, d, e);
    i32(self + 0x488) = e;
    widget::kind(self) = 0x411E80;
    if (e == 0) {
        v26 = self + 0x3C;
        v33 = self + 0x38;
        v30 = self + 0x40;
        v34 = self + 0x44;
    } else {
        v26 = self + 0x3C;
        int32_t v27 = call(f_0012E7D0, 0x2873EC, 4, 0x411328 /* "WidgetNotify::old_data" */);
        v30 = self + 0x40;
        v33 = self + 0x38;
        v34 = self + 0x44;
        i32(v26 + widget::watched_count(self) * 0x10) = 0;
        int32_t v41 = widget::watched_count(self) * 0x10;
        i32(v30 + v41) = 4;
        i32(v33 + v41) = e;
        i32(v34 + widget::watched_count(self) * 0x10) = v27;
        call(f_003A5E1C, 0x287444, v27, e, 4);
        widget::watched_count(self) = widget::watched_count(self) + 1;
    }
    int32_t v53 = call(f_0027FB88, 0x287470);
    int32_t v60 = call(f_0012E7D0, 0x287484, 4, 0x411328 /* "WidgetNotify::old_data" */);
    i32(v26 + widget::watched_count(self) * 0x10) = 1;
    int32_t v70 = widget::watched_count(self) * 0x10;
    i32(v30 + v70) = 4;
    i32(v33 + v70) = v53;
    i32(v34 + widget::watched_count(self) * 0x10) = v60;
    call(f_003A5E1C, 0x2874CC, v60, v53, 4);
    widget::watched_count(self) = widget::watched_count(self) + 1;
    return ret(self);
}
DECOMP_PORT(00287390, 0)

// BarTabOpen
static void decomp_00287508(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call_at(i32(widget::kind(self) + 0x70), 0x28752C, self, 2, 0);
    i32(self + 0x484) = 0;
    return tail(frame, f_0027ED88, widget::window(self));
}
DECOMP_PORT(00287508, 0)

// BarTabKeyDown
static void decomp_00287548(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5;
    int32_t v9;
    int32_t v17;
    int32_t v18;
    int32_t i;
    int32_t v20;
    int32_t v24;
    int32_t v26;
    int32_t v27;
    int32_t v33;
    int32_t v35;
    int32_t v39;
    int32_t j;
    int32_t v44;
    int32_t v52;
    int32_t v54;
    v5 = b & 0xFFFF;
    v9 = call(f_0027FB88, 0x287564);
    if (i32(v9) == 0) {
        v17 = 0;
    } else {
        if (v5 == 0x125) {
            v39 = i32(self + 0x2D4);
            j = 1;
            v18 = v39;
            if (i32(v39) - 1 >= 0) {
                v44 = i32(v39);
                v27 = v44 - j;
                for (;;) {
                    ++j;
                    if (i32(self + v27 * 4 + 0x2D8) != 0) goto L287610;
                    if (v44 - j < 0) break;
                    v27 = v44 - j;
                }
            }
            v52 = i32(self + 0x2D0) - i32(v39) - 1;
            if (v52 <= 0) goto L2876A8;
            v54 = i32(v39);
            for (;;) {
                v27 = v54 + v52;
                --v52;
                if (i32(self + v27 * 4 + 0x2D8) != 0) break;
                if (v52 <= 0) goto L2876A8;
                v54 = i32(v39);
            }
        } else {
            v17 = 0;
            if (v5 != 0x127) return ret(v17);
            v18 = i32(self + 0x2D4);
            i = 1;
            v20 = i32(self + 0x2D0);
            v24 = v18;
            if (i32(v18) + 1 < v20) {
                v26 = i32(v24);
                v27 = v26 + i;
                for (;;) {
                    ++i;
                    if (i32(self + v27 * 4 + 0x2D8) != 0) goto L287610;
                    if (v26 + i >= v20) break;
                    v27 = v26 + i;
                }
            }
            v33 = i32(v24);
            if (v33 <= 0) goto L2876A8;
            v35 = i32(v24);
            for (;;) {
                v27 = v35 - v33;
                --v33;
                if (i32(self + v27 * 4 + 0x2D8) != 0) break;
                if (v33 <= 0) {
                    v17 = 1;
                    return ret(v17);
                }
                v35 = i32(v24);
            }
        }
L287610:
        i32(v18) = v27;
        call(f_0028CA38, 0x28761C);
        v17 = 1;
        return ret(v17);
L2876A8:
        v17 = 1;
    }
    return ret(v17);
}
DECOMP_PORT(00287548, 0)

// BarTabDraw
static void decomp_002876C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0027FB88, 0x2876DC);
    if (i32(v6) == 0) {
        i32(self + 0x484) = 1;
    } else {
        i32(self + 0x484) = 0;
    }
    return tail(frame, f_00286E68, self);
}
DECOMP_PORT(002876C8, 0)

// MenuImageDestroy
static void decomp_00287708(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411E00;
    int32_t v9 = i32(self + 0x258);
    if (v9 != 0) call(f_00349288, 0x28773C, v9);
    i32(self + 0x258) = 0;
    call(f_00294BC8, 0x287748, i32(self + 0x268));
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00287708, 0)

// MenuImageCheckWatched
static void decomp_00287768(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x254) != i32(i32(self + 0x26C) + 0xC)) {
        f32(self + 0x264) = 1.0f;
    } else {
        i32(self + 0x264) = 0;
    }
    return tail(f_0027FD30, self);
}
DECOMP_PORT(00287768, 0)

// MovieWidgetDestroy
static void decomp_002877A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411D80;
    int32_t v9 = i32(self + 0x25C);
    if (v9 != 0) call(f_00388720, 0x2877D4, v9);
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(002877A0, 0)

// MovieWidgetCheckWatched
static void decomp_002877F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v11;
    int32_t v12;
    int32_t v13;
    int32_t v22;
    call(f_0027FD30, 0x287808, self);
    v10 = i32(self + 0x25C);
    v11 = i32(self + 0x260);
    if (v10 != 0) {
        if (v11 == 0) goto L287880;
        v13 = call(f_003886B0, 0x287834, v10);
        v11 = call(f_003A7E80, 0x287840, v13, i32(self + 0x260));
        v10 = i32(self + 0x25C);
        if (v11 != 0) goto L287880;
        v22 = call(f_003886B0, 0x287854, v10);
        call(f_00331E48, 0x287864, 0x411600 /* "MovieWidget: unloading '%s', loading '%s'" */, v22, i32(self + 0x260));
        call(f_00388720, 0x28786C, i32(self + 0x25C));
        v12 = i32(self + 0x260);
    } else {
        if (v11 == 0) goto L287880;
        v12 = v11;
    }
    v11 = call(f_003883B8, 0x287878, v12);
    i32(self + 0x25C) = v11;
    v10 = v11;
L287880:
    if (v10 == 0) return ret(v11);
    return tail(frame, f_00388538, v10);
}
DECOMP_PORT(002877F0, 0)

// DynamicLoadBackgroundDestroy
static void decomp_002878A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411D00;
    int32_t v9 = i32(self + 0x25C);
    if (v9 != 0) call(f_00349288, 0x2878DC, v9);
    i32(self + 0x25C) = 0;
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(002878A8, 0)

// DynamicLoadBackgroundDraw
static void decomp_00287900(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0x25C);
    if (v2 == 0) return ret(self);
    return tail(f_0034A0C8, v2, 0, Num(f32(self + 0x24C)), Num(f32(self + 0x250)), Num(0.0f), Num(f32(self + 0x254)), Num(f32(self + 0x258)));
}
DECOMP_PORT(00287900, 0)

// FadeButtonInit
static void decomp_00287930(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    widget::kind(self) = 0x413380;
    int32_t v21 = i32(c + 8);
    int32_t v22 = i32(c + 0xC);
    call(f_002912F8, 0x287990, self, v21, v22, v21 + i32(c + 0x14), v22 + i32(c + 0x18), i32(c + 0x10));
    widget::animation(self) = i32(c + 0x8C);
    widget::kind(self) = 0x411C80;
    call(f_002979A8, 0x2879B8, self + 0x27C, self + 0x280, i32(c + 8), i32(c + 0xC));
    Num r41 = f32(c + 0x18);
    int32_t v43 = i32(c + 0x9C);
    Num r44 = f32(c + 0x14);
    i32(self + 0x268) = 0;
    int32_t v46 = (int32_t)((uint32_t)v43 >> 0x1F);
    i32(self + 0x26C) = 0;
    f32(self + 0x288) = to_float(bits_of(r41));
    f32(self + 0x284) = to_float(bits_of(r44));
    Num r49 = 0.1f;
    i32(self + 0x250) = v46;
    if (v46 == 0) r49 = 0.0f;
    f32(self + 0x274) = r49;
    f32(self + 0x278) = r49;
    i32(self + 0x25C) = call(f_0028BA68, 0x287A0C, widget::left(self), widget::top(self));
    i32(self + 0x258) = b;
    i32(self + 0x264) = d;
    int32_t v55 = i32(c + 0x9C);
    i32(self + 0x260) = 0;
    if (v55 < 0) v55 = 0 - v55;
    i32(self + 0x270) = v55;
    i32(self + 0x290) = call(f_002947A8, 0x287A30);
    i32(self + 0x294) = call(f_002947A8, 0x287A38);
    int32_t v62 = 0;
    i32(self + 0x254) = 0;
    if (e != 0) v62 = i32(e);
    i32(self + 0x24C) = v62;
    call(f_003A778C, 0x287A5C, frame.sp, c + 0x40);
    int32_t v69 = call(f_00349078, 0x287A64, frame.sp);
    i32(self + 0x28C) = v69;
    if (v69 == 0) call(f_00331E48, 0x287A7C, 0x411640 /* "Couldn't load the image %s" */, frame.sp);
    return ret(self);
}
DECOMP_PORT(00287930, 0)

// FadeButtonDestroy
static void decomp_00287AA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411C80;
    int32_t v9 = i32(self + 0x28C);
    if (v9 != 0) call(f_00349288, 0x287AD4, v9);
    i32(self + 0x28C) = 0;
    call(f_00294BC8, 0x287AE0, i32(self + 0x294));
    call(f_00294BC8, 0x287AE8, i32(self + 0x290));
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00287AA0, 0)

// FadeButtonCheckWatched
static void decomp_00287B08(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r32;
    Num r66;
    Num r35;
    Num r70;
    Num r71;
    Num r10;
    Num r75;
    Num r106;
    int32_t v16;
    Num r48;
    int32_t v18;
    Num r50;
    Num r84;
    Num r23;
    Num r62;
    r10 = call_f(f_0029E6E0, 0x287B24);
    if (!(r10 < f32(self + 0x254))) {
        v16 = i32(self + 0x250);
    } else {
        f32(self + 0x254) = call_f(f_0029E6E0, 0x287B40);
        v16 = i32(self + 0x250);
    }
    if (v16 == 0) {
        if (i32(self + 0x268) == 0) {
            v18 = self;
            if (i32(self + 0x26C) == 0) return tail(frame, f_0027FD30, v18);
            if (f32(self + 0x274) < 0.005f) {
                i32(self + 0x274) = 0;
                i32(self + 0x26C) = 0;
                return tail(frame, f_0027FD30, v18);
            }
            r106 = call_f(f_0029E6E0, 0x287C0C);
            r66 = f32(self + 0x278);
            r70 = 0.0f;
            r71 = (r106 - f32(self + 0x254)) * to_float(i32(self + 0x270) + 1);
            goto L287D34;
        }
        r75 = call_f(f_0029E6E0, 0x287B74);
        r32 = (r75 - f32(self + 0x254)) * to_float(i32(self + 0x270) + 1);
        r84 = call_f(f_0029E6E0, 0x287B98);
        r48 = 0.5f;
        r50 = call_f(f_0039BD68, 0x287BBC, Num((r84 - f32(self + 0x254)) * to_float(i32(self + 0x270) + 1))) * 0.5f;
    } else {
        v18 = self;
        if (v16 != 1) return tail(frame, f_0027FD30, v18);
        if (i32(self + 0x268) == 0) {
            v18 = self;
            if (i32(self + 0x26C) == 0) return tail(frame, f_0027FD30, v18);
            if (f32(self + 0x274) < 0.105000004f) {
                i32(self + 0x26C) = 0;
                f32(self + 0x274) = 0.1f;
                return tail(frame, f_0027FD30, v18);
            }
            r62 = call_f(f_0029E6E0, 0x287D0C);
            r66 = f32(self + 0x278);
            r70 = 0.1f;
            r71 = (r62 - f32(self + 0x254)) * to_float(i32(self + 0x270));
            goto L287D34;
        }
        r23 = call_f(f_0029E6E0, 0x287C4C);
        r32 = (r23 - f32(self + 0x254)) * to_float(i32(self + 0x270)) + 0.1f;
        r35 = call_f(f_0029E6E0, 0x287C74);
        r48 = 0.45f;
        r50 = call_f(f_0039BD68, 0x287C98, Num((r35 - f32(self + 0x254)) * to_float(0 - i32(self + 0x270)))) * 0.45f + 0.1f;
    }
    f32(self + 0x274) = min(r50 + r48, r32);
    goto L287D40;
L287D34:
    f32(self + 0x274) = max(r70, r66 - r71);
L287D40:
    v18 = self;
    return tail(frame, f_0027FD30, v18);
}
DECOMP_PORT(00287B08, 0)

// FadeButtonDraw
static void decomp_00287D60(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r12;
    int32_t v13;
    int32_t v8 = i32(self + 0x28C);
    if (v8 == 0) return ret(v8);
    if (widget::is_enabled(self) != 0) {
        v13 = i32(self + 0x290);
        if (i32(self + 0x268) == 0) {
            r12 = 1.0f;
        } else {
            r12 = f32(self + 0x274);
        }
    } else {
        r12 = 0.5f;
        v13 = i32(self + 0x290);
    }
    f32(v13 + 0x30) = r12;
    int32_t v17 = call(f_00294D40, 0x287DC0);
    call(f_002948E8, 0x287DD0, i32(self + 0x294), v17, i32(self + 0x290));
    call(f_00294D68, 0x287DD8, i32(self + 0x294));
    int32_t v34 = call_at(i32(widget::kind(self) + 0x74), 0x287DE8, self);
    int32_t v39 = widget::bottom(self);
    int32_t v40 = widget::top(self);
    int32_t v45 = call(f_0034A0B0, 0x287E14, i32(self + 0x28C));
    call(f_0034A0C8, 0x287E3C, i32(self + 0x28C), modulo(i32(self + 0x24C), v45), Num(f32(self + 0x27C)), Num(f32(self + 0x280)), Num(0.0f), Num(to_float(v34)), Num(to_float(v39 - v40)));
    return tail(frame, f_00294798);
}
DECOMP_PORT(00287D60, 0)

// TextBoxInit
static void decomp_00287E68(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v94;
    widget::kind(self) = 0x413380;
    int32_t v17 = i32(c + 8);
    int32_t v18 = i32(c + 0xC);
    call(f_002912F8, 0x287EC0, self, v17, v18, v17 + i32(c + 0x14), v18 + i32(c + 0x18), i32(c + 0x10));
    widget::animation(self) = i32(c + 0x8C);
    widget::kind(self) = 0x411C00;
    int32_t v31 = u8(0x411320);
    text_box::ends_plain(self) = 0;
    i8(self + 0x264) = v31;
    int32_t v32 = i32(c + 0xA0);
    if (v32 == 0) {
        text_box::ends_plain(self) = 1;
        i8(self + 0x264) = u8(0x411320);
    } else if (v32 == 1) {
        int32_t v40 = call(f_0012F470, 0x287F28, 1, 0x42, 0x45);
        int32_t v47 = call(f_0012F470, 0x287F3C, 1, 1, 8);
        call(f_003A7068, 0x287F50, self + 0x264, 0x411660 /* "Continued on %c%d" */, v40, v47);
    }
    if (b == 0) {
        text_box::text(self) = call(f_001347D0, 0x287F68, c + 0x20);
    } else {
        text_box::text(self) = b;
    }
    int32_t v63 = call(f_00298900, 0x287F74, c + 0x40);
    int32_t v66 = i32(c + 0x90);
    text_box::font(self) = v63;
    i32(self + 0x254) = v66;
    i32(self + 0x258) = i32(c + 4);
    int32_t v69 = call(f_0029B2C8, 0x287F90, v63);
    Num r74 = f32(c + 0x1C);
    i32(self + 0x2A4) = 0;
    i32(self + 0x2A8) = 0;
    text_box::scale(self) = r74 / to_float(v69);
    Num r79 = f32(c + 0xA4);
    Num r80 = f32(c + 0xAC);
    Num r83 = f32(c + 0xA8);
    if (abs(r79) <= 1.1920929e-07f && abs(r83) <= 1.1920929e-07f && abs(r80) <= 1.1920929e-07f) {
        v94 = self;
    } else {
        call(f_002880C8, 0x28802C, self, r79, r83, r80);
        v94 = self;
    }
    return ret(v94);
}
DECOMP_PORT(00287E68, 0)

// TextBoxDestroy
static void decomp_00288058(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411C00;
    if (i32(self + 0x2A4) != 0) call(f_00294BC8, 0x28808C, i32(self + 0x2A8));
    call(f_00298B00, 0x288094, text_box::font(self));
    text_box::font(self) = 0;
    text_box::text(self) = 0;
    i8(self + 0x264) = u8(0x411320);
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00288058, 0)

// TextBoxSetTurned
static void decomp_002880C8(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v118;
    Num r120;
    i32(self + 0x2A4) = 1;
    i32(self + 0x2A8) = call(f_002947A8, 0x288110);
    call(f_003A5FD0, 0x28812C, frame.sp + 0x20, 0, 0xC);
    int32_t v36 = i32(self + 0x2A8);
    f32(frame.sp + 0x28) = x2 * 0.017453294f;
    f32(frame.sp + 0x20) = x0 * 0.017453294f;
    f32(frame.sp + 0x24) = x1 * 0.017453294f;
    u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
    i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    Num r45 = f32(frame.sp + 4);
    Num r46 = f32(frame.sp);
    Num r47 = f32(frame.sp + 8);
    Num r51 = call_f(f_0039BB28, 0x2881A0, r45);
    Num r56 = call_f(f_0039BD68, 0x2881AC, r45);
    f32(frame.sp + 0x30) = r51;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x3C) = 0;
    f32(frame.sp + 0x38) = -r56;
    f32(frame.sp + 0x40) = 1.0f;
    f32(frame.sp + 0x50) = r51;
    f32(frame.sp + 0x48) = r56;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x4C) = 0;
    Num r61 = call_f(f_0039BB28, 0x2881DC, r46);
    Num r66 = call_f(f_0039BD68, 0x2881E8, r46);
    f32(frame.sp + 0x80) = r61;
    f32(frame.sp + 0x60) = 1.0f;
    f32(frame.sp + 0x70) = r61;
    i32(frame.sp + 0x64) = 0;
    i32(frame.sp + 0x68) = 0;
    f32(frame.sp + 0x7C) = -r66;
    i32(frame.sp + 0x6C) = 0;
    f32(frame.sp + 0x74) = r66;
    i32(frame.sp + 0x78) = 0;
    Num r69 = f32(frame.sp + 0x30);
    Num r70 = f32(frame.sp + 0x68);
    Num r71 = f32(frame.sp + 0x70);
    Num r72 = f32(frame.sp + 0x74);
    Num r73 = f32(frame.sp + 0x64);
    Num r74 = f32(frame.sp + 0x6C);
    Num r75 = f32(frame.sp + 0x3C);
    Num r76 = f32(frame.sp + 0x48);
    Num r77 = f32(frame.sp + 0x78);
    Num r81 = f32(frame.sp + 0x7C);
    Num r85 = f32(frame.sp + 0x80);
    Num r89 = f32(frame.sp + 0x40);
    Num r90 = f32(frame.sp + 0x4C);
    Num r91 = f32(frame.sp + 0x34);
    Num r92 = f32(frame.sp + 0x38);
    Num r96 = f32(frame.sp + 0x44);
    Num r100 = f32(frame.sp + 0x50);
    f32(frame.sp + 0x30) = r69 * 1.0f + r75 * r73 + r76 * r70;
    f32(frame.sp + 0x3C) = r69 * r74 + r75 * r71 + r76 * r72;
    f32(frame.sp + 0x48) = r69 * r77 + r75 * r81 + r76 * r85;
    f32(frame.sp + 0x34) = r91 * 1.0f + r89 * r73 + r90 * r70;
    f32(frame.sp + 0x40) = r91 * r74 + r89 * r71 + r90 * r72;
    f32(frame.sp + 0x4C) = r91 * r77 + r89 * r81 + r90 * r85;
    f32(frame.sp + 0x38) = r92 * 1.0f + r96 * r73 + r100 * r70;
    f32(frame.sp + 0x44) = r92 * r74 + r96 * r71 + r100 * r72;
    f32(frame.sp + 0x50) = r92 * r77 + r96 * r81 + r100 * r85;
    Num r115 = call_f(f_0039BB28, 0x2882EC, r47);
    call(f_0039BD68, 0x2882F8, r47);
    v118 = result();
    r120 = result_f();
    f32(frame.sp + 0x60) = r115;
    f32(frame.sp + 0x70) = r115;
    f32(frame.sp + 0x64) = r120;
    i32(frame.sp + 0x68) = 0;
    f32(frame.sp + 0x6C) = -r120;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x78) = 0;
    i32(frame.sp + 0x7C) = 0;
    f32(frame.sp + 0x80) = 1.0f;
    Num r122 = f32(frame.sp + 0x64);
    Num r123 = f32(frame.sp + 0x68);
    Num r124 = f32(frame.sp + 0x70);
    Num r125 = f32(frame.sp + 0x74);
    Num r126 = f32(frame.sp + 0x30);
    Num r127 = f32(frame.sp + 0x6C);
    Num r128 = f32(frame.sp + 0x60);
    Num r129 = f32(frame.sp + 0x3C);
    Num r130 = f32(frame.sp + 0x48);
    Num r131 = f32(frame.sp + 0x7C);
    Num r134 = r126 * r127 + r129 * r124 + r130 * r125;
    Num r135 = f32(frame.sp + 0x78);
    Num r141 = r126 * r135 + r129 * r131 + r130 * 1.0f;
    Num r142 = f32(frame.sp + 0x40);
    Num r143 = f32(frame.sp + 0x4C);
    Num r144 = f32(frame.sp + 0x34);
    Num r147 = r144 * r135 + r142 * r131 + r143 * 1.0f;
    Num r150 = r144 * r128 + r142 * r122 + r143 * r123;
    Num r151 = f32(frame.sp + 0x38);
    Num r154 = r144 * r127 + r142 * r124 + r143 * r125;
    Num r155 = f32(frame.sp + 0x44);
    Num r156 = f32(frame.sp + 0x50);
    Num r159 = r151 * r128 + r155 * r122 + r156 * r123;
    f32(frame.sp + 0x30) = r126 * r128 + r129 * r122 + r130 * r123;
    Num r162 = r151 * r127 + r155 * r124 + r156 * r125;
    f32(frame.sp + 0x3C) = r134;
    f32(frame.sp + 0x48) = r141;
    Num r165 = r151 * r135 + r155 * r131 + r156 * 1.0f;
    f32(frame.sp + 0x34) = r150;
    f32(frame.sp + 0x40) = r154;
    f32(frame.sp + 0x4C) = r147;
    f32(frame.sp + 0x38) = r159;
    f32(frame.sp + 0x44) = r162;
    f32(frame.sp + 0x50) = r165;
    Num r167 = f32(frame.sp + 0x30);
    Num r168 = f32(v36 + 0xC);
    Num r169 = f32(v36 + 0x18);
    Num r170 = f32(v36);
    Num r177 = f32(v36 + 4);
    Num r181 = f32(v36 + 0x10);
    Num r182 = f32(v36 + 0x1C);
    Num r183 = f32(v36 + 8);
    Num r187 = f32(v36 + 0x14);
    Num r191 = f32(v36 + 0x20);
    f32(v36 + 0x20) = r183 * r141 + r187 * r147 + r191 * r165;
    f32(v36) = r170 * r167 + r168 * r150 + r169 * r159;
    f32(v36 + 0xC) = r170 * r134 + r168 * r154 + r169 * r162;
    f32(v36 + 0x18) = r170 * r141 + r168 * r147 + r169 * r165;
    f32(v36 + 4) = r177 * r167 + r181 * r150 + r182 * r159;
    f32(v36 + 0x10) = r177 * r134 + r181 * r154 + r182 * r162;
    f32(v36 + 0x1C) = r177 * r141 + r181 * r147 + r182 * r165;
    f32(v36 + 8) = r183 * r167 + r187 * r150 + r191 * r159;
    f32(v36 + 0x14) = r183 * r134 + r187 * r154 + r191 * r162;
    return ret(v118);
}
DECOMP_PORT(002880C8, kDiffNoResult)

// TextBoxDraw
static void decomp_002884E0(void) {
    Frame frame(0x300);
    const int32_t self = arg(0);
    Num r131;
    Num r134;
    int32_t v155;
    int32_t v19;
    int32_t v156;
    int32_t v32;
    Num r163;
    int32_t i;
    Num r41;
    int32_t v42;
    int32_t v43;
    int32_t v44;
    int32_t v176;
    int32_t v52;
    int32_t v55;
    int32_t v59;
    Num r60;
    Num r68;
    int32_t v72;
    int32_t v73;
    int32_t v76;
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v80;
    int32_t v83;
    int32_t v84;
    int32_t v85;
    int32_t v88;
    int32_t v90;
    int32_t v92;
    int32_t v96;
    int32_t v97;
    int32_t v102;
    Num r116;
    int32_t v117;
    Num r122;
    if (i32(self + 0x2A4) == 0) {
        v32 = widget::kind(self);
    } else {
        v19 = call(f_00294D40, 0x288534);
        call(f_002948E8, 0x288544, frame.sp, i32(self + 0x2A8), v19);
        call(f_00294D68, 0x28854C, frame.sp);
        v32 = widget::kind(self);
    }
    i = 0;
    r41 = to_float(call_at(i32(v32 + 0x74), 0x288560, self));
    v42 = widget::top(self);
    v43 = widget::bottom(self);
    v44 = text_box::text(self);
    if (i8(v44) != 0) {
        v52 = frame.sp + 0x40;
        for (;;) {
            v55 = v44;
            call(f_003A5FD0, 0x2885B0, v52, 0, 0x200);
            v59 = 0;
            r60 = bits(i);
            ++i;
            for (;;) {
                r68 = call_f(f_0029B2D0, 0x2885E8, text_box::font(self), frame.sp + 0x40, Num(1.0f));
                v72 = u8(v44);
                if (!(r68 * text_box::scale(self) < r41)) break;
                v73 = i8(v44);
                if (v73 == 0) break;
                v76 = frame.sp + v59 + 0x40;
                if (v73 == 0xA) {
                    v77 = v72 << 0x18;
                    goto L288620;
                }
                ++v44;
                i8(v76) = v72;
                ++v59;
            }
            v77 = v72 << 0x18;
L288620:
            v78 = v44;
            v79 = v77 >> 0x18;
            v80 = v59;
            if (v79 == 0) {
                v83 = widget::top(self);
            } else {
                if (v79 != 0x20) {
                    if (v44 == v55) {
                        v83 = widget::top(self);
                        v84 = widget::left(self);
                    } else {
                        v83 = widget::top(self);
                        if (v79 == 0xA) goto L288684;
                        v84 = widget::left(self);
                        --v44;
                        for (;;) {
                            v85 = i8(v44);
                            --v59;
                            if (v85 == 0x20) goto L288688;
                            if (v44 == v55) break;
                            if (v85 == 0xA) goto L288688;
                            --v44;
                        }
                    }
                    v44 = v78;
                    goto L2886A4;
                }
                v83 = widget::top(self);
            }
L288684:
            v84 = widget::left(self);
L288688:
            v88 = frame.sp + v59 + 0x40;
            if (v44 != v55) goto L2886AC;
            v44 = v78;
L2886A4:
            v59 = v80;
            v88 = frame.sp + v59 + 0x40;
L2886AC:
            i8(v88) = 0;
            v90 = i8(v44);
            if (v90 == 0x20 || v90 == 0xA) ++v44;
            v92 = v59;
            if (v59 > 0) {
                v96 = (0 - v92) & 3;
                v97 = frame.sp + 0x40;
                if (v96 != 0) {
                    if (v96 < 3) {
                        if (v96 >= 2) {
                            v102 = i8(v97);
                        } else {
                            if (i8(frame.sp + 0x40) == 0x5E) i8(frame.sp + 0x40) = 0x20;
                            v97 = frame.sp + 0x41;
                            --v92;
                            v102 = i8(v97);
                        }
                        if (v102 == 0x5E) i8(v97) = 0x20;
                        ++v97;
                        --v92;
                    }
                    if (i8(v97) == 0x5E) i8(v97) = 0x20;
                    --v92;
                    ++v97;
                    if (v92 == 0) goto L28877C;
                }
                for (;;) {
                    if (i8(v97) == 0x5E) i8(v97) = 0x20;
                    if (i8(v97 + 1) == 0x5E) i8(v97 + 1) = 0x20;
                    if (i8(v97 + 2) == 0x5E) i8(v97 + 2) = 0x20;
                    if (i8(v97 + 3) == 0x5E) i8(v97 + 3) = 0x20;
                    v92 -= 4;
                    v97 += 4;
                    if (v92 == 0) break;
                }
            }
L28877C:
            r116 = to_float(draw_state::screen_width()) * -0.5f + to_float(v84);
            v117 = call(f_0029B2C8, 0x2887A8, text_box::font(self));
            r122 = text_box::scale(self);
            r131 = to_float(draw_state::screen_height()) * 0.5f;
            r134 = r131 - (to_float(v83) + to_float(v117) * r122 * to_float(bits_of(r60)));
            if (text_box::ends_plain(self) == 0 && r134 < r131 - (to_float(widget::top(self)) + to_float(v43 - v42))) {
                call(f_0029B0E8, 0x288840, self + 0x264, text_box::font(self), i32(self + 0x254), 0xA, Num(r116 + r41), r134, Num(r122 - 0.1f), Num(0.0f), Num(1.0f));
                v155 = i32(self + 0x2A4);
                goto L2888D4;
            }
            v156 = i32(self + 0x258);
            if ((v156 & 4) != 0) r116 += r41 * 0.5f;
            r163 = r116;
            if ((v156 & 2) == 0) {
                call(f_0029B0E8, 0x2888C4, frame.sp + 0x40, text_box::font(self), i32(self + 0x254), v156, r163, r134, Num(text_box::scale(self)), Num(0.0f), Num(1.0f));
                v176 = i8(v44);
            } else {
                call(f_00298B08, 0x28889C, frame.sp + 0x40, text_box::font(self), i32(self + 0x254), 9, r163, r134, Num(text_box::scale(self)), r41, Num(0.0f), Num(1.0f));
                v176 = i8(v44);
            }
            v52 = frame.sp + 0x40;
            if (v176 == 0) break;
        }
    }
    v155 = i32(self + 0x2A4);
L2888D4:
    if (v155 != 0) v155 = call(f_00294798, 0x2888E4);
    return ret(v155);
}
DECOMP_PORT(002884E0, 0)

// ButtonListInit
static void decomp_00288928(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r129;
    Num r108;
    widget::kind(self) = 0x413380;
    int32_t v15 = i32(c + 8);
    int32_t v16 = i32(c + 0xC);
    call(f_002912F8, 0x288980, self, v15, v16, v15 + i32(c + 0x14), v16 + i32(c + 0x18), i32(c + 0x10));
    int32_t v27 = i32(c + 0x8C);
    button_list::lines(self) = b;
    widget::animation(self) = v27;
    widget::kind(self) = 0x411B80;
    int32_t v32 = call(f_00298900, 0x2889A4, 0x411680 /* "button_list.gtx" */);
    int32_t v35 = 0;
    Num r38 = f32(0x3DC980);
    Num r42 = f32(0x3DC984);
    int32_t v44 = i32(c + 0x9C);
    int32_t v51 = 1 < v44 ? v44 : 1;
    button_list::font(self) = v32;
    button_list::copies(self) = 2 >= v51 ? v51 : 3;
    button_list::left_edge(self) = to_float(bits_of(r38)) * -0.5f + to_float(widget::left(self));
    button_list::top_edge(self) = to_float(bits_of(r42)) * 0.5f - to_float(widget::top(self));
    int32_t v61 = call(f_0029B2C8, 0x288A20, v32);
    int32_t v70 = i32(button_list::lines(self) + 8);
    Num r72 = to_float(v61) + 5.0f;
    Num r73 = button_list::top_edge(self);
    button_list::line_height(self) = r72;
    Num r79 = r72 * to_float(v70);
    Num r81 = r79 * 0.5f;
    button_list::list_height(self) = r79;
    f32(self + 0x270) = r73 - r81;
    f32(self + 0x26C) = r73 + r81;
    int32_t v84 = call(f_0012E7D0, 0x288A88, v70 * 0xC, 0x411690 /* "button_info" */);
    int32_t v87 = button_list::lines(self);
    i32(self + 0x280) = v84;
    int32_t v89 = i32(v87 + 0xC);
    if (v89 < i32(v87 + 8)) {
        for (;;) {
            Num r102 = button_list::top_edge(self) - button_list::line_height(self) * to_float(v35);
            int32_t v103 = v89 * 0xC + v84;
            f32(v103) = r102;
            if (!(r102 < f32(self + 0x270))) {
                r108 = f32(v103);
            } else {
                f32(v103) = r102 + button_list::list_height(self);
                r108 = f32(v103);
            }
            ++v89;
            int32_t v109 = i32(v87 + 8);
            ++v35;
            f32(v103 + 4) = r108;
            f32(v103 + 8) = r108;
            if (v89 >= v109) break;
        }
    }
    int32_t i = 0;
    if (i32(v87 + 0xC) > 0) {
        int32_t v113 = i32(self + 0x280);
        for (;;) {
            Num r123 = button_list::top_edge(self) - button_list::line_height(self) * to_float(v35);
            int32_t v124 = i * 0xC + v113;
            f32(v124) = r123;
            if (!(r123 < f32(self + 0x270))) {
                r129 = f32(v124);
            } else {
                f32(v124) = r123 + button_list::list_height(self);
                r129 = f32(v124);
            }
            ++i;
            int32_t v130 = i32(v87 + 0xC);
            ++v35;
            f32(v124 + 4) = r129;
            f32(v124 + 8) = r129;
            if (i >= v130) break;
        }
    }
    i32(self + 0x27C) = 0;
    Num r134 = call_f(f_0029E6E0, 0x288B9C);
    i32(self + 0x274) = 0;
    f32(self + 0x258) = r134;
    Num r137 = call_f(f_0029E6E0, 0x288BA8);
    i32(self + 0x284) = 0;
    f32(self + 0x278) = r137;
    i32(self + 0x288) = call(f_0028BA68, 0x288BBC, widget::left(self), widget::top(self));
    return ret(self);
}
DECOMP_PORT(00288928, 0)

// ButtonListDestroy
static void decomp_00288BE0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411B80;
    int32_t v9 = i32(self + 0x280);
    if (v9 != 0) call(f_0012DC38, 0x288C14, v9);
    int32_t v15 = button_list::font(self);
    i32(self + 0x280) = 0;
    if (v15 != 0) call(f_00298B00, 0x288C28, v15);
    button_list::font(self) = 0;
    button_list::lines(self) = 0;
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00288BE0, 0)

// ButtonListCheckWatched
static void decomp_00288C50(void) {
    const int32_t self = arg(0);
    return tail(f_0027FD30, self);
}
DECOMP_PORT(00288C50, 0)

// ButtonListStep
static void decomp_00288C58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r65;
    Num r66;
    int32_t v6;
    Num r10;
    Num r12;
    Num r79;
    Num r17;
    Num r18;
    int32_t v23;
    int32_t i;
    int32_t v25;
    int32_t v30;
    int32_t v31;
    Num r32;
    int32_t j;
    int32_t v34;
    int32_t v35;
    int32_t v102;
    Num r103;
    Num r106;
    int32_t v45;
    Num r46;
    Num r47;
    int32_t v110;
    Num r50;
    Num r57;
    Num r58;
    v6 = i32(self + 0x27C);
    if (v6 != 0) {
        r10 = call_f(f_0029E6E0, 0x288C7C);
        r12 = f32(self + 0x258);
        if (!(r10 < r12)) {
            r18 = r10 - r12;
        } else {
            r17 = r10 - 0.2f;
            f32(self + 0x258) = r17;
            r18 = r10 - r17;
        }
        v23 = button_list::lines(self);
        if (!(0.2f < r18)) {
            v6 = i32(v23 + 8);
            j = 0;
            if (v6 > 0) {
                v34 = i32(self + 0x27C);
                v35 = i32(self + 0x280);
                v6 = 1;
                for (;;) {
                    if (v34 == v6) {
                        v45 = j * 0xC + v35;
                        r46 = f32(v45 + 8);
                        r47 = f32(v45 + 4);
                        if (!(r46 < r47)) {
                            if (!(r47 < r46)) goto L288EC0;
                            r79 = f32(v45);
                            if (r79 < r46) {
                                r57 = r18 * 5.0f;
                                r58 = f32(self + 0x270) - (f32(self + 0x26C) - r46);
                                goto L288E68;
                            }
                            if (!(r46 < r79)) goto L288EC0;
                            r65 = r18 * 5.0f;
                            r66 = f32(self + 0x26C) + (r47 - f32(self + 0x270));
                            goto L288EAC;
                        }
                    } else {
                        if (v34 < 2 || v34 != 2) goto L288EC0;
                        v45 = j * 0xC + v35;
                        r46 = f32(v45 + 8);
                        r47 = f32(v45 + 4);
                        if (!(r47 < r46)) {
                            if (!(r46 < r47)) goto L288EC0;
                            r50 = f32(v45);
                            if (r46 < r50) {
                                r57 = r18 * 5.0f;
                                r58 = f32(self + 0x26C) + (r46 - f32(self + 0x270));
                                goto L288E68;
                            }
                            if (!(r50 < r46)) goto L288EC0;
                            r65 = r18 * 5.0f;
                            r66 = f32(self + 0x270) - (f32(self + 0x26C) - r47);
                            goto L288EAC;
                        }
                    }
                    f32(v45) = r47 + (r46 - r47) * (r18 * 5.0f);
                    goto L288EC0;
L288E68:
                    f32(v45) = r47 + (r58 - r47) * r57;
                    goto L288EC0;
L288EAC:
                    f32(v45) = r66 + (r46 - r66) * r65;
L288EC0:
                    v102 = j * 0xC + v35;
                    r103 = f32(v102);
                    if (!(f32(self + 0x26C) < r103)) {
                        if (!(r103 < f32(self + 0x270))) {
                            v110 = i32(v23 + 8);
                            goto L288F0C;
                        }
                        r106 = r103 + button_list::list_height(self);
                    } else {
                        r106 = r103 - button_list::list_height(self);
                    }
                    f32(v102) = r106;
                    v110 = i32(v23 + 8);
L288F0C:
                    ++j;
                    v6 = 1;
                    if (j >= v110) break;
                }
            }
        } else {
            v6 = i32(v23 + 8);
            i = 0;
            if (v6 > 0) {
                v25 = i32(self + 0x280);
                for (;;) {
                    v30 = i * 0xC;
                    ++i;
                    v31 = i < i32(v23 + 8);
                    v6 = v30 + v25;
                    r32 = f32(v6 + 8);
                    f32(v6 + 4) = r32;
                    f32(v6) = r32;
                    if (v31 == 0) break;
                }
            }
            i32(self + 0x27C) = 0;
        }
    }
    return ret(v6);
}
DECOMP_PORT(00288C58, kDiffNoResult)

// ButtonListDraw
static void decomp_00288F30(void) {
    Frame frame(0x1E0);
    const int32_t self = arg(0);
    int32_t v260;
    Num r134;
    Num r135;
    Num r136;
    Num r142;
    int32_t v274;
    Num r22;
    int32_t v284;
    Num r31;
    int32_t v161;
    int32_t v164;
    Num r39;
    int32_t v169;
    int32_t v170;
    int32_t v173;
    Num r46;
    int32_t v176;
    Num r49;
    int32_t v178;
    Num r51;
    int32_t v179;
    int32_t v180;
    int32_t v189;
    Num r63;
    Num r196;
    Num r71;
    int32_t v203;
    Num r204;
    int32_t v205;
    int32_t v206;
    int32_t v207;
    Num r208;
    int32_t v209;
    int32_t v213;
    Num r86;
    Num r89;
    int32_t v218;
    int32_t v219;
    int32_t v223;
    Num r97;
    Num r227;
    Num r100;
    Num r101;
    Num r102;
    Num r229;
    Num r243;
    int32_t v252;
    int32_t v253;
    call(f_00288C58, 0x288F74, self);
    r22 = f32(self + 0x274);
    if (widget::is_enabled(self) != 0) {
        if (!(abs(r22 - 1.0f) <= 1.1920929e-07f)) {
            r63 = call_f(f_0029E6E0, 0x28904C);
            if (!(r63 < f32(self + 0x278))) goto L28906C;
        }
        f32(self + 0x278) = call_f(f_0029E6E0, 0x289068);
L28906C:
        r71 = call_f(f_0029E6E0, 0x289074);
        r46 = 0.999f;
        r49 = 0.0f;
        r51 = f32(self + 0x274) - (r71 - f32(self + 0x278)) * 4.0f;
    } else {
        if (!(abs(r22) <= 1.1920929e-07f)) {
            r31 = call_f(f_0029E6E0, 0x288FB4);
            if (!(r31 < f32(self + 0x278))) goto L288FD4;
        }
        f32(self + 0x278) = call_f(f_0029E6E0, 0x288FD0);
L288FD4:
        r39 = call_f(f_0029E6E0, 0x288FDC);
        r46 = 1.0f;
        r49 = 0.001f;
        r51 = f32(self + 0x274) + (r39 - f32(self + 0x278)) * 4.0f;
    }
    f32(self + 0x274) = max(r49, min(r51, r46));
    f32(self + 0x278) = call_f(f_0029E6E0, 0x2890B0);
    r86 = to_float(button_list::copies(self));
    r89 = button_list::line_height(self);
    r97 = r89 * 3.0f;
    r100 = r89 * 4.0f;
    r101 = button_list::top_edge(self);
    r102 = r89 + r89;
    f32(frame.sp + 0x70) = r101;
    f32(frame.sp + 0x78) = r101 - r102;
    f32(frame.sp + 0x74) = r101 - r89;
    f32(frame.sp + 0x7C) = r101 - r97;
    f32(frame.sp + 0x60) = r101 + r100;
    f32(frame.sp + 0x64) = r101 + r97;
    f32(frame.sp + 0x68) = r101 + r102;
    f32(frame.sp + 0x6C) = r101 + r89;
    r134 = max(0.0f, min(r86 - 2.0f, 1.0f)) * 0.15f;
    f32(frame.sp + 0x80) = r101 - r100;
    r135 = max(0.0f, min((r86 - 1.0f) / 2.0f, 1.0f)) * 0.35f;
    r136 = max(0.0f, min(r86 / 3.0f, 1.0f)) * 0.75f;
    u64(frame.sp + 0x30) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x40) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x48) = u64(frame.sp + 0x78);
    i32(frame.sp + 0x50) = i32(frame.sp + 0x80);
    r142 = max(0.0f, min(r86 - 3.0f, 1.0f)) * 0.15f;
    u64(frame.sp) = u64(frame.sp + 0x30);
    u64(frame.sp + 8) = u64(frame.sp + 0x38);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x40);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x48);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x50);
    f32(frame.sp + 0xD8) = r135;
    f32(frame.sp + 0xD4) = r136;
    f32(frame.sp + 0xDC) = r134;
    f32(frame.sp + 0xE0) = r142;
    f32(frame.sp + 0xC0) = r142;
    f32(frame.sp + 0xC4) = r134;
    f32(frame.sp + 0xC8) = r135;
    f32(frame.sp + 0xCC) = r136;
    f32(frame.sp + 0xD0) = 1.0f;
    u64(frame.sp + 0x90) = u64(frame.sp + 0xC0);
    u64(frame.sp + 0x98) = u64(frame.sp + 0xC8);
    u64(frame.sp + 0xA0) = u64(frame.sp + 0xD0);
    u64(frame.sp + 0xA8) = u64(frame.sp + 0xD8);
    i32(frame.sp + 0xB0) = i32(frame.sp + 0xE0);
    u64(frame.sp + 0x60) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x68) = u64(frame.sp + 0x98);
    u64(frame.sp + 0x70) = u64(frame.sp + 0xA0);
    u64(frame.sp + 0x78) = u64(frame.sp + 0xA8);
    i32(frame.sp + 0x80) = i32(frame.sp + 0xB0);
    v161 = i8(0x4116F8);
    u64(frame.sp + 0xC0) = u64(0x4116F0);
    i8(frame.sp + 0xC8) = v161;
    v164 = i8(0x411708);
    u64(frame.sp + 0xD0) = u64(0x411700);
    i8(frame.sp + 0xD8) = v164;
    call(f_003A5FD0, 0x289334, frame.sp + 0xF0, 0, 0x24);
    v169 = i32(self + 0x284);
    v170 = 0;
    f32(frame.sp + 0x100) = 1.0f;
    if (v169 != 0 && i32(self + 0x288) != i32(v169)) {
        v173 = button_list::lines(self);
    } else {
        v170 = 1;
        v173 = button_list::lines(self);
    }
    v176 = frame.sp + 0xC0;
    v178 = v170 != 0 ? v176 : frame.sp + 0xD0;
    v179 = v170 == 0 ? frame.sp + 0xF0 : frame.sp + 0x60;
    v180 = 0;
    if (i32(v173 + 8) > 0) {
        v176 = v180 * 0xC;
        for (;;) {
            v189 = i32(self + 0x280);
            r196 = f32(v176 + v189);
            v203 = v180 + 1;
            if (!(button_list::line_height(self) * 3.0f + 0.5f < abs(r196 - button_list::top_edge(self)))) {
                r204 = 0.0f;
                v205 = 0;
                v206 = 0;
                v207 = 0;
                r208 = 0.0f;
                for (;;) {
                    v209 = v207 * 4;
                    v213 = v207 + 1;
                    if (r196 <= f32(frame.sp + v209)) {
                        v218 = v178 + v207;
                        if (f32(frame.sp + v213 * 4) < r196) {
                            v219 = v209 + v179;
                            r208 = f32(v219 + 4);
                            v206 = u8(v218 + 1);
                            r204 = f32(v219);
                            v205 = u8(v218);
                            break;
                        }
                    }
                    v207 = v213;
                    if (v213 >= 9) {
                        v209 = v213 * 4;
                        ++v213;
                        break;
                    }
                }
                v223 = v180 * 0xC;
                r227 = f32(frame.sp + v209);
                r229 = to_float(v205);
                r243 = abs(f32(v223 + v189) - r227) / abs(f32(frame.sp + v213 * 4) - r227);
                v252 = to_int(r229 + (to_float(v206) - r229) * max(0.0f, min(r243, 1.0f))) & 0xFF;
                v253 = call(f_00275218, 0x2894E0, button_list::lines(self), v180);
                v260 = ~v252 & 0xFF;
                v274 = to_int((r204 + (r208 - r204) * r243) * 255.0f) << 0x18;
                call(f_0029AD68, 0x289540, v253, button_list::font(self), v274 | v260 | ((v260 * 0x100) | (v260 << 0x10)), 0xC, Num(button_list::left_edge(self) + 1.5f), Num(f32(v223 + i32(self + 0x280)) - 1.5f), Num(0.0f));
                v284 = call(f_00275218, 0x28954C, button_list::lines(self), v180);
                call(f_0029AD68, 0x289584, v284, button_list::font(self), v274 | v252 | ((v252 * 0x100) | (v252 << 0x10)), 0xC, Num(button_list::left_edge(self)), Num(f32(v223 + i32(self + 0x280))), Num(0.0f));
                v173 = button_list::lines(self);
            }
            v180 = v203;
            v176 = v180 * 0xC;
            if (v180 >= i32(v173 + 8)) break;
        }
    }
    return ret(v176);
}
DECOMP_PORT(00288F30, 0)

// ButtonListKeyDown
static void decomp_002895E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12;
    int32_t v49;
    int32_t v6 = i32(self + 0x284);
    int32_t v8 = b & 0xFFFF;
    if (v6 != 0) {
        v12 = 0;
        if (i32(self + 0x288) != i32(v6)) return ret(v12);
    }
    if (v8 == 0x126) {
        call(f_00275058, 0x2896C0, button_list::lines(self));
        call(f_0028C0F8, 0x2896CC, self, 1);
        v49 = 1;
    } else {
        if (v8 < 0x127) {
            if (v8 == 0xD) {
                int32_t v27 = call(f_00274FC8, 0x2896EC, button_list::lines(self));
                int32_t v30 = button_list::lines(self);
                i32(frame.sp + 4) = v27;
                i32(frame.sp) = i32(v30 + 0x14);
                call(f_0027B7E8, 0x289708, frame.sp, 1);
                v12 = 1;
                return ret(v12);
            }
            v12 = 0;
            if (v8 != 0x125) return ret(v12);
            v12 = 0;
            if (i32(button_list::lines(self) + 0x18) == 0) return ret(v12);
            call(f_0027EE68, 0x289694, widget::window(self));
            v12 = 1;
            return ret(v12);
        }
        if (v8 == 0x127) {
            v12 = 0;
            if (i32(button_list::lines(self) + 0x18) == 0) return ret(v12);
            call(f_0027EF38, 0x289674, widget::window(self));
            v12 = 1;
            return ret(v12);
        }
        if (v8 != 0x128) {
            v12 = 0;
            return ret(v12);
        }
        call(f_00275010, 0x2896A4, button_list::lines(self));
        call(f_0028C0F8, 0x2896B0, self, -1);
        v49 = 2;
    }
    i32(self + 0x27C) = v49;
    f32(self + 0x258) = call_f(f_0029E6E0, 0x2896D8);
    v12 = 1;
    return ret(v12);
}
DECOMP_PORT(002895E0, 0)

// MenuBtnLeftUp
static void decomp_00289720(void) {
    const int32_t self = arg(0);
    return tail(f_0027B7E8, self + 0x26C, 1);
}
DECOMP_PORT(00289720, 0)

// RotImageInit
static void decomp_00289730(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x413380;
    int32_t v12 = i32(b + 8);
    int32_t v14 = i32(b + 0xC);
    call(f_002912F8, 0x28977C, self, v12, v14, v12 + i32(b + 0x14), v14 + i32(b + 0x18), i32(b + 0x10));
    widget::animation(self) = i32(b + 0x8C);
    widget::kind(self) = 0x411B00;
    int32_t v27 = call(f_00349078, 0x289798, b + 0x40);
    i32(self + 0x24C) = v27;
    if (v27 == 0) call(f_00331E48, 0x2897B0, 0x411710 /* "RotImage: couldn't find image %s!" */, b + 0x40);
    i32(self + 0x250) = call(f_002947A8, 0x2897B8);
    call(f_002979A8, 0x2897D0, self + 0x254, self + 0x258, widget::left(self), widget::top(self));
    Num r54 = to_float(widget::right(self) - widget::left(self));
    int32_t v58 = i32(self + 0x250);
    f32(self + 0x260) = r54;
    i32(self + 0x264) = i32(b + 0x9C);
    f32(self + 0x25C) = to_float(widget::bottom(self) - widget::top(self));
    f32(v58 + 0x24) = f32(self + 0x254) + r54 * 0.5f;
    f32(v58 + 0x28) = f32(self + 0x258) - f32(self + 0x25C) * 0.5f;
    return ret(self);
}
DECOMP_PORT(00289730, 0)

// RotImageDestroy
static void decomp_00289860(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411B00;
    int32_t v9 = i32(self + 0x250);
    if (v9 != 0) call(f_00294BC8, 0x289894, v9);
    int32_t v15 = i32(self + 0x24C);
    i32(self + 0x250) = 0;
    if (v15 != 0) call(f_00349288, 0x2898A8, v15);
    i32(self + 0x24C) = 0;
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00289860, 0)

// RotImageDraw
static void decomp_002898C8(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    Num r16 = call_f(f_0029E6E0, 0x2898FC);
    Num r19 = f32(self + 0x264);
    int32_t v21 = i32(self + 0x250);
    f32(v21) = 1.0f;
    i32(v21 + 4) = 0;
    i32(v21 + 8) = 0;
    i32(v21 + 0xC) = 0;
    f32(v21 + 0x10) = 1.0f;
    Num r29 = r16 * (to_float(bits_of(r19)) * 0.033333335f);
    i32(v21 + 0x14) = 0;
    i32(v21 + 0x18) = 0;
    i32(v21 + 0x1C) = 0;
    f32(v21 + 0x20) = 1.0f;
    i32(v21 + 0x24) = 0;
    i32(v21 + 0x2C) = 0;
    i32(v21 + 0x28) = 0;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    Num r30 = f32(frame.sp);
    f32(frame.sp + 8) = r29;
    Num r36 = call_f(f_0039BB28, 0x289980, r30);
    Num r41 = call_f(f_0039BD68, 0x28998C, r30);
    f32(frame.sp + 0x10) = r36;
    f32(frame.sp + 0x14) = r30;
    f32(frame.sp + 0x1C) = r30;
    f32(frame.sp + 0x18) = -r41;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp + 0x30) = r36;
    f32(frame.sp + 0x28) = r41;
    f32(frame.sp + 0x24) = r30;
    f32(frame.sp + 0x2C) = r30;
    Num r46 = call_f(f_0039BB28, 0x2899BC, r30);
    Num r51 = call_f(f_0039BD68, 0x2899C8, r30);
    f32(frame.sp + 0x60) = r46;
    f32(frame.sp + 0x50) = r46;
    f32(frame.sp + 0x40) = 1.0f;
    f32(frame.sp + 0x44) = r30;
    f32(frame.sp + 0x48) = r30;
    f32(frame.sp + 0x5C) = -r51;
    f32(frame.sp + 0x4C) = r30;
    f32(frame.sp + 0x54) = r51;
    f32(frame.sp + 0x58) = r30;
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
    Num r100 = call_f(f_0039BB28, 0x289ACC, r29);
    Num r105 = call_f(f_0039BD68, 0x289AD8, r29);
    f32(frame.sp + 0x40) = r100;
    f32(frame.sp + 0x50) = r100;
    f32(frame.sp + 0x44) = r105;
    f32(frame.sp + 0x48) = r30;
    f32(frame.sp + 0x4C) = -r105;
    f32(frame.sp + 0x54) = r30;
    f32(frame.sp + 0x58) = r30;
    f32(frame.sp + 0x5C) = r30;
    f32(frame.sp + 0x60) = 1.0f;
    Num r107 = f32(frame.sp + 0x44);
    Num r108 = f32(frame.sp + 0x48);
    Num r109 = f32(frame.sp + 0x50);
    Num r110 = f32(frame.sp + 0x54);
    Num r111 = f32(frame.sp + 0x10);
    Num r112 = f32(frame.sp + 0x4C);
    Num r113 = f32(frame.sp + 0x40);
    Num r114 = f32(frame.sp + 0x1C);
    Num r115 = f32(frame.sp + 0x28);
    Num r116 = f32(frame.sp + 0x5C);
    Num r119 = r111 * r112 + r114 * r109 + r115 * r110;
    Num r120 = f32(frame.sp + 0x58);
    Num r126 = r111 * r120 + r114 * r116 + r115 * 1.0f;
    Num r127 = f32(frame.sp + 0x20);
    Num r128 = f32(frame.sp + 0x2C);
    Num r129 = f32(frame.sp + 0x14);
    Num r132 = r129 * r120 + r127 * r116 + r128 * 1.0f;
    Num r135 = r129 * r113 + r127 * r107 + r128 * r108;
    Num r136 = f32(frame.sp + 0x18);
    Num r139 = r129 * r112 + r127 * r109 + r128 * r110;
    Num r140 = f32(frame.sp + 0x24);
    Num r141 = f32(frame.sp + 0x30);
    Num r144 = r136 * r113 + r140 * r107 + r141 * r108;
    f32(frame.sp + 0x10) = r111 * r113 + r114 * r107 + r115 * r108;
    Num r147 = r136 * r112 + r140 * r109 + r141 * r110;
    f32(frame.sp + 0x28) = r126;
    f32(frame.sp + 0x1C) = r119;
    Num r150 = r136 * r120 + r140 * r116 + r141 * 1.0f;
    f32(frame.sp + 0x14) = r135;
    f32(frame.sp + 0x20) = r139;
    f32(frame.sp + 0x2C) = r132;
    f32(frame.sp + 0x18) = r144;
    f32(frame.sp + 0x24) = r147;
    f32(frame.sp + 0x30) = r150;
    int32_t v151 = i32(self + 0x250);
    Num r152 = f32(frame.sp + 0x10);
    Num r153 = f32(v21 + 0xC);
    Num r154 = f32(v21 + 0x18);
    Num r155 = f32(v21);
    Num r162 = f32(v21 + 4);
    Num r166 = f32(v21 + 0x10);
    Num r167 = f32(v21 + 0x1C);
    Num r168 = f32(v21 + 0x14);
    Num r172 = f32(v21 + 0x20);
    Num r176 = f32(v21 + 8);
    f32(v21 + 0x20) = r176 * r126 + r168 * r132 + r172 * r150;
    f32(v21) = r155 * r152 + r153 * r135 + r154 * r144;
    f32(v21 + 0xC) = r155 * r119 + r153 * r139 + r154 * r147;
    f32(v21 + 0x18) = r155 * r126 + r153 * r132 + r154 * r150;
    f32(v21 + 4) = r162 * r152 + r166 * r135 + r167 * r144;
    f32(v21 + 0x10) = r162 * r119 + r166 * r139 + r167 * r147;
    f32(v21 + 0x1C) = r162 * r126 + r166 * r132 + r167 * r150;
    f32(v21 + 8) = r176 * r152 + r168 * r135 + r172 * r144;
    f32(v21 + 0x14) = r176 * r119 + r168 * r139 + r172 * r147;
    int32_t v189 = i32(self + 0x24C);
    f32(v151 + 0x24) = f32(self + 0x254) + f32(self + 0x260) * 0.5f;
    f32(v151 + 0x28) = f32(self + 0x258) - f32(self + 0x25C) * 0.5f;
    if (v189 != 0) {
        int32_t v198 = call(f_00294D40, 0x289CC8);
        call(f_002948E8, 0x289CD8, frame.sp, i32(self + 0x250), v198);
        call(f_00294D68, 0x289CE0, frame.sp);
        Num r211 = f32(self + 0x260);
        Num r213 = f32(self + 0x25C);
        call(f_0034A0C8, 0x289D08, i32(self + 0x24C), 0, Num(-r211 * 0.5f), Num(r213 * 0.5f), r30, r211, r213);
        v189 = call(f_00294798, 0x289D10);
    }
    return ret(v189);
}
DECOMP_PORT(002898C8, 0)

// ControlButtonInit
static void decomp_00289D40(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v71;
    int32_t v13;
    int32_t v14;
    int32_t v23;
    Num r87;
    Num r88;
    Num r91;
    int32_t v29;
    int32_t v36;
    int32_t v102;
    int32_t v43;
    int32_t v47;
    int32_t v53;
    widget::kind(self) = 0x413380;
    v13 = i32(b + 8);
    v14 = i32(b + 0xC);
    call(f_002912F8, 0x289D8C, self, v13, v14, v13 + i32(b + 0x14), v14 + i32(b + 0x18), i32(b + 0x10));
    v23 = i32(b + 0x8C);
    v29 = widget::left(self);
    widget::animation(self) = v23;
    widget::kind(self) = 0x411A80;
    v36 = i32(b + 0x9C);
    f32(self + 0x258) = to_float(widget::bottom(self) - widget::top(self));
    i32(self + 0x260) = v36;
    f32(self + 0x25C) = to_float(widget::right(self) - v29);
    if ((uint32_t)v36 >= (uint32_t)4) call(f_00331E48, 0x289DF4, 0x411738 /* "Invalid type for ControlButtonImg! %d" */, v36, v29, v23);
    v43 = i32(self + 0x260);
    if (v43 >= 2) {
        v47 = 0x4117A0 /* "ps2tbutns.img" */;
    } else {
        v47 = 0x411790 /* "ps2butns.img" */;
    }
    if (v43 >= 2) i32(self + 0x260) = v43 - 2;
    v53 = call(f_00349078, 0x289E30, v47);
    i32(self + 0x24C) = v53;
    if (v53 == 0) {
        call(f_00331E48, 0x289E48, 0x4117B0 /* "ControlButtonImg: Can't find image file %s!!!" */, v47);
        if (i32(self + 0x24C) == 0) {
            i32(self + 0x268) = 0;
            goto L289E94;
        }
    }
    if (call(f_0034A0B0, 0x289E5C, i32(self + 0x24C)) != 2) {
        v71 = call(f_0034A0B0, 0x289E74, i32(self + 0x24C));
        call(f_00331E48, 0x289E84, 0x4117E0 /* "ControlButtonImg: Should be 2 images in %s, but I found %d!" */, v47, v71);
        call(f_00349288, 0x289E8C, i32(self + 0x24C));
        i32(self + 0x24C) = 0;
    }
    i32(self + 0x268) = 0;
L289E94:
    i32(self + 0x264) = 0;
    r87 = f32(b + 0xA4);
    r88 = f32(b + 0xAC);
    r91 = f32(b + 0xA8);
    if (abs(r87) <= 1.1920929e-07f && abs(r91) <= 1.1920929e-07f && abs(r88) <= 1.1920929e-07f) {
        v102 = self;
    } else {
        call(f_0028A048, 0x289F14, self, r87, r91, r88);
        v102 = self;
    }
    return ret(v102);
}
DECOMP_PORT(00289D40, 0)

// ControlButtonDestroy
static void decomp_00289F38(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    widget::kind(self) = 0x411A80;
    if (i32(self + 0x268) != 0) call(f_00294BC8, 0x289F6C, i32(self + 0x264));
    int32_t v16 = i32(self + 0x24C);
    if (v16 == 0) {
        i32(self + 0x24C) = 0;
    } else {
        call(f_00349288, 0x289F80, v16);
        i32(self + 0x24C) = 0;
    }
    return tail(frame, f_0027FC80, self, b);
}
DECOMP_PORT(00289F38, 0)

// ControlButtonDraw
static void decomp_00289FA0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v38;
    if (i32(self + 0x268) == 0) {
        v20 = widget::left(self);
    } else {
        int32_t v7 = call(f_00294D40, 0x289FC4);
        call(f_002948E8, 0x289FD4, frame.sp, i32(self + 0x264), v7);
        call(f_00294D68, 0x289FDC, frame.sp);
        v20 = widget::left(self);
    }
    call(f_002979A8, 0x289FF0, self + 0x250, self + 0x254, v20, widget::top(self));
    int32_t v27 = i32(self + 0x24C);
    if (v27 == 0) {
        v38 = i32(self + 0x268);
    } else {
        int32_t v28 = i32(self + 0x260);
        if ((uint32_t)v28 >= (uint32_t)2) {
            v38 = i32(self + 0x268);
        } else {
            call(f_0034A0C8, 0x28A024, v27, v28, Num(f32(self + 0x250)), Num(f32(self + 0x254)), Num(0.0f), Num(f32(self + 0x25C)), Num(f32(self + 0x258)));
            v38 = i32(self + 0x268);
        }
    }
    if (v38 != 0) v38 = call(f_00294798, 0x28A038);
    return ret(v38);
}
DECOMP_PORT(00289FA0, 0)

// RotImageSetTurned
static void decomp_0028A048(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v118;
    Num r120;
    i32(self + 0x268) = 1;
    i32(self + 0x264) = call(f_002947A8, 0x28A090);
    call(f_003A5FD0, 0x28A0AC, frame.sp + 0x20, 0, 0xC);
    int32_t v36 = i32(self + 0x264);
    f32(frame.sp + 0x28) = x2 * 0.017453294f;
    f32(frame.sp + 0x20) = x0 * 0.017453294f;
    f32(frame.sp + 0x24) = x1 * 0.017453294f;
    u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
    i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    Num r45 = f32(frame.sp + 4);
    Num r46 = f32(frame.sp);
    Num r47 = f32(frame.sp + 8);
    Num r51 = call_f(f_0039BB28, 0x28A120, r45);
    Num r56 = call_f(f_0039BD68, 0x28A12C, r45);
    f32(frame.sp + 0x30) = r51;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x3C) = 0;
    f32(frame.sp + 0x38) = -r56;
    f32(frame.sp + 0x40) = 1.0f;
    f32(frame.sp + 0x50) = r51;
    f32(frame.sp + 0x48) = r56;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x4C) = 0;
    Num r61 = call_f(f_0039BB28, 0x28A15C, r46);
    Num r66 = call_f(f_0039BD68, 0x28A168, r46);
    f32(frame.sp + 0x80) = r61;
    f32(frame.sp + 0x60) = 1.0f;
    f32(frame.sp + 0x70) = r61;
    i32(frame.sp + 0x64) = 0;
    i32(frame.sp + 0x68) = 0;
    f32(frame.sp + 0x7C) = -r66;
    i32(frame.sp + 0x6C) = 0;
    f32(frame.sp + 0x74) = r66;
    i32(frame.sp + 0x78) = 0;
    Num r69 = f32(frame.sp + 0x30);
    Num r70 = f32(frame.sp + 0x68);
    Num r71 = f32(frame.sp + 0x70);
    Num r72 = f32(frame.sp + 0x74);
    Num r73 = f32(frame.sp + 0x64);
    Num r74 = f32(frame.sp + 0x6C);
    Num r75 = f32(frame.sp + 0x3C);
    Num r76 = f32(frame.sp + 0x48);
    Num r77 = f32(frame.sp + 0x78);
    Num r81 = f32(frame.sp + 0x7C);
    Num r85 = f32(frame.sp + 0x80);
    Num r89 = f32(frame.sp + 0x40);
    Num r90 = f32(frame.sp + 0x4C);
    Num r91 = f32(frame.sp + 0x34);
    Num r92 = f32(frame.sp + 0x38);
    Num r96 = f32(frame.sp + 0x44);
    Num r100 = f32(frame.sp + 0x50);
    f32(frame.sp + 0x30) = r69 * 1.0f + r75 * r73 + r76 * r70;
    f32(frame.sp + 0x3C) = r69 * r74 + r75 * r71 + r76 * r72;
    f32(frame.sp + 0x48) = r69 * r77 + r75 * r81 + r76 * r85;
    f32(frame.sp + 0x34) = r91 * 1.0f + r89 * r73 + r90 * r70;
    f32(frame.sp + 0x40) = r91 * r74 + r89 * r71 + r90 * r72;
    f32(frame.sp + 0x4C) = r91 * r77 + r89 * r81 + r90 * r85;
    f32(frame.sp + 0x38) = r92 * 1.0f + r96 * r73 + r100 * r70;
    f32(frame.sp + 0x44) = r92 * r74 + r96 * r71 + r100 * r72;
    f32(frame.sp + 0x50) = r92 * r77 + r96 * r81 + r100 * r85;
    Num r115 = call_f(f_0039BB28, 0x28A26C, r47);
    call(f_0039BD68, 0x28A278, r47);
    v118 = result();
    r120 = result_f();
    f32(frame.sp + 0x60) = r115;
    f32(frame.sp + 0x70) = r115;
    f32(frame.sp + 0x64) = r120;
    i32(frame.sp + 0x68) = 0;
    f32(frame.sp + 0x6C) = -r120;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x78) = 0;
    i32(frame.sp + 0x7C) = 0;
    f32(frame.sp + 0x80) = 1.0f;
    Num r122 = f32(frame.sp + 0x64);
    Num r123 = f32(frame.sp + 0x68);
    Num r124 = f32(frame.sp + 0x70);
    Num r125 = f32(frame.sp + 0x74);
    Num r126 = f32(frame.sp + 0x30);
    Num r127 = f32(frame.sp + 0x6C);
    Num r128 = f32(frame.sp + 0x60);
    Num r129 = f32(frame.sp + 0x3C);
    Num r130 = f32(frame.sp + 0x48);
    Num r131 = f32(frame.sp + 0x7C);
    Num r134 = r126 * r127 + r129 * r124 + r130 * r125;
    Num r135 = f32(frame.sp + 0x78);
    Num r141 = r126 * r135 + r129 * r131 + r130 * 1.0f;
    Num r142 = f32(frame.sp + 0x40);
    Num r143 = f32(frame.sp + 0x4C);
    Num r144 = f32(frame.sp + 0x34);
    Num r147 = r144 * r135 + r142 * r131 + r143 * 1.0f;
    Num r150 = r144 * r128 + r142 * r122 + r143 * r123;
    Num r151 = f32(frame.sp + 0x38);
    Num r154 = r144 * r127 + r142 * r124 + r143 * r125;
    Num r155 = f32(frame.sp + 0x44);
    Num r156 = f32(frame.sp + 0x50);
    Num r159 = r151 * r128 + r155 * r122 + r156 * r123;
    f32(frame.sp + 0x30) = r126 * r128 + r129 * r122 + r130 * r123;
    Num r162 = r151 * r127 + r155 * r124 + r156 * r125;
    f32(frame.sp + 0x3C) = r134;
    f32(frame.sp + 0x48) = r141;
    Num r165 = r151 * r135 + r155 * r131 + r156 * 1.0f;
    f32(frame.sp + 0x34) = r150;
    f32(frame.sp + 0x40) = r154;
    f32(frame.sp + 0x4C) = r147;
    f32(frame.sp + 0x38) = r159;
    f32(frame.sp + 0x44) = r162;
    f32(frame.sp + 0x50) = r165;
    Num r167 = f32(frame.sp + 0x30);
    Num r168 = f32(v36 + 0xC);
    Num r169 = f32(v36 + 0x18);
    Num r170 = f32(v36);
    Num r177 = f32(v36 + 4);
    Num r181 = f32(v36 + 0x10);
    Num r182 = f32(v36 + 0x1C);
    Num r183 = f32(v36 + 8);
    Num r187 = f32(v36 + 0x14);
    Num r191 = f32(v36 + 0x20);
    f32(v36 + 0x20) = r183 * r141 + r187 * r147 + r191 * r165;
    f32(v36) = r170 * r167 + r168 * r150 + r169 * r159;
    f32(v36 + 0xC) = r170 * r134 + r168 * r154 + r169 * r162;
    f32(v36 + 0x18) = r170 * r141 + r168 * r147 + r169 * r165;
    f32(v36 + 4) = r177 * r167 + r181 * r150 + r182 * r159;
    f32(v36 + 0x10) = r177 * r134 + r181 * r154 + r182 * r162;
    f32(v36 + 0x1C) = r177 * r141 + r181 * r147 + r182 * r165;
    f32(v36 + 8) = r183 * r167 + r187 * r150 + r191 * r159;
    f32(v36 + 0x14) = r183 * r134 + r187 * r154 + r191 * r162;
    return ret(v118);
}
DECOMP_PORT(0028A048, kDiffNoResult)
