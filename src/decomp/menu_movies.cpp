// Menus with a movie behind them.
// Files: s_and_m.m2v, s_and_m.lyt, mainmenu.m2v, arcade.lyt.
// Names it looks up (settings, widgets, parts): movie, single, multi, race, save, fader, challenge, Alert.
// State: 0x3C4190, 0x3D7C28, 0x4A83C0, 0x4A83C8, 0x4A83B8, 0x3D7C10, 0x3D7C24, 0x3D7C2C, 0x4A83BC, 0x4A83B0.
// Called by: menu_save_names, menu_main.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/page.h"

extern "C" {
void f_00101480(void), f_001111E8(void), f_00112298(void), f_00119290(void), f_00119428(void), f_00119488(void), f_00128CB0(void);
void f_0012DC30(void), f_0013D2B8(void), f_0013D448(void), f_00270C10(void), f_00271500(void), f_00271570(void), f_00271878(void);
void f_00271D08(void), f_0028D6E8(void), f_00294D40(void), f_00297298(void), f_002979A8(void), f_002A0B00(void), f_002A0B10(void);
void f_002A0B38(void), f_002A1BB8(void), f_002A1CA8(void), f_002A2C98(void), f_002A3220(void), f_002A37D0(void), f_002A3888(void);
void f_002ABA08(void), f_002C0BB8(void), f_002C0EB0(void), f_002C1338(void), f_002C13A0(void), f_002C1870(void), f_002C3088(void);
void f_002C96C0(void), f_002CE1A0(void), f_002E2EA0(void), f_00331DF0(void), f_00335288(void), f_00335518(void), f_003356D0(void);
void f_00338C70(void), f_0033C2C8(void), f_0034DB70(void), f_0034F888(void), f_0034F928(void), f_003A5FD0(void), f_003A78A0(void);
}

using namespace decomp_lang;

// ArcadeSingleOrMultiPromptScreen
static void decomp_002C0BB8(void) {
    Frame frame(0x190);
    int32_t v93;
    int32_t v106;
    i32(frame.sp + 4) = 8;
    i32(frame.sp + 8) = 0x2C0BA8;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x18) = 8;
    i32(frame.sp + 0x20) = 1;
    i32(frame.sp + 0x1C) = 0x2C14F0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp) = 0x419750;
    i32(frame.sp + 0x14) = 0x419750;
    i32(frame.sp + 0x34) = call(f_003A78A0, 0x2C0C58, 0x419768 /* "s_and_m.m2v" */);
    i32(frame.sp + 0x2C) = 3;
    i32(frame.sp + 0x30) = 0x419768 /* "s_and_m.m2v" */;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x48) = 1;
    i32(frame.sp + 0x44) = 0x2C1540;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x40) = 0;
    i32(frame.sp + 0x58) = 0x2C1540;
    i32(frame.sp + 0x5C) = 4;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x54) = 0;
    i32(frame.sp + 0x74) = 0x1B;
    i32(frame.sp + 0x68) = 6;
    i32(frame.sp + 0x6C) = 0x2C1560;
    i32(frame.sp + 0x70) = -1;
    i32(frame.sp + 0x28) = 0x419778 /* "movie" */;
    i32(frame.sp + 0x7C) = 8;
    i32(frame.sp + 0x80) = 0x29FB78;
    i32(frame.sp + 0x84) = 2;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x78) = 0x419750;
    i32(frame.sp + 0x64) = 0x419750;
    i32(frame.sp + 0x3C) = 0x419780 /* "single" */;
    i32(frame.sp + 0x50) = 0x419788 /* "multi" */;
    uint64_t v62 = u64(0x4A83C0);
    int32_t v63 = i32(0x4A83C8);
    u64(frame.sp + 0x8C) = u64(0x4A83B8);
    u64(frame.sp + 0x94) = v62;
    i32(frame.sp + 0x9C) = v63;
    call(f_003A5FD0, 0x2C0D5C, frame.sp + 0xC0, 0, 0x14);
    i32(frame.sp + 0xC4) = frame.sp;
    i32(frame.sp + 0xC0) = 0x419790 /* "s_and_m.lyt" */;
    u64(frame.sp + 0xA0) = u64(frame.sp + 0xC0);
    u64(frame.sp + 0xA8) = u64(frame.sp + 0xC8);
    i32(frame.sp + 0xB0) = i32(frame.sp + 0xD0);
    for (;;) {
        call(f_00335288, 0x2C0DA0, -1);
        int32_t v79 = frame.sp + 0xA0;
        if (i32(0x3D7C24) != 0) {
            call(f_002A0B10, 0x2C0DB4);
            v79 = frame.sp + 0xA0;
        }
        int32_t v86 = call(f_00270C10, 0x2C0DC8, v79, -999, -999, 1);
        i32(0x3D7C24) = ~v86 != 0;
        if (v86 == 1) {
            int32_t v113 = i32(0x3C4190);
            i32(0x3C4190) = v113 | 1;
            i32(frame.sp + 0xE0) = v113 & 1;
            int32_t v116 = call(f_00119428, 0x2C0E54, 0);
            call(f_00128CB0, 0x2C0E60, v116, 0);
            call(f_002C1338, 0x2C0E68);
            call(f_002A2C98, 0x2C0E70);
            v93 = call(f_002C1870, 0x2C0E7C, frame.sp + 0xE0, 2);
        } else {
            v93 = i32(0x3C4190);
            if (v86 == 4) {
                i32(0x3C4190) = v93 | 1;
                i32(frame.sp + 0xE0) = v93 & 1;
                if (call(f_00335518, 0x2C0DFC) < 2) {
                    call(f_00271D08, 0x2C0E28, 0x4197A0 /* "Insert Controller" */, 0x4197B8 /* "Multiplayer requires at least two controllers!" */);
                    v106 = frame.sp + 0xE0;
                } else {
                    call(f_002A3220, 0x2C0E18);
                    v106 = frame.sp + 0xE0;
                }
                v93 = call(f_002C1870, 0x2C0E34, v106, 2);
            }
        }
        if (v86 == -1) return ret(v93);
    }
}
DECOMP_PORT(002C0BB8, kDiffNoResult)

// MenuDoArcadeOnce
static void decomp_002C0EB0(void) {
    Frame frame(0x1D0);
    uint64_t v69;
    int32_t v70;
    int32_t v77;
    int32_t v90;
    int32_t v113;
    int32_t v118;
    int32_t v124;
    int32_t v133;
    int32_t v146;
    int32_t v148;
    int32_t v170;
    int32_t v181;
    int32_t v184;
    call(f_00335288, 0x2C0EEC, -1);
    i32(frame.sp + 0x28) = 0x2C0B98;
    i32(frame.sp + 0x24) = 8;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x3C) = 0x2C1518;
    i32(frame.sp + 0x40) = 1;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x38) = 8;
    i32(frame.sp + 0x20) = 0x419750;
    i32(frame.sp + 0x34) = 0x419750;
    i32(frame.sp + 0x14) = 0x414148;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x18) = 1;
    i32(frame.sp + 0x54) = call(f_003A78A0, 0x2C0F68, 0x4197E8 /* "mainmenu.m2v" */);
    i32(frame.sp + 0x4C) = 3;
    i32(frame.sp + 0x50) = 0x4197E8 /* "mainmenu.m2v" */;
    i32(frame.sp + 0x58) = 0;
    i32(frame.sp + 0x64) = 0x2C14C0;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x6C) = 0;
    i32(frame.sp + 0x68) = 0;
    i32(frame.sp + 0x78) = 0x2C14C0;
    i32(frame.sp + 0x7C) = 0xA;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x8C) = 0x2C14C0;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x90) = 6;
    i32(frame.sp + 0x94) = 0;
    i32(frame.sp + 0x48) = 0x419778 /* "movie" */;
    i32(frame.sp + 0xA0) = 0x29FB78;
    i32(frame.sp + 0xA4) = 2;
    i32(frame.sp + 0x9C) = 8;
    i32(frame.sp + 0xA8) = 0;
    i32(frame.sp + 0x5C) = 0x4197F8 /* "race" */;
    i32(frame.sp + 0xB0) = 5;
    i32(frame.sp + 0xB4) = frame.sp;
    i32(frame.sp + 0xBC) = 0;
    i32(frame.sp + 0xB8) = 0;
    i32(frame.sp + 0x84) = 0x419810 /* "save" */;
    i32(frame.sp + 0xAC) = 0x419818 /* "fader" */;
    i32(frame.sp + 0x70) = 0x419800 /* "challenge" */;
    i32(frame.sp + 0xC4) = 6;
    i32(frame.sp + 0xC0) = 0x419750;
    i32(frame.sp + 0xC8) = 0x2C1490;
    i32(frame.sp + 0x98) = 0x419750;
    i32(frame.sp + 0xCC) = -1;
    i32(frame.sp + 0xD0) = 0x1B;
    v69 = u64(0x4A83C0);
    v70 = i32(0x4A83C8);
    u64(frame.sp + 0xD4) = u64(0x4A83B8);
    u64(frame.sp + 0xDC) = v69;
    i32(frame.sp + 0xE4) = v70;
    call(f_003A5FD0, 0x2C109C, frame.sp + 0x110, 0, 0x14);
    i32(frame.sp + 0x114) = frame.sp + 0x20;
    v77 = i32(0x3D7C2C);
    i32(frame.sp + 0x110) = 0x419820 /* "arcade.lyt" */;
    u64(frame.sp + 0xF0) = u64(frame.sp + 0x110);
    u64(frame.sp + 0xF8) = u64(frame.sp + 0x118);
    i32(frame.sp + 0x100) = i32(frame.sp + 0x120);
    if (v77 != 0) {
        call(f_002A0B10, 0x2C10E8);
        i32(frame.sp + 0x18) = 0;
    }
    i32(0x3D7C28) = frame.sp;
    v90 = call(f_00270C10, 0x2C1108, frame.sp + 0xF0, -999, -999, 1);
    i32(0x3D7C28) = 0;
    i32(0x3D7C2C) = ~v90 != 0;
    call(f_002A1BB8, 0x2C1128, frame.sp, 2);
    if ((uint32_t)(v90 + 1) < (uint32_t)0x10) {
        if (v90 == -1) {
            v113 = 0;
            return ret(v113);
        }
        if (v90 == 0) {
            call(f_002C0BB8, 0x2C1158);
            v113 = 1;
            return ret(v113);
        }
        if (v90 != 1) {
            if (v90 == 4) {
                v170 = i32(0x3C4190);
                i32(0x3C4190) = v170 | 1;
                i32(frame.sp + 0x130) = v170 & 1;
                call(f_002A3220, 0x2C117C);
                v124 = frame.sp + 0x130;
            } else {
                if (v90 == 5) {
                    call(f_002A1CA8, 0x2C1294, 0);
                    v113 = 1;
                    return ret(v113);
                }
                if (v90 == 6) {
                    call(f_00338C70, 0x2C12A4);
                    v113 = 1;
                    return ret(v113);
                }
                if (v90 == 7) {
                    call(f_00331DF0, 0x2C127C, 0x419830 /* "Player Rating isn't supported.. how'd you get here?" */);
                    call(f_002ABA08, 0x2C1284);
                    v113 = 1;
                    return ret(v113);
                }
                if (v90 == 8) {
                    v148 = i32(0x3C4190);
                    i32(0x3C4190) = v148 | 1;
                    i32(frame.sp + 0x130) = v148 & 1;
                    call(f_002C3088, 0x2C12C8);
                    v124 = frame.sp + 0x130;
                } else {
                    if (v90 == 9) {
                        v133 = i32(0x3C4190);
                        i32(0x3C4190) = v133 | 0x10001;
                        i32(frame.sp + 0x130) = v133 & 1;
                        call(f_002E2EA0, 0x2C1214);
                        call(f_002C1338, 0x2C121C);
                        call(f_002A37D0, 0x2C1224);
                        v146 = i32(0x3C4190);
                        goto L2C1228;
                    }
                    if (v90 == 0xA) {
                        call(f_002C1338, 0x2C11E0);
                        call(f_002A3888, 0x2C11E8);
                        v113 = 1;
                        return ret(v113);
                    }
                    if (v90 != 0xB) {
                        if (v90 == 0xC || v90 == 0xE) goto L2C1304;
                        if (v90 == 0xD) {
                            call(f_002C96C0, 0x2C12E4);
                            v113 = 1;
                            return ret(v113);
                        }
                        call(f_00112298, 0x2C11D0);
                        v113 = 1;
                        return ret(v113);
                    }
                    v118 = i32(0x3C4190);
                    i32(0x3C4190) = v118 | 1;
                    i32(frame.sp + 0x130) = v118 & 1;
                    call(f_00101480, 0x2C1268);
                    v124 = frame.sp + 0x130;
                }
            }
            call(f_002C1870, 0x2C12D4, v124, 2);
            v113 = 1;
            return ret(v113);
        }
        v181 = i32(0x3C4190);
        i32(0x3C4190) = v181 | 1;
        i32(frame.sp + 0x130) = v181 & 1;
        v184 = call(f_00119428, 0x2C11A4, 0);
        call(f_00128CB0, 0x2C11B0, v184, 0);
        call(f_002C1338, 0x2C11B8);
        call(f_002A2C98, 0x2C11C0);
        v146 = i32(0x3C4190);
L2C1228:
        i32(0x3C4190) = v146 & (int32_t)0xFFFEFFFFu;
        call(f_002C1870, 0x2C1244, frame.sp + 0x130, 2);
        v113 = 1;
        return ret(v113);
    }
    call(f_00331DF0, 0x2C1304, 0x419868 /* "Invalid return from MenuDoArcade: %d" */, v90);
L2C1304:
    v113 = 1;
    return ret(v113);
}
DECOMP_PORT(002C0EB0, 0)

// ArcadeUseOnePlayer
static void decomp_002C1338(void) {
    Frame frame(0x20);
    call(f_0013D2B8, 0x2C134C, 1);
    int32_t v8 = call(f_0033C2C8, 0x2C1354);
    int32_t v12 = call(f_00119488, 0x2C135C);
    call(f_0013D448, 0x2C1368, v8, v12);
    int32_t v20 = call(f_0033C2C8, 0x2C1370);
    return tail(frame, f_00335288, v20);
}
DECOMP_PORT(002C1338, kDiffNoResult)

// ArcadeSayNotAvailable
static void decomp_002C1388(void) {
    return tail(f_00271D08, 0x4198D0 /* "Alert" */, 0x4198D8 /* "Not available in this version" */);
}
DECOMP_PORT(002C1388, 0)

// ArcadeCountPads
static void decomp_002C13A0(void) {
    Frame frame(0x20);
    int32_t v8 = call(f_003356D0, 0x2C13B4, 0) != 0;
    int32_t v15 = call(f_003356D0, 0x2C13C0, 1) != 0 ? v8 + 1 : v8;
    int32_t v21 = call(f_003356D0, 0x2C13D0, 2) != 0 ? v15 + 1 : v15;
    int32_t v27 = call(f_003356D0, 0x2C13E0, 3) != 0 ? v21 + 1 : v21;
    if ((call(f_003356D0, 0x2C13F0, 4) != 0 ? v27 + 1 : v27) < 2 && call(f_002CE1A0, 0x2C140C) == 0) return tail(frame, f_00271500, 1);
    return tail(frame, f_00271570, 1);
}
DECOMP_PORT(002C13A0, 0)

// ArcadeCountPadsJump
static void decomp_002C1438(void) {
    return tail(f_002C13A0);
}
DECOMP_PORT(002C1438, 0)

// MenuMoviesStaticInit
static void decomp_002C1440(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2C1454, 0x4A83D0);
    i32(0x4A83BC) = 0x7B;
    i32(0x4A83B0) = 0x7F000000;
    i32(0x4A83B8) = 0;
    i32(0x4A83C8) = 0;
    i32(0x4A83C0) = 0;
    i32(0x4A83C4) = 0;
    return ret(0x4A83B8);
}
DECOMP_PORT(002C1440, 0)

// ArcadeFadeIn
static void decomp_002C1490(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2C14A0);
    i32(i32(0x3D7C28) + 0x18) = 1;
    return ret(1);
}
DECOMP_PORT(002C1490, 0)

// ArcadeFadeOut
static void decomp_002C14C0(void) {
    Frame frame(0x10);
    call(f_002A0B38, 0x2C14D0);
    i32(i32(0x3D7C28) + 0x18) = 0;
    return ret(1);
}
DECOMP_PORT(002C14C0, 0)

// ArcadeKeepRaceIndex
static void decomp_002C14F0(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00271878, 0x2C1500);
    i32(0x3D7C20) = v3;
    return ret(v3);
}
DECOMP_PORT(002C14F0, 0)

// ArcadeKeepMovieIndex
static void decomp_002C1518(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00271878, 0x2C1528);
    i32(0x3D7C1C) = v3;
    return ret(v3);
}
DECOMP_PORT(002C1518, 0)

// MenuMoviesSoundOut
static void decomp_002C1540(void) {
    Frame frame(0x10);
    call(f_002A0B38, 0x2C1550);
    return ret(1);
}
DECOMP_PORT(002C1540, 0)

// MenuMoviesSoundIn
static void decomp_002C1560(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2C1570);
    return ret(1);
}
DECOMP_PORT(002C1560, 0)

// ArcadeIsRunning
static void decomp_002C1580(void) {
    return ret(i32(0x3D7C10));
}
DECOMP_PORT(002C1580, 0)

// MenuDoArcade
static void decomp_002C1590(void) {
    Frame frame(0x20);
    i32(0x3D7C10) = 1;
    for (;;) {
        if (call(f_002C0EB0, 0x2C15B0) == 0) {
            i32(0x3D7C10) = 0;
            i32(0x3D7C14) = 0;
            return ret(0x3D0000);
        }
    }
}
DECOMP_PORT(002C1590, kDiffNoResult)

// ArcadeFaderDraw
static void decomp_002C15D0(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x18);
    if (v11 != 0) {
        v11 = call(f_00294D40, 0x2C1608);
        int32_t v15 = v11;
        if (v15 != 0) {
            Num r17 = f32(v15 + 0x30);
            if (!(0.999f <= r17)) {
                int32_t v29 = i32(self);
                int32_t v31 = i32(self + 4);
                f32(frame.sp + 0x90) = 0.0f;
                f32(frame.sp + 0x94) = 0.0f;
                int32_t v37 = to_int(max(0.0f, min((1.0f - r17) * 255.0f, 255.0f))) << 0x18;
                call(f_002979A8, 0x2C1684, frame.sp + 0x90, frame.sp + 0x94, v29, v31);
                Num r49 = f32(frame.sp + 0x94) - to_float(i32(self + 0xC));
                Num r50 = f32(frame.sp + 0x90) + to_float(i32(self + 8));
                call(f_0034F928, 0x2C16B0, -1, v15);
                call(f_00297298, 0x2C16D0, frame.sp, v37, Num(f32(frame.sp + 0x90)), r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2C16F0, frame.sp + 0x20, v37, r50, r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2C1710, frame.sp + 0x40, v37, Num(f32(frame.sp + 0x90)), Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2C1730, frame.sp + 0x60, v37, r50, Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                int32_t v100 = i32(0x419760);
                u64(frame.sp + 0x80) = u64(0x419758);
                i32(frame.sp + 0x88) = v100;
                call(f_0034DB70, 0x2C176C, frame.sp, kKeep, frame.sp + 0x80, 6);
                v11 = call(f_0034F888, 0x2C1774);
            }
        }
    }
    return ret(v11);
}
DECOMP_PORT(002C15D0, 0)

// FaderDestroy4
static void decomp_002C1798(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x414148;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002C1798, 0)

// MenuMoviesUnusedZero1
static void decomp_002C17B0(void) {
    return ret(0);
}
DECOMP_PORT(002C17B0, 0)

// MenuMoviesUnusedZero2
static void decomp_002C17B8(void) {
    return ret(0);
}
DECOMP_PORT(002C17B8, 0)

// MenuMoviesUnusedZero3
static void decomp_002C17C0(void) {
    return ret(0);
}
DECOMP_PORT(002C17C0, 0)

// MenuMoviesUnusedNothing1
static void decomp_002C17C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C17C8, 0)

// MenuMoviesUnusedNothing2
static void decomp_002C17D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C17D0, 0)

// MenuMoviesUnusedNothing3
static void decomp_002C17D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C17D8, 0)

// MenuMoviesUnusedNothing4
static void decomp_002C17E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C17E0, 0)

// MenuMoviesUnusedNothing5
static void decomp_002C17E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C17E8, 0)

// MenuMoviesUnusedNothing6
static void decomp_002C17F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C17F0, 0)

// MenuMoviesUnusedNothing7
static void decomp_002C17F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C17F8, 0)

// MenuMoviesUnusedNothing8
static void decomp_002C1800(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C1800, 0)

// MenuMoviesUnusedNothing9
static void decomp_002C1808(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C1808, 0)

// MenuMoviesUnusedNothing10
static void decomp_002C1810(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C1810, 0)

// MenuMoviesUnusedNothing11
static void decomp_002C1818(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C1818, 0)

// MenuMoviesUnusedNothing12
static void decomp_002C1820(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C1820, 0)

// MenuMoviesUnusedRedraw1
static void decomp_002C1828(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002C1828, 0)

// MenuMoviesUnusedNothing13
static void decomp_002C1830(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C1830, 0)

// MenuMoviesUnusedNothing14
static void decomp_002C1838(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C1838, 0)

// MenuMoviesUnusedNothing15
static void decomp_002C1840(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C1840, 0)

// PageDestroy15
static void decomp_002C1848(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002C1848, 0)

// ArcadeStaticFlagDestroy
static void decomp_002C1870(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3C4190) = (i32(0x3C4190) & -2) | i32(self);
    if ((b & 1) == 0) return ret(-2);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002C1870, kDiffNoResult)

// MenuMoviesUnusedNothing16
// ArcadeNothing
static void decomp_002C18B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C18B0, 0)
