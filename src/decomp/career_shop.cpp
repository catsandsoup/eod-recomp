// The auto shop: its catalog of parts.
// Limits: 252 parts in the catalog; one more stops the game.
// Files: catalog.val, suspension.img, engine.img.
// Names it looks up (settings, widgets, parts): info, engine, suspension, aero, brakes, exhaust, car_class, image, price, price_pct, name, desc,
// default, drag, mass, power, redline, torque_rpm, rpm, power_rpm, f_grip, r_grip, f_downforce, r_downforce, f_compliance, r_compliance, brake,
// damage, breakdown, body_style, chevy, pontiac, ford, dodge, chassis, stock, Power, EngineNormal, power_max, Redline, que, Weight, Chassis, Drag,
// wnforce, Durability, nforce.
// Memory it takes, bytes: "parts list" 7560.
// State: 0x4AAF80, 0x4AAF84, 0x4AAF78, 0x4AAF88, 0x4AAF7C, 0x4AAF8C, 0x4AAF90, 0x4AAF94, 0x3D9380, 0x41E888.
// Called by: upgrades, town, cheats, paint_shop, career_data, menu_eves, career_run.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_001120D8(void), f_00119290(void), f_0012DC38(void), f_0012E7D0(void), f_00134D60(void), f_00134DD0(void), f_00164180(void);
void f_002DD1C8(void), f_002DE3D8(void), f_002DE518(void), f_002DFC68(void), f_002DFE38(void), f_002E0138(void), f_002E0200(void);
void f_002E11B8(void), f_002E1380(void), f_002E1870(void), f_002E18E0(void), f_002E1A08(void), f_002E1D60(void), f_002E1FD0(void);
void f_002E4440(void), f_00331DF0(void), f_00331E48(void), f_003A3CC8(void), f_003A7068(void), f_003A72D8(void), f_003A7648(void);
}

using namespace decomp_lang;

// CareerWantsInfo
static void decomp_002DE260(void) {
    Frame frame(0x10);
    return ret(call(f_001120D8, 0x2DE278, 0x41E688 /* "info" */, 0));
}
DECOMP_PORT(002DE260, 0)

// CarPartPut
static void decomp_002DE288(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11 = call(f_002E1870, 0x2DE2A8, self, b, frame.sp + 0x50);
    if (v11 != 0) {
        call(f_002E1380, 0x2DE2B8, self, frame.sp);
        int32_t v20 = call(f_002DFE38, 0x2DE2C0, c);
        f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + f32(v20 + 0x44);
        f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + f32(v20 + 0x40);
        f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v20 + 0x30);
        f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v20 + 0x34);
        f32(frame.sp + 0xC) = f32(frame.sp + 0xC) + f32(v20 + 0x38);
        f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + f32(v20 + 0x3C);
        f32(frame.sp + 0x1C) = f32(frame.sp + 0x1C) + f32(v20 + 0x48);
        f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + f32(v20 + 0x4C);
        f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(v20 + 0x50);
        f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(v20 + 0x54);
        f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(v20 + 0x58);
        f32(frame.sp + 0x30) = f32(frame.sp + 0x30) + f32(v20 + 0x5C);
        f32(frame.sp + 0x34) = f32(frame.sp + 0x34) + f32(v20 + 0x60);
        f32(frame.sp + 0x38) = f32(frame.sp + 0x38) + f32(v20 + 0x64);
        f32(frame.sp + 0x40) = f32(frame.sp + 0x40) + f32(v20 + 0x6C);
        v11 = call(f_002E1A08, 0x2DE3C0, self, frame.sp);
    }
    return ret(v11);
}
DECOMP_PORT(002DE288, kDiffNoResult)

// CarPartTakeOff
static void decomp_002DE3D8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = call(f_002E1870, 0x2DE3F0, self, b, frame.sp + 0x50);
    if (v8 != 0) {
        call(f_002E1380, 0x2DE400, self, frame.sp);
        int32_t v17 = call(f_002DFE38, 0x2DE408, i32(frame.sp + 0x50));
        f32(frame.sp + 0x18) = f32(frame.sp + 0x18) - f32(v17 + 0x44);
        f32(frame.sp + 0x14) = f32(frame.sp + 0x14) - f32(v17 + 0x40);
        f32(frame.sp + 4) = f32(frame.sp + 4) - f32(v17 + 0x30);
        f32(frame.sp + 8) = f32(frame.sp + 8) - f32(v17 + 0x34);
        f32(frame.sp + 0xC) = f32(frame.sp + 0xC) - f32(v17 + 0x38);
        f32(frame.sp + 0x10) = f32(frame.sp + 0x10) - f32(v17 + 0x3C);
        f32(frame.sp + 0x1C) = f32(frame.sp + 0x1C) - f32(v17 + 0x48);
        f32(frame.sp + 0x20) = f32(frame.sp + 0x20) - f32(v17 + 0x4C);
        f32(frame.sp + 0x24) = f32(frame.sp + 0x24) - f32(v17 + 0x50);
        f32(frame.sp + 0x28) = f32(frame.sp + 0x28) - f32(v17 + 0x54);
        f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) - f32(v17 + 0x58);
        f32(frame.sp + 0x30) = f32(frame.sp + 0x30) - f32(v17 + 0x5C);
        f32(frame.sp + 0x34) = f32(frame.sp + 0x34) - f32(v17 + 0x60);
        f32(frame.sp + 0x38) = f32(frame.sp + 0x38) - f32(v17 + 0x64);
        f32(frame.sp + 0x40) = f32(frame.sp + 0x40) - f32(v17 + 0x6C);
        v8 = call(f_002E1A08, 0x2DE508, self, frame.sp);
    }
    return ret(v8);
}
DECOMP_PORT(002DE3D8, kDiffNoResult)

// CatalogLoad
static void decomp_002DE518(void) {
    Frame frame(0xC0);
    int32_t v257;
    int32_t i;
    int32_t v265;
    Num r269;
    int32_t v525;
    int32_t v16;
    int32_t v272;
    int32_t v20;
    int32_t v532;
    int32_t v280;
    int32_t v26;
    Num r284;
    int32_t v30;
    int32_t v287;
    int32_t v295;
    int32_t v41;
    Num r299;
    int32_t v300;
    int32_t v52;
    Num r308;
    int32_t v311;
    int32_t v319;
    Num r323;
    int32_t v326;
    int32_t v334;
    Num r338;
    int32_t v85;
    int32_t v341;
    int32_t v89;
    int32_t v349;
    int32_t v94;
    Num r353;
    int32_t v98;
    int32_t v356;
    int32_t v107;
    int32_t v364;
    int32_t v111;
    Num r368;
    int32_t v371;
    int32_t v379;
    int32_t v125;
    int32_t v127;
    Num r383;
    int32_t v386;
    int32_t v394;
    Num r398;
    int32_t v401;
    int32_t v151;
    int32_t v152;
    int32_t v409;
    int32_t v154;
    Num r413;
    int32_t v416;
    int32_t v168;
    int32_t v169;
    int32_t v424;
    Num r428;
    Num r175;
    int32_t v431;
    int32_t v178;
    int32_t v439;
    int32_t v184;
    int32_t v185;
    int32_t v186;
    Num r443;
    int32_t v189;
    int32_t v446;
    int32_t v192;
    int32_t v454;
    Num r458;
    int32_t v205;
    int32_t v208;
    int32_t v213;
    int32_t v470;
    int32_t v471;
    int32_t v473;
    int32_t v219;
    int32_t v220;
    int32_t v222;
    int32_t v227;
    int32_t v234;
    int32_t v235;
    Num r239;
    int32_t v495;
    int32_t v496;
    int32_t v242;
    int32_t v250;
    Num r254;
    i = 0;
    v16 = call(f_00134DD0, 0x2DE558, 0x41E800 /* "catalog.val" */);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = v16;
    for (;;) {
        v20 = i32(frame.sp + 4);
        v26 = call_at(i32(i32(v20) + 0xC), 0x2DEBD8, v20, i, kKeep, v20);
        v30 = i < 0xFC;
        if (v26 == 0) break;
        if (v30 == 0) {
            call(f_00331DF0, 0x2DEBF8, 0x41E810 /* "Too many parts in catalog; increase CATALOG_MAX_PARTS" */);
            break;
        }
        v41 = call_at(i32(i32(v26) + 8), 0x2DE578, v26);
        if (call(f_003A72D8, 0x2DE58C, v41, 0x41E770 /* "engine" */) != 0) {
            if (call(f_003A72D8, 0x2DE5A8, v41, 0x41E778 /* "suspension" */) != 0) {
                if (call(f_003A72D8, 0x2DE5C4, v41, 0x41E788 /* "aero" */) != 0) {
                    if (call(f_003A72D8, 0x2DE5E0, v41, 0x41E790 /* "brakes" */) != 0) {
                        v52 = call(f_003A72D8, 0x2DE5FC, v41, 0x41E798 /* "exhaust" */) == 0 ? 4 : -1;
                    } else {
                        v52 = 3;
                    }
                } else {
                    v52 = 2;
                }
            } else {
                v52 = 1;
            }
        } else {
            v52 = 0;
        }
        ++i;
        v85 = call_at(i32(i32(v26) + 0x14), 0x2DE628, v26, 0x41E870 /* "car_class" */);
        v89 = call(f_00164180, 0x2DE630, v85);
        v94 = v89 != 5 ? v89 : 0;
        v98 = v94 * 4;
        v107 = i32(v98 + 0x4AAF78);
        v111 = call_at(i32(i32(v26) + 0x18), 0x2DE67C, v26, 0x41E880 /* "image" */, 0x41E888);
        i32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 4) = v111;
        if (call(f_003A7648, 0x2DE698, v111, 0x41E888) == 0) {
            if (v52 != 0) {
                if (v52 != 1) {
                    i32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 4) = 0x41E888;
                    goto L2DE6EC;
                }
                v125 = i32(v98 + 0x4AAF88);
                v127 = 0x41E8A0 /* "suspension.img" */;
            } else {
                v125 = i32(v98 + 0x4AAF88);
                v127 = 0x41E890 /* "engine.img" */;
            }
            i32(v125 * 0x78 + v107 + 4) = v127;
        }
L2DE6EC:
        v151 = i32(i32(v26) + 0x1C);
        v152 = i32(frame.sp);
        i32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x14) = v152;
        v154 = call_at(v151, 0x2DE724, v26, 0x41E8B0 /* "price" */, v152);
        i32(frame.sp) = i32(frame.sp) + 1;
        v168 = i32(v98 + 0x4AAF88) * 0x78;
        v169 = i32(i32(v26) + 0x28);
        i32(v168 + v107 + 0xC) = v154;
        r175 = call_f_at(v169, 0x2DE764, v26, 0x41E8B8 /* "price_pct" */, v168, v169, Num(0.3f));
        v178 = i32(v26);
        v184 = i32(v98 + 0x4AAF88) * 0x78 + v107;
        i32(v184 + 0x18) = v94;
        v185 = i32(v178 + 0x14);
        v186 = i32(v98 + 0x4AAF88);
        f32(v184 + 0x10) = r175;
        v189 = v186 * 0x78;
        i32(v189 + v107 + 0x1C) = v52;
        v192 = call_at(v185, 0x2DE7A0, v26, 0x41E8C8 /* "name" */, v189);
        v205 = i32(i32(v26) + 0x18);
        i32(i32(v98 + 0x4AAF88) * 0x78 + v107) = v192;
        v208 = call_at(v205, 0x2DE7D0, v26, 0x41E8D0 /* "desc" */, 0x41E8D8 /* "No description." */, v205);
        v213 = i32(v26);
        v219 = i32(v98 + 0x4AAF88) * 0x78 + v107;
        v220 = i32(v213 + 0xC);
        i32(v219 + 8) = v208;
        v222 = call_at(v220, 0x2DE7F8, v26, 0x41E8E8 /* "default" */, v219, v213);
        v227 = i32(v26);
        v234 = i32(v98 + 0x4AAF88) * 0x78 + v107;
        v235 = i32(v227 + 0x28);
        i32(v234 + 0x20) = v222;
        r239 = call_f_at(v235, 0x2DE824, v26, 0x41E8F0 /* "drag" */, v234, v227, Num(0.0f));
        v242 = i32(v26);
        v250 = i32(v242 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x44) = r239;
        r254 = call_f_at(v250, 0x2DE850, v26, 0x41E8F8 /* "mass" */, v242, Num(0.0f));
        v257 = i32(v26);
        v265 = i32(v257 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x40) = r254;
        r269 = call_f_at(v265, 0x2DE87C, v26, 0x41E900 /* "power" */, v257, Num(0.0f));
        v272 = i32(v26);
        v280 = i32(v272 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x30) = r269;
        r284 = call_f_at(v280, 0x2DE8A8, v26, 0x41E908 /* "redline" */, v272, Num(0.0f));
        v287 = i32(v26);
        v295 = i32(v287 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x34) = r284;
        r299 = call_f_at(v295, 0x2DE8D4, v26, 0x41E918 /* "torque_rpm" */, Num(0.0f));
        v300 = i32(v287 + 0x28);
        r308 = call_f_at(v300, 0x2DE8EC, v26, 0x41E910 /* "rpm" */, v300, 0x420000 /* "Allocated:" */, r299);
        v311 = i32(v26);
        v319 = i32(v311 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x38) = r308;
        r323 = call_f_at(v319, 0x2DE918, v26, 0x41E928 /* "power_rpm" */, v311, Num(0.0f));
        v326 = i32(v26);
        v334 = i32(v326 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x3C) = r323;
        r338 = call_f_at(v334, 0x2DE944, v26, 0x41E938 /* "f_grip" */, v326, Num(0.0f));
        v341 = i32(v26);
        v349 = i32(v341 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x48) = r338;
        r353 = call_f_at(v349, 0x2DE970, v26, 0x41E940 /* "r_grip" */, v341, Num(0.0f));
        v356 = i32(v26);
        v364 = i32(v356 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x4C) = r353;
        r368 = call_f_at(v364, 0x2DE99C, v26, 0x41E948 /* "f_downforce" */, v356, Num(0.0f));
        v371 = i32(v26);
        v379 = i32(v371 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x50) = r368;
        r383 = call_f_at(v379, 0x2DE9C8, v26, 0x41E958 /* "r_downforce" */, v371, Num(0.0f));
        v386 = i32(v26);
        v394 = i32(v386 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x54) = r383;
        r398 = call_f_at(v394, 0x2DE9F4, v26, 0x41E968 /* "f_compliance" */, v386, Num(0.0f));
        v401 = i32(v26);
        v409 = i32(v401 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x58) = r398;
        r413 = call_f_at(v409, 0x2DEA20, v26, 0x41E978 /* "r_compliance" */, v401, Num(0.0f));
        v416 = i32(v26);
        v424 = i32(v416 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x5C) = r413;
        r428 = call_f_at(v424, 0x2DEA4C, v26, 0x41E988 /* "brake" */, v416, Num(0.0f));
        v431 = i32(v26);
        v439 = i32(v431 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x60) = r428;
        r443 = call_f_at(v439, 0x2DEA78, v26, 0x41E990 /* "damage" */, v431, Num(0.0f));
        v446 = i32(v26);
        v454 = i32(v446 + 0x28);
        f32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x64) = r443;
        r458 = call_f_at(v454, 0x2DEAA4, v26, 0x41E998 /* "breakdown" */, v446, Num(0.0f));
        v470 = i32(v98 + 0x4AAF88) * 0x78 + v107;
        v471 = i32(i32(v26) + 0x18);
        f32(v470 + 0x6C) = r458;
        v473 = call_at(v471, 0x2DEAD8, v26, 0x41E9A8 /* "body_style" */, 0x41E9B8 /* "chevy" */, v470);
        if (call(f_003A72D8, 0x2DEAEC, v473, 0x41E9C0 /* "pontiac" */) != 0) {
            if (call(f_003A72D8, 0x2DEB14, v473, 0x41E9C8 /* "ford" */) != 0) {
                if (call(f_003A72D8, 0x2DEB30, v473, 0x41E9B8 /* "chevy" */) != 0) {
                    if (call(f_003A72D8, 0x2DEB44, v473, 0x41E9D0 /* "dodge" */) == 0) {
                        v495 = i32(v98 + 0x4AAF88);
                        v496 = 3;
                        goto L2DEB6C;
                    }
                    call(f_00331E48, 0x2DEB64, 0x41E9D8 /* "Catalog: Bad bodystyle: %s" */, v473);
                }
                v495 = i32(v98 + 0x4AAF88);
                v496 = 2;
            } else {
                v495 = i32(v98 + 0x4AAF88);
                v496 = 1;
            }
L2DEB6C:
            i32(v495 * 0x78 + v107 + 0x24) = v496;
        } else {
            i32(i32(v98 + 0x4AAF88) * 0x78 + v107 + 0x24) = 0;
        }
        v525 = call_at(i32(i32(v26) + 0x18), 0x2DEB98, v26, 0x41E9F8 /* "chassis" */, 0x41EA00 /* "stock" */);
        v532 = i32(v98 + 0x4AAF88);
        i32(v98 + 0x4AAF88) = v532 + 1;
        i32(v532 * 0x78 + v107 + 0x28) = v525;
    }
    call(f_00134D60, 0x2DEC00, i32(frame.sp + 4));
    return ret(1);
}
DECOMP_PORT(002DE518, 0)

// CatalogBegin
static void decomp_002DEC38(void) {
    Frame frame(0x60);
    i32(0x4AAF78) = call(f_0012E7D0, 0x2DEC74, 0x1D88, 0x41EA08 /* "parts list" */);
    i32(0x4AAF88) = 0;
    i32(0x4AAF7C) = call(f_0012E7D0, 0x2DEC88, 0x1D88, 0x41EA08 /* "parts list" */);
    i32(0x4AAF8C) = 0;
    i32(0x4AAF80) = call(f_0012E7D0, 0x2DEC9C, 0x1D88, 0x41EA08 /* "parts list" */);
    i32(0x4AAF90) = 0;
    i32(0x4AAF84) = call(f_0012E7D0, 0x2DECB0, 0x1D88, 0x41EA08 /* "parts list" */);
    i32(0x4AAF94) = 0;
    if (call(f_002DE518, 0x2DECBC) == 0) return tail(frame, f_00331DF0, 0x41EA18 /* "Couldn't load catalog!" */);
    i32(0x3D9380) = 1;
    return ret(1);
}
DECOMP_PORT(002DEC38, kDiffNoResult)

// CatalogBestOfKind
static void decomp_002DEE30(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002DD1C8, 0x2DEE50, b);
    int32_t v14 = self * 4;
    int32_t v20 = i32(v14 + 0x4AAF88);
    int32_t v21 = i32(v14 + 0x4AAF78);
    if (v20 > 0) {
        int32_t v22 = v21 + 0x2C;
        int32_t v23 = v20;
        for (;;) {
            v20 = i32(v22 - 0xC);
            --v23;
            if (v20 != 0) {
                f32(b + 0x18) = f32(b + 0x18) + f32(v22 + 0x18);
                f32(b + 0x14) = f32(b + 0x14) + f32(v22 + 0x14);
                f32(b + 4) = f32(b + 4) + f32(v22 + 4);
                f32(b + 8) = f32(b + 8) + f32(v22 + 8);
                f32(b + 0xC) = f32(b + 0xC) + f32(v22 + 0xC);
                f32(b + 0x10) = f32(b + 0x10) + f32(v22 + 0x10);
                f32(b + 0x1C) = f32(b + 0x1C) + f32(v22 + 0x1C);
                f32(b + 0x20) = f32(b + 0x20) + f32(v22 + 0x20);
                f32(b + 0x24) = f32(b + 0x24) + f32(v22 + 0x24);
                f32(b + 0x28) = f32(b + 0x28) + f32(v22 + 0x28);
                f32(b + 0x2C) = f32(b + 0x2C) + f32(v22 + 0x2C);
                f32(b + 0x30) = f32(b + 0x30) + f32(v22 + 0x30);
                f32(b + 0x34) = f32(b + 0x34) + f32(v22 + 0x34);
                f32(b + 0x38) = f32(b + 0x38) + f32(v22 + 0x38);
                f32(b + 0x40) = f32(b + 0x40) + f32(v22 + 0x40);
            }
            v22 += 0x78;
            if (v23 == 0) break;
        }
    }
    return ret(v20);
}
DECOMP_PORT(002DEE30, 0)

// CatalogPartTexts
static void decomp_002DEF98(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v509;
    int32_t v517;
    int32_t v518;
    Num r531;
    Num r534;
    int32_t v279;
    Num r280;
    int32_t v30;
    Num r283;
    int32_t v286;
    int32_t v36;
    int32_t v287;
    int32_t v289;
    uint64_t v40;
    uint64_t v41;
    uint64_t v42;
    Num r296;
    int32_t v44;
    int32_t v47;
    int32_t v48;
    int32_t v50;
    uint64_t v306;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    uint64_t v55;
    int32_t v565;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    int32_t v62;
    int32_t v315;
    Num r316;
    Num r321;
    int32_t v68;
    int32_t v326;
    int32_t v327;
    Num r329;
    Num r334;
    int32_t v339;
    int32_t v340;
    int32_t v87;
    int32_t v88;
    Num r343;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    Num r347;
    int32_t v94;
    int32_t v95;
    int32_t v96;
    int32_t v97;
    int32_t v98;
    int32_t v99;
    Num r349;
    int32_t v103;
    int32_t v104;
    int32_t v105;
    int32_t v106;
    int32_t v360;
    uint64_t v367;
    int32_t v112;
    int32_t v113;
    int32_t v370;
    int32_t v371;
    int32_t v372;
    int32_t v377;
    int32_t v378;
    int32_t v385;
    int32_t v386;
    Num r399;
    Num r402;
    Num r409;
    Num r541;
    uint64_t v422;
    int32_t v423;
    int32_t v429;
    int32_t v430;
    Num r443;
    Num r446;
    Num r453;
    uint64_t v466;
    int32_t v211;
    int32_t v472;
    int32_t v473;
    Num r222;
    Num r224;
    Num r486;
    Num r489;
    Num r555;
    int32_t v240;
    int32_t v241;
    Num r496;
    Num r249;
    int32_t v251;
    uint64_t v253;
    int32_t v510;
    int32_t v511;
    if (e != -1) {
        call(f_002E1380, 0x2DF004, e, frame.sp);
        v30 = frame.sp + 0x50;
    } else {
        call(f_002DD1C8, 0x2DEFF0, frame.sp);
        v30 = frame.sp + 0x50;
    }
    v36 = frame.sp;
    for (;;) {
        v40 = u64(v36 + 8);
        v41 = u64(v36 + 0x10);
        v42 = u64(v36 + 0x18);
        u64(v30) = u64(v36);
        u64(v30 + 8) = v40;
        u64(v30 + 0x10) = v41;
        u64(v30 + 0x18) = v42;
        v36 += 0x20;
        v30 += 0x20;
        if (v36 == frame.sp + 0x40) {
            v44 = i32(v36 + 8);
            u64(v30) = u64(v36);
            i32(v30 + 8) = v44;
            if (self >= 0) {
                v47 = 0x4AAF88;
                v48 = 0x4AAF78;
                v50 = 0x4AAF88;
                for (;;) {
                    v52 = 0;
                    v53 = i32(v48);
                    if (i32(v47) > 0) {
                        v42 = i32(v50);
                        v54 = v53;
                        v40 = v53 + 0x14;
                        v55 = v42 & 3;
                        if ((int64_t)v42 > (int64_t)0) {
                            if (v55 == 0) {
                                v62 = i32(v40);
                                goto L2DF12C;
                            }
                            if ((int64_t)v55 < (int64_t)2) {
                                v61 = i32(v40);
                                goto L2DF108;
                            }
                            if ((int64_t)v55 < (int64_t)3) {
                                v60 = i32(v40);
                            } else {
                                v59 = v54;
                                if (i32(v54 + 0x14) == self) goto L2DF010;
                                v40 = v54 + 0x8C;
                                v52 = 1;
                                v54 += 0x78;
                                v60 = i32(v40);
                            }
                            v59 = v54;
                            if (v60 == self) goto L2DF010;
                            v40 += 0x78;
                            v54 += 0x78;
                            ++v52;
                        }
                        v61 = i32(v40);
L2DF108:
                        v59 = v54;
                        if (v61 == self) goto L2DF010;
                        ++v52;
                        v40 += 0x78;
                        v54 += 0x78;
                        if ((int64_t)v52 >= (int64_t)v42) goto L2DF16C;
L2DF128:
                        for (;;) {
                            v62 = i32(v40);
                            break;
                        }
L2DF12C:
                        v59 = v54;
                        if (v62 != self) {
                            v59 = v54 + 0x78;
                            if (i32(v40 + 0x78) != self) {
                                v59 = v54 + 0xF0;
                                if (i32(v40 + 0xF0) != self) {
                                    v59 = v54 + 0x168;
                                    if (i32(v40 + 0x168) != self) {
                                        v52 += 4;
                                        v40 += 0x1E0;
                                        v54 += 0x1E0;
                                        if ((int64_t)v52 < (int64_t)v42) goto L2DF128;
                                        goto L2DF16C;
                                    }
                                }
                            }
                        }
L2DF010:
                        v68 = v59;
                        if (v68 != 0) goto L2DF1A0;
                        break;
                    }
L2DF16C:
                    v47 += 4;
                    v48 += 4;
                    v50 += 4;
                    if (v47 >= 0x4AAF98) {
                        v68 = 0;
                        break;
                    }
                }
                call(f_00331DF0, 0x2DF19C, 0x41EB20 /* "CatalogGetPart: tried to find this part key, but it wasn't t" */, self, v40, v52, v42, v47, v50, 0x4AAF98);
L2DF1A0:
                if (e != -1 && call(f_002E1870, 0x2DF1B4, e, i32(v68 + 0x1C), frame.sp + 0xA0) != 0) {
                    v87 = 0x4AAF88;
                    v88 = i32(frame.sp + 0xA0);
                    v90 = v68 + 0x2C;
                    v91 = 0x4AAF78;
                    v92 = 0x4AAF88;
                    for (;;) {
                        v94 = 0;
                        v95 = i32(v91);
                        if (i32(v87) > 0) {
                            v96 = i32(v92);
                            v97 = v95;
                            v98 = v95 + 0x14;
                            v99 = v96 & 3;
                            if (v96 > 0) {
                                if (v99 == 0) {
                                    v106 = i32(v98);
                                    goto L2DF274;
                                }
                                if (v99 < 2) {
                                    v105 = i32(v98);
                                    goto L2DF250;
                                }
                                if (v99 < 3) {
                                    v104 = i32(v98);
                                } else {
                                    v103 = v97;
                                    if (i32(v97 + 0x14) == v88) goto L2DF018;
                                    v98 = v97 + 0x8C;
                                    v94 = 1;
                                    v97 += 0x78;
                                    v104 = i32(v98);
                                }
                                v103 = v97;
                                if (v104 == v88) goto L2DF018;
                                v98 += 0x78;
                                v97 += 0x78;
                                ++v94;
                            }
                            v105 = i32(v98);
L2DF250:
                            v103 = v97;
                            if (v105 == v88) goto L2DF018;
                            ++v94;
                            v98 += 0x78;
                            v97 += 0x78;
                            if (v94 >= v96) goto L2DF2B4;
L2DF270:
                            for (;;) {
                                v106 = i32(v98);
                                break;
                            }
L2DF274:
                            v103 = v97;
                            if (v106 != v88) {
                                v103 = v97 + 0x78;
                                if (i32(v98 + 0x78) != v88) {
                                    v103 = v97 + 0xF0;
                                    if (i32(v98 + 0xF0) != v88) {
                                        v103 = v97 + 0x168;
                                        if (i32(v98 + 0x168) != v88) {
                                            v94 += 4;
                                            v98 += 0x1E0;
                                            v97 += 0x1E0;
                                            if (v94 < v96) goto L2DF270;
                                            goto L2DF2B4;
                                        }
                                    }
                                }
                            }
L2DF018:
                            v112 = v103;
                            v113 = v112 + 0x2C;
                            if (v112 != 0) goto L2DF2E4;
                            break;
                        }
L2DF2B4:
                        v87 += 4;
                        v91 += 4;
                        v92 += 4;
                        if (v87 >= 0x4AAF98) {
                            v112 = 0;
                            break;
                        }
                    }
                    call(f_00331DF0, 0x2DF2E0, 0x41EB20 /* "CatalogGetPart: tried to find this part key, but it wasn't t" */, v88);
                    v113 = v112 + 0x2C;
L2DF2E4:
                    f32(frame.sp + 0x18) = f32(frame.sp + 0x18) - f32(v113 + 0x18);
                    f32(frame.sp + 0x14) = f32(frame.sp + 0x14) - f32(v113 + 0x14);
                    f32(frame.sp + 4) = f32(frame.sp + 4) - f32(v113 + 4);
                    f32(frame.sp + 8) = f32(frame.sp + 8) - f32(v113 + 8);
                    f32(frame.sp + 0xC) = f32(frame.sp + 0xC) - f32(v113 + 0xC);
                    f32(frame.sp + 0x10) = f32(frame.sp + 0x10) - f32(v113 + 0x10);
                    f32(frame.sp + 0x1C) = f32(frame.sp + 0x1C) - f32(v113 + 0x1C);
                    f32(frame.sp + 0x20) = f32(frame.sp + 0x20) - f32(v113 + 0x20);
                    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) - f32(v113 + 0x24);
                    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) - f32(v113 + 0x28);
                    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) - f32(v113 + 0x2C);
                    f32(frame.sp + 0x30) = f32(frame.sp + 0x30) - f32(v113 + 0x30);
                    f32(frame.sp + 0x34) = f32(frame.sp + 0x34) - f32(v113 + 0x34);
                    f32(frame.sp + 0x38) = f32(frame.sp + 0x38) - f32(v113 + 0x38);
                    f32(frame.sp + 0x40) = f32(frame.sp + 0x40) - f32(v113 + 0x40);
                } else {
                    v90 = v68 + 0x2C;
                }
                f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + f32(v90 + 0x18);
                f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + f32(v90 + 0x14);
                f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v90 + 4);
                f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v90 + 8);
                f32(frame.sp + 0xC) = f32(frame.sp + 0xC) + f32(v90 + 0xC);
                f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + f32(v90 + 0x10);
                f32(frame.sp + 0x1C) = f32(frame.sp + 0x1C) + f32(v90 + 0x1C);
                f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + f32(v90 + 0x20);
                f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(v90 + 0x24);
                f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(v90 + 0x28);
                f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(v90 + 0x2C);
                f32(frame.sp + 0x30) = f32(frame.sp + 0x30) + f32(v90 + 0x30);
                f32(frame.sp + 0x34) = f32(frame.sp + 0x34) + f32(v90 + 0x34);
                f32(frame.sp + 0x38) = f32(frame.sp + 0x38) + f32(v90 + 0x38);
                f32(frame.sp + 0x40) = f32(frame.sp + 0x40) + f32(v90 + 0x40);
            }
            v211 = 0;
            if ((uint32_t)b < (uint32_t)0xB) {
                if (b == 1) {
                    v509 = i32(0x41EB68 /* "Power" */);
                    v510 = i8(0x41EB6C);
                    v511 = i8(0x41EB6D);
                    i32(c) = v509;
                    i8(c + 4) = v510;
                    i8(c + 5) = v511;
                    v517 = 0x2B;
                    v518 = call_at(i32(i32(f) + 8), 0x2DF550, f, 0x41EB70 /* "EngineNormal" */, 0x41EB68 /* "Power" */, kKeep, v509);
                    r531 = call_f_at(i32(i32(v518) + 0x24), 0x2DF570, v518, 0x41EB80 /* "power_max" */);
                    r534 = f32(frame.sp + 4);
                    r541 = call_f_at(i32(i32(v518) + 0x24), 0x2DF58C, v518, 0x41EB80 /* "power_max" */);
                    r249 = r534 * r531 - f32(frame.sp + 0x54) * r541;
                    if (r249 < 0.0f) v517 = 0x2D;
                    v367 = call_wide(f_003A3CC8, 0x2DF5BC, Num(abs(r249)));
                    v370 = d;
                    v371 = 0x41EB90 /* "%c%3.0f hp" */;
                    v372 = v517;
                } else {
                    if (b == 2) {
                        v466 = u64(0x41EBA0 /* "Redline" */);
                        u64(c) = v466;
                        v472 = 0x2B;
                        v473 = call_at(i32(i32(f) + 8), 0x2DF600, f, 0x41EB70 /* "EngineNormal" */, kKeep, v466);
                        r486 = call_f_at(i32(i32(v473) + 0x24), 0x2DF620, v473, 0x41E908 /* "redline" */);
                        r489 = f32(frame.sp + 8);
                        r496 = call_f_at(i32(i32(v473) + 0x24), 0x2DF63C, v473, 0x41E908 /* "redline" */);
                        r249 = r489 * r486 - f32(frame.sp + 0x58) * r496;
                        if (r249 < 0.0f) v472 = 0x2D;
                        v367 = call_wide(f_003A3CC8, 0x2DF66C, Num(abs(r249)));
                        v370 = d;
                        v371 = 0x41EBA8 /* "%c%4.0f rpm" */;
                        v372 = v472;
                    } else {
                        if (b == 3) {
                            v422 = u64(0x41EBB8 /* "Peak Torque" */);
                            v423 = i32(0x41EBC0 /* "que" */);
                            u64(c) = v422;
                            i32(c + 8) = v423;
                            v429 = 0x2B;
                            v430 = call_at(i32(i32(f) + 8), 0x2DF6C0, f, 0x41EB70 /* "EngineNormal" */, v422, v423);
                            r443 = call_f_at(i32(i32(v430) + 0x24), 0x2DF6E0, v430, 0x41E918 /* "torque_rpm" */);
                            r446 = f32(frame.sp + 0xC);
                            r453 = call_f_at(i32(i32(v430) + 0x24), 0x2DF6FC, v430, 0x41E918 /* "torque_rpm" */);
                            r249 = r446 * r443 - f32(frame.sp + 0x5C) * r453;
                            if (r249 < 0.0f) v429 = 0x2D;
                            v211 = 1;
                            v367 = call_wide(f_003A3CC8, 0x2DF730, Num(abs(r249)));
                            v370 = d;
                            v371 = 0x41EBA8 /* "%c%4.0f rpm" */;
                            v372 = v429;
                        } else {
                            if (b == 4) {
                                v377 = i8(0x41EBCC);
                                v378 = i8(0x41EBCD);
                                i32(c) = i32(0x41EBC8 /* "Weight" */);
                                i8(c + 4) = v377;
                                i8(c + 5) = v378;
                                i8(c + 6) = i8(0x41EBCE);
                                v385 = 0x2B;
                                v386 = call_at(i32(i32(f) + 8), 0x2DF78C, f, 0x41EBD0 /* "Chassis" */, v377, v378, 0x41EBC8 /* "Weight" */);
                                r399 = call_f_at(i32(i32(v386) + 0x24), 0x2DF7AC, v386, 0x41E8F8 /* "mass" */);
                                r402 = f32(frame.sp + 0x14);
                                r409 = call_f_at(i32(i32(v386) + 0x24), 0x2DF7C8, v386, 0x41E8F8 /* "mass" */);
                                r249 = r402 * r399 - f32(frame.sp + 0x64) * r409;
                                if (r249 < 0.0f) v385 = 0x2D;
                                v211 = 1;
                                v367 = call_wide(f_003A3CC8, 0x2DF7FC, Num(abs(r249)));
                                v370 = d;
                                v371 = 0x41EBD8 /* "%c%4.0f lbs" */;
                                v372 = v385;
                            } else {
                                if (b == 5) {
                                    r347 = f32(frame.sp + 0x18);
                                    r349 = f32(frame.sp + 0x68);
                                    v360 = i8(0x41EBEC);
                                    i32(c) = i32(0x41EBE8 /* "Drag" */);
                                    i8(c + 4) = v360;
                                    r249 = max(0.0f, min(r347 - 0.5f, 1.0f)) * 10.0f - max(0.0f, min(r349 - 0.5f, 1.0f)) * 10.0f;
                                    v279 = 0x2B;
                                    if (r249 < 0.0f) v279 = 0x2D;
                                    r343 = abs(r249);
                                    v211 = 1;
                                } else {
                                    if (b == 6) {
                                        r329 = f32(frame.sp + 0x1C);
                                        r334 = f32(frame.sp + 0x6C);
                                        v339 = i8(0x41EC00);
                                        v340 = i8(0x41EC01);
                                        u64(c) = u64(0x41EBF8 /* "Front Grip" */);
                                        i8(c + 8) = v339;
                                        i8(c + 9) = v340;
                                        i8(c + 0xA) = i8(0x41EC02);
                                        r249 = r329 * 10.0f - r334 * 10.0f;
                                        v315 = r249 < 0.0f;
                                        v279 = 0x2B;
                                    } else {
                                        if (b == 7) {
                                            r316 = f32(frame.sp + 0x20);
                                            r321 = f32(frame.sp + 0x70);
                                            v326 = i8(0x41EC10);
                                            v327 = i8(0x41EC11);
                                            u64(c) = u64(0x41EC08 /* "Rear Grip" */);
                                            i8(c + 8) = v326;
                                            i8(c + 9) = v327;
                                            r249 = r316 * 10.0f - r321 * 10.0f;
                                            v315 = r249 < 0.0f;
                                            v279 = 0x2B;
                                        } else {
                                            if (b == 8) {
                                                r296 = f32(frame.sp + 0x74);
                                                v279 = 0x2B;
                                                r280 = (f32(frame.sp + 0x24) - -0.3f) / 0.3f;
                                                v306 = u64(0x41EC20 /* "wnforce" */);
                                                u64(c) = u64(0x41EC18 /* "Front Downforce" */);
                                                u64(c + 8) = v306;
                                                r283 = (r296 - -0.3f) / 0.3f;
                                            } else {
                                                if (b != 9) {
                                                    if (b != 0xA) goto L2DF4F0;
                                                    r222 = f32(frame.sp + 0x38);
                                                    r224 = f32(frame.sp + 0x88);
                                                    v240 = i8(0x41EC40);
                                                    v241 = i8(0x41EC41);
                                                    u64(c) = u64(0x41EC38 /* "Durability" */);
                                                    i8(c + 8) = v240;
                                                    i8(c + 9) = v241;
                                                    i8(c + 0xA) = i8(0x41EC42);
                                                    r249 = max(0.0f, min((r222 - 2.1f) / -0.7499999f, 1.0f)) * 10.0f - max(0.0f, min((r224 - 2.1f) / -0.7499999f, 1.0f)) * 10.0f;
                                                    v251 = 0x2B;
                                                    if (r249 < 0.0f) v251 = 0x2D;
                                                    v253 = call_wide(f_003A3CC8, 0x2DFB90, Num(abs(r249)));
                                                    call(f_003A7068, 0x2DFBA4, d, 0x41EBF0 /* "%c%3.1f" */, v251, v253);
                                                    goto L2DFBA4;
                                                }
                                                v279 = 0x2B;
                                                r280 = (f32(frame.sp + 0x28) - -0.3f) / 0.3f;
                                                r283 = (f32(frame.sp + 0x78) - -0.3f) / 0.3f;
                                                v286 = i32(0x41EC30 /* "nforce" */);
                                                v287 = i8(0x41EC34);
                                                u64(c) = u64(0x41EC28 /* "Rear Downforce" */);
                                                i32(c + 8) = v286;
                                                i8(c + 0xC) = v287;
                                                v289 = i8(0x41EC36);
                                                i8(c + 0xD) = i8(0x41EC35);
                                                i8(c + 0xE) = v289;
                                            }
                                            r249 = max(0.0f, min(r280, 1.0f)) * 9.0f + 1.0f - (max(0.0f, min(r283, 1.0f)) * 9.0f + 1.0f);
                                            v315 = r249 < 0.0f;
                                        }
                                    }
                                    if (v315) v279 = 0x2D;
                                    r343 = abs(r249);
                                }
                                v367 = call_wide(f_003A3CC8, 0x2DFABC, r343);
                                v370 = d;
                                v371 = 0x41EBF0 /* "%c%3.1f" */;
                                v372 = v279;
                            }
                        }
                    }
                }
                call(f_003A7068, 0x2DFAD0, v370, v371, v372, v367);
                r555 = abs(r249);
                goto L2DFBA8;
            }
L2DF4F0:
            r249 = 0.0f;
            i8(c) = u8(0x41E888);
            i8(d) = u8(0x41E888);
L2DFBA4:
            r555 = abs(r249);
L2DFBA8:
            if (!(r555 <= 1.1920929e-07f)) {
                if (v211 == 0) {
                    v565 = 1;
                    if (0.0f < r249) v565 = 0;
                } else {
                    v565 = 1;
                    if (!(0.0f < r249)) v565 = 0;
                }
            } else {
                v565 = 2;
            }
            return ret(v565);
        }
    }
}
DECOMP_PORT(002DEF98, kDiffNoResult)

// CareerShopStaticInit
static void decomp_002DFC48(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2DFC5C, 0x4AAF70));
}
DECOMP_PORT(002DFC48, 0)

// CatalogPriceForCar
static void decomp_002DFC68(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3;
    int32_t v13;
    int32_t v14;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v28;
    int32_t v30;
    int32_t v33;
    int32_t v44;
    v3 = 0x4AAF88;
    v13 = 0x4AAF78;
    v14 = 0x4AAF88;
    for (;;) {
        v16 = 0;
        v17 = i32(v13);
        if (i32(v3) > 0) {
            v18 = i32(v14);
            v19 = v17;
            v20 = v18 & 3;
            if (v18 > 0) {
                if (v20 == 0) {
                    v26 = i32(v19 + 0x14);
                    goto L2DFD14;
                }
                if (v20 < 2) {
                    v25 = i32(v19 + 0x14);
                    goto L2DFCF8;
                }
                v24 = i32(v19 + 0x14);
                if (v20 >= 3) {
                    v16 = 1;
                    if (v24 == self) goto L2DFD1C;
                    v19 += 0x78;
                    v24 = i32(v19 + 0x14);
                }
                ++v16;
                if (v24 == self) goto L2DFD1C;
                v19 += 0x78;
            }
            v25 = i32(v19 + 0x14);
L2DFCF8:
            ++v16;
            if (v25 == self) goto L2DFD1C;
            v19 += 0x78;
            if (v16 >= v18) goto L2DFD64;
L2DFD10:
            for (;;) {
                v26 = i32(v19 + 0x14);
                break;
            }
L2DFD14:
            v28 = v19 + 0x78;
            if (v26 != self) {
                v30 = v28;
                if (i32(v28 + 0x14) == self) goto L2DFD7C;
                v30 = v19 + 0xF0;
                if (i32(v19 + 0x104) == self) goto L2DFD7C;
                v33 = v19 + 0x168;
                v16 += 4;
                if (i32(v33 + 0x14) == self) {
                    v30 = v33;
                    goto L2DFD7C;
                }
                v19 += 0x1E0;
                if (v16 < v18) goto L2DFD10;
                goto L2DFD64;
            }
L2DFD1C:
            v30 = v19;
L2DFD7C:
            if (v30 != 0) goto L2DFD90;
            break;
        }
L2DFD64:
        v3 += 4;
        v13 += 4;
        v14 += 4;
        if (v3 >= 0x4AAF98) {
            v30 = 0;
            break;
        }
    }
    call(f_00331DF0, 0x2DFD90, 0x41EB20 /* "CatalogGetPart: tried to find this part key, but it wasn't t" */, self, v16, self);
L2DFD90:
    v44 = call(f_002E4440, 0x2DFD98, b);
    return ret(to_int(f32(v30 + 0x10) * to_float(i32(v44 + 8)) + 0.5f));
}
DECOMP_PORT(002DFC68, 0)

// CatalogPartAt
static void decomp_002DFDD0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self * 4 + 0x4AAF78) + b * 0x78);
}
DECOMP_PORT(002DFDD0, 0)

// CatalogPartCount
static void decomp_002DFE10(void) {
    return ret(i32(0x4AAF88) + i32(0x4AAF8C) + i32(0x4AAF90) + i32(0x4AAF94));
}
DECOMP_PORT(002DFE10, 0)

// CatalogFindPart
static void decomp_002DFE38(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v3;
    int32_t v10;
    int32_t v11;
    int32_t v13;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v26;
    int32_t v30;
    int32_t v33;
    v3 = 0x4AAF88;
    v10 = 0x4AAF78;
    v11 = 0x4AAF88;
    for (;;) {
        v13 = 0;
        v14 = i32(v10);
        if (i32(v3) > 0) {
            v15 = i32(v11);
            v16 = v14;
            v17 = v15 & 3;
            if (v15 > 0) {
                if (v17 == 0) {
                    v24 = i32(v16 + 0x14);
                    goto L2DFEE4;
                }
                if (v17 < 2) {
                    v23 = i32(v16 + 0x14);
                    goto L2DFEC8;
                }
                v21 = i32(v16 + 0x14);
                if (v17 >= 3) {
                    v22 = v16;
                    if (v21 == self) goto L2DFF4C;
                    v16 += 0x78;
                    v13 = 1;
                    v21 = i32(v16 + 0x14);
                }
                v22 = v16;
                if (v21 == self) goto L2DFF4C;
                v16 += 0x78;
                ++v13;
            }
            v23 = i32(v16 + 0x14);
L2DFEC8:
            v22 = v16;
            if (v23 == self) goto L2DFF4C;
            ++v13;
            v16 += 0x78;
            if (v13 >= v15) goto L2DFF34;
L2DFEE0:
            for (;;) {
                v24 = i32(v16 + 0x14);
                break;
            }
L2DFEE4:
            v26 = v16 + 0x78;
            if (v24 != self) {
                v22 = v26;
                if (i32(v26 + 0x14) != self) {
                    v22 = v16 + 0xF0;
                    if (i32(v16 + 0x104) != self) {
                        v30 = v16 + 0x168;
                        if (i32(v30 + 0x14) != self) {
                            v13 += 4;
                            v16 += 0x1E0;
                            if (v13 < v15) goto L2DFEE0;
                            goto L2DFF34;
                        }
                        v22 = v30;
                    }
                }
            } else {
                v22 = v16;
            }
L2DFF4C:
            v33 = v22;
            if (v22 != 0) return ret(v33);
            break;
        }
L2DFF34:
        v3 += 4;
        v10 += 4;
        v11 += 4;
        if (v3 >= 0x4AAF98) {
            v22 = 0;
            break;
        }
    }
    call(f_00331DF0, 0x2DFF60, 0x41EB20 /* "CatalogGetPart: tried to find this part key, but it wasn't t" */, self);
    v33 = v22;
    return ret(v33);
}
DECOMP_PORT(002DFE38, 0)

// CatalogPartField1C
static void decomp_002DFF78(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = call(f_002DFE38, 0x2DFF88, self);
    return ret(i32(v4 + 0x1C));
}
DECOMP_PORT(002DFF78, 0)

// CarPartRemoveOld
static void decomp_002DFF98(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00331DF0, 0x2DFFBC, 0x41EAC8 /* "This function is obsolescent and should not used!!!!" */, b);
    int32_t v17 = call(f_002E1870, 0x2DFFCC, self, b, frame.sp);
    if (v17 != 0) {
        call(f_002DE3D8, 0x2DFFE0, self, b);
        call(f_002E18E0, 0x2DFFEC, self, b);
        int32_t v33 = call(f_002DFC68, 0x2DFFF8, i32(frame.sp), self);
        v17 = call(f_002E1D60, 0x2E0000, v33);
    }
    return ret(v17);
}
DECOMP_PORT(002DFF98, kDiffNoResult)

// CatalogEnd
static void decomp_002E0018(void) {
    Frame frame(0x20);
    int32_t v16;
    int32_t v13;
    int32_t v4 = 0x4B0000;
    i32(0x3D9380) = 0;
    int32_t v6 = i32(0x4AAF78);
    if (v6 != 0) v4 = call(f_0012DC38, 0x2E0044, v6);
    int32_t v10 = i32(0x4AAF7C);
    if (v10 == 0) {
        v13 = i32(0x4AAF80);
    } else {
        v4 = call(f_0012DC38, 0x2E005C, v10);
        v13 = i32(0x4AAF80);
    }
    if (v13 == 0) {
        v16 = i32(0x4AAF84);
    } else {
        v4 = call(f_0012DC38, 0x2E0070, v13);
        v16 = i32(0x4AAF84);
    }
    if (v16 != 0) v4 = call(f_0012DC38, 0x2E0084, v16);
    return ret(v4);
}
DECOMP_PORT(002E0018, kDiffNoResult)

// CareerFinish
static void decomp_002E0098(void) {
    Frame frame(0x10);
    const int32_t d = arg(3);
    call(f_002E0200, 0x2E00A8, kKeep, kKeep, kKeep, d);
    i32(0x3D9390) = 0;
    call(f_002E0138, 0x2E00B4);
    call(f_002E1FD0, 0x2E00BC);
    return tail(frame, f_002E11B8);
}
DECOMP_PORT(002E0098, 0)
