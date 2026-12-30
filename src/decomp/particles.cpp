// The kinds of particles and the memory they live in: smoke, fire, animated, blurred and more.
// Each kind is a class with the same methods in its table. A kind draws single triangles through ImmediateBegin/Vertex/End, or fills a packet for
// the particle program of the vector unit (then see chip_shapes).
// Limits: 32 values shown per particle system in the makers' own editor.
// Names it looks up (settings, widgets, parts): Type, particles, Shading, Gravity, Drag, #Frames.
// Memory it takes, bytes: "partsys iface" 400.
// State: 0x3D94CC, 0x3D94D4, 0x3D94D8, 0x3D94E0, 0x3D94DC, 0x3D94D0.
// Called by: smoke, particle_systems, textures, fire, fireworks, debris, effects, track_effects.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/particles.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012F3C8(void), f_0012F470(void);
void f_00211170(void), f_002111A0(void), f_00211200(void), f_002112B8(void), f_00211368(void), f_00211460(void), f_002114B0(void);
void f_002114D0(void), f_002E8648(void), f_002E8718(void), f_002F00B8(void), f_002F06C0(void), f_002F0B50(void), f_002F0DA0(void);
void f_002F10D0(void), f_002F1540(void), f_002F1890(void), f_002F1B40(void), f_002F2020(void), f_002F2268(void), f_002F24B0(void);
void f_002F27F8(void), f_002F2AC8(void), f_002F3060(void), f_002F7A28(void), f_002F7CF8(void), f_002F8008(void), f_002F8280(void);
void f_002F8A58(void), f_002F94F0(void), f_002F9BA0(void), f_002FA048(void), f_002FA5F8(void), f_002FB390(void), f_003002F8(void);
void f_003003A8(void), f_003003C0(void), f_003006A8(void), f_00300828(void), f_00300C50(void), f_00301078(void), f_003014A0(void);
void f_003018C8(void), f_00301BF0(void), f_00302090(void), f_003034F8(void), f_00303548(void), f_00303570(void), f_003035E8(void);
void f_00303650(void), f_00303690(void), f_003036A0(void), f_003036B0(void), f_003036C8(void), f_00303760(void), f_00303788(void);
void f_00308560(void), f_00331DF0(void), f_00331E48(void), f_0034DFE0(void), f_0034F4A8(void), f_0034F710(void), f_0034F760(void);
void f_0034F888(void), f_0034F8D0(void), f_0034FC68(void), f_00351320(void), f_00355290(void), f_0035DF10(void), f_00361708(void);
void f_00361BC8(void), f_00363DE8(void), f_00363F18(void), f_00363F48(void), f_0039C890(void), f_003A5FD0(void), f_003A7068(void);
void f_003A7AB8(void), f_003A7C70(void);
}

using namespace decomp_lang;

// ParticleDebugMenuBuild
static void decomp_002F3060(void) {
    Frame frame(0x220);
    const int32_t self = arg(0);
    int32_t v2050;
    int32_t v69;
    int32_t v74;
    int32_t v2120;
    uint64_t v113;
    uint64_t v116;
    int32_t v118;
    int32_t v2177;
    int32_t v150;
    int32_t v2240;
    int32_t v211;
    int32_t v273;
    int32_t v342;
    int32_t v408;
    int32_t v471;
    int32_t v537;
    int32_t v603;
    int32_t v669;
    int32_t v735;
    int32_t v801;
    int32_t v869;
    int32_t v935;
    int32_t v1003;
    int32_t v1069;
    int32_t v1135;
    int32_t v1201;
    int32_t v1269;
    int32_t v1337;
    int32_t v1405;
    int32_t v1473;
    int32_t v1541;
    int32_t v1609;
    int32_t v1677;
    int32_t v1735;
    int32_t v1790;
    int32_t v1856;
    int32_t v1914;
    int32_t v1984;
    call(f_003A5FD0, 0x2F30A4, frame.sp, 0, 0x80);
    int32_t v21 = i32(self + 0x88);
    call_at(i32(i32(v21) + 0x20), 0x2F30B8, v21, frame.sp);
    call(f_003003C0, 0x2F30C4, self, frame.sp);
    int32_t v34 = self + 0x90;
    int32_t v36 = frame.sp;
    if (((self + 0x90) & 7) == 0) {
        i32(frame.sp + 0x104) = frame.sp + 0x80;
        i32(frame.sp + 0x114) = self + 0xA0;
        i32(frame.sp + 0x108) = self + 0x94;
        i32(frame.sp + 0x10C) = self + 0x98;
        i32(frame.sp + 0x110) = self + 0x9C;
        i32(frame.sp + 0x118) = self + 0xA4;
        i32(frame.sp + 0x11C) = self + 0xA8;
        i32(frame.sp + 0x120) = self + 0xAC;
        i32(frame.sp + 0x124) = self + 0xB4;
        i32(frame.sp + 0x128) = self + 0xB8;
        i32(frame.sp + 0x12C) = self + 0xC0;
        i32(frame.sp + 0x130) = self + 0xC4;
        i32(frame.sp + 0x134) = self + 0xC8;
        i32(frame.sp + 0x138) = self + 0xCC;
        i32(frame.sp + 0x140) = self + 0xD4;
        i32(frame.sp + 0x13C) = self + 0xD0;
        i32(frame.sp + 0x144) = self + 0xD8;
        i32(frame.sp + 0x148) = self + 0xDC;
        i32(frame.sp + 0x14C) = self + 0xE0;
        i32(frame.sp + 0x150) = self + 0xE4;
        i32(frame.sp + 0x154) = self + 0xE8;
        i32(frame.sp + 0x158) = self + 0xEC;
        i32(frame.sp + 0x15C) = self + 0xF0;
        i32(frame.sp + 0x160) = self + 0xF4;
        i32(frame.sp + 0x168) = self + 0xFC;
        i32(frame.sp + 0x164) = self + 0xF8;
        i32(frame.sp + 0x16C) = self + 0x100;
        i32(frame.sp + 0x170) = self + 0x104;
        i32(frame.sp + 0x174) = self + 0x108;
        v69 = self + 4;
        i32(frame.sp + 0x178) = self + 0x10C;
        for (;;) {
            uint64_t v108 = u64(v36 + 8);
            uint64_t v109 = u64(v36 + 0x10);
            uint64_t v110 = u64(v36 + 0x18);
            u64(v34) = u64(v36);
            u64(v34 + 8) = v108;
            u64(v34 + 0x10) = v109;
            u64(v34 + 0x18) = v110;
            v36 += 0x20;
            v34 += 0x20;
            if (v36 == frame.sp + 0x80) {
                v74 = self + 0x110;
                break;
            }
        }
    } else {
        i32(frame.sp + 0x114) = self + 0xA0;
        i32(frame.sp + 0x108) = self + 0x94;
        i32(frame.sp + 0x10C) = self + 0x98;
        i32(frame.sp + 0x110) = self + 0x9C;
        i32(frame.sp + 0x118) = self + 0xA4;
        i32(frame.sp + 0x11C) = self + 0xA8;
        i32(frame.sp + 0x120) = self + 0xAC;
        i32(frame.sp + 0x124) = self + 0xB4;
        i32(frame.sp + 0x128) = self + 0xB8;
        i32(frame.sp + 0x12C) = self + 0xC0;
        i32(frame.sp + 0x130) = self + 0xC4;
        i32(frame.sp + 0x134) = self + 0xC8;
        i32(frame.sp + 0x138) = self + 0xCC;
        i32(frame.sp + 0x140) = self + 0xD4;
        i32(frame.sp + 0x13C) = self + 0xD0;
        i32(frame.sp + 0x144) = self + 0xD8;
        i32(frame.sp + 0x148) = self + 0xDC;
        i32(frame.sp + 0x14C) = self + 0xE0;
        i32(frame.sp + 0x150) = self + 0xE4;
        i32(frame.sp + 0x154) = self + 0xE8;
        i32(frame.sp + 0x158) = self + 0xEC;
        i32(frame.sp + 0x104) = frame.sp + 0x80;
        i32(frame.sp + 0x15C) = self + 0xF0;
        i32(frame.sp + 0x160) = self + 0xF4;
        i32(frame.sp + 0x168) = self + 0xFC;
        i32(frame.sp + 0x164) = self + 0xF8;
        int32_t v68 = i32(frame.sp + 0x104);
        i32(frame.sp + 0x16C) = self + 0x100;
        v69 = self + 4;
        i32(frame.sp + 0x170) = self + 0x104;
        i32(frame.sp + 0x174) = self + 0x108;
        i32(frame.sp + 0x178) = self + 0x10C;
        for (;;) {
            uint64_t v71 = u64(v36 + 8);
            uint64_t v72 = u64(v36 + 0x10);
            uint64_t v73 = u64(v36 + 0x18);
            u64(v34) = u64(v36);
            u64(v34 + 8) = v71;
            u64(v34 + 0x10) = v72;
            u64(v34 + 0x18) = v73;
            v36 += 0x20;
            v34 += 0x20;
            if (v36 == v68) {
                v74 = self + 0x110;
                break;
            }
        }
    }
    int32_t v112 = frame.sp;
    if ((v74 & 7) == 0) {
        for (;;) {
            v113 = u64(v112 + 8);
            uint64_t v120 = u64(v112 + 0x10);
            uint64_t v121 = u64(v112 + 0x18);
            u64(v74) = u64(v112);
            u64(v74 + 8) = v113;
            u64(v74 + 0x10) = v120;
            u64(v74 + 0x18) = v121;
            v112 += 0x20;
            v74 += 0x20;
            v116 = i32(frame.sp + 0x104);
            if (v112 == v116) {
                v118 = i32(self + 0x84);
                break;
            }
        }
    } else {
        for (;;) {
            v113 = u64(v112);
            uint64_t v114 = u64(v112 + 8);
            uint64_t v115 = u64(v112 + 0x10);
            v116 = u64(v112 + 0x18);
            u64(v74) = v113;
            u64(v74 + 8) = v114;
            u64(v74 + 0x10) = v115;
            u64(v74 + 0x18) = v116;
            v112 += 0x20;
            v74 += 0x20;
            if (v112 == i32(frame.sp + 0x104)) {
                v118 = i32(self + 0x84);
                break;
            }
        }
    }
    if (v118 >= 0x20) {
        call(f_00331DF0, 0x2F341C, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB3A, v116, v118, 0x3E0000, v113);
        v118 = i32(self + 0x84);
    }
    int32_t v131 = i32(0x3D94CC);
    int32_t v132 = v69 + v118 * 4;
    int32_t v134 = 0;
    int32_t v136 = 0;
    int32_t v137 = call(f_003036B0, 0x2F3444, v131, 0x10);
    int32_t v143 = 0x7FFFFFFF;
    int32_t v144 = v131 + 8;
    if (i32(v131 + 8) != 0) {
        for (;;) {
            int32_t v145 = i32(v144);
            int32_t v146 = i32(v145 + 4);
            if (v146 < v137) {
                v150 = i32(v145 + 8);
            } else {
                v150 = i32(v145 + 8);
                if (v146 < v143) {
                    v136 = v144;
                    v143 = v146;
                }
            }
            v144 = v145 + 8;
            if (v150 == 0) {
                if (v136 == 0) break;
                int32_t v152 = i32(v136);
                int32_t v154 = i32(v152 + 8);
                int32_t v156 = call(f_00303570, 0x2F34AC, v131, v152, v137);
                if (v156 == 0) {
                    i32(v136) = v154;
                } else {
                    i32(v156 + 8) = v154;
                    i32(v136) = v156;
                }
                i32(v152 + 8) = i32(v131 + 0xC);
                i32(v131 + 0xC) = v152;
                v134 = call(f_003036A0, 0x2F34D4, v131, v152);
                break;
            }
        }
    }
    if (v134 == 0 && i32(v131) != 0) call(f_00331DF0, 0x2F34F8, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v137);
    i32(v132) = v134;
    int32_t v175 = i32(self + 0x84);
    i32(v134 + 4) = 0x420210 /* "Type" */;
    int32_t v179 = i32(frame.sp + 0x114);
    i32(v134 + 8) = v179;
    i32(v134 + 0xC) = 0x420838;
    i32(v134) = 0x420D60;
    i32(self + 0x84) = v175 + 1;
    if (v175 + 1 >= 0x20) call(f_00331DF0, 0x2F354C, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB3C, 0x420D60, 0x420000 /* "Allocated:" */, v179, 0x420000 /* "Allocated:" */);
    int32_t v191 = i32(0x3D94CC);
    int32_t v194 = 0;
    int32_t v195 = v69 + i32(self + 0x84) * 4;
    int32_t v197 = call(f_003036B0, 0x2F3570, v191, 0x1C);
    int32_t v200 = 0;
    int32_t v204 = 0x7FFFFFFF;
    int32_t v205 = v191 + 8;
    if (i32(v191 + 8) != 0) {
        for (;;) {
            int32_t v206 = i32(v205);
            int32_t v207 = i32(v206 + 4);
            if (v207 < v197) {
                v211 = i32(v206 + 8);
            } else {
                v211 = i32(v206 + 8);
                if (v207 < v204) {
                    v200 = v205;
                    v204 = v207;
                }
            }
            v205 = v206 + 8;
            if (v211 == 0) {
                if (v200 == 0) break;
                int32_t v213 = i32(v200);
                int32_t v215 = i32(v213 + 8);
                int32_t v217 = call(f_00303570, 0x2F35DC, v191, v213, v197);
                if (v217 == 0) {
                    i32(v200) = v215;
                } else {
                    i32(v217 + 8) = v215;
                    i32(v200) = v217;
                }
                i32(v213 + 8) = i32(v191 + 0xC);
                i32(v191 + 0xC) = v213;
                v194 = call(f_003036A0, 0x2F3604, v191, v213);
                break;
            }
        }
    }
    if (v194 == 0 && i32(v191) != 0) call(f_00331DF0, 0x2F3628, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v197);
    i32(v194 + 0x14) = 0x200;
    i32(v194 + 0x18) = 0x10;
    i32(v194 + 0x10) = 0;
    int32_t v241 = i32(self + 0x84);
    i32(v195) = v194;
    i32(v194 + 4) = 0x4208D8 /* "Max particles" */;
    i32(v194 + 8) = self + 0x90;
    i32(v194 + 0xC) = 0x420838;
    i32(v194) = 0x420D38;
    i32(self + 0x84) = v241 + 1;
    if (v241 + 1 >= 0x20) call(f_00331DF0, 0x2F368C, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB3E, 0x420D38, 0x420000 /* "Allocated:" */);
    int32_t v253 = i32(0x3D94CC);
    int32_t v256 = 0;
    int32_t v257 = v69 + i32(self + 0x84) * 4;
    int32_t v259 = call(f_003036B0, 0x2F36B0, v253, 0x1C);
    int32_t v262 = 0;
    int32_t v266 = 0x7FFFFFFF;
    int32_t v267 = v253 + 8;
    if (i32(v253 + 8) != 0) {
        for (;;) {
            int32_t v268 = i32(v267);
            int32_t v269 = i32(v268 + 4);
            if (v269 < v259) {
                v273 = i32(v268 + 8);
            } else {
                v273 = i32(v268 + 8);
                if (v269 < v266) {
                    v262 = v267;
                    v266 = v269;
                }
            }
            v267 = v268 + 8;
            if (v273 == 0) {
                if (v262 == 0) break;
                int32_t v275 = i32(v262);
                int32_t v277 = i32(v275 + 8);
                int32_t v279 = call(f_00303570, 0x2F371C, v253, v275, v259);
                if (v279 == 0) {
                    i32(v262) = v277;
                } else {
                    i32(v279 + 8) = v277;
                    i32(v262) = v279;
                }
                i32(v275 + 8) = i32(v253 + 0xC);
                i32(v253 + 0xC) = v275;
                v256 = call(f_003036A0, 0x2F3744, v253, v275);
                break;
            }
        }
    }
    if (v256 == 0 && i32(v253) != 0) call(f_00331DF0, 0x2F3768, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v259);
    i32(v257) = v256;
    int32_t v298 = i32(self + 0x84);
    i32(v256 + 4) = 0x4208E8 /* "Max life" */;
    int32_t v302 = i32(frame.sp + 0x108);
    int32_t v310 = v298 + 1 < 0x20;
    i32(v256 + 8) = v302;
    i32(v256 + 0xC) = 0x4208F8;
    i32(v256) = 0x420D10;
    f32(v256 + 0x10) = 0.05f;
    f32(v256 + 0x14) = 60.0f;
    f32(v256 + 0x18) = 0.01f;
    i32(self + 0x84) = v298 + 1;
    if (v310 == 0) call(f_00331DF0, 0x2F37E8, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB40, v310, v302);
    int32_t v322 = i32(0x3D94CC);
    int32_t v325 = 0;
    int32_t v326 = v69 + i32(self + 0x84) * 4;
    int32_t v328 = call(f_003036B0, 0x2F380C, v322, 0x1C);
    int32_t v331 = 0;
    int32_t v335 = 0x7FFFFFFF;
    int32_t v336 = v322 + 8;
    if (i32(v322 + 8) != 0) {
        for (;;) {
            int32_t v337 = i32(v336);
            int32_t v338 = i32(v337 + 4);
            if (v338 < v328) {
                v342 = i32(v337 + 8);
            } else {
                v342 = i32(v337 + 8);
                if (v338 < v335) {
                    v331 = v336;
                    v335 = v338;
                }
            }
            v336 = v337 + 8;
            if (v342 == 0) {
                if (v331 == 0) break;
                int32_t v344 = i32(v331);
                int32_t v346 = i32(v344 + 8);
                int32_t v348 = call(f_00303570, 0x2F3874, v322, v344, v328);
                if (v348 == 0) {
                    i32(v331) = v346;
                } else {
                    i32(v348 + 8) = v346;
                    i32(v331) = v348;
                }
                i32(v344 + 8) = i32(v322 + 0xC);
                i32(v322 + 0xC) = v344;
                v325 = call(f_003036A0, 0x2F389C, v322, v344);
                break;
            }
        }
    }
    if (v325 == 0 && i32(v322) != 0) call(f_00331DF0, 0x2F38C0, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v328);
    i32(v326) = v325;
    int32_t v367 = i32(self + 0x84);
    i32(v325 + 4) = 0x420900 /* "Spew rate" */;
    int32_t v371 = i32(frame.sp + 0x10C);
    int32_t v379 = v367 + 1 < 0x20;
    i32(v325 + 8) = v371;
    i32(v325 + 0xC) = 0x420838;
    i32(v325) = 0x420D10;
    f32(v325 + 0x14) = 1.0f;
    f32(v325 + 0x18) = 0.01f;
    i32(v325 + 0x10) = 0;
    i32(self + 0x84) = v367 + 1;
    if (v379 == 0) call(f_00331DF0, 0x2F3934, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB42, v379, v371);
    int32_t v388 = i32(0x3D94CC);
    int32_t v391 = 0;
    int32_t v392 = v69 + i32(self + 0x84) * 4;
    int32_t v394 = call(f_003036B0, 0x2F3958, v388, 0x1C);
    int32_t v397 = 0;
    int32_t v401 = 0x7FFFFFFF;
    int32_t v402 = v388 + 8;
    if (i32(v388 + 8) != 0) {
        for (;;) {
            int32_t v403 = i32(v402);
            int32_t v404 = i32(v403 + 4);
            if (v404 < v394) {
                v408 = i32(v403 + 8);
            } else {
                v408 = i32(v403 + 8);
                if (v404 < v401) {
                    v397 = v402;
                    v401 = v404;
                }
            }
            v402 = v403 + 8;
            if (v408 == 0) {
                if (v397 == 0) break;
                int32_t v410 = i32(v397);
                int32_t v412 = i32(v410 + 8);
                int32_t v414 = call(f_00303570, 0x2F39C4, v388, v410, v394);
                if (v414 == 0) {
                    i32(v397) = v412;
                } else {
                    i32(v414 + 8) = v412;
                    i32(v397) = v414;
                }
                i32(v410 + 8) = i32(v388 + 0xC);
                i32(v388 + 0xC) = v410;
                v391 = call(f_003036A0, 0x2F39EC, v388, v410);
                break;
            }
        }
    }
    if (v391 == 0 && i32(v388) != 0) call(f_00331DF0, 0x2F3A10, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v394);
    i32(v391 + 0x14) = 0xA;
    i32(v391 + 0x18) = 1;
    i32(v391 + 0x10) = 1;
    i32(v392) = v391;
    int32_t v437 = i32(self + 0x84);
    i32(v391 + 4) = 0x420910 /* "Num per spew" */;
    int32_t v440 = i32(frame.sp + 0x110);
    i32(v391 + 0xC) = 0x420920 /* "particles" */;
    i32(v391 + 8) = v440;
    i32(v391) = 0x420D38;
    i32(self + 0x84) = v437 + 1;
    if (v437 + 1 >= 0x20) call(f_00331DF0, 0x2F3A78, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB44, 0x420D38);
    int32_t v451 = i32(0x3D94CC);
    int32_t v454 = 0;
    int32_t v455 = v69 + i32(self + 0x84) * 4;
    int32_t v457 = call(f_003036B0, 0x2F3A9C, v451, 0x1C);
    int32_t v460 = 0;
    int32_t v464 = 0x7FFFFFFF;
    int32_t v465 = v451 + 8;
    if (i32(v451 + 8) != 0) {
        for (;;) {
            int32_t v466 = i32(v465);
            int32_t v467 = i32(v466 + 4);
            if (v467 < v457) {
                v471 = i32(v466 + 8);
            } else {
                v471 = i32(v466 + 8);
                if (v467 < v464) {
                    v460 = v465;
                    v464 = v467;
                }
            }
            v465 = v466 + 8;
            if (v471 == 0) {
                if (v460 == 0) break;
                int32_t v473 = i32(v460);
                int32_t v475 = i32(v473 + 8);
                int32_t v477 = call(f_00303570, 0x2F3B04, v451, v473, v457);
                if (v477 == 0) {
                    i32(v460) = v475;
                } else {
                    i32(v477 + 8) = v475;
                    i32(v460) = v477;
                }
                i32(v473 + 8) = i32(v451 + 0xC);
                i32(v451 + 0xC) = v473;
                v454 = call(f_003036A0, 0x2F3B2C, v451, v473);
                break;
            }
        }
    }
    if (v454 == 0 && i32(v451) != 0) call(f_00331DF0, 0x2F3B50, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v457);
    i32(v455) = v454;
    int32_t v496 = i32(self + 0x84);
    i32(v454 + 4) = 0x420298 /* "Shading" */;
    int32_t v508 = v496 + 1 < 0x20;
    i32(v454 + 8) = i32(frame.sp + 0x118);
    i32(v454 + 0xC) = 0x420930;
    i32(v454) = 0x420D10;
    f32(v454 + 0x14) = 1.0f;
    f32(v454 + 0x18) = 0.01f;
    i32(v454 + 0x10) = 0;
    i32(self + 0x84) = v496 + 1;
    if (v508 == 0) call(f_00331DF0, 0x2F3BC4, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB47, v508, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v517 = i32(0x3D94CC);
    int32_t v520 = 0;
    int32_t v521 = v69 + i32(self + 0x84) * 4;
    int32_t v523 = call(f_003036B0, 0x2F3BE8, v517, 0x1C);
    int32_t v526 = 0;
    int32_t v530 = 0x7FFFFFFF;
    int32_t v531 = v517 + 8;
    if (i32(v517 + 8) != 0) {
        for (;;) {
            int32_t v532 = i32(v531);
            int32_t v533 = i32(v532 + 4);
            if (v533 < v523) {
                v537 = i32(v532 + 8);
            } else {
                v537 = i32(v532 + 8);
                if (v533 < v530) {
                    v526 = v531;
                    v530 = v533;
                }
            }
            v531 = v532 + 8;
            if (v537 == 0) {
                if (v526 == 0) break;
                int32_t v539 = i32(v526);
                int32_t v541 = i32(v539 + 8);
                int32_t v543 = call(f_00303570, 0x2F3C54, v517, v539, v523);
                if (v543 == 0) {
                    i32(v526) = v541;
                } else {
                    i32(v543 + 8) = v541;
                    i32(v526) = v543;
                }
                i32(v539 + 8) = i32(v517 + 0xC);
                i32(v517 + 0xC) = v539;
                v520 = call(f_003036A0, 0x2F3C7C, v517, v539);
                break;
            }
        }
    }
    if (v520 == 0 && i32(v517) != 0) call(f_00331DF0, 0x2F3CA0, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v523);
    i32(v521) = v520;
    int32_t v562 = i32(self + 0x84);
    i32(v520 + 4) = 0x420938 /* "Random spread (xz)" */;
    int32_t v574 = v562 + 1 < 0x20;
    i32(v520 + 8) = i32(frame.sp + 0x11C);
    i32(v520 + 0xC) = 0x420950;
    i32(v520) = 0x420D10;
    f32(v520 + 0x14) = 10.0f;
    f32(v520 + 0x18) = 0.01f;
    i32(v520 + 0x10) = 0;
    i32(self + 0x84) = v562 + 1;
    if (v574 == 0) call(f_00331DF0, 0x2F3D14, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB49, v574, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v583 = i32(0x3D94CC);
    int32_t v586 = 0;
    int32_t v587 = v69 + i32(self + 0x84) * 4;
    int32_t v589 = call(f_003036B0, 0x2F3D38, v583, 0x1C);
    int32_t v592 = 0;
    int32_t v596 = 0x7FFFFFFF;
    int32_t v597 = v583 + 8;
    if (i32(v583 + 8) != 0) {
        for (;;) {
            int32_t v598 = i32(v597);
            int32_t v599 = i32(v598 + 4);
            if (v599 < v589) {
                v603 = i32(v598 + 8);
            } else {
                v603 = i32(v598 + 8);
                if (v599 < v596) {
                    v592 = v597;
                    v596 = v599;
                }
            }
            v597 = v598 + 8;
            if (v603 == 0) {
                if (v592 == 0) break;
                int32_t v605 = i32(v592);
                int32_t v607 = i32(v605 + 8);
                int32_t v609 = call(f_00303570, 0x2F3DA4, v583, v605, v589);
                if (v609 == 0) {
                    i32(v592) = v607;
                } else {
                    i32(v609 + 8) = v607;
                    i32(v592) = v609;
                }
                i32(v605 + 8) = i32(v583 + 0xC);
                i32(v583 + 0xC) = v605;
                v586 = call(f_003036A0, 0x2F3DCC, v583, v605);
                break;
            }
        }
    }
    if (v586 == 0 && i32(v583) != 0) call(f_00331DF0, 0x2F3DF0, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v589);
    i32(v587) = v586;
    int32_t v628 = i32(self + 0x84);
    i32(v586 + 4) = 0x420958 /* "Random spread (y)" */;
    int32_t v640 = v628 + 1 < 0x20;
    i32(v586 + 8) = i32(frame.sp + 0x120);
    i32(v586 + 0xC) = 0x420950;
    i32(v586) = 0x420D10;
    f32(v586 + 0x14) = 10.0f;
    f32(v586 + 0x18) = 0.01f;
    i32(v586 + 0x10) = 0;
    i32(self + 0x84) = v628 + 1;
    if (v640 == 0) call(f_00331DF0, 0x2F3E64, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB4B, v640, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v649 = i32(0x3D94CC);
    int32_t v652 = 0;
    int32_t v653 = v69 + i32(self + 0x84) * 4;
    int32_t v655 = call(f_003036B0, 0x2F3E88, v649, 0x1C);
    int32_t v658 = 0;
    int32_t v662 = 0x7FFFFFFF;
    int32_t v663 = v649 + 8;
    if (i32(v649 + 8) != 0) {
        for (;;) {
            int32_t v664 = i32(v663);
            int32_t v665 = i32(v664 + 4);
            if (v665 < v655) {
                v669 = i32(v664 + 8);
            } else {
                v669 = i32(v664 + 8);
                if (v665 < v662) {
                    v658 = v663;
                    v662 = v665;
                }
            }
            v663 = v664 + 8;
            if (v669 == 0) {
                if (v658 == 0) break;
                int32_t v671 = i32(v658);
                int32_t v673 = i32(v671 + 8);
                int32_t v675 = call(f_00303570, 0x2F3EF4, v649, v671, v655);
                if (v675 == 0) {
                    i32(v658) = v673;
                } else {
                    i32(v675 + 8) = v673;
                    i32(v658) = v675;
                }
                i32(v671 + 8) = i32(v649 + 0xC);
                i32(v649 + 0xC) = v671;
                v652 = call(f_003036A0, 0x2F3F1C, v649, v671);
                break;
            }
        }
    }
    if (v652 == 0 && i32(v649) != 0) call(f_00331DF0, 0x2F3F40, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v655);
    i32(v653) = v652;
    int32_t v694 = i32(self + 0x84);
    i32(v652 + 4) = setup_fix(0x420970 /* "Velocity scale (xz)" */);
    int32_t v706 = v694 + 1 < 0x20;
    i32(v652 + 8) = i32(frame.sp + 0x124);
    i32(v652 + 0xC) = 0x420930;
    i32(v652) = 0x420D10;
    f32(v652 + 0x14) = 1.0f;
    f32(v652 + 0x18) = 0.01f;
    i32(v652 + 0x10) = 0;
    i32(self + 0x84) = v694 + 1;
    if (v706 == 0) call(f_00331DF0, 0x2F3FB4, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB4D, v706, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v715 = i32(0x3D94CC);
    int32_t v718 = 0;
    int32_t v719 = v69 + i32(self + 0x84) * 4;
    int32_t v721 = call(f_003036B0, 0x2F3FD8, v715, 0x1C);
    int32_t v724 = 0;
    int32_t v728 = 0x7FFFFFFF;
    int32_t v729 = v715 + 8;
    if (i32(v715 + 8) != 0) {
        for (;;) {
            int32_t v730 = i32(v729);
            int32_t v731 = i32(v730 + 4);
            if (v731 < v721) {
                v735 = i32(v730 + 8);
            } else {
                v735 = i32(v730 + 8);
                if (v731 < v728) {
                    v724 = v729;
                    v728 = v731;
                }
            }
            v729 = v730 + 8;
            if (v735 == 0) {
                if (v724 == 0) break;
                int32_t v737 = i32(v724);
                int32_t v739 = i32(v737 + 8);
                int32_t v741 = call(f_00303570, 0x2F4044, v715, v737, v721);
                if (v741 == 0) {
                    i32(v724) = v739;
                } else {
                    i32(v741 + 8) = v739;
                    i32(v724) = v741;
                }
                i32(v737 + 8) = i32(v715 + 0xC);
                i32(v715 + 0xC) = v737;
                v718 = call(f_003036A0, 0x2F406C, v715, v737);
                break;
            }
        }
    }
    if (v718 == 0 && i32(v715) != 0) call(f_00331DF0, 0x2F4090, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v721);
    i32(v719) = v718;
    int32_t v760 = i32(self + 0x84);
    i32(v718 + 4) = setup_fix(0x420988 /* "Velocity scale (y)" */);
    int32_t v772 = v760 + 1 < 0x20;
    i32(v718 + 8) = i32(frame.sp + 0x128);
    i32(v718 + 0xC) = 0x420930;
    i32(v718) = 0x420D10;
    f32(v718 + 0x14) = 1.0f;
    f32(v718 + 0x18) = 0.01f;
    i32(v718 + 0x10) = 0;
    i32(self + 0x84) = v760 + 1;
    if (v772 == 0) call(f_00331DF0, 0x2F4104, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB4F, v772, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v781 = i32(0x3D94CC);
    int32_t v784 = 0;
    int32_t v785 = v69 + i32(self + 0x84) * 4;
    int32_t v787 = call(f_003036B0, 0x2F4128, v781, 0x1C);
    int32_t v790 = 0;
    int32_t v794 = 0x7FFFFFFF;
    int32_t v795 = v781 + 8;
    if (i32(v781 + 8) != 0) {
        for (;;) {
            int32_t v796 = i32(v795);
            int32_t v797 = i32(v796 + 4);
            if (v797 < v787) {
                v801 = i32(v796 + 8);
            } else {
                v801 = i32(v796 + 8);
                if (v797 < v794) {
                    v790 = v795;
                    v794 = v797;
                }
            }
            v795 = v796 + 8;
            if (v801 == 0) {
                if (v790 == 0) break;
                int32_t v803 = i32(v790);
                int32_t v805 = i32(v803 + 8);
                int32_t v807 = call(f_00303570, 0x2F4194, v781, v803, v787);
                if (v807 == 0) {
                    i32(v790) = v805;
                } else {
                    i32(v807 + 8) = v805;
                    i32(v790) = v807;
                }
                i32(v803 + 8) = i32(v781 + 0xC);
                i32(v781 + 0xC) = v803;
                v784 = call(f_003036A0, 0x2F41BC, v781, v803);
                break;
            }
        }
    }
    if (v784 == 0 && i32(v781) != 0) call(f_00331DF0, 0x2F41E0, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v787);
    i32(v785) = v784;
    int32_t v826 = i32(self + 0x84);
    i32(v784 + 4) = setup_fix(0x4209A0 /* "Upwards kick" */);
    int32_t v840 = v826 + 1 < 0x20;
    i32(v784 + 8) = i32(frame.sp + 0x12C);
    i32(v784 + 0xC) = 0x420950;
    i32(v784) = 0x420D10;
    f32(v784 + 0x10) = -25.0f;
    f32(v784 + 0x14) = 25.0f;
    f32(v784 + 0x18) = 0.01f;
    i32(self + 0x84) = v826 + 1;
    if (v840 == 0) call(f_00331DF0, 0x2F425C, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB51, v840, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v849 = i32(0x3D94CC);
    int32_t v852 = 0;
    int32_t v853 = v69 + i32(self + 0x84) * 4;
    int32_t v855 = call(f_003036B0, 0x2F4280, v849, 0x1C);
    int32_t v858 = 0;
    int32_t v862 = 0x7FFFFFFF;
    int32_t v863 = v849 + 8;
    if (i32(v849 + 8) != 0) {
        for (;;) {
            int32_t v864 = i32(v863);
            int32_t v865 = i32(v864 + 4);
            if (v865 < v855) {
                v869 = i32(v864 + 8);
            } else {
                v869 = i32(v864 + 8);
                if (v865 < v862) {
                    v858 = v863;
                    v862 = v865;
                }
            }
            v863 = v864 + 8;
            if (v869 == 0) {
                if (v858 == 0) break;
                int32_t v871 = i32(v858);
                int32_t v873 = i32(v871 + 8);
                int32_t v875 = call(f_00303570, 0x2F42EC, v849, v871, v855);
                if (v875 == 0) {
                    i32(v858) = v873;
                } else {
                    i32(v875 + 8) = v873;
                    i32(v858) = v875;
                }
                i32(v871 + 8) = i32(v849 + 0xC);
                i32(v849 + 0xC) = v871;
                v852 = call(f_003036A0, 0x2F4314, v849, v871);
                break;
            }
        }
    }
    if (v852 == 0 && i32(v849) != 0) call(f_00331DF0, 0x2F4338, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v855);
    i32(v853) = v852;
    int32_t v894 = i32(self + 0x84);
    i32(v852 + 4) = setup_fix(0x4209B0 /* "Angular spread" */);
    int32_t v906 = v894 + 1 < 0x20;
    i32(v852 + 8) = i32(frame.sp + 0x130);
    i32(v852 + 0xC) = setup_fix(0x4209C0 /* "rads/s" */);
    i32(v852) = 0x420D10;
    f32(v852 + 0x14) = 10.0f;
    f32(v852 + 0x18) = 0.01f;
    i32(v852 + 0x10) = 0;
    i32(self + 0x84) = v894 + 1;
    if (v906 == 0) call(f_00331DF0, 0x2F43AC, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB54, v906, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v915 = i32(0x3D94CC);
    int32_t v918 = 0;
    int32_t v919 = v69 + i32(self + 0x84) * 4;
    int32_t v921 = call(f_003036B0, 0x2F43D0, v915, 0x1C);
    int32_t v924 = 0;
    int32_t v928 = 0x7FFFFFFF;
    int32_t v929 = v915 + 8;
    if (i32(v915 + 8) != 0) {
        for (;;) {
            int32_t v930 = i32(v929);
            int32_t v931 = i32(v930 + 4);
            if (v931 < v921) {
                v935 = i32(v930 + 8);
            } else {
                v935 = i32(v930 + 8);
                if (v931 < v928) {
                    v924 = v929;
                    v928 = v931;
                }
            }
            v929 = v930 + 8;
            if (v935 == 0) {
                if (v924 == 0) break;
                int32_t v937 = i32(v924);
                int32_t v939 = i32(v937 + 8);
                int32_t v941 = call(f_00303570, 0x2F443C, v915, v937, v921);
                if (v941 == 0) {
                    i32(v924) = v939;
                } else {
                    i32(v941 + 8) = v939;
                    i32(v924) = v941;
                }
                i32(v937 + 8) = i32(v915 + 0xC);
                i32(v915 + 0xC) = v937;
                v918 = call(f_003036A0, 0x2F4464, v915, v937);
                break;
            }
        }
    }
    if (v918 == 0 && i32(v915) != 0) call(f_00331DF0, 0x2F4488, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v921);
    i32(v919) = v918;
    int32_t v960 = i32(self + 0x84);
    i32(v918 + 4) = 0x4202A0 /* "Gravity" */;
    int32_t v974 = v960 + 1 < 0x20;
    i32(v918 + 8) = i32(frame.sp + 0x134);
    i32(v918 + 0xC) = setup_fix(0x4209C8);
    i32(v918) = 0x420D10;
    f32(v918 + 0x10) = -2.0f;
    f32(v918 + 0x14) = 2.0f;
    f32(v918 + 0x18) = 0.01f;
    i32(self + 0x84) = v960 + 1;
    if (v974 == 0) call(f_00331DF0, 0x2F4504, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB56, v974, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v983 = i32(0x3D94CC);
    int32_t v986 = 0;
    int32_t v987 = v69 + i32(self + 0x84) * 4;
    int32_t v989 = call(f_003036B0, 0x2F4528, v983, 0x1C);
    int32_t v992 = 0;
    int32_t v996 = 0x7FFFFFFF;
    int32_t v997 = v983 + 8;
    if (i32(v983 + 8) != 0) {
        for (;;) {
            int32_t v998 = i32(v997);
            int32_t v999 = i32(v998 + 4);
            if (v999 < v989) {
                v1003 = i32(v998 + 8);
            } else {
                v1003 = i32(v998 + 8);
                if (v999 < v996) {
                    v992 = v997;
                    v996 = v999;
                }
            }
            v997 = v998 + 8;
            if (v1003 == 0) {
                if (v992 == 0) break;
                int32_t v1005 = i32(v992);
                int32_t v1007 = i32(v1005 + 8);
                int32_t v1009 = call(f_00303570, 0x2F4594, v983, v1005, v989);
                if (v1009 == 0) {
                    i32(v992) = v1007;
                } else {
                    i32(v1009 + 8) = v1007;
                    i32(v992) = v1009;
                }
                i32(v1005 + 8) = i32(v983 + 0xC);
                i32(v983 + 0xC) = v1005;
                v986 = call(f_003036A0, 0x2F45BC, v983, v1005);
                break;
            }
        }
    }
    if (v986 == 0 && i32(v983) != 0) call(f_00331DF0, 0x2F45E0, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v989);
    i32(v987) = v986;
    int32_t v1028 = i32(self + 0x84);
    i32(v986 + 4) = 0x4202A8 /* "Drag" */;
    int32_t v1040 = v1028 + 1 < 0x20;
    i32(v986 + 8) = i32(frame.sp + 0x138);
    i32(v986 + 0xC) = 0x420838;
    i32(v986) = 0x420D10;
    f32(v986 + 0x14) = 10.0f;
    f32(v986 + 0x18) = 0.01f;
    i32(v986 + 0x10) = 0;
    i32(self + 0x84) = v1028 + 1;
    if (v1040 == 0) call(f_00331DF0, 0x2F4654, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB58, v1040, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v1049 = i32(0x3D94CC);
    int32_t v1052 = 0;
    int32_t v1053 = v69 + i32(self + 0x84) * 4;
    int32_t v1055 = call(f_003036B0, 0x2F4678, v1049, 0x1C);
    int32_t v1058 = 0;
    int32_t v1062 = 0x7FFFFFFF;
    int32_t v1063 = v1049 + 8;
    if (i32(v1049 + 8) != 0) {
        for (;;) {
            int32_t v1064 = i32(v1063);
            int32_t v1065 = i32(v1064 + 4);
            if (v1065 < v1055) {
                v1069 = i32(v1064 + 8);
            } else {
                v1069 = i32(v1064 + 8);
                if (v1065 < v1062) {
                    v1058 = v1063;
                    v1062 = v1065;
                }
            }
            v1063 = v1064 + 8;
            if (v1069 == 0) {
                if (v1058 == 0) break;
                int32_t v1071 = i32(v1058);
                int32_t v1073 = i32(v1071 + 8);
                int32_t v1075 = call(f_00303570, 0x2F46E4, v1049, v1071, v1055);
                if (v1075 == 0) {
                    i32(v1058) = v1073;
                } else {
                    i32(v1075 + 8) = v1073;
                    i32(v1058) = v1075;
                }
                i32(v1071 + 8) = i32(v1049 + 0xC);
                i32(v1049 + 0xC) = v1071;
                v1052 = call(f_003036A0, 0x2F470C, v1049, v1071);
                break;
            }
        }
    }
    if (v1052 == 0 && i32(v1049) != 0) call(f_00331DF0, 0x2F4730, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1055);
    i32(v1053) = v1052;
    int32_t v1094 = i32(self + 0x84);
    i32(v1052 + 4) = setup_fix(0x4209D0 /* "Wind scalar" */);
    int32_t v1106 = v1094 + 1 < 0x20;
    i32(v1052 + 8) = i32(frame.sp + 0x140);
    i32(v1052 + 0xC) = 0x420838;
    i32(v1052) = 0x420D10;
    f32(v1052 + 0x14) = 1.0f;
    f32(v1052 + 0x18) = 0.01f;
    i32(v1052 + 0x10) = 0;
    i32(self + 0x84) = v1094 + 1;
    if (v1106 == 0) call(f_00331DF0, 0x2F47A4, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB5A, v1106, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v1115 = i32(0x3D94CC);
    int32_t v1118 = 0;
    int32_t v1119 = v69 + i32(self + 0x84) * 4;
    int32_t v1121 = call(f_003036B0, 0x2F47C8, v1115, 0x1C);
    int32_t v1124 = 0;
    int32_t v1128 = 0x7FFFFFFF;
    int32_t v1129 = v1115 + 8;
    if (i32(v1115 + 8) != 0) {
        for (;;) {
            int32_t v1130 = i32(v1129);
            int32_t v1131 = i32(v1130 + 4);
            if (v1131 < v1121) {
                v1135 = i32(v1130 + 8);
            } else {
                v1135 = i32(v1130 + 8);
                if (v1131 < v1128) {
                    v1124 = v1129;
                    v1128 = v1131;
                }
            }
            v1129 = v1130 + 8;
            if (v1135 == 0) {
                if (v1124 == 0) break;
                int32_t v1137 = i32(v1124);
                int32_t v1139 = i32(v1137 + 8);
                int32_t v1141 = call(f_00303570, 0x2F4834, v1115, v1137, v1121);
                if (v1141 == 0) {
                    i32(v1124) = v1139;
                } else {
                    i32(v1141 + 8) = v1139;
                    i32(v1124) = v1141;
                }
                i32(v1137 + 8) = i32(v1115 + 0xC);
                i32(v1115 + 0xC) = v1137;
                v1118 = call(f_003036A0, 0x2F485C, v1115, v1137);
                break;
            }
        }
    }
    if (v1118 == 0 && i32(v1115) != 0) call(f_00331DF0, 0x2F4880, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1121);
    i32(v1119) = v1118;
    int32_t v1160 = i32(self + 0x84);
    i32(v1118 + 4) = setup_fix(0x4209E0 /* "Random drift" */);
    int32_t v1172 = v1160 + 1 < 0x20;
    i32(v1118 + 8) = i32(frame.sp + 0x13C);
    i32(v1118 + 0xC) = 0x420950;
    i32(v1118) = 0x420D10;
    f32(v1118 + 0x14) = 2.5f;
    f32(v1118 + 0x18) = 0.01f;
    i32(v1118 + 0x10) = 0;
    i32(self + 0x84) = v1160 + 1;
    if (v1172 == 0) call(f_00331DF0, 0x2F48F4, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB5D, v1172, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v1181 = i32(0x3D94CC);
    int32_t v1184 = 0;
    int32_t v1185 = v69 + i32(self + 0x84) * 4;
    int32_t v1187 = call(f_003036B0, 0x2F4918, v1181, 0x1C);
    int32_t v1190 = 0;
    int32_t v1194 = 0x7FFFFFFF;
    int32_t v1195 = v1181 + 8;
    if (i32(v1181 + 8) != 0) {
        for (;;) {
            int32_t v1196 = i32(v1195);
            int32_t v1197 = i32(v1196 + 4);
            if (v1197 < v1187) {
                v1201 = i32(v1196 + 8);
            } else {
                v1201 = i32(v1196 + 8);
                if (v1197 < v1194) {
                    v1190 = v1195;
                    v1194 = v1197;
                }
            }
            v1195 = v1196 + 8;
            if (v1201 == 0) {
                if (v1190 == 0) break;
                int32_t v1203 = i32(v1190);
                int32_t v1205 = i32(v1203 + 8);
                int32_t v1207 = call(f_00303570, 0x2F4984, v1181, v1203, v1187);
                if (v1207 == 0) {
                    i32(v1190) = v1205;
                } else {
                    i32(v1207 + 8) = v1205;
                    i32(v1190) = v1207;
                }
                i32(v1203 + 8) = i32(v1181 + 0xC);
                i32(v1181 + 0xC) = v1203;
                v1184 = call(f_003036A0, 0x2F49AC, v1181, v1203);
                break;
            }
        }
    }
    if (v1184 == 0 && i32(v1181) != 0) call(f_00331DF0, 0x2F49D0, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1187);
    i32(v1185) = v1184;
    int32_t v1226 = i32(self + 0x84);
    i32(v1184 + 4) = 0x4209F0 /* "Size ramp" */;
    int32_t v1240 = v1226 + 1 < 0x20;
    i32(v1184 + 8) = i32(frame.sp + 0x144);
    i32(v1184 + 0xC) = 0x420A00;
    i32(v1184) = 0x420D10;
    f32(v1184 + 0x10) = -50.0f;
    f32(v1184 + 0x14) = 50.0f;
    f32(v1184 + 0x18) = 0.01f;
    i32(self + 0x84) = v1226 + 1;
    if (v1240 == 0) call(f_00331DF0, 0x2F4A4C, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB5F, v1240, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v1249 = i32(0x3D94CC);
    int32_t v1252 = 0;
    int32_t v1253 = v69 + i32(self + 0x84) * 4;
    int32_t v1255 = call(f_003036B0, 0x2F4A70, v1249, 0x1C);
    int32_t v1258 = 0;
    int32_t v1262 = 0x7FFFFFFF;
    int32_t v1263 = v1249 + 8;
    if (i32(v1249 + 8) != 0) {
        for (;;) {
            int32_t v1264 = i32(v1263);
            int32_t v1265 = i32(v1264 + 4);
            if (v1265 < v1255) {
                v1269 = i32(v1264 + 8);
            } else {
                v1269 = i32(v1264 + 8);
                if (v1265 < v1262) {
                    v1258 = v1263;
                    v1262 = v1265;
                }
            }
            v1263 = v1264 + 8;
            if (v1269 == 0) {
                if (v1258 == 0) break;
                int32_t v1271 = i32(v1258);
                int32_t v1273 = i32(v1271 + 8);
                int32_t v1275 = call(f_00303570, 0x2F4ADC, v1249, v1271, v1255);
                if (v1275 == 0) {
                    i32(v1258) = v1273;
                } else {
                    i32(v1275 + 8) = v1273;
                    i32(v1258) = v1275;
                }
                i32(v1271 + 8) = i32(v1249 + 0xC);
                i32(v1249 + 0xC) = v1271;
                v1252 = call(f_003036A0, 0x2F4B04, v1249, v1271);
                break;
            }
        }
    }
    if (v1252 == 0 && i32(v1249) != 0) call(f_00331DF0, 0x2F4B28, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1255);
    i32(v1253) = v1252;
    int32_t v1294 = i32(self + 0x84);
    i32(v1252 + 4) = 0x420A08 /* "Size constant" */;
    int32_t v1308 = v1294 + 1 < 0x20;
    i32(v1252 + 8) = i32(frame.sp + 0x148);
    i32(v1252 + 0xC) = 0x420A00;
    i32(v1252) = 0x420D10;
    f32(v1252 + 0x10) = -50.0f;
    f32(v1252 + 0x14) = 50.0f;
    f32(v1252 + 0x18) = 0.01f;
    i32(self + 0x84) = v1294 + 1;
    if (v1308 == 0) call(f_00331DF0, 0x2F4BA4, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB61, v1308, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v1317 = i32(0x3D94CC);
    int32_t v1320 = 0;
    int32_t v1321 = v69 + i32(self + 0x84) * 4;
    int32_t v1323 = call(f_003036B0, 0x2F4BC8, v1317, 0x1C);
    int32_t v1326 = 0;
    int32_t v1330 = 0x7FFFFFFF;
    int32_t v1331 = v1317 + 8;
    if (i32(v1317 + 8) != 0) {
        for (;;) {
            int32_t v1332 = i32(v1331);
            int32_t v1333 = i32(v1332 + 4);
            if (v1333 < v1323) {
                v1337 = i32(v1332 + 8);
            } else {
                v1337 = i32(v1332 + 8);
                if (v1333 < v1330) {
                    v1326 = v1331;
                    v1330 = v1333;
                }
            }
            v1331 = v1332 + 8;
            if (v1337 == 0) {
                if (v1326 == 0) break;
                int32_t v1339 = i32(v1326);
                int32_t v1341 = i32(v1339 + 8);
                int32_t v1343 = call(f_00303570, 0x2F4C34, v1317, v1339, v1323);
                if (v1343 == 0) {
                    i32(v1326) = v1341;
                } else {
                    i32(v1343 + 8) = v1341;
                    i32(v1326) = v1343;
                }
                i32(v1339 + 8) = i32(v1317 + 0xC);
                i32(v1317 + 0xC) = v1339;
                v1320 = call(f_003036A0, 0x2F4C5C, v1317, v1339);
                break;
            }
        }
    }
    if (v1320 == 0 && i32(v1317) != 0) call(f_00331DF0, 0x2F4C80, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1323);
    i32(v1321) = v1320;
    int32_t v1362 = i32(self + 0x84);
    i32(v1320 + 4) = 0x420A18 /* "Alpha ramp" */;
    int32_t v1376 = v1362 + 1 < 0x20;
    i32(v1320 + 8) = i32(frame.sp + 0x14C);
    i32(v1320 + 0xC) = 0x420930;
    i32(v1320) = 0x420D10;
    f32(v1320 + 0x10) = -5.0f;
    f32(v1320 + 0x14) = 5.0f;
    f32(v1320 + 0x18) = 0.01f;
    i32(self + 0x84) = v1362 + 1;
    if (v1376 == 0) call(f_00331DF0, 0x2F4CFC, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB63, v1376, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v1385 = i32(0x3D94CC);
    int32_t v1388 = 0;
    int32_t v1389 = v69 + i32(self + 0x84) * 4;
    int32_t v1391 = call(f_003036B0, 0x2F4D20, v1385, 0x1C);
    int32_t v1394 = 0;
    int32_t v1398 = 0x7FFFFFFF;
    int32_t v1399 = v1385 + 8;
    if (i32(v1385 + 8) != 0) {
        for (;;) {
            int32_t v1400 = i32(v1399);
            int32_t v1401 = i32(v1400 + 4);
            if (v1401 < v1391) {
                v1405 = i32(v1400 + 8);
            } else {
                v1405 = i32(v1400 + 8);
                if (v1401 < v1398) {
                    v1394 = v1399;
                    v1398 = v1401;
                }
            }
            v1399 = v1400 + 8;
            if (v1405 == 0) {
                if (v1394 == 0) break;
                int32_t v1407 = i32(v1394);
                int32_t v1409 = i32(v1407 + 8);
                int32_t v1411 = call(f_00303570, 0x2F4D8C, v1385, v1407, v1391);
                if (v1411 == 0) {
                    i32(v1394) = v1409;
                } else {
                    i32(v1411 + 8) = v1409;
                    i32(v1394) = v1411;
                }
                i32(v1407 + 8) = i32(v1385 + 0xC);
                i32(v1385 + 0xC) = v1407;
                v1388 = call(f_003036A0, 0x2F4DB4, v1385, v1407);
                break;
            }
        }
    }
    if (v1388 == 0 && i32(v1385) != 0) call(f_00331DF0, 0x2F4DD8, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1391);
    i32(v1389) = v1388;
    int32_t v1430 = i32(self + 0x84);
    i32(v1388 + 4) = 0x420A28 /* "Alpha constant" */;
    int32_t v1444 = v1430 + 1 < 0x20;
    i32(v1388 + 8) = i32(frame.sp + 0x150);
    i32(v1388 + 0xC) = 0x420930;
    i32(v1388) = 0x420D10;
    f32(v1388 + 0x10) = -5.0f;
    f32(v1388 + 0x14) = 5.0f;
    f32(v1388 + 0x18) = 0.01f;
    i32(self + 0x84) = v1430 + 1;
    if (v1444 == 0) call(f_00331DF0, 0x2F4E54, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB65, v1444, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v1453 = i32(0x3D94CC);
    int32_t v1456 = 0;
    int32_t v1457 = v69 + i32(self + 0x84) * 4;
    int32_t v1459 = call(f_003036B0, 0x2F4E78, v1453, 0x1C);
    int32_t v1462 = 0;
    int32_t v1466 = 0x7FFFFFFF;
    int32_t v1467 = v1453 + 8;
    if (i32(v1453 + 8) != 0) {
        for (;;) {
            int32_t v1468 = i32(v1467);
            int32_t v1469 = i32(v1468 + 4);
            if (v1469 < v1459) {
                v1473 = i32(v1468 + 8);
            } else {
                v1473 = i32(v1468 + 8);
                if (v1469 < v1466) {
                    v1462 = v1467;
                    v1466 = v1469;
                }
            }
            v1467 = v1468 + 8;
            if (v1473 == 0) {
                if (v1462 == 0) break;
                int32_t v1475 = i32(v1462);
                int32_t v1477 = i32(v1475 + 8);
                int32_t v1479 = call(f_00303570, 0x2F4EE4, v1453, v1475, v1459);
                if (v1479 == 0) {
                    i32(v1462) = v1477;
                } else {
                    i32(v1479 + 8) = v1477;
                    i32(v1462) = v1479;
                }
                i32(v1475 + 8) = i32(v1453 + 0xC);
                i32(v1453 + 0xC) = v1475;
                v1456 = call(f_003036A0, 0x2F4F0C, v1453, v1475);
                break;
            }
        }
    }
    if (v1456 == 0 && i32(v1453) != 0) call(f_00331DF0, 0x2F4F30, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1459);
    i32(v1457) = v1456;
    int32_t v1498 = i32(self + 0x84);
    i32(v1456 + 4) = 0x420A38 /* "Bright ramp" */;
    int32_t v1512 = v1498 + 1 < 0x20;
    i32(v1456 + 8) = i32(frame.sp + 0x154);
    i32(v1456 + 0xC) = 0x420930;
    i32(v1456) = 0x420D10;
    f32(v1456 + 0x10) = -5.0f;
    f32(v1456 + 0x14) = 5.0f;
    f32(v1456 + 0x18) = 0.01f;
    i32(self + 0x84) = v1498 + 1;
    if (v1512 == 0) call(f_00331DF0, 0x2F4FAC, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB67, v1512, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v1521 = i32(0x3D94CC);
    int32_t v1524 = 0;
    int32_t v1525 = v69 + i32(self + 0x84) * 4;
    int32_t v1527 = call(f_003036B0, 0x2F4FD0, v1521, 0x1C);
    int32_t v1530 = 0;
    int32_t v1534 = 0x7FFFFFFF;
    int32_t v1535 = v1521 + 8;
    if (i32(v1521 + 8) != 0) {
        for (;;) {
            int32_t v1536 = i32(v1535);
            int32_t v1537 = i32(v1536 + 4);
            if (v1537 < v1527) {
                v1541 = i32(v1536 + 8);
            } else {
                v1541 = i32(v1536 + 8);
                if (v1537 < v1534) {
                    v1530 = v1535;
                    v1534 = v1537;
                }
            }
            v1535 = v1536 + 8;
            if (v1541 == 0) {
                if (v1530 == 0) break;
                int32_t v1543 = i32(v1530);
                int32_t v1545 = i32(v1543 + 8);
                int32_t v1547 = call(f_00303570, 0x2F503C, v1521, v1543, v1527);
                if (v1547 == 0) {
                    i32(v1530) = v1545;
                } else {
                    i32(v1547 + 8) = v1545;
                    i32(v1530) = v1547;
                }
                i32(v1543 + 8) = i32(v1521 + 0xC);
                i32(v1521 + 0xC) = v1543;
                v1524 = call(f_003036A0, 0x2F5064, v1521, v1543);
                break;
            }
        }
    }
    if (v1524 == 0 && i32(v1521) != 0) call(f_00331DF0, 0x2F5088, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1527);
    i32(v1525) = v1524;
    int32_t v1566 = i32(self + 0x84);
    i32(v1524 + 4) = 0x420A48 /* "Bright constant" */;
    int32_t v1580 = v1566 + 1 < 0x20;
    i32(v1524 + 8) = i32(frame.sp + 0x158);
    i32(v1524 + 0xC) = 0x420930;
    i32(v1524) = 0x420D10;
    f32(v1524 + 0x10) = -5.0f;
    f32(v1524 + 0x14) = 5.0f;
    f32(v1524 + 0x18) = 0.01f;
    i32(self + 0x84) = v1566 + 1;
    if (v1580 == 0) call(f_00331DF0, 0x2F5104, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB69, v1580, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v1589 = i32(0x3D94CC);
    int32_t v1592 = 0;
    int32_t v1593 = v69 + i32(self + 0x84) * 4;
    int32_t v1595 = call(f_003036B0, 0x2F5128, v1589, 0x1C);
    int32_t v1598 = 0;
    int32_t v1602 = 0x7FFFFFFF;
    int32_t v1603 = v1589 + 8;
    if (i32(v1589 + 8) != 0) {
        for (;;) {
            int32_t v1604 = i32(v1603);
            int32_t v1605 = i32(v1604 + 4);
            if (v1605 < v1595) {
                v1609 = i32(v1604 + 8);
            } else {
                v1609 = i32(v1604 + 8);
                if (v1605 < v1602) {
                    v1598 = v1603;
                    v1602 = v1605;
                }
            }
            v1603 = v1604 + 8;
            if (v1609 == 0) {
                if (v1598 == 0) break;
                int32_t v1611 = i32(v1598);
                int32_t v1613 = i32(v1611 + 8);
                int32_t v1615 = call(f_00303570, 0x2F5194, v1589, v1611, v1595);
                if (v1615 == 0) {
                    i32(v1598) = v1613;
                } else {
                    i32(v1615 + 8) = v1613;
                    i32(v1598) = v1615;
                }
                i32(v1611 + 8) = i32(v1589 + 0xC);
                i32(v1589 + 0xC) = v1611;
                v1592 = call(f_003036A0, 0x2F51BC, v1589, v1611);
                break;
            }
        }
    }
    if (v1592 == 0 && i32(v1589) != 0) call(f_00331DF0, 0x2F51E0, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1595);
    i32(v1593) = v1592;
    int32_t v1634 = i32(self + 0x84);
    i32(v1592 + 4) = 0x420A58 /* "Angular ramp" */;
    int32_t v1648 = v1634 + 1 < 0x20;
    i32(v1592 + 8) = i32(frame.sp + 0x15C);
    i32(v1592 + 0xC) = 0x420930;
    i32(v1592) = 0x420D10;
    f32(v1592 + 0x10) = -5.0f;
    f32(v1592 + 0x14) = 5.0f;
    f32(v1592 + 0x18) = 0.01f;
    i32(self + 0x84) = v1634 + 1;
    if (v1648 == 0) call(f_00331DF0, 0x2F525C, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB6B, v1648, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */, 0x420000 /* "Allocated:" */);
    int32_t v1657 = i32(0x3D94CC);
    int32_t v1660 = 0;
    int32_t v1661 = v69 + i32(self + 0x84) * 4;
    int32_t v1663 = call(f_003036B0, 0x2F5280, v1657, 0x1C);
    int32_t v1666 = 0;
    int32_t v1670 = 0x7FFFFFFF;
    int32_t v1671 = v1657 + 8;
    if (i32(v1657 + 8) != 0) {
        for (;;) {
            int32_t v1672 = i32(v1671);
            int32_t v1673 = i32(v1672 + 4);
            if (v1673 < v1663) {
                v1677 = i32(v1672 + 8);
            } else {
                v1677 = i32(v1672 + 8);
                if (v1673 < v1670) {
                    v1666 = v1671;
                    v1670 = v1673;
                }
            }
            v1671 = v1672 + 8;
            if (v1677 == 0) {
                if (v1666 == 0) break;
                int32_t v1679 = i32(v1666);
                int32_t v1681 = i32(v1679 + 8);
                int32_t v1683 = call(f_00303570, 0x2F52EC, v1657, v1679, v1663);
                if (v1683 == 0) {
                    i32(v1666) = v1681;
                } else {
                    i32(v1683 + 8) = v1681;
                    i32(v1666) = v1683;
                }
                i32(v1679 + 8) = i32(v1657 + 0xC);
                i32(v1657 + 0xC) = v1679;
                v1660 = call(f_003036A0, 0x2F5314, v1657, v1679);
                break;
            }
        }
    }
    if (v1660 == 0 && i32(v1657) != 0) call(f_00331DF0, 0x2F5338, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1663);
    int32_t v1701 = i32(self + 0x84);
    int32_t v1702 = i32(0x3D94CC);
    i32(v1661) = v1660;
    i32(v1660 + 8) = i32(frame.sp + 0x160);
    i32(v1660 + 4) = 0x420A68 /* "Angular constant" */;
    int32_t v1720 = 0;
    i32(v1660 + 0xC) = 0x420930;
    int32_t v1721 = 0;
    i32(v1660) = 0x420D10;
    f32(v1660 + 0x10) = -5.0f;
    f32(v1660 + 0x14) = 5.0f;
    f32(v1660 + 0x18) = 0.01f;
    i32(self + 0x84) = v1701 + 1;
    int32_t v1722 = call(f_003036B0, 0x2F53B8, v1702, 0x1C);
    int32_t v1728 = 0x7FFFFFFF;
    int32_t v1729 = v1702 + 8;
    if (i32(v1702 + 8) != 0) {
        for (;;) {
            int32_t v1730 = i32(v1729);
            int32_t v1731 = i32(v1730 + 4);
            if (v1731 < v1722) {
                v1735 = i32(v1730 + 8);
            } else {
                v1735 = i32(v1730 + 8);
                if (v1731 < v1728) {
                    v1721 = v1729;
                    v1728 = v1731;
                }
            }
            v1729 = v1730 + 8;
            if (v1735 == 0) {
                if (v1721 == 0) break;
                int32_t v1737 = i32(v1721);
                int32_t v1739 = i32(v1737 + 8);
                int32_t v1741 = call(f_00303570, 0x2F541C, v1702, v1737, v1722);
                if (v1741 == 0) {
                    i32(v1721) = v1739;
                } else {
                    i32(v1741 + 8) = v1739;
                    i32(v1721) = v1741;
                }
                i32(v1737 + 8) = i32(v1702 + 0xC);
                i32(v1702 + 0xC) = v1737;
                v1720 = call(f_003036A0, 0x2F5444, v1702, v1737);
                break;
            }
        }
    }
    int32_t v1751 = i32(frame.sp + 0x168);
    if (v1720 == 0) {
        if (i32(v1702) != 0) call(f_00331DF0, 0x2F5468, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1722);
        v1751 = i32(frame.sp + 0x168);
    }
    int32_t v1760 = i32(0x3D94CC);
    i32(v1720 + 8) = v1751;
    int32_t v1765 = i32(frame.sp + 0x104);
    i32(v1720 + 0x10) = 0;
    i32(v1765) = v1720;
    i32(v1720 + 4) = 0x420368 /* "#Frames" */;
    i32(v1720 + 0xC) = 0x420838;
    int32_t v1772 = 0;
    int32_t v1773 = i32(frame.sp + 0x104);
    int32_t v1774 = 0;
    i32(v1720) = 0x420D38;
    i32(v1720 + 0x14) = 0x100;
    i32(v1720 + 0x18) = 4;
    int32_t v1776 = call(f_003036B0, 0x2F54D4, v1760, 0x1C);
    int32_t v1782 = 0x7FFFFFFF;
    int32_t v1783 = v1760 + 8;
    if (i32(v1760 + 8) != 0) {
        for (;;) {
            int32_t v1785 = i32(v1783);
            int32_t v1786 = i32(v1785 + 4);
            if (v1786 < v1776) {
                v1790 = i32(v1785 + 8);
            } else {
                v1790 = i32(v1785 + 8);
                if (v1786 < v1782) {
                    v1774 = v1783;
                    v1782 = v1786;
                }
            }
            v1783 = v1785 + 8;
            if (v1790 == 0) break;
        }
    }
    if (v1774 != 0) {
        int32_t v1792 = i32(v1774);
        int32_t v1794 = i32(v1792 + 8);
        int32_t v1796 = call(f_00303570, 0x2F5548, v1760, v1792, v1776);
        if (v1796 == 0) {
            i32(v1774) = v1794;
        } else {
            i32(v1796 + 8) = v1794;
            i32(v1774) = v1796;
        }
        i32(v1792 + 8) = i32(v1760 + 0xC);
        i32(v1760 + 0xC) = v1792;
        v1772 = call(f_003036A0, 0x2F5570, v1760, v1792);
    }
    if (v1772 == 0 && i32(v1760) != 0) call(f_00331DF0, 0x2F5594, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1776);
    i32(v1773 + 4) = v1772;
    i32(v1772 + 4) = 0x420AA0 /* "Animation ramp" */;
    i32(v1772 + 8) = i32(frame.sp + 0x164);
    i32(v1772 + 0xC) = 0x420930;
    i32(v1772) = 0x420D10;
    f32(v1772 + 0x10) = -5.0f;
    f32(v1772 + 0x14) = 5.0f;
    f32(v1772 + 0x18) = 0.01f;
    int32_t v1834 = i32(frame.sp + 0x104);
    int32_t v1835 = i32(0x3D94CC);
    int32_t v1840 = 0;
    int32_t v1841 = call(f_003036B0, 0x2F5628, v1835, 0x10);
    int32_t v1844 = 0;
    int32_t v1848 = 0x7FFFFFFF;
    int32_t v1849 = v1835 + 8;
    if (i32(v1835 + 8) != 0) {
        for (;;) {
            int32_t v1851 = i32(v1849);
            int32_t v1852 = i32(v1851 + 4);
            if (v1852 < v1841) {
                v1856 = i32(v1851 + 8);
            } else {
                v1856 = i32(v1851 + 8);
                if (v1852 < v1848) {
                    v1844 = v1849;
                    v1848 = v1852;
                }
            }
            v1849 = v1851 + 8;
            if (v1856 == 0) break;
        }
    }
    if (v1844 != 0) {
        int32_t v1858 = i32(v1844);
        int32_t v1860 = i32(v1858 + 8);
        int32_t v1862 = call(f_00303570, 0x2F56A0, v1835, v1858, v1841);
        if (v1862 == 0) {
            i32(v1844) = v1860;
        } else {
            i32(v1862 + 8) = v1860;
            i32(v1844) = v1862;
        }
        i32(v1858 + 8) = i32(v1835 + 0xC);
        i32(v1835 + 0xC) = v1858;
        v1840 = call(f_003036A0, 0x2F56C8, v1835, v1858);
    }
    if (v1840 == 0 && i32(v1835) != 0) call(f_00331DF0, 0x2F56EC, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1841);
    i32(v1834 + 8) = v1840;
    i32(v1840 + 4) = 0x420AB0 /* "Random initial frame" */;
    int32_t v1882 = i32(self + 0x84);
    int32_t v1884 = i32(frame.sp + 0x16C);
    i32(v1840 + 0xC) = 0x420838;
    i32(v1840 + 8) = v1884;
    i32(v1840) = 0x420CE8;
    if (v1882 >= 0x20) {
        call(f_00331DF0, 0x2F5738, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB79, 0x420000 /* "Allocated:" */, v1882, v1884);
        v1882 = i32(self + 0x84);
    }
    int32_t v1895 = i32(0x3D94CC);
    int32_t v1896 = v69 + v1882 * 4;
    int32_t v1898 = 0;
    int32_t v1900 = 0;
    int32_t v1901 = call(f_003036B0, 0x2F5760, v1895, 0xB8);
    int32_t v1907 = 0x7FFFFFFF;
    int32_t v1908 = v1895 + 8;
    if (i32(v1895 + 8) != 0) {
        for (;;) {
            int32_t v1909 = i32(v1908);
            int32_t v1910 = i32(v1909 + 4);
            if (v1910 < v1901) {
                v1914 = i32(v1909 + 8);
            } else {
                v1914 = i32(v1909 + 8);
                if (v1910 < v1907) {
                    v1900 = v1908;
                    v1907 = v1910;
                }
            }
            v1908 = v1909 + 8;
            if (v1914 == 0) {
                if (v1900 == 0) break;
                int32_t v1916 = i32(v1900);
                int32_t v1918 = i32(v1916 + 8);
                int32_t v1920 = call(f_00303570, 0x2F57C4, v1895, v1916, v1901);
                if (v1920 == 0) {
                    i32(v1900) = v1918;
                } else {
                    i32(v1920 + 8) = v1918;
                    i32(v1900) = v1920;
                }
                i32(v1916 + 8) = i32(v1895 + 0xC);
                i32(v1895 + 0xC) = v1916;
                v1898 = call(f_003036A0, 0x2F57EC, v1895, v1916);
                break;
            }
        }
    }
    if (v1898 == 0 && i32(v1895) != 0) call(f_00331DF0, 0x2F5810, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1901);
    i32(v1898) = 0x420CC0;
    i32(v1898 + 8) = 0;
    int32_t v1943 = v1898 + 0x30;
    i32(v1898 + 4) = 0x420AE8 /* "ANIMATION MENU" */;
    i32(v1898 + 0xC) = 0x420838;
    call(f_003A5FD0, 0x2F584C, v1943, 0, 0x80);
    i32(v1898 + 0xB0) = 3;
    int32_t i = 0;
    for (;;) {
        int32_t v1954 = i * 4;
        ++i;
        i32(v1943 + v1954) = i32(v1954 + i32(frame.sp + 0x104));
        if (i >= 3) {
            i32(v1898 + 0xB4) = 0;
            int32_t v1960 = 0;
            int32_t v1961 = 0;
            call(f_00301BF0, 0x2F5898, v1898);
            int32_t v1965 = i32(self + 0x84);
            int32_t v1967 = i32(0x3D94CC);
            i32(v1896) = v1898;
            i32(self + 0x84) = v1965 + 1;
            int32_t v1971 = call(f_003036B0, 0x2F58BC, v1967, 0x1C);
            int32_t v1977 = 0x7FFFFFFF;
            int32_t v1978 = v1967 + 8;
            if (i32(v1967 + 8) != 0) {
                for (;;) {
                    int32_t v1979 = i32(v1978);
                    int32_t v1980 = i32(v1979 + 4);
                    if (v1980 < v1971) {
                        v1984 = i32(v1979 + 8);
                    } else {
                        v1984 = i32(v1979 + 8);
                        if (v1980 < v1977) {
                            v1961 = v1978;
                            v1977 = v1980;
                        }
                    }
                    v1978 = v1979 + 8;
                    if (v1984 == 0) {
                        if (v1961 == 0) break;
                        int32_t v1986 = i32(v1961);
                        int32_t v1988 = i32(v1986 + 8);
                        int32_t v1990 = call(f_00303570, 0x2F5924, v1967, v1986, v1971);
                        if (v1990 == 0) {
                            i32(v1961) = v1988;
                        } else {
                            i32(v1990 + 8) = v1988;
                            i32(v1961) = v1990;
                        }
                        i32(v1986 + 8) = i32(v1967 + 0xC);
                        i32(v1967 + 0xC) = v1986;
                        v1960 = call(f_003036A0, 0x2F594C, v1967, v1986);
                        break;
                    }
                }
            }
            if (v1960 == 0 && i32(v1967) != 0) call(f_00331DF0, 0x2F5970, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v1971);
            i32(v1960 + 4) = 0x420B18 /* "Stretch factor" */;
            int32_t v2017 = i32(frame.sp + 0x170);
            i32(v1960 + 0xC) = 0x420838;
            i32(v1960 + 8) = v2017;
            i32(v1960) = 0x420D10;
            f32(v1960 + 0x14) = 10.0f;
            f32(v1960 + 0x18) = 0.01f;
            int32_t v2020 = i32(self + 0x84);
            int32_t v2021 = i32(frame.sp + 0x104);
            i32(v1960 + 0x10) = 0;
            i32(v2021) = v1960;
            if (v2020 >= 0x20) {
                call(f_00331DF0, 0x2F59E4, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB84, 0x420000 /* "Allocated:" */, v2020, v2017, v2021);
                v2020 = i32(self + 0x84);
            }
            int32_t v2031 = i32(0x3D94CC);
            int32_t v2032 = 0;
            int32_t v2034 = 0;
            i32(frame.sp + 0x100) = v69 + v2020 * 4;
            int32_t v2037 = call(f_003036B0, 0x2F5A10, v2031, 0xB8);
            int32_t v2043 = 0x7FFFFFFF;
            int32_t v2044 = v2031 + 8;
            if (i32(v2031 + 8) != 0) {
                for (;;) {
                    int32_t v2045 = i32(v2044);
                    int32_t v2046 = i32(v2045 + 4);
                    if (v2046 < v2037) {
                        v2050 = i32(v2045 + 8);
                    } else {
                        v2050 = i32(v2045 + 8);
                        if (v2046 < v2043) {
                            v2034 = v2044;
                            v2043 = v2046;
                        }
                    }
                    v2044 = v2045 + 8;
                    if (v2050 == 0) {
                        if (v2034 == 0) break;
                        int32_t v2052 = i32(v2034);
                        int32_t v2054 = i32(v2052 + 8);
                        int32_t v2056 = call(f_00303570, 0x2F5A74, v2031, v2052, v2037);
                        if (v2056 == 0) {
                            i32(v2034) = v2054;
                        } else {
                            i32(v2056 + 8) = v2054;
                            i32(v2034) = v2056;
                        }
                        i32(v2052 + 8) = i32(v2031 + 0xC);
                        i32(v2031 + 0xC) = v2052;
                        v2032 = call(f_003036A0, 0x2F5A9C, v2031, v2052);
                        break;
                    }
                }
            }
            if (v2032 == 0 && i32(v2031) != 0) call(f_00331DF0, 0x2F5AC0, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v2037);
            i32(v2032) = 0x420CC0;
            i32(v2032 + 8) = 0;
            int32_t v2079 = v2032 + 0x30;
            i32(v2032 + 4) = 0x420B48 /* "MOTION BLUR MENU" */;
            i32(v2032 + 0xC) = 0x420838;
            call(f_003A5FD0, 0x2F5AFC, v2079, 0, 0x80);
            i32(v2032 + 0xB0) = 1;
            int32_t j = 0;
            for (;;) {
                int32_t v2089 = j * 4;
                ++j;
                i32(v2079 + v2089) = i32(v2089 + i32(frame.sp + 0x104));
                if (j >= 1) {
                    i32(v2032 + 0xB4) = 0;
                    int32_t v2095 = 0;
                    int32_t v2096 = 0;
                    call(f_00301BF0, 0x2F5B40, v2032);
                    int32_t v2100 = i32(self + 0x84);
                    int32_t v2104 = i32(0x3D94CC);
                    i32(i32(frame.sp + 0x100)) = v2032;
                    i32(self + 0x84) = v2100 + 1;
                    int32_t v2107 = call(f_003036B0, 0x2F5B68, v2104, 0x1C);
                    int32_t v2113 = 0x7FFFFFFF;
                    int32_t v2114 = v2104 + 8;
                    if (i32(v2104 + 8) != 0) {
                        for (;;) {
                            int32_t v2115 = i32(v2114);
                            int32_t v2116 = i32(v2115 + 4);
                            if (v2116 < v2107) {
                                v2120 = i32(v2115 + 8);
                            } else {
                                v2120 = i32(v2115 + 8);
                                if (v2116 < v2113) {
                                    v2096 = v2114;
                                    v2113 = v2116;
                                }
                            }
                            v2114 = v2115 + 8;
                            if (v2120 == 0) {
                                if (v2096 == 0) break;
                                int32_t v2122 = i32(v2096);
                                int32_t v2124 = i32(v2122 + 8);
                                int32_t v2126 = call(f_00303570, 0x2F5BCC, v2104, v2122, v2107);
                                if (v2126 == 0) {
                                    i32(v2096) = v2124;
                                } else {
                                    i32(v2126 + 8) = v2124;
                                    i32(v2096) = v2126;
                                }
                                i32(v2122 + 8) = i32(v2104 + 0xC);
                                i32(v2104 + 0xC) = v2122;
                                v2095 = call(f_003036A0, 0x2F5BF4, v2104, v2122);
                                break;
                            }
                        }
                    }
                    int32_t v2136 = i32(frame.sp + 0x174);
                    if (v2095 == 0 && i32(v2104) != 0) {
                        call(f_00331DF0, 0x2F5C18, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v2107);
                        v2136 = i32(frame.sp + 0x174);
                    }
                    int32_t v2145 = i32(0x3D94CC);
                    i32(v2095 + 8) = v2136;
                    int32_t v2151 = i32(frame.sp + 0x104);
                    i32(v2151) = v2095;
                    i32(v2095 + 0x10) = 0;
                    i32(v2095 + 4) = 0x420B80 /* "Aspect ramp" */;
                    int32_t v2161 = 0;
                    i32(v2095 + 0xC) = 0x420B90;
                    int32_t v2162 = 0;
                    i32(v2095) = 0x420D10;
                    f32(v2095 + 0x14) = 5.0f;
                    f32(v2095 + 0x18) = 0.01f;
                    int32_t v2163 = call(f_003036B0, 0x2F5C8C, v2145, 0x1C);
                    int32_t v2169 = 0x7FFFFFFF;
                    int32_t v2170 = v2145 + 8;
                    if (i32(v2145 + 8) != 0) {
                        for (;;) {
                            int32_t v2172 = i32(v2170);
                            int32_t v2173 = i32(v2172 + 4);
                            if (v2173 < v2163) {
                                v2177 = i32(v2172 + 8);
                            } else {
                                v2177 = i32(v2172 + 8);
                                if (v2173 < v2169) {
                                    v2162 = v2170;
                                    v2169 = v2173;
                                }
                            }
                            v2170 = v2172 + 8;
                            if (v2177 == 0) break;
                        }
                    }
                    if (v2162 != 0) {
                        int32_t v2179 = i32(v2162);
                        int32_t v2181 = i32(v2179 + 8);
                        int32_t v2183 = call(f_00303570, 0x2F5D00, v2145, v2179, v2163);
                        if (v2183 == 0) {
                            i32(v2162) = v2181;
                        } else {
                            i32(v2183 + 8) = v2181;
                            i32(v2162) = v2183;
                        }
                        i32(v2179 + 8) = i32(v2145 + 0xC);
                        i32(v2145 + 0xC) = v2179;
                        v2161 = call(f_003036A0, 0x2F5D28, v2145, v2179);
                    }
                    if (v2161 == 0 && i32(v2145) != 0) call(f_00331DF0, 0x2F5D4C, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v2163);
                    i32(v2151 + 4) = v2161;
                    i32(v2161 + 4) = 0x420B98 /* "Aspect constant" */;
                    int32_t v2206 = i32(frame.sp + 0x178);
                    int32_t v2211 = i32(self + 0x84);
                    i32(v2161 + 8) = v2206;
                    i32(v2161 + 0xC) = 0x420B90;
                    i32(v2161) = 0x420D10;
                    f32(v2161 + 0x14) = 5.0f;
                    f32(v2161 + 0x18) = 0.01f;
                    i32(v2161 + 0x10) = 0;
                    if (v2211 >= 0x20) {
                        call(f_00331DF0, 0x2F5DB8, 0x420898 /* "particle: increase MAX_IFACE_ITEMS (%d)" */, 0xB91, v2206, v2211);
                        v2211 = i32(self + 0x84);
                    }
                    int32_t v2221 = i32(0x3D94CC);
                    int32_t v2222 = v69 + v2211 * 4;
                    int32_t v2224 = 0;
                    int32_t v2226 = 0;
                    int32_t v2227 = call(f_003036B0, 0x2F5DE0, v2221, 0xB8);
                    int32_t v2233 = 0x7FFFFFFF;
                    int32_t v2234 = v2221 + 8;
                    if (i32(v2221 + 8) != 0) {
                        for (;;) {
                            int32_t v2235 = i32(v2234);
                            int32_t v2236 = i32(v2235 + 4);
                            if (v2236 < v2227) {
                                v2240 = i32(v2235 + 8);
                            } else {
                                v2240 = i32(v2235 + 8);
                                if (v2236 < v2233) {
                                    v2226 = v2234;
                                    v2233 = v2236;
                                }
                            }
                            v2234 = v2235 + 8;
                            if (v2240 == 0) {
                                if (v2226 == 0) break;
                                int32_t v2242 = i32(v2226);
                                int32_t v2244 = i32(v2242 + 8);
                                int32_t v2246 = call(f_00303570, 0x2F5E44, v2221, v2242, v2227);
                                if (v2246 == 0) {
                                    i32(v2226) = v2244;
                                } else {
                                    i32(v2246 + 8) = v2244;
                                    i32(v2226) = v2246;
                                }
                                i32(v2242 + 8) = i32(v2221 + 0xC);
                                i32(v2221 + 0xC) = v2242;
                                v2224 = call(f_003036A0, 0x2F5E6C, v2221, v2242);
                                break;
                            }
                        }
                    }
                    if (v2224 == 0 && i32(v2221) != 0) call(f_00331DF0, 0x2F5E90, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v2227, 0x420000 /* "Allocated:" */);
                    i32(v2224) = 0x420CC0;
                    int32_t v2269 = v2224 + 0x30;
                    i32(v2224 + 8) = 0;
                    i32(v2224 + 4) = 0x420BD0 /* "NON-SQUARE MENU" */;
                    i32(v2224 + 0xC) = 0x420838;
                    call(f_003A5FD0, 0x2F5ECC, v2269, 0, 0x80);
                    i32(v2224 + 0xB0) = 2;
                    int32_t k = 0;
                    for (;;) {
                        int32_t v2280 = k * 4;
                        ++k;
                        i32(v2269 + v2280) = i32(v2280 + i32(frame.sp + 0x104));
                        if (k >= 2) {
                            i32(v2224 + 0xB4) = 0;
                            call(f_00301BF0, 0x2F5F10, v2224);
                            int32_t v2289 = i32(self + 0x84);
                            i32(v2222) = v2224;
                            i32(self + 0x84) = v2289 + 1;
                            return ret(v2289 + 1);
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(002F3060, kDiffNoResult)

// StdDrawerInit
static void decomp_002F5F50(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v35;
    Num r37;
    int32_t v69;
    int32_t v71;
    int32_t v75;
    int32_t v77;
    int32_t v18;
    int32_t v20;
    int32_t v28;
    int32_t v30;
    Num r63;
    i32(self) = 0x420FC8;
    v18 = i32(b + 0xC);
    v20 = i32(b + 0x10);
    f32(self + 8) = f32(b + 8);
    i32(self + 0x40) = 0x421260;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v18;
    i32(self + 0x88) = 0x421248;
    i32(self + 4) = v20;
    v28 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v28;
    v30 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v30;
    v35 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    r37 = f32(b + 0x34);
    i32(self + 0x3C) = i32(b + 0x70);
    f32(self + 0x30) = r37;
    i32(self + 0x34) = v35;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    r63 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r63;
    i32(self + 0x84) = call(f_00355290, 0x2F60D0, d, 0);
    i32(self + 0x8C) = d;
    v69 = i32(b);
    i32(self + 0x90) = 0;
    i32(self + 0x94) = 0;
    v71 = call(f_0012E7D0, 0x2F60F4, v69 * 0x20, 0x420C90 /* "particle tab" */);
    v75 = v69 - 1;
    if (v69 != 0) {
        v77 = ~v75 & 3;
        if (v77 != 0) {
            if (v77 < 3) v75 = (1 >= v77 ? v69 - 2 : v75) - 1;
            --v75;
            if (v75 == -1) {
                i32(self + 0x9C) = v69;
                goto L2F6158;
            }
        }
        for (;;) {
            v75 -= 4;
            if (v75 == -1) break;
        }
    }
    i32(self + 0x9C) = v69;
L2F6158:
    i32(self + 0x94) = v71;
    i32(self + 0x98) = 0;
    return ret(self);
}
DECOMP_PORT(002F5F50, 0)

// SmokeDrawerInit
static void decomp_002F6180(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v35;
    Num r37;
    int32_t v71;
    int32_t v75;
    int32_t v79;
    int32_t v81;
    int32_t v18;
    int32_t v20;
    int32_t v28;
    int32_t v30;
    Num r63;
    i32(self) = 0x420F88;
    v18 = i32(b + 0xC);
    v20 = i32(b + 0x10);
    f32(self + 8) = f32(b + 8);
    i32(self + 0x40) = 0x421260;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v18;
    i32(self + 0x88) = 0x421200;
    i32(self + 4) = v20;
    v28 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v28;
    v30 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v30;
    v35 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    r37 = f32(b + 0x34);
    i32(self + 0x3C) = i32(b + 0x70);
    f32(self + 0x30) = r37;
    i32(self + 0x34) = v35;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    r63 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r63;
    i32(self + 0x84) = call(f_00355290, 0x2F6300, d, 0);
    i32(self + 0x9C) = 0;
    i32(self + 0x90) = 0;
    i32(self + 0x94) = 0;
    i32(self + 0x98) = 0;
    v71 = i32(b);
    f32(self + 0x8C) = f32(b + 0x14);
    i32(self + 0xA0) = d;
    i32(self + 0xA4) = 0;
    i32(self + 0xA8) = 0;
    v75 = call(f_0012E7D0, 0x2F6344, v71 * 0x28, 0x420C90 /* "particle tab" */);
    v79 = v71 - 1;
    if (v71 != 0) {
        v81 = ~v79 & 3;
        if (v81 != 0) {
            if (v81 < 3) v79 = (1 >= v81 ? v71 - 2 : v79) - 1;
            --v79;
            if (v79 == -1) {
                i32(self + 0xB0) = v71;
                goto L2F63A8;
            }
        }
        for (;;) {
            v79 -= 4;
            if (v79 == -1) break;
        }
    }
    i32(self + 0xB0) = v71;
L2F63A8:
    i32(self + 0xA8) = v75;
    i32(self + 0xAC) = 0;
    return ret(self);
}
DECOMP_PORT(002F6180, 0)

// AnimatedDrawerInit
static void decomp_002F63D0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v35;
    Num r68;
    Num r37;
    int32_t v70;
    Num r71;
    int32_t v74;
    int32_t v78;
    int32_t v18;
    int32_t v82;
    int32_t v20;
    int32_t v84;
    int32_t v28;
    int32_t v30;
    Num r63;
    i32(self) = 0x420F48;
    v18 = i32(b + 0xC);
    v20 = i32(b + 0x10);
    f32(self + 8) = f32(b + 8);
    i32(self + 0x40) = 0x421260;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v18;
    i32(self + 0x88) = 0x421218;
    i32(self + 4) = v20;
    v28 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v28;
    v30 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v30;
    v35 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    r37 = f32(b + 0x34);
    i32(self + 0x3C) = i32(b + 0x70);
    f32(self + 0x30) = r37;
    i32(self + 0x34) = v35;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    r63 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r63;
    i32(self + 0x84) = call(f_00355290, 0x2F6550, d, 0);
    r68 = f32(b + 0x68);
    v70 = i32(b + 0x6C);
    r71 = f32(b + 4);
    i32(self + 0x90) = v70;
    i32(self + 0x94) = d;
    v74 = i32(b);
    i32(self + 0x9C) = 0;
    f32(self + 0x8C) = to_float(v70) * r68 / r71;
    i32(self + 0x98) = 0;
    v78 = call(f_0012E7D0, 0x2F659C, v74 * 0x20, 0x420C90 /* "particle tab" */);
    v82 = v74 - 1;
    if (v74 != 0) {
        v84 = ~v82 & 3;
        if (v84 != 0) {
            if (v84 < 3) v82 = (1 >= v84 ? v74 - 2 : v82) - 1;
            --v82;
            if (v82 == -1) {
                i32(self + 0xA4) = v74;
                goto L2F6600;
            }
        }
        for (;;) {
            v82 -= 4;
            if (v82 == -1) break;
        }
    }
    i32(self + 0xA4) = v74;
L2F6600:
    i32(self + 0x9C) = v78;
    i32(self + 0xA0) = 0;
    return ret(self);
}
DECOMP_PORT(002F63D0, 0)

// BlurredDrawerInit
static void decomp_002F6628(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v34;
    Num r66;
    int32_t v36;
    int32_t v90;
    int32_t v38;
    Num r40;
    int32_t v74;
    int32_t v84;
    Num r23;
    int32_t v24;
    int32_t v26;
    int32_t v88;
    i32(self) = 0x420F08;
    i32(self + 0x40) = 0x421260;
    r23 = f32(b + 8);
    v24 = i32(b + 0xC);
    v26 = i32(b + 0x10);
    i32(self + 0x88) = 0x4211E8;
    i32(self + 4) = v26;
    f32(self + 8) = r23;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v24;
    v34 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v34;
    v36 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v36;
    v38 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    r40 = f32(b + 0x34);
    i32(self + 0x3C) = i32(b + 0x70);
    f32(self + 0x30) = r40;
    i32(self + 0x34) = v38;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    r66 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r66;
    i32(self + 0x84) = call(f_00355290, 0x2F67B4, d, 0);
    v74 = i32(b);
    f32(self + 0x8C) = 1.0f;
    f32(self + 0x9C) = 1.0f;
    f32(self + 0xAC) = 1.0f;
    i32(self + 0x90) = 0;
    i32(self + 0x94) = 0;
    i32(self + 0x98) = 0;
    i32(self + 0xA0) = 0;
    i32(self + 0xA4) = 0;
    i32(self + 0xA8) = 0;
    i32(self + 0xB0) = 0;
    i32(self + 0xB8) = 0;
    i32(self + 0xB4) = 0;
    f32(self + 0xC0) = 1.0f;
    f32(self + 0xD0) = 1.0f;
    f32(self + 0xE0) = 1.0f;
    i32(self + 0xC4) = 0;
    i32(self + 0xC8) = 0;
    i32(self + 0xCC) = 0;
    i32(self + 0xD4) = 0;
    i32(self + 0xD8) = 0;
    i32(self + 0xDC) = 0;
    i32(self + 0xE4) = 0;
    i32(self + 0xEC) = 0;
    i32(self + 0xE8) = 0;
    f32(self + 0xF4) = 1.0f;
    f32(self + 0x104) = 1.0f;
    i32(self + 0xF8) = 0;
    i32(self + 0xFC) = 0;
    i32(self + 0x100) = 0;
    i32(self + 0x108) = 0;
    i32(self + 0x10C) = 0;
    i32(self + 0x110) = 0;
    i32(self + 0xBC) = 0;
    i32(self + 0xF0) = 0;
    f32(self + 0x114) = 1.0f;
    i32(self + 0x118) = 0;
    i32(self + 0x120) = 0;
    i32(self + 0x11C) = 0;
    f32(self + 0x128) = 1.0f;
    f32(self + 0x148) = 1.0f;
    i32(self + 0x12C) = 0;
    i32(self + 0x130) = 0;
    i32(self + 0x134) = 0;
    f32(self + 0x138) = 1.0f;
    i32(self + 0x13C) = 0;
    i32(self + 0x140) = 0;
    i32(self + 0x144) = 0;
    i32(self + 0x14C) = 0;
    i32(self + 0x154) = 0;
    i32(self + 0x150) = 0;
    i32(self + 0x124) = 0;
    i32(self + 0x158) = 0;
    f32(self + 0x15C) = f32(b + 0x74);
    i32(self + 0x160) = d;
    i32(self + 0x164) = 0;
    i32(self + 0x168) = 0;
    v84 = call(f_0012E7D0, 0x2F68D4, v74 * 0x20, 0x420C90 /* "particle tab" */);
    v88 = v74 - 1;
    if (v74 != 0) {
        v90 = ~v88 & 3;
        if (v90 != 0) {
            if (v90 < 3) v88 = (1 >= v90 ? v74 - 2 : v88) - 1;
            --v88;
            if (v88 == -1) {
                i32(self + 0x170) = v74;
                goto L2F6940;
            }
        }
        for (;;) {
            v88 -= 4;
            if (v88 == -1) break;
        }
    }
    i32(self + 0x170) = v74;
L2F6940:
    i32(self + 0x168) = v84;
    i32(self + 0x16C) = 0;
    return ret(self);
}
DECOMP_PORT(002F6628, 0)

// NonsquareDrawerInit
static void decomp_002F6970(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v64;
    int32_t v35;
    Num r67;
    Num r37;
    Num r69;
    int32_t v72;
    int32_t v75;
    int32_t v79;
    int32_t v81;
    int32_t v18;
    int32_t v20;
    int32_t v28;
    int32_t v30;
    Num r63;
    i32(self) = 0x420EC8;
    v18 = i32(b + 0xC);
    v20 = i32(b + 0x10);
    f32(self + 8) = f32(b + 8);
    i32(self + 0x40) = 0x421260;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v18;
    i32(self + 0x88) = 0x4211D0;
    i32(self + 4) = v20;
    v28 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v28;
    v30 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v30;
    v35 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    r37 = f32(b + 0x34);
    i32(self + 0x3C) = i32(b + 0x70);
    f32(self + 0x30) = r37;
    i32(self + 0x34) = v35;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    r63 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r63;
    v64 = call(f_00355290, 0x2F6AF0, d, 0);
    r67 = f32(b + 4);
    r69 = f32(b + 0x78);
    i32(self + 0x84) = v64;
    i32(self + 0x94) = d;
    v72 = i32(b);
    i32(self + 0x9C) = 0;
    f32(self + 0x8C) = r69 / r67;
    f32(self + 0x90) = f32(b + 0x7C);
    i32(self + 0x98) = 0;
    v75 = call(f_0012E7D0, 0x2F6B2C, v72 * 0x20, 0x420C90 /* "particle tab" */);
    v79 = v72 - 1;
    if (v72 != 0) {
        v81 = ~v79 & 3;
        if (v81 != 0) {
            if (v81 < 3) v79 = (1 >= v81 ? v72 - 2 : v79) - 1;
            --v79;
            if (v79 == -1) {
                i32(self + 0xA4) = v72;
                goto L2F6B90;
            }
        }
        for (;;) {
            v79 -= 4;
            if (v79 == -1) break;
        }
    }
    i32(self + 0xA4) = v72;
L2F6B90:
    i32(self + 0x9C) = v75;
    i32(self + 0xA0) = 0;
    return ret(self);
}
DECOMP_PORT(002F6970, 0)

// StdDrawerInit2
static void decomp_002F6BB8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v35;
    Num r37;
    int32_t v69;
    int32_t v74;
    int32_t v78;
    int32_t v80;
    int32_t v18;
    int32_t v20;
    int32_t v28;
    int32_t v30;
    Num r63;
    i32(self) = 0x420E88;
    v18 = i32(b + 0xC);
    v20 = i32(b + 0x10);
    f32(self + 8) = f32(b + 8);
    i32(self + 0x40) = 0x421260;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v18;
    i32(self + 0x88) = 0x421248;
    i32(self + 4) = v20;
    v28 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v28;
    v30 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v30;
    v35 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    r37 = f32(b + 0x34);
    i32(self + 0x3C) = i32(b + 0x70);
    f32(self + 0x30) = r37;
    i32(self + 0x34) = v35;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    r63 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r63;
    i32(self + 0x84) = call(f_00355290, 0x2F6D38, d, 0);
    i32(self + 0x8C) = d;
    v69 = i32(b);
    i32(self + 0x90) = 0;
    i32(self + 0x94) = 0;
    v74 = call(f_0012E7D0, 0x2F6D64, v69 * 0x24, 0x420C90 /* "particle tab" */);
    v78 = v69 - 1;
    if (v69 != 0) {
        v80 = ~v78 & 3;
        if (v80 != 0) {
            if (v80 < 3) v78 = (1 >= v80 ? v69 - 2 : v78) - 1;
            --v78;
            if (v78 == -1) {
                i32(self + 0x9C) = v69;
                goto L2F6DC8;
            }
        }
        for (;;) {
            v78 -= 4;
            if (v78 == -1) break;
        }
    }
    i32(self + 0x9C) = v69;
L2F6DC8:
    i32(self + 0x94) = v74;
    i32(self + 0x98) = 0;
    return ret(self);
}
DECOMP_PORT(002F6BB8, 0)

// BlurredDrawerInit2
static void decomp_002F6DF0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v34;
    Num r66;
    int32_t v36;
    int32_t v38;
    Num r40;
    int32_t v74;
    int32_t v87;
    Num r23;
    int32_t v24;
    int32_t v26;
    int32_t v91;
    int32_t v93;
    i32(self) = 0x420E48;
    i32(self + 0x40) = 0x421260;
    r23 = f32(b + 8);
    v24 = i32(b + 0xC);
    v26 = i32(b + 0x10);
    i32(self + 0x88) = 0x4211E8;
    i32(self + 4) = v26;
    f32(self + 8) = r23;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v24;
    v34 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v34;
    v36 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v36;
    v38 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    r40 = f32(b + 0x34);
    i32(self + 0x3C) = i32(b + 0x70);
    f32(self + 0x30) = r40;
    i32(self + 0x34) = v38;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    r66 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r66;
    i32(self + 0x84) = call(f_00355290, 0x2F6F7C, d, 0);
    v74 = i32(b);
    f32(self + 0x8C) = 1.0f;
    f32(self + 0x9C) = 1.0f;
    f32(self + 0xAC) = 1.0f;
    i32(self + 0x90) = 0;
    i32(self + 0x94) = 0;
    i32(self + 0x98) = 0;
    i32(self + 0xA0) = 0;
    i32(self + 0xA4) = 0;
    i32(self + 0xA8) = 0;
    i32(self + 0xB0) = 0;
    i32(self + 0xB8) = 0;
    i32(self + 0xB4) = 0;
    f32(self + 0xC0) = 1.0f;
    f32(self + 0xD0) = 1.0f;
    f32(self + 0xE0) = 1.0f;
    i32(self + 0xC4) = 0;
    i32(self + 0xC8) = 0;
    i32(self + 0xCC) = 0;
    i32(self + 0xD4) = 0;
    i32(self + 0xD8) = 0;
    i32(self + 0xDC) = 0;
    i32(self + 0xE4) = 0;
    i32(self + 0xEC) = 0;
    i32(self + 0xE8) = 0;
    f32(self + 0xF4) = 1.0f;
    f32(self + 0x104) = 1.0f;
    i32(self + 0xF8) = 0;
    i32(self + 0xFC) = 0;
    i32(self + 0x100) = 0;
    i32(self + 0x108) = 0;
    i32(self + 0x10C) = 0;
    i32(self + 0x110) = 0;
    i32(self + 0xBC) = 0;
    i32(self + 0xF0) = 0;
    f32(self + 0x114) = 1.0f;
    i32(self + 0x118) = 0;
    i32(self + 0x120) = 0;
    i32(self + 0x11C) = 0;
    f32(self + 0x128) = 1.0f;
    f32(self + 0x148) = 1.0f;
    i32(self + 0x12C) = 0;
    i32(self + 0x130) = 0;
    i32(self + 0x134) = 0;
    f32(self + 0x138) = 1.0f;
    i32(self + 0x13C) = 0;
    i32(self + 0x140) = 0;
    i32(self + 0x144) = 0;
    i32(self + 0x14C) = 0;
    i32(self + 0x154) = 0;
    i32(self + 0x150) = 0;
    i32(self + 0x124) = 0;
    i32(self + 0x158) = 0;
    f32(self + 0x15C) = f32(b + 0x74);
    i32(self + 0x160) = d;
    i32(self + 0x164) = 0;
    i32(self + 0x168) = 0;
    v87 = call(f_0012E7D0, 0x2F70A4, v74 * 0x24, 0x420C90 /* "particle tab" */);
    v91 = v74 - 1;
    if (v74 != 0) {
        v93 = ~v91 & 3;
        if (v93 != 0) {
            if (v93 < 3) v91 = (1 >= v93 ? v74 - 2 : v91) - 1;
            --v91;
            if (v91 == -1) {
                i32(self + 0x170) = v74;
                goto L2F7110;
            }
        }
        for (;;) {
            v91 -= 4;
            if (v91 == -1) break;
        }
    }
    i32(self + 0x170) = v74;
L2F7110:
    i32(self + 0x168) = v87;
    i32(self + 0x16C) = 0;
    return ret(self);
}
DECOMP_PORT(002F6DF0, 0)

// DustDrawerInit
static void decomp_002F7140(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v35;
    Num r37;
    int32_t v70;
    int32_t v75;
    int32_t v79;
    int32_t v81;
    int32_t v18;
    int32_t v20;
    int32_t v28;
    int32_t v30;
    Num r63;
    i32(self) = 0x420E08;
    v18 = i32(b + 0xC);
    v20 = i32(b + 0x10);
    f32(self + 8) = f32(b + 8);
    i32(self + 0x40) = 0x421260;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v18;
    i32(self + 0x88) = 0x421230;
    i32(self + 4) = v20;
    v28 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v28;
    v30 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v30;
    v35 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    r37 = f32(b + 0x34);
    i32(self + 0x3C) = i32(b + 0x70);
    f32(self + 0x30) = r37;
    i32(self + 0x34) = v35;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    r63 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r63;
    i32(self + 0x84) = call(f_00355290, 0x2F72C0, d, 0);
    v70 = i32(b);
    f32(self + 0x8C) = f32(b + 0x14);
    i32(self + 0x90) = d;
    i32(self + 0x94) = 0;
    i32(self + 0x98) = 0;
    v75 = call(f_0012E7D0, 0x2F72F4, v70 * 0x28, 0x420C90 /* "particle tab" */);
    v79 = v70 - 1;
    if (v70 != 0) {
        v81 = ~v79 & 3;
        if (v81 != 0) {
            if (v81 < 3) v79 = (1 >= v81 ? v70 - 2 : v79) - 1;
            --v79;
            if (v79 == -1) {
                i32(self + 0xA0) = v70;
                goto L2F7358;
            }
        }
        for (;;) {
            v79 -= 4;
            if (v79 == -1) break;
        }
    }
    i32(self + 0xA0) = v70;
L2F7358:
    i32(self + 0x98) = v75;
    i32(self + 0x9C) = 0;
    return ret(self);
}
DECOMP_PORT(002F7140, 0)

// StdDrawerInit3
static void decomp_002F7380(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v64;
    int32_t v66;
    int32_t v37;
    int32_t v70;
    int32_t v39;
    Num r40;
    Num r41;
    int32_t v72;
    int32_t v18;
    int32_t v20;
    Num r58;
    int32_t v27;
    int32_t v30;
    i32(self) = 0x420DC8;
    v18 = i32(b + 0xC);
    v20 = i32(b + 0x10);
    f32(self + 8) = f32(b + 8);
    i32(self + 0x40) = 0x421260;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v18;
    i32(self + 0x84) = 0x421248;
    i32(self + 4) = v20;
    v27 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v27;
    v30 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v30;
    f32(self + 0x2C) = f32(b + 0x30);
    v37 = i32(b + 0x6C);
    v39 = i32(b + 0x70);
    f32(self + 0x30) = f32(b + 0x34);
    i32(self + 0x3C) = v39;
    r40 = f32(b + 4);
    i32(self + 0x34) = v37;
    r41 = 1.0f / r40;
    f32(self + 0x44) = r40;
    f32(self + 0x48) = r41;
    f32(self + 0x4C) = f32(b + 0x38) * 9.81f;
    f32(self + 0x50) = f32(b + 0x40);
    f32(self + 0x54) = f32(b + 0x3C);
    f32(self + 0x58) = f32(b + 0x44);
    f32(self + 0x5C) = f32(b + 0x50);
    f32(self + 0x60) = f32(b + 0x54);
    f32(self + 0x64) = f32(b + 0x58) * r41;
    f32(self + 0x68) = f32(b + 0x5C);
    f32(self + 0x6C) = f32(b + 0x48) * r41;
    f32(self + 0x70) = f32(b + 0x4C);
    f32(self + 0x74) = f32(b + 0x48) / f32(b + 4);
    r58 = f32(b + 0x4C);
    i32(self + 0x7C) = 0;
    f32(self + 0x78) = r58;
    i32(self + 0x80) = call(f_00355290, 0x2F74EC, d, 0);
    i32(self + 0x88) = d;
    v64 = i32(b);
    i32(self + 0x8C) = 0;
    i32(self + 0x90) = 0;
    v66 = call(f_0012E7D0, 0x2F7510, v64 * 0x20, 0x420C90 /* "particle tab" */);
    v70 = v64 - 1;
    if (v64 != 0) {
        v72 = ~v70 & 3;
        if (v72 != 0) {
            if (v72 < 3) v70 = (1 >= v72 ? v64 - 2 : v70) - 1;
            --v70;
            if (v70 == -1) {
                i32(self + 0x98) = v64;
                goto L2F7578;
            }
        }
        for (;;) {
            v70 -= 4;
            if (v70 == -1) break;
        }
    }
    i32(self + 0x98) = v64;
L2F7578:
    i32(self + 0x90) = v66;
    i32(self + 0x94) = 0;
    return ret(self);
}
DECOMP_PORT(002F7380, 0)

// StdDrawerInit4
static void decomp_002F75A0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v35;
    Num r37;
    int32_t v69;
    int32_t v74;
    int32_t v78;
    int32_t v80;
    int32_t v18;
    int32_t v20;
    int32_t v28;
    int32_t v30;
    Num r63;
    i32(self) = 0x420D88;
    v18 = i32(b + 0xC);
    v20 = i32(b + 0x10);
    f32(self + 8) = f32(b + 8);
    i32(self + 0x40) = 0x421260;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v18;
    i32(self + 0x88) = 0x421248;
    i32(self + 4) = v20;
    v28 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v28;
    v30 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v30;
    v35 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    r37 = f32(b + 0x34);
    i32(self + 0x3C) = i32(b + 0x70);
    f32(self + 0x30) = r37;
    i32(self + 0x34) = v35;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    r63 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r63;
    i32(self + 0x84) = call(f_00355290, 0x2F7720, d, 0);
    i32(self + 0x8C) = d;
    v69 = i32(b);
    i32(self + 0x90) = 0;
    i32(self + 0x94) = 0;
    v74 = call(f_0012E7D0, 0x2F774C, v69 * 0x28, 0x420C90 /* "particle tab" */);
    v78 = v69 - 1;
    if (v69 != 0) {
        v80 = ~v78 & 3;
        if (v80 != 0) {
            if (v80 < 3) v78 = (1 >= v80 ? v69 - 2 : v78) - 1;
            --v78;
            if (v78 == -1) {
                i32(self + 0x9C) = v69;
                goto L2F77B0;
            }
        }
        for (;;) {
            v78 -= 4;
            if (v78 == -1) break;
        }
    }
    i32(self + 0x9C) = v69;
L2F77B0:
    i32(self + 0x94) = v74;
    i32(self + 0x98) = 0;
    return ret(self);
}
DECOMP_PORT(002F75A0, 0)

// SmokeDrawerInit2
static void decomp_002F77D8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v35;
    Num r37;
    int32_t v71;
    int32_t v75;
    int32_t v79;
    int32_t v81;
    int32_t v18;
    int32_t v20;
    int32_t v28;
    int32_t v30;
    Num r63;
    i32(self) = 0x421128;
    v18 = i32(b + 0xC);
    v20 = i32(b + 0x10);
    f32(self + 8) = f32(b + 8);
    i32(self + 0x40) = 0x421260;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v18;
    i32(self + 0x88) = 0x421200;
    i32(self + 4) = v20;
    v28 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v28;
    v30 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v30;
    v35 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    r37 = f32(b + 0x34);
    i32(self + 0x3C) = i32(b + 0x70);
    f32(self + 0x30) = r37;
    i32(self + 0x34) = v35;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    r63 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r63;
    i32(self + 0x84) = call(f_00355290, 0x2F7958, d, 0);
    i32(self + 0x9C) = 0;
    i32(self + 0x90) = 0;
    i32(self + 0x94) = 0;
    i32(self + 0x98) = 0;
    v71 = i32(b);
    f32(self + 0x8C) = f32(b + 0x14);
    i32(self + 0xA0) = d;
    i32(self + 0xA4) = 0;
    i32(self + 0xA8) = 0;
    v75 = call(f_0012E7D0, 0x2F799C, v71 * 0x2C, 0x420C90 /* "particle tab" */);
    v79 = v71 - 1;
    if (v71 != 0) {
        v81 = ~v79 & 3;
        if (v81 != 0) {
            if (v81 < 3) v79 = (1 >= v81 ? v71 - 2 : v79) - 1;
            --v79;
            if (v79 == -1) {
                i32(self + 0xB0) = v71;
                goto L2F7A00;
            }
        }
        for (;;) {
            v79 -= 4;
            if (v79 == -1) break;
        }
    }
    i32(self + 0xB0) = v71;
L2F7A00:
    i32(self + 0xA8) = v75;
    i32(self + 0xAC) = 0;
    return ret(self);
}
DECOMP_PORT(002F77D8, kDiffNoResult)

// SmokeCloudParticlesDestroy
static void decomp_002F7A28(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x421128;
    int32_t v10 = i32(self + 0xA8);
    if (v10 != 0) call(f_0012DC38, 0x2F7A60, v10);
    i32(self + 0xA8) = 0;
    call(f_00351320, 0x2F7A70, i32(self + 0x84));
    i32(self + 0x84) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002F7A28, 0)

// AnimatedDrawerInit2
static void decomp_002F7A98(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v35;
    Num r68;
    Num r37;
    int32_t v70;
    Num r72;
    int32_t v75;
    int32_t v81;
    int32_t v18;
    int32_t v20;
    int32_t v85;
    int32_t v87;
    int32_t v28;
    int32_t v30;
    Num r63;
    i32(self) = 0x4210A8;
    v18 = i32(b + 0xC);
    v20 = i32(b + 0x10);
    f32(self + 8) = f32(b + 8);
    i32(self + 0x40) = 0x421260;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v18;
    i32(self + 0x88) = 0x421218;
    i32(self + 4) = v20;
    v28 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v28;
    v30 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v30;
    v35 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    r37 = f32(b + 0x34);
    i32(self + 0x3C) = i32(b + 0x70);
    f32(self + 0x30) = r37;
    i32(self + 0x34) = v35;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    r63 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r63;
    i32(self + 0x84) = call(f_00355290, 0x2F7C18, d, 0);
    r68 = f32(b + 0x68);
    v70 = i32(b + 0x6C);
    r72 = f32(b + 4);
    i32(self + 0x90) = v70;
    i32(self + 0x94) = d;
    v75 = i32(b);
    i32(self + 0x9C) = 0;
    f32(self + 0x8C) = to_float(v70) * r68 / r72;
    i32(self + 0x98) = 0;
    v81 = call(f_0012E7D0, 0x2F7C6C, v75 * 0x2C, 0x420C90 /* "particle tab" */);
    v85 = v75 - 1;
    if (v75 != 0) {
        v87 = ~v85 & 3;
        if (v87 != 0) {
            if (v87 < 3) v85 = (1 >= v87 ? v75 - 2 : v85) - 1;
            --v85;
            if (v85 == -1) {
                i32(self + 0xA4) = v75;
                goto L2F7CD0;
            }
        }
        for (;;) {
            v85 -= 4;
            if (v85 == -1) break;
        }
    }
    i32(self + 0xA4) = v75;
L2F7CD0:
    i32(self + 0x9C) = v81;
    i32(self + 0xA0) = 0;
    return ret(self);
}
DECOMP_PORT(002F7A98, kDiffNoResult)

// FireParticlesDestroy
static void decomp_002F7CF8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4210A8;
    int32_t v10 = i32(self + 0x9C);
    if (v10 != 0) call(f_0012DC38, 0x2F7D30, v10);
    i32(self + 0x9C) = 0;
    call(f_00351320, 0x2F7D40, i32(self + 0x84));
    i32(self + 0x84) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002F7CF8, 0)

// RotatingParticlesDestroy
static void decomp_002F7D68(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    particle_system::methods(self) = 0x420D88;
    int32_t v10 = particle_system::particles(self);
    if (v10 != 0) call(f_0012DC38, 0x2F7DA0, v10);
    particle_system::particles(self) = 0;
    call(f_00351320, 0x2F7DB0, particle_system::texture(self));
    particle_system::texture(self) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002F7D68, 0)

// RotatingParticlesDraw
static void decomp_002F7DD8(void) {
    const int32_t self = arg(0);
    return tail(f_002F2268, particle_system::particles(self), particle_system::count(self), self + 0x78, Num(particle_system::time(self)));
}
DECOMP_PORT(002F7DD8, 0)

// RotatingParticlesSetSettings
static void decomp_002F7DF0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != particle_system::room(self)) {
        call_at(i32(particle_system::methods(self) + 0x38), 0x2F7E2C, self, b);
        call_at(i32(particle_system::methods(self) + 0x34), 0x2F7E40, self, i32(b));
    }
    call(f_00351320, 0x2F7E48, particle_system::texture(self));
    Num r32 = f32(b + 8);
    particle_system::texture(self) = -1;
    particle_system::bursts_per_step(self) = r32;
    int32_t v35 = i32(b + 0xC);
    particle_system::burst_due(self) = 0.0f;
    particle_system::per_burst(self) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    int32_t v45 = i32(b + 0x6C);
    particle_system::rise(self) = f32(b + 0x30);
    int32_t v46 = i32(b + 0x70);
    Num r47 = f32(b + 0x34);
    i32(self + 0x34) = v45;
    particle_system::turn_chance(self) = r47;
    i32(self + 0x3C) = v46;
    particle_system::lifetime(self) = f32(b + 4);
    particle_system::fall(self) = f32(b + 0x38) * 9.81f;
    particle_system::drift(self) = f32(b + 0x40);
    particle_system::drag(self) = f32(b + 0x3C);
    particle_system::wind(self) = f32(b + 0x44);
    particle_system::alpha_change(self) = f32(b + 0x50) / f32(b + 4);
    particle_system::alpha_first(self) = f32(b + 0x54);
    particle_system::bright_change(self) = f32(b + 0x58) / f32(b + 4);
    particle_system::bright_first(self) = f32(b + 0x5C);
    particle_system::size_change(self) = f32(b + 0x48) / f32(b + 4);
    particle_system::size_first(self) = f32(b + 0x4C);
    particle_system::turn_change(self) = f32(b + 0x60) / f32(b + 4);
    particle_system::turn_first(self) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    Num r74 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r74;
    int32_t v75 = call(f_00355290, 0x2F7F7C, i32(self + 0x8C), 0);
    particle_system::texture(self) = v75;
    return ret(v75);
}
DECOMP_PORT(002F7DF0, 0)

// FadingParticlesDestroy
static void decomp_002F7F98(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    particle_system::methods(self) = 0x420DC8;
    int32_t v10 = i32(self + 0x90);
    if (v10 != 0) call(f_0012DC38, 0x2F7FD0, v10);
    particle_system::time(self) = 0.0f;
    call(f_00351320, 0x2F7FE0, i32(self + 0x80));
    i32(self + 0x80) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002F7F98, 0)

// SparksDrawStretched
static void decomp_002F8008(void) {
    Frame frame(0xC0);
    int32_t v116 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v11 = self;
    if (b > 0) {
        Num r22 = call_f(f_0034F4A8, 0x2F804C, Num(f32(c + 8)));
        call(f_0034F760, 0x2F8054);
        call(f_0034DFE0, 0x2F805C, 8);
        call(f_0034F8D0, 0x2F8064, i32(c + 0xC));
        if (call(f_00363F48, 0x2F806C, b) != 0) {
            int32_t v39 = 0;
            int32_t v40 = call(f_0034FC68, 0x2F807C);
            uint64_t v44 = u64(v40 + 8);
            uint64_t v45 = u64(v40 + 0x10);
            uint64_t v46 = u64(v40 + 0x18);
            u64(frame.sp) = u64(v40);
            u64(frame.sp + 8) = v44;
            u64(frame.sp + 0x10) = v45;
            u64(frame.sp + 0x18) = v46;
            uint64_t v48 = u64(v40 + 0x28);
            u64(frame.sp + 0x20) = u64(v40 + 0x20);
            u64(frame.sp + 0x28) = v48;
            if (b > 0) {
                for (;;) {
                    Num r54 = f32(c);
                    Num r55 = f32(v11) - f32(frame.sp + 0x24);
                    Num r56 = f32(v11 + 4);
                    Num r57 = f32(v11 + 0x18);
                    Num r58 = f32(v11 + 8);
                    f32(frame.sp + 0x30) = r55;
                    Num r62 = f32(c + 4);
                    Num r64 = r56 - f32(frame.sp + 0x28);
                    f32(frame.sp + 0x34) = r64;
                    Num r70 = ((x0 - r57) * r54 + r62) * 0.5f;
                    Num r71 = r58 - f32(frame.sp + 0x2C);
                    f32(frame.sp + 0x38) = r71;
                    Num r76 = r55 * f32(frame.sp + 0x18) + r64 * f32(frame.sp + 0x1C) + r71 * f32(frame.sp + 0x20);
                    if (0.0f <= r76 && 1.1920929e-07f < r70 && (5.0f < r76 || r70 < 2.5f)) {
                        int32_t v89 = u8(v11 + 0x1E);
                        int32_t v91 = v89 & 0xFC;
                        ++v39;
                        if (call(f_00363DE8, 0x2F8204, words_right(low_halves(v89 | (uint64_t)((int64_t)u8(v11 + 0x1D) << 0x20), v91 | (uint64_t)((int64_t)v91 << 0x20)), 1), u8(v11 + 0x1C), r70, Num(f32(v11)), Num(f32(v11 + 4)), Num(f32(v11 + 8))) == 0) break;
                    } else {
                        ++v39;
                    }
                    v11 += 0x20;
                    if (v39 >= b) break;
                }
            }
            call(f_00363F18, 0x2F8220);
        }
        call(f_0034F888, 0x2F8228);
        call(f_0034F710, 0x2F8230);
        v116 = call(f_0034F4A8, 0x2F8238, r22);
    }
    return ret(v116);
}
DECOMP_PORT(002F8008, 0)

// FadingParticlesDraw
static void decomp_002F8268(void) {
    const int32_t self = arg(0);
    return tail(f_002F8008, i32(self + 0x90), particle_system::particles(self), self + 0x74, Num(f32(self + 0x8C)));
}
DECOMP_PORT(002F8268, 0)

// SparksStepStretched
static void decomp_002F8280(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r129;
    Num r131;
    Num r133;
    int32_t v141;
    int32_t v14;
    int32_t v144;
    int32_t v20;
    int32_t v23;
    int32_t v155;
    int32_t v28;
    int32_t v156;
    Num r41;
    Num r42;
    Num r45;
    Num r54;
    Num r57;
    Num r60;
    int32_t i;
    Num r68;
    Num r72;
    Num r76;
    int32_t v81;
    Num r82;
    Num r83;
    Num r88;
    Num r95;
    Num r102;
    Num r105;
    Num r116;
    Num r119;
    Num r120;
    Num r121;
    Num r122;
    Num r123;
    Num r125;
    Num r127;
    v14 = c;
    v20 = self;
    v23 = b;
    v28 = 0;
    if (0.0f < x1 && 0.0f < f32(d + 0xC)) v28 = 1;
    i32(frame.sp) = 0;
    r41 = f32(d + 0x10);
    r42 = f32(frame.sp);
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    r45 = 1.0f - x1 * r41;
    if (r42 < x1) {
        if (!(r42 < f32(d + 0x14))) {
            r60 = f32(d + 8);
            goto L2F8388;
        }
        call(f_00211460, 0x2F8354, frame.sp);
        r54 = x1 * f32(d + 0x14);
        r57 = f32(frame.sp) * r54;
        f32(frame.sp) = r57;
        r42 = r57;
        f32(frame.sp + 8) = f32(frame.sp + 8) * r54;
        f32(frame.sp + 4) = f32(frame.sp + 4) * r54;
    }
    r60 = f32(d + 8);
L2F8388:
    i = 0;
    f32(frame.sp) = r42 * r45;
    r68 = 0.0f;
    f32(frame.sp + 8) = f32(frame.sp + 8) * r45;
    f32(frame.sp + 4) = (f32(frame.sp + 4) - r60 * x1) * r45;
    if (v14 > 0) {
        r72 = r68;
        for (;;) {
            r76 = x0 - f32(v23 + 0x18);
            if (!(r72 <= r76)) {
                --v14;
            } else {
                if (!(r76 < f32(d))) {
                    --v14;
                } else {
                    v81 = i32(v23 + 0x14);
                    u64(frame.sp + 0x10) = u64(v23 + 0xC);
                    i32(frame.sp + 0x18) = v81;
                    if (v28 == 0) {
                        r105 = f32(d + 4);
                    } else {
                        r82 = f32(d + 0xC);
                        r83 = -r82;
                        r88 = call_f(f_002E8648, 0x2F8438, r83, r82);
                        f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + r88;
                        r95 = call_f(f_002E8648, 0x2F8450, r83, r82);
                        f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + r95;
                        r102 = call_f(f_002E8648, 0x2F8468, r83, r82);
                        f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + r102;
                        r105 = f32(d + 4);
                    }
                    r68 += r76;
                    ++i;
                    r116 = f32(frame.sp) + f32(frame.sp + 0x10) * r45;
                    r119 = f32(frame.sp + 4) + f32(frame.sp + 0x14) * r45;
                    r120 = f32(frame.sp + 8) + f32(frame.sp + 0x18) * r45;
                    r121 = f32(v23);
                    r122 = r76 * r105 - 0.5f;
                    r123 = f32(v23 + 4);
                    r125 = f32(v23 + 8);
                    r127 = f32(d + 0x18);
                    r129 = f32(d + 0x20);
                    r131 = f32(d + 0x1C);
                    r133 = f32(d + 0x24);
                    f32(frame.sp + 0x10) = r116;
                    f32(frame.sp + 0x14) = r119;
                    f32(frame.sp + 0x20) = r121 + r116 * x1;
                    f32(frame.sp + 0x24) = r123 + r119 * x1;
                    f32(frame.sp + 0x18) = r120;
                    f32(frame.sp + 0x28) = r125 + r120 * x1;
                    v141 = i32(frame.sp + 0x28);
                    u64(v20) = u64(frame.sp + 0x20);
                    i32(v20 + 8) = v141;
                    v144 = i32(frame.sp + 0x18);
                    u64(v20 + 0xC) = u64(frame.sp + 0x10);
                    i32(v20 + 0x14) = v144;
                    f32(v20 + 0x18) = f32(v23 + 0x18);
                    v155 = u8(v23 + 0x1C);
                    i8(v20 + 0x1D) = to_int(max(r72, min(r131 + r127 * (r122 * r122), 1.0f)) * 255.0f);
                    i8(v20 + 0x1C) = v155;
                    i8(v20 + 0x1E) = to_int(max(r72, min(r76 * r129 + r133, 1.0f)) * 255.0f);
                    v20 += 0x20;
                    --v14;
                }
            }
            v23 += 0x20;
            if (v14 == 0) break;
        }
    }
    v156 = i;
    if (e != 0 && i > 0) {
        f32(e) = r68 / to_float(i);
        v156 = i;
    }
    return ret(v156);
}
DECOMP_PORT(002F8280, 0)

// FadingParticlesSetSettings
static void decomp_002F8618(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != particle_system::count(self)) {
        call_at(i32(particle_system::methods(self) + 0x38), 0x2F8654, self, b);
        call_at(i32(particle_system::methods(self) + 0x34), 0x2F8668, self, i32(b));
    }
    call(f_00351320, 0x2F8670, i32(self + 0x80));
    Num r32 = f32(b + 8);
    i32(self + 0x80) = -1;
    particle_system::bursts_per_step(self) = r32;
    int32_t v35 = i32(b + 0xC);
    particle_system::burst_due(self) = 0.0f;
    particle_system::per_burst(self) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    particle_system::rise(self) = f32(b + 0x30);
    int32_t v47 = i32(b + 0x6C);
    int32_t v49 = i32(b + 0x70);
    particle_system::turn_chance(self) = f32(b + 0x34);
    i32(self + 0x3C) = v49;
    Num r50 = f32(b + 4);
    i32(self + 0x34) = v47;
    Num r51 = 1.0f / r50;
    particle_system::lifetime(self) = r50;
    particle_system::fall(self) = r51;
    particle_system::drift(self) = f32(b + 0x38) * 9.81f;
    particle_system::drag(self) = f32(b + 0x40);
    particle_system::wind(self) = f32(b + 0x3C);
    particle_system::alpha_change(self) = f32(b + 0x44);
    particle_system::alpha_first(self) = f32(b + 0x50);
    particle_system::bright_change(self) = f32(b + 0x54);
    particle_system::bright_first(self) = f32(b + 0x58) * r51;
    particle_system::size_change(self) = f32(b + 0x5C);
    particle_system::size_first(self) = f32(b + 0x48) * r51;
    particle_system::turn_change(self) = f32(b + 0x4C);
    particle_system::turn_first(self) = f32(b + 0x48) / f32(b + 4);
    Num r69 = f32(b + 0x4C);
    i32(self + 0x7C) = 0;
    f32(self + 0x78) = r69;
    int32_t v70 = call(f_00355290, 0x2F8790, i32(self + 0x88), 0);
    i32(self + 0x80) = v70;
    return ret(v70);
}
DECOMP_PORT(002F8618, 0)

// DustParticlesDestroy
static void decomp_002F87B0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    particle_system::methods(self) = 0x420E08;
    int32_t v10 = particle_system::count(self);
    if (v10 != 0) call(f_0012DC38, 0x2F87E8, v10);
    particle_system::count(self) = 0;
    call(f_00351320, 0x2F87F8, particle_system::texture(self));
    particle_system::texture(self) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002F87B0, 0)

// DustParticlesDraw
static void decomp_002F8820(void) {
    const int32_t self = arg(0);
    return tail(f_002F2020, particle_system::count(self), particle_system::room(self), self + 0x78, Num(f32(self + 0x94)));
}
DECOMP_PORT(002F8820, 0)

// DustParticlesSetSettings
static void decomp_002F8838(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != i32(self + 0xA0)) {
        call_at(i32(particle_system::methods(self) + 0x38), 0x2F8874, self, b);
        call_at(i32(particle_system::methods(self) + 0x34), 0x2F8888, self, i32(b));
    }
    call(f_00351320, 0x2F8890, particle_system::texture(self));
    Num r32 = f32(b + 8);
    particle_system::texture(self) = -1;
    particle_system::bursts_per_step(self) = r32;
    int32_t v35 = i32(b + 0xC);
    particle_system::burst_due(self) = 0.0f;
    particle_system::per_burst(self) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    int32_t v45 = i32(b + 0x6C);
    particle_system::rise(self) = f32(b + 0x30);
    int32_t v46 = i32(b + 0x70);
    Num r47 = f32(b + 0x34);
    i32(self + 0x34) = v45;
    particle_system::turn_chance(self) = r47;
    i32(self + 0x3C) = v46;
    particle_system::lifetime(self) = f32(b + 4);
    particle_system::fall(self) = f32(b + 0x38) * 9.81f;
    particle_system::drift(self) = f32(b + 0x40);
    particle_system::drag(self) = f32(b + 0x3C);
    particle_system::wind(self) = f32(b + 0x44);
    particle_system::alpha_change(self) = f32(b + 0x50) / f32(b + 4);
    particle_system::alpha_first(self) = f32(b + 0x54);
    particle_system::bright_change(self) = f32(b + 0x58) / f32(b + 4);
    particle_system::bright_first(self) = f32(b + 0x5C);
    particle_system::size_change(self) = f32(b + 0x48) / f32(b + 4);
    particle_system::size_first(self) = f32(b + 0x4C);
    particle_system::turn_change(self) = f32(b + 0x60) / f32(b + 4);
    particle_system::turn_first(self) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    Num r74 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r74;
    int32_t v75 = call(f_00355290, 0x2F89C4, i32(self + 0x90), 0);
    Num r78 = f32(b + 0x14);
    particle_system::texture(self) = v75;
    f32(self + 0x8C) = r78;
    return ret_f(r78, v75);
}
DECOMP_PORT(002F8838, kDiffFloatRet)

// ColorBlurredParticlesDestroy
static void decomp_002F89E8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    particle_system::methods(self) = 0x420E48;
    int32_t v10 = i32(self + 0x168);
    if (v10 != 0) call(f_0012DC38, 0x2F8A20, v10);
    i32(self + 0x168) = 0;
    call(f_00351320, 0x2F8A30, particle_system::texture(self));
    particle_system::texture(self) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002F89E8, 0)

// SparksDrawBlurred
static void decomp_002F8A58(void) {
    Frame frame(0x230);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    uint64_t v512;
    uint64_t v513;
    uint64_t v514;
    uint64_t v516;
    int32_t v518;
    int32_t v11;
    int32_t v31;
    int32_t v36;
    int32_t v44;
    int32_t v46;
    int32_t v67;
    int32_t v87;
    uint64_t v91;
    uint64_t v92;
    uint64_t v93;
    uint64_t v95;
    int32_t v105;
    uint64_t v107;
    uint64_t v108;
    uint64_t v109;
    uint64_t v111;
    int32_t v112;
    Num r115;
    Num r117;
    Num r118;
    Num r120;
    Num r121;
    Num r122;
    Num r124;
    Num r130;
    Num r131;
    Num r132;
    Num r137;
    Num r138;
    Num r143;
    Num r155;
    Num r160;
    Num r168;
    Num r172;
    Num r180;
    Num r181;
    Num r182;
    Num r184;
    Num r192;
    Num r193;
    Num r196;
    Num r199;
    Num r202;
    Num r208;
    Num r209;
    Num r212;
    Num r213;
    Num r215;
    Num r216;
    Num r219;
    Num r220;
    Num r221;
    Num r223;
    Num r225;
    Num r228;
    Num r237;
    Num r238;
    Num r239;
    int32_t v240;
    Num r241;
    int32_t v242;
    Num r243;
    int32_t v244;
    Num r246;
    int32_t v247;
    Num r251;
    int32_t v260;
    Num r263;
    Num r264;
    Num r266;
    int32_t v267;
    Num r268;
    int32_t v278;
    Num r281;
    int32_t v282;
    Num r283;
    int32_t v284;
    Num r285;
    Num r287;
    Num r289;
    Num r290;
    Num r291;
    Num r293;
    Num r294;
    Num r295;
    int32_t i;
    Num r349;
    Num r352;
    Num r353;
    Num r354;
    Num r355;
    Num r356;
    Num r361;
    Num r363;
    Num r368;
    Num r369;
    Num r374;
    Num r386;
    Num r388;
    Num r389;
    Num r390;
    Num r391;
    Num r394;
    Num r396;
    Num r398;
    int32_t v400;
    int32_t v402;
    int32_t v404;
    int32_t v406;
    Num r415;
    int32_t v420;
    Num r421;
    Num r423;
    Num r428;
    Num r429;
    Num r431;
    Num r433;
    Num r435;
    Num r437;
    int32_t v438;
    int32_t v503;
    int32_t v509;
    int32_t v510;
    v11 = self;
    v31 = call(f_00211368, 0x2F8AC4);
    if (b <= 0) {
        v44 = c + 0x44;
    } else {
        v36 = 0;
        f32(frame.sp + 0x130) = call_f(f_0034F4A8, 0x2F8AD8, Num(f32(c + 8)));
        v44 = c + 0x44;
        if (call(f_00211170, 0x2F8AE4, -1) == 0) {
            v46 = call(f_002111A0, 0x2F8AF4, -1);
            if (v46 == i32(v44 + v31 * 0x34) && call(f_002112B8, 0x2F8B14, -1) != 9) {
                v67 = 0;
                if (abs(call_f(f_002114B0, 0x2F8B28)) <= 1.1920929e-07f) v67 = 1;
                v36 = v67 ^ 1;
            }
        }
        call(f_0034F760, 0x2F8B58);
        call(f_0034DFE0, 0x2F8B60, 8);
        call(f_0034F8D0, 0x2F8B68, i32(c + 0xC));
        if (call(f_0035DF10, 0x2F8B70, b * 4) != 0) {
            f32(frame.sp + 0x134) = call_f(f_002114B0, 0x2F8B80);
            v87 = call(f_00211200, 0x2F8B8C, -1);
            v91 = u64(v87 + 8);
            v92 = u64(v87 + 0x10);
            v93 = u64(v87 + 0x18);
            u64(frame.sp) = u64(v87);
            u64(frame.sp + 8) = v91;
            u64(frame.sp + 0x10) = v92;
            u64(frame.sp + 0x18) = v93;
            v95 = u64(v87 + 0x28);
            u64(frame.sp + 0x20) = u64(v87 + 0x20);
            u64(frame.sp + 0x28) = v95;
            f32(frame.sp + 0x8C) = 0.0f;
            f32(frame.sp + 0x88) = 0.0f;
            f32(frame.sp + 0x48) = 0.0f;
            f32(frame.sp + 0xA8) = 1.0f;
            f32(frame.sp + 0x68) = 1.0f;
            f32(frame.sp + 0x6C) = 1.0f;
            f32(frame.sp + 0x4C) = 1.0f;
            f32(frame.sp + 0xAC) = 0.0f;
            if (v36 == 0) {
                i = 0;
                if (b > 0) {
                    for (;;) {
                        r349 = f32(v11);
                        r352 = f32(c);
                        r353 = r349 - f32(frame.sp + 0x24);
                        r354 = f32(v11 + 4);
                        r355 = f32(v11 + 0x18);
                        r356 = f32(v11 + 8);
                        f32(frame.sp + 0xB0) = r353;
                        r361 = f32(c + 4);
                        r363 = r354 - f32(frame.sp + 0x28);
                        f32(frame.sp + 0xB4) = r363;
                        r368 = ((x0 - r355) * r352 + r361) * 0.5f;
                        r369 = r356 - f32(frame.sp + 0x2C);
                        f32(frame.sp + 0xB8) = r369;
                        r374 = r353 * f32(frame.sp + 0x18) + r363 * f32(frame.sp + 0x1C) + r369 * f32(frame.sp + 0x20);
                        if (0.0f <= r374 && 1.1920929e-07f < r368) {
                            if (5.0f < r374) {
                                r386 = f32(frame.sp);
                            } else {
                                if (!(r368 < 2.5f)) goto L2F93B8;
                                r386 = f32(frame.sp);
                            }
                            r388 = -r368;
                            r389 = f32(frame.sp + 4);
                            r390 = r368 + r368;
                            r391 = f32(frame.sp + 8);
                            r394 = f32(frame.sp + 0xC);
                            r396 = f32(frame.sp + 0x14);
                            r398 = f32(frame.sp + 0x10);
                            v400 = u8(v11 + 0x1E);
                            v402 = u8(v11 + 0x20);
                            v404 = u8(v11 + 0x22);
                            v406 = u8(v11 + 0x21);
                            r415 = r349 + r386 * r388 + r394 * r388;
                            v420 = u8(v11 + 0x1D);
                            r421 = r356 + r391 * r388 + r396 * r388;
                            r423 = r354 + r389 * r388 + r398 * r388;
                            f32(frame.sp + 0x38) = r421;
                            r428 = r415 + r386 * r390;
                            f32(frame.sp + 0x34) = r423;
                            r429 = r394 * r390;
                            r431 = r423 + r389 * r390;
                            r433 = r421 + r391 * r390;
                            r435 = r396 * r390;
                            r437 = r398 * r390;
                            v438 = (v420 << 0x18) | (int32_t)((uint32_t)(v400 * v404) >> 8) | (((v400 * v406) & 0xFF00) | ((int32_t)((uint32_t)(v400 * v402) >> 8) << 0x10));
                            f32(frame.sp + 0x30) = r415;
                            f32(frame.sp + 0x50) = r428;
                            f32(frame.sp + 0x54) = r431;
                            f32(frame.sp + 0x90) = r428 + r429;
                            f32(frame.sp + 0x98) = r433 + r435;
                            f32(frame.sp + 0x94) = r431 + r437;
                            f32(frame.sp + 0x74) = r423 + r437;
                            f32(frame.sp + 0x78) = r421 + r435;
                            f32(frame.sp + 0x70) = r415 + r429;
                            f32(frame.sp + 0x58) = r433;
                            i32(frame.sp + 0x40) = v438;
                            i32(frame.sp + 0xA0) = v438;
                            i32(frame.sp + 0x80) = v438;
                            i32(frame.sp + 0x60) = v438;
                            if (call(f_00361708, 0x2F9338, i32(frame.sp + 0x40), 0, r415, Num(f32(frame.sp + 0x34)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x48)), Num(f32(frame.sp + 0x4C))) != 0 || call(f_00361708, 0x2F9360, i32(frame.sp + 0x60), 0, Num(f32(frame.sp + 0x50)), Num(f32(frame.sp + 0x54)), Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x68)), Num(f32(frame.sp + 0x6C))) != 0 || call(f_00361708, 0x2F9388, i32(frame.sp + 0x80), 1, Num(f32(frame.sp + 0x70)), Num(f32(frame.sp + 0x74)), Num(f32(frame.sp + 0x78)), Num(f32(frame.sp + 0x88)), Num(f32(frame.sp + 0x8C))) != 0 || call(f_00361708, 0x2F93B0, i32(frame.sp + 0xA0), 1, Num(f32(frame.sp + 0x90)), Num(f32(frame.sp + 0x94)), Num(f32(frame.sp + 0x98)), Num(f32(frame.sp + 0xA8)), Num(f32(frame.sp + 0xAC))) != 0) break;
                        }
L2F93B8:
                        ++i;
                        v11 += 0x24;
                        if (i >= b) break;
                    }
                }
            } else {
                v105 = v31 * 0x34 + c;
                f32(frame.sp + 0x138) = f32(c + 0xE4) + 1.0f;
                v107 = u64(v105 + 0x1C);
                v108 = u64(v105 + 0x24);
                v109 = u64(v105 + 0x2C);
                u64(frame.sp + 0xB0) = u64(v105 + 0x14);
                u64(frame.sp + 0xB8) = v107;
                u64(frame.sp + 0xC0) = v108;
                u64(frame.sp + 0xC8) = v109;
                v111 = u64(v105 + 0x3C);
                u64(frame.sp + 0xD0) = u64(v105 + 0x34);
                u64(frame.sp + 0xD8) = v111;
                v112 = 0;
                if (b > 0) {
                    for (;;) {
                        r115 = f32(v11);
                        r117 = f32(frame.sp + 0x24);
                        r118 = f32(v11 + 4);
                        r120 = r115 - r117;
                        r121 = f32(v11 + 8);
                        r122 = f32(c);
                        r124 = f32(v11 + 0x18);
                        f32(frame.sp + 0xE0) = r120;
                        r130 = f32(c + 4);
                        r131 = r118 - f32(frame.sp + 0x28);
                        r132 = f32(frame.sp + 0x18);
                        f32(frame.sp + 0xE4) = r131;
                        r137 = r121 - f32(frame.sp + 0x2C);
                        r138 = ((x0 - r124) * r122 + r130) * 0.5f;
                        f32(frame.sp + 0xE8) = r137;
                        r143 = r120 * r132 + r131 * f32(frame.sp + 0x1C) + r137 * f32(frame.sp + 0x20);
                        if (0.0f <= r143 && 1.1920929e-07f < r138) {
                            if (5.0f < r143) {
                                r155 = f32(frame.sp + 0x134);
                            } else {
                                if (!(r138 < 2.5f)) goto L2F9108;
                                r155 = f32(frame.sp + 0x134);
                            }
                            r160 = -r155;
                            r168 = r115 + f32(v11 + 0xC) * r160;
                            f32(frame.sp + 0xE0) = r168;
                            r172 = r168 - f32(frame.sp + 0xD4);
                            r180 = r118 + f32(v11 + 0x10) * r160;
                            r181 = f32(frame.sp + 0x20);
                            r182 = f32(frame.sp + 0x1C);
                            f32(frame.sp + 0xE4) = r180;
                            r184 = r180 - f32(frame.sp + 0xD8);
                            r192 = r121 + f32(v11 + 0x14) * r160;
                            r193 = r192 - f32(frame.sp + 0xDC);
                            f32(frame.sp + 0xE8) = r192;
                            r196 = r172 * f32(frame.sp + 0xC8) + r184 * f32(frame.sp + 0xCC) + r193 * f32(frame.sp + 0xD0);
                            r199 = r172 * f32(frame.sp + 0xB0) + r184 * f32(frame.sp + 0xB4) + r193 * f32(frame.sp + 0xB8);
                            r202 = r172 * f32(frame.sp + 0xBC) + r184 * f32(frame.sp + 0xC0) + r193 * f32(frame.sp + 0xC4);
                            f32(frame.sp + 0xF0) = r199;
                            r208 = r199 * f32(frame.sp + 8) + r202 * f32(frame.sp + 0x14) + r196 * r181;
                            r209 = r199 * f32(frame.sp) + r202 * f32(frame.sp + 0xC) + r196 * r132 + r117;
                            r212 = r199 * f32(frame.sp + 4) + r202 * f32(frame.sp + 0x10) + r196 * r182;
                            f32(frame.sp + 0xF4) = r202;
                            f32(frame.sp + 0x104) = r212;
                            f32(frame.sp + 0x108) = r208;
                            r213 = r209 - r115;
                            f32(frame.sp + 0x100) = r209;
                            f32(frame.sp + 0xF8) = r196;
                            r215 = r212 + f32(frame.sp + 0x28);
                            f32(frame.sp + 0x104) = r215;
                            r216 = r215 - r118;
                            r219 = r213 * r182 - r216 * r132;
                            f32(frame.sp + 0x110) = r213;
                            r220 = r208 + f32(frame.sp + 0x2C);
                            f32(frame.sp + 0x114) = r216;
                            f32(frame.sp + 0x128) = r219;
                            r221 = r220 - r121;
                            f32(frame.sp + 0x108) = r220;
                            r223 = r221 * r132 - r213 * r181;
                            r225 = r216 * r181 - r221 * r182;
                            r228 = r225 * r225 + r223 * r223 + r219 * r219;
                            f32(frame.sp + 0x120) = r225;
                            f32(frame.sp + 0x118) = r221;
                            f32(frame.sp + 0x124) = r223;
                            if (abs(r228) <= 1.1920929e-07f) {
                                ++v112;
                                goto L2F910C;
                            }
                            r237 = sqrt(r213 * r213 + r216 * r216 + r221 * r221);
                            r238 = rsqrt(1.0f, r228);
                            r239 = r219 * r238;
                            v240 = u8(v11 + 0x1E);
                            r241 = r225 * r238;
                            v242 = u8(v11 + 0x20);
                            r243 = r223 * r238;
                            v244 = u8(v11 + 0x22);
                            r246 = -r138;
                            v247 = u8(v11 + 0x21);
                            r251 = 1.0f / r237;
                            v260 = u8(v11 + 0x1D);
                            f32(frame.sp + 0x120) = r241;
                            f32(frame.sp + 0x124) = r243;
                            r263 = r138 + r138;
                            f32(frame.sp + 0x128) = r239;
                            r264 = r221 * r251;
                            r266 = r213 * r251;
                            v267 = (int32_t)((uint32_t)(v240 * v244) >> 8);
                            r268 = r216 * r251;
                            f32(frame.sp + 0x118) = r264;
                            f32(frame.sp + 0x110) = r266;
                            f32(frame.sp + 0x114) = r268;
                            v278 = ((v240 * v247) & 0xFF00) | ((int32_t)((uint32_t)(v240 * v242) >> 8) << 0x10);
                            r281 = r115 + r266 * r246 + r241 * r246;
                            v282 = v267 | v278;
                            r283 = r237 * f32(frame.sp + 0x138) + r263;
                            v284 = (v260 << 0x18) | v267 | v278;
                            r285 = r118 + r268 * r246 + r243 * r246;
                            i32(frame.sp + 0x60) = v282;
                            f32(frame.sp + 0x30) = r281;
                            r287 = r121 + r264 * r246 + r239 * r246;
                            i32(frame.sp + 0xA0) = v282;
                            f32(frame.sp + 0x34) = r285;
                            r289 = r281 + r241 * r263;
                            i32(frame.sp + 0x40) = v284;
                            r290 = r285 + r243 * r263;
                            f32(frame.sp + 0x38) = r287;
                            r291 = r266 * r283;
                            r293 = r287 + r239 * r263;
                            f32(frame.sp + 0x70) = r289;
                            r294 = r268 * r283;
                            f32(frame.sp + 0x74) = r290;
                            r295 = r264 * r283;
                            i32(frame.sp + 0x80) = v284;
                            f32(frame.sp + 0x78) = r293;
                            f32(frame.sp + 0x90) = r289 + r291;
                            f32(frame.sp + 0x94) = r290 + r294;
                            f32(frame.sp + 0x98) = r293 + r295;
                            f32(frame.sp + 0x54) = r285 + r294;
                            f32(frame.sp + 0x58) = r287 + r295;
                            f32(frame.sp + 0x50) = r281 + r291;
                            if (call(f_00361708, 0x2F9088, i32(frame.sp + 0x40), 0, r281, Num(f32(frame.sp + 0x34)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x48)), Num(f32(frame.sp + 0x4C))) != 0 || call(f_00361708, 0x2F90B0, i32(frame.sp + 0x60), 0, Num(f32(frame.sp + 0x50)), Num(f32(frame.sp + 0x54)), Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x68)), Num(f32(frame.sp + 0x6C))) != 0 || call(f_00361708, 0x2F90D8, i32(frame.sp + 0x80), 1, Num(f32(frame.sp + 0x70)), Num(f32(frame.sp + 0x74)), Num(f32(frame.sp + 0x78)), Num(f32(frame.sp + 0x88)), Num(f32(frame.sp + 0x8C))) != 0 || call(f_00361708, 0x2F9100, i32(frame.sp + 0xA0), 1, Num(f32(frame.sp + 0x90)), Num(f32(frame.sp + 0x94)), Num(f32(frame.sp + 0x98)), Num(f32(frame.sp + 0xA8)), Num(f32(frame.sp + 0xAC))) != 0) break;
                        }
L2F9108:
                        ++v112;
L2F910C:
                        v11 += 0x24;
                        if (v112 >= b) break;
                    }
                }
            }
            call(f_00361BC8, 0x2F93D0);
        }
        call(f_0034F888, 0x2F93D8);
        call(f_0034F710, 0x2F93E0);
        call(f_0034F4A8, 0x2F93E8, Num(f32(frame.sp + 0x130)));
    }
    v503 = call(f_00211200, 0x2F93FC, -1);
    v509 = v31 * 0x34;
    v510 = v509 + c;
    v512 = u64(v503 + 8);
    v513 = u64(v503 + 0x10);
    v514 = u64(v503 + 0x18);
    u64(v510 + 0x14) = u64(v503);
    u64(v510 + 0x1C) = v512;
    u64(v510 + 0x24) = v513;
    u64(v510 + 0x2C) = v514;
    v516 = u64(v503 + 0x28);
    u64(v510 + 0x34) = u64(v503 + 0x20);
    u64(v510 + 0x3C) = v516;
    v518 = call(f_002111A0, 0x2F9470, -1);
    i32(v44 + v509) = v518;
    return ret(v518);
}
DECOMP_PORT(002F8A58, 0)

// ColorBlurredParticlesDraw
static void decomp_002F94D8(void) {
    const int32_t self = arg(0);
    return tail(f_002F8A58, i32(self + 0x168), i32(self + 0x16C), self + 0x78, Num(f32(self + 0x164)));
}
DECOMP_PORT(002F94D8, 0)

// SparksStepBlurred
static void decomp_002F94F0(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r128;
    int32_t v135;
    int32_t v138;
    int32_t v14;
    int32_t v20;
    int32_t v149;
    int32_t v23;
    int32_t v153;
    int32_t v28;
    Num r41;
    Num r42;
    Num r45;
    Num r54;
    Num r57;
    Num r60;
    int32_t i;
    Num r68;
    Num r72;
    Num r76;
    int32_t v81;
    Num r82;
    Num r83;
    Num r84;
    Num r89;
    Num r96;
    Num r103;
    Num r114;
    Num r115;
    Num r116;
    Num r117;
    Num r118;
    Num r120;
    Num r122;
    Num r124;
    Num r126;
    v14 = c;
    v20 = self;
    v23 = b;
    v28 = 0;
    if (0.0f < x1 && 0.0f < f32(d + 8)) v28 = 1;
    i32(frame.sp) = 0;
    r41 = f32(d + 0xC);
    r42 = f32(frame.sp);
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    r45 = 1.0f - x1 * r41;
    if (r42 < x1) {
        if (!(r42 < f32(d + 0x10))) {
            r60 = f32(d + 4);
            goto L2F95F8;
        }
        call(f_00211460, 0x2F95C4, frame.sp);
        r54 = x1 * f32(d + 0x10);
        r57 = f32(frame.sp) * r54;
        f32(frame.sp) = r57;
        r42 = r57;
        f32(frame.sp + 8) = f32(frame.sp + 8) * r54;
        f32(frame.sp + 4) = f32(frame.sp + 4) * r54;
    }
    r60 = f32(d + 4);
L2F95F8:
    i = 0;
    f32(frame.sp) = r42 * r45;
    r68 = 0.0f;
    f32(frame.sp + 8) = f32(frame.sp + 8) * r45;
    f32(frame.sp + 4) = (f32(frame.sp + 4) - r60 * x1) * r45;
    if (v14 > 0) {
        r72 = r68;
        for (;;) {
            r76 = x0 - f32(v23 + 0x18);
            if (!(r72 <= r76)) {
                --v14;
            } else {
                if (!(r76 < f32(d))) {
                    --v14;
                } else {
                    v81 = i32(v23 + 0x14);
                    u64(frame.sp + 0x10) = u64(v23 + 0xC);
                    i32(frame.sp + 0x18) = v81;
                    r82 = f32(frame.sp + 0x10);
                    if (v28 != 0) {
                        r83 = f32(d + 8);
                        r84 = -r83;
                        r89 = call_f(f_002E8648, 0x2F96A8, r84, r83);
                        f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + r89;
                        r96 = call_f(f_002E8648, 0x2F96C0, r84, r83);
                        f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + r96;
                        r103 = call_f(f_002E8648, 0x2F96D8, r84, r83);
                        f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + r103;
                        r82 = f32(frame.sp + 0x10);
                    }
                    r68 += r76;
                    ++i;
                    r114 = f32(frame.sp) + r82 * r45;
                    r115 = f32(frame.sp + 4) + f32(frame.sp + 0x14) * r45;
                    r116 = f32(v23);
                    r117 = f32(frame.sp + 8) + f32(frame.sp + 0x18) * r45;
                    r118 = f32(v23 + 4);
                    r120 = f32(v23 + 8);
                    r122 = f32(d + 0x14);
                    r124 = f32(d + 0x1C);
                    r126 = f32(d + 0x18);
                    r128 = f32(d + 0x20);
                    f32(frame.sp + 0x10) = r114;
                    f32(frame.sp + 0x20) = r116 + r114 * x1;
                    f32(frame.sp + 0x24) = r118 + r115 * x1;
                    f32(frame.sp + 0x28) = r120 + r117 * x1;
                    f32(frame.sp + 0x14) = r115;
                    f32(frame.sp + 0x18) = r117;
                    v135 = i32(frame.sp + 0x28);
                    u64(v20) = u64(frame.sp + 0x20);
                    i32(v20 + 8) = v135;
                    v138 = i32(frame.sp + 0x18);
                    u64(v20 + 0xC) = u64(frame.sp + 0x10);
                    i32(v20 + 0x14) = v138;
                    f32(v20 + 0x18) = f32(v23 + 0x18);
                    v149 = u8(v23 + 0x1C);
                    i8(v20 + 0x1D) = to_int(max(r72, min(r76 * r122 + r126, 1.0f)) * 255.0f);
                    i8(v20 + 0x1C) = v149;
                    i8(v20 + 0x1E) = to_int(max(r72, min(r76 * r124 + r128, 1.0f)) * 255.0f);
                    i8(v20 + 0x20) = u8(v23 + 0x20);
                    i8(v20 + 0x21) = u8(v23 + 0x21);
                    i8(v20 + 0x22) = u8(v23 + 0x22);
                    v20 += 0x24;
                    --v14;
                }
            }
            v23 += 0x24;
            if (v14 == 0) break;
        }
    }
    v153 = i;
    if (e != 0 && i > 0) {
        f32(e) = r68 / to_float(i);
        v153 = i;
    }
    return ret(v153);
}
DECOMP_PORT(002F94F0, 0)

// ColorBlurredParticlesSetSettings
static void decomp_002F9888(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != i32(self + 0x170)) {
        call_at(i32(particle_system::methods(self) + 0x38), 0x2F98C4, self, b);
        call_at(i32(particle_system::methods(self) + 0x34), 0x2F98D8, self, i32(b));
    }
    call(f_00351320, 0x2F98E0, particle_system::texture(self));
    Num r32 = f32(b + 8);
    particle_system::texture(self) = -1;
    particle_system::bursts_per_step(self) = r32;
    int32_t v35 = i32(b + 0xC);
    particle_system::burst_due(self) = 0.0f;
    particle_system::per_burst(self) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    int32_t v45 = i32(b + 0x6C);
    particle_system::rise(self) = f32(b + 0x30);
    int32_t v46 = i32(b + 0x70);
    Num r47 = f32(b + 0x34);
    i32(self + 0x34) = v45;
    particle_system::turn_chance(self) = r47;
    i32(self + 0x3C) = v46;
    particle_system::lifetime(self) = f32(b + 4);
    particle_system::fall(self) = f32(b + 0x38) * 9.81f;
    particle_system::drift(self) = f32(b + 0x40);
    particle_system::drag(self) = f32(b + 0x3C);
    particle_system::wind(self) = f32(b + 0x44);
    particle_system::alpha_change(self) = f32(b + 0x50) / f32(b + 4);
    particle_system::alpha_first(self) = f32(b + 0x54);
    particle_system::bright_change(self) = f32(b + 0x58) / f32(b + 4);
    particle_system::bright_first(self) = f32(b + 0x5C);
    particle_system::size_change(self) = f32(b + 0x48) / f32(b + 4);
    particle_system::size_first(self) = f32(b + 0x4C);
    particle_system::turn_change(self) = f32(b + 0x60) / f32(b + 4);
    particle_system::turn_first(self) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    Num r74 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r74;
    particle_system::texture(self) = call(f_00355290, 0x2F9A14, i32(self + 0x160), 0);
    f32(self + 0x8C) = 1.0f;
    f32(self + 0x9C) = 1.0f;
    f32(self + 0xAC) = 1.0f;
    particle_system::time(self) = 0.0f;
    particle_system::particles(self) = 0;
    particle_system::count(self) = 0;
    i32(self + 0xA0) = 0;
    i32(self + 0xA4) = 0;
    i32(self + 0xA8) = 0;
    i32(self + 0xB0) = 0;
    i32(self + 0xB8) = 0;
    i32(self + 0xB4) = 0;
    f32(self + 0xC0) = 1.0f;
    f32(self + 0xD0) = 1.0f;
    f32(self + 0xE0) = 1.0f;
    i32(self + 0xC4) = 0;
    i32(self + 0xC8) = 0;
    i32(self + 0xCC) = 0;
    i32(self + 0xD4) = 0;
    i32(self + 0xD8) = 0;
    i32(self + 0xDC) = 0;
    i32(self + 0xE4) = 0;
    i32(self + 0xEC) = 0;
    i32(self + 0xE8) = 0;
    f32(self + 0xF4) = 1.0f;
    f32(self + 0x104) = 1.0f;
    i32(self + 0xBC) = 0;
    i32(self + 0xF0) = 0;
    i32(self + 0xF8) = 0;
    i32(self + 0xFC) = 0;
    i32(self + 0x100) = 0;
    i32(self + 0x108) = 0;
    i32(self + 0x10C) = 0;
    i32(self + 0x110) = 0;
    f32(self + 0x114) = 1.0f;
    i32(self + 0x118) = 0;
    i32(self + 0x120) = 0;
    i32(self + 0x11C) = 0;
    f32(self + 0x128) = 1.0f;
    f32(self + 0x148) = 1.0f;
    i32(self + 0x12C) = 0;
    i32(self + 0x130) = 0;
    i32(self + 0x134) = 0;
    f32(self + 0x138) = 1.0f;
    i32(self + 0x13C) = 0;
    i32(self + 0x140) = 0;
    i32(self + 0x144) = 0;
    i32(self + 0x14C) = 0;
    i32(self + 0x154) = 0;
    i32(self + 0x150) = 0;
    i32(self + 0x158) = 0;
    i32(self + 0x124) = 0;
    Num r88 = f32(b + 0x74);
    f32(self + 0x15C) = r88;
    return ret_f(r88, self + 0x128);
}
DECOMP_PORT(002F9888, kDiffFloatRet)

// ColorParticlesDestroy
static void decomp_002F9B30(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    particle_system::methods(self) = 0x420E88;
    int32_t v10 = particle_system::particles(self);
    if (v10 != 0) call(f_0012DC38, 0x2F9B68, v10);
    particle_system::particles(self) = 0;
    call(f_00351320, 0x2F9B78, particle_system::texture(self));
    particle_system::texture(self) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002F9B30, 0)

// SparksDrawColoured
static void decomp_002F9BA0(void) {
    Frame frame(0xC0);
    int32_t v116 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v11 = self;
    if (b > 0) {
        Num r22 = call_f(f_0034F4A8, 0x2F9BE4, Num(f32(c + 8)));
        call(f_0034F760, 0x2F9BEC);
        call(f_0034DFE0, 0x2F9BF4, 8);
        call(f_0034F8D0, 0x2F9BFC, i32(c + 0xC));
        if (call(f_00363F48, 0x2F9C04, b) != 0) {
            int32_t v39 = 0;
            int32_t v40 = call(f_0034FC68, 0x2F9C14);
            uint64_t v44 = u64(v40 + 8);
            uint64_t v45 = u64(v40 + 0x10);
            uint64_t v46 = u64(v40 + 0x18);
            u64(frame.sp) = u64(v40);
            u64(frame.sp + 8) = v44;
            u64(frame.sp + 0x10) = v45;
            u64(frame.sp + 0x18) = v46;
            uint64_t v48 = u64(v40 + 0x28);
            u64(frame.sp + 0x20) = u64(v40 + 0x20);
            u64(frame.sp + 0x28) = v48;
            if (b > 0) {
                for (;;) {
                    Num r54 = f32(c);
                    Num r55 = f32(v11) - f32(frame.sp + 0x24);
                    Num r56 = f32(v11 + 4);
                    Num r57 = f32(v11 + 0x18);
                    Num r58 = f32(v11 + 8);
                    f32(frame.sp + 0x30) = r55;
                    Num r62 = f32(c + 4);
                    Num r64 = r56 - f32(frame.sp + 0x28);
                    f32(frame.sp + 0x34) = r64;
                    Num r70 = ((x0 - r57) * r54 + r62) * 0.5f;
                    Num r71 = r58 - f32(frame.sp + 0x2C);
                    f32(frame.sp + 0x38) = r71;
                    Num r76 = r55 * f32(frame.sp + 0x18) + r64 * f32(frame.sp + 0x1C) + r71 * f32(frame.sp + 0x20);
                    if (0.0f <= r76 && 1.1920929e-07f < r70 && (5.0f < r76 || r70 < 2.5f)) {
                        int32_t v89 = u8(v11 + 0x1E);
                        int32_t v91 = v89 & 0xFC;
                        ++v39;
                        if (call(f_00363DE8, 0x2F9D9C, words_right(low_halves(v89 | (uint64_t)((int64_t)u8(v11 + 0x1D) << 0x20), v91 | (uint64_t)((int64_t)v91 << 0x20)), 1), u8(v11 + 0x1C), r70, Num(f32(v11)), Num(f32(v11 + 4)), Num(f32(v11 + 8))) == 0) break;
                    } else {
                        ++v39;
                    }
                    v11 += 0x24;
                    if (v39 >= b) break;
                }
            }
            call(f_00363F18, 0x2F9DB8);
        }
        call(f_0034F888, 0x2F9DC0);
        call(f_0034F710, 0x2F9DC8);
        v116 = call(f_0034F4A8, 0x2F9DD0, r22);
    }
    return ret(v116);
}
DECOMP_PORT(002F9BA0, 0)

// ColorParticlesDraw
static void decomp_002F9E00(void) {
    const int32_t self = arg(0);
    return tail(f_002F9BA0, particle_system::particles(self), particle_system::count(self), self + 0x78, Num(particle_system::time(self)));
}
DECOMP_PORT(002F9E00, 0)

// ColorParticlesSetSettings
static void decomp_002F9E18(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != particle_system::room(self)) {
        call_at(i32(particle_system::methods(self) + 0x38), 0x2F9E54, self, b);
        call_at(i32(particle_system::methods(self) + 0x34), 0x2F9E68, self, i32(b));
    }
    call(f_00351320, 0x2F9E70, particle_system::texture(self));
    Num r32 = f32(b + 8);
    particle_system::texture(self) = -1;
    particle_system::bursts_per_step(self) = r32;
    int32_t v35 = i32(b + 0xC);
    particle_system::burst_due(self) = 0.0f;
    particle_system::per_burst(self) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    int32_t v45 = i32(b + 0x6C);
    particle_system::rise(self) = f32(b + 0x30);
    int32_t v46 = i32(b + 0x70);
    Num r47 = f32(b + 0x34);
    i32(self + 0x34) = v45;
    particle_system::turn_chance(self) = r47;
    i32(self + 0x3C) = v46;
    particle_system::lifetime(self) = f32(b + 4);
    particle_system::fall(self) = f32(b + 0x38) * 9.81f;
    particle_system::drift(self) = f32(b + 0x40);
    particle_system::drag(self) = f32(b + 0x3C);
    particle_system::wind(self) = f32(b + 0x44);
    particle_system::alpha_change(self) = f32(b + 0x50) / f32(b + 4);
    particle_system::alpha_first(self) = f32(b + 0x54);
    particle_system::bright_change(self) = f32(b + 0x58) / f32(b + 4);
    particle_system::bright_first(self) = f32(b + 0x5C);
    particle_system::size_change(self) = f32(b + 0x48) / f32(b + 4);
    particle_system::size_first(self) = f32(b + 0x4C);
    particle_system::turn_change(self) = f32(b + 0x60) / f32(b + 4);
    particle_system::turn_first(self) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    Num r74 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r74;
    int32_t v75 = call(f_00355290, 0x2F9FA4, i32(self + 0x8C), 0);
    particle_system::texture(self) = v75;
    return ret(v75);
}
DECOMP_PORT(002F9E18, 0)

// NonsquareParticlesDestroy
static void decomp_002F9FC0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    particle_system::methods(self) = 0x420EC8;
    int32_t v10 = particle_system::room(self);
    if (v10 != 0) call(f_0012DC38, 0x2F9FF8, v10);
    particle_system::room(self) = 0;
    call(f_00351320, 0x2FA008, particle_system::texture(self));
    particle_system::texture(self) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002F9FC0, 0)

// NonsquareParticlesDraw
static void decomp_002FA030(void) {
    const int32_t self = arg(0);
    return tail(f_002F1B40, particle_system::room(self), i32(self + 0xA0), self + 0x78, Num(f32(self + 0x98)));
}
DECOMP_PORT(002FA030, 0)

// SparksStepColoured
static void decomp_002FA048(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r128;
    int32_t v135;
    int32_t v138;
    int32_t v14;
    int32_t v20;
    int32_t v149;
    int32_t v150;
    int32_t v23;
    int32_t v28;
    Num r41;
    Num r42;
    Num r45;
    Num r54;
    Num r57;
    Num r60;
    int32_t i;
    Num r68;
    Num r72;
    Num r76;
    int32_t v81;
    Num r82;
    Num r83;
    Num r84;
    Num r89;
    Num r96;
    Num r103;
    Num r114;
    Num r115;
    Num r116;
    Num r117;
    Num r118;
    Num r120;
    Num r122;
    Num r124;
    Num r126;
    v14 = c;
    v20 = self;
    v23 = b;
    v28 = 0;
    if (0.0f < x1 && 0.0f < f32(d + 8)) v28 = 1;
    i32(frame.sp) = 0;
    r41 = f32(d + 0xC);
    r42 = f32(frame.sp);
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    r45 = 1.0f - x1 * r41;
    if (r42 < x1) {
        if (!(r42 < f32(d + 0x10))) {
            r60 = f32(d + 4);
            goto L2FA150;
        }
        call(f_00211460, 0x2FA11C, frame.sp);
        r54 = x1 * f32(d + 0x10);
        r57 = f32(frame.sp) * r54;
        f32(frame.sp) = r57;
        r42 = r57;
        f32(frame.sp + 8) = f32(frame.sp + 8) * r54;
        f32(frame.sp + 4) = f32(frame.sp + 4) * r54;
    }
    r60 = f32(d + 4);
L2FA150:
    i = 0;
    f32(frame.sp) = r42 * r45;
    r68 = 0.0f;
    f32(frame.sp + 8) = f32(frame.sp + 8) * r45;
    f32(frame.sp + 4) = (f32(frame.sp + 4) - r60 * x1) * r45;
    if (v14 > 0) {
        r72 = r68;
        for (;;) {
            r76 = x0 - f32(v23 + 0x18);
            if (!(r72 <= r76)) {
                --v14;
            } else {
                if (!(r76 < f32(d))) {
                    --v14;
                } else {
                    v81 = i32(v23 + 0x14);
                    u64(frame.sp + 0x10) = u64(v23 + 0xC);
                    i32(frame.sp + 0x18) = v81;
                    r82 = f32(frame.sp + 0x10);
                    if (v28 != 0) {
                        r83 = f32(d + 8);
                        r84 = -r83;
                        r89 = call_f(f_002E8648, 0x2FA200, r84, r83);
                        f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + r89;
                        r96 = call_f(f_002E8648, 0x2FA218, r84, r83);
                        f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + r96;
                        r103 = call_f(f_002E8648, 0x2FA230, r84, r83);
                        f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + r103;
                        r82 = f32(frame.sp + 0x10);
                    }
                    r68 += r76;
                    ++i;
                    r114 = f32(frame.sp) + r82 * r45;
                    r115 = f32(frame.sp + 4) + f32(frame.sp + 0x14) * r45;
                    r116 = f32(v23);
                    r117 = f32(frame.sp + 8) + f32(frame.sp + 0x18) * r45;
                    r118 = f32(v23 + 4);
                    r120 = f32(v23 + 8);
                    r122 = f32(d + 0x14);
                    r124 = f32(d + 0x1C);
                    r126 = f32(d + 0x18);
                    r128 = f32(d + 0x20);
                    f32(frame.sp + 0x10) = r114;
                    f32(frame.sp + 0x20) = r116 + r114 * x1;
                    f32(frame.sp + 0x24) = r118 + r115 * x1;
                    f32(frame.sp + 0x28) = r120 + r117 * x1;
                    f32(frame.sp + 0x14) = r115;
                    f32(frame.sp + 0x18) = r117;
                    v135 = i32(frame.sp + 0x28);
                    u64(v20) = u64(frame.sp + 0x20);
                    i32(v20 + 8) = v135;
                    v138 = i32(frame.sp + 0x18);
                    u64(v20 + 0xC) = u64(frame.sp + 0x10);
                    i32(v20 + 0x14) = v138;
                    f32(v20 + 0x18) = f32(v23 + 0x18);
                    v149 = u8(v23 + 0x1C);
                    i8(v20 + 0x1D) = to_int(max(r72, min(r76 * r122 + r126, 1.0f)) * 255.0f);
                    i8(v20 + 0x1C) = v149;
                    i8(v20 + 0x1E) = to_int(max(r72, min(r76 * r124 + r128, 1.0f)) * 255.0f);
                    v20 += 0x20;
                    --v14;
                }
            }
            v23 += 0x20;
            if (v14 == 0) break;
        }
    }
    v150 = i;
    if (e != 0 && i > 0) {
        f32(e) = r68 / to_float(i);
        v150 = i;
    }
    return ret(v150);
}
DECOMP_PORT(002FA048, 0)

// NonsquareParticlesSetSettings
static void decomp_002FA3C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != i32(self + 0xA4)) {
        call_at(i32(particle_system::methods(self) + 0x38), 0x2FA404, self, b);
        call_at(i32(particle_system::methods(self) + 0x34), 0x2FA418, self, i32(b));
    }
    call(f_00351320, 0x2FA420, particle_system::texture(self));
    Num r32 = f32(b + 8);
    particle_system::texture(self) = -1;
    particle_system::bursts_per_step(self) = r32;
    int32_t v35 = i32(b + 0xC);
    particle_system::burst_due(self) = 0.0f;
    particle_system::per_burst(self) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    int32_t v45 = i32(b + 0x6C);
    particle_system::rise(self) = f32(b + 0x30);
    int32_t v46 = i32(b + 0x70);
    Num r47 = f32(b + 0x34);
    i32(self + 0x34) = v45;
    particle_system::turn_chance(self) = r47;
    i32(self + 0x3C) = v46;
    particle_system::lifetime(self) = f32(b + 4);
    particle_system::fall(self) = f32(b + 0x38) * 9.81f;
    particle_system::drift(self) = f32(b + 0x40);
    particle_system::drag(self) = f32(b + 0x3C);
    particle_system::wind(self) = f32(b + 0x44);
    particle_system::alpha_change(self) = f32(b + 0x50) / f32(b + 4);
    particle_system::alpha_first(self) = f32(b + 0x54);
    particle_system::bright_change(self) = f32(b + 0x58) / f32(b + 4);
    particle_system::bright_first(self) = f32(b + 0x5C);
    particle_system::size_change(self) = f32(b + 0x48) / f32(b + 4);
    particle_system::size_first(self) = f32(b + 0x4C);
    particle_system::turn_change(self) = f32(b + 0x60) / f32(b + 4);
    particle_system::turn_first(self) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    Num r74 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r74;
    int32_t v75 = call(f_00355290, 0x2FA554, particle_system::particles(self), 0);
    Num r78 = f32(b + 4);
    Num r79 = f32(b + 0x78);
    particle_system::texture(self) = v75;
    Num r80 = r79 / r78;
    f32(self + 0x8C) = r80;
    particle_system::time(self) = f32(b + 0x7C);
    return ret_f(r80, v75);
}
DECOMP_PORT(002FA3C8, kDiffFloatRet)

// BlurredParticlesDestroy
static void decomp_002FA588(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    particle_system::methods(self) = 0x420F08;
    int32_t v10 = i32(self + 0x168);
    if (v10 != 0) call(f_0012DC38, 0x2FA5C0, v10);
    i32(self + 0x168) = 0;
    call(f_00351320, 0x2FA5D0, particle_system::texture(self));
    particle_system::texture(self) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002FA588, 0)

// SparksDrawAnimated
static void decomp_002FA5F8(void) {
    Frame frame(0x230);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v11;
    int32_t v31;
    int32_t v36;
    int32_t v44;
    int32_t v46;
    int32_t v67;
    int32_t v87;
    uint64_t v91;
    uint64_t v92;
    uint64_t v93;
    uint64_t v95;
    int32_t v105;
    uint64_t v107;
    uint64_t v108;
    uint64_t v109;
    uint64_t v111;
    int32_t v112;
    Num r115;
    Num r117;
    Num r118;
    Num r120;
    Num r121;
    Num r122;
    Num r124;
    Num r130;
    Num r131;
    Num r132;
    Num r137;
    Num r138;
    Num r143;
    Num r155;
    Num r160;
    Num r168;
    Num r172;
    Num r180;
    Num r181;
    Num r182;
    Num r184;
    Num r192;
    Num r193;
    Num r196;
    Num r199;
    Num r202;
    Num r208;
    Num r209;
    Num r212;
    Num r213;
    Num r215;
    Num r216;
    Num r219;
    Num r220;
    Num r221;
    Num r223;
    Num r225;
    Num r228;
    Num r237;
    Num r238;
    Num r239;
    Num r241;
    int32_t v242;
    Num r243;
    int32_t v244;
    Num r245;
    Num r246;
    Num r247;
    Num r258;
    Num r260;
    Num r262;
    int32_t v270;
    int32_t v272;
    Num r273;
    Num r274;
    Num r275;
    Num r277;
    Num r279;
    Num r281;
    Num r282;
    Num r283;
    Num r284;
    Num r285;
    int32_t i;
    Num r339;
    Num r342;
    Num r343;
    Num r344;
    Num r345;
    Num r346;
    Num r351;
    Num r353;
    Num r358;
    Num r359;
    Num r364;
    Num r376;
    Num r378;
    Num r379;
    Num r380;
    Num r381;
    Num r384;
    Num r386;
    Num r388;
    int32_t v390;
    Num r401;
    int32_t v404;
    Num r405;
    Num r407;
    Num r409;
    Num r410;
    Num r411;
    Num r412;
    Num r413;
    Num r414;
    int32_t v479;
    int32_t v485;
    int32_t v486;
    uint64_t v488;
    uint64_t v489;
    uint64_t v490;
    uint64_t v492;
    int32_t v494;
    v11 = self;
    Shown spark(16);  // the native drawing of a vertex takes the age of the spark from these two
    const ShownNum clock(31, x0);
    v31 = call(f_00211368, 0x2FA664);
    if (b <= 0) {
        v44 = c + 0x44;
    } else {
        v36 = 0;
        f32(frame.sp + 0x130) = call_f(f_0034F4A8, 0x2FA678, Num(f32(c + 8)));
        v44 = c + 0x44;
        if (call(f_00211170, 0x2FA684, -1) == 0) {
            v46 = call(f_002111A0, 0x2FA694, -1);
            if (v46 == i32(v44 + v31 * 0x34) && call(f_002112B8, 0x2FA6B4, -1) != 9) {
                v67 = 0;
                if (abs(call_f(f_002114B0, 0x2FA6C8)) <= 1.1920929e-07f) v67 = 1;
                v36 = v67 ^ 1;
            }
        }
        call(f_0034F760, 0x2FA6F8);
        call(f_0034DFE0, 0x2FA700, 8);
        call(f_0034F8D0, 0x2FA708, i32(c + 0xC));
        if (call(f_0035DF10, 0x2FA710, b * 4) != 0) {
            f32(frame.sp + 0x134) = call_f(f_002114B0, 0x2FA720);
            v87 = call(f_00211200, 0x2FA72C, -1);
            v91 = u64(v87 + 8);
            v92 = u64(v87 + 0x10);
            v93 = u64(v87 + 0x18);
            u64(frame.sp) = u64(v87);
            u64(frame.sp + 8) = v91;
            u64(frame.sp + 0x10) = v92;
            u64(frame.sp + 0x18) = v93;
            v95 = u64(v87 + 0x28);
            u64(frame.sp + 0x20) = u64(v87 + 0x20);
            u64(frame.sp + 0x28) = v95;
            f32(frame.sp + 0x8C) = 0.0f;
            f32(frame.sp + 0x88) = 0.0f;
            f32(frame.sp + 0x48) = 0.0f;
            f32(frame.sp + 0xA8) = 1.0f;
            f32(frame.sp + 0x68) = 1.0f;
            f32(frame.sp + 0x6C) = 1.0f;
            f32(frame.sp + 0x4C) = 1.0f;
            f32(frame.sp + 0xAC) = 0.0f;
            if (v36 == 0) {
                i = 0;
                if (b > 0) {
                    for (;;) {
                        spark = v11;
                        r339 = f32(v11);
                        r342 = f32(c);
                        r343 = r339 - f32(frame.sp + 0x24);
                        r344 = f32(v11 + 4);
                        r345 = f32(v11 + 0x18);
                        r346 = f32(v11 + 8);
                        f32(frame.sp + 0xB0) = r343;
                        r351 = f32(c + 4);
                        r353 = r344 - f32(frame.sp + 0x28);
                        f32(frame.sp + 0xB4) = r353;
                        r358 = ((x0 - r345) * r342 + r351) * 0.5f;
                        r359 = r346 - f32(frame.sp + 0x2C);
                        f32(frame.sp + 0xB8) = r359;
                        r364 = r343 * f32(frame.sp + 0x18) + r353 * f32(frame.sp + 0x1C) + r359 * f32(frame.sp + 0x20);
                        if (0.0f <= r364 && 1.1920929e-07f < r358) {
                            if (5.0f < r364) {
                                r376 = f32(frame.sp);
                            } else {
                                if (!(r358 < 2.5f)) goto L2FAF28;
                                r376 = f32(frame.sp);
                            }
                            r378 = -r358;
                            r379 = f32(frame.sp + 4);
                            r380 = r358 + r358;
                            r381 = f32(frame.sp + 8);
                            r384 = f32(frame.sp + 0xC);
                            r386 = f32(frame.sp + 0x14);
                            r388 = f32(frame.sp + 0x10);
                            v390 = u8(v11 + 0x1E);
                            r401 = r339 + r376 * r378 + r384 * r378;
                            v404 = (u8(v11 + 0x1D) << 0x18) | v390 | ((v390 * 0x100) | (v390 << 0x10));
                            r405 = r344 + r379 * r378 + r388 * r378;
                            i32(frame.sp + 0x40) = v404;
                            f32(frame.sp + 0x30) = r401;
                            r407 = r346 + r381 * r378 + r386 * r378;
                            i32(frame.sp + 0xA0) = v404;
                            f32(frame.sp + 0x34) = r405;
                            r409 = r401 + r376 * r380;
                            i32(frame.sp + 0x80) = v404;
                            r410 = r405 + r379 * r380;
                            f32(frame.sp + 0x38) = r407;
                            r411 = r384 * r380;
                            i32(frame.sp + 0x60) = v404;
                            r412 = r407 + r381 * r380;
                            f32(frame.sp + 0x50) = r409;
                            r413 = r386 * r380;
                            f32(frame.sp + 0x54) = r410;
                            r414 = r388 * r380;
                            f32(frame.sp + 0x58) = r412;
                            f32(frame.sp + 0x90) = r409 + r411;
                            f32(frame.sp + 0x98) = r412 + r413;
                            f32(frame.sp + 0x94) = r410 + r414;
                            f32(frame.sp + 0x74) = r405 + r414;
                            f32(frame.sp + 0x78) = r407 + r413;
                            f32(frame.sp + 0x70) = r401 + r411;
                            if (call(f_00361708, 0x2FAEA8, i32(frame.sp + 0x40), 0, r401, Num(f32(frame.sp + 0x34)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x48)), Num(f32(frame.sp + 0x4C))) != 0 || call(f_00361708, 0x2FAED0, i32(frame.sp + 0x60), 0, Num(f32(frame.sp + 0x50)), Num(f32(frame.sp + 0x54)), Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x68)), Num(f32(frame.sp + 0x6C))) != 0 || call(f_00361708, 0x2FAEF8, i32(frame.sp + 0x80), 1, Num(f32(frame.sp + 0x70)), Num(f32(frame.sp + 0x74)), Num(f32(frame.sp + 0x78)), Num(f32(frame.sp + 0x88)), Num(f32(frame.sp + 0x8C))) != 0 || call(f_00361708, 0x2FAF20, i32(frame.sp + 0xA0), 1, Num(f32(frame.sp + 0x90)), Num(f32(frame.sp + 0x94)), Num(f32(frame.sp + 0x98)), Num(f32(frame.sp + 0xA8)), Num(f32(frame.sp + 0xAC))) != 0) break;
                        }
L2FAF28:
                        ++i;
                        v11 += 0x20;
                        if (i >= b) break;
                    }
                }
            } else {
                v105 = v31 * 0x34 + c;
                f32(frame.sp + 0x138) = f32(c + 0xE4) + 1.0f;
                v107 = u64(v105 + 0x1C);
                v108 = u64(v105 + 0x24);
                v109 = u64(v105 + 0x2C);
                u64(frame.sp + 0xB0) = u64(v105 + 0x14);
                u64(frame.sp + 0xB8) = v107;
                u64(frame.sp + 0xC0) = v108;
                u64(frame.sp + 0xC8) = v109;
                v111 = u64(v105 + 0x3C);
                u64(frame.sp + 0xD0) = u64(v105 + 0x34);
                u64(frame.sp + 0xD8) = v111;
                v112 = 0;
                if (b > 0) {
                    for (;;) {
                        spark = v11;
                        r115 = f32(v11);
                        r117 = f32(frame.sp + 0x24);
                        r118 = f32(v11 + 4);
                        r120 = r115 - r117;
                        r121 = f32(v11 + 8);
                        r122 = f32(c);
                        r124 = f32(v11 + 0x18);
                        f32(frame.sp + 0xE0) = r120;
                        r130 = f32(c + 4);
                        r131 = r118 - f32(frame.sp + 0x28);
                        r132 = f32(frame.sp + 0x18);
                        f32(frame.sp + 0xE4) = r131;
                        r137 = r121 - f32(frame.sp + 0x2C);
                        r138 = ((x0 - r124) * r122 + r130) * 0.5f;
                        f32(frame.sp + 0xE8) = r137;
                        r143 = r120 * r132 + r131 * f32(frame.sp + 0x1C) + r137 * f32(frame.sp + 0x20);
                        if (0.0f <= r143 && 1.1920929e-07f < r138) {
                            if (5.0f < r143) {
                                r155 = f32(frame.sp + 0x134);
                            } else {
                                if (!(r138 < 2.5f)) goto L2FAC98;
                                r155 = f32(frame.sp + 0x134);
                            }
                            r160 = -r155;
                            r168 = r115 + f32(v11 + 0xC) * r160;
                            f32(frame.sp + 0xE0) = r168;
                            r172 = r168 - f32(frame.sp + 0xD4);
                            r180 = r118 + f32(v11 + 0x10) * r160;
                            r181 = f32(frame.sp + 0x20);
                            r182 = f32(frame.sp + 0x1C);
                            f32(frame.sp + 0xE4) = r180;
                            r184 = r180 - f32(frame.sp + 0xD8);
                            r192 = r121 + f32(v11 + 0x14) * r160;
                            r193 = r192 - f32(frame.sp + 0xDC);
                            f32(frame.sp + 0xE8) = r192;
                            r196 = r172 * f32(frame.sp + 0xC8) + r184 * f32(frame.sp + 0xCC) + r193 * f32(frame.sp + 0xD0);
                            r199 = r172 * f32(frame.sp + 0xB0) + r184 * f32(frame.sp + 0xB4) + r193 * f32(frame.sp + 0xB8);
                            r202 = r172 * f32(frame.sp + 0xBC) + r184 * f32(frame.sp + 0xC0) + r193 * f32(frame.sp + 0xC4);
                            f32(frame.sp + 0xF0) = r199;
                            r208 = r199 * f32(frame.sp + 8) + r202 * f32(frame.sp + 0x14) + r196 * r181;
                            r209 = r199 * f32(frame.sp) + r202 * f32(frame.sp + 0xC) + r196 * r132 + r117;
                            r212 = r199 * f32(frame.sp + 4) + r202 * f32(frame.sp + 0x10) + r196 * r182;
                            f32(frame.sp + 0xF4) = r202;
                            f32(frame.sp + 0xF8) = r196;
                            f32(frame.sp + 0x104) = r212;
                            r213 = r209 - r115;
                            f32(frame.sp + 0x108) = r208;
                            f32(frame.sp + 0x100) = r209;
                            r215 = r212 + f32(frame.sp + 0x28);
                            f32(frame.sp + 0x104) = r215;
                            r216 = r215 - r118;
                            r219 = r213 * r182 - r216 * r132;
                            f32(frame.sp + 0x110) = r213;
                            r220 = r208 + f32(frame.sp + 0x2C);
                            f32(frame.sp + 0x114) = r216;
                            f32(frame.sp + 0x128) = r219;
                            r221 = r220 - r121;
                            f32(frame.sp + 0x108) = r220;
                            r223 = r221 * r132 - r213 * r181;
                            r225 = r216 * r181 - r221 * r182;
                            r228 = r225 * r225 + r223 * r223 + r219 * r219;
                            f32(frame.sp + 0x120) = r225;
                            f32(frame.sp + 0x118) = r221;
                            f32(frame.sp + 0x124) = r223;
                            if (abs(r228) <= 1.1920929e-07f) {
                                ++v112;
                                goto L2FAC9C;
                            }
                            r237 = sqrt(r213 * r213 + r216 * r216 + r221 * r221);
                            r238 = rsqrt(1.0f, r228);
                            r239 = r219 * r238;
                            r241 = r225 * r238;
                            v242 = u8(v11 + 0x1E);
                            r243 = -r138;
                            v244 = u8(v11 + 0x1D);
                            r245 = r223 * r238;
                            f32(frame.sp + 0x128) = r239;
                            r246 = r138 + r138;
                            f32(frame.sp + 0x120) = r241;
                            r247 = 1.0f / r237;
                            f32(frame.sp + 0x124) = r245;
                            r258 = r221 * r247;
                            r260 = r213 * r247;
                            r262 = r216 * r247;
                            f32(frame.sp + 0x118) = r258;
                            f32(frame.sp + 0x110) = r260;
                            f32(frame.sp + 0x114) = r262;
                            v270 = (v244 << 0x18) | v242 | ((v242 * 0x100) | (v242 << 0x10));
                            v272 = v242 | ((v242 * 0x100) | (v242 << 0x10));
                            r273 = r237 * f32(frame.sp + 0x138) + r246;
                            i32(frame.sp + 0x40) = v270;
                            r274 = r115 + r260 * r243 + r241 * r243;
                            i32(frame.sp + 0x60) = v272;
                            r275 = r118 + r262 * r243 + r245 * r243;
                            i32(frame.sp + 0x80) = v270;
                            i32(frame.sp + 0xA0) = v272;
                            r277 = r121 + r258 * r243 + r239 * r243;
                            f32(frame.sp + 0x30) = r274;
                            f32(frame.sp + 0x34) = r275;
                            r279 = r274 + r241 * r246;
                            r281 = r275 + r245 * r246;
                            f32(frame.sp + 0x38) = r277;
                            r282 = r260 * r273;
                            r283 = r277 + r239 * r246;
                            f32(frame.sp + 0x70) = r279;
                            r284 = r262 * r273;
                            f32(frame.sp + 0x74) = r281;
                            r285 = r258 * r273;
                            f32(frame.sp + 0x78) = r283;
                            f32(frame.sp + 0x90) = r279 + r282;
                            f32(frame.sp + 0x94) = r281 + r284;
                            f32(frame.sp + 0x98) = r283 + r285;
                            f32(frame.sp + 0x54) = r275 + r284;
                            f32(frame.sp + 0x58) = r277 + r285;
                            f32(frame.sp + 0x50) = r274 + r282;
                            if (call(f_00361708, 0x2FAC18, i32(frame.sp + 0x40), 0, r274, Num(f32(frame.sp + 0x34)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x48)), Num(f32(frame.sp + 0x4C))) != 0 || call(f_00361708, 0x2FAC40, i32(frame.sp + 0x60), 0, Num(f32(frame.sp + 0x50)), Num(f32(frame.sp + 0x54)), Num(f32(frame.sp + 0x58)), Num(f32(frame.sp + 0x68)), Num(f32(frame.sp + 0x6C))) != 0 || call(f_00361708, 0x2FAC68, i32(frame.sp + 0x80), 1, Num(f32(frame.sp + 0x70)), Num(f32(frame.sp + 0x74)), Num(f32(frame.sp + 0x78)), Num(f32(frame.sp + 0x88)), Num(f32(frame.sp + 0x8C))) != 0 || call(f_00361708, 0x2FAC90, i32(frame.sp + 0xA0), 1, Num(f32(frame.sp + 0x90)), Num(f32(frame.sp + 0x94)), Num(f32(frame.sp + 0x98)), Num(f32(frame.sp + 0xA8)), Num(f32(frame.sp + 0xAC))) != 0) break;
                        }
L2FAC98:
                        ++v112;
L2FAC9C:
                        v11 += 0x20;
                        if (v112 >= b) break;
                    }
                }
            }
            call(f_00361BC8, 0x2FAF40);
        }
        call(f_0034F888, 0x2FAF48);
        call(f_0034F710, 0x2FAF50);
        call(f_0034F4A8, 0x2FAF58, Num(f32(frame.sp + 0x130)));
    }
    v479 = call(f_00211200, 0x2FAF6C, -1);
    v485 = v31 * 0x34;
    v486 = v485 + c;
    v488 = u64(v479 + 8);
    v489 = u64(v479 + 0x10);
    v490 = u64(v479 + 0x18);
    u64(v486 + 0x14) = u64(v479);
    u64(v486 + 0x1C) = v488;
    u64(v486 + 0x24) = v489;
    u64(v486 + 0x2C) = v490;
    v492 = u64(v479 + 0x28);
    u64(v486 + 0x34) = u64(v479 + 0x20);
    u64(v486 + 0x3C) = v492;
    v494 = call(f_002111A0, 0x2FAFE0, -1);
    i32(v44 + v485) = v494;
    return ret(v494);
}
DECOMP_PORT(002FA5F8, 0)

// BlurredParticlesDraw
static void decomp_002FB048(void) {
    const int32_t self = arg(0);
    return tail(f_002FA5F8, i32(self + 0x168), i32(self + 0x16C), self + 0x78, Num(f32(self + 0x164)));
}
DECOMP_PORT(002FB048, 0)

// BlurredParticlesSetSettings
static void decomp_002FB060(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != i32(self + 0x170)) {
        call_at(i32(particle_system::methods(self) + 0x38), 0x2FB09C, self, b);
        call_at(i32(particle_system::methods(self) + 0x34), 0x2FB0B0, self, i32(b));
    }
    call(f_00351320, 0x2FB0B8, particle_system::texture(self));
    Num r32 = f32(b + 8);
    particle_system::texture(self) = -1;
    particle_system::bursts_per_step(self) = r32;
    int32_t v35 = i32(b + 0xC);
    particle_system::burst_due(self) = 0.0f;
    particle_system::per_burst(self) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    int32_t v45 = i32(b + 0x6C);
    particle_system::rise(self) = f32(b + 0x30);
    int32_t v46 = i32(b + 0x70);
    Num r47 = f32(b + 0x34);
    i32(self + 0x34) = v45;
    particle_system::turn_chance(self) = r47;
    i32(self + 0x3C) = v46;
    particle_system::lifetime(self) = f32(b + 4);
    particle_system::fall(self) = f32(b + 0x38) * 9.81f;
    particle_system::drift(self) = f32(b + 0x40);
    particle_system::drag(self) = f32(b + 0x3C);
    particle_system::wind(self) = f32(b + 0x44);
    particle_system::alpha_change(self) = f32(b + 0x50) / f32(b + 4);
    particle_system::alpha_first(self) = f32(b + 0x54);
    particle_system::bright_change(self) = f32(b + 0x58) / f32(b + 4);
    particle_system::bright_first(self) = f32(b + 0x5C);
    particle_system::size_change(self) = f32(b + 0x48) / f32(b + 4);
    particle_system::size_first(self) = f32(b + 0x4C);
    particle_system::turn_change(self) = f32(b + 0x60) / f32(b + 4);
    particle_system::turn_first(self) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    Num r74 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r74;
    particle_system::texture(self) = call(f_00355290, 0x2FB1EC, i32(self + 0x160), 0);
    f32(self + 0x8C) = 1.0f;
    f32(self + 0x9C) = 1.0f;
    f32(self + 0xAC) = 1.0f;
    particle_system::time(self) = 0.0f;
    particle_system::particles(self) = 0;
    particle_system::count(self) = 0;
    i32(self + 0xA0) = 0;
    i32(self + 0xA4) = 0;
    i32(self + 0xA8) = 0;
    i32(self + 0xB0) = 0;
    i32(self + 0xB8) = 0;
    i32(self + 0xB4) = 0;
    f32(self + 0xC0) = 1.0f;
    f32(self + 0xD0) = 1.0f;
    f32(self + 0xE0) = 1.0f;
    i32(self + 0xC4) = 0;
    i32(self + 0xC8) = 0;
    i32(self + 0xCC) = 0;
    i32(self + 0xD4) = 0;
    i32(self + 0xD8) = 0;
    i32(self + 0xDC) = 0;
    i32(self + 0xE4) = 0;
    i32(self + 0xEC) = 0;
    i32(self + 0xE8) = 0;
    f32(self + 0xF4) = 1.0f;
    f32(self + 0x104) = 1.0f;
    i32(self + 0xBC) = 0;
    i32(self + 0xF0) = 0;
    i32(self + 0xF8) = 0;
    i32(self + 0xFC) = 0;
    i32(self + 0x100) = 0;
    i32(self + 0x108) = 0;
    i32(self + 0x10C) = 0;
    i32(self + 0x110) = 0;
    f32(self + 0x114) = 1.0f;
    i32(self + 0x118) = 0;
    i32(self + 0x120) = 0;
    i32(self + 0x11C) = 0;
    f32(self + 0x128) = 1.0f;
    f32(self + 0x148) = 1.0f;
    i32(self + 0x12C) = 0;
    i32(self + 0x130) = 0;
    i32(self + 0x134) = 0;
    f32(self + 0x138) = 1.0f;
    i32(self + 0x13C) = 0;
    i32(self + 0x140) = 0;
    i32(self + 0x144) = 0;
    i32(self + 0x14C) = 0;
    i32(self + 0x154) = 0;
    i32(self + 0x150) = 0;
    i32(self + 0x158) = 0;
    i32(self + 0x124) = 0;
    Num r88 = f32(b + 0x74);
    f32(self + 0x15C) = r88;
    return ret_f(r88, self + 0x128);
}
DECOMP_PORT(002FB060, kDiffFloatRet)

// AnimatedParticlesDestroy
static void decomp_002FB308(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    particle_system::methods(self) = 0x420F48;
    int32_t v10 = particle_system::room(self);
    if (v10 != 0) call(f_0012DC38, 0x2FB340, v10);
    particle_system::room(self) = 0;
    call(f_00351320, 0x2FB350, particle_system::texture(self));
    particle_system::texture(self) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002FB308, 0)

// AnimatedParticlesDraw
static void decomp_002FB378(void) {
    const int32_t self = arg(0);
    return tail(f_002F1890, particle_system::room(self), i32(self + 0xA0), self + 0x78, Num(f32(self + 0x98)));
}
DECOMP_PORT(002FB378, 0)

// SparksStepAnimated
static void decomp_002FB390(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r128;
    int32_t v135;
    int32_t v138;
    int32_t v14;
    int32_t v20;
    int32_t v149;
    int32_t v150;
    int32_t v23;
    int32_t v28;
    Num r41;
    Num r42;
    Num r45;
    Num r54;
    Num r57;
    Num r60;
    int32_t i;
    Num r68;
    Num r72;
    Num r76;
    int32_t v81;
    Num r82;
    Num r83;
    Num r84;
    Num r89;
    Num r96;
    Num r103;
    Num r114;
    Num r115;
    Num r116;
    Num r117;
    Num r118;
    Num r120;
    Num r122;
    Num r124;
    Num r126;
    v14 = c;
    v20 = self;
    v23 = b;
    v28 = 0;
    if (0.0f < x1 && 0.0f < f32(d + 8)) v28 = 1;
    i32(frame.sp) = 0;
    r41 = f32(d + 0xC);
    r42 = f32(frame.sp);
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    r45 = 1.0f - x1 * r41;
    if (r42 < x1) {
        if (!(r42 < f32(d + 0x10))) {
            r60 = f32(d + 4);
            goto L2FB498;
        }
        call(f_00211460, 0x2FB464, frame.sp);
        r54 = x1 * f32(d + 0x10);
        r57 = f32(frame.sp) * r54;
        f32(frame.sp) = r57;
        r42 = r57;
        f32(frame.sp + 8) = f32(frame.sp + 8) * r54;
        f32(frame.sp + 4) = f32(frame.sp + 4) * r54;
    }
    r60 = f32(d + 4);
L2FB498:
    i = 0;
    f32(frame.sp) = r42 * r45;
    r68 = 0.0f;
    f32(frame.sp + 8) = f32(frame.sp + 8) * r45;
    f32(frame.sp + 4) = (f32(frame.sp + 4) - r60 * x1) * r45;
    if (v14 > 0) {
        r72 = r68;
        for (;;) {
            r76 = x0 - f32(v23 + 0x18);
            if (!(r72 <= r76)) {
                --v14;
            } else {
                if (!(r76 < f32(d))) {
                    --v14;
                } else {
                    v81 = i32(v23 + 0x14);
                    u64(frame.sp + 0x10) = u64(v23 + 0xC);
                    i32(frame.sp + 0x18) = v81;
                    r82 = f32(frame.sp + 0x10);
                    if (v28 != 0) {
                        r83 = f32(d + 8);
                        r84 = -r83;
                        r89 = call_f(f_002E8648, 0x2FB548, r84, r83);
                        f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + r89;
                        r96 = call_f(f_002E8648, 0x2FB560, r84, r83);
                        f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + r96;
                        r103 = call_f(f_002E8648, 0x2FB578, r84, r83);
                        f32(frame.sp + 0x18) = f32(frame.sp + 0x18) + r103;
                        r82 = f32(frame.sp + 0x10);
                    }
                    r68 += r76;
                    ++i;
                    r114 = f32(frame.sp) + r82 * r45;
                    r115 = f32(frame.sp + 4) + f32(frame.sp + 0x14) * r45;
                    r116 = f32(v23);
                    r117 = f32(frame.sp + 8) + f32(frame.sp + 0x18) * r45;
                    r118 = f32(v23 + 4);
                    r120 = f32(v23 + 8);
                    r122 = f32(d + 0x14);
                    r124 = f32(d + 0x1C);
                    r126 = f32(d + 0x18);
                    r128 = f32(d + 0x20);
                    f32(frame.sp + 0x10) = r114;
                    f32(frame.sp + 0x20) = r116 + r114 * x1;
                    f32(frame.sp + 0x24) = r118 + r115 * x1;
                    f32(frame.sp + 0x28) = r120 + r117 * x1;
                    f32(frame.sp + 0x14) = r115;
                    f32(frame.sp + 0x18) = r117;
                    v135 = i32(frame.sp + 0x28);
                    u64(v20) = u64(frame.sp + 0x20);
                    i32(v20 + 8) = v135;
                    v138 = i32(frame.sp + 0x18);
                    u64(v20 + 0xC) = u64(frame.sp + 0x10);
                    i32(v20 + 0x14) = v138;
                    f32(v20 + 0x18) = f32(v23 + 0x18);
                    v149 = u8(v23 + 0x1C);
                    i8(v20 + 0x1D) = to_int(max(r72, min(r76 * r122 + r126, 1.0f)) * 255.0f);
                    i8(v20 + 0x1C) = v149;
                    i8(v20 + 0x1E) = to_int(max(r72, min(r76 * r124 + r128, 1.0f)) * 255.0f);
                    v20 += 0x20;
                    --v14;
                }
            }
            v23 += 0x20;
            if (v14 == 0) break;
        }
    }
    v150 = i;
    if (e != 0 && i > 0) {
        f32(e) = r68 / to_float(i);
        v150 = i;
    }
    return ret(v150);
}
DECOMP_PORT(002FB390, 0)

// AnimatedParticlesSetSettings
static void decomp_002FB710(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != i32(self + 0xA4)) {
        call_at(i32(particle_system::methods(self) + 0x38), 0x2FB74C, self, b);
        call_at(i32(particle_system::methods(self) + 0x34), 0x2FB760, self, i32(b));
    }
    call(f_00351320, 0x2FB768, particle_system::texture(self));
    Num r32 = f32(b + 8);
    particle_system::texture(self) = -1;
    particle_system::bursts_per_step(self) = r32;
    int32_t v35 = i32(b + 0xC);
    particle_system::burst_due(self) = 0.0f;
    particle_system::per_burst(self) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    int32_t v45 = i32(b + 0x6C);
    particle_system::rise(self) = f32(b + 0x30);
    int32_t v46 = i32(b + 0x70);
    Num r47 = f32(b + 0x34);
    i32(self + 0x34) = v45;
    particle_system::turn_chance(self) = r47;
    i32(self + 0x3C) = v46;
    particle_system::lifetime(self) = f32(b + 4);
    particle_system::fall(self) = f32(b + 0x38) * 9.81f;
    particle_system::drift(self) = f32(b + 0x40);
    particle_system::drag(self) = f32(b + 0x3C);
    particle_system::wind(self) = f32(b + 0x44);
    particle_system::alpha_change(self) = f32(b + 0x50) / f32(b + 4);
    particle_system::alpha_first(self) = f32(b + 0x54);
    particle_system::bright_change(self) = f32(b + 0x58) / f32(b + 4);
    particle_system::bright_first(self) = f32(b + 0x5C);
    particle_system::size_change(self) = f32(b + 0x48) / f32(b + 4);
    particle_system::size_first(self) = f32(b + 0x4C);
    particle_system::turn_change(self) = f32(b + 0x60) / f32(b + 4);
    particle_system::turn_first(self) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    Num r74 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r74;
    particle_system::texture(self) = call(f_00355290, 0x2FB89C, particle_system::particles(self), 0);
    Num r78 = f32(b + 0x68);
    int32_t v79 = i32(b + 0x6C);
    Num r80 = f32(b + 4);
    i32(self + 0x90) = v79;
    Num r87 = to_float(v79) * r78 / r80;
    f32(self + 0x8C) = r87;
    return ret_f(r87, v79);
}
DECOMP_PORT(002FB710, kDiffFloatRet)

// SmokeParticlesDestroy
static void decomp_002FB8E0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    particle_system::methods(self) = 0x420F88;
    int32_t v10 = i32(self + 0xA8);
    if (v10 != 0) call(f_0012DC38, 0x2FB918, v10);
    i32(self + 0xA8) = 0;
    call(f_00351320, 0x2FB928, particle_system::texture(self));
    particle_system::texture(self) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002FB8E0, 0)

// SmokeParticlesDraw
static void decomp_002FB950(void) {
    const int32_t self = arg(0);
    return tail(f_002F24B0, i32(self + 0xA8), i32(self + 0xAC), self + 0x78, Num(f32(self + 0xA4)));
}
DECOMP_PORT(002FB950, 0)

// SmokeParticlesSetSettings
static void decomp_002FB968(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != i32(self + 0xB0)) {
        call_at(i32(particle_system::methods(self) + 0x38), 0x2FB9A4, self, b);
        call_at(i32(particle_system::methods(self) + 0x34), 0x2FB9B8, self, i32(b));
    }
    call(f_00351320, 0x2FB9C0, particle_system::texture(self));
    Num r32 = f32(b + 8);
    particle_system::texture(self) = -1;
    particle_system::bursts_per_step(self) = r32;
    int32_t v35 = i32(b + 0xC);
    particle_system::burst_due(self) = 0.0f;
    particle_system::per_burst(self) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    int32_t v45 = i32(b + 0x6C);
    particle_system::rise(self) = f32(b + 0x30);
    int32_t v46 = i32(b + 0x70);
    Num r47 = f32(b + 0x34);
    i32(self + 0x34) = v45;
    particle_system::turn_chance(self) = r47;
    i32(self + 0x3C) = v46;
    particle_system::lifetime(self) = f32(b + 4);
    particle_system::fall(self) = f32(b + 0x38) * 9.81f;
    particle_system::drift(self) = f32(b + 0x40);
    particle_system::drag(self) = f32(b + 0x3C);
    particle_system::wind(self) = f32(b + 0x44);
    particle_system::alpha_change(self) = f32(b + 0x50) / f32(b + 4);
    particle_system::alpha_first(self) = f32(b + 0x54);
    particle_system::bright_change(self) = f32(b + 0x58) / f32(b + 4);
    particle_system::bright_first(self) = f32(b + 0x5C);
    particle_system::size_change(self) = f32(b + 0x48) / f32(b + 4);
    particle_system::size_first(self) = f32(b + 0x4C);
    particle_system::turn_change(self) = f32(b + 0x60) / f32(b + 4);
    particle_system::turn_first(self) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    Num r74 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r74;
    int32_t v75 = call(f_00355290, 0x2FBAF4, i32(self + 0xA0), 0);
    Num r78 = f32(b + 0x14);
    particle_system::texture(self) = v75;
    f32(self + 0x8C) = r78;
    particle_system::room(self) = 0;
    particle_system::time(self) = 0.0f;
    particle_system::particles(self) = 0;
    particle_system::count(self) = 0;
    return ret_f(r78, v75);
}
DECOMP_PORT(002FB968, kDiffFloatRet)

// StdParticlesDestroy
static void decomp_002FBB28(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    particle_system::methods(self) = 0x420FC8;
    int32_t v10 = particle_system::particles(self);
    if (v10 != 0) call(f_0012DC38, 0x2FBB60, v10);
    particle_system::particles(self) = 0;
    call(f_00351320, 0x2FBB70, particle_system::texture(self));
    particle_system::texture(self) = -1;
    return tail(frame, f_003034F8, self, b);
}
DECOMP_PORT(002FBB28, 0)

// StdParticlesDraw
static void decomp_002FBB98(void) {
    const int32_t self = arg(0);
    return tail(f_002F8008, particle_system::particles(self), particle_system::count(self), self + 0x78, Num(particle_system::time(self)));
}
DECOMP_PORT(002FBB98, 0)

// StdParticlesSetSettings
static void decomp_002FBBB0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != particle_system::room(self)) {
        call_at(i32(particle_system::methods(self) + 0x38), 0x2FBBEC, self, b);
        call_at(i32(particle_system::methods(self) + 0x34), 0x2FBC00, self, i32(b));
    }
    call(f_00351320, 0x2FBC08, particle_system::texture(self));
    Num r32 = f32(b + 8);
    particle_system::texture(self) = -1;
    particle_system::bursts_per_step(self) = r32;
    int32_t v35 = i32(b + 0xC);
    particle_system::burst_due(self) = 0.0f;
    particle_system::per_burst(self) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    int32_t v45 = i32(b + 0x6C);
    particle_system::rise(self) = f32(b + 0x30);
    int32_t v46 = i32(b + 0x70);
    Num r47 = f32(b + 0x34);
    i32(self + 0x34) = v45;
    particle_system::turn_chance(self) = r47;
    i32(self + 0x3C) = v46;
    particle_system::lifetime(self) = f32(b + 4);
    particle_system::fall(self) = f32(b + 0x38) * 9.81f;
    particle_system::drift(self) = f32(b + 0x40);
    particle_system::drag(self) = f32(b + 0x3C);
    particle_system::wind(self) = f32(b + 0x44);
    particle_system::alpha_change(self) = f32(b + 0x50) / f32(b + 4);
    particle_system::alpha_first(self) = f32(b + 0x54);
    particle_system::bright_change(self) = f32(b + 0x58) / f32(b + 4);
    particle_system::bright_first(self) = f32(b + 0x5C);
    particle_system::size_change(self) = f32(b + 0x48) / f32(b + 4);
    particle_system::size_first(self) = f32(b + 0x4C);
    particle_system::turn_change(self) = f32(b + 0x60) / f32(b + 4);
    particle_system::turn_first(self) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    Num r74 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r74;
    int32_t v75 = call(f_00355290, 0x2FBD3C, i32(self + 0x8C), 0);
    particle_system::texture(self) = v75;
    return ret(v75);
}
DECOMP_PORT(002FBBB0, 0)

// FireParticlesDraw
static void decomp_002FBD58(void) {
    const int32_t self = arg(0);
    return tail(f_002F27F8, i32(self + 0x9C), i32(self + 0xA0), self + 0x78, Num(f32(self + 0x98)));
}
DECOMP_PORT(002FBD58, 0)

// GenericFireEmit
static void decomp_002FBD70(void) {
    return tail(f_00331DF0, 0x421008 /* "particle: Generic.Spew()" */);
}
DECOMP_PORT(002FBD70, 0)

// GenericFireGetSettings
static void decomp_002FBD80(void) {
    return tail(f_00331DF0, 0x421028 /* "particle: Generic.GetDesc()" */);
}
DECOMP_PORT(002FBD80, 0)

// GenericFireSetSettings
static void decomp_002FBD90(void) {
    return tail(f_00331DF0, 0x421048 /* "particle: Generic.ModifyDesc()" */);
}
DECOMP_PORT(002FBD90, 0)

// FireParticlesSetSettings
static void decomp_002FBDA0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != i32(self + 0xA4)) {
        call_at(i32(i32(self) + 0x38), 0x2FBDDC, self, b);
        call_at(i32(i32(self) + 0x34), 0x2FBDF0, self, i32(b));
    }
    call(f_00351320, 0x2FBDF8, i32(self + 0x84));
    Num r32 = f32(b + 8);
    i32(self + 0x84) = -1;
    f32(self + 8) = r32;
    int32_t v35 = i32(b + 0xC);
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    int32_t v45 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    int32_t v46 = i32(b + 0x70);
    Num r47 = f32(b + 0x34);
    i32(self + 0x34) = v45;
    f32(self + 0x30) = r47;
    i32(self + 0x3C) = v46;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    Num r74 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r74;
    i32(self + 0x84) = call(f_00355290, 0x2FBF2C, i32(self + 0x94), 0);
    Num r78 = f32(b + 0x68);
    int32_t v79 = i32(b + 0x6C);
    Num r80 = f32(b + 4);
    i32(self + 0x90) = v79;
    Num r87 = to_float(v79) * r78 / r80;
    f32(self + 0x8C) = r87;
    return ret_f(r87, v79);
}
DECOMP_PORT(002FBDA0, kDiffFloatRet)

// SmokeCloudParticlesDraw
static void decomp_002FBF70(void) {
    const int32_t self = arg(0);
    return tail(f_002F2AC8, i32(self + 0xA8), i32(self + 0xAC), self + 0x78, Num(f32(self + 0xA4)));
}
DECOMP_PORT(002FBF70, 0)

// GenericSmokeEmit
static void decomp_002FBF88(void) {
    return tail(f_00331DF0, 0x421008 /* "particle: Generic.Spew()" */);
}
DECOMP_PORT(002FBF88, 0)

// GenericSmokeGetSettings
static void decomp_002FBF98(void) {
    return tail(f_00331DF0, 0x421028 /* "particle: Generic.GetDesc()" */);
}
DECOMP_PORT(002FBF98, 0)

// GenericSmokeSetSettings
static void decomp_002FBFA8(void) {
    return tail(f_00331DF0, 0x421048 /* "particle: Generic.ModifyDesc()" */);
}
DECOMP_PORT(002FBFA8, 0)

// SmokeCloudParticlesSetSettings
static void decomp_002FBFB8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(b) != i32(self + 0xB0)) {
        call_at(i32(i32(self) + 0x38), 0x2FBFF4, self, b);
        call_at(i32(i32(self) + 0x34), 0x2FC008, self, i32(b));
    }
    call(f_00351320, 0x2FC010, i32(self + 0x84));
    Num r32 = f32(b + 8);
    i32(self + 0x84) = -1;
    f32(self + 8) = r32;
    int32_t v35 = i32(b + 0xC);
    i32(self + 0xC) = 0;
    i32(self + 0x10) = v35;
    int32_t v38 = i32(b + 0x2C);
    u64(self + 0x14) = u64(b + 0x24);
    i32(self + 0x1C) = v38;
    int32_t v40 = i32(b + 0x20);
    u64(self + 0x20) = u64(b + 0x18);
    i32(self + 0x28) = v40;
    int32_t v45 = i32(b + 0x6C);
    f32(self + 0x2C) = f32(b + 0x30);
    int32_t v46 = i32(b + 0x70);
    Num r47 = f32(b + 0x34);
    i32(self + 0x34) = v45;
    f32(self + 0x30) = r47;
    i32(self + 0x3C) = v46;
    f32(self + 0x44) = f32(b + 4);
    f32(self + 0x48) = f32(b + 0x38) * 9.81f;
    f32(self + 0x4C) = f32(b + 0x40);
    f32(self + 0x50) = f32(b + 0x3C);
    f32(self + 0x54) = f32(b + 0x44);
    f32(self + 0x58) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x5C) = f32(b + 0x54);
    f32(self + 0x60) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x64) = f32(b + 0x5C);
    f32(self + 0x68) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x6C) = f32(b + 0x4C);
    f32(self + 0x70) = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x74) = f32(b + 0x64);
    f32(self + 0x78) = f32(b + 0x48) / f32(b + 4);
    Num r74 = f32(b + 0x4C);
    i32(self + 0x80) = 0;
    f32(self + 0x7C) = r74;
    int32_t v75 = call(f_00355290, 0x2FC144, i32(self + 0xA0), 0);
    Num r78 = f32(b + 0x14);
    i32(self + 0x84) = v75;
    f32(self + 0x8C) = r78;
    i32(self + 0x9C) = 0;
    i32(self + 0x90) = 0;
    i32(self + 0x94) = 0;
    i32(self + 0x98) = 0;
    return ret_f(r78, v75);
}
DECOMP_PORT(002FBFB8, kDiffFloatRet)

// SmokeCloudParticlesGetSettings
static void decomp_002FC178(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = f32(self + 8);
    i32(b) = i32(self + 0xB0);
    int32_t v7 = i32(self + 4);
    int32_t v8 = i32(self + 0x10);
    f32(b + 8) = r3;
    i32(b + 0xC) = v8;
    i32(b + 0x10) = v7;
    int32_t v10 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v10;
    int32_t v12 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v12;
    int32_t v17 = i32(self + 0x3C);
    f32(b + 0x30) = f32(self + 0x2C);
    int32_t v18 = i32(self + 0x34);
    Num r19 = f32(self + 0x30);
    i32(b + 0x6C) = v18;
    f32(b + 0x34) = r19;
    i32(b + 0x70) = v17;
    Num r20 = f32(self + 0x44);
    f32(b + 4) = r20;
    f32(b + 0x38) = f32(self + 0x48) * 0.101936795f;
    f32(b + 0x40) = f32(self + 0x4C);
    f32(b + 0x3C) = f32(self + 0x50);
    f32(b + 0x44) = f32(self + 0x54);
    f32(b + 0x50) = f32(self + 0x58) * f32(self + 0x44);
    f32(b + 0x54) = f32(self + 0x5C);
    f32(b + 0x58) = f32(self + 0x60) * f32(self + 0x44);
    f32(b + 0x5C) = f32(self + 0x64);
    f32(b + 0x48) = f32(self + 0x68) * f32(self + 0x44);
    f32(b + 0x4C) = f32(self + 0x6C);
    f32(b + 0x60) = f32(self + 0x70) * f32(self + 0x44);
    f32(b + 0x64) = f32(self + 0x74);
    f32(b + 0x48) = f32(self + 0x78) * r20;
    f32(b + 0x4C) = f32(self + 0x7C);
    Num r45 = f32(self + 0x8C);
    f32(b + 0x14) = r45;
    return ret_f(r45, v18);
}
DECOMP_PORT(002FC178, kDiffFloatRet)

// SmokeCloudParticlesEmitSoon
static void decomp_002FC2B0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    f32(self + 0xC) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FC2B0, kDiffFloatRet)

// SmokeCloudParticlesEmit
static void decomp_002FC2C0(void) {
    Frame frame(0x10);
    int32_t v10 = result();
    const int32_t self = arg(0);
    if (!(f32(self + 0xC) < 0.9999999f)) {
        v10 = i32(self + 0x10);
        if (v10 > 0) {
            v10 = i32(self + 0xAC) < i32(self + 0xB0);
            if (v10 != 0) v10 = call(f_00331DF0, 0x2FC314, 0x420750 /* "particle: generic system called invalid init function" */);
        }
    }
    return ret(v10);
}
DECOMP_PORT(002FC2C0, 0)

// SmokeCloudParticlesStep
static void decomp_002FC320(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r46;
    Num r11 = x0 - f32(self + 0xA4);
    f32(self + 0xA4) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = f32(self + 0xC);
        Num r22 = f32(self + 8);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            f32(self + 0xC) = r25;
            r17 = r25;
        }
        int32_t v27 = i32(self + 0xA8);
        int32_t v28 = i32(self + 0xAC);
        Num r30 = f32(self + 0xA4);
        f32(self + 0xC) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002F1540, 0x2FC3C8, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        i32(self + 0xAC) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FC400, Num(0.5f / ((f32(frame.sp) * f32(self + 0x78) + f32(self + 0x7C)) * 0.5f)));
            v14 = result();
            r46 = result_f();
            f32(self + 0x80) = r46 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FC320, 0)

// SmokeCloudParticlesGetType
static void decomp_002FC428(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(002FC428, 0)

// SmokeCloudParticlesGetGenericKind
static void decomp_002FC430(void) {
    return ret(0);
}
DECOMP_PORT(002FC430, 0)

// SmokeCloudParticlesGetCount
static void decomp_002FC438(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xAC));
}
DECOMP_PORT(002FC438, 0)

// GenericSmokeEmitSoon
static void decomp_002FC440(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002FC440, 0)

// FireParticlesGetSettings
static void decomp_002FC448(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = f32(self + 8);
    i32(b) = i32(self + 0xA4);
    int32_t v7 = i32(self + 4);
    int32_t v8 = i32(self + 0x10);
    f32(b + 8) = r3;
    i32(b + 0xC) = v8;
    i32(b + 0x10) = v7;
    int32_t v10 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v10;
    int32_t v12 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v12;
    int32_t v17 = i32(self + 0x34);
    f32(b + 0x30) = f32(self + 0x2C);
    int32_t v18 = i32(self + 0x3C);
    Num r19 = f32(self + 0x30);
    i32(b + 0x6C) = v17;
    f32(b + 0x34) = r19;
    i32(b + 0x70) = v18;
    Num r20 = f32(self + 0x44);
    f32(b + 4) = r20;
    f32(b + 0x38) = f32(self + 0x48) * 0.101936795f;
    f32(b + 0x40) = f32(self + 0x4C);
    f32(b + 0x3C) = f32(self + 0x50);
    f32(b + 0x44) = f32(self + 0x54);
    f32(b + 0x50) = f32(self + 0x58) * f32(self + 0x44);
    f32(b + 0x54) = f32(self + 0x5C);
    Num r30 = f32(self + 0x44);
    Num r31 = f32(self + 0x60);
    int32_t v32 = i32(self + 0x90);
    i32(b + 0x6C) = v32;
    f32(b + 0x58) = r31 * r30;
    f32(b + 0x5C) = f32(self + 0x64);
    f32(b + 0x48) = f32(self + 0x68) * f32(self + 0x44);
    f32(b + 0x4C) = f32(self + 0x6C);
    f32(b + 0x60) = f32(self + 0x70) * f32(self + 0x44);
    f32(b + 0x64) = f32(self + 0x74);
    f32(b + 0x48) = f32(self + 0x78) * r20;
    f32(b + 0x4C) = f32(self + 0x7C);
    Num r50 = f32(self + 0x8C) * r20 / to_float(v32);
    f32(b + 0x68) = r50;
    return ret_f(r50, v32);
}
DECOMP_PORT(002FC448, kDiffFloatRet)

// FireParticlesEmitSoon
static void decomp_002FC598(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    f32(self + 0xC) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FC598, kDiffFloatRet)

// FireParticlesEmit
static void decomp_002FC5A8(void) {
    Frame frame(0x10);
    int32_t v10 = result();
    const int32_t self = arg(0);
    if (!(f32(self + 0xC) < 0.9999999f)) {
        v10 = i32(self + 0x10);
        if (v10 > 0) {
            v10 = i32(self + 0xA0) < i32(self + 0xA4);
            if (v10 != 0) v10 = call(f_00331DF0, 0x2FC5FC, 0x420750 /* "particle: generic system called invalid init function" */);
        }
    }
    return ret(v10);
}
DECOMP_PORT(002FC5A8, 0)

// FireParticlesStep
static void decomp_002FC608(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r50;
    Num r11 = x0 - f32(self + 0x98);
    f32(self + 0x98) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = f32(self + 0xC);
        Num r22 = f32(self + 8);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            f32(self + 0xC) = r25;
            r17 = r25;
        }
        int32_t v27 = i32(self + 0x9C);
        int32_t v28 = i32(self + 0xA0);
        Num r30 = f32(self + 0x98);
        f32(self + 0xC) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002F1540, 0x2FC6B0, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        i32(self + 0xA0) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FC6F8, Num(0.5f / ((f32(frame.sp) * f32(self + 0x78) + f32(self + 0x7C)) * 0.5f * sqrt(to_float(i32(self + 0x90))))));
            v14 = result();
            r50 = result_f();
            f32(self + 0x80) = r50 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FC608, 0)

// FireParticlesGetType
static void decomp_002FC720(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(002FC720, 0)

// FireParticlesGetGenericKind
static void decomp_002FC728(void) {
    return ret(0);
}
DECOMP_PORT(002FC728, 0)

// FireParticlesGetCount
static void decomp_002FC730(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xA0));
}
DECOMP_PORT(002FC730, 0)

// GenericFireEmitSoon
static void decomp_002FC738(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002FC738, 0)

// StdParticlesGetType
static void decomp_002FC740(void) {
    const int32_t self = arg(0);
    return ret(particle_system::type(self));
}
DECOMP_PORT(002FC740, 0)

// StdParticlesGetGenericKind
static void decomp_002FC748(void) {
    return ret(0);
}
DECOMP_PORT(002FC748, 0)

// StdParticlesGetCount
static void decomp_002FC750(void) {
    const int32_t self = arg(0);
    return ret(particle_system::count(self));
}
DECOMP_PORT(002FC750, 0)

// StdParticlesGetSettings
static void decomp_002FC758(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = particle_system::bursts_per_step(self);
    i32(b) = particle_system::room(self);
    int32_t v6 = particle_system::type(self);
    int32_t v7 = particle_system::per_burst(self);
    f32(b + 8) = r3;
    i32(b + 0xC) = v7;
    i32(b + 0x10) = v6;
    int32_t v9 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v9;
    int32_t v11 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v11;
    int32_t v16 = i32(self + 0x3C);
    f32(b + 0x30) = particle_system::rise(self);
    int32_t v17 = i32(self + 0x34);
    Num r18 = particle_system::turn_chance(self);
    i32(b + 0x6C) = v17;
    f32(b + 0x34) = r18;
    i32(b + 0x70) = v16;
    Num r19 = particle_system::lifetime(self);
    f32(b + 4) = r19;
    f32(b + 0x38) = particle_system::fall(self) * 0.101936795f;
    f32(b + 0x40) = particle_system::drift(self);
    f32(b + 0x3C) = particle_system::drag(self);
    f32(b + 0x44) = particle_system::wind(self);
    f32(b + 0x50) = particle_system::alpha_change(self) * particle_system::lifetime(self);
    f32(b + 0x54) = particle_system::alpha_first(self);
    f32(b + 0x58) = particle_system::bright_change(self) * particle_system::lifetime(self);
    f32(b + 0x5C) = particle_system::bright_first(self);
    f32(b + 0x48) = particle_system::size_change(self) * particle_system::lifetime(self);
    f32(b + 0x4C) = particle_system::size_first(self);
    f32(b + 0x60) = particle_system::turn_change(self) * particle_system::lifetime(self);
    f32(b + 0x64) = particle_system::turn_first(self);
    Num r42 = f32(self + 0x78) * r19;
    f32(b + 0x48) = r42;
    f32(b + 0x4C) = f32(self + 0x7C);
    return ret_f(r42, v17);
}
DECOMP_PORT(002FC758, kDiffFloatRet)

// StdParticlesEmitSoon
static void decomp_002FC880(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    particle_system::burst_due(self) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FC880, kDiffFloatRet)

// StdParticlesEmit
static void decomp_002FC890(void) {
    Frame frame(0xB0);
    int32_t v27 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    if (!(particle_system::burst_due(self) < 0.9999999f)) {
        v27 = particle_system::per_burst(self);
        int32_t i = 0;
        if (v27 > 0) {
            int32_t v29 = particle_system::count(self);
            v27 = v29 < particle_system::room(self);
            if (v27 != 0) {
                int32_t v34 = particle_system::particles(self);
                for (;;) {
                    ++i;
                    int32_t v37 = v29 * 0x20 + v34;
                    int32_t v39 = i32(b + 8);
                    u64(v37) = u64(b);
                    i32(v37 + 8) = v39;
                    Num r41 = particle_system::spread_x(self);
                    Num r42 = particle_system::rise(self);
                    Num chance = call_f(f_0012F3C8, 0x2FC95C, 0, Num(-r41), r41);
                    f32(v37 + 0xC) = f32(c) * particle_system::keeps_speed_x(self) + x0 * chance;
                    Num r53 = particle_system::spread_y(self);
                    Num chance2 = call_f(f_0012F3C8, 0x2FC984, 0, Num(-r53), r53);
                    f32(v37 + 0x10) = f32(c + 4) * particle_system::keeps_speed_y(self) + x0 * chance2;
                    Num r64 = particle_system::spread_z(self);
                    Num chance3 = call_f(f_0012F3C8, 0x2FC9AC, 0, Num(-r64), r64);
                    Num r69 = f32(c + 8);
                    Num r71 = particle_system::keeps_speed_z(self);
                    f32(v37 + 0x10) = f32(v37 + 0x10) + x0 * r42;
                    f32(v37 + 0x14) = r69 * r71 + x0 * chance3;
                    f32(v37 + 0x18) = call_f(f_002114D0, 0x2FC9D8);
                    i8(v37 + 0x1C) = call(f_0012F470, 0x2FC9EC, 0, 0, 4);
                    i8(v37 + 0x1E) = 0xFF;
                    i8(v37 + 0x1D) = 0;
                    v29 = particle_system::count(self) + 1;
                    v27 = i < particle_system::per_burst(self);
                    particle_system::count(self) = v29;
                    if (v27 == 0) break;
                    v27 = v29 < particle_system::room(self);
                    if (v27 == 0) break;
                    v34 = particle_system::particles(self);
                }
            }
        }
    }
    return ret(v27);
}
DECOMP_PORT(002FC890, 0)

// StdParticlesStep
static void decomp_002FCA60(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r46;
    Num r11 = x0 - particle_system::time(self);
    particle_system::time(self) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = particle_system::burst_due(self);
        Num r22 = particle_system::bursts_per_step(self);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            particle_system::burst_due(self) = r25;
            r17 = r25;
        }
        int32_t v27 = particle_system::particles(self);
        int32_t v28 = particle_system::count(self);
        Num r30 = particle_system::time(self);
        particle_system::burst_due(self) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002FA048, 0x2FCB08, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        particle_system::count(self) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FCB40, Num(0.5f / ((f32(frame.sp) * f32(self + 0x78) + f32(self + 0x7C)) * 0.5f)));
            v14 = result();
            r46 = result_f();
            f32(self + 0x80) = r46 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FCA60, 0)

// StdParticlesClear
static void decomp_002FCB68(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    particle_system::time(self) = 0.0f;
    particle_system::count(self) = 0;
    return;
}
DECOMP_PORT(002FCB68, 0)

// StdParticlesFreeTable
static void decomp_002FCB78(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = particle_system::particles(self);
    if (v6 == 0) {
        particle_system::particles(self) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2FCB9C, v6);
        particle_system::particles(self) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002FCB78, 0)

// SmokeParticlesGetType
static void decomp_002FCBB0(void) {
    const int32_t self = arg(0);
    return ret(particle_system::type(self));
}
DECOMP_PORT(002FCBB0, 0)

// SmokeParticlesGetGenericKind
static void decomp_002FCBB8(void) {
    return ret(0);
}
DECOMP_PORT(002FCBB8, 0)

// SmokeParticlesGetCount
static void decomp_002FCBC0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xAC));
}
DECOMP_PORT(002FCBC0, 0)

// SmokeParticlesGetSettings
static void decomp_002FCBC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = particle_system::bursts_per_step(self);
    i32(b) = i32(self + 0xB0);
    int32_t v7 = particle_system::type(self);
    int32_t v8 = particle_system::per_burst(self);
    f32(b + 8) = r3;
    i32(b + 0xC) = v8;
    i32(b + 0x10) = v7;
    int32_t v10 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v10;
    int32_t v12 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v12;
    int32_t v17 = i32(self + 0x3C);
    f32(b + 0x30) = particle_system::rise(self);
    int32_t v18 = i32(self + 0x34);
    Num r19 = particle_system::turn_chance(self);
    i32(b + 0x6C) = v18;
    f32(b + 0x34) = r19;
    i32(b + 0x70) = v17;
    Num r20 = particle_system::lifetime(self);
    f32(b + 4) = r20;
    f32(b + 0x38) = particle_system::fall(self) * 0.101936795f;
    f32(b + 0x40) = particle_system::drift(self);
    f32(b + 0x3C) = particle_system::drag(self);
    f32(b + 0x44) = particle_system::wind(self);
    f32(b + 0x50) = particle_system::alpha_change(self) * particle_system::lifetime(self);
    f32(b + 0x54) = particle_system::alpha_first(self);
    f32(b + 0x58) = particle_system::bright_change(self) * particle_system::lifetime(self);
    f32(b + 0x5C) = particle_system::bright_first(self);
    f32(b + 0x48) = particle_system::size_change(self) * particle_system::lifetime(self);
    f32(b + 0x4C) = particle_system::size_first(self);
    f32(b + 0x60) = particle_system::turn_change(self) * particle_system::lifetime(self);
    f32(b + 0x64) = particle_system::turn_first(self);
    f32(b + 0x48) = f32(self + 0x78) * r20;
    f32(b + 0x4C) = f32(self + 0x7C);
    Num r45 = f32(self + 0x8C);
    f32(b + 0x14) = r45;
    return ret_f(r45, v18);
}
DECOMP_PORT(002FCBC8, kDiffFloatRet)

// SmokeParticlesEmitSoon
static void decomp_002FCD00(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    particle_system::burst_due(self) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FCD00, kDiffFloatRet)

// SmokeParticlesEmit
static void decomp_002FCD10(void) {
    Frame frame(0xB0);
    int32_t v27 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    Num r23 = particle_system::burst_due(self);
    if (!(r23 < 0.9999999f)) {
        v27 = particle_system::per_burst(self);
        int32_t i = 0;
        if (v27 > 0) {
            int32_t v29 = i32(self + 0xAC);
            v27 = v29 < i32(self + 0xB0);
            if (v27 != 0) {
                for (;;) {
                    ++i;
                    int32_t v40 = v29 * 0x28 + i32(self + 0xA8);
                    int32_t v42 = i32(b + 8);
                    u64(v40) = u64(b);
                    i32(v40 + 8) = v42;
                    Num r44 = particle_system::spread_x(self);
                    Num r45 = particle_system::rise(self);
                    Num chance = call_f(f_0012F3C8, 0x2FCDE0, 0, Num(-r44), r44);
                    f32(v40 + 0xC) = f32(c) * particle_system::keeps_speed_x(self) + chance;
                    Num r55 = particle_system::spread_y(self);
                    Num chance2 = call_f(f_0012F3C8, 0x2FCE04, 0, Num(-r55), r55);
                    f32(v40 + 0x10) = f32(c + 4) * particle_system::keeps_speed_y(self) + chance2;
                    Num r65 = particle_system::spread_z(self);
                    Num chance3 = call_f(f_0012F3C8, 0x2FCE28, 0, Num(-r65), r65);
                    Num r70 = f32(c + 8);
                    Num r71 = particle_system::keeps_speed_z(self);
                    f32(v40 + 0x10) = f32(v40 + 0x10) + r45;
                    f32(v40 + 0x14) = r70 * r71 + chance3;
                    f32(v40 + 0x18) = call_f(f_002114D0, 0x2FCE4C);
                    i8(v40 + 0x1C) = call(f_0012F470, 0x2FCE60, 0, 0, 4);
                    i8(v40 + 0x1E) = 0xFF;
                    i8(v40 + 0x1D) = 0;
                    Num r87 = particle_system::turn_chance(self);
                    f32(v40 + 0x20) = x0 + call_f(f_0012F3C8, 0x2FCE80, 0, Num(-r87), r87);
                    r23 = call_f(f_0012F3C8, 0x2FCEA0, 0, Num(0.0f), Num(6.283185f));
                    int32_t v101 = particle_system::per_burst(self);
                    v29 = i32(self + 0xAC) + 1;
                    f32(v40 + 0x24) = r23;
                    v27 = i < v101;
                    i32(self + 0xAC) = v29;
                    if (v27 == 0) break;
                    v27 = v29 < i32(self + 0xB0);
                    if (v27 == 0) break;
                }
            }
        }
    }
    return ret_f(r23, v27);
}
DECOMP_PORT(002FCD10, kDiffFloatRet)

// SmokeParticlesStep
static void decomp_002FCF08(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r46;
    Num r11 = x0 - f32(self + 0xA4);
    f32(self + 0xA4) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = particle_system::burst_due(self);
        Num r22 = particle_system::bursts_per_step(self);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            particle_system::burst_due(self) = r25;
            r17 = r25;
        }
        int32_t v27 = i32(self + 0xA8);
        int32_t v28 = i32(self + 0xAC);
        Num r30 = f32(self + 0xA4);
        particle_system::burst_due(self) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002F10D0, 0x2FCFB0, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        i32(self + 0xAC) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FCFE8, Num(0.5f / ((f32(frame.sp) * f32(self + 0x78) + f32(self + 0x7C)) * 0.5f)));
            v14 = result();
            r46 = result_f();
            f32(self + 0x80) = r46 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FCF08, 0)

// SmokeParticlesClear
static void decomp_002FD010(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0xA4) = 0;
    i32(self + 0xAC) = 0;
    return;
}
DECOMP_PORT(002FD010, 0)

// SmokeParticlesFreeTable
static void decomp_002FD020(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0xA8);
    if (v6 == 0) {
        i32(self + 0xA8) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2FD044, v6);
        i32(self + 0xA8) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002FD020, 0)

// AnimatedParticlesGetType
static void decomp_002FD058(void) {
    const int32_t self = arg(0);
    return ret(particle_system::type(self));
}
DECOMP_PORT(002FD058, 0)

// AnimatedParticlesGetGenericKind
static void decomp_002FD060(void) {
    return ret(0);
}
DECOMP_PORT(002FD060, 0)

// AnimatedParticlesGetCount
static void decomp_002FD068(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xA0));
}
DECOMP_PORT(002FD068, 0)

// AnimatedParticlesGetSettings
static void decomp_002FD070(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = particle_system::bursts_per_step(self);
    i32(b) = i32(self + 0xA4);
    int32_t v7 = particle_system::type(self);
    int32_t v8 = particle_system::per_burst(self);
    f32(b + 8) = r3;
    i32(b + 0xC) = v8;
    i32(b + 0x10) = v7;
    int32_t v10 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v10;
    int32_t v12 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v12;
    int32_t v17 = i32(self + 0x34);
    f32(b + 0x30) = particle_system::rise(self);
    int32_t v18 = i32(self + 0x3C);
    Num r19 = particle_system::turn_chance(self);
    i32(b + 0x6C) = v17;
    f32(b + 0x34) = r19;
    i32(b + 0x70) = v18;
    Num r20 = particle_system::lifetime(self);
    f32(b + 4) = r20;
    f32(b + 0x38) = particle_system::fall(self) * 0.101936795f;
    f32(b + 0x40) = particle_system::drift(self);
    f32(b + 0x3C) = particle_system::drag(self);
    f32(b + 0x44) = particle_system::wind(self);
    f32(b + 0x50) = particle_system::alpha_change(self) * particle_system::lifetime(self);
    f32(b + 0x54) = particle_system::alpha_first(self);
    Num r30 = particle_system::lifetime(self);
    Num r31 = particle_system::bright_change(self);
    int32_t v32 = i32(self + 0x90);
    i32(b + 0x6C) = v32;
    f32(b + 0x58) = r31 * r30;
    f32(b + 0x5C) = particle_system::bright_first(self);
    f32(b + 0x48) = particle_system::size_change(self) * particle_system::lifetime(self);
    f32(b + 0x4C) = particle_system::size_first(self);
    f32(b + 0x60) = particle_system::turn_change(self) * particle_system::lifetime(self);
    f32(b + 0x64) = particle_system::turn_first(self);
    f32(b + 0x48) = f32(self + 0x78) * r20;
    f32(b + 0x4C) = f32(self + 0x7C);
    Num r50 = f32(self + 0x8C) * r20 / to_float(v32);
    f32(b + 0x68) = r50;
    return ret_f(r50, v32);
}
DECOMP_PORT(002FD070, kDiffFloatRet)

// AnimatedParticlesEmitSoon
static void decomp_002FD1C0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    particle_system::burst_due(self) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FD1C0, kDiffFloatRet)

// AnimatedParticlesEmit
static void decomp_002FD1D0(void) {
    Frame frame(0xB0);
    int32_t v27 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    if (!(particle_system::burst_due(self) < 0.9999999f)) {
        v27 = particle_system::per_burst(self);
        int32_t i = 0;
        if (v27 > 0) {
            int32_t v29 = i32(self + 0xA0);
            v27 = v29 < i32(self + 0xA4);
            if (v27 != 0) {
                for (;;) {
                    int32_t v37 = v29 * 0x20 + particle_system::room(self);
                    int32_t v39 = i32(b + 8);
                    u64(v37) = u64(b);
                    i32(v37 + 8) = v39;
                    Num r41 = particle_system::spread_x(self);
                    Num r42 = particle_system::rise(self);
                    Num chance = call_f(f_0012F3C8, 0x2FD294, 0, Num(-r41), r41);
                    f32(v37 + 0xC) = f32(c) * particle_system::keeps_speed_x(self) + x0 * chance;
                    Num r53 = particle_system::spread_y(self);
                    Num chance2 = call_f(f_0012F3C8, 0x2FD2BC, 0, Num(-r53), r53);
                    f32(v37 + 0x10) = f32(c + 4) * particle_system::keeps_speed_y(self) + x0 * chance2;
                    Num r64 = particle_system::spread_z(self);
                    Num chance3 = call_f(f_0012F3C8, 0x2FD2E4, 0, Num(-r64), r64);
                    Num r69 = f32(c + 8);
                    Num r71 = particle_system::keeps_speed_z(self);
                    f32(v37 + 0x10) = f32(v37 + 0x10) + x0 * r42;
                    f32(v37 + 0x14) = r69 * r71 + x0 * chance3;
                    f32(v37 + 0x18) = call_f(f_002114D0, 0x2FD310);
                    i8(v37 + 0x1C) = call(f_0012F470, 0x2FD324, 0, 0, 4);
                    i8(v37 + 0x1E) = 0xFF;
                    i8(v37 + 0x1D) = 0;
                    if (i32(self + 0x3C) == 0) {
                        i8(v37 + 0x1C) = 0;
                    } else {
                        i8(v37 + 0x1C) = call(f_002E8718, 0x2FD348, i32(self + 0x34));
                    }
                    ++i;
                    int32_t v94 = i32(self + 0xA0);
                    v27 = i < particle_system::per_burst(self);
                    i32(self + 0xA0) = v94 + 1;
                    if (v27 == 0) break;
                    v27 = v94 + 1 < i32(self + 0xA4);
                    v29 = v94 + 1;
                    if (v27 == 0) break;
                }
            }
        }
    }
    return ret(v27);
}
DECOMP_PORT(002FD1D0, 0)

// AnimatedParticlesStep
static void decomp_002FD3B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r50;
    Num r11 = x0 - f32(self + 0x98);
    f32(self + 0x98) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = particle_system::burst_due(self);
        Num r22 = particle_system::bursts_per_step(self);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            particle_system::burst_due(self) = r25;
            r17 = r25;
        }
        int32_t v27 = particle_system::room(self);
        int32_t v28 = i32(self + 0xA0);
        Num r30 = f32(self + 0x98);
        particle_system::burst_due(self) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002FB390, 0x2FD460, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        i32(self + 0xA0) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FD4A8, Num(0.5f / ((f32(frame.sp) * f32(self + 0x78) + f32(self + 0x7C)) * 0.5f * sqrt(to_float(i32(self + 0x90))))));
            v14 = result();
            r50 = result_f();
            f32(self + 0x80) = r50 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FD3B8, 0)

// AnimatedParticlesClear
static void decomp_002FD4D0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    particle_system::count(self) = 0;
    i32(self + 0xA0) = 0;
    return;
}
DECOMP_PORT(002FD4D0, 0)

// AnimatedParticlesFreeTable
static void decomp_002FD4E0(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = particle_system::room(self);
    if (v6 == 0) {
        particle_system::room(self) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2FD504, v6);
        particle_system::room(self) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002FD4E0, 0)

// BlurredParticlesGetType
static void decomp_002FD518(void) {
    const int32_t self = arg(0);
    return ret(particle_system::type(self));
}
DECOMP_PORT(002FD518, 0)

// BlurredParticlesGetGenericKind
static void decomp_002FD520(void) {
    return ret(0);
}
DECOMP_PORT(002FD520, 0)

// BlurredParticlesGetCount
static void decomp_002FD528(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x16C));
}
DECOMP_PORT(002FD528, 0)

// BlurredParticlesGetSettings
static void decomp_002FD530(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = particle_system::bursts_per_step(self);
    i32(b) = i32(self + 0x170);
    int32_t v7 = particle_system::type(self);
    int32_t v8 = particle_system::per_burst(self);
    f32(b + 8) = r3;
    i32(b + 0xC) = v8;
    i32(b + 0x10) = v7;
    int32_t v10 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v10;
    int32_t v12 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v12;
    int32_t v17 = i32(self + 0x3C);
    f32(b + 0x30) = particle_system::rise(self);
    int32_t v18 = i32(self + 0x34);
    Num r19 = particle_system::turn_chance(self);
    i32(b + 0x6C) = v18;
    f32(b + 0x34) = r19;
    i32(b + 0x70) = v17;
    Num r20 = particle_system::lifetime(self);
    f32(b + 4) = r20;
    f32(b + 0x38) = particle_system::fall(self) * 0.101936795f;
    f32(b + 0x40) = particle_system::drift(self);
    f32(b + 0x3C) = particle_system::drag(self);
    f32(b + 0x44) = particle_system::wind(self);
    f32(b + 0x50) = particle_system::alpha_change(self) * particle_system::lifetime(self);
    f32(b + 0x54) = particle_system::alpha_first(self);
    f32(b + 0x58) = particle_system::bright_change(self) * particle_system::lifetime(self);
    f32(b + 0x5C) = particle_system::bright_first(self);
    f32(b + 0x48) = particle_system::size_change(self) * particle_system::lifetime(self);
    f32(b + 0x4C) = particle_system::size_first(self);
    f32(b + 0x60) = particle_system::turn_change(self) * particle_system::lifetime(self);
    f32(b + 0x64) = particle_system::turn_first(self);
    f32(b + 0x48) = f32(self + 0x78) * r20;
    f32(b + 0x4C) = f32(self + 0x7C);
    Num r45 = f32(self + 0x15C);
    f32(b + 0x74) = r45;
    return ret_f(r45, v18);
}
DECOMP_PORT(002FD530, kDiffFloatRet)

// BlurredParticlesEmitSoon
static void decomp_002FD668(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    particle_system::burst_due(self) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FD668, kDiffFloatRet)

// BlurredParticlesEmit
static void decomp_002FD678(void) {
    Frame frame(0xB0);
    int32_t v27 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    if (!(particle_system::burst_due(self) < 0.9999999f)) {
        v27 = particle_system::per_burst(self);
        int32_t i = 0;
        if (v27 > 0) {
            int32_t v29 = i32(self + 0x16C);
            v27 = v29 < i32(self + 0x170);
            if (v27 != 0) {
                int32_t v34 = i32(self + 0x168);
                for (;;) {
                    ++i;
                    int32_t v37 = v29 * 0x20 + v34;
                    int32_t v39 = i32(b + 8);
                    u64(v37) = u64(b);
                    i32(v37 + 8) = v39;
                    Num r41 = particle_system::spread_x(self);
                    Num r42 = particle_system::rise(self);
                    Num chance = call_f(f_0012F3C8, 0x2FD744, 0, Num(-r41), r41);
                    f32(v37 + 0xC) = f32(c) * particle_system::keeps_speed_x(self) + x0 * chance;
                    Num r53 = particle_system::spread_y(self);
                    Num chance2 = call_f(f_0012F3C8, 0x2FD76C, 0, Num(-r53), r53);
                    f32(v37 + 0x10) = f32(c + 4) * particle_system::keeps_speed_y(self) + x0 * chance2;
                    Num r64 = particle_system::spread_z(self);
                    Num chance3 = call_f(f_0012F3C8, 0x2FD794, 0, Num(-r64), r64);
                    Num r69 = f32(c + 8);
                    Num r71 = particle_system::keeps_speed_z(self);
                    f32(v37 + 0x10) = f32(v37 + 0x10) + x0 * r42;
                    f32(v37 + 0x14) = r69 * r71 + x0 * chance3;
                    f32(v37 + 0x18) = call_f(f_002114D0, 0x2FD7C0);
                    i8(v37 + 0x1C) = call(f_0012F470, 0x2FD7D4, 0, 0, 4);
                    i8(v37 + 0x1E) = 0xFF;
                    i8(v37 + 0x1D) = 0;
                    v29 = i32(self + 0x16C) + 1;
                    v27 = i < particle_system::per_burst(self);
                    i32(self + 0x16C) = v29;
                    if (v27 == 0) break;
                    v27 = v29 < i32(self + 0x170);
                    if (v27 == 0) break;
                    v34 = i32(self + 0x168);
                }
            }
        }
    }
    return ret(v27);
}
DECOMP_PORT(002FD678, 0)

// BlurredParticlesStep
static void decomp_002FD848(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r46;
    Num r11 = x0 - f32(self + 0x164);
    f32(self + 0x164) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = particle_system::burst_due(self);
        Num r22 = particle_system::bursts_per_step(self);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            particle_system::burst_due(self) = r25;
            r17 = r25;
        }
        int32_t v27 = i32(self + 0x168);
        int32_t v28 = i32(self + 0x16C);
        Num r30 = f32(self + 0x164);
        particle_system::burst_due(self) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002FA048, 0x2FD8F0, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        i32(self + 0x16C) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FD928, Num(0.5f / ((f32(frame.sp) * f32(self + 0x78) + f32(self + 0x7C)) * 0.5f)));
            v14 = result();
            r46 = result_f();
            f32(self + 0x80) = r46 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FD848, 0)

// BlurredParticlesClear
static void decomp_002FD950(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x164) = 0;
    i32(self + 0x16C) = 0;
    return;
}
DECOMP_PORT(002FD950, 0)

// BlurredParticlesFreeTable
static void decomp_002FD960(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x168);
    if (v6 == 0) {
        i32(self + 0x168) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2FD984, v6);
        i32(self + 0x168) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002FD960, 0)

// NonsquareParticlesGetType
static void decomp_002FD998(void) {
    const int32_t self = arg(0);
    return ret(particle_system::type(self));
}
DECOMP_PORT(002FD998, 0)

// NonsquareParticlesGetGenericKind
static void decomp_002FD9A0(void) {
    return ret(0);
}
DECOMP_PORT(002FD9A0, 0)

// NonsquareParticlesGetCount
static void decomp_002FD9A8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xA0));
}
DECOMP_PORT(002FD9A8, 0)

// NonsquareParticlesGetSettings
static void decomp_002FD9B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = particle_system::bursts_per_step(self);
    i32(b) = i32(self + 0xA4);
    int32_t v7 = particle_system::type(self);
    int32_t v8 = particle_system::per_burst(self);
    f32(b + 8) = r3;
    i32(b + 0xC) = v8;
    i32(b + 0x10) = v7;
    int32_t v10 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v10;
    int32_t v12 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v12;
    int32_t v17 = i32(self + 0x3C);
    f32(b + 0x30) = particle_system::rise(self);
    int32_t v18 = i32(self + 0x34);
    Num r19 = particle_system::turn_chance(self);
    i32(b + 0x6C) = v18;
    f32(b + 0x34) = r19;
    i32(b + 0x70) = v17;
    Num r20 = particle_system::lifetime(self);
    f32(b + 4) = r20;
    f32(b + 0x38) = particle_system::fall(self) * 0.101936795f;
    f32(b + 0x40) = particle_system::drift(self);
    f32(b + 0x3C) = particle_system::drag(self);
    f32(b + 0x44) = particle_system::wind(self);
    f32(b + 0x50) = particle_system::alpha_change(self) * particle_system::lifetime(self);
    f32(b + 0x54) = particle_system::alpha_first(self);
    f32(b + 0x58) = particle_system::bright_change(self) * particle_system::lifetime(self);
    f32(b + 0x5C) = particle_system::bright_first(self);
    f32(b + 0x48) = particle_system::size_change(self) * particle_system::lifetime(self);
    f32(b + 0x4C) = particle_system::size_first(self);
    f32(b + 0x60) = particle_system::turn_change(self) * particle_system::lifetime(self);
    f32(b + 0x64) = particle_system::turn_first(self);
    f32(b + 0x48) = f32(self + 0x78) * r20;
    f32(b + 0x4C) = f32(self + 0x7C);
    Num r46 = f32(self + 0x8C) * r20;
    f32(b + 0x78) = r46;
    f32(b + 0x7C) = particle_system::time(self);
    return ret_f(r46, v18);
}
DECOMP_PORT(002FD9B0, kDiffFloatRet)

// NonsquareParticlesEmitSoon
static void decomp_002FDAF0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    particle_system::burst_due(self) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FDAF0, kDiffFloatRet)

// NonsquareParticlesEmit
static void decomp_002FDB00(void) {
    Frame frame(0xB0);
    int32_t v27 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    if (!(particle_system::burst_due(self) < 0.9999999f)) {
        v27 = particle_system::per_burst(self);
        int32_t i = 0;
        if (v27 > 0) {
            int32_t v29 = i32(self + 0xA0);
            v27 = v29 < i32(self + 0xA4);
            if (v27 != 0) {
                int32_t v34 = particle_system::room(self);
                for (;;) {
                    ++i;
                    int32_t v37 = v29 * 0x20 + v34;
                    int32_t v39 = i32(b + 8);
                    u64(v37) = u64(b);
                    i32(v37 + 8) = v39;
                    Num r41 = particle_system::spread_x(self);
                    Num r42 = particle_system::rise(self);
                    Num chance = call_f(f_0012F3C8, 0x2FDBCC, 0, Num(-r41), r41);
                    f32(v37 + 0xC) = f32(c) * particle_system::keeps_speed_x(self) + x0 * chance;
                    Num r53 = particle_system::spread_y(self);
                    Num chance2 = call_f(f_0012F3C8, 0x2FDBF4, 0, Num(-r53), r53);
                    f32(v37 + 0x10) = f32(c + 4) * particle_system::keeps_speed_y(self) + x0 * chance2;
                    Num r64 = particle_system::spread_z(self);
                    Num chance3 = call_f(f_0012F3C8, 0x2FDC1C, 0, Num(-r64), r64);
                    Num r69 = f32(c + 8);
                    Num r71 = particle_system::keeps_speed_z(self);
                    f32(v37 + 0x10) = f32(v37 + 0x10) + x0 * r42;
                    f32(v37 + 0x14) = r69 * r71 + x0 * chance3;
                    f32(v37 + 0x18) = call_f(f_002114D0, 0x2FDC48);
                    i8(v37 + 0x1C) = call(f_0012F470, 0x2FDC5C, 0, 0, 4);
                    i8(v37 + 0x1E) = 0xFF;
                    i8(v37 + 0x1D) = 0;
                    v29 = i32(self + 0xA0) + 1;
                    v27 = i < particle_system::per_burst(self);
                    i32(self + 0xA0) = v29;
                    if (v27 == 0) break;
                    v27 = v29 < i32(self + 0xA4);
                    if (v27 == 0) break;
                    v34 = particle_system::room(self);
                }
            }
        }
    }
    return ret(v27);
}
DECOMP_PORT(002FDB00, 0)

// NonsquareParticlesStep
static void decomp_002FDCD0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r46;
    Num r11 = x0 - f32(self + 0x98);
    f32(self + 0x98) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = particle_system::burst_due(self);
        Num r22 = particle_system::bursts_per_step(self);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            particle_system::burst_due(self) = r25;
            r17 = r25;
        }
        int32_t v27 = particle_system::room(self);
        int32_t v28 = i32(self + 0xA0);
        Num r30 = f32(self + 0x98);
        particle_system::burst_due(self) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002FA048, 0x2FDD78, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        i32(self + 0xA0) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FDDB0, Num(0.5f / ((f32(frame.sp) * f32(self + 0x78) + f32(self + 0x7C)) * 0.5f)));
            v14 = result();
            r46 = result_f();
            f32(self + 0x80) = r46 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FDCD0, 0)

// NonsquareParticlesClear
static void decomp_002FDDD8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    particle_system::count(self) = 0;
    i32(self + 0xA0) = 0;
    return;
}
DECOMP_PORT(002FDDD8, 0)

// NonsquareParticlesFreeTable
static void decomp_002FDDE8(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = particle_system::room(self);
    if (v6 == 0) {
        particle_system::room(self) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2FDE0C, v6);
        particle_system::room(self) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002FDDE8, 0)

// ColorParticlesGetType
static void decomp_002FDE20(void) {
    const int32_t self = arg(0);
    return ret(particle_system::type(self));
}
DECOMP_PORT(002FDE20, 0)

// ColorParticlesGetGenericKind
static void decomp_002FDE28(void) {
    return ret(0);
}
DECOMP_PORT(002FDE28, 0)

// ColorParticlesGetCount
static void decomp_002FDE30(void) {
    const int32_t self = arg(0);
    return ret(particle_system::count(self));
}
DECOMP_PORT(002FDE30, 0)

// ColorParticlesGetSettings
static void decomp_002FDE38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = particle_system::bursts_per_step(self);
    i32(b) = particle_system::room(self);
    int32_t v6 = particle_system::type(self);
    int32_t v7 = particle_system::per_burst(self);
    f32(b + 8) = r3;
    i32(b + 0xC) = v7;
    i32(b + 0x10) = v6;
    int32_t v9 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v9;
    int32_t v11 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v11;
    int32_t v16 = i32(self + 0x3C);
    f32(b + 0x30) = particle_system::rise(self);
    int32_t v17 = i32(self + 0x34);
    Num r18 = particle_system::turn_chance(self);
    i32(b + 0x6C) = v17;
    f32(b + 0x34) = r18;
    i32(b + 0x70) = v16;
    Num r19 = particle_system::lifetime(self);
    f32(b + 4) = r19;
    f32(b + 0x38) = particle_system::fall(self) * 0.101936795f;
    f32(b + 0x40) = particle_system::drift(self);
    f32(b + 0x3C) = particle_system::drag(self);
    f32(b + 0x44) = particle_system::wind(self);
    f32(b + 0x50) = particle_system::alpha_change(self) * particle_system::lifetime(self);
    f32(b + 0x54) = particle_system::alpha_first(self);
    f32(b + 0x58) = particle_system::bright_change(self) * particle_system::lifetime(self);
    f32(b + 0x5C) = particle_system::bright_first(self);
    f32(b + 0x48) = particle_system::size_change(self) * particle_system::lifetime(self);
    f32(b + 0x4C) = particle_system::size_first(self);
    f32(b + 0x60) = particle_system::turn_change(self) * particle_system::lifetime(self);
    f32(b + 0x64) = particle_system::turn_first(self);
    Num r42 = f32(self + 0x78) * r19;
    f32(b + 0x48) = r42;
    f32(b + 0x4C) = f32(self + 0x7C);
    return ret_f(r42, v17);
}
DECOMP_PORT(002FDE38, kDiffFloatRet)

// ColorParticlesEmitSoon
static void decomp_002FDF60(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    particle_system::burst_due(self) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FDF60, kDiffFloatRet)

// ColorParticlesEmit
static void decomp_002FDF70(void) {
    Frame frame(0xC0);
    int32_t v28 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    Num r25 = particle_system::burst_due(self);
    i32(frame.sp) = b;
    if (!(r25 < 0.9999999f)) {
        v28 = particle_system::per_burst(self);
        int32_t i = 0;
        if (v28 > 0) {
            int32_t v30 = particle_system::count(self);
            v28 = self + 8;
            if (v30 < particle_system::room(self)) {
                i32(frame.sp + 4) = v28;
                i32(frame.sp + 8) = e & 0xFF00;
                for (;;) {
                    int32_t v43 = i32(frame.sp);
                    ++i;
                    int32_t v45 = v30 * 0x24 + particle_system::particles(self);
                    int32_t v47 = i32(v43 + 8);
                    u64(v45) = u64(v43);
                    i32(v45 + 8) = v47;
                    Num r50 = particle_system::spread_x(self);
                    Num r51 = f32(i32(frame.sp + 4) + 0x24);
                    Num chance = call_f(f_0012F3C8, 0x2FE058, 0, Num(-r50), r50);
                    f32(v45 + 0xC) = f32(c) * particle_system::keeps_speed_x(self) + x0 * chance;
                    Num r62 = particle_system::spread_y(self);
                    Num chance2 = call_f(f_0012F3C8, 0x2FE080, 0, Num(-r62), r62);
                    f32(v45 + 0x10) = f32(c + 4) * particle_system::keeps_speed_y(self) + x0 * chance2;
                    Num r73 = particle_system::spread_z(self);
                    Num chance3 = call_f(f_0012F3C8, 0x2FE0A8, 0, Num(-r73), r73);
                    Num r78 = f32(c + 8);
                    Num r80 = particle_system::keeps_speed_z(self);
                    f32(v45 + 0x10) = f32(v45 + 0x10) + x0 * r51;
                    f32(v45 + 0x14) = r78 * r80 + x0 * chance3;
                    f32(v45 + 0x18) = call_f(f_002114D0, 0x2FE0D4);
                    int32_t v92 = call(f_0012F470, 0x2FE0E8, 0, 0, 4);
                    int32_t v95 = i32(frame.sp + 8);
                    i8(v45 + 0x1C) = v92;
                    i8(v45 + 0x1E) = 0xFF;
                    i8(v45 + 0x20) = (int32_t)((uint32_t)e >> 0x10);
                    i8(v45 + 0x21) = (int32_t)((uint32_t)v95 >> 8);
                    i8(v45 + 0x22) = e & 0xFF;
                    i8(v45 + 0x1D) = 0;
                    v30 = particle_system::count(self) + 1;
                    v28 = i < particle_system::per_burst(self);
                    particle_system::count(self) = v30;
                    if (v28 == 0) break;
                    v28 = v30 < particle_system::room(self);
                    if (v28 == 0) break;
                }
            }
        }
    }
    return ret(v28);
}
DECOMP_PORT(002FDF70, 0)

// ColorParticlesStep
static void decomp_002FE170(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r46;
    Num r11 = x0 - particle_system::time(self);
    particle_system::time(self) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = particle_system::burst_due(self);
        Num r22 = particle_system::bursts_per_step(self);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            particle_system::burst_due(self) = r25;
            r17 = r25;
        }
        int32_t v27 = particle_system::particles(self);
        int32_t v28 = particle_system::count(self);
        Num r30 = particle_system::time(self);
        particle_system::burst_due(self) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002F94F0, 0x2FE218, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        particle_system::count(self) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FE250, Num(0.5f / ((f32(frame.sp) * f32(self + 0x78) + f32(self + 0x7C)) * 0.5f)));
            v14 = result();
            r46 = result_f();
            f32(self + 0x80) = r46 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FE170, 0)

// ColorParticlesClear
static void decomp_002FE278(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    particle_system::time(self) = 0.0f;
    particle_system::count(self) = 0;
    return;
}
DECOMP_PORT(002FE278, 0)

// ColorParticlesFreeTable
static void decomp_002FE288(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = particle_system::particles(self);
    if (v6 == 0) {
        particle_system::particles(self) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2FE2AC, v6);
        particle_system::particles(self) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002FE288, 0)

// ColorBlurredParticlesGetType
static void decomp_002FE2C0(void) {
    const int32_t self = arg(0);
    return ret(particle_system::type(self));
}
DECOMP_PORT(002FE2C0, 0)

// ColorBlurredParticlesGetGenericKind
static void decomp_002FE2C8(void) {
    return ret(0);
}
DECOMP_PORT(002FE2C8, 0)

// ColorBlurredParticlesGetCount
static void decomp_002FE2D0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x16C));
}
DECOMP_PORT(002FE2D0, 0)

// ColorBlurredParticlesGetSettings
static void decomp_002FE2D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = particle_system::bursts_per_step(self);
    i32(b) = i32(self + 0x170);
    int32_t v7 = particle_system::type(self);
    int32_t v8 = particle_system::per_burst(self);
    f32(b + 8) = r3;
    i32(b + 0xC) = v8;
    i32(b + 0x10) = v7;
    int32_t v10 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v10;
    int32_t v12 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v12;
    int32_t v17 = i32(self + 0x3C);
    f32(b + 0x30) = particle_system::rise(self);
    int32_t v18 = i32(self + 0x34);
    Num r19 = particle_system::turn_chance(self);
    i32(b + 0x6C) = v18;
    f32(b + 0x34) = r19;
    i32(b + 0x70) = v17;
    Num r20 = particle_system::lifetime(self);
    f32(b + 4) = r20;
    f32(b + 0x38) = particle_system::fall(self) * 0.101936795f;
    f32(b + 0x40) = particle_system::drift(self);
    f32(b + 0x3C) = particle_system::drag(self);
    f32(b + 0x44) = particle_system::wind(self);
    f32(b + 0x50) = particle_system::alpha_change(self) * particle_system::lifetime(self);
    f32(b + 0x54) = particle_system::alpha_first(self);
    f32(b + 0x58) = particle_system::bright_change(self) * particle_system::lifetime(self);
    f32(b + 0x5C) = particle_system::bright_first(self);
    f32(b + 0x48) = particle_system::size_change(self) * particle_system::lifetime(self);
    f32(b + 0x4C) = particle_system::size_first(self);
    f32(b + 0x60) = particle_system::turn_change(self) * particle_system::lifetime(self);
    f32(b + 0x64) = particle_system::turn_first(self);
    f32(b + 0x48) = f32(self + 0x78) * r20;
    f32(b + 0x4C) = f32(self + 0x7C);
    Num r45 = f32(self + 0x15C);
    f32(b + 0x74) = r45;
    return ret_f(r45, v18);
}
DECOMP_PORT(002FE2D8, kDiffFloatRet)

// ColorBlurredParticlesEmitSoon
static void decomp_002FE410(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    particle_system::burst_due(self) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FE410, kDiffFloatRet)

// ColorBlurredParticlesEmit
static void decomp_002FE420(void) {
    Frame frame(0xC0);
    int32_t v28 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    Num r25 = particle_system::burst_due(self);
    i32(frame.sp) = b;
    if (!(r25 < 0.9999999f)) {
        v28 = particle_system::per_burst(self);
        int32_t i = 0;
        if (v28 > 0) {
            int32_t v30 = i32(self + 0x16C);
            v28 = self + 8;
            if (v30 < i32(self + 0x170)) {
                i32(frame.sp + 4) = v28;
                i32(frame.sp + 8) = e & 0xFF00;
                for (;;) {
                    int32_t v43 = i32(frame.sp);
                    ++i;
                    int32_t v45 = v30 * 0x24 + i32(self + 0x168);
                    int32_t v47 = i32(v43 + 8);
                    u64(v45) = u64(v43);
                    i32(v45 + 8) = v47;
                    Num r50 = particle_system::spread_x(self);
                    Num r51 = f32(i32(frame.sp + 4) + 0x24);
                    Num chance = call_f(f_0012F3C8, 0x2FE508, 0, Num(-r50), r50);
                    f32(v45 + 0xC) = f32(c) * particle_system::keeps_speed_x(self) + x0 * chance;
                    Num r62 = particle_system::spread_y(self);
                    Num chance2 = call_f(f_0012F3C8, 0x2FE530, 0, Num(-r62), r62);
                    f32(v45 + 0x10) = f32(c + 4) * particle_system::keeps_speed_y(self) + x0 * chance2;
                    Num r73 = particle_system::spread_z(self);
                    Num chance3 = call_f(f_0012F3C8, 0x2FE558, 0, Num(-r73), r73);
                    Num r78 = f32(c + 8);
                    Num r80 = particle_system::keeps_speed_z(self);
                    f32(v45 + 0x10) = f32(v45 + 0x10) + x0 * r51;
                    f32(v45 + 0x14) = r78 * r80 + x0 * chance3;
                    f32(v45 + 0x18) = call_f(f_002114D0, 0x2FE584);
                    int32_t v92 = call(f_0012F470, 0x2FE598, 0, 0, 4);
                    int32_t v95 = i32(frame.sp + 8);
                    i8(v45 + 0x1C) = v92;
                    i8(v45 + 0x1E) = 0xFF;
                    i8(v45 + 0x20) = (int32_t)((uint32_t)e >> 0x10);
                    i8(v45 + 0x21) = (int32_t)((uint32_t)v95 >> 8);
                    i8(v45 + 0x22) = e & 0xFF;
                    i8(v45 + 0x1D) = 0;
                    v30 = i32(self + 0x16C) + 1;
                    v28 = i < particle_system::per_burst(self);
                    i32(self + 0x16C) = v30;
                    if (v28 == 0) break;
                    v28 = v30 < i32(self + 0x170);
                    if (v28 == 0) break;
                }
            }
        }
    }
    return ret(v28);
}
DECOMP_PORT(002FE420, 0)

// ColorBlurredParticlesStep
static void decomp_002FE620(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r46;
    Num r11 = x0 - f32(self + 0x164);
    f32(self + 0x164) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = particle_system::burst_due(self);
        Num r22 = particle_system::bursts_per_step(self);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            particle_system::burst_due(self) = r25;
            r17 = r25;
        }
        int32_t v27 = i32(self + 0x168);
        int32_t v28 = i32(self + 0x16C);
        Num r30 = f32(self + 0x164);
        particle_system::burst_due(self) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002F94F0, 0x2FE6C8, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        i32(self + 0x16C) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FE700, Num(0.5f / ((f32(frame.sp) * f32(self + 0x78) + f32(self + 0x7C)) * 0.5f)));
            v14 = result();
            r46 = result_f();
            f32(self + 0x80) = r46 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FE620, 0)

// ColorBlurredParticlesClear
static void decomp_002FE728(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x164) = 0;
    i32(self + 0x16C) = 0;
    return;
}
DECOMP_PORT(002FE728, 0)

// ColorBlurredParticlesFreeTable
static void decomp_002FE738(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x168);
    if (v6 == 0) {
        i32(self + 0x168) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2FE75C, v6);
        i32(self + 0x168) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002FE738, 0)

// DustParticlesGetType
static void decomp_002FE770(void) {
    const int32_t self = arg(0);
    return ret(particle_system::type(self));
}
DECOMP_PORT(002FE770, 0)

// DustParticlesGetGenericKind
static void decomp_002FE778(void) {
    return ret(0);
}
DECOMP_PORT(002FE778, 0)

// DustParticlesGetCount
static void decomp_002FE780(void) {
    const int32_t self = arg(0);
    return ret(particle_system::room(self));
}
DECOMP_PORT(002FE780, 0)

// DustParticlesGetSettings
static void decomp_002FE788(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = particle_system::bursts_per_step(self);
    i32(b) = i32(self + 0xA0);
    int32_t v7 = particle_system::type(self);
    int32_t v8 = particle_system::per_burst(self);
    f32(b + 8) = r3;
    i32(b + 0xC) = v8;
    i32(b + 0x10) = v7;
    int32_t v10 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v10;
    int32_t v12 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v12;
    int32_t v17 = i32(self + 0x3C);
    f32(b + 0x30) = particle_system::rise(self);
    int32_t v18 = i32(self + 0x34);
    Num r19 = particle_system::turn_chance(self);
    i32(b + 0x6C) = v18;
    f32(b + 0x34) = r19;
    i32(b + 0x70) = v17;
    Num r20 = particle_system::lifetime(self);
    f32(b + 4) = r20;
    f32(b + 0x38) = particle_system::fall(self) * 0.101936795f;
    f32(b + 0x40) = particle_system::drift(self);
    f32(b + 0x3C) = particle_system::drag(self);
    f32(b + 0x44) = particle_system::wind(self);
    f32(b + 0x50) = particle_system::alpha_change(self) * particle_system::lifetime(self);
    f32(b + 0x54) = particle_system::alpha_first(self);
    f32(b + 0x58) = particle_system::bright_change(self) * particle_system::lifetime(self);
    f32(b + 0x5C) = particle_system::bright_first(self);
    f32(b + 0x48) = particle_system::size_change(self) * particle_system::lifetime(self);
    f32(b + 0x4C) = particle_system::size_first(self);
    f32(b + 0x60) = particle_system::turn_change(self) * particle_system::lifetime(self);
    f32(b + 0x64) = particle_system::turn_first(self);
    f32(b + 0x48) = f32(self + 0x78) * r20;
    f32(b + 0x4C) = f32(self + 0x7C);
    Num r45 = f32(self + 0x8C);
    f32(b + 0x14) = r45;
    return ret_f(r45, v18);
}
DECOMP_PORT(002FE788, kDiffFloatRet)

// DustParticlesEmitSoon
static void decomp_002FE8C0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    particle_system::burst_due(self) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FE8C0, kDiffFloatRet)

// DustParticlesEmit
static void decomp_002FE8D0(void) {
    Frame frame(0xB0);
    int32_t v27 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    Num r23 = particle_system::burst_due(self);
    if (!(r23 < 0.9999999f)) {
        v27 = particle_system::per_burst(self);
        int32_t i = 0;
        if (v27 > 0) {
            int32_t v29 = particle_system::room(self);
            v27 = v29 < i32(self + 0xA0);
            if (v27 != 0) {
                for (;;) {
                    ++i;
                    int32_t v40 = v29 * 0x28 + particle_system::count(self);
                    int32_t v42 = i32(b + 8);
                    u64(v40) = u64(b);
                    i32(v40 + 8) = v42;
                    Num r44 = particle_system::spread_x(self);
                    Num r45 = particle_system::rise(self);
                    Num chance = call_f(f_0012F3C8, 0x2FE9A0, 0, Num(-r44), r44);
                    f32(v40 + 0xC) = f32(c) * particle_system::keeps_speed_x(self) + chance;
                    Num r55 = particle_system::spread_y(self);
                    Num chance2 = call_f(f_0012F3C8, 0x2FE9C4, 0, Num(-r55), r55);
                    f32(v40 + 0x10) = f32(c + 4) * particle_system::keeps_speed_y(self) + chance2;
                    Num r65 = particle_system::spread_z(self);
                    Num chance3 = call_f(f_0012F3C8, 0x2FE9E8, 0, Num(-r65), r65);
                    Num r70 = f32(c + 8);
                    Num r71 = particle_system::keeps_speed_z(self);
                    f32(v40 + 0x10) = f32(v40 + 0x10) + r45;
                    f32(v40 + 0x14) = r70 * r71 + chance3;
                    f32(v40 + 0x18) = call_f(f_002114D0, 0x2FEA0C);
                    i8(v40 + 0x1C) = call(f_0012F470, 0x2FEA20, 0, 0, 4);
                    i8(v40 + 0x1E) = 0xFF;
                    i8(v40 + 0x1D) = 0;
                    Num r87 = particle_system::turn_chance(self);
                    f32(v40 + 0x20) = x0 + call_f(f_0012F3C8, 0x2FEA40, 0, Num(-r87), r87);
                    r23 = call_f(f_0012F3C8, 0x2FEA60, 0, Num(0.0f), Num(6.283185f));
                    int32_t v101 = particle_system::per_burst(self);
                    v29 = particle_system::room(self) + 1;
                    f32(v40 + 0x24) = r23;
                    v27 = i < v101;
                    particle_system::room(self) = v29;
                    if (v27 == 0) break;
                    v27 = v29 < i32(self + 0xA0);
                    if (v27 == 0) break;
                }
            }
        }
    }
    return ret_f(r23, v27);
}
DECOMP_PORT(002FE8D0, kDiffFloatRet)

// DustParticlesStep
static void decomp_002FEAC8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r46;
    Num r11 = x0 - f32(self + 0x94);
    f32(self + 0x94) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = particle_system::burst_due(self);
        Num r22 = particle_system::bursts_per_step(self);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            particle_system::burst_due(self) = r25;
            r17 = r25;
        }
        int32_t v27 = particle_system::count(self);
        int32_t v28 = particle_system::room(self);
        Num r30 = f32(self + 0x94);
        particle_system::burst_due(self) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002F10D0, 0x2FEB70, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        particle_system::room(self) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FEBA8, Num(0.5f / ((f32(frame.sp) * f32(self + 0x78) + f32(self + 0x7C)) * 0.5f)));
            v14 = result();
            r46 = result_f();
            f32(self + 0x80) = r46 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FEAC8, 0)

// DustParticlesClear
static void decomp_002FEBD0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    particle_system::particles(self) = 0;
    particle_system::room(self) = 0;
    return;
}
DECOMP_PORT(002FEBD0, 0)

// DustParticlesFreeTable
static void decomp_002FEBE0(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = particle_system::count(self);
    if (v6 == 0) {
        particle_system::count(self) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2FEC04, v6);
        particle_system::count(self) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002FEBE0, 0)

// FadingParticlesGetType
static void decomp_002FEC18(void) {
    const int32_t self = arg(0);
    return ret(particle_system::type(self));
}
DECOMP_PORT(002FEC18, 0)

// FadingParticlesGetGenericKind
static void decomp_002FEC20(void) {
    return ret(0);
}
DECOMP_PORT(002FEC20, 0)

// FadingParticlesGetCount
static void decomp_002FEC28(void) {
    const int32_t self = arg(0);
    return ret(particle_system::particles(self));
}
DECOMP_PORT(002FEC28, 0)

// FadingParticlesGetSettings
static void decomp_002FEC30(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = particle_system::bursts_per_step(self);
    i32(b) = particle_system::count(self);
    int32_t v6 = particle_system::type(self);
    int32_t v7 = particle_system::per_burst(self);
    f32(b + 8) = r3;
    i32(b + 0xC) = v7;
    i32(b + 0x10) = v6;
    int32_t v9 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v9;
    int32_t v11 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v11;
    int32_t v16 = i32(self + 0x3C);
    f32(b + 0x30) = particle_system::rise(self);
    int32_t v17 = i32(self + 0x34);
    Num r18 = particle_system::turn_chance(self);
    i32(b + 0x6C) = v17;
    f32(b + 0x34) = r18;
    i32(b + 0x70) = v16;
    Num r19 = particle_system::lifetime(self);
    f32(b + 4) = r19;
    f32(b + 0x38) = particle_system::drift(self) * 0.101936795f;
    f32(b + 0x40) = particle_system::drag(self);
    f32(b + 0x3C) = particle_system::wind(self);
    f32(b + 0x44) = particle_system::alpha_change(self);
    f32(b + 0x50) = particle_system::alpha_first(self);
    f32(b + 0x54) = particle_system::bright_change(self);
    f32(b + 0x58) = particle_system::bright_first(self) * particle_system::lifetime(self);
    f32(b + 0x5C) = particle_system::size_change(self);
    f32(b + 0x48) = particle_system::size_first(self) * particle_system::lifetime(self);
    Num r34 = particle_system::turn_change(self);
    i32(b + 0x60) = 0;
    f32(b + 0x4C) = r34;
    i32(b + 0x64) = 0;
    Num r36 = particle_system::turn_first(self) * r19;
    f32(b + 0x48) = r36;
    f32(b + 0x4C) = f32(self + 0x78);
    return ret_f(r36, v17);
}
DECOMP_PORT(002FEC30, kDiffFloatRet)

// FadingParticlesEmitSoon
static void decomp_002FED40(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    particle_system::burst_due(self) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FED40, kDiffFloatRet)

// FadingParticlesEmit
static void decomp_002FED50(void) {
    Frame frame(0xB0);
    int32_t v27 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    if (!(particle_system::burst_due(self) < 0.9999999f)) {
        v27 = particle_system::per_burst(self);
        int32_t i = 0;
        if (v27 > 0) {
            int32_t v29 = particle_system::particles(self);
            v27 = v29 < particle_system::count(self);
            if (v27 != 0) {
                int32_t v34 = i32(self + 0x90);
                for (;;) {
                    ++i;
                    int32_t v37 = v29 * 0x20 + v34;
                    int32_t v39 = i32(b + 8);
                    u64(v37) = u64(b);
                    i32(v37 + 8) = v39;
                    Num r41 = particle_system::spread_x(self);
                    Num r42 = particle_system::rise(self);
                    Num chance = call_f(f_0012F3C8, 0x2FEE1C, 0, Num(-r41), r41);
                    f32(v37 + 0xC) = f32(c) * particle_system::keeps_speed_x(self) + x0 * chance;
                    Num r53 = particle_system::spread_y(self);
                    Num chance2 = call_f(f_0012F3C8, 0x2FEE44, 0, Num(-r53), r53);
                    f32(v37 + 0x10) = f32(c + 4) * particle_system::keeps_speed_y(self) + x0 * chance2;
                    Num r64 = particle_system::spread_z(self);
                    Num chance3 = call_f(f_0012F3C8, 0x2FEE6C, 0, Num(-r64), r64);
                    Num r69 = f32(c + 8);
                    Num r71 = particle_system::keeps_speed_z(self);
                    f32(v37 + 0x10) = f32(v37 + 0x10) + x0 * r42;
                    f32(v37 + 0x14) = r69 * r71 + x0 * chance3;
                    f32(v37 + 0x18) = call_f(f_002114D0, 0x2FEE98);
                    i8(v37 + 0x1C) = call(f_0012F470, 0x2FEEAC, 0, 0, 4);
                    i8(v37 + 0x1E) = 0xFF;
                    i8(v37 + 0x1D) = 0;
                    v29 = particle_system::particles(self) + 1;
                    v27 = i < particle_system::per_burst(self);
                    particle_system::particles(self) = v29;
                    if (v27 == 0) break;
                    v27 = v29 < particle_system::count(self);
                    if (v27 == 0) break;
                    v34 = i32(self + 0x90);
                }
            }
        }
    }
    return ret(v27);
}
DECOMP_PORT(002FED50, 0)

// FadingParticlesStep
static void decomp_002FEF20(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r46;
    Num r11 = x0 - f32(self + 0x8C);
    f32(self + 0x8C) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = particle_system::burst_due(self);
        Num r22 = particle_system::bursts_per_step(self);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            particle_system::burst_due(self) = r25;
            r17 = r25;
        }
        int32_t v27 = i32(self + 0x90);
        int32_t v28 = particle_system::particles(self);
        Num r30 = f32(self + 0x8C);
        particle_system::burst_due(self) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002F8280, 0x2FEFC8, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        particle_system::particles(self) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FF000, Num(0.5f / ((f32(frame.sp) * particle_system::turn_first(self) + f32(self + 0x78)) * 0.5f)));
            v14 = result();
            r46 = result_f();
            f32(self + 0x7C) = r46 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FEF20, 0)

// FadingParticlesClear
static void decomp_002FF028(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x8C) = 0;
    particle_system::particles(self) = 0;
    return;
}
DECOMP_PORT(002FF028, 0)

// FadingParticlesFreeTable
static void decomp_002FF038(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x90);
    if (v6 == 0) {
        particle_system::time(self) = 0.0f;
    } else {
        v7 = call(f_0012DC38, 0x2FF05C, v6);
        particle_system::time(self) = 0.0f;
    }
    return ret(v7);
}
DECOMP_PORT(002FF038, 0)

// RotatingParticlesGetType
static void decomp_002FF070(void) {
    const int32_t self = arg(0);
    return ret(particle_system::type(self));
}
DECOMP_PORT(002FF070, 0)

// RotatingParticlesGetGenericKind
static void decomp_002FF078(void) {
    return ret(0);
}
DECOMP_PORT(002FF078, 0)

// RotatingParticlesGetCount
static void decomp_002FF080(void) {
    const int32_t self = arg(0);
    return ret(particle_system::count(self));
}
DECOMP_PORT(002FF080, 0)

// RotatingParticlesGetSettings
static void decomp_002FF088(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = particle_system::bursts_per_step(self);
    i32(b) = particle_system::room(self);
    int32_t v6 = particle_system::type(self);
    int32_t v7 = particle_system::per_burst(self);
    f32(b + 8) = r3;
    i32(b + 0xC) = v7;
    i32(b + 0x10) = v6;
    int32_t v9 = i32(self + 0x1C);
    u64(b + 0x24) = u64(self + 0x14);
    i32(b + 0x2C) = v9;
    int32_t v11 = i32(self + 0x28);
    u64(b + 0x18) = u64(self + 0x20);
    i32(b + 0x20) = v11;
    int32_t v16 = i32(self + 0x3C);
    f32(b + 0x30) = particle_system::rise(self);
    int32_t v17 = i32(self + 0x34);
    Num r18 = particle_system::turn_chance(self);
    i32(b + 0x6C) = v17;
    f32(b + 0x34) = r18;
    i32(b + 0x70) = v16;
    Num r19 = particle_system::lifetime(self);
    f32(b + 4) = r19;
    f32(b + 0x38) = particle_system::fall(self) * 0.101936795f;
    f32(b + 0x40) = particle_system::drift(self);
    f32(b + 0x3C) = particle_system::drag(self);
    f32(b + 0x44) = particle_system::wind(self);
    f32(b + 0x50) = particle_system::alpha_change(self) * particle_system::lifetime(self);
    f32(b + 0x54) = particle_system::alpha_first(self);
    f32(b + 0x58) = particle_system::bright_change(self) * particle_system::lifetime(self);
    f32(b + 0x5C) = particle_system::bright_first(self);
    f32(b + 0x48) = particle_system::size_change(self) * particle_system::lifetime(self);
    f32(b + 0x4C) = particle_system::size_first(self);
    f32(b + 0x60) = particle_system::turn_change(self) * particle_system::lifetime(self);
    f32(b + 0x64) = particle_system::turn_first(self);
    Num r42 = f32(self + 0x78) * r19;
    f32(b + 0x48) = r42;
    f32(b + 0x4C) = f32(self + 0x7C);
    return ret_f(r42, v17);
}
DECOMP_PORT(002FF088, kDiffFloatRet)

// RotatingParticlesEmitSoon
static void decomp_002FF1B0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    particle_system::burst_due(self) = 1.0f;
    return ret_f(1.0f);
}
DECOMP_PORT(002FF1B0, kDiffFloatRet)

// RotatingParticlesEmit
static void decomp_002FF1C0(void) {
    Frame frame(0xB0);
    int32_t v27 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    Num r23 = particle_system::burst_due(self);
    if (!(r23 < 0.9999999f)) {
        v27 = particle_system::per_burst(self);
        int32_t i = 0;
        if (v27 > 0) {
            int32_t v29 = particle_system::count(self);
            v27 = v29 < particle_system::room(self);
            if (v27 != 0) {
                for (;;) {
                    ++i;
                    int32_t v40 = v29 * 0x28 + particle_system::particles(self);
                    int32_t v42 = i32(b + 8);
                    u64(v40) = u64(b);
                    i32(v40 + 8) = v42;
                    Num r44 = particle_system::spread_x(self);
                    Num r45 = particle_system::rise(self);
                    Num chance = call_f(f_0012F3C8, 0x2FF290, 0, Num(-r44), r44);
                    f32(v40 + 0xC) = f32(c) * particle_system::keeps_speed_x(self) + chance;
                    Num r55 = particle_system::spread_y(self);
                    Num chance2 = call_f(f_0012F3C8, 0x2FF2B4, 0, Num(-r55), r55);
                    f32(v40 + 0x10) = f32(c + 4) * particle_system::keeps_speed_y(self) + chance2;
                    Num r65 = particle_system::spread_z(self);
                    Num chance3 = call_f(f_0012F3C8, 0x2FF2D8, 0, Num(-r65), r65);
                    Num r70 = f32(c + 8);
                    Num r71 = particle_system::keeps_speed_z(self);
                    f32(v40 + 0x10) = f32(v40 + 0x10) + r45;
                    f32(v40 + 0x14) = r70 * r71 + chance3;
                    f32(v40 + 0x18) = call_f(f_002114D0, 0x2FF2FC);
                    i8(v40 + 0x1C) = call(f_0012F470, 0x2FF310, 0, 0, 4);
                    i8(v40 + 0x1E) = 0xFF;
                    i8(v40 + 0x1D) = 0;
                    Num r87 = particle_system::turn_chance(self);
                    f32(v40 + 0x20) = x0 + call_f(f_0012F3C8, 0x2FF330, 0, Num(-r87), r87);
                    r23 = call_f(f_0012F3C8, 0x2FF350, 0, Num(0.0f), Num(6.283185f));
                    int32_t v101 = particle_system::per_burst(self);
                    v29 = particle_system::count(self) + 1;
                    f32(v40 + 0x24) = r23;
                    v27 = i < v101;
                    particle_system::count(self) = v29;
                    if (v27 == 0) break;
                    v27 = v29 < particle_system::room(self);
                    if (v27 == 0) break;
                }
            }
        }
    }
    return ret_f(r23, v27);
}
DECOMP_PORT(002FF1C0, kDiffFloatRet)

// RotatingParticlesStep
static void decomp_002FF3B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v14;
    Num r46;
    Num r11 = x0 - particle_system::time(self);
    particle_system::time(self) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = particle_system::burst_due(self);
        Num r22 = particle_system::bursts_per_step(self);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            particle_system::burst_due(self) = r25;
            r17 = r25;
        }
        int32_t v27 = particle_system::particles(self);
        int32_t v28 = particle_system::count(self);
        Num r30 = particle_system::time(self);
        particle_system::burst_due(self) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002F10D0, 0x2FF460, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        particle_system::count(self) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FF498, Num(0.5f / ((f32(frame.sp) * f32(self + 0x78) + f32(self + 0x7C)) * 0.5f)));
            v14 = result();
            r46 = result_f();
            f32(self + 0x80) = r46 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FF3B8, 0)

// RotatingParticlesClear
static void decomp_002FF4C0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    particle_system::time(self) = 0.0f;
    particle_system::count(self) = 0;
    return;
}
DECOMP_PORT(002FF4C0, 0)

// RotatingParticlesFreeTable
static void decomp_002FF4D0(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = particle_system::particles(self);
    if (v6 == 0) {
        particle_system::particles(self) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2FF4F4, v6);
        particle_system::particles(self) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002FF4D0, 0)

// ParticlesStaticInit
static void decomp_002FF508(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2FF51C, 0x4AE6C0));
}
DECOMP_PORT(002FF508, 0)

// GenericFireStep
static void decomp_002FF528(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r45;
    int32_t v14;
    Num r11 = x0 - f32(self + 0x98);
    f32(self + 0x98) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = f32(self + 0xC);
        Num r22 = f32(self + 8);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            f32(self + 0xC) = r25;
            r17 = r25;
        }
        int32_t v27 = i32(self + 0x9C);
        int32_t v28 = i32(self + 0xA0);
        Num r30 = f32(self + 0x98);
        f32(self + 0xC) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002F1540, 0x2FF5D0, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        i32(self + 0xA0) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FF604, Num(0.5f / (f32(frame.sp) * sqrt(to_float(i32(self + 0x90))))));
            v14 = result();
            r45 = result_f();
            f32(self + 0x80) = r45 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FF528, 0)

// GenericSmokeStep
static void decomp_002FF630(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r41;
    int32_t v14;
    Num r11 = x0 - f32(self + 0xA4);
    f32(self + 0xA4) = x0;
    if (!(abs(r11) <= 1.1920929e-07f)) {
        Num r17 = f32(self + 0xC);
        Num r22 = f32(self + 8);
        if (0.9999999f < r17) {
            Num r25 = r17 - 1.0f;
            f32(self + 0xC) = r25;
            r17 = r25;
        }
        int32_t v27 = i32(self + 0xA8);
        int32_t v28 = i32(self + 0xAC);
        Num r30 = f32(self + 0xA4);
        f32(self + 0xC) = r17 + r22;
        i32(frame.sp) = 0;
        v14 = call(f_002F1540, 0x2FF6D8, v27, v27, v28, self + 0x44, frame.sp, r30, r11);
        i32(self + 0xAC) = v14;
        if (v14 > 0) {
            call(f_0039C890, 0x2FF6F8, Num(0.5f / f32(frame.sp)));
            v14 = result();
            r41 = result_f();
            f32(self + 0x80) = r41 * 1.442695f;
        }
    } else {
        v14 = 1;
    }
    return ret(v14);
}
DECOMP_PORT(002FF630, 0)

// FireParticlesFreeTable
static void decomp_002FF720(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x9C);
    if (v6 == 0) {
        i32(self + 0x9C) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2FF744, v6);
        i32(self + 0x9C) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002FF720, 0)

// FireParticlesMakeTable
static void decomp_002FF758(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v15;
    v15 = call(f_0012E7D0, 0x2FF788, b * 0x2C, 0x420C90 /* "particle tab" */);
    v18 = v15;
    v19 = b - 1;
    if (b != 0) {
        v15 = ~v19;
        v20 = v15 & 3;
        if (v20 != 0) {
            v15 = 1;
            if (v20 < 3) {
                v15 = v15 < v20;
                v19 = (v15 == 0 ? b - 2 : v19) - 1;
            }
            --v19;
            if (v19 == -1) {
                i32(self + 0xA4) = b;
                goto L2FF7F0;
            }
        }
        for (;;) {
            v19 -= 4;
            if (v19 == -1) break;
        }
    }
    i32(self + 0xA4) = b;
L2FF7F0:
    i32(self + 0x9C) = v18;
    i32(self + 0xA0) = 0;
    return ret(v15);
}
DECOMP_PORT(002FF758, 0)

// SmokeCloudParticlesFreeTable
static void decomp_002FF810(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0xA8);
    if (v6 == 0) {
        i32(self + 0xA8) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2FF834, v6);
        i32(self + 0xA8) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002FF810, 0)

// SmokeCloudParticlesMakeTable
static void decomp_002FF848(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v15;
    v15 = call(f_0012E7D0, 0x2FF878, b * 0x2C, 0x420C90 /* "particle tab" */);
    v18 = v15;
    v19 = b - 1;
    if (b != 0) {
        v15 = ~v19;
        v20 = v15 & 3;
        if (v20 != 0) {
            v15 = 1;
            if (v20 < 3) {
                v15 = v15 < v20;
                v19 = (v15 == 0 ? b - 2 : v19) - 1;
            }
            --v19;
            if (v19 == -1) {
                i32(self + 0xB0) = b;
                goto L2FF8E0;
            }
        }
        for (;;) {
            v19 -= 4;
            if (v19 == -1) break;
        }
    }
    i32(self + 0xB0) = b;
L2FF8E0:
    i32(self + 0xA8) = v18;
    i32(self + 0xAC) = 0;
    return ret(v15);
}
DECOMP_PORT(002FF848, 0)

// RotatingParticlesMakeTable
static void decomp_002FF900(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v15;
    v15 = call(f_0012E7D0, 0x2FF930, b * 0x28, 0x420C90 /* "particle tab" */);
    v18 = v15;
    v19 = b - 1;
    if (b != 0) {
        v15 = ~v19;
        v20 = v15 & 3;
        if (v20 != 0) {
            v15 = 1;
            if (v20 < 3) {
                v15 = v15 < v20;
                v19 = (v15 == 0 ? b - 2 : v19) - 1;
            }
            --v19;
            if (v19 == -1) {
                particle_system::room(self) = b;
                goto L2FF998;
            }
        }
        for (;;) {
            v19 -= 4;
            if (v19 == -1) break;
        }
    }
    particle_system::room(self) = b;
L2FF998:
    particle_system::particles(self) = v18;
    particle_system::count(self) = 0;
    return ret(v15);
}
DECOMP_PORT(002FF900, 0)

// FadingParticlesMakeTable
static void decomp_002FF9B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v17;
    int32_t v12;
    int32_t v15;
    v12 = call(f_0012E7D0, 0x2FF9E0, b * 0x20, 0x420C90 /* "particle tab" */);
    v15 = v12;
    v16 = b - 1;
    if (b != 0) {
        v12 = ~v16;
        v17 = v12 & 3;
        if (v17 != 0) {
            v12 = 1;
            if (v17 < 3) {
                v12 = v12 < v17;
                v16 = (v12 == 0 ? b - 2 : v16) - 1;
            }
            --v16;
            if (v16 == -1) {
                particle_system::count(self) = b;
                goto L2FFA48;
            }
        }
        for (;;) {
            v16 -= 4;
            if (v16 == -1) break;
        }
    }
    particle_system::count(self) = b;
L2FFA48:
    i32(self + 0x90) = v15;
    particle_system::particles(self) = 0;
    return ret(v12);
}
DECOMP_PORT(002FF9B8, 0)

// DustParticlesMakeTable
static void decomp_002FFA68(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v15;
    v15 = call(f_0012E7D0, 0x2FFA98, b * 0x28, 0x420C90 /* "particle tab" */);
    v18 = v15;
    v19 = b - 1;
    if (b != 0) {
        v15 = ~v19;
        v20 = v15 & 3;
        if (v20 != 0) {
            v15 = 1;
            if (v20 < 3) {
                v15 = v15 < v20;
                v19 = (v15 == 0 ? b - 2 : v19) - 1;
            }
            --v19;
            if (v19 == -1) {
                i32(self + 0xA0) = b;
                goto L2FFB00;
            }
        }
        for (;;) {
            v19 -= 4;
            if (v19 == -1) break;
        }
    }
    i32(self + 0xA0) = b;
L2FFB00:
    particle_system::count(self) = v18;
    particle_system::room(self) = 0;
    return ret(v15);
}
DECOMP_PORT(002FFA68, 0)

// ColorBlurredParticlesMakeTable
static void decomp_002FFB20(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v15;
    v15 = call(f_0012E7D0, 0x2FFB50, b * 0x24, 0x420C90 /* "particle tab" */);
    v18 = v15;
    v19 = b - 1;
    if (b != 0) {
        v15 = ~v19;
        v20 = v15 & 3;
        if (v20 != 0) {
            v15 = 1;
            if (v20 < 3) {
                v15 = v15 < v20;
                v19 = (v15 == 0 ? b - 2 : v19) - 1;
            }
            --v19;
            if (v19 == -1) {
                i32(self + 0x170) = b;
                goto L2FFBB8;
            }
        }
        for (;;) {
            v19 -= 4;
            if (v19 == -1) break;
        }
    }
    i32(self + 0x170) = b;
L2FFBB8:
    i32(self + 0x168) = v18;
    i32(self + 0x16C) = 0;
    return ret(v15);
}
DECOMP_PORT(002FFB20, 0)

// ColorParticlesMakeTable
static void decomp_002FFBD8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v15;
    v15 = call(f_0012E7D0, 0x2FFC08, b * 0x24, 0x420C90 /* "particle tab" */);
    v18 = v15;
    v19 = b - 1;
    if (b != 0) {
        v15 = ~v19;
        v20 = v15 & 3;
        if (v20 != 0) {
            v15 = 1;
            if (v20 < 3) {
                v15 = v15 < v20;
                v19 = (v15 == 0 ? b - 2 : v19) - 1;
            }
            --v19;
            if (v19 == -1) {
                particle_system::room(self) = b;
                goto L2FFC70;
            }
        }
        for (;;) {
            v19 -= 4;
            if (v19 == -1) break;
        }
    }
    particle_system::room(self) = b;
L2FFC70:
    particle_system::particles(self) = v18;
    particle_system::count(self) = 0;
    return ret(v15);
}
DECOMP_PORT(002FFBD8, 0)

// NonsquareParticlesMakeTable
static void decomp_002FFC90(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v17;
    int32_t v12;
    int32_t v15;
    v12 = call(f_0012E7D0, 0x2FFCB8, b * 0x20, 0x420C90 /* "particle tab" */);
    v15 = v12;
    v16 = b - 1;
    if (b != 0) {
        v12 = ~v16;
        v17 = v12 & 3;
        if (v17 != 0) {
            v12 = 1;
            if (v17 < 3) {
                v12 = v12 < v17;
                v16 = (v12 == 0 ? b - 2 : v16) - 1;
            }
            --v16;
            if (v16 == -1) {
                i32(self + 0xA4) = b;
                goto L2FFD20;
            }
        }
        for (;;) {
            v16 -= 4;
            if (v16 == -1) break;
        }
    }
    i32(self + 0xA4) = b;
L2FFD20:
    particle_system::room(self) = v15;
    i32(self + 0xA0) = 0;
    return ret(v12);
}
DECOMP_PORT(002FFC90, 0)

// BlurredParticlesMakeTable
static void decomp_002FFD40(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v17;
    int32_t v12;
    int32_t v15;
    v12 = call(f_0012E7D0, 0x2FFD68, b * 0x20, 0x420C90 /* "particle tab" */);
    v15 = v12;
    v16 = b - 1;
    if (b != 0) {
        v12 = ~v16;
        v17 = v12 & 3;
        if (v17 != 0) {
            v12 = 1;
            if (v17 < 3) {
                v12 = v12 < v17;
                v16 = (v12 == 0 ? b - 2 : v16) - 1;
            }
            --v16;
            if (v16 == -1) {
                i32(self + 0x170) = b;
                goto L2FFDD0;
            }
        }
        for (;;) {
            v16 -= 4;
            if (v16 == -1) break;
        }
    }
    i32(self + 0x170) = b;
L2FFDD0:
    i32(self + 0x168) = v15;
    i32(self + 0x16C) = 0;
    return ret(v12);
}
DECOMP_PORT(002FFD40, 0)

// AnimatedParticlesMakeTable
static void decomp_002FFDF0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v17;
    int32_t v12;
    int32_t v15;
    v12 = call(f_0012E7D0, 0x2FFE18, b * 0x20, 0x420C90 /* "particle tab" */);
    v15 = v12;
    v16 = b - 1;
    if (b != 0) {
        v12 = ~v16;
        v17 = v12 & 3;
        if (v17 != 0) {
            v12 = 1;
            if (v17 < 3) {
                v12 = v12 < v17;
                v16 = (v12 == 0 ? b - 2 : v16) - 1;
            }
            --v16;
            if (v16 == -1) {
                i32(self + 0xA4) = b;
                goto L2FFE80;
            }
        }
        for (;;) {
            v16 -= 4;
            if (v16 == -1) break;
        }
    }
    i32(self + 0xA4) = b;
L2FFE80:
    particle_system::room(self) = v15;
    i32(self + 0xA0) = 0;
    return ret(v12);
}
DECOMP_PORT(002FFDF0, 0)

// SmokeParticlesMakeTable
static void decomp_002FFEA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v15;
    v15 = call(f_0012E7D0, 0x2FFED0, b * 0x28, 0x420C90 /* "particle tab" */);
    v18 = v15;
    v19 = b - 1;
    if (b != 0) {
        v15 = ~v19;
        v20 = v15 & 3;
        if (v20 != 0) {
            v15 = 1;
            if (v20 < 3) {
                v15 = v15 < v20;
                v19 = (v15 == 0 ? b - 2 : v19) - 1;
            }
            --v19;
            if (v19 == -1) {
                i32(self + 0xB0) = b;
                goto L2FFF38;
            }
        }
        for (;;) {
            v19 -= 4;
            if (v19 == -1) break;
        }
    }
    i32(self + 0xB0) = b;
L2FFF38:
    i32(self + 0xA8) = v18;
    i32(self + 0xAC) = 0;
    return ret(v15);
}
DECOMP_PORT(002FFEA0, 0)

// StdParticlesMakeTable
static void decomp_002FFF58(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v17;
    int32_t v12;
    int32_t v15;
    v12 = call(f_0012E7D0, 0x2FFF80, b * 0x20, 0x420C90 /* "particle tab" */);
    v15 = v12;
    v16 = b - 1;
    if (b != 0) {
        v12 = ~v16;
        v17 = v12 & 3;
        if (v17 != 0) {
            v12 = 1;
            if (v17 < 3) {
                v12 = v12 < v17;
                v16 = (v12 == 0 ? b - 2 : v16) - 1;
            }
            --v16;
            if (v16 == -1) {
                particle_system::room(self) = b;
                goto L2FFFE8;
            }
        }
        for (;;) {
            v16 -= 4;
            if (v16 == -1) break;
        }
    }
    particle_system::room(self) = b;
L2FFFE8:
    particle_system::particles(self) = v15;
    particle_system::count(self) = 0;
    return ret(v12);
}
DECOMP_PORT(002FFF58, 0)

// RotatingSpewKeep
static void decomp_00300008(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t v21 = i32(self + 0xA0);
    int32_t v23 = v21 < i32(self + 0xA4);
    if (v23 != 0) {
        int32_t v31 = v21 * 0x2C + i32(self + 0x9C);
        int32_t v34 = i32(b + 8);
        u64(v31) = u64(b);
        i32(v31 + 8) = v34;
        int32_t v37 = i32(c + 8);
        u64(v31 + 0xC) = u64(c);
        i32(v31 + 0x14) = v37;
        Num r41 = call_f(f_002114D0, 0x3000A0);
        int32_t v44 = i32(self + 0x3C);
        f32(v31 + 0x18) = r41;
        f32(v31 + 0x20) = x1;
        f32(v31 + 0x24) = x2;
        f32(v31 + 0x1C) = 1.0f / x0;
        if (v44 == 0) {
            i8(v31 + 0x28) = 0;
        } else {
            i8(v31 + 0x28) = call(f_002E8718, 0x3000CC, i32(self + 0x34));
        }
        i8(v31 + 0x29) = call(f_0012F470, 0x3000EC, 0, 0, 4);
        int32_t v65 = to_int(x4 * 255.0f);
        int32_t v67 = to_int(x3 * 255.0f);
        int32_t v69 = 0 >= v65 ? 0 : v65;
        int32_t v72 = 0 >= v67 ? 0 : v67;
        i8(v31 + 0x2B) = 0xFE >= v69 ? v69 : 0xFF;
        i8(v31 + 0x2A) = 0xFE >= v72 ? v72 : 0xFF;
        v23 = i32(self + 0xA0) + 1;
        i32(self + 0xA0) = v23;
    }
    return ret(v23);
}
DECOMP_PORT(00300008, 0)

// FadingSpewKeep
static void decomp_00300180(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t v21 = i32(self + 0xAC);
    int32_t v23 = v21 < i32(self + 0xB0);
    if (v23 != 0) {
        int32_t v31 = v21 * 0x2C + i32(self + 0xA8);
        int32_t v34 = i32(b + 8);
        u64(v31) = u64(b);
        i32(v31 + 8) = v34;
        int32_t v37 = i32(c + 8);
        u64(v31 + 0xC) = u64(c);
        i32(v31 + 0x14) = v37;
        Num r41 = call_f(f_002114D0, 0x300218);
        int32_t v44 = i32(self + 0x3C);
        f32(v31 + 0x18) = r41;
        f32(v31 + 0x20) = x1;
        f32(v31 + 0x24) = x2;
        f32(v31 + 0x1C) = 1.0f / x0;
        if (v44 == 0) {
            i8(v31 + 0x28) = 0;
        } else {
            i8(v31 + 0x28) = call(f_002E8718, 0x300244, i32(self + 0x34));
        }
        i8(v31 + 0x29) = call(f_0012F470, 0x300264, 0, 0, 4);
        int32_t v65 = to_int(x4 * 255.0f);
        int32_t v67 = to_int(x3 * 255.0f);
        int32_t v69 = 0 >= v65 ? 0 : v65;
        int32_t v72 = 0 >= v67 ? 0 : v67;
        i8(v31 + 0x2B) = 0xFE >= v69 ? v69 : 0xFF;
        i8(v31 + 0x2A) = 0xFE >= v72 ? v72 : 0xFF;
        v23 = i32(self + 0xAC) + 1;
        i32(self + 0xAC) = v23;
    }
    return ret(v23);
}
DECOMP_PORT(00300180, 0)

// ParticleFramesPerSide
static void decomp_003002F8(void) {
    Frame frame(0x30);
    const int32_t b = arg(1);
    int32_t v11 = 4;
    if ((uint32_t)(i32(b + 0x10) - 3) < (uint32_t)2) {
        int32_t v12 = i32(b + 0x6C);
        if (v12 != v11) {
            int32_t v15 = 2;
            if (v12 >= 4) {
                int32_t v18 = 2;
                int32_t i = 2;
                for (;;) {
                    v18 += 2;
                    if (i >= 4) {
                        v15 = i * 2;
                        break;
                    }
                    v15 = v18;
                    int32_t v21 = 1 << (v15 & 0x1F);
                    v11 = v12 < v21;
                    if (v21 == v12) return ret(v11);
                    ++i;
                    if (v11 != 0) break;
                }
            }
            call(f_00331E48, 0x300384, 0x420C60 /* "particle: num_frames=%d is totally invalid!!!" */, v12);
            v11 = 1 << (v15 & 0x1F);
            i32(b + 0x6C) = v11;
        }
    }
    return ret(v11);
}
DECOMP_PORT(003002F8, kDiffNoResult)

// ParticleMakeRound
static void decomp_003003A8(void) {
    const int32_t b = arg(1);
    // reads register 2 on entry: v3
    f32(b + 0x20) = f32(b + 0x18);
    f32(b + 0x2C) = f32(b + 0x24);
    return;
}
DECOMP_PORT(003003A8, kDiffNoResult)

// ParticleDebugApply
static void decomp_003003C0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v50;
    Num r24;
    if (!(abs(f32(b + 0x18) - f32(b + 0x20)) <= 1.1920929e-07f)) {
        int32_t v31 = call_at(i32(i32(self) + 0xC), 0x30043C, self, b);
        call(f_00331E48, 0x300448, 0x420BE0 /* "particle: %s.random_spread.{x,z} are asymmetrical -- averagi" */, v31);
        f32(b + 0x18) = (f32(b + 0x18) + f32(b + 0x20)) * 0.5f;
        r24 = f32(b + 0x24);
    } else {
        r24 = f32(b + 0x24);
    }
    if (!(abs(r24 - f32(b + 0x2C)) <= 1.1920929e-07f)) {
        int32_t v59 = call_at(i32(i32(self) + 0xC), 0x3004AC, self);
        v50 = call(f_00331E48, 0x3004B8, 0x420C20 /* "particle: %s.v_scale.{x,z} are asymmetrical -- averaging" */, v59);
        f32(b + 0x24) = (f32(b + 0x24) + f32(b + 0x2C)) * 0.5f;
    } else {
        v50 = 1;
    }
    return ret(v50);
}
DECOMP_PORT(003003C0, kDiffNoResult)

// ParticleDebugMenuRead
static void decomp_00300500(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_003003A8, 0x300520, kKeep, self + 0x90);
    call(f_003002F8, 0x30052C, kKeep, self + 0x90);
    int32_t v17 = i32(self + 0x88);
    return ret(call_at(i32(i32(v17) + 0x24), 0x300540, v17, self + 0x90));
}
DECOMP_PORT(00300500, 0)

// ParticleDebugMenuApply
static void decomp_00300558(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
    uint64_t v12;
    int32_t v13;
    int32_t v1 = self + 0x90;
    int32_t v2 = self + 0x110;
    if (((v2 | v1) & 7) == 0) {
        for (;;) {
            v9 = u64(v2);
            v10 = u64(v2 + 8);
            v11 = u64(v2 + 0x10);
            v12 = u64(v2 + 0x18);
            u64(v1) = v9;
            u64(v1 + 8) = v10;
            u64(v1 + 0x10) = v11;
            u64(v1 + 0x18) = v12;
            v2 += 0x20;
            v1 += 0x20;
            if (v2 == self + 0x190) {
                v13 = i32(self);
                break;
            }
        }
    } else {
        for (;;) {
            v9 = u64(v2);
            v10 = u64(v2 + 8);
            v11 = u64(v2 + 0x10);
            v12 = u64(v2 + 0x18);
            u64(v1) = v9;
            u64(v1 + 8) = v10;
            u64(v1 + 0x10) = v11;
            u64(v1 + 0x18) = v12;
            v2 += 0x20;
            v1 += 0x20;
            if (v2 == self + 0x190) {
                v13 = i32(self);
                break;
            }
        }
    }
    return ret(call_at(i32(v13 + 0x1C), 0x30061C, self, v1, v9, v10, v11, v12));
}
DECOMP_PORT(00300558, 0)

// ParticleDebugMenuLineCount
static void decomp_00300628(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v7 = 0;
    int32_t i = 0;
    if (i32(self + 0x84) > 0) {
        for (;;) {
            int32_t v15 = i32(self + i * 4 + 4);
            ++i;
            v7 = v7 + call_at(i32(i32(v15) + 0x18), 0x300674, v15) + 1;
            if (i >= i32(self + 0x84)) break;
        }
    }
    return ret(v7);
}
DECOMP_PORT(00300628, 0)

// ParticleDebugMenuInit
static void decomp_003006A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x421168;
    call(f_003A5FD0, 0x3006DC, self + 0x90, 0, 0x80);
    call(f_003A5FD0, 0x3006EC, self + 0x110, 0, 0x80);
    call(f_003A5FD0, 0x3006FC, self + 4, 0, 0x80);
    i32(self + 0x88) = b;
    i32(self + 0x84) = 0;
    i32(self + 0x8C) = 0;
    call(f_002F3060, 0x300710, self);
    return ret(self);
}
DECOMP_PORT(003006A8, 0)

// DebugHeapFreeSwitchLine
static void decomp_00300728(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v29;
    int32_t v6 = i32(0x3D94CC);
    int32_t v14 = call(f_00303690, 0x30075C, v6, self);
    int32_t v18 = i32(v6 + 0xC);
    int32_t v19 = v6 + 8;
    if (v18 != 0) {
        if (v18 != v14) {
            int32_t v21 = i32(v6 + 0xC);
            for (;;) {
                int32_t v22 = i32(v21 + 8);
                int32_t v23 = v21 + 8;
                if (v22 == 0) break;
                if (v22 == v14) {
                    i32(v21 + 8) = i32(v14 + 8);
                    break;
                }
                v21 = i32(v23);
            }
        } else {
            v19 = v6 + 8;
            i32(v6 + 0xC) = i32(v14 + 8);
        }
    }
    int32_t v26 = v19;
    i32(v14 + 8) = i32(v6 + 8);
    i32(v6 + 8) = v14;
    for (;;) {
        int32_t v28 = v19;
        for (;;) {
            v29 = i32(v28);
            if (v29 == 0) return ret(v29);
            v36 = v26;
            if (call(f_00303650, 0x3007E0, v6, i32(v26), v29) != 0) {
                v26 = call(f_003035E8, 0x3007F8, v6, v36, v28);
                break;
            }
            v28 = i32(v28) + 8;
        }
    }
}
DECOMP_PORT(00300728, 0)

// DebugHeapFreeSwitchLine2
static void decomp_00300828(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v29;
    int32_t v6 = i32(0x3D94CC);
    int32_t v14 = call(f_00303690, 0x30085C, v6, self);
    int32_t v18 = i32(v6 + 0xC);
    int32_t v19 = v6 + 8;
    if (v18 != 0) {
        if (v18 != v14) {
            int32_t v21 = i32(v6 + 0xC);
            for (;;) {
                int32_t v22 = i32(v21 + 8);
                int32_t v23 = v21 + 8;
                if (v22 == 0) break;
                if (v22 == v14) {
                    i32(v21 + 8) = i32(v14 + 8);
                    break;
                }
                v21 = i32(v23);
            }
        } else {
            v19 = v6 + 8;
            i32(v6 + 0xC) = i32(v14 + 8);
        }
    }
    int32_t v26 = v19;
    i32(v14 + 8) = i32(v6 + 8);
    i32(v6 + 8) = v14;
    for (;;) {
        int32_t v28 = v19;
        for (;;) {
            v29 = i32(v28);
            if (v29 == 0) return ret(v29);
            v36 = v26;
            if (call(f_00303650, 0x3008E0, v6, i32(v26), v29) != 0) {
                v26 = call(f_003035E8, 0x3008F8, v6, v36, v28);
                break;
            }
            v28 = i32(v28) + 8;
        }
    }
}
DECOMP_PORT(00300828, 0)

// DebugHeapNewSwitchLine
static void decomp_00300928(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v29;
    int32_t v4 = i32(0x3D94CC);
    int32_t v14 = 0;
    int32_t v15 = call(f_003036B0, 0x300960, v4, self);
    int32_t v18 = 0;
    int32_t v22 = 0x7FFFFFFF;
    int32_t v23 = v4 + 8;
    if (i32(v4 + 8) != 0) {
        for (;;) {
            int32_t v24 = i32(v23);
            int32_t v25 = i32(v24 + 4);
            if (v25 < v15) {
                v29 = i32(v24 + 8);
            } else {
                v29 = i32(v24 + 8);
                if (v25 < v22) {
                    v18 = v23;
                    v22 = v25;
                }
            }
            v23 = v24 + 8;
            if (v29 == 0) {
                if (v18 == 0) break;
                int32_t v31 = i32(v18);
                int32_t v33 = i32(v31 + 8);
                int32_t v35 = call(f_00303570, 0x3009CC, v4, v31, v15);
                if (v35 == 0) {
                    i32(v18) = v33;
                } else {
                    i32(v35 + 8) = v33;
                    i32(v18) = v35;
                }
                i32(v31 + 8) = i32(v4 + 0xC);
                i32(v4 + 0xC) = v31;
                v14 = call(f_003036A0, 0x3009F4, v4, v31);
                break;
            }
        }
    }
    int32_t v45 = v14;
    if (v14 == 0) {
        if (i32(v4) != 0) call(f_00331DF0, 0x300A18, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v15);
        v45 = v14;
    }
    return ret(v45);
}
DECOMP_PORT(00300928, 0)

// DebugSwitchLineNew
static void decomp_00300A40(void) {
    Frame frame(0x60);
    int32_t v27;
    int32_t v5 = i32(0x3D94CC);
    int32_t v10 = 0;
    int32_t v12 = 0;
    int32_t v14 = call(f_003036B0, 0x300A78, v5, 0x10);
    int32_t v20 = 0x7FFFFFFF;
    int32_t v21 = v5 + 8;
    if (i32(v5 + 8) != 0) {
        for (;;) {
            int32_t v22 = i32(v21);
            int32_t v23 = i32(v22 + 4);
            if (v23 < v14) {
                v27 = i32(v22 + 8);
            } else {
                v27 = i32(v22 + 8);
                if (v23 < v20) {
                    v10 = v21;
                    v20 = v23;
                }
            }
            v21 = v22 + 8;
            if (v27 == 0) {
                if (v10 == 0) break;
                int32_t v29 = i32(v10);
                int32_t v31 = i32(v29 + 8);
                int32_t v33 = call(f_00303570, 0x300ADC, v5, v29, v14);
                if (v33 == 0) {
                    i32(v10) = v31;
                } else {
                    i32(v33 + 8) = v31;
                    i32(v10) = v33;
                }
                i32(v29 + 8) = i32(v5 + 0xC);
                i32(v5 + 0xC) = v29;
                v12 = call(f_003036A0, 0x300B04, v5, v29);
                break;
            }
        }
    }
    int32_t v43 = v12;
    if (v12 == 0) {
        if (i32(v5) != 0) call(f_00331DF0, 0x300B28, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v14);
        v43 = v12;
    }
    return ret(v43);
}
DECOMP_PORT(00300A40, 0)

// DebugHeapFreeSubmenu
static void decomp_00300B50(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v29;
    int32_t v6 = i32(0x3D94CC);
    int32_t v14 = call(f_00303690, 0x300B84, v6, self);
    int32_t v18 = i32(v6 + 0xC);
    int32_t v19 = v6 + 8;
    if (v18 != 0) {
        if (v18 != v14) {
            int32_t v21 = i32(v6 + 0xC);
            for (;;) {
                int32_t v22 = i32(v21 + 8);
                int32_t v23 = v21 + 8;
                if (v22 == 0) break;
                if (v22 == v14) {
                    i32(v21 + 8) = i32(v14 + 8);
                    break;
                }
                v21 = i32(v23);
            }
        } else {
            v19 = v6 + 8;
            i32(v6 + 0xC) = i32(v14 + 8);
        }
    }
    int32_t v26 = v19;
    i32(v14 + 8) = i32(v6 + 8);
    i32(v6 + 8) = v14;
    for (;;) {
        int32_t v28 = v19;
        for (;;) {
            v29 = i32(v28);
            if (v29 == 0) return ret(v29);
            v36 = v26;
            if (call(f_00303650, 0x300C08, v6, i32(v26), v29) != 0) {
                v26 = call(f_003035E8, 0x300C20, v6, v36, v28);
                break;
            }
            v28 = i32(v28) + 8;
        }
    }
}
DECOMP_PORT(00300B50, 0)

// DebugHeapFreeSubmenu2
static void decomp_00300C50(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v29;
    int32_t v6 = i32(0x3D94CC);
    int32_t v14 = call(f_00303690, 0x300C84, v6, self);
    int32_t v18 = i32(v6 + 0xC);
    int32_t v19 = v6 + 8;
    if (v18 != 0) {
        if (v18 != v14) {
            int32_t v21 = i32(v6 + 0xC);
            for (;;) {
                int32_t v22 = i32(v21 + 8);
                int32_t v23 = v21 + 8;
                if (v22 == 0) break;
                if (v22 == v14) {
                    i32(v21 + 8) = i32(v14 + 8);
                    break;
                }
                v21 = i32(v23);
            }
        } else {
            v19 = v6 + 8;
            i32(v6 + 0xC) = i32(v14 + 8);
        }
    }
    int32_t v26 = v19;
    i32(v14 + 8) = i32(v6 + 8);
    i32(v6 + 8) = v14;
    for (;;) {
        int32_t v28 = v19;
        for (;;) {
            v29 = i32(v28);
            if (v29 == 0) return ret(v29);
            v36 = v26;
            if (call(f_00303650, 0x300D08, v6, i32(v26), v29) != 0) {
                v26 = call(f_003035E8, 0x300D20, v6, v36, v28);
                break;
            }
            v28 = i32(v28) + 8;
        }
    }
}
DECOMP_PORT(00300C50, 0)

// DebugHeapNewSubmenu
static void decomp_00300D50(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v29;
    int32_t v4 = i32(0x3D94CC);
    int32_t v14 = 0;
    int32_t v15 = call(f_003036B0, 0x300D88, v4, self);
    int32_t v18 = 0;
    int32_t v22 = 0x7FFFFFFF;
    int32_t v23 = v4 + 8;
    if (i32(v4 + 8) != 0) {
        for (;;) {
            int32_t v24 = i32(v23);
            int32_t v25 = i32(v24 + 4);
            if (v25 < v15) {
                v29 = i32(v24 + 8);
            } else {
                v29 = i32(v24 + 8);
                if (v25 < v22) {
                    v18 = v23;
                    v22 = v25;
                }
            }
            v23 = v24 + 8;
            if (v29 == 0) {
                if (v18 == 0) break;
                int32_t v31 = i32(v18);
                int32_t v33 = i32(v31 + 8);
                int32_t v35 = call(f_00303570, 0x300DF4, v4, v31, v15);
                if (v35 == 0) {
                    i32(v18) = v33;
                } else {
                    i32(v35 + 8) = v33;
                    i32(v18) = v35;
                }
                i32(v31 + 8) = i32(v4 + 0xC);
                i32(v4 + 0xC) = v31;
                v14 = call(f_003036A0, 0x300E1C, v4, v31);
                break;
            }
        }
    }
    int32_t v45 = v14;
    if (v14 == 0) {
        if (i32(v4) != 0) call(f_00331DF0, 0x300E40, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v15);
        v45 = v14;
    }
    return ret(v45);
}
DECOMP_PORT(00300D50, 0)

// DebugSubmenuNew
static void decomp_00300E68(void) {
    Frame frame(0x60);
    int32_t v27;
    int32_t v5 = i32(0x3D94CC);
    int32_t v10 = 0;
    int32_t v12 = 0;
    int32_t v14 = call(f_003036B0, 0x300EA0, v5, 0xB8);
    int32_t v20 = 0x7FFFFFFF;
    int32_t v21 = v5 + 8;
    if (i32(v5 + 8) != 0) {
        for (;;) {
            int32_t v22 = i32(v21);
            int32_t v23 = i32(v22 + 4);
            if (v23 < v14) {
                v27 = i32(v22 + 8);
            } else {
                v27 = i32(v22 + 8);
                if (v23 < v20) {
                    v10 = v21;
                    v20 = v23;
                }
            }
            v21 = v22 + 8;
            if (v27 == 0) {
                if (v10 == 0) break;
                int32_t v29 = i32(v10);
                int32_t v31 = i32(v29 + 8);
                int32_t v33 = call(f_00303570, 0x300F04, v5, v29, v14);
                if (v33 == 0) {
                    i32(v10) = v31;
                } else {
                    i32(v33 + 8) = v31;
                    i32(v10) = v33;
                }
                i32(v29 + 8) = i32(v5 + 0xC);
                i32(v5 + 0xC) = v29;
                v12 = call(f_003036A0, 0x300F2C, v5, v29);
                break;
            }
        }
    }
    int32_t v43 = v12;
    if (v12 == 0) {
        if (i32(v5) != 0) call(f_00331DF0, 0x300F50, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v14);
        v43 = v12;
    }
    return ret(v43);
}
DECOMP_PORT(00300E68, 0)

// DebugHeapFreeNumberLine
static void decomp_00300F78(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v29;
    int32_t v6 = i32(0x3D94CC);
    int32_t v14 = call(f_00303690, 0x300FAC, v6, self);
    int32_t v18 = i32(v6 + 0xC);
    int32_t v19 = v6 + 8;
    if (v18 != 0) {
        if (v18 != v14) {
            int32_t v21 = i32(v6 + 0xC);
            for (;;) {
                int32_t v22 = i32(v21 + 8);
                int32_t v23 = v21 + 8;
                if (v22 == 0) break;
                if (v22 == v14) {
                    i32(v21 + 8) = i32(v14 + 8);
                    break;
                }
                v21 = i32(v23);
            }
        } else {
            v19 = v6 + 8;
            i32(v6 + 0xC) = i32(v14 + 8);
        }
    }
    int32_t v26 = v19;
    i32(v14 + 8) = i32(v6 + 8);
    i32(v6 + 8) = v14;
    for (;;) {
        int32_t v28 = v19;
        for (;;) {
            v29 = i32(v28);
            if (v29 == 0) return ret(v29);
            v36 = v26;
            if (call(f_00303650, 0x301030, v6, i32(v26), v29) != 0) {
                v26 = call(f_003035E8, 0x301048, v6, v36, v28);
                break;
            }
            v28 = i32(v28) + 8;
        }
    }
}
DECOMP_PORT(00300F78, 0)

// DebugHeapFreeNumberLine2
static void decomp_00301078(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v29;
    int32_t v6 = i32(0x3D94CC);
    int32_t v14 = call(f_00303690, 0x3010AC, v6, self);
    int32_t v18 = i32(v6 + 0xC);
    int32_t v19 = v6 + 8;
    if (v18 != 0) {
        if (v18 != v14) {
            int32_t v21 = i32(v6 + 0xC);
            for (;;) {
                int32_t v22 = i32(v21 + 8);
                int32_t v23 = v21 + 8;
                if (v22 == 0) break;
                if (v22 == v14) {
                    i32(v21 + 8) = i32(v14 + 8);
                    break;
                }
                v21 = i32(v23);
            }
        } else {
            v19 = v6 + 8;
            i32(v6 + 0xC) = i32(v14 + 8);
        }
    }
    int32_t v26 = v19;
    i32(v14 + 8) = i32(v6 + 8);
    i32(v6 + 8) = v14;
    for (;;) {
        int32_t v28 = v19;
        for (;;) {
            v29 = i32(v28);
            if (v29 == 0) return ret(v29);
            v36 = v26;
            if (call(f_00303650, 0x301130, v6, i32(v26), v29) != 0) {
                v26 = call(f_003035E8, 0x301148, v6, v36, v28);
                break;
            }
            v28 = i32(v28) + 8;
        }
    }
}
DECOMP_PORT(00301078, 0)

// DebugHeapNewNumberLine
static void decomp_00301178(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v29;
    int32_t v4 = i32(0x3D94CC);
    int32_t v14 = 0;
    int32_t v15 = call(f_003036B0, 0x3011B0, v4, self);
    int32_t v18 = 0;
    int32_t v22 = 0x7FFFFFFF;
    int32_t v23 = v4 + 8;
    if (i32(v4 + 8) != 0) {
        for (;;) {
            int32_t v24 = i32(v23);
            int32_t v25 = i32(v24 + 4);
            if (v25 < v15) {
                v29 = i32(v24 + 8);
            } else {
                v29 = i32(v24 + 8);
                if (v25 < v22) {
                    v18 = v23;
                    v22 = v25;
                }
            }
            v23 = v24 + 8;
            if (v29 == 0) {
                if (v18 == 0) break;
                int32_t v31 = i32(v18);
                int32_t v33 = i32(v31 + 8);
                int32_t v35 = call(f_00303570, 0x30121C, v4, v31, v15);
                if (v35 == 0) {
                    i32(v18) = v33;
                } else {
                    i32(v35 + 8) = v33;
                    i32(v18) = v35;
                }
                i32(v31 + 8) = i32(v4 + 0xC);
                i32(v4 + 0xC) = v31;
                v14 = call(f_003036A0, 0x301244, v4, v31);
                break;
            }
        }
    }
    int32_t v45 = v14;
    if (v14 == 0) {
        if (i32(v4) != 0) call(f_00331DF0, 0x301268, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v15);
        v45 = v14;
    }
    return ret(v45);
}
DECOMP_PORT(00301178, 0)

// DebugNumberLineNew
static void decomp_00301290(void) {
    Frame frame(0x60);
    int32_t v27;
    int32_t v5 = i32(0x3D94CC);
    int32_t v10 = 0;
    int32_t v12 = 0;
    int32_t v14 = call(f_003036B0, 0x3012C8, v5, 0x1C);
    int32_t v20 = 0x7FFFFFFF;
    int32_t v21 = v5 + 8;
    if (i32(v5 + 8) != 0) {
        for (;;) {
            int32_t v22 = i32(v21);
            int32_t v23 = i32(v22 + 4);
            if (v23 < v14) {
                v27 = i32(v22 + 8);
            } else {
                v27 = i32(v22 + 8);
                if (v23 < v20) {
                    v10 = v21;
                    v20 = v23;
                }
            }
            v21 = v22 + 8;
            if (v27 == 0) {
                if (v10 == 0) break;
                int32_t v29 = i32(v10);
                int32_t v31 = i32(v29 + 8);
                int32_t v33 = call(f_00303570, 0x30132C, v5, v29, v14);
                if (v33 == 0) {
                    i32(v10) = v31;
                } else {
                    i32(v33 + 8) = v31;
                    i32(v10) = v33;
                }
                i32(v29 + 8) = i32(v5 + 0xC);
                i32(v5 + 0xC) = v29;
                v12 = call(f_003036A0, 0x301354, v5, v29);
                break;
            }
        }
    }
    int32_t v43 = v12;
    if (v12 == 0) {
        if (i32(v5) != 0) call(f_00331DF0, 0x301378, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v14);
        v43 = v12;
    }
    return ret(v43);
}
DECOMP_PORT(00301290, 0)

// DebugHeapFreeStepLine
static void decomp_003013A0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v29;
    int32_t v6 = i32(0x3D94CC);
    int32_t v14 = call(f_00303690, 0x3013D4, v6, self);
    int32_t v18 = i32(v6 + 0xC);
    int32_t v19 = v6 + 8;
    if (v18 != 0) {
        if (v18 != v14) {
            int32_t v21 = i32(v6 + 0xC);
            for (;;) {
                int32_t v22 = i32(v21 + 8);
                int32_t v23 = v21 + 8;
                if (v22 == 0) break;
                if (v22 == v14) {
                    i32(v21 + 8) = i32(v14 + 8);
                    break;
                }
                v21 = i32(v23);
            }
        } else {
            v19 = v6 + 8;
            i32(v6 + 0xC) = i32(v14 + 8);
        }
    }
    int32_t v26 = v19;
    i32(v14 + 8) = i32(v6 + 8);
    i32(v6 + 8) = v14;
    for (;;) {
        int32_t v28 = v19;
        for (;;) {
            v29 = i32(v28);
            if (v29 == 0) return ret(v29);
            v36 = v26;
            if (call(f_00303650, 0x301458, v6, i32(v26), v29) != 0) {
                v26 = call(f_003035E8, 0x301470, v6, v36, v28);
                break;
            }
            v28 = i32(v28) + 8;
        }
    }
}
DECOMP_PORT(003013A0, 0)

// DebugHeapFreeStepLine2
static void decomp_003014A0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v29;
    int32_t v6 = i32(0x3D94CC);
    int32_t v14 = call(f_00303690, 0x3014D4, v6, self);
    int32_t v18 = i32(v6 + 0xC);
    int32_t v19 = v6 + 8;
    if (v18 != 0) {
        if (v18 != v14) {
            int32_t v21 = i32(v6 + 0xC);
            for (;;) {
                int32_t v22 = i32(v21 + 8);
                int32_t v23 = v21 + 8;
                if (v22 == 0) break;
                if (v22 == v14) {
                    i32(v21 + 8) = i32(v14 + 8);
                    break;
                }
                v21 = i32(v23);
            }
        } else {
            v19 = v6 + 8;
            i32(v6 + 0xC) = i32(v14 + 8);
        }
    }
    int32_t v26 = v19;
    i32(v14 + 8) = i32(v6 + 8);
    i32(v6 + 8) = v14;
    for (;;) {
        int32_t v28 = v19;
        for (;;) {
            v29 = i32(v28);
            if (v29 == 0) return ret(v29);
            v36 = v26;
            if (call(f_00303650, 0x301558, v6, i32(v26), v29) != 0) {
                v26 = call(f_003035E8, 0x301570, v6, v36, v28);
                break;
            }
            v28 = i32(v28) + 8;
        }
    }
}
DECOMP_PORT(003014A0, 0)

// DebugHeapNewStepLine
static void decomp_003015A0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v29;
    int32_t v4 = i32(0x3D94CC);
    int32_t v14 = 0;
    int32_t v15 = call(f_003036B0, 0x3015D8, v4, self);
    int32_t v18 = 0;
    int32_t v22 = 0x7FFFFFFF;
    int32_t v23 = v4 + 8;
    if (i32(v4 + 8) != 0) {
        for (;;) {
            int32_t v24 = i32(v23);
            int32_t v25 = i32(v24 + 4);
            if (v25 < v15) {
                v29 = i32(v24 + 8);
            } else {
                v29 = i32(v24 + 8);
                if (v25 < v22) {
                    v18 = v23;
                    v22 = v25;
                }
            }
            v23 = v24 + 8;
            if (v29 == 0) {
                if (v18 == 0) break;
                int32_t v31 = i32(v18);
                int32_t v33 = i32(v31 + 8);
                int32_t v35 = call(f_00303570, 0x301644, v4, v31, v15);
                if (v35 == 0) {
                    i32(v18) = v33;
                } else {
                    i32(v35 + 8) = v33;
                    i32(v18) = v35;
                }
                i32(v31 + 8) = i32(v4 + 0xC);
                i32(v4 + 0xC) = v31;
                v14 = call(f_003036A0, 0x30166C, v4, v31);
                break;
            }
        }
    }
    int32_t v45 = v14;
    if (v14 == 0) {
        if (i32(v4) != 0) call(f_00331DF0, 0x301690, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v15);
        v45 = v14;
    }
    return ret(v45);
}
DECOMP_PORT(003015A0, 0)

// DebugStepLineNew
static void decomp_003016B8(void) {
    Frame frame(0x60);
    int32_t v27;
    int32_t v5 = i32(0x3D94CC);
    int32_t v10 = 0;
    int32_t v12 = 0;
    int32_t v14 = call(f_003036B0, 0x3016F0, v5, 0x1C);
    int32_t v20 = 0x7FFFFFFF;
    int32_t v21 = v5 + 8;
    if (i32(v5 + 8) != 0) {
        for (;;) {
            int32_t v22 = i32(v21);
            int32_t v23 = i32(v22 + 4);
            if (v23 < v14) {
                v27 = i32(v22 + 8);
            } else {
                v27 = i32(v22 + 8);
                if (v23 < v20) {
                    v10 = v21;
                    v20 = v23;
                }
            }
            v21 = v22 + 8;
            if (v27 == 0) {
                if (v10 == 0) break;
                int32_t v29 = i32(v10);
                int32_t v31 = i32(v29 + 8);
                int32_t v33 = call(f_00303570, 0x301754, v5, v29, v14);
                if (v33 == 0) {
                    i32(v10) = v31;
                } else {
                    i32(v33 + 8) = v31;
                    i32(v10) = v33;
                }
                i32(v29 + 8) = i32(v5 + 0xC);
                i32(v5 + 0xC) = v29;
                v12 = call(f_003036A0, 0x30177C, v5, v29);
                break;
            }
        }
    }
    int32_t v43 = v12;
    if (v12 == 0) {
        if (i32(v5) != 0) call(f_00331DF0, 0x3017A0, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v14);
        v43 = v12;
    }
    return ret(v43);
}
DECOMP_PORT(003016B8, 0)

// DebugHeapFreeChoiceLine
static void decomp_003017C8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v29;
    int32_t v6 = i32(0x3D94CC);
    int32_t v14 = call(f_00303690, 0x3017FC, v6, self);
    int32_t v18 = i32(v6 + 0xC);
    int32_t v19 = v6 + 8;
    if (v18 != 0) {
        if (v18 != v14) {
            int32_t v21 = i32(v6 + 0xC);
            for (;;) {
                int32_t v22 = i32(v21 + 8);
                int32_t v23 = v21 + 8;
                if (v22 == 0) break;
                if (v22 == v14) {
                    i32(v21 + 8) = i32(v14 + 8);
                    break;
                }
                v21 = i32(v23);
            }
        } else {
            v19 = v6 + 8;
            i32(v6 + 0xC) = i32(v14 + 8);
        }
    }
    int32_t v26 = v19;
    i32(v14 + 8) = i32(v6 + 8);
    i32(v6 + 8) = v14;
    for (;;) {
        int32_t v28 = v19;
        for (;;) {
            v29 = i32(v28);
            if (v29 == 0) return ret(v29);
            v36 = v26;
            if (call(f_00303650, 0x301880, v6, i32(v26), v29) != 0) {
                v26 = call(f_003035E8, 0x301898, v6, v36, v28);
                break;
            }
            v28 = i32(v28) + 8;
        }
    }
}
DECOMP_PORT(003017C8, 0)

// DebugHeapFreeChoiceLine2
static void decomp_003018C8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v29;
    int32_t v6 = i32(0x3D94CC);
    int32_t v14 = call(f_00303690, 0x3018FC, v6, self);
    int32_t v18 = i32(v6 + 0xC);
    int32_t v19 = v6 + 8;
    if (v18 != 0) {
        if (v18 != v14) {
            int32_t v21 = i32(v6 + 0xC);
            for (;;) {
                int32_t v22 = i32(v21 + 8);
                int32_t v23 = v21 + 8;
                if (v22 == 0) break;
                if (v22 == v14) {
                    i32(v21 + 8) = i32(v14 + 8);
                    break;
                }
                v21 = i32(v23);
            }
        } else {
            v19 = v6 + 8;
            i32(v6 + 0xC) = i32(v14 + 8);
        }
    }
    int32_t v26 = v19;
    i32(v14 + 8) = i32(v6 + 8);
    i32(v6 + 8) = v14;
    for (;;) {
        int32_t v28 = v19;
        for (;;) {
            v29 = i32(v28);
            if (v29 == 0) return ret(v29);
            v36 = v26;
            if (call(f_00303650, 0x301980, v6, i32(v26), v29) != 0) {
                v26 = call(f_003035E8, 0x301998, v6, v36, v28);
                break;
            }
            v28 = i32(v28) + 8;
        }
    }
}
DECOMP_PORT(003018C8, 0)

// DebugHeapNewChoiceLine
static void decomp_003019C8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v29;
    int32_t v4 = i32(0x3D94CC);
    int32_t v14 = 0;
    int32_t v15 = call(f_003036B0, 0x301A00, v4, self);
    int32_t v18 = 0;
    int32_t v22 = 0x7FFFFFFF;
    int32_t v23 = v4 + 8;
    if (i32(v4 + 8) != 0) {
        for (;;) {
            int32_t v24 = i32(v23);
            int32_t v25 = i32(v24 + 4);
            if (v25 < v15) {
                v29 = i32(v24 + 8);
            } else {
                v29 = i32(v24 + 8);
                if (v25 < v22) {
                    v18 = v23;
                    v22 = v25;
                }
            }
            v23 = v24 + 8;
            if (v29 == 0) {
                if (v18 == 0) break;
                int32_t v31 = i32(v18);
                int32_t v33 = i32(v31 + 8);
                int32_t v35 = call(f_00303570, 0x301A6C, v4, v31, v15);
                if (v35 == 0) {
                    i32(v18) = v33;
                } else {
                    i32(v35 + 8) = v33;
                    i32(v18) = v35;
                }
                i32(v31 + 8) = i32(v4 + 0xC);
                i32(v4 + 0xC) = v31;
                v14 = call(f_003036A0, 0x301A94, v4, v31);
                break;
            }
        }
    }
    int32_t v45 = v14;
    if (v14 == 0) {
        if (i32(v4) != 0) call(f_00331DF0, 0x301AB8, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v15);
        v45 = v14;
    }
    return ret(v45);
}
DECOMP_PORT(003019C8, 0)

// DebugChoiceLineNew
static void decomp_00301AE0(void) {
    Frame frame(0x60);
    int32_t v27;
    int32_t v5 = i32(0x3D94CC);
    int32_t v10 = 0;
    int32_t v12 = 0;
    int32_t v14 = call(f_003036B0, 0x301B18, v5, 0x10);
    int32_t v20 = 0x7FFFFFFF;
    int32_t v21 = v5 + 8;
    if (i32(v5 + 8) != 0) {
        for (;;) {
            int32_t v22 = i32(v21);
            int32_t v23 = i32(v22 + 4);
            if (v23 < v14) {
                v27 = i32(v22 + 8);
            } else {
                v27 = i32(v22 + 8);
                if (v23 < v20) {
                    v10 = v21;
                    v20 = v23;
                }
            }
            v21 = v22 + 8;
            if (v27 == 0) {
                if (v10 == 0) break;
                int32_t v29 = i32(v10);
                int32_t v31 = i32(v29 + 8);
                int32_t v33 = call(f_00303570, 0x301B7C, v5, v29, v14);
                if (v33 == 0) {
                    i32(v10) = v31;
                } else {
                    i32(v33 + 8) = v31;
                    i32(v10) = v33;
                }
                i32(v29 + 8) = i32(v5 + 0xC);
                i32(v5 + 0xC) = v29;
                v12 = call(f_003036A0, 0x301BA4, v5, v29);
                break;
            }
        }
    }
    int32_t v43 = v12;
    if (v12 == 0) {
        if (i32(v5) != 0) call(f_00331DF0, 0x301BC8, 0x41FFB0 /* "SimpleHeap: out of memory for %d byte allocation." */, v14);
        v43 = v12;
    }
    return ret(v43);
}
DECOMP_PORT(00301AE0, 0)

// DebugSubmenuWriteTitle
static void decomp_00301BF0(void) {
    const int32_t self = arg(0);
    return tail(f_003A7068, self + 0x10, 0x420840 /* "|%c| %s" */, i32(self + 0xB4) == 0 ? 0x2D : 0x2B, i32(self + 4));
}
DECOMP_PORT(00301BF0, 0)

// DebugSubmenuDecrease
static void decomp_00301C18(void) {
    const int32_t self = arg(0);
    i32(self + 0xB4) = 0;
    return tail(f_00301BF0, self);
}
DECOMP_PORT(00301C18, 0)

// DebugSubmenuIncrease
static void decomp_00301C28(void) {
    const int32_t self = arg(0);
    i32(self + 0xB4) = 1;
    return tail(f_00301BF0, self);
}
DECOMP_PORT(00301C28, 0)

// DebugSubmenuLineCount
static void decomp_00301C38(void) {
    const int32_t self = arg(0);
    int32_t v2 = 0;
    if (i32(self + 0xB4) != 0) v2 = i32(self + 0xB0);
    return ret(v2);
}
DECOMP_PORT(00301C38, 0)

// DebugSubmenuLineAt
static void decomp_00301C50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 4 + 0x30));
}
DECOMP_PORT(00301C50, 0)

// DebugSubmenuGetValue
static void decomp_00301C60(void) {
    const int32_t b = arg(1);
    i32(b) = 0;
    return ret(5);
}
DECOMP_PORT(00301C60, 0)

// DebugSubmenuGetTitle
static void decomp_00301C70(void) {
    const int32_t self = arg(0);
    return ret(self + 0x10);
}
DECOMP_PORT(00301C70, 0)

// DebugSubmenuDestroy
static void decomp_00301C78(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    i32(self) = 0x420CC0;
    int32_t v11 = i32(self + 0xB0);
    int32_t v12 = 0;
    if (v11 <= 0) {
        v14 = b & 1;
        i32(self + 0xB0) = 0;
    } else {
        v14 = b & 1;
        int32_t v16 = v12 * 4;
        for (;;) {
            int32_t v18 = i32(self + v16 + 0x30);
            if (v18 == 0) {
                ++v12;
            } else {
                call_at(i32(i32(v18) + 8), 0x301CD8, v18, 3);
                v11 = i32(self + 0xB0);
                ++v12;
            }
            v16 = v12 * 4;
            if (v12 >= v11) {
                i32(self + 0xB0) = 0;
                break;
            }
        }
    }
    int32_t v30 = call(f_00302090, 0x301D08, self, 0);
    if (v14 == 0) return ret(v30);
    return tail(frame, f_00300C50, self);
}
DECOMP_PORT(00301C78, 0)

// DebugSwitchLineLess
static void decomp_00301D48(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 8);
    int32_t v3 = i32(v1) ^ 1;
    i32(v1) = v3;
    return ret(v3);
}
DECOMP_PORT(00301D48, 0)

// DebugSwitchLineMore
static void decomp_00301D60(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 8);
    int32_t v3 = i32(v1) ^ 1;
    i32(v1) = v3;
    return ret(v3);
}
DECOMP_PORT(00301D60, 0)

// DebugSwitchLineValue
static void decomp_00301D78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b) = i32(self + 8);
    return ret(0);
}
DECOMP_PORT(00301D78, 0)

// DebugSwitchLineDestroy
static void decomp_00301D88(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_00302090, 0x301DA8, self, 0);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_00300828, self);
}
DECOMP_PORT(00301D88, 0)

// DebugNumberLineLess
static void decomp_00301DD8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 8);
    Num r6 = max(f32(v1) - f32(self + 0x18), f32(self + 0x10));
    f32(v1) = r6;
    return ret_f(r6, v1);
}
DECOMP_PORT(00301DD8, kDiffFloatRet)

// DebugNumberLineMore
static void decomp_00301DF8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 8);
    Num r6 = min(f32(v1) + f32(self + 0x18), f32(self + 0x14));
    f32(v1) = r6;
    return ret_f(r6, v1);
}
DECOMP_PORT(00301DF8, kDiffFloatRet)

// DebugNumberLineValue
static void decomp_00301E18(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b) = i32(self + 8);
    return ret(2);
}
DECOMP_PORT(00301E18, 0)

// DebugNumberLineDestroy
static void decomp_00301E28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_00302090, 0x301E48, self, 0);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_00301078, self);
}
DECOMP_PORT(00301E28, 0)

// DebugStepLineLess
static void decomp_00301E78(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 8);
    int32_t v4 = i32(self + 0x10);
    int32_t v5 = i32(v1) - i32(self + 0x18);
    int32_t v7 = v4 >= v5 ? v4 : v5;
    i32(v1) = v7;
    return ret(v7);
}
DECOMP_PORT(00301E78, 0)

// DebugStepLineMore
static void decomp_00301EA0(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 8);
    int32_t v4 = i32(self + 0x14);
    int32_t v5 = i32(v1) + i32(self + 0x18);
    int32_t v7 = v5 >= v4 ? v4 : v5;
    i32(v1) = v7;
    return ret(v7);
}
DECOMP_PORT(00301EA0, 0)

// DebugStepLineValue
static void decomp_00301EC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b) = i32(self + 8);
    return ret(1);
}
DECOMP_PORT(00301EC8, 0)

// DebugStepLineDestroy
static void decomp_00301ED8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_00302090, 0x301EF8, self, 0);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_003014A0, self);
}
DECOMP_PORT(00301ED8, 0)

// DebugChoiceLineLess
static void decomp_00301F28(void) {
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v1 = i32(self + 8);
    int32_t v5 = i32(v1);
    for (;;) {
        int32_t v7 = v5 - 1;
        if (v5 != 0) {
            i32(v1) = v7;
        } else {
            i32(v1) = 0xB;
        }
        v8 = i32(v1);
        v5 = v8;
        if (v8 != 2 && v8 != 4) return ret(v8);
    }
}
DECOMP_PORT(00301F28, 0)

// DebugChoiceLineMore
static void decomp_00301F80(void) {
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v1 = i32(self + 8);
    int32_t v5 = i32(v1) + 1;
    for (;;) {
        if (v5 < 0xC) {
            i32(v1) = v5;
        } else {
            i32(v1) = 0;
        }
        v8 = i32(v1);
        if (v8 != 2 && v8 != 4) return ret(v8);
        v5 = v8 + 1;
    }
}
DECOMP_PORT(00301F80, 0)

// DebugChoiceLineValue
static void decomp_00301FD8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b) = i32(i32(self + 8)) * 4 + 0x3D9498;
    return ret(3);
}
DECOMP_PORT(00301FD8, 0)

// DebugChoiceLineDestroy
static void decomp_00302000(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_00302090, 0x302020, self, 0);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_003018C8, self);
}
DECOMP_PORT(00302000, 0)

// DebugLineNotASubmenu
static void decomp_00302050(void) {
    Frame frame(0x10);
    call(f_00331DF0, 0x302068, 0x420818 /* "particle: not a submenu! (%d)" */, 0xA19);
    return ret(0);
}
DECOMP_PORT(00302050, 0)

// DebugLineIsSubmenu
static void decomp_00302078(void) {
    return ret(0);
}
DECOMP_PORT(00302078, 0)

// DebugSubmenuGetIndent
static void decomp_00302080(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(00302080, 0)

// DebugLineName
static void decomp_00302088(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(00302088, 0)

// DebugLineDestroy
static void decomp_00302090(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00303548, self, b);
}
DECOMP_PORT(00302090, 0)

// GenericParticlesSetSettings
static void decomp_00302098(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v36;
    call(f_003A5FD0, 0x3020C0, frame.sp, 0, 0x80);
    int32_t v15 = i32(self + 0x34);
    call_at(i32(i32(v15) + 0x20), 0x3020D4, v15, frame.sp);
    int32_t v25 = i32(self + 0x34);
    if (i32(frame.sp + 0x10) == i32(b + 0x10)) {
        v36 = call_at(i32(i32(v25) + 0x24), 0x302124, v25, b);
    } else {
        if (v25 == 0) {
            v33 = b;
        } else {
            call_at(i32(i32(v25) + 8), 0x3020FC, v25, 3);
            v33 = b;
        }
        v36 = call(f_002F06C0, 0x30210C, v33, self + 4, self + 0x14);
        i32(self + 0x34) = v36;
    }
    return ret(v36);
}
DECOMP_PORT(00302098, 0)

// GenericParticlesInit
static void decomp_00302138(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(self) = 0x421198;
    call(f_003A7C70, 0x302184, self + 4, c, 0x10);
    i8(self + 0x13) = 0;
    call(f_003A7C70, 0x302198, self + 0x14, d, 0x20);
    i8(self + 0x33) = 0;
    i32(self + 0x34) = call(f_002F06C0, 0x3021AC, b, c, self + 0x14);
    int32_t v40 = call(f_0012E870, 0x3021C0, 0x190, 0x420808 /* "partsys iface" */);
    i32(self + 0x38) = call(f_003006A8, 0x3021CC, v40, self);
    return ret(self);
}
DECOMP_PORT(00302138, 0)

// NonsquareWidthAtAge
static void decomp_003021F8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v6
    return ret_f(x0 * f32(self + 0x14) + f32(self + 0x18));
}
DECOMP_PORT(003021F8, kDiffFloatRet)

// NonsquareDrawerFree
static void decomp_00302210(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00351320, 0x302228, i32(self + 0xC));
    i32(self + 0xC) = -1;
    return ret(-1);
}
DECOMP_PORT(00302210, 0)

// NonsquareDrawerToSettings
static void decomp_00302240(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v9
    Num r3 = f32(b + 4);
    f32(b + 0x48) = f32(self) * r3;
    f32(b + 0x4C) = f32(self + 4);
    Num r7 = f32(self + 0x14) * r3;
    f32(b + 0x78) = r7;
    f32(b + 0x7C) = f32(self + 0x18);
    return ret_f(r7);
}
DECOMP_PORT(00302240, kDiffFloatRet)

// NonsquareDrawerFromSettings
static void decomp_00302270(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    f32(self) = f32(b + 0x48) / f32(b + 4);
    Num r15 = f32(b + 0x4C);
    i32(self + 8) = 0;
    f32(self + 4) = r15;
    int32_t v16 = call(f_00355290, 0x3022B0, c, 0);
    Num r19 = f32(b + 4);
    Num r20 = f32(b + 0x78);
    i32(self + 0xC) = v16;
    Num r21 = r20 / r19;
    f32(self + 0x14) = r21;
    f32(self + 0x18) = f32(b + 0x7C);
    return ret_f(r21, v16);
}
DECOMP_PORT(00302270, kDiffFloatRet)

// BlurredDrawerFreeTexture
static void decomp_003022E0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00351320, 0x3022F8, i32(self + 0xC));
    i32(self + 0xC) = -1;
    return ret(-1);
}
DECOMP_PORT(003022E0, 0)

// BlurredDrawerGetSettings
static void decomp_00302310(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v7
    f32(b + 0x48) = f32(self) * f32(b + 4);
    f32(b + 0x4C) = f32(self + 4);
    Num r6 = f32(self + 0xE4);
    f32(b + 0x74) = r6;
    return ret_f(r6);
}
DECOMP_PORT(00302310, kDiffFloatRet)

// BlurredDrawerTakeSettings
static void decomp_00302338(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    f32(self) = f32(b + 0x48) / f32(b + 4);
    Num r15 = f32(b + 0x4C);
    i32(self + 8) = 0;
    f32(self + 4) = r15;
    i32(self + 0xC) = call(f_00355290, 0x302378, c, 0);
    f32(self + 0x14) = 1.0f;
    f32(self + 0x24) = 1.0f;
    f32(self + 0x34) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x3C) = 0;
    f32(self + 0x48) = 1.0f;
    f32(self + 0x58) = 1.0f;
    f32(self + 0x68) = 1.0f;
    i32(self + 0x4C) = 0;
    i32(self + 0x50) = 0;
    i32(self + 0x54) = 0;
    i32(self + 0x5C) = 0;
    i32(self + 0x60) = 0;
    i32(self + 0x64) = 0;
    i32(self + 0x6C) = 0;
    i32(self + 0x74) = 0;
    i32(self + 0x70) = 0;
    f32(self + 0x7C) = 1.0f;
    f32(self + 0x8C) = 1.0f;
    i32(self + 0x44) = 0;
    i32(self + 0x78) = 0;
    i32(self + 0x80) = 0;
    i32(self + 0x84) = 0;
    i32(self + 0x88) = 0;
    i32(self + 0x90) = 0;
    i32(self + 0x94) = 0;
    i32(self + 0x98) = 0;
    f32(self + 0x9C) = 1.0f;
    i32(self + 0xA0) = 0;
    i32(self + 0xA8) = 0;
    i32(self + 0xA4) = 0;
    f32(self + 0xB0) = 1.0f;
    f32(self + 0xD0) = 1.0f;
    i32(self + 0xB4) = 0;
    i32(self + 0xB8) = 0;
    i32(self + 0xBC) = 0;
    f32(self + 0xC0) = 1.0f;
    i32(self + 0xC4) = 0;
    i32(self + 0xC8) = 0;
    i32(self + 0xCC) = 0;
    i32(self + 0xD4) = 0;
    i32(self + 0xDC) = 0;
    i32(self + 0xD8) = 0;
    i32(self + 0xAC) = 0;
    i32(self + 0xE0) = 0;
    Num r29 = f32(b + 0x74);
    f32(self + 0xE4) = r29;
    return ret_f(r29, self + 0xB0);
}
DECOMP_PORT(00302338, kDiffFloatRet)

// SmokeFramesSetUp
static void decomp_00302490(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v34;
    int32_t v35;
    Num r29;
    int32_t v31;
    if (d <= 0) {
        int32_t v36 = i32(self + 0x18);
        int32_t v37 = i32(self + 0x1C);
        i32(self + 0x20) = 0;
        i32(self + 0x24) = 0;
        r29 = to_float(v37) * 0.2f + 0.5f;
        v31 = to_int(to_float(v36) * 0.2f + 0.5f);
        v34 = v36 - v31;
        v35 = v37 - to_int(r29);
    } else {
        int32_t v11 = i32(self + 0x18);
        int32_t v12 = i32(self + 0x1C);
        i32(self + 0x20) = quotient(b, d);
        i32(self + 0x24) = quotient(c, d);
        r29 = to_float(quotient(c, d) - v12) * 0.2f + 0.5f;
        v31 = to_int(to_float(quotient(b, d) - v11) * 0.2f + 0.5f);
        v34 = v11 + v31;
        v35 = v12 + to_int(r29);
    }
    i32(self + 0x18) = v34;
    i32(self + 0x1C) = v35;
    return ret_f(r29, v31);
}
DECOMP_PORT(00302490, kDiffFloatRet)

// SmokeDrawerFree
static void decomp_00302590(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00351320, 0x3025A8, i32(self + 0xC));
    i32(self + 0xC) = -1;
    return ret(-1);
}
DECOMP_PORT(00302590, 0)

// SmokeDrawerFromSettings
static void decomp_003025C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    f32(self) = f32(b + 0x48) / f32(b + 4);
    Num r15 = f32(b + 0x4C);
    i32(self + 8) = 0;
    f32(self + 4) = r15;
    int32_t v16 = call(f_00355290, 0x302600, c, 0);
    Num r19 = f32(b + 0x14);
    i32(self + 0xC) = v16;
    f32(self + 0x14) = r19;
    i32(self + 0x24) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    return ret_f(r19, v16);
}
DECOMP_PORT(003025C0, kDiffFloatRet)

// SmokeFrameAtAge
static void decomp_00302630(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r6 = bits(to_int(x0 * f32(self + 0x14)));
    int32_t v8 = (b & 0xFF) + bits_of(r6);
    if (v8 >= 0) {
        int32_t v14 = i32(self + 0x18);
        if (v8 >= v14) v8 = modulo(v8, v14);
    } else {
        int32_t v9 = i32(self + 0x18);
        v8 = v9 - modulo(0 - v8, v9);
    }
    return ret_f(r6, v8 & 0xFF);
}
DECOMP_PORT(00302630, kDiffFloatRet)

// AnimatedDrawerSetSpeed
static void decomp_00302688(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r16;
    int32_t v14;
    call(f_0039C890, 0x3026B8, Num(0.5f / (x0 * sqrt(to_float(i32(self + 0x18))))));
    v14 = result();
    r16 = result_f();
    Num r21 = r16 * 1.442695f;
    f32(self + 8) = r21;
    return ret_f(r21, v14);
}
DECOMP_PORT(00302688, kDiffFloatRet)

// AnimatedDrawerFree
static void decomp_003026E0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00351320, 0x3026F8, i32(self + 0xC));
    i32(self + 0xC) = -1;
    return ret(-1);
}
DECOMP_PORT(003026E0, 0)

// AnimatedDrawerToSettings
static void decomp_00302710(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r1 = f32(self);
    Num r3 = f32(b + 4);
    int32_t v4 = i32(self + 0x18);
    i32(b + 0x6C) = v4;
    f32(b + 0x48) = r1 * r3;
    f32(b + 0x4C) = f32(self + 4);
    Num r11 = f32(self + 0x14) * r3 / to_float(v4);
    f32(b + 0x68) = r11;
    return ret_f(r11, v4);
}
DECOMP_PORT(00302710, kDiffFloatRet)

// AnimatedDrawerFromSettings
static void decomp_00302750(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    f32(self) = f32(b + 0x48) / f32(b + 4);
    Num r15 = f32(b + 0x4C);
    i32(self + 8) = 0;
    f32(self + 4) = r15;
    i32(self + 0xC) = call(f_00355290, 0x302790, c, 0);
    Num r19 = f32(b + 0x68);
    int32_t v20 = i32(b + 0x6C);
    Num r21 = f32(b + 4);
    i32(self + 0x18) = v20;
    Num r27 = to_float(v20) * r19 / r21;
    f32(self + 0x14) = r27;
    return ret_f(r27, v20);
}
DECOMP_PORT(00302750, kDiffFloatRet)

// DustDrawerFree
static void decomp_003027D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00351320, 0x3027E8, i32(self + 0xC));
    i32(self + 0xC) = -1;
    return ret(-1);
}
DECOMP_PORT(003027D0, 0)

// SmokeDrawerToSettings
static void decomp_00302800(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v7
    f32(b + 0x48) = f32(self) * f32(b + 4);
    f32(b + 0x4C) = f32(self + 4);
    Num r6 = f32(self + 0x14);
    f32(b + 0x14) = r6;
    return ret_f(r6);
}
DECOMP_PORT(00302800, kDiffFloatRet)

// DustDrawerFromSettings
static void decomp_00302828(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    f32(self) = f32(b + 0x48) / f32(b + 4);
    Num r15 = f32(b + 0x4C);
    i32(self + 8) = 0;
    f32(self + 4) = r15;
    int32_t v16 = call(f_00355290, 0x302868, c, 0);
    Num r19 = f32(b + 0x14);
    i32(self + 0xC) = v16;
    f32(self + 0x14) = r19;
    return ret_f(r19, v16);
}
DECOMP_PORT(00302828, kDiffFloatRet)

// DrawerRadiusAtAge
static void decomp_00302888(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v9
    return ret_f((x0 * f32(self) + f32(self + 4)) * 0.5f);
}
DECOMP_PORT(00302888, kDiffFloatRet)

// BlurredDrawerSetLifetime
static void decomp_003028A8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v10;
    Num r12;
    call(f_0039C890, 0x3028C8, Num(0.5f / x0));
    v10 = result();
    r12 = result_f();
    Num r17 = r12 * 1.442695f;
    f32(self + 8) = r17;
    return ret_f(r17, v10);
}
DECOMP_PORT(003028A8, kDiffFloatRet)

// StdDrawerFree
static void decomp_003028F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00351320, 0x302908, i32(self + 0xC));
    i32(self + 0xC) = -1;
    return ret(-1);
}
DECOMP_PORT(003028F0, 0)

// StdDrawerToSettings
static void decomp_00302920(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    Num r4 = f32(self) * f32(b + 4);
    f32(b + 0x48) = r4;
    f32(b + 0x4C) = f32(self + 4);
    return ret_f(r4);
}
DECOMP_PORT(00302920, kDiffFloatRet)

// StdDrawerFromSettings
static void decomp_00302940(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    f32(self) = f32(b + 0x48) / f32(b + 4);
    Num r14 = f32(b + 0x4C);
    i32(self + 8) = 0;
    f32(self + 4) = r14;
    int32_t v15 = call(f_00355290, 0x30297C, c, 0);
    i32(self + 0xC) = v15;
    return ret(v15);
}
DECOMP_PORT(00302940, 0)

// RotatingRadiusAtAge
static void decomp_00302990(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v9
    return ret_f((x0 * f32(self + 0x28) + f32(self + 0x2C)) * 0.5f);
}
DECOMP_PORT(00302990, kDiffFloatRet)

// RotatingAlphaAtAge
static void decomp_003029B0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r13 = max(0.0f, min(x0 * f32(self + 0x20) + f32(self + 0x24), 1.0f)) * 255.0f;
    return ret_f(r13, to_int(r13) & 0xFF);
}
DECOMP_PORT(003029B0, kDiffFloatRet)

// DustAlphaAtAge
static void decomp_003029F0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r10 = x0 * f32(self + 4) - 0.5f;
    Num r20 = bits(to_int(max(0.0f, min(f32(self + 0x1C) + f32(self + 0x18) * (r10 * r10), 1.0f)) * 255.0f));
    return ret_f(r20, bits_of(r20) & 0xFF);
}
DECOMP_PORT(003029F0, kDiffFloatRet)

// DustMotionToSettings
static void decomp_00302A48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v21
    f32(b + 4) = f32(self);
    f32(b + 0x38) = f32(self + 8) * 0.101936795f;
    f32(b + 0x40) = f32(self + 0xC);
    f32(b + 0x3C) = f32(self + 0x10);
    f32(b + 0x44) = f32(self + 0x14);
    f32(b + 0x50) = f32(self + 0x18);
    f32(b + 0x54) = f32(self + 0x1C);
    f32(b + 0x58) = f32(self + 0x20) * f32(self);
    f32(b + 0x5C) = f32(self + 0x24);
    Num r19 = f32(self + 0x28) * f32(self);
    f32(b + 0x48) = r19;
    Num r20 = f32(self + 0x2C);
    i32(b + 0x64) = 0;
    f32(b + 0x4C) = r20;
    i32(b + 0x60) = 0;
    return ret_f(r19);
}
DECOMP_PORT(00302A48, kDiffFloatRet)

// DustMotionFromSettings
static void decomp_00302AD0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v22
    Num r1 = f32(b + 4);
    f32(self) = r1;
    Num r5 = 1.0f / r1;
    f32(self + 4) = r5;
    f32(self + 8) = f32(b + 0x38) * 9.81f;
    f32(self + 0xC) = f32(b + 0x40);
    f32(self + 0x10) = f32(b + 0x3C);
    f32(self + 0x14) = f32(b + 0x44);
    f32(self + 0x18) = f32(b + 0x50);
    f32(self + 0x1C) = f32(b + 0x54);
    f32(self + 0x20) = f32(b + 0x58) * r5;
    f32(self + 0x24) = f32(b + 0x5C);
    Num r20 = f32(b + 0x48) * r5;
    f32(self + 0x28) = r20;
    f32(self + 0x2C) = f32(b + 0x4C);
    return ret_f(r20);
}
DECOMP_PORT(00302AD0, kDiffFloatRet)

// BlurredLengthAtAge
static void decomp_00302B58(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    // reads register 2 on entry: v8
    return ret_f(x1 * (x0 * f32(self + 0x2C) + f32(self + 0x30)));
}
DECOMP_PORT(00302B58, kDiffFloatRet)

// BlurredRadiusAtAge
static void decomp_00302B70(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v9
    return ret_f((x0 * f32(self + 0x24) + f32(self + 0x28)) * 0.5f);
}
DECOMP_PORT(00302B70, kDiffFloatRet)

// BlurredAlphaAtAge
static void decomp_00302B90(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r13 = max(0.0f, min(x0 * f32(self + 0x1C) + f32(self + 0x20), 1.0f)) * 255.0f;
    return ret_f(r13, to_int(r13) & 0xFF);
}
DECOMP_PORT(00302B90, kDiffFloatRet)

// StdAlphaAtAge
static void decomp_00302BD0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r13 = max(0.0f, min(x0 * f32(self + 0x14) + f32(self + 0x18), 1.0f)) * 255.0f;
    return ret_f(r13, to_int(r13) & 0xFF);
}
DECOMP_PORT(00302BD0, kDiffFloatRet)

// StdMotionToSettings
static void decomp_00302C10(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v27
    f32(b + 4) = f32(self);
    f32(b + 0x38) = f32(self + 4) * 0.101936795f;
    f32(b + 0x40) = f32(self + 8);
    f32(b + 0x3C) = f32(self + 0xC);
    f32(b + 0x44) = f32(self + 0x10);
    f32(b + 0x50) = f32(self + 0x14) * f32(self);
    f32(b + 0x54) = f32(self + 0x18);
    f32(b + 0x58) = f32(self + 0x1C) * f32(self);
    f32(b + 0x5C) = f32(self + 0x20);
    f32(b + 0x48) = f32(self + 0x24) * f32(self);
    f32(b + 0x4C) = f32(self + 0x28);
    Num r25 = f32(self + 0x2C) * f32(self);
    f32(b + 0x60) = r25;
    f32(b + 0x64) = f32(self + 0x30);
    return ret_f(r25);
}
DECOMP_PORT(00302C10, kDiffFloatRet)

// StdMotionFromSettings
static void decomp_00302CB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v27
    f32(self) = f32(b + 4);
    f32(self + 4) = f32(b + 0x38) * 9.81f;
    f32(self + 8) = f32(b + 0x40);
    f32(self + 0xC) = f32(b + 0x3C);
    f32(self + 0x10) = f32(b + 0x44);
    f32(self + 0x14) = f32(b + 0x50) / f32(b + 4);
    f32(self + 0x18) = f32(b + 0x54);
    f32(self + 0x1C) = f32(b + 0x58) / f32(b + 4);
    f32(self + 0x20) = f32(b + 0x5C);
    f32(self + 0x24) = f32(b + 0x48) / f32(b + 4);
    f32(self + 0x28) = f32(b + 0x4C);
    Num r25 = f32(b + 0x60) / f32(b + 4);
    f32(self + 0x2C) = r25;
    f32(self + 0x30) = f32(b + 0x64);
    return ret_f(r25);
}
DECOMP_PORT(00302CB0, kDiffFloatRet)

// ParticleSettingsGetSettings
static void decomp_00302D50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = i32(self + 8);
    f32(b + 8) = f32(self);
    i32(b + 0xC) = v2;
    int32_t v5 = i32(self + 0x14);
    u64(b + 0x24) = u64(self + 0xC);
    i32(b + 0x2C) = v5;
    int32_t v7 = i32(self + 0x20);
    u64(b + 0x18) = u64(self + 0x18);
    i32(b + 0x20) = v7;
    int32_t v9 = i32(self + 0x34);
    f32(b + 0x30) = f32(self + 0x24);
    int32_t v10 = i32(self + 0x2C);
    Num r11 = f32(self + 0x28);
    i32(b + 0x70) = v9;
    f32(b + 0x34) = r11;
    i32(b + 0x6C) = v10;
    return ret_f(r11, v9);
}
DECOMP_PORT(00302D50, kDiffFloatRet)

// ParticleSettingsTake
static void decomp_00302DB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = i32(b + 0xC);
    f32(self) = f32(b + 8);
    i32(self + 8) = v2;
    i32(self + 4) = 0;
    int32_t v5 = i32(b + 0x2C);
    u64(self + 0xC) = u64(b + 0x24);
    i32(self + 0x14) = v5;
    int32_t v7 = i32(b + 0x20);
    u64(self + 0x18) = u64(b + 0x18);
    i32(self + 0x20) = v7;
    int32_t v9 = i32(b + 0x70);
    f32(self + 0x24) = f32(b + 0x30);
    int32_t v10 = i32(b + 0x6C);
    Num r11 = f32(b + 0x34);
    i32(self + 0x34) = v9;
    f32(self + 0x28) = r11;
    i32(self + 0x2C) = v10;
    return ret_f(r11, v9);
}
DECOMP_PORT(00302DB8, kDiffFloatRet)

// GenericParticlesReset
static void decomp_00302E20(void) {
    Frame frame(0x40);
    int32_t v5 = particle_lists::generic_count();
    int32_t i = 0;
    if (v5 > 0) {
        v5 = 0x18;
        for (;;) {
            int32_t v15 = i32(i * v5 + 0x4AE6D8);
            ++i;
            call_at(i32(i32(v15) + 0xC), 0x302E70, v15);
            v5 = 0x18;
            if (i >= particle_lists::generic_count()) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(00302E20, kDiffNoResult)

// GenericParticlesUpdate
static void decomp_00302E98(void) {
    Frame frame(0x50);
    int32_t i = 0;
    Num r11 = call_f(f_002114D0, 0x302EBC);
    int32_t v12 = particle_lists::generic_count();
    if (v12 > 0) {
        v12 = 0x18;
        for (;;) {
            int32_t v21 = i32(i * v12 + 0x4AE6D8);
            ++i;
            call_at(i32(i32(v21) + 0x14), 0x302EF4, v21, r11);
            v12 = 0x18;
            if (i >= particle_lists::generic_count()) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00302E98, kDiffNoResult)

// GenericParticlesFree
static void decomp_00302F20(void) {
    Frame frame(0x50);
    int32_t v5 = particle_lists::generic_count();
    int32_t i = 0;
    if (v5 > 0) {
        for (;;) {
            int32_t v15 = i * 0x18;
            i8(v15 + 0x4AE6C8) = 0;
            int32_t v19 = i32(v15 + 0x4AE6D8);
            int32_t v20 = particle_lists::generic_count();
            if (v19 != 0) {
                call_at(i32(i32(v19) + 8), 0x302F88, v19, 3);
                v20 = particle_lists::generic_count();
            }
            ++i;
            v5 = i < v20;
            i32(v15 + 0x4AE6D8) = 0;
            if (v5 == 0) break;
        }
    }
    particle_lists::generic_count() = 0;
    return ret(v5);
}
DECOMP_PORT(00302F20, kDiffNoResult)

// WeatherParticlesReset
static void decomp_00302FC0(void) {
    Frame frame(0x10);
    int32_t v3 = particle_lists::fading();
    call_at(i32(i32(v3) + 0xC), 0x302FE0, v3);
    int32_t v12 = i32(0x3D94DC);
    int32_t v13 = i32(v12);
    return ret(call_at(i32(v13 + 0xC), 0x302FF8, v12, v13));
}
DECOMP_PORT(00302FC0, kDiffNoResult)

// FireParticlesClear
static void decomp_00303008(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x98) = 0;
    i32(self + 0xA0) = 0;
    return;
}
DECOMP_PORT(00303008, 0)

// SmokeCloudParticlesClear
static void decomp_00303018(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0xA4) = 0;
    i32(self + 0xAC) = 0;
    return;
}
DECOMP_PORT(00303018, 0)

// WeatherParticlesUpdate
static void decomp_00303028(void) {
    Frame frame(0x20);
    Num r6 = call_f(f_002114D0, 0x30303C);
    int32_t v9 = particle_lists::fading();
    call_at(i32(i32(v9) + 0x14), 0x303058, v9, r6);
    int32_t v18 = i32(0x3D94DC);
    int32_t v19 = i32(v18);
    return ret(call_at(i32(v19 + 0x14), 0x303070, v18, v19, r6));
}
DECOMP_PORT(00303028, kDiffNoResult)

// WeatherParticlesFree
static void decomp_00303080(void) {
    Frame frame(0x30);
    int32_t v11 = result();
    int32_t v5 = i32(0x3D94DC);
    if (v5 != 0) v11 = call_at(i32(i32(v5) + 8), 0x3030AC, v5, 3);
    i32(0x3D94DC) = 0;
    int32_t v15 = particle_lists::fading();
    if (v15 == 0) {
        particle_lists::fading() = 0;
    } else {
        v11 = call_at(i32(i32(v15) + 8), 0x3030D0, v15, 3);
        particle_lists::fading() = 0;
    }
    return ret(v11);
}
DECOMP_PORT(00303080, kDiffNoResult)

// BlendNeedsColour
static void decomp_003030E8(void) {
    const int32_t self = arg(0);
    int32_t v1 = 0;
    if (self != 5 && self != 8) v1 = self != 6;
    return ret(v1);
}
DECOMP_PORT(003030E8, 0)

// KindIsAnimated
static void decomp_00303110(void) {
    const int32_t self = arg(0);
    return ret((uint32_t)(self - 3) < (uint32_t)2);
}
DECOMP_PORT(00303110, 0)

// ParticleSettingsClear
static void decomp_00303120(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x30313C, self, 0, 0x80);
    return ret(self);
}
DECOMP_PORT(00303120, kDiffNoResult)

// GenericFireDestroy
static void decomp_00303150(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002F7CF8, self, b);
}
DECOMP_PORT(00303150, 0)

// GenericSmokeDestroy
static void decomp_00303158(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002F7A28, self, b);
}
DECOMP_PORT(00303158, 0)

// ParticleQueueAdd
static void decomp_00303160(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = particle_lists::queued();
    int32_t v10 = v8 * 4;
    if (v8 >= 0x10) {
        call(f_002F00B8, 0x303190);
        v8 = particle_lists::queued();
        v10 = v8 * 4;
    }
    particle_lists::queued() = v8 + 1;
    i32(v10 + 0x4AE788) = self;
    return ret(0x4AE788);
}
DECOMP_PORT(00303160, 0)

// ParticlesBegin
static void decomp_003031C8(void) {
    Frame frame(0x60);
    int32_t i = 0;
    i32(0x3D94D0) = 0;
    call(f_002F0B50, 0x3031F8);
    int32_t v14 = particle_lists::generic_count();
    if (v14 <= 0) {
        particle_lists::queued() = 0;
    } else {
        for (;;) {
            int32_t v23 = i32(i * 0x18 + 0x4AE6D8);
            ++i;
            call_at(i32(i32(v23) + 0x2C), 0x303234, v23);
            call(f_00308560, 0x303240);
            v14 = i < particle_lists::generic_count();
            if (v14 == 0) {
                particle_lists::queued() = 0;
                break;
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT(003031C8, kDiffNoResult)

// GenericParticlesForget
static void decomp_00303280(void) {
    Frame frame(0x10);
    int32_t v7 = call(f_003A5FD0, 0x30329C, 0x4AE6C8, 0, 0xC0);
    particle_lists::generic_count() = 0;
    return ret(v7);
}
DECOMP_PORT(00303280, kDiffNoResult)

// GenericParticleFind
static void decomp_003032B0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v15;
    int32_t v9 = call(f_003036C8, 0x3032C4, self);
    if (v9 != 0) {
        v15 = i32(v9 + 0x14);
    } else {
        v9 = call(f_002F0DA0, 0x3032D8, self);
        v14 = 0;
        if (v9 == 0) return ret(v14);
        v15 = i32(v9 + 0x14);
    }
    v14 = i32(v9 + 0x10);
    i32(v9 + 0x14) = v15 + 1;
    return ret(v14);
}
DECOMP_PORT(003032B0, 0)

// GenericParticleMake
static void decomp_00303308(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (call(f_00303760, 0x303330, i32(self + 0x10)) != 0) call(f_00331DF0, 0x303340, 0x420110 /* "particle: cannot create external generic systems" */);
    return ret(call(f_002F06C0, 0x303350, self, b, c));
}
DECOMP_PORT(00303308, 0)

// ParticleDebugMenuHasChanged
static void decomp_00303368(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x8C));
}
DECOMP_PORT(00303368, 0)

// ParticleDebugMenuClearChanged
static void decomp_00303370(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x8C) = 0;
    return;
}
DECOMP_PORT(00303370, 0)

// ParticleDebugMenuMarkChanged
static void decomp_00303378(void) {
    const int32_t self = arg(0);
    i32(self + 0x8C) = 1;
    return ret(1);
}
DECOMP_PORT(00303378, 0)

// ParticleDebugMenuGetTitle
static void decomp_00303388(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x88) + 4);
}
DECOMP_PORT(00303388, 0)

// GenericParticlesGetType
static void decomp_00303398(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x34);
    return ret(call_at(i32(i32(v4) + 0x30), 0x3033B4, v4));
}
DECOMP_PORT(00303398, 0)

// GenericParticlesGetGenericKind
static void decomp_003033C0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x38));
}
DECOMP_PORT(003033C0, 0)

// GenericParticlesGetCount
static void decomp_003033C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x34);
    return ret(call_at(i32(i32(v4) + 0x28), 0x3033E4, v4));
}
DECOMP_PORT(003033C8, 0)

// HeapBlockData
static void decomp_003033F0(void) {
    const int32_t self = arg(0);
    return ret(self + 4);
}
DECOMP_PORT(003033F0, 0)

// GenericParticlesGetSettings
static void decomp_003033F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x34);
    return ret(call_at(i32(i32(v4) + 0x20), 0x303414, v4));
}
DECOMP_PORT(003033F8, 0)

// GenericParticlesEmitSoon
static void decomp_00303420(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x34);
    return ret(call_at(i32(i32(v4) + 0x1C), 0x30343C, v4));
}
DECOMP_PORT(00303420, 0)

// GenericParticlesEmit
static void decomp_00303448(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    int32_t v6 = i32(self + 0x34);
    return ret(call_at(i32(i32(v6) + 0x18), 0x303468, v6, kKeep, kKeep, (int16_t)d));
}
DECOMP_PORT(00303448, 0)

// GenericParticlesStep
static void decomp_00303478(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x34);
    return ret(call_at(i32(i32(v4) + 0x14), 0x303494, v4));
}
DECOMP_PORT(00303478, 0)

// GenericParticlesDraw
static void decomp_003034A0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x34);
    return ret(call_at(i32(i32(v4) + 0x10), 0x3034BC, v4));
}
DECOMP_PORT(003034A0, 0)

// GenericParticlesClear
static void decomp_003034C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x34);
    return ret(call_at(i32(i32(v4) + 0xC), 0x3034E4, v4));
}
DECOMP_PORT(003034C8, 0)

// ParticleSettingsFreeTexture
static void decomp_003034F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(003034F0, 0)

// ParticleSystemDestroy
static void decomp_003034F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x421278;
    if ((b & 1) == 0) return ret(0x421278);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(003034F8, 0)

// DebugMenuDestroy
static void decomp_00303520(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4212B0;
    if ((b & 1) == 0) return ret(0x4212B0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00303520, 0)

// DebugMenuSourceDestroy
static void decomp_00303548(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4212E0;
    if ((b & 1) == 0) return ret(0x4212E0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00303548, 0)

// HeapSplit
static void decomp_00303570(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11 = i32(self + 4);
    int32_t v16 = i32(b + 4) - c;
    int32_t v19 = 0;
    if (((v11 + 0x10) & ~v11) + 0x20 < v16) {
        int32_t v24 = call(f_00303788, 0x3035C8, self, b + v11 + c + 1, v16);
        i32(b + 4) = c;
        v19 = v24;
    }
    return ret(v19);
}
DECOMP_PORT(00303570, 0)

// HeapJoin
static void decomp_003035E8(void) {
    const int32_t self = arg(0);
    int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1 = c;
    int32_t v2 = i32(v1);
    int32_t v4 = i32(self + 4);
    int32_t v11 = b;
    if (v2 + v4 + i32(v2 + 4) + 1 == i32(b)) {
        b = v1;
        v1 = v11;
    }
    int32_t v12 = i32(v1);
    int32_t v14 = i32(b);
    int32_t v21 = i32(v12 + 8);
    i32(v14 + 4) = i32(v14 + 4) + (((v4 + 0x10) & ~v4) + i32(v12 + 4));
    i32(v1) = v21;
    return ret(b);
}
DECOMP_PORT(003035E8, 0)

// HeapAreNeighbours
static void decomp_00303650(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1 = i32(self + 4);
    int32_t v7 = 0;
    if (b + v1 + i32(b + 4) + 1 == c || c + v1 + i32(c + 4) + 1 == b) v7 = 1;
    return ret(v7);
}
DECOMP_PORT(00303650, 0)

// HeapHeaderOf
static void decomp_00303690(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b - (i32(self + 4) + 1));
}
DECOMP_PORT(00303690, 0)

// HeapDataOf
static void decomp_003036A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b + i32(self + 4) + 1);
}
DECOMP_PORT(003036A0, 0)

// HeapAlign
static void decomp_003036B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 4);
    return ret((b + v1) & ~v1);
}
DECOMP_PORT(003036B0, 0)

// GenericParticleFindByName
static void decomp_003036C8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v28;
    int32_t i = 0;
    if (particle_lists::generic_count() > 0) {
        for (;;) {
            v18 = i * 0x18;
            int32_t v23 = call(f_003A7AB8, 0x30371C, self, v18 + 0x4AE6C8, 0x10);
            int32_t v27 = particle_lists::generic_count();
            if (v23 == 0) {
                v28 = v18 + 0x4AE6C8;
                return ret(v28);
            }
            ++i;
            if (i >= v27) break;
        }
    }
    v28 = 0;
    return ret(v28);
}
DECOMP_PORT(003036C8, 0)

// KindIsOutside
static void decomp_00303760(void) {
    const int32_t self = arg(0);
    int32_t v1 = 0;
    if (self == 2 || self == 4) v1 = 1;
    return ret(v1);
}
DECOMP_PORT(00303760, 0)

// HeapBlockInit
static void decomp_00303788(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(b + 0xC) = self;
    i32(b + 8) = 0;
    i32(b) = (int32_t)0xABCFEED0u;
    int32_t v5 = i32(self + 4);
    i32(b + 4) = c - ((v5 + 0x10) & ~v5);
    return ret(b);
}
DECOMP_PORT(00303788, 0)
