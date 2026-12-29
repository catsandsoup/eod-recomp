// Point-to-Point: checkpoints, routes and their drivers.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011B960(void), f_0011BB98(void), f_0011C4A0(void), f_0011D750(void), f_0011DC90(void), f_0011E960(void);
void f_00125388(void), f_0012A270(void), f_0012DC30(void), f_0012E870(void), f_0013E7B8(void), f_00144B60(void), f_00144BB0(void);
void f_00144BC0(void), f_00148E68(void), f_00151700(void), f_00151768(void), f_00151BA0(void), f_00151D08(void), f_00151F60(void);
void f_001544A0(void), f_001544C8(void), f_00154648(void), f_00156B60(void), f_00157038(void), f_00157528(void), f_00157908(void);
void f_00157958(void), f_0015F7A8(void), f_00179888(void), f_00179A08(void), f_0018A970(void), f_0018AA28(void), f_0018AA30(void);
void f_0018AA50(void), f_0018AA58(void), f_0018AA60(void), f_0018AA68(void), f_0018AA70(void), f_0018AA78(void), f_0018AA80(void);
void f_00197758(void), f_00197890(void), f_001BBED0(void), f_001D8F58(void), f_001DA528(void), f_001DA9C8(void), f_00200F70(void);
void f_00201938(void), f_00201BB8(void), f_002112E8(void), f_00211CB8(void), f_00211D88(void), f_002971F8(void), f_002E6A68(void);
void f_002E6A78(void), f_002E6AA8(void), f_002E6AC0(void), f_00331DF0(void), f_00331E48(void), f_0034DB70(void), f_0034DFE0(void);
void f_0034E4D8(void), f_0034E518(void), f_0034F4A8(void), f_0034F630(void), f_0034F710(void), f_0034F760(void), f_0034F888(void);
void f_0034F8D0(void), f_00351320(void), f_00355290(void), f_0039BA50(void), f_0039BB28(void), f_0039BC58(void), f_0039BD68(void);
void f_0039C890(void), f_003A2E28(void), f_003A3CC8(void), f_003A5FD0(void), f_003A7068(void), f_003A70E0(void);
}

using namespace decomp_lang;

static void decomp_00151D08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r5;
    int32_t v7;
    Num r16;
    Num r31;
    int32_t v32;
    Num r42;
    Num r56;
    int32_t v57;
    Num r67;
    Num r80;
    int32_t v81;
    Num r89;
    int32_t v1 = (int32_t)((uint32_t)self >> 0x18);
    int32_t v2 = v1 & 0xFF;
    if (v2 < 0) {
        Num r11 = to_float((v1 & 1) | (int32_t)((uint32_t)v2 >> 1));
        r5 = r11 + r11;
        v7 = (int32_t)((uint32_t)b >> 0x18);
    } else {
        r5 = to_float(v2);
        v7 = (int32_t)((uint32_t)b >> 0x18);
    }
    int32_t v12 = v7 & 0xFF;
    int32_t v13 = v7 & 1;
    if (v12 < 0) {
        Num r20 = to_float(v13 | (int32_t)((uint32_t)v12 >> 1));
        r16 = r20 + r20 - r5;
    } else {
        r16 = to_float(v12) - r5;
    }
    int32_t v22 = (int32_t)((uint32_t)self >> 0x10);
    int32_t v23 = v22 & 0xFF;
    Num r26 = r5 + r16 * x0;
    if (v23 < 0) {
        Num r37 = to_float((v22 & 1) | (int32_t)((uint32_t)v23 >> 1));
        r31 = r37 + r37;
        v32 = (int32_t)((uint32_t)b >> 0x10);
    } else {
        r31 = to_float(v23);
        v32 = (int32_t)((uint32_t)b >> 0x10);
    }
    int32_t v38 = v32 & 0xFF;
    int32_t v39 = v32 & 1;
    if (v38 < 0) {
        Num r46 = to_float(v39 | (int32_t)((uint32_t)v38 >> 1));
        r42 = r46 + r46 - r31;
    } else {
        r42 = to_float(v38) - r31;
    }
    int32_t v48 = (int32_t)((uint32_t)self >> 8);
    int32_t v49 = v48 & 0xFF;
    Num r51 = r31 + r42 * x0;
    if (v49 < 0) {
        Num r62 = to_float((v48 & 1) | (int32_t)((uint32_t)v49 >> 1));
        r56 = r62 + r62;
        v57 = (int32_t)((uint32_t)b >> 8);
    } else {
        r56 = to_float(v49);
        v57 = (int32_t)((uint32_t)b >> 8);
    }
    int32_t v63 = v57 & 0xFF;
    int32_t v64 = v57 & 1;
    if (v63 < 0) {
        Num r71 = to_float(v64 | (int32_t)((uint32_t)v63 >> 1));
        r67 = r71 + r71 - r56;
    } else {
        r67 = to_float(v63) - r56;
    }
    int32_t v73 = self & 0xFF;
    Num r75 = r56 + r67 * x0;
    if (v73 < 0) {
        Num r86 = to_float((self & 1) | (int32_t)((uint32_t)v73 >> 1));
        r80 = r86 + r86;
        v81 = b & 0xFF;
    } else {
        r80 = to_float(v73);
        v81 = b & 0xFF;
    }
    if (v81 < 0) {
        Num r94 = to_float((b & 1) | (int32_t)((uint32_t)v81 >> 1));
        r89 = r94 + r94 - r80;
    } else {
        r89 = to_float(v81) - r80;
    }
    return ret(((to_int(r26) & 0xFF) << 0x18) | (to_int(r80 + r89 * x0) & 0xFF) | (((to_int(r75) & 0xFF) * 0x100) | ((to_int(r51) & 0xFF) << 0x10)));
}
DECOMP_PORT(00151D08, 0)

static void decomp_00151F60(void) {
    Frame frame(0xB0);
    Num r43 = f32(0x3CD674);
    Num r46 = f32(0x3CD678);
    Num r48 = f32(0x3CD67C);
    Num r49 = f32(0x3CD680);
    Num r50 = f32(0x3CD684);
    f32(0x3CD6C8) = r43;
    f32(0x3CD6CC) = r46;
    f32(0x3CD6D0) = r48;
    f32(0x3CD6D4) = r49;
    f32(0x3CD6D8) = r50;
    f32(0x3CD6DC) = f32(0x3CD688);
    f32(0x3CD6E0) = f32(0x3CD68C);
    f32(0x3CD6EC) = f32(0x3CD698);
    f32(0x3CD6F0) = f32(0x3CD69C);
    f32(0x3CD6E4) = f32(0x3CD690);
    f32(0x3CD6E8) = f32(0x3CD694);
    f32(0x3CD6F4) = f32(0x3CD6A0);
    f32(0x3CD6F8) = f32(0x3CD6A4);
    f32(0x3CD6FC) = f32(0x3CD6A8);
    f32(0x3CD700) = f32(0x3CD6AC);
    f32(0x3CD704) = f32(0x3CD6B0);
    f32(0x3CD708) = f32(0x3CD6B4);
    f32(0x3CD70C) = f32(0x3CD6B8);
    f32(0x3CD710) = f32(0x3CD6BC);
    call(f_00151768, 0x152090, frame.sp, 0x3F55F8 /* "checkpnt" */, i32(0x3CD670), r50, r49, r46, r48, r43);
    int32_t v60 = i32(frame.sp);
    if (v60 != 0) {
        int32_t v67 = call_at(i32(i32(v60) + 0x54), 0x1520B0, v60, 0x3F5608 /* "path" */);
        if (v67 != 0) {
            Num r80 = call_f_at(i32(i32(v67) + 0x28), 0x1520D4, v67, 0x3F5610 /* "start_mod" */, Num(f32(0x3CD674)));
            int32_t v85 = i32(i32(v67) + 0x28);
            f32(0x3CD6C8) = r80;
            Num r90 = call_f_at(v85, 0x1520F4, v67, 0x3F5620 /* "end_mod" */, Num(f32(0x3CD678)));
            int32_t v95 = i32(i32(v67) + 0x28);
            f32(0x3CD6CC) = r90;
            Num r100 = call_f_at(v95, 0x152114, v67, 0x3F5628 /* "vel_correct_min" */, Num(f32(0x3CD67C)));
            int32_t v105 = i32(i32(v67) + 0x28);
            f32(0x3CD6D0) = r100;
            Num r110 = call_f_at(v105, 0x152134, v67, 0x3F5638 /* "vel_correct_dist" */, Num(f32(0x3CD680)));
            int32_t v115 = i32(i32(v67) + 0x28);
            f32(0x3CD6D4) = r110;
            Num r120 = call_f_at(v115, 0x152154, v67, 0x3F5650 /* "roundoff_angle" */, Num(f32(0x3CD684)));
            int32_t v125 = i32(i32(v67) + 0x28);
            f32(0x3CD6D8) = r120;
            f32(0x3CD6DC) = call_f_at(v125, 0x152178, v67, 0x3F5660 /* "cutoff_angle" */, Num(f32(0x3CD688)));
        }
        int32_t v138 = call_at(i32(i32(v60) + 0x54), 0x152194, v60, 0x3F5670 /* "speed" */);
        if (v138 != 0) {
            Num r152 = call_f_at(i32(i32(v138) + 0x28), 0x1521BC, v138, 0x3F5678 /* "min_radius" */, Num(f32(0x3CD68C)));
            int32_t v157 = i32(i32(v138) + 0x28);
            f32(0x3CD6E0) = r152;
            Num r163 = call_f_at(v157, 0x1521E0, v138, 0x3F5688 /* "max_radius" */, Num(f32(0x3CD690)));
            int32_t v168 = i32(i32(v138) + 0x28);
            f32(0x3CD6E4) = r163;
            Num r174 = call_f_at(v168, 0x152204, v138, 0x3F5698 /* "min_lookahead" */, Num(f32(0x3CD694)));
            int32_t v179 = i32(i32(v138) + 0x28);
            f32(0x3CD6E8) = r174;
            Num r185 = call_f_at(v179, 0x152228, v138, 0x3F56A8 /* "max_lookahead" */, Num(f32(0x3CD698)));
            int32_t v190 = i32(i32(v138) + 0x28);
            f32(0x3CD6EC) = r185;
            Num r196 = call_f_at(v190, 0x15224C, v138, 0x3F56B8 /* "min" */, Num(f32(0x3CD69C)));
            int32_t v201 = i32(i32(v138) + 0x28);
            f32(0x3CD6F0) = r196;
            Num r207 = call_f_at(v201, 0x152270, v138, 0x3F56C0 /* "max" */, Num(f32(0x3CD6A0)));
            int32_t v212 = i32(i32(v138) + 0x28);
            f32(0x3CD6F4) = r207;
            Num r218 = call_f_at(v212, 0x152294, v138, 0x3F56C8 /* "speed_f" */, Num(f32(0x3CD6A4)));
            int32_t v223 = i32(i32(v138) + 0x28);
            f32(0x3CD6F8) = r218;
            Num r229 = call_f_at(v223, 0x1522B8, v138, 0x3F56D0 /* "correct" */, Num(f32(0x3CD6A8)));
            int32_t v234 = i32(i32(v138) + 0x28);
            f32(0x3CD6FC) = r229;
            f32(0x3CD710) = call_f_at(v234, 0x1522DC, v138, 0x3F56D8 /* "finish_speed" */, Num(f32(0x3CD6BC)));
        }
        Num r251 = call_f_at(i32(i32(v60) + 0x28), 0x152300, v60, 0x3F56E8 /* "go_directly_dist" */, Num(f32(0x3CD6AC)));
        int32_t v256 = i32(i32(v60) + 0x28);
        f32(0x3CD700) = r251;
        Num r262 = call_f_at(v256, 0x152324, v60, 0x3F5700 /* "repath_thresh" */, Num(f32(0x3CD6B0)));
        int32_t v267 = i32(i32(v60) + 0x28);
        f32(0x3CD704) = r262;
        Num r273 = call_f_at(v267, 0x152348, v60, 0x3F5710 /* "curvature_dist" */, Num(f32(0x3CD6B4)));
        int32_t v278 = i32(i32(v60) + 0x28);
        f32(0x3CD708) = r273;
        f32(0x3CD70C) = call_f_at(v278, 0x15236C, v60, 0x3F5720 /* "curvature_scale" */, Num(f32(0x3CD6B8)));
    }
    return ret(call(f_00151700, 0x15237C, frame.sp, 2));
}
DECOMP_PORT(00151F60, kDiffNoResult)

static void decomp_001523B0(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    int32_t v529;
    int32_t v20;
    int32_t v30;
    int32_t v31;
    int32_t v34;
    int32_t v37;
    int32_t v50;
    int32_t v55;
    int32_t v62;
    Num r64;
    Num r65;
    Num r67;
    Num r72;
    Num r73;
    Num r75;
    Num r81;
    Num r82;
    int32_t v97;
    int32_t v106;
    uint64_t v109;
    int32_t v110;
    Num r115;
    Num r117;
    int32_t v120;
    Num r125;
    Num r128;
    Num r137;
    Num r141;
    Num r143;
    Num r145;
    Num r146;
    Num r151;
    Num r152;
    Num r153;
    Num r154;
    Num r155;
    Num r158;
    Num r162;
    Num r163;
    Num r166;
    int32_t v189;
    int32_t v202;
    int32_t v206;
    int32_t v209;
    int32_t v214;
    Num r222;
    int32_t v223;
    int32_t v237;
    Num r241;
    Num r242;
    Num r245;
    Num r249;
    Num r253;
    int32_t v259;
    int32_t i;
    Num r266;
    Num r267;
    int32_t v269;
    Num r271;
    Num r273;
    Num r275;
    Num r276;
    Num r278;
    Num r280;
    int32_t v292;
    Num r305;
    Num r307;
    int32_t v308;
    Num r309;
    Num r314;
    Num r317;
    Num r318;
    Num r319;
    Num r320;
    Num r322;
    Num r323;
    Num r324;
    int32_t v342;
    int32_t v344;
    int32_t v345;
    int32_t v346;
    int32_t v347;
    int32_t v350;
    int32_t v352;
    int32_t v354;
    int32_t v356;
    int32_t v358;
    int32_t v360;
    int32_t v362;
    int32_t v365;
    int32_t v366;
    int32_t v367;
    int32_t v368;
    int32_t v369;
    int32_t v371;
    int32_t v372;
    int32_t v374;
    int32_t v387;
    int32_t v392;
    int32_t v393;
    int32_t v394;
    int32_t v395;
    int32_t v396;
    int32_t v402;
    int32_t v419;
    int32_t v422;
    int32_t v427;
    int32_t j;
    int32_t v443;
    int32_t v447;
    int32_t v451;
    int32_t v452;
    int32_t v458;
    int32_t v462;
    int32_t v475;
    int32_t v481;
    int32_t v484;
    int32_t v488;
    i32(frame.sp + 0xA0) = self;
    v20 = call(f_0012E870, 0x152400, 0x8508, 0x3F58B0 /* "P2PMaster" */);
    i32(frame.sp + 0xA8) = v20 + 0x6A6C;
    i32(v20) = 0x3F58D8;
    v30 = 0x18;
    for (;;) {
        v30 -= 0x19;
        if (v30 == -1) {
            v31 = i32(frame.sp + 0xA0);
            i32(0x3CD6C0) = v20;
            v34 = call(f_00125388, 0x152458, i32(setup_fix(v31 + 0x9D0)));
            v37 = i32(v34 + 0x20);
            i32(frame.sp + 0xA4) = v37;
            i32(v20 + 0x6ADC) = call_at(i32(i32(v37) + 0x20), 0x15247C, v37, 0x3F5730 /* "laps" */, 5);
            i32(v20 + 4) = 0;
            v50 = call(f_00151BA0, 0x152490, 0x3F5738 /* "placer_help" */);
            if (v50 == 0) {
                call(f_00331E48, 0x1526F8, 0x3F57B0 /* "CheckpointMaster: WARNING: placer help bound not loaded!  Us" */);
            } else {
                v55 = i32(v50 + 0x800);
                if (v55 == 3) {
                    v62 = 0;
                    r64 = f32(v50) - f32(v50 + 8);
                    r65 = f32(v50 + 4) - f32(v50 + 0xC);
                    r67 = r64 * r64 + r65 * r65;
                    f32(frame.sp) = r64;
                    f32(frame.sp + 4) = r65;
                    r72 = f32(v50 + 8) - f32(v50 + 0x10);
                    r73 = f32(v50 + 0xC) - f32(v50 + 0x14);
                    r75 = r72 * r72 + r73 * r73;
                    f32(frame.sp) = r72;
                    f32(frame.sp + 4) = r73;
                    if (r67 < r75) {
                        r67 = r75;
                        v62 = 1;
                    }
                    r81 = f32(v50 + 0x10) - f32(v50);
                    r82 = f32(v50 + 0x14) - f32(v50 + 4);
                    f32(frame.sp) = r81;
                    f32(frame.sp + 4) = r82;
                    if (r67 < r81 * r81 + r82 * r82) v62 = 2;
                    u64(v20 + 8) = u64(v62 * 8 + v50);
                    v97 = i32(frame.sp + 0xA4);
                    v106 = modulo(v62 + 1, v55) * 8 + v50;
                    u64(v20 + 0x10) = u64(v106);
                    v109 = u64(modulo(v62 + 2, v55) * 8 + v50);
                    u64(frame.sp) = v109;
                    v110 = i32(frame.sp + 0xA4);
                    r115 = f32(v20 + 0xC) - f32(v20 + 0x14);
                    r117 = f32(v20 + 8) - f32(v20 + 0x10);
                    v120 = i32(i32(v110) + 0x28);
                    f32(frame.sp + 0x14) = r115;
                    f32(frame.sp + 0x10) = r117;
                    f32(v20 + 0x20) = sqrt(r117 * r117 + r115 * r115);
                    r125 = call_f_at(v120, 0x152600, v97, 0x3F5748 /* "placer_dist" */, v106, v110, kKeep, v109, Num(3.0f));
                    r128 = f32(setup_fix(i32(frame.sp + 0xA0) + 0x98C));
                    f32(v20 + 0x24) = r125;
                    if (f32(v20 + 0x20) < to_float(bits_of(r128)) * r125) call(f_00331E48, 0x152630, 0x3F5758 /* "CheckpointMaster: WARNING: number of cars exceeds those that" */);
                    r137 = f32(v20 + 0xC);
                    r141 = f32(v20 + 8);
                    r143 = f32(v20 + 0x14) - r137;
                    r145 = f32(v20 + 0x10) - r141;
                    r146 = f32(frame.sp + 4);
                    r151 = rsqrt(1.0f, r145 * r145 + r143 * r143);
                    r152 = f32(frame.sp) - r141;
                    r153 = r143 * r151;
                    i32(v20 + 4) = 1;
                    r154 = r146 - r137;
                    r155 = r145 * r151;
                    f32(frame.sp + 0x10) = r152;
                    f32(frame.sp + 0x24) = r153;
                    r158 = -(r152 * r155 + r154 * r153);
                    f32(frame.sp + 0x14) = r154;
                    f32(frame.sp + 0x20) = r155;
                    r162 = r154 + r153 * r158;
                    f32(v20 + 0x18) = r152 + r155 * r158;
                    f32(v20 + 0x1C) = r162;
                    r163 = f32(v20 + 0x18);
                    r166 = rsqrt(1.0f, r163 * r163 + r162 * r162);
                    f32(v20 + 0x18) = r163 * r166;
                    f32(v20 + 0x1C) = f32(v20 + 0x1C) * r166;
                }
                call(f_0012DC30, 0x1526E4, v50);
            }
            call(f_00151768, 0x152714, frame.sp + 0x30, 0x3F55F8 /* "checkpnt" */, 0x3F5800 /* "checkpoints" */);
            v189 = i32(frame.sp + 0x30);
            i32(v20 + 0x6A68) = 0;
            for (;;) {
                call(f_003A7068, 0x152760, frame.sp, 0x3F5810 /* "point%d" */, i32(v20 + 0x6A68));
                v202 = call_at(i32(i32(v189) + 0x18), 0x152778, v189, frame.sp, 0);
                if (v202 != 0) {
                    v529 = v20 + i32(v20 + 0x6A68) * 0x220 + 0x28;
                    call(f_003A70E0, 0x152744, v202, 0x3F5818 /* "%f, %f" */, v529, v529 + 4);
                    i32(v20 + 0x6A68) = i32(v20 + 0x6A68) + 1;
                } else {
                    v206 = 0;
                    if (i32(v20 + 0x6A68) > 0) {
                        i32(frame.sp + 0xAC) = frame.sp + 0x60;
L152798:
                        for (;;) {
                            v209 = v206 + 1;
                            v214 = v20 + v206 * 0x220 + 0x28;
                            f32(v214 + 0x10) = f32(v214);
                            i32(v214 + 0x14) = 0;
                            f32(v214 + 0x18) = f32(v214 + 4);
                            r222 = call_f(f_00211D88, 0x1527CC, Num(f32(v214 + 0x10)), Num(f32(v214 + 0x18)));
                            v223 = i32(v20 + 0x6A68);
                            f32(v214 + 0x14) = r222;
                            v237 = v20 + modulo(v209, v223) * 0x220 + 0x28;
                            f32(v214 + 8) = f32(v237) - f32(v214);
                            r241 = f32(v237 + 4) - f32(v214 + 4);
                            f32(v214 + 0xC) = r241;
                            r242 = f32(v214 + 8);
                            r245 = sqrt(r242 * r242 + r241 * r241);
                            f32(v214 + 0x21C) = r245;
                            if (0.001f < r245) {
                                r249 = 1.0f / r245;
                                f32(v214 + 8) = r242 * r249;
                                f32(v214 + 0xC) = f32(v214 + 0xC) * r249;
                                r242 = f32(v214 + 8);
                            }
                            r253 = f32(v214 + 0xC);
                            f32(frame.sp) = r242;
                            f32(frame.sp + 8) = r253;
                            i32(frame.sp + 4) = 0;
                            u64(frame.sp + 0x10) = u64(v214 + 8);
                            v259 = 0x10;
                            i32(frame.sp + 0x44) = 0;
                            i = 0;
                            r266 = -f32(frame.sp + 0x10);
                            r267 = f32(frame.sp + 0x14);
                            v269 = v214 + 0x1C;
                            r271 = f32(frame.sp);
                            r273 = f32(frame.sp + 4);
                            r275 = f32(v214 + 0x18);
                            r276 = f32(v214 + 0x14);
                            r278 = f32(v214 + 0x10);
                            r280 = f32(frame.sp + 8);
                            f32(frame.sp + 0x10) = r267;
                            f32(frame.sp + 0x14) = r266;
                            v292 = i32(frame.sp + 0xAC);
                            f32(frame.sp + 0x50) = r278 + r267 * -3.5f + r271 * -3.5f;
                            f32(frame.sp + 0x58) = r275 + r266 * -3.5f + r280 * -3.5f;
                            f32(frame.sp + 0x54) = r276 + f32(frame.sp + 0x44) * -3.5f + r273 * -3.5f;
                            f32(frame.sp + 8) = r280 * 7.0f;
                            f32(frame.sp + 0x40) = r267 * 7.0f;
                            f32(frame.sp + 0x48) = r266 * 7.0f;
                            f32(frame.sp) = r271 * 7.0f;
                            f32(frame.sp + 4) = r273 * 7.0f;
                            call(f_003A5FD0, 0x152960, frame.sp + 0x60, 0, 0x40);
                            for (;;) {
                                r305 = f32(frame.sp + 0x40);
                                r307 = f32(frame.sp + 0x44);
                                v308 = (-1 < i ? i : i + 3) >> 2;
                                r309 = f32(frame.sp + 0x48);
                                r314 = f32(frame.sp + 0x50);
                                r317 = f32(frame.sp + 0x54);
                                r318 = to_float(v308) * 0.33333334f;
                                r319 = f32(frame.sp + 0x58);
                                r320 = f32(frame.sp);
                                r322 = to_float(i - v308 * 4) * 0.33333334f;
                                r323 = f32(frame.sp + 4);
                                r324 = f32(frame.sp + 8);
                                i32(v269 + 0x10) = -1;
                                i32(v269 + 0x14) = (int32_t)0xFF000000u;
                                i32(v269 + 0xC) = 0;
                                f32(v269) = r314 + r305 * r322 + r320 * r318;
                                f32(v269 + 4) = r317 + r307 * r322 + r323 * r318;
                                f32(v269 + 8) = r319 + r309 * r322 + r324 * r318;
                                if (call(f_00211CB8, 0x152A14, v269) == 0) {
                                    f32(v269 + 0x18) = r322;
                                } else {
                                    i32(v292) = 1;
                                    v259 = i;
                                    f32(v269 + 0x18) = r322;
                                }
                                ++i;
                                f32(v269 + 0x1C) = r318;
                                v292 += 4;
                                v269 += 0x20;
                                if (i >= 0x10) {
                                    v342 = v214 + 0x20;
                                    v344 = i32(v20 + 0x6A68);
                                    v345 = v342 + v259 * 0x20;
                                    v346 = i32(frame.sp + 0xAC);
                                    v347 = 0xF;
                                    for (;;) {
                                        if (i32(v346) != 0) {
                                            v350 = i32(v346 + 4);
                                        } else {
                                            f32(v342) = f32(v345);
                                            v350 = i32(v346 + 4);
                                        }
                                        if (v350 != 0) {
                                            v352 = i32(v346 + 8);
                                        } else {
                                            f32(v342 + 0x20) = f32(v345);
                                            v352 = i32(v346 + 8);
                                        }
                                        if (v352 != 0) {
                                            v354 = i32(v346 + 0xC);
                                        } else {
                                            f32(v342 + 0x40) = f32(v345);
                                            v354 = i32(v346 + 0xC);
                                        }
                                        if (v354 != 0) {
                                            v356 = i32(v346 + 0x10);
                                        } else {
                                            f32(v342 + 0x60) = f32(v345);
                                            v356 = i32(v346 + 0x10);
                                        }
                                        if (v356 != 0) {
                                            v358 = i32(v346 + 0x14);
                                        } else {
                                            f32(v342 + 0x80) = f32(v345);
                                            v358 = i32(v346 + 0x14);
                                        }
                                        if (v358 != 0) {
                                            v360 = i32(v346 + 0x18);
                                        } else {
                                            f32(v342 + 0xA0) = f32(v345);
                                            v360 = i32(v346 + 0x18);
                                        }
                                        if (v360 != 0) {
                                            v362 = i32(v346 + 0x1C);
                                        } else {
                                            f32(v342 + 0xC0) = f32(v345);
                                            v362 = i32(v346 + 0x1C);
                                        }
                                        if (v362 != 0) {
                                            v342 += 0x100;
                                        } else {
                                            f32(v342 + 0xE0) = f32(v345);
                                            v342 += 0x100;
                                        }
                                        v347 -= 8;
                                        v346 += 0x20;
                                        if (v347 < 0) {
                                            v206 = v209;
                                            if (v206 < v344) goto L152798;
                                            goto L152B18;
                                        }
                                    }
                                }
                            }
                        }
                    }
L152B18:
                    v365 = i32(frame.sp + 0xA8);
                    v366 = 0;
                    v367 = 1;
                    v368 = 0;
                    v369 = 1;
                    for (;;) {
                        v371 = v368 * 4;
                        v372 = v366 * 2 + v365;
                        v374 = v367 * 4;
                        i16(v372) = v371;
                        i16(v365 + v369 * 2) = v374;
                        i16(v365 + v366 * 2 + 4) = v371 + 1;
                        v387 = v366 + 5;
                        i16(v365 + v366 * 2 + 6) = v374;
                        i16(v365 + v366 * 2 + 8) = v371 + 1;
                        v366 += 6;
                        i16(v365 + v387 * 2) = v374 + 1;
                        v392 = v374 + 1;
                        v393 = v371 + 1;
                        v394 = v367 + 1;
                        v395 = v372 + 0xC;
                        v369 = v366 + 1;
                        v396 = 2;
                        for (;;) {
                            i16(v395) = v393;
                            i16(v365 + v369 * 2) = v392;
                            v402 = v371 + v396;
                            i16(v365 + v369 * 2 + 2) = v402;
                            i16(v365 + v369 * 2 + 4) = v392;
                            i16(v365 + v369 * 2 + 6) = v402;
                            i16(v365 + v369 * 2 + 8) = v374 + v396;
                            i16(v395 + 0xC) = v393 + 1;
                            v419 = v396 + 1;
                            i16(v365 + v366 * 2 + 0xE) = v392 + 1;
                            v422 = v371 + v419;
                            i16(v365 + v366 * 2 + 0x10) = v422;
                            v427 = v366 + 0xB;
                            i16(v365 + v366 * 2 + 0x12) = v392 + 1;
                            i16(v365 + v366 * 2 + 0x14) = v422;
                            v366 += 0xC;
                            v396 += 2;
                            i16(v365 + v427 * 2) = v374 + v419;
                            v395 += 0x18;
                            v369 = v366 + 1;
                            v392 += 2;
                            v393 += 2;
                            if (v396 >= 4) {
                                v367 = v394;
                                v368 = v367 - 1;
                                if (v367 < 4) break;
                                j = 0;
                                call(f_00151F60, 0x152CB8, kKeep, kKeep, kKeep, v367, v427, v365, v392, v393);
                                v443 = call(f_00355290, 0x152CC8, i32(0x3CD668), 0);
                                v447 = i32(setup_fix(i32(frame.sp + 0xA0) + 0x98C));
                                i32(v20 + 0x6AD8) = v443;
                                i32(v20 + 0x84EC) = 0;
                                i32(v20 + 0x84E8) = v447;
                                if (v447 <= 0) {
                                    v451 = i32(i32(frame.sp + 0xA4));
                                    v481 = i32(frame.sp + 0xA4);
                                } else {
                                    v451 = i32(i32(frame.sp + 0xA4));
                                    v452 = i32(frame.sp + 0xA0);
                                    for (;;) {
                                        v458 = v452 + j * 0x78;
                                        v462 = j * 0x30;
                                        i32(v462 + v20 + 0x6AE8) = v458 + 0x2C;
                                        f32(v462 + v20 + 0x6AFC) = -1.0f;
                                        i32(v462 + v20 + 0x6AF0) = 0;
                                        i32(v462 + v20 + 0x6AEC) = i32(v458 + 0x2C) != 0x51;
                                        v475 = j * 4;
                                        if (i32(j * 0x30 + v20 + 0x6AEC) != 0) {
                                            i32(v20 + 0x84EC) = i32(v20 + 0x84EC) + 1;
                                            v475 = j * 4;
                                        }
                                        i32(v20 + v475 + 0x82E8) = j;
                                        ++j;
                                        v452 = i32(frame.sp + 0xA0);
                                        if (j >= i32(v20 + 0x84E8)) {
                                            v481 = i32(frame.sp + 0xA4);
                                            break;
                                        }
                                    }
                                }
                                v484 = i32(v451 + 0x30);
                                i32(v20 + 0x84F4) = 0;
                                v488 = call_at(v484, 0x152DA8, v481, 0x3F5820 /* "gate_race" */, 0, kKeep, v451);
                                i32(v20 + 0x84F8) = v488;
                                if (v488 == 0) {
                                    i32(v20 + 0x84FC) = 0;
                                } else {
                                    f32(v20 + 0x84FC) = to_float(call(f_002E6AC0, 0x152DB8)) * 0.001f;
                                }
                                f32(v20 + 0x8504) = -1.0f;
                                f32(v20 + 0x8500) = -1.0f;
                                call(f_00151700, 0x152E00, frame.sp + 0x30, 2);
                                return ret(v20);
                            }
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(001523B0, 0)

static void decomp_00152E40(void) {
    Frame frame(0x20);
    int32_t v24;
    Num r26;
    call(f_00119290, 0x152E5C, 0x446F00);
    Num r12 = f32(0x3F0FF4);
    i32(0x446EE0) = 0x7F000000;
    f32(0x446ED8) = r12;
    i32(0x446ED4) = (int32_t)0xFFFF0000u;
    i32(0x446EFC) = (int32_t)0xFFFF0000u;
    i32(0x446EEC) = 0x7B;
    i32(0x446EE8) = 0;
    i32(0x446EF8) = 0;
    f32(0x446EDC) = r12;
    i32(0x446EF0) = 0;
    i32(0x446EF4) = 0;
    call(f_0039C890, 0x152EC0, Num(7.0f));
    v24 = result();
    r26 = result_f();
    Num r32 = -(r26 * 1.442695f);
    f32(0x446ED0) = r32;
    return ret_f(r32, v24);
}
DECOMP_PORT(00152E40, kDiffFloatRet)

static void decomp_00152EE8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x152F00, 4, 0x3F58D0 /* "P2PSM" */);
    i32(v6) = 0x3F5978;
    return ret(v6);
}
DECOMP_PORT(00152EE8, 0)

static void decomp_00152F20(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x152F3C, 0x58, 0x3F58C0 /* "P2PDriver" */);
    call(f_00197890, 0x152F48, v7);
    i32(v7 + 0x44) = 0;
    i32(v7) = 0x3F59B0;
    i32(v7 + 0x48) = 0;
    i32(v7 + 8) = 0;
    return ret(v7);
}
DECOMP_PORT(00152F20, 0)

static void decomp_00152F78(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v130;
    int32_t v34;
    int32_t v41;
    int32_t v44;
    int32_t v54;
    int32_t v67;
    int32_t v80;
    int32_t v93;
    int32_t v102;
    int32_t v116;
    call(f_0034F760, 0x152F9C);
    call(f_0034E4D8, 0x152FB0, Num(1.1f));
    call(f_0034DFE0, 0x152FB8, 8);
    call(f_0034F4A8, 0x152FC4, Num(f32(0x446ED0)));
    call(f_0034F8D0, 0x152FCC, i32(self + 0x6AD8));
    v34 = i32(self + 0x6A68) - 1;
    if (v34 != -1) {
        v41 = ~v34 & 3;
        v44 = v34 * 0x220 + self + 0x38;
        if (v41 != 0) {
            if (v41 < 3) {
                if (v41 < 2) {
                    v54 = v44 + 0xC;
                    if (call(f_0034F630, 0x153020, v44, Num(5.0f)) != 0) call(f_0034DB70, 0x153038, v54, kKeep, self + 0x6A6C, 0x36);
                    v44 -= 0x220;
                    --v34;
                }
                v67 = v44 + 0xC;
                if (call(f_0034F630, 0x153050, v44, Num(5.0f)) != 0) call(f_0034DB70, 0x153068, v67, kKeep, self + 0x6A6C, 0x36);
                v44 -= 0x220;
                --v34;
            }
            v80 = v44 + 0xC;
            if (call(f_0034F630, 0x153080, v44, Num(5.0f)) != 0) call(f_0034DB70, 0x153098, v80, kKeep, self + 0x6A6C, 0x36);
            --v34;
            v44 -= 0x220;
            if (v34 == -1) goto L153160;
        }
        for (;;) {
            v93 = v44 + 0xC;
            if (call(f_0034F630, 0x1530B8, v44, Num(5.0f)) != 0) call(f_0034DB70, 0x1530D0, v93, kKeep, self + 0x6A6C, 0x36);
            v102 = v44 - 0x214;
            if (call(f_0034F630, 0x1530E4, v44 - 0x220, Num(5.0f)) != 0) call(f_0034DB70, 0x1530FC, v102, kKeep, self + 0x6A6C, 0x36);
            v116 = v44 - 0x434;
            if (call(f_0034F630, 0x153110, v44 - 0x440, Num(5.0f)) != 0) call(f_0034DB70, 0x153128, v116, kKeep, self + 0x6A6C, 0x36);
            v130 = v44 - 0x654;
            if (call(f_0034F630, 0x15313C, v44 - 0x660, Num(5.0f)) != 0) call(f_0034DB70, 0x153154, v130, kKeep, self + 0x6A6C, 0x36);
            v34 -= 4;
            v44 -= 0x880;
            if (v34 == -1) break;
        }
    }
L153160:
    call(f_0034F888, 0x153168);
    call(f_0034E518, 0x153170);
    return tail(frame, f_0034F710);
}
DECOMP_PORT(00152F78, 0)

static void decomp_00153190(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x84F4) = 0;
    return;
}
DECOMP_PORT(00153190, 0)

static void decomp_00153198(void) {
    const int32_t self = arg(0);
    i32(self + 0x84F4) = 1;
    return ret(1);
}
DECOMP_PORT(00153198, 0)

static void decomp_001531A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x1531D0, b, 0, 0x620);
    int32_t v15 = i32(self + 0x84E8);
    i8(b + 8) = 0;
    i32(b) = v15;
    int32_t v16 = i32(self + 0x84E8);
    int32_t i = 0;
    if (v16 > 0) {
        for (;;) {
            int32_t v21 = i * 4;
            int32_t v24 = i * 0xC;
            ++i;
            i32(v24 + b + 0x10) = i32(self + v21 + 0x82E8) + 1;
            v16 = i < i32(self + 0x84E8);
            if (v16 == 0) break;
        }
    }
    return ret(v16);
}
DECOMP_PORT(001531A8, 0)

static void decomp_00153240(void) {
    Frame frame(0x1F0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v57;
    int32_t v11 = call(f_002112E8, 0x153264, b);
    int32_t contest_car = call(f_001BBED0, 0x153270, v11);
    int32_t v23 = call_at(i32(i32(contest_car) + 0x10), 0x153284, contest_car);
    if (i32(v23 + 0x8C) == 0) {
        if (i32(self + 0x84F8) == 0) {
            int32_t v83 = call(f_0011D750, 0x15334C, i32(self + v11 * 4 + 0x82E8) + 1, frame.sp);
            call(f_003A7068, 0x153364, frame.sp + 0xA0, 0x3F58A0 /* "You finished %s" */, v83);
            call(f_0011E960, 0x153370, frame.sp + 0xA0);
        } else {
            if (call(f_002E6A78, 0x1532B8, frame.sp + 0x1A0) == 0) {
                int32_t v65 = call(f_002971F8, 0x153314, frame.sp, Num(f32(self + 0x8504) - f32(self + 0x84FC)));
                call(f_003A7068, 0x153324, frame.sp + 0x20, 0x3F5888 /* "Missed the Time by %s" */, v65);
                v57 = frame.sp + 0x20;
            } else {
                int32_t v48 = call(f_002971F8, 0x1532DC, frame.sp, Num(f32(self + 0x84FC) - f32(self + 0x8504)));
                call(f_003A7068, 0x1532EC, frame.sp + 0x20, 0x3F5878 /* "You Won by %s" */, v48);
                v57 = frame.sp + 0x20;
            }
            call(f_0011E960, 0x153330, v57);
        }
    } else {
        call(f_0011E960, 0x15329C, 0x3F5860 /* "Your car is wrecked!" */);
    }
    return ret(1);
}
DECOMP_PORT(00153240, 0)

static void decomp_00153390(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v29;
    int32_t v63;
    if (i32(self + 0x84F8) != 0) {
        Num r18 = call_f(f_0011DC90, 0x1533CC, b);
        Num r26 = f32(self + 0x84FC) - (f32(kRaceClock) - f32(self + 0x8500));
        if (!(r26 < 0.0f)) {
            v29 = 0x3F5840 /* "Time remaining:" */;
        } else {
            v29 = 0x3F5830 /* "Time Over:" */;
        }
        call(f_0011B960, 0x153434, -1, 0xA, v29, Num(1.0f), Num(280.0f), r18);
        int32_t v49 = -12225;
        Num r53 = r18 - 23.0f;
        if (!(r26 < 0.0f)) {
            if (r26 < 10.0f) v49 = (int32_t)0xFFD6003Cu;
        } else {
            v49 = -1;
        }
        if (!(r26 < 0.0f)) {
            v63 = 0x3F5590;
        } else {
            v63 = 0x3F5858;
        }
        int32_t v67 = call(f_002971F8, 0x1534C4, frame.sp + 0x20, r26);
        call(f_003A7068, 0x1534E0, frame.sp, 0x3F5850 /* "%s%s" */, v63, v67);
        call(f_0011BB98, 0x153508, (int32_t)0xFF000000u, 9, frame.sp, Num(1.0f), Num(217.0f), Num(r53 - 2.0f));
        call(f_0011BB98, 0x153528, v49, 9, frame.sp, Num(1.0f), Num(215.0f), r53);
    }
    int32_t v111 = i32(self + 0x6AE4);
    if (v111 == 0) {
        int32_t v114 = call(f_002112E8, 0x15353C, b);
        int32_t v120 = call(f_00154648, 0x15354C, self, v114);
        int32_t v145 = call(f_00151D08, 0x1535A0, (int32_t)0xFF3F3FDFu, (int32_t)0xFFDF3F3Fu, Num(max(0.0f, min((f32(v114 * 0x30 + self + 0x6AFC) - 50.0f) / -46.5f, 1.0f))));
        v111 = call(f_0011C4A0, 0x1535B0, v120, b, v145);
    }
    return ret(v111);
}
DECOMP_PORT(00153390, 0)

static void decomp_001535D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v61;
    i32(b + 0x10D0) = 0;
    i32(b + 0x10D4) = -1;
    int32_t i = 0;
    if (i32(self + 0x84E8) <= 0) {
        v10 = self + 0x6AF8;
        v61 = i32(b + 0x10D4);
    } else {
        v10 = self + 0x6AF8;
        for (;;) {
            int32_t v25 = b + i * 0xA8 + 0x3980;
            i32(v25 + 4) = i32(self + i * 4 + 0x82E8) + 1;
            int32_t v27 = self + i * 0x30 + 0x6AE8;
            int32_t v28 = i32(v27 + 0x10);
            int32_t v29 = i32(self + 0x6ADC);
            int32_t v32 = 1 < v28 + 1 ? v28 + 1 : 1;
            i32(v25) = v32 >= v29 ? v29 : v32;
            int32_t v39 = i32(kRaceTick);
            if (i32(b + 0x10D0) < (v32 >= v29 ? v29 : v32)) {
                i32(b + 0x10D0) = v32 >= v29 ? v29 : v32;
                i32(b + 0x10D4) = i;
                v39 = i32(kRaceTick);
            }
            Num r40 = f32(v27 + 0x18);
            int32_t v42 = i32(v27 + 0x24);
            Num r43 = f32(v27 + 0x1C);
            int32_t v55 = i32(self + 0x84E8);
            ++i;
            f32(v25 + 0x1C) = to_float(i32(v27 + 0x20));
            f32(v25 + 0x10) = to_float(bits_of(r40)) * 0.016683351f;
            f32(v25 + 0x18) = to_float(v42) * 0.016683351f;
            f32(v25 + 0xC) = to_float(bits_of(r43)) * 0.016683351f;
            f32(v25 + 8) = to_float(v39 - v42) * 0.016683351f;
            i32(v25 + 0x14) = 0;
            if (i >= v55) {
                v61 = i32(b + 0x10D4);
                break;
            }
        }
    }
    i32(b + 0x10D8) = i32(self + 0x6ADC);
    int32_t v68 = i32(v61 * 0x30 + v10);
    i32(b + 0x10D0) = v68;
    return ret(v68);
}
DECOMP_PORT(001535D8, 0)

static void decomp_00153730(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = 0x218;
    if (i32(self + 0x84F8) == 0) v6 = call(f_0012A270, 0x15374C) < 2 ? 0x7FF : 0x7DF;
    return ret(v6);
}
DECOMP_PORT(00153730, 0)

static void decomp_00153768(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x6AE4));
}
DECOMP_PORT(00153768, 0)

static void decomp_00153770(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = 0;
    if (i32(self + 0x6AE0) != 0) v2 = i32(b * 0x30 + self + 0x6B10) != 0;
    return ret(v2);
}
DECOMP_PORT(00153770, 0)

static void decomp_00153798(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    int32_t v129;
    int32_t v132;
    int32_t v133;
    int32_t v134;
    int32_t v14;
    int32_t v17;
    int32_t i;
    int32_t v23;
    int32_t j;
    int32_t v36;
    int32_t v37;
    int32_t k;
    int32_t v40;
    int32_t v42;
    int32_t v52;
    int32_t v53;
    int32_t v56;
    int32_t v57;
    int32_t v60;
    int32_t v67;
    int32_t v79;
    int32_t car;
    int32_t car2;
    int32_t v89;
    Num r91;
    Num r97;
    Num r98;
    int32_t v100;
    Num r105;
    Num r106;
    Num r107;
    Num r109;
    Num r111;
    Num r112;
    Num r113;
    Num r114;
    Num r117;
    Num r118;
    int32_t v125;
    v14 = i32(self + 0x84F8);
    if (v14 == 0) {
        v17 = i32(self + 0x84E8);
    } else {
        v14 = call(f_002E6A68, 0x1537DC);
        v17 = i32(self + 0x84E8);
    }
    i = 0;
    if (v17 > 0) {
        v14 = 0x30;
        for (;;) {
            v23 = i * v14;
            ++i;
            i32(v23 + self + 0x6B0C) = i32(kRaceTick);
            i32(v23 + self + 0x6AF8) = -1;
            i32(v23 + self + 0x6AF4) = 0;
            i32(v23 + self + 0x6B14) = 0;
            i32(v23 + self + 0x6B08) = 0;
            i32(v23 + self + 0x6B04) = 0;
            i32(v23 + self + 0x6B00) = 0;
            i32(v23 + self + 0x6B10) = 1;
            v17 = i32(self + 0x84E8);
            v14 = 0x30;
            if (i >= v17) break;
        }
    }
    i32(self + 0x84F0) = 0;
    j = 0;
    if (v17 > 0) {
        v14 = j * 4;
        for (;;) {
            ++j;
            i32(self + v14 + 0x82E8) = -1;
            v17 = i32(self + 0x84E8);
            v14 = j * 4;
            if (j >= v17) break;
        }
    }
    v36 = v17;
    v37 = 0;
    if (v17 > 0) {
        for (;;) {
            k = 0;
            v40 = 0;
            if (v36 <= 0) {
                i32(frame.sp + 0x30) = v37 + 1;
                v129 = self + v37 * 4 + 0x82E8;
            } else {
                v42 = v37 * 4;
                i32(frame.sp + 0x30) = v37 + 1;
                for (;;) {
                    v52 = self + k * 0x30 + 0x6AE8;
                    v53 = self + v37 * 0x30 + 0x6AE8;
                    v56 = i32(v52 + 0x10) - i32(v53 + 0x10);
                    v57 = v56;
                    if (v56 == 0) {
                        v60 = i32(v52 + 0x28);
                        if (i32(v53 + 0x28) != 0) {
                            if (v60 != 0) {
                                v67 = i32(self + 0x6A68);
                                v79 = modulo(i32(v52 + 0xC) - i32(v52 + 8) + v67, v67 + 1) - modulo(i32(v53 + 0xC) - i32(v53 + 8) + v67, v67 + 1);
                                v57 = v79;
                                if (v79 == 0) {
                                    car = call(f_00179A08, 0x15394C, v37);
                                    car2 = call(f_00179A08, 0x153958, k);
                                    v89 = i32(v53 + 0xC);
                                    r91 = f32(car + 0x88);
                                    f32(frame.sp) = r91;
                                    r97 = -1.0f;
                                    r98 = f32(car + 0x90);
                                    v100 = i32(v52 + 0xC);
                                    f32(frame.sp + 4) = r98;
                                    r105 = f32(car2 + 0x88);
                                    r106 = f32(v89 * 0x220 + self + 0x28);
                                    f32(frame.sp + 0x10) = r105;
                                    r107 = r91 - r106;
                                    r109 = f32(car2 + 0x90);
                                    r111 = f32(v100 * 0x220 + self + 0x28);
                                    f32(frame.sp + 0x14) = r109;
                                    r112 = r105 - r111;
                                    r113 = f32(v89 * 0x220 + self + 0x2C);
                                    f32(frame.sp + 0x20) = r107;
                                    r114 = r98 - r113;
                                    f32(frame.sp + 0x24) = r114;
                                    r117 = f32(v100 * 0x220 + self + 0x2C);
                                    f32(frame.sp + 0x20) = r112;
                                    r118 = r109 - r117;
                                    f32(frame.sp + 0x24) = r118;
                                    if (0.0f < r107 * r107 + r114 * r114 - (r112 * r112 + r118 * r118)) r97 = 1.0f;
                                    v125 = to_int(r97);
                                    v17 = i32(self + 0x84E8);
                                    v57 = v125 != 0 ? v125 : v37 - k;
                                }
                            } else {
                                v57 = -1;
                            }
                        } else if (v60 != 0) {
                            v57 = 1;
                        } else {
                            v57 = i32(v53 + 0x2C) - i32(v52 + 0x2C);
                        }
                    }
                    ++k;
                    v40 = (0 < v57) + v40;
                    if (k >= v17) {
                        v129 = self + v42 + 0x82E8;
                        break;
                    }
                }
            }
            v37 = i32(frame.sp + 0x30);
            i32(v129) = v40;
            v17 = i32(self + 0x84E8);
            v14 = v37 < v17;
            v36 = v17;
            if (v14 == 0) break;
        }
    }
    v132 = v17;
    if (v17 > 0) {
        v14 = 0 - v132;
        v133 = v14 & 3;
        v134 = v132;
        if (v133 != 0) {
            v14 = 1;
            if (v133 < 3) {
                v14 = v14 < v133;
                v134 = (v14 != 0 ? v132 : v132 - 1) - 1;
            }
            --v134;
            if (v134 == 0) {
                i32(self + 0x6AE0) = 0;
                goto L153AC0;
            }
        }
        for (;;) {
            v134 -= 4;
            if (v134 == 0) break;
        }
    }
    i32(self + 0x6AE0) = 0;
L153AC0:
    i32(self + 0x6AE4) = 0;
    return ret(v14);
}
DECOMP_PORT(00153798, 0)

static void decomp_00153AF8(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v16;
    int32_t v23;
    int32_t contest_car;
    int32_t v38;
    int32_t car;
    Num r46;
    Num r49;
    Num r52;
    Num r53;
    Num r56;
    int32_t v58;
    int32_t v59;
    int32_t v61;
    int32_t v62;
    int32_t v63;
    int32_t v66;
    int32_t v67;
    int32_t v71;
    Num r74;
    int32_t v77;
    int32_t v78;
    int32_t v92;
    int32_t v100;
    int32_t v109;
    int32_t v111;
    int32_t j;
    int32_t v114;
    int32_t v119;
    int32_t v120;
    int32_t k;
    int32_t v123;
    int32_t v125;
    int32_t v135;
    int32_t v136;
    int32_t v139;
    int32_t v140;
    int32_t v143;
    int32_t v150;
    int32_t v162;
    int32_t car2;
    int32_t car3;
    int32_t v172;
    Num r174;
    Num r180;
    Num r181;
    int32_t v183;
    Num r188;
    Num r189;
    Num r190;
    Num r192;
    Num r194;
    Num r195;
    Num r196;
    Num r197;
    Num r200;
    Num r201;
    int32_t v208;
    int32_t v212;
    int32_t v216;
    int32_t v217;
    int32_t v222;
    int32_t v227;
    int32_t v228;
    int32_t v230;
    Num r255;
    i = 0;
    v16 = i32(self + 0x84E8);
    i32(frame.sp + 0x50) = 0;
    if (v16 > 0) {
        for (;;) {
            v23 = self + i * 0x30 + 0x6AE8;
            if (i32(v23 + 0x28) == 0) {
                i32(v23 + 0x28) = 0;
            } else {
                contest_car = call(f_001BBED0, 0x153B68, i);
                if (call_at(i32(i32(contest_car) + 0x3C), 0x153B7C, contest_car) == 0) {
                    v38 = call(f_00154648, 0x153B98, self, i);
                    car = call(f_00179A08, 0x153BA4, i);
                    r46 = f32(car + 0x88);
                    f32(frame.sp) = r46;
                    r49 = f32(car + 0x90);
                    f32(frame.sp + 4) = r49;
                    r52 = r49 - f32(v38 + 4);
                    r53 = r46 - f32(v38);
                    r56 = sqrt(r53 * r53 + r52 * r52);
                    f32(frame.sp + 0x14) = r52;
                    f32(frame.sp + 0x10) = r53;
                    f32(v23 + 0x14) = r56;
                    if (r56 < 5.0f) {
                        v58 = i32(self + 0x84F0);
                        v59 = i32(v23 + 0x28);
                        v61 = i32(self + 0x6A68);
                        v62 = i32(self + 0x6ADC);
                        if (v59 == 0) {
                            v63 = i32(v23 + 0xC);
                        } else {
                            v63 = i32(v23 + 0xC);
                            v66 = v63 + 1;
                            if (v63 != i32(v23 + 8)) goto L153CBC;
                            v67 = i32(v23 + 0x10);
                            i32(v23 + 0x10) = v67 + 1;
                            if (v67 + 1 > 0) {
                                v71 = i32(kRaceTick);
                                r74 = to_float(i32(v23 + 0x20));
                                v77 = v71 - i32(v23 + 0x24);
                                v78 = i32(v23 + 0x1C);
                                i32(v23 + 0x24) = v71;
                                i32(v23 + 0x1C) = v77 >= v78 ? v78 : v77;
                                i32(v23 + 0x18) = v77;
                                f32(v23 + 0x20) = bits(to_int(r74 + (to_float(v77) - r74) * (1.0f / to_float(v67 + 1))));
                            }
                            v92 = i32(kRaceTick);
                            if (i32(v23 + 0x10) < v62 && 0 >= v58) {
                                v66 = v63 + 1;
                                goto L153CBC;
                            }
                            i32(v23 + 0x28) = 0;
                            i32(v23 + 0x2C) = v92;
                        }
                        v66 = v63 + 1;
L153CBC:
                        i32(v23 + 0xC) = modulo(v66, v61);
                        if (v59 == 0) {
                            v100 = i32(frame.sp + 0x50);
                            goto L153CF0;
                        }
                        v100 = i32(frame.sp + 0x50);
                        if (i32(v23 + 0x28) != 0) goto L153CF0;
                        i32(self + 0x84F0) = i32(self + 0x84F0) + 1;
                    }
                    v100 = i32(frame.sp + 0x50);
L153CF0:
                    v16 = i32(self + 0x84E8);
                    i32(frame.sp + 0x50) = i32(v23 + 4) != 0 ? v100 + 1 : v100;
                } else {
                    v16 = i32(self + 0x84E8);
                    i32(v23 + 0x28) = 0;
                }
            }
            ++i;
            if (i >= v16) break;
        }
    }
    v109 = i32(self + 0x6AE4);
    if (v109 == 0) {
        v109 = i32(self + 0x84F4);
        v111 = i32(frame.sp + 0x50);
        if (v109 == 0) {
            j = 0;
            if (v16 > 0) {
                v114 = j * 4;
                for (;;) {
                    ++j;
                    i32(self + v114 + 0x82E8) = -1;
                    v16 = i32(self + 0x84E8);
                    v114 = j * 4;
                    if (j >= v16) break;
                }
            }
            v119 = v16;
            v120 = 0;
            if (v16 > 0) {
                for (;;) {
                    k = 0;
                    v123 = 0;
                    if (v119 <= 0) {
                        i32(frame.sp + 0x54) = v120 + 1;
                        v212 = self + v120 * 4 + 0x82E8;
                    } else {
                        v125 = v120 * 4;
                        i32(frame.sp + 0x54) = v120 + 1;
                        for (;;) {
                            v135 = self + k * 0x30 + 0x6AE8;
                            v136 = self + v120 * 0x30 + 0x6AE8;
                            v139 = i32(v135 + 0x10) - i32(v136 + 0x10);
                            v140 = v139;
                            if (v139 == 0) {
                                v143 = i32(v135 + 0x28);
                                if (i32(v136 + 0x28) != 0) {
                                    if (v143 != 0) {
                                        v150 = i32(self + 0x6A68);
                                        v162 = modulo(i32(v135 + 0xC) - i32(v135 + 8) + v150, v150 + 1) - modulo(i32(v136 + 0xC) - i32(v136 + 8) + v150, v150 + 1);
                                        v140 = v162;
                                        if (v162 == 0) {
                                            car2 = call(f_00179A08, 0x153E34, v120);
                                            car3 = call(f_00179A08, 0x153E40, k);
                                            v172 = i32(v136 + 0xC);
                                            r174 = f32(car2 + 0x88);
                                            f32(frame.sp + 0x20) = r174;
                                            r180 = -1.0f;
                                            r181 = f32(car2 + 0x90);
                                            v183 = i32(v135 + 0xC);
                                            f32(frame.sp + 0x24) = r181;
                                            r188 = f32(car3 + 0x88);
                                            r189 = f32(v172 * 0x220 + self + 0x28);
                                            f32(frame.sp + 0x30) = r188;
                                            r190 = r174 - r189;
                                            r192 = f32(car3 + 0x90);
                                            r194 = f32(v183 * 0x220 + self + 0x28);
                                            f32(frame.sp + 0x34) = r192;
                                            r195 = r188 - r194;
                                            r196 = f32(v172 * 0x220 + self + 0x2C);
                                            f32(frame.sp + 0x40) = r190;
                                            r197 = r181 - r196;
                                            f32(frame.sp + 0x44) = r197;
                                            r200 = f32(v183 * 0x220 + self + 0x2C);
                                            f32(frame.sp + 0x40) = r195;
                                            r201 = r192 - r200;
                                            f32(frame.sp + 0x44) = r201;
                                            if (0.0f < r190 * r190 + r197 * r197 - (r195 * r195 + r201 * r201)) r180 = 1.0f;
                                            v208 = to_int(r180);
                                            v16 = i32(self + 0x84E8);
                                            v140 = v208 != 0 ? v208 : v120 - k;
                                        }
                                    } else {
                                        v140 = -1;
                                    }
                                } else if (v143 != 0) {
                                    v140 = 1;
                                } else {
                                    v140 = i32(v136 + 0x2C) - i32(v135 + 0x2C);
                                }
                            }
                            ++k;
                            v123 = (0 < v140) + v123;
                            if (k >= v16) {
                                v212 = self + v125 + 0x82E8;
                                break;
                            }
                        }
                    }
                    v120 = i32(frame.sp + 0x54);
                    i32(v212) = v123;
                    v16 = i32(self + 0x84E8);
                    v119 = v16;
                    if (v120 >= v16) break;
                }
            }
            v109 = 0 - v16;
            if (v16 > 0) {
                v216 = v109 & 3;
                v217 = v16;
                if (v216 != 0) {
                    v109 = 1;
                    if (v216 < 3) {
                        v109 = v109 < v216;
                        v217 = (v109 != 0 ? v16 : v16 - 1) - 1;
                    }
                    --v217;
                    if (v217 == 0) goto L153F9C;
                }
                for (;;) {
                    v217 -= 4;
                    if (v217 == 0) break;
                }
            }
L153F9C:
            v222 = 0;
            if (v16 > 0) {
                v227 = self + 0x82E8;
                v228 = self + 0x6AE8;
                for (;;) {
                    v230 = i32(kRaceTick);
                    if (i32(v228 + 0x10) > 0) {
                        if (v230 != i32(v228 + 0x24)) {
                            ++v222;
                            goto L153FF8;
                        }
                        call(f_00200F70, 0x153FF0, v222, i32(v227), Num(to_float(i32(v228 + 0x18)) * 0.016683351f));
                        v16 = i32(self + 0x84E8);
                    }
                    ++v222;
L153FF8:
                    v227 += 4;
                    v109 = v222 < v16;
                    v228 += 0x30;
                    if (v109 == 0) break;
                }
            }
            v111 = i32(frame.sp + 0x50);
        }
        if (v111 == 0) {
            if (i32(self + 0x84F8) != 0 && i32(self + 0x84F4) == 0 && i32(self + 0x6AF8) >= i32(self + 0x6ADC)) {
                r255 = f32(kRaceClock) - f32(self + 0x8500);
                f32(self + 0x8504) = r255;
                call(f_002E6AA8, 0x154074, to_int(r255 * 1000.0f));
            }
            i32(self + 0x6AE4) = 1;
            v109 = call(f_00201938, 0x15408C, self + 0x82E8, i32(self + 0x84E8), 1);
        }
    }
    return ret(v109);
}
DECOMP_PORT(00153AF8, 0)

static void decomp_001540C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x6AE0) = 1;
    call(f_00201BB8, 0x1540E8, self + 0x82E8, i32(self + 0x84E8), 1);
    Num r15 = f32(kRaceClock);
    f32(self + 0x8500) = r15;
    return ret_f(r15, 0x3D0000);
}
DECOMP_PORT(001540C0, kDiffFloatRet)

static void decomp_00154108(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r64;
    Num r77;
    Num r84;
    Num r101;
    Num r113;
    Num r119;
    if (i32(self + 4) == 0) {
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp + 0x18) = self + 0x28;
        Num r58 = -10.0f;
        i32(frame.sp + 0x10) = i32(self + c * 0x30 + 0x6AF0);
        for (;;) {
            if (!(r58 < 0.0f)) {
                r84 = f32(frame.sp + 0x14);
                Num r87 = f32(i32(frame.sp + 0x18) + i32(frame.sp + 0x10) * 0x220 + 0x21C) - r84;
                if (!(r87 < r58)) {
                    r77 = r84 + r58;
                    break;
                }
                r58 -= r87;
                i32(frame.sp + 0x10) = call(f_001544C8, 0x154290, frame.sp + 0x10);
                f32(frame.sp + 0x14) = 0.0f;
            } else {
                r64 = f32(frame.sp + 0x14);
                if (!(r64 < -r58)) {
                    r77 = r64 + r58;
                    break;
                }
                r58 += r64;
                int32_t v67 = call(f_001544A0, 0x154238, frame.sp + 0x10);
                i32(frame.sp + 0x10) = v67;
                f32(frame.sp + 0x14) = f32(i32(frame.sp + 0x18) + v67 * 0x220 + 0x21C);
            }
        }
        f32(frame.sp + 0x14) = r77;
        int32_t v93 = 0;
        if (c > 0) {
            for (;;) {
                Num r97 = -10.0f;
                int32_t v98 = v93 + 1;
                for (;;) {
                    if (!(r97 < 0.0f)) {
                        r119 = f32(frame.sp + 0x14);
                        Num r122 = f32(i32(frame.sp + 0x18) + i32(frame.sp + 0x10) * 0x220 + 0x21C) - r119;
                        if (!(r122 < r97)) {
                            r113 = r119 + r97;
                            break;
                        }
                        r97 -= r122;
                        i32(frame.sp + 0x10) = call(f_001544C8, 0x154340, frame.sp + 0x10);
                        i32(frame.sp + 0x14) = 0;
                    } else {
                        r101 = f32(frame.sp + 0x14);
                        if (!(r101 < -r97)) {
                            r113 = r101 + r97;
                            break;
                        }
                        r97 += r101;
                        int32_t v104 = call(f_001544A0, 0x1542F0, frame.sp + 0x10);
                        i32(frame.sp + 0x10) = v104;
                        f32(frame.sp + 0x14) = f32(i32(frame.sp + 0x18) + v104 * 0x220 + 0x21C);
                    }
                }
                v93 = v98;
                f32(frame.sp + 0x14) = r113;
                if (v93 >= c) break;
            }
        }
        int32_t v131 = i32(frame.sp + 0x10);
        i32(v93 * 0x30 + self + 0x6AF0) = modulo(v131 + 1, i32(i32(frame.sp + 0x18) + 0x6A40));
        int32_t v142 = call(f_001544C8, 0x15438C, frame.sp + 0x10);
        int32_t v150 = i32(frame.sp + 0x18);
        int32_t v159 = v142 * 0x220 + v150;
        int32_t v164 = v150 + i32(frame.sp + 0x10) * 0x220;
        int32_t v167 = v131 * 0x220 + v150;
        Num r168 = f32(v167 + 4);
        Num r170 = f32(v167);
        Num r172 = f32(v159);
        Num r177 = max(0.0f, min(f32(frame.sp + 0x14) / f32(v164 + 0x21C), 1.0f));
        f32(frame.sp + 4) = r168 + (f32(v159 + 4) - r168) * r177;
        f32(frame.sp) = r170 + (r172 - r170) * r177;
        call(f_001D8F58, 0x154414, b, frame.sp, v164 + 8);
    } else {
        Num r24 = f32(self + 0x20);
        Num r28 = f32(self + 8);
        Num r30 = f32(self + 0xC);
        Num r31 = f32(self + 0x10);
        Num r40 = (r24 * 0.5f + (to_float(c) - to_float(i32(self + 0x84E8)) * 0.5f) * f32(self + 0x24)) / r24;
        f32(frame.sp + 4) = r30 + (f32(self + 0x14) - r30) * r40;
        f32(frame.sp) = r28 + (r31 - r28) * r40;
        call(f_001D8F58, 0x1541C0, b, frame.sp, self + 0x18);
    }
    i32(b + 0x44) = 2;
    return ret(1);
}
DECOMP_PORT(00154108, 0)

static void decomp_00154450(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F58D8;
    int32_t v12 = i32(self + 0x6AD8);
    i32(0x3CD6C0) = 0;
    call(f_00351320, 0x154484, v12);
    return tail(frame, f_001DA9C8, self, b);
}
DECOMP_PORT(00154450, 0)

static void decomp_001544A0(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(i32(self + 8) + 0x6A40);
    return ret(modulo(i32(self) + v3 - 1, v3));
}
DECOMP_PORT(001544A0, 0)

static void decomp_001544C8(void) {
    const int32_t self = arg(0);
    return ret(modulo(i32(self) + 1, i32(i32(self + 8) + 0x6A40)));
}
DECOMP_PORT(001544C8, 0)

static void decomp_001544E8(void) {
    Frame frame(0x60);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t e = arg(4);
    int32_t v6 = i32(0x3CD6C0);
    Num r14 = to_float(e);
    int32_t v17 = v6 + c * 0x30 + 0x6AF4;
    int32_t v18 = i32(v6 + 0x6A68);
    int32_t v30 = v6 + modulo(i32(v17) + v18 - 1, v18) * 0x220 + 0x28;
    u64(frame.sp) = u64(v30);
    u64(frame.sp + 0x10) = u64(v30 + 8);
    u64(frame.sp + 0x20) = u64(v6 + i32(v17) * 0x220 + 0x28);
    Num r41 = f32(frame.sp);
    Num r42 = f32(frame.sp + 4);
    Num r44 = f32(frame.sp + 0x20) - r41;
    Num r45 = f32(frame.sp + 0x24) - r42;
    f32(frame.sp + 0x30) = r44;
    Num r48 = sqrt(r44 * r44 + r45 * r45);
    f32(frame.sp + 0x34) = r45;
    if (r48 < r14 * 10.0f) r14 = 0.0f;
    Num r56 = 1.0f / r48;
    Num r58 = r14 * 10.0f / r48;
    f32(frame.sp + 0x34) = r45 * r56;
    f32(frame.sp + 0x30) = r44 * r56;
    f32(frame.sp + 0x44) = r42 + r45 * r58;
    f32(frame.sp + 0x40) = r41 + r44 * r58;
    call(f_001D8F58, 0x154614, b, frame.sp + 0x40, frame.sp + 0x30);
    return ret(1);
}
DECOMP_PORT(001544E8, 0)

static void decomp_00154628(void) {
    return ret(0);
}
DECOMP_PORT(00154628, 0)

static void decomp_00154630(void) {
    return ret(0);
}
DECOMP_PORT(00154630, 0)

static void decomp_00154638(void) {
    return ret(0);
}
DECOMP_PORT(00154638, 0)

static void decomp_00154640(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00148E68, self, b);
}
DECOMP_PORT(00154640, 0)

static void decomp_00154648(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(self + i32(b * 0x30 + self + 0x6AF4) * 0x220 + 0x28);
}
DECOMP_PORT(00154648, 0)

static void decomp_00154670(void) {
    Frame frame(0x220);
    const int32_t self = arg(0);
    Num r1024;
    Num r1027;
    Num r1034;
    Num r1043;
    Num r22;
    int32_t v27;
    Num r1049;
    Num r1052;
    Num r32;
    Num r1056;
    Num r1057;
    Num r1058;
    Num r36;
    int32_t v37;
    Num r1059;
    Num r1060;
    Num r1061;
    Num r1062;
    Num r1064;
    int32_t v43;
    Num r1066;
    Num r1070;
    int32_t v51;
    Num r1078;
    Num r62;
    Num r64;
    Num r65;
    Num r67;
    Num r1091;
    Num r69;
    Num r1096;
    Num r1100;
    Num r78;
    Num r79;
    Num r1103;
    Num r82;
    Num r1110;
    Num r1119;
    int32_t v97;
    Num r99;
    Num r100;
    Num r102;
    Num r1127;
    Num r104;
    Num r107;
    Num r1131;
    Num r1132;
    Num r1135;
    Num r113;
    Num r114;
    Num r1137;
    Num r116;
    Num r1138;
    Num r118;
    Num r1139;
    Num r1140;
    Num r1141;
    Num r122;
    Num r1143;
    Num r1145;
    Num r1146;
    Num r126;
    Num r1148;
    Num r128;
    Num r129;
    Num r130;
    Num r1150;
    Num r1152;
    Num r133;
    Num r1153;
    Num r1155;
    Num r1157;
    Num r1161;
    int32_t v141;
    Num r1166;
    Num r143;
    Num r1168;
    Num r145;
    Num r1171;
    Num r1172;
    Num r1173;
    Num r151;
    Num r152;
    Num r154;
    int32_t v156;
    Num r159;
    Num r1184;
    Num r1193;
    Num r172;
    Num r173;
    Num r174;
    Num r175;
    Num r1199;
    Num r1200;
    Num r1201;
    Num r1202;
    Num r1204;
    Num r1206;
    Num r1208;
    Num r1210;
    Num r187;
    Num r1212;
    int32_t v1213;
    Num r1214;
    Num r1215;
    Num r1216;
    Num r195;
    Num r198;
    Num r199;
    Num r1223;
    Num r205;
    Num r211;
    Num r217;
    Num r218;
    Num r219;
    Num r1244;
    Num r221;
    Num r1253;
    Num r233;
    Num r234;
    Num r1259;
    Num r236;
    Num r1261;
    Num r240;
    Num r1266;
    int32_t v243;
    Num r244;
    Num r245;
    Num r1268;
    Num r247;
    Num r1270;
    Num r1272;
    Num r1273;
    Num r251;
    Num r1274;
    Num r1275;
    Num r1279;
    Num r1281;
    Num r1282;
    Num r1283;
    Num r260;
    uint64_t v261;
    Num r1285;
    Num r1287;
    Num r1296;
    Num r1298;
    Num r276;
    Num r1303;
    Num r281;
    Num r283;
    Num r284;
    int32_t v1310;
    Num r1319;
    Num r1325;
    Num r302;
    Num r1326;
    Num r1327;
    Num r1328;
    Num r1330;
    Num r307;
    Num r1332;
    Num r1334;
    Num r1336;
    Num r1338;
    Num r1339;
    Num r316;
    Num r1340;
    Num r318;
    Num r319;
    Num r1341;
    Num r1348;
    Num r325;
    Num r326;
    Num r327;
    Num r328;
    Num r1363;
    Num r1366;
    Num r1367;
    Num r1370;
    Num r1371;
    Num r1374;
    Num r1380;
    Num r1381;
    Num r1383;
    Num r360;
    Num r361;
    Num r363;
    Num r1392;
    Num r371;
    Num r374;
    Num r377;
    Num r1403;
    Num r1404;
    Num r1406;
    Num r386;
    Num r392;
    Num r393;
    Num r1417;
    Num r1422;
    Num r399;
    Num r400;
    Num r401;
    Num r402;
    Num r1424;
    Num r1425;
    Num r1429;
    Num r1430;
    Num r1432;
    Num r1441;
    Num r1446;
    Num r1447;
    Num r1449;
    Num r1453;
    Num r436;
    Num r445;
    Num r451;
    Num r452;
    int32_t v1477;
    Num r1480;
    Num r458;
    Num r459;
    Num r460;
    Num r461;
    Num r462;
    Num r464;
    int32_t v1489;
    Num r467;
    Num r1492;
    Num r470;
    int32_t v1494;
    Num r473;
    Num r1498;
    int32_t v1499;
    Num r476;
    Num r1506;
    Num r1507;
    Num r1509;
    Num r486;
    Num r1511;
    Num r490;
    Num r1517;
    Num r499;
    Num r1523;
    Num r1524;
    Num r1526;
    Num r1527;
    Num r1528;
    Num r1535;
    Num r1539;
    int32_t v1540;
    Num r1541;
    Num r1542;
    Num r519;
    Num r520;
    Num r1543;
    Num r1544;
    Num r1545;
    Num r525;
    int32_t v1549;
    Num r530;
    Num r533;
    int32_t v1558;
    Num r1563;
    Num r540;
    Num r1565;
    Num r549;
    Num r1576;
    Num r1578;
    Num r555;
    Num r558;
    int32_t v1584;
    Num r562;
    Num r563;
    Num r564;
    Num r565;
    Num r566;
    Num r567;
    Num r568;
    Num r570;
    Num r572;
    Num r576;
    Num r1605;
    Num r584;
    Num r1614;
    Num r597;
    Num r602;
    Num r606;
    Num r609;
    int32_t v1638;
    Num r616;
    Num r625;
    Num r633;
    Num r637;
    Num r638;
    Num r641;
    Num r643;
    Num r644;
    Num r645;
    Num r646;
    Num r647;
    Num r649;
    Num r651;
    Num r652;
    Num r654;
    Num r656;
    Num r658;
    Num r659;
    Num r661;
    Num r663;
    Num r667;
    Num r672;
    Num r674;
    Num r677;
    Num r678;
    Num r679;
    Num r690;
    Num r699;
    Num r705;
    Num r706;
    Num r707;
    Num r708;
    Num r710;
    Num r712;
    Num r714;
    Num r716;
    Num r718;
    Num r719;
    Num r720;
    Num r721;
    Num r728;
    Num r749;
    Num r758;
    Num r764;
    Num r766;
    Num r771;
    Num r773;
    Num r775;
    Num r777;
    Num r778;
    Num r779;
    Num r780;
    Num r784;
    Num r786;
    Num r787;
    Num r788;
    Num r790;
    Num r792;
    Num r801;
    Num r803;
    Num r808;
    Num r815;
    Num r824;
    Num r830;
    Num r831;
    Num r832;
    Num r833;
    Num r835;
    Num r837;
    Num r839;
    Num r841;
    Num r843;
    Num r844;
    Num r845;
    Num r846;
    Num r853;
    Num r869;
    Num r870;
    Num r872;
    Num r874;
    Num r875;
    Num r878;
    Num r884;
    Num r885;
    Num r887;
    Num r896;
    Num r907;
    Num r909;
    Num r919;
    Num r926;
    Num r931;
    Num r943;
    Num r947;
    Num r960;
    Num r961;
    Num r967;
    Num r969;
    Num r972;
    Num r974;
    Num r976;
    Num r977;
    Num r981;
    Num r982;
    Num r983;
    Num r987;
    Num r988;
    Num r989;
    Num r993;
    Num r994;
    Num r997;
    Num r998;
    Num r1014;
    Num r1019;
    r22 = 0.0f;
    call(f_00144BC0, 0x1546CC, self + 0x44);
    v27 = i32(self + 8);
    i32(frame.sp + 0x130) = v27 + 0x64;
    r32 = f32(v27 + 0x84);
    r36 = f32(v27 + 0x90);
    v37 = i32(self + 4);
    f32(frame.sp) = f32(v27 + 0x88) + f32(v27 + 0x7C) * 5.0f;
    f32(frame.sp + 4) = r36 + r32 * 5.0f;
    if (call(f_00157908, 0x154710, v37) != 0) {
        v43 = i32(self + 0x40);
        if (v43 <= 0) {
            v51 = i32(self + 4);
            f32(frame.sp + 0x20) = f32(v27 + 0x88);
            f32(frame.sp + 0x24) = f32(v27 + 0x90);
            call(f_00157958, 0x15476C, v51, frame.sp + 0x30, frame.sp + 0x40);
            if (i32(self + 0x3C) == -100) {
                i32(frame.sp + 0x138) = self + 0x14;
            } else {
                r62 = f32(frame.sp + 0x20);
                r64 = f32(0x3CD704);
                r65 = f32(self + 0x34) - r62;
                r67 = f32(frame.sp + 0x24);
                r69 = f32(self + 0x38) - r67;
                f32(frame.sp + 0x50) = r65;
                f32(frame.sp + 0x54) = r69;
                if (r64 * r64 < r65 * r65 + r69 * r69) {
                    i32(frame.sp + 0x138) = self + 0x14;
                } else {
                    i32(frame.sp + 0x138) = self + 0x14;
                    r78 = f32(self + 0x14);
                    r79 = f32(frame.sp + 0x34) - f32(self + 0x18);
                    r82 = f32(frame.sp + 0x30) - r78;
                    f32(frame.sp + 0x54) = r79;
                    f32(frame.sp + 0x50) = r82;
                    if (abs(r82 * r82 + r79 * r79) <= 1.1920929e-07f) goto L154B14;
                }
            }
            u64(self + 0xC) = u64(frame.sp + 0x20);
            v97 = i32(self + 8);
            f32(self + 0x1C) = f32(v97 + 0x104);
            r99 = f32(v97 + 0x10C);
            f32(self + 0x20) = r99;
            r100 = f32(self + 0x1C);
            r102 = r100 * r100 + r99 * r99;
            r104 = f32(frame.sp + 0x34);
            if (0.01f < r102) {
                r107 = rsqrt(1.0f, r102);
                f32(self + 0x1C) = r100 * r107;
                f32(self + 0x20) = f32(self + 0x20) * r107;
                r104 = f32(frame.sp + 0x34);
            }
            r113 = f32(frame.sp + 0x24);
            r114 = f32(frame.sp + 0x30) - f32(frame.sp + 0x20);
            u64(self + 0x14) = u64(frame.sp + 0x30);
            r116 = r104 - r113;
            r118 = r114 * r114 + r116 * r116;
            f32(frame.sp + 0x50) = r114;
            f32(frame.sp + 0x54) = r116;
            if (0.01f < r118) {
                r122 = rsqrt(1.0f, r118);
                f32(frame.sp + 0x54) = r116 * r122;
                f32(frame.sp + 0x50) = r114 * r122;
            }
            r126 = f32(frame.sp + 0x50);
            r128 = f32(frame.sp + 0x40);
            r129 = f32(frame.sp + 0x54);
            r130 = f32(frame.sp + 0x44);
            r133 = r126 * r128 + r129 * r130;
            if (!(r133 < f32(0x3CD6DC))) {
                v141 = self + 0x24;
                if (!(f32(0x3CD6D8) < r133)) {
                    u64(self + 0x24) = u64(frame.sp + 0x40);
                } else {
                    r151 = r130 + r129;
                    f32(self + 0x24) = r128 + r126;
                    f32(v141 + 4) = r151;
                    r152 = f32(self + 0x24);
                    r154 = r152 * r152 + r151 * r151;
                    v156 = i32(frame.sp + 0x138);
                    if (!(0.01f < r154)) goto L154A18;
                    r159 = rsqrt(1.0f, r154);
                    f32(self + 0x24) = r152 * r159;
                    f32(v141 + 4) = f32(v141 + 4) * r159;
                }
            } else {
                u64(self + 0x24) = u64(frame.sp + 0x50);
                v141 = self + 0x24;
                if (!(0.0f < r126 * r130 - r129 * r128)) {
                    r145 = f32(self + 0x24);
                    f32(self + 0x24) = f32(v141 + 4);
                    f32(v141 + 4) = -r145;
                } else {
                    r143 = f32(self + 0x24);
                    f32(self + 0x24) = -f32(v141 + 4);
                    f32(v141 + 4) = r143;
                }
            }
            v156 = i32(frame.sp + 0x138);
L154A18:
            r172 = f32(self + 0x10) - f32(v156 + 4);
            r173 = f32(0x3CD6D4);
            r174 = f32(self + 0xC) - f32(self + 0x14);
            r175 = f32(0x3CD6D0);
            f32(frame.sp + 0x64) = r172;
            f32(frame.sp + 0x60) = r174;
            r187 = f32(self + 0x10) - f32(i32(frame.sp + 0x138) + 4);
            r195 = f32(self + 0x1C);
            f32(frame.sp + 0x64) = r187;
            r198 = (r175 + (1.0f - r175) * max(0.0f, min((r174 * r174 + r172 * r172) / r173, 1.0f))) * sqrt(r174 * r174 + r187 * r187);
            r199 = f32(0x3CD6C8) * r198;
            f32(self + 0x1C) = r195 * r199;
            f32(self + 0x20) = f32(self + 0x20) * r199;
            r205 = f32(0x3CD6CC) * r198;
            f32(self + 0x24) = f32(self + 0x24) * r205;
            f32(v141 + 4) = f32(v141 + 4) * r205;
            r211 = call_f(f_00157038, 0x154AEC, self + 0xC, Num(0.0f), Num(1.0f));
            f32(self + 0x2C) = r211;
            i32(self + 0x3C) = -99;
            f32(self + 0x30) = 1.0f / max(1.0f, r211);
            r62 = f32(frame.sp + 0x20);
            r67 = f32(frame.sp + 0x24);
            r78 = f32(self + 0x14);
L154B14:
            r217 = r62 - r78;
            r218 = f32(0x3CD700);
            r219 = f32(i32(frame.sp + 0x138) + 4);
            f32(frame.sp + 0x50) = r217;
            r221 = r67 - r219;
            f32(frame.sp + 0x54) = r221;
            if (!(r217 * r217 + r221 * r221 < r218 * r218)) {
                r276 = f32(i32(self + 8) + 0x1B64);
                i32(frame.sp + 0x13C) = i32(frame.sp + 0x130) + 0x18;
                r281 = 0.0f;
                r283 = -1.0f;
                r284 = 0.0f;
                i32(frame.sp + 0x134) = frame.sp + 0x80;
                r302 = abs(0.0f);
                for (;;) {
                    if (!(r302 <= 1.1920929e-07f)) {
                        if (!(abs(r284 - 1.0f) <= 1.1920929e-07f)) {
                            r316 = r284 * r284;
                            r318 = r284 * r316;
                            r319 = r316 * 3.0f;
                            r325 = r318 - r316;
                            r326 = r318 * -2.0f + r319;
                            r327 = r318 + r318 - r319 + 1.0f;
                            r328 = r318 - (r316 + r316) + r284;
                            f32(frame.sp + 0x70) = f32(self + 0xC) * r327;
                            f32(frame.sp + 0x74) = f32(self + 0x10) * r327;
                            f32(frame.sp + 0x70) = f32(frame.sp + 0x70) + f32(self + 0x14) * r326;
                            f32(frame.sp + 0x74) = f32(frame.sp + 0x74) + f32(self + 0x18) * r326;
                            f32(frame.sp + 0x70) = f32(frame.sp + 0x70) + f32(self + 0x1C) * r328;
                            f32(frame.sp + 0x74) = f32(frame.sp + 0x74) + f32(self + 0x20) * r328;
                            f32(frame.sp + 0x70) = f32(frame.sp + 0x70) + f32(self + 0x24) * r325;
                            f32(frame.sp + 0x74) = f32(frame.sp + 0x74) + f32(self + 0x28) * r325;
                            r307 = f32(frame.sp + 0x74);
                        } else {
                            u64(frame.sp + 0x70) = u64(self + 0x14);
                            r307 = f32(frame.sp + 0x74);
                        }
                    } else {
                        u64(frame.sp + 0x70) = u64(self + 0xC);
                        r307 = f32(frame.sp + 0x74);
                    }
                    r360 = f32(frame.sp + 0x20) - f32(frame.sp + 0x70);
                    r361 = f32(frame.sp + 0x24) - r307;
                    r363 = r360 * r360 + r361 * r361;
                    f32(frame.sp + 0x80) = r360;
                    f32(frame.sp + 0x84) = r361;
                    if (!(r283 < 0.0f) && !(r363 < r281)) {
                        r284 += 0.11111111f;
                    } else {
                        r281 = r363;
                        r283 = r284;
                        r284 += 0.11111111f;
                    }
                    if (!(r284 <= 1.0f)) {
                        r371 = max(0.0f, r283 - 0.11111111f);
                        r374 = min(1.0f, r283 + 0.11111111f);
                        if (!(abs(r371) <= 1.1920929e-07f)) {
                            if (!(abs(r371 - 1.0f) <= 1.1920929e-07f)) {
                                r386 = r371 * r371;
                                r392 = r371 * r386;
                                r393 = r386 * 3.0f;
                                r399 = r392 * -2.0f + r393;
                                r400 = r392 - (r386 + r386) + r371;
                                r401 = r392 + r392 - r393 + 1.0f;
                                r402 = r392 - r386;
                                f32(frame.sp + 0x70) = f32(self + 0xC) * r401;
                                f32(frame.sp + 0x74) = f32(self + 0x10) * r401;
                                f32(frame.sp + 0x70) = f32(frame.sp + 0x70) + f32(self + 0x14) * r399;
                                f32(frame.sp + 0x74) = f32(frame.sp + 0x74) + f32(self + 0x18) * r399;
                                f32(frame.sp + 0x70) = f32(frame.sp + 0x70) + f32(self + 0x1C) * r400;
                                f32(frame.sp + 0x74) = f32(frame.sp + 0x74) + f32(self + 0x20) * r400;
                                f32(frame.sp + 0x70) = f32(frame.sp + 0x70) + f32(self + 0x24) * r402;
                                f32(frame.sp + 0x74) = f32(frame.sp + 0x74) + f32(self + 0x28) * r402;
                                r377 = abs(r374);
                            } else {
                                u64(frame.sp + 0x70) = u64(self + 0x14);
                                r377 = abs(r374);
                            }
                        } else {
                            u64(frame.sp + 0x70) = u64(self + 0xC);
                            r377 = abs(r374);
                        }
                        if (!(r377 <= 1.1920929e-07f)) {
                            if (!(abs(r374 - 1.0f) <= 1.1920929e-07f)) {
                                r445 = r374 * r374;
                                r451 = r374 * r445;
                                r452 = r445 * 3.0f;
                                r458 = r451 * -2.0f + r452;
                                r459 = r451 - (r445 + r445) + r374;
                                r460 = r451 + r451 - r452 + 1.0f;
                                r461 = r451 - r445;
                                r462 = f32(self + 0xC) * r460;
                                f32(frame.sp + 0x90) = r462;
                                r464 = f32(self + 0x10) * r460;
                                f32(frame.sp + 0x94) = r464;
                                r467 = r462 + f32(self + 0x14) * r458;
                                f32(frame.sp + 0x90) = r467;
                                r470 = r464 + f32(self + 0x18) * r458;
                                f32(frame.sp + 0x94) = r470;
                                r473 = r467 + f32(self + 0x1C) * r459;
                                f32(frame.sp + 0x90) = r473;
                                r476 = r470 + f32(self + 0x20) * r459;
                                f32(frame.sp + 0x94) = r476;
                                f32(frame.sp + 0x90) = r473 + f32(self + 0x24) * r461;
                                f32(frame.sp + 0x94) = r476 + f32(self + 0x28) * r461;
                                r436 = f32(frame.sp + 0x90);
                            } else {
                                u64(frame.sp + 0x90) = u64(self + 0x14);
                                r436 = f32(frame.sp + 0x90);
                            }
                        } else {
                            u64(frame.sp + 0x90) = u64(self + 0xC);
                            r436 = f32(frame.sp + 0x90);
                        }
                        r486 = f32(frame.sp + 0x70) - r436;
                        r490 = f32(frame.sp + 0x74) - f32(frame.sp + 0x94);
                        f32(frame.sp + 0xA0) = r486;
                        f32(frame.sp + 0xA4) = r490;
                        if (!(0.05f < r486 * r486 + r490 * r490)) {
                            r499 = r283;
                        } else {
                            r499 = call_f(f_00156B60, 0x15515C, self + 0xC, frame.sp + 0x20, r371, r374);
                        }
                        r519 = max(0.0f, min(r499 + (f32(0x3CD708) + r276 * f32(0x3CD70C)) * f32(self + 0x30), 1.0f));
                        r520 = r519 * 20.0f;
                        r525 = call_f(f_0039BC58, 0x1551C4, r520) * 0.05f;
                        r530 = call_f(f_0039BA50, 0x1551D0, r520) * 0.05f;
                        if (!(r525 == r530)) {
                            r533 = abs(r525);
                        } else {
                            if (!(r530 == 1.0f)) {
                                r530 += 0.05f;
                            } else {
                                r525 -= 0.05f;
                            }
                            r533 = abs(r525);
                        }
                        if (!(r533 <= 1.1920929e-07f)) {
                            if (!(abs(r525 - 1.0f) <= 1.1920929e-07f)) {
                                r549 = r525 * r525;
                                r555 = r525 * 6.0f;
                                r558 = f32(self + 0x10);
                                r562 = f32(self + 0x14);
                                r563 = r549 * 6.0f - r555;
                                r564 = f32(self + 0x18);
                                r565 = r549 * -6.0f + r555;
                                r566 = f32(self + 0x24);
                                r567 = r549 * 3.0f;
                                r568 = f32(self + 0x1C);
                                r570 = f32(self + 0x20);
                                r572 = f32(self + 0x28);
                                f32(frame.sp + 0xB0) = f32(self + 0xC) * r563;
                                r576 = r567 - (r525 + r525);
                                f32(frame.sp + 0xB4) = r558 * r563;
                                r584 = r567 - r525 * 4.0f + 1.0f;
                                f32(frame.sp + 0xB0) = f32(frame.sp + 0xB0) + r562 * r565;
                                f32(frame.sp + 0xB4) = f32(frame.sp + 0xB4) + r564 * r565;
                                f32(frame.sp + 0xB0) = f32(frame.sp + 0xB0) + r568 * r584;
                                f32(frame.sp + 0xB4) = f32(frame.sp + 0xB4) + r570 * r584;
                                f32(frame.sp + 0xB0) = f32(frame.sp + 0xB0) + r566 * r576;
                                f32(frame.sp + 0xB4) = f32(frame.sp + 0xB4) + r572 * r576;
                                r540 = f32(frame.sp + 0xB0);
                            } else {
                                u64(frame.sp + 0xB0) = u64(self + 0x24);
                                r540 = f32(frame.sp + 0xB0);
                            }
                        } else {
                            u64(frame.sp + 0xB0) = u64(self + 0x1C);
                            r540 = f32(frame.sp + 0xB0);
                        }
                        r597 = f32(frame.sp + 0xB4);
                        r602 = r540 * r540 + r597 * r597;
                        if (!(0.01f < r602)) {
                            r609 = abs(r530);
                        } else {
                            r606 = rsqrt(1.0f, r602);
                            f32(frame.sp + 0xB4) = r597 * r606;
                            f32(frame.sp + 0xB0) = r540 * r606;
                            r609 = abs(r530);
                        }
                        if (!(r609 <= 1.1920929e-07f)) {
                            if (!(abs(r530 - 1.0f) <= 1.1920929e-07f)) {
                                r625 = r530 * r530;
                                r633 = r625 * 3.0f;
                                r637 = f32(self + 0xC);
                                r638 = r530 * 6.0f;
                                r641 = f32(self + 0x14);
                                r643 = f32(self + 0x18);
                                r644 = r625 * -6.0f + r638;
                                r645 = f32(self + 0x1C);
                                r646 = r625 * 6.0f - r638;
                                r647 = f32(self + 0x20);
                                r649 = f32(self + 0x24);
                                r651 = f32(self + 0x28);
                                r652 = f32(self + 0x10) * r646;
                                r654 = r633 - r530 * 4.0f + 1.0f;
                                f32(frame.sp + 0xC4) = r652;
                                r656 = r637 * r646 + r641 * r644;
                                r658 = r652 + r643 * r644;
                                r659 = r633 - (r530 + r530);
                                f32(frame.sp + 0xC0) = r656;
                                f32(frame.sp + 0xC4) = r658;
                                r661 = r656 + r645 * r654;
                                r663 = r658 + r647 * r654;
                                f32(frame.sp + 0xC0) = r661;
                                f32(frame.sp + 0xC4) = r663;
                                f32(frame.sp + 0xC4) = r663 + r651 * r659;
                                f32(frame.sp + 0xC0) = r661 + r649 * r659;
                                r616 = f32(frame.sp + 0xC0);
                            } else {
                                u64(frame.sp + 0xC0) = u64(self + 0x24);
                                r616 = f32(frame.sp + 0xC0);
                            }
                        } else {
                            u64(frame.sp + 0xC0) = u64(self + 0x1C);
                            r616 = f32(frame.sp + 0xC0);
                        }
                        r667 = f32(frame.sp + 0xC4);
                        r672 = r616 * r616 + r667 * r667;
                        r674 = f32(frame.sp + 0xB0);
                        if (0.01f < r672) {
                            r677 = rsqrt(1.0f, r672);
                            r678 = r667 * r677;
                            r679 = r616 * r677;
                            f32(frame.sp + 0xC4) = r678;
                            r667 = r678;
                            f32(frame.sp + 0xC0) = r679;
                            r616 = r679;
                            r674 = f32(frame.sp + 0xB0);
                        }
                        f32(frame.sp + 0xD0) = r616 - r674;
                        f32(frame.sp + 0xD4) = r667 - f32(frame.sp + 0xB4);
                        if (!(abs(r525) <= 1.1920929e-07f)) {
                            if (!(abs(r525 - 1.0f) <= 1.1920929e-07f)) {
                                r699 = r525 * r525;
                                r705 = r525 * r699;
                                r706 = f32(self + 0x10);
                                r707 = r699 * 3.0f;
                                r708 = f32(self + 0x14);
                                r710 = f32(self + 0x18);
                                r712 = f32(self + 0x1C);
                                r714 = f32(self + 0x20);
                                r716 = f32(self + 0x24);
                                r718 = f32(self + 0x28);
                                r719 = r705 * -2.0f + r707;
                                r720 = r705 - (r699 + r699) + r525;
                                r721 = r705 + r705 - r707 + 1.0f;
                                f32(frame.sp + 0xE0) = f32(self + 0xC) * r721;
                                f32(frame.sp + 0xE4) = r706 * r721;
                                r728 = r705 - r699;
                                f32(frame.sp + 0xE0) = f32(frame.sp + 0xE0) + r708 * r719;
                                f32(frame.sp + 0xE4) = f32(frame.sp + 0xE4) + r710 * r719;
                                f32(frame.sp + 0xE0) = f32(frame.sp + 0xE0) + r712 * r720;
                                f32(frame.sp + 0xE4) = f32(frame.sp + 0xE4) + r714 * r720;
                                f32(frame.sp + 0xE0) = f32(frame.sp + 0xE0) + r716 * r728;
                                f32(frame.sp + 0xE4) = f32(frame.sp + 0xE4) + r718 * r728;
                                r690 = abs(r530);
                            } else {
                                u64(frame.sp + 0xE0) = u64(self + 0x14);
                                r690 = abs(r530);
                            }
                        } else {
                            u64(frame.sp + 0xE0) = u64(self + 0xC);
                            r690 = abs(r530);
                        }
                        if (!(r690 <= 1.1920929e-07f)) {
                            if (!(abs(r530 - 1.0f) <= 1.1920929e-07f)) {
                                r758 = r530 * r530;
                                r764 = r530 * r758;
                                r766 = r758 * 3.0f;
                                r771 = f32(self + 0x1C);
                                r773 = f32(self + 0x20);
                                r775 = f32(self + 0x24);
                                r777 = f32(self + 0x28);
                                r778 = r764 * -2.0f + r766;
                                r779 = r764 - (r758 + r758) + r530;
                                r780 = r764 + r764 - r766 + 1.0f;
                                r784 = f32(self + 0x10) * r780;
                                r786 = f32(self + 0xC) * r780 + f32(self + 0x14) * r778;
                                r787 = r784 + f32(self + 0x18) * r778;
                                f32(frame.sp + 0xF4) = r784;
                                r788 = r764 - r758;
                                f32(frame.sp + 0xF0) = r786;
                                f32(frame.sp + 0xF4) = r787;
                                r790 = r786 + r771 * r779;
                                r792 = r787 + r773 * r779;
                                f32(frame.sp + 0xF0) = r790;
                                f32(frame.sp + 0xF4) = r792;
                                f32(frame.sp + 0xF4) = r792 + r777 * r788;
                                f32(frame.sp + 0xF0) = r790 + r775 * r788;
                                r749 = r525 + r530;
                            } else {
                                u64(frame.sp + 0xF0) = u64(self + 0x14);
                                r749 = r525 + r530;
                            }
                        } else {
                            u64(frame.sp + 0xF0) = u64(self + 0xC);
                            r749 = r525 + r530;
                        }
                        r801 = r749 * 0.5f;
                        r803 = f32(frame.sp + 0xE0) - f32(frame.sp + 0xF0);
                        r808 = f32(frame.sp + 0xE4) - f32(frame.sp + 0xF4);
                        f32(frame.sp + 0x100) = r803;
                        f32(frame.sp + 0x104) = r808;
                        if (!(abs(r801) <= 1.1920929e-07f)) {
                            if (!(abs(r801 - 1.0f) <= 1.1920929e-07f)) {
                                r824 = r801 * r801;
                                r830 = r801 * r824;
                                r831 = f32(self + 0x10);
                                r832 = r824 * 3.0f;
                                r833 = f32(self + 0x14);
                                r835 = f32(self + 0x18);
                                r837 = f32(self + 0x1C);
                                r839 = f32(self + 0x20);
                                r841 = f32(self + 0x24);
                                r843 = f32(self + 0x28);
                                r844 = r830 * -2.0f + r832;
                                r845 = r830 - (r824 + r824) + r801;
                                r846 = r830 + r830 - r832 + 1.0f;
                                f32(frame.sp + 0x110) = f32(self + 0xC) * r846;
                                f32(frame.sp + 0x114) = r831 * r846;
                                r853 = r830 - r824;
                                f32(frame.sp + 0x110) = f32(frame.sp + 0x110) + r833 * r844;
                                f32(frame.sp + 0x114) = f32(frame.sp + 0x114) + r835 * r844;
                                f32(frame.sp + 0x110) = f32(frame.sp + 0x110) + r837 * r845;
                                f32(frame.sp + 0x114) = f32(frame.sp + 0x114) + r839 * r845;
                                f32(frame.sp + 0x110) = f32(frame.sp + 0x110) + r841 * r853;
                                f32(frame.sp + 0x114) = f32(frame.sp + 0x114) + r843 * r853;
                                r815 = f32(frame.sp + 0xE0);
                            } else {
                                u64(frame.sp + 0x110) = u64(self + 0x14);
                                r815 = f32(frame.sp + 0xE0);
                            }
                        } else {
                            u64(frame.sp + 0x110) = u64(self + 0xC);
                            r815 = f32(frame.sp + 0xE0);
                        }
                        r869 = f32(frame.sp + 0x110);
                        r870 = f32(frame.sp + 0x114);
                        r872 = r815 - r869;
                        r874 = f32(frame.sp + 0xE4) - r870;
                        r875 = r869 - f32(frame.sp + 0xF0);
                        r878 = r870 - f32(frame.sp + 0xF4);
                        r884 = sqrt(r872 * r872 + r874 * r874);
                        r885 = sqrt(r875 * r875 + r878 * r878);
                        f32(frame.sp + 0x120) = r875;
                        r887 = r884 + r885;
                        f32(frame.sp + 0x124) = r878;
                        if (sqrt(r803 * r803 + r808 * r808) + 0.01f < r887) {
                            r896 = call_f(f_00157528, 0x155A00, self + 0xC, frame.sp + 0xE0, frame.sp + 0x110, r525, r801, r884);
                            r887 = r896 + call_f(f_00157528, 0x155A20, self + 0xC, frame.sp + 0x110, frame.sp + 0xF0, r801, r530, r885);
                        }
                        r907 = f32(frame.sp + 0xD4);
                        r909 = f32(frame.sp + 0xD0);
                        r919 = f32(0x3CD6E0);
                        r926 = f32(0x3CD6E8);
                        r931 = f32(self + 0x30);
                        r943 = (r926 + (f32(0x3CD6EC) - r926) * max(0.0f, min((1.0f / max(r887 / max(sqrt(r909 * r909 + r907 * r907), 1e-07f), 1e-07f) - r919) / (f32(0x3CD6E4) - r919), 1.0f))) * r276;
                        r947 = max(0.0f, min(r519 + r943 * r931, 1.0f));
                        if (!(abs(r947) <= 1.1920929e-07f)) {
                            if (abs(r947 - 1.0f) <= 1.1920929e-07f) {
                                u64(frame.sp) = u64(self + 0x14);
                                r960 = r943 * r931;
                                goto L155BF4;
                            }
                            r961 = r947 * r947;
                            r967 = r947 * r961;
                            r969 = r961 * 3.0f;
                            r972 = f32(self + 0x1C);
                            r974 = f32(self + 0x20);
                            r976 = f32(self + 0x24);
                            r977 = f32(self + 0x28);
                            r981 = r967 * -2.0f + r969;
                            r982 = r967 - (r961 + r961) + r947;
                            r983 = r967 + r967 - r969 + 1.0f;
                            r987 = f32(self + 0x10) * r983;
                            r988 = r967 - r961;
                            r989 = f32(self + 0xC) * r983 + f32(self + 0x14) * r981;
                            f32(frame.sp + 4) = r987;
                            f32(frame.sp) = r989;
                            r993 = r989 + r972 * r982;
                            r994 = f32(i32(frame.sp + 0x138) + 4);
                            f32(frame.sp) = r993;
                            r997 = r987 + r994 * r981;
                            f32(frame.sp) = r993 + r976 * r988;
                            r998 = r997 + r974 * r982;
                            f32(frame.sp + 4) = r997;
                            f32(frame.sp + 4) = r998;
                            f32(frame.sp + 4) = r998 + r977 * r988;
                        } else {
                            u64(frame.sp) = u64(self + 0xC);
                        }
                        r960 = r943 * r931;
L155BF4:
                        r1014 = max(0.0f, min(r519 + r960 * f32(0x3CD6F8), 1.0f)) * 20.0f;
                        r1019 = call_f(f_0039BC58, 0x155C38, r1014) * 0.05f;
                        r1024 = call_f(f_0039BA50, 0x155C44, r1014) * 0.05f;
                        if (!(r1019 == r1024)) {
                            r1027 = abs(r1019);
                        } else {
                            if (!(r1024 == 1.0f)) {
                                r1024 += 0.05f;
                            } else {
                                r1019 -= 0.05f;
                            }
                            r1027 = abs(r1019);
                        }
                        if (!(r1027 <= 1.1920929e-07f)) {
                            if (!(abs(r1019 - 1.0f) <= 1.1920929e-07f)) {
                                r1043 = r1019 * r1019;
                                r1049 = r1019 * 6.0f;
                                r1052 = f32(self + 0x10);
                                r1056 = f32(self + 0x14);
                                r1057 = r1043 * 6.0f - r1049;
                                r1058 = f32(self + 0x18);
                                r1059 = r1043 * -6.0f + r1049;
                                r1060 = f32(self + 0x24);
                                r1061 = r1043 * 3.0f;
                                r1062 = f32(self + 0x1C);
                                r1064 = f32(self + 0x20);
                                r1066 = f32(self + 0x28);
                                f32(frame.sp + 0x50) = f32(self + 0xC) * r1057;
                                r1070 = r1061 - (r1019 + r1019);
                                f32(frame.sp + 0x54) = r1052 * r1057;
                                r1078 = r1061 - r1019 * 4.0f + 1.0f;
                                f32(frame.sp + 0x50) = f32(frame.sp + 0x50) + r1056 * r1059;
                                f32(frame.sp + 0x54) = f32(frame.sp + 0x54) + r1058 * r1059;
                                f32(frame.sp + 0x50) = f32(frame.sp + 0x50) + r1062 * r1078;
                                f32(frame.sp + 0x54) = f32(frame.sp + 0x54) + r1064 * r1078;
                                f32(frame.sp + 0x50) = f32(frame.sp + 0x50) + r1060 * r1070;
                                f32(frame.sp + 0x54) = f32(frame.sp + 0x54) + r1066 * r1070;
                                r1034 = f32(frame.sp + 0x50);
                            } else {
                                u64(frame.sp + 0x50) = u64(self + 0x24);
                                r1034 = f32(frame.sp + 0x50);
                            }
                        } else {
                            u64(frame.sp + 0x50) = u64(self + 0x1C);
                            r1034 = f32(frame.sp + 0x50);
                        }
                        r1091 = f32(frame.sp + 0x54);
                        r1096 = r1034 * r1034 + r1091 * r1091;
                        if (!(0.01f < r1096)) {
                            r1103 = abs(r1024);
                        } else {
                            r1100 = rsqrt(1.0f, r1096);
                            f32(frame.sp + 0x54) = r1091 * r1100;
                            f32(frame.sp + 0x50) = r1034 * r1100;
                            r1103 = abs(r1024);
                        }
                        if (!(r1103 <= 1.1920929e-07f)) {
                            if (!(abs(r1024 - 1.0f) <= 1.1920929e-07f)) {
                                r1119 = r1024 * r1024;
                                r1127 = r1119 * 3.0f;
                                r1131 = f32(self + 0xC);
                                r1132 = r1024 * 6.0f;
                                r1135 = f32(self + 0x14);
                                r1137 = f32(self + 0x18);
                                r1138 = r1119 * -6.0f + r1132;
                                r1139 = f32(self + 0x1C);
                                r1140 = r1119 * 6.0f - r1132;
                                r1141 = f32(self + 0x20);
                                r1143 = f32(self + 0x24);
                                r1145 = f32(self + 0x28);
                                r1146 = f32(self + 0x10) * r1140;
                                r1148 = r1127 - r1024 * 4.0f + 1.0f;
                                f32(frame.sp + 0x64) = r1146;
                                r1150 = r1131 * r1140 + r1135 * r1138;
                                r1152 = r1146 + r1137 * r1138;
                                r1153 = r1127 - (r1024 + r1024);
                                f32(frame.sp + 0x60) = r1150;
                                f32(frame.sp + 0x64) = r1152;
                                r1155 = r1150 + r1139 * r1148;
                                r1157 = r1152 + r1141 * r1148;
                                f32(frame.sp + 0x60) = r1155;
                                f32(frame.sp + 0x64) = r1157;
                                f32(frame.sp + 0x64) = r1157 + r1145 * r1153;
                                f32(frame.sp + 0x60) = r1155 + r1143 * r1153;
                                r1110 = f32(frame.sp + 0x60);
                            } else {
                                u64(frame.sp + 0x60) = u64(self + 0x24);
                                r1110 = f32(frame.sp + 0x60);
                            }
                        } else {
                            u64(frame.sp + 0x60) = u64(self + 0x1C);
                            r1110 = f32(frame.sp + 0x60);
                        }
                        r1161 = f32(frame.sp + 0x64);
                        r1166 = r1110 * r1110 + r1161 * r1161;
                        r1168 = f32(frame.sp + 0x50);
                        if (0.01f < r1166) {
                            r1171 = rsqrt(1.0f, r1166);
                            r1172 = r1161 * r1171;
                            r1173 = r1110 * r1171;
                            f32(frame.sp + 0x64) = r1172;
                            r1161 = r1172;
                            f32(frame.sp + 0x60) = r1173;
                            r1110 = r1173;
                            r1168 = f32(frame.sp + 0x50);
                        }
                        f32(frame.sp + 0x70) = r1110 - r1168;
                        f32(frame.sp + 0x74) = r1161 - f32(frame.sp + 0x54);
                        if (!(abs(r1019) <= 1.1920929e-07f)) {
                            if (!(abs(r1019 - 1.0f) <= 1.1920929e-07f)) {
                                r1193 = r1019 * r1019;
                                r1199 = r1019 * r1193;
                                r1200 = f32(self + 0x10);
                                r1201 = r1193 * 3.0f;
                                r1202 = f32(self + 0x14);
                                r1204 = f32(self + 0x18);
                                r1206 = f32(self + 0x1C);
                                r1208 = f32(self + 0x20);
                                r1210 = f32(self + 0x24);
                                r1212 = f32(self + 0x28);
                                v1213 = i32(frame.sp + 0x134);
                                r1214 = r1199 * -2.0f + r1201;
                                r1215 = r1199 - (r1193 + r1193) + r1019;
                                r1216 = r1199 + r1199 - r1201 + 1.0f;
                                f32(frame.sp + 0x80) = f32(self + 0xC) * r1216;
                                f32(v1213 + 4) = r1200 * r1216;
                                r1223 = r1199 - r1193;
                                f32(frame.sp + 0x80) = f32(frame.sp + 0x80) + r1202 * r1214;
                                f32(v1213 + 4) = f32(v1213 + 4) + r1204 * r1214;
                                f32(frame.sp + 0x80) = f32(frame.sp + 0x80) + r1206 * r1215;
                                f32(v1213 + 4) = f32(v1213 + 4) + r1208 * r1215;
                                f32(frame.sp + 0x80) = f32(frame.sp + 0x80) + r1210 * r1223;
                                f32(v1213 + 4) = f32(v1213 + 4) + r1212 * r1223;
                                r1184 = abs(r1024);
                            } else {
                                u64(frame.sp + 0x80) = u64(self + 0x14);
                                r1184 = abs(r1024);
                            }
                        } else {
                            u64(frame.sp + 0x80) = u64(self + 0xC);
                            r1184 = abs(r1024);
                        }
                        if (!(r1184 <= 1.1920929e-07f)) {
                            if (!(abs(r1024 - 1.0f) <= 1.1920929e-07f)) {
                                r1253 = r1024 * r1024;
                                r1259 = r1024 * r1253;
                                r1261 = r1253 * 3.0f;
                                r1266 = f32(self + 0x1C);
                                r1268 = f32(self + 0x20);
                                r1270 = f32(self + 0x24);
                                r1272 = f32(self + 0x28);
                                r1273 = r1259 * -2.0f + r1261;
                                r1274 = r1259 - (r1253 + r1253) + r1024;
                                r1275 = r1259 + r1259 - r1261 + 1.0f;
                                r1279 = f32(self + 0x10) * r1275;
                                r1281 = f32(self + 0xC) * r1275 + f32(self + 0x14) * r1273;
                                r1282 = r1279 + f32(self + 0x18) * r1273;
                                f32(frame.sp + 0x94) = r1279;
                                r1283 = r1259 - r1253;
                                f32(frame.sp + 0x90) = r1281;
                                f32(frame.sp + 0x94) = r1282;
                                r1285 = r1281 + r1266 * r1274;
                                r1287 = r1282 + r1268 * r1274;
                                f32(frame.sp + 0x90) = r1285;
                                f32(frame.sp + 0x94) = r1287;
                                f32(frame.sp + 0x94) = r1287 + r1272 * r1283;
                                f32(frame.sp + 0x90) = r1285 + r1270 * r1283;
                                r1244 = r1019 + r1024;
                            } else {
                                u64(frame.sp + 0x90) = u64(self + 0x14);
                                r1244 = r1019 + r1024;
                            }
                        } else {
                            u64(frame.sp + 0x90) = u64(self + 0xC);
                            r1244 = r1019 + r1024;
                        }
                        r1296 = r1244 * 0.5f;
                        r1298 = f32(frame.sp + 0x80) - f32(frame.sp + 0x90);
                        r1303 = f32(frame.sp + 0x84) - f32(frame.sp + 0x94);
                        f32(frame.sp + 0xA0) = r1298;
                        f32(frame.sp + 0xA4) = r1303;
                        if (!(abs(r1296) <= 1.1920929e-07f)) {
                            if (!(abs(r1296 - 1.0f) <= 1.1920929e-07f)) {
                                r1319 = r1296 * r1296;
                                r1325 = r1296 * r1319;
                                r1326 = f32(self + 0x10);
                                r1327 = r1319 * 3.0f;
                                r1328 = f32(self + 0x14);
                                r1330 = f32(self + 0x18);
                                r1332 = f32(self + 0x1C);
                                r1334 = f32(self + 0x20);
                                r1336 = f32(self + 0x24);
                                r1338 = f32(self + 0x28);
                                r1339 = r1325 * -2.0f + r1327;
                                r1340 = r1325 - (r1319 + r1319) + r1296;
                                r1341 = r1325 + r1325 - r1327 + 1.0f;
                                f32(frame.sp + 0xB0) = f32(self + 0xC) * r1341;
                                f32(frame.sp + 0xB4) = r1326 * r1341;
                                r1348 = r1325 - r1319;
                                f32(frame.sp + 0xB0) = f32(frame.sp + 0xB0) + r1328 * r1339;
                                f32(frame.sp + 0xB4) = f32(frame.sp + 0xB4) + r1330 * r1339;
                                f32(frame.sp + 0xB0) = f32(frame.sp + 0xB0) + r1332 * r1340;
                                f32(frame.sp + 0xB4) = f32(frame.sp + 0xB4) + r1334 * r1340;
                                f32(frame.sp + 0xB0) = f32(frame.sp + 0xB0) + r1336 * r1348;
                                f32(frame.sp + 0xB4) = f32(frame.sp + 0xB4) + r1338 * r1348;
                                v1310 = i32(frame.sp + 0x134);
                            } else {
                                u64(frame.sp + 0xB0) = u64(self + 0x14);
                                v1310 = i32(frame.sp + 0x134);
                            }
                        } else {
                            u64(frame.sp + 0xB0) = u64(self + 0xC);
                            v1310 = i32(frame.sp + 0x134);
                        }
                        r1363 = f32(frame.sp + 0xB0);
                        r1366 = f32(frame.sp + 0xB4);
                        r1367 = f32(v1310) - r1363;
                        r1370 = f32(v1310 + 4) - r1366;
                        r1371 = r1363 - f32(frame.sp + 0x90);
                        r1374 = r1366 - f32(frame.sp + 0x94);
                        r1380 = sqrt(r1367 * r1367 + r1370 * r1370);
                        r1381 = sqrt(r1371 * r1371 + r1374 * r1374);
                        f32(frame.sp + 0xC0) = r1371;
                        r1383 = r1380 + r1381;
                        f32(frame.sp + 0xC4) = r1374;
                        if (!(sqrt(r1298 * r1298 + r1303 * r1303) + 0.01f < r1383)) {
                            r1403 = r1383;
                        } else {
                            r1392 = call_f(f_00157528, 0x15647C, self + 0xC, v1310, frame.sp + 0xB0, r1019, r1296, r1380);
                            r1403 = r1392 + call_f(f_00157528, 0x15649C, self + 0xC, frame.sp + 0xB0, frame.sp + 0x90, r1296, r1024, r1381);
                        }
                        r1404 = f32(frame.sp + 0x74);
                        r1406 = f32(frame.sp + 0x70);
                        r1417 = f32(0x3CD6FC);
                        r1422 = f32(frame.sp) - f32(frame.sp + 0x20);
                        r1424 = f32(0x3CD6F4);
                        r1425 = r1403 / max(sqrt(r1406 * r1406 + r1404 * r1404), 1e-07f);
                        r1429 = f32(frame.sp + 4) - f32(frame.sp + 0x24);
                        r1430 = f32(0x3CD6F0);
                        r1432 = r1422 * r1422 + r1429 * r1429;
                        f32(frame.sp + 0x50) = r1422;
                        f32(frame.sp + 0x54) = r1429;
                        if (0.01f < r1432) {
                            r1441 = rsqrt(1.0f, r1432);
                            f32(frame.sp + 0x54) = r1429 * r1441;
                            f32(frame.sp + 0x50) = r1422 * r1441;
                        }
                        r1446 = f32(i32(frame.sp + 0x130) + 0x18);
                        f32(frame.sp + 0x60) = r1446;
                        r1447 = f32(i32(frame.sp + 0x13C) + 8);
                        r1449 = r1446 * r1446 + r1447 * r1447;
                        f32(frame.sp + 0x64) = r1447;
                        if (0.01f < r1449) {
                            r1453 = rsqrt(1.0f, r1449);
                            f32(frame.sp + 0x64) = r1447 * r1453;
                            f32(frame.sp + 0x60) = r1446 * r1453;
                        }
                        r260 = (max(r1430, min(r1417 * sqrt(r1425 * 9.81f), r1424)) - 6.6666665f) * max(0.0f, min((f32(frame.sp + 0x60) * f32(frame.sp + 0x50) + f32(frame.sp + 0x64) * f32(frame.sp + 0x54) - 0.5f) / 0.5f, 1.0f)) + 6.6666665f;
                        break;
                    }
                    r302 = abs(r284);
                }
            } else {
                u64(frame.sp) = u64(self + 0x14);
                r233 = f32(frame.sp) - f32(frame.sp + 0x20);
                r234 = f32(frame.sp + 4) - f32(frame.sp + 0x24);
                r236 = r233 * r233 + r234 * r234;
                f32(frame.sp + 0x50) = r233;
                f32(frame.sp + 0x54) = r234;
                if (0.01f < r236) {
                    r240 = rsqrt(1.0f, r236);
                    f32(frame.sp + 0x54) = r234 * r240;
                    f32(frame.sp + 0x50) = r233 * r240;
                }
                v243 = i32(frame.sp + 0x130);
                r244 = f32(v243 + 0x18);
                f32(frame.sp + 0x60) = r244;
                r245 = f32(v243 + 0x20);
                r247 = r244 * r244 + r245 * r245;
                f32(frame.sp + 0x64) = r245;
                if (0.01f < r247) {
                    r251 = rsqrt(1.0f, r247);
                    f32(frame.sp + 0x64) = r245 * r251;
                    f32(frame.sp + 0x60) = r244 * r251;
                }
                r260 = f32(0x3CD6F4);
                v261 = call_wide(f_003A3CC8, 0x154C24, Num(f32(frame.sp + 0x60) * f32(frame.sp + 0x50) + f32(frame.sp + 0x64) * f32(frame.sp + 0x54)));
                if (call(f_003A2E28, 0x154C34, v261, u64(0x3F5A10)) < 0) r260 = -r260;
            }
            v1477 = call(f_0015F7A8, 0x156618, i32(self + 4));
            r1480 = f32(v1477 + 4);
            u64(self + 0x34) = u64(frame.sp);
            r22 = r260 * r1480;
        } else {
            i32(self + 0x40) = v43 - 1;
            if (v43 == 1) i32(self + 0x40) = -100;
            r22 = -20.0f;
            i32(self + 0x3C) = -100;
        }
    }
    if (call(f_001DA528, 0x156638, i32(self + 4)) == 0) r22 = min(f32(0x3CD710), r22);
    v1489 = call(f_00179888, 0x156650);
    r1492 = f32(frame.sp);
    if (v1489 == 0) {
        r1498 = f32(frame.sp + 4);
        v1499 = i32(self + 0x44);
        i32(frame.sp + 0x24) = 0;
        f32(frame.sp + 0x20) = r1492;
        f32(frame.sp + 0x28) = r1498;
        r1506 = f32(frame.sp + 0x24);
        r1507 = r1492 - f32(v1499 + 0x88);
        f32(frame.sp + 0x30) = r1507;
        r1509 = -f32(v1499 + 0x8C);
        f32(frame.sp + 0x34) = r1509;
        r1511 = r1498 - f32(v1499 + 0x90);
        f32(frame.sp + 0x38) = r1511;
        r1517 = r1507 * f32(v1499 + 0x64) + r1509 * f32(v1499 + 0x68) + r1511 * f32(v1499 + 0x6C);
        r1523 = r1507 * f32(v1499 + 0x7C) + r1509 * f32(v1499 + 0x80) + r1511 * f32(v1499 + 0x84);
        r1524 = f32(v1499 + 0x70);
        r1526 = r1517 * r1517 + r1523 * r1523;
        r1527 = f32(v1499 + 0x74);
        r1528 = f32(v1499 + 0x78);
        f32(frame.sp + 0x30) = r1517;
        f32(frame.sp + 0x34) = r1507 * r1524 + r1509 * r1527 + r1511 * r1528;
        f32(frame.sp + 0x38) = r1523;
        f32(frame.sp + 0x40) = r1517;
        f32(frame.sp + 0x44) = r1523;
        if (0.001f < r1526) {
            r1526 = sqrt(r1526);
            r1535 = 1.0f / r1526;
            f32(frame.sp + 0x44) = r1523 * r1535;
            f32(frame.sp + 0x40) = r1517 * r1535;
        }
        r1539 = f32(v1499 + 0x1B64);
        v1540 = 1;
        if (!(r22 < r1506)) v1540 = 0;
        r1541 = abs(r22);
        r1542 = r1506;
        r1543 = r1542;
        r1544 = r1543;
        r1545 = r1541;
        if (v1540 == 0) {
            v1549 = 1.0f < f32(frame.sp + 0x38);
        } else {
            v1549 = f32(frame.sp + 0x38) < -1.0f;
        }
        if (!v1549) {
            r1576 = max(-1.0f, min(f32(frame.sp + 0x30), 1.0f));
            if (!(r1539 < 13.333333f)) r1544 = 0.7f;
            v1558 = i32(self + 0x44);
        } else {
            i32(frame.sp + 0x50) = 0;
            f32(frame.sp + 0x54) = 1.0f;
            v1558 = i32(self + 0x44);
            r1563 = f32(v1558 + 0x484);
            r1565 = 1.0f * f32(frame.sp + 0x40) + -f32(frame.sp + 0x50) * f32(frame.sp + 0x44);
            if (v1540 == 0) {
                r1576 = r1565 / r1563;
            } else {
                r1576 = max(-1.0f, min((r1565 + f32(v1558 + 0x114) * 0.9f) / r1563, 1.0f));
            }
            r1578 = r1526;
            if (i32(self + 0x48) != 0) {
                v1584 = call(f_0013E7B8, 0x156848, r1578, Num(r1539 - r1545), r1539, Num(9.81f));
                v1558 = i32(self + 0x44);
                if (v1584 != 0) r1541 = 4.4444447f;
            }
        }
        r1605 = f32(v1558 + 0x1B80);
        r1614 = r1605 + (max(-1.0f, min(r1576, 1.0f)) - r1605) * 0.5f;
        if (!(r1541 == 0.0f)) {
            if (!(r1541 < r1539)) {
                r1542 = max(max(0.0f, min((r1541 - r1539) / 2.2222223f, 1.0f)), r1506);
            } else {
                r1544 = max(max(0.0f, min((r1539 - r1541 - 2.2222223f) / 4.444444f, 1.0f)), r1544);
            }
        } else {
            r1544 = 1.0f;
        }
        if (0.01f < r1544) r1542 = 0.0f;
        v1638 = i32(self + 0x44);
        if (v1540 == 0) {
            call(f_0018AA78, 0x1569D8, v1638, r1614);
            call(f_0018AA70, 0x1569F0, i32(self + 0x44), Num(max(0.0f, min(r1542, 1.0f))));
            call(f_0018AA68, 0x156A04, i32(self + 0x44), Num(max(0.0f, min(r1544, 1.0f))));
            call(f_0018AA58, 0x156A10, i32(self + 0x44), r1543);
            call(f_0018AA30, 0x156A18, i32(self + 0x44));
        } else {
            call(f_0018AA50, 0x15698C, v1638, -1);
            call(f_0018AA70, 0x156998, i32(self + 0x44), r1542);
            call(f_0018AA68, 0x1569A4, i32(self + 0x44), r1544);
            call(f_0018AA78, 0x1569B0, i32(self + 0x44), r1614);
            call(f_0018AA60, 0x1569C0, i32(self + 0x44), Num(1.0f));
        }
        v1494 = call(f_0018AA28, 0x156A24);
    } else {
        v1494 = call(f_00144B60, 0x156660, self + 0x44);
    }
    return ret(v1494);
}
DECOMP_PORT(00154670, 0)

static void decomp_00156A70(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00144BB0, 0x156A90, self + 0x44);
    i32(self + 0x54) = 1;
    i32(self + 0x3C) = -100;
    i32(self + 0x40) = 0;
    return ret(1);
}
DECOMP_PORT(00156A70, 0)

static void decomp_00156AB8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x40);
    if (v1 < 0) {
        i32(self + 0x40) = v1 + 1;
        return ret(v1 + 1);
    }
    if (v1 == 0) i32(self + 0x40) = 0x3C;
    return ret(0x3C);
}
DECOMP_PORT(00156AB8, 0)

static void decomp_00156AE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00156AE8, 0)

static void decomp_00156AF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00156AF0, 0)

static void decomp_00156AF8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x38), 0x156B10, self));
}
DECOMP_PORT(00156AF8, 0)

static void decomp_00156B20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00156B20, 0)

static void decomp_00156B28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(b + 0x1DC);
    i32(self + 8) = b;
    i32(self + 0x48) = 1;
    i32(self + 4) = v1;
    i32(self + 0x44) = b;
    i32(b + 0x1BE4) = 1;
    return ret(1);
}
DECOMP_PORT(00156B28, 0)

static void decomp_00156B48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F59B0;
    i32(self + 8) = 0;
    return tail(f_00197758, self, b);
}
DECOMP_PORT(00156B48, 0)

static void decomp_00156B60(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r12;
    Num r14;
    Num r17;
    Num r18;
    Num r21;
    Num r22;
    Num r23;
    Num r39;
    Num r40;
    Num r46;
    Num r48;
    Num r53;
    Num r55;
    Num r57;
    Num r59;
    Num r60;
    Num r61;
    Num r62;
    Num r66;
    Num r68;
    Num r69;
    Num r70;
    Num r72;
    Num r74;
    Num r80;
    Num r81;
    Num r84;
    Num r92;
    Num r95;
    Num r106;
    Num r107;
    Num r113;
    Num r115;
    Num r120;
    Num r122;
    Num r124;
    Num r126;
    Num r127;
    Num r128;
    Num r129;
    Num r133;
    Num r135;
    Num r136;
    Num r137;
    Num r139;
    Num r141;
    uint64_t v150;
    Num r151;
    Num r158;
    Num r164;
    Num r166;
    Num r171;
    Num r173;
    Num r175;
    Num r177;
    Num r178;
    Num r179;
    Num r180;
    Num r184;
    Num r186;
    Num r187;
    Num r188;
    Num r190;
    Num r192;
    Num r199;
    Num r203;
    Num r210;
    r12 = x0;
    r14 = (x1 - x0) * 0.11111111f;
    r17 = -1.0f;
    r18 = 0.0f;
    if (x0 <= x1) {
        r21 = f32(b);
        r22 = f32(b + 4);
        r23 = abs(r12);
        for (;;) {
            if (!(r23 <= 1.1920929e-07f)) {
                if (abs(r12 - 1.0f) <= 1.1920929e-07f) {
                    u64(frame.sp) = u64(self + 8);
                    r39 = f32(frame.sp);
                    goto L156CF0;
                }
                r40 = r12 * r12;
                r46 = r12 * r40;
                r48 = r40 * 3.0f;
                r53 = f32(self + 0x10);
                r55 = f32(self + 0x14);
                r57 = f32(self + 0x18);
                r59 = f32(self + 0x1C);
                r60 = r46 * -2.0f + r48;
                r61 = r46 - (r40 + r40) + r12;
                r62 = r46 + r46 - r48 + 1.0f;
                r66 = f32(self + 4) * r62;
                r68 = f32(self) * r62 + f32(self + 8) * r60;
                r69 = r66 + f32(self + 0xC) * r60;
                f32(frame.sp + 4) = r66;
                r70 = r46 - r40;
                f32(frame.sp) = r68;
                f32(frame.sp + 4) = r69;
                r72 = r68 + r53 * r61;
                r74 = r69 + r55 * r61;
                f32(frame.sp) = r72;
                f32(frame.sp + 4) = r74;
                f32(frame.sp + 4) = r74 + r59 * r70;
                f32(frame.sp) = r72 + r57 * r70;
            } else {
                u64(frame.sp) = u64(self);
            }
            r39 = f32(frame.sp);
L156CF0:
            r80 = r21 - r39;
            r81 = r22 - f32(frame.sp + 4);
            r84 = r80 * r80 + r81 * r81;
            f32(frame.sp + 0x10) = r80;
            f32(frame.sp + 0x14) = r81;
            if (!(r17 < 0.0f) && !(r84 < r18)) {
                r12 += r14;
            } else {
                r18 = r84;
                r17 = r12;
                r12 += r14;
            }
            if (!(r12 <= x1)) break;
            r23 = abs(r12);
        }
    }
    r92 = max(x0, r17 - r14);
    r95 = min(x1, r17 + r14);
    if (!(abs(r92) <= 1.1920929e-07f)) {
        if (abs(r92 - 1.0f) <= 1.1920929e-07f) {
            u64(frame.sp) = u64(self + 8);
            r106 = abs(r95);
            goto L156E8C;
        }
        r107 = r92 * r92;
        r113 = r92 * r107;
        r115 = r107 * 3.0f;
        r120 = f32(self + 0x10);
        r122 = f32(self + 0x14);
        r124 = f32(self + 0x18);
        r126 = f32(self + 0x1C);
        r127 = r113 * -2.0f + r115;
        r128 = r113 - (r107 + r107) + r92;
        r129 = r113 + r113 - r115 + 1.0f;
        r133 = f32(self + 4) * r129;
        r135 = f32(self) * r129 + f32(self + 8) * r127;
        r136 = r133 + f32(self + 0xC) * r127;
        f32(frame.sp + 4) = r133;
        r137 = r113 - r107;
        f32(frame.sp) = r135;
        f32(frame.sp + 4) = r136;
        r139 = r135 + r120 * r128;
        r141 = r136 + r122 * r128;
        f32(frame.sp) = r139;
        f32(frame.sp + 4) = r141;
        f32(frame.sp + 4) = r141 + r126 * r137;
        f32(frame.sp) = r139 + r124 * r137;
    } else {
        u64(frame.sp) = u64(self);
    }
    r106 = abs(r95);
L156E8C:
    if (!(r106 <= 1.1920929e-07f)) {
        v150 = 0;
        if (!(abs(r95 - 1.0f) <= 1.1920929e-07f)) {
            r158 = r95 * r95;
            r164 = r95 * r158;
            r166 = r158 * 3.0f;
            r171 = f32(self + 0x10);
            r173 = f32(self + 0x14);
            r175 = f32(self + 0x18);
            r177 = f32(self + 0x1C);
            r178 = r164 * -2.0f + r166;
            r179 = r164 - (r158 + r158) + r95;
            r180 = r164 + r164 - r166 + 1.0f;
            r184 = f32(self + 4) * r180;
            r186 = f32(self) * r180 + f32(self + 8) * r178;
            r187 = r184 + f32(self + 0xC) * r178;
            f32(frame.sp + 0x24) = r184;
            r188 = r164 - r158;
            f32(frame.sp + 0x20) = r186;
            f32(frame.sp + 0x24) = r187;
            r190 = r186 + r171 * r179;
            r192 = r187 + r173 * r179;
            f32(frame.sp + 0x20) = r190;
            f32(frame.sp + 0x24) = r192;
            f32(frame.sp + 0x24) = r192 + r177 * r188;
            f32(frame.sp + 0x20) = r190 + r175 * r188;
            r151 = f32(frame.sp + 0x20);
        } else {
            v150 = u64(self + 8);
            u64(frame.sp + 0x20) = v150;
            r151 = f32(frame.sp + 0x20);
        }
    } else {
        v150 = u64(self);
        u64(frame.sp + 0x20) = v150;
        r151 = f32(frame.sp + 0x20);
    }
    r199 = f32(frame.sp) - r151;
    r203 = f32(frame.sp + 4) - f32(frame.sp + 0x24);
    f32(frame.sp + 0x30) = r199;
    f32(frame.sp + 0x34) = r203;
    if (!(0.05f < r199 * r199 + r203 * r203)) {
        r210 = r17;
    } else {
        call(f_00156B60, 0x157010, self, b, r92, r95);
        v150 = result();
        r210 = result_f();
    }
    return ret_f(r210, v150);
}
DECOMP_PORT(00156B60, kDiffFloatRet | kDiffNoResult)

static void decomp_00157038(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r29;
    Num r30;
    Num r36;
    Num r38;
    Num r43;
    Num r45;
    Num r47;
    Num r49;
    Num r50;
    Num r51;
    Num r52;
    Num r56;
    Num r58;
    Num r59;
    Num r60;
    Num r62;
    Num r64;
    Num r74;
    Num r83;
    Num r89;
    Num r91;
    Num r96;
    Num r98;
    Num r100;
    Num r102;
    Num r103;
    Num r104;
    Num r105;
    Num r109;
    Num r111;
    Num r112;
    Num r113;
    Num r115;
    Num r117;
    int32_t v126;
    Num r127;
    Num r129;
    Num r135;
    Num r142;
    Num r151;
    Num r157;
    Num r158;
    Num r159;
    Num r160;
    Num r162;
    Num r164;
    Num r166;
    Num r168;
    Num r170;
    Num r171;
    Num r172;
    Num r173;
    Num r180;
    Num r196;
    Num r197;
    Num r199;
    Num r201;
    Num r202;
    Num r205;
    Num r211;
    Num r212;
    Num r214;
    Num r222;
    Num r231;
    Num r232;
    if (!(abs(x0) <= 1.1920929e-07f)) {
        if (abs(x0 - 1.0f) <= 1.1920929e-07f) {
            u64(frame.sp) = u64(self + 8);
            r29 = abs(x1);
            goto L157194;
        }
        r30 = x0 * x0;
        r36 = x0 * r30;
        r38 = r30 * 3.0f;
        r43 = f32(self + 0x10);
        r45 = f32(self + 0x14);
        r47 = f32(self + 0x18);
        r49 = f32(self + 0x1C);
        r50 = r36 * -2.0f + r38;
        r51 = r36 - (r30 + r30) + x0;
        r52 = r36 + r36 - r38 + 1.0f;
        r56 = f32(self + 4) * r52;
        r58 = f32(self) * r52 + f32(self + 8) * r50;
        r59 = r56 + f32(self + 0xC) * r50;
        f32(frame.sp + 4) = r56;
        r60 = r36 - r30;
        f32(frame.sp) = r58;
        f32(frame.sp + 4) = r59;
        r62 = r58 + r43 * r51;
        r64 = r59 + r45 * r51;
        f32(frame.sp) = r62;
        f32(frame.sp + 4) = r64;
        f32(frame.sp + 4) = r64 + r49 * r60;
        f32(frame.sp) = r62 + r47 * r60;
    } else {
        u64(frame.sp) = u64(self);
    }
    r29 = abs(x1);
L157194:
    if (!(r29 <= 1.1920929e-07f)) {
        if (!(abs(x1 - 1.0f) <= 1.1920929e-07f)) {
            r83 = x1 * x1;
            r89 = x1 * r83;
            r91 = r83 * 3.0f;
            r96 = f32(self + 0x10);
            r98 = f32(self + 0x14);
            r100 = f32(self + 0x18);
            r102 = f32(self + 0x1C);
            r103 = r89 * -2.0f + r91;
            r104 = r89 - (r83 + r83) + x1;
            r105 = r89 + r89 - r91 + 1.0f;
            r109 = f32(self + 4) * r105;
            r111 = f32(self) * r105 + f32(self + 8) * r103;
            r112 = r109 + f32(self + 0xC) * r103;
            f32(frame.sp + 0x14) = r109;
            r113 = r89 - r83;
            f32(frame.sp + 0x10) = r111;
            f32(frame.sp + 0x14) = r112;
            r115 = r111 + r96 * r104;
            r117 = r112 + r98 * r104;
            f32(frame.sp + 0x10) = r115;
            f32(frame.sp + 0x14) = r117;
            f32(frame.sp + 0x14) = r117 + r102 * r113;
            f32(frame.sp + 0x10) = r115 + r100 * r113;
            r74 = x0 + x1;
        } else {
            u64(frame.sp + 0x10) = u64(self + 8);
            r74 = x0 + x1;
        }
    } else {
        u64(frame.sp + 0x10) = u64(self);
        r74 = x0 + x1;
    }
    v126 = frame.sp + 0x30;
    r127 = r74 * 0.5f;
    r129 = f32(frame.sp) - f32(frame.sp + 0x10);
    r135 = f32(frame.sp + 4) - f32(frame.sp + 0x14);
    f32(frame.sp + 0x20) = r129;
    f32(frame.sp + 0x24) = r135;
    if (!(abs(r127) <= 1.1920929e-07f)) {
        if (!(abs(r127 - 1.0f) <= 1.1920929e-07f)) {
            r151 = r127 * r127;
            r157 = r127 * r151;
            r158 = f32(self + 4);
            r159 = r151 * 3.0f;
            r160 = f32(self + 8);
            r162 = f32(self + 0xC);
            r164 = f32(self + 0x10);
            r166 = f32(self + 0x14);
            r168 = f32(self + 0x18);
            r170 = f32(self + 0x1C);
            r171 = r157 * -2.0f + r159;
            r172 = r157 - (r151 + r151) + r127;
            r173 = r157 + r157 - r159 + 1.0f;
            f32(frame.sp + 0x30) = f32(self) * r173;
            f32(v126 + 4) = r158 * r173;
            r180 = r157 - r151;
            f32(frame.sp + 0x30) = f32(frame.sp + 0x30) + r160 * r171;
            f32(v126 + 4) = f32(v126 + 4) + r162 * r171;
            f32(frame.sp + 0x30) = f32(frame.sp + 0x30) + r164 * r172;
            f32(v126 + 4) = f32(v126 + 4) + r166 * r172;
            f32(frame.sp + 0x30) = f32(frame.sp + 0x30) + r168 * r180;
            f32(v126 + 4) = f32(v126 + 4) + r170 * r180;
            r142 = f32(frame.sp);
        } else {
            u64(frame.sp + 0x30) = u64(self + 8);
            r142 = f32(frame.sp);
        }
    } else {
        u64(frame.sp + 0x30) = u64(self);
        r142 = f32(frame.sp);
    }
    r196 = f32(frame.sp + 0x30);
    r197 = f32(frame.sp + 0x34);
    r199 = r142 - r196;
    r201 = f32(frame.sp + 4) - r197;
    r202 = r196 - f32(frame.sp + 0x10);
    r205 = r197 - f32(frame.sp + 0x14);
    r211 = sqrt(r199 * r199 + r201 * r201);
    r212 = sqrt(r202 * r202 + r205 * r205);
    f32(frame.sp + 0x40) = r202;
    r214 = r211 + r212;
    f32(frame.sp + 0x44) = r205;
    if (!(sqrt(r129 * r129 + r135 * r135) + 0.01f < r214)) {
        r232 = r214;
    } else {
        r222 = call_f(f_00157528, 0x1574DC, self, frame.sp, frame.sp + 0x30, x0, r127, r211);
        call(f_00157528, 0x1574FC, self, frame.sp + 0x30, frame.sp + 0x10, r127, x1, r212);
        v126 = result();
        r231 = result_f();
        r232 = r222 + r231;
    }
    return ret_f(r232, v126);
}
DECOMP_PORT(00157038, kDiffFloatRet | kDiffNoResult)

static void decomp_00157528(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    Num r17;
    uint64_t v29;
    Num r37;
    Num r38;
    Num r44;
    Num r46;
    Num r51;
    Num r53;
    Num r55;
    Num r57;
    Num r58;
    Num r59;
    Num r60;
    Num r64;
    Num r66;
    Num r67;
    Num r68;
    Num r70;
    Num r72;
    Num r77;
    Num r78;
    Num r80;
    Num r82;
    Num r83;
    Num r86;
    Num r92;
    Num r93;
    Num r95;
    Num r103;
    Num r112;
    Num r113;
    r17 = (x0 + x1) * 0.5f;
    if (!(abs(r17) <= 1.1920929e-07f)) {
        v29 = 0;
        if (abs(r17 - 1.0f) <= 1.1920929e-07f) {
            v29 = u64(self + 8);
            u64(frame.sp) = v29;
            r37 = f32(b);
            goto L1576A4;
        }
        r38 = r17 * r17;
        r44 = r17 * r38;
        r46 = r38 * 3.0f;
        r51 = f32(self + 0x10);
        r53 = f32(self + 0x14);
        r55 = f32(self + 0x18);
        r57 = f32(self + 0x1C);
        r58 = r44 * -2.0f + r46;
        r59 = r44 - (r38 + r38) + r17;
        r60 = r44 + r44 - r46 + 1.0f;
        r64 = f32(self + 4) * r60;
        r66 = f32(self) * r60 + f32(self + 8) * r58;
        r67 = r64 + f32(self + 0xC) * r58;
        f32(frame.sp + 4) = r64;
        r68 = r44 - r38;
        f32(frame.sp) = r66;
        f32(frame.sp + 4) = r67;
        r70 = r66 + r51 * r59;
        r72 = r67 + r53 * r59;
        f32(frame.sp) = r70;
        f32(frame.sp + 4) = r72;
        f32(frame.sp + 4) = r72 + r57 * r68;
        f32(frame.sp) = r70 + r55 * r68;
    } else {
        v29 = u64(self);
        u64(frame.sp) = v29;
    }
    r37 = f32(b);
L1576A4:
    r77 = f32(frame.sp);
    r78 = f32(frame.sp + 4);
    r80 = r37 - r77;
    r82 = f32(b + 4) - r78;
    r83 = r77 - f32(c);
    r86 = r78 - f32(c + 4);
    r92 = sqrt(r80 * r80 + r82 * r82);
    r93 = sqrt(r83 * r83 + r86 * r86);
    f32(frame.sp + 0x10) = r83;
    r95 = r92 + r93;
    f32(frame.sp + 0x14) = r86;
    if (!(x2 + 0.01f < r95)) {
        r113 = r95;
    } else {
        r103 = call_f(f_00157528, 0x15771C, self, b, frame.sp, x0, r17, r92);
        call(f_00157528, 0x15773C, self, frame.sp, c, r17, x1, r93);
        v29 = result();
        r112 = result_f();
        r113 = r103 + r112;
    }
    return ret_f(r113, v29);
}
DECOMP_PORT(00157528, kDiffFloatRet | kDiffNoResult)

static void decomp_00157770(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0018AA70, 0x157794, i32(self), Num(0.0f));
    call(f_0018AA68, 0x1577A4, i32(self), Num(1.0f));
    return tail(frame, f_0018AA80, i32(self), Num(0.0f));
}
DECOMP_PORT(00157770, 0)

static void decomp_001577C0(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = 0x3C;
    return ret(0x3C);
}
DECOMP_PORT(001577C0, 0)

static void decomp_001577D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v6 = i32(self + 0xC);
    i32(self + 0xC) = v6 - 1;
    if (v6 != 1) return ret(v6 - 1);
    if (!(f32(i32(self) + 0x74) < 0.1f)) {
        v17 = self;
    } else {
        call(f_0018A970, 0x15781C);
        v17 = self;
    }
    return tail(frame, f_00144BB0, v17);
}
DECOMP_PORT(001577D0, 0)

static void decomp_00157840(void) {
    return ret(0);
}
DECOMP_PORT(00157840, 0)

static void decomp_00157848(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00157848, 0)

static void decomp_00157850(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00157850, 0)

static void decomp_00157858(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00157858, 0)

static void decomp_00157860(void) {
    return ret(2);
}
DECOMP_PORT(00157860, 0)

static void decomp_00157868(void) {
    return ret(0);
}
DECOMP_PORT(00157868, 0)

static void decomp_00157870(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F4BA8;
    if ((b & 1) == 0) return ret(0x3F4BA8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00157870, 0)

static void decomp_00157898(void) {
    return ret(0);
}
DECOMP_PORT(00157898, 0)

static void decomp_001578A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001578A0, 0)

static void decomp_001578A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001578A8, 0)

static void decomp_001578B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001578B0, 0)

static void decomp_001578B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001578B8, 0)

static void decomp_001578C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001578C0, 0)

static void decomp_001578C8(void) {
    return ret(0);
}
DECOMP_PORT(001578C8, 0)

static void decomp_001578D0(void) {
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    // reads register 2 on entry: v2
    i32(e) = 0;
    i32(d) = 0;
    return;
}
DECOMP_PORT(001578D0, 0)

static void decomp_001578E0(void) {
    return ret(0);
}
DECOMP_PORT(001578E0, 0)

static void decomp_001578E8(void) {
    return ret(0);
}
DECOMP_PORT(001578E8, 0)

static void decomp_001578F0(void) {
    return ret(0);
}
DECOMP_PORT(001578F0, 0)

static void decomp_001578F8(void) {
    return tail(f_00331DF0, 0x3F5598 /* "idriver: SetCar not overridden" */);
}
DECOMP_PORT(001578F8, 0)

static void decomp_00157908(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = 0;
    if (i32(i32(0x3CD6C0) + 0x6AE0) != 0) {
        int32_t contest_car = call(f_001BBED0, 0x15792C, self);
        v6 = call_at(i32(i32(contest_car) + 0x3C), 0x157940, contest_car) == 0;
    }
    return ret(v6);
}
DECOMP_PORT(00157908, 0)

static void decomp_00157958(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r65;
    uint64_t v63;
    int32_t v10 = i32(0x3CD6C0);
    int32_t v17 = v10 + self * 0x30 + 0x6AE8;
    int32_t v25 = v10 + i32(v17 + 0xC) * 0x220 + 0x28;
    u64(b) = u64(v25);
    if (i32(v17 + 0x10) == i32(v10 + 0x6ADC) - 1) {
        int32_t v32 = i32(v17 + 0xC);
        if (v32 == i32(v17 + 8)) {
            int32_t v33 = i32(v10 + 0x6A68);
            Num r49 = (to_float(self) - to_float(i32(v10 + 0x84E8)) * 0.5f) * 0.087f;
            int32_t v56 = v10 + modulo(v32 + v33 - 1, v33) * 0x220 + 0x28;
            Num r59 = call_f(f_0039BB28, 0x157A34, r49);
            call(f_0039BD68, 0x157A44, r49);
            v63 = result();
            r65 = result_f();
            Num r66 = f32(v56 + 8);
            Num r67 = f32(v56 + 0xC);
            f32(c + 4) = r67 * r59 + r66 * r65;
            f32(c) = r66 * r59 - r67 * r65;
            return ret(v63);
        }
    }
    v63 = u64(v25 + 8);
    u64(c) = v63;
    return ret(v63);
}
DECOMP_PORT(00157958, kDiffNoResult)

static void decomp_00157AA0(void) {
    return ret(0);
}
DECOMP_PORT(00157AA0, 0)
