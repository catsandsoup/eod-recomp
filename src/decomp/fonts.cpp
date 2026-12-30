// Letters: loading a font, measuring and drawing words.
// Limits: 8,064 bytes for words drawn during a race.
// Memory it takes, bytes: "gtext:fontTracker" 364, "gText ingame buffer" 8064.
// State: 0x3D7440, 0x3D743C, 0x4A7E3C, 0x4A7E38, 0x4A7E30, 0x4139D0, 0x4139C8, 0x413A20, 0x4A7E20, 0x3D7438.
// Called by: widgets_scroll, race_screens, menu_main, menu_save_names, paint_shop, career_results, widgets_more, widgets_events, ui_style.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_00132548(void), f_00132638(void);
void f_00294D40(void), f_00297298(void), f_00297548(void), f_00297A00(void), f_00297B40(void), f_002983E8(void), f_00298580(void);
void f_00298848(void), f_00298900(void), f_00298B00(void), f_002999C0(void), f_00299C60(void), f_00299CB8(void), f_00299D00(void);
void f_00299EA8(void), f_0029A020(void), f_0029A118(void), f_0029A2B8(void), f_0029ABF8(void), f_0029AD68(void), f_0029B0E8(void);
void f_0029B2C8(void), f_00331DF0(void), f_00331E48(void), f_003441B0(void), f_00348630(void), f_00348688(void), f_00348C40(void);
void f_0034DB70(void), f_0034DCB8(void), f_0034DD10(void), f_0034F830(void), f_0034F888(void), f_0034F8D0(void), f_0034F928(void);
void f_00354D08(void), f_00354DE8(void), f_00354E28(void), f_00354E78(void), f_00354EE0(void), f_0035DF10(void), f_00361708(void);
void f_00361BC8(void), f_0039BB28(void), f_0039BD68(void), f_003A5FD0(void), f_003A72D8(void), f_003A738C(void), f_003A78A0(void);
void f_003A7C70(void), f_003AB680(void);
}

using namespace decomp_lang;

// FontRelease
static void decomp_00298580(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t i = 0;
    if (i32(fonts::kept() + 0x168) > 0) {
        int32_t v14 = 0;
        for (;;) {
            int32_t v15 = fonts::kept();
            v16 = v15 + v14;
            if (i32(v16) == self) {
                int32_t v19 = i32(v16 + 8) - 1;
                i32(v16 + 8) = v19;
                if (v19 <= 0) {
                    call(f_00354D08, 0x2985E4, i32(self));
                    call(f_00132548, 0x2985EC, i32(v16));
                    int32_t v28 = i32(v16 + 4);
                    int32_t v29 = fonts::kept();
                    if (v28 != 0) {
                        call(f_0012DC38, 0x298600, v28);
                        v29 = fonts::kept();
                    }
                    int32_t v33 = i32(v29 + 0x168);
                    int32_t v34 = v14 + v29;
                    i32(v29 + 0x168) = v33 - 1;
                    int32_t v39 = v33 * 0xC + v29 - 0xC;
                    v19 = i32(v39 + 8);
                    u64(v34) = u64(v39);
                    i32(v34 + 8) = v19;
                }
                return ret(v19);
            }
            ++i;
            v14 += 0xC;
            if (i >= i32(v15 + 0x168)) break;
        }
    }
    return tail(frame, f_00331E48, 0x413830 /* "gText: I don't remember the font %p I was asked to forget" */, self);
}
DECOMP_PORT(00298580, 0)

// FontReadWidths
static void decomp_00298688(void) {
    Frame frame(0x4B0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v59;
    int32_t v13 = 0;
    int32_t i = 0;
    int32_t v17 = 1;
    int32_t v20 = b;
    int32_t v21 = call(f_00348630, 0x2986D4, self, 0);
    i32(frame.sp + 0x400) = frame.sp + 0x300;
    int32_t v27 = v21;
    for (;;) {
        int32_t v34 = v13 < 0xFF;
        if (i >= call(f_00348688, 0x298778, self)) break;
        int32_t v35 = i32(frame.sp + 0x400);
        if (v34 == 0) break;
        v13 = v27 & 0xFF;
        int32_t v37 = frame.sp + v13 + 0x100;
        i8(v35 + i) = v13;
        i8(frame.sp + v13) = (int32_t)((uint32_t)v27 >> 8);
        i8(v37) = (int32_t)((uint32_t)v27 >> 0x10);
        ++i;
        i8(frame.sp + v13 + 0x200) = v27 >> 0x18;
        v17 = v17 + i8(v37) + 2;
        v27 = call(f_00348630, 0x29873C, self, i);
        int32_t v56 = v20 + 1;
        if (0x80 - ((v27 * 0x100) >> 0x18) < v17) {
            v17 = 1;
            v20 = v56 + b;
        }
        v59 = 0x100;
        if (v20 >= 0x81) return ret(v59);
    }
    call(f_00348630, 0x298798, self, 0);
    int32_t j = 0;
    int32_t v68 = 1;
    int32_t v69 = b;
    for (;;) {
        v59 = 0x40;
        if (j >= call(f_00348688, 0x2987FC, self)) break;
        int32_t v82 = i8(frame.sp + u8(frame.sp + j + 0x300) + 0x100);
        v68 = v68 + v82 + 2;
        ++j;
        if (0x40 - v82 < v68) {
            v68 = 1;
            v69 = v69 + b + 1;
        }
        v59 = 0x80;
        if (v69 >= 0x41) break;
    }
    return ret(v59);
}
DECOMP_PORT(00298688, 0)

// ColourHalve
static void decomp_00298848(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self);
    int32_t v7 = (int32_t)((uint32_t)v1 >> 0x10) & 0xFF;
    int32_t v8 = (int32_t)((uint32_t)v1 >> 8) & 0xFF;
    int32_t v9 = v1 & 0xFF;
    int32_t v21 = ((0xC7 < v8 ? 0xC8 : v8) * 0x100) | ((0xC7 < v7 ? 0xC8 : v7) << 0x10);
    i32(self) = ((int32_t)((uint32_t)v1 >> 0x18) << 0x18) | (0xC7 < v9 ? 0xC8 : v9) | v21;
    return ret(v21);
}
DECOMP_PORT(00298848, kDiffNoResult)

// TextBegin
static void decomp_002988A8(void) {
    Frame frame(0x20);
    if (fonts::kept() != 0) call(f_00331DF0, 0x2988CC, 0x413870 /* "Font system already loaded! (gTextBegin() called twice)" */);
    int32_t v14 = call(f_0012E870, 0x2988DC, 0x16C, 0x4138A8 /* "gtext:fontTracker" */);
    fonts::kept() = v14;
    return tail(frame, f_003A5FD0, v14, 0, 0x16C);
}
DECOMP_PORT(002988A8, kDiffNoResult)

// FontLoad
static void decomp_00298900(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v34;
    int32_t v65;
    int32_t v68;
    int32_t i = 0;
    if (i32(fonts::kept() + 0x168) > 0) {
        int32_t v15 = 0;
        for (;;) {
            int32_t v20 = call(f_003A72D8, 0x298954, i32(fonts::kept() + v15 + 4), self);
            int32_t v23 = fonts::kept();
            if (v20 == 0) {
                int32_t v26 = i;
                if (v26 < 0) break;
                int32_t v32 = fonts::kept() + v26 * 0xC;
                v34 = i32(v32);
                i32(v32 + 8) = i32(v32 + 8) + 1;
                return ret(v34);
            }
            ++i;
            v15 += 0xC;
            if (i >= i32(v23 + 0x168)) break;
        }
    }
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x14) = 0;
    int32_t v45 = call(f_00132638, 0x2989D0, self, 0x47544558, frame.sp + 0x10, frame.sp + 0x14, frame.sp + 0x18, frame.sp + 0x1C);
    int32_t v49 = i32(frame.sp + 0x18);
    if (v45 != 0) {
        int32_t v57 = i32(frame.sp + 0x1C);
        if (v49 == 0) {
            call(f_00331DF0, 0x298A0C, 0x4138E8 /* "Duplicate fonts allocated (%s).  Why? How? Arrrrrrggggg." */, self);
            v57 = i32(frame.sp + 0x1C);
        }
        if (v57 == 0) {
            v65 = v45 + 0x1380;
            v68 = frame.sp;
        } else {
            v65 = v45 + 0x1380;
            int32_t v67 = 0xDF;
            for (;;) {
                v67 -= 0x20;
                if (v67 < 0) {
                    v68 = frame.sp;
                    break;
                }
            }
        }
        call(f_003A7C70, 0x298A58, v68, self, 0xB);
        i8(frame.sp + 0xB) = 0;
        call(f_003A738C, 0x298A68, frame.sp, 0x413940 /* ".tex" */);
        int32_t v84 = v65;
        if ((uint32_t)call(f_003A78A0, 0x298A70, frame.sp) >= (uint32_t)0x11) {
            int32_t length = call(f_003A78A0, 0x298A8C, frame.sp);
            call(f_00331DF0, 0x298AA0, 0x413948 /* "gText: Texture name %s is longer than %d, it's %d" */, frame.sp, 0x10, length);
            v84 = v65;
        }
        int32_t v99 = call(f_00354DE8, 0x298AAC, frame.sp, v84);
        if (v99 != -1) {
            i32(v45) = v99;
            call(f_002983E8, 0x298ADC, v45, self);
            v34 = v45;
        } else {
            call(f_00331E48, 0x298AC8, 0x413980 /* "gText: Failed to extract texture with font- returning NULL f" */);
            v34 = 0;
        }
    } else {
        call(f_00331E48, 0x2989EC, 0x413928 /* "gText: Null font %s!" */, self);
        v34 = 0;
    }
    return ret(v34);
}
DECOMP_PORT(00298900, 0)

// FontFree
static void decomp_00298B00(void) {
    const int32_t self = arg(0);
    return tail(f_00298580, self);
}
DECOMP_PORT(00298B00, 0)

// TextBoundsOf
static void decomp_00298B08(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    Num r33;
    Num r72;
    int32_t i = 0;
    f32(frame.sp + 4) = x0;
    f32(frame.sp + 8) = x1;
    i32(frame.sp) = c;
    if (self != 0) {
        Num r34 = 0.0f;
        int32_t j = 0;
        Num r37 = 0.0f;
        int32_t v38 = u8(self);
        if (i8(self) != 0) {
            int32_t v39 = self;
            for (;;) {
                int32_t v41 = u8(v39);
                ++j;
                v39 = self + j;
                r34 += to_float(i8(b + v41 + 0x104));
                if (i8(v39) == 0) break;
            }
        }
        int32_t k = 0;
        if (v38 != 0) {
            int32_t v48 = self;
            for (;;) {
                int32_t v51 = u8(v48);
                ++k;
                v48 = self + k;
                r37 += to_float(i8(b + v51 + 4) + i8(b + v51 + 0x204));
                if (i8(v48) == 0) break;
            }
        }
        r33 = (r34 + r37 * x5) * x2;
    } else {
        r33 = 0.0f * x2;
    }
    Num r65 = x3 - r33;
    int32_t length = call(f_003A78A0, 0x298C34, self);
    if (length < 0) {
        Num r76 = to_float((length & 1) | (int32_t)((uint32_t)length >> 1));
        r72 = r65 / (r76 + r76);
    } else {
        r72 = r65 / to_float(length);
    }
    call(f_00298848, 0x298C74, frame.sp);
    int32_t v82 = i8(self);
    if (v82 != 0) {
        int32_t v84 = call(f_00294D40, 0x298C88);
        int32_t v87 = i8(b + 0x304);
        Num r89 = f32(v84 + 0x34);
        call(f_002999C0, 0x298CC4, self, b, frame.sp + 4, frame.sp + 8, d, x2, x5);
        call(f_00299C60, 0x298CD0, b, i32(frame.sp));
        if (i8(self) != 0) {
            int32_t v113 = u8(self);
            for (;;) {
                int32_t v118 = b + v113 + 0x104;
                Num r121 = f32(frame.sp + 8);
                ++i;
                Num r127 = f32(frame.sp + 4) + to_float(i8(b + v113 + 4)) * x2 * x5;
                f32(frame.sp + 4) = r127;
                call(f_0029ABF8, 0x298D50, b, v113, r127, Num(r121 + to_float(v87) * x2 * r89), Num(r127 + to_float(i8(v118)) * x2), r121, x4);
                int32_t v137 = self + i;
                Num r144 = f32(frame.sp + 4) + to_float(i8(v118)) * x2;
                f32(frame.sp + 4) = r144;
                f32(frame.sp + 4) = r144 + (to_float(i8(b + v113 + 0x204)) * x2 * x5 + r72);
                if (i8(v137) == 0) break;
                v113 = u8(v137);
            }
        }
        v82 = call(f_00299D00, 0x298DB4);
    }
    return ret(v82);
}
DECOMP_PORT(00298B08, kDiffNoResult)

// TextDrawWrapped
static void decomp_00298DF8(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    int32_t v133;
    Num r136;
    int32_t v139;
    int32_t v144;
    Num r17;
    Num r23;
    int32_t i;
    Num r156;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v40;
    int32_t v45;
    int32_t v47;
    int32_t v52;
    Num r53;
    Num r54;
    int32_t v56;
    int32_t v57;
    int32_t j;
    int32_t v65;
    int32_t v67;
    Num r80;
    Num r81;
    int32_t v83;
    int32_t v84;
    int32_t k;
    int32_t v93;
    int32_t v94;
    Num r113;
    r17 = x0;
    r23 = x1;
    i = 0;
    i32(frame.sp) = c;
    call(f_00298848, 0x298E60, frame.sp);
    v36 = i8(self);
    v37 = u8(self);
    if (v36 != 0) {
        v38 = i8(b + 0x304);
        v40 = u8(b + 0x304);
        if ((d & 1) == 0) {
            v52 = self;
            if ((d & 2) == 0) {
                v47 = i32(frame.sp);
                if ((d & 4) == 0) {
                    v45 = d & 8;
                } else {
                    r80 = 0.0f;
                    v45 = d & 8;
                    r81 = 0.0f;
                    v83 = self;
                    for (;;) {
                        v84 = u8(v52);
                        ++v83;
                        v52 = v83;
                        r80 += to_float(i8(b + v84 + 0x104));
                        if (i8(v52) == 0) {
                            k = 0;
                            if (v37 != 0) {
                                v93 = self;
                                for (;;) {
                                    v94 = u8(v93);
                                    ++k;
                                    v93 = self + k;
                                    r81 += to_float(i8(b + v94 + 4) + i8(b + v94 + 0x204));
                                    if (i8(v93) == 0) break;
                                }
                            }
                            r23 += (r80 + r81) * x2 * 0.5f;
                            break;
                        }
                    }
                }
            } else {
                r53 = 0.0f;
                v47 = i32(frame.sp);
                v45 = d & 8;
                r54 = 0.0f;
                v56 = self;
                for (;;) {
                    v57 = u8(v52);
                    ++v56;
                    v52 = v56;
                    r53 += to_float(i8(b + v57 + 0x104));
                    if (i8(v52) == 0) {
                        j = 0;
                        if (v37 != 0) {
                            v65 = self;
                            for (;;) {
                                v67 = u8(v65);
                                ++j;
                                v65 = self + j;
                                r54 += to_float(i8(b + v67 + 4) + i8(b + v67 + 0x204));
                                if (i8(v65) == 0) break;
                            }
                        }
                        r23 += (r53 + r54) * x2;
                        break;
                    }
                }
            }
        } else {
            v45 = d & 8;
            v47 = i32(frame.sp);
            r23 += to_float(i8(b + (v37 & 0xFF) + 4));
        }
        if (v45 == 0) {
            if ((d & 0x20) == 0) {
                if ((d & 0x10) == 0) goto L299098;
                r113 = to_float((int8_t)v40) * x2 * 0.5f;
            } else {
                r113 = to_float(i8(b + 0x306)) * x2;
            }
        } else {
            r113 = to_float((int8_t)v40) * x2;
        }
        r17 += r113;
L299098:
        call(f_00299C60, 0x2990A4, b, v47);
        v133 = self;
        if (i8(v133) != 0) {
            r136 = r17 + to_float(v38) * x2;
            for (;;) {
                v139 = u8(v133);
                v144 = b + v139 + 0x104;
                ++i;
                r156 = r23 - to_float(i8(b + v139 + 4)) * x2;
                call(f_00299EA8, 0x299120, b, v139, r17, r156, x3, r136, Num(r156 - to_float(i8(v144)) * x2), x3);
                v133 = self + i;
                r23 = r156 - to_float(i8(v144) + i8(b + v139 + 0x204)) * x2;
                if (i8(v133) == 0) break;
            }
        }
        v36 = call(f_00299D00, 0x299158);
    }
    return ret(v36);
}
DECOMP_PORT(00298DF8, kDiffNoResult)

// TextDrawPlain
static void decomp_00299198(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    return tail(f_0029AD68, self, b, -1, 9, x0, x1, Num(0.0f));
}
DECOMP_PORT(00299198, kDiffNoResult)

// TextPrintAt
static void decomp_002991B0(void) {
    Frame frame(0x190);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t i = 0;
    u64(frame.sp + 0x170) = e;
    u64(frame.sp + 0x178) = f;
    u64(frame.sp + 0x180) = g;
    u64(frame.sp + 0x188) = h;
    call(f_003AB680, 0x299220, frame.sp, d, frame.sp + 0x170);
    f32(frame.sp + 0x84) = x0;
    f32(frame.sp + 0x88) = x1;
    i32(frame.sp + 0x80) = b;
    call(f_00298848, 0x299238, frame.sp + 0x80);
    int32_t v43 = i8(frame.sp);
    if (v43 != 0) {
        call(f_002999C0, 0x299264, frame.sp, self, frame.sp + 0x84, frame.sp + 0x88, c, Num(1.0f), Num(1.0f));
        int32_t v55 = call(f_00294D40, 0x29926C);
        int32_t v58 = i8(self + 0x304);
        Num r60 = f32(v55 + 0x34);
        call(f_00299C60, 0x299290, self, i32(frame.sp + 0x80));
        if (i8(frame.sp) != 0) {
            int32_t v73 = u8(frame.sp);
            for (;;) {
                int32_t v78 = self + v73 + 0x104;
                int32_t v81 = i8(v78);
                ++i;
                Num r84 = f32(frame.sp + 0x88);
                Num r88 = f32(frame.sp + 0x84) + to_float(i8(self + v73 + 4));
                f32(frame.sp + 0x84) = r88;
                call(f_0029ABF8, 0x299308, self, v73, r88, Num(r84 + to_float(v58) * r60), Num(r88 + to_float(v81)), r84, x2);
                int32_t v97 = frame.sp + i;
                f32(frame.sp + 0x84) = f32(frame.sp + 0x84) + to_float(i8(v78) + i8(self + v73 + 0x204));
                if (i8(v97) == 0) break;
                v73 = u8(v97);
            }
        }
        v43 = call(f_00299D00, 0x299348);
    }
    return ret(v43);
}
DECOMP_PORT(002991B0, kDiffNoResult)

// TextPrintCentred
static void decomp_00299380(void) {
    Frame frame(0x190);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    u64(frame.sp + 0x160) = c;
    int32_t i = 0;
    u64(frame.sp + 0x168) = d;
    u64(frame.sp + 0x170) = e;
    u64(frame.sp + 0x178) = f;
    u64(frame.sp + 0x180) = g;
    u64(frame.sp + 0x188) = h;
    call(f_003AB680, 0x2993E4, frame.sp, b, frame.sp + 0x160);
    f32(frame.sp + 0x84) = x0;
    f32(frame.sp + 0x88) = x1;
    i32(frame.sp + 0x80) = -1;
    call(f_00298848, 0x299404, frame.sp + 0x80);
    int32_t v39 = i8(frame.sp);
    if (v39 != 0) {
        call(f_002999C0, 0x299430, frame.sp, self, frame.sp + 0x84, frame.sp + 0x88, 9, Num(1.0f), Num(1.0f));
        int32_t v51 = call(f_00294D40, 0x299438);
        int32_t v54 = i8(self + 0x304);
        Num r56 = f32(v51 + 0x34);
        call(f_00299C60, 0x29945C, self, i32(frame.sp + 0x80));
        if (i8(frame.sp) != 0) {
            int32_t v69 = u8(frame.sp);
            for (;;) {
                ++i;
                int32_t v73 = self + v69 + 0x104;
                int32_t v76 = i8(v73);
                Num r79 = f32(frame.sp + 0x88);
                Num r85 = f32(frame.sp + 0x84) + to_float(i8(self + v69 + 4));
                f32(frame.sp + 0x84) = r85;
                call(f_0029ABF8, 0x2994D4, self, v69, r85, Num(r79 + to_float(v54) * r56), Num(r85 + to_float(v76)), r79, Num(1.0f));
                int32_t v94 = frame.sp + i;
                f32(frame.sp + 0x84) = f32(frame.sp + 0x84) + to_float(i8(v73) + i8(self + v69 + 0x204));
                if (i8(v94) == 0) break;
                v69 = u8(v94);
            }
        }
        v39 = call(f_00299D00, 0x299514);
    }
    return ret(v39);
}
DECOMP_PORT(00299380, 0)

// TextPrintScaled
static void decomp_00299548(void) {
    Frame frame(0x190);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t i = 0;
    u64(frame.sp + 0x170) = e;
    u64(frame.sp + 0x178) = f;
    u64(frame.sp + 0x180) = g;
    u64(frame.sp + 0x188) = h;
    call(f_003AB680, 0x2995C8, frame.sp, d, frame.sp + 0x170);
    f32(frame.sp + 0x84) = x0;
    f32(frame.sp + 0x88) = x1;
    i32(frame.sp + 0x80) = b;
    call(f_00298848, 0x2995E0, frame.sp + 0x80);
    int32_t v49 = i8(frame.sp);
    if (v49 != 0) {
        int32_t v51 = call(f_00294D40, 0x2995F4);
        int32_t v54 = i8(self + 0x304);
        Num r56 = f32(v51 + 0x34);
        call(f_002999C0, 0x299630, frame.sp, self, frame.sp + 0x84, frame.sp + 0x88, c, x3, x4);
        call(f_00299C60, 0x29963C, self, i32(frame.sp + 0x80));
        if (i8(frame.sp) != 0) {
            int32_t v80 = u8(frame.sp);
            for (;;) {
                int32_t v85 = self + v80 + 0x104;
                int32_t v88 = i8(v85);
                ++i;
                Num r91 = f32(frame.sp + 0x88);
                Num r98 = f32(frame.sp + 0x84) + to_float(i8(self + v80 + 4)) * x3 * x4;
                f32(frame.sp + 0x84) = r98;
                call(f_0029ABF8, 0x2996BC, self, v80, r98, Num(r91 + to_float(v54) * x3 * r56), Num(r98 + to_float(v88) * x3), r91, x2);
                int32_t v107 = frame.sp + i;
                f32(frame.sp + 0x84) = f32(frame.sp + 0x84) + to_float(i8(v85)) * x3 + to_float(i8(self + v80 + 0x204)) * x3 * x4;
                if (i8(v107) == 0) break;
                v80 = u8(v107);
            }
        }
        v49 = call(f_00299D00, 0x299714);
    }
    return ret(v49);
}
DECOMP_PORT(00299548, 0)

// TextPrintFlags
static void decomp_00299758(void) {
    Frame frame(0x180);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t i = 0;
    u64(frame.sp + 0x168) = f;
    u64(frame.sp + 0x170) = g;
    u64(frame.sp + 0x178) = h;
    call(f_003AB680, 0x2997D8, frame.sp, e, frame.sp + 0x168);
    f32(frame.sp + 0x84) = x0;
    f32(frame.sp + 0x88) = x1;
    i32(frame.sp + 0x80) = b;
    call(f_00298848, 0x2997F0, frame.sp + 0x80);
    int32_t v50 = i8(frame.sp);
    if (v50 != 0) {
        int32_t v52 = call(f_00294D40, 0x299804);
        int32_t v55 = i8(self + 0x304);
        Num r57 = f32(v52 + 0x34);
        call(f_002999C0, 0x299840, frame.sp, self, frame.sp + 0x84, frame.sp + 0x88, c, x3, x4);
        call(f_00299CB8, 0x299850, self, d, i32(frame.sp + 0x80));
        if (i8(frame.sp) != 0) {
            int32_t v82 = u8(frame.sp);
            for (;;) {
                int32_t v87 = self + v82 + 0x104;
                int32_t v90 = i8(v87);
                ++i;
                Num r93 = f32(frame.sp + 0x88);
                Num r100 = f32(frame.sp + 0x84) + to_float(i8(self + v82 + 4)) * x3 * x4;
                f32(frame.sp + 0x84) = r100;
                call(f_0029ABF8, 0x2998D4, self, v82, r100, Num(r93 + to_float(v55) * x3 * r57), Num(r100 + to_float(v90) * x3), r93, x2);
                int32_t v109 = frame.sp + i;
                f32(frame.sp + 0x84) = f32(frame.sp + 0x84) + to_float(i8(v87)) * x3 + to_float(i8(self + v82 + 0x204)) * x3 * x4;
                if (i8(v109) == 0) break;
                v82 = u8(v109);
            }
        }
        v50 = call(f_00299D00, 0x29992C);
    }
    return ret(v50);
}
DECOMP_PORT(00299758, 0)

// FontShowSheet
static void decomp_00299970(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    call(f_0034F830, 0x299980, i32(self));
    call(f_0034DD10, 0x2999B0, 0, 0, 0x100, 0x100, -1, Num(0.0f), Num(0.0f), Num(1.0f), Num(1.0f));
    return tail(frame, f_0034DCB8);
}
DECOMP_PORT(00299970, 0)

// TextAlign
static void decomp_002999C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v64;
    int32_t v67;
    int32_t v68;
    int32_t v7;
    int32_t i;
    Num r17;
    Num r18;
    Num r19;
    int32_t v84;
    Num r21;
    int32_t v22;
    int32_t v23;
    Num r86;
    int32_t v25;
    Num r89;
    int32_t v31;
    int32_t v33;
    int32_t v35;
    Num r48;
    int32_t j;
    Num r51;
    Num r52;
    Num r54;
    int32_t v55;
    int32_t v57;
    int32_t v58;
    if ((e & 1) == 0) {
        if ((e & 2) == 0) {
            v7 = e & 8;
            if ((e & 4) == 0) goto L299BD8;
            j = 0;
            if (self != 0) {
                r52 = 0.0f;
                r54 = 0.0f;
                v55 = u8(self);
                if (i8(self) == 0) {
                    r18 = f32(c);
                    v7 = e & 8;
                    v64 = 0;
                } else {
                    r18 = f32(c);
                    v57 = self;
                    v7 = e & 8;
                    for (;;) {
                        v58 = u8(v57);
                        ++j;
                        v57 = self + j;
                        r52 += to_float(i8(b + v58 + 0x104));
                        if (i8(v57) == 0) {
                            v64 = 0;
                            break;
                        }
                    }
                }
                if (v55 != 0) {
                    v67 = self;
                    for (;;) {
                        v68 = u8(v67);
                        ++v64;
                        v67 = self + v64;
                        r54 += to_float(i8(b + v68 + 4) + i8(b + v68 + 0x204));
                        if (i8(v67) == 0) break;
                    }
                }
                r51 = r52 + r54 * x1;
            } else {
                r51 = 0.0f;
                v7 = e & 8;
                r18 = f32(c);
            }
            r48 = r51 * x0 * 0.5f;
        } else {
            i = 0;
            if (self != 0) {
                r19 = 0.0f;
                r21 = 0.0f;
                v22 = u8(self);
                if (i8(self) == 0) {
                    r18 = f32(c);
                    v7 = e & 8;
                    v31 = 0;
                } else {
                    r18 = f32(c);
                    v23 = self;
                    v7 = e & 8;
                    for (;;) {
                        v25 = u8(v23);
                        ++i;
                        v23 = self + i;
                        r19 += to_float(i8(b + v25 + 0x104));
                        if (i8(v23) == 0) {
                            v31 = 0;
                            break;
                        }
                    }
                }
                if (v22 != 0) {
                    v33 = self;
                    for (;;) {
                        v35 = u8(v33);
                        ++v31;
                        v33 = self + v31;
                        r21 += to_float(i8(b + v35 + 4) + i8(b + v35 + 0x204));
                        if (i8(v33) == 0) break;
                    }
                }
                r17 = r19 + r21 * x1;
            } else {
                r17 = 0.0f;
                v7 = e & 8;
                r18 = f32(c);
            }
            r48 = r17 * x0;
        }
        f32(c) = r18 - r48;
    } else {
        v7 = e & 8;
        f32(c) = f32(c) - to_float(i8(b + u8(self) + 4));
    }
L299BD8:
    if (v7 == 0) {
        v84 = e & 0x10;
        if ((e & 0x20) == 0) {
            if (v84 == 0) return ret(v84);
            v84 = i8(b + 0x304);
            r86 = f32(d);
            r89 = to_float(v84) * x0 * 0.5f;
        } else {
            v84 = i8(b + 0x306);
            r86 = f32(d);
            r89 = to_float(v84) * x0;
        }
    } else {
        v84 = i8(b + 0x304);
        r86 = f32(d);
        r89 = to_float(v84) * x0;
    }
    f32(d) = r86 - r89;
    return ret(v84);
}
DECOMP_PORT(002999C0, kDiffNoResult)

// FontBeginContext
static void decomp_00299C60(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_00294D40, 0x299C80);
    i32(0x4A7E30) = call(f_00297A00, 0x299C8C, b);
    return tail(frame, f_0034F928, i32(self), v10);
}
DECOMP_PORT(00299C60, kDiffNoResult)

// FontBeginLayer
static void decomp_00299CB8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(0x4A7E30) = call(f_00297A00, 0x299CD8, c);
    return tail(frame, f_0034F928, i32(self), b);
}
DECOMP_PORT(00299CB8, kDiffNoResult)

// FontEnd
static void decomp_00299D00(void) {
    return tail(f_0034F888);
}
DECOMP_PORT(00299D00, 0)

// GlyphDraw
static void decomp_00299D08(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v5 = (int8_t)b;
    int32_t v24 = i8(self + 0x304);
    i8(frame.sp) = v5;
    int32_t v29 = i8(self + (v5 & 0xFF) + 0x104);
    Num r30 = x1 + to_float(v24);
    Num r33 = x0 + to_float(v29);
    if (v5 != 0x20) {
        int32_t v34 = v5 * 0x10;
        int32_t v38 = i32(0x4A7E30);
        int32_t v39 = self + v34 + 0x30C;
        int32_t v40 = self + v34 + 0x308;
        call(f_00297298, 0x299DC4, frame.sp + 0x10, v38, x0, r30, Num(0.0f), Num(f32(v40)), Num(f32(v39)));
        int32_t v52 = self + v34 + 0x310;
        call(f_00297298, 0x299DEC, frame.sp + 0x30, v38, r33, r30, Num(0.0f), Num(f32(v52)), Num(f32(v39)));
        int32_t v64 = self + v34 + 0x314;
        call(f_00297298, 0x299E14, frame.sp + 0x50, v38, x0, x1, Num(0.0f), Num(f32(v40)), Num(f32(v64)));
        call(f_00297298, 0x299E34, frame.sp + 0x70, v38, r33, x1, Num(0.0f), Num(f32(v52)), Num(f32(v64)));
        int32_t v90 = i32(0x4139D0);
        u64(frame.sp + 0x90) = u64(0x4139C8);
        i32(frame.sp + 0x98) = v90;
        v29 = call(f_0034DB70, 0x299E70, frame.sp + 0x10, kKeep, frame.sp + 0x90, 6);
    }
    return ret(v29);
}
DECOMP_PORT(00299D08, 0)

// GlyphDrawScaled
static void decomp_00299EA8(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    int32_t v2 = 0x20;
    if (b != 0x20) {
        int32_t v31 = b * 0x10;
        int32_t v35 = i32(0x4A7E30);
        int32_t v36 = self + v31 + 0x308;
        int32_t v37 = self + v31 + 0x314;
        call(f_00297298, 0x299F34, frame.sp, v35, x0, x1, x2, Num(f32(v36)), Num(f32(v37)));
        int32_t v47 = self + v31 + 0x30C;
        call(f_00297298, 0x299F5C, frame.sp + 0x20, v35, x3, x1, x2, Num(f32(v36)), Num(f32(v47)));
        int32_t v59 = self + v31 + 0x310;
        call(f_00297298, 0x299F84, frame.sp + 0x40, v35, x0, x4, x5, Num(f32(v59)), Num(f32(v37)));
        call(f_00297298, 0x299FA4, frame.sp + 0x60, v35, x3, x4, x5, Num(f32(v59)), Num(f32(v47)));
        int32_t v85 = i32(0x4139D0);
        u64(frame.sp + 0x80) = u64(0x4139C8);
        i32(frame.sp + 0x88) = v85;
        v2 = call(f_0034DB70, 0x299FE0, frame.sp, kKeep, frame.sp + 0x80, 6);
    }
    return ret(v2);
}
DECOMP_PORT(00299EA8, kDiffNoResult)

// QueuedTextWidth
static void decomp_0029A020(void) {
    const int32_t self = arg(0);
    Num r9 = 0.0f;
    int32_t i = 0;
    int32_t v11 = i32(0x4A7E38);
    int32_t v12 = queued_text::lines() + self * 0x54;
    Num r13 = 0.0f;
    int32_t v15 = u8(v12);
    if (i8(v12) != 0) {
        int32_t v16 = v12;
        for (;;) {
            int32_t v18 = u8(v16);
            ++i;
            v16 = v12 + i;
            r9 += to_float(i8(v11 + v18 + 0x104));
            if (i8(v16) == 0) break;
        }
    }
    int32_t j = 0;
    Num r32 = r9 * f32(self * 0x54 + queued_text::lines() + 0x4C);
    if (v15 != 0) {
        int32_t v34 = v12;
        for (;;) {
            int32_t v36 = u8(v34);
            ++j;
            v34 = v12 + j;
            r13 += to_float(i8(v11 + v36 + 4) + i8(v11 + v36 + 0x204));
            if (i8(v34) == 0) break;
        }
    }
    int32_t v51 = self * 0x54 + queued_text::lines();
    return ret_f(r32 + r13 * f32(v51 + 0x50), v51);
}
DECOMP_PORT(0029A020, kDiffFloatRet | kDiffNoResult)

// QueuedTextAlign
static void decomp_0029A118(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r37;
    int32_t v39;
    int32_t v10;
    int32_t v42;
    Num r46;
    int32_t v19;
    int32_t v22;
    Num r23;
    Num r24;
    int32_t v61;
    Num r62;
    Num r63;
    v10 = self * 0x54;
    v19 = v10 + queued_text::lines();
    v22 = i32(0x4A7E38);
    r23 = f32(v19 + 0x4C);
    r24 = f32(v19 + 0x50);
    if ((b & 1) == 0) {
        if ((b & 2) == 0) {
            v42 = b & 8;
            if ((b & 4) == 0) goto L29A1EC;
            r46 = call_f(f_0029A020, 0x29A1C8, self);
            v39 = v10 + queued_text::lines();
            r37 = r46 * 0.5f;
        } else {
            r37 = call_f(f_0029A020, 0x29A1AC, self);
            v39 = v10 + queued_text::lines();
        }
        f32(v39 + 0x40) = f32(v39 + 0x40) - r37;
    } else {
        f32(v19 + 0x40) = f32(v19 + 0x40) - to_float(i8(v22 + u8(v19) + 4)) * r24;
    }
    v42 = b & 8;
L29A1EC:
    if (v42 == 0) {
        if ((b & 0x20) == 0) {
            v61 = 0x54;
            if ((b & 0x10) == 0) return ret(v61);
            v61 = self * v61 + queued_text::lines();
            r63 = f32(v61 + 0x44);
            r62 = to_float(i8(v22 + 0x304)) * r23 * 0.5f;
        } else {
            v61 = self * 0x54 + queued_text::lines();
            r62 = to_float(i8(v22 + 0x306)) * r23;
            r63 = f32(v61 + 0x44);
        }
    } else {
        v61 = self * 0x54 + queued_text::lines();
        r62 = to_float(i8(v22 + 0x304)) * r23;
        r63 = f32(v61 + 0x44);
    }
    f32(v61 + 0x44) = r63 - r62;
    return ret(v61);
}
DECOMP_PORT(0029A118, kDiffNoResult)

// QueuedTextDrawAll
static void decomp_0029A2B8(void) {
    Frame frame(0x100);
    int32_t v39;
    Num r97;
    int32_t v6 = 0;
    int32_t i = 0;
    int32_t v19 = i32(0x4A7E38);
    call(f_0034F8D0, 0x29A30C, i32(v19));
    if (queued_text::count() <= 0) {
        v39 = v6 * 4;
    } else {
        for (;;) {
            int32_t v29 = i * 0x54;
            ++i;
            v6 += call(f_003A78A0, 0x29A338, queued_text::lines() + v29);
            if (i >= queued_text::count()) {
                v39 = v6 * 4;
                break;
            }
        }
    }
    if (v39 > 0 && call(f_0035DF10, 0x29A368, v39) != 0) {
        int32_t v47 = 0;
        if (queued_text::count() > 0) {
            int32_t v48 = i32(0x4A7E38);
            for (;;) {
                int32_t v52 = v47 * 0x54;
                int32_t v54 = i8(v48 + 0x304);
                int32_t v55 = queued_text::lines();
                i32(frame.sp + 4) = frame.sp;
                i32(frame.sp + 0x14) = 0;
                int32_t v58 = v52 + v55;
                f32(frame.sp) = f32(v58 + 0x44) + to_float(v54) * f32(v58 + 0x4C);
                int32_t v64 = queued_text::lines() + v52;
                i32(frame.sp + 8) = v64 + 0x44;
                i32(frame.sp + 0xC) = v64 + 0x4C;
                i32(frame.sp + 0x10) = v64 + 0x50;
                Num r70 = f32(v64 + 0x40);
                if (i8(v64) == 0) {
                    i32(frame.sp + 0x1C) = v47 + 1;
                } else {
                    Num r71 = f32(v64 + 0x4C);
                    i32(frame.sp + 0x18) = v19 + 4;
                    Num r75 = f32(v64 + 0x50);
                    i32(frame.sp + 0x20) = v19 + 0x308;
                    i32(frame.sp + 0x34) = v19 + 0x104;
                    i32(frame.sp + 0x24) = v19 + 0x30C;
                    i32(frame.sp + 0x28) = v19 + 0x310;
                    i32(frame.sp + 0x2C) = v19 + 0x314;
                    i32(frame.sp + 0x30) = v19 + 0x204;
                    i32(frame.sp + 0x1C) = v47 + 1;
                    for (;;) {
                        int32_t v90 = u8(v47 * 0x54 + queued_text::lines() + i32(frame.sp + 0x14));
                        Num r95 = to_float(i8(i32(frame.sp + 0x18) + v90));
                        if (!(0.0f < r95)) {
                            r97 = r95 / r75;
                        } else {
                            r97 = r95 * r75;
                        }
                        Num r98 = r70 + r97;
                        int32_t v100 = v90 * 0x10;
                        int32_t v103 = i32(frame.sp + 0x34) + v90;
                        int32_t v106 = i32(frame.sp + 0x20) + v100;
                        int32_t v112 = i32(frame.sp + 0x24) + v100;
                        int32_t v118 = i32(frame.sp + 0x28) + v100;
                        int32_t v121 = i32(frame.sp + 0x2C) + v100;
                        Num r123 = r98 + to_float(i8(v103)) * r71;
                        call(f_00361708, 0x29A500, i32(v64 + 0x48), 0, r98, Num(f32(i32(frame.sp + 4))), Num(0.0f), Num(f32(v106)), Num(f32(v112)));
                        call(f_00361708, 0x29A524, i32(v64 + 0x48), 0, r123, Num(f32(i32(frame.sp + 4))), Num(0.0f), Num(f32(v118)), Num(f32(v112)));
                        call(f_00361708, 0x29A548, i32(v64 + 0x48), 1, r98, Num(f32(i32(frame.sp + 8))), Num(0.0f), Num(f32(v106)), Num(f32(v121)));
                        call(f_00361708, 0x29A56C, i32(v64 + 0x48), 1, r123, Num(f32(i32(frame.sp + 8))), Num(0.0f), Num(f32(v118)), Num(f32(v121)));
                        int32_t v166 = i8(i32(frame.sp + 0x30) + v90);
                        r71 = f32(i32(frame.sp + 0xC));
                        Num r169 = r98 + to_float(i8(v103)) * r71;
                        if (v166 <= 0) {
                            r75 = f32(i32(frame.sp + 0x10));
                            r70 = r169 + to_float(v166) / r75;
                        } else {
                            r75 = f32(i32(frame.sp + 0x10));
                            r70 = r169 + to_float(v166) * r75;
                        }
                        int32_t v180 = i32(frame.sp + 0x14);
                        int32_t v184 = queued_text::lines();
                        i32(frame.sp + 0x14) = v180 + 1;
                        if (i8(v47 * 0x54 + v184 + v180 + 1) == 0) break;
                    }
                }
                v47 = i32(frame.sp + 0x1C);
                v48 = i32(0x4A7E38);
                if (v47 >= queued_text::count()) break;
            }
        }
        call(f_00361BC8, 0x29A648);
    }
    call(f_0034F888, 0x29A650);
    queued_text::count() = 0;
    return ret(0x4A7E38);
}
DECOMP_PORT(0029A2B8, kDiffNoResult)

// TextPrintBox
static void decomp_0029A698(void) {
    Frame frame(0x180);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t i = 0;
    u64(frame.sp + 0x170) = g;
    u64(frame.sp + 0x178) = h;
    call(f_003AB680, 0x29A70C, frame.sp, f, frame.sp + 0x170);
    Num r44 = to_float(i8(b + 0x304)) * x1;
    int32_t v46 = to_int(r44);
    int32_t v47 = d - v46;
    if (i8(frame.sp) != 0) {
        call(f_00348C40, 0x29A73C, self);
        int32_t v53 = call(f_00354E78, 0x29A744, i32(b));
        v46 = i8(frame.sp);
        if (v53 != 0) {
            Num r58 = to_float(c);
            int32_t v62 = frame.sp;
            if (v46 != 0) {
                for (;;) {
                    int32_t v66 = u8(v62);
                    int32_t v87 = b + v66 * 0x10 + 0x308;
                    Num r90 = to_float(v47) + to_float(i8(b + 0x304) + 3) * x1;
                    Num r92 = r58 + to_float(i8(b + v66 + 4)) * x0;
                    Num r96 = r92 + to_float(i8(b + v66 + 0x104)) * x0;
                    ++i;
                    call(f_003441B0, 0x29A840, v53, to_int(r92 + 0.5f), to_int(r90 + 0.5f), to_int(r96 + 0.5f), to_int(r90 + r44 + 0.5f), e, Num(f32(v87)), Num(f32(v87 + 4)), Num(f32(v87 + 8)), Num(f32(v87 + 0xC)));
                    v62 = frame.sp + i;
                    r58 = r96 + to_float(i8(b + v66 + 0x204)) * x0;
                    if (i8(v62) == 0) break;
                }
            }
            v46 = call(f_00354E28, 0x29A870);
        }
    }
    return ret(v46);
}
DECOMP_PORT(0029A698, kDiffNoResult)

// FontsStaticInit
static void decomp_0029A8B0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x29A8C4, 0x4A7E28);
    i32(0x4A7E20) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(0029A8B0, 0)

// TextHasControlCodes
static void decomp_0029A8E0(void) {
    Frame frame(0x10);
    int32_t self = arg(0);
    int32_t v22;
    int32_t v4 = u8(self);
    if (i8(self) != 0) {
        for (;;) {
            int32_t v7 = (int8_t)v4;
            if ((v7 & 0x80) == 0 && v7 >= 0x20) {
                ++self;
            } else {
                i32(frame.sp) = i32(0x413A20);
                int32_t v12 = v7 & 0xFF;
                int32_t v15 = u8(frame.sp + 1);
                if (v12 != u8(frame.sp)) {
                    int32_t v17 = u8(frame.sp + 2);
                    if (v12 != v15) {
                        if (v12 != v17 && v12 != u8(frame.sp + 3)) {
                            v22 = 0;
                            return ret(v22);
                        }
                    }
                }
                ++self;
            }
            v4 = u8(self);
            if (i8(self) == 0) break;
        }
    }
    v22 = 1;
    return ret(v22);
}
DECOMP_PORT(0029A8E0, 0)

// CharIsControlCode
static void decomp_0029A980(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v15;
    i32(frame.sp) = i32(0x413A20);
    int32_t v6 = self & 0xFF;
    int32_t v9 = u8(frame.sp + 1);
    if (v6 != u8(frame.sp)) {
        int32_t v11 = u8(frame.sp + 2);
        if (v6 != v9) {
            int32_t v13 = u8(frame.sp + 3);
            if (v6 != v11) {
                v15 = 0;
                if (v6 != v13) return ret(v15);
            }
        }
    }
    v15 = 1;
    return ret(v15);
}
DECOMP_PORT(0029A980, 0)

// QueuedTextClear
static void decomp_0029A9D8(void) {
    queued_text::count() = 0;
    return ret(0x4A0000);
}
DECOMP_PORT(0029A9D8, 0)

// QueuedTextAdd
static void decomp_0029A9E8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v28 = queued_text::count();
    if (v28 >= 0x60) {
        call(f_0029A2B8, 0x29AA54);
        v28 = queued_text::count();
    }
    call(f_003A7C70, 0x29AA7C, queued_text::lines() + v28 * 0x54, self, 0x40);
    i8(queued_text::count() * 0x54 + queued_text::lines() + 0x3F) = 0;
    int32_t v55 = queued_text::lines();
    i32(queued_text::count() * 0x54 + v55 + 0x48) = b;
    int32_t v64 = queued_text::count() * 0x54 + v55;
    f32(v64 + 0x40) = x0;
    f32(v64 + 0x44) = x1;
    Num r67 = 0.6f;
    f32(v64 + 0x4C) = x2;
    if (d != 0) r67 = 0.45f;
    f32(v64 + 0x50) = x2 * r67;
    call(f_0029A118, 0x29AAF0, queued_text::count(), c);
    int32_t v78 = queued_text::count();
    queued_text::count() = v78 + 1;
    return ret(v78 + 1);
}
DECOMP_PORT(0029A9E8, 0)

// TextSetScreen
static void decomp_0029AB38(void) {
    const int32_t self = arg(0);
    i32(0x3D7438) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(0029AB38, 0)

// QueuedTextIsOn
static void decomp_0029AB48(void) {
    return ret(queued_text::lines() != 0);
}
DECOMP_PORT(0029AB48, 0)

// QueuedTextEnd
static void decomp_0029AB58(void) {
    Frame frame(0x30);
    int32_t v8 = call(f_00298B00, 0x29AB78, i32(0x4A7E38));
    int32_t v11 = queued_text::lines();
    i32(0x4A7E38) = 0;
    if (v11 != 0) v8 = call(f_0012DC38, 0x29AB8C, v11);
    queued_text::lines() = 0;
    return ret(v8);
}
DECOMP_PORT(0029AB58, kDiffNoResult)

// QueuedTextBegin
static void decomp_0029ABA8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    queued_text::lines() = call(f_0012E7D0, 0x29ABC8, 0x1F80, 0x4139D8 /* "gText ingame buffer" */);
    int32_t v14 = call(f_00298900, 0x29ABD8, self);
    i32(0x4A7E38) = v14;
    queued_text::count() = 0;
    return ret(v14);
}
DECOMP_PORT(0029ABA8, 0)

// GlyphDrawTurned
static void decomp_0029ABF8(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t v2 = 0x20;
    if (b != 0x20) {
        int32_t v28 = b * 0x10;
        int32_t v32 = i32(0x4A7E30);
        int32_t v33 = self + v28 + 0x30C;
        int32_t v34 = self + v28 + 0x308;
        call(f_00297298, 0x29AC80, frame.sp, v32, x0, x1, x4, Num(f32(v34)), Num(f32(v33)));
        int32_t v45 = self + v28 + 0x310;
        call(f_00297298, 0x29ACA8, frame.sp + 0x20, v32, x2, x1, x4, Num(f32(v45)), Num(f32(v33)));
        int32_t v57 = self + v28 + 0x314;
        call(f_00297298, 0x29ACD0, frame.sp + 0x40, v32, x0, x3, x4, Num(f32(v34)), Num(f32(v57)));
        call(f_00297298, 0x29ACF0, frame.sp + 0x60, v32, x2, x3, x4, Num(f32(v45)), Num(f32(v57)));
        int32_t v83 = i32(0x4139D0);
        u64(frame.sp + 0x80) = u64(0x4139C8);
        i32(frame.sp + 0x88) = v83;
        v2 = call(f_0034DB70, 0x29AD2C, frame.sp, kKeep, frame.sp + 0x80, 6);
    }
    return ret(v2);
}
DECOMP_PORT(0029ABF8, kDiffNoResult)

// TextDraw
static void decomp_0029AD68(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t i = 0;
    f32(frame.sp + 4) = x0;
    f32(frame.sp + 8) = x1;
    i32(frame.sp) = c;
    call(f_00298848, 0x29ADC0, frame.sp);
    int32_t v29 = i8(self);
    if (v29 != 0) {
        call(f_002999C0, 0x29ADEC, self, b, frame.sp + 4, frame.sp + 8, d, Num(1.0f), Num(1.0f));
        int32_t v41 = call(f_00294D40, 0x29ADF4);
        int32_t v44 = i8(b + 0x304);
        Num r46 = f32(v41 + 0x34);
        call(f_00299C60, 0x29AE18, b, i32(frame.sp));
        if (i8(self) != 0) {
            int32_t v59 = u8(self);
            for (;;) {
                int32_t v64 = b + v59 + 0x104;
                int32_t v67 = i8(v64);
                ++i;
                Num r70 = f32(frame.sp + 8);
                Num r74 = f32(frame.sp + 4) + to_float(i8(b + v59 + 4));
                f32(frame.sp + 4) = r74;
                call(f_0029ABF8, 0x29AE90, b, v59, r74, Num(r70 + to_float(v44) * r46), Num(r74 + to_float(v67)), r70, x2);
                int32_t v83 = self + i;
                f32(frame.sp + 4) = f32(frame.sp + 4) + to_float(i8(v64) + i8(b + v59 + 0x204));
                if (i8(v83) == 0) break;
                v59 = u8(v83);
            }
        }
        v29 = call(f_00299D00, 0x29AED0);
    }
    return ret(v29);
}
DECOMP_PORT(0029AD68, 0)

// TextDrawFixedWidth
static void decomp_0029AF08(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t i = 0;
    f32(frame.sp + 4) = x0;
    f32(frame.sp + 8) = x1;
    i32(frame.sp) = c;
    call(f_00298848, 0x29AF74, frame.sp);
    int32_t v37 = i8(self);
    if (v37 != 0) {
        int32_t v39 = call(f_00294D40, 0x29AF88);
        int32_t v42 = i8(b + 0x304);
        Num r44 = f32(v39 + 0x34);
        call(f_002999C0, 0x29AFC4, self, b, frame.sp + 4, frame.sp + 8, d, x2, x4);
        call(f_00299CB8, 0x29AFD4, b, e, i32(frame.sp));
        if (i8(self) != 0) {
            int32_t v69 = u8(self);
            for (;;) {
                int32_t v74 = b + v69 + 0x104;
                int32_t v77 = i8(v74);
                ++i;
                Num r80 = f32(frame.sp + 8);
                Num r87 = f32(frame.sp + 4) + to_float(i8(b + v69 + 4)) * x2 * x4;
                f32(frame.sp + 4) = r87;
                call(f_0029ABF8, 0x29B054, b, v69, r87, Num(r80 + to_float(v42) * x2 * r44), Num(r87 + to_float(v77) * x2), r80, x3);
                int32_t v96 = self + i;
                f32(frame.sp + 4) = f32(frame.sp + 4) + to_float(i8(v74)) * x2 + to_float(i8(b + v69 + 0x204)) * x2 * x4;
                if (i8(v96) == 0) break;
                v69 = u8(v96);
            }
        }
        v37 = call(f_00299D00, 0x29B0AC);
    }
    return ret(v37);
}
DECOMP_PORT(0029AF08, 0)

// TextDrawScaled
static void decomp_0029B0E8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t i = 0;
    f32(frame.sp + 4) = x0;
    f32(frame.sp + 8) = x1;
    i32(frame.sp) = c;
    call(f_00298848, 0x29B150, frame.sp);
    int32_t v35 = i8(self);
    if (v35 != 0) {
        int32_t v37 = call(f_00294D40, 0x29B164);
        int32_t v40 = i8(b + 0x304);
        Num r42 = f32(v37 + 0x34);
        call(f_002999C0, 0x29B1A0, self, b, frame.sp + 4, frame.sp + 8, d, x2, x4);
        call(f_00299C60, 0x29B1AC, b, i32(frame.sp));
        if (i8(self) != 0) {
            int32_t v66 = u8(self);
            for (;;) {
                int32_t v71 = b + v66 + 0x104;
                int32_t v74 = i8(v71);
                ++i;
                Num r77 = f32(frame.sp + 8);
                Num r84 = f32(frame.sp + 4) + to_float(i8(b + v66 + 4)) * x2 * x4;
                f32(frame.sp + 4) = r84;
                call(f_0029ABF8, 0x29B22C, b, v66, r84, Num(r77 + to_float(v40) * x2 * r42), Num(r84 + to_float(v74) * x2), r77, x3);
                int32_t v93 = self + i;
                f32(frame.sp + 4) = f32(frame.sp + 4) + to_float(i8(v71)) * x2 + to_float(i8(b + v66 + 0x204)) * x2 * x4;
                if (i8(v93) == 0) break;
                v66 = u8(v93);
            }
        }
        v35 = call(f_00299D00, 0x29B284);
    }
    return ret(v35);
}
DECOMP_PORT(0029B0E8, 0)

// FontAscent
static void decomp_0029B2C0(void) {
    const int32_t self = arg(0);
    return ret(i8(self + 0x305));
}
DECOMP_PORT(0029B2C0, 0)

// FontHeight
static void decomp_0029B2C8(void) {
    const int32_t self = arg(0);
    return ret(i8(self + 0x304));
}
DECOMP_PORT(0029B2C8, 0)

// TextWidth
static void decomp_0029B2D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v5
    if (b == 0) return ret_f(0.0f);
    Num r6 = 0.0f;
    int32_t i = 0;
    int32_t v8 = i8(b);
    Num r9 = 0.0f;
    int32_t v10 = u8(b);
    if (v8 != 0) {
        int32_t v11 = b;
        for (;;) {
            int32_t v13 = u8(v11);
            ++i;
            v11 = b + i;
            v8 = i8(self + v13 + 0x104);
            r6 += to_float(v8);
            if (i8(v11) == 0) break;
        }
    }
    int32_t j = 0;
    if (v10 != 0) {
        int32_t v20 = b;
        for (;;) {
            int32_t v22 = u8(v20);
            ++j;
            v20 = b + j;
            v8 = i8(self + v22 + 0x204);
            r9 += to_float(i8(self + v22 + 4) + v8);
            if (i8(v20) == 0) break;
        }
    }
    return ret_f(r6 + r9 * x0, v8);
}
DECOMP_PORT(0029B2D0, kDiffFloatRet | kDiffNoResult)

// TextEnd
static void decomp_0029B390(void) {
    Frame frame(0x60);
    int32_t i = 0;
    if (i32(fonts::kept() + 0x168) > 0) {
        for (;;) {
            int32_t v20 = fonts::kept() + i * 0xC;
            call(f_00331E48, 0x29B3E8, 0x4138C0 /* "gText: font %s gone but not forgotten" */, i32(v20 + 4));
            call(f_00354EE0, 0x29B3F4, i32(i32(v20)));
            call(f_00132548, 0x29B3FC, i32(v20));
            int32_t v34 = i32(v20 + 4);
            int32_t v35 = fonts::kept();
            if (v34 != 0) {
                call(f_0012DC38, 0x29B410, v34);
                v35 = fonts::kept();
            }
            ++i;
            if (i >= i32(v35 + 0x168)) break;
        }
    }
    int32_t v43 = call(f_0012DC30, 0x29B430, fonts::kept());
    fonts::kept() = 0;
    return ret(v43);
}
DECOMP_PORT(0029B390, kDiffNoResult)

// TextDrawBlurred
static void decomp_0029B458(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    Num r37;
    Num r5 = x3;
    if (!(0.0f < r5)) {
        r5 = abs(r5);
        call(f_0029B0E8, 0x29B590, self, b, (to_int(r5 * 92.0f) << 0x18) | 0x3F1200 /* "der on %s: bad file size '%d' != '%d'" */, c, x0, x1, x4, x2, Num(1.0f));
    } else {
        int32_t v32 = (int32_t)((uint32_t)e >> 0x18);
        if (d == 0) {
            r37 = 1.0f;
        } else {
            r37 = call_f(f_00297548, 0x29B4C4, 0, kKeep, kKeep, d);
            v32 = (int32_t)((uint32_t)e >> 0x18);
        }
        call(f_0029B0E8, 0x29B538, self, b, (to_int(r37 * r5 * to_float(v32)) << 0x18) | (e & 0xFF) | (e & 0xFFFF00), c, x0, x1, x4, x2, Num(1.0f));
    }
    return tail(frame, f_0029B0E8, self, b, (to_int((1.0f - r5) * 255.0f) << 0x18) | 0x6B2525, c, x0, x1, x4, x2, Num(1.0f));
}
DECOMP_PORT(0029B458, kDiffNoResult)

// TextDrawGlowing
static void decomp_0029B610(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    int32_t v30 = 0;
    i8(frame.sp) = 0;
    i8(frame.sp + 1) = 0;
    i8(frame.sp + 2) = 0;
    i8(frame.sp + 3) = 0;
    Num r50 = to_float(call(f_0029B2C8, 0x29B688, b)) * (x3 * 0.3f);
    Num r51 = r50 * 0.75f;
    call(f_00297B40, 0x29B6CC, c, frame.sp, frame.sp + 1, frame.sp + 2, frame.sp + 3);
    int32_t v57 = u8(frame.sp);
    if (!(x3 == 0.0f)) v30 = to_int(to_float((int32_t)((uint32_t)v57 / (uint32_t)3)) * x3) & 0xFF;
    int32_t v69 = v57 - v30 * 2;
    int32_t v70 = u8(frame.sp + 1);
    int32_t v73 = -1 >= v69 ? 0 : v69;
    int32_t v74 = u8(frame.sp + 3);
    i8(frame.sp) = v73;
    int32_t v80 = u8(frame.sp + 2);
    int32_t v88 = (v30 << 0x18) | v74 | ((u8(frame.sp + 2) * 0x100) | (v70 << 0x10));
    Num r89 = x0 + r51;
    Num r90 = x1 - r51;
    call(f_0029AD68, 0x29B79C, self, b, v88, d, Num(x0 + r50), x1, x2);
    Num r103 = x0 - r51;
    Num r111 = x1 + r51;
    call(f_0029AD68, 0x29B7C4, self, b, v88, d, r89, r90, x2);
    call(f_0029AD68, 0x29B7E4, self, b, v88, d, x0, Num(x1 - r50), x2);
    call(f_0029AD68, 0x29B804, self, b, v88, d, r103, r90, x2);
    call(f_0029AD68, 0x29B824, self, b, v88, d, Num(x0 - r50), x1, x2);
    call(f_0029AD68, 0x29B844, self, b, v88, d, r103, r111, x2);
    call(f_0029AD68, 0x29B864, self, b, v88, d, x0, Num(x1 + r50), x2);
    call(f_0029AD68, 0x29B884, self, b, v88, d, r89, r111, x2);
    return ret(call(f_0029AD68, 0x29B8A4, self, b, ((v73 & 0xFF) << 0x18) | v74 | ((v80 * 0x100) | (v70 << 0x10)), d, x0, x1, x2));
}
DECOMP_PORT(0029B610, 0)

// TextDrawFlying
static void decomp_0029B8E8(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    const Num x7 = arg_f(7);
    f32(frame.sp + 0xC) = x0;
    int32_t v40 = 0;
    Num r43 = f32(frame.sp + 0xE0);
    f32(frame.sp + 0x10) = x1;
    i8(frame.sp + 8) = 0;
    i8(frame.sp + 9) = 0;
    i8(frame.sp + 0xA) = 0;
    i8(frame.sp) = 0;
    i8(frame.sp + 1) = 0;
    i8(frame.sp + 2) = 0;
    i8(frame.sp + 3) = 0;
    i8(frame.sp + 4) = 0;
    i8(frame.sp + 5) = 0;
    i8(frame.sp + 6) = 0;
    i8(frame.sp + 7) = 0;
    Num r53 = x3 * call_f(f_0039BB28, 0x29B9A0, x2);
    Num r58 = x3 * call_f(f_0039BD68, 0x29B9B8, Num(-x2));
    call(f_00297B40, 0x29B9D4, c, frame.sp, frame.sp + 1, frame.sp + 2, frame.sp + 3);
    call(f_00297B40, 0x29B9EC, d, frame.sp + 4, frame.sp + 5, frame.sp + 6, frame.sp + 7);
    Num r75 = 1.0f - x7;
    Num r126 = r43 * (x4 - 1.0f) + 1.0f;
    i8(frame.sp + 8) = to_int(r75 * to_float(u8(frame.sp + 1)) + x7 * to_float(u8(frame.sp + 5))) & 0xFF;
    i8(frame.sp + 9) = to_int(r75 * to_float(u8(frame.sp + 2)) + x7 * to_float(u8(frame.sp + 6))) & 0xFF;
    i8(frame.sp + 0xA) = to_int(r75 * to_float(u8(frame.sp + 3)) + x7 * to_float(u8(frame.sp + 7))) & 0xFF;
    int32_t v132 = to_int(r75 * to_float(u8(frame.sp)) + x7 * to_float(u8(frame.sp + 4))) & 0xFF;
    call(f_002999C0, 0x29BB08, self, b, frame.sp + 0xC, frame.sp + 0x10, e, r126, Num(1.0f));
    Num r150 = to_float(call(f_0029B2C8, 0x29BB10, b)) * r126 * (x6 * 0.3f);
    Num r151 = r150 * 0.75f;
    if (!(x6 == 0.0f)) v40 = to_int(to_float((int32_t)((uint32_t)v132 / (uint32_t)3)) * x6) & 0xFF;
    int32_t v163 = v132 - v40 * 2;
    int32_t v168 = u8(frame.sp + 0xA);
    int32_t v169 = (-1 >= v163 ? 0 : v163) & 0xFF;
    int32_t v174 = (u8(frame.sp + 9) * 0x100) | (u8(frame.sp + 8) << 0x10);
    int32_t v178 = (v40 << 0x18) | v168 | v174;
    call(f_00297B40, 0x29BBD4, (int32_t)0xFF000000u, frame.sp, frame.sp + 8, frame.sp + 9, frame.sp + 0xA);
    int32_t v201 = (to_int(to_float(v169) * x5) << 0x18) | u8(frame.sp + 0xA) | ((u8(frame.sp + 9) * 0x100) | (u8(frame.sp + 8) << 0x10));
    if (0.0f < x5) {
        Num r203 = f32(frame.sp + 0xC);
        if (0.0f < x6) {
            call(f_0029B0E8, 0x29BC5C, self, b, v201, e, Num(r203 + r53 + r150), Num(f32(frame.sp + 0x10) + r58), r126, Num(0.0f), Num(1.0f));
            call(f_0029B0E8, 0x29BC94, self, b, v201, e, Num(f32(frame.sp + 0xC) + r53 + r151), Num(f32(frame.sp + 0x10) + r58 - r151), r126, Num(0.0f), Num(1.0f));
            call(f_0029B0E8, 0x29BCC8, self, b, v201, e, Num(f32(frame.sp + 0xC) + r53), Num(f32(frame.sp + 0x10) + r58 - r150), r126, Num(0.0f), Num(1.0f));
            call(f_0029B0E8, 0x29BD00, self, b, v201, e, Num(f32(frame.sp + 0xC) + r53 - r151), Num(f32(frame.sp + 0x10) + r58 - r151), r126, Num(0.0f), Num(1.0f));
            call(f_0029B0E8, 0x29BD34, self, b, v201, e, Num(f32(frame.sp + 0xC) + r53 - r150), Num(f32(frame.sp + 0x10) + r58), r126, Num(0.0f), Num(1.0f));
            call(f_0029B0E8, 0x29BD6C, self, b, v201, e, Num(f32(frame.sp + 0xC) + r53 - r151), Num(f32(frame.sp + 0x10) + r58 + r151), r126, Num(0.0f), Num(1.0f));
            call(f_0029B0E8, 0x29BDA0, self, b, v201, e, Num(f32(frame.sp + 0xC) + r53), Num(f32(frame.sp + 0x10) + r58 + r150), r126, Num(0.0f), Num(1.0f));
            call(f_0029B0E8, 0x29BDD8, self, b, v201, e, Num(f32(frame.sp + 0xC) + r53 + r151), Num(f32(frame.sp + 0x10) + r58 + r151), r126, Num(0.0f), Num(1.0f));
        }
        call(f_0029B0E8, 0x29BE08, self, b, v201, e, Num(f32(frame.sp + 0xC) + r53), Num(f32(frame.sp + 0x10) + r58), r126, Num(0.0f), Num(1.0f));
    }
    Num r343 = f32(frame.sp + 0xC);
    if (0.0f < x6) {
        call(f_0029B0E8, 0x29BE50, self, b, v178, e, Num(r343 + r150), Num(f32(frame.sp + 0x10)), r126, Num(0.0f), Num(1.0f));
        call(f_0029B0E8, 0x29BE80, self, b, v178, e, Num(f32(frame.sp + 0xC) + r151), Num(f32(frame.sp + 0x10) - r151), r126, Num(0.0f), Num(1.0f));
        call(f_0029B0E8, 0x29BEAC, self, b, v178, e, Num(f32(frame.sp + 0xC)), Num(f32(frame.sp + 0x10) - r150), r126, Num(0.0f), Num(1.0f));
        call(f_0029B0E8, 0x29BEDC, self, b, v178, e, Num(f32(frame.sp + 0xC) - r151), Num(f32(frame.sp + 0x10) - r151), r126, Num(0.0f), Num(1.0f));
        call(f_0029B0E8, 0x29BF08, self, b, v178, e, Num(f32(frame.sp + 0xC) - r150), Num(f32(frame.sp + 0x10)), r126, Num(0.0f), Num(1.0f));
        call(f_0029B0E8, 0x29BF38, self, b, v178, e, Num(f32(frame.sp + 0xC) - r151), Num(f32(frame.sp + 0x10) + r151), r126, Num(0.0f), Num(1.0f));
        call(f_0029B0E8, 0x29BF64, self, b, v178, e, Num(f32(frame.sp + 0xC)), Num(f32(frame.sp + 0x10) + r150), r126, Num(0.0f), Num(1.0f));
        call(f_0029B0E8, 0x29BF94, self, b, v178, e, Num(f32(frame.sp + 0xC) + r151), Num(f32(frame.sp + 0x10) + r151), r126, Num(0.0f), Num(1.0f));
    }
    return ret(call(f_0029B0E8, 0x29BFC0, self, b, (v169 << 0x18) | v168 | v174, e, Num(f32(frame.sp + 0xC)), Num(f32(frame.sp + 0x10)), r126, Num(0.0f), Num(1.0f)));
}
DECOMP_PORT(0029B8E8, 0)

// TextDrawSwinging
static void decomp_0029C010(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    Num r11 = 1.0f - x2;
    Num r27 = x3 * r11 + x4 * x2;
    Num r32 = x5 * r11 + x6 * x2;
    Num r48 = -r27;
    Num r51 = call_f(f_0039BB28, 0x29C0A8, r27);
    Num r58 = call_f(f_0039BD68, 0x29C0BC, r48);
    call(f_0029AD68, 0x29C0E0, self, b, (int32_t)0xFF000000u, d, Num(x0 + r32 * r51), Num(x1 + r32 * r58), Num(0.0f));
    Num r73 = call_f(f_0039BB28, 0x29C0E8, r27);
    Num r79 = call_f(f_0039BD68, 0x29C0F8, r48);
    call(f_0029AD68, 0x29C11C, self, b, 0x32000000, d, Num(x0 + r32 * r73), Num(x1 + r32 * r79), Num(0.0f));
    Num r99 = x5 * (r11 + 0.2f) + x6 * (x2 + 0.2f);
    Num r102 = call_f(f_0039BB28, 0x29C144, r27);
    Num r108 = call_f(f_0039BD68, 0x29C154, r48);
    call(f_0029AD68, 0x29C178, self, b, 0x32000000, d, Num(x0 + r99 * r102), Num(x1 + r99 * r108), Num(0.0f));
    return tail(frame, f_0029AD68, self, b, c, d, x0, x1, Num(0.0f));
}
DECOMP_PORT(0029C010, 0)

// TextDrawSliding
static void decomp_0029C1E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    Num r7 = 1.0f - x2;
    return tail(f_0029AD68, self, b, c, d, Num(x0 * r7 + x3 * x2), Num(x1 * r7 + x4 * x2), Num(0.0f));
}
DECOMP_PORT(0029C1E0, 0)

// TextDrawGrowing
static void decomp_0029C210(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    return tail(f_0029B0E8, self, b, c, d, x0, x1, Num(x2 * (x3 - 1.0f) + 1.0f), Num(0.0f), Num(1.0f));
}
DECOMP_PORT(0029C210, 0)

// FontsStaticInit2
static void decomp_0029C238(void) {
    Frame frame(0x10);
    call(f_00119290, 0x29C24C, 0x4A7E48);
    i32(0x4A7E40) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(0029C238, 0)

// TextDrawColourFade
static void decomp_0029C268(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    Num r25 = 1.0f - x2;
    i8(frame.sp) = 0;
    i8(frame.sp + 1) = 0;
    i8(frame.sp + 2) = 0;
    i8(frame.sp + 3) = 0;
    i8(frame.sp + 4) = 0;
    i8(frame.sp + 5) = 0;
    i8(frame.sp + 6) = 0;
    i8(frame.sp + 7) = 0;
    call(f_00297B40, 0x29C2F0, c, frame.sp, frame.sp + 1, frame.sp + 2, frame.sp + 3);
    call(f_00297B40, 0x29C308, e, frame.sp + 4, frame.sp + 5, frame.sp + 6, frame.sp + 7);
    return ret(call(f_0029AD68, 0x29C418, self, b, (to_int(r25 * to_float(u8(frame.sp)) + x2 * to_float(u8(frame.sp + 4))) << 0x18) | (to_int(r25 * to_float(u8(frame.sp + 3)) + x2 * to_float(u8(frame.sp + 7))) & 0xFF) | (((to_int(r25 * to_float(u8(frame.sp + 2)) + x2 * to_float(u8(frame.sp + 6))) & 0xFF) * 0x100) | ((to_int(r25 * to_float(u8(frame.sp + 1)) + x2 * to_float(u8(frame.sp + 5))) & 0xFF) << 0x10)), d, x0, x1, Num(0.0f)));
}
DECOMP_PORT(0029C268, 0)

// TextDrawWithShadow
static void decomp_0029C448(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    i8(frame.sp) = 0;
    i8(frame.sp + 1) = 0;
    i8(frame.sp + 2) = 0;
    i8(frame.sp + 3) = 0;
    call(f_00297B40, 0x29C4B8, (int32_t)0xFF000000u, frame.sp, frame.sp + 1, frame.sp + 2, frame.sp + 3);
    int32_t v55 = to_int(to_float(u8(frame.sp)) * x3);
    i8(frame.sp) = v55;
    call(f_0029AD68, 0x29C52C, self, b, ((v55 & 0xFF) << 0x18) | u8(frame.sp + 3) | ((u8(frame.sp + 2) * 0x100) | (u8(frame.sp + 1) << 0x10)), d, Num(x0 + 2.0f), Num(x1 - 2.0f), Num(x2 + 1.0f));
    return ret(call(f_0029AD68, 0x29C54C, self, b, c, d, x0, x1, x2));
}
DECOMP_PORT(0029C448, 0)
