// The page of what was unlocked.
// Files: *uibig.res/l-hint%d.img, donfont.gtx, chcklock.img, unlock.lyt, feats.lyt, race.res, gensaveprogress.lyt, gensave2.lyt.
// Names it looks up (settings, widgets, parts): Completed, unlockable_list, downarrow, #rating, status, desc, challenge, name, number, car, track,
// Track, Midsize, Muscle, Special, Compact, #title, #desc, #progress, #option1, #option2, #option3, #option4.
// State: 0x3D80D0, 0x3D80E8, 0x3D80EC, 0x3D80F0, 0x3D80F4, 0x3D80F8, 0x3D80FC, 0x4A8400, 0x3D80E0, 0x3D80E4.
// Called by: loading_screen, menu_extras, career_run, menu_movies, menu_main.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/page.h"
#include "layout/view.h"

extern "C" {
void f_00109AD0(void), f_00109BA8(void), f_00109C80(void), f_001111E8(void), f_00119290(void), f_0011F4A8(void), f_00125298(void);
void f_00125388(void), f_00125558(void), f_00125590(void), f_0012CAE8(void), f_0012CAF8(void), f_0012D028(void), f_0012DC30(void);
void f_0012F470(void), f_00131380(void), f_00164050(void), f_00164218(void), f_00164318(void), f_00205218(void), f_00205250(void);
void f_002052A8(void), f_002052E8(void), f_00205328(void), f_00205368(void), f_00270C10(void), f_00271420(void), f_00271490(void);
void f_0028D6E8(void), f_002979A8(void), f_00297A88(void), f_00298900(void), f_00298B00(void), f_00299548(void), f_0029B0E8(void);
void f_0029B2C8(void), f_0029E6E0(void), f_0029FB78(void), f_002A0B00(void), f_002A0B70(void), f_002C28F0(void), f_002C2E38(void);
void f_002C2F30(void), f_002C3C00(void), f_002C41F0(void), f_002C4258(void), f_002C4E20(void), f_002C4E28(void), f_002C4F10(void);
void f_002C4FD0(void), f_002C5388(void), f_002C57A8(void), f_00331E48(void), f_00337718(void), f_0033A400(void), f_0033EC78(void);
void f_00349078(void), f_00349288(void), f_003492A8(void), f_0034A098(void), f_0034D5C0(void), f_0034D7D0(void), f_0034D8A0(void);
void f_0034D988(void), f_0034DFE0(void), f_0034E530(void), f_0034E8D0(void), f_0034F760(void), f_0034FB58(void), f_0034FC78(void);
void f_003A3BC8(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void), f_003A778C(void), f_003A78A0(void);
}

using namespace decomp_lang;

// LoadingTrackTexts
static void decomp_002C2738(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v19 = call(f_00109C80, 0x2C2774, d);
    call(f_003A7068, 0x2C2784, self, 0x419B58 /* "Going to %s" */, v19);
    int32_t v29 = call(f_00109BA8, 0x2C278C, d);
    call(f_003A778C, 0x2C2798, b, v29);
    int32_t v38 = call(f_00109AD0, 0x2C27A0, d);
    return tail(frame, f_003A778C, c, v38);
}
DECOMP_PORT(002C2738, kDiffNoResult)

// LoadingScreenBegin
static void decomp_002C27C8(void) {
    f32(0x4A8400) = -1.0f;
    return tail(f_0011F4A8);
}
DECOMP_PORT(002C27C8, kDiffNoResult)

// LoadingHintForEve
static void decomp_002C27E0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = 0;
    int32_t v14 = 0;
    for (;;) {
        if (v14 >= call(f_00125590, 0x2C2858) || v9 != 0) return tail(frame, f_002C28F0, self);
        int32_t v22 = call(f_00125558, 0x2C2820, v14);
        if (call(f_003A72D8, 0x2C2830, v22 + 8, b) != 0) {
            ++v14;
        } else {
            v9 = 1;
            call(f_00125298, 0x2C2844, Num(f32(v22 + 0x78)));
            ++v14;
        }
    }
}
DECOMP_PORT(002C27E0, kDiffNoResult)

// LoadingHintForRace
static void decomp_002C2898(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = call(f_00125388, 0x2C28B0, b);
    call(f_00125558, 0x2C28B8, i32(v8 + 4));
    return tail(frame, f_002C28F0, self);
}
DECOMP_PORT(002C2898, kDiffNoResult)

// LoadingHintPick
static void decomp_002C28F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v12 = call(f_0012F470, 0x2C291C, 6, 1, 8);
    return tail(frame, f_003A7068, self, 0x419B88 /* "*uibig.res/l-hint%d.img" */, v12);
}
DECOMP_PORT(002C28F0, kDiffNoResult)

// UnlocksStaticInit
static void decomp_002C2940(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2C2954, 0x4A83F8);
    i32(0x4A83E4) = 0x7B;
    i32(0x4A83D8) = 0x7F000000;
    i32(0x4A83E0) = 0;
    i32(0x4A83F0) = 0;
    i32(0x4A83E8) = 0;
    i32(0x4A83EC) = 0;
    return ret(0x4A83E0);
}
DECOMP_PORT(002C2940, 0)

// LoadingStepIn
static void decomp_002C2990(void) {
    Frame frame(0x30);
    call(f_00271490, 0x2C29A8, 1);
    f32(frame.sp) = -1.0f;
    f32(frame.sp + 4) = -1.0f;
    call(f_0029FB78, 0x2C29C8, 0, frame.sp, Num(0.0f));
    Num r19 = call_f(f_0029E6E0, 0x2C29D0);
    f32(0x4A8400) = r19 + f32(frame.sp) + 0.1f;
    call(f_002A0B70, 0x2C29F0);
    return ret(call(f_00271420, 0x2C29F8, 0x1F));
}
DECOMP_PORT(002C2990, 0)

// LoadingStepInOrOut
static void decomp_002C2A08(void) {
    Frame frame(0x30);
    if (i32(0x4A8404) == 0) {
        call(f_00271490, 0x2C2A38, 1);
    } else {
        call(f_00271420, 0x2C2A28, 1);
    }
    f32(frame.sp) = -1.0f;
    f32(frame.sp + 4) = -1.0f;
    call(f_0029FB78, 0x2C2A5C, 0, frame.sp, Num(0.0f));
    Num r25 = call_f(f_0029E6E0, 0x2C2A64);
    f32(0x4A8400) = r25 + f32(frame.sp) + 0.1f;
    call(f_002A0B70, 0x2C2A84);
    return ret(call(f_00271420, 0x2C2A8C, 0x1F));
}
DECOMP_PORT(002C2A08, 0)

// LoadingStepKiosk
static void decomp_002C2AA0(void) {
    Frame frame(0x30);
    f32(frame.sp) = -1.0f;
    f32(frame.sp + 4) = -1.0f;
    call(f_0029FB78, 0x2C2AD0, 0, frame.sp, Num(0.0f));
    Num r15 = call_f(f_0029E6E0, 0x2C2AD8);
    f32(0x4A8400) = r15 + f32(frame.sp) + 0.1f;
    call(f_002A0B70, 0x2C2AF8);
    return ret(call(f_00271420, 0x2C2B00, 0x1F));
}
DECOMP_PORT(002C2AA0, 0)

// LoadingIsStillMoving
static void decomp_002C2B10(void) {
    Frame frame(0x10);
    Num r5 = call_f(f_0029E6E0, 0x2C2B20);
    Num r7 = r5;
    Num r8 = f32(0x4A8400);
    int32_t v10 = 1;
    if (!(r8 < r7)) {
        r5 = r8 - 1000.0f;
        if (!(r7 < r5)) v10 = 0;
    }
    return ret_f(r5, v10);
}
DECOMP_PORT(002C2B10, kDiffFloatRet)

// UnlockCaptionDraw
static void decomp_002C2B68(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    // reads register 2 on entry: v57
    int32_t v9 = i32(self + 0x24);
    if (v9 == 0) return;
    call(f_0029B0E8, 0x2C2BDC, i32(self + 0x18), v9, (int32_t)0xFF000000u, 9, Num(f32(self + 0x28) + 2.0f), Num(f32(self + 0x2C) - 2.0f), Num(f32(self + 0x20) * 0.75f), Num(0.0f), Num(1.0f));
    return tail(frame, f_0029B0E8, i32(self + 0x18), i32(self + 0x24), -1, 9, Num(f32(self + 0x28)), Num(f32(self + 0x2C)), Num(f32(self + 0x20) * 0.75f), Num(0.0f), Num(1.0f));
}
DECOMP_PORT(002C2B68, 0)

// UnlockCaptionOpen
static void decomp_002C2C40(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10 = call(f_002979A8, 0x2C2C64, self + 0x28, self + 0x2C, page::left(self), page::top(self));
    Num r19 = f32(self + 0x28) + (f32(self + 0x1C) + 5.0f);
    f32(self + 0x28) = r19;
    return ret_f(r19, v10);
}
DECOMP_PORT(002C2C40, kDiffFloatRet)

// UnlockCaptionDestroy
static void decomp_002C2C90(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x419BA0;
    int32_t v9 = i32(self + 0x24);
    if (v9 != 0) call(f_00298B00, 0x2C2CC4, v9);
    i32(self + 0x24) = 0;
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002C2C90, 0)

// UnlocksUnusedZero1
static void decomp_002C2CE8(void) {
    return ret(0);
}
DECOMP_PORT(002C2CE8, 0)

// UnlocksUnusedZero2
static void decomp_002C2CF0(void) {
    return ret(0);
}
DECOMP_PORT(002C2CF0, 0)

// UnlocksUnusedZero3
static void decomp_002C2CF8(void) {
    return ret(0);
}
DECOMP_PORT(002C2CF8, 0)

// UnlocksUnusedNothing1
static void decomp_002C2D00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D00, 0)

// UnlocksUnusedNothing2
static void decomp_002C2D08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D08, 0)

// UnlocksUnusedNothing3
static void decomp_002C2D10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D10, 0)

// UnlocksUnusedNothing4
static void decomp_002C2D18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D18, 0)

// UnlocksUnusedNothing5
static void decomp_002C2D20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D20, 0)

// UnlocksUnusedNothing6
static void decomp_002C2D28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D28, 0)

// UnlocksUnusedNothing7
static void decomp_002C2D30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D30, 0)

// UnlocksUnusedNothing8
static void decomp_002C2D38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D38, 0)

// UnlocksUnusedNothing9
static void decomp_002C2D40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D40, 0)

// UnlocksUnusedNothing10
static void decomp_002C2D48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D48, 0)

// UnlocksUnusedNothing11
static void decomp_002C2D50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D50, 0)

// UnlocksUnusedNothing12
static void decomp_002C2D58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D58, 0)

// UnlocksUnusedRedraw1
static void decomp_002C2D60(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002C2D60, 0)

// UnlocksUnusedNothing13
static void decomp_002C2D68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D68, 0)

// UnlocksUnusedNothing14
static void decomp_002C2D70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2D70, 0)

// PageDestroy16
static void decomp_002C2D78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002C2D78, 0)

// ClearColourSetFloats
static void decomp_002C2DA0(void) {
    Frame frame(0x50);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v16 = call(f_003A3BC8, 0x2C2DD4, Num(x0 * 255.0f));
    int32_t v21 = call(f_003A3BC8, 0x2C2DE0, Num(x1 * 255.0f));
    int32_t v26 = call(f_003A3BC8, 0x2C2DEC, Num(x2 * 255.0f));
    return tail(frame, f_0034FB58, (v26 & 0xFF) | (int32_t)0xFF000000u | (((v21 & 0xFF) * 0x100) | ((v16 & 0xFF) << 0x10)));
}
DECOMP_PORT(002C2DA0, kDiffNoResult)

// UnlocksUnusedNothing15
static void decomp_002C2E28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2E28, 0)

// UnlocksUnusedNothing16
static void decomp_002C2E30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C2E30, 0)

// FeatsMenuUpdateTexts
static void decomp_002C2E38(void) {
    Frame frame(0x60);
    int32_t v47;
    int32_t v4 = i32(0x3D80D0);
    int32_t v16 = call(f_002052A8, 0x2C2E78, v4);
    call(f_003A7068, 0x2C2E8C, 0x3D8040, 0x419C68 /* "%d. %s" */, v4 + 1, v16);
    int32_t v29 = call(f_002052E8, 0x2C2E9C, v4);
    call(f_003A778C, 0x2C2EA8, 0x3D7C40, v29);
    if (call(f_00205368, 0x2C2EC0, v4) == 0) {
        v47 = 0x419C88 /* "To unlock" */;
    } else {
        v47 = 0x419C78 /* "Completed" */;
    }
    int32_t v50 = call(f_00205328, 0x2C2EE0, v4);
    call(f_003A7068, 0x2C2EF4, 0x3D7E40, 0x419C70 /* "%s: %s" */, v47, v50);
    return tail(frame, f_003A7068, 0x3D80C0, 0x419C98 /* "%d / %d" */, v4 + 1, 8);
}
DECOMP_PORT(002C2E38, kDiffNoResult)

// FeatsMenuToggle
static void decomp_002C2F30(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v33;
    int32_t v34;
    int32_t v18;
    int32_t v20;
    int32_t v22;
    int32_t v26;
    int32_t v30;
    if (call(f_00205368, 0x2C2F58, self) != 0) {
        v18 = self * 4 + 0x3D80E0;
        v20 = i32(v18) ^ 1;
        i32(v18) = v20;
        if (v20 != 0) {
            v22 = call(f_00205250, 0x2C2F84, self);
            v26 = 0;
            v30 = 0;
            for (;;) {
                v32 = i32(v30 + 0x3D80D8);
                v33 = v30 + 0x3D80DC;
                if (v22 != v32) {
                    v34 = v26 + 1;
                    if (v22 != i32(v33)) goto L2C3050;
                } else {
                    v34 = v26 + 1;
                    v32 = i32(v33);
                }
                if (call(f_00205250, 0x2C2FC0, 0) == v32) i32(0x3D80E0) = 0;
                if (call(f_00205250, 0x2C2FD0, 1) == v32) i32(0x3D80E4) = 0;
                if (call(f_00205250, 0x2C2FE0, 2) == v32) i32(0x3D80E8) = 0;
                if (call(f_00205250, 0x2C2FF0, 3) == v32) i32(0x3D80EC) = 0;
                if (call(f_00205250, 0x2C3000, 4) == v32) i32(0x3D80F0) = 0;
                if (call(f_00205250, 0x2C3010, 5) == v32) i32(0x3D80F4) = 0;
                if (call(f_00205250, 0x2C3020, 6) == v32) i32(0x3D80F8) = 0;
                if (call(f_00205250, 0x2C3030, 7) != v32) {
                    v26 = v34;
                    goto L2C3054;
                }
                i32(0x3D80FC) = 0;
L2C3050:
                v26 = v34;
L2C3054:
                v30 = v26 * 8;
                if (v26 != 0) break;
            }
        }
    }
    return ret(0);
}
DECOMP_PORT(002C2F30, 0)

// UnlocksMenuLoop
static void decomp_002C3088(void) {
    Frame frame(0x230);
    int32_t v49;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    int32_t v55;
    int32_t i = 0;
    i32(frame.sp + 0x14) = 0x419E48;
    i32(frame.sp + 0x184) = frame.sp;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0xB0) = call(f_00298900, 0x2C30D8, 0x419CF0 /* "donfont.gtx" */);
    i32(frame.sp + 0xB4) = call(f_00349078, 0x2C30E8, 0x419D00 /* "chcklock.img" */);
    int32_t v25 = call(f_0012CAE8, 0x2C30F0);
    i32(frame.sp + 0x188) = frame.sp + 0x20;
    i32(frame.sp + 0x18) = v25;
    i32(frame.sp + 0x1C) = 0;
    int32_t v31 = call(f_0012D028, 0x2C310C);
    call(f_003A7068, 0x2C311C, i32(frame.sp + 0x188), 0x419D10 /* "Game Reputation Rating: %d" */, v31);
    i32(frame.sp + 0xA4) = 0;
    i32(frame.sp + 0xA0) = 0;
    call(f_00331E48, 0x2C3134, 0x419D30 /* "UnlockableList: list size is %d" */, i32(frame.sp + 0x18));
    if (i32(frame.sp + 0x18) <= 0) {
        v49 = frame.sp + 0xC0;
        i32(frame.sp + 0x18C) = frame.sp + 0x140;
        v50 = frame.sp + 0x180;
        v51 = frame.sp + 0xD4;
        v52 = frame.sp + 0xE8;
        v53 = frame.sp + 0xFC;
        v54 = frame.sp + 0x110;
        v55 = frame.sp + 0x160;
    } else {
        i32(frame.sp + 0x18C) = frame.sp + 0x140;
        v49 = frame.sp + 0xC0;
        v50 = frame.sp + 0x180;
        v51 = frame.sp + 0xD4;
        v52 = frame.sp + 0xE8;
        v53 = frame.sp + 0xFC;
        v54 = frame.sp + 0x110;
        v55 = frame.sp + 0x160;
        for (;;) {
            int32_t v57 = call(f_0012CAF8, 0x2C3170, i);
            int32_t v61 = i;
            ++i;
            call(f_00331E48, 0x2C318C, 0x419D50 /* "  item %d: %s / %s / %d" */, v61, i32(v57), i32(v57 + 4), i32(v57 + 8));
            if (i >= i32(i32(frame.sp + 0x184) + 0x18)) break;
        }
    }
    i32(frame.sp + 0x180) = 1;
    i32(v49 + 4) = 2;
    i32(v49 + 0xC) = 0;
    i32(v49 + 0x10) = 0;
    i32(v51 + 4) = 3;
    i32(v51 + 0x10) = 0;
    i32(v49 + 8) = v50;
    i32(v51 + 0xC) = 0x80;
    i32(v51 + 8) = i32(frame.sp + 0x188);
    i32(v52 + 4) = 5;
    i32(v52 + 0x10) = 0;
    i32(v52 + 0xC) = 0;
    i32(v52 + 8) = frame.sp;
    i32(v53 + 0x10) = 0x1B;
    i32(v53 + 4) = 6;
    i32(v53 + 0xC) = -1;
    i32(v53 + 8) = 0x2C3D70;
    i32(frame.sp + 0xE8) = 0x419DD8 /* "unlockable_list" */;
    i32(frame.sp + 0xC0) = 0x419DC0 /* "downarrow" */;
    i32(frame.sp + 0xD4) = 0x419DD0 /* "#rating" */;
    i32(v54 + 4) = 8;
    i32(frame.sp + 0x110) = 0x419C60;
    i32(v54 + 8) = 0x29FB78;
    i32(v54 + 0xC) = 2;
    i32(v54 + 0x10) = 0;
    i32(frame.sp + 0xFC) = 0x419C60;
    uint64_t v100 = u64(0x4A8418);
    int32_t v101 = i32(0x4A8420);
    u64(frame.sp + 0x124) = u64(0x4A8410);
    u64(frame.sp + 0x12C) = v100;
    i32(frame.sp + 0x134) = v101;
    call(f_003A5FD0, 0x2C32CC, v55, 0, 0x14);
    i32(frame.sp + 0x164) = v49;
    i32(frame.sp + 0x160) = 0x419DE8 /* "unlock.lyt" */;
    u64(frame.sp + 0x140) = u64(frame.sp + 0x160);
    u64(frame.sp + 0x148) = u64(frame.sp + 0x168);
    i32(frame.sp + 0x150) = i32(frame.sp + 0x170);
    call(f_00270C10, 0x2C3318, i32(frame.sp + 0x18C), -999, -999, 1);
    return ret(call(f_002C3C00, 0x2C3324, frame.sp, 2));
}
DECOMP_PORT(002C3088, kDiffNoResult)

// FeatsMenuLoop
static void decomp_002C3358(void) {
    Frame frame(0x1C0);
    int32_t v128;
    int32_t v133;
    int32_t v138;
    int32_t v113;
    int32_t v118;
    int32_t v123;
    int32_t v6 = i32(0x3C4190);
    int32_t v11 = 0;
    i32(0x3D80D0) = 0;
    call(f_002C2E38, 0x2C339C);
    i32(frame.sp + 0x10) = 0x1B;
    i32(frame.sp + 8) = 0x2C3D70;
    i32(frame.sp + 0x130) = 1;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 0xC) = -1;
    i32(frame.sp + 0x1C) = 0x3D7C38;
    i32(frame.sp + 0x18) = 2;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x30) = frame.sp + 0x130;
    i32(frame.sp + 0x2C) = 2;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x44) = 0x3D7C40;
    i32(frame.sp + 0x40) = 3;
    i32(frame.sp + 0x48) = 0x200;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x58) = 0x3D7E40;
    i32(frame.sp + 0x54) = 3;
    i32(frame.sp + 0x5C) = 0x200;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x6C) = 0x3D8040;
    i32(frame.sp + 0x70) = 0x80;
    i32(frame.sp + 0x68) = 3;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x14) = 0x419DF8 /* "status" */;
    i32(frame.sp + 0x7C) = 3;
    i32(frame.sp + 0x28) = 0x419DC0 /* "downarrow" */;
    i32(frame.sp + 0x3C) = 0x419E00 /* "desc" */;
    i32(frame.sp + 0x50) = 0x419E08 /* "challenge" */;
    i32(frame.sp + 0x64) = 0x419E18 /* "name" */;
    i32(frame.sp + 0x78) = 0x419E20 /* "number" */;
    i32(frame.sp) = 0x419C60;
    i32(frame.sp + 0x80) = 0x3D80C0;
    i32(frame.sp + 0x84) = 0x10;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x9C) = 0x126;
    i32(frame.sp + 0x98) = -1;
    i32(frame.sp + 0x90) = 6;
    i32(frame.sp + 0x94) = 0x2C3DB8;
    i32(frame.sp + 0xC8) = 0x419C60;
    i32(frame.sp + 0xB0) = 0x128;
    i32(frame.sp + 0xA8) = 0x2C3DB8;
    i32(frame.sp + 0xAC) = 1;
    i32(frame.sp + 0xA4) = 6;
    i32(frame.sp + 0x8C) = 0x419C60;
    i32(frame.sp + 0xC4) = 0xD;
    i32(frame.sp + 0xB8) = 6;
    i32(frame.sp + 0xBC) = 0x2C3D90;
    i32(frame.sp + 0xC0) = 0;
    i32(frame.sp + 0xA0) = 0x419C60;
    i32(frame.sp + 0xCC) = 8;
    i32(frame.sp + 0xD0) = 0x29FB78;
    i32(frame.sp + 0xD4) = 2;
    i32(frame.sp + 0xD8) = 0;
    i32(frame.sp + 0xB4) = 0x419C60;
    uint64_t v81 = u64(0x4A8418);
    int32_t v82 = i32(0x4A8420);
    u64(frame.sp + 0xDC) = u64(0x4A8410);
    u64(frame.sp + 0xE4) = v81;
    i32(frame.sp + 0xEC) = v82;
    call(f_003A5FD0, 0x2C35A0, frame.sp + 0x110, 0, 0x14);
    i32(frame.sp + 0x110) = 0x419E28 /* "feats.lyt" */;
    i32(frame.sp + 0x118) = 0x2C3E08;
    i32(frame.sp + 0x114) = frame.sp;
    u64(frame.sp + 0xF0) = u64(frame.sp + 0x110);
    u64(frame.sp + 0xF8) = u64(frame.sp + 0x118);
    i32(frame.sp + 0x100) = i32(frame.sp + 0x120);
    call(f_00270C10, 0x2C35F8, frame.sp + 0xF0, -999, -999, 1);
    if (i32(0x3D80E0) != 0) v11 = call(f_00205250, 0x2C3610, 0);
    if (i32(0x3D80E4) == 0) {
        v113 = i32(0x3D80E8);
    } else {
        v11 |= call(f_00205250, 0x2C362C, 1);
        v113 = i32(0x3D80E8);
    }
    if (v113 == 0) {
        v118 = i32(0x3D80EC);
    } else {
        v11 |= call(f_00205250, 0x2C3644, 2);
        v118 = i32(0x3D80EC);
    }
    if (v118 == 0) {
        v123 = i32(0x3D80F0);
    } else {
        v11 |= call(f_00205250, 0x2C365C, 3);
        v123 = i32(0x3D80F0);
    }
    if (v123 == 0) {
        v128 = i32(0x3D80F4);
    } else {
        v11 |= call(f_00205250, 0x2C3674, 4);
        v128 = i32(0x3D80F4);
    }
    if (v128 == 0) {
        v133 = i32(0x3D80F8);
    } else {
        v11 |= call(f_00205250, 0x2C368C, 5);
        v133 = i32(0x3D80F8);
    }
    if (v133 == 0) {
        v138 = i32(0x3D80FC);
    } else {
        v11 |= call(f_00205250, 0x2C36A4, 6);
        v138 = i32(0x3D80FC);
    }
    int32_t v140 = v11 >> 9;
    if (v138 != 0) {
        v11 |= call(f_00205250, 0x2C36BC, 7);
        v140 = v11 >> 9;
    }
    int32_t v145 = v140 & 1;
    i32(0x3C4190) = v11;
    if (v145 != ((v6 >> 9) & 1)) v145 = call(f_00131380, 0x2C36DC, 0x419E38 /* "race.res" */);
    return ret(v145);
}
DECOMP_PORT(002C3358, kDiffNoResult)

// UnlocksStaticInit2
static void decomp_002C3708(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2C371C, 0x4A8428);
    i32(0x4A8414) = 0x7B;
    i32(0x4A8408) = 0x7F000000;
    i32(0x4A8410) = 0;
    i32(0x4A8420) = 0;
    i32(0x4A8418) = 0;
    i32(0x4A841C) = 0;
    return ret(0x4A8410);
}
DECOMP_PORT(002C3708, 0)

// UnlockListPageDraw
static void decomp_002C3758(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    int32_t v134;
    int32_t v120;
    int32_t i = 0;
    call(f_002979A8, 0x2C37C8, frame.sp + 0x40, frame.sp + 0x44, page::left(self), page::top(self));
    Num r33 = to_float(page::width(self));
    int32_t v35 = call(f_0034A098, 0x2C37D8, i32(self + 0xB4));
    Num r38 = f32(frame.sp + 0x40);
    Num r49 = r38 + r33 - to_float(v35);
    int32_t v52 = call(f_0029B2C8, 0x2C3818, i32(self + 0xB0));
    Num r68 = 20.0f / to_float(call(f_0029B2C8, 0x2C3838, i32(self + 0xB0)));
    int32_t v69 = call(f_0012D028, 0x2C3854);
    int32_t v73 = i32(self + 0x1C);
    int32_t v75 = v73 < i32(self + 0x18);
    Num r76 = f32(frame.sp + 0x44);
    if (v75 != 0) {
        for (;;) {
            int32_t v81 = call(f_0012CAF8, 0x2C3888, v73);
            Num r94 = r76 - 3.0f;
            Num r95 = r76 - 4.0f;
            i8(frame.sp) = u8(0x419D68);
            Num r96 = r76 + 2.0f;
            call(f_003A5FD0, 0x2C38CC, frame.sp + 1, 0, 0x3F);
            if (call(f_003A72D8, 0x2C38D8, i32(v81), 0x419D70 /* "car" */) != 0) {
                if (call(f_003A72D8, 0x2C397C, i32(v81), 0x419D80 /* "track" */) != 0) {
                    call(f_00331E48, 0x2C39B0, 0x419D90 /* "Unknown unlockable type %s for %s" */, i32(v81), i32(v81 + 4));
                } else {
                    int32_t v144 = u16(0x419D8C);
                    i32(frame.sp) = i32(0x419D88 /* "Track" */);
                    i16(frame.sp + 4) = v144;
                }
                v134 = i32(v81 + 4);
            } else {
                int32_t v110 = call(f_00164218, 0x2C38F0, i32(v81 + 4));
                if (v110 == 1) {
                    v120 = 0x419CA8 /* "Midsize" */;
                } else if (v110 >= 2) {
                    if (v110 == 2) {
                        v120 = 0x419CB0 /* "Muscle" */;
                    } else if (v110 == 3) {
                        v120 = 0x419CB8 /* "Special" */;
                    } else {
                        v120 = 0x419C60;
                    }
                } else if (v110 == 0) {
                    v120 = 0x419CA0 /* "Compact" */;
                } else {
                    v120 = 0x419C60;
                }
                call(f_003A7068, 0x2C3968, frame.sp, 0x419D78 /* "%s Car" */, v120);
                v134 = i32(v81 + 4);
            }
            call(f_0029B0E8, 0x2C39E0, v134, i32(self + 0xB0), (int32_t)0xFFDFDF20u, 9, r38, r94, Num(22.0f / to_float(v52)), Num(0.0f), Num(1.0f));
            int32_t v166 = 2;
            if (v69 >= i32(v81 + 8) || i32(v81 + 0xC) != 0) v166 = 3;
            call(f_003492A8, 0x2C3A24, i32(self + 0xB4), v166, r49, r96, Num(0.0f));
            ++i;
            call(f_00299548, 0x2C3A58, i32(self + 0xB0), -1, 0xA, 0x419DB8 /* "%d Pts" */, i32(v81 + 8), Num(r49 - 15.0f), r95, Num(0.0f), r68, Num(1.0f));
            call(f_0029B0E8, 0x2C3A84, frame.sp, i32(self + 0xB0), -1, 9, Num(r38 + r33 * 0.35714287f), r95, r68, Num(0.0f), Num(1.0f));
            v75 = i < 3;
            r76 -= 33.0f;
            if (v75 == 0) break;
            v73 = i32(self + 0x1C) + i;
            v75 = v73 < i32(self + 0x18);
            if (v75 == 0) break;
        }
    }
    return ret(v75);
}
DECOMP_PORT(002C3758, 0)

// UnlockListPageUpdate
static void decomp_002C3B08(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r8;
    int32_t v6;
    call(f_00337718, 0x2C3B1C);
    v6 = result();
    r8 = result_f();
    i32(self + 0xA0) = i32(self + 0xA8) + 0xFA >= v6;
    i32(self + 0xA4) = i32(self + 0xAC) + 0xFA >= v6;
    return ret_f(r8, v6);
}
DECOMP_PORT(002C3B08, kDiffFloatRet)

// UnlockListPageKeyDown
static void decomp_002C3B58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v11;
    int32_t v3 = b & 0xFFFF;
    if (v3 == 0x126) {
        i32(self + 0xA8) = call(f_00337718, 0x2C3B90);
        v17 = i32(self + 0x1C) - 1;
    } else {
        v11 = 0;
        if (v3 != 0x128) return ret(v11);
        i32(self + 0xAC) = call(f_00337718, 0x2C3BA8);
        v17 = i32(self + 0x1C) + 1;
    }
    i32(self + 0x1C) = v17;
    int32_t v22 = i32(self + 0x1C);
    v11 = 1;
    int32_t v23 = i32(self + 0x18);
    int32_t v25 = 0 >= v22 ? 0 : v22;
    i32(self + 0x1C) = v25 >= v23 - 3 ? v23 - 3 : v25;
    return ret(v11);
}
DECOMP_PORT(002C3B58, 0)

// UnlockListPageClose
static void decomp_002C3BF0(void) {
    return tail(f_00164318);
}
DECOMP_PORT(002C3BF0, 0)

// UnlockListPageOpen
static void decomp_002C3BF8(void) {
    return tail(f_00164050);
}
DECOMP_PORT(002C3BF8, 0)

// UnlockListPageDestroy
static void decomp_002C3C00(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x419E48;
    call(f_00298B00, 0x2C3C2C, i32(self + 0xB0));
    i32(self + 0xB0) = 0;
    call(f_00349288, 0x2C3C38, i32(self + 0xB4));
    i32(self + 0xB4) = 0;
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002C3C00, 0)

// FeatsMenuSwitches
static void decomp_002C3C58(void) {
    Frame frame(0x30);
    int32_t v33;
    int32_t v18;
    int32_t v38;
    int32_t v23;
    int32_t v43;
    int32_t v28;
    int32_t v8 = 0;
    if (i32(0x3D80E0) != 0) v8 = call(f_00205250, 0x2C3C84, 0);
    if (i32(0x3D80E4) == 0) {
        v18 = i32(0x3D80E8);
    } else {
        v8 |= call(f_00205250, 0x2C3C9C, 1);
        v18 = i32(0x3D80E8);
    }
    if (v18 == 0) {
        v23 = i32(0x3D80EC);
    } else {
        v8 |= call(f_00205250, 0x2C3CB4, 2);
        v23 = i32(0x3D80EC);
    }
    if (v23 == 0) {
        v28 = i32(0x3D80F0);
    } else {
        v8 |= call(f_00205250, 0x2C3CCC, 3);
        v28 = i32(0x3D80F0);
    }
    if (v28 == 0) {
        v33 = i32(0x3D80F4);
    } else {
        v8 |= call(f_00205250, 0x2C3CE4, 4);
        v33 = i32(0x3D80F4);
    }
    if (v33 == 0) {
        v38 = i32(0x3D80F8);
    } else {
        v8 |= call(f_00205250, 0x2C3CFC, 5);
        v38 = i32(0x3D80F8);
    }
    if (v38 == 0) {
        v43 = i32(0x3D80FC);
    } else {
        v8 |= call(f_00205250, 0x2C3D14, 6);
        v43 = i32(0x3D80FC);
    }
    if (v43 != 0) v8 |= call(f_00205250, 0x2C3D2C, 7);
    i32(0x3C4190) = v8;
    return ret(0x3C0000);
}
DECOMP_PORT(002C3C58, 0)

// FeatsMenuUnlockAll
static void decomp_002C3D50(void) {
    Frame frame(0x10);
    call(f_00205218, 0x2C3D60);
    return ret(0);
}
DECOMP_PORT(002C3D50, 0)

// FeatsMenuAccept
static void decomp_002C3D70(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2C3D80);
    return ret(1);
}
DECOMP_PORT(002C3D70, 0)

// FeatsMenuToggleShown
static void decomp_002C3D90(void) {
    Frame frame(0x10);
    return ret(call(f_002C2F30, 0x2C3DA8, i32(0x3D80D0)));
}
DECOMP_PORT(002C3D90, 0)

// FeatsMenuMove
static void decomp_002C3DB8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = i32(0x3D80D0) + self;
    i32(0x3D80D0) = v6;
    if (v6 < 8) {
        if (v6 < 0) i32(0x3D80D0) = 7;
    } else {
        i32(0x3D80D0) = 0;
    }
    call(f_002C2E38, 0x2C3DF4);
    return ret(0);
}
DECOMP_PORT(002C3DB8, 0)

// FeatsMenuMessage
static void decomp_002C3E08(void) {
    Frame frame(0x20);
    int32_t v17;
    int32_t v4 = i32(0x3D80D0);
    if (call(f_00205368, 0x2C3E24, v4) == 0) {
        v17 = 2;
    } else {
        if (i32(v4 * 4 + 0x3D80E0) == 0) {
            i32(0x3D7C38) = 0;
            return ret(0);
        }
        v17 = 1;
    }
    i32(0x3D7C38) = v17;
    return ret(0);
}
DECOMP_PORT(002C3E08, 0)

// FeatsMenuTurnOffClash
static void decomp_002C3E78(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v20;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v10;
    v10 = call(f_00205250, 0x2C3E9C, self);
    v18 = 0;
    v20 = 0;
    for (;;) {
        v22 = i32(v20 + 0x3D80D8);
        v23 = v20 + 0x3D80DC;
        if (v10 != v22) {
            v24 = v18 + 1;
            if (v10 != i32(v23)) goto L2C3F70;
        } else {
            v24 = v18 + 1;
            v22 = i32(v23);
        }
        if (call(f_00205250, 0x2C3EE0, 0) == v22) i32(0x3D80E0) = 0;
        if (call(f_00205250, 0x2C3EF0, 1) == v22) i32(0x3D80E4) = 0;
        if (call(f_00205250, 0x2C3F00, 2) == v22) i32(0x3D80E8) = 0;
        if (call(f_00205250, 0x2C3F10, 3) == v22) i32(0x3D80EC) = 0;
        if (call(f_00205250, 0x2C3F20, 4) == v22) i32(0x3D80F0) = 0;
        if (call(f_00205250, 0x2C3F30, 5) == v22) i32(0x3D80F4) = 0;
        if (call(f_00205250, 0x2C3F40, 6) == v22) i32(0x3D80F8) = 0;
        v23 = call(f_00205250, 0x2C3F50, 7);
        if (v23 != v22) {
            v18 = v24;
            goto L2C3F74;
        }
        i32(0x3D80FC) = 0;
L2C3F70:
        v18 = v24;
L2C3F74:
        v20 = v18 * 8;
        if (v18 != 0) return ret(v23);
    }
}
DECOMP_PORT(002C3E78, 0)

// FeatsMenuTurnOff
static void decomp_002C3FA0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    if (call(f_00205250, 0x2C3FC8, 0) == self) i32(0x3D80E0) = 0;
    if (call(f_00205250, 0x2C3FD8, 1) == self) i32(0x3D80E4) = 0;
    if (call(f_00205250, 0x2C3FE8, 2) == self) i32(0x3D80E8) = 0;
    if (call(f_00205250, 0x2C3FF8, 3) == self) i32(0x3D80EC) = 0;
    if (call(f_00205250, 0x2C4008, 4) == self) i32(0x3D80F0) = 0;
    if (call(f_00205250, 0x2C4018, 5) == self) i32(0x3D80F4) = 0;
    if (call(f_00205250, 0x2C4028, 6) == self) i32(0x3D80F8) = 0;
    int32_t v39 = call(f_00205250, 0x2C4038, 7);
    if (v39 == self) i32(0x3D80FC) = 0;
    return ret(v39);
}
DECOMP_PORT(002C3FA0, 0)

// UnlocksUnusedZero4
static void decomp_002C4058(void) {
    return ret(0);
}
DECOMP_PORT(002C4058, 0)

// UnlocksUnusedZero5
static void decomp_002C4060(void) {
    return ret(0);
}
DECOMP_PORT(002C4060, 0)

// UnlocksUnusedNothing17
static void decomp_002C4068(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C4068, 0)

// UnlocksUnusedNothing18
static void decomp_002C4070(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C4070, 0)

// UnlocksUnusedNothing19
static void decomp_002C4078(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C4078, 0)

// UnlocksUnusedNothing20
static void decomp_002C4080(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C4080, 0)

// UnlocksUnusedNothing21
static void decomp_002C4088(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C4088, 0)

// UnlocksUnusedNothing22
static void decomp_002C4090(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C4090, 0)

// UnlocksUnusedNothing23
static void decomp_002C4098(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C4098, 0)

// UnlocksUnusedNothing24
static void decomp_002C40A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C40A0, 0)

// UnlocksUnusedNothing25
static void decomp_002C40A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C40A8, 0)

// UnlocksUnusedNothing26
static void decomp_002C40B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C40B0, 0)

// UnlocksUnusedNothing27
static void decomp_002C40B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C40B8, 0)

// UnlocksUnusedRedraw2
static void decomp_002C40C0(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002C40C0, 0)

// UnlocksUnusedNothing28
static void decomp_002C40C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C40C8, 0)

// PageDestroy17
static void decomp_002C40D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002C40D0, 0)

// UnlocksUnusedZero6
static void decomp_002C40F8(void) {
    return ret(0);
}
DECOMP_PORT(002C40F8, 0)

// UnlocksUnusedNothing29
static void decomp_002C4100(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C4100, 0)

// UnlocksUnusedNothing30
static void decomp_002C4108(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C4108, 0)

// UnlocksUnusedNothing31
static void decomp_002C4110(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C4110, 0)

// UnlocksUnusedNothing32
static void decomp_002C4118(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C4118, 0)

// SaveDialogUse
static void decomp_002C4120(void) {
    return tail(f_0033A400, 0x4A8430);
}
DECOMP_PORT(002C4120, kDiffNoResult)

// SaveDialogUseNone
static void decomp_002C4130(void) {
    return tail(f_0033A400, 0);
}
DECOMP_PORT(002C4130, kDiffNoResult)

// UnlocksUnusedNothing33
static void decomp_002C4138(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(002C4138, 0)

// SaveDialogStaticEnd
static void decomp_002C4148(void) {
    return tail(f_002C41F0, 0x4A8430, 2);
}
DECOMP_PORT(002C4148, 0)

// UnlocksStaticInit3
static void decomp_002C4158(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2C416C, 0x4A8480);
    i32(0x4A8464) = 0x7F000000;
    i32(0x4A8430) = 0x41A278;
    i32(0x4A846C) = 0x7B;
    i32(0x4A8468) = 0;
    i32(0x4A8478) = 0;
    i32(0x4A8434) = 0x41A298;
    i32(0x4A8448) = 0;
    i32(0x3D8104) = 0x4A8430;
    i32(0x4A8458) = 0;
    i32(0x4A8470) = 0;
    i32(0x4A8474) = 0;
    i32(0x4A8438) = 0;
    i32(0x4A843C) = 0;
    i32(0x4A8440) = 0;
    i32(0x4A8444) = 0;
    i32(0x4A844C) = 0;
    i32(0x4A8450) = 0;
    return ret(0x7F000000);
}
DECOMP_PORT(002C4158, 0)

// SaveDialogDestroy2
// SaveDialogEndDestroy
static void decomp_002C41F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x41A278;
    i32(0x3D8104) = 0;
    int32_t v14 = call(f_002C4258, 0x2C4228, self + 4, 2);
    if ((b & 1) == 0) return ret(v14);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002C41F0, 0)

// SaveDialogDestroy
static void decomp_002C4258(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x41A298;
    if ((b & 1) == 0) return ret(0x41A298);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002C4258, 0)

// SaveDialogEndProgress
static void decomp_002C4280(void) {
    Frame frame(0x180);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v95;
    if (i32(self + 0x20) != 0) {
        Num r99 = f32(b + 8);
        int32_t v101 = i32(b);
        i32(frame.sp + 0x14) = 0x41A2B8;
        f32(frame.sp + 0x18) = r99;
        i32(frame.sp + 0x34) = 8;
        i32(frame.sp + 0x30) = 0x419F08;
        i32(frame.sp + 0x38) = 0x2C4D78;
        i32(frame.sp + 0x10) = 0;
        i32(frame.sp + 0x3C) = 0;
        i32(frame.sp + 0x40) = 0;
        int32_t length = call(f_003A78A0, 0x2C440C, v101);
        int32_t v118 = i32(b + 4);
        i32(frame.sp + 0x48) = 3;
        i32(frame.sp + 0x4C) = v101;
        i32(frame.sp + 0x50) = length;
        i32(frame.sp + 0x54) = 0;
        i32(frame.sp + 0x44) = 0x41A030 /* "#title" */;
        i32(frame.sp + 0x64) = call(f_003A78A0, 0x2C4438, v118);
        i32(frame.sp + 0x5C) = 3;
        i32(frame.sp + 0x68) = 0;
        i32(frame.sp + 0x60) = v118;
        i32(frame.sp + 0x58) = 0x41A038 /* "#desc" */;
        i32(frame.sp + 0x70) = 5;
        i32(frame.sp + 0x7C) = 0;
        i32(frame.sp + 0x6C) = 0x41A080 /* "#progress" */;
        i32(frame.sp + 0x78) = 0;
        i32(frame.sp + 0x74) = frame.sp;
        uint64_t v136 = u64(0x4A8470);
        int32_t v137 = i32(0x4A8478);
        u64(frame.sp + 0x80) = u64(0x4A8468);
        u64(frame.sp + 0x88) = v136;
        i32(frame.sp + 0x90) = v137;
        i32(self + 0x2C) = 0;
        call(f_003A5FD0, 0x2C44B4, frame.sp + 0xC0, 0, 0x14);
        i32(frame.sp + 0xC0) = 0x41A090 /* "gensaveprogress.lyt" */;
        i32(frame.sp + 0xC4) = frame.sp + 0x30;
        i32(frame.sp + 0xC8) = 0x2C4D98;
        u64(frame.sp + 0xA0) = u64(frame.sp + 0xC0);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0xC8);
        i32(frame.sp + 0xB0) = i32(frame.sp + 0xD0);
        call(f_00270C10, 0x2C450C, frame.sp + 0xA0, -999, -999, 3);
        v95 = call(f_002C4E20, 0x2C4518, frame.sp, 2);
    } else {
        call(f_0034D5C0, 0x2C42C4);
        call(f_0034D8A0, 0x2C42E0, 0, 0, view::screen_width(), view::screen_height());
        call(f_0034D988, 0x2C42E8, 2);
        call(f_0034F760, 0x2C42F0);
        call(f_00297A88, 0x2C42F8, frame.sp);
        call(f_0034D7D0, 0x2C4300, frame.sp);
        call(f_0034E530, 0x2C4324, Num(1.0f), Num(1000.0f), Num(1.4398968f));
        call(f_0034DFE0, 0x2C432C, 8);
        call(f_0034DFE0, 0x2C4334, 4);
        call(f_002C4E28, 0x2C433C, self + 4);
        call(f_002C4FD0, 0x2C434C, self + 4, i32(b), i32(b + 4));
        Num r73 = f32(b + 8);
        if (!(abs(r73) <= 1.1920929e-07f)) call(f_002C4F10, 0x2C4380, self + 4, r73);
        call(f_002C57A8, 0x2C4388);
        call(f_0034E8D0, 0x2C4390, 1);
        call(f_0034FC78, 0x2C4398);
        v95 = call(f_0033EC78, 0x2C43A0);
    }
    return ret(v95);
}
DECOMP_PORT(002C4280, 0)

// SaveDialogEndAsk
static void decomp_002C4548(void) {
    Frame frame(0x260);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v40;
    int32_t v41;
    int32_t v59;
    int32_t v73;
    int32_t v83;
    i32(frame.sp + 0x180) = self;
    if (i32(self + 0x20) != 0) {
        int32_t v22 = 0;
        int32_t v23 = i32(b + 0x10);
        i32(i32(frame.sp + 0x180) + 0x28) = b;
        if (v23 <= 0) {
            i32(frame.sp + 0x188) = frame.sp + 0x30;
            i32(frame.sp + 0x1A0) = frame.sp + 0x6C;
            i32(frame.sp + 0x1A8) = frame.sp + 0x80;
            i32(frame.sp + 0x184) = frame.sp + 0x94;
            i32(frame.sp + 0x190) = frame.sp + 0xA8;
            i32(frame.sp + 0x194) = frame.sp + 0xBC;
            i32(frame.sp + 0x198) = frame.sp + 0xD0;
            v40 = frame.sp + 0x44;
            i32(frame.sp + 0x1A4) = frame.sp + 0xE4;
            v41 = frame.sp + 0x58;
            i32(frame.sp + 0x1B0) = frame.sp + 0xF8;
            i32(frame.sp + 0x18C) = frame.sp + 0x10C;
            i32(frame.sp + 0x1AC) = frame.sp + 0x160;
            i32(frame.sp + 0x19C) = frame.sp + 0x140;
            v59 = v22 < 4;
        } else {
            i32(frame.sp + 0x188) = frame.sp + 0x30;
            i32(frame.sp + 0x1A0) = frame.sp + 0x6C;
            i32(frame.sp + 0x1A8) = frame.sp + 0x80;
            i32(frame.sp + 0x184) = frame.sp + 0x94;
            i32(frame.sp + 0x190) = frame.sp + 0xA8;
            i32(frame.sp + 0x194) = frame.sp + 0xBC;
            i32(frame.sp + 0x198) = frame.sp + 0xD0;
            i32(frame.sp + 0x1A4) = frame.sp + 0xE4;
            i32(frame.sp + 0x1B0) = frame.sp + 0xF8;
            i32(frame.sp + 0x18C) = frame.sp + 0x10C;
            i32(frame.sp + 0x1AC) = frame.sp + 0x160;
            v40 = frame.sp + 0x44;
            i32(frame.sp + 0x19C) = frame.sp + 0x140;
            v41 = frame.sp + 0x58;
            for (;;) {
                int32_t v43 = v22 * 8;
                int32_t v46 = v22 * 0xC;
                int32_t v50 = i32(b + v43 + 0x14);
                ++v22;
                i32(frame.sp + v46 + 4) = i32(b + v43 + 0x18);
                i32(frame.sp + v46) = v50;
                i32(frame.sp + v46 + 8) = call(f_003A78A0, 0x2C465C, v50);
                if (v22 >= i32(b + 0x10)) {
                    v59 = v22 < 4;
                    break;
                }
            }
        }
        if (v59 == 0) {
            v73 = i32(b);
            v83 = i32(frame.sp + 0x188);
        } else {
            v73 = i32(b);
            for (;;) {
                int32_t v78 = v22 * 0xC;
                ++v22;
                i32(frame.sp + v78 + 4) = 0;
                i32(frame.sp + v78) = 0;
                i32(frame.sp + v78 + 8) = 0;
                if (v22 >= 4) {
                    v83 = i32(frame.sp + 0x188);
                    break;
                }
            }
        }
        i32(v83 + 8) = 0x2C4C30;
        i32(v83 + 4) = 8;
        i32(v83 + 0xC) = 0;
        i32(v83 + 0x10) = 0;
        i32(frame.sp + 0x30) = 0x419F08;
        int32_t length = call(f_003A78A0, 0x2C4774, v73);
        int32_t v98 = i32(b + 4);
        i32(v40 + 8) = v73;
        i32(v40 + 0x10) = 0;
        i32(v40 + 4) = 3;
        i32(frame.sp + 0x44) = 0x41A030 /* "#title" */;
        i32(v40 + 0xC) = length;
        i32(v41 + 0xC) = call(f_003A78A0, 0x2C4798, v98);
        i32(v41 + 0x10) = 0;
        i32(v41 + 4) = 3;
        i32(v41 + 8) = v98;
        int32_t v111 = i32(frame.sp + 0x1A0);
        i32(v111 + 0xC) = i32(frame.sp + 4);
        i32(v111 + 0x10) = 0;
        int32_t v117 = i32(frame.sp + 0x1AC);
        i32(v111 + 4) = 0;
        int32_t v118 = i32(frame.sp + 0x1A8);
        int32_t v119 = i32(frame.sp + 8);
        int32_t v120 = i32(frame.sp);
        i32(v118 + 0x10) = 0;
        i32(v118 + 4) = 3;
        i32(v118 + 0xC) = v119;
        i32(i32(frame.sp + 0x1A0) + 8) = 0;
        int32_t v122 = i32(frame.sp + 0x10);
        int32_t v123 = i32(frame.sp + 0x184);
        i32(v123 + 0x10) = 0;
        i32(v123 + 4) = 0;
        i32(v123 + 0xC) = v122;
        i32(i32(frame.sp + 0x1A8) + 8) = v120;
        int32_t v126 = i32(frame.sp + 0x190);
        i32(v126 + 0xC) = i32(frame.sp + 0x14);
        i32(v126 + 0x10) = 0;
        i32(v126 + 4) = 3;
        int32_t v127 = i32(frame.sp + 0x1C);
        int32_t v128 = i32(frame.sp + 0xC);
        i32(v123 + 8) = 0;
        i32(frame.sp + 0x58) = 0x41A038 /* "#desc" */;
        i32(frame.sp + 0x80) = 0x41A040 /* "#option1" */;
        i32(frame.sp + 0xA8) = 0x41A050 /* "#option2" */;
        i32(i32(frame.sp + 0x190) + 8) = v128;
        int32_t v130 = i32(frame.sp + 0x194);
        i32(frame.sp + 0x6C) = 0x41A040 /* "#option1" */;
        i32(frame.sp + 0x94) = 0x41A050 /* "#option2" */;
        i32(v130 + 4) = 0;
        i32(frame.sp + 0xBC) = 0x41A060 /* "#option3" */;
        i32(v130 + 0xC) = v127;
        i32(v130 + 0x10) = 0;
        int32_t v131 = i32(frame.sp + 0x20);
        int32_t v132 = i32(frame.sp + 0x198);
        int32_t v133 = i32(frame.sp + 0x18);
        i32(v132 + 0x10) = 0;
        i32(v132 + 0xC) = v131;
        i32(v132 + 4) = 3;
        i32(i32(frame.sp + 0x194) + 8) = 0;
        int32_t v135 = i32(frame.sp + 0x28);
        int32_t v136 = i32(frame.sp + 0x1A4);
        i32(v132 + 8) = v133;
        i32(v136 + 0x10) = 0;
        i32(v136 + 0xC) = v135;
        i32(v136 + 4) = 0;
        int32_t v137 = i32(frame.sp + 0x2C);
        int32_t v138 = i32(frame.sp + 0x24);
        i32(v136 + 8) = 0;
        int32_t v140 = i32(frame.sp + 0x1B0);
        i32(v140 + 4) = 3;
        i32(v140 + 0xC) = v137;
        i32(v140 + 0x10) = 0;
        i32(v140 + 8) = v138;
        i32(frame.sp + 0xD0) = 0x41A060 /* "#option3" */;
        int32_t v141 = i32(frame.sp + 0x18C);
        i32(frame.sp + 0xF8) = 0x41A070 /* "#option4" */;
        i32(v141 + 4) = 8;
        i32(frame.sp + 0x10C) = 0x419F08;
        i32(v141 + 8) = 0x29FB78;
        i32(v141 + 0xC) = 2;
        i32(v141 + 0x10) = 0;
        i32(frame.sp + 0xE4) = 0x41A070 /* "#option4" */;
        uint64_t v146 = u64(0x4A8470);
        int32_t v147 = i32(0x4A8478);
        u64(frame.sp + 0x120) = u64(0x4A8468);
        u64(frame.sp + 0x128) = v146;
        i32(frame.sp + 0x130) = v147;
        call(f_003A5FD0, 0x2C4938, v117, 0, 0x14);
        int32_t v152 = i32(b + 0x10);
        int32_t v153 = i32(frame.sp + 0x180);
        i32(v153 + 0x30) = 0;
        if (v152 < 3 && v152 > 0) i32(v153 + 0x30) = 0x41A010 /* "gensave2.lyt" */;
        int32_t v161 = i32(i32(frame.sp + 0x180) + 0x30);
        i32(frame.sp + 0x164) = i32(frame.sp + 0x188);
        i32(frame.sp + 0x160) = v161;
        i32(frame.sp + 0x168) = 0x2C4DE0;
        u64(frame.sp + 0x140) = u64(frame.sp + 0x160);
        u64(frame.sp + 0x148) = u64(frame.sp + 0x168);
        i32(frame.sp + 0x150) = i32(frame.sp + 0x170);
        v17 = call(f_00270C10, 0x2C49B8, i32(frame.sp + 0x19C), -999, -999, 3);
        i32(i32(frame.sp + 0x180) + 0x28) = 0;
    } else {
        v17 = call(f_002C5388, 0x2C458C, self + 4, b);
    }
    return ret(v17);
}
DECOMP_PORT(002C4548, 0)
