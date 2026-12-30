// Movies inside a page.
// Files: ui_movie.tex.
// Memory it takes, bytes: "smpegStream" 264, "smpeg pssBuff" 16384, "smpeg ipuBuff" 262144, "MoviePlayInfo" 120.
// State: 0x4DDEE0, 0x3E6608.
// Called by: widgets_scroll, town_places, widgets_more, chip_video.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E7D0(void), f_0012E870(void), f_0032F118(void), f_00330630(void), f_003306F8(void);
void f_00330790(void), f_00331DF0(void), f_00331E48(void), f_00337718(void), f_00342F40(void), f_00348C40(void), f_00348CC8(void);
void f_003517F0(void), f_00351C10(void), f_00351DB0(void), f_00354EE0(void), f_00368298(void), f_003683D0(void), f_00387238(void);
void f_00387258(void), f_00387260(void), f_00387288(void), f_00387398(void), f_003873A0(void), f_00387898(void), f_00387A28(void);
void f_00387B08(void), f_00387F38(void), f_00388178(void), f_003881A8(void), f_003881C0(void), f_00388220(void), f_003882E8(void);
void f_00388328(void), f_00388398(void), f_003888F8(void), f_00393748(void), f_00393768(void), f_00394080(void), f_00394320(void);
void f_003943B8(void), f_00394400(void), f_00394420(void), f_003944D8(void), f_0039B258(void), f_0039B340(void), f_0039B490(void);
void f_003A5E1C(void), f_003A5FD0(void), f_003A7068(void), f_003A778C(void), f_003AF7E0(void), f_003AF8E0(void), f_003AFE60(void);
void f_003AFF20(void), f_003B06C0(void), f_003B89E0(void), f_003B8A38(void);
}

using namespace decomp_lang;

// MovieOpen
static void decomp_003873A0(void) {
    Frame frame(0x29B0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v36;
    int32_t v46;
    int32_t v58;
    int32_t v99;
    int32_t v110;
    int32_t v113;
    int32_t v138;
    int32_t v143;
    int32_t v147;
    int32_t v151;
    int32_t v154;
    int32_t v155;
    int32_t v162;
    int32_t v164;
    int32_t v170;
    int32_t i;
    int32_t v220;
    int32_t v221;
    int32_t v233;
    call(f_003A7068, 0x3873F4, frame.sp, 0x42F428 /* "data/%s" */, d, d, e);
    if (call(f_00368298, 0x3873FC, frame.sp) == 0) {
        call(f_00331E48, 0x387454, 0x42F458 /* "smpeg: could not open %s" */, d);
        v233 = 0;
    } else {
        v36 = call(f_0032F118, 0x38740C, d);
        i32(frame.sp + 0x2910) = v36;
        if (v36 == -1) call(f_00331DF0, 0x387424, 0x42F430 /* "smpeg: couldn't reopen %s as file" */, d);
        v46 = call(f_00330630, 0x38742C, i32(frame.sp + 0x2910));
        call(f_00330790, 0x387438, frame.sp + 0x2910);
        v58 = call(f_0012E870, 0x387468, 0x108, 0x42F478 /* "smpegStream" */);
        call(f_003A5FD0, 0x38747C, v58, 0, 0x108);
        i32(0x4DDEE0) = v58;
        call(f_003B89E0, 0x387488);
        i32(0x1000F590) = 0x10000;
        i32(0x1000B000) = 0;
        i32(0x1000B020) = 0;
        i32(0x1000B400) = 0;
        i32(0x1000B420) = 0;
        i32(0x1000F590) = 0;
        call(f_003B8A38, 0x3874D8);
        i32(v58 + 0x100) = 0;
        call(f_003AFE60, 0x3874E4, 0);
        i32(v58 + 0x48) = call(f_0012E7D0, 0x3874F4, 0x4000, 0x42F488 /* "smpeg pssBuff" */);
        v99 = call(f_0012E7D0, 0x387508, 0x40000, 0x42F498 /* "smpeg ipuBuff" */);
        i32(v58 + 0xA0) = 0x40000;
        i32(v58 + 0xF8) = c;
        i32(v58 + 0xA8) = v99;
        i32(v58 + 0xAC) = v99 + 0x40;
        i32(v58 + 0x9C) = v99;
        i32(v58 + 0xF0) = self;
        i32(v58 + 0xF4) = b;
        i32(v58 + 0xFC) = e;
        i32(v58 + 0xA4) = v99 + 0x40;
        i32(v58 + 0x4C) = 0;
        if (b == 0) {
            i32(v58 + 0xB4) = 0;
        } else {
            if (b == 2) {
                v113 = 0x8000;
            } else {
                if (b >= 3) {
                    if (b != 3) {
                        v110 = i32(v58 + 0xB4);
                        goto L387590;
                    }
                } else if (b != 1) {
                    v110 = i32(v58 + 0xB4);
                    goto L387590;
                }
                v113 = 0x19000;
            }
            i32(v58 + 0xB4) = v113;
            v110 = i32(v58 + 0xB4);
L387590:
            i32(v58 + 0xB0) = call(f_0012E7D0, 0x387598, v110, 0x42F4A8 /* "smpeg audioBuff" */);
        }
        i32(v58 + 0x5C) = d;
        i32(v58 + 0x64) = v46;
        i32(v58 + 0xB8) = 0;
        i32(v58 + 0xBC) = 0;
        i32(v58 + 0xEC) = 0;
        i32(v58 + 0x60) = 0;
        i32(v58 + 0x54) = 0;
        if (self == 1) {
            call(f_00394080, 0x3875D8, v58, frame.sp + 0x110, 0x2800);
            call(f_00387A28, 0x3875E0, i32(v58 + 0xF8));
        }
        if (call(f_00387F38, 0x3875E8, 1) != 0) {
            v138 = i32(v58 + 0xAC);
        } else {
            call(f_00331E48, 0x3875FC, 0x42F4B8 /* "smpeg: Couldn't read stream header" */);
            v138 = i32(v58 + 0xAC);
        }
        v143 = e == 0 ? 1 : 2;
        v147 = (int32_t)((uint32_t)u8(v138 + 5) >> 4) | (u8(v138 + 4) * 0x10);
        i16(v58 + 0x58) = v147;
        v151 = v147 & 0xFFFF;
        v154 = u8(v138 + 6) | ((u8(v138 + 5) & 0xF) * 0x100);
        i16(v58 + 0x5A) = v154;
        v155 = v154 & 0xFFFF;
        v162 = (int32_t)((uint32_t)v151 >> 4) * (int32_t)((uint32_t)v155 >> 4);
        v164 = v151 * v155 * 9;
        v170 = call(f_0012E7D0, 0x387678, ((v164 + (int32_t)((uint32_t)v164 >> 0x1F)) >> 1) + 0x2800, 0x42F4E0 /* "smpeg workArea" */);
        i32(v58 + 0x98) = v170;
        call(f_00394080, 0x38768C, v58, v170, ((v164 + (int32_t)((uint32_t)v164 >> 0x1F)) >> 1) + 0x2800);
        call(f_003944D8, 0x3876A4, v58, 1, 0x387DE8, 0);
        call(f_003944D8, 0x3876BC, v58, 4, 0x3882B0, v58);
        call(f_003944D8, 0x3876D4, v58, 0, 0x388288, 0);
        if (self == 1) call(f_00387A28, 0x3876E4, i32(v58 + 0xF8));
        i = 0;
        i32(v58 + 0x94) = call(f_0012E7D0, 0x387700, v162 * 0x180, 0x42F4F0 /* "smpeg raw8" */);
        if (v143 == 0) {
            v220 = v58 + 0x68;
        } else {
            v220 = v58 + 0x68;
            v221 = i * 4;
            for (;;) {
                ++i;
                i32(v58 + v221 + 0x8C) = call(f_0012E7D0, 0x387730, v162 * 0x200, 0x42F500 /* "smpeg rgb" */);
                v221 = i * 4;
                if (i >= v143) break;
            }
        }
        call(f_0039B258, 0x387758, v220);
        v233 = v58;
    }
    return ret(v233);
}
DECOMP_PORT(003873A0, 0)

// MovieRewind
static void decomp_00387788(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    call(f_003B89E0, 0x38779C);
    i32(0x1000F590) = 0x10000;
    i32(0x1000B000) = 0;
    i32(0x1000B020) = 0;
    i32(0x1000B400) = 0;
    i32(0x1000B420) = 0;
    i32(0x1000F590) = 0;
    call(f_003B8A38, 0x3877EC);
    int32_t v23 = i32(self + 0x9C);
    i32(self + 0xA8) = v23;
    i32(self + 0xAC) = v23 + 0x40;
    i32(self + 0x100) = 0;
    i32(self + 0xA4) = v23 + 0x40;
    i32(self + 0x4C) = 0;
    if (i32(self + 0xF4) == 0) i32(self + 0xB4) = 0;
    i32(self + 0xB8) = 0;
    i32(self + 0xBC) = 0;
    i32(self + 0xEC) = 0;
    call(f_00387398, 0x387824);
    call(f_003A7068, 0x387838, frame.sp, 0x42F428 /* "data/%s" */, i32(self + 0x5C));
    if (call(f_00368298, 0x387840, frame.sp) != 0) {
        i32(self + 0x60) = 0;
    } else {
        call(f_00331DF0, 0x387858, 0x42F510 /* "smpeg: couldn't reopen %s on rewind!" */, i32(self + 0x5C));
        i32(self + 0x60) = 0;
    }
    i32(self + 0x54) = 0;
    if (call(f_00387F38, 0x387868, 1) == 0) call(f_00331E48, 0x387878, 0x42F4B8 /* "smpeg: Couldn't read stream header" */);
    call(f_00394420, 0x387880, self);
    return ret(call(f_0039B258, 0x387888, self + 0x68));
}
DECOMP_PORT(00387788, 0)

// MovieDecodePicture
static void decomp_00387898(void) {
    Frame frame(0x80);
    int32_t v8 = i32(0x4DDEE0);
    int32_t v11 = 0;
    if ((i32(v8 + 0x54) & 1) != 0) v11 = i32(v8 + 0xFC) != 0;
    int32_t v20 = (int32_t)((uint32_t)u16(v8 + 0x58) >> 4) * (int32_t)((uint32_t)u16(v8 + 0x5A) >> 4);
    call(f_0039B340, 0x3878EC, v8 + 0x68);
    int32_t v29 = 0;
    if (call(f_00394400, 0x3878F4, i32(0x4DDEE0)) == 0) {
        int32_t v30 = i32(0x4DDEE0);
        if (call(f_00394320, 0x38790C, v30, i32(v30 + 0x94), v20) >= 0) {
            call(f_0039B258, 0x387924, frame.sp);
            i32(0x10002000) = 0;
            call(f_0039B490, 0x387938, 0);
            i32(0x1000B420) = v20 * 0x18;
            int32_t v66 = i32(0x4DDEE0);
            i32(0x1000B410) = i32(v66 + 0x94);
            i32(0x1000B400) = 0x101;
            int32_t v75 = i32(v66 + v11 * 4 + 0x8C);
            i32(0x1000B020) = v20 * 0x20;
            i32(0x1000B010) = v75;
            i32(0x1000B000) = 0x100;
            i32(0x10002000) = v20 | 0x7C000000;
            for (;;) {
                if (call(f_0039B490, 0x3879DC, 1) == 0) {
                    call(f_0039B340, 0x3879EC, frame.sp);
                    call(f_0039B258, 0x3879F8, i32(0x4DDEE0) + 0x68);
                    int32_t v92 = i32(0x4DDEE0);
                    v29 = 1;
                    i32(v92 + 0x54) = i32(v92 + 0x54) + 1;
                    break;
                }
                call(f_00388178, 0x3879D0);
            }
        } else {
            v29 = 0;
        }
    }
    return ret(v29);
}
DECOMP_PORT(00387898, 0)

// MovieReadSome
static void decomp_00387A28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00393768, 0x387A5C, i32(0x4DDEE0), 0, 0, 0x387B08, 0);
    int32_t v17 = i32(0x4DDEE0);
    int32_t v19 = i32(v17 + 0xF4);
    if (v19 == 1) return tail(frame, f_00393768, v17, 2, self, 0x387C30, 0);
    if (v19 == 2) return tail(frame, f_00393768, v17, 3, self, 0x387C30, 0);
    if (v19 != 3) return ret(3);
    return tail(frame, f_00393768, v17, 4, self, 0x387C30, 0);
}
DECOMP_PORT(00387A28, kDiffNoResult)

// MovieTakeVideo
static void decomp_00387B08(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v9 = i32(0x4DDEE0);
    int32_t v10 = i32(v9 + 0xA8);
    int32_t v12 = v10 - i32(v9 + 0xA4);
    if (v12 < 0) v12 += i32(v9 + 0xA0);
    if (v12 != 0) {
        v16 = i32(b + 0xC);
    } else {
        if (v10 == i32(v9 + 0xAC)) v12 = i32(v9 + 0xA0);
        v16 = i32(b + 0xC);
    }
    int32_t v19 = 0;
    if ((uint32_t)v12 >= (uint32_t)v16) {
        int32_t v20 = i32(0x4DDEE0);
        int32_t v21 = i32(v20 + 0xA4);
        int32_t v26 = v21 - i32(v20 + 0x9C) + v16 - i32(v20 + 0xA0);
        if (v26 <= 0) {
            int32_t v56 = call(f_003881A8, 0x387BEC, v21);
            call(f_003A5E1C, 0x387BFC, v56, i32(b + 8), i32(b + 0xC));
            int32_t v65 = i32(0x4DDEE0);
            i32(v65 + 0xA4) = i32(v65 + 0xA4) + i32(b + 0xC);
        } else {
            int32_t v28 = call(f_003881A8, 0x387B94, v21);
            call(f_003A5E1C, 0x387BA8, v28, i32(b + 8), i32(b + 0xC) - v26);
            int32_t v40 = call(f_003881A8, 0x387BB4, i32(i32(0x4DDEE0) + 0x9C));
            call(f_003A5E1C, 0x387BD0, v40, i32(b + 8) + (i32(b + 0xC) - v26), v26);
            int32_t v52 = i32(0x4DDEE0);
            i32(v52 + 0xA4) = i32(v52 + 0x9C) + v26;
        }
        v19 = 1;
    }
    return ret(v19);
}
DECOMP_PORT(00387B08, 0)

// MovieTakeSound
static void decomp_00387C30(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    int32_t v88;
    int32_t v11 = i32(0x4DDEE0);
    int32_t v13 = i32(b + 0xC);
    int32_t v14 = i32(b + 8);
    int32_t v16 = i32(v11 + 0xF4);
    i32(b + 0xC) = v13 - 4;
    i32(b + 8) = v14 + 4;
    if (v16 != 3) {
        int32_t v18 = i32(v11 + 0xEC);
        if (v18 < 0x28) {
            int32_t v21 = 0x28 - v18;
            if ((uint32_t)v21 >= (uint32_t)(v13 - 4)) {
                call(f_003A5E1C, 0x387CE8, v18 + v11 + 0xC0, v14 + 4, v13 - 4);
                int32_t v43 = i32(0x4DDEE0);
                i32(v43 + 0xEC) = i32(v43 + 0xEC) + i32(b + 0xC);
                i32(b + 0xC) = 0;
            } else {
                call(f_003A5E1C, 0x387CAC, v18 + v11 + 0xC0, v14 + 4, v21);
                int32_t v30 = i32(0x4DDEE0);
                int32_t v32 = i32(v30 + 0xEC);
                int32_t v33 = i32(b + 8);
                i32(b + 0xC) = i32(b + 0xC) + v32 - 0x28;
                i32(v30 + 0xEC) = 0x28;
                i32(b + 8) = v33 + 0x28 - v32;
            }
        }
    }
    int32_t v47 = i32(0x4DDEE0);
    int32_t v48 = i32(b + 0xC);
    int32_t v49 = i32(v47 + 0xBC);
    int32_t v50 = i32(v47 + 0xB4);
    int32_t v54 = 0;
    if ((uint32_t)v50 >= (uint32_t)(v49 + v48)) {
        int32_t v56 = i32(v47 + 0xB8);
        int32_t v62 = modulo(v56 + v49, v50) + v48 - v50;
        if (v62 <= 0) {
            int32_t v91 = call(f_003881A8, 0x387DA0, i32(v47 + 0xB0) + modulo(v56 + v49, v50));
            call(f_003A5E1C, 0x387DB0, v91, i32(b + 8), i32(b + 0xC));
            v88 = i32(0x4DDEE0);
        } else {
            int32_t v64 = call(f_003881A8, 0x387D54, i32(v47 + 0xB0));
            call(f_003A5E1C, 0x387D68, v64, i32(b + 8), i32(b + 0xC) - v62);
            int32_t v76 = call(f_003881A8, 0x387D74, i32(i32(0x4DDEE0) + 0xB0));
            call(f_003A5E1C, 0x387D90, v76, i32(b + 8) + (i32(b + 0xC) - v62), v62);
            v88 = i32(0x4DDEE0);
        }
        v54 = 1;
        i32(v88 + 0xBC) = i32(v88 + 0xBC) + i32(b + 0xC);
    } else {
        i32(v47 + 0xE8) = 1;
    }
    return ret(v54);
}
DECOMP_PORT(00387C30, 0)

// MovieFeedDecoder
static void decomp_00387DE8(void) {
    Frame frame(0x40);
    int32_t v13;
    int32_t v14;
    int32_t v16;
    int32_t v19;
    int32_t v21;
    int32_t v24;
    int32_t v37;
    int32_t v40;
    int32_t v41;
    int32_t v45;
    int32_t v48;
    int32_t v51;
    int32_t v56;
    int32_t v57;
    int32_t v60;
    if ((i32(0x1000B400) & 0x100) == 0) {
        v13 = i32(0x4DDEE0);
        v14 = i32(v13 + 0xAC);
        v16 = i32(v13 + 0xA4) - v14;
        i32(v13 + 0xA8) = v14;
        if (v16 < 0) v16 += i32(v13 + 0xA0);
L387E74:
        for (;;) {
            v19 = v16 < 0x2000;
            for (;;) {
                if (v19 == 0) break;
                v21 = call(f_00387F38, 0x387E88, 1);
                v24 = i32(0x4DDEE0);
                if (v21 == 0) {
                    if (i32(v24 + 0x100) != 0) {
                        call(f_003943B8, 0x387E24, v24);
                        return ret(1);
                    }
                    v16 += 0xF;
                    call(f_00331E48, 0x387EA8, 0x42F558 /* "mpeg: No end signal? No more data, end of stream presumed" */);
                    break;
                }
                v16 = i32(v24 + 0xA4) - i32(v24 + 0xAC);
                v19 = v16 < 0x2000;
                if (v16 < 0) {
                    v16 += i32(v24 + 0xA0);
                    goto L387E74;
                }
            }
            v37 = i32(0x4DDEE0);
            v40 = v16 & -16;
            v41 = i32(v37 + 0xA8);
            v45 = (uint32_t)v40 >= (uint32_t)0x2001 ? 0x2000 : v40;
            v48 = i32(v37 + 0x9C) + i32(v37 + 0xA0);
            v51 = (uint32_t)v48 < (uint32_t)(v41 + v45) ? v48 - v41 : v45;
            call(f_00388220, 0x387EF0, v41, v51);
            v56 = i32(0x4DDEE0);
            v57 = i32(v56 + 0xA0);
            v60 = i32(v56 + 0xA8) + v51;
            i32(v56 + 0xAC) = v60;
            if ((uint32_t)v60 < (uint32_t)(i32(v56 + 0x9C) + v57)) break;
            i32(v56 + 0xAC) = v60 - v57;
            break;
        }
    }
    return ret(1);
}
DECOMP_PORT(00387DE8, 0)

// MovieFillBuffers
static void decomp_00387F38(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v66;
    int32_t v70;
    int32_t v71;
    int32_t v77;
    int32_t v14;
    int32_t v78;
    int32_t v79;
    int32_t v20;
    int32_t v84;
    int32_t v23;
    int32_t v26;
    int32_t v28;
    int32_t v34;
    int32_t v35;
    int32_t v38;
    int32_t v42;
    int32_t v44;
    int32_t v48;
    int32_t v51;
    int32_t v55;
    int32_t v63;
    v14 = i32(0x4DDEE0);
    if (i32(v14 + 0xF0) == 0) {
        v20 = i32(0x4DDEE0);
        if (i32(v14 + 0x4C) == 0) {
            for (;;) {
                v23 = call(f_003881C0, 0x387F98, i32(0x4DDEE0));
                v26 = i32(0x4DDEE0);
                i32(v26 + 0x4C) = v23;
                if (v23 < 0) goto L388018;
                v20 = i32(0x4DDEE0);
                if (v23 != 0) break;
                v28 = 0;
                if (self == 0) return ret(v28);
            }
        }
        v34 = i32(v20 + 0x48);
        i32(frame.sp + 0xC) = i32(v20 + 0x4C);
        i32(frame.sp + 8) = v34;
        v35 = call(f_00387B08, 0x387FDC, kKeep, frame.sp);
        v38 = i32(0x4DDEE0);
        v42 = v35 != 0 ? (int32_t)i32(frame.sp + 0xC) : 0;
        v28 = v42;
        i32(v38 + 0x4C) = i32(v38 + 0x4C) - v42;
        return ret(v28);
    }
    v44 = i32(v14 + 0x4C);
    if (v44 == 0) {
        for (;;) {
            v51 = call(f_003881C0, 0x388038, i32(0x4DDEE0));
            v26 = i32(0x4DDEE0);
            i32(v26 + 0x4C) = v51;
            if (v51 < 0) goto L388018;
            v55 = i32(0x4DDEE0);
            if (v51 != 0) {
                v48 = i32(v55 + 0x48);
                break;
            }
            v28 = 0;
            if (self == 0) return ret(v28);
        }
    } else {
        v48 = i32(v14 + 0x48) - (v44 - 0x4000);
    }
    i32(i32(0x4DDEE0) + 0xE8) = 0;
L388080:
    for (;;) {
        v63 = i32(0x4DDEE0);
        for (;;) {
            v66 = call(f_00393748, 0x388090, v63, v48, i32(v63 + 0x4C));
            v70 = i32(0x4DDEE0);
            if (v66 != 0) break;
            v71 = i32(0x4DDEE0);
            if (self == 0) break;
            v28 = v66;
            if (i32(v71 + 0xE8) == 0) goto L38813C;
            call(f_00331E48, 0x3880B8, 0x42F5B8 /* "smpeg: emptying the full audio buffer to prevent deadlock" */);
            v77 = i32(0x4DDEE0);
            v78 = i32(v77 + 0xF4);
            if (v78 != 1) {
                if (v78 == 2) {
                    i32(v77 + 0xBC) = modulo(i32(v77 + 0xBC), i32(v77 + 0xD4) * i32(v77 + 0xD0));
                    goto L388080;
                }
                v63 = i32(0x4DDEE0);
                if (v78 != 3) continue;
                v79 = i32(v77 + 0xBC);
                v84 = ((-1 < v79 ? v79 : v79 + 0x1FF) >> 9) * 0x200;
            } else {
                v79 = i32(v77 + 0xBC);
                v84 = ((-1 < v79 ? v79 : v79 + 0x3FF) >> 0xA) * 0x400;
            }
            i32(v77 + 0xBC) = v79 - v84;
            goto L388080;
        }
        v28 = v66;
L38813C:
        i32(v70 + 0x4C) = i32(v70 + 0x4C) - v66;
        return ret(v28);
    }
L388018:
    v28 = 0;
    i32(v26 + 0x100) = 1;
    return ret(v28);
}
DECOMP_PORT(00387F38, 0)

// MoviePoll
static void decomp_00388178(void) {
    return tail(f_00387260);
}
DECOMP_PORT(00388178, kDiffNoResult)

// MenuVideoStaticInit
static void decomp_00388188(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x38819C, 0x4DDED8));
}
DECOMP_PORT(00388188, 0)

// UncachedAddress3
static void decomp_003881A8(void) {
    const int32_t self = arg(0);
    return ret((self & 0xFFFFFFF) | 0x20000000);
}
DECOMP_PORT(003881A8, 0)

// MovieReadFile
static void decomp_003881C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x64) - i32(self + 0x60);
    int32_t v9 = -1;
    if (v8 > 0) {
        v9 = call(f_003683D0, 0x3881FC, i32(self + 0x48), 0x3FFF >= v8 ? v8 : 0x4000);
        i32(self + 0x60) = i32(self + 0x60) + v9;
    }
    return ret(v9);
}
DECOMP_PORT(003881C0, 0)

// MovieDecoderSend
static void decomp_00388220(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x1000E010) = 0x10;
    i32(0x1000B410) = self & 0x7FFFFFF0;
    i32(0x1000B420) = (-1 < b ? b : b + 0xF) >> 4;
    i32(0x1000B400) = 0x101;
    return ret(0x1000B400);
}
DECOMP_PORT(00388220, kDiffNoResult)

// MovieDecoderError
static void decomp_00388288(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    call(f_00331E48, 0x3882A0, 0x42F598 /* "MPEG decoding error: '%s'" */, i32(b + 4));
    return ret(1);
}
DECOMP_PORT(00388288, 0)

// MovieWaitDecoder
static void decomp_003882B0(void) {
    Frame frame(0x10);
    for (;;) {
        if (call(f_0039B490, 0x3882D4, 1) == 0) return ret(1);
        call(f_00388178, 0x3882C8);
    }
}
DECOMP_PORT(003882B0, 0)

// MovieIsOver
static void decomp_003882E8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v11;
    if (i32(self + 0x100) == 0) {
        v11 = 0;
        if (call(f_00394400, 0x388308, self) == 0) return ret(v11);
    }
    v11 = 1;
    return ret(v11);
}
DECOMP_PORT(003882E8, 0)

// MovieNextPicture
static void decomp_00388328(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    int32_t v20;
    if (call(f_00387898, 0x38833C) == 0) {
        v20 = 0;
    } else {
        int32_t v10 = i32(0x4DDEE0);
        int32_t v14 = 0;
        if (((i32(v10 + 0x54) - 1) & 1) != 0) v14 = i32(v10 + 0xFC) != 0;
        v20 = 1;
        i32(b) = i32(v10 + v14 * 4 + 0x8C);
    }
    return ret(v20);
}
DECOMP_PORT(00388328, 0)

// MovieOpenJump
static void decomp_00388398(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    return ret(call(f_003873A0, 0x3883A8, self, b, c, d, e));
}
DECOMP_PORT(00388398, 0)

// MovieInPictureOpen
static void decomp_003883B8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v87;
    call(f_003A7068, 0x3883E8, frame.sp, 0x42F5F8 /* "video/%s" */, self);
    if (call(f_003306F8, 0x3883F0, frame.sp) != 0) {
        int32_t v23 = call(f_0012E870, 0x388404, 0x78, 0x42F608 /* "MoviePlayInfo" */);
        call(f_003A5FD0, 0x388418, v23, 0, 0x78);
        call(f_003A778C, 0x388424, v23, frame.sp);
        call(f_00387238, 0x38842C);
        int32_t v46 = call(f_00388398, 0x388444, 0, 0, 0, v23, 1);
        i32(v23 + 0x40) = v46;
        if (v46 != 0) {
            int32_t v50 = u16(v46 + 0x58);
            int32_t v51 = u16(v46 + 0x5A);
            i32(v23 + 0x44) = call(f_003517F0, 0x388474, 0x42F678 /* "ui_movie.tex" */, 0, 0x100, 0x100, 0);
            call(f_003A5FD0, 0x388488, v23 + 0x48, 0, 0x24);
            i8(v23 + 0x48) = 3;
            i32(v23 + 0x58) = v50 * 2;
            i8(v23 + 0x49) = 0x82;
            i32(v23 + 0x50) = v50;
            i32(v23 + 0x54) = v51;
            call(f_00348CC8, 0x3884D0, v23 + 0x48, 0, 0, 0x100 >= v50 ? v50 : 0x100, 0x100 >= v51 ? v51 : 0x100);
            i32(v23 + 0x6C) = call(f_00337718, 0x3884D8);
            int32_t v86 = i32(0x3E6608);
            v87 = v23;
            i32(v23 + 0x70) = 0;
            i32(v23 + 0x74) = 0;
            i32(0x3E6608) = v86 + 1;
            return ret(v87);
        }
        call(f_00331E48, 0x38850C, 0x42F688 /* "mplay: movie %s, load failed" */, self);
        call(f_0012DC30, 0x388514, v23);
    }
    v87 = 0;
    return ret(v87);
}
DECOMP_PORT(003883B8, 0)

// MovieInPictureStep
static void decomp_00388538(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v13;
    if (call(f_003882E8, 0x388558, i32(self + 0x40)) == 0) {
        int32_t v16 = call(f_00337718, 0x388578);
        int32_t v20 = i32(self + 0x40);
        if (i32(self + 0x70) == 0) {
            i32(self + 0x6C) = v16;
            i32(self + 0x70) = 1;
        }
        int32_t v38 = to_int(to_float(v16 - i32(self + 0x6C)) * 0.001f * 29.97f);
        if (v38 >= i32(v20 + 0x54)) {
            int32_t v44 = i32(v20 + 0x54);
            for (;;) {
                if (v38 < v44) {
                    v13 = i32(self + 0x4C);
                    break;
                }
                if (call(f_003882E8, 0x38860C, i32(self + 0x40)) != 0) {
                    v13 = i32(self + 0x4C);
                    break;
                }
                if (call(f_00388328, 0x388620, kKeep, self + 0x4C) == 0) {
                    v13 = i32(self + 0x4C);
                    break;
                }
                v44 = i32(v20 + 0x54);
            }
            if (v13 != 0) {
                if (call(f_00351C10, 0x388640, i32(self + 0x44), frame.sp, 0) == 0) {
                    v13 = call(f_00331E48, 0x388670, 0x42F6D8 /* "mplay: couldn't grab texture for movie" */);
                    i32(self + 0x4C) = 0;
                } else {
                    call(f_00348C40, 0x388650, frame.sp);
                    call(f_00342F40, 0x388658, self + 0x48);
                    v13 = call(f_00351DB0, 0x388660);
                    i32(self + 0x4C) = 0;
                }
            }
        } else {
            v13 = call(f_00387260, 0x3885F0);
        }
    } else {
        v13 = call(f_00387258, 0x388568, i32(self + 0x40));
        i32(self + 0x70) = 0;
    }
    return ret(v13);
}
DECOMP_PORT(00388538, 0)

// MenuVideoStaticInit2
static void decomp_00388690(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x3886A4, 0x4DDEE8));
}
DECOMP_PORT(00388690, 0)

// MovieInPictureSelf
static void decomp_003886B0(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(003886B0, 0)

// MovieInPictureEdges
static void decomp_003886B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v1 = i32(self + 0x40);
    int32_t v4 = u16(v1 + 0x58);
    int32_t v5 = u16(v1 + 0x5A);
    f32(c) = 0.0f;
    f32(b) = 0.0f;
    f32(d) = min(to_float(v4) * 0.00390625f, 1.0f);
    f32(e) = min(to_float(v5) * 0.00390625f, 1.0f);
    return ret(v1);
}
DECOMP_PORT(003886B8, kDiffNoResult)

// MovieInPictureTexture
static void decomp_00388718(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x44));
}
DECOMP_PORT(00388718, 0)

// MovieInPictureClose
static void decomp_00388720(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00354EE0, 0x388738, i32(self + 0x44));
    call(f_00387288, 0x388740, i32(self + 0x40));
    call(f_0012DC30, 0x388748, self);
    int32_t v20 = i32(0x3E6608);
    i32(0x3E6608) = v20 - 1;
    return ret(v20 - 1);
}
DECOMP_PORT(00388720, kDiffNoResult)

// VideoChipModeSet
static void decomp_00388768(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v20;
    int32_t v14 = (int16_t)self;
    int32_t v16 = (int16_t)b;
    int32_t v17 = (int16_t)c;
    int32_t v19 = (int16_t)d;
    if (v14 == 1) {
        v20 = 0x12001000;
        u64(0x12001000) = 0x100;
    } else {
        v20 = v14 < 2;
        if (v20 == 0) {
            v20 = 5;
            if (v14 == 5) {
                int32_t v63 = call(f_003888F8, 0x388888);
                uint64_t v70 = u64(0x12001000);
                i16(v63 + 4) = v19 != 0;
                i16(v63) = v16;
                i16(v63 + 2) = v17;
                i16(v63 + 6) = ((uint64_t)(int64_t)v70 >> 0x10) & 0xFF;
                return tail(frame, f_003AF7E0, v16 & 1, v17 & 0xFF, v19 & 1);
            }
        } else {
            if (v14 == 0) {
                int32_t v23 = call(f_003888F8, 0x3887DC);
                u64(0x12001000) = 0x200;
                i16(v23) = v16;
                uint64_t v31 = u64(0x12001000);
                i16(v23 + 2) = v17;
                i16(v23 + 6) = ((uint64_t)(int64_t)v31 >> 0x10) & 0xFF;
                call(f_003AFF20, 0x388814, 0xFF00);
                i16(v23 + 4) = v19 != 0;
                if (i32(v23 + 8) != 0) {
                    call(f_003B06C0, 0x38882C, 2);
                    call(f_003AF8E0, 0x388838, 2, i32(v23 + 0xC));
                    i32(v23 + 0xC) = 0;
                    i32(v23 + 8) = 0;
                }
                return tail(frame, f_003AF7E0, v16 & 1, v17 & 0xFF, v19 & 1);
            }
        }
    }
    return ret(v20);
}
DECOMP_PORT(00388768, kDiffNoResult)
