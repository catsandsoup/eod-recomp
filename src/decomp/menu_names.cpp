// Typing a name.
// Files: arialbi.gtx, namebox.img, *overlays.res/overlay.gtx.
// Names it looks up (settings, widgets, parts): Backspace, Accept.
// State: 0x419678, 0x4194E0, 0x4A838C, 0x4A8388, 0x4A8394, 0x4A8390, 0x4A83A0, 0x4A8398, 0x4A839C, 0x3D7C1C.
// Called by: records.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/career_pages.h"
#include "layout/page.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_0012DC30(void), f_00271808(void), f_0028D6E8(void), f_002979A8(void), f_00298900(void);
void f_00298B00(void), f_0029B0E8(void), f_0029B2D0(void), f_002BFC68(void), f_002C08A8(void), f_002C09B8(void), f_00331DF0(void);
void f_00331E48(void), f_00349078(void), f_00349288(void), f_0034A0C8(void), f_0034DFE0(void), f_0034F710(void), f_0034F760(void);
void f_003A7068(void), f_003A738C(void), f_003A78A0(void);
}

using namespace decomp_lang;

// NameChooserOpen
static void decomp_002BFBB8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = name_chooser::mode(self);
    if (v6 != 0 && v6 != 1) {
        call(f_00331DF0, 0x2BFBE8, 0x419508 /* "NameChooser: unknown value for mode: %s" */, v6);
    } else {
        name_chooser::font(self) = call(f_00298900, 0x2BFBFC, 0x4194F8 /* "arialbi.gtx" */);
    }
    name_chooser::frame(self) = call(f_00349078, 0x2BFC0C, 0x419530 /* "namebox.img" */);
    int32_t v25 = call(f_00298900, 0x2BFC1C, 0x419540 /* "*overlays.res/overlay.gtx" */);
    name_chooser::other_font(self) = v25;
    if (name_chooser::frame(self) != 0) return ret(v25);
    return tail(frame, f_00331E48, 0x419560 /* "mname: Error getting selector box" */);
}
DECOMP_PORT(002BFBB8, 0)

// NameChooserDestroy
static void decomp_002BFC50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x419680;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002BFC50, 0)

// NameChooserRedrawJump
static void decomp_002BFC68(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002BFC68, kDiffNoResult)

// NameChooserWatchedChanged
static void decomp_002BFC70(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002BFC68, 0x2BFC84, self);
    return tail(frame, f_0028D6E8, self);
}
DECOMP_PORT(002BFC70, 0)

// NameChooserDraw
static void decomp_002BFC98(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    int32_t k;
    int32_t v263;
    Num r265;
    int32_t v267;
    int32_t v269;
    Num r280;
    Num r281;
    Num r28;
    int32_t v29;
    int32_t v30;
    int32_t v34;
    Num r37;
    int32_t i;
    int32_t j;
    int32_t v60;
    int32_t v61;
    int32_t v62;
    Num r321;
    Num r78;
    Num r79;
    Num r335;
    int32_t v96;
    int32_t v146;
    int32_t v149;
    int32_t v155;
    Num r171;
    r28 = 36.0f;
    v29 = page::left(self);
    v30 = page::top(self);
    f32(frame.sp + 0x24) = 0.0f;
    f32(frame.sp + 0x20) = 0.0f;
    call(f_002979A8, 0x2BFD18, frame.sp + 0x20, frame.sp + 0x24, v29, v30);
    v34 = name_chooser::mode(self);
    if (v34 == 0) r28 = 50.0f;
    r37 = 30.0f;
    if (v34 == 0) r37 = 45.0f;
    i = 0;
    call(f_0034F760, 0x2BFD4C);
    i32(frame.sp + 0x28) = (int32_t)0xFFFF0000u;
    call(f_0034DFE0, 0x2BFD64, 8);
    j = 0;
    i32(frame.sp + 0x28) = i32(frame.sp + 0x28) | 0xD03F;
    call(f_0034DFE0, 0x2BFD7C, 4);
    for (;;) {
        v60 = quotient(i, 9);
        v61 = modulo(i, 9);
        v62 = 0;
        if (v61 == name_chooser::column(self)) v62 = v60 == name_chooser::row(self);
        r78 = f32(frame.sp + 0x20) + r28 * to_float(v61);
        r79 = f32(frame.sp + 0x24) - r37 * to_float(v60);
        if (j >= 0x1A) {
            if (j >= 0x24) {
                v96 = j - 0x24;
                if ((uint32_t)v96 >= (uint32_t)6) {
                    call(f_00331DF0, 0x2BFEF4, 0x4195C8 /* "namechooser: Is Chris mental? There aren't that many special" */, 0x420000 /* "Allocated:" */);
                } else if (v96 == 1) {
                    call(f_003A7068, 0x2BFE80, frame.sp, 0x4195A0);
                } else if (v96 == 2) {
                    call(f_003A7068, 0x2BFE98, frame.sp, 0x4195A8);
                } else if (v96 == 3) {
                    call(f_003A7068, 0x2BFEB0, frame.sp, 0x4195B0);
                } else if (v96 == 4) {
                    call(f_003A7068, 0x2BFEC8, frame.sp, 0x4195B8);
                } else if (v96 == 5) {
                    call(f_003A7068, 0x2BFEE0, frame.sp, 0x4195C0 /* "(Space)" */);
                } else {
                    call(f_003A7068, 0x2BFE68, frame.sp, 0x419598);
                }
            } else {
                call(f_003A7068, 0x2BFE28, frame.sp, 0x419590, j - 0x1A);
            }
        } else {
            call(f_003A7068, 0x2BFE04, frame.sp, 0x419588, j + i8(self + 0x24));
        }
        if (v62 != 0) {
            v146 = name_chooser::frame(self);
            if (v146 != 0) {
                v149 = j + i8(self + 0x24);
                if (v149 != 0x77 && v149 != 0x57 && v149 != 0x6D) {
                    v155 = j - 0x24;
                    if (v149 != 0x4D) {
                        if (v155 != 5) {
                            call(f_0034A0C8, 0x2C0024, v146, 0, Num(r78 - 12.0f), Num(r79 + 3.0f), Num(0.0f), Num(43.0f), Num(38.0f));
                            goto L2C0024;
                        }
                        r171 = call_f(f_0029B2D0, 0x2BFFB0, name_chooser::font(self), 0x4195C0 /* "(Space)" */, Num(1.0f));
                        call(f_0034A0C8, 0x2BFFE8, name_chooser::frame(self), 0, Num(r78 - 11.0f), Num(r79 + 3.0f), Num(0.0f), Num(r171 * 1.25f + 22.0f), Num(38.0f));
                        goto L2C0024;
                    }
                }
                call(f_0034A0C8, 0x2BFF6C, name_chooser::frame(self), 0, Num(r78 - 12.0f), Num(r79 + 3.0f), Num(0.0f), Num(48.0f), Num(38.0f));
            }
        }
L2C0024:
        ++j;
        call(f_0029B0E8, 0x2C0074, frame.sp, name_chooser::font(self), v62 == 0 ? (int32_t)0xFF000000u : (int32_t)0xFF000000u, 9, Num(r78 + 2.0f), Num(r79 - 2.0f), Num(1.25f), Num(0.0f), Num(1.0f));
        ++i;
        call(f_0029B0E8, 0x2C00A4, frame.sp, name_chooser::font(self), v62 == 0 ? -1 : (int32_t)i32(frame.sp + 0x28), 9, r78, r79, Num(1.25f), Num(0.0f), Num(1.0f));
        if (j >= 0x2A) {
            name_chooser::last_column(self) = v61;
            k = 0;
            v263 = name_chooser::mode(self);
            for (;;) {
                r265 = 3.25f;
                v267 = name_chooser::column(self);
                if (v263 == 0) r265 = 3.5f;
                v269 = 0;
                if (k == v267) v269 = v60 + 1 == name_chooser::row(self);
                r280 = f32(frame.sp + 0x24) - r37 * to_float(v60 + 1);
                r281 = f32(frame.sp + 0x20) + r28 * r265 * to_float(k);
                if (k == 1) {
                    call(f_003A7068, 0x2C0190, frame.sp + 0x10, 0x419620 /* "Backspace" */);
                } else {
                    if (k >= 2) {
                        if (k == 2) {
                            call(f_003A7068, 0x2C01A8, frame.sp + 0x10, 0x419630 /* "Accept" */);
                            goto L2C01B8;
                        }
                    } else if (k == 0) {
                        call(f_003A7068, 0x2C0178, frame.sp + 0x10, 0x419610 /* "Caps Lock" */);
                        goto L2C01B8;
                    }
                    call(f_00331DF0, 0x2C01B8, 0x419638 /* "namechooser: not that many buttons!: %d" */, k);
                }
L2C01B8:
                if (v269 == 0) {
                    r335 = r281 + 2.0f;
                } else {
                    if (name_chooser::frame(self) != 0) {
                        r321 = call_f(f_0029B2D0, 0x2C01F4, name_chooser::font(self), frame.sp + 0x10, Num(1.0f));
                        call(f_0034A0C8, 0x2C0220, name_chooser::frame(self), 0, Num(r281 - 11.0f), Num(r280 + 3.0f), Num(0.0f), Num(r321 + 22.0f), Num(47.0f));
                    }
                    r335 = r281 + 2.0f;
                }
                ++k;
                call(f_0029B0E8, 0x2C0254, frame.sp + 0x10, name_chooser::font(self), v269 == 0 ? (int32_t)0xFF000000u : (int32_t)0xFF000000u, 9, r335, Num(r280 - 2.0f), Num(1.0f), Num(0.0f), Num(1.0f));
                call(f_0029B0E8, 0x2C0280, frame.sp + 0x10, name_chooser::font(self), v269 == 0 ? -1 : (int32_t)i32(frame.sp + 0x28), 9, r281, r280, Num(1.0f), Num(0.0f), Num(1.0f));
                if (k >= 3) {
                    name_chooser::last_row(self) = v60 + 1;
                    return ret(call(f_0034F710, 0x2C0294));
                }
                v263 = name_chooser::mode(self);
            }
        }
    }
}
DECOMP_PORT(002BFC98, 0)

// NameChooserPressKey
static void decomp_002C02F0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    Num r65;
    int32_t v134;
    int32_t v141;
    int32_t v14;
    Num r79;
    int32_t v17;
    int32_t v21;
    int32_t v157;
    int32_t v158;
    int32_t v40;
    int32_t length;
    Num r110;
    Num r124;
    v14 = name_chooser::row(self) * 9 + name_chooser::column(self);
    if (v14 >= 0x1A) {
        v17 = v14 + 0x16;
        if (v14 >= 0x24) {
            if (v14 == 0x24) {
                v21 = 0x2E;
                goto L2C0408;
            }
            if (v14 == 0x25) {
                v21 = 0x3A;
                goto L2C0408;
            }
            if (v14 == 0x26) {
                v21 = 0x21;
                goto L2C0408;
            }
            if (v14 == 0x27) {
                v21 = 0x3F;
                goto L2C0408;
            }
            if (v14 == 0x28) {
                v21 = 0x2D;
                goto L2C0408;
            }
            if (v14 == 0x29) {
                v21 = 0x20;
                goto L2C0408;
            }
            if (v14 != 0x2D) {
                v141 = 0x2F;
                if (v14 != 0x2E) {
                    if (v14 != v141) return ret(v141);
                    v141 = 1;
                    name_chooser::is_untouched(self) = 0;
                    name_chooser::is_done(self) = 1;
                    return ret(v141);
                }
                v157 = self;
                v158 = i32(page::kind(self) + 0x60);
            } else {
                v157 = self;
                v158 = i32(page::kind(self) + 0x64);
            }
            v141 = call_at(v158, 0x2C03E8, v157);
            name_chooser::is_untouched(self) = 0;
            return ret(v141);
        }
    } else {
        v17 = name_chooser::first_letter(self) + v14;
    }
    v21 = (int8_t)v17;
L2C0408:
    if (name_chooser::is_untouched(self) != 0) {
        i8(name_chooser::text(self)) = u8(0x4194E0);
        name_chooser::is_untouched(self) = 0;
    }
    v40 = name_chooser::text(self);
    length = call(f_003A78A0, 0x2C0430, v40);
    if (i8(length + v40 - 1) == 0x5F) i8(call(f_003A78A0, 0x2C044C, v40) + v40 - 1) = 0;
    if ((uint32_t)call(f_003A78A0, 0x2C045C, name_chooser::text(self)) < (uint32_t)0x11) {
        r65 = call_f(f_0029B2D0, 0x2C0480, name_chooser::font(self), name_chooser::text(self), Num(1.0f));
        if (r65 < call_f(f_0029B2D0, 0x2C0494, name_chooser::font(self), name_chooser::widest(self), Num(1.0f))) {
            r79 = call_f(f_0029B2D0, 0x2C04B0, name_chooser::other_font(self), name_chooser::text(self), Num(1.0f));
            if (r79 < call_f(f_0029B2D0, 0x2C04C4, name_chooser::other_font(self), name_chooser::widest(self), Num(1.0f))) {
                call(f_003A7068, 0x2C04E4, frame.sp, 0x419588, v21);
                call(f_003A738C, 0x2C04F0, name_chooser::text(self), frame.sp);
                if ((uint32_t)call(f_003A78A0, 0x2C04F8, name_chooser::text(self)) < (uint32_t)0x11) {
                    r110 = call_f(f_0029B2D0, 0x2C0510, name_chooser::font(self), name_chooser::text(self), Num(1.0f));
                    if (r110 < call_f(f_0029B2D0, 0x2C0524, name_chooser::font(self), name_chooser::widest(self), Num(1.0f))) {
                        r124 = call_f(f_0029B2D0, 0x2C0540, name_chooser::other_font(self), name_chooser::text(self), Num(1.0f));
                        if (r124 < call_f(f_0029B2D0, 0x2C0554, name_chooser::other_font(self), name_chooser::widest(self), Num(1.0f))) {
                            v134 = name_chooser::text(self);
                            i16(frame.sp) = u16(0x419678);
                            call(f_003A738C, 0x2C0578, v134, frame.sp);
                        }
                    }
                }
            }
        }
    }
    v141 = call(f_002C08A8, 0x2C0580, self);
    if (v141 == 1) {
        v141 = 0x41;
        if (i8(self + 0x24) == 0x41) v141 = call_at(i32(page::kind(self) + 0x64), 0x2C05AC, self);
    }
    return ret(v141);
}
DECOMP_PORT(002C02F0, 0)

// NameChooserKeyDown
static void decomp_002C05D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3;
    int32_t v67;
    int32_t v68;
    int32_t v75;
    int32_t v76;
    int32_t v77;
    int32_t v15;
    int32_t v80;
    int32_t v17;
    int32_t v82;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v86;
    int32_t v25;
    int32_t v43;
    int32_t v44;
    int32_t v47;
    int32_t v48;
    int32_t v50;
    int32_t v52;
    int32_t v60;
    int32_t v63;
    v3 = b & 0xFFFF;
    if (v3 == 0x126) {
        v75 = name_chooser::row(self);
        v76 = v75 - 1;
        if (v75 <= 0) {
            v77 = name_chooser::last_row(self);
            if (v75 == 0) {
                name_chooser::row(self) = v77;
                v75 = v77;
            }
        } else {
            v77 = name_chooser::last_row(self);
            v75 = v76;
            name_chooser::row(self) = v76;
        }
        if (v75 != v77 - 1) {
            if (v75 == v77) {
                v86 = name_chooser::column(self);
                name_chooser::column(self) = quotient(v86, 3);
                if (quotient(v86, 3) >= 4) name_chooser::column(self) = 3;
            }
        } else {
            v80 = name_chooser::last_column(self);
            v82 = name_chooser::column(self) * 3;
            name_chooser::column(self) = v82;
            if (v80 < v82) name_chooser::column(self) = v80;
        }
    } else {
        if (v3 >= 0x127) {
            if (v3 == 0x127) {
                v63 = name_chooser::column(self);
                if (v63 >= 8) {
                    name_chooser::column(self) = 0;
                } else {
                    name_chooser::column(self) = v63 + 1;
                }
                v67 = name_chooser::last_row(self);
                v68 = name_chooser::row(self);
                if (v68 == v67 - 1 && name_chooser::last_column(self) < name_chooser::column(self)) {
                    name_chooser::column(self) = 0;
                    goto L2C0834;
                }
                if (v68 != v67 || name_chooser::column(self) < 3) goto L2C0834;
                name_chooser::column(self) = 0;
                goto L2C0834;
            }
            v15 = 0;
            if (v3 != 0x128) return ret(v15);
            v43 = name_chooser::last_row(self);
            v44 = name_chooser::row(self);
            if (v44 >= v43) {
                v48 = v43 - 1;
                if (v44 != v43) goto L2C06E8;
                name_chooser::row(self) = 0;
                v44 = 0;
            } else {
                v47 = v44 + 1;
                v44 = v47;
                name_chooser::row(self) = v47;
            }
            v48 = v43 - 1;
L2C06E8:
            if (v44 == v48) {
                v50 = name_chooser::last_column(self);
                if (v50 < name_chooser::column(self)) {
                    name_chooser::column(self) = v50;
                    goto L2C0834;
                }
            }
            if (v44 != v43) {
                if (v44 != 0) goto L2C0834;
                v60 = name_chooser::column(self) * 3;
                name_chooser::column(self) = v60;
                if (v60 < 9) goto L2C0834;
                name_chooser::column(self) = 8;
                goto L2C0834;
            }
            v52 = name_chooser::column(self);
            name_chooser::column(self) = quotient(v52, 3);
            if (quotient(v52, 3) < 3) goto L2C0834;
        } else {
            if (v3 == 0xD) {
                call_at(i32(page::kind(self) + 0x5C), 0x2C0834, self, v3);
                goto L2C0834;
            }
            v15 = 0;
            if (v3 != 0x125) return ret(v15);
            v17 = name_chooser::column(self);
            v19 = v17 - 1;
            if (v17 <= 0) v19 = 8;
            name_chooser::column(self) = v19;
            v20 = name_chooser::last_row(self);
            v21 = name_chooser::row(self);
            if (v21 == v20 - 1) {
                v25 = name_chooser::last_column(self);
                if (v25 < name_chooser::column(self)) {
                    name_chooser::column(self) = v25;
                    goto L2C0834;
                }
            }
            if (v21 != v20 || name_chooser::column(self) < 3) goto L2C0834;
        }
        name_chooser::column(self) = 2;
    }
L2C0834:
    call(f_002BFC68, 0x2C083C, self);
    v15 = 1;
    return ret(v15);
}
DECOMP_PORT(002C05D0, 0)

// MenuNamesStaticInit
static void decomp_002C0850(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2C0864, 0x4A83A8);
    i32(0x4A838C) = 0x7F000000;
    i32(0x4A8388) = (int32_t)0xFFFF0000u;
    i32(0x4A8394) = 0x7B;
    i32(0x4A8390) = 0;
    i32(0x4A83A0) = 0;
    i32(0x4A8398) = 0;
    i32(0x4A839C) = 0;
    return ret((int32_t)0xFFFF0000u);
}
DECOMP_PORT(002C0850, 0)

// NameChooserLength
static void decomp_002C08A8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t length = call(f_003A78A0, 0x2C08C0, name_chooser::text(self));
    int32_t v10 = length;
    if (v10 > 0) v10 = i8(v10 + name_chooser::text(self) - 1) != 0x5F ? length : v10 - 1;
    return ret(v10);
}
DECOMP_PORT(002C08A8, 0)

// NameChooserIsDone
static void decomp_002C08F8(void) {
    const int32_t self = arg(0);
    return ret(name_chooser::is_done(self));
}
DECOMP_PORT(002C08F8, 0)

// NameChooserSwapCase
static void decomp_002C0900(void) {
    const int32_t self = arg(0);
    if (i8(self + 0x24) != 0x41) {
        i8(self + 0x24) = 0x41;
        return ret(0x61);
    }
    i8(self + 0x24) = 0x61;
    return ret(0x61);
}
DECOMP_PORT(002C0900, 0)

// NameChooserFinish
static void decomp_002C0920(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v7 = name_chooser::text(self);
    int32_t length = call(f_003A78A0, 0x2C0940, v7);
    if (i8(length + v7 - 1) == 0x5F) i8(call(f_003A78A0, 0x2C095C, v7) + v7 - 1) = 0;
    if (call(f_003A78A0, 0x2C096C, name_chooser::text(self)) != 0) {
        int32_t length2 = call(f_003A78A0, 0x2C097C, name_chooser::text(self));
        i8(length2 + name_chooser::text(self) - 1) = 0;
    }
    int32_t v32 = name_chooser::text(self);
    i16(frame.sp) = u16(0x419678);
    return ret(call(f_003A738C, 0x2C09A0, v32, frame.sp));
}
DECOMP_PORT(002C0920, 0)

// NameRemoveCaret
static void decomp_002C09B8(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    int32_t v10 = call(f_003A78A0, 0x2C09D0, b) + b;
    if (i8(v10 - 1) == 0x5F) {
        v10 = call(f_003A78A0, 0x2C09EC, b) + b;
        i8(v10 - 1) = 0;
    }
    return ret(v10);
}
DECOMP_PORT(002C09B8, kDiffNoResult)

// NameChooserClose
static void decomp_002C0A08(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002C09B8, 0x2C0A20, kKeep, name_chooser::text(self));
    call(f_00298B00, 0x2C0A28, name_chooser::other_font(self));
    name_chooser::other_font(self) = 0;
    call(f_00349288, 0x2C0A34, name_chooser::frame(self));
    name_chooser::frame(self) = 0;
    int32_t v19 = call(f_00298B00, 0x2C0A40, name_chooser::font(self));
    name_chooser::font(self) = 0;
    return ret(v19);
}
DECOMP_PORT(002C0A08, 0)

// NameChooserInit
static void decomp_002C0A58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    name_chooser::mode(self) = b;
    page::kind(self) = 0x419680;
    name_chooser::text(self) = c;
    page::holder(self) = 0;
    if (d != 0) {
        name_chooser::widest(self) = d;
    } else {
        name_chooser::widest(self) = 0x4194E8 /* "D Earnhardt " */;
    }
    i8(self + 0x24) = 0x41;
    name_chooser::row(self) = 5;
    name_chooser::column(self) = 2;
    name_chooser::last_row(self) = -1;
    name_chooser::is_untouched(self) = 1;
    name_chooser::last_column(self) = -1;
    name_chooser::is_done(self) = 0;
    return ret(self);
}
DECOMP_PORT(002C0A58, 0)

// NameChooserNotDone
static void decomp_002C0AC8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    name_chooser::is_done(self) = 0;
    return;
}
DECOMP_PORT(002C0AC8, 0)

// MenuNamesUnusedZero1
static void decomp_002C0AD0(void) {
    return ret(0);
}
DECOMP_PORT(002C0AD0, 0)

// MenuNamesUnusedZero2
static void decomp_002C0AD8(void) {
    return ret(0);
}
DECOMP_PORT(002C0AD8, 0)

// MenuNamesUnusedNothing1
static void decomp_002C0AE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0AE0, 0)

// MenuNamesUnusedNothing2
static void decomp_002C0AE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0AE8, 0)

// MenuNamesUnusedNothing3
static void decomp_002C0AF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0AF0, 0)

// MenuNamesUnusedNothing4
static void decomp_002C0AF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0AF8, 0)

// MenuNamesUnusedNothing5
static void decomp_002C0B00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B00, 0)

// MenuNamesUnusedNothing6
static void decomp_002C0B08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B08, 0)

// MenuNamesUnusedNothing7
static void decomp_002C0B10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B10, 0)

// MenuNamesUnusedNothing8
static void decomp_002C0B18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B18, 0)

// MenuNamesUnusedNothing9
static void decomp_002C0B20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B20, 0)

// MenuNamesUnusedNothing10
static void decomp_002C0B28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B28, 0)

// MenuNamesUnusedNothing11
static void decomp_002C0B30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B30, 0)

// MenuNamesUnusedNothing12
static void decomp_002C0B38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B38, 0)

// MenuNamesUnusedNothing13
static void decomp_002C0B40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B40, 0)

// PageDestroy14
static void decomp_002C0B48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002C0B48, 0)

// MenuNamesUnusedZero3
static void decomp_002C0B70(void) {
    return ret(0);
}
DECOMP_PORT(002C0B70, 0)

// MenuNamesUnusedNothing14
static void decomp_002C0B78(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B78, 0)

// MenuNamesUnusedRedraw1
static void decomp_002C0B80(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002C0B80, 0)

// MenuNamesUnusedNothing15
static void decomp_002C0B88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B88, 0)

// MenuNamesUnusedNothing16
static void decomp_002C0B90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C0B90, 0)

// ArcadeRestoreMovieIndex
static void decomp_002C0B98(void) {
    return tail(f_00271808, i32(0x3D7C1C));
}
DECOMP_PORT(002C0B98, 0)

// ArcadeRestoreRaceIndex
static void decomp_002C0BA8(void) {
    return tail(f_00271808, i32(0x3D7C20));
}
DECOMP_PORT(002C0BA8, 0)
