// Movies to watch, rumble, and other pages of the options.
// Files: %snull.tex, %s%d.tex, extras.lyt, vidrank.val, videos.lyt, setup.lyt, vibration.lyt.
// Names it looks up (settings, widgets, parts): feats, videos, credits, unlock, video, pss, title, rank, number, challenge, dn_arrow, status,
// controller, vibration, units, force_feedback, #vib.
// Memory it takes, bytes: "DynoTex" 24.
// State: 0x3D8160, 0x3D8164, 0x3D817C, 0x3D74C8, 0x3D8180, 0x3D8168, 0x3D8170, 0x3D8174, 0x4A8B70, 0x3D816C.
// Called by: menu_main, cheats, career_choice.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"

extern "C" {
void f_00119290(void), f_00128AF0(void), f_0012A270(void), f_0012A550(void), f_0012A608(void), f_0012E870(void), f_00134D60(void);
void f_00134DD0(void), f_001376A8(void), f_00137750(void), f_0013D2B8(void), f_0013D3C8(void), f_0013D448(void), f_00183C28(void);
void f_00183FB0(void), f_00184098(void), f_00270C10(void), f_00271808(void), f_00271878(void), f_00271930(void), f_00273790(void);
void f_00273890(void), f_00273988(void), f_0029DA78(void), f_0029DB50(void), f_0029DB98(void), f_002A0AF0(void), f_002A0B00(void);
void f_002A0B10(void), f_002A0B38(void), f_002AABD8(void), f_002AB8D0(void), f_002C3088(void), f_002C3358(void), f_002CCBD8(void);
void f_002CCD98(void), f_002CCF08(void), f_002CD828(void), f_002CDB08(void), f_002CDD08(void), f_002DA8D0(void), f_002DBB40(void);
void f_00331DF0(void), f_00331E48(void), f_00333C18(void), f_00335288(void), f_00338398(void), f_0033C2C8(void), f_003A5FD0(void);
void f_003A6130(void), f_003A7068(void), f_003A7C70(void);
}

using namespace decomp_lang;

// ExtrasPictureTextureMake
static void decomp_002CC5A8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v13;
    int32_t v20;
    int32_t v38;
    int32_t v42;
    int32_t v47;
    int32_t v51;
    int32_t v55;
    int32_t v69;
    int32_t v73;
    int32_t v77;
    int32_t v91;
    int32_t v95;
    int32_t v99;
    int32_t v114;
    int32_t v118;
    int32_t v122;
    int32_t v136;
    int32_t v140;
    int32_t v144;
    int32_t v158;
    int32_t v162;
    int32_t v166;
    int32_t v180;
    int32_t v184;
    int32_t v188;
    v10 = 0;
    v13 = call(f_0012A550, 0x2CC5D8);
    v20 = call(f_0012E870, 0x2CC5EC, 0x18, 0x41AEC8 /* "DynoTex" */);
    menu_state::car_picture() = call(f_0029DB98, 0x2CC5FC, v20, v13, 0);
    call(f_003A7068, 0x2CC614, frame.sp, 0x41AED0 /* "%snull.tex" */, self);
    v38 = call(f_0029DB50, 0x2CC620, menu_state::car_picture(), frame.sp);
    if (v13 > 0) {
        v42 = v13 & 3;
        if (v13 > 0) {
            if (v42 == 0) goto L2CC718;
            if (v42 >= 2) {
                if (v42 >= 3) {
                    v47 = call(f_0012A608, 0x2CC650, 0);
                    v51 = call(f_00128AF0, 0x2CC658, i32(v47 + 4));
                    v55 = i32(v51 + 4);
                    if (v55 >= 0) {
                        call(f_003A7068, 0x2CC674, frame.sp, 0x41AEE0 /* "%s%d.tex" */, self, v55);
                        call(f_0029DA78, 0x2CC684, menu_state::car_picture(), i32(v51 + 4), frame.sp);
                    }
                    v10 = 1;
                }
                v69 = call(f_0012A608, 0x2CC690, v10);
                v73 = call(f_00128AF0, 0x2CC698, i32(v69 + 4));
                v77 = i32(v73 + 4);
                if (v77 >= 0) {
                    call(f_003A7068, 0x2CC6B4, frame.sp, 0x41AEE0 /* "%s%d.tex" */, self, v77);
                    call(f_0029DA78, 0x2CC6C4, menu_state::car_picture(), i32(v73 + 4), frame.sp);
                }
                ++v10;
            }
        }
        v91 = call(f_0012A608, 0x2CC6D0, v10);
        v95 = call(f_00128AF0, 0x2CC6D8, i32(v91 + 4));
        v99 = i32(v95 + 4);
        if (v99 >= 0) {
            call(f_003A7068, 0x2CC6F4, frame.sp, 0x41AEE0 /* "%s%d.tex" */, self, v99);
            call(f_0029DA78, 0x2CC704, menu_state::car_picture(), i32(v95 + 4), frame.sp);
        }
        ++v10;
        v38 = v10 < v13;
        if (v38 == 0) return ret(v38);
L2CC718:
        for (;;) {
            v114 = call(f_0012A608, 0x2CC720, v10);
            v118 = call(f_00128AF0, 0x2CC728, i32(v114 + 4));
            v122 = i32(v118 + 4);
            if (v122 >= 0) {
                call(f_003A7068, 0x2CC744, frame.sp, 0x41AEE0 /* "%s%d.tex" */, self, v122);
                call(f_0029DA78, 0x2CC754, menu_state::car_picture(), i32(v118 + 4), frame.sp);
            }
            v136 = call(f_0012A608, 0x2CC75C, v10 + 1);
            v140 = call(f_00128AF0, 0x2CC764, i32(v136 + 4));
            v144 = i32(v140 + 4);
            if (v144 >= 0) {
                call(f_003A7068, 0x2CC780, frame.sp, 0x41AEE0 /* "%s%d.tex" */, self, v144);
                call(f_0029DA78, 0x2CC790, menu_state::car_picture(), i32(v140 + 4), frame.sp);
            }
            v158 = call(f_0012A608, 0x2CC798, v10 + 2);
            v162 = call(f_00128AF0, 0x2CC7A0, i32(v158 + 4));
            v166 = i32(v162 + 4);
            if (v166 >= 0) {
                call(f_003A7068, 0x2CC7BC, frame.sp, 0x41AEE0 /* "%s%d.tex" */, self, v166);
                call(f_0029DA78, 0x2CC7CC, menu_state::car_picture(), i32(v162 + 4), frame.sp);
            }
            v180 = call(f_0012A608, 0x2CC7D4, v10 + 3);
            v184 = call(f_00128AF0, 0x2CC7DC, i32(v180 + 4));
            v188 = i32(v184 + 4);
            if (v188 >= 0) {
                call(f_003A7068, 0x2CC7F8, frame.sp, 0x41AEE0 /* "%s%d.tex" */, self, v188);
                call(f_0029DA78, 0x2CC808, menu_state::car_picture(), i32(v184 + 4), frame.sp);
            }
            v10 += 4;
            v38 = v10 < v13;
            if (v38 == 0) break;
        }
    }
    return ret(v38);
}
DECOMP_PORT(002CC5A8, 0)

// MenuExtrasUnusedNothing1
// ExtrasNothing
static void decomp_002CC840(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CC840, 0)

// ExtrasRestoreIndex
static void decomp_002CC848(void) {
    return tail(f_00271808, i32(0x3D8158));
}
DECOMP_PORT(002CC848, 0)

// MenuDoExtras
static void decomp_002CC858(void) {
    Frame frame(0x1B0);
    int32_t v75;
    i32(frame.sp + 0x104) = frame.sp + 0xE0;
    i32(frame.sp + 0x100) = frame.sp + 0xC0;
    for (;;) {
        i32(frame.sp + 8) = 0x2CC848;
        i32(frame.sp + 4) = 8;
        i32(frame.sp + 0xC) = 0;
        i32(frame.sp + 0x10) = 0;
        i32(frame.sp + 0x1C) = 0x2CCB70;
        i32(frame.sp + 0x20) = 1;
        i32(frame.sp + 0x18) = 8;
        i32(frame.sp + 0x24) = 0;
        i32(frame.sp + 0x34) = -1;
        i32(frame.sp + 0x2C) = 6;
        i32(frame.sp + 0x38) = 0x1B;
        i32(frame.sp + 0x30) = 0x2CCBB8;
        i32(frame.sp + 0x40) = 0;
        i32(frame.sp + 0x48) = 0;
        i32(frame.sp + 0x4C) = 0;
        i32(frame.sp + 0x44) = 0x2CCB98;
        i32(frame.sp + 0x5C) = 1;
        i32(frame.sp + 0x58) = 0x2CCB98;
        i32(frame.sp + 0x54) = 0;
        i32(frame.sp + 0x60) = 0;
        i32(frame.sp + 0x6C) = 0x2CCB98;
        i32(frame.sp + 0x70) = 2;
        i32(frame.sp + 0x68) = 0;
        i32(frame.sp + 0x74) = 0;
        i32(frame.sp + 0x50) = 0x41B460 /* "feats" */;
        i32(frame.sp + 0x64) = 0x41B468 /* "videos" */;
        i32(frame.sp + 0x78) = 0x41B470 /* "credits" */;
        i32(frame.sp + 0x3C) = 0x41B458 /* "unlock" */;
        i32(frame.sp + 0x80) = 0x2CCB98;
        i32(frame.sp) = 0x41B450;
        i32(frame.sp + 0x14) = 0x41B450;
        i32(frame.sp + 0x28) = 0x41B450;
        i32(frame.sp + 0x7C) = 0;
        i32(frame.sp + 0x84) = 3;
        i32(frame.sp + 0x88) = 0;
        i32(frame.sp + 0x90) = 8;
        i32(frame.sp + 0x8C) = 0x41B450;
        i32(frame.sp + 0x94) = 0x29FB78;
        i32(frame.sp + 0x98) = 2;
        i32(frame.sp + 0x9C) = 0;
        uint64_t v56 = u64(0x4A8B30);
        int32_t v57 = i32(0x4A8B38);
        u64(frame.sp + 0xA0) = u64(0x4A8B28);
        u64(frame.sp + 0xA8) = v56;
        i32(frame.sp + 0xB0) = v57;
        call(f_003A5FD0, 0x2CCA0C, i32(frame.sp + 0x104), 0, 0x14);
        i32(frame.sp + 0xE4) = frame.sp;
        int32_t v64 = i32(0x3D815C);
        i32(frame.sp + 0xE0) = 0x41B478 /* "extras.lyt" */;
        u64(frame.sp + 0xC0) = u64(frame.sp + 0xE0);
        u64(frame.sp + 0xC8) = u64(frame.sp + 0xE8);
        i32(frame.sp + 0xD0) = i32(frame.sp + 0xF0);
        int32_t v68 = i32(frame.sp + 0x100);
        if (v64 != 0) {
            call(f_002A0B10, 0x2CCA58);
            v68 = i32(frame.sp + 0x100);
        }
        v75 = call(f_00270C10, 0x2CCA6C, v68, -999, -999, 1);
        i32(0x3D815C) = ~v75 != 0;
        if ((uint32_t)(v75 + 1) >= (uint32_t)5) {
            call(f_00331DF0, 0x2CCAF4, 0x41B488 /* "bad extras return" */);
        } else if (v75 == 0) {
            call(f_002C3088, 0x2CCAB8);
        } else if (v75 == 1) {
            call(f_002C3358, 0x2CCAC8, kKeep, kKeep, kKeep, kKeep, kKeep, 0x420000 /* "Allocated:" */);
        } else if (v75 == 2) {
            call(f_002CCF08, 0x2CCAD8);
        } else {
            if (v75 != 3) return ret(v75 * 4 + 0x41B4A4);
            call(f_002DBB40, 0x2CCAA8);
        }
    }
}
DECOMP_PORT(002CC858, kDiffNoResult)

// MenuExtrasStaticInit
static void decomp_002CCB30(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2CCB44, 0x4A8B40);
    i32(0x4A8B28) = 0;
    i32(0x4A8B2C) = 0x7B;
    i32(0x4A8B38) = 0;
    i32(0x4A8B30) = 0;
    i32(0x4A8B34) = 0;
    return ret(0x4A8B28);
}
DECOMP_PORT(002CCB30, 0)

// ExtrasKeepIndex
static void decomp_002CCB70(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00271878, 0x2CCB80);
    i32(0x3D8158) = v3;
    return ret(v3);
}
DECOMP_PORT(002CCB70, 0)

// ExtrasFadeOut
static void decomp_002CCB98(void) {
    Frame frame(0x10);
    call(f_002A0B38, 0x2CCBA8);
    return ret(1);
}
DECOMP_PORT(002CCB98, 0)

// ExtrasFadeIn
static void decomp_002CCBB8(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2CCBC8);
    return ret(1);
}
DECOMP_PORT(002CCBB8, 0)

// VideoListRead
static void decomp_002CCBD8(void) {
    Frame frame(0xB0);
    int32_t v15 = call(f_00134DD0, 0x2CCC14, 0x41B4C0 /* "vidrank.val" */);
    menu_state::video_count() = 0;
    int32_t v27 = call_at(i32(i32(v15) + 0xC), 0x2CCC30, v15, 0);
    if (v27 != 0) {
        int32_t v32 = menu_state::video_count();
        for (;;) {
            call(f_003A5FD0, 0x2CCC6C, menu_state::videos() + v32 * 0x54, 0, 0x54);
            int32_t v50 = call_at(i32(i32(v27) + 0x14), 0x2CCC84, v27, 0x41B4D0 /* "video" */);
            call(f_003A7C70, 0x2CCC94, frame.sp, v50, 0xA);
            int32_t v59 = menu_state::video_count();
            i8(frame.sp + 0xA) = 0;
            call(f_003A7068, 0x2CCCBC, menu_state::videos() + v59 * 0x54, 0x41B4D8 /* "%s.%s" */, frame.sp, 0x41B4E0 /* "pss" */);
            int32_t v72 = menu_state::video_count();
            int32_t v74 = i32(v27);
            int32_t v79 = menu_state::videos();
            int32_t v84 = call_at(i32(v74 + 0x14), 0x2CCCE4, v27, 0x41B4E8 /* "title" */, v74);
            call(f_003A7C70, 0x2CCCF4, v79 + v72 * 0x54 + 0x10, v84, 0x3F);
            int32_t v98 = call_at(i32(i32(v27) + 0x1C), 0x2CCD08, v27, 0x41B4F0 /* "rank" */);
            int32_t v101 = menu_state::video_count();
            int32_t v103 = menu_state::videos();
            int32_t v109 = i32(i32(v15) + 0xC);
            i32(v101 * 0x54 + v103 + 0x50) = v98;
            menu_state::video_count() = v101 + 1;
            v27 = call_at(v109, 0x2CCD38, v15, v101 + 1, v101 + 1, v109, v103);
            v32 = menu_state::video_count();
            if (v27 == 0) break;
        }
    }
    call(f_00134D60, 0x2CCD4C, v15);
    return ret(call(f_003A6130, 0x2CCD64, menu_state::videos(), menu_state::video_count(), 0x54, 0x2CD570));
}
DECOMP_PORT(002CCBD8, kDiffNoResult)

// VideoListShow
static void decomp_002CCD98(void) {
    Frame frame(0x50);
    int32_t v44;
    int32_t v82;
    int32_t v7 = menu_state::video();
    call(f_003A7068, 0x2CCDEC, i32(0x3D8170), 0x41B4F8 /* "%d. %s" */, v7 + 1, menu_state::videos() + v7 * 0x54 + 0x10);
    if (i32(0x3D8168) >= i32(menu_state::video() * 0x54 + menu_state::videos() + 0x50) && i32(0x3D8180) == 0) {
        v44 = 0x41B4B8;
    } else {
        v44 = 0x41B538 /* "Completed: " */;
    }
    call(f_003A7068, 0x2CCE70, i32(0x3D816C), 0x41B500 /* "%sAchieve rank %d in Career Mode to watch this video." */, v44, i32(menu_state::video() * 0x54 + menu_state::videos() + 0x50), 0x3D816C);
    call(f_003A7068, 0x2CCE94, i32(0x3D8174), 0x41B548 /* "%d / %d" */, menu_state::video() + 1, menu_state::video_count());
    if (i32(0x3D8168) >= i32(menu_state::video() * 0x54 + menu_state::videos() + 0x50) && i32(0x3D8180) == 0) {
        v82 = 2;
        i32(0x3D8178) = 2;
    } else {
        v82 = 0x3E0000;
        i32(0x3D8178) = 0;
    }
    return ret(v82);
}
DECOMP_PORT(002CCD98, kDiffNoResult)

// MenuDoVideos
static void decomp_002CCF08(void) {
    Frame frame(0x8A0);
    int32_t i;
    int32_t v137;
    int32_t v143;
    int32_t v19;
    int32_t v21;
    int32_t v149;
    int32_t v150;
    int32_t v152;
    uint64_t v155;
    int32_t v156;
    int32_t v174;
    int32_t v48;
    int32_t v63;
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    int32_t v68;
    int32_t v69;
    int32_t v79;
    int32_t v85;
    int32_t v115;
    int32_t v124;
    int32_t v126;
    i = 0;
    menu_state::videos() = frame.sp;
    call(f_002CCBD8, 0x2CCF44);
    v19 = u8(0x41B568);
    v21 = i32(0x4A8B70);
    i8(frame.sp + 0x540) = v19;
    i32(0x3D8168) = v21;
    call(f_003A5FD0, 0x2CCF70, frame.sp + 0x541, 0, 0xFF);
    i32(0x3D816C) = frame.sp + 0x540;
    i32(frame.sp + 0x7D4) = frame.sp + 0x540;
    i8(frame.sp + 0x640) = v19;
    call(f_003A5FD0, 0x2CCF94, frame.sp + 0x641, 0, 0x3F);
    i32(0x3D8170) = frame.sp + 0x640;
    i8(frame.sp + 0x680) = v19;
    call(f_003A5FD0, 0x2CCFB4, frame.sp + 0x681, 0, 0xF);
    v48 = menu_state::video_count();
    i32(frame.sp + 0x7D8) = frame.sp + 0x690;
    i32(0x3D8174) = frame.sp + 0x680;
    call(f_00273790, 0x2CCFE0, frame.sp + 0x690, v48, 0x40);
    if (menu_state::video_count() <= 0) {
        i32(frame.sp + 0x7DC) = frame.sp + 0x7D0;
        v63 = frame.sp + 0x6B0;
        i32(frame.sp + 0x7E8) = frame.sp + 0x73C;
        v64 = frame.sp + 0x6C4;
        i32(frame.sp + 0x7F0) = frame.sp + 0x750;
        v65 = frame.sp + 0x6D8;
        i32(frame.sp + 0x7E0) = frame.sp + 0x764;
        v66 = frame.sp + 0x6EC;
        i32(frame.sp + 0x7EC) = frame.sp + 0x7B0;
        v67 = frame.sp + 0x700;
        i32(frame.sp + 0x7E4) = frame.sp + 0x790;
        v68 = frame.sp + 0x714;
        v69 = frame.sp + 0x728;
    } else {
        i32(frame.sp + 0x7DC) = frame.sp + 0x7D0;
        v63 = frame.sp + 0x6B0;
        i32(frame.sp + 0x7E8) = frame.sp + 0x73C;
        v64 = frame.sp + 0x6C4;
        i32(frame.sp + 0x7F0) = frame.sp + 0x750;
        v65 = frame.sp + 0x6D8;
        i32(frame.sp + 0x7E0) = frame.sp + 0x764;
        v66 = frame.sp + 0x6EC;
        i32(frame.sp + 0x7EC) = frame.sp + 0x7B0;
        v67 = frame.sp + 0x700;
        i32(frame.sp + 0x7E4) = frame.sp + 0x790;
        v68 = frame.sp + 0x714;
        v69 = frame.sp + 0x728;
        for (;;) {
            v79 = menu_state::videos() + i * 0x54;
            if (i32(0x3D8168) >= i32(v79 + 0x50)) {
                v85 = 1;
                if (i32(0x3D8180) == 0) goto L2CD084;
            }
            v85 = 0;
L2CD084:
            call(f_00273988, 0x2CD08C, frame.sp + 0x690, v79 + 0x10, v85);
            ++i;
            if (i >= menu_state::video_count()) break;
        }
    }
    menu_state::video() = 0;
    i32(frame.sp + 0x7D0) = 1;
    call(f_002CCD98, 0x2CD10C);
    i32(v63 + 0x10) = 0x1B;
    i32(v63 + 4) = 6;
    i32(v63 + 0xC) = -1;
    i32(v63 + 8) = 0x2CD488;
    i32(v64 + 0xC) = 0x100;
    v115 = i32(0x3D8170);
    i32(v64 + 4) = 3;
    i32(v64 + 0x10) = 0;
    i32(v65 + 0x10) = 0;
    v124 = i32(0x3D8174);
    v126 = i32(frame.sp + 0x7D4);
    i32(v65 + 4) = 3;
    i32(v65 + 0xC) = 4;
    i32(v66 + 4) = 3;
    i32(v66 + 0xC) = 4;
    i32(v66 + 0x10) = 0;
    i32(v64 + 8) = v126;
    i32(v65 + 8) = v115;
    i32(v67 + 0x10) = 0;
    i32(v66 + 8) = v124;
    v137 = i32(frame.sp + 0x7EC);
    i32(v67 + 4) = 2;
    i32(v67 + 0xC) = 0;
    v143 = i32(frame.sp + 0x7DC);
    i32(v68 + 4) = 2;
    i32(v67 + 8) = v143;
    i32(v68 + 0x10) = 0;
    i32(v68 + 0xC) = 0;
    i32(frame.sp + 0x6EC) = 0x41B580 /* "number" */;
    i32(frame.sp + 0x6C4) = 0x41B570 /* "challenge" */;
    i32(frame.sp + 0x6D8) = 0x41B4E8 /* "title" */;
    i32(frame.sp + 0x700) = 0x41B588 /* "dn_arrow" */;
    i32(frame.sp + 0x714) = 0x41B598 /* "status" */;
    i32(v68 + 8) = 0x3D8178;
    i32(frame.sp + 0x6B0) = 0x41B4B8;
    i32(v69 + 4) = 6;
    i32(frame.sp + 0x728) = 0x41B4B8;
    i32(v69 + 0x10) = 0x126;
    i32(v69 + 0xC) = -1;
    i32(v69 + 8) = 0x2CD430;
    v149 = i32(frame.sp + 0x7E8);
    i32(v149 + 4) = 6;
    i32(v149 + 0x10) = 0x128;
    i32(v149 + 0xC) = 1;
    i32(v149 + 8) = 0x2CD430;
    v150 = i32(frame.sp + 0x7F0);
    i32(v150 + 4) = 6;
    i32(v150 + 0xC) = 0;
    i32(v150 + 8) = 0x2CD4A8;
    i32(v150 + 0x10) = 0xD;
    v152 = i32(frame.sp + 0x7E0);
    i32(v152 + 4) = 8;
    i32(frame.sp + 0x764) = 0x41B4B8;
    i32(v152 + 8) = 0x29FB78;
    i32(v152 + 0xC) = 2;
    i32(v152 + 0x10) = 0;
    i32(frame.sp + 0x73C) = 0x41B4B8;
    i32(frame.sp + 0x750) = 0x41B4B8;
    v155 = u64(0x4A8B58);
    v156 = i32(0x4A8B60);
    u64(frame.sp + 0x778) = u64(0x4A8B50);
    u64(frame.sp + 0x780) = v155;
    i32(frame.sp + 0x788) = v156;
    call(f_003A5FD0, 0x2CD2C4, v137, 0, 0x14);
    i32(frame.sp + 0x7B4) = v63;
    i32(frame.sp + 0x7B0) = 0x41B5A0 /* "videos.lyt" */;
    u64(frame.sp + 0x790) = u64(frame.sp + 0x7B0);
    u64(frame.sp + 0x798) = u64(frame.sp + 0x7B8);
    i32(frame.sp + 0x7A0) = i32(frame.sp + 0x7C0);
    call(f_00270C10, 0x2CD30C, i32(frame.sp + 0x7E4), -999, -999, 1);
    v174 = i32(frame.sp + 0x7D8);
    i32(0x3D8170) = 0;
    menu_state::videos() = 0;
    i32(0x3D816C) = 0;
    i32(0x3D8174) = 0;
    menu_state::video_count() = 0;
    return ret(call(f_00273890, 0x2CD340, v174, 2));
}
DECOMP_PORT(002CCF08, kDiffNoResult)

// VideoUnlockReset
static void decomp_002CD370(void) {
    i32(0x4A8B70) = 0x1869F;
    i32(0x3D8180) = 0;
    return tail(f_00338398, 0x4D566964, 0, 0x4A8B70, 4, 0);
}
DECOMP_PORT(002CD370, kDiffNoResult)

// MenuExtrasStaticInit2
static void decomp_002CD3A8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2CD3BC, 0x4A8B68);
    i32(0x4A8B54) = 0x7B;
    i32(0x4A8B48) = 0x7F000000;
    i32(0x4A8B50) = 0;
    i32(0x4A8B60) = 0;
    i32(0x4A8B58) = 0;
    i32(0x4A8B5C) = 0;
    return ret(0x4A8B50);
}
DECOMP_PORT(002CD3A8, 0)

// VideoUnlockRaise
static void decomp_002CD3F8(void) {
    const int32_t self = arg(0);
    int32_t v3 = self < i32(0x4A8B70);
    if (v3 != 0) i32(0x4A8B70) = self;
    return ret(v3);
}
DECOMP_PORT(002CD3F8, kDiffNoResult)

// CareerUnlockAllVenueEves
static void decomp_002CD418(void) {
    i32(0x3D8180) = 1;
    return ret(1);
}
DECOMP_PORT(002CD418, kDiffNoResult)

// VideoUnlockNothing
static void decomp_002CD428(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002CD428, kDiffNoResult)

// VideoListStep
static void decomp_002CD430(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v5 = menu_state::video_count();
    int32_t v7 = menu_state::video() + self;
    menu_state::video() = v7;
    if (v7 < v5) {
        if (v7 < 0) menu_state::video() = v5 - 1;
    } else {
        menu_state::video() = 0;
    }
    call(f_002CCD98, 0x2CD474);
    return ret(0);
}
DECOMP_PORT(002CD430, 0)

// VideoListFadeIn
static void decomp_002CD488(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2CD498);
    return ret(1);
}
DECOMP_PORT(002CD488, 0)

// VideoListPlay
static void decomp_002CD4A8(void) {
    Frame frame(0x40);
    if (i32(0x3D8168) >= i32(menu_state::video() * 0x54 + menu_state::videos() + 0x50) && i32(0x3D8180) == 0) {
        call(f_00271930, 0x2CD554, 1);
    } else {
        call(f_00271930, 0x2CD514, 2);
        call(f_00331E48, 0x2CD530, 0x41B550 /* "mvideo: play video %s" */, menu_state::videos() + menu_state::video() * 0x54);
        call(f_002DA8D0, 0x2CD544, menu_state::videos() + menu_state::video() * 0x54);
    }
    return ret(0);
}
DECOMP_PORT(002CD4A8, 0)

// VideoListOrder
static void decomp_002CD570(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(b + 0x50) - i32(self + 0x50));
}
DECOMP_PORT(002CD570, 0)

// PadSetupRestoreIndex
static void decomp_002CD580(void) {
    return tail(f_00271808, i32(0x3D8188));
}
DECOMP_PORT(002CD580, 0)

// MenuDoPadSetup
static void decomp_002CD590(void) {
    Frame frame(0x170);
    i32(frame.sp + 8) = 0x2CD580;
    i32(frame.sp + 4) = 8;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x1C) = 0x2CE018;
    i32(frame.sp + 0x20) = 1;
    i32(frame.sp + 0x18) = 8;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x30) = 0x2CDFD8;
    i32(frame.sp + 0x38) = 0x1B;
    i32(frame.sp + 0x2C) = 6;
    i32(frame.sp + 0x34) = -1;
    i32(frame.sp + 0x44) = 0x2CDFF8;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x40) = 0;
    i32(frame.sp + 0x48) = 0;
    i32(frame.sp + 0x58) = 0x2CDFF8;
    i32(frame.sp + 0x5C) = 1;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x54) = 0;
    i32(frame.sp + 0x3C) = 0x41B5B8 /* "controller" */;
    i32(frame.sp + 0x6C) = 0x2CDFF8;
    i32(frame.sp + 0x70) = 2;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x68) = 0;
    i32(frame.sp + 0x50) = 0x41B5C8 /* "vibration" */;
    i32(frame.sp + 0x7C) = 8;
    i32(frame.sp + 0x80) = 0x29FB78;
    i32(frame.sp + 0x64) = 0x41B5D8 /* "units" */;
    i32(frame.sp + 0x78) = 0x41B5B0;
    i32(frame.sp) = 0x41B5B0;
    i32(frame.sp + 0x14) = 0x41B5B0;
    i32(frame.sp + 0x28) = 0x41B5B0;
    i32(frame.sp + 0x84) = 2;
    i32(frame.sp + 0x88) = 0;
    uint64_t v50 = u64(0x4A8B88);
    int32_t v51 = i32(0x4A8B90);
    u64(frame.sp + 0x8C) = u64(0x4A8B80);
    u64(frame.sp + 0x94) = v50;
    i32(frame.sp + 0x9C) = v51;
    call(f_003A5FD0, 0x2CD70C, frame.sp + 0xE0, 0, 0x14);
    i32(frame.sp + 0xE4) = frame.sp;
    i32(frame.sp + 0xE0) = 0x41B5E0 /* "setup.lyt" */;
    u64(frame.sp + 0xC0) = u64(frame.sp + 0xE0);
    u64(frame.sp + 0xC8) = u64(frame.sp + 0xE8);
    i32(frame.sp + 0xD0) = i32(frame.sp + 0xF0);
    u64(frame.sp + 0xA0) = u64(frame.sp + 0xC0);
    u64(frame.sp + 0xA8) = u64(frame.sp + 0xC8);
    i32(frame.sp + 0xB0) = i32(frame.sp + 0xD0);
    int32_t v64 = i32(0x3D8184);
    for (;;) {
        int32_t v65 = frame.sp + 0xA0;
        if (v64 != -1) {
            call(f_002A0B10, 0x2CD780);
            v65 = frame.sp + 0xA0;
        }
        int32_t v72 = call(f_00270C10, 0x2CD794, v65, -999, -999, 1);
        i32(0x3D8184) = v72;
        if (v72 == 1) {
            call(f_002CD828, 0x2CD7EC);
        } else if (v72 >= 2) {
            if (v72 == 2) call(f_002CDD08, 0x2CD7FC);
        } else if (v72 == 0) {
            int32_t v77 = call(f_0033C2C8, 0x2CD7D4);
            call(f_002AABD8, 0x2CD7DC, v77);
        }
        v64 = i32(0x3D8184);
        if (v72 == -1) return ret(v64);
    }
}
DECOMP_PORT(002CD590, kDiffNoResult)

// MenuDoVibration
static void decomp_002CD828(void) {
    Frame frame(0x200);
    int32_t v13 = call(f_0033C2C8, 0x2CD85C);
    i32(frame.sp + 0x150) = 1;
    i32(frame.sp + 0x158) = call(f_002CDB08, 0x2CD86C, v13);
    call(f_00137750, 0x2CD884, i32(frame.sp + 0x158), 0x41B5F0 /* "force_feedback" */, frame.sp + 0x150);
    if (i32(frame.sp + 0x150) == 0) {
        i32(frame.sp + 0x154) = 0;
    } else {
        i32(frame.sp + 0x154) = 1;
    }
    u64(frame.sp) = u64(0x41B600);
    u64(frame.sp + 0x10) = u64(0x41B628);
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x30) = 2;
    i32(frame.sp + 0x20) = 0x4160D0;
    i32(frame.sp + 0x2C) = frame.sp + 0x10;
    i32(frame.sp + 0x34) = frame.sp + 0x154;
    i32(frame.sp + 0x28) = frame.sp;
    i32(frame.sp + 0x15C) = frame.sp + 0xF0;
    if (i32(frame.sp) == i32(frame.sp + 0x154)) i32(frame.sp + 0x24) = 0;
    if (i32(frame.sp + 4) == i32(frame.sp + 0x154)) i32(frame.sp + 0x24) = 1;
    int32_t v56 = call(f_00333C18, 0x2CD94C, v13);
    call(f_003A7068, 0x2CD95C, frame.sp + 0x40, 0x41B630 /* "Configuring %s:" */, v56);
    i32(frame.sp + 0x8C) = -1;
    i32(frame.sp + 0x84) = 6;
    i32(frame.sp + 0x90) = 0x1B;
    i32(frame.sp + 0x88) = 0x2CDFD8;
    i32(frame.sp + 0x98) = 0x10;
    i32(frame.sp + 0xA0) = frame.sp + 0x20;
    i32(frame.sp + 0xA4) = 0;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0xAC) = 3;
    i32(frame.sp + 0xB4) = 0x40;
    i32(frame.sp + 0xB8) = 0;
    i32(frame.sp + 0xB0) = frame.sp + 0x40;
    i32(frame.sp + 0x94) = 0x41B640 /* "#vib" */;
    i32(frame.sp + 0xA8) = 0x41B5B8 /* "controller" */;
    i32(frame.sp + 0xC0) = 8;
    i32(frame.sp + 0xBC) = 0x41B5B0;
    i32(frame.sp + 0xC4) = 0x29FB78;
    i32(frame.sp + 0xC8) = 2;
    i32(frame.sp + 0xCC) = 0;
    i32(frame.sp + 0x80) = 0x41B5B0;
    uint64_t v88 = u64(0x4A8B88);
    int32_t v89 = i32(0x4A8B90);
    u64(frame.sp + 0xD0) = u64(0x4A8B80);
    u64(frame.sp + 0xD8) = v88;
    i32(frame.sp + 0xE0) = v89;
    call(f_003A5FD0, 0x2CDA34, frame.sp + 0x130, 0, 0x14);
    i32(frame.sp + 0x134) = frame.sp + 0x80;
    i32(frame.sp + 0x130) = 0x41B648 /* "vibration.lyt" */;
    u64(frame.sp + 0x110) = u64(frame.sp + 0x130);
    u64(frame.sp + 0x118) = u64(frame.sp + 0x138);
    i32(frame.sp + 0x120) = i32(frame.sp + 0x140);
    u64(frame.sp + 0xF0) = u64(frame.sp + 0x110);
    u64(frame.sp + 0xF8) = u64(frame.sp + 0x118);
    i32(frame.sp + 0x100) = i32(frame.sp + 0x120);
    call(f_002A0AF0, 0x2CDA9C);
    call(f_00270C10, 0x2CDAB0, i32(frame.sp + 0x15C), -999, -999, 1);
    call(f_001376A8, 0x2CDACC, i32(frame.sp + 0x158), 0x41B5F0 /* "force_feedback" */, i32(frame.sp + 0x154) == 1);
    return ret(call(f_002AB8D0, 0x2CDAD8, frame.sp + 0x20, 2));
}
DECOMP_PORT(002CD828, kDiffNoResult)

// PadSettingsProfileOf
static void decomp_002CDB08(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v13;
    int32_t v17;
    int32_t v18;
    int32_t v27;
    int32_t v31;
    int32_t v48;
    int32_t v53;
    int32_t v66;
    int32_t v73;
    int32_t v84;
    int32_t v85;
    int32_t v93;
    int32_t v94;
    int32_t v98;
    int32_t v99;
    int32_t v100;
    v8 = 0;
    call(f_00335288, 0x2CDB2C, self);
    v13 = call(f_0012A270, 0x2CDB34);
    v17 = frame.sp;
    if (v13 > 0) {
        v18 = v13 & 3;
        if (v13 > 0) {
            if (v18 == 0) goto L2CDBA0;
            if (v18 >= 2) {
                if (v18 >= 3) {
                    v8 = 1;
                    i32(frame.sp) = call(f_0013D3C8, 0x2CDB68, 0);
                    v17 = frame.sp + 4;
                }
                v27 = call(f_0013D3C8, 0x2CDB78, v8);
                ++v8;
                i32(v17) = v27;
                v17 += 4;
            }
        }
        v31 = call(f_0013D3C8, 0x2CDB8C, v8);
        ++v8;
        i32(v17) = v31;
        v17 += 4;
        if (v8 >= v13) goto L2CDBE0;
L2CDBA0:
        for (;;) {
            i32(v17) = call(f_0013D3C8, 0x2CDBA8, v8);
            i32(v17 + 4) = call(f_0013D3C8, 0x2CDBB4, v8 + 1);
            i32(v17 + 8) = call(f_0013D3C8, 0x2CDBC0, v8 + 2);
            v48 = call(f_0013D3C8, 0x2CDBCC, v8 + 3);
            v8 += 4;
            i32(v17 + 0xC) = v48;
            v17 += 0x10;
            if (v8 >= v13) break;
        }
    }
L2CDBE0:
    v53 = 0;
    call(f_0013D2B8, 0x2CDBEC, 1);
    call(f_0013D448, 0x2CDBF8, self, 0);
    call(f_00184098, 0x2CDC00);
    v66 = call(f_00183C28, 0x2CDC08, 0);
    v73 = call_at(i32(i32(v66) + 0x64), 0x2CDC1C, v66);
    call(f_00183FB0, 0x2CDC24);
    call(f_0013D2B8, 0x2CDC2C, v13);
    v84 = frame.sp;
    if (v13 > 0) {
        v85 = v13 & 3;
        if (v13 > 0) {
            if (v85 == 0) {
                v99 = i32(v84);
                goto L2CDC98;
            }
            if (v85 < 2) {
                v98 = i32(v84);
                goto L2CDC88;
            }
            if (v85 < 3) {
                v93 = i32(v84);
            } else {
                v53 = 1;
                call(f_0013D448, 0x2CDC6C, i32(frame.sp), 0);
                v84 = frame.sp + 4;
                v93 = i32(v84);
            }
            v94 = v53;
            v84 += 4;
            ++v53;
            call(f_0013D448, 0x2CDC84, v93, v94);
        }
        v98 = i32(v84);
L2CDC88:
        v100 = v53;
        ++v53;
        v84 += 4;
L2CDCC8:
        for (;;) {
            call(f_0013D448, 0x2CDCD0, v98, v100);
            if (v53 >= v13) goto L2CDCDC;
            v99 = i32(v84);
            break;
        }
L2CDC98:
        call(f_0013D448, 0x2CDCA0, v99, v53);
        call(f_0013D448, 0x2CDCAC, i32(v84 + 4), v53 + 1);
        call(f_0013D448, 0x2CDCB8, i32(v84 + 8), v53 + 2);
        v98 = i32(v84 + 0xC);
        v100 = v53 + 3;
        v53 += 4;
        v84 += 0x10;
        goto L2CDCC8;
    }
L2CDCDC:
    call(f_00335288, 0x2CDCE4, -1);
    return ret(v73);
}
DECOMP_PORT(002CDB08, 0)
