// Lens flares of the sun and of lamps (flare.val).
// Files: flare.val, burst.tex.
// Names it looks up (settings, widgets, parts): radius, alpha, slide, texture, sun, local.
// State: 0x3D94F0, 0x3DBB14, 0x3DC978, 0x3DBB30, 0x3DBB24, 0x3DBA48, 0x3DBAEC, 0x3DB978, 0x3DB97C, 0x3DBF74.
// Called by: effects.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/effects.h"
#include "layout/view.h"

extern "C" {
void f_00119290(void), f_0012F3C8(void), f_0012F470(void), f_001326F8(void), f_00134D60(void), f_00134DD0(void), f_002112B8(void);
void f_003037C0(void), f_003039D8(void), f_00303CB8(void), f_00303F88(void), f_00304240(void), f_003053D8(void), f_00331E48(void);
void f_00337718(void), f_0034D9A8(void), f_0034DB80(void), f_0034F468(void), f_0034F498(void), f_0034F888(void), f_0034FC68(void);
void f_00351320(void), f_00355290(void), f_0035CF50(void), f_0035D0E8(void), f_0035DF10(void), f_00361708(void), f_00361BC8(void);
void f_0039BB28(void), f_0039BC58(void), f_0039BD68(void), f_0039C750(void);
}

using namespace decomp_lang;

// FlareReadParts
static void decomp_003037C0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11 = 0x421308;
    i32(frame.sp) = b;
    int32_t i = 0;
    int32_t v21 = c;
    for (;;) {
        int32_t v26 = call_at(i32(i32(c) + 0x58), 0x303988, v21, i);
        int32_t v34 = i * 0x14 + self;
        if (v26 == 0) break;
        Num r37 = f32(v11 + 4);
        f32(v34) = f32(v11);
        f32(v34 + 8) = r37;
        f32(v34 + 4) = call_f(f_0012F3C8, 0x30383C, 0, Num(0.1f), Num(0.8f)) * 0.5f;
        int32_t v54 = call(f_0012F470, 0x30385C, 0, 0xE6, 0xFF);
        int32_t v61 = call(f_0012F470, 0x303870, 0, 0xC8, 0xFF);
        int32_t v72 = i32(i32(v26) + 0x28);
        i32(v34 + 0x10) = -1;
        i32(v34 + 0xC) = (v61 & 0xFF) | (((v54 & 0xFF) * 0x100) | 0xFF0000);
        Num r79 = call_f_at(v72, 0x3038AC, v26, 0x421348 /* "radius" */, v72, Num(f32(v34)));
        int32_t v84 = i32(i32(v26) + 0x28);
        f32(v34) = r79;
        Num r89 = call_f_at(v84, 0x3038CC, v26, 0x421350 /* "alpha" */, Num(f32(v34 + 4)));
        int32_t v94 = i32(i32(v26) + 0x28);
        f32(v34 + 4) = r89;
        Num r99 = call_f_at(v94, 0x3038EC, v26, 0x421358 /* "slide" */, Num(f32(v34 + 8)));
        int32_t v101 = i32(v26);
        f32(v34 + 8) = r99;
        if (call_at(i32(v101 + 0xC), 0x30390C, v26, 0x421360 /* "texture" */) != 0) {
            int32_t v115 = call_at(i32(i32(v26) + 0x14), 0x303924, v26, 0x421360 /* "texture" */);
            i32(v34 + 0x10) = call(f_00355290, 0x303930, v115, 0);
        }
        if (call_at(i32(i32(v26) + 0xC), 0x303948, v26, 0x421348 /* "radius" */) != 0 || i32(v34 + 0x10) != -1) i32(v34 + 0xC) = 0xFFFFFF;
        v11 += 8;
        ++i;
        v21 = c;
        if (i >= 8) break;
    }
    int32_t v137 = i32(frame.sp);
    i32(v137) = i;
    return ret(v137);
}
DECOMP_PORT(003037C0, kDiffNoResult)

// FlareReadAll
static void decomp_003039D8(void) {
    Frame frame(0xA0);
    int32_t v170;
    Num r172;
    int32_t v7 = 0;
    if (call(f_001326F8, 0x303A1C, 0x421390 /* "flare.val" */) != 0) v7 = call(f_00134DD0, 0x303A2C, 0x421390 /* "flare.val" */);
    i32(0x3DBA48) = 0;
    i32(0x3DBAEC) = 0;
    if (v7 != 0) {
        if (call_at(i32(i32(v7) + 8), 0x303A78, v7, 0x4213D0 /* "sun" */) != 0) {
            int32_t v49 = call_at(i32(i32(v7) + 8), 0x303A98, v7, 0x4213D0 /* "sun" */);
            call(f_003037C0, 0x303AA8, 0x3DB9A8, 0x3DBA48, v49);
        }
        if (call_at(i32(i32(v7) + 8), 0x303AC4, v7, 0x4213D8 /* "local" */) != 0) {
            int32_t v75 = call_at(i32(i32(v7) + 8), 0x303AE4, v7, 0x4213D8 /* "local" */);
            call(f_003037C0, 0x303AF4, 0x3DBA4C, 0x3DBAEC, v75);
        }
        call(f_00134D60, 0x303AFC, v7);
    } else {
        call(f_00331E48, 0x303A54, 0x4213A0 /* "flare: could not find '%s'; defaulting effect" */, 0x421390 /* "flare.val" */);
    }
    int32_t v96 = 3;
    f32(0x3DB978) = 1.0f;
    f32(0x3DB97C) = 0.0f;
    Num r100 = call_f(f_0039BB28, 0x303B30, Num(-0.52359885f));
    Num r108 = call_f(f_0039BD68, 0x303B48, Num(-0.52359885f));
    Num r109 = f32(0x3DB97C);
    Num r111 = f32(0x3DB978);
    f32(frame.sp) = 0.0f;
    f32(frame.sp + 4) = 1.0f;
    f32(0x3DB97C) = r108 + r109 * r100;
    f32(0x3DB978) = r111 * r100 - r109 * r108;
    f32(0x3DB980) = f32(0x3DB978);
    f32(0x3DB984) = f32(0x3DB97C) + 1.0f;
    Num r122 = call_f(f_0039BB28, 0x303B90, Num(1.0471977f));
    int32_t v123 = 0x3DB988;
    Num r128 = call_f(f_0039BD68, 0x303BA0, Num(1.0471977f));
    Num r129 = f32(frame.sp + 4);
    f32(frame.sp + 4) = r129 * r122;
    f32(frame.sp) = f32(frame.sp) * r122 - r129 * r128;
    for (;;) {
        Num r135 = f32(frame.sp);
        v96 -= 2;
        f32(v123) = f32(v123 - 8) + r135;
        f32(v123 + 4) = f32(v123 - 4) + f32(frame.sp + 4);
        Num r144 = call_f(f_0039BB28, 0x303BEC, Num(1.0471977f));
        Num r149 = call_f(f_0039BD68, 0x303BF8, Num(1.0471977f));
        Num r150 = f32(frame.sp + 4);
        int32_t v153 = v123 + 8;
        Num r158 = r135 * r149 + r150 * r144;
        Num r159 = f32(frame.sp) * r144 - r150 * r149;
        f32(frame.sp + 4) = r158;
        f32(frame.sp) = r159;
        f32(v123 + 8) = f32(v153 - 8) + r159;
        v123 += 0x10;
        f32(v153 + 4) = f32(v153 - 4) + r158;
        Num r167 = call_f(f_0039BB28, 0x303C4C, Num(1.0471977f));
        call(f_0039BD68, 0x303C58, Num(1.0471977f));
        v170 = result();
        r172 = result_f();
        Num r173 = f32(frame.sp + 4);
        f32(frame.sp + 4) = r159 * r172 + r173 * r167;
        f32(frame.sp) = f32(frame.sp) * r167 - r173 * r172;
        if (v96 < 0) return ret(v170);
    }
}
DECOMP_PORT(003039D8, kDiffNoResult)

// FlareDrawPart
static void decomp_00303CB8(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v133;
    Num r28;
    Num r56;
    Num r2 = x1;
    int32_t v11 = 1;
    if (r2 < 0.0f) {
        r2 = -r2;
        r56 = 1.0f;
        r28 = f32(self);
    } else {
        v11 = 0;
        r28 = f32(self);
        int32_t v29 = view::screen_width();
        Num r33 = to_float(v29);
        Num r47 = r33 * 0.2f;
        r56 = max(0.0f, min((abs(r28 - to_float((v29 + (int32_t)((uint32_t)v29 >> 0x1F)) >> 1)) - r47) / (r33 * 0.5f - r47), 1.0f)) * -0.75f + 1.0f;
    }
    int32_t i = 0;
    Num r70 = r2 * (r56 * 255.0f);
    Num r78 = call_f(f_0039C750, 0x303E08, Num((r28 - f32(self + 4)) * 0.02f), Num(6.2831855f));
    uint64_t v83 = u64(0x4213E8);
    u64(frame.sp) = u64(0x4213E0);
    u64(frame.sp + 8) = v83;
    uint64_t v87 = u64(0x4213F8);
    u64(frame.sp + 0x10) = u64(0x4213F0);
    u64(frame.sp + 0x18) = v87;
    int32_t v89 = frame.sp;
    int32_t v90 = frame.sp + 0x10;
    Num r91 = f32(v90);
    for (;;) {
        int32_t v93 = (i * 8) & 8;
        Num r95 = x0 * r91;
        v90 += 4;
        f32(frame.sp + 0x20) = r95;
        f32(frame.sp + 0x24) = x0 * f32(frame.sp + v93 + 0x10);
        if (v11 == 0) {
            Num r101 = call_f(f_0039BB28, 0x303EA4, r78);
            Num r106 = call_f(f_0039BD68, 0x303EB0, r78);
            Num r107 = f32(frame.sp + 0x24);
            f32(frame.sp + 0x24) = r95 * r106 + r107 * r101;
            f32(frame.sp + 0x20) = f32(frame.sp + 0x20) * r101 - r107 * r106;
        }
        Num r117 = f32(0x3D94E8);
        Num r119 = f32(self);
        int32_t v120 = i < 2;
        Num r123 = f32(self + 4);
        i32(frame.sp + 0x28) = 0;
        Num r126 = f32(frame.sp + 0x20) * r117 + r119;
        ++i;
        Num r127 = f32(frame.sp + 0x24) + r123;
        f32(frame.sp + 0x20) = r126;
        f32(frame.sp + 0x24) = r127;
        Num r131 = f32(v89);
        v89 += 4;
        v133 = call(f_00361708, 0x303F38, ((to_int(r70) & 0xFF) << 0x18) | b, v120 ^ 1, r126, r127, Num(f32(frame.sp + 0x28)), r131, Num(f32(frame.sp + v93)));
        if (i >= 4) return ret(v133);
        r91 = f32(v90);
    }
}
DECOMP_PORT(00303CB8, kDiffNoResult)

// FlareDraw
static void decomp_00303F88(void) {
    Frame frame(0x100);
    int32_t v34 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v128;
    int32_t v130;
    Num r31;
    Num r35;
    Num r36;
    int32_t v38;
    Num r48;
    Num r50;
    int32_t v51;
    Num r53;
    Num r55;
    Num r56;
    Num r58;
    Num r68;
    Num r69;
    int32_t v71;
    int32_t v73;
    Num r76;
    Num r83;
    int32_t i;
    int32_t v92;
    int32_t v97;
    int32_t v100;
    int32_t v102;
    int32_t v104;
    int32_t v112;
    int32_t v118;
    int32_t v119;
    r31 = f32(c + 0x1C);
    i32(frame.sp + 0x20) = d;
    if (0.0f < r31) {
        v34 = 0x3E0000;
        r35 = f32(c + 0x10);
        r36 = f32(0x3DC978);
        v38 = 0;
        if (e > 0) {
            for (;;) {
                r48 = f32(self);
                r50 = x1 * r31;
                v51 = i32(frame.sp + 0x20) + v38 * 0x14;
                r53 = f32(self + 4);
                r55 = f32(self + 8);
                r56 = f32(b);
                r58 = f32(b + 4);
                r68 = f32(c + 0x20);
                r69 = f32(v51);
                v71 = i32(v51 + 0x10);
                v73 = i32(v51 + 0xC);
                r76 = max(0.0f, min(to_float(v38) / to_float(e) + f32(v51 + 8) * (r35 / to_float(bits_of(r36))), 1.0f));
                f32(frame.sp + 8) = r55 + (f32(b + 8) - r55) * r76;
                f32(frame.sp) = r48 + (r56 - r48) * r76;
                f32(frame.sp + 4) = r53 + (r58 - r53) * r76;
                r83 = f32(v51 + 4);
                call(f_0034DB80, 0x3040EC, frame.sp, frame.sp + 0x10);
                i = 0;
                if (flares::waiting() <= 0) {
                    v92 = v38 + 1;
                    v102 = flares::waiting();
                } else {
                    v92 = v38 + 1;
                    for (;;) {
                        v97 = i * 0x308;
                        v100 = flares::waiting();
                        if (i32(v97 + 0x3D97F8) == v71) {
                            v104 = v97 + 0x3D94F4;
                            goto L304190;
                        }
                        ++i;
                        if (i >= v100) {
                            v102 = flares::waiting();
                            break;
                        }
                    }
                }
                if (v102 >= 0xC) {
                    v118 = 0;
                } else {
                    i32(v102 * 0x308 + 0x3D94F4) = 0;
                    v112 = flares::waiting();
                    flares::waiting() = v112 + 1;
                    v118 = v112 * 0x308 + 0x3D94F4;
                    if (v118 != 0) i32(v118 + 0x304) = v71;
                }
                v104 = v118;
L304190:
                v119 = i32(v104);
                if (v119 >= 0x20) {
                    v38 = v92;
                } else {
                    i32(v104) = v119 + 1;
                    v128 = v104 + v119 * 0x18 + 4;
                    v38 = v92;
                    if (v128 != 0) {
                        v130 = i32(frame.sp + 0x18);
                        u64(v128) = u64(frame.sp + 0x10);
                        i32(v128 + 8) = v130;
                        i32(v128 + 0x14) = v73;
                        f32(v128 + 0xC) = r69 * x0;
                        f32(v128 + 0x10) = r50 * (r83 * r68);
                    }
                }
                v34 = v38 < e;
                if (v34 == 0) break;
                r31 = f32(c + 0x1C);
            }
        }
    }
    return ret(v34);
}
DECOMP_PORT(00303F88, kDiffNoResult)

// SunFlareDraw
static void decomp_00304240(void) {
    Frame frame(0x50);
    int32_t v64;
    int32_t v73;
    int32_t v76;
    int32_t v13;
    Num r14;
    int32_t v16;
    Num r18;
    Num r20;
    int32_t v27;
    int32_t v28;
    int32_t v32;
    int32_t v33;
    int32_t v34;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v48;
    int32_t v49;
    int32_t v57;
    int32_t v63;
    v13 = i32(0x3DBF74);
    r14 = f32(0x3DBB34);
    v16 = i32(0x3DBB3C);
    r18 = f32(0x3DBB38);
    r20 = f32(0x3DBF70);
    call(f_0034DB80, 0x30429C, 0x3DBB18, frame.sp);
    v27 = 0;
    v28 = flares::waiting();
    if (v28 > 0) {
        v32 = v28 & 3;
        v33 = 0x3D97F8;
        v34 = 0;
        if (v28 > 0) {
            if (v32 == 0) {
                v41 = i32(v33);
                goto L30433C;
            }
            if (v32 < 2) {
                v40 = i32(v33);
                goto L30431C;
            }
            if (v32 < 3) {
                v39 = i32(v33);
            } else {
                v38 = 0;
                if (i32(0x3D97F8) == v13) goto L3043B8;
                v33 = 0x3D9B00;
                v34 = 0x308;
                v27 = 1;
                v39 = i32(0x3D9B00);
            }
            v38 = v34;
            if (v39 == v13) goto L3043B8;
            v34 = v38 + 0x308;
            v33 += 0x308;
            ++v27;
        }
        v40 = i32(v33);
L30431C:
        v38 = v34;
        if (v40 == v13) goto L3043B8;
        ++v27;
        v34 = v38 + 0x308;
        v33 += 0x308;
        if (v27 >= v28) goto L30437C;
L304338:
        for (;;) {
            v41 = i32(v33);
            break;
        }
L30433C:
        v38 = v34;
        if (v41 != v13) {
            v38 += 0x308;
            if (i32(v33 + 0x308) != v13) {
                v38 = v34 + 0x610;
                if (i32(v33 + 0x610) != v13) {
                    v38 = v34 + 0x918;
                    if (i32(v33 + 0x918) != v13) {
                        v27 += 4;
                        v33 += 0xC20;
                        v34 += 0xC20;
                        if (v27 < v28) goto L304338;
                        goto L30437C;
                    }
                }
            }
        }
L3043B8:
        v48 = v38 + 0x3D94F4;
        goto L3043D4;
    }
L30437C:
    v49 = flares::waiting();
    if (v49 >= 0xC) {
        v63 = 0;
    } else {
        i32(v49 * 0x308 + 0x3D94F4) = 0;
        v57 = flares::waiting();
        flares::waiting() = v57 + 1;
        v63 = v57 * 0x308 + 0x3D94F4;
        if (v63 != 0) i32(v63 + 0x304) = v13;
    }
    v48 = v63;
L3043D4:
    v64 = i32(v48);
    if (v64 >= 0x20) {
        v73 = 0;
    } else {
        i32(v48) = v64 + 1;
        v73 = v48 + v64 * 0x18 + 4;
        if (v73 != 0) {
            v76 = i32(frame.sp + 8);
            u64(v73) = u64(frame.sp);
            i32(v73 + 8) = v76;
            i32(v73 + 0x14) = v16 & 0xFFFFFF;
            f32(v73 + 0xC) = r20;
            f32(v73 + 0x10) = -r14 * r18;
        }
    }
    return ret(v73);
}
DECOMP_PORT(00304240, kDiffNoResult)

// FlaresEnd
static void decomp_00304448(void) {
    Frame frame(0x80);
    int32_t i;
    int32_t v19;
    int32_t v29;
    int32_t v36;
    int32_t v37;
    int32_t v40;
    int32_t v41;
    int32_t v45;
    int32_t v49;
    int32_t v53;
    int32_t v57;
    int32_t v61;
    int32_t v65;
    int32_t v69;
    i = 0;
    call(f_00351320, 0x304480, i32(0x3DBF74));
    v19 = i32(0x3DBA48);
    i32(0x3DBF74) = -1;
    if (v19 > 0) {
        for (;;) {
            v29 = i32(i * 0x14 + 0x3DB9B8);
            ++i;
            if (v29 != -1) call(f_00351320, 0x3044C8, v29);
            if (i >= v19) break;
        }
    }
    v36 = i32(0x3DBAEC);
    i32(0x3DBA48) = 0;
    if (v36 > 0) {
        v37 = v36;
        v40 = (0 - v37) & 3;
        v41 = 0x3DBA5C;
        if (v40 != 0) {
            if (v40 < 3) {
                if (v40 >= 2) {
                    v49 = i32(v41);
                } else {
                    v45 = i32(0x3DBA5C);
                    v41 = 0x3DBA70;
                    if (v45 != -1) call(f_00351320, 0x304534, v45);
                    --v37;
                    v49 = i32(v41);
                }
                v41 += 0x14;
                if (v49 != -1) call(f_00351320, 0x30454C, v49);
                --v37;
            }
            v53 = i32(v41);
            --v37;
            if (v53 != -1) call(f_00351320, 0x304564, v53);
            v41 += 0x14;
            if (v37 == 0) goto L3045C8;
        }
        for (;;) {
            v57 = i32(v41);
            if (v57 == -1) {
                v61 = i32(v41 + 0x14);
            } else {
                call(f_00351320, 0x304584, v57);
                v61 = i32(v41 + 0x14);
            }
            if (v61 == -1) {
                v65 = i32(v41 + 0x28);
            } else {
                call(f_00351320, 0x304598, v61);
                v65 = i32(v41 + 0x28);
            }
            if (v65 == -1) {
                v69 = i32(v41 + 0x3C);
            } else {
                call(f_00351320, 0x3045AC, v65);
                v69 = i32(v41 + 0x3C);
            }
            v37 -= 4;
            if (v69 != -1) call(f_00351320, 0x3045C0, v69);
            v41 += 0x50;
            if (v37 == 0) break;
        }
    }
L3045C8:
    i32(0x3DBAEC) = 0;
    flares::waiting() = 0;
    i32(0x3DBB40) = 0;
    return ret(0x3DB978);
}
DECOMP_PORT(00304448, kDiffNoResult)

// SunGlareAmount
static void decomp_00304608(void) {
    Frame frame(0x50);
    const Num x0 = arg_f(0);
    Num r65;
    Num r67;
    Num r68;
    Num r69;
    Num r70;
    Num r77;
    int32_t v14;
    Num r78;
    int32_t v16;
    Num r83;
    int32_t v21;
    Num r23;
    Num r87;
    Num r88;
    Num r89;
    Num r90;
    Num r98;
    Num r35;
    Num r36;
    Num r99;
    Num r45;
    Num r47;
    int32_t v58;
    if (i32(0x3DBB14) == 0) {
        r23 = 1.0f;
    } else {
        v14 = i32(0x3DBF88) & 3;
        v16 = (v14 - 1) & 3;
        if (v16 != v14) {
            for (;;) {
                v21 = i32(v16 * 4 + 0x3DBF78);
                if (v21 != 0) {
                    r23 = 0.0f;
                    if (v21 == i32(0x4AE7D8)) goto L3046B4;
                    r23 = 1.0f;
                    goto L3046B4;
                }
                v16 = (v16 - 1) & 3;
                if (v16 == v14) break;
            }
        }
        r23 = 0.0f;
    }
L3046B4:
    r35 = x0 / 0.2f;
    r36 = f32(0x3DBB30);
    r45 = f32(0x3DBB0C);
    r47 = max(0.0001f, x0) / 0.3f;
    f32(0x3DBB30) = r36 + max(-r35, min(1.0f - r23 - r36, r35));
    f32(0x3DBB0C) = r45 + max(-r47, min(f32(0x3DBB30) - r45, r47));
    v58 = call(f_0034FC68, 0x304738);
    r65 = f32(0x3DBB1C);
    r67 = f32(0x3DBB18) - f32(v58 + 0x24);
    r68 = f32(0x3DBB20);
    r69 = f32(0x3DBB30);
    r70 = x0 + x0;
    f32(frame.sp) = r67;
    r77 = f32(0x3DBB34);
    r78 = r65 - f32(v58 + 0x28);
    f32(frame.sp + 4) = r78;
    r83 = r68 - f32(v58 + 0x2C);
    r87 = rsqrt(1.0f, r67 * r67 + r78 * r78 + r83 * r83);
    r88 = r83 * r87;
    r89 = r78 * r87;
    r90 = r67 * r87;
    f32(frame.sp + 8) = r88;
    f32(frame.sp + 4) = r89;
    f32(frame.sp) = r90;
    r98 = max(r90 * f32(v58 + 0x18) + r89 * f32(v58 + 0x1C) + r88 * f32(v58 + 0x20), 0.0f);
    r99 = r98 * r98;
    f32(0x3DBB34) = r77 + max(-r70, min(r99 + (r69 - r99) * 0.9f - r77, r70));
    return ret(v58);
}
DECOMP_PORT(00304608, kDiffNoResult)

// LampFlareCheckView
static void decomp_00304818(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v36;
    Num r37;
    Num r41;
    Num r44;
    Num r21;
    Num r22;
    int32_t v25;
    Num r59;
    Num r60;
    if (call(f_0034DB80, 0x30483C, self + 4, self + 0x10) == 0) {
        i32(self) = 0;
    } else {
        f32(self + 0x10) = call_f(f_0039BC58, 0x30484C, Num(f32(self + 0x10)));
        r21 = call_f(f_0039BC58, 0x304858, Num(f32(self + 0x14)));
        r22 = f32(self + 0x10);
        v25 = 0;
        f32(self + 0x14) = r21;
        if (0.0f < r22) {
            if (!(r22 < to_float(view::screen_width()))) {
                i32(self) = v25;
                goto L3048C0;
            }
            if (0.0f < r21 && r21 < to_float(view::screen_height())) v25 = 1;
        }
        i32(self) = v25;
    }
L3048C0:
    v36 = i32(self);
    r37 = f32(self + 0x24);
    if (v36 == 0) {
        r41 = x0 / 0.2f;
        r44 = -r37;
    } else {
        r41 = x0 / 0.2f;
        r44 = 1.0f - r37;
    }
    f32(self + 0x24) = r37 + max(-r41, min(r44, r41));
    r59 = f32(self + 0x1C);
    r60 = max(0.0001f, x0) / 0.3f;
    f32(self + 0x1C) = r59 + max(-r60, min(f32(self + 0x24) - r59, r60));
    return ret(v36);
}
DECOMP_PORT(00304818, kDiffNoResult)

// SunMeasureHidden
static void decomp_00304970(void) {
    Frame frame(0x60);
    int32_t v8 = i32(0x3DBF88);
    int32_t v9 = i32(0x3DBB14);
    int32_t v13 = (v8 & 3) * 4 + 0x3DBF78;
    i32(0x3DBF88) = v8 + 1;
    i32(v13) = 0;
    if (v9 != 0) call(f_0035CF50, 0x3049D0, to_int(f32(0x3DBB24)), to_int(f32(0x3DBB28)), v13);
    call(f_00304240, 0x3049D8);
    int32_t v27 = call(f_002112B8, 0x3049E0, -1);
    if (v27 != 0) {
        int32_t v31 = call(f_0034FC68, 0x3049F0);
        Num r38 = f32(0x3DB960);
        Num r42 = r38 + f32(0x3DB958);
        Num r46 = f32(0x3DB95C);
        Num r49 = f32(0x3DBB18);
        Num r50 = f32(0x3DBB20);
        Num r51 = r38 - r46;
        Num r52 = f32(0x3DBB1C);
        Num r54 = f32(v31 + 0x24) + f32(v31 + 0x18) * r42;
        int32_t v55 = i32(0x3DBA48);
        f32(frame.sp + 0x20) = r54;
        Num r59 = r54 - r49;
        Num r65 = f32(v31 + 0x28) + f32(v31 + 0x1C) * r42;
        f32(frame.sp + 0x24) = r65;
        Num r66 = r65 - r52;
        Num r70 = f32(v31 + 0x2C) + f32(v31 + 0x20) * r42;
        Num r71 = r70 - r50;
        f32(frame.sp + 0x28) = r70;
        Num r75 = rsqrt(1.0f, r59 * r59 + r66 * r66 + r71 * r71);
        Num r76 = r71 * r75;
        Num r77 = r59 * r75;
        Num r78 = r66 * r75;
        f32(frame.sp + 0x38) = r76;
        f32(frame.sp + 0x30) = r77;
        f32(frame.sp + 0x34) = r78;
        Num r82 = r70 + r76 * r51;
        Num r83 = r54 + r77 * r51;
        Num r84 = r65 + r78 * r51;
        f32(frame.sp + 8) = r82;
        f32(frame.sp) = r83;
        f32(frame.sp + 4) = r84;
        f32(frame.sp + 0x18) = r82 + r76 * r46;
        f32(frame.sp + 0x10) = r83 + r77 * r46;
        f32(frame.sp + 0x14) = r84 + r78 * r46;
        v27 = call(f_00303F88, 0x304B08, frame.sp, frame.sp + 0x10, 0x3DBAF0, 0x3DB9A8, v55, Num(1.0f), Num(1.0f));
    }
    return ret(v27);
}
DECOMP_PORT(00304970, kDiffNoResult)

// LampFlareUpdate
static void decomp_00304B18(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v7 = call(f_002112B8, 0x304B30, -1);
    if (v7 != 0) {
        int32_t v11 = call(f_0034FC68, 0x304B40);
        Num r15 = f32(self + 4);
        Num r18 = f32(self + 0x28);
        Num r20 = r15 - f32(v11 + 0x24);
        f32(frame.sp) = r20;
        Num r33 = f32(self + 8) - f32(v11 + 0x28);
        f32(frame.sp + 4) = r33;
        Num r36 = f32(self + 0xC) - f32(v11 + 0x2C);
        Num r39 = r20 * r20 + r33 * r33 + r36 * r36;
        Num r41 = rsqrt(1.0f, r39);
        Num r42 = r36 * r41;
        Num r43 = r20 * r41;
        Num r44 = r33 * r41;
        f32(frame.sp + 8) = r42;
        f32(frame.sp) = r43;
        f32(frame.sp + 4) = r44;
        Num r48 = 1.0f - min(sqrt(r39) * 0.01f, 1.0f);
        Num r49 = f32(v11 + 0x18);
        Num r54 = r48 * r48;
        Num r56 = r54 * max(r49 * r43 + f32(v11 + 0x1C) * r44 + f32(v11 + 0x20) * r42, 0.0f);
        Num r59 = r54 * r18;
        if (!(abs(r56) <= 1.1920929e-07f)) {
            if (!(abs(r59) <= 1.1920929e-07f)) {
                Num r69 = f32(0x3DB968);
                Num r74 = f32(0x3DB96C);
                int32_t v77 = i32(0x3DBAEC);
                Num r79 = f32(v11 + 0x24) + r49 * r69;
                Num r81 = f32(0x3DB970) - r74;
                f32(frame.sp + 0x30) = r79;
                Num r82 = r79 - r15;
                Num r86 = f32(v11 + 0x28) + f32(v11 + 0x1C) * r69;
                f32(frame.sp + 0x34) = r86;
                Num r87 = f32(v11 + 0x20);
                Num r88 = f32(v11 + 0x2C);
                f32(frame.sp + 0x40) = r82;
                Num r90 = r88 + r87 * r69;
                f32(frame.sp + 0x38) = r90;
                Num r92 = r86 - f32(self + 8);
                f32(frame.sp + 0x44) = r92;
                Num r94 = r90 - f32(self + 0xC);
                Num r98 = rsqrt(1.0f, r82 * r82 + r92 * r92 + r94 * r94);
                Num r99 = r82 * r98;
                Num r100 = r94 * r98;
                Num r101 = r92 * r98;
                f32(frame.sp + 0x40) = r99;
                f32(frame.sp + 0x48) = r100;
                f32(frame.sp + 0x44) = r101;
                Num r105 = r15 + r99 * r81;
                f32(frame.sp + 0x10) = r105;
                Num r111 = f32(self + 8) + r101 * r81;
                f32(frame.sp + 0x14) = r111;
                Num r113 = f32(self + 0xC);
                f32(frame.sp + 0x20) = r105 + r99 * r74;
                Num r114 = r113 + r100 * r81;
                f32(frame.sp + 0x24) = r111 + r101 * r74;
                f32(frame.sp + 0x18) = r114;
                f32(frame.sp + 0x28) = r114 + r100 * r74;
                v7 = call(f_00303F88, 0x304D40, frame.sp + 0x10, frame.sp + 0x20, self, 0x3DBA4C, v77, r59, r56);
            } else {
                v7 = 1;
            }
        } else {
            v7 = 1;
        }
    }
    return ret(v7);
}
DECOMP_PORT(00304B18, kDiffNoResult)

// SunPlace
static void decomp_00304F58(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v68;
    int32_t v12;
    int32_t v16;
    Num r83;
    Num r84;
    Num r86;
    Num r23;
    Num r25;
    int32_t v31;
    int32_t v95;
    Num r105;
    Num r106;
    Num r43;
    Num r44;
    int32_t v109;
    int32_t v47;
    v12 = i32(0x3DBB40);
    if (v12 != 0) {
        v16 = call(f_0034FC68, 0x304F98);
        r23 = f32(self + 4);
        r25 = f32(self + 8);
        f32(frame.sp) = f32(v16 + 0x24) + f32(self);
        f32(frame.sp + 4) = f32(v16 + 0x28) + r23;
        f32(frame.sp + 8) = f32(v16 + 0x2C) + r25;
        v31 = i32(frame.sp + 8);
        u64(0x3DBB18) = u64(frame.sp);
        i32(0x3DBB20) = v31;
        if (call(f_0034DB80, 0x304FF0, 0x3DBB18, 0x3DBB24) == 0) {
            i32(0x3DBB14) = 0;
        } else {
            f32(0x3DBB24) = call_f(f_0039BC58, 0x305000, Num(f32(0x3DBB24)));
            r43 = call_f(f_0039BC58, 0x30500C, Num(f32(0x3DBB28)));
            r44 = f32(0x3DBB24);
            v47 = 0;
            f32(0x3DBB28) = r43;
            if (0.0f < r44) {
                if (!(r44 < to_float(view::screen_width()))) {
                    i32(0x3DBB14) = v47;
                    goto L305074;
                }
                if (0.0f < r43 && r43 < to_float(view::screen_height())) v47 = 1;
            }
            i32(0x3DBB14) = v47;
        }
L305074:
        if (i32(0x3DBB14) != 0) {
            v65 = to_int(f32(0x3DBB24));
            v68 = to_int(f32(0x3DBB28));
            call(f_0035D0E8, 0x3050B4, v65 - 1, v68 - 1, v65, v68, i32(0x4AE7D8));
        }
        u64(frame.sp + 0x10) = u64(frame.sp);
        i32(frame.sp + 0x18) = i32(frame.sp + 8);
        r83 = call_f(f_0039BD68, 0x3050E0, Num(0.26179942f));
        r84 = f32(self + 8);
        r86 = f32(self);
        f32(frame.sp + 0x14) = f32(v16 + 0x28) + r83 * sqrt(r86 * r86 + r84 * r84);
        v95 = i32(frame.sp + 0x18);
        u64(0x3DBAF4) = u64(frame.sp + 0x10);
        i32(0x3DBAFC) = v95;
        v12 = call(f_0034DB80, 0x30512C, 0x3DBAF4, 0x3DBB00);
        if (v12 == 0) {
            i32(0x3DBAF0) = 0;
        } else {
            f32(0x3DBB00) = call_f(f_0039BC58, 0x30513C, Num(f32(0x3DBB00)));
            call(f_0039BC58, 0x305148, Num(f32(0x3DBB04)));
            v12 = result();
            r105 = result_f();
            r106 = f32(0x3DBB00);
            v109 = 0;
            f32(0x3DBB04) = r105;
            if (0.0f < r106) {
                v12 = 0x3E0000;
                if (!(r106 < to_float(view::screen_width()))) {
                    i32(0x3DBAF0) = v109;
                    return ret(v12);
                }
                v12 = 0x3E0000;
                if (0.0f < r105 && r105 < to_float(view::screen_height())) v109 = 1;
            }
            i32(0x3DBAF0) = v109;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00304F58, 0)

// FlaresStaticInit
static void decomp_003051D8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x3051EC, 0x4AE7E0);
    int32_t v12 = 0xB;
    int32_t v13 = 0x3D94F4;
    for (;;) {
        int32_t v15 = v12 - 1;
        int32_t v17 = 0x1F;
        int32_t v18 = v13 + 0x308;
        for (;;) {
            v17 -= 4;
            if (v17 == -1) {
                i32(v13 + 0x304) = -2;
                v12 = v15;
                i32(v13) = 0;
                v13 = v18;
                if (v12 != -1) break;
                flares::waiting() = 0;
                int32_t v26 = 4;
                for (;;) {
                    --v26;
                    if (v26 == -1) {
                        i32(0x4AE7D8) = (int32_t)0xFFF800F8u;
                        u64(0x4AE7D0) = (uint64_t)((int64_t)0xF81F << 0x10) | 0x7C1F;
                        int32_t v37 = 0x16;
                        for (;;) {
                            --v37;
                            if (v37 == -1) return ret(-1);
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(003051D8, 0)

// LampFlaresReset
static void decomp_003053D8(void) {
    Frame frame(0x40);
    Num r34;
    int32_t v3 = i32(0x3DBF68);
    int32_t i = 0;
    if (v3 > 0) {
        for (;;) {
            int32_t v18 = i * 0x2C;
            ++i;
            f32(v18 + 0x3DBB64) = 0.0f;
            f32(v18 + 0x3DBB6C) = 0.0f;
            if (i >= v3) break;
        }
    }
    f32(0x3DBB30) = 0.0f;
    f32(0x3DBB0C) = 0.0f;
    f32(0x3DBB34) = 0.0f;
    i32(0x3DBF6C) = call(f_00337718, 0x305470);
    i32(0x4AE7E8) = -1;
    int32_t v30 = call(f_0034F468, 0x305480);
    if (v30 == 0) {
        f32(0x3D94E8) = 1.0f;
    } else {
        call(f_0034F498, 0x305490);
        v30 = result();
        r34 = result_f();
        f32(0x3D94E8) = r34;
    }
    return ret(v30);
}
DECOMP_PORT(003053D8, kDiffNoResult)

// FlaresBegin
static void decomp_003054C0(void) {
    Frame frame(0x10);
    call(f_003053D8, 0x3054D0);
    call(f_003039D8, 0x3054D8);
    int32_t v12 = call(f_00355290, 0x3054E8, 0x421400 /* "burst.tex" */, 0);
    i32(0x3DBF74) = v12;
    i32(0x3DBF68) = 0;
    return ret(v12);
}
DECOMP_PORT(003054C0, kDiffNoResult)

// FlatQueueDraw
static void decomp_00305508(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = i32(self);
    if (v8 > 0) {
        call(f_0034D9A8, 0x305534, i32(self + 0x304));
        if (call(f_0035DF10, 0x305540, i32(self) * 4) != 0) {
            int32_t i = 0;
            if (i32(self) > 0) {
                int32_t v21 = self + 4;
                Num r22 = f32(v21 + 0xC);
                for (;;) {
                    int32_t v23 = v21;
                    Num r24 = f32(v21 + 0x10);
                    ++i;
                    int32_t v25 = i32(v21 + 0x14);
                    v21 += 0x18;
                    call(f_00303CB8, 0x305578, v23, v25, r22, r24);
                    if (i >= i32(self)) break;
                    r22 = f32(v21 + 0xC);
                }
            }
            call(f_00361BC8, 0x305590);
        }
        v8 = call(f_0034F888, 0x305598);
        i32(self) = 0;
    }
    return ret(v8);
}
DECOMP_PORT(00305508, 0)

// FlatQueueDrawAll
static void decomp_003055B8(void) {
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v3;
    int32_t v5;
    int32_t v39;
    int32_t v8;
    int32_t v9;
    int32_t v10;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v25;
    v3 = flares::waiting();
    v5 = 0;
    if (v3 > 0) {
        v8 = v3 & 3;
        v9 = 0x3D97F8;
        v10 = 0;
        if (v3 > 0) {
            if (v8 == 0) {
                v17 = i32(v9);
                goto L30565C;
            }
            if (v8 < 2) {
                v16 = i32(v9);
                goto L30563C;
            }
            if (v8 < 3) {
                v15 = i32(v9);
            } else {
                v14 = 0;
                if (i32(0x3D97F8) == self) return ret(v14 + 0x3D94F4);
                v9 = 0x3D9B00;
                v10 = 0x308;
                v5 = 1;
                v15 = i32(0x3D9B00);
            }
            v14 = v10;
            if (v15 == self) return ret(v14 + 0x3D94F4);
            v10 = v14 + 0x308;
            v9 += 0x308;
            ++v5;
        }
        v16 = i32(v9);
L30563C:
        v14 = v10;
        if (v16 == self) return ret(v14 + 0x3D94F4);
        ++v5;
        v10 = v14 + 0x308;
        v9 += 0x308;
        if (v5 >= v3) goto L30569C;
L305658:
        for (;;) {
            v17 = i32(v9);
            break;
        }
L30565C:
        v14 = v10;
        if (v17 != self) {
            v14 += 0x308;
            if (i32(v9 + 0x308) != self) {
                v14 = v10 + 0x610;
                if (i32(v9 + 0x610) != self) {
                    v14 = v10 + 0x918;
                    if (i32(v9 + 0x918) != self) {
                        v5 += 4;
                        v9 += 0xC20;
                        v10 += 0xC20;
                        if (v5 < v3) goto L305658;
                        goto L30569C;
                    }
                }
            }
        }
        return ret(v14 + 0x3D94F4);
    }
L30569C:
    v25 = flares::waiting();
    if (v25 >= 0xC) {
        v39 = 0;
    } else {
        i32(v25 * 0x308 + 0x3D94F4) = 0;
        v33 = flares::waiting();
        flares::waiting() = v33 + 1;
        v39 = v33 * 0x308 + 0x3D94F4;
        if (v39 != 0) i32(v39 + 0x304) = self;
    }
    return ret(v39);
}
DECOMP_PORT(003055B8, 0)
