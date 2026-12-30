// Grids of triangles built from a picture of heights.
// Memory it takes, bytes: "index32_h" 128, "index32_v" 128.
// Called by: textures.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC38(void), f_0012E7D0(void), f_00331DF0(void), f_003563C8(void), f_00356558(void), f_00356BF8(void);
void f_00357350(void), f_003576E0(void), f_003A5E1C(void);
}

using namespace decomp_lang;

// SwizzleOrder4
static void decomp_003563C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v65;
    int32_t v5;
    int32_t v9;
    int32_t v14;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v34;
    int32_t v37;
    int32_t v42;
    int32_t v54;
    int32_t v57;
    int32_t v60;
    v5 = self;
    v9 = 0;
    v14 = 0;
L356408:
    for (;;) {
        v19 = v14 + 1;
        v20 = (v14 & 1) * 0x80;
        v21 = 0;
        v22 = v5 + 0x40;
        v23 = v20 * 4;
        for (;;) {
            v24 = v21 + 1;
            v26 = 0;
            v27 = v23 + 0x3DDEDC;
            v28 = v23 + 0x3DDED8;
            for (;;) {
                v29 = i32(v28);
                v30 = b + v9;
                v31 = v9 + b;
                v26 += 2;
                v34 = i32(v27);
                v37 = (v29 & 1) * 4;
                v20 += 4;
                v42 = (v34 & 1) * 4;
                v9 += 2;
                i8(v30) = ((u8(v5 + (int32_t)((uint32_t)v29 >> 1)) & (0xF << (v37 & 0x1F))) >> (v37 & 0x1F)) | (((((u8(v5 + (int32_t)((uint32_t)v34 >> 1)) & (0xF << (v42 & 0x1F))) >> (v42 & 0x1F)) & 0xFF) * 0x10) & -16);
                v54 = i32(v28 + 8);
                v28 += 0x10;
                v57 = i32(v27 + 8);
                v60 = (v54 & 1) * 4;
                v27 += 0x10;
                v65 = (v57 & 1) * 4;
                i8(v31 + 1) = ((u8(v5 + (int32_t)((uint32_t)v54 >> 1)) & (0xF << (v60 & 0x1F))) >> (v60 & 0x1F)) | (((((u8(v5 + (int32_t)((uint32_t)v57 >> 1)) & (0xF << (v65 & 0x1F))) >> (v65 & 0x1F)) & 0xFF) * 0x10) & -16);
                if ((uint32_t)v26 >= (uint32_t)4) {
                    v21 = v24;
                    v23 = v20 * 4;
                    if ((uint32_t)v21 < (uint32_t)0x10) break;
                    v14 = v19;
                    v5 = v22;
                    if ((uint32_t)v14 < (uint32_t)4) goto L356408;
                    return ret(0);
                }
            }
        }
    }
}
DECOMP_PORT(003563C8, 0)

// Swizzle32To4
static void decomp_00356558(void) {
    Frame frame(0x2B0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v137;
    int32_t i = 0;
    i32(frame.sp + 0x200) = d;
    int32_t v23 = call(f_0012E7D0, 0x3565A8, 0x80, 0x429548 /* "index32_h" */);
    int32_t v30 = call(f_0012E7D0, 0x3565BC, 0x80, 0x429558 /* "index32_v" */);
    int32_t v34 = 0;
    for (;;) {
        int32_t v39 = v34 * 4;
        int32_t v45 = i32(v39 + 0x3DE558) * 4;
        int32_t v46 = i32(v39 + 0x3DE560);
        int32_t v48 = i32(v39 + 0x3DE55C) * 4;
        i32(v45 + v23) = 0;
        int32_t v50 = v46 * 4;
        i32(v48 + v23) = 1;
        int32_t v54 = i32(v39 + 0x3DE564);
        i32(v50 + v23) = 2;
        int32_t v57 = v54 * 4;
        int32_t v58 = i32(v39 + 0x3DE568);
        i32(v57 + v23) = 3;
        int32_t v61 = v58 * 4;
        int32_t v64 = i32(v39 + 0x3DE56C);
        i32(v45 + v30) = i;
        i32(v48 + v30) = i;
        int32_t v67 = v64 * 4;
        i32(v61 + v23) = 4;
        int32_t v70 = i32(v39 + 0x3DE570);
        i32(v50 + v30) = i;
        i32(v67 + v23) = 5;
        int32_t v72 = v70 * 4;
        i32(v57 + v30) = i;
        int32_t v74 = i32(v39 + 0x3DE574);
        i32(v61 + v30) = i;
        i32(v67 + v30) = i;
        i32(v72 + v23) = 6;
        int32_t v76 = v74 * 4;
        i32(v72 + v30) = i;
        i32(v76 + v30) = i;
        i32(v76 + v23) = 7;
        ++i;
        v34 += 8;
        if (i >= 4) {
            int32_t j = 0;
            int32_t v88 = (-1 < b ? b : b + 0xF) >> 4;
            int32_t v89 = (-1 < self ? self : self + 0x1F) >> 5;
            i32(frame.sp + 0x204) = v88;
            if (v88 > 0) {
                int32_t v90 = c;
                int32_t v91 = 0;
                for (;;) {
                    int32_t k = 0;
                    if (v89 > 0) {
                        int32_t v94 = v91 + k;
                        for (;;) {
                            int32_t v100 = v90 + k * 0x10;
                            int32_t v101 = i32(v94 * 4 + 0x3DE4D8);
                            uint64_t v104 = u64(v100 + 8);
                            u64(frame.sp) = u64(v100);
                            u64(frame.sp + 8) = v104;
                            uint64_t v106 = u64(v100 + 0x48);
                            u64(frame.sp + 0x10) = u64(v100 + 0x40);
                            u64(frame.sp + 0x18) = v106;
                            uint64_t v108 = u64(v100 + 0x88);
                            u64(frame.sp + 0x20) = u64(v100 + 0x80);
                            u64(frame.sp + 0x28) = v108;
                            uint64_t v110 = u64(v100 + 0xC8);
                            u64(frame.sp + 0x30) = u64(v100 + 0xC0);
                            u64(frame.sp + 0x38) = v110;
                            uint64_t v112 = u64(v100 + 0x108);
                            u64(frame.sp + 0x40) = u64(v100 + 0x100);
                            u64(frame.sp + 0x48) = v112;
                            uint64_t v114 = u64(v100 + 0x148);
                            u64(frame.sp + 0x50) = u64(v100 + 0x140);
                            u64(frame.sp + 0x58) = v114;
                            uint64_t v116 = u64(v100 + 0x188);
                            u64(frame.sp + 0x60) = u64(v100 + 0x180);
                            u64(frame.sp + 0x68) = v116;
                            uint64_t v118 = u64(v100 + 0x1C8);
                            u64(frame.sp + 0x70) = u64(v100 + 0x1C0);
                            u64(frame.sp + 0x78) = v118;
                            uint64_t v120 = u64(v100 + 0x208);
                            u64(frame.sp + 0x80) = u64(v100 + 0x200);
                            u64(frame.sp + 0x88) = v120;
                            uint64_t v122 = u64(v100 + 0x248);
                            u64(frame.sp + 0x90) = u64(v100 + 0x240);
                            u64(frame.sp + 0x98) = v122;
                            uint64_t v124 = u64(v100 + 0x288);
                            u64(frame.sp + 0xA0) = u64(v100 + 0x280);
                            u64(frame.sp + 0xA8) = v124;
                            uint64_t v126 = u64(v100 + 0x2C8);
                            u64(frame.sp + 0xB0) = u64(v100 + 0x2C0);
                            u64(frame.sp + 0xB8) = v126;
                            uint64_t v128 = u64(v100 + 0x308);
                            u64(frame.sp + 0xC0) = u64(v100 + 0x300);
                            u64(frame.sp + 0xC8) = v128;
                            uint64_t v130 = u64(v100 + 0x348);
                            u64(frame.sp + 0xD0) = u64(v100 + 0x340);
                            u64(frame.sp + 0xD8) = v130;
                            uint64_t v132 = u64(v100 + 0x388);
                            u64(frame.sp + 0xE0) = u64(v100 + 0x380);
                            u64(frame.sp + 0xE8) = v132;
                            uint64_t v134 = u64(v100 + 0x3C8);
                            u64(frame.sp + 0xF0) = u64(v100 + 0x3C0);
                            u64(frame.sp + 0xF8) = v134;
                            v137 = call(f_003563C8, 0x35693C, frame.sp, frame.sp + 0x100);
                            if (v137 != 0) return ret(v137);
                            int32_t v141 = v101 * 4;
                            int32_t v153 = i32(frame.sp + 0x200) + i32(v141 + v30) * 0x800 + i32(v141 + v23) * 0x20;
                            uint64_t v156 = u64(frame.sp + 0x108);
                            uint64_t v157 = u64(frame.sp + 0x110);
                            uint64_t v158 = u64(frame.sp + 0x118);
                            u64(v153) = u64(frame.sp + 0x100);
                            u64(v153 + 8) = v156;
                            u64(v153 + 0x10) = v157;
                            u64(v153 + 0x18) = v158;
                            uint64_t v160 = u64(frame.sp + 0x128);
                            uint64_t v161 = u64(frame.sp + 0x130);
                            uint64_t v162 = u64(frame.sp + 0x138);
                            u64(v153 + 0x100) = u64(frame.sp + 0x120);
                            u64(v153 + 0x108) = v160;
                            u64(v153 + 0x110) = v161;
                            u64(v153 + 0x118) = v162;
                            uint64_t v164 = u64(frame.sp + 0x148);
                            uint64_t v165 = u64(frame.sp + 0x150);
                            uint64_t v166 = u64(frame.sp + 0x158);
                            u64(v153 + 0x200) = u64(frame.sp + 0x140);
                            u64(v153 + 0x208) = v164;
                            u64(v153 + 0x210) = v165;
                            u64(v153 + 0x218) = v166;
                            uint64_t v168 = u64(frame.sp + 0x168);
                            uint64_t v169 = u64(frame.sp + 0x170);
                            uint64_t v170 = u64(frame.sp + 0x178);
                            u64(v153 + 0x300) = u64(frame.sp + 0x160);
                            u64(v153 + 0x308) = v168;
                            u64(v153 + 0x310) = v169;
                            u64(v153 + 0x318) = v170;
                            uint64_t v172 = u64(frame.sp + 0x188);
                            uint64_t v173 = u64(frame.sp + 0x190);
                            uint64_t v174 = u64(frame.sp + 0x198);
                            u64(v153 + 0x400) = u64(frame.sp + 0x180);
                            u64(v153 + 0x408) = v172;
                            u64(v153 + 0x410) = v173;
                            u64(v153 + 0x418) = v174;
                            uint64_t v176 = u64(frame.sp + 0x1A8);
                            uint64_t v177 = u64(frame.sp + 0x1B0);
                            uint64_t v178 = u64(frame.sp + 0x1B8);
                            u64(v153 + 0x500) = u64(frame.sp + 0x1A0);
                            u64(v153 + 0x508) = v176;
                            u64(v153 + 0x510) = v177;
                            u64(v153 + 0x518) = v178;
                            uint64_t v180 = u64(frame.sp + 0x1C8);
                            uint64_t v181 = u64(frame.sp + 0x1D0);
                            uint64_t v182 = u64(frame.sp + 0x1D8);
                            u64(v153 + 0x600) = u64(frame.sp + 0x1C0);
                            u64(v153 + 0x608) = v180;
                            u64(v153 + 0x610) = v181;
                            u64(v153 + 0x618) = v182;
                            uint64_t v184 = u64(frame.sp + 0x1E8);
                            uint64_t v185 = u64(frame.sp + 0x1F0);
                            uint64_t v186 = u64(frame.sp + 0x1F8);
                            u64(v153 + 0x700) = u64(frame.sp + 0x1E0);
                            u64(v153 + 0x708) = v184;
                            u64(v153 + 0x710) = v185;
                            u64(v153 + 0x718) = v186;
                            ++k;
                            v94 = v91 + k;
                            if (k >= v89) break;
                        }
                    }
                    ++j;
                    v91 += v89;
                    v90 += 0x400;
                    if (j >= i32(frame.sp + 0x204)) break;
                }
            }
            if (v23 != 0) call(f_0012DC38, 0x356BB0, v23);
            v137 = 0;
            if (v30 != 0) {
                call(f_0012DC38, 0x356BC0, v30);
                v137 = 0;
            }
            return ret(v137);
        }
    }
}
DECOMP_PORT(00356558, 0)

// Swizzle32To8
static void decomp_00356BF8(void) {
    Frame frame(0x2B0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v21;
    int32_t v28;
    int32_t v32;
    int32_t i;
    int32_t v38;
    int32_t v44;
    int32_t v45;
    int32_t v47;
    int32_t v49;
    int32_t v53;
    int32_t v56;
    int32_t v57;
    int32_t v60;
    int32_t v63;
    int32_t v66;
    int32_t v69;
    int32_t v71;
    int32_t v73;
    int32_t v75;
    int32_t v82;
    int32_t v87;
    int32_t v88;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v95;
    int32_t v98;
    int32_t v108;
    int32_t v110;
    uint64_t v113;
    uint64_t v115;
    uint64_t v117;
    uint64_t v119;
    uint64_t v121;
    uint64_t v123;
    uint64_t v125;
    uint64_t v127;
    uint64_t v129;
    uint64_t v131;
    uint64_t v133;
    uint64_t v135;
    uint64_t v137;
    uint64_t v139;
    uint64_t v141;
    uint64_t v143;
    int32_t v144;
    int32_t v146;
    int32_t v148;
    int32_t v150;
    int32_t v151;
    int32_t j;
    int32_t v153;
    int32_t v154;
    int32_t v163;
    int32_t v164;
    int32_t v165;
    int32_t v169;
    int32_t v170;
    int32_t v187;
    uint64_t v190;
    uint64_t v191;
    uint64_t v192;
    uint64_t v194;
    uint64_t v195;
    uint64_t v196;
    uint64_t v198;
    uint64_t v199;
    uint64_t v200;
    uint64_t v202;
    uint64_t v203;
    uint64_t v204;
    uint64_t v206;
    uint64_t v207;
    uint64_t v208;
    uint64_t v210;
    uint64_t v211;
    uint64_t v212;
    uint64_t v214;
    uint64_t v215;
    uint64_t v216;
    uint64_t v218;
    uint64_t v219;
    uint64_t v220;
    i32(frame.sp + 0x200) = c;
    i32(frame.sp + 0x204) = d;
    v21 = call(f_0012E7D0, 0x356C44, 0x80, 0x429548 /* "index32_h" */);
    v28 = call(f_0012E7D0, 0x356C58, 0x80, 0x429558 /* "index32_v" */);
    v32 = 0;
    i = 0;
    for (;;) {
        v38 = v32 * 4;
        v44 = i32(v38 + 0x3DE658) * 4;
        v45 = i32(v38 + 0x3DE660);
        v47 = i32(v38 + 0x3DE65C) * 4;
        i32(v44 + v21) = 0;
        v49 = v45 * 4;
        i32(v47 + v21) = 1;
        v53 = i32(v38 + 0x3DE664);
        i32(v49 + v21) = 2;
        v56 = v53 * 4;
        v57 = i32(v38 + 0x3DE668);
        i32(v56 + v21) = 3;
        v60 = v57 * 4;
        v63 = i32(v38 + 0x3DE66C);
        i32(v44 + v28) = i;
        i32(v47 + v28) = i;
        v66 = v63 * 4;
        i32(v60 + v21) = 4;
        v69 = i32(v38 + 0x3DE670);
        i32(v49 + v28) = i;
        i32(v66 + v21) = 5;
        v71 = v69 * 4;
        i32(v56 + v28) = i;
        v73 = i32(v38 + 0x3DE674);
        i32(v60 + v28) = i;
        i32(v66 + v28) = i;
        i32(v71 + v21) = 6;
        v75 = v73 * 4;
        i32(v71 + v28) = i;
        i32(v75 + v28) = i;
        i32(v75 + v21) = 7;
        ++i;
        v32 += 8;
        if (i >= 4) {
            v82 = 0;
            v87 = (-1 < b ? b : b + 0xF) >> 4;
            v88 = (-1 < self ? self : self + 0xF) >> 4;
            if (v87 > 0) {
                for (;;) {
                    v89 = 0;
                    if (v88 <= 0) {
                        ++v82;
                    } else {
                        v90 = v82 + 1;
                        v91 = v82 * 0x10;
                        v95 = v82 * v88;
L356DB0:
                        for (;;) {
                            v98 = v89 + 1;
                            v108 = i32((v95 + v89) * 4 + 0x3DE5D8) * 4;
                            v110 = i32(frame.sp + 0x200) + v91 * 0x80 + v89 * 0x10;
                            v113 = u64(v110 + 8);
                            u64(frame.sp) = u64(v110);
                            u64(frame.sp + 8) = v113;
                            v115 = u64(v110 + 0x88);
                            u64(frame.sp + 0x10) = u64(v110 + 0x80);
                            u64(frame.sp + 0x18) = v115;
                            v117 = u64(v110 + 0x108);
                            u64(frame.sp + 0x20) = u64(v110 + 0x100);
                            u64(frame.sp + 0x28) = v117;
                            v119 = u64(v110 + 0x188);
                            u64(frame.sp + 0x30) = u64(v110 + 0x180);
                            u64(frame.sp + 0x38) = v119;
                            v121 = u64(v110 + 0x208);
                            u64(frame.sp + 0x40) = u64(v110 + 0x200);
                            u64(frame.sp + 0x48) = v121;
                            v123 = u64(v110 + 0x288);
                            u64(frame.sp + 0x50) = u64(v110 + 0x280);
                            u64(frame.sp + 0x58) = v123;
                            v125 = u64(v110 + 0x308);
                            u64(frame.sp + 0x60) = u64(v110 + 0x300);
                            u64(frame.sp + 0x68) = v125;
                            v127 = u64(v110 + 0x388);
                            u64(frame.sp + 0x70) = u64(v110 + 0x380);
                            u64(frame.sp + 0x78) = v127;
                            v129 = u64(v110 + 0x408);
                            u64(frame.sp + 0x80) = u64(v110 + 0x400);
                            u64(frame.sp + 0x88) = v129;
                            v131 = u64(v110 + 0x488);
                            u64(frame.sp + 0x90) = u64(v110 + 0x480);
                            u64(frame.sp + 0x98) = v131;
                            v133 = u64(v110 + 0x508);
                            u64(frame.sp + 0xA0) = u64(v110 + 0x500);
                            u64(frame.sp + 0xA8) = v133;
                            v135 = u64(v110 + 0x588);
                            u64(frame.sp + 0xB0) = u64(v110 + 0x580);
                            u64(frame.sp + 0xB8) = v135;
                            v137 = u64(v110 + 0x608);
                            u64(frame.sp + 0xC0) = u64(v110 + 0x600);
                            u64(frame.sp + 0xC8) = v137;
                            v139 = u64(v110 + 0x688);
                            u64(frame.sp + 0xD0) = u64(v110 + 0x680);
                            u64(frame.sp + 0xD8) = v139;
                            v141 = u64(v110 + 0x708);
                            u64(frame.sp + 0xE0) = u64(v110 + 0x700);
                            u64(frame.sp + 0xE8) = v141;
                            v143 = u64(v110 + 0x788);
                            u64(frame.sp + 0xF0) = u64(v110 + 0x780);
                            u64(frame.sp + 0xF8) = v143;
                            v144 = frame.sp;
                            v146 = 0;
                            v148 = 0;
                            for (;;) {
                                v150 = v148 + 1;
                                v151 = (v148 & 1) * 0x40;
                                j = 0;
                                v153 = v144 + 0x40;
                                for (;;) {
                                    v154 = v151 * 4;
                                    v163 = v144 + i32(v154 + 0x3DE2DC);
                                    v164 = v146 + frame.sp + 0x100;
                                    i8(frame.sp + v146 + 0x100) = u8(v144 + i32(v154 + 0x3DE2D8));
                                    v165 = v146 + frame.sp + 0x100;
                                    v146 += 4;
                                    v169 = i32(v154 + 0x3DE2E4);
                                    v170 = v144 + i32(v154 + 0x3DE2E0);
                                    i8(v164 + 1) = u8(v163);
                                    v151 += 4;
                                    i8(v165 + 2) = u8(v170);
                                    ++j;
                                    i8(v165 + 3) = u8(v144 + v169);
                                    if ((uint32_t)j >= (uint32_t)0x10) {
                                        v148 = v150;
                                        v144 = v153;
                                        if ((uint32_t)v148 < (uint32_t)4) break;
                                        v187 = i32(frame.sp + 0x204) + i32(v108 + v28) * 0x800 + i32(v108 + v21) * 0x20;
                                        v190 = u64(frame.sp + 0x108);
                                        v191 = u64(frame.sp + 0x110);
                                        v192 = u64(frame.sp + 0x118);
                                        u64(v187) = u64(frame.sp + 0x100);
                                        u64(v187 + 8) = v190;
                                        u64(v187 + 0x10) = v191;
                                        u64(v187 + 0x18) = v192;
                                        v194 = u64(frame.sp + 0x128);
                                        v195 = u64(frame.sp + 0x130);
                                        v196 = u64(frame.sp + 0x138);
                                        u64(v187 + 0x100) = u64(frame.sp + 0x120);
                                        u64(v187 + 0x108) = v194;
                                        u64(v187 + 0x110) = v195;
                                        u64(v187 + 0x118) = v196;
                                        v198 = u64(frame.sp + 0x148);
                                        v199 = u64(frame.sp + 0x150);
                                        v200 = u64(frame.sp + 0x158);
                                        u64(v187 + 0x200) = u64(frame.sp + 0x140);
                                        u64(v187 + 0x208) = v198;
                                        u64(v187 + 0x210) = v199;
                                        u64(v187 + 0x218) = v200;
                                        v202 = u64(frame.sp + 0x168);
                                        v203 = u64(frame.sp + 0x170);
                                        v204 = u64(frame.sp + 0x178);
                                        u64(v187 + 0x300) = u64(frame.sp + 0x160);
                                        u64(v187 + 0x308) = v202;
                                        u64(v187 + 0x310) = v203;
                                        u64(v187 + 0x318) = v204;
                                        v206 = u64(frame.sp + 0x188);
                                        v207 = u64(frame.sp + 0x190);
                                        v208 = u64(frame.sp + 0x198);
                                        u64(v187 + 0x400) = u64(frame.sp + 0x180);
                                        u64(v187 + 0x408) = v206;
                                        u64(v187 + 0x410) = v207;
                                        u64(v187 + 0x418) = v208;
                                        v210 = u64(frame.sp + 0x1A8);
                                        v211 = u64(frame.sp + 0x1B0);
                                        v212 = u64(frame.sp + 0x1B8);
                                        u64(v187 + 0x500) = u64(frame.sp + 0x1A0);
                                        u64(v187 + 0x508) = v210;
                                        u64(v187 + 0x510) = v211;
                                        u64(v187 + 0x518) = v212;
                                        v214 = u64(frame.sp + 0x1C8);
                                        v215 = u64(frame.sp + 0x1D0);
                                        v216 = u64(frame.sp + 0x1D8);
                                        u64(v187 + 0x600) = u64(frame.sp + 0x1C0);
                                        u64(v187 + 0x608) = v214;
                                        u64(v187 + 0x610) = v215;
                                        u64(v187 + 0x618) = v216;
                                        v218 = u64(frame.sp + 0x1E8);
                                        v219 = u64(frame.sp + 0x1F0);
                                        v220 = u64(frame.sp + 0x1F8);
                                        u64(v187 + 0x700) = u64(frame.sp + 0x1E0);
                                        u64(v187 + 0x708) = v218;
                                        u64(v187 + 0x710) = v219;
                                        u64(v187 + 0x718) = v220;
                                        v89 = v98;
                                        v95 = v82 * v88;
                                        if (v89 < v88) goto L356DB0;
                                        v82 = v90;
                                        goto L3572F0;
                                    }
                                }
                            }
                        }
                    }
L3572F0:
                    if (v82 >= v87) break;
                }
            }
            if (v21 != 0) call(f_0012DC38, 0x35730C, v21);
            if (v28 != 0) call(f_0012DC38, 0x35731C, v28);
            return ret(0);
        }
    }
}
DECOMP_PORT(00356BF8, 0)

// SwizzlePicture4
static void decomp_00357350(void) {
    Frame frame(0x40D0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v132;
    int32_t v5;
    int32_t v146;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v149;
    int32_t v153;
    int32_t v158;
    int32_t k;
    int32_t v161;
    int32_t i;
    int32_t v55;
    int32_t v64;
    int32_t v69;
    int32_t j;
    int32_t v75;
    int32_t v77;
    int32_t v85;
    int32_t v86;
    int32_t v87;
    int32_t v88;
    int32_t v90;
    int32_t v93;
    int32_t v97;
    int32_t v104;
    int32_t v110;
    int32_t v118;
    int32_t v125;
    v5 = 0;
    i32(frame.sp + 0x4000) = c;
    i32(frame.sp + 0x4004) = d;
    if (self == 0x400) {
        v20 = 0x3FF;
        v21 = 0x47E;
        v22 = b - 1;
        v23 = b + 0x7E;
    } else {
        v20 = self - 1;
        v21 = self + 0x7E;
        v22 = b - 1;
        v23 = b + 0x7E;
        ++v5;
        for (;;) {
            if (v5 >= 0xB || self == 0x400 >> (v5 & 0x1F)) break;
            ++v5;
        }
    }
    if (v5 == 0xB) call(f_00331DF0, 0x3573F8, 0x429568, b, c, d);
    if (b != 0x400) {
        i = 1;
        for (;;) {
            if (i >= 0xB || b == 0x400 >> (i & 0x1F)) {
                if (i != 0xB) break;
                call(f_00331DF0, 0x35743C, 0x429590, -1);
                break;
            }
            ++i;
        }
    }
    v55 = (-1 < v20 ? v20 : v21) >> 7;
    i32(frame.sp + 0x4008) = ((-1 < v22 ? v22 : v23) >> 7) + 1;
    if (v55 != 0) {
        v64 = 0x40;
        i32(frame.sp + 0x4010) = 0x20;
    } else {
        v64 = (self + (int32_t)((uint32_t)self >> 0x1F)) >> 1;
        i32(frame.sp + 0x4010) = (-1 < self ? self : self + 3) >> 2;
    }
    if (i32(frame.sp + 0x4008) != 1) {
        v69 = 0x100;
        i32(frame.sp + 0x400C) = 0x80;
    } else {
        i32(frame.sp + 0x400C) = b;
        v69 = b * 2;
    }
    j = 0;
    if (i32(frame.sp + 0x4008) > 0) {
        i32(frame.sp + 0x401C) = 0;
        i32(frame.sp + 0x4020) = 0;
        i32(frame.sp + 0x4014) = v69 * (v55 + 1);
        for (;;) {
            v75 = 0;
            if (v55 + 1 > 0) {
                i32(frame.sp + 0x4018) = frame.sp + 0x2000;
                v77 = i32(frame.sp + 0x4000);
                for (;;) {
                    v85 = v77 + i32(frame.sp + 0x4020) * (v55 + 1) + v64 * v75;
                    v86 = i32(frame.sp + 0x400C);
                    v87 = frame.sp;
                    if (v86 > 0) {
                        v88 = v86;
                        v90 = (0 - v88) & 3;
                        v93 = v64 * (v55 + 1);
                        if (v90 != 0) {
                            if (v90 < 3) {
                                v97 = v85;
                                if (v90 < 2) {
                                    v85 += v93;
                                    call(f_003A5E1C, 0x357548, frame.sp, v97, v64);
                                    --v88;
                                    v87 = frame.sp + 0x40;
                                }
                                v104 = v85;
                                v85 += v93;
                                call(f_003A5E1C, 0x357564, v87, v104, v64);
                                v87 += 0x40;
                                --v88;
                            }
                            v110 = v85;
                            v85 += v93;
                            call(f_003A5E1C, 0x357580, v87, v110, v64);
                            --v88;
                            v87 += 0x40;
                            if (v88 == 0) goto L3575EC;
                        }
                        for (;;) {
                            v118 = v85 + v93;
                            call(f_003A5E1C, 0x3575A4, v87, v85, v64);
                            v88 -= 4;
                            v125 = v118 + v93;
                            call(f_003A5E1C, 0x3575BC, v87 + 0x40, v118, v64);
                            v132 = v125 + v93;
                            call(f_003A5E1C, 0x3575D0, v87 + 0x80, v125, v64);
                            v85 = v132 + v93;
                            call(f_003A5E1C, 0x3575E4, v87 + 0xC0, v132, v64);
                            v87 += 0x100;
                            if (v88 == 0) break;
                        }
                    }
L3575EC:
                    v146 = call(f_00356558, 0x357600, 0x80, 0x80, frame.sp, i32(frame.sp + 0x4018));
                    v149 = i32(frame.sp + 0x4004);
                    if (v146 != 0) return ret(v146);
                    v153 = i32(frame.sp + 0x4018);
                    v158 = v149 + i32(frame.sp + 0x401C) * (v55 + 1) + v69 * v75;
                    k = 0;
                    if (i32(frame.sp + 0x4010) <= 0) {
                        ++v75;
                    } else {
                        v161 = v75 + 1;
                        for (;;) {
                            ++k;
                            call(f_003A5E1C, 0x357644, v158, v153, v69);
                            v153 += 0x100;
                            v158 += i32(frame.sp + 0x4014);
                            if (k >= i32(frame.sp + 0x4010)) {
                                v75 = v161;
                                break;
                            }
                        }
                    }
                    v77 = i32(frame.sp + 0x4000);
                    if (v75 >= v55 + 1) break;
                }
            }
            ++j;
            i32(frame.sp + 0x401C) = i32(frame.sp + 0x401C) + v69 * 0x20;
            i32(frame.sp + 0x4020) = i32(frame.sp + 0x4020) + v64 * 0x80;
            if (j >= i32(frame.sp + 0x4008)) break;
        }
    }
    v146 = 0;
    return ret(v146);
}
DECOMP_PORT(00357350, kDiffNoResult)

// SwizzlePicture8
static void decomp_003576E0(void) {
    Frame frame(0x40D0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v132;
    int32_t v5;
    int32_t v146;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t k;
    int32_t v157;
    int32_t v161;
    int32_t v162;
    int32_t i;
    int32_t v57;
    int32_t v60;
    int32_t v68;
    int32_t j;
    int32_t v75;
    int32_t v77;
    int32_t v81;
    int32_t v82;
    int32_t v87;
    int32_t v88;
    int32_t v90;
    int32_t v93;
    int32_t v97;
    int32_t v104;
    int32_t v110;
    int32_t v118;
    int32_t v125;
    v5 = 0;
    i32(frame.sp + 0x4000) = c;
    i32(frame.sp + 0x4004) = d;
    if (self == 0x400) {
        v20 = 0x3FF;
        v21 = 0x47E;
        v22 = b - 1;
        v23 = b + 0x3E;
    } else {
        v20 = self - 1;
        v21 = self + 0x7E;
        v22 = b - 1;
        v23 = b + 0x3E;
        ++v5;
        for (;;) {
            if (v5 >= 0xB || self == 0x400 >> (v5 & 0x1F)) break;
            ++v5;
        }
    }
    if (v5 == 0xB) call(f_00331DF0, 0x357788, 0x4295B8, b, c, d);
    if (b != 0x400) {
        i = 1;
        for (;;) {
            if (i >= 0xB || b == 0x400 >> (i & 0x1F)) {
                if (i != 0xB) break;
                call(f_00331DF0, 0x3577CC, 0x4295E0);
                break;
            }
            ++i;
        }
    }
    v57 = (-1 < v20 ? v20 : v21) >> 7;
    i32(frame.sp + 0x4008) = ((-1 < v22 ? v22 : v23) >> 6) + 1;
    if (v57 != 0) {
        v60 = 0x80;
        i32(frame.sp + 0x400C) = 0x100;
    } else {
        v60 = self;
        i32(frame.sp + 0x400C) = v60 * 2;
    }
    if (i32(frame.sp + 0x4008) != 1) {
        v68 = 0x20;
        i32(frame.sp + 0x4010) = 0x40;
    } else {
        i32(frame.sp + 0x4010) = b;
        v68 = (b + (int32_t)((uint32_t)b >> 0x1F)) >> 1;
    }
    j = 0;
    if (i32(frame.sp + 0x4008) > 0) {
        i32(frame.sp + 0x401C) = 0;
        i32(frame.sp + 0x4020) = 0;
        i32(frame.sp + 0x4014) = i32(frame.sp + 0x400C) * (v57 + 1);
        for (;;) {
            v75 = 0;
            if (v57 + 1 > 0) {
                i32(frame.sp + 0x4018) = frame.sp + 0x2000;
                v77 = i32(frame.sp + 0x4000);
                for (;;) {
                    v81 = i32(frame.sp + 0x4010);
                    v82 = frame.sp;
                    v87 = v77 + i32(frame.sp + 0x4020) * (v57 + 1) + v60 * v75;
                    if (v81 > 0) {
                        v88 = v81;
                        v90 = (0 - v88) & 3;
                        v93 = v60 * (v57 + 1);
                        if (v90 != 0) {
                            if (v90 < 3) {
                                v97 = v87;
                                if (v90 < 2) {
                                    v87 += v93;
                                    call(f_003A5E1C, 0x3578D0, frame.sp, v97, v60);
                                    --v88;
                                    v82 = frame.sp + 0x80;
                                }
                                v104 = v87;
                                v87 += v93;
                                call(f_003A5E1C, 0x3578EC, v82, v104, v60);
                                v82 += 0x80;
                                --v88;
                            }
                            v110 = v87;
                            v87 += v93;
                            call(f_003A5E1C, 0x357908, v82, v110, v60);
                            --v88;
                            v82 += 0x80;
                            if (v88 == 0) goto L357974;
                        }
                        for (;;) {
                            v118 = v87 + v93;
                            call(f_003A5E1C, 0x35792C, v82, v87, v60);
                            v88 -= 4;
                            v125 = v118 + v93;
                            call(f_003A5E1C, 0x357944, v82 + 0x80, v118, v60);
                            v132 = v125 + v93;
                            call(f_003A5E1C, 0x357958, v82 + 0x100, v125, v60);
                            v87 = v132 + v93;
                            call(f_003A5E1C, 0x35796C, v82 + 0x180, v132, v60);
                            v82 += 0x200;
                            if (v88 == 0) break;
                        }
                    }
L357974:
                    v146 = call(f_00356BF8, 0x357988, 0x80, 0x40, frame.sp, i32(frame.sp + 0x4018));
                    k = 0;
                    if (v146 != 0) return ret(v146);
                    v157 = i32(frame.sp + 0x4018);
                    v161 = i32(frame.sp + 0x4004) + i32(frame.sp + 0x4014) * i32(frame.sp + 0x401C) + i32(frame.sp + 0x400C) * v75;
                    if (v68 <= 0) {
                        ++v75;
                    } else {
                        v162 = v75 + 1;
                        for (;;) {
                            ++k;
                            call(f_003A5E1C, 0x3579D4, v161, v157, i32(frame.sp + 0x400C));
                            v157 += 0x100;
                            v161 += i32(frame.sp + 0x4014);
                            if (k >= v68) {
                                v75 = v162;
                                break;
                            }
                        }
                    }
                    v77 = i32(frame.sp + 0x4000);
                    if (v75 >= v57 + 1) break;
                }
            }
            ++j;
            i32(frame.sp + 0x4020) = i32(frame.sp + 0x4020) + v60 * 0x40;
            i32(frame.sp + 0x401C) = i32(frame.sp + 0x401C) + v68;
            if (j >= i32(frame.sp + 0x4008)) break;
        }
    }
    v146 = 0;
    return ret(v146);
}
DECOMP_PORT(003576E0, kDiffNoResult)

// MeshStripsStaticInit
static void decomp_00357A68(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x357A7C, 0x4D2D60));
}
DECOMP_PORT(00357A68, 0)

// SwizzleOrder8
static void decomp_00357A88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = self;
    int32_t v9 = 0;
    int32_t v10 = 0;
    for (;;) {
        int32_t v12 = v10 + 1;
        int32_t v13 = (v10 & 1) * 0x40;
        int32_t i = 0;
        int32_t v15 = v8 + 0x40;
        for (;;) {
            int32_t v16 = v13 * 4;
            int32_t v22 = b + v9;
            int32_t v24 = v9 + b;
            int32_t v25 = v9 + b;
            v9 += 4;
            i8(v22) = u8(v8 + i32(v16 + 0x3DE2D8));
            v13 += 4;
            i8(v24 + 1) = u8(v8 + i32(v16 + 0x3DE2DC));
            i8(v25 + 2) = u8(v8 + i32(v16 + 0x3DE2E0));
            ++i;
            i8(v25 + 3) = u8(v8 + i32(v16 + 0x3DE2E4));
            if ((uint32_t)i >= (uint32_t)0x10) {
                v10 = v12;
                v8 = v15;
                if ((uint32_t)v10 < (uint32_t)4) break;
                return ret(0);
            }
        }
    }
}
DECOMP_PORT(00357A88, 0)

// SwizzlePicture
static void decomp_00357B58(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v13;
    if (self != 4) {
        v13 = -1;
        if (self == 8) v13 = call(f_003576E0, 0x357BA4, b, c, d, e);
    } else {
        v13 = call(f_00357350, 0x357B7C, b, c, d, e);
    }
    return ret(v13);
}
DECOMP_PORT(00357B58, kDiffNoResult)
