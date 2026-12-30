// Styles of the menus, and the state a menu draws with.
// Limits: 256 styles at a time; one more stops the game.
// Memory it takes, bytes: "cnode::pool" 36, "UIContext::pool" 36, "UIContextTracker" 8.
// State: 0x3D741C, 0x3D7424, 0x3D7428, 0x3D7418, 0x3D7420, 0x3CD0CC, 0x4A7D20, 0x4A7D28, 0x4A7D30, 0x4A7D38.
// Called by: widgets_scroll, widgets, ui_motion, widgets_more, fonts, backdrops, car_viewer, drawing_flat, widgets_events.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_0012FBC0(void), f_0012FBE0(void), f_0012FCF0(void), f_0020B328(void);
void f_0020B620(void), f_0020B6B8(void), f_0020B870(void), f_00292538(void), f_00293E08(void), f_002946B0(void), f_00294E30(void);
void f_002979A8(void), f_00297BD0(void), f_00298B00(void), f_0029AD68(void), f_0029B0E8(void), f_0029B2C8(void), f_0029B2D0(void);
void f_0029B458(void), f_0029C968(void), f_0029DC10(void), f_0029DC50(void), f_0029DD80(void), f_0029E138(void), f_00331DF0(void);
void f_00331E48(void), f_00347930(void), f_00347948(void), f_00348688(void), f_00349288(void), f_003492A8(void), f_0034A0B0(void);
void f_003A5FD0(void), f_003A74B8(void), f_003A778C(void), f_003A78A0(void), f_003A7C70(void);
}

using namespace decomp_lang;

// StyleDrawOnCanvas
static void decomp_00293218(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v128;
    int32_t v135;
    int32_t v136;
    int32_t v11;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v40;
    int32_t v51;
    int32_t v55;
    int32_t v57;
    int32_t v58;
    int32_t v59;
    int32_t v60;
    int32_t v63;
    int32_t v66;
    int32_t v68;
    int32_t v71;
    int32_t v78;
    int32_t v80;
    int32_t v82;
    int32_t v85;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    int32_t v93;
    int32_t v94;
    int32_t v95;
    int32_t v96;
    int32_t v99;
    int32_t v102;
    int32_t v107;
    int32_t v108;
    int32_t v109;
    int32_t v115;
    int32_t v121;
    v11 = c;
    v24 = 0x4A1CB0;
    v25 = self * 0x60 + 0x4A1CB0;
    v26 = i32(v25 + 0x54);
    v27 = e & 1;
    if (v26 == 0) {
        v40 = i32(v25 + 0x58);
        if (v40 != 0) v24 = call(f_0034A0B0, 0x2932AC, v40);
    } else {
        v28 = call(f_00348688, 0x293274, v26);
        v24 = call(f_00347948, 0x293290, i32(v25 + 0x54), b, v11, (int32_t)((uint32_t)e % (uint32_t)v28), 0);
    }
    if (d != 0) {
        v24 = i32(v25 + 8);
        if (v24 == 0) {
            call(f_00331DF0, 0x2932CC, 0x413520 /* "uiStyle: gxFonts no longer exist! use gFonts and Draw3D" */);
            v51 = call(f_0020B6B8, 0x2932D4, i32(v25 + 4));
            v55 = u8(d);
            v57 = d;
            v58 = 0;
            if (i8(d) == 0) {
                v59 = i32(v25 + 0x38);
                v66 = d;
            } else {
                v59 = i32(v25 + 0x38);
                v60 = v55;
                for (;;) {
                    ++v57;
                    v63 = u8(v57);
                    v58 = (int8_t)v60 == 0xA ? v58 + 1 : v58;
                    v60 = v63;
                    if (v63 == 0) {
                        v66 = d;
                        break;
                    }
                }
            }
            v68 = v58 + 1;
            if ((v59 & 0x10) == 0) {
                v24 = v58 * v51;
                if ((v59 & 0x40) == 0) goto L29335C;
            } else {
                v71 = v58 * v51;
                v24 = (v71 + (int32_t)((uint32_t)v71 >> 0x1F)) >> 1;
            }
            v11 -= v24;
L29335C:
            v78 = v68;
            if (v68 > 0) {
                v80 = v66;
                if ((v78 & 1) == 0) {
L2933D4:
                    for (;;) {
                        v99 = call(f_003A74B8, 0x2933DC, v80, 0xA);
                        v102 = v99 - v66;
                        if (v99 == 0) v102 = call(f_003A78A0, 0x2933EC, v66);
                        if (v27 == 0) {
                            v107 = i32(v25 + 0x44);
                        } else {
                            v107 = i32(v25 + 0x4C);
                        }
                        v108 = b + v107;
                        if (v27 == 0) {
                            v109 = i32(v25 + 0x48);
                        } else {
                            v109 = i32(v25 + 0x50);
                        }
                        v115 = v11 + v51;
                        call(f_0020B620, 0x29342C, i32(v25 + 4), 0, i32(v25 + 0x38), v108, v11 + v109, v66, v102);
                        v121 = call(f_003A74B8, 0x293438, v66, 0xA);
                        v66 = v121 != 0 ? v121 + 1 : 0;
                        v128 = call(f_003A74B8, 0x293450, v66, 0xA);
                        v85 = v128 - v66;
                        if (v128 == 0) v85 = call(f_003A78A0, 0x293460, v66);
                        if (v27 == 0) {
                            v135 = i32(v25 + 0x44);
                        } else {
                            v135 = i32(v25 + 0x4C);
                        }
                        v91 = b + v135;
                        if (v27 == 0) {
                            v136 = i32(v25 + 0x48);
                        } else {
                            v136 = i32(v25 + 0x50);
                        }
                        v93 = v115 + v136;
                        v94 = i32(v25 + 4);
                        v95 = v66;
                        v96 = i32(v25 + 0x38);
                        v11 = v115 + v51;
                        v78 -= 2;
                        break;
                    }
                } else {
                    v82 = call(f_003A74B8, 0x293378, v80, 0xA);
                    v85 = v82 - v66;
                    if (v82 == 0) v85 = call(f_003A78A0, 0x293388, v66);
                    if (v27 == 0) {
                        v90 = i32(v25 + 0x44);
                    } else {
                        v90 = i32(v25 + 0x4C);
                    }
                    v91 = b + v90;
                    if (v27 == 0) {
                        v92 = i32(v25 + 0x48);
                    } else {
                        v92 = i32(v25 + 0x50);
                    }
                    v93 = v11 + v92;
                    v94 = i32(v25 + 4);
                    v95 = v66;
                    v96 = i32(v25 + 0x38);
                    v11 += v51;
                    --v78;
                }
                call(f_0020B620, 0x2934A8, v94, 0, v96, v91, v93, v95, v85);
                v24 = call(f_003A74B8, 0x2934B4, v66, 0xA);
                v66 = v24 != 0 ? v24 + 1 : 0;
                if (v78 != 0) {
                    v80 = v66;
                    goto L2933D4;
                }
            }
        }
    }
    return ret(v24);
}
DECOMP_PORT(00293218, 0)

// StyleDrawText
static void decomp_002934F0(void) {
    Frame frame(0x510);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v256;
    int32_t v262;
    int32_t v264;
    int32_t v265;
    int32_t v14;
    int32_t v17;
    int32_t v279;
    int32_t v280;
    int32_t v283;
    Num r287;
    int32_t v292;
    int32_t v37;
    Num r49;
    Num r50;
    int32_t v51;
    int32_t v61;
    int32_t v318;
    int32_t v320;
    int32_t v65;
    int32_t v72;
    Num r327;
    Num r331;
    Num r80;
    Num r337;
    int32_t v339;
    int32_t v85;
    int32_t v88;
    Num r93;
    Num r101;
    Num r112;
    Num r113;
    Num r116;
    Num r374;
    Num r375;
    Num r120;
    Num r379;
    Num r124;
    Num r381;
    Num r382;
    int32_t v127;
    int32_t v384;
    Num r391;
    Num r395;
    Num r401;
    int32_t v149;
    Num r156;
    Num r162;
    int32_t v419;
    Num r170;
    Num r175;
    Num r177;
    Num r186;
    Num r188;
    int32_t v198;
    int32_t v202;
    int32_t v204;
    int32_t v205;
    int32_t v206;
    int32_t v207;
    int32_t v210;
    int32_t v213;
    int32_t v218;
    int32_t v221;
    int32_t v228;
    int32_t v229;
    int32_t v231;
    int32_t v234;
    int32_t v247;
    int32_t v249;
    int32_t v253;
    v14 = c;
    v17 = g;
    i32(frame.sp + 0x420) = b;
    i32(frame.sp + 0x424) = h & 1;
    v37 = self * 0x60 + 0x4A1CB0;
    if (i32(v37 + 0x58) == 0) {
        v65 = i32(frame.sp + 0x420);
        if (i32(v37 + 0x5C) == 0) {
            v61 = i32(frame.sp + 0x424);
            if (v61 != 0) {
                call(f_002979A8, 0x293704, frame.sp + 0x410, frame.sp + 0x414, v65, v14);
                v149 = i32(v37 + 0x38);
                if ((v149 & 0x10) == 0) {
                    r162 = f32(frame.sp + 0x414);
                    if ((v149 & 0x40) == 0) {
                        r156 = to_float(f);
                    } else {
                        r156 = to_float(f);
                        f32(frame.sp + 0x414) = r162 + r156;
                    }
                } else {
                    r156 = to_float(f);
                    f32(frame.sp + 0x414) = f32(frame.sp + 0x414) + to_float((f + (int32_t)((uint32_t)f >> 0x1F)) >> 1);
                }
                if ((v149 & 4) == 0) {
                    if ((v149 & 2) == 0) {
                        r170 = to_float(e);
                        goto L2937F0;
                    }
                    r170 = to_float(e);
                    r175 = f32(frame.sp + 0x410);
                    r177 = f32(i32(0x3CD0CC) + 0x3C) + r170;
                } else {
                    r170 = to_float(e);
                    r175 = f32(frame.sp + 0x410);
                    r177 = (f32(i32(0x3CD0CC) + 0x3C) + r170) * 0.5f;
                }
                f32(frame.sp + 0x410) = r175 - r177;
L2937F0:
                r186 = f32(frame.sp + 0x410);
                r188 = f32(frame.sp + 0x414);
                v61 = call(f_00297BD0, 0x29381C, i32(v37 + h * 4 + 0x20), r186, r188, Num(r186 + r170), Num(r188 - r156), Num(to_float(d)));
            }
        } else {
            call(f_002979A8, 0x2935DC, frame.sp + 0x408, frame.sp + 0x40C, v65, v14);
            v72 = i32(v37 + 0x38);
            if ((v72 & 0x10) == 0) {
                v88 = v72 & 4;
                if ((v72 & 0x40) == 0) goto L293640;
                r93 = call_f(f_0029DC50, 0x29362C, i32(v37 + 0x5C), 0);
                v85 = i32(v37 + 0x38);
                f32(frame.sp + 0x40C) = f32(frame.sp + 0x40C) + r93;
            } else {
                r80 = call_f(f_0029DC50, 0x2935F8, i32(v37 + 0x5C), 0);
                v85 = i32(v37 + 0x38);
                f32(frame.sp + 0x40C) = f32(frame.sp + 0x40C) + r80 * 0.5f;
            }
            v88 = v85 & 4;
L293640:
            if (v88 != 0) {
                r101 = call_f(f_0029DD80, 0x293654, i32(v37 + 0x5C), 0);
                f32(frame.sp + 0x408) = f32(frame.sp + 0x408) - (f32(i32(0x3CD0CC) + 0x3C) + r101) * 0.5f;
            }
            r112 = f32(frame.sp + 0x408);
            r113 = f32(frame.sp + 0x40C);
            r116 = call_f(f_0029DD80, 0x293694, i32(v37 + 0x5C), 0);
            r120 = f32(i32(0x3CD0CC) + 0x3C);
            r124 = call_f(f_0029DC50, 0x2936AC, i32(v37 + 0x5C), 0);
            v127 = call(f_0029DC10, 0x2936B8, i32(v37 + 0x5C));
            v61 = call(f_0029E138, 0x2936E4, i32(v37 + 0x5C), (int32_t)((uint32_t)h % (uint32_t)v127), -1, r112, r113, Num(0.0f), Num(r116 + r120), r124);
        }
    } else {
        call(f_002979A8, 0x293588, frame.sp + 0x400, frame.sp + 0x404, i32(frame.sp + 0x420), v14);
        r49 = f32(frame.sp + 0x400);
        r50 = f32(frame.sp + 0x404);
        v51 = call(f_0034A0B0, 0x293598, i32(v37 + 0x58));
        v61 = call(f_003492A8, 0x2935B4, i32(v37 + 0x58), (int32_t)((uint32_t)h % (uint32_t)v51), r49, r50, Num(0.0f));
    }
    if (v17 != 0) {
        v198 = i32(v37 + 8);
        if (v198 != 0) {
            i32(frame.sp + 0x428) = call(f_0029B2C8, 0x293838, v198);
            v202 = v17;
            v204 = 0;
            v205 = u8(v17);
            if (i8(v17) == 0) {
                v206 = i32(v37 + 0x38);
                v213 = v204 + 1;
            } else {
                v206 = i32(v37 + 0x38);
                v207 = v205;
                for (;;) {
                    ++v202;
                    v210 = u8(v202);
                    v204 = (int8_t)v207 == 0xA ? v204 + 1 : v204;
                    v207 = v210;
                    if (v210 == 0) {
                        v213 = v204 + 1;
                        break;
                    }
                }
            }
            i32(frame.sp + 0x42C) = v213;
            if ((v206 & 0x10) == 0) {
                v61 = v206 & 0x40;
                v221 = i32(frame.sp + 0x428);
                if (v61 == 0) goto L2938C4;
                v61 = v204 * v221;
            } else {
                v218 = v204 * i32(frame.sp + 0x428);
                v61 = (v218 + (int32_t)((uint32_t)v218 >> 0x1F)) >> 1;
            }
            v14 -= v61;
L2938C4:
            i32(frame.sp + 0x430) = 0;
            if (i32(frame.sp + 0x42C) > 0) {
                i32(frame.sp + 0x438) = frame.sp + 0x418;
                i32(frame.sp + 0x43C) = frame.sp + 0x41C;
                v228 = h * 4;
                i32(frame.sp + 0x434) = v37 + 0xC;
                v229 = v17;
                for (;;) {
                    v231 = call(f_003A74B8, 0x2938F8, v229, 0xA);
                    v234 = v231 - v17;
                    if (v231 == 0) v234 = call(f_003A78A0, 0x293908, v17);
                    call(f_003A7C70, 0x29391C, frame.sp, v17, v234);
                    i8(frame.sp + v234) = 0;
                    v247 = i32(frame.sp + 0x420);
                    if (i32(frame.sp + 0x424) == 0) {
                        v249 = i32(frame.sp + 0x420) + i32(v37 + 0x44);
                    } else {
                        v249 = v247 + i32(v37 + 0x4C);
                    }
                    if (i32(frame.sp + 0x424) == 0) {
                        v253 = i32(v37 + 0x48);
                    } else {
                        v253 = i32(v37 + 0x50);
                    }
                    v256 = 0;
                    call(f_002979A8, 0x29396C, i32(frame.sp + 0x438), i32(frame.sp + 0x43C), v249, v14 + v253);
                    v262 = i32(v37 + 0x38);
                    v264 = v262 & 1;
                    v265 = i32(i32(frame.sp + 0x434) + v228);
                    v279 = (v262 & 0x40) | ((v262 & 0x20) | ((v262 & 0x10) | ((v262 & 8) | ((v262 & 2) | ((v262 & 4) != 0 ? v264 | 4 : v264)))));
                    if (i32(frame.sp + 0x424) == 0) {
                        v280 = i32(v37 + 0x3C);
                    } else {
                        v280 = i32(v37 + 0x40);
                    }
                    v283 = v280 < 2;
                    if (v280 != 1) {
                        if (v283 != 0) {
                            r287 = f32(v37 + 0x34);
                        } else if (v280 == 2) {
                            i32(frame.sp + 0x510) = 1;
                            r287 = f32(v37 + 0x34);
                        } else {
                            v256 = 1;
                            if (v280 == 4) goto L293B54;
                            r287 = f32(v37 + 0x34);
                        }
                        v292 = i32(frame.sp + 0x510);
                        if (r287 <= 1.0f) {
                            if (v292 != 0) call(f_0029AD68, 0x293A54, frame.sp, i32(v37 + 8), (int32_t)0xFF000000u, v279, Num(f32(frame.sp + 0x418) + 2.0f), Num(f32(frame.sp + 0x41C) - 2.0f), Num(0.0f));
                            call(f_0029AD68, 0x293A74, frame.sp, i32(v37 + 8), v265, v279, Num(f32(frame.sp + 0x418)), Num(f32(frame.sp + 0x41C)), Num(0.0f));
                            v318 = v17;
                            goto L293C40;
                        }
                        v320 = call(f_0029B2C8, 0x293A84, i32(v37 + 8));
                        r327 = f32(v37 + 0x34) / to_float(v320);
                        if (e >= 7) {
                            r331 = to_float(e - 6);
                            r337 = call_f(f_0029B2D0, 0x293AC0, i32(v37 + 8), frame.sp, Num(1.0f)) * r327;
                            v339 = i32(frame.sp + 0x510);
                            if (!(r331 < r337)) goto L293AE0;
                            r327 *= r331 / r337;
                        }
                        v339 = i32(frame.sp + 0x510);
L293AE0:
                        if (v339 != 0) call(f_0029B0E8, 0x293B20, frame.sp, i32(v37 + 8), (int32_t)0xFF000000u, v279, Num(f32(frame.sp + 0x418) + 2.0f), Num(f32(frame.sp + 0x41C) - 2.0f), r327, Num(0.0f), Num(1.0f));
                        call(f_0029B0E8, 0x293B4C, frame.sp, i32(v37 + 8), v265, v279, Num(f32(frame.sp + 0x418)), Num(f32(frame.sp + 0x41C)), r327, Num(0.0f), Num(1.0f));
                        v318 = v17;
                        goto L293C40;
                    }
L293B54:
                    if (i32(frame.sp + 0x424) == 0) {
                        r374 = 0.0f;
                        r375 = f32(v37 + 0x34);
                        if ((h & 4) != 0) r374 = -1.0f;
                    } else {
                        r374 = 1.0f;
                        r375 = f32(v37 + 0x34);
                    }
                    r379 = f32(frame.sp + 0x418);
                    r381 = f32(frame.sp + 0x41C);
                    if (!(r375 < 1.0f)) {
                        v384 = call(f_0029B2C8, 0x293BB0, i32(v37 + 8));
                        r391 = f32(v37 + 0x34) / to_float(v384);
                        if (e >= 7) {
                            r395 = to_float(e - 6);
                            r401 = call_f(f_0029B2D0, 0x293BEC, i32(v37 + 8), frame.sp, Num(1.0f)) * r391;
                            r382 = r391;
                            if (!(r395 < r401)) goto L293C0C;
                            r391 *= r395 / r401;
                        }
                        r382 = r391;
                    } else {
                        r382 = 1.0f;
                    }
L293C0C:
                    call(f_0029B458, 0x293C3C, frame.sp, i32(v37 + 8), v279, v256, i32(i32(frame.sp + 0x434) + v228), r379, r381, Num(0.0f), r374, r382);
                    v318 = v17;
L293C40:
                    v419 = call(f_003A74B8, 0x293C48, v318, 0xA);
                    i32(frame.sp + 0x430) = i32(frame.sp + 0x430) + 1;
                    v14 += i32(frame.sp + 0x428);
                    v17 = v419 != 0 ? v419 + 1 : 0;
                    v61 = i32(frame.sp + 0x430) < i32(frame.sp + 0x42C);
                    v229 = v17;
                    if (v61 == 0) break;
                }
            }
        }
    }
    return ret(v61);
}
DECOMP_PORT(002934F0, 0)

// StyleStaticInit
static void decomp_00293CC8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x293CDC, 0x4A1CA8);
    i32(0x4A1C94) = 0x7B;
    i32(0x4A1C88) = 0x7F000000;
    i32(0x4A1C90) = 0;
    i32(0x4A1CA0) = 0;
    i32(0x4A1C98) = 0;
    i32(0x4A1C9C) = 0;
    return ret(0x4A1C90);
}
DECOMP_PORT(00293CC8, 0)

// TextWrapFixedWidth
static void decomp_00293D18(void) {
    Frame frame(0x430);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v35;
    int32_t v7;
    int32_t v15;
    int32_t v16;
    int32_t v19;
    int32_t v21;
    int32_t v27;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    v7 = c;
    call(f_003A778C, 0x293D3C, v7, d);
    v15 = i8(v7);
    v16 = v15;
    if (v15 != 0) {
        for (;;) {
            v19 = v7;
            v21 = v19 + 1;
            if (v16 << 0x18 != 0) {
                if (b < (v21 - v19) * 8) {
                    v15 = i8(v19);
                    goto L293DCC;
                }
                v27 = (v21 - v19) * 8;
                v29 = i8(v21);
                for (;;) {
                    v30 = u8(v21);
                    if (v29 != 0x20 && v29 != 0) {
                        v31 = v30 << 0x18;
                    } else {
                        v19 = v21;
                        v31 = v30 << 0x18;
                    }
                    if (v31 >> 0x18 == 0xA) {
                        v19 = v21;
                        break;
                    }
                    ++v21;
                    v27 += 8;
                    if (i8(v21 - 1) == 0 || b < v27) break;
                    v29 = i8(v21);
                }
            }
            v15 = i8(v19);
L293DCC:
            v35 = u8(v19);
            if (v15 == 0x20) {
                i8(v19) = 0xA;
                v35 = 0xA;
            }
            v7 = v19 + 1;
            if (v35 == 0) break;
            v15 = i8(v19 + 1);
            v16 = u8(v19 + 1);
            if (v15 == 0) break;
        }
    }
    return ret(v15);
}
DECOMP_PORT(00293D18, 0)

// StyleTextSize
static void decomp_00293E08(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v49;
    int32_t v63;
    int32_t v54;
    int32_t v58;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    v29 = 0;
    v30 = self * 0x60 + 0x4A1CB0;
    v31 = call(f_003A5FD0, 0x293E68, frame.sp, 0, 2);
    v35 = i32(v30 + 0x44);
    v36 = i32(v30 + 0x48);
    if (i8(b) != 0) {
        if (c <= 0) {
            i32(d) = v35;
            goto L293F38;
        }
        v37 = b;
        v38 = i8(v37);
        v31 = 0xA;
        for (;;) {
            v39 = u8(v37);
            if (v38 == v31) {
                v54 = i32(v30 + 8);
                if (v54 == 0) {
                    v58 = i32(v30 + 4);
                    if (v58 == 0) {
                        v35 = i32(v30 + 0x44);
                        goto L293F14;
                    }
                    v36 += call(f_0020B6B8, 0x293F0C, v58);
                } else {
                    v36 += call(f_0029B2C8, 0x293EF4, v54);
                }
                v35 = i32(v30 + 0x44);
            } else {
                v40 = i32(v30 + 8);
                i8(frame.sp) = v39;
                if (v40 == 0) {
                    v49 = i32(v30 + 4);
                    if (v49 == 0) {
                        ++v29;
                        goto L293F18;
                    }
                    v35 += call(f_0020B870, 0x293ED8, v49, frame.sp);
                } else {
                    v35 += to_int(call_f(f_0029B2D0, 0x293EB4, v40, frame.sp, Num(1.0f)));
                }
            }
L293F14:
            ++v29;
L293F18:
            v37 = b + v29;
            v38 = i8(v37);
            v31 = v29 < c;
            if (v38 == 0) break;
            v63 = v31 != 0;
            v31 = 0xA;
            if (v63 == 0) break;
        }
    }
    i32(d) = v35;
L293F38:
    i32(e) = v36;
    return ret(v31);
}
DECOMP_PORT(00293E08, kDiffNoResult)

// StyleBestSize
static void decomp_00293F68(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v15 = 0;
    int32_t v17 = -1;
    int32_t v22 = 0;
    int32_t v23 = self;
    for (;;) {
        int32_t v24 = b;
        for (;;) {
            call(f_00293E08, 0x293FCC, v23, v24, v22, frame.sp, frame.sp + 4);
            int32_t v33 = i32(frame.sp) - c;
            int32_t v34 = i32(frame.sp + 4) - d;
            if (v33 < 0) v33 = 0 - v33;
            if (v34 < 0) v34 = 0 - v34;
            int32_t v35 = v33 + v34;
            if (v17 >= 0 && v35 >= v17) {
                ++v22;
            } else {
                v17 = v35;
                v15 = v22;
                ++v22;
            }
            v23 = self;
            if (v22 == 0) break;
            v24 = b;
            if (i8(v22 + b - 1) == 0) return ret(v15);
        }
    }
}
DECOMP_PORT(00293F68, 0)

// StyleGet
static void decomp_00294058(void) {
    const int32_t self = arg(0);
    if ((uint32_t)self >= (uint32_t)0x100) return ret(0);
    return ret(i32(self * 0x60 + 0x4A1CB0));
}
DECOMP_PORT(00294058, 0)

// StyleFree
static void decomp_00294088(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v20;
    int32_t v24;
    int32_t v28;
    int32_t v37;
    int32_t v11 = self * 0x60 + 0x4A1CB0;
    int32_t v12 = i32(v11 + 4);
    if (v12 == 0) {
        v16 = i32(v11 + 8);
    } else {
        call(f_0020B328, 0x2940BC, v12);
        v16 = i32(v11 + 8);
    }
    if (v16 == 0) {
        v20 = i32(v11 + 0x54);
    } else {
        call(f_00298B00, 0x2940D0, v16);
        v20 = i32(v11 + 0x54);
    }
    if (v20 == 0) {
        v24 = i32(v11 + 0x58);
    } else {
        call(f_00347930, 0x2940E4, v20);
        v24 = i32(v11 + 0x58);
    }
    if (v24 == 0) {
        v28 = i32(v11 + 0x5C);
    } else {
        call(f_00349288, 0x2940F8, v24);
        v28 = i32(v11 + 0x5C);
    }
    if (v28 != 0) call(f_0029C968, 0x29410C, v28);
    int32_t v33 = 0x4A7CB0;
    int32_t v36 = v11;
    if (((v11 | 0x4A7CB0) & 7) == 0) {
        v37 = v33 + 0x60;
        for (;;) {
            uint64_t v43 = u64(v33 + 8);
            uint64_t v44 = u64(v33 + 0x10);
            uint64_t v45 = u64(v33 + 0x18);
            u64(v36) = u64(v33);
            u64(v36 + 8) = v43;
            u64(v36 + 0x10) = v44;
            u64(v36 + 0x18) = v45;
            v33 += 0x20;
            v36 += 0x20;
            if (v33 == v37) {
                i32(v11) = 0;
                break;
            }
        }
    } else {
        v37 = v33 + 0x60;
        for (;;) {
            uint64_t v39 = u64(v33 + 8);
            uint64_t v40 = u64(v33 + 0x10);
            uint64_t v41 = u64(v33 + 0x18);
            u64(v36) = u64(v33);
            u64(v36 + 8) = v39;
            u64(v36 + 0x10) = v40;
            u64(v36 + 0x18) = v41;
            v33 += 0x20;
            v36 += 0x20;
            if (v33 == v37) {
                i32(v11) = 0;
                break;
            }
        }
    }
    return ret(v37);
}
DECOMP_PORT(00294088, kDiffNoResult)

// StyleAdd
static void decomp_002941D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v17;
    int32_t v4 = 0x4A1CB0;
    int32_t v6 = 0;
    for (;;) {
        if (i32(v4) == 0) {
            call(f_00292538, 0x294208, v6, self);
            v15 = v6;
            break;
        }
        v17 = v6 + 1;
        if (i32(v4 + 0x60) != 0) {
            v17 = v6 + 2;
            if (i32(v4 + 0xC0) != 0) {
                v17 = v6 + 3;
                if (i32(v4 + 0x120) != 0) {
                    v17 = v6 + 4;
                    if (i32(v4 + 0x180) != 0) {
                        v17 = v6 + 5;
                        if (i32(v4 + 0x1E0) != 0) {
                            v17 = v6 + 6;
                            if (i32(v4 + 0x240) != 0) {
                                v17 = v6 + 7;
                                if (i32(v4 + 0x2A0) != 0) {
                                    v6 += 8;
                                    v4 += 0x300;
                                    if (v6 < 0x100) continue;
                                    call(f_00331DF0, 0x294290, 0x4134F8 /* "UIStyle: too many styles" */);
                                    v15 = -1;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        call(f_00292538, 0x29426C, v17, self);
        v15 = v17;
        break;
    }
    return ret(v15);
}
DECOMP_PORT(002941D0, 0)

// StylesEnd
static void decomp_002942A8(void) {
    Frame frame(0x40);
    int32_t v58;
    int32_t v7 = 0x4A1CB0;
    int32_t v9 = 0;
    for (;;) {
        if (i32(v7) != 0) call(f_00331DF0, 0x2942E4, 0x4134B0 /* "UIStyle %d still in use" */, v9);
        int32_t v17 = v9 + 1;
        if (i32(v7 + 0x60) != 0) call(f_00331DF0, 0x2942F8, 0x4134B0 /* "UIStyle %d still in use" */, v17);
        int32_t v23 = v9 + 2;
        if (i32(v7 + 0xC0) != 0) call(f_00331DF0, 0x29430C, 0x4134B0 /* "UIStyle %d still in use" */, v23);
        int32_t v29 = v9 + 3;
        if (i32(v7 + 0x120) != 0) call(f_00331DF0, 0x294320, 0x4134B0 /* "UIStyle %d still in use" */, v29);
        int32_t v35 = v9 + 4;
        if (i32(v7 + 0x180) != 0) call(f_00331DF0, 0x294334, 0x4134B0 /* "UIStyle %d still in use" */, v35);
        int32_t v41 = v9 + 5;
        if (i32(v7 + 0x1E0) != 0) call(f_00331DF0, 0x294348, 0x4134B0 /* "UIStyle %d still in use" */, v41);
        int32_t v47 = v9 + 6;
        if (i32(v7 + 0x240) != 0) call(f_00331DF0, 0x29435C, 0x4134B0 /* "UIStyle %d still in use" */, v47);
        int32_t v53 = v9 + 7;
        if (i32(v7 + 0x2A0) != 0) call(f_00331DF0, 0x294370, 0x4134B0 /* "UIStyle %d still in use" */, v53);
        v9 += 8;
        v58 = v9 < 0x100;
        v7 += 0x300;
        if (v58 == 0) return ret(v58);
    }
}
DECOMP_PORT(002942A8, kDiffNoResult)

// StylesBegin
static void decomp_00294398(void) {
    Frame frame(0x20);
    int32_t v37;
    call(f_003A5FD0, 0x2943BC, 0x4A7CB0, 0, 0x60);
    i32(0x4A7CE8) = 9;
    int32_t v17 = 0;
    int32_t v20 = 0;
    for (;;) {
        int32_t v21 = 0x4A7CB0;
        int32_t v22 = v20 + 0x4A1CB0;
        int32_t v26 = v17 + 1;
        if (((v22 | 0x4A7CB0) & 7) == 0) {
            int32_t v32 = v21 + 0x60;
            for (;;) {
                uint64_t v34 = u64(v21 + 8);
                uint64_t v35 = u64(v21 + 0x10);
                uint64_t v36 = u64(v21 + 0x18);
                u64(v22) = u64(v21);
                u64(v22 + 8) = v34;
                u64(v22 + 0x10) = v35;
                u64(v22 + 0x18) = v36;
                v21 += 0x20;
                v22 += 0x20;
                if (v21 == v32) {
                    v17 = v26;
                    break;
                }
            }
        } else {
            int32_t v27 = v21 + 0x60;
            for (;;) {
                uint64_t v29 = u64(v21 + 8);
                uint64_t v30 = u64(v21 + 0x10);
                uint64_t v31 = u64(v21 + 0x18);
                u64(v22) = u64(v21);
                u64(v22 + 8) = v29;
                u64(v22 + 0x10) = v30;
                u64(v22 + 0x18) = v31;
                v21 += 0x20;
                v22 += 0x20;
                if (v21 == v27) {
                    v17 = v26;
                    break;
                }
            }
        }
        v37 = v17 < 0x100;
        if (v37 == 0) return ret(v37);
        v20 = v17 * 0x60;
    }
}
DECOMP_PORT(00294398, kDiffNoResult)

// ContextNodePush
static void decomp_002944B0(void) {
    Frame frame(0x40);
    if (ui_context::nodes_in_use() == 0) {
        int32_t v13 = call(f_0012E870, 0x2944E8, 0x24, 0x413568 /* "cnode::pool" */);
        ui_context::node_pool() = call(f_0012FCF0, 0x2944FC, v13, 0x413568 /* "cnode::pool" */, 0x20, 8);
    }
    int32_t v24 = call(f_0012FBE0, 0x294510, ui_context::node_pool());
    int32_t v28 = ui_context::nodes_in_use();
    if (v24 != 0) ui_context::nodes_in_use() = v28 + 1;
    return tail(frame, f_0012FBC0, ui_context::node_pool(), v24);
}
DECOMP_PORT(002944B0, 0)

// UiContextPush
static void decomp_00294540(void) {
    Frame frame(0x40);
    if (ui_context::in_use() == 0) {
        int32_t v13 = call(f_0012E870, 0x294578, 0x24, 0x413580 /* "UIContext::pool" */);
        ui_context::pool() = call(f_0012FCF0, 0x29458C, v13, 0x413580 /* "UIContext::pool" */, 0x20, 0x38);
    }
    int32_t v24 = call(f_0012FBE0, 0x2945A0, ui_context::pool());
    int32_t v28 = ui_context::in_use();
    if (v24 != 0) ui_context::in_use() = v28 + 1;
    return tail(frame, f_0012FBC0, ui_context::pool(), v24);
}
DECOMP_PORT(00294540, 0)

// UiContextEnd
static void decomp_002945D0(void) {
    Frame frame(0x40);
    int32_t v19;
    int32_t v28;
    if (i32(ui_context::stack() + 4) != 0) {
        call(f_00331E48, 0x294600, 0x413600 /* "UIcontext: Some contexts not popped.  Freeing memory now." */);
        if (call(f_00294E30, 0x294608) == 0) {
            v19 = ui_context::stack();
            v28 = ui_context::node_pool();
        } else {
            v19 = ui_context::stack();
            for (;;) {
                call(f_002946B0, 0x294620, i32(v19 + 4));
                int32_t v24 = call(f_00294E30, 0x294628);
                v19 = ui_context::stack();
                if (v24 == 0) {
                    v28 = ui_context::node_pool();
                    break;
                }
            }
        }
        call(f_0012FBC0, 0x29464C, v28, i32(v19 + 4));
        int32_t v33 = ui_context::nodes_in_use();
        ui_context::nodes_in_use() = v33 - 1;
        if (v33 == 1) {
            int32_t v35 = ui_context::node_pool();
            if (v35 == 0) {
                ui_context::node_pool() = 0;
            } else {
                call_at(i32(i32(v35 + 0x20) + 8), 0x294678, v35, 3);
                ui_context::node_pool() = 0;
            }
        }
        int32_t v43 = ui_context::stack();
        i32(v43) = 0;
        i32(v43 + 4) = 0;
    }
    int32_t v45 = call(f_0012DC30, 0x294690, ui_context::stack());
    ui_context::stack() = 0;
    return ret(v45);
}
DECOMP_PORT(002945D0, kDiffNoResult)

// ContextNodeRemove
static void decomp_002946B0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6;
    int32_t v7;
    int32_t v10;
    int32_t v11;
    int32_t v14;
    int32_t v16;
    int32_t v18;
    int32_t v19;
    int32_t v26;
    int32_t v27;
    v6 = ui_context::stack();
    v7 = i32(v6);
    if (v7 != 0) {
        v10 = i32(v6 + 4);
        if (v7 != v10) {
            v11 = i32(v7 + 4);
            if (v11 == v10) {
                v18 = v7;
            } else {
                for (;;) {
                    v14 = v11;
                    v16 = i32(v14 + 4);
                    v11 = v16;
                    if (v16 == i32(ui_context::stack() + 4)) {
                        v18 = v14;
                        break;
                    }
                }
            }
            v19 = ui_context::stack();
            if (v18 == 0) goto L294734;
            i32(v18 + 4) = 0;
            i32(v19 + 4) = v18;
            goto L294748;
        }
    }
    v19 = ui_context::stack();
L294734:
    i32(v19) = 0;
    i32(v19 + 4) = 0;
L294748:
    call(f_0012FBC0, 0x294750, ui_context::node_pool(), self);
    v26 = ui_context::nodes_in_use() - 1;
    ui_context::nodes_in_use() = v26;
    if (v26 == 0) {
        v27 = ui_context::node_pool();
        if (v27 == 0) {
            ui_context::node_pool() = 0;
        } else {
            v26 = call_at(i32(i32(v27 + 0x20) + 8), 0x29477C, v27, 3);
            ui_context::node_pool() = 0;
        }
    }
    return ret(v26);
}
DECOMP_PORT(002946B0, 0)

// UiContextPop
static void decomp_00294798(void) {
    return tail(f_002946B0, i32(ui_context::stack() + 4));
}
DECOMP_PORT(00294798, 0)

// UiContextPushPlain
static void decomp_002947A8(void) {
    Frame frame(0x80);
    i32(frame.sp + 4) = 0;
    f32(frame.sp) = 1.0f;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = 1.0f;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    f32(frame.sp + 0x20) = 1.0f;
    i32(frame.sp + 0x24) = 0;
    int32_t v11 = ui_context::in_use();
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x28) = 0;
    if (v11 == 0) {
        int32_t v17 = call(f_0012E870, 0x294820, 0x24, 0x413580 /* "UIContext::pool" */);
        ui_context::pool() = call(f_0012FCF0, 0x294834, v17, 0x413580 /* "UIContext::pool" */, 0x20, 0x38);
    }
    int32_t v28 = call(f_0012FBE0, 0x294848, ui_context::pool());
    int32_t v32 = ui_context::in_use();
    if (v28 != 0) ui_context::in_use() = v32 + 1;
    uint64_t v35 = u64(frame.sp + 8);
    uint64_t v36 = u64(frame.sp + 0x10);
    uint64_t v37 = u64(frame.sp + 0x18);
    u64(v28) = u64(frame.sp);
    u64(v28 + 8) = v35;
    u64(v28 + 0x10) = v36;
    u64(v28 + 0x18) = v37;
    uint64_t v39 = u64(frame.sp + 0x28);
    u64(v28 + 0x20) = u64(frame.sp + 0x20);
    u64(v28 + 0x28) = v39;
    f32(v28 + 0x34) = 1.0f;
    f32(v28 + 0x30) = 1.0f;
    return ret(v28);
}
DECOMP_PORT(002947A8, 0)

// UiContextMultiply
static void decomp_002948E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    f32(self + 0x30) = f32(b + 0x30) * f32(c + 0x30);
    f32(self + 0x34) = f32(b + 0x34) * f32(c + 0x34);
    if (self != b && self != c) {
        f32(self) = f32(c) * f32(b) + f32(c + 0xC) * f32(b + 4) + f32(c + 0x18) * f32(b + 8);
        f32(self + 0xC) = f32(c) * f32(b + 0xC) + f32(c + 0xC) * f32(b + 0x10) + f32(c + 0x18) * f32(b + 0x14);
        f32(self + 0x18) = f32(c) * f32(b + 0x18) + f32(c + 0xC) * f32(b + 0x1C) + f32(c + 0x18) * f32(b + 0x20);
        f32(self + 4) = f32(c + 4) * f32(b) + f32(c + 0x10) * f32(b + 4) + f32(c + 0x1C) * f32(b + 8);
        f32(self + 0x10) = f32(c + 4) * f32(b + 0xC) + f32(c + 0x10) * f32(b + 0x10) + f32(c + 0x1C) * f32(b + 0x14);
        f32(self + 0x1C) = f32(c + 4) * f32(b + 0x18) + f32(c + 0x10) * f32(b + 0x1C) + f32(c + 0x1C) * f32(b + 0x20);
        f32(self + 8) = f32(c + 8) * f32(b) + f32(c + 0x14) * f32(b + 4) + f32(c + 0x20) * f32(b + 8);
        f32(self + 0x14) = f32(c + 8) * f32(b + 0xC) + f32(c + 0x14) * f32(b + 0x10) + f32(c + 0x20) * f32(b + 0x14);
        f32(self + 0x20) = f32(c + 8) * f32(b + 0x18) + f32(c + 0x14) * f32(b + 0x1C) + f32(c + 0x20) * f32(b + 0x20);
    } else {
        Num r91 = f32(c + 0xC);
        Num r92 = f32(c + 0x18);
        Num r93 = f32(c);
        Num r94 = f32(b);
        Num r95 = f32(b + 4);
        Num r96 = f32(b + 8);
        Num r97 = f32(b + 0xC);
        Num r101 = f32(b + 0x10);
        Num r102 = f32(b + 0x14);
        Num r103 = f32(b + 0x18);
        Num r107 = f32(b + 0x1C);
        Num r108 = f32(b + 0x20);
        Num r112 = f32(c + 4);
        Num r113 = f32(c + 0x10);
        Num r114 = f32(c + 0x1C);
        Num r115 = f32(c + 8);
        Num r119 = f32(c + 0x14);
        Num r123 = f32(c + 0x20);
        f32(self) = r93 * r94 + r91 * r95 + r92 * r96;
        f32(self + 0xC) = r93 * r97 + r91 * r101 + r92 * r102;
        f32(self + 0x18) = r93 * r103 + r91 * r107 + r92 * r108;
        f32(self + 4) = r112 * r94 + r113 * r95 + r114 * r96;
        f32(self + 0x10) = r112 * r97 + r113 * r101 + r114 * r102;
        f32(self + 0x1C) = r112 * r103 + r113 * r107 + r114 * r108;
        f32(self + 8) = r115 * r94 + r119 * r95 + r123 * r96;
        f32(self + 0x14) = r115 * r97 + r119 * r101 + r123 * r102;
        f32(self + 0x20) = r115 * r103 + r119 * r107 + r123 * r108;
    }
    f32(self + 0x24) = f32(b + 0x24) + f32(c + 0x24);
    f32(self + 0x28) = f32(b + 0x28) + f32(c + 0x28);
    f32(self + 0x2C) = f32(b + 0x2C) + f32(c + 0x2C);
    return ret(c + 0x24);
}
DECOMP_PORT(002948E8, kDiffNoResult)

// UiContextStaticInit
static void decomp_00294B98(void) {
    Frame frame(0x10);
    call(f_00119290, 0x294BAC, 0x4A7D18);
    i32(0x4A7D10) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(00294B98, 0)

// UiContextFree
static void decomp_00294BC8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x294BE4, ui_context::pool(), self);
    int32_t v13 = ui_context::in_use() - 1;
    ui_context::in_use() = v13;
    if (v13 == 0) {
        int32_t v14 = ui_context::pool();
        if (v14 == 0) {
            ui_context::pool() = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x294C14, v14, 3);
            ui_context::pool() = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00294BC8, 0)

// UiContextPushFaded
static void decomp_00294C28(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    if (ui_context::in_use() == 0) {
        int32_t v19 = call(f_0012E870, 0x294C70, 0x24, 0x413580 /* "UIContext::pool" */);
        ui_context::pool() = call(f_0012FCF0, 0x294C84, v19, 0x413580 /* "UIContext::pool" */, 0x20, 0x38);
    }
    int32_t v30 = call(f_0012FBE0, 0x294C98, ui_context::pool());
    int32_t v34 = ui_context::in_use();
    if (v30 != 0) ui_context::in_use() = v34 + 1;
    uint64_t v37 = u64(self + 8);
    uint64_t v38 = u64(self + 0x10);
    uint64_t v39 = u64(self + 0x18);
    u64(v30) = u64(self);
    u64(v30 + 8) = v37;
    u64(v30 + 0x10) = v38;
    u64(v30 + 0x18) = v39;
    uint64_t v41 = u64(self + 0x28);
    u64(v30 + 0x20) = u64(self + 0x20);
    u64(v30 + 0x28) = v41;
    f32(v30 + 0x30) = x0;
    f32(v30 + 0x34) = 1.0f;
    return ret(v30);
}
DECOMP_PORT(00294C28, 0)

// UiContextGet
static void decomp_00294D40(void) {
    int32_t v2 = i32(ui_context::stack() + 4);
    if (v2 == 0) return ret(0);
    return ret(i32(v2));
}
DECOMP_PORT(00294D40, 0)

// UiContextPushCopy
static void decomp_00294D68(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    if (ui_context::nodes_in_use() == 0) {
        int32_t v16 = call(f_0012E870, 0x294DA8, 0x24, 0x413568 /* "cnode::pool" */);
        ui_context::node_pool() = call(f_0012FCF0, 0x294DBC, v16, 0x413568 /* "cnode::pool" */, 0x20, 8);
    }
    int32_t v27 = call(f_0012FBE0, 0x294DD0, ui_context::node_pool());
    int32_t v31 = ui_context::nodes_in_use();
    if (v27 != 0) ui_context::nodes_in_use() = v31 + 1;
    i32(v27 + 4) = 0;
    int32_t v34 = ui_context::stack();
    i32(v27) = self;
    int32_t v35 = i32(v34 + 4);
    if (v35 != 0) {
        i32(v35 + 4) = v27;
        i32(v34 + 4) = v27;
    } else {
        i32(v34 + 4) = v27;
        i32(v34) = v27;
    }
    return ret(v34);
}
DECOMP_PORT(00294D68, kDiffNoResult)

// ContextListFirst
static void decomp_00294E30(void) {
    int32_t v1 = ui_context::stack();
    int32_t v2 = i32(v1);
    if (v2 != 0) {
        int32_t v3 = i32(v1 + 4);
        if (v2 != v3) {
            int32_t v4 = i32(v2 + 4);
            if (v4 != v3) {
                for (;;) {
                    v2 = v4;
                    int32_t v6 = i32(v2 + 4);
                    v4 = v6;
                    if (v6 == v3) break;
                }
            }
            return ret(v2);
        }
    }
    return ret(0);
}
DECOMP_PORT(00294E30, 0)

// UIContextBegin
static void decomp_00294E88(void) {
    Frame frame(0x20);
    if (ui_context::stack() != 0) call(f_00331DF0, 0x294EAC, 0x413590 /* "UIContextBegin called twice! UIContextBegin called twice! se" */);
    int32_t v14 = call(f_0012E870, 0x294EBC, 8, 0x4135E8 /* "UIContextTracker" */);
    ui_context::stack() = v14;
    i32(v14 + 4) = 0;
    i32(v14) = 0;
    return ret(v14);
}
DECOMP_PORT(00294E88, kDiffNoResult)

// UiContextPoolEnd
static void decomp_00294ED8(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = ui_context::pool();
    ui_context::in_use() = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x294F08, v6, 3);
    ui_context::pool() = 0;
    return ret(v2);
}
DECOMP_PORT(00294ED8, 0)

// UiContextDelete
static void decomp_00294F20(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x294F3C, ui_context::pool(), self);
    int32_t v13 = ui_context::in_use() - 1;
    ui_context::in_use() = v13;
    if (v13 == 0) {
        int32_t v14 = ui_context::pool();
        if (v14 == 0) {
            ui_context::pool() = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x294F6C, v14, 3);
            ui_context::pool() = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00294F20, kDiffNoResult)

// UiContextNew
static void decomp_00294F80(void) {
    Frame frame(0x40);
    if (ui_context::in_use() == 0) {
        int32_t v13 = call(f_0012E870, 0x294FB8, 0x24, 0x413580 /* "UIContext::pool" */);
        ui_context::pool() = call(f_0012FCF0, 0x294FCC, v13, 0x413580 /* "UIContext::pool" */, 0x20, 0x38);
    }
    int32_t v24 = call(f_0012FBE0, 0x294FE0, ui_context::pool());
    int32_t v28 = ui_context::in_use();
    if (v24 != 0) ui_context::in_use() = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(00294F80, 0)

// ContextNodePoolEnd
static void decomp_00295010(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = ui_context::node_pool();
    ui_context::nodes_in_use() = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x295040, v6, 3);
    ui_context::node_pool() = 0;
    return ret(v2);
}
DECOMP_PORT(00295010, 0)

// ContextNodeDelete
static void decomp_00295058(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x295074, ui_context::node_pool(), self);
    int32_t v13 = ui_context::nodes_in_use() - 1;
    ui_context::nodes_in_use() = v13;
    if (v13 == 0) {
        int32_t v14 = ui_context::node_pool();
        if (v14 == 0) {
            ui_context::node_pool() = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x2950A4, v14, 3);
            ui_context::node_pool() = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00295058, 0)

// ContextNodeNew
static void decomp_002950B8(void) {
    Frame frame(0x40);
    if (ui_context::nodes_in_use() == 0) {
        int32_t v13 = call(f_0012E870, 0x2950F0, 0x24, 0x413568 /* "cnode::pool" */);
        ui_context::node_pool() = call(f_0012FCF0, 0x295104, v13, 0x413568 /* "cnode::pool" */, 0x20, 8);
    }
    int32_t v24 = call(f_0012FBE0, 0x295118, ui_context::node_pool());
    int32_t v28 = ui_context::nodes_in_use();
    if (v24 != 0) ui_context::nodes_in_use() = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(002950B8, 0)

// UiMatrixKeep
static void decomp_00295148(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    uint64_t v12 = u64(self + 8);
    uint64_t v13 = u64(self + 0x10);
    u64(0x4A7D20) = u64(self);
    u64(0x4A7D28) = v12;
    u64(0x4A7D30) = v13;
    uint64_t v15 = u64(self + 0x20);
    uint64_t v16 = u64(self + 0x28);
    u64(0x4A7D38) = u64(self + 0x18);
    u64(0x4A7D40) = v15;
    u64(0x4A7D48) = v16;
    i32(0x4A7D50) = -1;
    i32(0x4A7D54) = i32(self + 0x34);
    i32(0x4A7D58) = i32(self + 0x38);
    call(f_003A778C, 0x2951EC, 0x4A7D5C, self + 0x3C);
    int32_t v25 = i32(self + 0x80);
    f32(0x4A7D9C) = f32(self + 0x7C);
    i32(0x4A7DA0) = v25;
    int32_t v27 = i32(self + 0x84);
    f32(0x4A7DAC) = f32(self + 0x8C);
    int32_t v28 = i32(self + 0x9C);
    Num r29 = f32(self + 0x90);
    i32(0x4A7DA4) = v27;
    f32(0x4A7DB0) = r29;
    i32(0x4A7DBC) = v28;
    int32_t v31 = i32(self + 0x88);
    f32(0x4A7DB4) = f32(self + 0x94);
    int32_t v32 = i32(self + 0xA0);
    Num r33 = f32(self + 0x98);
    i32(0x4A7DA8) = v31;
    f32(0x4A7DB8) = r33;
    i32(0x4A7DC0) = v32;
    f32(0x4A7DC4) = f32(self + 0xA4);
    f32(0x4A7DC8) = f32(self + 0xA8);
    f32(0x4A7DCC) = f32(self + 0xAC);
    f32(0x4A7DD0) = f32(self + 0xB0);
    f32(0x4A7DD4) = f32(self + 0xB4);
    return ret(v31);
}
DECOMP_PORT(00295148, kDiffNoResult)

// UiMatrixGet
static void decomp_00295278(void) {
    const int32_t self = arg(0);
    uint64_t v3 = u64(0x4A7D28);
    uint64_t v4 = u64(0x4A7D30);
    u64(self) = u64(0x4A7D20);
    u64(self + 8) = v3;
    u64(self + 0x10) = v4;
    uint64_t v7 = u64(0x4A7D40);
    uint64_t v8 = u64(0x4A7D48);
    u64(self + 0x18) = u64(0x4A7D38);
    u64(self + 0x20) = v7;
    u64(self + 0x28) = v8;
    int32_t v11 = i32(0x4A7D54);
    f32(self + 0x7C) = f32(0x4A7D9C);
    i32(self + 0x34) = v11;
    int32_t v13 = i32(0x4A7D58);
    f32(self + 0x8C) = f32(0x4A7DAC);
    i32(self + 0x38) = v13;
    int32_t v15 = i32(0x4A7DA0);
    f32(self + 0x90) = f32(0x4A7DB0);
    i32(self + 0x80) = v15;
    int32_t v17 = i32(0x4A7DA4);
    f32(self + 0x94) = f32(0x4A7DB4);
    int32_t v18 = i32(0x4A7DBC);
    Num r19 = f32(0x4A7DB8);
    i32(self + 0x84) = v17;
    f32(self + 0x98) = r19;
    i32(self + 0x9C) = v18;
    int32_t v21 = i32(0x4A7DA8);
    f32(self + 0xA4) = f32(0x4A7DC4);
    int32_t v22 = i32(0x4A7DC0);
    Num r23 = f32(0x4A7DC8);
    i32(self + 0x88) = v21;
    f32(self + 0xA8) = r23;
    i32(self + 0xA0) = v22;
    f32(self + 0xAC) = f32(0x4A7DCC);
    f32(self + 0xB0) = f32(0x4A7DD0);
    f32(self + 0xB4) = f32(0x4A7DD4);
    return ret(0x4A7D20);
}
DECOMP_PORT(00295278, kDiffNoResult)
