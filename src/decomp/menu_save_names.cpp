// Names of saved games, and the warnings a menu shows.
// Files: gensaveend.lyt, *uibig.res/backsplt.img, ps2butns.img, donfont.gtx, arialbi.gtx, splash.lyt, techdemo.lyt, home.lyt, dd_legal.lyt.
// Names it looks up (settings, widgets, parts): Accept, invalid1, invalid2, accept, back, multi, single, Unavailable.
// State: 0x3D8104, 0x4A84B0, 0x4A84B8, 0x4A84A8, 0x4A84C8, 0x3DC978, 0x3DC97C, 0x4A8470, 0x4A8478, 0x4A8468.
// Called by: unlocks, menu_main, records.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/draw_state.h"
#include "layout/page.h"
#include "layout/view.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_0012DC30(void), f_001326F8(void), f_00270C10(void), f_00271420(void), f_00271490(void);
void f_00271500(void), f_00271808(void), f_00271930(void), f_00271D08(void), f_0028D6E8(void), f_002979A8(void), f_00297A88(void);
void f_00297BD0(void), f_00298900(void), f_00298B00(void), f_00299198(void), f_00299548(void), f_0029B0E8(void), f_0029B2D0(void);
void f_002A0B00(void), f_002A0B70(void), f_002A0B88(void), f_002C1580(void), f_002C4D68(void), f_002C4D78(void), f_002C4E28(void);
void f_002C4F10(void), f_002C4FD0(void), f_002C57A8(void), f_002C5C38(void), f_002C5DB8(void), f_0032EBD0(void), f_00331E48(void);
void f_00335198(void), f_00335278(void), f_003353E8(void), f_003356D0(void), f_00335988(void), f_00337718(void), f_0033C4E8(void);
void f_0033C4F8(void), f_0033EC78(void), f_00349078(void), f_00349288(void), f_003492A8(void), f_0034A0C8(void), f_0034D5C0(void);
void f_0034D7D0(void), f_0034D8A0(void), f_0034D988(void), f_0034DFE0(void), f_0034E120(void), f_0034E198(void), f_0034E530(void);
void f_0034E8D0(void), f_0034F670(void), f_0034F710(void), f_0034F760(void), f_0034FC78(void), f_0039BD68(void), f_003A5FD0(void);
void f_003A738C(void), f_003A778C(void), f_003A78A0(void);
}

using namespace decomp_lang;

// SaveDialogEndFinish
static void decomp_002C49F0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v39;
    int32_t v48;
    i32(self + 0x1C) = 0;
    if (i32(self + 0x20) == 0) {
        int32_t v44 = i32(self + 8);
        if (v44 == 0) {
            v48 = i32(self + 0xC);
        } else {
            call(f_00349288, 0x2C4B14, v44);
            v48 = i32(self + 0xC);
        }
        i32(self + 8) = 0;
        if (v48 != 0) call(f_00349288, 0x2C4B28, v48);
        i32(self + 0xC) = 0;
        call(f_00298B00, 0x2C4B34, i32(self + 0x10));
        v39 = call(f_00298B00, 0x2C4B3C, i32(self + 0x14));
        i32(self + 0x14) = 0;
        i32(self + 0x10) = 0;
    } else {
        i32(frame.sp + 4) = 8;
        i32(frame.sp + 8) = 0x2C4D70;
        i32(frame.sp + 0xC) = 0;
        i32(frame.sp + 0x10) = 0;
        i32(frame.sp + 0x18) = 8;
        i32(frame.sp + 0x14) = 0x419F08;
        i32(frame.sp + 0x24) = 0;
        i32(frame.sp + 0x20) = 2;
        i32(frame.sp + 0x1C) = 0x29FB78;
        i32(frame.sp) = 0x419F08;
        uint64_t v22 = u64(0x4A8470);
        int32_t v23 = i32(0x4A8478);
        u64(frame.sp + 0x28) = u64(0x4A8468);
        u64(frame.sp + 0x30) = v22;
        i32(frame.sp + 0x38) = v23;
        i32(self + 0x2C) = 0;
        call(f_003A5FD0, 0x2C4A9C, frame.sp + 0x60, 0, 0x14);
        i32(frame.sp + 0x60) = 0x41A020 /* "gensaveend.lyt" */;
        i32(frame.sp + 0x68) = 0x2C4D98;
        i32(frame.sp + 0x64) = frame.sp;
        u64(frame.sp + 0x40) = u64(frame.sp + 0x60);
        u64(frame.sp + 0x48) = u64(frame.sp + 0x68);
        i32(frame.sp + 0x50) = i32(frame.sp + 0x70);
        v39 = call(f_00270C10, 0x2C4AF4, frame.sp + 0x40, -999, -999, 3);
    }
    return ret(v39);
}
DECOMP_PORT(002C49F0, 0)

// SaveDialogEndDestroy
static void decomp_002C4B58(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v9 = 0;
    i32(self + 0x1C) = 1;
    if (call(f_002C1580, 0x2C4B80) != 0) v9 = call(f_001326F8, 0x2C4B94, 0x41A020 /* "gensaveend.lyt" */) != 0 ? 1 : v9;
    i32(self + 0x20) = v9;
    if (v9 == 0) {
        int32_t v21 = call(f_00349078, 0x2C4BB0, 0x419F10 /* "*uibig.res/backsplt.img" */);
        i32(self + 8) = v21;
        if (v21 == 0) call(f_00331E48, 0x2C4BC4, 0x419F28 /* "MemCardDialogMgr couldn't get background image backgnd1.img" */);
        int32_t v32 = call(f_00349078, 0x2C4BD4, 0x419F68 /* "ps2butns.img" */);
        i32(self + 0xC) = v32;
        if (v32 == 0) call(f_00331E48, 0x2C4BEC, 0x419F88 /* "MemCardDialogMgr couldn't get button image %s" */, 0x419F68 /* "ps2butns.img" */);
        i32(self + 0x14) = call(f_00298900, 0x2C4BF8, 0x419FB8 /* "donfont.gtx" */);
        i32(self + 0x10) = call(f_00298900, 0x2C4C08, 0x419FC8 /* "arialbi.gtx" */);
        i32(self + 0x18) = 0;
    }
    i32(self + 0x24) = 1;
    return ret(1);
}
DECOMP_PORT(002C4B58, 0)

// SaveDialogAnswer
static void decomp_002C4C30(void) {
    Frame frame(0x40);
    int32_t v12;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v53;
    int32_t v56;
    int32_t v57;
    int32_t v59;
    if (i32(i32(0x3D8104) + 0x24) == 0) {
        call(f_002C4D78, 0x2C4C70);
        v12 = i32(0x3D8104);
    } else {
        call(f_002C4D68, 0x2C4C60);
        v12 = i32(0x3D8104);
    }
    i32(v12 + 0x24) = 0;
    v17 = i32(i32(v12 + 0x28) + 0x10);
    v18 = 0;
    if (v17 > 0) {
        v19 = v17 & 3;
        if (v17 > 0) {
            if (v19 == 0) goto L2C4CD8;
            if (v19 >= 2) {
                if (v19 >= 3) {
                    v18 = 1;
                    call(f_00271420, 0x2C4CB0, 0xB);
                }
                call(f_00271420, 0x2C4CB8, v18 + 0xB);
                ++v18;
            }
        }
        call(f_00271420, 0x2C4CC4, v18 + 0xB);
        ++v18;
        if (v18 >= v17) {
            v53 = v17;
            goto L2C4D0C;
        }
L2C4CD8:
        for (;;) {
            call(f_00271420, 0x2C4CE0, v18 + 0xB);
            call(f_00271420, 0x2C4CE8, v18 + 0xC);
            call(f_00271420, 0x2C4CF0, v18 + 0xD);
            call(f_00271420, 0x2C4CF8, v18 + 0xE);
            v18 += 4;
            if (v18 >= v17) break;
        }
    }
    v53 = v17;
L2C4D0C:
    v56 = i32(0x3D8104);
    if (v53 < 4) {
        v57 = v53 + 1;
        for (;;) {
            v59 = v57;
            call(f_00271500, 0x2C4D2C, v57);
            call(f_00271420, 0x2C4D34, v57);
            v57 = v59 + 1;
            if (v59 >= 4) {
                v56 = i32(0x3D8104);
                break;
            }
        }
    }
    return tail(frame, f_00271808, i32(i32(v56 + 0x28) + 0xC));
}
DECOMP_PORT(002C4C30, 0)

// SaveDialogHide1
static void decomp_002C4D68(void) {
    return tail(f_002A0B70);
}
DECOMP_PORT(002C4D68, kDiffNoResult)

// SaveDialogHide2
static void decomp_002C4D70(void) {
    return tail(f_002A0B88);
}
DECOMP_PORT(002C4D70, 0)

// SaveDialogHideBoth
static void decomp_002C4D78(void) {
    Frame frame(0x10);
    call(f_002A0B88, 0x2C4D88);
    return tail(frame, f_002A0B70);
}
DECOMP_PORT(002C4D78, 0)

// SaveDialogWaitTwo
static void decomp_002C4D98(void) {
    Frame frame(0x10);
    int32_t v11;
    call(f_002A0B00, 0x2C4DA8);
    int32_t v7 = i32(0x3D8104);
    int32_t v8 = i32(v7 + 0x2C);
    if (v8 < 2) {
        v11 = 0;
        i32(v7 + 0x2C) = v8 + 1;
    } else {
        v11 = 1;
    }
    return ret(v11);
}
DECOMP_PORT(002C4D98, 0)

// SaveDialogPoll
static void decomp_002C4DE0(void) {
    Frame frame(0x10);
    int32_t v6 = i32(i32(i32(0x3D8104) + 0x28) + 8);
    int32_t v7 = 0;
    if (v6 != 0) v7 = call_at(v6, 0x2C4E08, kKeep, v7) == 1;
    return ret(v7);
}
DECOMP_PORT(002C4DE0, 0)

// MenuSaveNamesChoiceDestroy
static void decomp_002C4E20(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002C4E20, 0)

// SaveDialogPlace
static void decomp_002C4E28(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v2 = draw_state::screen_width();
    int32_t v5 = draw_state::screen_height();
    Num r18 = to_float(v2 + 1);
    Num r21 = to_float(v5 + 1);
    int32_t v28 = i32(self + 4);
    if (v28 != 0) return tail(frame, f_0034A0C8, v28, 0, Num(to_float(v2) * -0.5f - 1.0f), Num(to_float(v5) * 0.5f + 1.0f), Num(0.0f), r18, r21);
    call(f_0034E120, 0x2C4EDC);
    call(f_0034E198, 0x2C4EFC, 0, 0, to_int(r18), to_int(r21), (int32_t)0xFF000000u);
    return tail(frame, f_0034F670);
}
DECOMP_PORT(002C4E28, kDiffNoResult)

// SaveDialogBar
static void decomp_002C4F10(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    i8(frame.sp) = u8(0x419F08);
    int32_t i = 0;
    if (to_int(x0 * 30.0f) > 0) {
        int32_t v20 = frame.sp;
        for (;;) {
            call(f_003A738C, 0x2C4F68, v20, 0x41A008);
            ++i;
            v20 = frame.sp;
            if (i >= to_int(x0 * 30.0f)) break;
        }
    }
    return ret(call(f_00299198, 0x2C4FB0, frame.sp, i32(self + 0x10), Num(-270.0f), Num(-138.0f)));
}
DECOMP_PORT(002C4F10, kDiffNoResult)

// SaveDialogText
static void decomp_002C4FD0(void) {
    Frame frame(0x4C0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t length;
    if (call(f_003A78A0, 0x2C5028, b) != 0) {
        call(f_0029B0E8, 0x2C5070, b, i32(self + 0xC), (int32_t)0xFF000000u, 0xC, Num(f32(self + 0x14) + 2.0f), Num(143.0f), Num(1.0f), Num(0.0f), Num(1.0f));
        call(f_0029B0E8, 0x2C509C, b, i32(self + 0xC), -1, 0xC, Num(f32(self + 0x14)), Num(145.0f), Num(1.0f), Num(0.0f), Num(1.0f));
    }
    call(f_003A778C, 0x2C50A8, frame.sp, c);
    Num r66 = 105.0f;
    int32_t v67 = frame.sp;
    for (;;) {
        length = call(f_003A78A0, 0x2C5230, v67);
        if (length == 0) return ret(length);
        i8(frame.sp + 0x200) = u8(0x41A000);
        int32_t v96 = 0;
        call(f_003A5FD0, 0x2C50E4, frame.sp + 0x201, 0, 0x1FF);
        int32_t i = 0;
        int32_t v102 = frame.sp + 0x200;
        int32_t v103 = v67;
        for (;;) {
            if ((uint32_t)i >= (uint32_t)call(f_003A78A0, 0x2C5130, v67) || !(call_f(f_0029B2D0, 0x2C514C, i32(self + 0xC), frame.sp + 0x200, Num(1.0f)) < 480.0f)) {
                int32_t v120 = 0;
                int32_t v126 = i - 1;
                if (i == call(f_003A78A0, 0x2C5168, v67)) {
                    v96 = v67 + v126;
                } else if (v96 != 0) {
                    i8(v96) = 0;
                } else {
                    v96 = v67 + i;
                    v120 = i8(v96);
                    i8(v96) = 0;
                }
                call(f_0029B0E8, 0x2C51D8, v67, i32(self + 0xC), (int32_t)0xFF000000u, 0xC, Num(f32(self + 0x14) + 2.0f), Num(r66 - 2.0f), Num(0.9f), Num(0.0f), Num(1.0f));
                call(f_0029B0E8, 0x2C5204, v67, i32(self + 0xC), -1, 0xC, Num(f32(self + 0x14)), r66, Num(0.9f), Num(0.0f), Num(1.0f));
                if (v120 != 0) {
                    i8(v96) = v120;
                    v67 = v96;
                } else {
                    v67 = v96 + 1;
                }
                r66 -= 20.0f;
                break;
            }
            int32_t v118 = i8(v103);
            ++i;
            if (v118 != 0x20) {
                if (v118 == 0x5E) i8(v103) = 0x20;
            } else {
                v96 = v103;
            }
            int32_t v119 = u8(v103);
            i8(v102 + 1) = 0;
            ++v103;
            i8(v102) = v119;
            ++v102;
        }
    }
}
DECOMP_PORT(002C4FD0, kDiffNoResult)

// SaveDialogDrawProgress
static void decomp_002C5278(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0034D5C0, 0x2C5294);
    call(f_0034D8A0, 0x2C52B0, 0, 0, view::screen_width(), view::screen_height());
    call(f_0034D988, 0x2C52B8, 2);
    call(f_0034F760, 0x2C52C0);
    call(f_00297A88, 0x2C52C8, frame.sp);
    call(f_0034D7D0, 0x2C52D0, frame.sp);
    call(f_0034E530, 0x2C52F4, Num(1.0f), Num(1000.0f), Num(1.4398968f));
    call(f_0034DFE0, 0x2C52FC, 8);
    call(f_0034DFE0, 0x2C5304, 4);
    call(f_002C4E28, 0x2C530C, self);
    call(f_002C4FD0, 0x2C531C, self, i32(b), i32(b + 4));
    Num r64 = f32(b + 8);
    if (!(abs(r64) <= 1.1920929e-07f)) call(f_002C4F10, 0x2C5350, self, r64);
    call(f_002C57A8, 0x2C5358);
    call(f_0034E8D0, 0x2C5360, 1);
    call(f_0034FC78, 0x2C5368);
    return ret(call(f_0033EC78, 0x2C5370));
}
DECOMP_PORT(002C5278, 0)

// SaveDialogDrawAsk
static void decomp_002C5388(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v264;
    int32_t v25;
    int32_t i;
    Num r36;
    int32_t v91;
    Num r102;
    int32_t v108;
    int32_t v134;
    int32_t v151;
    Num r161;
    int32_t v232;
    int32_t v241;
    int32_t v248;
    int32_t v251;
    v25 = i32(b + 0xC);
    for (;;) {
        i = 0;
        call(f_0034D5C0, 0x2C5400);
        r36 = -70.0f;
        call(f_0034D8A0, 0x2C5424, 0, 0, view::screen_width(), view::screen_height());
        call(f_0034D988, 0x2C542C, 2);
        call(f_0034F760, 0x2C5434);
        call(f_00297A88, 0x2C543C, frame.sp);
        call(f_0034D7D0, 0x2C5444, frame.sp);
        call(f_0034E530, 0x2C5468, Num(1.0f), Num(1000.0f), Num(1.4398968f));
        call(f_0034DFE0, 0x2C5470, 8);
        call(f_0034DFE0, 0x2C5478, 4);
        call(f_002C4E28, 0x2C5480, self);
        call(f_002C4FD0, 0x2C5490, self, i32(b), i32(b + 4));
        if (i32(b + 0x10) <= 0) {
            v151 = i32(self + 8);
        } else {
            for (;;) {
                v91 = call(f_00337718, 0x2C54A8);
                r102 = call_f(f_0039BD68, 0x2C54C8, Num(to_float(v91) * 0.003f));
                v108 = b + i * 8 + 0x14;
                call(f_0029B0E8, 0x2C5528, i32(v108), i32(self + 0xC), (int32_t)0xFF000000u, 0xC, Num(f32(self + 0x14) + 2.0f), Num(r36 - 2.0f), Num(1.0f), Num(0.0f), Num(1.0f));
                if (v25 != i) {
                    v134 = (int32_t)0xC8646464u;
                } else {
                    v134 = (to_int((r102 * 0.25f + 0.75f) * 255.0f) << 0x18) | 0xFFD03F;
                }
                ++i;
                call(f_0029B0E8, 0x2C557C, i32(v108), i32(self + 0xC), v134, 0xC, Num(f32(self + 0x14)), r36, Num(1.0f), Num(0.0f), Num(1.0f));
                r36 -= 20.0f;
                if (i >= i32(b + 0x10)) {
                    v151 = i32(self + 8);
                    break;
                }
            }
        }
        if (v151 == 0) {
            call(f_00299548, 0x2C565C, i32(self + 0x10), -1, 0xC, 0x419FE8 /* "%s - Accept" */, 0x419FF8, Num(155.0f), Num(-140.0f), Num(0.0f), Num(0.5f), Num(1.0f));
        } else {
            r161 = call_f(f_0029B2D0, 0x2C55BC, i32(self + 0x10), 0x419FD8 /* "Accept" */, Num(1.0f));
            call(f_003492A8, 0x2C55E8, i32(self + 8), 0, Num(r161 * 0.5f + 155.0f + 4.0f), Num(-137.0f), Num(0.0f));
            call(f_00299548, 0x2C5618, i32(self + 0x10), -1, 9, 0x419FE0, 0x419FD8 /* "Accept" */, Num(155.0f), Num(-140.0f), Num(0.0f), Num(0.5f), Num(1.0f));
        }
        call(f_002C57A8, 0x2C5664);
        call(f_0034E8D0, 0x2C566C, 1);
        call(f_0034FC78, 0x2C5674);
        call(f_0033EC78, 0x2C567C);
        call(f_00335198, 0x2C5684);
        if (call(f_0033C4E8, 0x2C568C) == 0) {
            v241 = i32(b + 8);
        } else {
            v232 = call(f_0033C4F8, 0x2C569C);
            if (v232 == 0x126) {
                if (v25 > 0) {
                    --v25;
                    call(f_00271930, 0x2C56E8, 0);
                    v241 = i32(b + 8);
                    goto L2C572C;
                }
            } else {
                if (v232 < 0x127) {
                    if (v232 != 0xD) {
                        v241 = i32(b + 8);
                        goto L2C572C;
                    }
                    call(f_00271930, 0x2C5718, 2);
                    v248 = i32(b + v25 * 8 + 0x18);
                    return ret(v248);
                }
                if (v232 != 0x128) {
                    v241 = i32(b + 8);
                    goto L2C572C;
                }
                v251 = v25 + 1;
                if (v251 < i32(b + 0x10)) {
                    v25 = v251;
                    call(f_00271930, 0x2C5708, 0);
                    v241 = i32(b + 8);
                    goto L2C572C;
                }
            }
            v241 = i32(b + 8);
        }
L2C572C:
        if (v241 != 0) {
            i32(frame.sp + 0x30) = -1;
            v264 = call_at(v241, 0x2C5740, frame.sp + 0x30);
            v248 = i32(frame.sp + 0x30);
            if (v264 == 1) return ret(v248);
        }
        call(f_00335988, 0x2C5754, 5);
        call(f_0032EBD0, 0x2C575C);
        continue;
        return ret(v248);
    }
}
DECOMP_PORT(002C5388, 0)

// SaveDialogDrawEnd
static void decomp_002C57A8(void) {
    return tail(f_0034F710);
}
DECOMP_PORT(002C57A8, kDiffNoResult)

// SaveDialogFree
static void decomp_002C57B0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v6 = i32(self + 4);
    if (v6 == 0) {
        v10 = i32(self + 8);
    } else {
        call(f_00349288, 0x2C57D4, v6);
        v10 = i32(self + 8);
    }
    i32(self + 4) = 0;
    if (v10 != 0) call(f_00349288, 0x2C57E8, v10);
    i32(self + 8) = 0;
    call(f_00298B00, 0x2C57F4, i32(self + 0xC));
    int32_t v19 = call(f_00298B00, 0x2C57FC, i32(self + 0x10));
    i32(self + 0x10) = 0;
    i32(self + 0xC) = 0;
    return ret(v19);
}
DECOMP_PORT(002C57B0, 0)

// SaveDialogDestroy
static void decomp_002C5818(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v9 = call(f_00349078, 0x2C5838, 0x419F10 /* "*uibig.res/backsplt.img" */);
    i32(self + 4) = v9;
    if (v9 == 0) call(f_00331E48, 0x2C584C, 0x419F28 /* "MemCardDialogMgr couldn't get background image backgnd1.img" */);
    int32_t v20 = call(f_00349078, 0x2C585C, 0x419F68 /* "ps2butns.img" */);
    i32(self + 8) = v20;
    if (v20 == 0) call(f_00331E48, 0x2C5874, 0x419F88 /* "MemCardDialogMgr couldn't get button image %s" */, 0x419F68 /* "ps2butns.img" */);
    i32(self + 0x10) = call(f_00298900, 0x2C5880, 0x419FB8 /* "donfont.gtx" */);
    int32_t v36 = call(f_00298900, 0x2C5890, 0x419FC8 /* "arialbi.gtx" */);
    i32(self + 0xC) = v36;
    i32(self + 0x14) = 0;
    return ret(v36);
}
DECOMP_PORT(002C5818, 0)

// PageInit19
static void decomp_002C58B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002C58B0, 0)

// SaveDialogButton
static void decomp_002C58D8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v28;
    Num r30;
    int32_t v10 = i32(self);
    int32_t v11 = i32(self + 4);
    f32(frame.sp) = 0.0f;
    f32(frame.sp + 4) = 0.0f;
    call(f_002979A8, 0x2C590C, frame.sp, frame.sp + 4, v10, v11);
    Num r20 = f32(frame.sp);
    Num r21 = f32(frame.sp + 4);
    call(f_00297BD0, 0x2C5944, (int32_t)0xFFAA6633u, r20, r21, Num(r20 + to_float(i32(self + 8)) * f32(self + 0x18)), Num(r21 - to_float(i32(self + 0xC))), Num(0.0f));
    v28 = result();
    r30 = result_f();
    return ret_f(r30, v28);
}
DECOMP_PORT(002C58D8, kDiffFloatRet)

// MenuSaveNamesUnusedZero1
static void decomp_002C5958(void) {
    return ret(0);
}
DECOMP_PORT(002C5958, 0)

// MenuSaveNamesUnusedZero2
static void decomp_002C5960(void) {
    return ret(0);
}
DECOMP_PORT(002C5960, 0)

// MenuSaveNamesUnusedZero3
static void decomp_002C5968(void) {
    return ret(0);
}
DECOMP_PORT(002C5968, 0)

// MenuSaveNamesUnusedNothing1
static void decomp_002C5970(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C5970, 0)

// MenuSaveNamesUnusedNothing2
static void decomp_002C5978(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C5978, 0)

// MenuSaveNamesUnusedNothing3
static void decomp_002C5980(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C5980, 0)

// MenuSaveNamesUnusedNothing4
static void decomp_002C5988(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C5988, 0)

// MenuSaveNamesUnusedNothing5
static void decomp_002C5990(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C5990, 0)

// MenuSaveNamesUnusedNothing6
static void decomp_002C5998(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C5998, 0)

// MenuSaveNamesUnusedNothing7
static void decomp_002C59A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C59A0, 0)

// MenuSaveNamesUnusedNothing8
static void decomp_002C59A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C59A8, 0)

// MenuSaveNamesUnusedNothing9
static void decomp_002C59B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C59B0, 0)

// MenuSaveNamesUnusedNothing10
static void decomp_002C59B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C59B8, 0)

// MenuSaveNamesUnusedNothing11
static void decomp_002C59C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C59C0, 0)

// MenuSaveNamesUnusedNothing12
static void decomp_002C59C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C59C8, 0)

// MenuSaveNamesUnusedNothing13
static void decomp_002C59D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C59D0, 0)

// MenuSaveNamesUnusedRedraw1
static void decomp_002C59D8(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002C59D8, 0)

// MenuSaveNamesUnusedNothing14
static void decomp_002C59E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C59E0, 0)

// MenuSaveNamesUnusedNothing15
static void decomp_002C59E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C59E8, 0)

// MenuSaveNamesUnusedNothing16
static void decomp_002C59F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C59F0, 0)

// MenuSaveNamesStaticInit
static void decomp_002C59F8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2C5A0C, 0x4A84A0);
    i32(0x4A8488) = 0;
    i32(0x4A848C) = 0x7B;
    i32(0x4A8498) = 0;
    i32(0x4A8490) = 0;
    i32(0x4A8494) = 0;
    return ret(0x4A8488);
}
DECOMP_PORT(002C59F8, 0)

// NameMenuWirelessWarning
static void decomp_002C5A38(void) {
    Frame frame(0xF0);
    int32_t v52;
    int32_t v4 = 0;
    int32_t v6 = call(f_00335278, 0x2C5A50);
    if (v6 != -1) {
        int32_t v54 = call(f_003353E8, 0x2C5B00, frame.sp, v6);
        v52 = i32(frame.sp + 0xB0);
        if (v54 != 0) v4 = v52 & 1;
    } else {
        int32_t v14 = call(f_003353E8, 0x2C5A6C, frame.sp, 0);
        int32_t v18 = i32(frame.sp + 0xB0);
        if (v14 != 0) v4 = (v18 & 1) != 0;
        int32_t v24 = call(f_003353E8, 0x2C5A90, frame.sp, 1);
        int32_t v28 = i32(frame.sp + 0xB0);
        if (v24 != 0) v4 = (v28 & 1) != 0 ? 1 : v4;
        int32_t v32 = call(f_003353E8, 0x2C5AAC, frame.sp, 2);
        int32_t v36 = i32(frame.sp + 0xB0);
        if (v32 != 0) v4 = (v36 & 1) != 0 ? 1 : v4;
        int32_t v40 = call(f_003353E8, 0x2C5AC8, frame.sp, 3);
        int32_t v44 = i32(frame.sp + 0xB0);
        if (v40 != 0) v4 = (v44 & 1) != 0 ? 1 : v4;
        int32_t v48 = call(f_003353E8, 0x2C5AE4, frame.sp, 4);
        v52 = i32(frame.sp + 0xB0);
        if (v48 != 0) {
            v52 &= 1;
            v4 = v52 != 0 ? 1 : v4;
        }
    }
    if (v4 != 0) v52 = call(f_00271D08, 0x2C5B24, 0x41A380 /* "Wireless Warning" */, 0x41A398 /* "Any information you enter might be picked up by another wire" */);
    return ret(v52);
}
DECOMP_PORT(002C5A38, kDiffNoResult)

// SplashMenuLoop
static void decomp_002C5B38(void) {
    Frame frame(0x90);
    int32_t v3 = call(f_00337718, 0x2C5B48);
    i32(frame.sp + 0x10) = 0xD;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 0xC) = -2;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x24) = 0x113;
    i32(frame.sp + 0x18) = 6;
    i32(frame.sp + 0x14) = 0x41A3E8;
    i32(frame.sp + 0x20) = -2;
    i32(frame.sp) = 0x41A3E8;
    i32(frame.sp + 0x1C) = 0;
    i32(0x4A84C8) = v3;
    uint64_t v19 = u64(0x4A84B0);
    int32_t v20 = i32(0x4A84B8);
    u64(frame.sp + 0x28) = u64(0x4A84A8);
    u64(frame.sp + 0x30) = v19;
    i32(frame.sp + 0x38) = v20;
    call(f_003A5FD0, 0x2C5BD4, frame.sp + 0x60, 0, 0x14);
    i32(frame.sp + 0x60) = 0x41A3F0 /* "splash.lyt" */;
    i32(frame.sp + 0x68) = 0x2C5FE8;
    i32(frame.sp + 0x64) = frame.sp;
    u64(frame.sp + 0x40) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x48) = u64(frame.sp + 0x68);
    i32(frame.sp + 0x50) = i32(frame.sp + 0x70);
    return ret(call(f_00270C10, 0x2C5C2C, frame.sp + 0x40, -999, -999, 1));
}
DECOMP_PORT(002C5B38, kDiffNoResult)

// TechDemoMenuLoop
static void decomp_002C5C38(void) {
    Frame frame(0xF0);
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 0x10) = 0xD;
    i32(frame.sp + 0xC) = -2;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x18) = 6;
    i32(frame.sp + 0x24) = 0x1B;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x20) = -1;
    i32(frame.sp + 0x30) = 0x2C6038;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x44) = 0x2C6038;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x40) = 0;
    i32(frame.sp + 0x48) = 0;
    i32(frame.sp + 0x14) = 0x41A3E8;
    i32(frame.sp + 0x5C) = -2;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x54) = 0;
    i32(frame.sp + 0x58) = 0;
    i32(frame.sp + 0x28) = 0x41A450 /* "invalid1" */;
    i32(frame.sp + 0x3C) = 0x41A460 /* "invalid2" */;
    i32(frame.sp + 0x50) = 0x41A470 /* "accept" */;
    i32(frame.sp + 0x64) = 0x41A478 /* "back" */;
    i32(frame.sp + 0x70) = -1;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp) = 0x41A3E8;
    i32(frame.sp + 0x68) = 0;
    i32(frame.sp + 0x6C) = 0;
    uint64_t v31 = u64(0x4A84B0);
    int32_t v32 = i32(0x4A84B8);
    u64(frame.sp + 0x78) = u64(0x4A84A8);
    u64(frame.sp + 0x80) = v31;
    i32(frame.sp + 0x88) = v32;
    call(f_003A5FD0, 0x2C5D54, frame.sp + 0xB0, 0, 0x14);
    i32(frame.sp + 0xB4) = frame.sp;
    i32(frame.sp + 0xB0) = 0x41A480 /* "techdemo.lyt" */;
    u64(frame.sp + 0x90) = u64(frame.sp + 0xB0);
    u64(frame.sp + 0x98) = u64(frame.sp + 0xB8);
    i32(frame.sp + 0xA0) = i32(frame.sp + 0xC0);
    return ret(call(f_00270C10, 0x2C5DA0, frame.sp + 0x90, -999, -999, 1) == -2);
}
DECOMP_PORT(002C5C38, 0)

// HomeMenuLoop
static void decomp_002C5DB8(void) {
    Frame frame(0xE0);
    int32_t v44;
    i32(frame.sp + 0xC) = -2;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 0x10) = 0xD;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp) = 0x41A3E8;
    i32(frame.sp + 0x3C) = 0x41A498 /* "multi" */;
    i32(frame.sp + 0x14) = 0x41A470 /* "accept" */;
    i32(frame.sp + 0x28) = 0x41A490 /* "single" */;
    i32(frame.sp + 0x44) = 0x2C5F50;
    i32(frame.sp + 0x48) = 1;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x40) = 0;
    uint64_t v28 = u64(0x4A84B0);
    int32_t v29 = i32(0x4A84B8);
    u64(frame.sp + 0x50) = u64(0x4A84A8);
    u64(frame.sp + 0x58) = v28;
    i32(frame.sp + 0x60) = v29;
    call(f_003A5FD0, 0x2C5EA0, frame.sp + 0x90, 0, 0x14);
    i32(frame.sp + 0x94) = frame.sp;
    i32(frame.sp + 0x90) = 0x41A4A0 /* "home.lyt" */;
    u64(frame.sp + 0x70) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x78) = u64(frame.sp + 0x98);
    i32(frame.sp + 0x80) = i32(frame.sp + 0xA0);
    int32_t v40 = frame.sp + 0x70;
    for (;;) {
        v44 = call(f_00270C10, 0x2C5EF0, v40, -999, -999, 1);
        v40 = frame.sp + 0x70;
        if (v44 != 2) return ret(v44);
    }
}
DECOMP_PORT(002C5DB8, 0)

// MenuSaveNamesStaticInit2
static void decomp_002C5F10(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2C5F24, 0x4A84C0);
    i32(0x4A84A8) = 0;
    i32(0x4A84AC) = 0x7B;
    i32(0x4A84B8) = 0;
    i32(0x4A84B0) = 0;
    i32(0x4A84B4) = 0;
    return ret(0x4A84A8);
}
DECOMP_PORT(002C5F10, 0)

// HomeMenuNeedsPads
static void decomp_002C5F50(void) {
    Frame frame(0x20);
    int32_t v41;
    int32_t v8 = call(f_003356D0, 0x2C5F64, 0) != 0;
    int32_t v15 = call(f_003356D0, 0x2C5F70, 1) != 0 ? v8 + 1 : v8;
    int32_t v21 = call(f_003356D0, 0x2C5F80, 2) != 0 ? v15 + 1 : v15;
    int32_t v27 = call(f_003356D0, 0x2C5F90, 3) != 0 ? v21 + 1 : v21;
    if ((call(f_003356D0, 0x2C5FA0, 4) != 0 ? v27 + 1 : v27) >= 2) {
        v41 = 1;
    } else {
        call(f_00271D08, 0x2C5FC4, 0x41A410 /* "Unavailable" */, 0x41A4B0 /* "Please plug in more controllers for Multi-Player" */);
        v41 = 0;
    }
    return ret(v41);
}
DECOMP_PORT(002C5F50, 0)

// HomeMenuBlink
static void decomp_002C5FE8(void) {
    Frame frame(0x10);
    if (modulo(call(f_00337718, 0x2C5FF8), 0x5DC) < 0x1F5) {
        call(f_00271420, 0x2C6028, 1);
    } else {
        call(f_00271490, 0x2C6018, 1);
    }
    return ret(0);
}
DECOMP_PORT(002C5FE8, 0)

// HomeMenuNotInDemo
static void decomp_002C6038(void) {
    Frame frame(0x10);
    call(f_00271D08, 0x2C6054, 0x41A410 /* "Unavailable" */, 0x41A420 /* "This option is not available in this demo." */);
    return ret(0);
}
DECOMP_PORT(002C6038, 0)

// LegalScreenLoop
static void decomp_002C6068(void) {
    Frame frame(0x70);
    i32(0x4A84C8) = call(f_00337718, 0x2C6078);
    uint64_t v12 = u64(0x4A84B0);
    int32_t v13 = i32(0x4A84B8);
    u64(frame.sp) = u64(0x4A84A8);
    u64(frame.sp + 8) = v12;
    i32(frame.sp + 0x10) = v13;
    call(f_003A5FD0, 0x2C60C0, frame.sp + 0x40, 0, 0x14);
    i32(frame.sp + 0x40) = 0x41A400 /* "dd_legal.lyt" */;
    i32(frame.sp + 0x48) = 0x2C6160;
    i32(frame.sp + 0x44) = frame.sp;
    u64(frame.sp + 0x20) = u64(frame.sp + 0x40);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x48);
    i32(frame.sp + 0x30) = i32(frame.sp + 0x50);
    return ret(call(f_00270C10, 0x2C6118, frame.sp + 0x20, -999, -999, 1));
}
DECOMP_PORT(002C6068, kDiffNoResult)

// HomeMenuRun
static void decomp_002C6128(void) {
    Frame frame(0x10);
    int32_t v3;
    for (;;) {
        v3 = call(f_002C5DB8, 0x2C6138);
        if (v3 != 0) break;
        v3 = 0;
        if (call(f_002C5C38, 0x2C6148) != 0) break;
    }
    return ret(v3);
}
DECOMP_PORT(002C6128, 0)

// LegalScreenIsOver
static void decomp_002C6160(void) {
    Frame frame(0x10);
    int32_t v3;
    Num r5;
    call(f_00337718, 0x2C6170);
    v3 = result();
    r5 = result_f();
    return ret_f(r5, v3 - i32(0x4A84C8) >= 0xFA1);
}
DECOMP_PORT(002C6160, kDiffFloatRet)
