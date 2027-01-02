// A Career from start to end: which page comes next.
// Names it looks up (settings, widgets, parts): CareerDoEve.
// State: 0x3D9374, 0x3D937C, 0x3D9378, 0x41E752, 0x41E750, 0x41E760, 0x4AAF50, 0x4AAF54, 0x4AAF60, 0x4AAF58.
// Called by: announcer, feats, career_results, roster, eves, paint_shop, announcer_events, ai_skill, race_loop.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#ifndef DECOMP_PARITY_TEST
#include "../career_trace.h"
#endif

extern "C" {
void f_0010A2F8(void), f_00114860(void), f_00119290(void), f_0011F538(void), f_0011F9E8(void), f_0011FEE8(void), f_00120650(void);
void f_00120F58(void), f_00120FB8(void), f_00120FF8(void), f_00125298(void), f_001252F0(void), f_00125558(void), f_0012A220(void);
void f_0012A700(void), f_0012D0C0(void), f_0012EA60(void), f_0012ED60(void), f_0013D2B8(void), f_0013D448(void), f_00210E50(void);
void f_002690E0(void), f_002A3478(void), f_002C1A20(void), f_002C4120(void), f_002C4130(void), f_002D6088(void), f_002DA8D0(void);
void f_002DDB98(void), f_002E0098(void), f_002E0578(void), f_002E0650(void), f_002E0660(void), f_002E06A0(void), f_002E0788(void);
void f_002E0F10(void), f_002E2318(void), f_002E23A8(void), f_002E27F8(void), f_002E2920(void), f_002E2D28(void), f_002E2EA0(void);
void f_002E2EB8(void), f_002E2EC8(void), f_002E2ED8(void), f_002E2F18(void), f_002E2F28(void), f_002E2F58(void), f_002E2F68(void);
void f_002E4468(void), f_002E4540(void), f_002E5038(void), f_002E5088(void), f_002E5098(void), f_002E50C0(void), f_002E50D0(void);
void f_002E52D0(void), f_002E52E0(void), f_002E6098(void), f_002E60C8(void), f_002E6AD0(void), f_002E6AE8(void), f_002E6F88(void);
void f_002E6FF8(void), f_00331E48(void), f_00335988(void), f_0033C2C8(void), f_003696A8(void), f_00369748(void), f_00382418(void);
void f_00382440(void), f_003A5FD0(void), f_003A778C(void);
}

using namespace decomp_lang;

// CareerPlayMovie
static void decomp_002DDB98(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0012EA60, 0x2DDBB8);
    call(f_00331E48, 0x2DDBD8, 0x41E690 /* "Playing movie %s: %d KB free" */, self, (-1 < v9 ? v9 : v9 + 0x3FF) >> 0xA);
    call(f_002690E0, 0x2DDBE0);
    call(f_0012ED60, 0x2DDBE8, 1);
    call(f_00335988, 0x2DDBF0, 0xFA);
    return tail(frame, f_002DA8D0, self);
}
DECOMP_PORT(002DDB98, kDiffNoResult)

// CareerDoEve
static void decomp_002DDC08(void) {
    Frame frame(0x5C80);
    const SetupOwner setup(frame.sp);
    const int32_t self = arg(0);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("CareerDoEve", 0x002DDC08u, "eve_arg=%d", self);
#endif
    int32_t v22;
    int32_t v35;
    int32_t v59;
    int32_t v64;
    Num r74;
    int32_t v82;
    int32_t i;
    int32_t v110;
    int32_t v113;
    int32_t v121;
    int32_t v136;
    int32_t v143;
    int32_t v171;
    int32_t v175;
    int32_t v179;
    int32_t v182;
    int32_t v188;
    int32_t v193;
    int32_t v201;
    int32_t v209;
    int32_t v218;
    int32_t v226;
    int32_t v234;
    int32_t v242;
    call(f_0011F538, 0x2DDC40, 0x41E6B0 /* "CareerDoEve" */);
    i32(0x3D9378) = 1;
    if (call(f_002E2F18, 0x2DDC4C) != 0) {
        v22 = call(f_002E2F28, 0x2DDC5C);
        call(f_002C1A20, 0x2DDC64, v22);
    }
    if (call(f_002E2D28, 0x2DDC6C) == 0) call(f_002E2EA0, 0x2DDC7C);
    v35 = call(f_002E2EC8, 0x2DDC84);
    call(f_002E2318, 0x2DDC8C, v35);
    call(f_00125558, 0x2DDC94, self);
    call(f_00210E50, 0x2DDC9C, frame.sp);
    call(f_002A3478, 0x2DDCA8, frame.sp + 0x3C30);
    v59 = call(f_001252F0, 0x2DDCB4, self, 0);
    v64 = call(f_00125558, 0x2DDCC0, self);
    call(f_003A778C, 0x2DDCD0, frame.sp + 0xC, v64 + 8);
    r74 = f32(v64 + 0x78);
    i32(frame.sp + 0x3C44) = i32(v59 + 8);
    i32(frame.sp + 0x3C3C) = call(f_00125298, 0x2DDCE0, r74);
    v82 = i32(v59);
    f32(frame.sp + 0x3C68) = 0.92f;
    i32(frame.sp + 0x3C70) = v82;
    i32(frame.sp + 0x3C50) = call(f_0010A2F8, 0x2DDD08, i32(frame.sp + 0x3C4C), 0);
    i32(frame.sp + 0x3C6C) = 0;
    call(f_0012A700, 0x2DDD20, frame.sp + 0x3C80, self);
    call(f_0011F9E8, 0x2DDD34, frame.sp, frame.sp + 0x3C80, 0, 0);
    for (;;) {
        if (call(f_00120FB8, 0x2DDD64) == 0) {
            i = 0;
            call(f_00120FF8, 0x2DDD78, frame.sp + 0x4510);
            v110 = frame.sp + 0x4528;
            for (;;) {
                v113 = frame.sp + 0x3C80;
                if (i >= i32(frame.sp + 0x4514)) break;
                v113 = frame.sp + 0x3C80;
                if (call(f_0012A220, 0x2DDDA4, i32(v110), 0) != 0) break;
                v110 += 0x10;
                ++i;
            }
            v121 = 0;
            call(f_0011FEE8, 0x2DDDBC, frame.sp, v113, 0);
            call(f_002E0788, 0x2DDDC8, self, frame.sp + 0x4510);
            if (call(f_002E60C8, 0x2DDDD0) != 0) {
                v121 = 1;
            } else if (call(f_002E6098, 0x2DDDE0) != 0) v121 = 1;
            v136 = 0;
            if (call(f_002E6AE8, 0x2DDDF0) != 0) {
                v136 = 1;
            } else if (call(f_002E6AD0, 0x2DDE00) != 0) v136 = 1;
            if (v121 == 0) {
                v143 = i32(frame.sp + 0x451C);
                if (v136 == 0) call(f_0012D0C0, 0x2DDE24, v143, i32(frame.sp + 0x4520), i32(frame.sp + 0x4524));
                call(f_002E6F88, 0x2DDE2C);
            }
            if (call(f_002E2D28, 0x2DDE34) == 0 && call(f_002E27F8, 0x2DDE44, 2) != 0) {
                call(f_00331E48, 0x2DDE54, 0x41E720 /* "career: player has just beaten career mode!" */);
                call(f_002E4540, 0x2DDE5C, 1);
            }
            call(f_002E23A8, 0x2DDE64);
            i32(0x3D9378) = 0;
            v171 = call(f_002E5098, 0x2DDE6C);
            if (v171 != 0) {
                v175 = call(f_002E5088, 0x2DDE7C);
                v179 = call(f_002E0F10, 0x2DDE84);
                v182 = v175 - 1;
                v171 = v182 < v179;
                if (v171 == 0) {
                    v188 = (v179 - 1 - v182) & 3;
                    if (v179 - 1 < v182) {
                        if (v188 == 0) goto L2DDF28;
                        if (v188 < 3) {
                            if (v188 < 2) {
                                v193 = call(f_002E50D0, 0x2DDECC, v182);
                                v182 = v175 - 2;
                                if (v193 != 0) {
                                    call(f_002DDB98, 0x2DDEDC, v193);
                                    v182 = v175 - 2;
                                }
                            }
                            v201 = call(f_002E50D0, 0x2DDEE8, v182);
                            if (v201 == 0) {
                                --v182;
                            } else {
                                call(f_002DDB98, 0x2DDEF8, v201);
                                --v182;
                            }
                        }
                    }
                    v209 = call(f_002E50D0, 0x2DDF04, v182);
                    if (v209 == 0) {
                        --v182;
                    } else {
                        call(f_002DDB98, 0x2DDF14, v209);
                        --v182;
                    }
                    v171 = v182 < v179;
                    if (v171 != 0) return ret(v171);
L2DDF28:
                    for (;;) {
                        v218 = call(f_002E50D0, 0x2DDF30, v182);
                        if (v218 != 0) call(f_002DDB98, 0x2DDF40, v218);
                        v226 = call(f_002E50D0, 0x2DDF48, v182 - 1);
                        if (v226 != 0) call(f_002DDB98, 0x2DDF58, v226);
                        v234 = call(f_002E50D0, 0x2DDF60, v182 - 2);
                        if (v234 != 0) call(f_002DDB98, 0x2DDF70, v234);
                        v242 = call(f_002E50D0, 0x2DDF78, v182 - 3);
                        if (v242 == 0) {
                            v182 -= 4;
                        } else {
                            call(f_002DDB98, 0x2DDF88, v242);
                            v182 -= 4;
                        }
                        v171 = v182 < v179;
                        if (v171 != 0) break;
                    }
                }
            }
            return ret(v171);
        }
        call(f_00120650, 0x2DDD48, frame.sp, frame.sp + 0x3C80);
        call(f_00114860, 0x2DDD54, frame.sp);
        call(f_00120F58, 0x2DDD5C, frame.sp);
    }
}
DECOMP_PORT(002DDC08, kDiffNoResult)

// CareerStart
static void decomp_002DDFB8(void) {
    Frame frame(0x60);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("CareerStart", 0x002DDFB8u);
#endif
    int32_t v13;
    int32_t v29;
    int32_t v42;
    int32_t v45;
    int32_t v84;
    call(f_002C4130, 0x2DDFC8);
    i32(0x3D9374) = 1;
    call(f_0013D2B8, 0x2DDFDC, 1);
    v13 = call(f_0033C2C8, 0x2DDFE4);
    call(f_0013D448, 0x2DDFF0, v13, 0);
    call(f_002E06A0, 0x2DDFF8);
    if (call(f_002E0660, 0x2DE000) == 0) {
        v29 = frame.sp;
    } else {
        v29 = frame.sp;
        if (i32(0x3D937C) == 0) {
            v29 = frame.sp;
            if (call(f_002E5038, 0x2DE01C) == 0) goto L2DE0B8;
        }
    }
    call(f_003A5FD0, 0x2DE03C, v29, 0, 0x38);
    v42 = i8(0x41E752);
    i16(frame.sp + 4) = i16(0x41E750);
    i8(frame.sp + 6) = v42;
    v45 = i16(0x41E760);
    u64(frame.sp + 0x24) = u64(0x41E758 /* "Zach Zins" */);
    i16(frame.sp + 0x2C) = v45;
    i32(frame.sp) = 0x226;
    call(f_002E0578, 0x2DE084, frame.sp);
    call(f_002D6088, 0x2DE08C);
    call(f_002E52E0, 0x2DE094);
    call(f_002E6FF8, 0x2DE09C);
    call(f_002E50C0, 0x2DE0A4, 1);
    call(f_002E4540, 0x2DE0AC, 0);
    call(f_002E52D0, 0x2DE0B4);
    i32(0x3D937C) = 0;
L2DE0B8:
    call(f_002E4468, 0x2DE0C0);
    call(f_002E0098, 0x2DE0C8);
    call(f_003696A8, 0x2DE0D0);
    call(f_002E2F68, 0x2DE0D8);
    v84 = call(f_002E2920, 0x2DE0E0);
    call(f_002E2ED8, 0x2DE0E8, v84);
    call(f_00382440, 0x2DE0F0);
    return ret(1);
}
DECOMP_PORT(002DDFB8, 0)

// CareerEnd
static void decomp_002DE108(void) {
    Frame frame(0x10);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("CareerEnd", 0x002DE108u);
#endif
    if (call(f_002E5038, 0x2DE118) != 0) call(f_002E0650, 0x2DE128);
    call(f_00382418, 0x2DE130);
    call(f_002E2EB8, 0x2DE138);
    call(f_002E2F58, 0x2DE140);
    call(f_00369748, 0x2DE148);
    i32(0x3D9374) = 0;
    return tail(frame, f_002C4120);
}
DECOMP_PORT(002DE108, kDiffNoResult)

// CareerRunStaticInit
static void decomp_002DE160(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2DE174, 0x4AAF68);
    i32(0x4AAF50) = 0;
    i32(0x4AAF54) = 0x7B;
    i32(0x4AAF60) = 0;
    i32(0x4AAF58) = 0;
    i32(0x4AAF5C) = 0;
    return ret(0x4AAF50);
}
DECOMP_PORT(002DE160, 0)

// CareerRunFlagGet
static void decomp_002DE1A0(void) {
    return ret(i32(0x3D937C));
}
DECOMP_PORT(002DE1A0, 0)

// CareerRunFlagSet
static void decomp_002DE1B0(void) {
    i32(0x3D937C) = 1;
    return ret(1);
}
DECOMP_PORT(002DE1B0, kDiffNoResult)

// CareerAllowsPlace
static void decomp_002DE1C0(void) {
    const int32_t self = arg(0);
    int32_t v4 = 0;
    if (i32(0x3D9374) != 0 && i32(0x3D9378) == 0) v4 = self >= 5;
    return ret(v4);
}
DECOMP_PORT(002DE1C0, 0)

// CareerIsOnOrCheat
static void decomp_002DE1F8(void) {
    if (i32(0x3D9374) == 0) {
        int32_t v3 = i32(0x3C4190);
        if (((v3 & 1) == 0 || (v3 & 0x10000) == 0) && i32(0x3D9370) == 0) return ret(0);
    }
    return ret(1);
}
DECOMP_PORT(002DE1F8, 0)

// CareerRunUnusedZero1
static void decomp_002DE248(void) {
    return ret(0);
}
DECOMP_PORT(002DE248, 0)

// CareerIsOn
static void decomp_002DE250(void) {
    return ret(i32(0x3D9374));
}
DECOMP_PORT(002DE250, 0)
