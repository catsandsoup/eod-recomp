// Cheats and what they unlock.
// Unlocks a car, a feat, money or everything (MenuDoHack).
// Names it looks up (settings, widgets, parts): unknown, foo, dtrack_end, pss.
// State: 0x3D7AF4, 0x4A8290, 0x4A8294, 0x4A82A0, 0x4A8298, 0x4A829C, 0x417848.
// Called by: menu_main, race_loop, menu_title.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00112270(void), f_00112948(void), f_00112D10(void), f_00112D48(void), f_00114860(void), f_00119290(void), f_0011F1E8(void);
void f_0011F538(void), f_00125298(void), f_001252F0(void), f_00125558(void), f_00125590(void), f_0012A550(void), f_0012A608(void);
void f_0012A700(void), f_0012AEE8(void), f_0012CAB8(void), f_0012CAF8(void), f_0012CF98(void), f_0012F4F0(void), f_0013D2B8(void);
void f_0013D2C0(void), f_0013D2D0(void), f_0013D448(void), f_00190518(void), f_002051F8(void), f_00205218(void), f_002052A8(void);
void f_00210E50(void), f_0026A6B8(void), f_0026A6F0(void), f_002C18B8(void), f_002CBC18(void), f_002CD418(void), f_002DA8C8(void);
void f_002DA8D0(void), f_002E0098(void), f_002E0660(void), f_002E06A0(void), f_002E0970(void), f_002E09C8(void), f_002E0F10(void);
void f_002E1D98(void), f_0032ED90(void), f_00331DF0(void), f_00331E48(void), f_003A7068(void), f_003A738C(void), f_003A778C(void);
}

using namespace decomp_lang;

// CheatExecuteMasterUnlock
static void decomp_002B6DB8(void) {
    Frame frame(0x10);
    call(f_0012CF98, 0x2B6DC8);
    call(f_00205218, 0x2B6DD0);
    call(f_002CD418, 0x2B6DD8);
    call(f_002E06A0, 0x2B6DE0);
    call(f_002E09C8, 0x2B6DE8);
    call(f_002E0098, 0x2B6DF0);
    return tail(frame, f_002CBC18);
}
DECOMP_PORT(002B6DB8, 0)

// CheatCareerUnlock
static void decomp_002B6E00(void) {
    Frame frame(0x20);
    call(f_002E06A0, 0x2B6E10);
    if (call(f_002E0660, 0x2B6E18) == 0) {
        call(f_00331E48, 0x2B6E5C, 0x417630 /* "mhack: Please start a career before using the career unlock " */);
    } else {
        int32_t v12 = call(f_002E0F10, 0x2B6E28);
        int32_t v18 = call(f_002E1D98, 0x2B6E38);
        call(f_002E0970, 0x2B6E44, 1 < v12 - 0xA ? v12 - 0xA : 1, v18 + 0x2710);
        call(f_002E09C8, 0x2B6E4C);
    }
    return tail(frame, f_002E0098);
}
DECOMP_PORT(002B6E00, 0)

// CheatUnlockAllDrivers
static void decomp_002B6E70(void) {
    const int32_t self = arg(0);
    return tail(f_0012CAB8, self);
}
DECOMP_PORT(002B6E70, 0)

// CheatFeatComplete
static void decomp_002B6E78(void) {
    const int32_t self = arg(0);
    return tail(f_002051F8, self);
}
DECOMP_PORT(002B6E78, 0)

// CheatsUnusedNothing1
static void decomp_002B6E80(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(002B6E80, 0)

// CheatsStaticInit
static void decomp_002B6E90(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2B6EA4, 0x4A8288));
}
DECOMP_PORT(002B6E90, 0)

// MenuDoHack
static void decomp_002B6EB0(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    int32_t v3 = (uint32_t)self < (uint32_t)0x21;
    if (v3 != 0) {
        int32_t v16 = self * 0x24 + 0x3D7650;
        int32_t v20 = call_at(i32(v16 + 4), 0x2B6EF4, frame.sp, i32(v16 + 8));
        call(f_00331E48, 0x2B6F00, 0x417788 /* "MenuDoHack: %s" */, v20);
        v3 = call_at(i32(v16), 0x2B6F0C, i32(v16 + 8));
    }
    return ret(v3);
}
DECOMP_PORT(002B6EB0, kDiffNoResult)

// CheatGet
static void decomp_002B6F20(void) {
    const int32_t self = arg(0);
    if (self >= 0 && self < 0x21) return ret(self * 0x24 + 0x3D765C);
    return ret(0);
}
DECOMP_PORT(002B6F20, 0)

// CheatCount
static void decomp_002B6F50(void) {
    return ret(0x21);
}
DECOMP_PORT(002B6F50, 0)

// CheatButtonsAsText
static void decomp_002B6F58(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t b = arg(1);
    int32_t v13;
    int32_t v14;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    uint64_t v20;
    uint64_t v21;
    uint64_t v22;
    int32_t v23;
    uint64_t v25;
    uint64_t v26;
    uint64_t v27;
    uint64_t v29;
    int32_t v31;
    int32_t v42;
    i8(self) = 0;
    if (u16(b) != 0) {
        v13 = 0x417720;
        for (;;) {
            v14 = u16(b);
            v16 = frame.sp;
            if ((v13 & 7) == 0) {
                v17 = b + 2;
                v23 = v13 + 0x40;
                for (;;) {
                    v25 = u64(v13 + 8);
                    v26 = u64(v13 + 0x10);
                    v27 = u64(v13 + 0x18);
                    u64(v16) = u64(v13);
                    u64(v16 + 8) = v25;
                    u64(v16 + 0x10) = v26;
                    u64(v16 + 0x18) = v27;
                    v13 += 0x20;
                    v16 += 0x20;
                    if (v13 == v23) break;
                }
            } else {
                v17 = b + 2;
                v18 = v13 + 0x40;
                for (;;) {
                    v20 = u64(v13 + 8);
                    v21 = u64(v13 + 0x10);
                    v22 = u64(v13 + 0x18);
                    u64(v16) = u64(v13);
                    u64(v16 + 8) = v20;
                    u64(v16 + 0x10) = v21;
                    u64(v16 + 0x18) = v22;
                    v13 += 0x20;
                    v16 += 0x20;
                    if (v13 == v18) break;
                }
            }
            v29 = u64(v13 + 8);
            u64(v16) = u64(v13);
            u64(v16 + 8) = v29;
            v31 = 0;
            if (v14 != u16(frame.sp)) {
                v31 = 8;
                if (v14 != u16(frame.sp + 8)) {
                    v31 = 0x10;
                    if (v14 != u16(frame.sp + 0x10)) {
                        v31 = 0x18;
                        if (v14 != u16(frame.sp + 0x18)) {
                            v31 = 0x20;
                            if (v14 != u16(frame.sp + 0x20)) {
                                v31 = 0x28;
                                if (v14 != u16(frame.sp + 0x28)) {
                                    v31 = 0x30;
                                    if (v14 != u16(frame.sp + 0x30)) {
                                        v31 = 0x38;
                                        if (v14 != u16(frame.sp + 0x38)) {
                                            v31 = 0x40;
                                            if (v14 != u16(frame.sp + 0x40)) {
                                                v31 = 0x48;
                                                if (v14 != u16(frame.sp + 0x48)) {
                                                    v42 = 0x417770 /* "unknown" */;
                                                    goto L2B70F0;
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
            v42 = i32(frame.sp + v31 + 4);
L2B70F0:
            call(f_003A738C, 0x2B70F8, self, v42);
            call(f_003A738C, 0x2B7104, self, 0x417778);
            b = v17;
            v13 = 0x417720;
            if (u16(b) == 0) break;
        }
    }
    return ret(self);
}
DECOMP_PORT(002B6F58, 0)

// CheatButtonName
static void decomp_002B7138(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v3 = 0x417720;
    int32_t v5 = self & 0xFFFF;
    int32_t v7 = frame.sp;
    for (;;) {
        uint64_t v15 = u64(v3 + 8);
        uint64_t v16 = u64(v3 + 0x10);
        uint64_t v17 = u64(v3 + 0x18);
        u64(v7) = u64(v3);
        u64(v7 + 8) = v15;
        u64(v7 + 0x10) = v16;
        u64(v7 + 0x18) = v17;
        v3 += 0x20;
        v7 += 0x20;
        if (v3 == 0x417760) {
            uint64_t v19 = u64(v3 + 8);
            u64(v7) = u64(v3);
            u64(v7 + 8) = v19;
            int32_t v21 = 0;
            if (v5 != u16(frame.sp)) {
                v21 = 8;
                if (v5 != u16(frame.sp + 8)) {
                    v21 = 0x10;
                    if (v5 != u16(frame.sp + 0x10)) {
                        v21 = 0x18;
                        if (v5 != u16(frame.sp + 0x18)) {
                            v21 = 0x20;
                            if (v5 != u16(frame.sp + 0x20)) {
                                v21 = 0x28;
                                if (v5 != u16(frame.sp + 0x28)) {
                                    v21 = 0x30;
                                    if (v5 != u16(frame.sp + 0x30)) {
                                        v21 = 0x38;
                                        if (v5 != u16(frame.sp + 0x38)) {
                                            v21 = 0x40;
                                            if (v5 != u16(frame.sp + 0x40)) {
                                                v21 = 0x48;
                                                if (v5 != u16(frame.sp + 0x48)) {
                                                    v32 = 0x417770 /* "unknown" */;
                                                    return ret(v32);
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
            v32 = i32(frame.sp + v21 + 4);
            return ret(v32);
        }
    }
}
DECOMP_PORT(002B7138, 0)

// CheatFeatText
static void decomp_002B72A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v21;
    if (b >= 8) {
        v21 = 0x4176C0 /* "invalid feat" */;
    } else {
        int32_t v12 = call(f_002052A8, 0x2B72D4, b);
        call(f_003A7068, 0x2B72E4, self, 0x4176B8 /* "feat %s" */, v12);
        v21 = self;
    }
    return ret(v21);
}
DECOMP_PORT(002B72A8, 0)

// CheatUnlockText
static void decomp_002B7308(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    int32_t v8 = call(f_0012CAF8, 0x2B7320, b);
    if (v8 == 0) {
        v19 = 0x4176A0 /* "invalid unlockable" */;
    } else {
        call(f_003A7068, 0x2B733C, self, 0x417690 /* "unlock %s %s" */, i32(v8), i32(v8 + 4));
        v19 = self;
    }
    return ret(v19);
}
DECOMP_PORT(002B7308, 0)

// CheatMoneyText
static void decomp_002B7360(void) {
    return ret(0x417678 /* "give player money" */);
}
DECOMP_PORT(002B7360, 0)

// CheatEverythingText
static void decomp_002B7370(void) {
    return ret(0x417618 /* "unlock everything" */);
}
DECOMP_PORT(002B7370, 0)

// AttractRaceSetup
static void decomp_002B7380(void) {
    Frame frame(0x4690);
    const SetupOwner setup(frame.sp);
    int32_t v58;
    int32_t v10 = call(f_00125590, 0x2B73AC);
    int32_t roll = call(f_0012F4F0, 0x2B73B8, 2, v10);
    int32_t v20 = call(f_00125558, 0x2B73C4, roll);
    int32_t roll2 = call(f_0012F4F0, 0x2B73D8, 2, i32(v20 + 0x70));
    int32_t v33 = call(f_001252F0, 0x2B73E4, roll, roll2);
    call(f_0013D2B8, 0x2B73F0, 1);
    call(f_0013D448, 0x2B73FC, 0, 0);
    for (;;) {
        int32_t v49 = call(f_0012A550, 0x2B7410);
        int32_t roll3 = call(f_0012F4F0, 0x2B741C, 2, v49);
        v58 = call(f_0012A608, 0x2B7424, roll3);
        if (i32(v58 + 0x48) < 0x33) {
            call(f_0013D2C0, 0x2B7444, i32(v58 + 4), 0);
            call(f_002C18B8, 0x2B744C, i32(v33));
            call(f_0032ED90, 0x2B7454);
            call(f_0026A6F0, 0x2B745C);
            call(f_00210E50, 0x2B7464, frame.sp);
            call(f_003A778C, 0x2B7470, frame.sp + 0xC, v20 + 8);
            int32_t v90 = call(f_00125298, 0x2B7478, Num(f32(v20 + 0x78)));
            i32(frame.sp + 0x3C58) = 4;
            i32(frame.sp + 0x3C3C) = v90;
            i32(frame.sp + 0x3C5C) = 0x5F;
            i32(frame.sp + 0x3C50) = 3;
            i32(frame.sp + 0x3C48) = 1;
            i32(frame.sp + 0x3C34) = 1;
            i32(frame.sp + 0x3C38) = 0;
            int32_t v101 = i32(v33);
            i32(frame.sp + 0x3C64) = 1;
            f32(frame.sp + 0x3C60) = 1.0f;
            i32(frame.sp + 0x3C70) = v101;
            call(f_0012A700, 0x2B74C8, frame.sp + 0x3D80, roll);
            call(f_0012AEE8, 0x2B74D8, frame.sp + 0x3C80, i32(v33), frame.sp + 0x3D80);
            call(f_00112270, 0x2B74E0, frame.sp);
            call(f_00112D48, 0x2B74EC, frame.sp, frame.sp + 0x3C80);
            call(f_00114860, 0x2B74F8, frame.sp);
            call(f_00112D10, 0x2B7500, frame.sp);
            call(f_00112948, 0x2B7508, frame.sp);
            call(f_0013D2D0, 0x2B7510, 0);
            call(f_0011F538, 0x2B7520, 0x417858 /* "foo" */);
            call(f_0011F1E8, 0x2B7540, 0x417860 /* "dtrack_end" */, 1, 1, Num(12538.0f));
            return ret(call(f_0026A6B8, 0x2B7548));
        }
    }
}
DECOMP_PORT(002B7380, 0)

// CheatsStaticInit2
static void decomp_002B7570(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2B7584, 0x4A82A8);
    i32(0x4A8290) = 0;
    i32(0x4A8294) = 0x7B;
    i32(0x4A82A0) = 0;
    i32(0x4A8298) = 0;
    i32(0x4A829C) = 0;
    return ret(0x4A8290);
}
DECOMP_PORT(002B7570, 0)

// AttractMoviePlay
static void decomp_002B75B0(void) {
    Frame frame(0x60);
    i32(0x3D7AF4) = 1;
    call(f_003A7068, 0x2B75E0, frame.sp, 0x4177B8 /* "attract.%s" */, 0x4177A0 /* "pss" */);
    call(f_002DA8C8, 0x2B75E8);
    call(f_002DA8D0, 0x2B75F0, frame.sp);
    int32_t v23 = call(f_002DA8C8, 0x2B75F8);
    i32(0x3D7AF4) = 0;
    return ret(v23);
}
DECOMP_PORT(002B75B0, kDiffNoResult)

// AttractMovieWasPlayed
static void decomp_002B7610(void) {
    return ret(i32(0x3D7AF4));
}
DECOMP_PORT(002B7610, 0)

// AttractRaceGone
static void decomp_002B7620(void) {
    Frame frame(0x20);
    call(f_00331DF0, 0x2B7634, 0x4177C8 /* "mattract: Sorry this type of attract mode no longer function" */);
    call(f_0032ED90, 0x2B763C);
    uint64_t v14 = u64(0x417850 /* "(xA" */);
    u64(frame.sp) = u64(0x417848);
    u64(frame.sp + 8) = v14;
    call(f_00190518, 0x2B766C, 1);
    call(f_0013D448, 0x2B7678, 0, 0);
    return ret(call(f_00190518, 0x2B7680, 0));
}
DECOMP_PORT(002B7620, 0)
