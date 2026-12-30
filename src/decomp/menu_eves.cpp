// Choice of an Eve or a track, and an Eve put together by the player.
// Files: chtrack.lyt, addevent.lyt, remevent.lyt, myoeve.lyt, biglock.art, track4.lyt, track1.lyt, track23.lyt, eves.lyt, mpeves.lyt, carclass.lyt.
// Names it looks up (settings, widgets, parts): tracks, events, name0, name1, name2, name3, name4, name5, name6, name7, buttons, hidden, yes,
// until_career_done, last_mp_eve, Dennison, last_mp_event_count, last_mp_ai_strength, ai_vals, ai_labels, #event_count, #track, #ai_strength,
// #locker, track_movie, fader, last_eve, name11, circle_list, player, name8, name9, name10, name12, name13, event, track.
// Memory it takes, bytes: "myo_eve_label" 33, "myo_eve_list" 28, "myo_contest_label" 64, "myo_contest_list" 28, "button_list" 28, "contest_labels"
// 512, "eve_label" 80, "contest_labels" 2048, "track_button_list" 28, "event_button_list" 28, "ai_button_list" 28.
// State: 0x4A8580, 0x4A84E0, 0x4A84E8, 0x4A84D8, 0x4A8500, 0x3D810C, 0x4A84F8, 0x4A8504, 0x4A8508, 0x4A850C.
// Called by: menu_movies, menu_settings, menu_main, menu_cars.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"
#include "layout/page.h"

extern "C" {
void f_0010AAC0(void), f_0010AFA0(void), f_001111E8(void), f_00119290(void), f_00119428(void), f_00119488(void), f_0011C278(void);
void f_001252F0(void), f_001253B0(void), f_00125448(void), f_00125468(void), f_001254C8(void), f_00125528(void), f_00125548(void);
void f_00125558(void), f_00125590(void), f_0012CC40(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void);
void f_001377C0(void), f_00137838(void), f_0013D3C8(void), f_0013D460(void), f_00270C10(void), f_00271420(void), f_00271808(void);
void f_00271878(void), f_00273790(void), f_00273890(void), f_00273988(void), f_00274E80(void), f_00274F20(void), f_00274FC8(void);
void f_002750A0(void), f_00279648(void), f_0028D6E8(void), f_00294D40(void), f_00297298(void), f_002979A8(void), f_0029C778(void);
void f_0029C968(void), f_0029CA40(void), f_0029DC50(void), f_0029DD80(void), f_002A0B00(void), f_002A0B10(void), f_002A0B20(void);
void f_002A0B38(void), f_002A1BB8(void), f_002B9958(void), f_002C6190(void), f_002C6500(void), f_002C6878(void), f_002C6BE8(void);
void f_002C71B0(void), f_002C8F38(void), f_002C8FF8(void), f_002C9188(void), f_002C9358(void), f_002C96C8(void), f_002E0098(void);
void f_002E06A0(void), f_002E0AF8(void), f_00331E48(void), f_00335288(void), f_0034DB70(void), f_0034DFE0(void), f_0034F710(void);
void f_0034F760(void), f_0034F888(void), f_0034F928(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void), f_003A778C(void);
void f_003A7C70(void);
}

using namespace decomp_lang;

// MenuDoOwnEveTrack
static void decomp_002C6190(void) {
    Frame frame(0x280);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v14;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v30;
    int32_t v34;
    int32_t v51;
    int32_t v59;
    int32_t v70;
    int32_t v81;
    uint64_t v87;
    int32_t v88;
    int32_t v102;
    int32_t v108;
    int32_t v112;
    int32_t v119;
    int32_t v120;
    int32_t v121;
    int32_t v125;
    int32_t v129;
    int32_t v133;
    int32_t v137;
    int32_t v141;
    int32_t v145;
    int32_t v149;
    int32_t v155;
    int32_t v157;
    i = 0;
    i32(frame.sp + 0x1D0) = self;
    v14 = call(f_00125548, 0x2C61C8);
    if (v14 <= 0) {
        i32(frame.sp + 0x1D4) = frame.sp + 0x190;
        v20 = frame.sp + 0xA0;
        i32(frame.sp + 0x1D8) = frame.sp + 0x1B0;
        v21 = frame.sp + 0x140;
        v22 = frame.sp + 0x154;
        v23 = frame.sp + 0x168;
    } else {
        i32(frame.sp + 0x1D4) = frame.sp + 0x190;
        v20 = frame.sp + 0xA0;
        i32(frame.sp + 0x1D8) = frame.sp + 0x1B0;
        v21 = frame.sp + 0x140;
        v22 = frame.sp + 0x154;
        v23 = frame.sp + 0x168;
        v24 = i;
        for (;;) {
            v25 = i * 4;
            v26 = call(f_00125528, 0x2C6200, v24);
            v30 = frame.sp + v25;
            v34 = call(f_0012E7D0, 0x2C6218, 0x21, 0x41A518 /* "myo_eve_label" */);
            i32(v30) = v34;
            call(f_003A7C70, 0x2C622C, v34, v26 + 8, 0x20);
            i8(i32(v30) + 0x20) = 0;
            i32(v20 + v25) = i;
            ++i;
            if (i >= v14) break;
            v24 = i;
        }
    }
    v51 = call(f_0012E870, 0x2C6284, 0x1C, 0x41A528 /* "myo_eve_list" */);
    v59 = call(f_00274E80, 0x2C629C, v51, frame.sp, v20, v14, 0);
    menu_state::own_eve_track() = v59;
    call(f_002750A0, 0x2C62B0, v59, 0);
    v70 = menu_state::own_eve_track();
    i32(v21 + 4) = 0xE;
    i32(v21 + 0xC) = 0;
    i32(v21 + 0x10) = 0;
    i32(v22 + 4) = 6;
    i32(v21 + 8) = v70;
    i32(v22 + 0xC) = -1;
    i32(v22 + 8) = 0;
    i32(v22 + 0x10) = 0x1B;
    i32(frame.sp + 0x140) = 0x41A538 /* "tracks" */;
    v81 = i32(frame.sp + 0x1D8);
    i32(v23 + 4) = 8;
    i32(frame.sp + 0x168) = 0x41A4E8;
    i32(v23 + 8) = 0x29FB78;
    i32(v23 + 0xC) = 2;
    i32(v23 + 0x10) = 0;
    i32(frame.sp + 0x154) = 0x41A4E8;
    v87 = u64(0x4A84E0);
    v88 = i32(0x4A84E8);
    u64(frame.sp + 0x17C) = u64(0x4A84D8);
    u64(frame.sp + 0x184) = v87;
    i32(frame.sp + 0x18C) = v88;
    call(f_003A5FD0, 0x2C6364, v81, 0, 0x14);
    i32(frame.sp + 0x1B4) = v21;
    i32(frame.sp + 0x1B0) = 0x41A540 /* "chtrack.lyt" */;
    u64(frame.sp + 0x190) = u64(frame.sp + 0x1B0);
    u64(frame.sp + 0x198) = u64(frame.sp + 0x1B8);
    i32(frame.sp + 0x1A0) = i32(frame.sp + 0x1C0);
    v102 = call(f_00270C10, 0x2C63B0, i32(frame.sp + 0x1D4), -999, -999, 3);
    v108 = call(f_00274FC8, 0x2C63C0, menu_state::own_eve_track());
    v112 = menu_state::own_eve_track();
    if (v112 != 0) call(f_00274F20, 0x2C63D8, v112, 3);
    if (v14 > 0) {
        v119 = frame.sp;
        v120 = (0 - v14) & 3;
        v121 = v14;
        if (v120 != 0) {
            if (v120 < 3) {
                v125 = i32(frame.sp);
                if (v120 < 2) {
                    v121 = v14 - 1;
                    if (v125 != 0) call(f_0012DC38, 0x2C6414, v125);
                    v119 = frame.sp + 4;
                }
                v129 = i32(v119);
                v119 += 4;
                if (v129 != 0) call(f_0012DC38, 0x2C642C, v129);
                --v121;
            }
            v133 = i32(v119);
            --v121;
            if (v133 != 0) call(f_0012DC38, 0x2C6444, v133);
            v119 += 4;
            if (v121 == 0) goto L2C64A8;
        }
        for (;;) {
            v137 = i32(v119);
            if (v137 == 0) {
                v141 = i32(v119 + 4);
            } else {
                call(f_0012DC38, 0x2C6464, v137);
                v141 = i32(v119 + 4);
            }
            if (v141 == 0) {
                v145 = i32(v119 + 8);
            } else {
                call(f_0012DC38, 0x2C6478, v141);
                v145 = i32(v119 + 8);
            }
            if (v145 == 0) {
                v149 = i32(v119 + 0xC);
            } else {
                call(f_0012DC38, 0x2C648C, v145);
                v149 = i32(v119 + 0xC);
            }
            v121 -= 4;
            if (v149 != 0) call(f_0012DC38, 0x2C64A0, v149);
            v119 += 0x10;
            if (v121 == 0) break;
        }
    }
L2C64A8:
    v155 = 0;
    if (v102 != -1) {
        v157 = call(f_00125528, 0x2C64BC, v108);
        v155 = 1;
        i32(i32(frame.sp + 0x1D0)) = i32(v157);
    }
    return ret(v155);
}
DECOMP_PORT(002C6190, 0)

// MenuDoOwnEveAdd
static void decomp_002C6500(void) {
    Frame frame(0x280);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v16;
    int32_t v23;
    int32_t v24;
    int32_t v25;
    int32_t v28;
    int32_t v30;
    int32_t v34;
    int32_t v38;
    int32_t v41;
    int32_t v42;
    int32_t v61;
    int32_t v69;
    int32_t v80;
    int32_t v93;
    int32_t v94;
    uint64_t v98;
    int32_t v99;
    int32_t v113;
    int32_t v119;
    int32_t v123;
    int32_t v130;
    int32_t v131;
    int32_t v132;
    int32_t v136;
    int32_t v140;
    int32_t v144;
    int32_t v148;
    int32_t v152;
    int32_t v156;
    int32_t v160;
    int32_t v164;
    i = 0;
    v16 = call(f_00125448, 0x2C653C, i32(self));
    if (v16 <= 0) {
        i32(frame.sp + 0x1D4) = frame.sp + 0x168;
        i32(frame.sp + 0x1D0) = frame.sp + 0x190;
        v23 = frame.sp + 0xA0;
        i32(frame.sp + 0x1D8) = frame.sp + 0x1B0;
        v24 = frame.sp + 0x140;
        v25 = frame.sp + 0x154;
    } else {
        i32(frame.sp + 0x1D4) = frame.sp + 0x168;
        i32(frame.sp + 0x1D0) = frame.sp + 0x190;
        v23 = frame.sp + 0xA0;
        i32(frame.sp + 0x1D8) = frame.sp + 0x1B0;
        v24 = frame.sp + 0x140;
        v25 = frame.sp + 0x154;
        for (;;) {
            v28 = i * 4;
            v30 = call(f_001253B0, 0x2C6578, i32(self), i);
            ++i;
            v34 = frame.sp + v28;
            v38 = call(f_0012E7D0, 0x2C6594, 0x40, 0x41A550 /* "myo_contest_label" */);
            v41 = i32(v30 + 8);
            i32(v34) = v38;
            v42 = call(f_0010AFA0, 0x2C65A0, v41);
            call(f_003A7C70, 0x2C65B0, i32(v34), v42, 0x40);
            i8(i32(v34) + 0x40) = 0;
            i32(v23 + v28) = i32(v30);
            if (i >= v16) break;
        }
    }
    v61 = call(f_0012E870, 0x2C6608, 0x1C, 0x41A568 /* "myo_contest_list" */);
    v69 = call(f_00274E80, 0x2C6620, v61, frame.sp, v23, v16, 0);
    menu_state::own_eve_track() = v69;
    call(f_002750A0, 0x2C6634, v69, 0);
    v80 = menu_state::own_eve_track();
    i32(v24 + 4) = 0xE;
    i32(v24 + 0xC) = 0;
    i32(v24 + 0x10) = 0;
    i32(v24 + 8) = v80;
    i32(v25 + 0x10) = 0x1B;
    i32(v25 + 4) = 6;
    i32(v25 + 0xC) = -1;
    i32(v25 + 8) = 0;
    i32(frame.sp + 0x140) = 0x41A580 /* "events" */;
    v93 = i32(frame.sp + 0x1D4);
    v94 = i32(frame.sp + 0x1D8);
    i32(v93 + 4) = 8;
    i32(frame.sp + 0x168) = 0x41A4E8;
    i32(v93 + 0xC) = 2;
    i32(v93 + 8) = 0x29FB78;
    i32(v93 + 0x10) = 0;
    i32(frame.sp + 0x154) = 0x41A4E8;
    v98 = u64(0x4A84E0);
    v99 = i32(0x4A84E8);
    u64(frame.sp + 0x17C) = u64(0x4A84D8);
    u64(frame.sp + 0x184) = v98;
    i32(frame.sp + 0x18C) = v99;
    call(f_003A5FD0, 0x2C66EC, v94, 0, 0x14);
    i32(frame.sp + 0x1B4) = v24;
    i32(frame.sp + 0x1B0) = 0x41A588 /* "addevent.lyt" */;
    u64(frame.sp + 0x190) = u64(frame.sp + 0x1B0);
    u64(frame.sp + 0x198) = u64(frame.sp + 0x1B8);
    i32(frame.sp + 0x1A0) = i32(frame.sp + 0x1C0);
    v113 = call(f_00270C10, 0x2C6738, i32(frame.sp + 0x1D0), -999, -999, 3);
    v119 = call(f_00274FC8, 0x2C6748, menu_state::own_eve_track());
    v123 = menu_state::own_eve_track();
    if (v123 != 0) call(f_00274F20, 0x2C6760, v123, 3);
    if (v16 > 0) {
        v130 = frame.sp;
        v131 = (0 - v16) & 3;
        v132 = v16;
        if (v131 != 0) {
            if (v131 < 3) {
                v136 = i32(frame.sp);
                if (v131 < 2) {
                    v132 = v16 - 1;
                    if (v136 != 0) call(f_0012DC38, 0x2C679C, v136);
                    v130 = frame.sp + 4;
                }
                v140 = i32(v130);
                v130 += 4;
                if (v140 != 0) call(f_0012DC38, 0x2C67B4, v140);
                --v132;
            }
            v144 = i32(v130);
            --v132;
            if (v144 != 0) call(f_0012DC38, 0x2C67CC, v144);
            v130 += 4;
            if (v132 == 0) goto L2C6830;
        }
        for (;;) {
            v148 = i32(v130);
            if (v148 == 0) {
                v152 = i32(v130 + 4);
            } else {
                call(f_0012DC38, 0x2C67EC, v148);
                v152 = i32(v130 + 4);
            }
            if (v152 == 0) {
                v156 = i32(v130 + 8);
            } else {
                call(f_0012DC38, 0x2C6800, v152);
                v156 = i32(v130 + 8);
            }
            if (v156 == 0) {
                v160 = i32(v130 + 0xC);
            } else {
                call(f_0012DC38, 0x2C6814, v156);
                v160 = i32(v130 + 0xC);
            }
            v132 -= 4;
            if (v160 != 0) call(f_0012DC38, 0x2C6828, v160);
            v130 += 0x10;
            if (v132 == 0) break;
        }
    }
L2C6830:
    v164 = -1;
    if (v113 != -1) v164 = call(f_00125468, 0x2C6844, v119);
    return ret(v164);
}
DECOMP_PORT(002C6500, kDiffNoResult)

// MenuDoOwnEveRemove
static void decomp_002C6878(void) {
    Frame frame(0x280);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    int32_t v14;
    int32_t i;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v24;
    int32_t v26;
    int32_t v30;
    int32_t v34;
    int32_t v37;
    int32_t v38;
    int32_t v57;
    int32_t v65;
    int32_t v76;
    int32_t v89;
    int32_t v90;
    uint64_t v94;
    int32_t v95;
    int32_t v109;
    int32_t v115;
    int32_t v119;
    int32_t v126;
    int32_t v127;
    int32_t v128;
    int32_t v132;
    int32_t v136;
    int32_t v140;
    int32_t v144;
    int32_t v148;
    int32_t v152;
    int32_t v156;
    int32_t v160;
    v14 = i32(self + 0x70);
    i = 0;
    if (v14 <= 0) {
        i32(frame.sp + 0x1D4) = frame.sp + 0x168;
        i32(frame.sp + 0x1D0) = frame.sp + 0x190;
        v19 = frame.sp + 0xA0;
        i32(frame.sp + 0x1D8) = frame.sp + 0x1B0;
        v20 = frame.sp + 0x140;
        v21 = frame.sp + 0x154;
    } else {
        i32(frame.sp + 0x1D4) = frame.sp + 0x168;
        i32(frame.sp + 0x1D0) = frame.sp + 0x190;
        v19 = frame.sp + 0xA0;
        i32(frame.sp + 0x1D8) = frame.sp + 0x1B0;
        v20 = frame.sp + 0x140;
        v21 = frame.sp + 0x154;
        for (;;) {
            v24 = i * 4;
            v26 = call(f_001252F0, 0x2C68E8, i32(self), i, kKeep, d);
            ++i;
            v30 = frame.sp + v24;
            v34 = call(f_0012E7D0, 0x2C6904, 0x40, 0x41A550 /* "myo_contest_label" */);
            v37 = i32(v26 + 8);
            i32(v30) = v34;
            v38 = call(f_0010AFA0, 0x2C6910, v37);
            call(f_003A7C70, 0x2C6920, i32(v30), v38, 0x40);
            i8(i32(v30) + 0x40) = 0;
            i32(v19 + v24) = i32(v26);
            if (i >= v14) break;
        }
    }
    v57 = call(f_0012E870, 0x2C6978, 0x1C, 0x41A568 /* "myo_contest_list" */);
    v65 = call(f_00274E80, 0x2C6990, v57, frame.sp, v19, v14, 0);
    menu_state::own_eve_track() = v65;
    call(f_002750A0, 0x2C69A4, v65, 0);
    v76 = menu_state::own_eve_track();
    i32(v20 + 4) = 0xE;
    i32(v20 + 0xC) = 0;
    i32(v20 + 0x10) = 0;
    i32(v20 + 8) = v76;
    i32(v21 + 0x10) = 0x1B;
    i32(v21 + 4) = 6;
    i32(v21 + 0xC) = -1;
    i32(v21 + 8) = 0;
    i32(frame.sp + 0x140) = 0x41A580 /* "events" */;
    v89 = i32(frame.sp + 0x1D4);
    v90 = i32(frame.sp + 0x1D8);
    i32(v89 + 4) = 8;
    i32(frame.sp + 0x168) = 0x41A4E8;
    i32(v89 + 0xC) = 2;
    i32(v89 + 8) = 0x29FB78;
    i32(v89 + 0x10) = 0;
    i32(frame.sp + 0x154) = 0x41A4E8;
    v94 = u64(0x4A84E0);
    v95 = i32(0x4A84E8);
    u64(frame.sp + 0x17C) = u64(0x4A84D8);
    u64(frame.sp + 0x184) = v94;
    i32(frame.sp + 0x18C) = v95;
    call(f_003A5FD0, 0x2C6A5C, v90, 0, 0x14);
    i32(frame.sp + 0x1B4) = v20;
    i32(frame.sp + 0x1B0) = 0x41A598 /* "remevent.lyt" */;
    u64(frame.sp + 0x190) = u64(frame.sp + 0x1B0);
    u64(frame.sp + 0x198) = u64(frame.sp + 0x1B8);
    i32(frame.sp + 0x1A0) = i32(frame.sp + 0x1C0);
    v109 = call(f_00270C10, 0x2C6AA8, i32(frame.sp + 0x1D0), -999, -999, 3);
    v115 = call(f_00274FC8, 0x2C6AB8, menu_state::own_eve_track());
    v119 = menu_state::own_eve_track();
    if (v119 != 0) call(f_00274F20, 0x2C6AD0, v119, 3);
    if (v14 > 0) {
        v126 = frame.sp;
        v127 = (0 - v14) & 3;
        v128 = v14;
        if (v127 != 0) {
            if (v127 < 3) {
                v132 = i32(frame.sp);
                if (v127 < 2) {
                    v128 = v14 - 1;
                    if (v132 != 0) call(f_0012DC38, 0x2C6B0C, v132);
                    v126 = frame.sp + 4;
                }
                v136 = i32(v126);
                v126 += 4;
                if (v136 != 0) call(f_0012DC38, 0x2C6B24, v136);
                --v128;
            }
            v140 = i32(v126);
            --v128;
            if (v140 != 0) call(f_0012DC38, 0x2C6B3C, v140);
            v126 += 4;
            if (v128 == 0) goto L2C6BA0;
        }
        for (;;) {
            v144 = i32(v126);
            if (v144 == 0) {
                v148 = i32(v126 + 4);
            } else {
                call(f_0012DC38, 0x2C6B5C, v144);
                v148 = i32(v126 + 4);
            }
            if (v148 == 0) {
                v152 = i32(v126 + 8);
            } else {
                call(f_0012DC38, 0x2C6B70, v148);
                v152 = i32(v126 + 8);
            }
            if (v152 == 0) {
                v156 = i32(v126 + 0xC);
            } else {
                call(f_0012DC38, 0x2C6B84, v152);
                v156 = i32(v126 + 0xC);
            }
            v128 -= 4;
            if (v156 != 0) call(f_0012DC38, 0x2C6B98, v156);
            v126 += 0x10;
            if (v128 == 0) break;
        }
    }
L2C6BA0:
    v160 = -1;
    if (v109 != -1) v160 = call(f_001254C8, 0x2C6BB4, v115);
    return ret(v160);
}
DECOMP_PORT(002C6878, kDiffNoResult)

// MenuDoOwnEve
static void decomp_002C6BE8(void) {
    Frame frame(0x240);
    const int32_t self = arg(0);
    int32_t v19;
    int32_t v23;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    int32_t v52;
    int32_t v58;
    int32_t v61;
    int32_t v62;
    int32_t v63;
    int32_t v65;
    int32_t v70;
    int32_t v78;
    int32_t v90;
    int32_t v100;
    int32_t v101;
    int32_t i;
    int32_t v118;
    int32_t v122;
    int32_t v126;
    int32_t v128;
    int32_t v142;
    int32_t v146;
    int32_t v148;
    int32_t v149;
    int32_t v152;
    int32_t v153;
    int32_t v154;
    int32_t v156;
    int32_t v157;
    int32_t v159;
    int32_t v160;
    int32_t v174;
    int32_t v175;
    int32_t v176;
    int32_t v177;
    int32_t v178;
    int32_t v180;
    int32_t v181;
    int32_t v182;
    int32_t v185;
    uint64_t v200;
    int32_t v201;
    int32_t v217;
    int32_t v223;
    int32_t v227;
    int32_t v234;
    int32_t v243;
    if (call(f_002C6190, 0x2C6C1C, self) != 0) {
        v23 = call(f_00125558, 0x2C6C3C, i32(self));
        i32(frame.sp + 0x180) = frame.sp + 0x10;
        i32(frame.sp + 0x184) = frame.sp + 0x20;
        i32(frame.sp + 0x190) = frame.sp + 0x44;
        i32(frame.sp + 0x164) = frame.sp + 0x58;
        i32(frame.sp + 0x168) = frame.sp + 0x6C;
        i32(frame.sp + 0x16C) = frame.sp + 0x80;
        i32(frame.sp + 0x174) = frame.sp + 0x94;
        i32(frame.sp + 0x17C) = frame.sp + 0xA8;
        i32(frame.sp + 0x188) = frame.sp + 0xBC;
        i32(frame.sp + 0x18C) = frame.sp + 0xD0;
        i32(frame.sp + 0x194) = frame.sp + 0xE4;
        i32(frame.sp + 0x170) = frame.sp + 0x120;
        i32(frame.sp + 0x178) = frame.sp + 0x140;
        i32(frame.sp + 0x160) = 0;
        for (;;) {
            v47 = i32(0x41A5E0);
            u64(frame.sp) = u64(0x41A5D8);
            i32(frame.sp + 8) = v47;
            v48 = i32(v23 + 0x70);
            v49 = 0;
            if (v48 > 0) {
                i32(frame.sp + 0x20) = 1;
                i32(frame.sp + 0x10) = i32(frame.sp + 4);
                v52 = i32(frame.sp);
                v49 = 2;
                i32(i32(frame.sp + 0x184) + 4) = 0;
                v48 = i32(v23 + 0x70);
                i32(i32(frame.sp + 0x180) + 4) = v52;
            }
            if (v48 < 8) {
                v58 = call(f_00125448, 0x2C6D2C, i32(v23));
                v61 = i32(frame.sp + 0x184);
                if (v58 != 0) {
                    v62 = v49 * 4;
                    v63 = i32(frame.sp + 0x180);
                    v65 = i32(frame.sp + 8);
                    i32(v61 + v62) = 2;
                    i32(v63 + v62) = v65;
                    ++v49;
                }
            }
            v70 = call(f_0012E870, 0x2C6D68, 0x1C, 0x41A5E8 /* "button_list" */);
            v78 = call(f_00274E80, 0x2C6D80, v70, i32(frame.sp + 0x180), i32(frame.sp + 0x184), v49, 0);
            menu_state::own_eve_track() = v78;
            call(f_002750A0, 0x2C6D94, v78, 0);
            v90 = call(f_0012E7D0, 0x2C6DA4, 0x200, 0x41A5F8 /* "contest_labels" */);
            i32(0x4A8500) = v90;
            call(f_003A5FD0, 0x2C6DBC, v90, 0, 0x200);
            v100 = i32(v23 + 0x70);
            v101 = i32(0x4A8500);
            i32(0x4A8504) = v101 + 0x40;
            i32(0x4A8508) = v101 + 0x80;
            i32(0x4A850C) = v101 + 0xC0;
            i32(0x4A8510) = v101 + 0x100;
            i32(0x4A8514) = v101 + 0x140;
            i32(0x4A8518) = v101 + 0x180;
            i32(0x4A851C) = v101 + 0x1C0;
            i = 0;
            for (;;) {
                v118 = i * 4;
                if (i >= v100) {
                    i8(i32(v118 + 0x4A8500)) = 0;
                } else {
                    v122 = call(f_001252F0, 0x2C6E30, i32(v23), i);
                    v126 = i * 4;
                    v128 = call(f_0010AFA0, 0x2C6E40, i32(v122 + 8));
                    call(f_003A7C70, 0x2C6E50, i32(v126 + 0x4A8500), v128, 0x40);
                    i8(i32(v126 + 0x4A8500) + 0x3F) = 0;
                }
                ++i;
                if (i >= 8) {
                    i32(frame.sp + 0x34) = 3;
                    v142 = i32(0x4A8500);
                    i32(frame.sp + 0x3C) = 0x40;
                    i32(frame.sp + 0x40) = 0;
                    i32(frame.sp + 0x38) = v142;
                    v146 = i32(0x4A8504);
                    v148 = i32(frame.sp + 0x178);
                    i32(i32(frame.sp + 0x190) + 4) = 3;
                    v149 = i32(0x4A8508);
                    i32(i32(frame.sp + 0x190) + 0xC) = 0x40;
                    v152 = i32(frame.sp + 0x190);
                    i32(v152 + 0x10) = 0;
                    i32(v152 + 8) = v146;
                    v153 = i32(frame.sp + 0x164);
                    i32(v153 + 4) = 3;
                    i32(v153 + 0xC) = 0x40;
                    i32(v153 + 0x10) = 0;
                    v154 = i32(0x4A850C);
                    i32(i32(frame.sp + 0x164) + 8) = v149;
                    v156 = i32(frame.sp + 0x168);
                    i32(v156 + 4) = 3;
                    i32(v156 + 0xC) = 0x40;
                    i32(v156 + 0x10) = 0;
                    v157 = i32(0x4A8510);
                    i32(i32(frame.sp + 0x168) + 8) = v154;
                    v159 = i32(frame.sp + 0x16C);
                    i32(v159 + 4) = 3;
                    i32(v159 + 0xC) = 0x40;
                    i32(v159 + 0x10) = 0;
                    v160 = i32(0x4A8514);
                    i32(i32(frame.sp + 0x16C) + 8) = v157;
                    i32(frame.sp + 0x30) = 0x41A608 /* "name0" */;
                    i32(frame.sp + 0x44) = 0x41A610 /* "name1" */;
                    i32(frame.sp + 0x58) = 0x41A618 /* "name2" */;
                    i32(frame.sp + 0x6C) = 0x41A620 /* "name3" */;
                    i32(frame.sp + 0x80) = 0x41A628 /* "name4" */;
                    v174 = i32(frame.sp + 0x174);
                    i32(frame.sp + 0x94) = 0x41A630 /* "name5" */;
                    i32(v174 + 4) = 3;
                    i32(v174 + 8) = v160;
                    v175 = i32(frame.sp + 0x174);
                    v176 = i32(0x4A8518);
                    i32(v175 + 0xC) = 0x40;
                    i32(v175 + 0x10) = 0;
                    v177 = i32(0x4A851C);
                    v178 = i32(frame.sp + 0x17C);
                    i32(v178 + 4) = 3;
                    i32(v178 + 0xC) = 0x40;
                    i32(v178 + 0x10) = 0;
                    i32(v178 + 8) = v176;
                    v180 = menu_state::own_eve_track();
                    v181 = i32(frame.sp + 0x188);
                    i32(v181 + 4) = 3;
                    i32(v181 + 0xC) = 0x40;
                    i32(v181 + 0x10) = 0;
                    i32(v181 + 8) = v177;
                    v182 = i32(frame.sp + 0x18C);
                    i32(v182 + 0xC) = 0;
                    i32(v182 + 0x10) = 0;
                    i32(v182 + 8) = v180;
                    i32(v182 + 4) = 0xE;
                    v185 = i32(frame.sp + 0x194);
                    i32(v185 + 4) = 6;
                    i32(v185 + 0xC) = -1;
                    i32(v185 + 0x10) = 0x1B;
                    i32(v185 + 8) = 0;
                    i32(frame.sp + 0xFC) = 8;
                    i32(frame.sp + 0xA8) = 0x41A638 /* "name6" */;
                    i32(frame.sp + 0xBC) = 0x41A640 /* "name7" */;
                    i32(frame.sp + 0xD0) = 0x41A648 /* "buttons" */;
                    i32(frame.sp + 0xE4) = 0x41A4E8;
                    i32(frame.sp + 0xF8) = 0x41A4E8;
                    i32(frame.sp + 0x100) = 0x29FB78;
                    i32(frame.sp + 0x104) = 2;
                    i32(frame.sp + 0x108) = 0;
                    v200 = u64(0x4A84E0);
                    v201 = i32(0x4A84E8);
                    u64(frame.sp + 0x10C) = u64(0x4A84D8);
                    u64(frame.sp + 0x114) = v200;
                    i32(frame.sp + 0x11C) = v201;
                    call(f_003A5FD0, 0x2C706C, v148, 0, 0x14);
                    i32(frame.sp + 0x140) = 0x41A650 /* "myoeve.lyt" */;
                    i32(frame.sp + 0x148) = 0x2C8DB0;
                    i32(frame.sp + 0x144) = frame.sp + 0x30;
                    u64(frame.sp + 0x120) = u64(frame.sp + 0x140);
                    u64(frame.sp + 0x128) = u64(frame.sp + 0x148);
                    i32(frame.sp + 0x130) = i32(frame.sp + 0x150);
                    v217 = call(f_00270C10, 0x2C70C4, i32(frame.sp + 0x170), -999, -999, 3);
                    v223 = call(f_00274FC8, 0x2C70D4, menu_state::own_eve_track());
                    v227 = menu_state::own_eve_track();
                    if (v227 != 0) call(f_00274F20, 0x2C70EC, v227, 3);
                    v234 = i32(0x4A8500);
                    if (v234 != 0) call(f_0012DC38, 0x2C7104, v234);
                    if (v217 != -1) {
                        if (v223 != 1) {
                            if (v223 >= 2) {
                                v243 = i32(frame.sp + 0x160);
                                if (v223 != 2) goto L2C7170;
                                call(f_002C6500, 0x2C714C, v23);
                                v243 = i32(frame.sp + 0x160);
                                goto L2C7170;
                            }
                            v243 = i32(frame.sp + 0x160);
                            if (v223 != 0) goto L2C7170;
                            call(f_002C6878, 0x2C715C, v23, kKeep, kKeep, -1);
                            v243 = i32(frame.sp + 0x160);
                            goto L2C7170;
                        }
                        i32(frame.sp + 0x160) = 1;
                    } else {
                        i32(frame.sp + 0x160) = 1;
                    }
                    v243 = i32(frame.sp + 0x160);
L2C7170:
                    if (v243 == 0) break;
                    v19 = ~v217 != 0;
                    return ret(v19);
                }
                v100 = i32(v23 + 0x70);
            }
        }
    } else {
        v19 = 0;
    }
    return ret(v19);
}
DECOMP_PORT(002C6BE8, 0)

// EveListFill
static void decomp_002C71B0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v12;
    int32_t v14;
    int32_t v16;
    int32_t v80;
    int32_t v24;
    int32_t v91;
    int32_t v29;
    int32_t v47;
    int32_t v48;
    int32_t v52;
    int32_t v59;
    v10 = 0;
    v12 = b;
    v14 = self;
    v16 = 0;
    for (;;) {
        v24 = v16;
        if (v16 >= call(f_00125590, 0x2C72BC)) {
            v29 = v10 * 4;
            if (call(f_00125548, 0x2C72D0) > 0) {
                i32(v29 + self) = i32(0x3D8108);
                ++v10;
                i32(v29 + b) = 0x3E8;
            }
            return ret(v10);
        }
        v47 = 0;
        v48 = call(f_00125558, 0x2C7200, v24);
        v52 = i32(v48 + 0x80);
        v59 = call_at(i32(i32(v52) + 0x18), 0x2C7220, v52, 0x41A660 /* "hidden" */, 0);
        if (v59 != 0) {
            if (call(f_003A72D8, 0x2C7238, v59, 0x41A668 /* "yes" */) != 0) {
                if (call(f_003A72D8, 0x2C7254, v59, 0x41A670 /* "until_career_done" */) == 0) {
                    call(f_002E06A0, 0x2C7264);
                    v80 = call(f_002E0AF8, 0x2C726C);
                    call(f_002E0098, 0x2C7274);
                    v47 = v80 ^ 1;
                }
                if (v47 == 0) goto L2C7280;
            }
            ++v16;
            continue;
        }
L2C7280:
        ++v10;
        v91 = call(f_0012E7D0, 0x2C7294, 0x50, 0x41A688 /* "eve_label" */);
        i32(v14) = v91;
        v14 += 4;
        call(f_003A778C, 0x2C72A8, v91, v48 + 0x28);
        i32(v12) = v16;
        v12 += 4;
        ++v16;
    }
}
DECOMP_PORT(002C71B0, 0)

// EveMenuRestoreIndex
static void decomp_002C7330(void) {
    return tail(f_00271808, i32(0x3D8114));
}
DECOMP_PORT(002C7330, 0)

// SinglePlayerTrackSelectUpdate
static void decomp_002C7340(void) {
    Frame frame(0x490);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v80;
    int32_t v81;
    int32_t v82;
    int32_t v290;
    int32_t v388;
    i32(frame.sp + 0x3A0) = self;
    i32(frame.sp + 0x3A4) = b;
    i32(frame.sp + 0x3A8) = c;
    i32(frame.sp + 0x14) = 0x41A9B0;
    i32(0x3D7BB0) = 0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    int32_t v21 = call(f_0029C778, 0x2C73A8, 0x41A698 /* "biglock.art" */);
    i32(i32(frame.sp + 0x3A0)) = -1;
    int32_t v28 = i32(frame.sp + 0x3A4);
    i32(0x3D810C) = frame.sp;
    i32(v28) = 5;
    i32(frame.sp + 0x1C) = v21;
    i32(i32(frame.sp + 0x3A8) + 0x28) = 1;
    call(f_00137838, 0x2C73EC, 0, 0x41A728 /* "last_mp_eve" */, i32(frame.sp + 0x3A0));
    i32(frame.sp + 0x1D8) = 0x41A9B0;
    i32(frame.sp + 0x20) = 0x41A998;
    int32_t v42 = i32(i32(frame.sp + 0x3A0));
    i32(frame.sp + 0x1D4) = 0;
    i32(frame.sp + 0x1DC) = 0;
    i32(frame.sp + 0x1E0) = 0;
    i32(frame.sp + 0x1E0) = call(f_0029C778, 0x2C7418, 0x41A698 /* "biglock.art" */);
    int32_t v48 = call(f_002C71B0, 0x2C7428, frame.sp + 0x24, frame.sp + 0xC8);
    int32_t v54 = 0 < v42 ? v42 : 0;
    i32(frame.sp + 0x16C) = v48;
    i32(frame.sp + 0x170) = v54 >= v48 - 1 ? v48 - 1 : v54;
    if (v42 >= 0) {
        i32(frame.sp + 0x3DC) = frame.sp + 0x1F0;
        i32(frame.sp + 0x3E8) = frame.sp + 0x210;
        i32(frame.sp + 0x3C8) = i32(frame.sp + 0x3A8) + 0x28;
        i32(frame.sp + 0x3B8) = frame.sp + 0x20;
        i32(frame.sp + 0x3CC) = frame.sp + 0x2C0;
        i32(frame.sp + 0x3B4) = frame.sp + 0x230;
        i32(frame.sp + 0x3D0) = frame.sp + 0x2D4;
        i32(frame.sp + 0x3D8) = frame.sp + 0x2E8;
        v77 = frame.sp + 0x200;
        i32(frame.sp + 0x3E0) = frame.sp + 0x2FC;
        v78 = frame.sp + 0x250;
        i32(frame.sp + 0x3E4) = frame.sp + 0x310;
        v79 = frame.sp + 0x270;
        i32(frame.sp + 0x3C4) = frame.sp + 0x174;
        v80 = frame.sp + 0x284;
        i32(frame.sp + 0x3EC) = frame.sp + 0x324;
        v81 = frame.sp + 0x298;
        i32(frame.sp + 0x3B0) = frame.sp + 0x338;
        v82 = frame.sp + 0x2AC;
        i32(frame.sp + 0x3BC) = frame.sp + 0x360;
        i32(frame.sp + 0x3C0) = frame.sp + 0x380;
        i32(frame.sp + 0x3D4) = frame.sp + 0xC8;
    } else {
        int32_t i = 0;
        i32(frame.sp + 0x3DC) = frame.sp + 0x1F0;
        i32(frame.sp + 0x3E8) = frame.sp + 0x210;
        i32(frame.sp + 0x3C8) = i32(frame.sp + 0x3A8) + 0x28;
        i32(frame.sp + 0x3B8) = frame.sp + 0x20;
        i32(frame.sp + 0x3CC) = frame.sp + 0x2C0;
        v77 = frame.sp + 0x200;
        v78 = frame.sp + 0x250;
        v79 = frame.sp + 0x270;
        v80 = frame.sp + 0x284;
        v81 = frame.sp + 0x298;
        v82 = frame.sp + 0x2AC;
        i32(frame.sp + 0x3B4) = frame.sp + 0x230;
        i32(frame.sp + 0x3D0) = frame.sp + 0x2D4;
        i32(frame.sp + 0x3D8) = frame.sp + 0x2E8;
        i32(frame.sp + 0x3E0) = frame.sp + 0x2FC;
        i32(frame.sp + 0x3E4) = frame.sp + 0x310;
        i32(frame.sp + 0x3C4) = frame.sp + 0x174;
        i32(frame.sp + 0x3EC) = frame.sp + 0x324;
        i32(frame.sp + 0x3B0) = frame.sp + 0x338;
        i32(frame.sp + 0x3BC) = frame.sp + 0x360;
        i32(frame.sp + 0x3C0) = frame.sp + 0x380;
        i32(frame.sp + 0x3D4) = frame.sp + 0xC8;
        for (;;) {
            int32_t v86 = i * 4;
            if (i >= i32(frame.sp + 0x16C)) break;
            if (call(f_003A72D8, 0x2C751C, 0x41A6B8 /* "Dennison" */, i32(frame.sp + v86 + 0x24)) == 0) {
                i32(frame.sp + 0x170) = i;
                break;
            }
            ++i;
        }
    }
    int32_t v117 = call_at(i32(i32(frame.sp + 0x20) + 0xC), 0x2C75E8, frame.sp + 0x20);
    call(f_003A7068, 0x2C75FC, frame.sp + 0x174, 0x41A6B0 /* "%s.%s" */, v117, 0x41A6A8);
    int32_t v132 = call_at(i32(i32(frame.sp + 0x20) + 0xC), 0x2C7610, frame.sp + 0x20);
    int32_t v136 = call(f_0012CC40, 0x2C7618, v132);
    i32(i32(0x3D810C) + 0x18) = v136 ^ 1;
    uint64_t v148 = u64(0x41A778);
    u64(frame.sp + 0x1F0) = u64(0x41A770);
    u64(frame.sp + 0x1F8) = v148;
    uint64_t v151 = u64(0x41A788);
    u64(frame.sp + 0x200) = u64(0x41A780);
    u64(frame.sp + 0x208) = v151;
    call(f_00137838, 0x2C7688, 0, 0x41A790 /* "last_mp_event_count" */, i32(frame.sp + 0x3A4));
    int32_t v158 = i32(frame.sp + 0x3E8);
    int32_t v160 = i32(i32(frame.sp + 0x3A4));
    i32(frame.sp + 0x214) = 0;
    int32_t j = 0;
    i32(v158 + 0x10) = 4;
    i32(frame.sp + 0x210) = 0x41A980;
    int32_t v163 = i32(frame.sp + 0x220);
    i32(v158 + 8) = v77;
    i32(v158 + 0xC) = i32(frame.sp + 0x3DC);
    if (v163 > 0) {
        int32_t v165 = i32(frame.sp + 0x218);
        int32_t v166 = j * 4;
        for (;;) {
            if (i32(v166 + v165) == v160) i32(frame.sp + 0x214) = j;
            ++j;
            v166 = j * 4;
            if (j >= v163) break;
        }
    }
    int32_t k = 0;
    call(f_00137838, 0x2C7708, 0, 0x41A7A8 /* "last_mp_ai_strength" */, i32(frame.sp + 0x3C8));
    int32_t v181 = i32(i32(frame.sp + 0x3A8) + 0x28);
    i32(frame.sp + 0x230) = 0x41A968;
    int32_t v183 = call(f_0010AAC0, 0x2C7720);
    int32_t v187 = v183;
    for (;;) {
        int32_t v189 = u8(v187);
        if (i8(v187) == 0) {
            i32(frame.sp + 0x23C) = k;
            i32(frame.sp + 0x234) = call(f_0012E7D0, 0x2C7778, k * 4, 0x41A6C8 /* "ai_vals" */);
            int32_t v200 = call(f_0012E7D0, 0x2C7790, i32(frame.sp + 0x23C) * 4, 0x41A6D0 /* "ai_labels" */);
            int32_t v204 = v183;
            int32_t v206 = 0;
            i32(frame.sp + 0x238) = v200;
            if (i32(frame.sp + 0x23C) > 0) {
                int32_t v207 = i32(frame.sp + 0x234);
                for (;;) {
                    int32_t v209 = v206 * 4;
                    i32(v209 + v200) = v204;
                    i32(v209 + v207) = v206;
                    int32_t v213 = i32(frame.sp + 0x23C);
                    if (i8(v204) == 0) {
                        ++v206;
                    } else {
                        int32_t v214 = v206 + 1;
                        for (;;) {
                            ++v204;
                            if (i8(v204) == 0) {
                                v206 = v214;
                                break;
                            }
                        }
                    }
                    ++v204;
                    if (v206 >= v213) break;
                }
            }
            if (v181 >= 0 && v181 < k) {
                i32(frame.sp + 0x240) = v181;
            } else {
                i32(frame.sp + 0x240) = 0;
            }
            int32_t v220 = call(f_0013D460, 0x2C782C);
            i32(frame.sp + 0x3AC) = -1;
            i32(v79 + 4) = 8;
            i32(v79 + 0xC) = 0;
            i32(v79 + 0x10) = 0;
            i32(v79 + 8) = 0x2C7330;
            i32(v80 + 4) = 8;
            i32(v80 + 0xC) = 1;
            i32(v80 + 0x10) = 0;
            i32(v81 + 4) = 0x10;
            i32(v81 + 0x10) = 0;
            i32(v80 + 8) = 0x2C8E40;
            int32_t v240 = i32(frame.sp + 0x3B8);
            i32(v81 + 8) = 0;
            i32(v81 + 0xC) = v240;
            i32(v82 + 4) = 0x10;
            i32(v82 + 0x10) = 0;
            int32_t v248 = i32(frame.sp + 0x3E8);
            i32(v82 + 8) = 0;
            i32(v82 + 0xC) = v248;
            int32_t v254 = i32(frame.sp + 0x3CC);
            i32(v254 + 0x10) = 0;
            i32(v254 + 4) = 0x10;
            int32_t v257 = i32(frame.sp + 0x3B4);
            i32(v254 + 8) = 0;
            i32(v254 + 0xC) = v257;
            i32(frame.sp + 0x264) = 0x414148;
            i32(frame.sp + 0x2AC) = 0x41A7C8 /* "#event_count" */;
            i32(frame.sp + 0x298) = 0x41A7C0 /* "#track" */;
            i32(frame.sp + 0x2C0) = 0x41A7D8 /* "#ai_strength" */;
            i32(frame.sp + 0x2D4) = 0x41A7E8 /* "#locker" */;
            int32_t v265 = i32(frame.sp + 0x3C0);
            i32(i32(frame.sp + 0x3D0) + 0x10) = 0;
            i32(frame.sp + 0x260) = 0;
            i32(v78 + 0x18) = 1;
            i32(frame.sp + 0x270) = 0x41A4E8;
            int32_t v268 = i32(frame.sp + 0x3D0);
            i32(frame.sp + 0x284) = 0x41A4E8;
            i32(v268 + 4) = 5;
            i32(v268 + 0xC) = 0;
            i32(v268 + 8) = frame.sp;
            int32_t v269 = i32(frame.sp + 0x3D8);
            i32(v269 + 4) = 6;
            i32(v269 + 0x10) = 0x1B;
            int32_t v270 = i32(frame.sp + 0x3AC);
            i32(v269 + 8) = 0x2C8E68;
            i32(v269 + 0xC) = v270;
            int32_t v271 = i32(frame.sp + 0x3E0);
            i32(v271 + 4) = 6;
            i32(v271 + 0xC) = -2;
            i32(v271 + 8) = 0x2C8E98;
            i32(v271 + 0x10) = 0xD;
            int32_t v272 = i32(frame.sp + 0x3E4);
            i32(v272 + 4) = 3;
            i32(v272 + 0xC) = 0x50;
            i32(v272 + 0x10) = 0;
            i32(v272 + 8) = i32(frame.sp + 0x3C4);
            int32_t v274 = i32(frame.sp + 0x3EC);
            i32(v274 + 4) = 5;
            i32(v274 + 0x10) = 0;
            i32(v274 + 0xC) = 0;
            i32(v274 + 8) = v78;
            i32(frame.sp + 0x310) = 0x41A7F0 /* "track_movie" */;
            int32_t v275 = i32(frame.sp + 0x3B0);
            i32(frame.sp + 0x324) = 0x41A800 /* "fader" */;
            i32(v275 + 4) = 8;
            i32(frame.sp + 0x338) = 0x41A4E8;
            i32(v275 + 8) = 0x29FB78;
            i32(v275 + 0xC) = 2;
            i32(v275 + 0x10) = 0;
            i32(frame.sp + 0x2E8) = 0x41A4E8;
            i32(frame.sp + 0x2FC) = 0x41A4E8;
            uint64_t v279 = u64(0x4A84E0);
            int32_t v280 = i32(0x4A84E8);
            u64(frame.sp + 0x34C) = u64(0x4A84D8);
            u64(frame.sp + 0x354) = v279;
            i32(frame.sp + 0x35C) = v280;
            call(f_003A5FD0, 0x2C7A24, v265, 0, 0x14);
            if (v220 >= 4) {
                v290 = 0x41A828 /* "track4.lyt" */;
            } else if (v220 < 2) {
                v290 = 0x41A818 /* "track1.lyt" */;
            } else {
                v290 = 0x41A808 /* "track23.lyt" */;
            }
            i32(frame.sp + 0x380) = v290;
            i32(frame.sp + 0x384) = v79;
            i32(frame.sp + 0x388) = 0x2C8DF8;
            u64(frame.sp + 0x360) = u64(frame.sp + 0x380);
            u64(frame.sp + 0x368) = u64(frame.sp + 0x388);
            i32(frame.sp + 0x370) = i32(frame.sp + 0x390);
            if (i32(0x3D8118) == 0) {
                i32(frame.sp + 0x268) = 0;
            } else {
                call(f_002A0B10, 0x2C7AA8);
                i32(v78 + 0x18) = 1;
            }
            int32_t v304 = i32(frame.sp + 0x3BC);
            i32(0x3D8110) = v78;
            i32(frame.sp + 0x3AC) = call(f_00270C10, 0x2C7ACC, v304, -999, -999, 3);
            i32(0x3D810C) = 0;
            i32(0x3D8110) = 0;
            int32_t v314 = 0;
            if (v220 == 1) v314 = ~i32(frame.sp + 0x3AC) == 0 ? 0 : v220;
            int32_t v319 = i32(frame.sp + 0x3D4);
            i32(0x3D8118) = v314;
            int32_t v322 = i32(frame.sp + 0x3A0);
            int32_t v325 = i32(frame.sp + 0x214);
            int32_t v327 = i32(frame.sp + 0x218);
            int32_t v329 = i32(frame.sp + 0x240);
            int32_t v332 = i32(frame.sp + 0x234);
            i32(v322) = i32(v319 + i32(frame.sp + 0x170) * 4);
            int32_t v337 = i32(frame.sp + 0x3A4);
            i32(v337) = i32(v325 * 4 + v327);
            i32(i32(frame.sp + 0x3A8) + 0x28) = i32(v329 * 4 + v332);
            call(f_001377C0, 0x2C7B6C, 0, 0x41A728 /* "last_mp_eve" */, i32(v322));
            call(f_001377C0, 0x2C7B80, 0, 0x41A790 /* "last_mp_event_count" */, i32(v337));
            call(f_001377C0, 0x2C7B98, 0, 0x41A7A8 /* "last_mp_ai_strength" */, i32(i32(frame.sp + 0x3A8) + 0x28));
            i32(i32(frame.sp + 0x3A8) + 0x3C) = 0;
            int32_t v362 = i32(frame.sp + 0x3A0);
            if (i32(frame.sp + 0x3AC) != -1) {
                int32_t v391 = v78;
                if (i32(v362) != 0x3E8) {
                    call(f_002A1BB8, 0x2C7C5C, v391, 2);
                    call(f_002C8F38, 0x2C7C68, i32(frame.sp + 0x3B4), 2);
                    call(f_002C8FF8, 0x2C7C74, i32(frame.sp + 0x3E8), 2);
                    call(f_002C9188, 0x2C7C80, i32(frame.sp + 0x3B8), 2);
                    call(f_002C9358, 0x2C7C8C, frame.sp, 2);
                    v388 = 1;
                } else {
                    int32_t v393 = call(f_002C6BE8, 0x2C7C0C, v362);
                    call(f_002A1BB8, 0x2C7C1C, v78, 2);
                    call(f_002C8F38, 0x2C7C28, i32(frame.sp + 0x3B4), 2);
                    call(f_002C8FF8, 0x2C7C34, i32(frame.sp + 0x3E8), 2);
                    call(f_002C9188, 0x2C7C40, i32(frame.sp + 0x3B8), 2);
                    call(f_002C9358, 0x2C7C4C, frame.sp, 2);
                    v388 = v393;
                }
            } else {
                call(f_002A1BB8, 0x2C7BBC, v78, 2);
                call(f_002C8F38, 0x2C7BC8, i32(frame.sp + 0x3B4), 2);
                call(f_002C8FF8, 0x2C7BD4, i32(frame.sp + 0x3E8), 2);
                call(f_002C9188, 0x2C7BE0, i32(frame.sp + 0x3B8), 2);
                call(f_002C9358, 0x2C7BEC, frame.sp, 2);
                v388 = 0;
            }
            return ret(v388);
        }
        ++k;
        if (v189 != 0) {
            for (;;) {
                ++v187;
                if (i8(v187) == 0) break;
            }
        }
        ++v187;
    }
}
DECOMP_PORT_INSIDE(002C7340, 0)

// MenuDoEve
static void decomp_002C7CC0(void) {
    Frame frame(0x460);
    const int32_t self = arg(0);
    int32_t v29;
    int32_t v36;
    int32_t v44;
    int32_t v51;
    int32_t v64;
    int32_t v91;
    int32_t v93;
    int32_t v104;
    int32_t v105;
    int32_t v180;
    int32_t v184;
    int32_t v192;
    int32_t v206;
    int32_t v213;
    int32_t v221;
    int32_t v230;
    int32_t v236;
    int32_t v238;
    int32_t v243;
    int32_t v246;
    int32_t v247;
    int32_t v250;
    int32_t v251;
    int32_t v254;
    int32_t v255;
    int32_t v256;
    int32_t v257;
    int32_t v259;
    int32_t v260;
    int32_t v261;
    int32_t v262;
    int32_t v265;
    int32_t v266;
    int32_t v267;
    int32_t v270;
    int32_t v271;
    int32_t v273;
    int32_t v277;
    uint64_t v280;
    int32_t v281;
    int32_t v298;
    int32_t v304;
    int32_t v316;
    int32_t v322;
    int32_t v323;
    int32_t v325;
    int32_t v326;
    int32_t v330;
    int32_t v337;
    int32_t v341;
    int32_t v345;
    int32_t v349;
    int32_t v353;
    int32_t v358;
    int32_t v363;
    int32_t v369;
    int32_t v374;
    i32(frame.sp + 0x370) = self;
    i32(self) = 0;
    i32(0x4A84F8) = -1;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    call(f_00137838, 0x2C7D20, 0, 0x41A838 /* "last_eve" */, i32(frame.sp + 0x370));
    i32(frame.sp + 0x398) = frame.sp + 0x10;
    i32(frame.sp + 0x374) = call(f_002C71B0, 0x2C7D38, frame.sp + 0x10, frame.sp + 0xC0);
    v29 = i32(frame.sp + 0x370);
    if (i32(v29) >= i32(frame.sp + 0x374)) i32(v29) = 0;
    v36 = call(f_0012E870, 0x2C7D64, 0x1C, 0x41A5E8 /* "button_list" */);
    v44 = call(f_00274E80, 0x2C7D7C, v36, i32(frame.sp + 0x398), frame.sp + 0xC0, i32(frame.sp + 0x374), 0);
    v51 = i32(i32(frame.sp + 0x370));
    menu_state::own_eve_track() = v44;
    if (v51 != 0x3E8) {
        call(f_002750A0, 0x2C7DB4, v44, v51);
    } else {
        call(f_002750A0, 0x2C7DA4, v44, i32(frame.sp + 0x374) - 1);
    }
    v64 = call(f_0012E7D0, 0x2C7DC8, 0x800, 0x41A5F8 /* "contest_labels" */);
    i32(0x4A8500) = v64;
    call(f_003A5FD0, 0x2C7DE0, v64, 0, 0x800);
    i32(frame.sp + 0x3A0) = frame.sp + 0x1B0;
    i32(frame.sp + 0x388) = frame.sp + 0x23C;
    i32(frame.sp + 0x380) = frame.sp + 0x228;
    i32(frame.sp + 0x390) = frame.sp + 0x250;
    i32(frame.sp + 0x394) = frame.sp + 0x264;
    i32(frame.sp + 0x3A4) = frame.sp + 0x278;
    i32(frame.sp + 0x3AC) = frame.sp + 0x28C;
    i32(frame.sp + 0x3B4) = frame.sp + 0x2B4;
    i32(frame.sp + 0x3B0) = frame.sp + 0x2A0;
    i32(frame.sp + 0x378) = frame.sp + 0x2C8;
    i32(frame.sp + 0x38C) = frame.sp + 0x304;
    i32(frame.sp + 0x37C) = frame.sp + 0x2DC;
    i32(frame.sp + 0x384) = frame.sp + 0x2F0;
    i32(frame.sp + 0x39C) = frame.sp + 0x330;
    v91 = 0x4A8510;
    i32(frame.sp + 0x3A8) = frame.sp + 0x350;
    v93 = i32(0x4A8500);
    i32(0x4A8504) = v93 + 0x40;
    i32(0x4A8508) = v93 + 0x80;
    i32(0x4A850C) = v93 + 0xC0;
    v104 = 0x1B;
    for (;;) {
        v105 = i32(v91 - 4);
        v104 -= 4;
        i32(v91) = v105 + 0x40;
        i32(v91 + 4) = v105 + 0x80;
        i32(v91 + 8) = v105 + 0xC0;
        i32(v91 + 0xC) = v105 + 0x100;
        v91 += 0x10;
        if (v104 < 0) {
            call(f_00273790, 0x2C7EE8, frame.sp + 0x170, 9, 0x20);
            call(f_00273988, 0x2C7EF8, frame.sp + 0x170, 0x41A848 /* "SELECT TRACK" */, 0);
            call(f_00273988, 0x2C7F08, frame.sp + 0x170, 0x41A848 /* "SELECT TRACK" */, 0);
            call(f_00273988, 0x2C7F18, frame.sp + 0x170, 0x41A848 /* "SELECT TRACK" */, 0);
            call(f_00273988, 0x2C7F28, frame.sp + 0x170, 0x41A848 /* "SELECT TRACK" */, 0);
            call(f_00273988, 0x2C7F38, frame.sp + 0x170, 0x41A848 /* "SELECT TRACK" */, 0);
            call(f_00273988, 0x2C7F48, frame.sp + 0x170, 0x41A848 /* "SELECT TRACK" */, 0);
            call(f_00273988, 0x2C7F58, frame.sp + 0x170, 0x41A848 /* "SELECT TRACK" */, 0);
            call(f_00273988, 0x2C7F68, frame.sp + 0x170, 0x41A848 /* "SELECT TRACK" */, 0);
            call(f_00273988, 0x2C7F78, frame.sp + 0x170, 0x41A848 /* "SELECT TRACK" */, 0);
            i8(frame.sp + 0x190) = u8(0x41A858);
            call(f_003A5FD0, 0x2C7F98, frame.sp + 0x191, 0, 0x11);
            v180 = call(f_00119488, 0x2C7FA0);
            v184 = call(f_00119428, 0x2C7FA8, v180);
            call(f_003A778C, 0x2C7FB4, frame.sp + 0x190, v184);
            v192 = i32(frame.sp + 0x3A0);
            i32(v192 + 4) = 0xA;
            i32(v192 + 0xC) = 0;
            i32(v192 + 0x10) = 0;
            i32(v192 + 8) = frame.sp + 0x170;
            i32(frame.sp + 0x1D0) = 0x12;
            i32(frame.sp + 0x1C8) = 3;
            i32(frame.sp + 0x1D4) = 0;
            i32(frame.sp + 0x1CC) = frame.sp + 0x190;
            v206 = i32(0x4A8504);
            i32(frame.sp + 0x1E0) = i32(0x4A8500);
            i32(frame.sp + 0x1DC) = 3;
            i32(frame.sp + 0x1E4) = 0x40;
            i32(frame.sp + 0x1E8) = 0;
            i32(frame.sp + 0x1F4) = v206;
            v213 = i32(0x4A8508);
            i32(frame.sp + 0x1F0) = 3;
            i32(frame.sp + 0x1F8) = 0x40;
            i32(frame.sp + 0x1FC) = 0;
            i32(frame.sp + 0x204) = 3;
            i32(frame.sp + 0x208) = v213;
            i32(frame.sp + 0x210) = 0;
            v221 = i32(0x4A850C);
            i32(frame.sp + 0x2A0) = 0x41A890 /* "name11" */;
            i32(frame.sp + 0x20C) = 0x40;
            i32(frame.sp + 0x1EC) = 0x41A618 /* "name2" */;
            i32(frame.sp + 0x1B0) = 0x41A860 /* "circle_list" */;
            i32(frame.sp + 0x1C4) = 0x41A870 /* "player" */;
            i32(frame.sp + 0x1D8) = 0x41A610 /* "name1" */;
            i32(frame.sp + 0x200) = 0x41A620 /* "name3" */;
            i32(frame.sp + 0x214) = 0x41A628 /* "name4" */;
            v230 = i32(frame.sp + 0x3A8);
            i32(frame.sp + 0x21C) = v221;
            i32(frame.sp + 0x218) = 3;
            i32(frame.sp + 0x220) = 0x40;
            i32(frame.sp + 0x224) = 0;
            v236 = i32(0x4A8510);
            v238 = i32(frame.sp + 0x380);
            i32(v238 + 4) = 3;
            i32(v238 + 0xC) = 0x40;
            i32(v238 + 0x10) = 0;
            v243 = i32(0x4A8514);
            i32(i32(frame.sp + 0x388) + 0x10) = 0;
            i32(i32(frame.sp + 0x380) + 8) = v236;
            v246 = i32(frame.sp + 0x388);
            v247 = i32(0x4A8518);
            i32(v246 + 4) = 3;
            i32(v246 + 0xC) = 0x40;
            i32(i32(frame.sp + 0x390) + 0x10) = 0;
            i32(i32(frame.sp + 0x388) + 8) = v243;
            v250 = i32(frame.sp + 0x390);
            v251 = i32(0x4A851C);
            i32(v250 + 4) = 3;
            i32(v250 + 0xC) = 0x40;
            i32(i32(frame.sp + 0x394) + 0x10) = 0;
            i32(i32(frame.sp + 0x390) + 8) = v247;
            v254 = i32(frame.sp + 0x394);
            v255 = i32(0x4A8520);
            i32(v254 + 4) = 3;
            i32(v254 + 0xC) = 0x40;
            i32(v254 + 8) = v251;
            v256 = i32(frame.sp + 0x3A4);
            i32(v256 + 4) = 3;
            i32(v256 + 0xC) = 0x40;
            i32(v256 + 0x10) = 0;
            v257 = i32(0x4A8524);
            i32(frame.sp + 0x228) = 0x41A630 /* "name5" */;
            i32(frame.sp + 0x23C) = 0x41A638 /* "name6" */;
            i32(frame.sp + 0x250) = 0x41A640 /* "name7" */;
            i32(frame.sp + 0x264) = 0x41A878 /* "name8" */;
            i32(frame.sp + 0x278) = 0x41A880 /* "name9" */;
            i32(i32(frame.sp + 0x3A4) + 8) = v255;
            v259 = i32(frame.sp + 0x3AC);
            i32(frame.sp + 0x28C) = 0x41A888 /* "name10" */;
            i32(v259 + 4) = 3;
            i32(v259 + 8) = v257;
            i32(v259 + 0xC) = 0x40;
            i32(v259 + 0x10) = 0;
            v260 = i32(0x4A8528);
            v261 = i32(frame.sp + 0x3B0);
            v262 = i32(0x4A852C);
            i32(v261 + 4) = 3;
            i32(v261 + 0xC) = 0x40;
            i32(v261 + 0x10) = 0;
            i32(i32(frame.sp + 0x3B4) + 0x10) = 0;
            i32(i32(frame.sp + 0x3B0) + 8) = v260;
            v265 = i32(frame.sp + 0x3B4);
            v266 = i32(0x4A8530);
            i32(v265 + 4) = 3;
            i32(v265 + 0xC) = 0x40;
            v267 = i32(frame.sp + 0x378);
            i32(v267 + 4) = 3;
            i32(v267 + 0x10) = 0;
            i32(v265 + 8) = v262;
            i32(v267 + 0xC) = 0x40;
            v270 = i32(frame.sp + 0x37C);
            v271 = menu_state::own_eve_track();
            i32(v270 + 0x10) = 0;
            i32(v270 + 0xC) = 0;
            i32(v270 + 4) = 0xE;
            i32(v267 + 8) = v266;
            v273 = i32(frame.sp + 0x384);
            i32(v270 + 8) = v271;
            i32(v273 + 0x10) = 0x1B;
            i32(v273 + 0xC) = -1;
            i32(v273 + 4) = 6;
            i32(frame.sp + 0x2DC) = 0x41A648 /* "buttons" */;
            v277 = i32(frame.sp + 0x38C);
            i32(frame.sp + 0x2B4) = 0x41A898 /* "name12" */;
            i32(frame.sp + 0x2C8) = 0x41A8A0 /* "name13" */;
            i32(v277 + 4) = 8;
            i32(frame.sp + 0x304) = 0x41A4E8;
            i32(frame.sp + 0x2F0) = 0x41A4E8;
            i32(v273 + 8) = 0;
            i32(v277 + 8) = 0x29FB78;
            i32(v277 + 0xC) = 2;
            i32(v277 + 0x10) = 0;
            v280 = u64(0x4A84E0);
            v281 = i32(0x4A84E8);
            u64(frame.sp + 0x318) = u64(0x4A84D8);
            u64(frame.sp + 0x320) = v280;
            i32(frame.sp + 0x328) = v281;
            call(f_003A5FD0, 0x2C82A8, v230, 0, 0x14);
            i32(frame.sp + 0x354) = i32(frame.sp + 0x3A0);
            i32(frame.sp + 0x350) = 0x41A8A8 /* "eves.lyt" */;
            i32(frame.sp + 0x358) = 0x2C8BB8;
            u64(frame.sp + 0x330) = u64(frame.sp + 0x350);
            u64(frame.sp + 0x338) = u64(frame.sp + 0x358);
            i32(frame.sp + 0x340) = i32(frame.sp + 0x360);
            v298 = call(f_00270C10, 0x2C8304, i32(frame.sp + 0x39C), -999, -999, 3);
            v304 = call(f_00274FC8, 0x2C8314, menu_state::own_eve_track());
            i32(i32(frame.sp + 0x370)) = v304;
            call(f_001377C0, 0x2C8330, 0, 0x41A838 /* "last_eve" */, v304);
            v316 = menu_state::own_eve_track();
            if (v316 != 0) call(f_00274F20, 0x2C8348, v316, 3);
            v322 = i32(frame.sp + 0x374);
            menu_state::own_eve_track() = 0;
            if (v322 > 0) {
                v323 = v322;
                v325 = (0 - v323) & 3;
                v326 = i32(frame.sp + 0x398);
                if (v325 != 0) {
                    if (v325 < 3) {
                        v330 = i32(v326);
                        if (v325 < 2) {
                            if (v330 == 0) {
                                i32(v326) = 0;
                            } else {
                                call(f_0012DC38, 0x2C8394, v330);
                                i32(v326) = 0;
                            }
                            --v323;
                            v326 += 4;
                            v330 = i32(v326);
                        }
                        if (v330 == 0) {
                            i32(v326) = 0;
                        } else {
                            call(f_0012DC38, 0x2C83B4, v330);
                            i32(v326) = 0;
                        }
                        --v323;
                        v326 += 4;
                    }
                    v337 = i32(v326);
                    if (v337 == 0) {
                        i32(v326) = 0;
                    } else {
                        call(f_0012DC38, 0x2C83D4, v337);
                        i32(v326) = 0;
                    }
                    --v323;
                    v326 += 4;
                    if (v323 == 0) goto L2C8448;
                }
                for (;;) {
                    v341 = i32(v326);
                    if (v341 == 0) {
                        v345 = i32(v326 + 4);
                    } else {
                        call(f_0012DC38, 0x2C83FC, v341);
                        v345 = i32(v326 + 4);
                    }
                    i32(v326) = 0;
                    if (v345 != 0) call(f_0012DC38, 0x2C8410, v345);
                    v349 = i32(v326 + 8);
                    i32(v326 + 4) = 0;
                    if (v349 != 0) call(f_0012DC38, 0x2C8424, v349);
                    v353 = i32(v326 + 0xC);
                    i32(v326 + 8) = 0;
                    if (v353 != 0) call(f_0012DC38, 0x2C8438, v353);
                    i32(v326 + 0xC) = 0;
                    v323 -= 4;
                    v326 += 0x10;
                    if (v323 == 0) break;
                }
            }
L2C8448:
            v358 = i32(0x4A8500);
            if (v358 != 0) call(f_0012DC38, 0x2C8460, v358);
            v363 = i32(frame.sp + 0x370);
            if (v298 != -1) {
                if (i32(v363) != 0x3E8) {
                    call(f_00273890, 0x2C84B8, frame.sp + 0x170, 2);
                    v369 = 1;
                } else {
                    v374 = call(f_002C6BE8, 0x2C8498, v363);
                    call(f_00273890, 0x2C84A8, frame.sp + 0x170, 2);
                    v369 = v374;
                }
            } else {
                call(f_00273890, 0x2C8478, frame.sp + 0x170, 2);
                v369 = 0;
            }
            return ret(v369);
        }
    }
}
DECOMP_PORT(002C7CC0, 0)

// MenuDoMultiplayerEve
static void decomp_002C84F0(void) {
    Frame frame(0x320);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v307;
    int32_t v53;
    int32_t v54;
    int32_t v56;
    int32_t v57;
    int32_t v58;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    i32(frame.sp + 0x250) = self;
    i32(frame.sp + 0x254) = b;
    i32(frame.sp + 0x258) = c;
    i32(self) = 0;
    i32(0x4A84F8) = -1;
    call(f_00137838, 0x2C854C, 0, 0x41A728 /* "last_mp_eve" */, i32(frame.sp + 0x250));
    i32(frame.sp + 0x25C) = 2;
    uint64_t v29 = u64(0x41A8C0);
    u64(frame.sp) = u64(0x41A8B8);
    u64(frame.sp + 8) = v29;
    uint64_t v32 = u64(0x41A788);
    u64(frame.sp + 0x10) = u64(0x41A780);
    u64(frame.sp + 0x18) = v32;
    int32_t v37 = i32(frame.sp + 0x254);
    i32(v37) = i32(frame.sp + 0x18);
    call(f_00137838, 0x2C85C0, 0, 0x41A790 /* "last_mp_event_count" */, v37);
    int32_t v43 = i32(i32(frame.sp + 0x254));
    if (i32(frame.sp + 0x10) != v43) {
        i32(frame.sp + 0x27C) = frame.sp + 0x20;
        v53 = frame.sp + 0x10;
        i32(frame.sp + 0x26C) = frame.sp + 0x1CC;
        v54 = frame.sp + 0xD0;
        i32(frame.sp + 0x270) = frame.sp + 0x1E0;
        i32(frame.sp + 0x278) = frame.sp + 0x230;
        v56 = frame.sp + 0x180;
        i32(frame.sp + 0x274) = frame.sp + 0x210;
        v57 = i32(frame.sp + 0x258) + 0x28;
        v58 = frame.sp + 0x190;
        v59 = frame.sp + 0x1A4;
        v60 = frame.sp + 0x1B8;
        int32_t i = 1;
        for (;;) {
            int32_t v71 = i * 4;
            if ((uint32_t)i >= (uint32_t)4) {
                int32_t v75 = i32(frame.sp + 0x254);
                call(f_00331E48, 0x2C86C0, 0x41A8C8 /* "meve: couldn't find event count of %d in my list" */, i32(v75), 0, frame.sp + 0x230, frame.sp + 0x210, v75);
                v61 = i32(frame.sp + 0x27C);
                break;
            }
            if (i32(v53 + v71) == v43) {
                i32(frame.sp + 0x25C) = i;
                v61 = i32(frame.sp + 0x27C);
                break;
            }
            ++i;
        }
    } else {
        i32(frame.sp + 0x25C) = 0;
        v53 = frame.sp + 0x10;
        i32(frame.sp + 0x27C) = frame.sp + 0x20;
        v54 = frame.sp + 0xD0;
        v56 = frame.sp + 0x180;
        v57 = i32(frame.sp + 0x258) + 0x28;
        v58 = frame.sp + 0x190;
        v59 = frame.sp + 0x1A4;
        v60 = frame.sp + 0x1B8;
        i32(frame.sp + 0x26C) = frame.sp + 0x1CC;
        i32(frame.sp + 0x270) = frame.sp + 0x1E0;
        i32(frame.sp + 0x278) = frame.sp + 0x230;
        i32(frame.sp + 0x274) = frame.sp + 0x210;
        v61 = i32(frame.sp + 0x27C);
    }
    i32(frame.sp + 0x264) = call(f_002C71B0, 0x2C86CC, v61, v54);
    int32_t v86 = i32(frame.sp + 0x250);
    if (i32(v86) >= i32(frame.sp + 0x264)) i32(v86) = 0;
    int32_t v92 = call(f_0012E870, 0x2C86F4, 0x1C, 0x41A900 /* "track_button_list" */);
    i32(frame.sp + 0x260) = call(f_00274E80, 0x2C8710, v92, i32(frame.sp + 0x27C), v54, i32(frame.sp + 0x264), 0);
    call(f_002750A0, 0x2C8724, i32(frame.sp + 0x260), i32(i32(frame.sp + 0x250)));
    i32(i32(frame.sp + 0x260) + 0x18) = 1;
    i32(v56) = i32(frame.sp);
    i32(v56 + 4) = i32(frame.sp + 4);
    i32(v56 + 8) = i32(frame.sp + 8);
    i32(v56 + 0xC) = i32(frame.sp + 0xC);
    int32_t j = 0;
    int32_t v119 = call(f_0012E870, 0x2C8760, 0x1C, 0x41A918 /* "event_button_list" */);
    int32_t v127 = call(f_00274E80, 0x2C8778, v119, v56, v53, 4, 0);
    call(f_002750A0, 0x2C8788, v127, i32(frame.sp + 0x25C));
    i32(v127 + 0x18) = 1;
    call(f_00137838, 0x2C87A0, 0, 0x41A7A8 /* "last_mp_ai_strength" */, v57);
    int32_t v143 = call(f_0010AAC0, 0x2C87A8);
    int32_t v147 = v143;
    for (;;) {
        int32_t v149 = u8(v147);
        if (i8(v147) != 0) {
            ++j;
            if (v149 != 0) {
                for (;;) {
                    ++v147;
                    if (i8(v147) == 0) break;
                }
            }
            ++v147;
        } else {
            int32_t v150 = j * 4;
            i32(frame.sp + 0x268) = call(f_0012E7D0, 0x2C8800, v150, 0x41A6C8 /* "ai_vals" */);
            int32_t v160 = call(f_0012E7D0, 0x2C8814, v150, 0x41A6D0 /* "ai_labels" */);
            int32_t v164 = v143;
            int32_t v165 = 0;
            if (j > 0) {
                for (;;) {
                    int32_t v166 = i32(frame.sp + 0x268);
                    int32_t v167 = v165 * 4;
                    i32(v167 + v160) = v164;
                    i32(v167 + v166) = v165;
                    int32_t v171 = v165 + 1;
                    if (i8(v164) == 0) {
                        v165 = v171;
                    } else {
                        for (;;) {
                            ++v164;
                            if (i8(v164) == 0) {
                                v165 = v171;
                                break;
                            }
                        }
                    }
                    ++v164;
                    if (v165 >= j) break;
                }
            }
            int32_t v177 = call(f_0012E870, 0x2C8894, 0x1C, 0x41A930 /* "ai_button_list" */);
            int32_t v185 = call(f_00274E80, 0x2C88AC, v177, v160, i32(frame.sp + 0x268), j, 0);
            call(f_002750A0, 0x2C88C0, v185, i32(i32(frame.sp + 0x258) + 0x28));
            i32(v185 + 0x18) = 1;
            int32_t v197 = call(f_0013D3C8, 0x2C88D0, 0);
            call(f_00335288, 0x2C88D8, v197);
            i32(v58 + 0xC) = 0;
            i32(v58 + 4) = 0xE;
            i32(v58 + 0x10) = 0;
            int32_t v209 = i32(frame.sp + 0x260);
            i32(v59 + 4) = 0xE;
            i32(v58 + 8) = v209;
            i32(v59 + 0x10) = 0;
            i32(v59 + 0xC) = 0;
            i32(v59 + 8) = v127;
            i32(v60 + 4) = 0xE;
            i32(v60 + 0x10) = 0;
            i32(v60 + 0xC) = 0;
            i32(v60 + 8) = v185;
            int32_t v221 = i32(frame.sp + 0x26C);
            int32_t v222 = i32(frame.sp + 0x278);
            i32(v221 + 0x10) = 0x1B;
            i32(v221 + 4) = 6;
            i32(v221 + 0xC) = -1;
            i32(v221 + 8) = 0;
            i32(frame.sp + 0x1B8) = 0x41A950;
            int32_t v224 = i32(frame.sp + 0x270);
            i32(frame.sp + 0x1A4) = 0x41A948 /* "event" */;
            i32(frame.sp + 0x190) = 0x41A940 /* "track" */;
            i32(v224 + 4) = 8;
            i32(frame.sp + 0x1E0) = 0x41A4E8;
            i32(v224 + 8) = 0x29FB78;
            i32(v224 + 0xC) = 2;
            i32(v224 + 0x10) = 0;
            i32(frame.sp + 0x1CC) = 0x41A4E8;
            uint64_t v228 = u64(0x4A84E0);
            int32_t v229 = i32(0x4A84E8);
            u64(frame.sp + 0x1F4) = u64(0x4A84D8);
            u64(frame.sp + 0x1FC) = v228;
            i32(frame.sp + 0x204) = v229;
            call(f_003A5FD0, 0x2C89C8, v222, 0, 0x14);
            i32(frame.sp + 0x230) = 0x41A958 /* "mpeves.lyt" */;
            i32(frame.sp + 0x234) = v58;
            i32(frame.sp + 0x238) = 0x2C8D48;
            u64(frame.sp + 0x210) = u64(frame.sp + 0x230);
            u64(frame.sp + 0x218) = u64(frame.sp + 0x238);
            i32(frame.sp + 0x220) = i32(frame.sp + 0x240);
            int32_t v245 = call(f_00270C10, 0x2C8A20, i32(frame.sp + 0x274), -999, -999, 3);
            call(f_00335288, 0x2C8A2C, -1);
            int32_t v254 = call(f_00274FC8, 0x2C8A34, i32(frame.sp + 0x260));
            i32(i32(frame.sp + 0x250)) = v254;
            call(f_001377C0, 0x2C8A50, 0, 0x41A728 /* "last_mp_eve" */, v254);
            int32_t v266 = call(f_00274FC8, 0x2C8A58, v127);
            i32(i32(frame.sp + 0x254)) = v266;
            call(f_001377C0, 0x2C8A74, 0, 0x41A790 /* "last_mp_event_count" */, v266);
            int32_t v278 = call(f_00274FC8, 0x2C8A7C, v185);
            i32(i32(frame.sp + 0x258) + 0x28) = v278;
            call(f_001377C0, 0x2C8A98, 0, 0x41A7A8 /* "last_mp_ai_strength" */, v278);
            if (v127 != 0) call(f_00274F20, 0x2C8AA8, v127, 3);
            int32_t v294 = i32(frame.sp + 0x260);
            if (v294 != 0) call(f_00274F20, 0x2C8ABC, v294, 3);
            if (v185 != 0) call(f_00274F20, 0x2C8ACC, v185, 3);
            int32_t k = 0;
            if (i32(frame.sp + 0x264) <= 0) {
                v307 = ~v245;
                i32(v56 + 0xC) = 0;
            } else {
                v307 = ~v245;
                int32_t v308 = i32(frame.sp + 0x27C);
                for (;;) {
                    int32_t v310 = k * 4 + v308;
                    int32_t v311 = i32(v310);
                    if (v311 == 0) {
                        i32(v310) = 0;
                    } else {
                        call(f_0012DC38, 0x2C8AFC, v311);
                        i32(v310) = 0;
                    }
                    ++k;
                    v308 = i32(frame.sp + 0x27C);
                    if (k >= i32(frame.sp + 0x264)) {
                        i32(v56 + 0xC) = 0;
                        break;
                    }
                }
            }
            i32(v56) = 0;
            i32(v56 + 4) = 0;
            i32(v56 + 8) = 0;
            int32_t m = 0;
            int32_t v318 = v160;
            for (;;) {
                i32(v318) = 0;
                ++m;
                v318 += 4;
                if (m != 0) {
                    int32_t v319 = i32(frame.sp + 0x268);
                    if (v160 != 0) {
                        call(f_0012DC38, 0x2C8B6C, v160);
                        v319 = i32(frame.sp + 0x268);
                    }
                    int32_t v324 = v307 != 0;
                    if (v319 != 0) {
                        call(f_0012DC38, 0x2C8B80, v319);
                        v324 = v307 != 0;
                    }
                    return ret(v324);
                }
            }
        }
    }
}
DECOMP_PORT(002C84F0, 0)

// EveMenuShowContests
static void decomp_002C8BB8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v69;
    int32_t v39;
    int32_t v43;
    int32_t v14;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v56;
    int32_t v25;
    int32_t v61;
    int32_t v31;
    v14 = call(f_00274FC8, 0x2C8BEC, menu_state::own_eve_track());
    v18 = menu_state::own_eve_track();
    if (v14 != i32(0x4A84F8)) {
        v19 = 0;
        v20 = call(f_00274FC8, 0x2C8C00, v18);
        i32(0x4A84F8) = v20;
        if (v20 != 0x3E8) {
            v25 = call(f_00125558, 0x2C8C18, v20);
            v31 = v19 < 0x20;
            if (i32(v25 + 0x70) <= 0) goto L2C8C7C;
            v33 = v19 * 4;
            for (;;) {
                v39 = call(f_001252F0, 0x2C8C44, i32(0x4A84F8), v19);
                ++v19;
                v43 = call(f_0010AFA0, 0x2C8C50, i32(v39 + 8));
                call(f_003A7C70, 0x2C8C60, i32(v33 + 0x4A8500), v43, 0x40);
                i8(i32(v33 + 0x4A8500) + 0x3F) = 0;
                v33 = v19 * 4;
                if (v19 >= i32(v25 + 0x70)) break;
            }
        }
        v31 = v19 < 0x20;
L2C8C7C:
        if (v31 != 0) {
            for (;;) {
                v56 = v19 * 4;
                ++v19;
                i8(i32(v56 + 0x4A8500)) = 0;
                if (v19 >= 0x20) break;
            }
        }
    }
    v61 = call(f_002B9958, 0x2C8CB0);
    if (v61 == 0) {
        v69 = 0;
    } else {
        v69 = call_at(i32(i32(v61) + 0xC), 0x2C8CC8, v61, self);
    }
    return ret(v69);
}
DECOMP_PORT(002C8BB8, 0)

// MenuEvesStaticInit
static void decomp_002C8CF8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2C8D0C, 0x4A84F0);
    i32(0x4A84DC) = 0x7B;
    i32(0x4A84D0) = 0x7F000000;
    i32(0x4A84D8) = 0;
    i32(0x4A84E8) = 0;
    i32(0x4A84E0) = 0;
    i32(0x4A84E4) = 0;
    return ret(0x4A84D8);
}
DECOMP_PORT(002C8CF8, 0)

// EveMenuFourPlayers
static void decomp_002C8D48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v22;
    if (call(f_0013D460, 0x2C8D5C) >= 4) call(f_00271420, 0x2C8D70, 1);
    int32_t v14 = call(f_002B9958, 0x2C8D78);
    if (v14 == 0) {
        v22 = 0;
    } else {
        v22 = call_at(i32(i32(v14) + 0xC), 0x2C8D90, v14, self);
    }
    return ret(v22);
}
DECOMP_PORT(002C8D48, 0)

// EveMenuCheckReady
static void decomp_002C8DB0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v6 = call(f_002B9958, 0x2C8DC4);
    if (v6 == 0) {
        v14 = 0;
    } else {
        v14 = call_at(i32(i32(v6) + 0xC), 0x2C8DDC, v6, self);
    }
    return ret(v14);
}
DECOMP_PORT(002C8DB0, 0)

// EveMenuCheckReadyRace
static void decomp_002C8DF8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v6 = call(f_002B9958, 0x2C8E0C);
    if (v6 == 0) {
        v14 = 0;
    } else {
        v14 = call_at(i32(i32(v6) + 0xC), 0x2C8E24, v6, self);
    }
    return ret(v14);
}
DECOMP_PORT(002C8DF8, 0)

// EveMenuKeepIndex
static void decomp_002C8E40(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00271878, 0x2C8E50);
    i32(0x3D8114) = v3;
    return ret(v3);
}
DECOMP_PORT(002C8E40, 0)

// EveMenuFadeIn
static void decomp_002C8E68(void) {
    Frame frame(0x10);
    call(f_002A0B00, 0x2C8E78);
    i32(i32(0x3D8110) + 0x18) = 0;
    return ret(1);
}
DECOMP_PORT(002C8E68, 0)

// EveMenuTryFadeOut
static void decomp_002C8E98(void) {
    Frame frame(0x10);
    int32_t v6 = 0;
    if (i32(i32(0x3D810C) + 0x18) == 0) {
        call(f_002A0B38, 0x2C8EBC);
        call(f_002A0B20, 0x2C8EC4);
        v6 = 1;
        i32(i32(0x3D8110) + 0x18) = 1;
    }
    return ret(v6);
}
DECOMP_PORT(002C8E98, 0)

// EventPickerValue
static void decomp_002C8EE8(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 0x10) * 4 + i32(self + 8)));
}
DECOMP_PORT(002C8EE8, 0)

// EventPickerNext
static void decomp_002C8F00(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x10);
    int32_t v2 = i32(self + 0xC);
    int32_t v6 = v2 - 1 >= v1 + 1 ? v1 + 1 : v2 - 1;
    i32(self + 0x10) = v6;
    return ret(v6);
}
DECOMP_PORT(002C8F00, 0)

// EventPickerPrevious
static void decomp_002C8F20(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x10);
    int32_t v4 = 0 >= v1 - 1 ? 0 : v1 - 1;
    i32(self + 0x10) = v4;
    return ret(v4);
}
DECOMP_PORT(002C8F20, 0)

// EventPickerDestroy
static void decomp_002C8F38(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    i32(self) = 0x41A968;
    int32_t v9 = i32(self + 4);
    if (v9 != 0) call(f_0012DC38, 0x2C8F6C, v9);
    int32_t v15 = i32(self + 8);
    if (v15 == 0) {
        v19 = self;
    } else {
        call(f_0012DC38, 0x2C8F80, v15);
        v19 = self;
    }
    return tail(frame, f_00279648, v19, b);
}
DECOMP_PORT(002C8F38, 0)

// EveListChoiceGetText
static void decomp_002C8FA0(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 4) * 4 + i32(self + 0xC)));
}
DECOMP_PORT(002C8FA0, 0)

// EveListChoiceNext
static void decomp_002C8FB8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 4);
    i32(self + 4) = modulo(v1 + 1, i32(self + 0x10));
    return ret(v1 + 1);
}
DECOMP_PORT(002C8FB8, 0)

// EveListChoicePrevious
static void decomp_002C8FD8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 4);
    int32_t v2 = i32(self + 0x10);
    i32(self + 4) = modulo(v1 + v2 - 1, v2);
    return ret(v1 + v2 - 1);
}
DECOMP_PORT(002C8FD8, 0)

// EveListChoiceDestroy
static void decomp_002C8FF8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x41A980;
    i32(self + 4) = 0;
    return tail(f_00279648, self, b);
}
DECOMP_PORT(002C8FF8, 0)

// TrackListChoiceGetText
static void decomp_002C9010(void) {
    const int32_t self = arg(0);
    return ret(i32(self + i32(self + 0x150) * 4 + 4));
}
DECOMP_PORT(002C9010, 0)

// TrackListChoiceNext
static void decomp_002C9028(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v13 = i32(self + 0x150);
    int32_t v15 = i32(self + 0x14C);
    int32_t v20 = i32(i32(self) + 0xC);
    i32(self + 0x150) = modulo(v13 + 1, v15);
    int32_t v24 = call_at(v20, 0x2C9080, self, modulo(v13 + 1, v15));
    call(f_003A7068, 0x2C9094, self + 0x154, 0x41A6B0 /* "%s.%s" */, v24, 0x41A6A8);
    int32_t v38 = call_at(i32(i32(self) + 0xC), 0x2C90A4, self);
    int32_t v46 = call(f_0012CC40, 0x2C90AC, v38) ^ 1;
    i32(i32(0x3D810C) + 0x18) = v46;
    return ret(v46);
}
DECOMP_PORT(002C9028, 0)

// TrackListChoicePrevious
static void decomp_002C90D8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v13 = i32(self + 0x150);
    int32_t v14 = i32(self + 0x14C);
    int32_t v16 = i32(self);
    int32_t v19 = i32(v16 + 0xC);
    i32(self + 0x150) = modulo(v13 + v14 - 1, v14);
    int32_t v24 = call_at(v19, 0x2C9130, self, v14, modulo(v13 + v14 - 1, v14), v16);
    call(f_003A7068, 0x2C9144, self + 0x154, 0x41A6B0 /* "%s.%s" */, v24, 0x41A6A8);
    int32_t v38 = call_at(i32(i32(self) + 0xC), 0x2C9154, self);
    int32_t v46 = call(f_0012CC40, 0x2C915C, v38) ^ 1;
    i32(i32(0x3D810C) + 0x18) = v46;
    return ret(v46);
}
DECOMP_PORT(002C90D8, 0)

// TrackListChoiceDestroy
static void decomp_002C9188(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    int32_t i = 0;
    int32_t v18 = i32(self + 0x14C);
    i32(self) = 0x41A998;
    if (v18 <= 0) {
        v19 = self + 0x1A4;
        i32(self + 0x14C) = 0;
    } else {
        v19 = self + 0x1A4;
        for (;;) {
            int32_t v21 = i * 4 + self + 4;
            int32_t v22 = i32(v21);
            ++i;
            if (v22 != 0) call(f_0012DC38, 0x2C91F4, v22);
            i32(v21) = 0;
            if (i >= v18) {
                i32(self + 0x14C) = 0;
                break;
            }
        }
    }
    i32(self + 0x150) = 0;
    call(f_002C9358, 0x2C9220, v19, 2);
    return tail(frame, f_00279648, self, b);
}
DECOMP_PORT(002C9188, 0)

// TrackLockerDraw
static void decomp_002C9250(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v10 = i32(self + 0x18);
    if (v10 != 0) {
        call(f_0034F760, 0x2C9284);
        call(f_0034DFE0, 0x2C9294, 4);
        call(f_0034DFE0, 0x2C929C, 8);
        call(f_002979A8, 0x2C92B0, frame.sp, frame.sp + 4, page::left(self), page::top(self));
        Num r33 = to_float(page::width(self));
        Num r36 = to_float(page::height(self));
        call(f_0011C278, 0x2C92DC, 0x7F7F7F7F, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), r33, r36);
        Num r49 = call_f(f_0029DD80, 0x2C92E8, i32(self + 0x1C), 0);
        Num r51 = f32(frame.sp);
        Num r59 = call_f(f_0029DC50, 0x2C9308, i32(self + 0x1C), 0);
        call(f_0029CA40, 0x2C9330, i32(self + 0x1C), 0, Num(r51 + r33 * 0.5f - r49 * 0.5f), Num(f32(frame.sp + 4) - r36 * 0.5f + r59 * 0.5f), Num(0.0f));
        v10 = call(f_0034F710, 0x2C9338);
    }
    return ret(v10);
}
DECOMP_PORT(002C9250, 0)

// TrackLockerDestroy
static void decomp_002C9358(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x41A9B0;
    call(f_0029C968, 0x2C9384, i32(self + 0x1C));
    i32(self + 0x1C) = 0;
    return tail(frame, f_001111E8, self, b);
}
DECOMP_PORT(002C9358, 0)

// EveFaderDraw
static void decomp_002C93A8(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x18);
    if (v11 != 0) {
        v11 = call(f_00294D40, 0x2C93E0);
        int32_t v15 = v11;
        if (v15 != 0) {
            Num r17 = f32(v15 + 0x30);
            if (!(0.999f <= r17)) {
                int32_t v29 = i32(self);
                int32_t v31 = i32(self + 4);
                f32(frame.sp + 0x90) = 0.0f;
                f32(frame.sp + 0x94) = 0.0f;
                int32_t v37 = to_int(max(0.0f, min((1.0f - r17) * 255.0f, 255.0f))) << 0x18;
                call(f_002979A8, 0x2C945C, frame.sp + 0x90, frame.sp + 0x94, v29, v31);
                Num r49 = f32(frame.sp + 0x94) - to_float(i32(self + 0xC));
                Num r50 = f32(frame.sp + 0x90) + to_float(i32(self + 8));
                call(f_0034F928, 0x2C9488, -1, v15);
                call(f_00297298, 0x2C94A8, frame.sp, v37, Num(f32(frame.sp + 0x90)), r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2C94C8, frame.sp + 0x20, v37, r50, r49, Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2C94E8, frame.sp + 0x40, v37, Num(f32(frame.sp + 0x90)), Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x2C9508, frame.sp + 0x60, v37, r50, Num(f32(frame.sp + 0x94)), Num(0.0f), Num(0.0f), Num(0.0f));
                int32_t v100 = i32(0x41A4F8);
                u64(frame.sp + 0x80) = u64(0x41A4F0);
                i32(frame.sp + 0x88) = v100;
                call(f_0034DB70, 0x2C9544, frame.sp, kKeep, frame.sp + 0x80, 6);
                v11 = call(f_0034F888, 0x2C954C);
            }
        }
    }
    return ret(v11);
}
DECOMP_PORT(002C93A8, 0)

// FaderDestroy5
static void decomp_002C9570(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x414148;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(002C9570, 0)

// ChoiceDestroy6
static void decomp_002C9588(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x410C48;
    if ((b & 1) == 0) return ret(0x410C48);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002C9588, 0)

// MenuEvesUnusedZero1
static void decomp_002C95B0(void) {
    return ret(0);
}
DECOMP_PORT(002C95B0, 0)

// MenuEvesUnusedZero2
static void decomp_002C95B8(void) {
    return ret(0);
}
DECOMP_PORT(002C95B8, 0)

// MenuEvesUnusedZero3
static void decomp_002C95C0(void) {
    return ret(0);
}
DECOMP_PORT(002C95C0, 0)

// MenuEvesUnusedNothing1
static void decomp_002C95C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C95C8, 0)

// MenuEvesUnusedNothing2
static void decomp_002C95D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C95D0, 0)

// MenuEvesUnusedNothing3
static void decomp_002C95D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C95D8, 0)

// MenuEvesUnusedNothing4
static void decomp_002C95E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C95E0, 0)

// MenuEvesUnusedNothing5
static void decomp_002C95E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C95E8, 0)

// MenuEvesUnusedNothing6
static void decomp_002C95F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C95F0, 0)

// MenuEvesUnusedNothing7
static void decomp_002C95F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C95F8, 0)

// MenuEvesUnusedNothing8
static void decomp_002C9600(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C9600, 0)

// MenuEvesUnusedNothing9
static void decomp_002C9608(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C9608, 0)

// MenuEvesUnusedNothing10
static void decomp_002C9610(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C9610, 0)

// MenuEvesUnusedNothing11
static void decomp_002C9618(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C9618, 0)

// MenuEvesUnusedNothing12
static void decomp_002C9620(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C9620, 0)

// MenuEvesUnusedRedraw1
static void decomp_002C9628(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(002C9628, 0)

// MenuEvesUnusedNothing13
static void decomp_002C9630(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C9630, 0)

// MenuEvesUnusedNothing14
static void decomp_002C9638(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C9638, 0)

// MenuEvesUnusedNothing15
static void decomp_002C9640(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C9640, 0)

// PageDestroy19
static void decomp_002C9648(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002C9648, 0)

// MenuEvesUnusedNothing16
// EveMenuNothing1
static void decomp_002C9670(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C9670, 0)

// MenuEvesUnusedNothing17
// EveMenuNothing2
static void decomp_002C9678(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C9678, 0)

// MenuEvesStaticInit2
static void decomp_002C9680(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2C9694, 0x4A85A0);
    i32(0x4A8588) = 0;
    i32(0x4A858C) = 0x7B;
    i32(0x4A8598) = 0;
    i32(0x4A8590) = 0;
    i32(0x4A8594) = 0;
    return ret(0x4A8588);
}
DECOMP_PORT(002C9680, 0)

// EveMenuNothing3
static void decomp_002C96C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002C96C0, kDiffNoResult)

// MenuDoCarClass
static void decomp_002C96C8(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v17 = u64(0x41AB30);
    u64(frame.sp) = u64(0x41AB28);
    u64(frame.sp + 8) = v17;
    uint64_t v23 = u64(0x41AB40);
    u64(frame.sp + 0x10) = u64(0x41AB38);
    u64(frame.sp + 0x18) = v23;
    call(f_00274E80, 0x2C9754, frame.sp + 0x20, frame.sp, frame.sp + 0x10, 4, 0);
    int32_t v30 = call(f_00119428, 0x2C9760, self);
    call(f_003A778C, 0x2C976C, frame.sp + 0x40, v30);
    i32(frame.sp + 0x70) = 0xD;
    i32(frame.sp + 0x6C) = -2;
    i32(frame.sp + 0x64) = 6;
    i32(frame.sp + 0x68) = 0;
    i32(frame.sp + 0x84) = 0x1B;
    i32(frame.sp + 0x78) = 6;
    i32(frame.sp + 0x80) = -1;
    i32(frame.sp + 0x7C) = 0;
    i32(frame.sp + 0x8C) = 0xE;
    i32(frame.sp + 0x90) = frame.sp + 0x20;
    i32(frame.sp + 0x98) = 0;
    i32(frame.sp + 0x94) = 0;
    i32(frame.sp + 0xA0) = 3;
    i32(frame.sp + 0xA4) = frame.sp + 0x40;
    i32(frame.sp + 0xA8) = 0x12;
    i32(frame.sp + 0xAC) = 0;
    i32(frame.sp + 0x88) = 0x41AB48 /* "buttons" */;
    i32(frame.sp + 0x9C) = 0x41AB50 /* "player" */;
    i32(frame.sp + 0xB4) = 8;
    i32(frame.sp + 0xB0) = 0x41AAF0;
    i32(frame.sp + 0xB8) = 0x29FB78;
    i32(frame.sp + 0xBC) = 2;
    i32(frame.sp + 0xC0) = 0;
    i32(frame.sp + 0x60) = 0x41AAF0;
    i32(frame.sp + 0x74) = 0x41AAF0;
    uint64_t v66 = u64(0x4A85B8);
    int32_t v67 = i32(0x4A85C0);
    u64(frame.sp + 0xC4) = u64(0x4A85B0);
    u64(frame.sp + 0xCC) = v66;
    i32(frame.sp + 0xD4) = v67;
    call(f_003A5FD0, 0x2C986C, frame.sp + 0x100, 0, 0x14);
    i32(frame.sp + 0x100) = b;
    i32(frame.sp + 0x104) = frame.sp + 0x60;
    u64(frame.sp + 0xE0) = u64(frame.sp + 0x100);
    u64(frame.sp + 0xE8) = u64(frame.sp + 0x108);
    i32(frame.sp + 0xF0) = i32(frame.sp + 0x110);
    int32_t v79 = call(f_00270C10, 0x2C98B0, frame.sp + 0xE0, -999, -999, 3);
    call(f_00274F20, 0x2C98C0, frame.sp + 0x20, 2);
    return ret(v79);
}
DECOMP_PORT(002C96C8, 0)

// MenuEvesStaticInit3
static void decomp_002C98E0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2C98F4, 0x4A85C8);
    i32(0x4A85B4) = 0x7B;
    i32(0x4A85A8) = 0x7F000000;
    i32(0x4A85B0) = 0;
    i32(0x4A85C0) = 0;
    i32(0x4A85B8) = 0;
    i32(0x4A85BC) = 0;
    return ret(0x4A85B0);
}
DECOMP_PORT(002C98E0, 0)

// MenuDoCarClassStandard
static void decomp_002C9930(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_002C96C8, 0x2C9944, self, 0x41AAF8 /* "carclass.lyt" */));
}
DECOMP_PORT(002C9930, 0)
