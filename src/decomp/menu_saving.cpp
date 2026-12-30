// Boxes about the memory card.
// Files: msaving.lyt, gsaving.lyt, mem3line.lyt, gmem3lin.lyt, *uibig.res/mc_check.img, *uibig.res/mc_full.img, *uibig.res/mc_notfound.img.
// Names it looks up (settings, widgets, parts): SAVING, title, circle_list, occurred, card, Loading, saving, Saving, ard, Formating, ormating,
// circle1, circle2, circle3, line1, line2, line3, line4, line5, lbutton, rbutton, Format, FORMAT, RETRY, YES, SAVE.
// Memory it takes, bytes: "string_list" 20.
// State: 0x4A8218, 0x4A8220, 0x4A8210, 0x4A8244, 0x4A8230, 0x4A823C, 0x3D7564, 0x3D7568, 0x3D7560, 0x4A8240.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/canvas.h"
#include "layout/view.h"

extern "C" {
void f_00119290(void), f_0011F9A0(void), f_0012E870(void), f_00270C10(void), f_00271420(void), f_00271490(void), f_00271D50(void);
void f_00273790(void), f_00273890(void), f_00273988(void), f_002B55D0(void), f_002B5A90(void), f_00331DF0(void), f_00331E48(void);
void f_003332D0(void), f_00337718(void), f_0033A410(void), f_0033EC78(void), f_0033ECF0(void), f_0033ED00(void), f_0033ED98(void);
void f_0033EE80(void), f_0033F260(void), f_00342778(void), f_00348C40(void), f_00349078(void), f_00349288(void), f_003A5FD0(void);
void f_003A78A0(void);
}

using namespace decomp_lang;

// SavingBoxShow
static void decomp_002B3C80(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    int32_t v43;
    int32_t v44;
    int32_t v45;
    int32_t v46;
    int32_t v131;
    int32_t v186;
    int32_t v7 = 0;
    int32_t v15 = call(f_00337718, 0x2B3CB8);
    i32(0x4A8234) = v15 + 0x5DC;
    i32(0x4A8238) = v15 + 0x3E8;
    i32(0x4A8230) = self;
    i32(0x4A823C) = 0;
    int32_t v24 = call(f_0011F9A0, 0x2B3CE4);
    i32(frame.sp + 0xC0) = v24;
    if (v24 != 0) {
        i32(frame.sp + 0xC8) = frame.sp + 0xA0;
        v43 = frame.sp + 0x14;
        i32(frame.sp + 0xC4) = frame.sp + 0x80;
        v44 = frame.sp + 0x28;
        v45 = frame.sp + 0x3C;
        v46 = frame.sp + 0x50;
        v131 = i32(self);
    } else {
        int32_t v31 = call(f_0012E870, 0x2B3D00, 0x14, 0x4169D8 /* "string_list" */);
        v7 = call(f_00273790, 0x2B3D14, v31, 0xE, 0x20);
        v43 = frame.sp + 0x14;
        v44 = frame.sp + 0x28;
        v45 = frame.sp + 0x3C;
        v46 = frame.sp + 0x50;
        i32(frame.sp + 0xC8) = frame.sp + 0xA0;
        i32(frame.sp + 0xC4) = frame.sp + 0x80;
        call(f_00273988, 0x2B3D48, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3D58, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3D68, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3D78, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3D88, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3D98, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3DA8, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3DB8, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3DC8, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3DD8, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3DE8, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3DF8, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3E08, v7, 0x4169E8 /* "SAVING" */, 0);
        call(f_00273988, 0x2B3E18, v7, 0x4169E8 /* "SAVING" */, 0);
        v131 = i32(self);
    }
    i32(frame.sp + 4) = 8;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 8) = 0x2B5910;
    i32(v43 + 0x10) = 0;
    i32(v43 + 4) = 8;
    i32(v43 + 8) = 0x2B5918;
    i32(v43 + 0xC) = 1;
    int32_t v143 = i32(v131 + 0xC);
    i32(frame.sp) = 0x4169B0;
    i32(frame.sp + 0x14) = 0x4169B0;
    int32_t v145 = call_at(v143, 0x2B3E9C, self, 0x2B5918, v131, kKeep, 0x2B0000, 0x410000);
    int32_t v153 = call_at(i32(i32(self) + 0xC), 0x2B3EB0, self);
    i32(v44 + 0xC) = call(f_003A78A0, 0x2B3EB8, v153);
    i32(v44 + 4) = 3;
    i32(v44 + 0x10) = 0;
    i32(v44 + 8) = v145;
    i32(v45 + 4) = 0xA;
    i32(v45 + 0x10) = 0;
    i32(v45 + 0xC) = 0;
    i32(v45 + 8) = v7;
    i32(frame.sp + 0x28) = 0x4169F0 /* "title" */;
    i32(frame.sp + 0x3C) = 0x4169F8 /* "circle_list" */;
    i32(v46 + 4) = 8;
    i32(frame.sp + 0x50) = 0x4169B0;
    i32(v46 + 8) = 0x29FB78;
    i32(v46 + 0xC) = 2;
    i32(v46 + 0x10) = 0;
    uint64_t v171 = u64(0x4A8218);
    int32_t v172 = i32(0x4A8220);
    u64(frame.sp + 0x64) = u64(0x4A8210);
    u64(frame.sp + 0x6C) = v171;
    i32(frame.sp + 0x74) = v172;
    int32_t v174 = i32(frame.sp + 0xC8);
    if (i32(frame.sp + 0xC0) != 0) {
        uint64_t v177 = u64(0x4A8218);
        int32_t v178 = i32(0x4A8220);
        u64(frame.sp + 0x3C) = u64(0x4A8210);
        u64(frame.sp + 0x44) = v177;
        i32(frame.sp + 0x4C) = v178;
        v174 = i32(frame.sp + 0xC8);
    }
    call(f_003A5FD0, 0x2B3F8C, v174, 0, 0x14);
    if (i32(frame.sp + 0xC0) == 0) {
        v186 = 0x416A18 /* "msaving.lyt" */;
    } else {
        v186 = 0x416A08 /* "gsaving.lyt" */;
    }
    i32(frame.sp + 0xA0) = v186;
    i32(frame.sp + 0xA8) = 0x2B5858;
    i32(frame.sp + 0xA4) = frame.sp;
    u64(frame.sp + 0x80) = u64(frame.sp + 0xA0);
    u64(frame.sp + 0x88) = u64(frame.sp + 0xA8);
    i32(frame.sp + 0x90) = i32(frame.sp + 0xB0);
    int32_t v197 = call(f_00270C10, 0x2B3FF8, i32(frame.sp + 0xC4), -999, -999, 1);
    if (i32(frame.sp + 0xC0) == 0) {
        int32_t v202 = v7;
        if (v7 != 0) v197 = call(f_00273890, 0x2B4014, v202, 3);
    }
    return ret(v197);
}
DECOMP_PORT(002B3C80, 0)

// SavingShowError
static void decomp_002B4048(void) {
    Frame frame(0x380);
    const int32_t self = arg(0);
    int32_t v5;
    uint64_t v263;
    int32_t v264;
    int32_t v13;
    int32_t v49;
    int32_t v50;
    int32_t v54;
    int32_t v56;
    uint64_t v57;
    int32_t v64;
    uint64_t v66;
    uint64_t v67;
    uint64_t v68;
    int32_t v69;
    uint64_t v70;
    uint64_t v71;
    uint64_t v72;
    int32_t v73;
    uint64_t v74;
    int32_t v78;
    int32_t v79;
    uint64_t v89;
    uint64_t v90;
    uint64_t v91;
    int32_t v92;
    int32_t v93;
    int32_t v94;
    uint64_t v95;
    uint64_t v96;
    uint64_t v97;
    int32_t v98;
    int32_t v99;
    uint64_t v100;
    uint64_t v101;
    int32_t v105;
    int32_t v106;
    int32_t v113;
    int32_t v115;
    uint64_t v116;
    uint64_t v117;
    int32_t v118;
    uint64_t v119;
    uint64_t v120;
    int32_t v121;
    int32_t v122;
    uint64_t v123;
    int32_t v124;
    uint64_t v125;
    int32_t v126;
    int32_t v129;
    uint64_t v140;
    int32_t v142;
    int32_t v143;
    int32_t v144;
    uint64_t v145;
    uint64_t v146;
    int32_t v147;
    int32_t v148;
    uint64_t v149;
    uint64_t v150;
    int32_t v151;
    int32_t v152;
    uint64_t v153;
    int32_t v154;
    uint64_t v168;
    int32_t v170;
    int32_t v171;
    int32_t v172;
    uint64_t v173;
    uint64_t v174;
    int32_t v175;
    uint64_t v176;
    uint64_t v177;
    uint64_t v178;
    int32_t v179;
    uint64_t v180;
    uint64_t v181;
    int32_t v182;
    uint64_t v183;
    uint64_t v184;
    v5 = u8(0x416A28);
    i8(frame.sp) = v5;
    v13 = (uint32_t)self < (uint32_t)0xB;
    call(f_003A5FD0, 0x2B4090, frame.sp + 1, 0, 0x1F);
    i8(frame.sp + 0x20) = v5;
    call(f_003A5FD0, 0x2B40A4, frame.sp + 0x21, 0, 0x7F);
    i8(frame.sp + 0xA0) = v5;
    call(f_003A5FD0, 0x2B40B8, frame.sp + 0xA1, 0, 0x7F);
    i8(frame.sp + 0x120) = v5;
    call(f_003A5FD0, 0x2B40CC, frame.sp + 0x121, 0, 0x7F);
    if (v13 == 0) {
        call(f_00331E48, 0x2B4424, 0x416BE8 /* "mmemcard: Unknown status passed from memory card controller" */);
        v168 = u64(0x416C38 /* "An unknown error occured. Please" */);
        v170 = u8(0x416C36);
        v171 = i32(0x416C30 /* "error!" */);
        v172 = u16(0x416C34);
        v173 = u64(0x416C60 /* "insert another memory card" */);
        v174 = u64(0x416C80 /* "into MEMORY CARD slot 1" */);
        v175 = u8(0x416C58);
        v176 = u64(0x416C40 /* "wn error occured. Please" */);
        v177 = u64(0x416C48 /* " occured. Please" */);
        v178 = u64(0x416C50 /* ". Please" */);
        v179 = u8(0x416C7A);
        v180 = u64(0x416C68 /* "nother memory card" */);
        v181 = u64(0x416C70 /* "emory card" */);
        v182 = u16(0x416C78);
        v183 = u64(0x416C88 /* "ORY CARD slot 1" */);
        v184 = u64(0x416C90 /* " slot 1" */);
        u64(frame.sp) = u64(0x416C28 /* "Unknown error!" */);
        i32(frame.sp + 8) = v171;
        i16(frame.sp + 0xC) = v172;
        i8(frame.sp + 0xE) = v170;
        u64(frame.sp + 0x20) = v168;
        u64(frame.sp + 0x28) = v176;
        u64(frame.sp + 0x30) = v177;
        u64(frame.sp + 0x38) = v178;
        i8(frame.sp + 0x40) = v175;
        u64(frame.sp + 0xA0) = v173;
        u64(frame.sp + 0xA8) = v180;
        u64(frame.sp + 0xB0) = v181;
        i16(frame.sp + 0xB8) = v182;
        i8(frame.sp + 0xBA) = v179;
        u64(frame.sp + 0x120) = v174;
        u64(frame.sp + 0x128) = v183;
        u64(frame.sp + 0x130) = v184;
    } else {
        if (self == 1) {
            v140 = u64(0x416AA0 /* "An error loading your game" */);
            v142 = u8(0x416A9E);
            v143 = i32(0x416A98 /* "Error!" */);
            v144 = u16(0x416A9C);
            v145 = u64(0x416AC0 /* "from the memory card" */);
            v146 = u64(0x416AD8 /* "occurred" */);
            v147 = u8(0x416ABA);
            v148 = u8(0x416AE0);
            v149 = u64(0x416AA8 /* " loading your game" */);
            v150 = u64(0x416AB0 /* " your game" */);
            v151 = u16(0x416AB8);
            v152 = u8(0x416AD4);
            v153 = u64(0x416AC8 /* " memory card" */);
            v154 = i32(0x416AD0 /* "card" */);
            u64(frame.sp) = u64(0x416A90 /* "Loading Error!" */);
            i32(frame.sp + 8) = v143;
            i16(frame.sp + 0xC) = v144;
            i8(frame.sp + 0xE) = v142;
            u64(frame.sp + 0x20) = v140;
            u64(frame.sp + 0x28) = v149;
            u64(frame.sp + 0x30) = v150;
            i16(frame.sp + 0x38) = v151;
            i8(frame.sp + 0x3A) = v147;
            u64(frame.sp + 0xA0) = v145;
            u64(frame.sp + 0xA8) = v153;
            i32(frame.sp + 0xB0) = v154;
            i8(frame.sp + 0xB4) = v152;
            u64(frame.sp + 0x120) = v146;
            i8(frame.sp + 0x128) = v148;
        } else {
            if (self == 2) {
                u64(frame.sp) = u64(0x416A60 /* "Loading" */);
            } else {
                if (self != 3) {
                    if (self == 4) {
                        v113 = u16(0x416AF4);
                        v115 = i32(0x416AF0 /* "rror!" */);
                        v116 = u64(0x416AF8 /* "An error occurred while saving" */);
                        v117 = u64(0x416B18 /* "your game on the memory card" */);
                        v118 = u8(0x416B16);
                        v119 = u64(0x416B00 /* " occurred while saving" */);
                        v120 = u64(0x416B08 /* "d while saving" */);
                        v121 = i32(0x416B10 /* "saving" */);
                        v122 = u16(0x416B14);
                        v123 = u64(0x416B28 /* " memory card" */);
                        v124 = u8(0x416B34);
                        v125 = u64(0x416B20 /* "e on the memory card" */);
                        v126 = i32(0x416B30 /* "card" */);
                        u64(frame.sp) = u64(0x416AE8 /* "Saving Error!" */);
                        i32(frame.sp + 8) = v115;
                        i16(frame.sp + 0xC) = v113;
                        u64(frame.sp + 0x20) = v116;
                        u64(frame.sp + 0x28) = v119;
                        u64(frame.sp + 0x30) = v120;
                        i32(frame.sp + 0x38) = v121;
                        i16(frame.sp + 0x3C) = v122;
                        i8(frame.sp + 0x3E) = v118;
                        u64(frame.sp + 0xA0) = v117;
                        u64(frame.sp + 0xA8) = v125;
                        u64(frame.sp + 0xB0) = v123;
                        i32(frame.sp + 0xB8) = v126;
                        i8(frame.sp + 0xBC) = v124;
                    } else {
                        if (self == 5) {
                            v105 = u8(0x416A6E);
                            v106 = u16(0x416A6C);
                            i32(frame.sp) = i32(0x416A68 /* "Saving" */);
                            i16(frame.sp + 4) = v106;
                            i8(frame.sp + 6) = v105;
                            goto L2B44CC;
                        }
                        if (self == 6) {
                            v89 = u64(0x416B38 /* "There is insufficient free space" */);
                            v90 = u64(0x416B60 /* "on your memory card" */);
                            v91 = u64(0x416B78 /* "(280KB required)" */);
                            v92 = u16(0x416AF4);
                            v93 = u8(0x416B58);
                            v94 = i32(0x416AF0 /* "rror!" */);
                            v95 = u64(0x416B40 /* " insufficient free space" */);
                            v96 = u64(0x416B48 /* "cient free space" */);
                            v97 = u64(0x416B50 /* "ee space" */);
                            v98 = i32(0x416B70 /* "ard" */);
                            v99 = u8(0x416B88);
                            v100 = u64(0x416B68 /* "memory card" */);
                            v101 = u64(0x416B80 /* "equired)" */);
                            u64(frame.sp) = u64(0x416AE8 /* "Saving Error!" */);
                            i32(frame.sp + 8) = v94;
                            i16(frame.sp + 0xC) = v92;
                            u64(frame.sp + 0x20) = v89;
                            u64(frame.sp + 0x28) = v95;
                            u64(frame.sp + 0x30) = v96;
                            u64(frame.sp + 0x38) = v97;
                            i8(frame.sp + 0x40) = v93;
                            u64(frame.sp + 0xA0) = v90;
                            u64(frame.sp + 0xA8) = v100;
                            i32(frame.sp + 0xB0) = v98;
                            u64(frame.sp + 0x120) = v91;
                            u64(frame.sp + 0x128) = v101;
                            i8(frame.sp + 0x130) = v99;
                            goto L2B44CC;
                        }
                        if (self == 7) {
                            v78 = u8(0x416A7C);
                            v79 = i32(0x416A78);
                            u64(frame.sp) = u64(0x416A70 /* "Formating..." */);
                            i32(frame.sp + 8) = v79;
                            i8(frame.sp + 0xC) = v78;
                            goto L2B44CC;
                        }
                        if (self != 8) {
                            if (self == 9) {
                                v56 = 0x416A80 /* "Formating" */;
                                v57 = u64(0x416A80 /* "Formating" */);
                                goto L2B41BC;
                            }
                            if (self == 0xA) {
                                v54 = i32(0x416A48);
                                u64(frame.sp) = u64(0x416A40 /* "Checking..." */);
                                i32(frame.sp + 8) = v54;
                                goto L2B44CC;
                            }
                            v49 = u8(0x416A3A);
                            v50 = u16(0x416A38);
                            u64(frame.sp) = u64(0x416A30 /* "Loading..." */);
                            i16(frame.sp + 8) = v50;
                            i8(frame.sp + 0xA) = v49;
                            goto L2B44CC;
                        }
                        v64 = u8(0x416BA0);
                        v66 = u64(0x416B98 /* "g Error!" */);
                        v67 = u64(0x416BA8 /* "An error occured while formating" */);
                        v68 = u64(0x416BD0 /* "your memory card" */);
                        v69 = u8(0x416BC8);
                        v70 = u64(0x416BB0 /* " occured while formating" */);
                        v71 = u64(0x416BB8 /* " while formating" */);
                        v72 = u64(0x416BC0 /* "ormating" */);
                        v73 = u8(0x416BE0);
                        v74 = u64(0x416BD8 /* "ory card" */);
                        u64(frame.sp) = u64(0x416B90 /* "Formating Error!" */);
                        u64(frame.sp + 8) = v66;
                        i8(frame.sp + 0x10) = v64;
                        u64(frame.sp + 0x20) = v67;
                        u64(frame.sp + 0x28) = v70;
                        u64(frame.sp + 0x30) = v71;
                        u64(frame.sp + 0x38) = v72;
                        i8(frame.sp + 0x40) = v69;
                        u64(frame.sp + 0xA0) = v68;
                        u64(frame.sp + 0xA8) = v74;
                        i8(frame.sp + 0xB0) = v73;
                    }
                    i8(frame.sp + 0x120) = u8(0x4169B0);
                    goto L2B44CC;
                }
                v56 = 0x416A50 /* "Saving..." */;
                v57 = u64(0x416A50 /* "Saving..." */);
L2B41BC:
                v129 = u16(v56 + 8);
                u64(frame.sp) = v57;
                i16(frame.sp + 8) = v129;
            }
        }
    }
L2B44CC:
    i32(frame.sp + 0x2F0) = 1;
    i32(0x3D7564) = 0;
    i32(0x3D7568) = 0;
    i32(0x3D7560) = 0;
    i32(frame.sp + 0x2F4) = 0;
    i32(frame.sp + 0x2F8) = 0;
    if (v13 != 0) {
        if (self != 0 && self != 1) {
            if (self != 2) {
                if (self != 5) {
                    if (self != 7 && self != 8) {
                        if (self != 9) {
                            if (self == 0xA) goto L2B4520;
                            goto L2B4540;
                        }
                        i32(frame.sp + 0x2F4) = 1;
                    }
                    i32(0x3D7560) = 1;
                    goto L2B456C;
                }
                i32(frame.sp + 0x2F8) = 1;
L2B4540:
                i32(0x3D7564) = 1;
                i32(frame.sp + 0x2F4) = 1;
                i32(frame.sp + 0x2F0) = 0;
                i32(0x3D7568) = 1;
                goto L2B456C;
            }
            i32(frame.sp + 0x2F8) = 1;
        }
        i32(frame.sp + 0x2F4) = 1;
L2B4520:
        i32(0x3D7560) = 1;
        i32(0x3D7564) = 1;
        i32(0x3D7568) = 1;
    }
L2B456C:
    i32(0x4A8248) = call(f_00337718, 0x2B4574) + 0x64;
    i32(frame.sp + 0x1A4) = 8;
    i32(frame.sp + 0x1AC) = 0;
    i32(frame.sp + 0x1B0) = 0;
    i32(frame.sp + 0x1A8) = 0x2B5A20;
    i32(frame.sp + 0x1B8) = 2;
    i32(frame.sp + 0x1BC) = frame.sp + 0x2F0;
    i32(frame.sp + 0x1C4) = 0;
    i32(frame.sp + 0x1C0) = 0;
    i32(frame.sp + 0x1CC) = 2;
    i32(frame.sp + 0x1D0) = frame.sp + 0x2F4;
    i32(frame.sp + 0x1D8) = 0;
    i32(frame.sp + 0x1D4) = 0;
    i32(frame.sp + 0x1E0) = 2;
    i32(frame.sp + 0x1E4) = frame.sp + 0x2F8;
    i32(frame.sp + 0x1EC) = 0;
    i32(frame.sp + 0x1E8) = 0;
    i32(frame.sp + 0x1F4) = 3;
    i32(frame.sp + 0x1FC) = 0x20;
    i32(frame.sp + 0x200) = 0;
    i32(frame.sp + 0x1F8) = frame.sp;
    i32(frame.sp + 0x1B4) = 0x416D20 /* "circle1" */;
    i32(frame.sp + 0x208) = 3;
    i32(frame.sp + 0x20C) = frame.sp + 0x20;
    i32(frame.sp + 0x214) = 0;
    i32(frame.sp + 0x210) = 0x80;
    i32(frame.sp + 0x1C8) = 0x416D28 /* "circle2" */;
    i32(frame.sp + 0x1DC) = 0x416D30 /* "circle3" */;
    i32(frame.sp + 0x1F0) = 0x4169F0 /* "title" */;
    i32(frame.sp + 0x204) = 0x416D38 /* "line1" */;
    i32(frame.sp + 0x218) = 0x416D40 /* "line2" */;
    i32(frame.sp + 0x21C) = 3;
    i32(frame.sp + 0x1A0) = 0x4169B0;
    i32(frame.sp + 0x220) = frame.sp + 0xA0;
    i32(frame.sp + 0x228) = 0;
    i32(frame.sp + 0x224) = 0x80;
    i32(frame.sp + 0x22C) = 0x416D48 /* "line3" */;
    i32(frame.sp + 0x234) = frame.sp + 0x120;
    i32(frame.sp + 0x238) = 0x80;
    i32(frame.sp + 0x23C) = 0;
    i32(frame.sp + 0x230) = 3;
    i32(frame.sp + 0x240) = 0x416D50 /* "line4" */;
    i32(frame.sp + 0x24C) = 4;
    i32(frame.sp + 0x250) = 0;
    i32(frame.sp + 0x244) = 3;
    i32(frame.sp + 0x248) = 0x4169B0;
    i32(frame.sp + 0x254) = 0x416D58 /* "line5" */;
    i32(frame.sp + 0x264) = 0;
    i32(frame.sp + 0x258) = 3;
    i32(frame.sp + 0x25C) = 0x4169B0;
    i32(frame.sp + 0x260) = 4;
    i32(frame.sp + 0x268) = 0x416D60 /* "lbutton" */;
    i32(frame.sp + 0x278) = 0;
    i32(frame.sp + 0x26C) = 3;
    i32(frame.sp + 0x270) = 0x4169B0;
    i32(frame.sp + 0x274) = 4;
    i32(frame.sp + 0x27C) = 0x416D68 /* "rbutton" */;
    i32(frame.sp + 0x280) = 3;
    i32(frame.sp + 0x284) = 0x4169B0;
    i32(frame.sp + 0x288) = 4;
    i32(frame.sp + 0x28C) = 0;
    v263 = u64(0x4A8218);
    v264 = i32(0x4A8220);
    u64(frame.sp + 0x290) = u64(0x4A8210);
    u64(frame.sp + 0x298) = v263;
    i32(frame.sp + 0x2A0) = v264;
    call(f_003A5FD0, 0x2B4774, frame.sp + 0x2D0, 0, 0x14);
    i32(frame.sp + 0x2D0) = 0x4169C8 /* "mem3line.lyt" */;
    i32(frame.sp + 0x2D4) = frame.sp + 0x1A0;
    i32(frame.sp + 0x2D8) = 0x2B59F8;
    u64(frame.sp + 0x2B0) = u64(frame.sp + 0x2D0);
    u64(frame.sp + 0x2B8) = u64(frame.sp + 0x2D8);
    i32(frame.sp + 0x2C0) = i32(frame.sp + 0x2E0);
    return ret(call(f_00270C10, 0x2B47D4, frame.sp + 0x2B0, -999, -999, 1));
}
DECOMP_PORT(002B4048, 0)

// SavingAskCorrupt
static void decomp_002B4800(void) {
    Frame frame(0x120);
    int32_t v59;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 0xC) = -2;
    i32(frame.sp + 0x10) = 0xD;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x1C) = 0x416DD0 /* "Settings are corrupt" */;
    i32(frame.sp + 0x18) = 3;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x20) = 4;
    i32(frame.sp + 0x30) = 0x416DE8 /* "Unable to load settings." */;
    i32(frame.sp + 0x2C) = 3;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x34) = 4;
    i32(frame.sp + 0x44) = 0x416E08 /* "Press A to continue." */;
    i32(frame.sp + 0x40) = 3;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x48) = 4;
    i32(frame.sp + 0x54) = 3;
    i32(frame.sp + 0x58) = 0x4169B0;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x5C) = 4;
    i32(frame.sp + 0x14) = 0x4169F0 /* "title" */;
    i32(frame.sp + 0x68) = 3;
    i32(frame.sp + 0x6C) = 0x4169B0;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x70) = 4;
    i32(frame.sp + 0x28) = 0x416D38 /* "line1" */;
    i32(frame.sp + 0x3C) = 0x416D40 /* "line2" */;
    i32(frame.sp + 0x50) = 0x416D48 /* "line3" */;
    i32(frame.sp + 0x64) = 0x416D50 /* "line4" */;
    i32(frame.sp + 0x78) = 0x416D58 /* "line5" */;
    i32(frame.sp + 0x7C) = 3;
    i32(frame.sp + 0x80) = 0x4169B0;
    i32(frame.sp) = 0x4169B0;
    i32(frame.sp + 0x84) = 4;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x8C) = 0x416D68 /* "rbutton" */;
    i32(frame.sp + 0x94) = 0x416E20 /* "A - Continue" */;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0x90) = 3;
    i32(frame.sp + 0x98) = 4;
    i32(frame.sp + 0xA0) = 0x416D60 /* "lbutton" */;
    i32(frame.sp + 0xA4) = 3;
    i32(frame.sp + 0xA8) = 0x4169B0;
    i32(frame.sp + 0xAC) = 4;
    i32(frame.sp + 0xB0) = 0;
    i32(0x4A8244) = 0;
    uint64_t v48 = u64(0x4A8218);
    int32_t v49 = i32(0x4A8220);
    u64(frame.sp + 0xB4) = u64(0x4A8210);
    u64(frame.sp + 0xBC) = v48;
    i32(frame.sp + 0xC4) = v49;
    call(f_003A5FD0, 0x2B49A0, frame.sp + 0xF0, 0, 0x14);
    if (call(f_0011F9A0, 0x2B49A8) == 0) {
        v59 = 0x4169C8 /* "mem3line.lyt" */;
    } else {
        v59 = 0x4169B8 /* "gmem3lin.lyt" */;
    }
    i32(frame.sp + 0xF0) = v59;
    i32(frame.sp + 0xF4) = frame.sp;
    i32(frame.sp + 0xF8) = 0x2B5798;
    u64(frame.sp + 0xD0) = u64(frame.sp + 0xF0);
    u64(frame.sp + 0xD8) = u64(frame.sp + 0xF8);
    i32(frame.sp + 0xE0) = i32(frame.sp + 0x100);
    return ret(call(f_00270C10, 0x2B4A10, frame.sp + 0xD0, -999, -999, 1));
}
DECOMP_PORT(002B4800, 0)

// SavingAskNoRoom
static void decomp_002B4A20(void) {
    Frame frame(0x130);
    int32_t v68;
    i32(frame.sp + 0xC) = -2;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 0x10) = 0xD;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x18) = 6;
    i32(frame.sp + 0x24) = 0x1B;
    i32(frame.sp + 0x20) = -1;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x30) = 0x416E30 /* "Out of Room" */;
    i32(frame.sp + 0x2C) = 3;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x34) = 4;
    i32(frame.sp + 0x44) = 0x416E40 /* "Your Xbox does not have enough" */;
    i32(frame.sp + 0x40) = 3;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x48) = 4;
    i32(frame.sp + 0x58) = 0x416E60 /* "free blocks to store settings." */;
    i32(frame.sp + 0x54) = 3;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x5C) = 4;
    i32(frame.sp + 0x6C) = 0x416E80 /* "Press A to continue without saving" */;
    i32(frame.sp + 0x68) = 3;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x70) = 4;
    i32(frame.sp + 0x28) = 0x4169F0 /* "title" */;
    i32(frame.sp + 0x80) = 0x416EA8 /* "or B to free more blocks." */;
    i32(frame.sp + 0x3C) = 0x416D38 /* "line1" */;
    i32(frame.sp + 0x50) = 0x416D40 /* "line2" */;
    i32(frame.sp + 0x64) = 0x416D48 /* "line3" */;
    i32(frame.sp + 0x78) = 0x416D50 /* "line4" */;
    i32(frame.sp + 0x7C) = 3;
    i32(frame.sp) = 0x4169B0;
    i32(frame.sp + 0x14) = 0x4169B0;
    i32(frame.sp + 0x84) = 4;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x8C) = 0x416D58 /* "line5" */;
    i32(frame.sp + 0x94) = 0x4169B0;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0x90) = 3;
    i32(frame.sp + 0x98) = 4;
    i32(frame.sp + 0xA0) = 0x416D68 /* "rbutton" */;
    i32(frame.sp + 0xA8) = 0x416E20 /* "A - Continue" */;
    i32(frame.sp + 0xB0) = 0;
    i32(frame.sp + 0xA4) = 3;
    i32(frame.sp + 0xAC) = 4;
    i32(frame.sp + 0xB4) = 0x416D60 /* "lbutton" */;
    i32(frame.sp + 0xB8) = 3;
    i32(frame.sp + 0xBC) = 0x416EC8 /* "B - Free More Blocks" */;
    i32(frame.sp + 0xC0) = 4;
    i32(frame.sp + 0xC4) = 0;
    i32(0x4A8244) = 0;
    uint64_t v57 = u64(0x4A8218);
    int32_t v58 = i32(0x4A8220);
    u64(frame.sp + 0xC8) = u64(0x4A8210);
    u64(frame.sp + 0xD0) = v57;
    i32(frame.sp + 0xD8) = v58;
    call(f_003A5FD0, 0x2B4BF8, frame.sp + 0x100, 0, 0x14);
    if (call(f_0011F9A0, 0x2B4C00) == 0) {
        v68 = 0x4169C8 /* "mem3line.lyt" */;
    } else {
        v68 = 0x4169B8 /* "gmem3lin.lyt" */;
    }
    i32(frame.sp + 0x100) = v68;
    i32(frame.sp + 0x104) = frame.sp;
    i32(frame.sp + 0x108) = 0x2B5798;
    u64(frame.sp + 0xE0) = u64(frame.sp + 0x100);
    u64(frame.sp + 0xE8) = u64(frame.sp + 0x108);
    i32(frame.sp + 0xF0) = i32(frame.sp + 0x110);
    return ret(call(f_00270C10, 0x2B4C68, frame.sp + 0xE0, -999, -999, 1) == -2);
}
DECOMP_PORT(002B4A20, 0)

// SavingAskFormat
static void decomp_002B4C80(void) {
    Frame frame(0x130);
    int32_t v65;
    i32(frame.sp + 0x10) = 0xD;
    i32(frame.sp + 0xC) = -2;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x18) = 6;
    i32(frame.sp + 0x1C) = 0x2B5768;
    i32(frame.sp + 0x24) = 0x1B;
    i32(frame.sp + 0x20) = -1;
    i32(frame.sp + 0x30) = 0x416EE0 /* "Format" */;
    i32(frame.sp + 0x2C) = 3;
    i32(frame.sp + 0x34) = 4;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x44) = 0x416EE8 /* "Format your memory card  ?" */;
    i32(frame.sp + 0x40) = 3;
    i32(frame.sp + 0x48) = 4;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x54) = 3;
    i32(frame.sp + 0x58) = 0x4169B0;
    i32(frame.sp + 0x5C) = 4;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x6C) = 0x416F08 /* "This will erase any saved games" */;
    i32(frame.sp + 0x68) = 3;
    i32(frame.sp + 0x70) = 4;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x28) = 0x4169F0 /* "title" */;
    i32(frame.sp + 0x3C) = 0x416D38 /* "line1" */;
    i32(frame.sp + 0x50) = 0x416D40 /* "line2" */;
    i32(frame.sp + 0x64) = 0x416D48 /* "line3" */;
    i32(frame.sp + 0x78) = 0x416D50 /* "line4" */;
    i32(frame.sp + 0x7C) = 3;
    i32(frame.sp + 0x80) = 0x4169B0;
    i32(frame.sp) = 0x4169B0;
    i32(frame.sp + 0x14) = 0x4169B0;
    i32(frame.sp + 0x84) = 4;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x8C) = 0x416D58 /* "line5" */;
    i32(frame.sp + 0x94) = 0x4169B0;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0x90) = 3;
    i32(frame.sp + 0x98) = 4;
    i32(frame.sp + 0xA0) = 0x416D68 /* "rbutton" */;
    i32(frame.sp + 0xA8) = 0x416F28 /* "FORMAT" */;
    i32(frame.sp + 0xB0) = 0;
    i32(frame.sp + 0xA4) = 3;
    i32(frame.sp + 0xAC) = 4;
    i32(frame.sp + 0xB4) = 0x416D60 /* "lbutton" */;
    i32(frame.sp + 0xB8) = 3;
    i32(frame.sp + 0xBC) = 0x416F30 /* "DON'T SAVE" */;
    i32(frame.sp + 0xC0) = 4;
    i32(frame.sp + 0xC4) = 0;
    uint64_t v54 = u64(0x4A8218);
    int32_t v55 = i32(0x4A8220);
    u64(frame.sp + 0xC8) = u64(0x4A8210);
    u64(frame.sp + 0xD0) = v54;
    i32(frame.sp + 0xD8) = v55;
    call(f_003A5FD0, 0x2B4E48, frame.sp + 0x100, 0, 0x14);
    if (call(f_0011F9A0, 0x2B4E50) == 0) {
        v65 = 0x4169C8 /* "mem3line.lyt" */;
    } else {
        v65 = 0x4169B8 /* "gmem3lin.lyt" */;
    }
    i32(frame.sp + 0x100) = v65;
    i32(frame.sp + 0x104) = frame.sp;
    u64(frame.sp + 0xE0) = u64(frame.sp + 0x100);
    u64(frame.sp + 0xE8) = u64(frame.sp + 0x108);
    i32(frame.sp + 0xF0) = i32(frame.sp + 0x110);
    return ret(call(f_00270C10, 0x2B4EAC, frame.sp + 0xE0, -999, -999, 1) == -2);
}
DECOMP_PORT(002B4C80, 0)

// SavingAskNoCard
static void decomp_002B4EC8(void) {
    Frame frame(0x130);
    int32_t v67;
    i32(frame.sp + 0x10) = 0xD;
    i32(frame.sp + 0xC) = -2;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x18) = 6;
    i32(frame.sp + 0x1C) = 0x2B5768;
    i32(frame.sp + 0x24) = 0x1B;
    i32(frame.sp + 0x20) = -1;
    i32(frame.sp + 0x30) = 0x416F58 /* "Memory Card Not Found" */;
    i32(frame.sp + 0x2C) = 3;
    i32(frame.sp + 0x34) = 4;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x44) = 0x416F70 /* "Please insert a memory card" */;
    i32(frame.sp + 0x40) = 3;
    i32(frame.sp + 0x48) = 4;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x58) = 0x416F90 /* "with at least 280KB of free space" */;
    i32(frame.sp + 0x54) = 3;
    i32(frame.sp + 0x5C) = 4;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x6C) = 0x416C80 /* "into MEMORY CARD slot 1" */;
    i32(frame.sp + 0x68) = 3;
    i32(frame.sp + 0x70) = 4;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x28) = 0x4169F0 /* "title" */;
    i32(frame.sp + 0x3C) = 0x416D38 /* "line1" */;
    i32(frame.sp + 0x50) = 0x416D40 /* "line2" */;
    i32(frame.sp + 0x64) = 0x416D48 /* "line3" */;
    i32(frame.sp + 0x78) = 0x416D50 /* "line4" */;
    i32(frame.sp + 0x7C) = 3;
    i32(frame.sp + 0x80) = 0x4169B0;
    i32(frame.sp) = 0x4169B0;
    i32(frame.sp + 0x14) = 0x4169B0;
    i32(frame.sp + 0x84) = 4;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x8C) = 0x416D58 /* "line5" */;
    i32(frame.sp + 0x94) = 0x4169B0;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0x90) = 3;
    i32(frame.sp + 0x98) = 4;
    i32(frame.sp + 0xA0) = 0x416D68 /* "rbutton" */;
    i32(frame.sp + 0xA8) = 0x416FB8 /* "RETRY" */;
    i32(frame.sp + 0xB0) = 0;
    i32(frame.sp + 0xA4) = 3;
    i32(frame.sp + 0xAC) = 4;
    i32(frame.sp + 0xB4) = 0x416D60 /* "lbutton" */;
    i32(frame.sp + 0xB8) = 3;
    i32(frame.sp + 0xBC) = 0x416F30 /* "DON'T SAVE" */;
    i32(frame.sp + 0xC0) = 4;
    i32(frame.sp + 0xC4) = 0;
    uint64_t v56 = u64(0x4A8218);
    int32_t v57 = i32(0x4A8220);
    u64(frame.sp + 0xC8) = u64(0x4A8210);
    u64(frame.sp + 0xD0) = v56;
    i32(frame.sp + 0xD8) = v57;
    call(f_003A5FD0, 0x2B5098, frame.sp + 0x100, 0, 0x14);
    if (call(f_0011F9A0, 0x2B50A0) == 0) {
        v67 = 0x4169C8 /* "mem3line.lyt" */;
    } else {
        v67 = 0x4169B8 /* "gmem3lin.lyt" */;
    }
    i32(frame.sp + 0x100) = v67;
    i32(frame.sp + 0x104) = frame.sp;
    i32(frame.sp + 0x108) = 0x2B5818;
    u64(frame.sp + 0xE0) = u64(frame.sp + 0x100);
    u64(frame.sp + 0xE8) = u64(frame.sp + 0x108);
    i32(frame.sp + 0xF0) = i32(frame.sp + 0x110);
    return ret(call(f_00270C10, 0x2B5108, frame.sp + 0xE0, -999, -999, 1) == -2);
}
DECOMP_PORT(002B4EC8, 0)

// SavingAskSaveHere
static void decomp_002B5120(void) {
    Frame frame(0x130);
    int32_t v67;
    i32(frame.sp + 0x10) = 0xD;
    i32(frame.sp + 0xC) = -2;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x18) = 6;
    i32(frame.sp + 0x1C) = 0x2B5768;
    i32(frame.sp + 0x24) = 0x1B;
    i32(frame.sp + 0x20) = -1;
    i32(frame.sp + 0x30) = 0x416FC0 /* "Save Here?" */;
    i32(frame.sp + 0x2C) = 3;
    i32(frame.sp + 0x34) = 4;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x44) = 0x416FD0 /* "Do you wish to save your game" */;
    i32(frame.sp + 0x40) = 3;
    i32(frame.sp + 0x48) = 4;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x58) = 0x416FF0 /* "to the memory card in" */;
    i32(frame.sp + 0x54) = 3;
    i32(frame.sp + 0x5C) = 4;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x6C) = 0x417008 /* "MEMORY CARD slot 1?" */;
    i32(frame.sp + 0x68) = 3;
    i32(frame.sp + 0x70) = 4;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x28) = 0x4169F0 /* "title" */;
    i32(frame.sp + 0x3C) = 0x416D38 /* "line1" */;
    i32(frame.sp + 0x50) = 0x416D40 /* "line2" */;
    i32(frame.sp + 0x64) = 0x416D48 /* "line3" */;
    i32(frame.sp + 0x78) = 0x416D50 /* "line4" */;
    i32(frame.sp + 0x7C) = 3;
    i32(frame.sp + 0x80) = 0x4169B0;
    i32(frame.sp) = 0x4169B0;
    i32(frame.sp + 0x14) = 0x4169B0;
    i32(frame.sp + 0x84) = 4;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x8C) = 0x416D58 /* "line5" */;
    i32(frame.sp + 0x94) = 0x4169B0;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0x90) = 3;
    i32(frame.sp + 0x98) = 4;
    i32(frame.sp + 0xA0) = 0x416D68 /* "rbutton" */;
    i32(frame.sp + 0xA8) = 0x417020 /* "YES" */;
    i32(frame.sp + 0xB0) = 0;
    i32(frame.sp + 0xA4) = 3;
    i32(frame.sp + 0xAC) = 4;
    i32(frame.sp + 0xB4) = 0x416D60 /* "lbutton" */;
    i32(frame.sp + 0xB8) = 3;
    i32(frame.sp + 0xBC) = 0x416F30 /* "DON'T SAVE" */;
    i32(frame.sp + 0xC0) = 4;
    i32(frame.sp + 0xC4) = 0;
    uint64_t v56 = u64(0x4A8218);
    int32_t v57 = i32(0x4A8220);
    u64(frame.sp + 0xC8) = u64(0x4A8210);
    u64(frame.sp + 0xD0) = v56;
    i32(frame.sp + 0xD8) = v57;
    call(f_003A5FD0, 0x2B52F0, frame.sp + 0x100, 0, 0x14);
    if (call(f_0011F9A0, 0x2B52F8) == 0) {
        v67 = 0x4169C8 /* "mem3line.lyt" */;
    } else {
        v67 = 0x4169B8 /* "gmem3lin.lyt" */;
    }
    i32(frame.sp + 0x100) = v67;
    i32(frame.sp + 0x104) = frame.sp;
    u64(frame.sp + 0xE0) = u64(frame.sp + 0x100);
    u64(frame.sp + 0xE8) = u64(frame.sp + 0x108);
    i32(frame.sp + 0xF0) = i32(frame.sp + 0x110);
    return ret(call(f_00270C10, 0x2B5354, frame.sp + 0xE0, -999, -999, 1) == -2);
}
DECOMP_PORT(002B5120, 0)

// SavingAskOverwrite
static void decomp_002B5370(void) {
    Frame frame(0x130);
    int32_t v67;
    i32(frame.sp + 0x10) = 0xD;
    i32(frame.sp + 0xC) = -2;
    i32(frame.sp + 4) = 6;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x18) = 6;
    i32(frame.sp + 0x1C) = 0x2B5768;
    i32(frame.sp + 0x24) = 0x1B;
    i32(frame.sp + 0x20) = -1;
    i32(frame.sp + 0x30) = 0x417028 /* "Overwrite Old Game?" */;
    i32(frame.sp + 0x2C) = 3;
    i32(frame.sp + 0x34) = 4;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x44) = 0x417040 /* "There is a saved game on this memory" */;
    i32(frame.sp + 0x40) = 3;
    i32(frame.sp + 0x48) = 4;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x58) = 0x417068 /* "card. Saving now will overwrite" */;
    i32(frame.sp + 0x54) = 3;
    i32(frame.sp + 0x5C) = 4;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x6C) = 0x417088 /* "your previous saved game." */;
    i32(frame.sp + 0x68) = 3;
    i32(frame.sp + 0x70) = 4;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x28) = 0x4169F0 /* "title" */;
    i32(frame.sp + 0x3C) = 0x416D38 /* "line1" */;
    i32(frame.sp + 0x50) = 0x416D40 /* "line2" */;
    i32(frame.sp + 0x64) = 0x416D48 /* "line3" */;
    i32(frame.sp + 0x78) = 0x416D50 /* "line4" */;
    i32(frame.sp + 0x7C) = 3;
    i32(frame.sp + 0x80) = 0x4169B0;
    i32(frame.sp) = 0x4169B0;
    i32(frame.sp + 0x14) = 0x4169B0;
    i32(frame.sp + 0x84) = 4;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x8C) = 0x416D58 /* "line5" */;
    i32(frame.sp + 0x94) = 0x4169B0;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0x90) = 3;
    i32(frame.sp + 0x98) = 4;
    i32(frame.sp + 0xA0) = 0x416D68 /* "rbutton" */;
    i32(frame.sp + 0xA8) = 0x4170A8 /* "SAVE" */;
    i32(frame.sp + 0xB0) = 0;
    i32(frame.sp + 0xA4) = 3;
    i32(frame.sp + 0xAC) = 4;
    i32(frame.sp + 0xB4) = 0x416D60 /* "lbutton" */;
    i32(frame.sp + 0xB8) = 3;
    i32(frame.sp + 0xBC) = 0x416F30 /* "DON'T SAVE" */;
    i32(frame.sp + 0xC0) = 4;
    i32(frame.sp + 0xC4) = 0;
    uint64_t v56 = u64(0x4A8218);
    int32_t v57 = i32(0x4A8220);
    u64(frame.sp + 0xC8) = u64(0x4A8210);
    u64(frame.sp + 0xD0) = v56;
    i32(frame.sp + 0xD8) = v57;
    call(f_003A5FD0, 0x2B5540, frame.sp + 0x100, 0, 0x14);
    if (call(f_0011F9A0, 0x2B5548) == 0) {
        v67 = 0x4169C8 /* "mem3line.lyt" */;
    } else {
        v67 = 0x4169B8 /* "gmem3lin.lyt" */;
    }
    i32(frame.sp + 0x100) = v67;
    i32(frame.sp + 0x104) = frame.sp;
    u64(frame.sp + 0xE0) = u64(frame.sp + 0x100);
    u64(frame.sp + 0xE8) = u64(frame.sp + 0x108);
    i32(frame.sp + 0xF0) = i32(frame.sp + 0x110);
    return ret(call(f_00270C10, 0x2B55A4, frame.sp + 0xE0, -999, -999, 1) == -2);
}
DECOMP_PORT(002B5370, 0)

// SavingShowChecking
static void decomp_002B55C0(void) {
    return tail(f_002B55D0, 0x4170B0 /* "*uibig.res/mc_check.img" */);
}
DECOMP_PORT(002B55C0, 0)

// SavingShowPicture
static void decomp_002B55D0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v94;
    int32_t v7 = call(f_00349078, 0x2B55E8, self);
    if (v7 == 0) {
        v94 = call(f_00331DF0, 0x2B56F0, 0x417120 /* "mmemcard: image %s not found" */, self);
    } else {
        call(f_0033ED98, 0x2B5608, frame.sp, view::screen_width(), view::screen_height());
        call(f_00348C40, 0x2B5610, frame.sp);
        call(f_0033F260, 0x2B561C, colours::black());
        if (call(f_0033ED00, 0x2B5628, frame.sp + 0x30) != 0) {
            call(f_00348C40, 0x2B5638, frame.sp + 0x30);
            call(f_00342778, 0x2B5648, frame.sp, 0, 0);
            call(f_0033ECF0, 0x2B5650);
        }
        call(f_0033EC78, 0x2B5658);
        if (call(f_0033ED00, 0x2B5660, frame.sp + 0x30) != 0) {
            call(f_00348C40, 0x2B5670, frame.sp + 0x30);
            call(f_00342778, 0x2B5680, frame.sp, 0, 0);
            call(f_0033ECF0, 0x2B5688);
        }
        call(f_0033EC78, 0x2B5690);
        if (call(f_0033ED00, 0x2B5698, frame.sp + 0x30) != 0) {
            call(f_00348C40, 0x2B56A8, frame.sp + 0x30);
            call(f_00342778, 0x2B56B8, frame.sp, 0, 0);
            call(f_0033ECF0, 0x2B56C0);
        }
        call(f_0033EC78, 0x2B56C8);
        call(f_0033EE80, 0x2B56D0, frame.sp);
        v94 = call(f_00349288, 0x2B56D8, v7);
    }
    return ret(v94);
}
DECOMP_PORT(002B55D0, 0)

// MenuSavingStaticInit
static void decomp_002B5708(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2B571C, 0x4A8228);
    i32(0x4A8224) = 0x7F000000;
    i32(0x4A8214) = 0x7B;
    i32(0x4A8210) = 0;
    i32(0x4A8220) = 0;
    i32(0x4A8218) = 0;
    i32(0x4A821C) = 0;
    return ret(0x4A8210);
}
DECOMP_PORT(002B5708, 0)

// SavingSetIdleFunction
static void decomp_002B5758(void) {
    const int32_t self = arg(0);
    i32(0x4A8240) = self;
    return ret(0x4B0000);
}
DECOMP_PORT(002B5758, 0)

// SavingAskNeverSave
static void decomp_002B5768(void) {
    Frame frame(0x10);
    return ret(call(f_00271D50, 0x2B5788, 0x417100 /* "Don't Ever Save" */, 0x417110 /* "Are you sure?" */, 0) != 0);
}
DECOMP_PORT(002B5768, 0)

// SavingWaitCard
static void decomp_002B5798(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v4 = i32(0x4A8240);
    if (v4 != 0) call_at(v4, 0x2B57BC, self);
    if (call(f_0033A410, 0x2B57C4) != 0) {
        v20 = 0;
        if (i32(0x4A8244) == 0) return ret(v20);
        if (call(f_0033A410, 0x2B57F0) != 0) {
            v20 = 1;
            i32(self) = -2;
            return ret(v20);
        }
    } else {
        i32(0x4A8244) = 1;
    }
    v20 = 0;
    return ret(v20);
}
DECOMP_PORT(002B5798, 0)

// SavingCheckCard
static void decomp_002B5818(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10;
    if (call(f_0033A410, 0x2B582C) == 0) {
        v10 = 0;
    } else {
        v10 = 1;
        i32(self) = -2;
    }
    return ret(v10);
}
DECOMP_PORT(002B5818, 0)

// SavingBoxPump
static void decomp_002B5858(void) {
    Frame frame(0x30);
    int32_t v38;
    int32_t v3 = i32(0x4A8240);
    if (v3 != 0) call_at(v3, 0x2B587C);
    int32_t v12 = call(f_00337718, 0x2B5884);
    if (i32(0x4A823C) != 0) {
        v38 = 1;
        if (i32(0x4A8234) < v12) return ret(v38);
    } else if (i32(0x4A8238) < v12) {
        int32_t v22 = i32(0x4A8230);
        if (call_at(i32(i32(v22) + 0x10), 0x2B58BC, v22, v12) == 0) {
            int32_t v31 = i32(0x4A8230);
            call_at(i32(i32(v31) + 0x14), 0x2B58E0, v31);
            v38 = 0;
            return ret(v38);
        }
        i32(0x4A823C) = 1;
    }
    v38 = 0;
    return ret(v38);
}
DECOMP_PORT(002B5858, 0)

// SavingNothing1
static void decomp_002B5910(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B5910, 0)

// SavingNothing2
static void decomp_002B5918(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002B5918, 0)

// SavingWaitFull
static void decomp_002B5920(void) {
    Frame frame(0x40);
    int32_t v17;
    int32_t v28;
    int32_t v8 = 0;
    call(f_002B55D0, 0x2B5948, 0x4170E8 /* "*uibig.res/mc_full.img" */);
    for (;;) {
        v17 = call(f_002B5A90, 0x2B5950);
        v8 = call(f_0033A410, 0x2B5958) == 0 ? 1 : v8;
        if (v8 != 0) {
            v28 = 1;
            if (call(f_0033A410, 0x2B596C) != 0) break;
        }
        if (v17 != 0) {
            v28 = v17 == 2;
            break;
        }
    }
    return ret(v28);
}
DECOMP_PORT(002B5920, 0)

// SavingWaitNotFound
static void decomp_002B5998(void) {
    Frame frame(0x20);
    int32_t v21;
    int32_t v13;
    call(f_002B55D0, 0x2B59B0, 0x4170C8 /* "*uibig.res/mc_notfound.img" */);
    for (;;) {
        v13 = call(f_002B5A90, 0x2B59B8);
        v21 = 1;
        if (call(f_0033A410, 0x2B59C0) != 0) break;
        if (v13 != 0) {
            v21 = v13 == 2;
            break;
        }
    }
    return ret(v21);
}
DECOMP_PORT(002B5998, 0)

// SavingSetLayoutKind
static void decomp_002B59E8(void) {
    const int32_t self = arg(0);
    i32(0x3D7558) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(002B59E8, 0)

// SavingTimeIsUp
static void decomp_002B59F8(void) {
    Frame frame(0x10);
    int32_t v3;
    Num r5;
    call(f_00337718, 0x2B5A08);
    v3 = result();
    r5 = result_f();
    return ret_f(r5, i32(0x4A8248) < v3);
}
DECOMP_PORT(002B59F8, kDiffFloatRet)

// SavingShowGroups
static void decomp_002B5A20(void) {
    Frame frame(0x30);
    int32_t v20;
    int32_t v4 = 0;
    int32_t v8 = 0;
    for (;;) {
        int32_t v9 = v4 + 1;
        if (i32(v8 + 0x3D7560) == 0) {
            call(f_00271420, 0x2B5A6C, v9);
            v4 = v9;
        } else {
            call(f_00271490, 0x2B5A5C, v9);
            v4 = v9;
        }
        v20 = v4 < 3;
        v8 = v4 * 4;
        if (v20 == 0) return ret(v20);
    }
}
DECOMP_PORT(002B5A20, 0)

// SavingReadButtons
static void decomp_002B5A90(void) {
    Frame frame(0xD0);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v15;
    int32_t v9 = call(f_003332D0, 0x2B5AA4, frame.sp, 0, kKeep, kKeep, e, f, g, h);
    int32_t v13 = i32(frame.sp + 0x20);
    if (v9 == 0) {
        v15 = 0;
    } else {
        int32_t v14 = i32(frame.sp + 0x28);
        if (v13 == 0) {
            v15 = v14 == 0 ? 0 : 2;
        } else {
            v15 = 1;
        }
    }
    return ret(v15);
}
DECOMP_PORT(002B5A90, 0)
