// The credits.
// Limits: 1,024 letters-and-lines entries at a time.
// Files: *uibig.res/credits.img, donfontsm.gtx, donfont.gtx.
// State: 0x4AAF18, 0x4AAF1C, 0x3DC978, 0x4A8F0C, 0x4A8F10, 0x4A8F14, 0x4A8F08, 0x4A8EE0, 0x3D8268, 0x3D8270.
// Called by: menu_extras, menu_main.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/draw_state.h"
#include "layout/career_save.h"
#include "layout/view.h"

extern "C" {
void f_00119290(void), f_0012F470(void), f_00294088(void), f_002941D0(void), f_00296D28(void), f_00296D98(void), f_00297A88(void);
void f_002DA930(void), f_002DAAD8(void), f_002DB860(void), f_002DBA18(void), f_00331BE0(void), f_00331DF0(void), f_00331E48(void);
void f_003332D0(void), f_00335198(void), f_00337718(void), f_0033C150(void), f_0033C4E8(void), f_0033C4F8(void), f_00349078(void);
void f_00349288(void), f_0034A080(void), f_0034A0C8(void), f_0034DEC0(void), f_0034DFE0(void), f_003A5E1C(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// CreditsLoad
static void decomp_002DAAD8(void) {
    Frame frame(0x180);
    int32_t v346;
    int32_t v364;
    career_lists::credit_line_count() = 0;
    i32(0x4AAF1C) = 0;
    int32_t v15 = 0x4A8F18;
    int32_t v16 = 0x3D81F8;
    for (;;) {
        uint64_t v29 = u64(v16 + 8);
        uint64_t v30 = u64(v16 + 0x10);
        uint64_t v31 = u64(v16 + 0x18);
        u64(v15) = u64(v16);
        u64(v15 + 8) = v29;
        u64(v15 + 0x10) = v30;
        u64(v15 + 0x18) = v31;
        v16 += 0x20;
        v15 += 0x20;
        if (v16 == 0x3D8258) {
            u64(v15) = u64(v16);
            int32_t v34 = career_lists::credit_line_count();
            career_lists::credit_line_count() = v34 + 0xD;
            int32_t v38 = v34 * 8 + 0x4A8F80;
            uint64_t v41 = u64(0x3D8268);
            uint64_t v42 = u64(0x3D8270);
            u64(v38) = u64(0x3D8260);
            u64(v38 + 8) = v41;
            u64(v38 + 0x10) = v42;
            u64(v38 + 0x18) = u64(0x3D8278);
            career_lists::credit_line_count() = career_lists::credit_line_count() + 4;
            int32_t v46 = 0x41E048;
            int32_t v48 = frame.sp;
            for (;;) {
                uint64_t v56 = u64(v46 + 8);
                uint64_t v57 = u64(v46 + 0x10);
                uint64_t v58 = u64(v46 + 0x18);
                u64(v48) = u64(v46);
                u64(v48 + 8) = v56;
                u64(v48 + 0x10) = v57;
                u64(v48 + 0x18) = v58;
                v46 += 0x20;
                v48 += 0x20;
                if (v46 == 0x41E0E8) {
                    u64(v48) = u64(v46);
                    int32_t v67 = 1;
                    for (;;) {
                        int32_t v80 = modulo(call(f_0012F470, 0x2DAD48, 0, 0, 0x64), 0xE) * 0xC + frame.sp;
                        if (i32(v80 + 8) != 1) {
                            i32(v80 + 8) = 1;
                            call(f_003A5E1C, 0x2DAD80, career_lists::credit_line_count() * 8 + 0x4A8F18, i32(v80), i32(v80 + 4));
                            career_lists::credit_line_count() = career_lists::credit_line_count() + (int32_t)((uint32_t)i32(v80 + 4) >> 3);
                            int32_t v94 = v67;
                            if (v94 >= 0xE) {
                                int32_t v99 = career_lists::credit_line_count() * 8 + 0x4A8F18;
                                uint64_t v102 = u64(0x3D8488);
                                uint64_t v103 = u64(0x3D8490);
                                u64(v99) = u64(0x3D8480);
                                u64(v99 + 8) = v102;
                                u64(v99 + 0x10) = v103;
                                u64(v99 + 0x18) = u64(0x3D8498);
                                int32_t v105 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v105 + 4;
                                int32_t v108 = v105 * 8 + 0x4A8F38;
                                uint64_t v112 = u64(0x3D8448);
                                uint64_t v113 = u64(0x3D8450);
                                u64(v108) = u64(0x3D8440);
                                u64(v108 + 8) = v112;
                                u64(v108 + 0x10) = v113;
                                u64(v108 + 0x18) = u64(0x3D8458);
                                int32_t v115 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v115 + 4;
                                int32_t v118 = v115 * 8 + 0x4A8F38;
                                uint64_t v122 = u64(0x3D8468);
                                uint64_t v123 = u64(0x3D8470);
                                u64(v118) = u64(0x3D8460);
                                u64(v118 + 8) = v122;
                                u64(v118 + 0x10) = v123;
                                u64(v118 + 0x18) = u64(0x3D8478);
                                int32_t v125 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v125 + 4;
                                int32_t v128 = v125 * 8 + 0x4A8F38;
                                uint64_t v132 = u64(0x3D84A8);
                                uint64_t v133 = u64(0x3D84B0);
                                u64(v128) = u64(0x3D84A0);
                                u64(v128 + 8) = v132;
                                u64(v128 + 0x10) = v133;
                                u64(v128 + 0x18) = u64(0x3D84B8);
                                int32_t v135 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v135 + 4;
                                int32_t v139 = 0x3D8560;
                                int32_t v140 = v135 * 8 + 0x4A8F38;
                                if (((v140 | 0x3D8560) & 7) == 0) {
                                    int32_t v149 = v139 + 0x280;
                                    for (;;) {
                                        uint64_t v151 = u64(v139 + 8);
                                        uint64_t v152 = u64(v139 + 0x10);
                                        uint64_t v153 = u64(v139 + 0x18);
                                        u64(v140) = u64(v139);
                                        u64(v140 + 8) = v151;
                                        u64(v140 + 0x10) = v152;
                                        u64(v140 + 0x18) = v153;
                                        v139 += 0x20;
                                        v140 += 0x20;
                                        if (v139 == v149) break;
                                    }
                                } else {
                                    int32_t v144 = v139 + 0x280;
                                    for (;;) {
                                        uint64_t v146 = u64(v139 + 8);
                                        uint64_t v147 = u64(v139 + 0x10);
                                        uint64_t v148 = u64(v139 + 0x18);
                                        u64(v140) = u64(v139);
                                        u64(v140 + 8) = v146;
                                        u64(v140 + 0x10) = v147;
                                        u64(v140 + 0x18) = v148;
                                        v139 += 0x20;
                                        v140 += 0x20;
                                        if (v139 == v144) break;
                                    }
                                }
                                uint64_t v155 = u64(v139 + 8);
                                u64(v140) = u64(v139);
                                u64(v140 + 8) = v155;
                                int32_t v157 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v157 + 0x52;
                                int32_t v161 = v157 * 8 + 0x4A91A8;
                                int32_t v162 = 0x3D87F0;
                                if (((v161 | 0x3D87F0) & 7) == 0) {
                                    for (;;) {
                                        uint64_t v172 = u64(v162 + 8);
                                        uint64_t v173 = u64(v162 + 0x10);
                                        uint64_t v174 = u64(v162 + 0x18);
                                        u64(v161) = u64(v162);
                                        u64(v161 + 8) = v172;
                                        u64(v161 + 0x10) = v173;
                                        u64(v161 + 0x18) = v174;
                                        v162 += 0x20;
                                        v161 += 0x20;
                                        if (v162 == 0x3D89F0) break;
                                    }
                                } else {
                                    for (;;) {
                                        uint64_t v168 = u64(v162 + 8);
                                        uint64_t v169 = u64(v162 + 0x10);
                                        uint64_t v170 = u64(v162 + 0x18);
                                        u64(v161) = u64(v162);
                                        u64(v161 + 8) = v168;
                                        u64(v161 + 0x10) = v169;
                                        u64(v161 + 0x18) = v170;
                                        v162 += 0x20;
                                        v161 += 0x20;
                                        if (v162 == 0x3D89F0) break;
                                    }
                                }
                                uint64_t v176 = u64(v162 + 8);
                                u64(v161) = u64(v162);
                                u64(v161 + 8) = v176;
                                int32_t v178 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v178 + 0x42;
                                int32_t v182 = v178 * 8 + 0x4A9128;
                                int32_t v183 = 0x3D8A00;
                                if (((v182 | 0x3D8A00) & 7) == 0) {
                                    for (;;) {
                                        uint64_t v193 = u64(v183 + 8);
                                        uint64_t v194 = u64(v183 + 0x10);
                                        uint64_t v195 = u64(v183 + 0x18);
                                        u64(v182) = u64(v183);
                                        u64(v182 + 8) = v193;
                                        u64(v182 + 0x10) = v194;
                                        u64(v182 + 0x18) = v195;
                                        v183 += 0x20;
                                        v182 += 0x20;
                                        if (v183 == 0x3D8B20) break;
                                    }
                                } else {
                                    for (;;) {
                                        uint64_t v189 = u64(v183 + 8);
                                        uint64_t v190 = u64(v183 + 0x10);
                                        uint64_t v191 = u64(v183 + 0x18);
                                        u64(v182) = u64(v183);
                                        u64(v182 + 8) = v189;
                                        u64(v182 + 0x10) = v190;
                                        u64(v182 + 0x18) = v191;
                                        v183 += 0x20;
                                        v182 += 0x20;
                                        if (v183 == 0x3D8B20) break;
                                    }
                                }
                                uint64_t v197 = u64(v183 + 8);
                                u64(v182) = u64(v183);
                                u64(v182 + 8) = v197;
                                int32_t v199 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v199 + 0x26;
                                int32_t v203 = v199 * 8 + 0x4A9048;
                                int32_t v204 = 0x3D8B30;
                                if (((v203 | 0x3D8B30) & 7) == 0) {
                                    for (;;) {
                                        uint64_t v214 = u64(v204 + 8);
                                        uint64_t v215 = u64(v204 + 0x10);
                                        uint64_t v216 = u64(v204 + 0x18);
                                        u64(v203) = u64(v204);
                                        u64(v203 + 8) = v214;
                                        u64(v203 + 0x10) = v215;
                                        u64(v203 + 0x18) = v216;
                                        v204 += 0x20;
                                        v203 += 0x20;
                                        if (v204 == 0x3D8B70) break;
                                    }
                                } else {
                                    for (;;) {
                                        uint64_t v210 = u64(v204 + 8);
                                        uint64_t v211 = u64(v204 + 0x10);
                                        uint64_t v212 = u64(v204 + 0x18);
                                        u64(v203) = u64(v204);
                                        u64(v203 + 8) = v210;
                                        u64(v203 + 0x10) = v211;
                                        u64(v203 + 0x18) = v212;
                                        v204 += 0x20;
                                        v203 += 0x20;
                                        if (v204 == 0x3D8B70) break;
                                    }
                                }
                                uint64_t v218 = u64(v204 + 8);
                                uint64_t v219 = u64(v204 + 0x10);
                                u64(v203) = u64(v204);
                                u64(v203 + 8) = v218;
                                u64(v203 + 0x10) = v219;
                                int32_t v221 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v221 + 0xB;
                                int32_t v224 = v221 * 8 + 0x4A8F70;
                                uint64_t v228 = u64(0x3D8B90);
                                uint64_t v229 = u64(0x3D8B98);
                                u64(v224) = u64(0x3D8B88);
                                u64(v224 + 8) = v228;
                                u64(v224 + 0x10) = v229;
                                uint64_t v231 = u64(0x3D8BA8);
                                uint64_t v232 = u64(0x3D8BB0);
                                u64(v224 + 0x18) = u64(0x3D8BA0);
                                u64(v224 + 0x20) = v231;
                                u64(v224 + 0x28) = v232;
                                u64(v224 + 0x30) = u64(0x3D8BB8);
                                int32_t v234 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v234 + 7;
                                int32_t v238 = v234 * 8 + 0x4A8F50;
                                int32_t v239 = 0x3D8C00;
                                if (((v238 | 0x3D8C00) & 7) == 0) {
                                    for (;;) {
                                        uint64_t v249 = u64(v239 + 8);
                                        uint64_t v250 = u64(v239 + 0x10);
                                        uint64_t v251 = u64(v239 + 0x18);
                                        u64(v238) = u64(v239);
                                        u64(v238 + 8) = v249;
                                        u64(v238 + 0x10) = v250;
                                        u64(v238 + 0x18) = v251;
                                        v239 += 0x20;
                                        v238 += 0x20;
                                        if (v239 == 0x3D9000) break;
                                    }
                                } else {
                                    for (;;) {
                                        uint64_t v245 = u64(v239 + 8);
                                        uint64_t v246 = u64(v239 + 0x10);
                                        uint64_t v247 = u64(v239 + 0x18);
                                        u64(v238) = u64(v239);
                                        u64(v238 + 8) = v245;
                                        u64(v238 + 0x10) = v246;
                                        u64(v238 + 0x18) = v247;
                                        v239 += 0x20;
                                        v238 += 0x20;
                                        if (v239 == 0x3D9000) break;
                                    }
                                }
                                uint64_t v253 = u64(v239 + 8);
                                u64(v238) = u64(v239);
                                u64(v238 + 8) = v253;
                                int32_t v255 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v255 + 0x82;
                                int32_t v259 = v255 * 8 + 0x4A9328;
                                int32_t v260 = 0x3D9010;
                                if (((v259 | 0x3D9010) & 7) == 0) {
                                    for (;;) {
                                        uint64_t v270 = u64(v260 + 8);
                                        uint64_t v271 = u64(v260 + 0x10);
                                        uint64_t v272 = u64(v260 + 0x18);
                                        u64(v259) = u64(v260);
                                        u64(v259 + 8) = v270;
                                        u64(v259 + 0x10) = v271;
                                        u64(v259 + 0x18) = v272;
                                        v260 += 0x20;
                                        v259 += 0x20;
                                        if (v260 == 0x3D90D0) break;
                                    }
                                } else {
                                    for (;;) {
                                        uint64_t v266 = u64(v260 + 8);
                                        uint64_t v267 = u64(v260 + 0x10);
                                        uint64_t v268 = u64(v260 + 0x18);
                                        u64(v259) = u64(v260);
                                        u64(v259 + 8) = v266;
                                        u64(v259 + 0x10) = v267;
                                        u64(v259 + 0x18) = v268;
                                        v260 += 0x20;
                                        v259 += 0x20;
                                        if (v260 == 0x3D90D0) break;
                                    }
                                }
                                uint64_t v274 = u64(v260 + 8);
                                uint64_t v275 = u64(v260 + 0x10);
                                u64(v259) = u64(v260);
                                u64(v259 + 8) = v274;
                                u64(v259 + 0x10) = v275;
                                int32_t v277 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v277 + 0x1B;
                                uint64_t v280 = 0x41E108;
                                uint64_t v282 = u64(0x41E110);
                                uint64_t v283 = u64(0x41E118);
                                u64(frame.sp + 0xB0) = u64(0x41E108);
                                u64(frame.sp + 0xB8) = v282;
                                u64(frame.sp + 0xC0) = v283;
                                uint64_t v285 = u64(0x41E128);
                                u64(frame.sp + 0xC8) = u64(0x41E120);
                                u64(frame.sp + 0xD0) = v285;
                                int32_t v287 = v277 * 8 + 0x4A8FF0;
                                uint64_t v289 = u64(frame.sp + 0xB8);
                                uint64_t v290 = u64(frame.sp + 0xC0);
                                uint64_t v291 = u64(frame.sp + 0xC8);
                                u64(v287) = u64(frame.sp + 0xB0);
                                u64(v287 + 8) = v289;
                                u64(v287 + 0x10) = v290;
                                u64(v287 + 0x18) = v291;
                                u64(v287 + 0x20) = u64(frame.sp + 0xD0);
                                int32_t v293 = career_lists::credit_line_count();
                                career_lists::credit_line_count() = v293 + 5;
                                int32_t v296 = 0x3D84C0;
                                uint64_t v299 = 0x4B0000;
                                if ((uint32_t)(v293 + 5) < (uint32_t)0x400) {
                                    v280 = 0x3E0000;
                                    int32_t v300 = i32(0x3D84C0);
                                    int32_t v301 = v300;
                                    if (v300 != 0) {
                                        uint64_t v302 = v299 - 0x70E8;
                                        for (;;) {
                                            int32_t v304 = i32(v302 + 0x2000);
                                            uint64_t v307 = v304 * 8 + v302;
                                            i32(v302 + 0x2000) = v304 + 1;
                                            i32(v307) = 5;
                                            i32(v307 + 4) = v301;
                                            v296 += 4;
                                            if ((uint32_t)i32(v302 + 0x2000) >= (uint32_t)0x400) break;
                                            int32_t v310 = i32(v296);
                                            v301 = v310;
                                            if (v310 == 0) break;
                                        }
                                    }
                                }
                                uint64_t v312 = 0x3E0000;
                                int32_t v314 = 0x3D8518;
                                int32_t v316 = career_lists::credit_line_count() * 8 + 0x4A8F18;
                                if (((v316 | 0x3D8518) & 7) == 0) {
                                    for (;;) {
                                        v280 = u64(v314);
                                        v312 = u64(v314 + 8);
                                        uint64_t v323 = u64(v314 + 0x10);
                                        uint64_t v324 = u64(v314 + 0x18);
                                        u64(v316) = v280;
                                        u64(v316 + 8) = v312;
                                        u64(v316 + 0x10) = v323;
                                        u64(v316 + 0x18) = v324;
                                        v314 += 0x20;
                                        v316 += 0x20;
                                        if (v314 == 0x3D8558) break;
                                    }
                                } else {
                                    for (;;) {
                                        uint64_t v321 = u64(v314 + 8);
                                        uint64_t v322 = u64(v314 + 0x10);
                                        v299 = u64(v314 + 0x18);
                                        u64(v316) = u64(v314);
                                        u64(v316 + 8) = v321;
                                        u64(v316 + 0x10) = v322;
                                        u64(v316 + 0x18) = v299;
                                        v314 += 0x20;
                                        v316 += 0x20;
                                        if (v314 == 0x3D8558) break;
                                    }
                                }
                                uint64_t v325 = u64(v314);
                                u64(v316) = v325;
                                int32_t v326 = 0x4A8F18;
                                int32_t v328 = career_lists::credit_line_count() + 9;
                                career_lists::credit_line_count() = v328;
                                if ((uint32_t)v328 >= (uint32_t)0x401) {
                                    call(f_00331DF0, 0x2DB738, 0x41E130 /* "credits: Increase credits table size (%d exceeded %d)!" */, v328, 0x400, v325, v299, 0x4B0000, v280, v312);
                                    v328 = i32(v326 + 0x2000);
                                }
                                int32_t i = 0;
                                if (v328 > 0) {
                                    int32_t v339 = v326;
                                    for (;;) {
                                        if (i32(v326) != 4) {
                                            v346 = i32(v339 + 0x2000);
                                        } else {
                                            i32(v326 + 4) = call(f_00349078, 0x2DB764, i32(v326 + 4));
                                            v346 = i32(v339 + 0x2000);
                                        }
                                        ++i;
                                        v326 += 8;
                                        if (i >= v346) break;
                                    }
                                }
                                int32_t j = 0;
                                if (career_lists::credit_line_count() > 0) {
                                    for (;;) {
                                        int32_t v353 = j * 8;
                                        int32_t v355 = i32(v353 + 0x4A8F18);
                                        if ((uint32_t)v355 >= (uint32_t)8) {
                                            v364 = -1;
                                        } else {
                                            if (v355 == 1) {
                                                v364 = 8;
                                            } else {
                                                if (v355 == 2) {
                                                    v364 = 0x20;
                                                } else {
                                                    if (v355 == 4) {
                                                        int32_t v365 = i32(v353 + 0x4A8F1C);
                                                        int32_t v366 = 0;
                                                        if (v365 != 0) v366 = call(f_0034A080, 0x2DB7D8, v365);
                                                        v364 = v366;
                                                    } else if (v355 == 5) {
                                                        v364 = 0x12;
                                                    } else if (v355 == 7) {
                                                        v364 = 0;
                                                    } else {
                                                        v364 = 0x14;
                                                    }
                                                }
                                            }
                                        }
                                        ++j;
                                        i32(0x4AAF1C) = i32(0x4AAF1C) + v364;
                                        if (j >= career_lists::credit_line_count()) break;
                                    }
                                }
                                return ret(0x4A8F18);
                            }
                            v67 = v94 + 1;
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(002DAAD8, kDiffNoResult)

// CreditsStep
static void decomp_002DB860(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v55;
    int32_t v25;
    int32_t v17 = i32(0x4AAF1C) * 0x19;
    int32_t v22 = 1;
    if (v17 + 0x177A >= self) {
        if (self - 0x3E8 >= 0) {
            v25 = v17 + 0xA < self - 0x3E8 ? v17 + 0xA : self - 0x3E8;
        } else {
            v25 = 0;
        }
        int32_t v30 = view::screen_height();
        int32_t v37 = 0xF0 - quotient(v25, 0x19);
        int32_t i = 0;
        if (v37 < 0x1E0) {
            v22 = 0;
            if (career_lists::credit_line_count() <= 0) return ret(v22);
            for (;;) {
                int32_t v44 = i * 8;
                int32_t v46 = i32(v44 + 0x4A8F18);
                if ((uint32_t)v46 >= (uint32_t)8) {
                    v55 = -1;
                } else {
                    if (v46 == 1) {
                        v55 = 8;
                    } else {
                        if (v46 == 2) {
                            v55 = 0x20;
                        } else {
                            if (v46 == 4) {
                                int32_t v56 = i32(v44 + 0x4A8F1C);
                                int32_t v57 = 0;
                                if (v56 != 0) v57 = call(f_0034A080, 0x2DB95C, v56);
                                v55 = v57;
                            } else if (v46 == 5) {
                                v55 = 0x12;
                            } else if (v46 == 7) {
                                v55 = 0;
                            } else {
                                v55 = 0x14;
                            }
                        }
                    }
                }
                if (0 - (v55 + 8) < v37) {
                    int32_t v66 = view::screen_width();
                    call(f_002DA930, 0x2DB9C4, (v66 + (int32_t)((uint32_t)v66 >> 0x1F)) >> 1, ((v30 + (int32_t)((uint32_t)(v30 - 0x1E0) >> 0x1F) - 0x1E0) >> 1) + v37, v44 + 0x4A8F18);
                }
                v37 += v55;
                ++i;
                if (v37 >= 0x1E0 || i >= career_lists::credit_line_count()) break;
            }
        }
        v22 = 0;
    }
    return ret(v22);
}
DECOMP_PORT(002DB860, 0)

// CreditsCheckSkip
static void decomp_002DBA18(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    int32_t v35;
    Num r38;
    Num r44;
    int32_t v50;
    int32_t v21;
    int32_t v53;
    int32_t v25;
    int32_t v28;
    int32_t v29;
    call(f_00335198, 0x2DBA3C);
    if (call(f_0033C4E8, 0x2DBA44) != 0) {
        v21 = 1;
        if (call(f_0033C4F8, 0x2DBA54) == 0xD) return ret(v21);
    }
    v25 = 0;
    v28 = 0;
    v29 = frame.sp;
    for (;;) {
        v35 = call(f_003332D0, 0x2DBA88, v29, v28);
        r38 = f32(frame.sp + 4);
        if (v35 != 0) {
            if (0.4f < r38) {
                r44 = r38 * 125.0f;
            } else {
                if (!(r38 < -0.4f)) {
                    ++v28;
                    goto L2DBB04;
                }
                r44 = r38 * 125.0f;
            }
            v25 = 1;
            i32(self) = i32(self) + to_int(r44);
            if (0.4f < r38) {
                v50 = call(f_00337718, 0x2DBAF0);
                v53 = i32(self);
                i32(self) = v50 >= v53 ? v53 : v50;
            }
        }
        ++v28;
L2DBB04:
        v21 = 0;
        if (v28 >= 5) break;
        v29 = frame.sp;
        if (v25 != 0) {
            v21 = 0;
            break;
        }
    }
    return ret(v21);
}
DECOMP_PORT(002DBA18, 0)

// CreditsPlay
static void decomp_002DBB40(void) {
    Frame frame(0x210);
    int32_t v222;
    int32_t v19 = call(f_00349078, 0x2DBB8C, 0x41E1C0 /* "*uibig.res/credits.img" */);
    call(f_003A5FD0, 0x2DBBAC, frame.sp + 0x50, 0, 0x48);
    i32(frame.sp + 0x5C) = -12225;
    i32(frame.sp + 0x60) = -1;
    int32_t v40 = frame.sp;
    f32(frame.sp + 0x54) = 24.0f;
    int32_t v41 = frame.sp + 0x50;
    i32(frame.sp + 0x58) = 0xC;
    i32(frame.sp + 0x64) = (int32_t)0xFF000000u;
    i32(frame.sp + 0x50) = 0x41E1D8 /* "donfontsm.gtx" */;
    for (;;) {
        uint64_t v49 = u64(v41 + 8);
        uint64_t v50 = u64(v41 + 0x10);
        uint64_t v51 = u64(v41 + 0x18);
        u64(v40) = u64(v41);
        u64(v40 + 8) = v49;
        u64(v40 + 0x10) = v50;
        u64(v40 + 0x18) = v51;
        v41 += 0x20;
        v40 += 0x20;
        if (v41 == frame.sp + 0x90) {
            u64(v40) = u64(v41);
            i32(0x4A8F0C) = call(f_002941D0, 0x2DBC50, frame.sp);
            call(f_003A5FD0, 0x2DBC68, frame.sp + 0xA0, 0, 0x48);
            i32(frame.sp + 0xA0) = 0x41E1D8 /* "donfontsm.gtx" */;
            f32(frame.sp + 0xA4) = 26.0f;
            int32_t v72 = frame.sp + 0x50;
            i32(frame.sp + 0xA8) = 0xC;
            int32_t v73 = frame.sp + 0xA0;
            i32(frame.sp + 0xAC) = -12225;
            i32(frame.sp + 0xB0) = -1;
            i32(frame.sp + 0xB4) = (int32_t)0xFF000000u;
            for (;;) {
                uint64_t v75 = u64(v73 + 8);
                uint64_t v76 = u64(v73 + 0x10);
                uint64_t v77 = u64(v73 + 0x18);
                u64(v72) = u64(v73);
                u64(v72 + 8) = v75;
                u64(v72 + 0x10) = v76;
                u64(v72 + 0x18) = v77;
                v73 += 0x20;
                v72 += 0x20;
                if (v73 == frame.sp + 0xE0) {
                    u64(v72) = u64(v73);
                    i32(0x4A8F10) = call(f_002941D0, 0x2DBCF4, frame.sp + 0x50);
                    call(f_003A5FD0, 0x2DBD0C, frame.sp + 0xF0, 0, 0x48);
                    i32(frame.sp + 0xF0) = 0x41E1E8 /* "donfont.gtx" */;
                    f32(frame.sp + 0xF4) = 28.0f;
                    int32_t v98 = frame.sp + 0xF0;
                    i32(frame.sp + 0xF8) = 0xC;
                    int32_t v99 = frame.sp + 0xA0;
                    i32(frame.sp + 0xFC) = -12225;
                    i32(frame.sp + 0x104) = (int32_t)0xFF000000u;
                    i32(frame.sp + 0x100) = (int32_t)0xFF000000u;
                    for (;;) {
                        uint64_t v101 = u64(v98 + 8);
                        uint64_t v102 = u64(v98 + 0x10);
                        uint64_t v103 = u64(v98 + 0x18);
                        u64(v99) = u64(v98);
                        u64(v99 + 8) = v101;
                        u64(v99 + 0x10) = v102;
                        u64(v99 + 0x18) = v103;
                        v98 += 0x20;
                        v99 += 0x20;
                        if (v98 == frame.sp + 0x130) {
                            u64(v99) = u64(v98);
                            i32(0x4A8F14) = call(f_002941D0, 0x2DBD98, frame.sp + 0xA0);
                            i32(0x4A8F08) = 1;
                            call(f_002DAAD8, 0x2DBDBC);
                            i32(frame.sp + 0x140) = call(f_00337718, 0x2DBDCC);
                            call(f_0033C150, 0x2DBDDC);
                            call(f_00331BE0, 0x2DBDEC);
                            for (;;) {
                                call(f_00297A88, 0x2DBDF8, frame.sp);
                                call(f_00296D28, 0x2DBE00, frame.sp);
                                call(f_0034DFE0, 0x2DBE08, 8);
                                call(f_0034DFE0, 0x2DBE10, 4);
                                int32_t v151 = view::screen_width();
                                if (v19 == 0) {
                                    if (i32(0x4A8EE0) == 0) {
                                        i32(0x4A8EE0) = 1;
                                        call(f_00331E48, 0x2DBEA0, 0x41E040, 0x41E1F8 /* "credits: no background image" */);
                                    }
                                } else {
                                    Num r153 = to_float(draw_state::screen_height());
                                    int32_t v157 = 0 - v151;
                                    call(f_0034A0C8, 0x2DBE78, v19, 0, Num(to_float((v157 + (int32_t)((uint32_t)v157 >> 0x1F)) >> 1) - 5.0f), Num(r153 * 0.5f + 2.0f), Num(1.0f), Num(to_float(v151) + 11.0f), Num(r153 + 10.0f));
                                }
                                int32_t v185 = call(f_00337718, 0x2DBEA8);
                                int32_t v190 = call(f_002DB860, 0x2DBEB4, v185 - i32(frame.sp + 0x140));
                                call(f_0034DEC0, 0x2DBEC0, 8);
                                call(f_0034DEC0, 0x2DBEC8, 4);
                                call(f_00296D98, 0x2DBED0);
                                if (call(f_002DBA18, 0x2DBED8, frame.sp + 0x140) != 0 || v190 != 0) {
                                    int32_t i = 0;
                                    if (career_lists::credit_line_count() > 0) {
                                        int32_t v216 = 0x4A8F18;
                                        for (;;) {
                                            if (i32(v216) != 4) {
                                                v222 = career_lists::credit_line_count();
                                            } else {
                                                int32_t v218 = i32(v216 + 4);
                                                if (v218 == 0) {
                                                    i32(v216 + 4) = 0;
                                                } else {
                                                    call(f_00349288, 0x2DBF28, v218);
                                                    i32(v216 + 4) = 0;
                                                }
                                                v222 = career_lists::credit_line_count();
                                            }
                                            ++i;
                                            v216 += 8;
                                            if (i >= v222) break;
                                        }
                                    }
                                    if (v19 != 0) call(f_00349288, 0x2DBF50, v19);
                                    i32(0x4A8F08) = 0;
                                    call(f_00294088, 0x2DBF60, i32(0x4A8F10));
                                    call(f_00294088, 0x2DBF68, i32(0x4A8F0C));
                                    return ret(call(f_00294088, 0x2DBF70, i32(0x4A8F14)));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(002DBB40, kDiffNoResult)

// CreditsStaticInit
static void decomp_002DBFB0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2DBFC4, 0x4A8F00);
    i32(0x4A8EEC) = 0x7B;
    i32(0x4A8EE4) = 0x7F000000;
    i32(0x4A8EE8) = 0;
    i32(0x4A8EF8) = 0;
    i32(0x4A8EF0) = 0;
    i32(0x4A8EF4) = 0;
    return ret(0x4A8EE8);
}
DECOMP_PORT(002DBFB0, 0)
