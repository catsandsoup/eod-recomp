// Lap races: race state of every car, lap crossings, finishing order, recovery.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_001095A0(void), f_00118E68(void), f_00119290(void), f_00125388(void), f_0012E870(void), f_0012F3C8(void), f_00138738(void);
void f_001387D8(void), f_00138978(void), f_001389B0(void), f_00138AD8(void), f_00138C60(void), f_00138D58(void), f_0013A2B0(void);
void f_0013A3A0(void), f_0013A950(void), f_0013AAE8(void), f_0013ABF0(void), f_0013B0D0(void), f_0013B210(void), f_0013B408(void);
void f_0013BB60(void), f_0013BBD8(void), f_0013D460(void), f_0013E2C8(void), f_0013E450(void), f_001476C8(void), f_00152EE8(void);
void f_0015F4C0(void), f_0015F5E8(void), f_0015F6F8(void), f_0015F770(void), f_001689E0(void), f_001741C0(void), f_001766E8(void);
void f_00176768(void), f_00176788(void), f_00176798(void), f_001767A8(void), f_00177388(void), f_001773B0(void), f_00178DB0(void);
void f_001795F8(void), f_00179920(void), f_00179A08(void), f_0018A950(void), f_0018A980(void), f_0018A9D8(void), f_0018AA88(void);
void f_001B07F8(void), f_001B0988(void), f_001B1318(void), f_001B14E8(void), f_001B1520(void), f_001B1590(void), f_001B15D0(void);
void f_001B61E8(void), f_001B6800(void), f_001B6D68(void), f_001B7560(void), f_001B78B8(void), f_001B7A00(void), f_001B7E58(void);
void f_001B7E78(void), f_001B8050(void), f_001B8370(void), f_001B9220(void), f_001B94B0(void), f_001B9578(void), f_001B9650(void);
void f_001B9ED0(void), f_001BA2B0(void), f_001BAF68(void), f_001BB000(void), f_001BB040(void), f_001BB280(void), f_001BB290(void);
void f_001BB4A0(void), f_001BB538(void), f_001BB680(void), f_001BB708(void), f_001BBE58(void), f_001BBEB8(void), f_001BC090(void);
void f_001BC490(void), f_001BC5F0(void), f_001BC5F8(void), f_001BC6A0(void), f_001BC740(void), f_001BC750(void), f_001BC7A8(void);
void f_001BC808(void), f_001BC878(void), f_001BF408(void), f_001BF8B0(void), f_001BF8C8(void), f_001BFA30(void), f_001D3F98(void);
void f_001D9290(void), f_001D9EC0(void), f_001DA130(void), f_001DA618(void), f_001DAE68(void), f_001DB360(void), f_00200C58(void);
void f_00201368(void), f_00201938(void), f_00203620(void), f_00203770(void), f_002042B8(void), f_00204330(void), f_00210F88(void);
void f_00210F98(void), f_00257050(void), f_002572E8(void), f_00257310(void), f_00257630(void), f_00257BB8(void), f_00267CB8(void);
void f_00267E00(void), f_00268660(void), f_002686E0(void), f_002A0F40(void), f_002A0F88(void), f_002A0FB0(void), f_002A1108(void);
void f_002CE180(void), f_002CE218(void), f_002DD128(void), f_00331DF0(void), f_00331E48(void), f_0034CB78(void), f_003A3CC8(void);
void f_003A5ECC(void), f_003A5FD0(void), f_003A6130(void), f_003A7068(void);
}
extern "C" int32_t eod_last_man_survivors(uint32_t driver, int32_t rank);  // src/last_man.cpp

using namespace decomp_lang;

static void decomp_001B4060(void) {
    const int32_t self = arg(0);
    return ret(self * 0x24 + 0x484EC8);
}
DECOMP_PORT(001B4060, 0)

static void decomp_001B4078(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001B4078, kDiffNoResult)

static void decomp_001B4080(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001B4080, kDiffNoResult)

static void decomp_001B4088(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    int32_t v34;
    int32_t v37;
    uint64_t v57;
    uint64_t v58;
    uint64_t v59;
    uint64_t v63;
    uint64_t v64;
    uint64_t v65;
    Num r77;
    int32_t v85;
    int32_t v95;
    int32_t v97;
    int32_t v98;
    int32_t v99;
    int32_t v100;
    int32_t v101;
    int32_t v102;
    int32_t v103;
    int32_t v104;
    int32_t v149;
    int32_t v152;
    int32_t v157;
    int32_t v161;
    int32_t v162;
    int32_t v165;
    int32_t v178;
    int32_t v180;
    int32_t v183;
    int32_t v192;
    int32_t v198;
    int32_t v217;
    int32_t v220;
    Num r229;
    Num r235;
    Num r236;
    call(f_001BF8B0, 0x1B40D0, 0xA, 0x1BB120);
    call(f_001BF8B0, 0x1B40E0, 0xD, 0x1BB180);
    call(f_001BF8B0, 0x1B40F0, 0xE, 0x1BB0F0);
    v34 = 0x484FD8;
    v37 = self;
    if (((self | 0x484FD8) & 7) == 0) {
        i32(frame.sp + 0x70) = self + 0x40;
        for (;;) {
            v63 = u64(v37 + 8);
            v64 = u64(v37 + 0x10);
            v65 = u64(v37 + 0x18);
            u64(v34) = u64(v37);
            u64(v34 + 8) = v63;
            u64(v34 + 0x10) = v64;
            u64(v34 + 0x18) = v65;
            v37 += 0x20;
            v34 += 0x20;
            if (v37 == i32(frame.sp + 0x70)) break;
        }
    } else {
        i32(frame.sp + 0x70) = self + 0x40;
        for (;;) {
            v57 = u64(v37 + 8);
            v58 = u64(v37 + 0x10);
            v59 = u64(v37 + 0x18);
            u64(v34) = u64(v37);
            u64(v34 + 8) = v57;
            u64(v34 + 0x10) = v58;
            u64(v34 + 0x18) = v59;
            v37 += 0x20;
            v34 += 0x20;
            if (v37 == i32(frame.sp + 0x70)) break;
        }
    }
    i32(v34) = i32(v37);
    f32(0x484FD4) = 60.0f;
    i32(0x485288) = -1;
    i32(0x3CE914) = 4;
    i32(0x485218) = 0;
    i32(0x485024) = 0;
    i32(0x485280) = 0;
    i32(0x485284) = 0;
    i32(0x48528C) = 0;
    i32(0x485020) = 0;
    i32(0x48539C) = 0;
    i32(0x4852C0) = 0;
    i32(0x484FD0) = 0;
    i32(0x485090) = 0;
    r77 = call_f(f_001DA130, 0x1B4288, kKeep, v34, 0x3D0000, 0x480000, 0x480000, 0x480000, 0x480000, 0x480000);
    v85 = 0xA2204;
    f32(kEventDeadline) = f32(0x3F0FF4);
    i32(kDriverCount) = 0;
    i32(kRaceLaps) = 0;
    i32(0x485390) = 0;
    i32(0x4853A0) = 0;
    v95 = 0x81;
    i32(0x4850A8) = i32(kRaceTick) + to_int(r77 * 59.94f);
    for (;;) {
        v97 = v95 - 2;
        v98 = v95 - 3;
        v99 = v95 - 4;
        v100 = v95 - 5;
        v101 = v95 - 6;
        v102 = v95 - 7;
        v103 = v95 - 8;
        v104 = v95 - 9;
        i32(v85) = v95;
        i32(v85 - 4) = v95 - 1;
        v95 -= 0xA;
        i32(v85 - 8) = v97;
        i32(v85 - 0xC) = v98;
        i32(v85 - 0x10) = v99;
        i32(v85 - 0x14) = v100;
        i32(v85 - 0x18) = v101;
        i32(v85 - 0x1C) = v102;
        i32(v85 - 0x20) = v103;
        i32(v85 - 0x24) = v104;
        v85 -= 0x28;
        if (v95 < 0) {
            i32(0x485080) = 0;
            i32(0x485084) = 0;
            call(f_003A5FD0, 0x1B4364, kDriverTable, 0, 0x208);
            call(f_003A5FD0, 0x1B4378, 0xC6400, 0, 0x204);
            call(f_003A5FD0, 0x1B438C, 0xC6610, 0, 0x204);
            call(f_003A5FD0, 0x1B43A0, 0xC6820, 0, 0x204);
            call(f_003A5FD0, 0x1B43B4, kContestRankA, 0, 0x208);
            call(f_0013A2B0, 0x1B43C4, frame.sp, 0, 4);
            v149 = call(f_0013ABF0, 0x1B43CC, frame.sp);
            v152 = i32(self + 0x14);
            i32(0x485028) = v149;
            v157 = (v152 >> 8) & 1;
            v161 = 0;
            v162 = v152;
            i32(0x4850A0) = v157;
            i32(0x4850A4) = (v152 >> 9) & 1;
            if (v157 == 0) {
                v165 = i32(0x484FEC);
                if (v165 != 0x4214 && v165 != 0x8000217 && v165 != 0x8000226 && v165 != 0x18802220) {
                    v178 = i32(0x4850A0);
                    if (v165 != 0x18802221) goto L1B4454;
                }
            }
            v161 = 1;
            v178 = i32(0x4850A0);
L1B4454:
            i32(0x485098) = v161;
            v180 = 0;
            if (v178 == 0) {
                v183 = i32(0x484FEC);
                if (v183 != 0x4214 && v183 != 0x9002223 && v183 != 0x8000217 && v183 != 0x8000226) {
                    v192 = i32(self + 0x24);
                    goto L1B44A4;
                }
            }
            v180 = 1;
            v192 = i32(self + 0x24);
L1B44A4:
            i32(0x48509C) = v180;
            if (v192 == 4 || i32(self + 0x18) == 0) i32(0x48509C) = 0;
            v198 = i32(0x4850A0);
            if (v162 != 0x4214) {
                if (v198 == 0 && v152 != 0x9002223) {
                    if (v152 != 0x8000217) {
                        i32(0x4850B4) = 0;
                        goto L1B451C;
                    }
                    i32(0x4850B4) = call(f_00152EE8, 0x1B4514);
                } else {
                    i32(0x4850B4) = call(f_001689E0, 0x1B44F8);
                }
            } else {
                i32(0x4850B4) = call(f_001476C8, 0x1B44D4);
            }
            v152 = i32(self + 0x14);
L1B451C:
            if ((v152 & 0x100000) != 0) {
                v217 = call(f_00125388, 0x1B4534, i32(self + 0x40));
                v220 = i32(v217 + 0x20);
                r229 = call_f_at(i32(i32(v220) + 0x28), 0x1B4550, v220, 0x3FCFA0 /* "shortcut_check_lon" */, Num(0.0f));
                r235 = r229 + 160.0f;
                r236 = f32(i32(frame.sp + 0x2C) + 0xC);
                f32(0x4850AC) = r229;
                f32(0x4850B0) = r235;
                if (r236 < r235) f32(0x4850B0) = r235 - r236;
            }
            f32(0x4852B8) = call_f(f_00138D58, 0x1B45A0, 0x3FCFB8 /* "pitlane_penalty1" */, Num(0.0f));
            f32(0x4852BC) = call_f(f_00138D58, 0x1B45B4, 0x3FCFD0 /* "pitlane_penalty2" */, Num(0.0f));
            i32(0x484FC8) = i32(0x484FE8);
            i32(0x484FCC) = 1;
            call(f_00257050, 0x1B45DC, self);
            call(f_00267CB8, 0x1B45E4);
            call(f_00203620, 0x1B45EC);
            return ret(call(f_0013BBD8, 0x1B45F8, frame.sp, 2));
        }
    }
}
DECOMP_PORT(001B4088, kDiffNoResult)

static void decomp_001B4630(void) {
    Frame frame(0xA0);
    int32_t v51;
    call(f_00204330, 0x1B4660);
    call(f_002686E0, 0x1B4668);
    call(f_002572E8, 0x1B4670);
    int32_t v22 = i32(0x4850B4);
    if (v22 != 0) call_at(i32(i32(v22) + 8), 0x1B4690, v22, 3);
    int32_t i = 0;
    if (i32(0xA2E00) > 0) {
        for (;;) {
            int32_t v43 = i32(i * 4 + kContestObjs);
            if (v43 == 0) {
                v51 = i32(0xA2E00);
            } else {
                call_at(i32(i32(v43) + 0x40), 0x1B46E4, v43, 3);
                v51 = i32(0xA2E00);
            }
            ++i;
            if (i >= v51) break;
        }
    }
    call(f_003A5FD0, 0x1B4724, kDriverTable, 0, 0x200);
    call(f_003A5FD0, 0x1B4734, 0xC6610, 0, 0x204);
    call(f_003A5FD0, 0x1B4744, 0xC6400, 0, 0x204);
    call(f_003A5FD0, 0x1B4754, kContestObjs, 0, 0x204);
    call(f_003A5FD0, 0x1B4764, 0xC6820, 0, 0x204);
    call(f_001BF408, 0x1B4770, 0x1BB120);
    call(f_001BF408, 0x1B477C, 0x1BB180);
    call(f_001BF408, 0x1B4788, 0x1BB0F0);
    i32(kDriverCount) = 0;
    i32(0x484FCC) = 0;
    i32(kRaceLaps) = 0;
    return ret(0x480000);
}
DECOMP_PORT(001B4630, kDiffNoResult)

static void decomp_001B47D0(void) {
    return tail(f_00210F88, 3);
}
DECOMP_PORT(001B47D0, kDiffNoResult)

static void decomp_001B47D8(void) {
    return tail(f_001BB538, 3, 1);
}
DECOMP_PORT(001B47D8, 0)

static void decomp_001B47E8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v135;
    int32_t v139;
    int32_t v14;
    int32_t v146;
    int32_t v149;
    int32_t v28;
    int32_t v34;
    int32_t v164;
    int32_t v37;
    int32_t v44;
    int32_t v172;
    int32_t v48;
    int32_t v63;
    int32_t v72;
    int32_t v75;
    int32_t v88;
    int32_t v98;
    int32_t v102;
    int32_t v109;
    int32_t v112;
    int32_t v127;
    v14 = i32(b + 0x1E0);
    if (call(f_002DD128, 0x1B4820, v14, 0x484FD8) == 0) {
        if (v14 == 0x54) {
            v135 = i32(0xC6600);
            v139 = call(f_0012E870, 0x1B48D0, 0xBC, 0x3FCFF0 /* "paceproxy" */);
            v146 = i32(0xC6600);
            i32(v139) = 0x3FDB48;
            v149 = call(f_0012E870, 0x1B48F4, 0x70, 0x3FCF88 /* "Deity:centerline" */);
            i32(v139 + 0xB0) = call(f_0013A2B0, 0x1B4904, v149, 1, 4);
            i32(v139 + 0xAC) = v146;
            i32(v139 + 0xB4) = b;
            call(f_001BC490, 0x1B4918, v139);
            i32(v135 * 4 + 0xC6400) = v139;
            i32(v139 + 0xB8) = 0;
            v164 = i32(0xC6600);
            i32(v139) = 0x3FDB00;
            v37 = i32(v164 * 4 + 0xC6400);
            i32(0xC6600) = v164 + 1;
        } else {
            if (v14 >= 0x55) {
                if (v14 == 0x55) {
                    v98 = i32(0xC6810);
                    v102 = call(f_0012E870, 0x1B496C, 0xBC, 0x3FD000 /* "wreckerproxy" */);
                    v109 = i32(0xC6810);
                    i32(v102) = 0x3FDB48;
                    v112 = call(f_0012E870, 0x1B4990, 0x70, 0x3FCF88 /* "Deity:centerline" */);
                    i32(v102 + 0xB0) = call(f_0013A2B0, 0x1B49A0, v112, 1, 4);
                    i32(v102 + 0xAC) = v109;
                    i32(v102 + 0xB4) = b;
                    call(f_001BC490, 0x1B49B4, v102);
                    i32(v98 * 4 + 0xC6610) = v102;
                    i32(v102 + 0xB8) = 0;
                    v127 = i32(0xC6810);
                    i32(v102) = 0x3FDAB8;
                    v37 = i32(v127 * 4 + 0xC6610);
                    i32(0xC6810) = v127 + 1;
                    goto L1B4AA0;
                }
                if (v14 == 0x56) {
                    v63 = call(f_0012E870, 0x1B4A18, 0xBC, 0x3FD020 /* "TrailerProxy" */);
                    v72 = i32(0xC6A20);
                    i32(v63) = 0x3FDB48;
                    v75 = call(f_0012E870, 0x1B4A44, 0x70, 0x3FCF88 /* "Deity:centerline" */);
                    i32(v63 + 0xB0) = call(f_0013A2B0, 0x1B4A54, v75, 1, 4);
                    i32(v63 + 0xAC) = v72;
                    i32(v63 + 0xB4) = b;
                    call(f_001BC490, 0x1B4A68, v63);
                    v88 = i32(0xC6A20);
                    v37 = v63;
                    i32(v88 * 4 + 0xC6820) = v37;
                    i32(0xC6A20) = v88 + 1;
                    i32(v63) = 0x3FDA70;
                    goto L1B4AA0;
                }
                v44 = v14;
            } else {
                if (v14 == 0x53) {
                    v48 = call(f_0012E870, 0x1B49F4, 4, 0x3FD010 /* "NullProxy" */);
                    v37 = v48;
                    i32(v48) = 0x3FDB90;
                    goto L1B4AA0;
                }
                v44 = v14;
            }
            call(f_00331DF0, 0x1B4A9C, 0x3FD030 /* "Don't have proxy for car type %d" */, v44);
            v37 = 0;
        }
    } else {
        i32(kDriverCount) = self + 1;
        v28 = call(f_0012E870, 0x1B4850, 0x15C, 0x3FCFE8 /* "proxy" */);
        v34 = call(f_001B8050, 0x1B4860, v28, b, self);
        i32(self * 4 + kDriverTable) = v34;
        v37 = v34;
    }
L1B4AA0:
    v172 = i32(0xA2E00);
    i32(v172 * 4 + kContestObjs) = v37;
    i32(0xA2E00) = v172 + 1;
    return ret(v37);
}
DECOMP_PORT(001B47E8, 0)

static void decomp_001B4AE8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v24;
    int32_t i = 0;
    if (i32(0xC6810) > 0) {
        int32_t v19 = 0xC6610;
        for (;;) {
            int32_t v20 = i32(v19);
            v24 = i * 4;
            int32_t v25 = call_at(i32(i32(v20) + 0x1C), 0x1B4B44, v20);
            ++i;
            if (i32(v25 + 0x1DC) == self) {
                i32(i32(v24 + 0xC6610) + 0xB8) = b;
                return ret(v24 + 0xC6610);
            }
            v19 += 4;
            if (i >= i32(0xC6810)) break;
        }
    }
    return tail(frame, f_00331DF0, 0x3FD058 /* "DeityRegisterWrecker: Can't find wrecker for car %d!" */, self);
}
DECOMP_PORT(001B4AE8, 0)

static void decomp_001B4BD0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v24;
    int32_t i = 0;
    if (i32(0xC6600) > 0) {
        int32_t v19 = 0xC6400;
        for (;;) {
            int32_t v20 = i32(v19);
            v24 = i * 4;
            int32_t v25 = call_at(i32(i32(v20) + 0x1C), 0x1B4C2C, v20);
            ++i;
            if (i32(v25 + 0x1DC) == self) {
                i32(i32(v24 + 0xC6400) + 0xB8) = b;
                return ret(v24 + 0xC6400);
            }
            v19 += 4;
            if (i >= i32(0xC6600)) break;
        }
    }
    return tail(frame, f_00331DF0, 0x3FD090 /* "DeityRegisterPaceCar: Can't find pacecar for car %d!" */, self);
}
DECOMP_PORT(001B4BD0, 0)

static void decomp_001B4CB8(void) {
    Frame frame(0x260);
    int32_t v132;
    int32_t v136;
    int32_t k;
    int32_t v139;
    int32_t i;
    int32_t v27;
    int32_t v49;
    int32_t v50;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    int32_t v58;
    int32_t v59;
    int32_t v61;
    int32_t v67;
    int32_t j;
    int32_t v78;
    int32_t v85;
    int32_t v88;
    int32_t v89;
    int32_t mode_state;
    int32_t mode_state2;
    int32_t v122;
    i32(0x485094) = 0;
    if ((call(f_001767A8, 0x1B4CE0) & 0x2000) != 0 || i32(0x485084) == 0) {
        call(f_00331E48, 0x1B4D14, 0x3FD0C8 /* "deity: init weekend" */);
        i32(0x485084) = 1;
        i = 0;
        i32(0x485080) = 0;
        if (i32(kDriverCount) > 0) {
            v27 = i * 4;
            for (;;) {
                ++i;
                call(f_001BB4A0, 0x1B4D4C, i32(v27 + kDriverTable));
                v27 = i * 4;
                if (i >= i32(kDriverCount)) break;
            }
        }
    }
    call(f_00176788, 0x1B4D70);
    if (i32(0x485080) == 0) {
        call(f_00331E48, 0x1B4D84, 0x3FD0E0 /* "deity: doing fake qualify" */);
        call(f_00176798, 0x1B4D8C);
        v49 = i32(kDriverCount);
        i32(0x485080) = 1;
        v50 = 0;
        if (v49 > 0) {
            v52 = frame.sp;
            v53 = v49 & 3;
            if (v49 > 0) {
                v54 = v50 + 1;
                if (v53 == 0) goto L1B4E04;
                if (v53 < 2) {
                    i32(v52) = v50;
                    goto L1B4DEC;
                }
                if (v53 < 3) {
                    i32(v52) = v50;
                } else {
                    i32(frame.sp) = 0;
                    v52 = frame.sp + 4;
                    v50 = 1;
                    i32(v52) = 1;
                }
                v52 += 4;
                ++v50;
            }
            i32(v52) = v50;
L1B4DEC:
            ++v50;
            v52 += 4;
            if (v50 >= v49) goto L1B4E2C;
L1B4E00:
            for (;;) {
                v54 = v50 + 1;
                break;
            }
L1B4E04:
            i32(v52) = v50;
            v58 = v50 + 2;
            v59 = v50 + 3;
            i32(v52 + 4) = v54;
            v50 += 4;
            i32(v52 + 8) = v58;
            i32(v52 + 0xC) = v59;
            v52 += 0x10;
            if (v50 < v49) goto L1B4E00;
        }
L1B4E2C:
        v61 = call(f_00176768, 0x1B4E34);
        v67 = i32(kDriverCount);
        if ((i32(v61 + 0x14) & 0x10000) == 0) {
            call(f_003A6130, 0x1B4E60, frame.sp, i32(kDriverCount), 4, 0x1BBD88);
            v67 = i32(kDriverCount);
        }
        j = 0;
        if (v67 > 0) {
            v78 = j * 4;
            for (;;) {
                i32(i32(frame.sp + v78) * 4 + kContestOrder) = j;
                ++j;
                v78 = j * 4;
                if (j >= v67) break;
            }
        }
        v85 = i32(kDriverCount);
        if (v85 > 0) {
            v88 = (0 - v85) & 3;
            v89 = v85;
            if (v88 != 0) {
                if (v88 < 3) v89 = (1 < v88 ? v85 : v85 - 1) - 1;
                --v89;
                if (v89 == 0) goto L1B4EFC;
            }
            for (;;) {
                v89 -= 4;
                if (v89 == 0) break;
            }
        }
    }
L1B4EFC:
    mode_state = call(f_00176798, 0x1B4F04);
    if (mode_state == 1) {
        v122 = call(f_001795F8, 0x1B4F60);
        v132 = call_at(i32(i32(v122) + 0x20), 0x1B4F7C, v122, 0x3FD100 /* "qualify_laps" */, 1);
        i32(0x485080) = mode_state;
        i32(kRaceLaps) = v132;
    } else {
        if (mode_state >= 2) {
            if (mode_state == 2) {
                i32(kRaceLaps) = i32(0x484FF8);
                goto L1B4FA0;
            }
        } else if (mode_state == 0) {
            i32(kRaceLaps) = 0xC8;
            goto L1B4FA0;
        }
        mode_state2 = call(f_00176798, 0x1B4F94);
        call(f_00331DF0, 0x1B4FA0, 0x3FD110 /* "deity: Unrecognized race mode %d" */, mode_state2);
    }
L1B4FA0:
    v136 = i32(kDriverCount);
    k = 0;
    if (v136 > 0) {
        v139 = k * 4;
        for (;;) {
            ++k;
            call(f_001BBEB8, 0x1B4FCC, i32(v139 + kDriverTable));
            v136 = k < i32(kDriverCount);
            v139 = k * 4;
            if (v136 == 0) break;
        }
    }
    return ret(v136);
}
DECOMP_PORT(001B4CB8, kDiffNoResult)

static void decomp_001B5000(void) {
    Frame frame(0xA0);
    i32(0x3CE914) = 4;
    f32(0x484FD4) = 60.0f;
    int32_t i = 0;
    i32(0x485218) = 0;
    i32(0x485024) = 0;
    i32(0x485288) = -1;
    i32(0x48528C) = 0;
    i32(0x485020) = 0;
    i32(0x48539C) = 0;
    i32(0x4852C0) = 0;
    i32(0x484FD0) = 0;
    i32(0x485090) = 0;
    i32(0x485280) = 0;
    i32(0x485284) = 0;
    Num r34 = call_f(f_001DA130, 0x1B50B4, kKeep, 0x480000, 0x480000, 0x480000, -1, 0x480000, 0x480000, 0x480000);
    i32(0x4850A8) = i32(kRaceTick) + to_int(r34 * 59.94f);
    call(f_001BB538, 0x1B50EC, 1, 1);
    i32(0x4852A4) = 1;
    if (i32(kDriverCount) > 0) {
        for (;;) {
            int32_t v61 = i32(i * 4 + kDriverTable);
            ++i;
            call_at(i32(i32(v61) + 8), 0x1B5138, v61);
            if (i >= i32(kDriverCount)) break;
        }
    }
    int32_t j = 0;
    if (i32(0xC6600) > 0) {
        int32_t v78 = 0xC6400;
        int32_t v79 = i32(0xC6400);
        for (;;) {
            ++j;
            v78 += 4;
            call_at(i32(i32(v79) + 8), 0x1B5194, v79);
            if (j >= i32(0xC6600)) break;
            v79 = i32(v78);
        }
    }
    int32_t k = 0;
    if (i32(0xC6810) > 0) {
        int32_t v92 = 0xC6610;
        int32_t v93 = i32(0xC6610);
        for (;;) {
            ++k;
            v92 += 4;
            call_at(i32(i32(v93) + 8), 0x1B51D4, v93);
            if (k >= i32(0xC6810)) break;
            v93 = i32(v92);
        }
    }
    int32_t m = 0;
    if (i32(0xC6A20) > 0) {
        int32_t v106 = 0xC6820;
        int32_t v107 = i32(0xC6820);
        for (;;) {
            ++m;
            v106 += 4;
            call_at(i32(i32(v107) + 8), 0x1B5214, v107);
            if (m >= i32(0xC6A20)) break;
            v107 = i32(v106);
        }
    }
    int32_t n = 0;
    call(f_001BB708, 0x1B522C);
    int32_t v120 = i32(kDriverCount);
    if (v120 > 0) {
        int32_t v123 = kContestRankA;
        int32_t v124 = v120 * 4;
        int32_t v125 = kContestRankB;
        int32_t v127 = kDriverTable;
        int32_t v128 = v124 + kContestRankB;
        int32_t v129 = v124 + kContestRankA;
        for (;;) {
            int32_t v130 = i32(v127);
            int32_t v134 = call_at(i32(i32(v130) + 0x10), 0x1B526C, v130);
            ++n;
            if (i32(v134 + 0x58) != 0) {
                v128 -= 4;
                v129 -= 4;
                --v120;
                int32_t v139 = i32(v129);
                int32_t v140 = i32(v125);
                int32_t v141 = i32(v123);
                i32(v125) = i32(v128);
                i32(v123) = v139;
                i32(v128) = v140;
                i32(v129) = v141;
            }
            v123 += 4;
            v125 += 4;
            v127 += 4;
            if (n >= v120) break;
        }
    }
    int32_t v145 = i32(kContestRankA);
    i32(0x4853A0) = 0;
    i32(0x485288) = v145;
    i32(0x485280) = v145;
    call(f_00210F88, 0x1B52DC, 0);
    int32_t v151 = call(f_002CE180, 0x1B52E4);
    Num r154 = f32(kRaceClock);
    if (v151 != 0) {
        call(f_001BC090, 0x1B5318, Num(r154 + 60.0f));
    } else {
        call(f_001BC090, 0x1B5300, Num(r154 + 0.033366702f));
    }
    if (call(f_001095A0, 0x1B5324, 0x484FD8) == 0 || call(f_00176798, 0x1B5334) != 2) call(f_001BB538, 0x1B5348, 0, 1);
    call(f_001B7560, 0x1B5350, 0);
    call(f_001B7560, 0x1B5358, 0);
    call(f_001B7560, 0x1B5360, 0);
    call(f_001B7560, 0x1B5368, 0);
    call(f_001B7560, 0x1B5370, 0);
    call(f_001B7560, 0x1B5378, 0);
    call(f_001B7560, 0x1B5380, 0);
    call(f_001B7560, 0x1B5388, 0);
    call(f_001B7560, 0x1B5390, 0);
    call(f_001B7560, 0x1B5398, 0);
    call(f_001B7560, 0x1B53A0, 0);
    call(f_001B7560, 0x1B53A8, 0);
    call(f_001B7560, 0x1B53B0, 0);
    call(f_001B7560, 0x1B53B8, 0);
    call(f_001B7560, 0x1B53C0, 0);
    call(f_001B7560, 0x1B53C8, 0);
    call(f_001B7560, 0x1B53D0, 0);
    call(f_001B7560, 0x1B53D8, 0);
    call(f_001B7560, 0x1B53E0, 0);
    call(f_001B7560, 0x1B53E8, 0);
    int32_t v271 = i32(i32(i32(0x485280) * 4 + kDriverTable) + 0x40);
    i32(0x48529C) = -1;
    i32(0x485284) = v271;
    call(f_001BB040, 0x1B5420, kKeep, -1, 0x480000);
    call(f_001B7A00, 0x1B5428);
    i32(0x485210) = 0;
    call(f_00257310, 0x1B5438);
    call(f_00268660, 0x1B5440);
    int32_t v287 = call(f_002042B8, 0x1B5448);
    int32_t v291 = i32(0x4850B4);
    if (v291 != 0) v287 = call_at(i32(i32(v291) + 0x28), 0x1B5468, v291, kKeep, 0x480000);
    return ret(v287);
}
DECOMP_PORT(001B5000, kDiffNoResult)

static void decomp_001B54A0(void) {
    return tail(f_001BB538, 0, 1);
}
DECOMP_PORT(001B54A0, 0)

static void decomp_001B54B0(void) {
    Frame frame(0xB0);
    int32_t v142;
    int32_t v143;
    int32_t slot;
    int32_t v151;
    int32_t v25;
    int32_t mode_state;
    int32_t v31;
    int32_t v32;
    int32_t i;
    int32_t v36;
    int32_t v43;
    int32_t v173;
    Num r46;
    Num r50;
    int32_t v52;
    int32_t v55;
    int32_t v56;
    int32_t v59;
    int32_t v62;
    int32_t v68;
    int32_t v71;
    int32_t v74;
    int32_t v75;
    int32_t v81;
    int32_t v84;
    int32_t v93;
    int32_t v97;
    int32_t v101;
    Num r117;
    slot = call(f_00179920, 0x1B54F0, -1);
    if (call(f_002CE180, 0x1B54FC) != 0 || ~slot == 0) return tail(frame, f_001B7560, 1);
    v25 = 0;
    mode_state = call(f_00176798, 0x1B5554);
    v31 = i32(kDriverCount);
    v32 = mode_state == 1;
    i = 0;
    if (v31 > 0) {
        for (;;) {
            v36 = i * 4;
            ++i;
            v25 = i32(i32(v36 + kDriverTable) + 0x34) != 0 ? 1 : v25;
            if (i >= v31) break;
        }
    }
    v43 = 0;
    r46 = call_f(f_0015F4C0, 0x1B55B0);
    r50 = f32(kRaceClock);
    if (i32(kDriverCount) > 0) {
        for (;;) {
            v52 = v43 * 4;
            v55 = i32(v52 + kDriverTable);
            v56 = i32(v55 + 4);
            v59 = call(f_001BB000, 0x1B55E8, v56);
            v62 = i32(v55 + 0x34);
            if (v62 == 0 && i32(0x4850A0) != 0) {
                v68 = i32(v56 + 0x1E0);
                if (v68 == 0x51) {
                    v71 = i32(v55 + 0x40);
                    v74 = v71 == 0 ? 1 : v71;
                    v75 = i32(kRaceLaps);
                    if (v32 == 0) {
                        if (v25 == 0) {
                            if (i32(i32(v52 + kDriverTable) + 0x20) == 0) {
                                v81 = i32(0x485284) - v74;
                                v75 -= -1 >= v81 ? 0 : v81;
                            }
                        } else {
                            v75 = v74;
                        }
                        v84 = v75 < v74;
                        if (v59 == 0) goto L1B5684;
                        v75 = call_at(i32(i32(v59) + 0x14), 0x1B5678, v59, v59, v62) != 0 ? v74 - 1 : v75;
                    }
                    v84 = v75 < v74;
L1B5684:
                    v93 = v43 + 1;
                    if (v84 != 0) {
                        v142 = i32(kRaceLaps);
                        v143 = v43;
                    } else {
                        for (;;) {
                            if (v32 == 0) {
                                r117 = call_f(f_0015F6F8, 0x1B56DC, v43);
                                if (v74 == 1) r117 += r46;
                                if (v25 != 0) r117 = max(r117, r50 - f32(i32(v52 + kDriverTable) + 0x28) + (to_float(v43) * 0.1f + 2.5f));
                                call(f_001B07F8, 0x1B574C, v43, v74, -1, 1, r117);
                                ++v74;
                            } else {
                                v97 = i32(v52 + kDriverTable);
                                v101 = call_at(i32(i32(v97) + 0x10), 0x1B56B4, v97);
                                call(f_001B07F8, 0x1B56CC, v43, v74, -1, 1, Num(f32(v101 + 0x3C)));
                                ++v74;
                            }
                            v142 = i32(kRaceLaps);
                            if (v75 < v74) {
                                v143 = v43;
                                break;
                            }
                        }
                    }
                    call(f_001B0988, 0x1B577C, v143, v142 - v75, i32(v55 + 0x74), 1);
                    goto L1B57C4;
                }
                v93 = v43 + 1;
                if (v68 != 0x50) goto L1B57C4;
                v151 = i32(v55 + 0x40);
                call(f_001B0988, 0x1B57BC, v43, i32(kRaceLaps) + 1 - (v62 < v151 ? v151 : 1), i32(v55 + 0x74), 1);
            }
            v93 = v43 + 1;
L1B57C4:
            v43 = v93;
            if (v43 >= i32(kDriverCount)) break;
        }
    }
    call(f_001B7560, 0x1B57E0, 1);
    v173 = i32(0x4850A0);
    if (v173 != 0) v173 = call(f_00201938, 0x1B5804, kContestRankA, i32(kDriverCount), 0);
    return ret(v173);
}
DECOMP_PORT(001B54B0, kDiffNoResult)

static void decomp_001B6070(void) {
    Frame frame(0x70);
    int32_t v9 = call(f_001BFA30, 0x1B6094);
    if (v9 == 0) {
        v9 = call(f_001766E8, 0x1B60A4);
        if (v9 == 0) {
            call(f_001B7E78, 0x1B60B4);
            int32_t i = 0;
            if (i32(0x485210) > 0) {
                int32_t v28 = i * 8;
                for (;;) {
                    int32_t v33 = i32(0x485298) - i;
                    ++i;
                    i32(i32(i32(v28 + 0x485170) * 4 + kDriverTable) + 0x30) = v33 + 0x15;
                    v28 = i * 8;
                    if (i >= i32(0x485210)) break;
                }
            }
            call(f_001B7E58, 0x1B6130);
            int32_t j = 0;
            if (i32(0x485210) > 0) {
                for (;;) {
                    int32_t v50 = j * 8;
                    ++j;
                    call(f_001B9650, 0x1B6174, i32(i32(v50 + 0x485170) * 4 + kDriverTable), kDriverTable, Num(f32(v50 + 0x485174)));
                    if (j >= i32(0x485210)) break;
                }
            }
            i32(0x485210) = 0;
            call(f_001B6D68, 0x1B6190);
            call(f_00203770, 0x1B6198);
            call(f_00267E00, 0x1B61A0);
            v9 = call(f_00200C58, 0x1B61A8);
            int32_t v76 = i32(0x4850B4);
            if (v76 != 0) v9 = call_at(i32(i32(v76) + 0x24), 0x1B61C4, v76);
        }
    }
    return ret(v9);
}
DECOMP_PORT(001B6070, kDiffNoResult)

static void decomp_001B61E8(void) {
    Frame frame(0x30);
    int32_t v52;
    if (((call(f_001767A8, 0x1B6204) >> 8) & 1) != 0) {
        int32_t v13 = i32(0x485288);
        if (v13 >= 0) {
            Num r21 = f32(i32(i32(v13 * 4 + kDriverTable) + 0xE8) + 0x4C);
            int32_t v27 = i32(i32(0x485288) * 4 + kDriverTable);
            int32_t v32 = call_at(i32(i32(v27) + 0x18), 0x1B6270, v27, v27, 0x480000);
            Num r37 = f32(kRaceClock);
            Num r38 = f32(0x485390);
            Num r41 = f32(i32(v32 + 0x2C) + 0xC);
            Num r44 = call_f(f_001387D8, 0x1B6290);
            v52 = 0;
            if (r41 < r21 + call_f(f_00138C60, 0x1B6298) * (r44 - (r37 - r38))) return ret(v52);
        }
    }
    v52 = 1;
    return ret(v52);
}
DECOMP_PORT(001B61E8, 0)

static void decomp_001B62D0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v15;
    if (call(f_002DD128, 0x1B62FC, i32(self + 0x1E0), 0x484FD8) != 0) {
        int32_t v19 = 1;
        if (!(f32(self + 0x74) < 0.0f)) v19 = 0;
        int32_t v20 = i32(self + 0x260);
        int32_t v24 = 1;
        int32_t v25 = call_at(i32(i32(v20) + 0x18), 0x1B633C, v20);
        int32_t v36 = i32(v25 + 0x24);
        if (!(f32(i32(v25) + 0x28) * 0.5f < abs(f32(v25 + 0x44)))) v24 = 0;
        int32_t v38 = call(f_0018A9D8, 0x1B6374);
        int32_t v42 = i32(self + 0x1E0);
        int32_t v44 = 0;
        if (i32(self + 0x1BA8) >= 2) {
            if (v42 == 0x51) {
                v44 = 1;
            } else if (v19 != 0) {
                v44 = 1;
            } else if (v36 != 0) {
                v44 = 1;
            } else if (v24 != 0) {
                v44 = 1;
            } else {
                v15 = v44;
                if (v38 == 0) return ret(v15);
                v44 = 1;
            }
        }
        v15 = v44;
    } else {
        v15 = 0;
    }
    return ret(v15);
}
DECOMP_PORT(001B62D0, 0)

static void decomp_001B63E8(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r130;
    Num r133;
    Num r135;
    Num r138;
    int32_t j;
    int32_t v24;
    Num r156;
    int32_t v33;
    int32_t v163;
    int32_t v164;
    int32_t v165;
    int32_t i;
    int32_t v169;
    Num r170;
    int32_t v45;
    Num r174;
    Num r176;
    int32_t v53;
    Num r183;
    int32_t v187;
    int32_t v61;
    int32_t v62;
    int32_t v204;
    int32_t v77;
    int32_t v79;
    int32_t v80;
    Num r81;
    int32_t v82;
    Num r83;
    int32_t v84;
    int32_t v85;
    int32_t v86;
    int32_t v88;
    Num r89;
    Num r105;
    Num chance;
    Num r116;
    int32_t v126;
    v24 = i32(self * 4 + kDriverTable);
    if (v24 != 0) {
        i = 0;
        v45 = call_at(i32(i32(v24) + 0x18), 0x1B6490, v24, b);
        i16(frame.sp + 0x40) = -1;
        v53 = self;
L1B64B0:
        for (;;) {
            if (call(f_001D9EC0, 0x1B64BC, v53, frame.sp, i) == 0) {
                v61 = i32(0x4850B4);
                if (v61 != 0) {
                    v62 = i32(v61);
                    if (call_at(i32(v62 + 0x2C), 0x1B6694, v61, frame.sp, self, i32(v24 + 0x154), i) != 0) goto L1B669C;
                }
                v77 = i32(v45 + 8);
                u64(frame.sp + 0x50) = u64(v45);
                i32(frame.sp + 0x58) = v77;
                v79 = i32(frame.sp + 0x58);
                v80 = i32(frame.sp + 0x50);
                r81 = to_float(i) * 0.125f + -0.5f;
                f32(frame.sp + 0x54) = r81;
                if (v79 != 0) {
                    v82 = i32(v80 + 0x38);
                    r83 = r81;
                    if (v82 != 0) {
                        v84 = v80 + 0x28;
                        v85 = frame.sp + 0x50;
                        v86 = i32(v82);
                        for (;;) {
                            if (v86 != 0) {
                                v82 = i32(v82 + 4);
                            } else {
                                if (i32(v82 + 8) == v79) {
                                    v88 = i32(v82 + 0xC);
                                    goto L1B6568;
                                }
                                v82 = i32(v82 + 4);
                            }
                            if (v82 == 0) {
                                v88 = i32(v80 + 0x14);
                                goto L1B6568;
                            }
                            v86 = i32(v82);
                        }
                    }
                }
                r83 = r81;
                v84 = v80 + 0x28;
                v85 = frame.sp + 0x50;
                v88 = i32(v80 + 0x14);
L1B6568:
                r89 = f32(v84);
                r105 = (r89 + (f32(v88 + 0x28) - r89) * r83) * 0.5f - 4.0f;
                chance = call_f(f_0012F3C8, 0x1B65B0, 4, Num(0.3f), Num(1.0f));
                if (call(f_0013E2C8, 0x1B65BC, i32(frame.sp + 0x50)) == 1) {
                    r116 = r105 * chance;
                } else {
                    r116 = r105 * -chance;
                }
                call(f_001D9290, 0x1B65DC, frame.sp, v85, r116);
                v126 = call_at(i32(i32(v24) + 0x10), 0x1B65EC, v24);
                r130 = f32(frame.sp + 0x18);
                if (i32(v126 + 0x7C) == 0) {
                    f32(frame.sp + 0x30) = r130 * 6.6666665f;
                    f32(frame.sp + 0x34) = f32(frame.sp + 0x1C) * 6.6666665f;
                    f32(frame.sp + 0x38) = f32(frame.sp + 0x20) * 6.6666665f;
                } else {
                    r133 = -r130;
                    r135 = -f32(frame.sp + 0x1C);
                    r138 = -f32(frame.sp + 0x20);
                    f32(frame.sp + 0x18) = r133;
                    f32(frame.sp + 0x1C) = r135;
                    f32(frame.sp) = -f32(frame.sp);
                    f32(frame.sp + 4) = -f32(frame.sp + 4);
                    f32(frame.sp + 8) = -f32(frame.sp + 8);
                    f32(frame.sp + 0x30) = r133 * -6.6666665f;
                    f32(frame.sp + 0x34) = r135 * -6.6666665f;
                    f32(frame.sp + 0x38) = r138 * -6.6666665f;
                    f32(frame.sp + 0x20) = r138;
                }
            }
L1B669C:
            j = 0;
            r156 = call_f(f_0034CB78, 0x1B66B0, i32(i32(v24 + 4) + 0x3D0));
            if (i32(kDriverCount) > 0) {
                v163 = kDriverTable;
                for (;;) {
                    v164 = i32(v163);
                    if (j == self) {
                        v187 = i32(kDriverCount);
                    } else {
                        v165 = i32(v164 + 4);
                        v169 = i32(v165 + 0x3D0);
                        r170 = f32(v165 + 0x88) - f32(frame.sp + 0x24);
                        f32(frame.sp + 0x60) = r170;
                        r174 = f32(v165 + 0x8C) - f32(frame.sp + 0x28);
                        f32(frame.sp + 0x64) = r174;
                        r176 = f32(v165 + 0x90) - f32(frame.sp + 0x2C);
                        f32(frame.sp + 0x68) = r176;
                        r183 = call_f(f_0034CB78, 0x1B6728, v169);
                        v187 = i32(kDriverCount);
                        if (sqrt(r170 * r170 + r174 * r174 + r176 * r176) - (r156 + 1.0f) - r183 < 0.0f) {
                            ++i;
                            if (i >= 8) break;
                            v53 = self;
                            goto L1B64B0;
                        }
                    }
                    ++j;
                    v163 += 4;
                    if (j >= v187) break;
                }
            }
            call_at(i32(i32(b + 0x98) + 0x50), 0x1B6784, b, frame.sp);
            call(f_0018AA88, 0x1B678C);
            v204 = call(f_00176768, 0x1B6794);
            if ((i32(v204 + 0x14) & 0x8800) != 0) call(f_001DAE68, 0x1B67AC, self);
            call(f_001BC6A0, 0x1B67B4, v24);
            v33 = 1;
            break;
        }
    } else {
        call(f_00331E48, 0x1B645C, 0x3FD2A0 /* "DeityTeleportToLine(%d): no such proxy" */, self);
        v33 = 0;
    }
    return ret(v33);
}
DECOMP_PORT(001B63E8, 0)

static void decomp_001B6800(void) {
    Frame frame(0x40);
    int32_t v0;
    Num r34;
    int32_t v3;
    Num r68;
    int32_t v40;
    Num r73;
    int32_t v44;
    Num r78;
    int32_t v53;
    int32_t v57;
    Num r63;
    v0 = 0x480000;
    v3 = i32(0x4852A0);
    if (v3 != 0) {
        v0 = 3;
        if (v3 != 3) {
            if (i32(0x485284) == 0) {
                if (call(f_001B61E8, 0x1B6840) != 0) {
                    v0 = 0x480000;
                    goto L1B687C;
                }
                if (i32(0x485284) == 0) goto L1B6868;
            }
            if (i32(0x4852C0) != 0) {
                v0 = 0x480000;
                goto L1B687C;
            }
L1B6868:
            if (i32(0x4850A4) == 0) {
                v0 = 0x480000;
                goto L1B69A8;
            }
            v0 = 0x480000;
L1B687C:
            if (i32(v0 + 0x50A4) != 0) {
                v0 = i32(0x4850A8) - i32(kRaceTick);
                r34 = to_float(v0) * 0.016683351f;
                return ret_f(r34, v0);
            }
            v0 = i32(0x485288);
            if (v0 >= 0) {
                if (i32(0xC6600) != 0) {
                    v40 = i32(0xC6400);
                    v44 = call_at(i32(i32(v40) + 0x10), 0x1B68EC, v40);
                    if (i32(v44 + 0x58) == 0) {
                        v0 = i32(0x485288);
                        goto L1B69A8;
                    }
                }
                v53 = i32(i32(0x485288) * 4 + kDriverTable);
                v57 = call_at(i32(i32(v53) + 0x18), 0x1B6928, v53);
                r63 = call_f(f_00138978, 0x1B6930);
                r68 = r63 - f32(v57 + 0x4C);
                r73 = f32(i32(i32(i32(0x485288) * 4 + kDriverTable) + 4) + 0x1B5C);
                if (0.0f < r68) {
                    v0 = 0x480000;
                    if (0.44444445f < r73) {
                        r78 = r68 / r73;
                        r34 = f32(v0 + 0x4FD4);
                        if (!(r78 < r34)) return ret_f(r34, v0);
                        f32(v0 + 0x4FD4) = r78;
                        goto L1B69A0;
                    }
                }
                v0 = 0x480000;
L1B69A0:
                r34 = f32(v0 + 0x4FD4);
                return ret_f(r34, v0);
            }
L1B69A8:
            r34 = 60.0f;
            return ret_f(r34, v0);
        }
    }
    r34 = 0.0f;
    return ret_f(r34, v0);
}
DECOMP_PORT(001B6800, kDiffFloatRet | kDiffNoResult)

static void decomp_001B69D8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v6 = i32(0x4852A0);
    int32_t v7 = i32(0x485280);
    i32(self + 0x10D0) = i32(0x485284);
    i32(self + 0x10D4) = v7;
    i32(self + 0x10EC) = v6;
    uint64_t v24 = u64(0x4852D0);
    int32_t v25 = i32(0x4852D8);
    u64(self + 0x1104) = u64(0x4852C8);
    u64(self + 0x110C) = v24;
    i32(self + 0x1114) = v25;
    uint64_t v27 = u64(0x485218);
    uint64_t v28 = u64(0x485220);
    int32_t v29 = i32(0x485228);
    u64(self + 0x1118) = v27;
    u64(self + 0x1120) = v28;
    i32(self + 0x1128) = v29;
    int32_t v35 = i32(0x4852A4);
    i32(self + 0x10DC) = i32(0x485024);
    i32(self + 0x10F0) = v35;
    i32(self + 0x112C) = 0;
    int32_t v38 = i32(0x4852B0);
    i32(self + 0x10F4) = i32(0x4852A8);
    i32(self + 0x10FC) = v38;
    int32_t v40 = i32(0x4852B4);
    i32(self + 0x10F8) = i32(0x4852AC);
    i32(self + 0x1100) = v40;
    Num r42 = f32(kEventDeadline);
    f32(self + 0x10E0) = f32(0x485390);
    f32(self + 0x10E4) = r42;
    Num r45 = call_f(f_001B6800, 0x1B6AE8, kKeep, 0x480000, 0x480000, 0x480000, 0x4852A8, 0x4852B0, v27);
    int32_t v46 = i32(kRaceLaps);
    f32(self + 0x10E8) = r45;
    i32(self + 0x10D8) = v46;
    int32_t v48 = 0;
    if (i32(kDriverCount) > 0) {
        for (;;) {
            int32_t v58 = i32(v48 * 4 + kDriverTable);
            int32_t v59 = v48 * 0xA8 + self + 0x3980;
            int32_t v60 = v58 + 0x40;
            if (((v60 | v59) & 7) == 0) {
                v65 = v48 + 1;
                for (;;) {
                    uint64_t v71 = u64(v60 + 8);
                    uint64_t v72 = u64(v60 + 0x10);
                    uint64_t v73 = u64(v60 + 0x18);
                    u64(v59) = u64(v60);
                    u64(v59 + 8) = v71;
                    u64(v59 + 0x10) = v72;
                    u64(v59 + 0x18) = v73;
                    v60 += 0x20;
                    v59 += 0x20;
                    if (v60 == v58 + 0xE0) break;
                }
            } else {
                v65 = v48 + 1;
                for (;;) {
                    uint64_t v67 = u64(v60 + 8);
                    uint64_t v68 = u64(v60 + 0x10);
                    uint64_t v69 = u64(v60 + 0x18);
                    u64(v59) = u64(v60);
                    u64(v59 + 8) = v67;
                    u64(v59 + 0x10) = v68;
                    u64(v59 + 0x18) = v69;
                    v60 += 0x20;
                    v59 += 0x20;
                    if (v60 == v58 + 0xE0) break;
                }
            }
            u64(v59) = u64(v60);
            v48 = v65;
            if (v48 >= i32(kDriverCount)) break;
        }
    }
    int32_t v77 = call(f_00210F98, 0x1B6BFC);
    if (v77 != 0) {
        i32(self + 0x3AC) = 0;
    } else if (i32(0x4853A0) == 0) {
        v77 = -1;
        i32(self + 0x3AC) = -1;
    } else {
        v77 = to_int(f32(0x485390) - f32(kRaceClock)) + 1;
        i32(self + 0x3AC) = v77;
    }
    return ret(v77);
}
DECOMP_PORT(001B69D8, kDiffNoResult)

static void decomp_001B6C60(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v4 = i32(0x484FCC);
    if (v4 != 0) {
        int32_t v9 = i32(self + 4);
        v4 = 1;
        if (v9 != 0) {
            if (v9 == v4) v4 = call(f_001B0988, 0x1B6D50, u8(self + 8), u16(self + 0xA), u16(self + 0xC), 1);
        } else {
            int32_t v10 = u8(self + 0xC);
            call(f_001B07F8, 0x1B6CA8, v10, u16(self + 0xE), u8(self + 0x10), 1, Num(f32(self + 8)));
            int32_t v24 = i32(v10 * 4 + kDriverTable);
            int32_t v26 = i32(0x485298);
            f32(v24 + 0x50) = f32(self + 8);
            f32(v24 + 0x2C) = f32(self + 8);
            if ((uint32_t)(int32_t)((uint32_t)v26 >> 1) >= (uint32_t)i32(v24 + 0x30)) {
                v32 = u16(self + 0xE) + 1;
            } else {
                v32 = u16(self + 0xE);
            }
            int32_t v35 = i32(kRaceLaps);
            if (v35 + 1 < v32) {
                call(f_00331E48, 0x1B6D18, 0x3FD2C8 /* "deity: hey, rec'd lap > num_laps+1 (%d/%d), clamping" */, v32, v35 + 1);
                v32 = i32(kRaceLaps) + 1;
            }
            i32(v24 + 0x40) = v32;
            v4 = call(f_001BBE58, 0x1B6D2C, v24 + 0x24);
        }
    }
    return ret(v4);
}
DECOMP_PORT(001B6C60, 0)

static void decomp_001B6D68(void) {
    Frame frame(0x270);
    int32_t v39;
    int32_t v40;
    int32_t i = 0;
    call(f_003A5FD0, 0x1B6D90, frame.sp, 0, 0x22C);
    int32_t v15 = i32(kRaceLaps);
    int32_t v17 = i32(0x485284);
    int32_t v18 = i32(0x4852A0);
    i32(frame.sp + 4) = v15;
    f32(frame.sp) = 0.016683351f;
    i32(frame.sp + 8) = v17;
    i32(frame.sp + 0xC) = v18;
    f32(frame.sp + 0x10) = call_f(f_001B6800, 0x1B6DC8, kKeep, v15, v17);
    int32_t v25 = call(f_0013D460, 0x1B6DD0);
    i32(frame.sp + 0x14) = v25;
    if (v25 <= 0) {
        v39 = i32(kDriverCount);
        v40 = 0;
    } else {
        for (;;) {
            int32_t slot = call(f_00179920, 0x1B6DE8, i);
            int32_t v34 = i * 4;
            ++i;
            i32(frame.sp + v34 + 0x18) = slot;
            v39 = i32(kDriverCount);
            if (i >= i32(frame.sp + 0x14)) {
                v40 = 0;
                break;
            }
        }
    }
    i32(frame.sp + 0x28) = v39;
    if (v39 > 0) {
        int32_t v42 = v39;
        for (;;) {
            int32_t v45 = v40 * 4;
            ++v40;
            i32(frame.sp + v45 + 0x2C) = i32(v45 + kDriverTable) + 0x40;
            if (v40 >= v42) break;
        }
    }
    return ret(call(f_00257630, 0x1B6E60, frame.sp));
}
DECOMP_PORT(001B6D68, kDiffNoResult)

static void decomp_001B6E78(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v29;
    int32_t i;
    int32_t v34;
    int32_t v35;
    int32_t v37;
    Num r40;
    Num r51;
    int32_t v52;
    int32_t v53;
    int32_t v59;
    int32_t v62;
    Num r66;
    Num r68;
    Num r76;
    int32_t v85;
    int32_t v87;
    int32_t v92;
    int32_t v96;
    int32_t v97;
    int32_t v106;
    i32(0x4852C8) = 0;
    i32(0x4852E0) = -1;
    i32(0x4852E4) = 0;
    i32(0x4852CC) = 1;
    i32(0x4852D0) = 0;
    i32(0x4852D4) = 0;
    i32(0x4852D8) = 0;
    i32(self + 0x158) = -1;
    i32(self + 0x30) = 0;
    i32(self + 0x74) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x154) = 0;
    v21 = i32(self + 4);
    i32(0x4852E8) = 0;
    v22 = i32(v21 + 0x2AC);
    v23 = i32(self + 0xCC);
    i32(self + 0x20) = 1;
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x58) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0xEC) = 0;
    i32(self + 0xFC) = 0;
    i32(self + 0x40) = v22;
    if (v22 > 0 && call(f_00176798, 0x1B6F38) == 2) {
        v29 = i32(self + 0x40);
        i = 1;
        if (1 >= v29) {
            v34 = self + 0x60;
            v35 = self + 0xD4;
            v37 = self + 0x100;
            v62 = v29 < 2;
        } else {
            v34 = self + 0x60;
            v35 = self + 0xD4;
            v37 = self + 0x100;
            for (;;) {
                r40 = call_f(f_0015F4C0, 0x1B6F78);
                r51 = call_f(f_0015F770, 0x1B6F88, 0x3FFFFFFF) + 20.0f;
                v52 = i32(i32(self + 4) + 0x1DC);
                if (i == 1) r51 = r40 + r51;
                v53 = i;
                ++i;
                call(f_001B07F8, 0x1B6FBC, v52, v53, -1, 1, r51);
                v59 = i32(self + 0x40);
                v62 = v59 < 2;
                if (i >= v59) break;
            }
        }
        if (v62 != 0) {
            r66 = f32(kRaceClock);
            if (i32(kRaceLaps) < 2) {
                f32(self + 0x28) = r66;
                goto L1B704C;
            }
        }
        r68 = f32(kRaceClock);
        r76 = r68 - call_f(f_0015F770, 0x1B7010, 0x3FFFFFFF) - 10.0f;
        f32(self + 0x58) = r76;
        f32(self + 0x28) = r76;
    } else {
        v34 = self + 0x60;
        v35 = self + 0xD4;
        v37 = self + 0x100;
    }
L1B704C:
    i32(self + 0x5C) = 0;
    i32(self + 0x48) = 0;
    v85 = i32(i32(self + 8) * 4 + kContestOrder);
    i32(self + 0x4C) = 0;
    f32(self + 0x50) = -0.1f;
    i32(self + 0x78) = v85 + 1;
    i32(self + 0x44) = v85 + 1;
    v87 = call(f_001B15D0, 0x1B708C);
    v92 = call(f_001B1318, 0x1B7098, v87, 0);
    if (v92 == 0) {
        i32(self + 0x54) = 0;
    } else {
        f32(self + 0x54) = f32(v92 + 0x18);
    }
    v96 = i32(self + 4);
    i32(self + 0x84) = 0;
    i32(self + 0x80) = 0;
    i32(self + 0x70) = 0;
    i32(v34 + 0xC) = 0;
    i32(v34) = 0;
    i32(v34 + 8) = 0;
    i32(v34 + 4) = 0;
    v97 = i32(v96 + 0x2A8);
    i32(self + 0xA4) = 0;
    i32(self + 0xA0) = 0;
    i16(self + 0xB0) = 0;
    i32(self + 0xF0) = 0;
    i32(self + 0x98) = v97 == 0;
    call(f_003A5FD0, 0x1B70F4, v35, 0, 0x14);
    i32(self + 0xF4) = 0;
    i32(self + 0xB8) = 0;
    i32(self + 0xC0) = 0;
    i32(self + 0x10) = 0;
    v106 = i32(0x484FEC);
    i32(self + 0x9C) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0xB4) = 0;
    i32(self + 0xBC) = (v106 >> 0x15) & 1;
    i32(self + 0xAC) = 0;
    i32(self + 0xC8) = 0;
    if (v23 != 0) call(f_00331E48, 0x1B7140, 0x3FD300 /* "deity: driver %d starting out impaired" */, i32(self + 0xC));
    i32(self + 0xCC) = v23;
    f32(self + 0xC4) = -1.0f;
    f32(self + 0xD0) = -1.0f;
    call(f_001BC7A8, 0x1B715C, v37);
    return tail(frame, f_0018A950, i32(self + 4), 0);
}
DECOMP_PORT(001B6E78, 0)

static void decomp_001B7198(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    f32(self + 0x28) = x0;
    return tail(f_0018A950, i32(self + 4), 2);
}
DECOMP_PORT(001B7198, kDiffNoResult)

static void decomp_001B71B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = f32(kRaceClock);
    int32_t v5 = i32(0x4850A0);
    i32(self + 0xCC) = 1;
    f32(self + 0xD0) = r3;
    if (v5 == 0) return ret(1);
    return tail(f_00201368, i32(self + 8), b, 2);
}
DECOMP_PORT(001B71B0, 0)

static void decomp_001B71E8(void) {
    Frame frame(0xA0);
    int32_t v66;
    int32_t v69;
    int32_t v73;
    int32_t v11;
    int32_t v75;
    int32_t v78;
    int32_t v79;
    int32_t v18;
    int32_t v22;
    int32_t v86;
    Num r89;
    int32_t i;
    int32_t v90;
    int32_t v28;
    int32_t v30;
    int32_t v31;
    int32_t v99;
    int32_t v39;
    int32_t v42;
    int32_t v43;
    int32_t v47;
    int32_t v48;
    int32_t v55;
    Num r58;
    int32_t v59;
    v11 = 0;
    for (;;) {
        v18 = call(f_001D3F98, 0x1B7230, v11);
        v22 = i32(kDriverCount);
        if (v18 >= 0 && v18 < v22) {
            i = 0;
            v28 = i32(v18 * 4 + kDriverTable);
            if (v22 > 0) {
                v30 = v11 * 4;
                v31 = v11 + 1;
                for (;;) {
                    v39 = i32(i32(i * 4 + kContestRankA) * 4 + kDriverTable);
                    if (v39 + 0x24 == v28 + 0x24) {
                        i32(v39 + v30 + 0x60) = 0;
                    } else {
                        v42 = i32(v39 + 0x44);
                        v43 = i32(v28 + 0x44);
                        v47 = v42 >= v43 ? v39 + 0x24 : v28 + 0x24;
                        v48 = v43 >= v42 ? v39 + 0x24 : v28 + 0x24;
                        v55 = i32(v48 + 0x1C) - i32(v47 + 0x1C) - ((uint32_t)i32(v48 + 0xC) < (uint32_t)i32(v47 + 0xC));
                        if (v55 == 0) {
                            v59 = i32(v47 + 0xC4);
                            r58 = abs(call_f(f_0013AAE8, 0x1B72F4, v59, i32(v48 + 0xC4)));
                        } else {
                            if (v55 < 0) v55 = 0 - v55;
                            r58 = -to_float(v55);
                        }
                        f32(v39 + v30 + 0x60) = r58;
                    }
                    v66 = i32(kDriverCount);
                    if (v11 == 0) {
                        v69 = i32(v39 + 0x44);
                        v73 = i32(i32(kContestRankA) * 4 + kDriverTable);
                        v75 = i32(v73 + 0x44);
                        v78 = v75 >= v69 ? v73 + 0x24 : v39 + 0x24;
                        v79 = v69 >= v75 ? v73 + 0x24 : v39 + 0x24;
                        v86 = i32(v79 + 0x1C) - i32(v78 + 0x1C) - ((uint32_t)i32(v79 + 0xC) < (uint32_t)i32(v78 + 0xC));
                        if (v86 == 0) {
                            v90 = i32(v78 + 0xC4);
                            r89 = abs(call_f(f_0013AAE8, 0x1B7390, v90, i32(v79 + 0xC4)));
                        } else {
                            if (v86 < 0) v86 = 0 - v86;
                            r89 = -to_float(v86);
                        }
                        f32(v39 + 0x70) = r89;
                        v66 = i32(kDriverCount);
                    }
                    ++i;
                    if (i >= v66) {
                        v11 = v31;
                        goto L1B73BC;
                    }
                }
            }
        }
        ++v11;
L1B73BC:
        v99 = v11 < 4;
        if (v99 == 0) return ret(v99);
    }
}
DECOMP_PORT(001B71E8, 0)

static void decomp_001B73F8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v44;
    int32_t v22;
    int32_t v8 = i32(self);
    int32_t v11 = i32(b);
    int32_t v16 = i32(v8 * 4 + kDriverTable);
    int32_t v18 = i32(v11 * 4 + kDriverTable);
    if (i32(v16 + 0x3C) == 0) {
        v22 = -1;
        if (i32(v18 + 0x3C) == 0) {
            int32_t v26 = call(f_001B1590, 0x1B7464, v8);
            int32_t v31 = call(f_001B1590, 0x1B7470, v11);
            if (v26 == 0) {
                v22 = v31 != 0;
            } else {
                if (v31 != 0) {
                    Num r34 = f32(v26);
                    int32_t v37 = 1;
                    int32_t v38 = i16(v26 + 0x16);
                    int32_t v40 = i16(v31 + 0x16);
                    Num r41 = f32(v31);
                    if (!(r34 < 0.0f)) v37 = 0;
                    int32_t v43 = 1;
                    if (!(r41 < 0.0f)) v43 = 0;
                    if (v37 == 0) {
                        if (v43 == 0) {
                            if (v38 != v40) {
                                v44 = v40 < v38 ? 1 : -1;
                            } else {
                                v22 = 0;
                                if (r34 == r41) return ret(v22);
                                v44 = -1;
                                if (r41 < r34) v44 = 1;
                            }
                        } else {
                            v44 = v37 - v43;
                        }
                    } else {
                        v44 = v37 - v43;
                        if (v43 != 0) {
                            v44 = 1;
                            if (f32(v16 + 0x4C) < f32(v18 + 0x4C)) v44 = -1;
                        }
                    }
                    v22 = v44;
                } else {
                    v22 = -1;
                }
            }
        }
    } else {
        v22 = 1;
    }
    return ret(v22);
}
DECOMP_PORT(001B73F8, 0)

static void decomp_001B7560(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    int32_t v2;
    int32_t v132;
    int32_t v140;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v145;
    int32_t v148;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v151;
    int32_t v27;
    int32_t v28;
    int32_t v31;
    int32_t v161;
    int32_t v34;
    int32_t v35;
    int32_t v38;
    int32_t v39;
    int32_t v43;
    int32_t v44;
    int32_t v47;
    int32_t v66;
    int32_t v70;
    int32_t v72;
    int32_t i;
    int32_t v81;
    int32_t v88;
    int32_t mode_state;
    int32_t v100;
    int32_t v104;
    int32_t slot;
    int32_t slot2;
    v2 = 0x480000;
    i32(frame.sp + 0x10) = self;
    v15 = i32(kDriverCount);
    for (;;) {
        v16 = v15 - 1;
        v17 = 0;
        if (v16 <= 0) break;
        v22 = v16 - 1;
        for (;;) {
            v23 = v16 * 4;
            v24 = v22 * 4;
            v27 = i32(v23 + kContestRankA);
            v28 = i32(v24 + kContestRankA);
            i32(frame.sp + 0x20) = v2;
            v31 = call(f_001BB680, 0x1B75E8, v27, v28);
            v2 = i32(frame.sp + 0x20);
            if (v31 != 0) {
                v34 = v27 * 4;
                v35 = v28 * 4;
                v38 = i32(v34 + kDriverTable);
                v39 = i32(v35 + kDriverTable);
                v43 = i32(v38 + 0x40);
                v44 = i32(v39 + 0x40);
                if (i32(v38 + 0x3C) == 0) {
                    v47 = v43 < v44;
                    if (i32(v39 + 0x3C) == 0) {
                        if (v47 != 0) goto L1B7694;
                        goto L1B7644;
                    }
                }
                v44 = 1;
                v43 = 1;
L1B7644:
                if (v44 < v43 || (uint32_t)i32(i32(v35 + kDriverTable) + 0x30) < (uint32_t)i32(i32(v34 + kDriverTable) + 0x30)) {
                    v17 = 1;
                    v66 = i32(v23 + kContestRankA);
                    i32(v23 + kContestRankA) = i32(v24 + kContestRankA);
                    i32(v24 + kContestRankA) = v66;
                }
            }
L1B7694:
            v16 = v22;
            v22 = v16 - 1;
            if (v16 <= 0) {
                v15 = i32(kDriverCount);
                if (v17 != 0) break;
                goto L1B76A8;
            }
        }
    }
L1B76A8:
    v70 = i32(kContestRankA);
    v72 = i32(kDriverCount);
    i = 0;
    i32(0x485280) = v70;
    i32(v2 + 0x5288) = -1;
    if (v72 > 0) {
        if (i32(i32(v70 * 4 + kDriverTable) + 0x98) == 0) {
            i32(v2 + 0x5288) = v70;
        } else {
            v81 = i32(kDriverCount);
            for (;;) {
                ++i;
                if (i >= v81) break;
                v88 = i32(i * 4 + kContestRankA);
                v81 = i32(kDriverCount);
                if (i32(i32(v88 * 4 + kDriverTable) + 0x98) == 0) {
                    i32(v2 + 0x5288) = v88;
                    break;
                }
            }
        }
    }
    call(f_00176768, 0x1B7740);
    mode_state = call(f_00176798, 0x1B7748);
    v100 = call(f_002CE180, 0x1B7750);
    v104 = i32(frame.sp + 0x10);
    if (v100 == 0) {
        v104 = i32(frame.sp + 0x10);
        if (mode_state == 2) {
            slot = call(f_00179920, 0x1B776C, -1);
            v104 = i32(frame.sp + 0x10);
            if (slot >= 0) {
                slot2 = call(f_00179920, 0x1B777C, -1);
                i32(frame.sp + 0x10) = i32(i32(slot2 * 4 + kDriverTable) + 0x34) != 0 ? 0 : (int32_t)i32(frame.sp + 0x10);
                v104 = i32(frame.sp + 0x10);
            }
        }
    }
    if (v104 != 0) {
        if (mode_state == 2) {
            v132 = 0x1B73F8;
        } else if (mode_state != 1) {
            v132 = 0x1BBBB0;
        } else {
            v132 = 0x1BBC98;
        }
        call(f_003A6130, 0x1B77F4, kContestRankA, i32(kDriverCount), 4, v132);
    }
    v140 = 0;
    if (i32(kDriverCount) > 0) {
        for (;;) {
            v145 = v140 + 1;
            v148 = i32(v140 * 4 + kContestRankA);
            v151 = i32(v148 * 4 + kDriverTable);
            if (i32(v151 + 0x44) != v145) {
                i8(frame.sp) = v148;
                i8(frame.sp + 1) = v145;
                call(f_001BF8C8, 0x1B7854);
            }
            v140 = v145;
            v161 = v140 < i32(kDriverCount);
            i32(v151 + 0x44) = v145;
            if (v161 == 0) break;
        }
    }
    return ret(call(f_003A6130, 0x1B7884, kContestRankB, i32(kDriverCount), 4, 0x1BBB60));
}
DECOMP_PORT_INSIDE(001B7560, kDiffNoResult)

static void decomp_001B78B8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v39;
    int32_t v10;
    int32_t v11;
    int32_t v42;
    int32_t v43;
    int32_t v16;
    int32_t v19;
    int32_t v21;
    int32_t v24;
    int32_t v28;
    int32_t v30;
    if (self != i32(0x485280)) {
        v10 = i32(0x485288);
        v11 = 0;
        if (v10 < 0) return ret(v11);
        if (call(f_001BB290, 0x1B78F0, v10) == 0) {
            v11 = 0;
            return ret(v11);
        }
        v16 = self * 4;
        v19 = i32(v16 + kDriverTable);
        v21 = 0;
        if (i32(v19 + 0x98) == 0) {
            if (i32(v19 + 0x90) != 0) v21 = i32(v19 + 0x9C) == 0;
            v24 = i32(0x485288);
            if (v21 != 0) {
                v28 = i32(v24 * 4 + kDriverTable);
                v30 = 0;
                if (i32(v28 + 0x98) == 0) {
                    if (i32(v28 + 0x90) != 0) v30 = i32(v28 + 0x9C) == 0;
                    v33 = i32(0x485288);
                    if (v30 != 0) {
                        v39 = i32(v33 * 4 + kDriverTable);
                        u64(frame.sp) = u64(i32(v16 + kDriverTable) + 0x18);
                        u64(frame.sp + 0x10) = u64(v39 + 0x18);
                        v42 = i32(frame.sp + 4);
                        v43 = i32(frame.sp + 0x14);
                        if (v42 >= v43) goto L1B79CC;
                        v11 = 0;
                        if (v42 != v43 - 1) return ret(v11);
                        v11 = i32(frame.sp) < i32(frame.sp + 0x10);
                        return ret(v11);
                    }
                }
            }
        }
        v11 = call(f_001BB290, 0x1B7978, self);
        return ret(v11);
    }
L1B79CC:
    v11 = 1;
    return ret(v11);
}
DECOMP_PORT(001B78B8, 0)

static void decomp_001B7A00(void) {
    Frame frame(0x2C0);
    int32_t v128;
    int32_t v133;
    int32_t i;
    int32_t v134;
    int32_t v135;
    int32_t v136;
    int32_t m;
    int32_t v144;
    int32_t v146;
    int32_t v149;
    int32_t v23;
    int32_t v26;
    int32_t v156;
    int32_t v158;
    int32_t v33;
    int32_t v38;
    int32_t v43;
    int32_t j;
    Num r172;
    int32_t v174;
    int32_t v47;
    int32_t v175;
    int32_t v181;
    Num r182;
    int32_t v191;
    int32_t v75;
    int32_t v76;
    int32_t k;
    int32_t v79;
    Num r88;
    Num r89;
    Num r91;
    int32_t v93;
    int32_t v99;
    int32_t v103;
    int32_t v107;
    int32_t v119;
    int32_t v124;
    i = 0;
    if (i32(kDriverCount) > 0) {
        for (;;) {
            v23 = i * 4;
            i32(frame.sp + v23) = i;
            v26 = call(f_001B78B8, 0x1B7A74, i);
            ++i;
            v33 = i < i32(kDriverCount);
            i32(i32(v23 + kDriverTable) + 0x20) = v26;
            if (v33 == 0) break;
        }
    }
    v38 = 1;
    if ((i32(0x484FEC) & 0x20000) == 0) {
        if (i32(0x485284) != 0) {
            i32(0x3CE914) = 2;
            v43 = 0;
            j = 0;
            if (i32(kDriverCount) > 0) {
                for (;;) {
                    v47 = j * 4;
                    ++j;
                    v43 = call(f_001BB280, 0x1B7B10, i32(v47 + kDriverTable)) != 0 ? v43 + 1 : v43;
                    if (j >= i32(kDriverCount)) {
                        if (v43 == 0) break;
                        if (i32(0x484FD0) != 0) {
                            v38 = 1;
                            goto L1B7B5C;
                        }
                        if ((i32(0x484FEC) & 0x20000) == 0) goto L1B7B60;
                        break;
                    }
                }
            }
            v38 = 1;
        } else {
            v38 = 4;
        }
    }
L1B7B5C:
    i32(0x3CE914) = v38;
L1B7B60:
    if (i32(0x485284) == 0) {
        v76 = i32(kDriverCount);
        k = 0;
        if (v76 > 0) {
            for (;;) {
                v79 = k * 4;
                ++k;
                i32(frame.sp + v79) = i32(v79 + kContestRankA);
                if (k >= v76) break;
            }
        }
        v75 = i32(0x485028);
    } else {
        call(f_003A6130, 0x1B7B80, frame.sp, i32(kDriverCount), 4, 0x1BB8B8);
        v75 = i32(0x485028);
    }
    r88 = f32(v75 + 8);
    r89 = f32(v75);
    r91 = r88;
    if ((i32(0x484FEC) & 0x20000) == 0) r91 = f32(v75 + 4);
    v93 = 0;
    if (i32(0x3CE914) != 0) {
        if (call(f_00176798, 0x1B7BF8) != 1) {
            v99 = i32(0xC6400);
            if (v99 == 0) {
                v93 = 0;
                goto L1B7C90;
            }
            v103 = call_at(i32(i32(v99) + 0x10), 0x1B7C24, v99);
            if (i32(v103 + 0x58) != 0) {
                v93 = 0;
                goto L1B7C90;
            }
            v107 = i32(0xC6400);
            v93 = call_at(i32(i32(v107) + 0x1C), 0x1B7C44, v107);
        }
        if (v93 != 0) {
            v119 = i32(0x485288);
            f32(i32(0xC6400) + 0x9C) = r91;
            if (v119 >= 0) {
                v124 = i32(v119 * 4 + kDriverTable);
                v128 = call_at(i32(i32(v124) + 0x10), 0x1B7C88, v124);
                v93 = i32(v128 + 0x50) == 0 ? 0 : v93;
            }
        }
    }
L1B7C90:
    v133 = v93;
    v134 = i32(kDriverCount);
    v135 = v133;
    v136 = 0;
    m = 0;
    if (v134 > 0) {
        v134 = m * 4;
        for (;;) {
            v144 = i32(i32(frame.sp + v134) * 4 + kDriverTable);
            v146 = 0;
            if (i32(v144 + 0x98) == 0) {
                if (i32(v144 + 0x90) != 0) v146 = i32(v144 + 0x9C) == 0;
                v149 = i32(0x3CE914);
                if (v146 != 0) {
                    if (v149 == 2) {
                        v158 = v133;
                        if (i32(v144 + 0x20) == 0) {
                            v174 = v135;
                            v175 = v144;
                            r172 = r89;
                            goto L1B7D88;
                        }
                        v181 = v144;
                        r182 = r88;
                    } else {
                        if (v149 >= 3) {
                            if (v149 == 3) {
                                v158 = v133;
                                goto L1B7DC0;
                            }
                            if (v149 == 4) {
                                r172 = r88;
                                if ((i32(0x484FEC) & 0x10000) == 0 && (v136 & 1) == 0) r172 = r89;
                                v174 = v133;
                                v175 = v144;
                                v133 = v135;
                                goto L1B7D88;
                            }
                            v156 = i32(0x3CE914);
                        } else {
                            if (v149 == 1) {
                                v158 = v133;
                                if (i32(v144 + 0x20) != 0) goto L1B7DC0;
                                call(f_001B9220, 0x1B7DB4, v144, v158, 1, r91);
                                v133 = i32(v144 + 4);
                                goto L1B7DE4;
                            }
                            v156 = i32(0x3CE914);
                        }
                        call(f_00331DF0, 0x1B7DE4, 0x3FD328 /* "Unknown restart type: %d" */, v156);
                        goto L1B7DE4;
L1B7DC0:
                        v181 = v144;
                        r182 = r91;
                    }
                    call(f_001B9220, 0x1B7DD0, v181, v158, 0, r182);
                    v133 = i32(v144 + 4);
L1B7DE4:
                    ++v136;
                    goto L1B7DE8;
L1B7D88:
                    ++v136;
                    call(f_001B9220, 0x1B7D90, v175, v174, 0, r172);
                    v135 = i32(v144 + 4);
L1B7DE8:
                    v191 = i32(kDriverCount);
                    goto L1B7E08;
                }
            }
            call(f_001B9220, 0x1B7E04, v144, 0, 0, Num(0.0f));
            v191 = i32(kDriverCount);
L1B7E08:
            ++m;
            v134 = m * 4;
            if (m >= v191) break;
        }
    }
    return ret(v134);
}
DECOMP_PORT(001B7A00, kDiffNoResult)

static void decomp_001B7E58(void) {
    Frame frame(0x10);
    call(f_001B7560, 0x1B7E68, 0);
    return tail(frame, f_001B7A00);
}
DECOMP_PORT(001B7E58, kDiffNoResult)

static void decomp_001B7E78(void) {
    Frame frame(0x60);
    int32_t v33;
    int32_t v40;
    int32_t v10;
    int32_t v42;
    int32_t v45;
    int32_t v15;
    int32_t v48;
    int32_t v18;
    int32_t v20;
    int32_t v23;
    int32_t v59;
    v10 = i32(0x4852A4);
    i32(0x4852A4) = i32(0x4852A0);
    if (i32(0x485284) != 0) {
        v15 = i32(0x485294);
    } else {
        v15 = i32(0x485290);
    }
    v18 = i32(0x4852A0);
    v20 = (uint32_t)v15 < (uint32_t)i32(0x48528C);
    if (v18 == 0) {
        v40 = i32(kRaceLaps);
        if (v40 >= 2) {
            v42 = i32(0x485284);
            if (v20 != 0) ++v42;
            if (v42 == v40) goto L1B7F20;
        }
        v45 = i32(kRaceLaps);
        if (v10 != 4) goto L1B7F2C;
L1B7F20:
        i32(0x4852A4) = 4;
        v45 = i32(kRaceLaps);
L1B7F2C:
        if (v45 < 2) {
            v33 = 3;
        } else {
            v48 = i32(0x485284);
            if (v20 != 0) ++v48;
            v33 = 3;
            if (v45 < v48) goto L1B7FB0;
        }
        v23 = i32(0x4852A4);
        if (v10 != v33) goto L1B7FB8;
        v33 = 3;
    } else {
        v23 = i32(0x4852A4);
        if (v18 != 1) goto L1B7FB8;
        if (i32(0x485284) == 0) {
            if (call(f_001B61E8, 0x1B7F74) != 0) {
                v33 = 5;
                goto L1B7FB0;
            }
            if (i32(0x485284) == 0) goto L1B7F9C;
        }
        if (i32(0x4852C0) != 0) {
            v33 = 5;
            goto L1B7FB0;
        }
L1B7F9C:
        if (i32(0x4850A4) == 0) goto L1B7FB4;
        v33 = 5;
    }
L1B7FB0:
    i32(0x4852A4) = v33;
L1B7FB4:
    v23 = i32(0x4852A4);
L1B7FB8:
    if (v23 != v10) {
        v59 = v23 & 0xF;
    } else {
        if (i32(kRaceTick) - i32(0x485088) < 0x258) goto L1B8014;
        v59 = v23 & 0xF;
    }
    i8(frame.sp) = v59 | (v10 * 0x10);
    call(f_001BF8C8, 0x1B8008);
    i32(0x485088) = i32(kRaceTick);
L1B8014:
    i32(0x4852A8) = 0;
    i32(0x4852B0) = 0;
    i32(0x4852AC) = 0;
    i32(0x4852B4) = 0;
    return ret(0x480000);
}
DECOMP_PORT(001B7E78, kDiffNoResult)

static void decomp_001B8050(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v62;
    int32_t v65;
    int32_t v91;
    int32_t v95;
    int32_t v100;
    int32_t v106;
    int32_t v109;
    i32(self) = 0x3FDBD8;
    call(f_001BC740, 0x1B80AC, self + 0x100);
    call(f_001BC740, 0x1B80B4, self + 0x110);
    call(f_001BC740, 0x1B80BC, self + 0x120);
    call(f_001BC740, 0x1B80C4, self + 0x130);
    call(f_001BC740, 0x1B80CC, self + 0x140);
    f32(self + 0x108) = 1.0f;
    f32(self + 0x138) = 3.0f;
    f32(self + 0x118) = 1.0f;
    f32(self + 0x128) = 3.0f;
    call(f_001BC750, 0x1B80F8, self + 0x100);
    i32(self + 0x150) = 0;
    call(f_001BAF68, 0x1B8108, self + 0x150, self + 0x130);
    call(f_001BAF68, 0x1B8114, self + 0x150, self + 0x120);
    v62 = call(f_00176768, 0x1B811C);
    v65 = i32(v62 + 0x14);
    if (v65 != 0x8000226) {
        if (v65 == 0x8000217) {
            i32(self + 8) = c;
            goto L1B8158;
        }
        call(f_001BAF68, 0x1B8148, self + 0x150, self + 0x110);
        call(f_001BAF68, 0x1B8154, self + 0x150, self + 0x100);
    }
    i32(self + 8) = c;
L1B8158:
    i32(self + 4) = b;
    i32(self + 0xC) = i32(b + 0x248);
    call(f_003A5FD0, 0x1B8174, self + 0x24, 0, 0xD4);
    v91 = call(f_0012E870, 0x1B8184, 0x70, 0x3FD348 /* "Deity:center_line" */);
    v95 = call(f_00176768, 0x1B818C);
    v100 = call(f_00138738, 0x1B8198, c, v95);
    v106 = call(f_0013A2B0, 0x1B81A8, v91, 1, v100);
    v109 = i32(b + 0x1E0);
    i32(self + 0xE8) = v106;
    i32(self + 0x3C) = v109 == 0x53;
    i32(self + 0x38) = v109 == 0x52;
    f32(self + 0x7C) = -1.0f;
    return ret(self);
}
DECOMP_PORT(001B8050, 0)

static void decomp_001B8208(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3FDBD8;
    int32_t v9 = i32(self + 0xE8);
    if (v9 != 0) call_at(i32(i32(v9 + 0x34) + 8), 0x1B8244, v9, 3);
    return tail(frame, f_001BC808, self, b);
}
DECOMP_PORT(001B8208, 0)

static void decomp_001B8260(void) {
    const int32_t self = arg(0);
    int32_t v1 = u16(self + 0xB0);
    Num r2 = 0.0f;
    if ((v1 & 1) != 0) r2 = 15.0f;
    if ((v1 & 4) != 0) r2 += 15.0f;
    if ((v1 & 2) != 0) r2 += 15.0f;
    if ((v1 & 8) != 0) r2 += 15.0f;
    int32_t v18 = r2 == 0.0f;
    i16(self + 0xB0) = 0;
    if (v18 != 0) {
        i32(self + 0xA0) = 0;
        i32(self + 0xA4) = 0;
        i32(self + 0xF0) = 0;
        v18 = r2 == 0.0f;
    }
    int32_t v19 = 0x480000;
    if (v18 != 0) {
        Num r20 = f32(v19 + 0x52B8);
        if (!(r20 == 0.0f)) {
            v19 = (uint32_t)(i32(0x484FF0) - 1) < (uint32_t)2;
            if (v19 != 0) {
                v19 = 1;
                if (i32(self + 0x14) == 0) {
                    r2 = r20;
                    i32(self + 0x14) = v19;
                } else {
                    i32(self + 0x14) = 0;
                }
            }
        }
    }
    if (r2 == 0.0f) {
        f32(self + 0x84) = 0.0f;
    } else {
        v19 = 0x3D0000;
        f32(self + 0x80) = f32(kRaceClock) + r2;
        f32(self + 0x84) = 0.0f;
    }
    return ret_f(r2, v19);
}
DECOMP_PORT(001B8260, kDiffFloatRet)

static void decomp_001B88E0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v19;
    Num r20;
    int32_t v21;
    int32_t v27;
    int32_t v41;
    int32_t v42;
    int32_t v44;
    Num r45;
    Num r48;
    int32_t v54;
    int32_t v59;
    int32_t v61;
    Num r64;
    int32_t v84;
    int32_t v87;
    int32_t v93;
    int32_t v96;
    int32_t v98;
    int32_t v100;
    int32_t v102;
    int32_t v107;
    int32_t v122;
    int32_t v132;
    int32_t v138;
    int32_t v141;
    int32_t v144;
    int32_t v149;
    Num r153;
    int32_t v164;
    int32_t v167;
    Num r172;
    int32_t v175;
    Num r176;
    int32_t v183;
    int32_t i;
    int32_t v187;
    int32_t v193;
    int32_t v194;
    int32_t v212;
    Num r225;
    int32_t v228;
    int32_t v229;
    int32_t v230;
    int32_t v235;
    int32_t v240;
    int32_t v245;
    int32_t v250;
    int32_t v260;
    int32_t v264;
    int32_t v273;
    int32_t v282;
    int32_t v284;
    int32_t v285;
    int32_t v286;
    int32_t v287;
    int32_t v288;
    int32_t v289;
    int32_t v290;
    int32_t v291;
    int32_t v292;
    int32_t v293;
    int32_t v294;
    int32_t v300;
    Num r308;
    int32_t v311;
    int32_t v312;
    int32_t v313;
    int32_t v318;
    int32_t v323;
    int32_t v328;
    int32_t v333;
    int32_t v338;
    int32_t v347;
    int32_t v352;
    int32_t v357;
    int32_t v361;
    int32_t v364;
    int32_t v368;
    Num r376;
    int32_t v379;
    int32_t v380;
    int32_t v381;
    int32_t v386;
    int32_t v391;
    int32_t v396;
    int32_t v401;
    v18 = i32(self + 4);
    v19 = i32(0x484FEC);
    r20 = f32(v18 + 0x490);
    v21 = v18 + 0x7C;
    v27 = i32(self + 0x30);
    f32(frame.sp + 0x20) = f32(v18 + 0x58) + f32(v18 + 0x7C) * r20;
    f32(frame.sp + 0x24) = f32(v18 + 0x5C) + f32(v21 + 4) * r20;
    f32(frame.sp + 0x28) = f32(v18 + 0x60) + f32(v21 + 8) * r20;
    u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
    i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
    i32(frame.sp + 0x30) = 0;
    f32(frame.sp) = f32(frame.sp + 0x10);
    f32(frame.sp + 4) = f32(frame.sp + 0x18);
    if ((v19 & 0x100000) != 0) {
        v41 = i32(self + 0xE8);
        v42 = 0;
        v44 = i32(v41);
        r45 = f32(v41 + 0x4C);
        if (v44 != 0) {
            if (u8(v44 + 0x34) == 0) {
                r48 = f32(0x4850AC);
                if (r48 < r45) {
                    v21 = i32(self + 0x40);
                    if (i32(self + 0xF4) != v21) {
                        v54 = i32(kDriverCount);
                        v59 = 0;
                        if ((v54 + (int32_t)((uint32_t)v54 >> 0x1F)) >> 1 < i32(self + 0x44) && i32(0x484FF0) != 0) {
                            v61 = i32(self + 0x90);
                        } else {
                            v59 = 1;
                            v61 = i32(self + 0x90);
                        }
                        i32(self + 0xF4) = v21;
                        i32(self + 0xB8) = (v61 != 0 ? 0 : v59) != 0;
                    }
                    r48 = f32(0x4850AC);
                }
                r64 = f32(0x4850B0);
                if (!(r64 < r48)) {
                    v42 = 0;
                    if (!(r48 < r45)) goto L3;
                    if (r45 < r64) v42 = 0 < i32(self + 0x40);
                } else {
                    v42 = 0;
                    if ((r48 < r45 && i32(self + 0x40) > 0) || (r45 < r64 && i32(self + 0x40) >= 2)) goto L1B8AC4;
                }
            }
        }
        if (v42 == 0) goto L3;
L1B8AC4:
        i32(self + 0xB8) = i32(self + 0xB8) | 2;
        goto L1B8AE4;
L3:
        i32(self + 0xB8) = i32(self + 0xB8) & -3;
L1B8AE4:
        v84 = i32(self + 0xB8) & 1;
        i32(self + 0xB4) = v84;
        i32(v41 + 8) = v84 * 2;
    }
    v87 = i32(0x4850B4);
    if (v87 != 0) {
        v93 = call_at(i32(i32(v87) + 0x20), 0x1B8B18, v87, i32(self + 0x154), v21, kKeep, kKeep, 0x484FD8);
        v96 = i32(0x4850B4);
        v98 = i32(v96);
        v100 = i32(v98 + 0x18);
        i32(self + 0xC8) = v93;
        v102 = call_at(v100, 0x1B8B34, v96, i32(self + 8), i32(self + 0x154), v98);
        if (v102 == 0) {
            i32(self + 0xB4) = 1;
            call(f_0013BB60, 0x1B8B68, i32(self + 0xE8), 0x204, frame.sp, 0);
            v107 = i32(0x4850B4);
            goto L1B8B8C;
        }
        v107 = i32(0x4850B4);
        if (v102 != 1) goto L1B8B8C;
        i32(self + 0xB4) = 0;
        call(f_0013BB60, 0x1B8B88, i32(self + 0xE8), 4, frame.sp, 0);
    }
    v107 = i32(0x4850B4);
L1B8B8C:
    v122 = 0;
    if (v107 != 0) {
        if (call_at(i32(i32(v107) + 0x14), 0x1B8BA8, v107, i32(self + 8), i32(self + 0x154)) != 0) {
            v122 = 1;
            goto L1B8BD0;
        }
        if (i32(0x4850B4) != 0) {
            v132 = i32(self + 0xE8);
            goto L1B8BD4;
        }
    }
    if (i32(0x4850A0) == 0) {
        v132 = i32(self + 0xE8);
        goto L1B8BD4;
    }
    v122 = 1;
L1B8BD0:
    v132 = i32(self + 0xE8);
L1B8BD4:
    v138 = call(f_0013A3A0, 0x1B8BE4, v132, frame.sp, frame.sp + 0x30, v122);
    v141 = i32(self + 0xE8);
    v144 = 0;
    if (i32(v141 + 0x6C) == 0) v144 = call(f_0013B210, 0x1B8C00, v141, v141);
    v149 = i32(self + 0x34);
    i32(self + 0x30) = v144;
    if (v149 == 0) {
        i32(self + 0xAC) = 0;
        i32(self + 0xA8) = 0;
        r153 = f32(kRaceClock);
        if (call(f_00210F98, 0x1B8C2C) != 1) {
            i32(self + 0x48) = 0;
        } else if (i32(self + 0x3C) == 0) {
            f32(self + 0x48) = r153 - f32(self + 0x28);
        } else {
            v164 = i32(i32(kDriverTable) + 0x40);
            f32(self + 0x48) = r153 - f32(self + 0x24);
            i32(self + 0x40) = v164;
        }
        v167 = self + 0x100;
        if (v138 != 0 && i32(self + 0x3C) == 0) {
            r172 = f32(frame.sp + 0x30);
            if (i32(self + 0x90) != 3) {
                v175 = i32(self + 8);
                r176 = r153 - r172;
                call(f_003A5FD0, 0x1B8CB0, frame.sp + 0x10, 0, 8);
                v183 = i32(0x485210);
                i = 0;
                i32(frame.sp + 0x10) = v175;
                f32(frame.sp + 0x14) = r176;
                if (v183 <= 0) {
                    v187 = 0;
                } else {
                    v187 = 0;
                    if (!(r176 < f32(0x485174))) {
                        v167 = self + 0x100;
                        for (;;) {
                            ++i;
                            v187 = i * 8;
                            if (i >= v183) goto L1B8D28;
                            v193 = v187 + 0x485170;
                            if (r176 < f32(v187 + 0x485174)) {
                                v194 = v183 - i;
                                goto L1B8D30;
                            }
                        }
                    }
                }
                v167 = self + 0x100;
L1B8D28:
                v193 = v187 + 0x485170;
                v194 = v183 - i;
L1B8D30:
                call(f_003A5ECC, 0x1B8D40, v193 + 8, v193, v194 * 8);
                u64(v193) = u64(frame.sp + 0x10);
                i32(0x485210) = i32(0x485210) + 1;
                i32(self + 0x30) = i32(0x485298);
            }
        }
        call(f_001B8370, 0x1B8D7C, v167, self, r153);
        v149 = i32(self + 8);
        v212 = i32(self + 0x30);
        if (v149 == i32(0x485288)) {
            i32(0x48528C) = v212;
            if (i32(0x4850A4) == 0) {
                v260 = 0;
                if (i32(0x485284) != 0) {
                    v264 = i32(0x485294);
                } else {
                    v264 = i32(0x485290);
                }
                v149 = i32(0x485284);
                if ((uint32_t)v264 >= (uint32_t)v27) {
                    if (v149 != 0) {
                        v149 = i32(0x485294);
                    } else {
                        v149 = i32(0x485290);
                    }
                    v260 = (uint32_t)v149 < (uint32_t)v212;
                }
                if (v260 != 0 && v27 != 0) {
                    v273 = i32(0x485284);
                    v149 = 0x480000;
                    if (i32(0x48529C) != v273) {
                        if (i32(self + 0x40) != i32(v149 + 0x501C)) {
                            if (v273 == 0) {
                                if (call(f_001B61E8, 0x1B8FAC) != 0) {
                                    v149 = i32(0x485284);
                                    goto L1B8FF8;
                                }
                                if (i32(0x485284) == 0) {
                                    v300 = i32(0x4850A4);
                                    goto L1B8FDC;
                                }
                            }
                            if (i32(0x4852C0) != 0) {
                                v149 = i32(0x485284);
                                goto L1B8FF8;
                            }
                            v300 = i32(0x4850A4);
L1B8FDC:
                            if (v300 == 0) goto L1B90A0;
                            v149 = i32(0x485284);
L1B8FF8:
                            if (v149 != 0) {
                                v338 = i32(self + 0x94);
                                goto L1B90A8;
                            }
                            if (i32(self + 0x90) != 0) {
                                r308 = f32(kRaceClock);
                                if (i32(0x4852A0) != 0) f32(0x485090) = r308;
                                i32(0x4852A0) = 0;
                                v311 = kDriverTable;
                                v312 = 0x7F;
                                for (;;) {
                                    v313 = i32(v311);
                                    if (v313 != 0) {
                                        i32(v313 + 0x94) = 0;
                                        call(f_001B94B0, 0x1B9044, v313);
                                    }
                                    v318 = i32(v311 + 4);
                                    if (v318 != 0) {
                                        i32(v318 + 0x94) = 0;
                                        call(f_001B94B0, 0x1B9058, v318);
                                    }
                                    v323 = i32(v311 + 8);
                                    if (v323 != 0) {
                                        i32(v323 + 0x94) = 0;
                                        call(f_001B94B0, 0x1B906C, v323);
                                    }
                                    v328 = i32(v311 + 0xC);
                                    if (v328 != 0) {
                                        i32(v328 + 0x94) = 0;
                                        call(f_001B94B0, 0x1B9080, v328);
                                    }
                                    v333 = i32(v311 + 0x10);
                                    if (v333 != 0) {
                                        i32(v333 + 0x94) = 0;
                                        call(f_001B94B0, 0x1B9094, v333);
                                    }
                                    v312 -= 5;
                                    v311 += 0x14;
                                    if (v312 < 0) break;
                                }
                            }
L1B90A0:
                            v149 = i32(0x485284);
                        } else {
                            i32(0x4852A0) = 3;
                            v282 = kDriverTable;
                            v284 = 0x7F;
                            for (;;) {
                                v285 = i32(v282);
                                if (v285 != 0) i32(v285 + 0x94) = 3;
                                v286 = i32(v282 + 4);
                                if (v286 != 0) i32(v286 + 0x94) = 3;
                                v287 = i32(v282 + 8);
                                if (v287 != 0) i32(v287 + 0x94) = 3;
                                v288 = i32(v282 + 0xC);
                                if (v288 != 0) i32(v288 + 0x94) = 3;
                                v289 = i32(v282 + 0x10);
                                if (v289 != 0) i32(v289 + 0x94) = 3;
                                v290 = i32(v282 + 0x14);
                                if (v290 != 0) i32(v290 + 0x94) = 3;
                                v291 = i32(v282 + 0x18);
                                if (v291 != 0) i32(v291 + 0x94) = 3;
                                v292 = i32(v282 + 0x1C);
                                if (v292 != 0) i32(v292 + 0x94) = 3;
                                v293 = i32(v282 + 0x20);
                                if (v293 != 0) i32(v293 + 0x94) = 3;
                                v294 = i32(v282 + 0x24);
                                if (v294 != 0) i32(v294 + 0x94) = 3;
                                v284 -= 0xA;
                                v282 += 0x28;
                                if (v284 < 0) {
                                    v149 = i32(0x485284);
                                    break;
                                }
                            }
                        }
                        v338 = i32(self + 0x94);
L1B90A8:
                        i32(0x48529C) = v149;
                        if (v338 != 0) {
                            v149 = i32(0x4852C0);
                            if (v149 == 0) return ret(v149);
                            v149 = i32(0x4852A0);
                            if (v149 == 3) return ret(v149);
                            if (call(f_00176798, 0x1B90D4) != 1) {
                                v347 = i32(0xC6400);
                                if (v347 != 0) {
                                    v352 = call_at(i32(i32(v347) + 0x10), 0x1B90FC, v347);
                                    if (i32(v352 + 0x58) == 0) {
                                        v357 = i32(0xC6400);
                                        v361 = call_at(i32(i32(v357) + 0x1C), 0x1B911C, v357);
                                        if (v361 != 0) {
                                            v364 = i32(v361 + 0x260);
                                            v368 = call_at(i32(i32(v364) + 0x10), 0x1B9148, v364);
                                            v149 = i32(0x4852A0);
                                            if (i32(v368 + 0x58) == 0) return ret(v149);
                                            goto L1B9154;
                                        }
                                    }
                                }
                            }
                            v149 = i32(0x4852A0);
L1B9154:
                            r376 = f32(kRaceClock);
                            if (v149 != 0) f32(0x485090) = r376;
                            i32(0x4852A0) = 0;
                            v379 = kDriverTable;
                            v380 = 0x7F;
                            for (;;) {
                                v381 = i32(v379);
                                if (v381 != 0) {
                                    i32(v381 + 0x94) = 0;
                                    call(f_001B94B0, 0x1B918C, v381);
                                }
                                v386 = i32(v379 + 4);
                                if (v386 != 0) {
                                    i32(v386 + 0x94) = 0;
                                    call(f_001B94B0, 0x1B91A0, v386);
                                }
                                v391 = i32(v379 + 8);
                                if (v391 != 0) {
                                    i32(v391 + 0x94) = 0;
                                    call(f_001B94B0, 0x1B91B4, v391);
                                }
                                v396 = i32(v379 + 0xC);
                                if (v396 != 0) {
                                    i32(v396 + 0x94) = 0;
                                    call(f_001B94B0, 0x1B91C8, v396);
                                }
                                v149 = i32(v379 + 0x10);
                                v401 = v149;
                                if (v149 != 0) {
                                    i32(v149 + 0x94) = 0;
                                    v149 = call(f_001B94B0, 0x1B91DC, v401);
                                }
                                v380 -= 5;
                                v379 += 0x14;
                                if (v380 < 0) break;
                            }
                        }
                        i32(0x4852C0) = 0;
                    }
                }
            } else {
                v149 = call(f_00176798, 0x1B8DA8);
                if (v149 == 2) {
                    v149 = i32(0x4850A8);
                    if (i32(kRaceTick) == v149) {
                        r225 = f32(kRaceClock);
                        if (i32(0x4852A0) != 0) f32(0x485090) = r225;
                        i32(0x4852A0) = 0;
                        v228 = kDriverTable;
                        v229 = 0x7F;
                        for (;;) {
                            v230 = i32(v228);
                            if (v230 != 0) {
                                i32(v230 + 0x94) = 0;
                                call(f_001B94B0, 0x1B8E0C, v230);
                            }
                            v235 = i32(v228 + 4);
                            if (v235 != 0) {
                                i32(v235 + 0x94) = 0;
                                call(f_001B94B0, 0x1B8E20, v235);
                            }
                            v240 = i32(v228 + 8);
                            if (v240 != 0) {
                                i32(v240 + 0x94) = 0;
                                call(f_001B94B0, 0x1B8E34, v240);
                            }
                            v245 = i32(v228 + 0xC);
                            if (v245 != 0) {
                                i32(v245 + 0x94) = 0;
                                call(f_001B94B0, 0x1B8E48, v245);
                            }
                            v250 = i32(v228 + 0x10);
                            if (v250 != 0) {
                                i32(v250 + 0x94) = 0;
                                call(f_001B94B0, 0x1B8E5C, v250);
                            }
                            v229 -= 5;
                            v228 += 0x14;
                            if (v229 < 0) {
                                v149 = call(f_001DA618, 0x1B8E70);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret(v149);
}
DECOMP_PORT(001B88E0, 0)

static void decomp_001B9220(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    i32(self + 0xD4) = b;
    if (b == 0) {
        i32(self + 0xE4) = 0;
    } else {
        int32_t v14 = -1;
        if (i32(b + 0x1E0) != 0x54) v14 = i32(b + 0x1DC);
        i32(self + 0xE4) = v14;
    }
    int32_t v15 = i32(self + 0x40);
    f32(self + 0xD8) = x0;
    i32(self + 0xE0) = 0;
    i32(self + 0xDC) = 0;
    if (v15 == 0) {
        if (b == 0) {
            i32(self + 0xDC) = 0;
            return ret(v15);
        }
        int32_t v96 = i32(self + 4);
        int32_t v97 = i32(v96 + 0x260);
        int32_t v101 = call_at(i32(i32(v97) + 0x18), 0x1B9404, v97, b, c, self, x0);
        int32_t v104 = i32(v96 + 0x260);
        int32_t v106 = i32(v104);
        int32_t v109 = i32(i32(v101 + 0x2C) + 0x1C);
        int32_t v110 = call_at(i32(v106 + 0x18), 0x1B941C, v104, v106);
        int32_t v115 = 0;
        if (i32(v110 + 0x6C) == 0) v115 = call(f_0013B210, 0x1B9434, v110, v110);
        int32_t v120 = i32(b + 0x260);
        int32_t v124 = call_at(i32(i32(v120) + 0x18), 0x1B944C, v120);
        int32_t v129 = 0;
        if (i32(v124 + 0x6C) == 0) v129 = call(f_0013B210, 0x1B9464, v124, v124);
        if ((uint32_t)v115 >= (uint32_t)v129) {
            v15 = (uint32_t)(int32_t)((uint32_t)v109 >> 1) >= (uint32_t)(v115 - v129);
        } else {
            v15 = (uint32_t)(int32_t)((uint32_t)v109 >> 1) < (uint32_t)(v129 - v115);
        }
    } else {
        if (b == 0) return ret(v15);
        if (i32(b + 0x248) < 0) {
            int32_t v52 = i32(self + 4);
            int32_t v53 = i32(v52 + 0x260);
            int32_t v57 = call_at(i32(i32(v53) + 0x18), 0x1B9354, v53, b, c, self, x0);
            int32_t v60 = i32(v52 + 0x260);
            int32_t v62 = i32(v60);
            int32_t v65 = i32(i32(v57 + 0x2C) + 0x1C);
            int32_t v66 = call_at(i32(v62 + 0x18), 0x1B936C, v60, v62);
            int32_t v71 = 0;
            if (i32(v66 + 0x6C) == 0) v71 = call(f_0013B210, 0x1B9384, v66, v66);
            int32_t v76 = i32(b + 0x260);
            int32_t v80 = call_at(i32(i32(v76) + 0x18), 0x1B939C, v76);
            int32_t v85 = 0;
            if (i32(v80 + 0x6C) == 0) v85 = call(f_0013B210, 0x1B93B4, v80, v80);
            if ((uint32_t)v71 >= (uint32_t)v85) {
                v15 = (uint32_t)(int32_t)((uint32_t)v65 >> 1) >= (uint32_t)(v71 - v85);
            } else {
                v15 = (uint32_t)(int32_t)((uint32_t)v65 >> 1) < (uint32_t)(v85 - v71);
            }
        } else {
            int32_t v24 = i32(i32(b + 0x1DC) * 4 + kDriverTable);
            u64(frame.sp) = u64(v24 + 0x18);
            int32_t v26 = i32(self + 0x18);
            if (c != 0) i32(frame.sp) = v26 - 1;
            int32_t v36 = i32(i32(self + 8) * 4 + kDriverTable);
            int32_t v45 = i32(self + 0x1C) - i32(frame.sp + 4) - (i32(frame.sp) < v26);
            int32_t v47 = i32(v36 + 0x40) - i32(v24 + 0x40) - ((uint32_t)i32(v36 + 0x30) < (uint32_t)i32(v24 + 0x30));
            v15 = 1;
            if (v45 >= v47) {
                v15 = 1;
                if (v47 >= v45) return ret(v15);
                i32(self + 0xE0) = v15;
                return ret(v15);
            }
        }
    }
    i32(self + 0xDC) = v15;
    return ret(v15);
}
DECOMP_PORT(001B9220, kDiffNoResult)

static void decomp_001B94B0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x90);
    int32_t v9 = i32(self + 0x94);
    if (v8 != v9) {
        i32(self + 0x90) = v9;
        i32(self + 0xFC) = 0;
        if (v9 == 0) {
            i32(self + 0x18) = -1;
            int32_t v12 = call(f_00176768, 0x1B94F0);
            int32_t v15 = i32(v12 + 0x34);
            v9 = call(f_00179920, 0x1B94FC, -1);
            if (i32(self + 8) == v9) {
                v9 = 1;
                if (v8 == 1) {
                    v9 = i32(self + 0xDC);
                    if (v9 != 0 && v15 == 0) {
                        v9 = call_at(i32(i32(self) + 0x24), 0x1B953C, self, 8);
                        if (v9 != 0) return tail(frame, f_001773B0);
                    }
                }
            }
        }
    }
    return ret(v9);
}
DECOMP_PORT(001B94B0, 0)

static void decomp_001B9578(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v35;
    int32_t v8 = i32(kRaceLaps);
    int32_t v9 = i32(self + 0x40);
    if (i32(self + 0x38) == 0 && call(f_002CE180, 0x1B95B0) != 0) {
        int32_t v17 = i32(self + 8);
        int32_t v18 = i32(self + 0x74);
        i32(frame.sp + 4) = 1;
        i8(frame.sp + 8) = v17;
        i16(frame.sp + 0xC) = v18;
        i16(frame.sp + 0xA) = v8 - v9 + 1;
        call(f_002CE218, 0x1B95DC);
    }
    if (i32(i32(self + 4) + 0xC) != 0x50434152) {
        v35 = i32(self + 0x38);
    } else {
        call(f_00257BB8, 0x1B960C, 3, i32(self + 8), i32(self + 0x44), Num(0.0f));
        v35 = i32(self + 0x38);
    }
    call(f_001B0988, 0x1B9624, i32(self + 8), v8 - v9 + 1, i32(self + 0x74), v35 ^ 1);
    call(f_0018A950, 0x1B9630, i32(self + 4), 3);
    i32(self + 0x34) = 1;
    return ret(1);
}
DECOMP_PORT(001B9578, kDiffNoResult)

static void decomp_001B9650(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v268;
    int32_t v272;
    int32_t v17;
    Num r274;
    int32_t v285;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    int32_t v44;
    int32_t v45;
    int32_t v46;
    int32_t v296;
    Num r299;
    int32_t v49;
    int32_t v306;
    int32_t v51;
    int32_t v53;
    int32_t v327;
    int32_t v333;
    int32_t v337;
    int32_t v86;
    int32_t v342;
    int32_t v344;
    int32_t v345;
    int32_t v90;
    int32_t v355;
    Num r356;
    int32_t v360;
    int32_t v109;
    int32_t v120;
    int32_t v122;
    int32_t v125;
    int32_t v126;
    int32_t i;
    int32_t v130;
    int32_t v131;
    int32_t v134;
    int32_t v390;
    int32_t v391;
    int32_t v142;
    int32_t v172;
    int32_t v176;
    int32_t v290;
    int32_t v182;
    int32_t v291;
    int32_t v190;
    Num r193;
    Num r194;
    int32_t v195;
    int32_t v201;
    int32_t v202;
    Num r228;
    Num r230;
    Num r231;
    Num r236;
    int32_t v241;
    int32_t v242;
    Num r243;
    int32_t v250;
    int32_t v253;
    int32_t v254;
    v17 = i32(self + 0x94);
    if (v17 == 3) {
        v33 = i32(self + 0xA4);
    } else {
        if (i32(self + 0x40) < i32(kRaceLaps)) {
            v33 = i32(self + 0xA4);
        } else {
            call(f_00331E48, 0x1B96C0, 0x3FD5A8 /* "deity: Hacking in Checker flag for in-the-zone (car %d)" */, i32(self + 8), x0);
            i32(0x4852A0) = 3;
            v33 = i32(self + 0xA4);
            v34 = kDriverTable;
            v35 = 0x7F;
            for (;;) {
                v36 = i32(v34);
                if (v36 != 0) i32(v36 + 0x94) = 3;
                v37 = i32(v34 + 4);
                if (v37 != 0) i32(v37 + 0x94) = 3;
                v38 = i32(v34 + 8);
                if (v38 != 0) i32(v38 + 0x94) = 3;
                v39 = i32(v34 + 0xC);
                if (v39 != 0) i32(v39 + 0x94) = 3;
                v40 = i32(v34 + 0x10);
                if (v40 != 0) i32(v40 + 0x94) = 3;
                v41 = i32(v34 + 0x14);
                if (v41 != 0) i32(v41 + 0x94) = 3;
                v42 = i32(v34 + 0x18);
                if (v42 != 0) i32(v42 + 0x94) = 3;
                v43 = i32(v34 + 0x1C);
                if (v43 != 0) i32(v43 + 0x94) = 3;
                v44 = i32(v34 + 0x20);
                if (v44 != 0) i32(v44 + 0x94) = 3;
                v45 = i32(v34 + 0x24);
                if (v45 != 0) i32(v45 + 0x94) = 3;
                v35 -= 0xA;
                v34 += 0x28;
                if (v35 < 0) {
                    v17 = 3;
                    break;
                }
            }
        }
    }
    v46 = 3;
    if (v33 == 0 || v17 == 3) {
        v49 = i32(self + 8);
        v51 = 0;
        if (v49 != i32(0x485280)) {
            v53 = i32(self + 0x90);
            if (v17 != 3) goto L1B9830;
            if (v53 != v17 && i32(i32(i32(0x485280) * 4 + kDriverTable) + 0x90) == 0) {
                v17 = v53;
                v51 = 1;
                call(f_00331E48, 0x1B97E0, 0x3FD5E0 /* "deity: skipping checker (car %d)" */, i32(self + 8), v49, v53, 0x480000);
            }
            if (v17 != 3) {
                v49 = i32(self + 8);
            } else {
                if (call(f_00176798, 0x1B97F4) != 2 && i32(self + 0x40) < i32(kRaceLaps)) {
                    v17 = i32(self + 0x90);
                    call(f_00331E48, 0x1B9824, 0x3FD608 /* "deity: car %d is skipping checker (non-race)" */, i32(self + 8));
                    v51 = 1;
                }
                v49 = i32(self + 8);
            }
        }
        v53 = i32(self + 0x90);
L1B9830:
        if (i32(0x485284) != 0) {
            v86 = i32(self + 0x40);
        } else {
            if (v17 != 0) goto L1B9858;
            v86 = i32(self + 0x40);
        }
        i32(self + 0x40) = v86 + 1;
L1B9858:
        i32(self + 0x30) = 0;
        v90 = i32(0x485280);
        if (v49 == i32(0x485288)) {
            v90 = i32(0x485280);
            if (i32(0x4852A0) == 1) {
                i32(0x485024) = i32(0x485024) + 1;
                i32(0x4852D4) = i32(0x4852D4) + 1;
                v49 = i32(self + 8);
                v90 = i32(0x485280);
            }
        }
        if (v49 == v90) i32(0x485284) = i32(self + 0x40);
        if (v53 == 0) {
            if (v17 != 0 && i32(self + 0x98) == 0) call(f_001B9ED0, 0x1B99CC, self, 0);
        } else {
            if (v17 == 0) {
                call(f_00331E48, 0x1B98D8, 0x3FD638 /* "car %d crossed to green under yellow" */, i32(self + 8), v49, v53);
                v109 = i32(self + 0x44);
                if (v109 - 1 > 0) {
                    v120 = i32(v109 * 4 + 0xA23F8) * 4;
                    v122 = i32(self + 8) * 4;
                    v125 = i32(v122 + kDriverTable);
                    v126 = i32(v120 + kDriverTable);
                    v130 = i32(v125 + 0x40);
                    v131 = i32(v126 + 0x40);
                    if (i32(v125 + 0x3C) == 0) {
                        v134 = v130 < v131;
                        if (i32(v126 + 0x3C) == 0) {
                            if (v134 != 0) goto L1B99D4;
                            goto L1B995C;
                        }
                    }
                    v131 = 1;
                    v130 = 1;
L1B995C:
                    v142 = v131 < v130;
                    if (v142 != 0 || (uint32_t)i32(i32(v120 + kDriverTable) + 0x30) < (uint32_t)i32(i32(v122 + kDriverTable) + 0x30)) call(f_001773B0, 0x1B99A4, kKeep, i32(self + 0xC), v142, v120, v122, 0x480000);
                }
            }
        }
L1B99D4:
        v172 = 0;
        if ((i32(0x484FEC) & 0x80000) != 0) {
            v176 = i32(self + 0x44);
            v172 = eod_last_man_survivors((uint32_t)self, v176) < v176;
            if (v172 != 0) {
                v17 = 3;
                i32(self + 0x94) = 3;
            }
        }
        if (v51 != 0 && v172 == 0) {
            v182 = i32(self + 0x40);
        } else {
            call(f_001B94B0, 0x1B9A2C, self);
            v182 = i32(self + 0x40);
        }
        if (v182 < 2) {
            if (v182 != 1) {
                f32(self + 0x58) = x0;
                goto L1B9E90;
            }
            if (i32(0x485280) == i32(self + 8) && call(f_00176798, 0x1B9E20) == 2) {
                i = 0;
                if (i32(kDriverCount) > 0) {
                    for (;;) {
                        v390 = i32(i * 4 + kDriverTable);
                        ++i;
                        v391 = i < i32(kDriverCount);
                        f32(v390 + 0x28) = x0;
                        if (v391 == 0) break;
                    }
                }
            }
            if (v17 == 3) call(f_001B9578, 0x1B9E78, self);
            if (call(f_00176798, 0x1B9E80) != 2) f32(self + 0x28) = x0;
        } else {
            v190 = i32(self + 4);
            r193 = x0 - f32(self + 0x28);
            r194 = f32(self + 0x2C);
            v195 = i32(i32(v190 + 0x98) + 0x54);
            f32(self + 0x50) = r193;
            f32(self + 0x2C) = r193;
            call_at(v195, 0x1B9A60, v190);
            v201 = i32(0x485284);
            v202 = i32(kRaceLaps);
            if (i32(i32(self + 4) + 0xC) == 0x50434152) call(f_00257BB8, 0x1B9A98, 4, i32(self + 8), v202 - v201 + 1, Num(f32(self + 0x2C)));
            call(f_00118E68, 0x1B9AA8, i32(self + 8), Num(x0 - f32(self + 0x24)));
            if (i32(self + 0x38) == 0) {
                r228 = f32(self + 0x4C);
                r230 = f32(self + 0x2C);
                if (0.1f < r228) r230 = min(r230, r228);
                f32(self + 0x4C) = r230;
                r231 = f32(self + 0x54);
                r236 = f32(self + 0x4C);
                if (0.1f < r231) r236 = min(r236, r231);
                f32(self + 0x54) = r236;
            }
            call(f_0018A980, 0x1B9B10);
            v241 = i32(self + 0x40);
            v242 = i32(self + 8);
            r243 = f32(self + 0x2C);
            f32(self + 0x28) = x0;
            f32(self + 0x58) = x0;
            v250 = i32(v242 * 4 + kDriverTable);
            v253 = i32(v250 + 0x38);
            v254 = i32(v250 + 0x44);
            call(f_001B07F8, 0x1B9B5C, v242, v241 - 1, v254, v253 ^ 1, r243);
            if (v253 != 0) {
                v268 = i32(self + 0x40);
            } else {
                if (call(f_002CE180, 0x1B9B6C) != 0) {
                    i8(frame.sp + 0xC) = v242;
                    i16(frame.sp + 0xE) = v241 - 1;
                    f32(frame.sp + 8) = r243;
                    i8(frame.sp + 0x10) = v254;
                    i32(frame.sp + 4) = 0;
                    call(f_002CE218, 0x1B9B90);
                }
                v268 = i32(self + 0x40);
            }
            v272 = i32(self + 0x44);
            r274 = f32(self + 0x2C);
            i8(frame.sp) = i32(self + 8);
            i8(frame.sp + 1) = v272;
            i16(frame.sp + 2) = v268 - 1;
            f32(frame.sp + 4) = r274;
            f32(frame.sp + 8) = r194;
            call(f_001BF8C8, 0x1B9BC8);
            if (i32(self + 0x44) == 1) i32(self + 0x74) = i32(self + 0x74) + 1;
            v285 = i32(0x484FEC);
            if ((v285 & 0x40000) != 0) {
                v290 = (i32(self + 0x40) ^ 1) & 1;
                if (v17 == 3) v290 = i32(self + 0xB4);
                v291 = 0;
                if (v290 != 0) v291 = v285 == 0x42108;
                v296 = i32(self + 4);
                i32(self + 0xBC) = v291;
                r299 = f32(v296 + 0x490);
                v306 = i32(self + 0xE8);
                f32(frame.sp + 0x30) = f32(v296 + 0x58) + f32(v296 + 0x7C) * r299;
                f32(frame.sp + 0x34) = f32(v296 + 0x5C) + f32(v296 + 0x80) * r299;
                f32(frame.sp + 0x38) = f32(v296 + 0x60) + f32(v296 + 0x84) * r299;
                u64(frame.sp + 0x20) = u64(frame.sp + 0x30);
                i32(frame.sp + 0x28) = i32(frame.sp + 0x38);
                f32(frame.sp + 0x10) = f32(frame.sp + 0x20);
                f32(frame.sp + 0x14) = f32(frame.sp + 0x28);
                call(f_0013BB60, 0x1B9CBC, v306, v290 == 0 ? 4 : 0x204, frame.sp + 0x10, 0, v296 + 0x58, v296 + 0x7C);
                i32(self + 0xB4) = v290;
                i32(i32(self + 0xE8) + 0x68) = 0;
            }
            if (v17 != 3 && v172 == 0) {
                v327 = i32(self + 0x98);
            } else {
                call(f_001B9578, 0x1B9CE4, self);
                v327 = i32(self + 0x98);
            }
            if (v327 != 0) {
                v337 = i32(self + 0x44);
            } else {
                if (i32(self + 0xA0) == 0) {
                    v337 = i32(self + 0x44);
                } else {
                    v333 = i32(self + 0xF0);
                    i32(self + 0xF0) = v333 + 1;
                    if (v333 + 1 >= 2) i32(self + 0xA4) = 1;
                    v337 = i32(self + 0x44);
                }
            }
            if (v337 == 1) {
                v342 = i32(0x4852E0);
                if (v342 == -1) {
                    v344 = i32(self + 8);
                } else {
                    v344 = i32(self + 8);
                    v345 = i32(0x4852C8);
                    if (v342 != v344) {
                        i32(0x4852C8) = v345 + 1;
                        if (i32(self + 0x74) == v337) i32(0x4852CC) = i32(0x4852CC) + 1;
                        v344 = i32(self + 8);
                    }
                }
                i32(0x4852E0) = v344;
            }
            v355 = i32(0x4852E4);
            r356 = f32(0x4852E8) + f32(self + 0x2C);
            i32(0x4852E4) = v355 + 1;
            f32(0x4852E8) = r356;
            v360 = i32(self + 0x40);
            f32(0x4852D8) = r356 / to_float(v355 + 1);
            f32(self + 0x5C) = (f32(self + 0x2C) + f32(self + 0x5C) * to_float(v360 - 2)) / to_float(v360 - 1);
        }
        f32(self + 0x58) = x0;
L1B9E90:
        f32(self + 0x24) = x0;
        v46 = call(f_001B7A00, 0x1B9E98);
    }
    return ret(v46);
}
DECOMP_PORT(001B9650, kDiffNoResult)

static void decomp_001B9ED0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v34;
    int32_t v98;
    int32_t v107;
    int32_t v110;
    int32_t v6 = i32(0x485020);
    int32_t v17 = i32(0x485288);
    i32(self + 0x18) = v6;
    int32_t v19 = i32(self + 8);
    i32(0x485020) = v6 + 1;
    if (v19 != v17 && v17 >= 0) {
        if (i32(i32(v17 * 4 + kDriverTable) + 0x90) != 0) {
            i32(self + 0xEC) = 0;
        } else {
            i32(self + 0xEC) = 1;
        }
    } else {
        i32(self + 0xEC) = 0;
    }
    int32_t v28 = i32(self + 0x40);
    int32_t v31 = i32(0x485024) >= 2;
    i32(self + 0x1C) = v28;
    if ((v31 == 0 || i32(0x485288) < 0) && b == 0) {
        v98 = i32(self + 0xEC);
        if (v98 != 0) {
            i32(self + 0x1C) = v28 + 1;
            i32(self + 0x18) = i32(self + 0x18) | 0x10000;
        }
    } else {
        if (v31 != 0 && i32(0x485288) >= 0) {
            v34 = i32(self + 0x18);
        } else {
            int32_t v39 = call(f_001389B0, 0x1B9FA8, i32(0x485288), frame.sp);
            call(f_00331E48, 0x1B9FBC, 0x3FD680 /* "deity: forcing pit donut on #%d (yl = %d, bc = %s)" */, i32(self + 0xC), i32(0x485024), v39);
            v34 = i32(self + 0x18);
        }
        int32_t v50 = i32(0x485288);
        i32(self + 0x18) = v34 | 0x20000;
        if (v50 < 0) {
            i32(self + 0x1C) = 0;
        } else {
            int32_t v59 = i32(v50 * 4 + kDriverTable);
            int32_t v60 = i32(i32(self + 8) * 4 + kDriverTable);
            i32(self + 0x1C) = i32(v59 + 0x1C) - (i32(v59 + 0x40) - i32(v60 + 0x40) - ((uint32_t)i32(v59 + 0x30) < (uint32_t)i32(v60 + 0x30)));
        }
        int32_t v72 = i32(0x485288);
        if (v72 < 0) {
            v98 = i32(self + 0xEC);
        } else {
            int32_t v80 = i32(v72 * 4 + kDriverTable);
            int32_t v81 = i32(i32(self + 8) * 4 + kDriverTable);
            int32_t v90 = i32(v81 + 0x40);
            call(f_00177388, 0x1BA094, kKeep, i32(self + 0x1C), i32(v80 + 0x1C), i32(v80 + 0x40) - v90 - ((uint32_t)i32(v80 + 0x30) < (uint32_t)i32(v81 + 0x30)), v90, v80 + 0x24);
            v98 = i32(self + 0xEC);
        }
    }
    if (b == 0) {
        v107 = 0x3FD730 /* "s/f-line" */;
    } else {
        v107 = 0x3FD720 /* "pit-exit" */;
    }
    if (v98 == 0) {
        v110 = 0x3FD748 /* "not-freak" */;
    } else {
        v110 = 0x3FD740 /* "freak" */;
    }
    int32_t v114 = call(f_001389B0, 0x1BA108, i32(0x485288), frame.sp);
    return ret(call(f_00177388, 0x1BA128, kKeep, i32(self + 0xC), i32(self + 0x18), i32(0x485024), v107, v110, v114));
}
DECOMP_PORT(001B9ED0, kDiffNoResult)

static void decomp_001BA150(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v64;
    int32_t v11;
    int32_t v12;
    Num r13;
    int32_t v51;
    int32_t v55;
    v11 = i32(self + 0xB4);
    v12 = i32(self + 0xB0);
    r13 = f32(v11 + 0x490);
    f32(frame.sp + 0x20) = f32(v11 + 0x58) + f32(v11 + 0x7C) * r13;
    f32(frame.sp + 0x24) = f32(v11 + 0x5C) + f32(v11 + 0x80) * r13;
    f32(frame.sp + 0x28) = f32(v11 + 0x60) + f32(v11 + 0x84) * r13;
    u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
    i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
    f32(frame.sp) = f32(frame.sp + 0x10);
    f32(frame.sp + 4) = f32(frame.sp + 0x18);
    call(f_0013A3A0, 0x1BA1F0, v12, frame.sp, 0, 1);
    if (i32(0x4852A0) != 1) {
        v64 = i32(self + 0xB8);
        v51 = call_at(i32(i32(v64) + 8), 0x1BA298, v64);
    } else {
        if (i32(0x485284) == 0) {
            if (call(f_001B61E8, 0x1BA21C) != 0) goto L5;
            if (i32(0x485284) == 0) goto L1BA244;
        }
        if (i32(0x4852C0) != 0) goto L5;
L1BA244:
        if (i32(0x4850A4) == 0) {
            v51 = 0x480000;
            if (i32(kRaceLaps) != i32(0x485284)) return ret(v51);
            v55 = i32(self + 0xB8);
            goto L1BA270;
        }
L5:
        v55 = i32(self + 0xB8);
L1BA270:
        v51 = call_at(i32(i32(v55) + 8), 0x1BA280, v55);
    }
    return ret(v51);
}
DECOMP_PORT(001BA150, 0)

static void decomp_001BA2B0(void) {
    Frame frame(0x2B0);
    int32_t v132;
    int32_t v135;
    int32_t v8;
    int32_t i;
    uint64_t v140;
    int32_t v22;
    int32_t v150;
    int32_t v27;
    int32_t v30;
    int32_t v32;
    int32_t v35;
    int32_t v40;
    int32_t j;
    int32_t v47;
    int32_t v56;
    int32_t v63;
    int32_t v64;
    int32_t v71;
    int32_t v74;
    int32_t v81;
    int32_t v92;
    int32_t v96;
    int32_t v99;
    int32_t v101;
    uint64_t v106;
    int32_t v118;
    int32_t k;
    int32_t v120;
    int32_t v121;
    int32_t v126;
    int32_t v127;
    v8 = 0;
    i = 0;
    call(f_00331E48, 0x1BA2F4, 0x3FD758 /* "dump follow" */);
    v22 = 1;
    if (i32(kDriverCount) > 0) {
        for (;;) {
            v27 = i32(i * 4 + kDriverTable);
            v30 = i32(kDriverCount);
            if (i32(v27 + 0xD4) == 0) {
                v32 = 0;
                if (i32(v27 + 0x98) == 0) {
                    if (i32(v27 + 0x90) != 0) v32 = i32(v27 + 0x9C) == 0;
                    v35 = v8 * 4;
                    if (v32 != 0) {
                        ++v8;
                        i32(frame.sp + v35) = v27;
                    }
                }
                v30 = i32(kDriverCount);
            }
            ++i;
            if (i >= v30) {
                v22 = 1;
                v40 = i32(frame.sp);
                if (v8 != 1) break;
                j = 0;
                v8 = 0;
                v47 = call(f_001389B0, 0x1BA394, i32(v40 + 8), frame.sp + 0x200);
                call(f_00331E48, 0x1BA3A0, 0x3FD768 /* "%s leads alone" */, v47);
                v22 = i32(kDriverCount);
                if (v22 <= 0) return ret(v22);
                v56 = i32(v40);
                for (;;) {
                    v63 = i32(j * 4 + kDriverTable);
                    v64 = call_at(i32(v56 + 0x1C), 0x1BA3CC, v40, v56);
                    if (i32(v63 + 0xD4) == v64) {
                        v71 = 0;
                        if (i32(v63 + 0x98) == 0) {
                            if (i32(v63 + 0x90) != 0) v71 = i32(v63 + 0x9C) == 0;
                            v74 = v8 * 4;
                            if (v71 != 0) {
                                ++v8;
                                i32(frame.sp + v74) = v63;
                            }
                        }
                    }
                    if (v8 != 2) {
                        v81 = call(f_001389B0, 0x1BA428, i32(v40 + 8), frame.sp + 0x200);
                        call(f_00331E48, 0x1BA434, 0x3FD778, v81);
                    }
                    ++j;
                    v22 = j < i32(kDriverCount);
                    if (v22 == 0) goto L1BA448;
                    v56 = i32(v40);
                }
            }
        }
    }
L1BA448:
    v92 = 0;
    if (v8 > 0) {
        v22 = v92 * 4;
        for (;;) {
            v96 = i32(frame.sp + v22);
            v99 = v92 + 1;
            v101 = call(f_001389B0, 0x1BA478, i32(v96 + 8), frame.sp + 0x200);
            v106 = call_wide(f_003A3CC8, 0x1BA484, Num(f32(v96 + 0xD8)));
            call(f_00331E48, 0x1BA498, 0x3FD798 /* "lane %d led by %s, at lat %+.1f" */, v92, v101, v106);
            v118 = i32(kDriverCount);
            for (;;) {
                k = 0;
                if (v118 > 0) {
                    v120 = i32(v96);
                    for (;;) {
                        v121 = k * 4;
                        v126 = i32(v121 + kDriverTable);
                        v127 = call_at(i32(v120 + 0x1C), 0x1BA4D0, v96);
                        v132 = i32(kDriverCount);
                        if (i32(v126 + 0xD4) == v127) {
                            v96 = i32(v121 + kDriverTable);
                            v135 = call(f_001389B0, 0x1BA4EC, i32(v96 + 8), frame.sp + 0x200);
                            v140 = call_wide(f_003A3CC8, 0x1BA4F8, Num(f32(v96 + 0xD8)));
                            call(f_00331E48, 0x1BA50C, 0x3FD7B8, v135, v140);
                            v150 = i32(kDriverCount);
                            goto L1BA528;
                        }
                        ++k;
                        if (k >= v132) break;
                        v120 = i32(v96);
                    }
                }
                v150 = i32(kDriverCount);
L1BA528:
                v118 = i32(kDriverCount);
                if (k == v150) {
                    call(f_00331E48, 0x1BA53C, 0x3FD7D8);
                    v92 = v99;
                    v22 = v92 * 4;
                    if (v92 < v8) break;
                    return ret(v22);
                }
            }
        }
    }
    return ret(v22);
}
DECOMP_PORT(001BA2B0, kDiffNoResult)

static void decomp_001BA580(void) {
    Frame frame(0x300);
    int32_t v46;
    int32_t v62;
    int32_t v89;
    int32_t v96;
    int32_t v143;
    int32_t v163;
    int32_t v178;
    int32_t v434;
    int32_t v451;
    call(f_002A1108, 0x1BA5B4);
    i32(frame.sp + 0x250) = (int32_t)0xFFFF0000u;
    uint64_t v21 = u64(0x3FD860);
    u64(frame.sp + 0x10) = u64(0x3FD858);
    u64(frame.sp + 0x18) = v21;
    i32(frame.sp + 0x250) = i32(frame.sp + 0x250) | 0xFFFF;
    uint64_t v26 = u64(0x3FD898);
    int32_t v27 = i32(0x3FD8A0);
    u64(frame.sp + 0x20) = u64(0x3FD890);
    u64(frame.sp + 0x28) = v26;
    i32(frame.sp + 0x30) = v27;
    call(f_002A0FB0, 0x1BA638, 7, 7, 0x113, 0x32, (int32_t)0x8F000000u);
    int32_t v36 = i32(0x485280);
    if (v36 >= 0 && v36 < i32(kDriverCount)) {
        v46 = i32(i32(v36 * 4 + kDriverTable) + 0xC);
    } else {
        v46 = -1 < v36 ? 0x3E7 : -1;
    }
    int32_t v52 = i32(0x485288);
    if (v52 >= 0 && v52 < i32(kDriverCount)) {
        v62 = i32(i32(v52 * 4 + kDriverTable) + 0xC);
    } else {
        v62 = -1 < v52 ? 0x3E7 : -1;
    }
    Num r69 = call_f(f_001B6800, 0x1BA6D8, kKeep, kKeep, 0x480000);
    uint64_t v71 = call_wide(f_003A3CC8, 0x1BA6E0, r69);
    int32_t v78 = i32(0x3CE914);
    if (i32(0x4852C0) == 0) {
        v89 = 0x3FD8E0;
    } else {
        v89 = 0x3FD8D8 /* "Rst" */;
    }
    if (i32(0x4853A8) <= 0) {
        v96 = 0x3FD8E0;
    } else {
        v96 = i32(0x4853AC);
    }
    int32_t v97 = i32(0x485284);
    int32_t v99 = i32(frame.sp + v78 * 4 + 0x20);
    u64(frame.sp) = v71;
    call(f_003A7068, 0x1BA770, frame.sp + 0x40, 0x3FD8A8 /* "Lead: #%2d Lap: %3d Best: %3d %3s %s %s (%.2f)" */, v46, v97, v62, v99, v89, v96);
    call(f_002A0F88, 0x1BA788, 0xC, 0xC, frame.sp + 0x40, -1);
    int32_t v115 = call(f_001D3F98, 0x1BA790, 0);
    if (v115 >= i32(kDriverCount)) {
        i32(frame.sp + 0x258) = frame.sp + 0x10;
        call(f_003A7068, 0x1BA958, frame.sp + 0x40, 0x3FD940 /* "Flag: %s" */, i32(i32(frame.sp + 0x258) + i32(0x4852A0) * 4));
        call(f_002A0F88, 0x1BA970, 0xC, 0x16, frame.sp + 0x40, -1);
    } else {
        int32_t v124 = call(f_001D3F98, 0x1BA7B0, 0);
        int32_t v131 = i32(v124 * 4 + kDriverTable);
        int32_t v133 = i32(0x4852A0);
        i32(frame.sp + 0x258) = frame.sp + 0x10;
        int32_t v137 = i32(v131 + 0x90);
        int32_t v139 = i32(frame.sp + 0x258);
        int32_t v141 = i32(v131 + 0xD4);
        if (v141 == 0) {
            v143 = 0;
        } else {
            v143 = i32(v141 + 0x248);
        }
        call(f_003A7068, 0x1BA814, frame.sp + 0x40, 0x3FD8E8 /* "Flag: %s  CarFlag: %7s Follow %d" */, i32(frame.sp + v133 * 4 + 0x10), i32(v139 + v137 * 4), v143);
        call(f_002A0F88, 0x1BA82C, 0xC, 0x18, frame.sp + 0x40, -1);
        if (v131 == 0) {
            v163 = 0x3FD8E0;
        } else if (i32(v131 + 0xDC) == 0) {
            if (i32(v131 + 0xE0) == 0) {
                v163 = 0x3FD938;
            } else {
                v163 = 0x3FD930;
            }
        } else {
            v163 = 0x3FD928;
        }
        int32_t v170 = call(f_001B78B8, 0x1BA87C, i32(v131 + 8));
        int32_t v175 = i32(0x485280);
        int32_t v176 = i32(v131 + 8);
        if (v176 != v175) {
            int32_t v184 = i32(v176 * 4 + kDriverTable);
            int32_t v185 = i32(v175 * 4 + kDriverTable);
            v178 = i32(v184 + 0x40) - i32(v185 + 0x40) - ((uint32_t)i32(v184 + 0x30) < (uint32_t)i32(v185 + 0x30)) >= -1;
        } else {
            v178 = 1;
        }
        call(f_003A7068, 0x1BA90C, frame.sp + 0x40, 0x3FD910 /* "%3s %x;%d %c%c %x" */, v163, i32(v131 + 0x18), i32(v131 + 0x1C), v170 != 0 ? 0x4C : 0x6C, v178 == 0 ? 0x72 : 0x52, i32(v131 + 0x154));
        call(f_002A0F88, 0x1BA924, 0xC, 0x24, frame.sp + 0x40, -1);
    }
    if (i32(0x3CE918) != 0) {
        int32_t v249 = 0x19;
        int32_t i = 0;
        call(f_002A0FB0, 0x1BA9B0, 0x12A, 5, 0x278, i32(kDriverCount) * 0xE + 0x1B, (int32_t)0x8F000000u);
        call(f_002A0F88, 0x1BA9CC, 0x12C, 7, 0x3FD950 /* "Driver" */, -1);
        call(f_002A0F88, 0x1BA9E8, 0x1B8, 7, 0x3FD958 /* "Lap" */, -1);
        call(f_002A0F88, 0x1BAA04, 0x1E0, 7, 0x3FD960 /* "Pit" */, -1);
        call(f_002A0F88, 0x1BAA20, 0x1F4, 7, 0x3FD968 /* "Flag" */, -1);
        call(f_002A0F88, 0x1BAA3C, 0x21C, 7, 0x3FD970 /* "Follow" */, -1);
        call(f_002A0F88, 0x1BAA58, 0x258, 7, 0x3FD978 /* "Long." */, -1);
        if (i32(kDriverCount) > 0) {
            i32(frame.sp + 0x254) = frame.sp + 0x240;
            for (;;) {
                int32_t v314 = i * 4;
                int32_t v319 = i32(v314 + kContestRankA);
                call(f_00176768, 0x1BAA94);
                int32_t v330 = call(f_00176798, 0x1BAAA0) != 2 ? i : v319;
                int32_t v336 = i32(v330 * 4 + kDriverTable);
                int32_t v340 = i32(v336 + 4);
                call(f_003A7068, 0x1BAAD8, frame.sp + 0x140, 0x3FD980 /* "%3d:" */, i32(v336 + 0xC), 0x480000);
                int32_t v345 = call(f_001D3F98, 0x1BAAE0, 0);
                int32_t v354 = i32(v336 + 8) != v345 ? (int32_t)i32(frame.sp + 0x250) : -256;
                call(f_002A0F88, 0x1BAB04, 0x12C, v249, frame.sp + 0x140, v354);
                call(f_003A7068, 0x1BAB18, frame.sp + 0x140, 0x3FD988, v340 + 0x1E4);
                call(f_002A0F88, 0x1BAB2C, 0x14A, v249, frame.sp + 0x140, v354);
                call(f_003A7068, 0x1BAB40, frame.sp + 0x140, 0x3FD990, i32(v336 + 0x40));
                call(f_002A0F88, 0x1BAB54, 0x1B8, v249, frame.sp + 0x140, v354);
                call(f_003A7068, 0x1BAB84, frame.sp + 0x140, 0x3FD998, i8(i32(v336 + 0x20) + i32(v336 + 0x98) * 2 + 0x3FD9A0 /* " LpP" */), 0x400000 /* "rdtrdmg.sfx" */);
                call(f_002A0F88, 0x1BAB98, 0x1E0, v249, frame.sp + 0x140, v354);
                call(f_003A7068, 0x1BABB8, frame.sp + 0x140, 0x3FD9A8, i32(i32(frame.sp + 0x258) + i32(v336 + 0x90) * 4));
                call(f_002A0F88, 0x1BABCC, 0x1F4, v249, frame.sp + 0x140, v354);
                if (call_at(i32(i32(v336) + 0x3C), 0x1BABDC, v336) == 0) {
                    v434 = 0x3FD9B8;
                } else {
                    v434 = 0x3FD9B0;
                }
                call(f_003A7068, 0x1BAC08, frame.sp + 0x140, 0x3FD9A8, v434, 0x400000 /* "rdtrdmg.sfx" */);
                call(f_002A0F88, 0x1BAC1C, 0x208, v249, frame.sp + 0x140, v354);
                int32_t v450 = i32(v336 + 0xD4);
                if (v450 == 0) {
                    v451 = -40;
                } else {
                    v451 = i32(v450 + 0x248);
                }
                ++i;
                int32_t v453 = call(f_00138AD8, 0x1BAC38, v451, i32(frame.sp + 0x254));
                call(f_003A7068, 0x1BAC48, frame.sp + 0x140, 0x3FD9C0, v453);
                call(f_002A0F88, 0x1BAC5C, 0x21C, v249, frame.sp + 0x140, v354);
                call(f_003A7068, 0x1BAC94, frame.sp + 0x140, 0x3FD9C8 /* "%3d" */, i32(i32(i32(v314 + kContestRankB) * 4 + kDriverTable) + 0xC), 0x400000 /* "rdtrdmg.sfx" */);
                int32_t v486 = v249;
                v249 += 0xE;
                call(f_002A0F88, 0x1BACB0, 0x258, v486, frame.sp + 0x140, -1);
                if (i >= i32(kDriverCount)) break;
            }
        }
    }
    int32_t v498 = i32(0x4853A8);
    if (v498 != 0) i32(0x4853A8) = v498 - 1;
    return ret(call(f_002A0F40, 0x1BACE0));
}
DECOMP_PORT(001BA580, 0)

static void decomp_001BAD10(void) {
    int32_t v57;
    int32_t v0 = 0x480000;
    int32_t v1 = u16(0x4853A4);
    i16(0x4853A4) = 0;
    if (v1 != 0) {
        v0 = 0x400000 /* "rdtrdmg.sfx" */;
        if ((uint32_t)(v1 - 0x63) < (uint32_t)0x17) {
            int32_t v7 = v0 - 0x25F0;
            if (v1 == 0x63) {
                i32(0x4852A0) = 3;
                int32_t v46 = kDriverTable;
                int32_t v47 = 0x7F;
                for (;;) {
                    int32_t v48 = i32(v46);
                    if (v48 != 0) i32(v48 + 0x94) = 3;
                    int32_t v49 = i32(v46 + 4);
                    if (v49 != 0) i32(v49 + 0x94) = 3;
                    int32_t v50 = i32(v46 + 8);
                    if (v50 != 0) i32(v50 + 0x94) = 3;
                    int32_t v51 = i32(v46 + 0xC);
                    if (v51 != 0) i32(v51 + 0x94) = 3;
                    int32_t v52 = i32(v46 + 0x10);
                    if (v52 != 0) i32(v52 + 0x94) = 3;
                    int32_t v53 = i32(v46 + 0x14);
                    if (v53 != 0) i32(v53 + 0x94) = 3;
                    int32_t v54 = i32(v46 + 0x18);
                    if (v54 != 0) i32(v54 + 0x94) = 3;
                    int32_t v55 = i32(v46 + 0x1C);
                    if (v55 != 0) i32(v55 + 0x94) = 3;
                    int32_t v56 = i32(v46 + 0x20);
                    if (v56 != 0) i32(v56 + 0x94) = 3;
                    v57 = i32(v46 + 0x24);
                    if (v57 != 0) i32(v57 + 0x94) = 3;
                    v47 -= 0xA;
                    v46 += 0x28;
                    if (v47 < 0) return ret(v57);
                }
            } else {
                if (v1 == 0x64) return tail(f_001BA2B0);
                if (v1 == 0x67) {
                    if (i32(0x4852A0) != 0) f32(0x485090) = f32(kRaceClock);
                    i32(0x4852A0) = 0;
                    v0 = kDriverTable;
                    int32_t v29 = 0x7F;
                    for (;;) {
                        int32_t v30 = i32(v0);
                        if (v30 != 0) i32(v30 + 0x94) = 0;
                        int32_t v31 = i32(v0 + 4);
                        if (v31 != 0) i32(v31 + 0x94) = 0;
                        int32_t v32 = i32(v0 + 8);
                        if (v32 != 0) i32(v32 + 0x94) = 0;
                        int32_t v33 = i32(v0 + 0xC);
                        if (v33 != 0) i32(v33 + 0x94) = 0;
                        int32_t v34 = i32(v0 + 0x10);
                        if (v34 != 0) i32(v34 + 0x94) = 0;
                        int32_t v35 = i32(v0 + 0x14);
                        if (v35 != 0) i32(v35 + 0x94) = 0;
                        int32_t v36 = i32(v0 + 0x18);
                        if (v36 != 0) i32(v36 + 0x94) = 0;
                        int32_t v37 = i32(v0 + 0x1C);
                        if (v37 != 0) i32(v37 + 0x94) = 0;
                        int32_t v38 = i32(v0 + 0x20);
                        if (v38 != 0) i32(v38 + 0x94) = 0;
                        int32_t v39 = i32(v0 + 0x24);
                        if (v39 != 0) i32(v39 + 0x94) = 0;
                        v29 -= 0xA;
                        v0 += 0x28;
                        if (v29 < 0) break;
                    }
                } else {
                    if (v1 != 0x72) {
                        if (v1 != 0x79) return ret(v7);
                        i32(0x4853AC) = 0x3FD9D0 /* "Cannot throw yellow in this product" */;
                        i32(0x4853A8) = 0x3C;
                        return ret(0x3FD9D0 /* "Cannot throw yellow in this product" */);
                    }
                    v0 = i32(0x4852C0);
                    if (v0 == 0) {
                        i32(0x4852C0) = 1;
                        i32(0x4853AC) = 0x3FD9F8 /* "Restart requested" */;
                        i32(0x4853A8) = 0x3C;
                        return ret(0x3FD9F8 /* "Restart requested" */);
                    }
                }
            }
        }
    }
    return ret(v0);
}
DECOMP_PORT(001BAD10, kDiffNoResult)

static void decomp_001BAF10(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1BAF24, 0x484FC0);
    Num r10 = f32(0x3F0FF4);
    f32(0x484FB0) = r10;
    i32(0x484FAC) = 0x7F000000;
    i32(0x484FA8) = (int32_t)0xFFFF0000u;
    i32(0x484FB8) = (int32_t)0xFFFF0000u;
    f32(0x484FB4) = r10;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(001BAF10, kDiffFloatRet)

static void decomp_001BAF68(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    i32(b) = v1;
    i32(self) = b;
    return ret(v1);
}
DECOMP_PORT(001BAF68, kDiffNoResult)

static void decomp_001BAF78(void) {
    const int32_t self = arg(0);
    int32_t v1;
    v1 = self & 0xFFFF;
    if (v1 != 0x67) {
        if (v1 >= 0x68) {
            if (v1 == 0x72 || v1 == 0x79) goto L1BAFD4;
        } else {
            if (v1 == 9) {
                i32(0x3CE918) = i32(0x3CE918) ^ 1;
                return ret(1);
            }
            if (v1 >= 9 && v1 < 0x65 && v1 >= 0x63) goto L1BAFD4;
        }
        return ret(0);
    }
L1BAFD4:
    i16(0x4853A4) = v1;
    return ret(1);
}
DECOMP_PORT(001BAF78, 0)

static void decomp_001BB000(void) {
    const int32_t self = arg(0);
    int32_t v0 = 0;
    if (self != 0) {
        int32_t v2 = i32(self + 0x1E0);
        if (v2 == 0x51 || v2 == 0x50) v0 = i32(self + 0x1C1C);
    }
    return ret(v0);
}
DECOMP_PORT(001BB000, 0)

static void decomp_001BB030(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BB030, kDiffNoResult)

static void decomp_001BB038(void) {
    return ret(0);
}
DECOMP_PORT(001BB038, 0)

static void decomp_001BB040(void) {
    Frame frame(0x40);
    int32_t v5 = i32(kDriverTable);
    int32_t v9 = call_at(i32(i32(v5) + 0x18), 0x1BB064, v5);
    Num r15 = call_f(f_00138978, 0x1BB06C);
    call(f_0013A950, 0x1BB07C, frame.sp, v9, r15);
    int32_t v24 = call(f_0013B210, 0x1BB088, v9, frame.sp);
    Num r33 = f32(i32(v9 + 0x2C) + 0xC);
    i32(0x485290) = v24;
    call(f_0013A950, 0x1BB0B4, frame.sp + 0x10, v9, Num(r33 - 24.400002f));
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    int32_t v43 = call(f_0013B210, 0x1BB0D8, v9, frame.sp);
    i32(0x485294) = v43;
    return ret(v43);
}
DECOMP_PORT(001BB040, kDiffNoResult)

static void decomp_001BB0F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5;
    if (b == 2) {
        v5 = (int32_t)((uint32_t)u8(self) >> 4);
    } else {
        v5 = u8(self) & 0xF;
    }
    i32(0x4852A4) = v5;
    return ret(1);
}
DECOMP_PORT(001BB0F0, 0)

static void decomp_001BB120(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r16;
    int32_t v5 = b == 2;
    int32_t v11 = i32(u8(self) * 4 + kDriverTable);
    i32(v11 + 0x40) = u16(self + 2) - (v5 - 1);
    i32(v11 + 0x44) = u8(self + 1);
    if (v5 == 0) {
        r16 = f32(self + 4);
    } else {
        r16 = f32(self + 8);
    }
    f32(v11 + 0x50) = r16;
    return ret_f(r16, 0xC);
}
DECOMP_PORT(001BB120, kDiffFloatRet)

static void decomp_001BB180(void) {
    const int32_t self = arg(0);
    i32(i32(u8(self) * 4 + kDriverTable) + 0x44) = u8(self + 1);
    return ret(2);
}
DECOMP_PORT(001BB180, 0)

static void decomp_001BB1A8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v0 = 0x480000;
    int32_t v5 = i32(0x4850B4);
    if (v5 != 0) v0 = call_at(i32(i32(v5) + 0x1C), 0x1BB1E0, v5, i32(self + 0x1DC), i32(b + 0x1DC), c, d, self, b);
    return ret(v0);
}
DECOMP_PORT(001BB1A8, kDiffNoResult)

static void decomp_001BB1F0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    int32_t v5 = 0x480000;
    i32(d) = 0;
    int32_t v8 = i32(0x4850B4);
    if (v8 != 0) v5 = call_at(i32(i32(v8) + 0x10), 0x1BB228, v8, kKeep, kKeep, i32(self + 8), self + 0x154, d);
    return ret(v5);
}
DECOMP_PORT(001BB1F0, 0)

static void decomp_001BB238(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    int32_t v5 = 0x480000;
    i32(d) = 0;
    int32_t v8 = i32(0x4850B4);
    if (v8 != 0) v5 = call_at(i32(i32(v8) + 0xC), 0x1BB270, v8, kKeep, kKeep, i32(self + 8), self + 0x154, d);
    return ret(v5);
}
DECOMP_PORT(001BB238, 0)

static void decomp_001BB280(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x20) ^ 1);
}
DECOMP_PORT(001BB280, 0)

static void decomp_001BB290(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(0x485280);
    if (self == v1) return ret(1);
    int32_t v10 = i32(self * 4 + kDriverTable);
    int32_t v11 = i32(v1 * 4 + kDriverTable);
    return ret(i32(v10 + 0x40) - i32(v11 + 0x40) - ((uint32_t)i32(v10 + 0x30) < (uint32_t)i32(v11 + 0x30)) >= -1);
}
DECOMP_PORT(001BB290, 0)

static void decomp_001BB2F8(void) {
    Frame frame(0x30);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v35;
    int32_t v11 = i32(b + 4);
    int32_t v13 = i32(b + 0xE8);
    if (i32(0x484FEC) == 0x402112) {
        v18 = 0;
        if ((uint32_t)(i32(b + 0xC8) - 3) < (uint32_t)2) return ret(v18);
    }
    if ((i32(0x484FEC) & 0x20000) != 0) {
        v18 = 0;
        if (i32(b + 0xC8) == 2) return ret(v18);
    }
    int32_t v26 = i32(0x4850B4);
    if (v26 == 0) {
        v35 = v13;
    } else {
        v18 = 1;
        if (call_at(i32(i32(v26) + 0x30), 0x1BB384, v26, i32(b + 0x154), b + 0x40, 0x480000) != 0) return ret(v18);
        v35 = v13;
    }
    v18 = 0;
    if (call(f_0013B0D0, 0x1BB398, v35, v11 + 0x104) != 0) {
        v18 = 1;
        if (call(f_001741C0, 0x1BB3A8) == 0 && !(2.2222223f < abs(f32(v11 + 0x1B5C)))) v18 = 0;
    }
    return ret(v18);
}
DECOMP_PORT(001BB2F8, 0)

static void decomp_001BB3F0(void) {
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (((i32(0x484FEC) & 0x20000) == 0 || i32(c + 0x88) != 2) && (i32(0x484FEC) != 0x42119 || i32(c + 0x88) != 0)) return ret(i32(b + 0x24));
    return ret(0);
}
DECOMP_PORT(001BB3F0, 0)

static void decomp_001BB450(void) {
    int32_t v2 = 0;
    if (i32(0x485098) != 0) {
        int32_t v5 = i32(0x484FEC);
        if (v5 != 0x4214 && v5 != 0x18802220 && v5 != 0x18802221) return ret(v2);
    }
    v2 = 1;
    return ret(v2);
}
DECOMP_PORT(001BB450, 0)

static void decomp_001BB498(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BB498, 0)

static void decomp_001BB4A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r24;
    Num r3 = -1.0f;
    int32_t v10 = i32(self + 4);
    if (i32(v10 + 0x1E0) != 0x51) {
        r24 = f32(v10 + 0x244);
    } else {
        Num r17 = call_f(f_00138D58, 0x1BB4E0, 0x3FD360 /* "qualify_bias" */, Num(0.0f));
        r3 = call_f(f_0015F5E8, 0x1BB4EC, i32(self + 8)) + r17;
        r24 = f32(i32(self + 4) + 0x244);
    }
    int32_t v29 = 0;
    if (!(abs(r24) <= 1.1920929e-07f)) {
        f32(self + 0x7C) = r24;
    } else {
        v29 = 1;
        f32(self + 0x7C) = r3;
    }
    return ret(v29);
}
DECOMP_PORT(001BB4A0, kDiffNoResult)

static void decomp_001BB538(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v34;
    int32_t v37;
    int32_t v40;
    int32_t v17;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v31;
    if (i32(0x4852A0) != self) {
        if (self == 1) {
            f32(0x484FD4) = 60.0f;
            i32(0x485020) = 0;
            i32(0x48508C) = 0;
        } else {
            v17 = 0x480000;
            if (self >= 2) goto L1BB5BC;
            if (self != 0) {
                i32(0x4852A0) = self;
                goto L1BB5C0;
            }
            f32(0x485090) = f32(kRaceClock);
        }
    }
    v17 = 0x480000;
L1BB5BC:
    i32(0x4852A0) = self;
L1BB5C0:
    v26 = kDriverTable;
    v27 = 0x7F;
    for (;;) {
        v28 = i32(v26);
        if (v28 == 0) {
            v31 = i32(v26 + 4);
        } else {
            i32(v28 + 0x94) = self;
            if (b != 0) v17 = call(f_001B94B0, 0x1BB5E4, v28);
            v31 = i32(v26 + 4);
        }
        if (v31 == 0) {
            v34 = i32(v26 + 8);
        } else {
            i32(v31 + 0x94) = self;
            if (b != 0) v17 = call(f_001B94B0, 0x1BB600, v31);
            v34 = i32(v26 + 8);
        }
        if (v34 == 0) {
            v37 = i32(v26 + 0xC);
        } else {
            i32(v34 + 0x94) = self;
            if (b != 0) v17 = call(f_001B94B0, 0x1BB61C, v34);
            v37 = i32(v26 + 0xC);
        }
        if (v37 == 0) {
            v40 = i32(v26 + 0x10);
        } else {
            i32(v37 + 0x94) = self;
            if (b != 0) v17 = call(f_001B94B0, 0x1BB638, v37);
            v40 = i32(v26 + 0x10);
        }
        if (v40 == 0) {
            v27 -= 5;
        } else {
            i32(v40 + 0x94) = self;
            if (b != 0) v17 = call(f_001B94B0, 0x1BB654, v40);
            v27 -= 5;
        }
        v26 += 0x14;
        if (v27 < 0) return ret(v17);
    }
}
DECOMP_PORT(001BB538, 0)

static void decomp_001BB680(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self * 4 + kDriverTable);
    int32_t v10 = i32(b * 4 + kDriverTable);
    int32_t v12 = i32(v8 + 0x90);
    if (v12 != 3) {
        int32_t v14 = i32(v10 + 0x90);
        if (v14 != 3) {
            if (v12 == 0 || v14 == 0) return ret(1);
            int32_t v16 = 0;
            if (i32(v8 + 0x98) == 0 && i32(v10 + 0x98) != 0) {
                v16 = 1;
            } else if (i32(v10 + 0x9C) != 0) v16 = 1;
            return ret(v16);
        }
    }
    return ret(0);
}
DECOMP_PORT_INSIDE(001BB680, 0)

static void decomp_001BB708(void) {
    int32_t v41;
    int32_t v3 = i32(kDriverCount);
    int32_t v7 = kContestOrder;
    int32_t v8 = 0;
    int32_t v10 = kContestRankA;
    int32_t v11 = kContestRankB;
    for (;;) {
        if (v8 >= v3) {
            i32(v11) = -1;
            i32(v10) = -1;
        } else {
            int32_t v14 = i32(v7) * 4;
            i32(v14 + kContestRankA) = v8;
            i32(v14 + kContestRankB) = v8;
        }
        int32_t v17 = v8 + 1;
        if (v17 >= v3) {
            i32(v11 + 4) = -1;
            i32(v10 + 4) = -1;
        } else {
            int32_t v20 = i32(v7 + 4) * 4;
            i32(v20 + kContestRankB) = v17;
            i32(v20 + kContestRankA) = v17;
        }
        int32_t v23 = v8 + 2;
        if (v23 >= v3) {
            i32(v11 + 8) = -1;
            i32(v10 + 8) = -1;
        } else {
            int32_t v26 = i32(v7 + 8) * 4;
            i32(v26 + kContestRankB) = v23;
            i32(v26 + kContestRankA) = v23;
        }
        int32_t v29 = v8 + 3;
        if (v29 >= v3) {
            i32(v11 + 0xC) = -1;
            i32(v10 + 0xC) = -1;
        } else {
            int32_t v32 = i32(v7 + 0xC) * 4;
            i32(v32 + kContestRankB) = v29;
            i32(v32 + kContestRankA) = v29;
        }
        int32_t v35 = v8 + 4;
        if (v35 >= v3) {
            i32(v11 + 0x10) = -1;
            i32(v10 + 0x10) = -1;
        } else {
            int32_t v38 = i32(v7 + 0x10) * 4;
            i32(v38 + kContestRankB) = v35;
            i32(v38 + kContestRankA) = v35;
        }
        v8 += 5;
        v10 += 0x14;
        v11 += 0x14;
        v41 = v8 < 0x82;
        v7 += 0x14;
        if (v41 == 0) return ret(v41);
    }
}
DECOMP_PORT(001BB708, kDiffNoResult)

static void decomp_001BB848(void) {
    return ret(0);
}
DECOMP_PORT(001BB848, 0)

static void decomp_001BB850(void) {
    Frame frame(0x10);
    int32_t v6 = 0;
    if (i32(kRaceLaps) - i32(0x485284) >= 5) v6 = call(f_0013E450, 0x1BB88C) != 0;
    return ret(v6);
}
DECOMP_PORT(001BB850, 0)

static void decomp_001BB8A0(void) {
    return ret(i32(kRaceLaps) - i32(0x485284));
}
DECOMP_PORT(001BB8A0, 0)

static void decomp_001BB8B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = i32(i32(self) * 4 + kDriverTable);
    int32_t v12 = i32(i32(b) * 4 + kDriverTable);
    int32_t v17 = i32(v11 + 0x18) - i32(v12 + 0x18);
    if (i32(0x3CE914) == 1 || v17 == 0) {
        int32_t v18 = i32(v11 + 0x20);
        int32_t v19 = i32(v12 + 0x20);
        int32_t v21 = v19 != 0;
        if (v18 != v19) v17 = v18 == 0 ? v21 : v21 - 1;
    }
    return ret(v17);
}
DECOMP_PORT(001BB8B8, 0)

static void decomp_001BB928(void) {
    return ret_f(f32(i32(0x485028) + 8), 0x480000);
}
DECOMP_PORT(001BB928, kDiffFloatRet | kDiffNoResult)

static void decomp_001BB938(void) {
    if (i32(0x3CE914) != 1) return ret_f(f32(i32(0x485028) + 4), 0x480000);
    return ret_f(f32(i32(0x485028)), 0x480000);
}
DECOMP_PORT(001BB938, kDiffFloatRet)

static void decomp_001BB968(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15 = i32(self * 4 + kContestObjs);
    int32_t v21 = call_at(i32(i32(v15) + 0x18), 0x1BB9AC, v15, b, c);
    int32_t car = call(f_00179A08, 0x1BB9B8, self);
    Num r29 = f32(car + 0x490);
    f32(frame.sp + 0x20) = f32(car + 0x58) + f32(car + 0x7C) * r29;
    f32(frame.sp + 0x24) = f32(car + 0x5C) + f32(car + 0x80) * r29;
    f32(frame.sp + 0x28) = f32(car + 0x60) + f32(car + 0x84) * r29;
    u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
    i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
    f32(frame.sp) = f32(frame.sp + 0x10);
    f32(frame.sp + 4) = f32(frame.sp + 0x18);
    f32(frame.sp + 0x10) = f32(car + 0x7C);
    f32(frame.sp + 0x14) = f32(car + 0x84);
    return ret(call(f_0013B408, 0x1BBA50, v21, frame.sp, frame.sp + 0x10, b, c));
}
DECOMP_PORT(001BB968, kDiffNoResult)

static void decomp_001BBA70(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    if (i32(0x485080) == 0) i32(0x485080) = 1;
    int32_t v14 = self * 4;
    i32(v14 + kContestOrder) = b;
    f32(i32(v14 + kDriverTable) + 0x7C) = x0;
    int32_t v22 = call(f_002CE180, 0x1BBACC);
    if (v22 != 0) {
        v22 = i32(v14 + kDriverTable);
        if (i32(v22 + 0x38) == 0) {
            i8(frame.sp + 0xC) = self;
            i32(frame.sp + 4) = 3;
            f32(frame.sp + 8) = x0;
            v22 = call(f_002CE218, 0x1BBB00);
        }
    }
    return ret(v22);
}
DECOMP_PORT(001BBA70, kDiffNoResult)

static void decomp_001BBB18(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    if (i32(0x485080) == 0) i32(0x485080) = 1;
    int32_t v7 = self * 4;
    i32(v7 + kContestOrder) = b;
    f32(i32(v7 + kDriverTable) + 0x7C) = x0;
    return ret(v7 + kDriverTable);
}
DECOMP_PORT(001BBB18, 0)

static void decomp_001BBB60(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v12 = i32(i32(i32(self) * 4 + kDriverTable) + 0x30);
    int32_t v13 = i32(i32(i32(b) * 4 + kDriverTable) + 0x30);
    if ((uint32_t)v12 < (uint32_t)v13) {
        v17 = 1;
    } else {
        v17 = (uint32_t)v13 >= (uint32_t)v12 ? 0 : -1;
    }
    return ret(v17);
}
DECOMP_PORT(001BBB60, 0)

static void decomp_001BBBB0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = i32(self);
    int32_t v8 = i32(b);
    int32_t v16 = i32(v8 * 4 + kDriverTable);
    int32_t v19 = 1;
    if (i32(i32(v6 * 4 + kDriverTable) + 0x3C) == 0) {
        v19 = -1;
        if (i32(v16 + 0x3C) == 0) {
            Num r26 = call_f(f_001B1520, 0x1BBC0C, v6);
            Num r30 = call_f(f_001B1520, 0x1BBC18, v8);
            if (r26 < 1.0f) r26 = 100000.0f;
            if (r30 < 1.0f) r30 = 100000.0f;
            v19 = -1;
            if (!(r26 < r30)) {
                v19 = 0;
                if (r30 < r26) v19 = 1;
            }
        }
    }
    return ret(v19);
}
DECOMP_PORT(001BBBB0, 0)

static void decomp_001BBC98(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = i32(self);
    int32_t v8 = i32(b);
    int32_t v16 = i32(v8 * 4 + kDriverTable);
    int32_t v19 = 1;
    if (i32(i32(v6 * 4 + kDriverTable) + 0x3C) == 0) {
        v19 = -1;
        if (i32(v16 + 0x3C) == 0) {
            Num r27 = call_f(f_001B14E8, 0x1BBCF8, v6, 0);
            Num r32 = call_f(f_001B14E8, 0x1BBD08, v8, 0);
            if (r27 < 1.0f) r27 = 100000.0f;
            if (r32 < 1.0f) r32 = 100000.0f;
            v19 = -1;
            if (!(r27 < r32)) {
                v19 = 0;
                if (r32 < r27) v19 = 1;
            }
        }
    }
    return ret(v19);
}
DECOMP_PORT(001BBC98, 0)

static void decomp_001BBD88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = i32(i32(self) * 4 + kDriverTable);
    int32_t v11 = i32(i32(b) * 4 + kDriverTable);
    if (i32(v9 + 0x3C) != 0) return ret(1);
    if (i32(v11 + 0x3C) == 0) {
        Num r17 = f32(v9 + 0x7C);
        Num r21 = f32(v11 + 0x7C);
        if (r17 < 1.0f) r17 = 100000.0f;
        if (r21 < 1.0f) r21 = 100000.0f;
        if (!(r17 < r21)) {
            int32_t v29 = 0;
            if (r21 < r17) v29 = 1;
            return ret(v29);
        }
    }
    return ret(-1);
}
DECOMP_PORT(001BBD88, 0)

static void decomp_001BBE58(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v14
    Num r4 = f32(self + 0x28);
    Num r6 = f32(self + 8);
    if (0.1f < r4) r6 = min(r6, r4);
    f32(self + 0x28) = r6;
    Num r7 = f32(self + 0x30);
    Num r12 = f32(self + 0x28);
    if (!(0.1f < r7)) {
        f32(self + 0x30) = r12;
        return;
    }
    f32(self + 0x30) = min(r12, r7);
    return;
}
DECOMP_PORT(001BBE58, 0)

static void decomp_001BBEB8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    i32(self + 0xCC) = 0;
    f32(self + 0xD0) = -1.0f;
    return;
}
DECOMP_PORT(001BBEB8, kDiffNoResult)

static void decomp_001BBED0(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + kContestObjs));
}
DECOMP_PORT(001BBED0, 0)

static void decomp_001BBEE8(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + kDriverTable));
}
DECOMP_PORT(001BBEE8, 0)

static void decomp_001BBF00(void) {
    const int32_t self = arg(0);
    if (self >= i32(kDriverCount)) return ret(0);
    return ret(i32(i32(self * 4 + kDriverTable) + 0xEC));
}
DECOMP_PORT(001BBF00, 0)

static void decomp_001BBF38(void) {
    Frame frame(0x60);
    int32_t v30;
    int32_t v8 = 0;
    int32_t i = 0;
    if (i32(kDriverCount) > 0) {
        for (;;) {
            int32_t v14 = i * 4;
            ++i;
            v8 = call(f_001BB280, 0x1BBF88, i32(v14 + kDriverTable)) != 0 ? v8 + 1 : v8;
            if (i >= i32(kDriverCount)) {
                if (v8 == 0 || i32(0x484FD0) != 0) break;
                v30 = 0;
                if ((i32(0x484FEC) & 0x20000) == 0) return ret(v30);
                break;
            }
        }
    }
    v30 = 1;
    return ret(v30);
}
DECOMP_PORT(001BBF38, 0)

static void decomp_001BBFF0(void) {
    return ret(i32(0x4852A0));
}
DECOMP_PORT(001BBFF0, 0)

static void decomp_001BC000(void) {
    return ret_f(f32(0x485090), 0x480000);
}
DECOMP_PORT(001BC000, kDiffFloatRet)

static void decomp_001BC010(void) {
    Frame frame(0x10);
    int32_t v3;
    Num r5;
    call(f_001B6800, 0x1BC020);
    v3 = result();
    r5 = result_f();
    return ret_f(r5, v3);
}
DECOMP_PORT(001BC010, kDiffFloatRet | kDiffNoResult)

static void decomp_001BC030(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(0x485288);
    if (v3 < 0) return ret(0);
    f32(self) = f32(i32(i32(v3 * 4 + kDriverTable) + 0xE8) + 0x4C);
    return ret(1);
}
DECOMP_PORT(001BC030, 0)

static void decomp_001BC070(void) {
    return ret_f(f32(0x485390), 0x480000);
}
DECOMP_PORT(001BC070, kDiffFloatRet | kDiffNoResult)

static void decomp_001BC080(void) {
    // reads register 2 on entry: v2
    return ret_f(2.0f);
}
DECOMP_PORT(001BC080, kDiffFloatRet)

static void decomp_001BC090(void) {
    const Num x0 = arg_f(0);
    f32(0x485390) = x0;
    i32(0x4853A0) = 1;
    return ret(0x480000);
}
DECOMP_PORT(001BC090, kDiffNoResult)

static void decomp_001BC0A8(void) {
    const Num x0 = arg_f(0);
    f32(kEventDeadline) = x0;
    return ret(0x480000);
}
DECOMP_PORT(001BC0A8, 0)

static void decomp_001BC0B8(void) {
    Frame frame(0x30);
    int32_t i = 0;
    if (i32(kDriverCount) > 0) {
        for (;;) {
            ++i;
            if (i >= i32(kDriverCount)) break;
        }
    }
    int32_t v12 = call(f_00178DB0, 0x1BC114);
    int32_t v17 = i32(i32(v12 + 0x2C) + 0x1C);
    i32(0x485088) = 0;
    i32(0x485298) = v17;
    return ret(v17);
}
DECOMP_PORT(001BC0B8, kDiffNoResult)

static void decomp_001BC138(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r39;
    int32_t v27;
    Num r29;
    int32_t v5 = self * 4;
    int32_t v12 = b * 4;
    Num r14 = 0.0f;
    Num r15 = f32(i32(v5 + kDriverTable) + 0xFC);
    Num r18 = f32(i32(v12 + kDriverTable) + 0xFC);
    if (0.0f <= r15 && 0.0f <= r18) r14 = r18 - r15;
    call(f_001BC878, 0x1BC1B0, i32(v5 + kDriverTable) + 0x24, i32(v12 + kDriverTable) + 0x24);
    v27 = result();
    r29 = result_f();
    if (!(r29 < 0.0f)) {
        r39 = r14 + r29;
    } else {
        v27 = 0x480000;
        r39 = r14 - to_float(to_int(r29)) * f32(0x4852D8);
    }
    return ret_f(r39, v27);
}
DECOMP_PORT(001BC138, kDiffFloatRet | kDiffNoResult)

static void decomp_001BC208(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self * 4 + kDriverTable) + 0xE8));
}
DECOMP_PORT(001BC208, 0)

static void decomp_001BC228(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(i32(b * 4 + kDriverTable) + 0xE8);
    int32_t v10 = i32(v8 + 8);
    u64(self) = u64(v8);
    i32(self + 8) = v10;
    return ret(self);
}
DECOMP_PORT(001BC228, 0)

static void decomp_001BC260(void) {
    const int32_t self = arg(0);
    int32_t v6 = i32(i32(self * 4 + kDriverTable) + 0xE8);
    return ret_f(f32(i32(v6) + 0x28), v6);
}
DECOMP_PORT(001BC260, kDiffFloatRet)

static void decomp_001BC288(void) {
    int32_t v3 = i32(i32(i32(kDriverTable) + 0xE8) + 0x2C);
    return ret_f(f32(v3 + 0xC), v3);
}
DECOMP_PORT(001BC288, kDiffFloatRet | kDiffNoResult)

static void decomp_001BC2A0(void) {
    return ret(i32(0x485284));
}
DECOMP_PORT(001BC2A0, 0)

static void decomp_001BC2B0(void) {
    return ret(i32(kRaceLaps));
}
DECOMP_PORT(001BC2B0, 0)

static void decomp_001BC2C0(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self * 4 + kDriverTable) + 0x40));
}
DECOMP_PORT(001BC2C0, 0)

static void decomp_001BC2E0(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + kContestRankB));
}
DECOMP_PORT(001BC2E0, 0)

static void decomp_001BC2F8(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + kContestRankA));
}
DECOMP_PORT(001BC2F8, 0)

static void decomp_001BC310(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + kContestOrder));
}
DECOMP_PORT(001BC310, 0)

static void decomp_001BC328(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self * 4 + kDriverTable) + 0x34));
}
DECOMP_PORT(001BC328, 0)

static void decomp_001BC348(void) {
    return ret(i32(kDriverCount));
}
DECOMP_PORT(001BC348, 0)

static void decomp_001BC358(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001BC358, kDiffNoResult)

static void decomp_001BC360(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xB8));
}
DECOMP_PORT(001BC360, 0)

static void decomp_001BC368(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0xB8);
    if (v4 != 0) return ret(v4);
    i32(self + 0xB8) = 1;
    int32_t v10 = call_at(i32(i32(self) + 0x1C), 0x1BC394, self);
    return tail(frame, f_001DB360, v10);
}
DECOMP_PORT(001BC368, 0)

static void decomp_001BC3B0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_001BC5F0, 0x1BC3C4, self);
    i32(self + 0xB8) = 0;
    return ret(v6);
}
DECOMP_PORT(001BC3B0, 0)

static void decomp_001BC3D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001BC5F8, self, b);
}
DECOMP_PORT(001BC3D8, 0)

static void decomp_001BC3E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001BC5F8, self, b);
}
DECOMP_PORT(001BC3E0, 0)

static void decomp_001BC3E8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xB8));
}
DECOMP_PORT(001BC3E8, 0)

static void decomp_001BC3F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0xB8) = b;
    return;
}
DECOMP_PORT(001BC3F0, 0)

static void decomp_001BC3F8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self) = 0x3FDB48;
    int32_t v17 = call(f_0012E870, 0x1BC434, 0x70, 0x3FCF88 /* "Deity:centerline" */);
    int32_t v23 = call(f_0013A2B0, 0x1BC444, v17, 1, 4);
    i32(self + 0xAC) = c;
    i32(self + 0xB4) = b;
    i32(self + 0xB0) = v23;
    call(f_001BC490, 0x1BC458, self);
    i32(self + 0xB8) = 0;
    i32(self) = 0x3FDB00;
    return ret(self);
}
DECOMP_PORT(001BC3F8, 0)
