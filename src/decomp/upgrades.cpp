// The page to put better parts in a car.
// Files: upgradecar.lyt, %s.car/physics.val, buypart.lyt.
// Names it looks up (settings, widgets, parts): Back, buttons, lable, price, benefit, speed_bar, tablist, handling, money, handling_bar, attrib2,
// attrib1, durability, attrib3, durability_bar, attrib4, cur1, cur4, delta1, delta2, delta3, cur3, cur2, delta4, item0, item1, item2, item3, item4,
// item5, item6, item7, item8, desc, speed.
// Memory it takes, bytes: "TUUpgraderStats" 864.
// State: 0x3E5C18, 0x3E5C30, 0x3E5C38, 0x3E5C40, 0x3E5C3C, 0x42DEE0, 0x3E5C2C, 0x3E5C34, 0x4DDBA0, 0x4DDBA8.
// Called by: town, bets.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#ifndef DECOMP_PARITY_TEST
#include "../career_trace.h"
#endif

extern "C" {
void f_0012C5D8(void), f_0012C828(void), f_0012DC30(void), f_0012E870(void), f_00134D60(void), f_00134DD0(void), f_00164218(void);
void f_00179910(void), f_00270C10(void), f_00271420(void), f_00271500(void), f_00271D08(void), f_00274E80(void), f_00274F20(void);
void f_00275420(void), f_002754E8(void), f_002D60B0(void), f_002DED18(void), f_002DEF98(void), f_002DFC68(void), f_002DFDD0(void);
void f_002DFDF8(void), f_002E1870(void), f_002E1BB0(void), f_002E1D18(void), f_002E1D60(void), f_002E1D98(void), f_002E23E0(void);
void f_002E2708(void), f_002E27F8(void), f_002E2850(void), f_002E2EC8(void), f_002E2F00(void), f_002E41C0(void), f_002E4280(void);
void f_002E4440(void), f_00331DF0(void), f_00331E48(void), f_0037F0B0(void), f_0037FE28(void), f_00380328(void), f_00380490(void);
void f_00380978(void), f_00383A98(void), f_00385C40(void), f_003A5FD0(void), f_003A7068(void), f_003A778C(void);
}

using namespace decomp_lang;

// UpgraderEnter
static void decomp_0037ECB8(void) {
    Frame frame(0xA0);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("UpgraderEnter", 0x0037ECB8u);
#endif
    int32_t v64;
    int32_t v22;
    int32_t v35;
    int32_t v37;
    int32_t v49;
    int32_t v53;
    call(f_00383A98, 0x37ECEC, 4);
    if (call(f_002E27F8, 0x37ECF4, 0) == 0) {
        call(f_00385C40, 0x37EDF4, 0);
    } else {
        v22 = -50;
        if (i32(0x3E5C34) != 0) {
            v22 = call(f_00380490, 0x37ED10);
            if (v22 == -47) goto L37EDF4;
        }
        for (;;) {
            v35 = v22 < -48;
            if (v22 == -49) {
                v22 = call(f_00380490, 0x37ED94);
            } else {
                if (v35 == 0) {
                    if (v22 == -48) {
                        v22 = call(f_00380328, 0x37EDA4);
                        goto L37EDDC;
                    }
                    if (v22 == -46) {
                        i32(0x3E5C34) = 1;
                        v49 = call(f_002E2EC8, 0x37EDB4);
                        v53 = call(f_002E1D18, 0x37EDBC, v49);
                        call(f_002D60B0, 0x37EDC4, v53);
                        call(f_002E2F00, 0x37EDCC, 1);
                        v64 = 1;
                        return ret(v64);
                    }
                } else if (v22 == -50) {
                    v37 = call(f_002E41C0, 0x37ED78);
                    v22 = call(f_0037F0B0, 0x37ED84, v37, -50);
                    goto L37EDDC;
                }
                call(f_00331DF0, 0x37EDDC, 0x42DF10 /* "Upgrader: Unhandled mode %d" */, v22);
            }
L37EDDC:
            v64 = 0;
            if (v22 == -47) return ret(v64);
        }
    }
L37EDF4:
    v64 = 0;
    return ret(v64);
}
DECOMP_PORT(0037ECB8, 0)

// UpgraderPickCar
static void decomp_0037EE28(void) {
    Frame frame(0x2C0);
    int32_t v27;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v58;
    int32_t v107;
    int32_t v12 = call(f_002E1BB0, 0x37EE58);
    if (v12 >= 2) {
        int32_t i = 0;
        if (v12 <= 0) {
            i32(frame.sp + 0x214) = v12 + 1;
            v36 = frame.sp + 0x20;
            i32(frame.sp + 0x218) = frame.sp + 0x180;
            v37 = frame.sp + 0x160;
            i32(frame.sp + 0x21C) = frame.sp + 0x1F0;
            v38 = v12 * 0x40;
            i32(frame.sp + 0x210) = frame.sp + 0x1D0;
            v39 = v12 * 4;
            v40 = frame.sp + 0x1A0;
            v58 = v38 + frame.sp;
        } else {
            i32(frame.sp + 0x218) = frame.sp + 0x180;
            v36 = frame.sp + 0x20;
            i32(frame.sp + 0x214) = v12 + 1;
            v37 = frame.sp + 0x160;
            i32(frame.sp + 0x21C) = frame.sp + 0x1F0;
            v38 = v12 * 0x40;
            i32(frame.sp + 0x210) = frame.sp + 0x1D0;
            v39 = v12 * 4;
            v40 = frame.sp + 0x1A0;
            for (;;) {
                int32_t v42 = call(f_002E4280, 0x37EED0, i);
                int32_t v47 = v36 + i * 0x40;
                call(f_003A778C, 0x37EEE8, v47, i32(v42 + 0xC));
                int32_t v53 = i * 4;
                ++i;
                i32(frame.sp + v53) = i32(v42);
                i32(v37 + v53) = v47;
                if (i >= v12) {
                    v58 = v38 + frame.sp;
                    break;
                }
            }
        }
        int32_t v66 = i8(0x42DF34);
        i32(v58 + 0x20) = i32(0x42DF30 /* "Back" */);
        i8(v58 + 0x24) = v66;
        i32(v37 + v39) = v36 + v38;
        i32(frame.sp + v39) = -1;
        call(f_00274E80, 0x37EFA0, i32(frame.sp + 0x218), v37, frame.sp, i32(frame.sp + 0x214), 0);
        i32(v40 + 4) = 0xE;
        i32(frame.sp + 0x1A0) = 0x42DF38 /* "buttons" */;
        int32_t v85 = i32(frame.sp + 0x21C);
        i32(v40 + 8) = i32(frame.sp + 0x218);
        i32(v40 + 0xC) = 0;
        i32(v40 + 0x10) = 0;
        uint64_t v89 = u64(0x4DDBA0);
        int32_t v90 = i32(0x4DDBA8);
        u64(frame.sp + 0x1B4) = u64(0x4DDB98);
        u64(frame.sp + 0x1BC) = v89;
        i32(frame.sp + 0x1C4) = v90;
        call(f_003A5FD0, 0x37F004, v85, 0, 0x14);
        i32(frame.sp + 0x1F4) = v40;
        i32(frame.sp + 0x1F0) = 0x42DF40 /* "upgradecar.lyt" */;
        u64(frame.sp + 0x1D0) = u64(frame.sp + 0x1F0);
        u64(frame.sp + 0x1D8) = u64(frame.sp + 0x1F8);
        i32(frame.sp + 0x1E0) = i32(frame.sp + 0x200);
        int32_t v100 = i32(frame.sp + 0x210);
        for (;;) {
            int32_t v104 = call(f_00270C10, 0x37F050, v100, -999, -999, 3);
            v107 = i32(frame.sp + 0x218);
            if (v104 == -1) {
                v27 = call(f_00274F20, 0x37F07C, v107, 2);
                break;
            }
            int32_t v109 = call(f_002E4440, 0x37F060, v104);
            call(f_0037F0B0, 0x37F06C, v109, -50);
            v100 = i32(frame.sp + 0x210);
        }
    } else {
        int32_t v18 = call(f_002E1D18, 0x37EE70, 0);
        int32_t v22 = call(f_002E4440, 0x37EE78, v18);
        v27 = call(f_0037F0B0, 0x37EE84, v22, -50);
    }
    return ret(v27);
}
DECOMP_PORT(0037EE28, 0)

// UpgraderPickPart
static void decomp_0037F0B0(void) {
    Frame frame(0x1750);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v519;
    int32_t v33;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    int32_t v48;
    int32_t v52;
    int32_t v53;
    int32_t v117;
    int32_t v118;
    int32_t v119;
    int32_t i;
    int32_t j;
    int32_t v131;
    int32_t v133;
    int32_t v137;
    int32_t v139;
    int32_t v141;
    int32_t v144;
    int32_t v146;
    int32_t v155;
    uint64_t v166;
    int32_t v167;
    int32_t v168;
    int32_t v171;
    int32_t v209;
    int32_t v224;
    int32_t v225;
    int32_t v232;
    int32_t v234;
    int32_t v242;
    int32_t v255;
    int32_t v263;
    int32_t v267;
    int32_t v273;
    int32_t v298;
    int32_t v300;
    int32_t v301;
    int32_t v302;
    int32_t v303;
    int32_t v306;
    int32_t v307;
    int32_t v308;
    int32_t v309;
    int32_t v311;
    int32_t v313;
    int32_t v315;
    int32_t v319;
    int32_t v325;
    int32_t v331;
    int32_t v335;
    int32_t v336;
    int32_t v337;
    int32_t v338;
    int32_t v339;
    int32_t v344;
    int32_t v349;
    int32_t v353;
    int32_t v356;
    int32_t v361;
    int32_t v364;
    int32_t v368;
    int32_t v372;
    int32_t v374;
    int32_t v376;
    int32_t v380;
    int32_t v382;
    int32_t v387;
    int32_t v388;
    int32_t v390;
    int32_t v391;
    int32_t v394;
    int32_t v396;
    int32_t v399;
    int32_t v402;
    int32_t v404;
    int32_t v405;
    int32_t v410;
    int32_t v412;
    int32_t v416;
    int32_t v420;
    int32_t v422;
    uint64_t v425;
    int32_t v426;
    int32_t v442;
    int32_t v451;
    int32_t v457;
    int32_t v466;
    int32_t v472;
    int32_t v510;
    i32(frame.sp + 0x15B4) = b;
    call(f_0012C5D8, 0x37F0E8);
    call(f_00275420, 0x37F100, frame.sp, 0x3E5C20, 3, 0);
    i32(frame.sp + 0x15B8) = call(f_00164218, 0x37F108, i32(self + 0xC));
    v33 = call(f_0012E870, 0x37F11C, 0x360, 0x42DF50 /* "TUUpgraderStats" */);
    i32(frame.sp + 0x15BC) = frame.sp + 0x50;
    v41 = i32(self + 0xC);
    i32(v33 + 0x354) = i32(self);
    i32(0x3E5C18) = v33;
    v42 = i32(frame.sp + 0x15B8);
    v43 = i32(frame.sp + 0x15BC);
    i32(v33 + 0x350) = v42;
    call(f_003A7068, 0x37F150, v43, 0x42DF60 /* "%s.car/physics.val" */, v41, v42, 0x3E0000);
    v48 = call(f_00134DD0, 0x37F158, i32(frame.sp + 0x15BC));
    v52 = i32(frame.sp + 0x15B8);
    v53 = i32(0x3E5C18);
    i32(v53 + 0x358) = v48;
    i32(v53 + 0x35C) = 0;
    i32(frame.sp + 0x15C0) = call(f_002DFDF8, 0x37F170, v52);
    i32(frame.sp + 0x166C) = frame.sp + 0x150;
    i32(frame.sp + 0x1658) = frame.sp + 0x1120;
    i32(frame.sp + 0x1684) = frame.sp + 0x1160;
    i32(frame.sp + 0x16A8) = frame.sp + 0x11A0;
    i32(frame.sp + 0x1608) = frame.sp + 0x1214;
    i32(frame.sp + 0x1614) = frame.sp + 0x1228;
    i32(frame.sp + 0x1620) = frame.sp + 0x123C;
    i32(frame.sp + 0x1630) = frame.sp + 0x1250;
    i32(frame.sp + 0x163C) = frame.sp + 0x1264;
    i32(frame.sp + 0x1648) = frame.sp + 0x1278;
    i32(frame.sp + 0x1654) = frame.sp + 0x128C;
    i32(frame.sp + 0x1660) = frame.sp + 0x12A0;
    i32(frame.sp + 0x1670) = frame.sp + 0x12B4;
    i32(frame.sp + 0x167C) = frame.sp + 0x12C8;
    i32(frame.sp + 0x1688) = frame.sp + 0x12DC;
    i32(frame.sp + 0x1690) = frame.sp + 0x12F0;
    i32(frame.sp + 0x16A0) = frame.sp + 0x1304;
    i32(frame.sp + 0x16AC) = frame.sp + 0x1318;
    i32(frame.sp + 0x15D4) = frame.sp + 0x132C;
    i32(frame.sp + 0x1694) = frame.sp + 0x190;
    i32(frame.sp + 0x15E0) = frame.sp + 0x1340;
    i32(frame.sp + 0x15D8) = frame.sp + 0x1D0;
    i32(frame.sp + 0x15EC) = frame.sp + 0x1354;
    i32(frame.sp + 0x15FC) = frame.sp + 0x210;
    i32(frame.sp + 0x15F4) = frame.sp + 0x1368;
    i32(frame.sp + 0x1624) = frame.sp + 0x250;
    i32(frame.sp + 0x1600) = frame.sp + 0x137C;
    i32(frame.sp + 0x164C) = frame.sp + 0x290;
    i32(frame.sp + 0x160C) = frame.sp + 0x1390;
    i32(frame.sp + 0x1678) = frame.sp + 0x2D0;
    i32(frame.sp + 0x1618) = frame.sp + 0x13A4;
    i32(frame.sp + 0x169C) = frame.sp + 0x310;
    i32(frame.sp + 0x1628) = frame.sp + 0x13B8;
    i32(frame.sp + 0x1640) = frame.sp + 0x13E0;
    i32(frame.sp + 0x15E4) = frame.sp + 0x350;
    i32(frame.sp + 0x1634) = frame.sp + 0x13CC;
    i32(frame.sp + 0x15DC) = frame.sp + 0x14A8;
    i32(frame.sp + 0x1650) = frame.sp + 0x13F4;
    i32(frame.sp + 0x165C) = frame.sp + 0x1408;
    i32(frame.sp + 0x1664) = frame.sp + 0x141C;
    i32(frame.sp + 0x1674) = frame.sp + 0x1430;
    i32(frame.sp + 0x1680) = frame.sp + 0x1444;
    i32(frame.sp + 0x168C) = frame.sp + 0x1458;
    i32(frame.sp + 0x1698) = frame.sp + 0x146C;
    i32(frame.sp + 0x16A4) = frame.sp + 0x1480;
    i32(frame.sp + 0x15D0) = frame.sp + 0x1494;
    i32(frame.sp + 0x1668) = frame.sp + 0x1590;
    i32(frame.sp + 0x15E8) = frame.sp + 0x14BC;
    i32(frame.sp + 0x15F0) = frame.sp + 0x14D0;
    i32(frame.sp + 0x15F8) = frame.sp + 0x14E4;
    i32(frame.sp + 0x1604) = frame.sp + 0x14F8;
    i32(frame.sp + 0x1610) = frame.sp + 0x150C;
    v117 = 0;
    i32(frame.sp + 0x161C) = frame.sp + 0x1520;
    i32(frame.sp + 0x162C) = frame.sp + 0x1534;
    i32(frame.sp + 0x1638) = frame.sp + 0x1548;
    i32(frame.sp + 0x1644) = frame.sp + 0x155C;
    v118 = u8(0x42DEE0);
    v119 = i32(frame.sp + 0x166C);
    for (;;) {
        i8(v119) = v118;
        v117 += 7;
        i8(v119 + 0x40) = v118;
        i8(v119 + 0x80) = v118;
        i8(v119 + 0xC0) = v118;
        i8(v119 + 0x100) = v118;
        i8(v119 + 0x140) = v118;
        i8(v119 + 0x180) = v118;
        v119 += 0x1C0;
        if ((uint32_t)v117 >= (uint32_t)0x3F) {
            i32(frame.sp + 0x15C8) = frame.sp + 0x1110;
            i32(frame.sp + 0x15CC) = frame.sp + 0x11E0;
            i32(frame.sp + 0x15C4) = 0;
            for (;;) {
                i = 0;
                i32(i32(0x3E5C18) + 0x35C) = 0;
                j = 0;
                if (i32(frame.sp + 0x15C0) > 0) {
                    v131 = i32(frame.sp + 0x15B8);
                    for (;;) {
                        v133 = call(f_002DFDD0, 0x37F3C8, v131, i);
                        v137 = i32(self);
                        v139 = i32(v133 + 0x1C);
                        i32(frame.sp + 0x15B0) = -1;
                        v141 = call(f_002E1870, 0x37F3E4, v137, v139, frame.sp + 0x15B0);
                        v144 = i32(frame.sp + 0x15B0);
                        if (v141 != 0) {
                            v146 = i32(frame.sp + 0x15C0);
                            if (v144 == i32(v133 + 0x14)) goto L37F424;
                        }
                        call(f_003A778C, 0x37F40C, i32(frame.sp + 0x166C) + j * 0x40, i32(v133));
                        v155 = j * 4;
                        ++j;
                        i32(i32(frame.sp + 0x15BC) + v155) = i;
                        v146 = i32(frame.sp + 0x15C0);
L37F424:
                        ++i;
                        if (i >= v146) {
                            if (j == 0) break;
                            i32(0x3E5C30) = j;
                            goto L37F480;
                        }
                        v131 = i32(frame.sp + 0x15B8);
                    }
                }
                v166 = u64(0x42DF80 /* "des available" */);
                v167 = i32(0x42DF88 /* "lable" */);
                v168 = u16(0x42DF8C);
                u64(frame.sp + 0x150) = u64(0x42DF78 /* "No upgrades available" */);
                u64(frame.sp + 0x158) = v166;
                i32(frame.sp + 0x160) = v167;
                i16(frame.sp + 0x164) = v168;
                i32(frame.sp + 0x50) = -48;
                i32(0x3E5C30) = 0;
L37F480:
                i32(0x3E5C2C) = i32(frame.sp + 0x15BC);
                v171 = call(f_002E1D98, 0x37F490);
                call(f_002E2850, 0x37F49C, v171, i32(frame.sp + 0x15C8));
                i32(frame.sp + 0x1130) = 0;
                i32(frame.sp + 0x1134) = 0x42B648;
                i32(frame.sp + 0x1148) = 0;
                i32(frame.sp + 0x114C) = 0;
                call(f_003A5FD0, 0x37F4C4, frame.sp + 0x1150, 0, 3);
                i32(frame.sp + 0x1134) = 0x42E1C0;
                i32(frame.sp + 0x1158) = 0;
                i32(frame.sp + 0x1154) = 0;
                i32(frame.sp + 0x1170) = 0;
                i32(frame.sp + 0x1174) = 0x42B648;
                i32(frame.sp + 0x1188) = 0;
                i32(frame.sp + 0x118C) = 0;
                call(f_003A5FD0, 0x37F500, frame.sp + 0x1190, 0, 3);
                i32(frame.sp + 0x1174) = 0x42E1C0;
                i32(frame.sp + 0x1198) = 0;
                i32(frame.sp + 0x1194) = 0;
                i32(frame.sp + 0x11B0) = 0;
                i32(frame.sp + 0x11B4) = 0x42B648;
                i32(frame.sp + 0x11C8) = 0;
                i32(frame.sp + 0x11CC) = 0;
                call(f_003A5FD0, 0x37F53C, frame.sp + 0x11D0, 0, 3);
                i32(frame.sp + 0x11D8) = 0;
                i32(frame.sp + 0x11D4) = 0;
                i32(frame.sp + 0x11B4) = 0x42E1C0;
                v209 = call(f_002E2EC8, 0x37F554);
                call(f_002E2708, 0x37F560, v209, i32(frame.sp + 0x15CC));
                i32(frame.sp + 0x1188) = i32(frame.sp + 0x11E8);
                i32(frame.sp + 0x1148) = i32(frame.sp + 0x11E4);
                v224 = i32(frame.sp + 0x1684);
                v225 = i32(frame.sp + 0x16A8);
                i32(frame.sp + 0x11C8) = i32(frame.sp + 0x11EC);
                i32(0x3E5C38) = i32(frame.sp + 0x1658);
                i32(0x3E5C40) = v224;
                i32(0x3E5C3C) = v225;
                call(f_0037FE28, 0x37F5A0);
                i32(frame.sp + 0x120C) = 0;
                i32(frame.sp + 0x1204) = 0xF;
                i32(frame.sp + 0x1210) = 0;
                v232 = i32(0x3E5C18);
                v234 = i32(frame.sp + 0x1608);
                i32(frame.sp + 0x1208) = frame.sp;
                i32(v234 + 4) = 3;
                i32(v234 + 0xC) = 0x10;
                i32(v234 + 0x10) = 0;
                v242 = i32(frame.sp + 0x1614);
                i32(v242 + 0xC) = 0x20;
                i32(v242 + 4) = 3;
                i32(v242 + 0x10) = 0;
                i32(v234 + 8) = i32(frame.sp + 0x15C8);
                v255 = i32(frame.sp + 0x1620);
                i32(v255 + 0xC) = 0x20;
                i32(v255 + 4) = 3;
                i32(v255 + 0x10) = 0;
                i32(i32(frame.sp + 0x1614) + 8) = v232;
                i32(i32(frame.sp + 0x1620) + 8) = v232 + 0x20;
                v263 = i32(frame.sp + 0x1630);
                i32(v263 + 4) = 3;
                i32(v263 + 0x10) = 0;
                i32(v263 + 0xC) = 0x20;
                i32(i32(frame.sp + 0x1630) + 8) = v232 + 0x40;
                v267 = i32(frame.sp + 0x163C);
                i32(v267 + 4) = 3;
                i32(frame.sp + 0x1480) = 0x42E048 /* "price" */;
                i32(v267 + 0xC) = 0x20;
                i32(frame.sp + 0x1494) = 0x42E050 /* "benefit" */;
                v273 = i32(frame.sp + 0x163C);
                i32(v273 + 0x10) = 0;
                i32(frame.sp + 0x14D0) = 0x42E068 /* "speed_bar" */;
                i32(v273 + 8) = v232 + 0x60;
                i32(frame.sp + 0x1200) = 0x42DF90 /* "tablist" */;
                i32(frame.sp + 0x14E4) = 0x42E078 /* "handling" */;
                i32(frame.sp + 0x1214) = 0x42DF98 /* "money" */;
                i32(frame.sp + 0x14F8) = 0x42E088 /* "handling_bar" */;
                i32(frame.sp + 0x123C) = 0x42DFA8 /* "attrib2" */;
                i32(frame.sp + 0x1228) = 0x42DFA0 /* "attrib1" */;
                i32(frame.sp + 0x150C) = 0x42E098 /* "durability" */;
                i32(frame.sp + 0x1250) = 0x42DFB0 /* "attrib3" */;
                i32(frame.sp + 0x1520) = 0x42E0A8 /* "durability_bar" */;
                i32(frame.sp + 0x1264) = 0x42DFB8 /* "attrib4" */;
                v298 = i32(frame.sp + 0x1648);
                i32(frame.sp + 0x1278) = 0x42DFC0 /* "cur1" */;
                i32(v298 + 4) = 3;
                i32(v298 + 8) = v232 + 0x80;
                v300 = i32(frame.sp + 0x1648);
                v301 = i32(frame.sp + 0x1668);
                i32(v300 + 0xC) = 0x10;
                i32(v300 + 0x10) = 0;
                v302 = i32(frame.sp + 0x1654);
                i32(v302 + 4) = 3;
                i32(v302 + 0xC) = 0x10;
                i32(v302 + 0x10) = 0;
                i32(v302 + 8) = v232 + 0x90;
                v303 = i32(frame.sp + 0x1660);
                i32(v303 + 4) = 3;
                i32(v303 + 0xC) = 0x10;
                i32(v303 + 0x10) = 0;
                i32(v303 + 8) = v232 + 0xA0;
                v306 = i32(frame.sp + 0x1670);
                i32(v306 + 4) = 3;
                i32(v306 + 0xC) = 0x10;
                i32(v306 + 0x10) = 0;
                i32(v306 + 8) = v232 + 0xB0;
                v307 = i32(frame.sp + 0x167C);
                i32(v307 + 4) = 3;
                i32(v307 + 0xC) = 0x10;
                i32(v307 + 0x10) = 0;
                i32(v307 + 8) = v232 + 0xC0;
                v308 = i32(frame.sp + 0x1688);
                i32(v308 + 4) = 3;
                i32(v308 + 0xC) = 0x10;
                i32(v308 + 0x10) = 0;
                i32(v308 + 8) = v232 + 0xD0;
                v309 = i32(frame.sp + 0x1690);
                i32(v309 + 4) = 3;
                i32(v309 + 0xC) = 0x10;
                i32(v309 + 0x10) = 0;
                i32(frame.sp + 0x12B4) = 0x42DFD8 /* "cur4" */;
                i32(frame.sp + 0x12C8) = 0x42DFE0 /* "delta1" */;
                i32(frame.sp + 0x12DC) = 0x42DFE8 /* "delta2" */;
                i32(frame.sp + 0x12F0) = 0x42DFF0 /* "delta3" */;
                i32(v309 + 8) = v232 + 0xE0;
                i32(frame.sp + 0x12A0) = 0x42DFD0 /* "cur3" */;
                v311 = i32(frame.sp + 0x16A0);
                i32(frame.sp + 0x128C) = 0x42DFC8 /* "cur2" */;
                i32(v311 + 4) = 3;
                i32(frame.sp + 0x1304) = 0x42DFF8 /* "delta4" */;
                i32(v311 + 0xC) = 0x10;
                i32(v311 + 0x10) = 0;
                i32(v311 + 8) = v232 + 0xF0;
                v313 = i32(frame.sp + 0x16AC);
                i32(v313 + 4) = 3;
                i32(v313 + 0xC) = 0x40;
                i32(v313 + 0x10) = 0;
                i32(v313 + 8) = i32(frame.sp + 0x166C);
                v315 = i32(frame.sp + 0x15D4);
                i32(v315 + 4) = 3;
                i32(v315 + 0xC) = 0x40;
                i32(v315 + 0x10) = 0;
                i32(v315 + 8) = i32(frame.sp + 0x1694);
                v319 = i32(frame.sp + 0x15E0);
                i32(v319 + 4) = 3;
                i32(v319 + 0xC) = 0x40;
                i32(v319 + 0x10) = 0;
                i32(v319 + 8) = i32(frame.sp + 0x15D8);
                v325 = i32(frame.sp + 0x15EC);
                i32(v325 + 4) = 3;
                i32(v325 + 0xC) = 0x40;
                i32(v325 + 0x10) = 0;
                i32(v325 + 8) = i32(frame.sp + 0x15FC);
                v331 = i32(frame.sp + 0x15F4);
                i32(v331 + 4) = 3;
                i32(v331 + 0xC) = 0x40;
                i32(v331 + 0x10) = 0;
                i32(v331 + 8) = i32(frame.sp + 0x1624);
                v335 = i32(frame.sp + 0x1600);
                i32(frame.sp + 0x1318) = 0x42E000 /* "item0" */;
                i32(frame.sp + 0x132C) = 0x42E008 /* "item1" */;
                i32(frame.sp + 0x1340) = 0x42E010 /* "item2" */;
                i32(frame.sp + 0x1354) = 0x42E018 /* "item3" */;
                i32(frame.sp + 0x1368) = 0x42E020 /* "item4" */;
                i32(frame.sp + 0x137C) = 0x42E028 /* "item5" */;
                i32(v335 + 4) = 3;
                v336 = i32(frame.sp + 0x164C);
                i32(v335 + 0xC) = 0x40;
                i32(v335 + 0x10) = 0;
                i32(v335 + 8) = v336;
                v337 = i32(frame.sp + 0x160C);
                i32(v337 + 4) = 3;
                i32(v337 + 0xC) = 0x40;
                i32(v337 + 0x10) = 0;
                v338 = i32(frame.sp + 0x1618);
                i32(v338 + 4) = 3;
                i32(v338 + 0xC) = 0x40;
                i32(v338 + 0x10) = 0;
                v339 = i32(frame.sp + 0x1628);
                i32(v339 + 4) = 3;
                i32(v339 + 0xC) = 0x40;
                i32(v339 + 0x10) = 0;
                i32(v337 + 8) = i32(frame.sp + 0x1678);
                v344 = i32(frame.sp + 0x1634);
                i32(v344 + 0xC) = i32(frame.sp + 0x50);
                i32(v344 + 4) = 0;
                i32(v344 + 0x10) = 0;
                i32(v338 + 8) = i32(frame.sp + 0x169C);
                v349 = i32(frame.sp + 0x1640);
                i32(v349 + 0xC) = i32(frame.sp + 0x54);
                i32(v349 + 4) = 0;
                i32(v349 + 0x10) = 0;
                i32(v339 + 8) = i32(frame.sp + 0x15E4);
                v353 = i32(frame.sp + 0x58);
                i32(v344 + 8) = 0;
                v356 = i32(frame.sp + 0x1650);
                i32(v349 + 8) = 0;
                i32(v356 + 0xC) = v353;
                i32(v356 + 0x10) = 0;
                i32(v356 + 4) = 0;
                i32(frame.sp + 0x1390) = 0x42E030 /* "item6" */;
                v361 = i32(frame.sp + 0x5C);
                i32(frame.sp + 0x13A4) = 0x42E038 /* "item7" */;
                i32(frame.sp + 0x13B8) = 0x42E040 /* "item8" */;
                i32(frame.sp + 0x13CC) = 0x42E000 /* "item0" */;
                i32(frame.sp + 0x13E0) = 0x42E008 /* "item1" */;
                i32(frame.sp + 0x13F4) = 0x42E010 /* "item2" */;
                i32(v356 + 8) = 0;
                v364 = i32(frame.sp + 0x165C);
                i32(v364 + 4) = 0;
                i32(v364 + 0xC) = v361;
                i32(v364 + 0x10) = 0;
                i32(v364 + 8) = 0;
                v368 = i32(frame.sp + 0x1664);
                i32(v368 + 0xC) = i32(frame.sp + 0x60);
                i32(v368 + 4) = 0;
                i32(v368 + 0x10) = 0;
                i32(v368 + 8) = 0;
                v372 = i32(frame.sp + 0x1674);
                i32(v372 + 0xC) = i32(frame.sp + 0x64);
                i32(v372 + 4) = 0;
                i32(v372 + 0x10) = 0;
                i32(v372 + 8) = 0;
                v374 = i32(frame.sp + 0x1680);
                v376 = i32(frame.sp + 0x68);
                i32(v374 + 4) = 0;
                i32(v374 + 0xC) = v376;
                i32(v374 + 0x10) = 0;
                i32(v374 + 8) = 0;
                v380 = i32(frame.sp + 0x168C);
                i32(v380 + 0xC) = i32(frame.sp + 0x6C);
                i32(v380 + 4) = 0;
                i32(v380 + 0x10) = 0;
                i32(v380 + 8) = 0;
                i32(frame.sp + 0x1408) = 0x42E018 /* "item3" */;
                v382 = i32(frame.sp + 0x1698);
                i32(v382 + 0xC) = i32(frame.sp + 0x70);
                i32(frame.sp + 0x141C) = 0x42E020 /* "item4" */;
                i32(frame.sp + 0x1430) = 0x42E028 /* "item5" */;
                i32(frame.sp + 0x1444) = 0x42E030 /* "item6" */;
                i32(frame.sp + 0x1458) = 0x42E038 /* "item7" */;
                i32(frame.sp + 0x146C) = 0x42E040 /* "item8" */;
                i32(v382 + 4) = 0;
                i32(v382 + 8) = 0;
                i32(v382 + 0x10) = 0;
                v387 = i32(frame.sp + 0x16A4);
                v388 = i32(0x3E5C38);
                i32(v387 + 4) = 3;
                i32(v387 + 0xC) = 0x10;
                i32(v387 + 0x10) = 0;
                i32(v387 + 8) = v232 + 0x100;
                v390 = i32(frame.sp + 0x15D0);
                i32(v390 + 4) = 3;
                i32(v390 + 0xC) = 0x40;
                i32(v390 + 0x10) = 0;
                v391 = i32(frame.sp + 0x15DC);
                i32(v390 + 8) = v232 + 0x110;
                i32(v391 + 0xC) = 0x200;
                i32(v391 + 4) = 3;
                i32(v391 + 0x10) = 0;
                i32(v391 + 8) = v232 + 0x150;
                v394 = i32(0x3E5C40);
                v396 = i32(frame.sp + 0x15E8);
                i32(v396 + 4) = 3;
                i32(v396 + 0xC) = 3;
                i32(v396 + 0x10) = 0;
                i32(v396 + 8) = v388 + 0x30;
                v399 = i32(frame.sp + 0x15F0);
                i32(v399 + 4) = 5;
                i32(v399 + 0xC) = 0;
                i32(v399 + 0x10) = 0;
                i32(v399 + 8) = v388;
                v402 = i32(frame.sp + 0x15F8);
                i32(v402 + 4) = 3;
                i32(v402 + 0xC) = 3;
                i32(v402 + 0x10) = 0;
                i32(v402 + 8) = v394 + 0x30;
                v404 = i32(0x3E5C3C);
                v405 = i32(frame.sp + 0x1604);
                i32(frame.sp + 0x14A8) = 0x42E058 /* "desc" */;
                i32(frame.sp + 0x14BC) = 0x42E060 /* "speed" */;
                i32(v405 + 0xC) = 0;
                i32(v405 + 0x10) = 0;
                i32(v405 + 8) = v394;
                i32(v405 + 4) = 5;
                v410 = i32(frame.sp + 0x1610);
                i32(v410 + 4) = 3;
                i32(v410 + 0xC) = 3;
                i32(v410 + 0x10) = 0;
                i32(v410 + 8) = v404 + 0x30;
                v412 = i32(frame.sp + 0x161C);
                i32(v412 + 8) = v404;
                i32(v412 + 4) = 5;
                i32(v412 + 0xC) = 0;
                i32(v412 + 0x10) = 0;
                v416 = i32(frame.sp + 0x162C);
                i32(v416 + 0x10) = 0x125;
                i32(v416 + 4) = 6;
                i32(v416 + 0xC) = -48;
                i32(v416 + 8) = 0;
                v420 = i32(frame.sp + 0x1638);
                i32(v420 + 0xC) = -49;
                i32(v420 + 0x10) = 0x127;
                i32(v420 + 4) = 6;
                i32(v420 + 8) = 0;
                v422 = i32(frame.sp + 0x1644);
                i32(v422 + 4) = 8;
                i32(v422 + 8) = 0x3801F8;
                i32(frame.sp + 0x1534) = 0x42DEE0;
                i32(frame.sp + 0x1548) = 0x42DEE0;
                i32(frame.sp + 0x155C) = 0x42DEE0;
                i32(v422 + 0xC) = 0;
                i32(v422 + 0x10) = 0;
                v425 = u64(0x4DDBA0);
                v426 = i32(0x4DDBA8);
                u64(frame.sp + 0x1570) = u64(0x4DDB98);
                u64(frame.sp + 0x1578) = v425;
                i32(frame.sp + 0x1580) = v426;
                call(f_003A5FD0, 0x37FC4C, v301, 0, 0x14);
                i32(frame.sp + 0x1590) = 0x42E0B8 /* "buypart.lyt" */;
                i32(frame.sp + 0x1598) = 0x380668;
                i32(frame.sp + 0x1594) = frame.sp + 0x1200;
                u64(frame.sp + 0x11E0) = u64(frame.sp + 0x1590);
                u64(frame.sp + 0x11E8) = u64(frame.sp + 0x1598);
                i32(frame.sp + 0x11F0) = i32(frame.sp + 0x15A0);
                v442 = call(f_00270C10, 0x37FCA4, i32(frame.sp + 0x15CC), -999, -999, 3);
                i32(0x3E5C38) = 0;
                i32(0x3E5C40) = 0;
                i32(0x3E5C3C) = 0;
                if (v442 >= 0) {
                    v451 = call(f_002DFDD0, 0x37FCD0, i32(frame.sp + 0x15B8), v442);
                    v457 = call(f_002DFC68, 0x37FCE0, i32(v451 + 0x14), i32(self));
                    if (call(f_002E1D98, 0x37FCE8) >= v457) {
                        v466 = i32(v451 + 0x14);
                        i32(frame.sp + 0x15C4) = 1;
                        call(f_002DED18, 0x37FD08, v466, i32(self));
                        v472 = i32(frame.sp + 0x16A8);
                        goto L37FD30;
                    }
                    call(f_00271D08, 0x37FD20, 0x42E0C8 /* "Sorry!" */, 0x42E0D0 /* "You cannot afford this part." */);
                    call(f_00331E48, 0x37FD2C, 0x42E0F0 /* "upgrader: you cannot afford this part" */);
                }
                v472 = i32(frame.sp + 0x16A8);
L37FD30:
                call(f_00380978, 0x37FD38, v472, 2);
                call(f_00380978, 0x37FD44, i32(frame.sp + 0x1684), 2);
                call(f_00380978, 0x37FD50, i32(frame.sp + 0x1658), 2);
                if (v442 < 0) {
                    call(f_00134D60, 0x37FD68, i32(i32(0x3E5C18) + 0x358));
                    call(f_0012DC30, 0x37FD74, i32(0x3E5C18));
                    v510 = i32(frame.sp + 0x15C4);
                    i32(0x3E5C18) = 0;
                    if (v510 != 0) {
                        call(f_002E23E0, 0x37FD8C, i32(self));
                        call(f_00179910, 0x37FD94);
                    }
                    v519 = i32(frame.sp + 0x15B4);
                    if (v442 != -45) {
                        i32(frame.sp + 0x15B4) = (uint32_t)1 >= (uint32_t)(v442 + 0x31) ? v442 : v519;
                    } else {
                        call(f_00331E48, 0x37FDAC, 0x42E118 /* "upgrader: Cheating: give player an extra 10 grand" */);
                        call(f_002E1D60, 0x37FDB4, 0x2710);
                    }
                    i32(0x3E5C2C) = 0;
                    i32(0x3E5C30) = 0;
                    call(f_0012C828, 0x37FDE4);
                    call(f_002754E8, 0x37FDF0, frame.sp, 2);
                    return ret(i32(frame.sp + 0x15B4));
                }
            }
        }
    }
}
DECOMP_PORT(0037F0B0, 0)

// UpgraderSayGains
static void decomp_0037FE28(void) {
    Frame frame(0xA0);
    int32_t v133;
    if (i32(0x3E5C30) != 0) {
        int32_t v16 = i32(0x3E5C18);
        int32_t v23 = i32(i32(v16 + 0x35C) * 4 + i32(0x3E5C2C));
        int32_t v24 = 0;
        if (v23 != -47) {
            int32_t v28 = call(f_002DFDD0, 0x37FEA0, i32(v16 + 0x350), v23);
            int32_t v31 = 0xC0;
            for (;;) {
                int32_t v37 = i32(0x3E5C18);
                call(f_002DEF98, 0x37FEEC, i32(v28 + 0x14), i32(v24 * 4 + i32(v28 + 0x1C) * 0x10 + 0x42E2E0), v37 + v24 * 0x20, v37 + v31, i32(v37 + 0x354), i32(v37 + 0x358));
                int32_t v53 = v24 + 1;
                i8(v24 * 0x10 + i32(0x3E5C18) + 0x80) = u8(0x42DEE0);
                int32_t v58 = v31 + 0x10;
                v24 += 2;
                v31 += 0x20;
                int32_t v61 = i32(0x3E5C18);
                call(f_002DEF98, 0x37FF48, i32(v28 + 0x14), i32(v53 * 4 + i32(v28 + 0x1C) * 0x10 + 0x42E2E0), v61 + v53 * 0x20, v61 + v58, i32(v61 + 0x354), i32(v61 + 0x358));
                i8(v53 * 0x10 + i32(0x3E5C18) + 0x80) = u8(0x42DEE0);
                if (v24 >= 4) {
                    int32_t v78 = call(f_002E41C0, 0x37FF68);
                    int32_t v83 = call(f_002DFC68, 0x37FF74, i32(v28 + 0x14), i32(v78));
                    call(f_002E2850, 0x37FF84, v83, i32(0x3E5C18) + 0x100);
                    call(f_003A778C, 0x37FF94, i32(0x3E5C18) + 0x150, i32(v28 + 8));
                    if (i32(v28 + 0x1C) != 0) {
                        i32(i32(0x3E5C38) + 0x34) = 0;
                    } else {
                        int32_t v102 = i32(0x3E5C18);
                        int32_t v106 = i8(0x42E158);
                        u64(v102 + 0x110) = u64(0x42E150 /* "Speed +1" */);
                        i8(v102 + 0x118) = v106;
                        i32(i32(0x3E5C38) + 0x34) = 1;
                    }
                    int32_t v110 = i32(v28 + 0x1C);
                    if (v110 != 1) {
                        i32(i32(0x3E5C40) + 0x34) = 0;
                    } else {
                        int32_t v113 = i32(0x3E5C18);
                        int32_t v117 = i32(0x42E168);
                        u64(v113 + 0x110) = u64(0x42E160 /* "Handling +1" */);
                        i32(v113 + 0x118) = v117;
                        i32(i32(0x3E5C40) + 0x34) = v110;
                    }
                    if (i32(v28 + 0x1C) != 4) {
                        v133 = i32(0x3E5C3C);
                        i32(v133 + 0x34) = 0;
                    } else {
                        int32_t v124 = i32(0x3E5C18);
                        int32_t v129 = i32(0x42E178 /* "ty +1" */);
                        int32_t v130 = i8(0x42E17C);
                        u64(v124 + 0x110) = u64(0x42E170 /* "Durability +1" */);
                        i32(v124 + 0x118) = v129;
                        i8(v124 + 0x11C) = v130;
                        i8(v124 + 0x11D) = i8(0x42E17D);
                        v133 = i32(0x3E5C3C);
                        i32(v133 + 0x34) = 1;
                    }
                    return ret(v133);
                }
            }
        }
    }
    call(f_003A778C, 0x3800C0, i32(0x3E5C18) + 0xC0, 0x42DEE0);
    call(f_003A778C, 0x3800CC, i32(0x3E5C18), 0x42DEE0);
    call(f_003A778C, 0x3800DC, i32(0x3E5C18) + 0x80, 0x42DEE0);
    call(f_003A778C, 0x3800EC, i32(0x3E5C18) + 0xD0, 0x42DEE0);
    call(f_003A778C, 0x3800FC, i32(0x3E5C18) + 0x20, 0x42DEE0);
    call(f_003A778C, 0x38010C, i32(0x3E5C18) + 0x90, 0x42DEE0);
    call(f_003A778C, 0x38011C, i32(0x3E5C18) + 0xE0, 0x42DEE0);
    call(f_003A778C, 0x38012C, i32(0x3E5C18) + 0x40, 0x42DEE0);
    call(f_003A778C, 0x38013C, i32(0x3E5C18) + 0xA0, 0x42DEE0);
    call(f_003A778C, 0x38014C, i32(0x3E5C18) + 0xF0, 0x42DEE0);
    call(f_003A778C, 0x38015C, i32(0x3E5C18) + 0x60, 0x42DEE0);
    call(f_003A778C, 0x38016C, i32(0x3E5C18) + 0xB0, 0x42DEE0);
    call(f_003A778C, 0x38017C, i32(0x3E5C18) + 0x100, 0x42DEE0);
    call(f_003A778C, 0x38018C, i32(0x3E5C18) + 0x110, 0x42DEE0);
    return tail(frame, f_003A778C, i32(0x3E5C18) + 0x150, 0x42DEE0);
}
DECOMP_PORT(0037FE28, 0)

// UpgraderFillList
static void decomp_003801F8(void) {
    Frame frame(0x60);
    int32_t v3;
    int32_t v10;
    int32_t v17;
    int32_t v18;
    int32_t v21;
    int32_t v30;
    int32_t v38;
    int32_t v42;
    int32_t v43;
    int32_t v45;
    int32_t v49;
    v3 = i32(0x3E5C30);
    v10 = 1 < v3 ? v3 : 1;
    if (v10 < 9) {
        v17 = (9 - v10) & 3;
        v18 = v10 + 0x14;
        if (v17 == 0) {
L3802A8:
            for (;;) {
                v43 = v10 + 0x15;
                v45 = v10 + 0x16;
                call(f_00271500, 0x3802B8, v18);
                v49 = v10 + 0x17;
                v10 += 4;
                call(f_00271420, 0x3802C8, v18);
                call(f_00271500, 0x3802D0, v43);
                call(f_00271420, 0x3802D8, v43);
                call(f_00271500, 0x3802E0, v45);
                call(f_00271420, 0x3802E8, v45);
                call(f_00271500, 0x3802F0, v49);
                v42 = v49;
                break;
            }
        } else {
            if (v17 < 2) {
                v38 = v18;
            } else {
                if (v17 < 3) {
                    v30 = v18;
                } else {
                    v21 = v10 + 0x14;
                    ++v10;
                    call(f_00271500, 0x380270, v21);
                    call(f_00271420, 0x380278, v21);
                    v18 = v10 + 0x14;
                    v30 = v18;
                }
                ++v10;
                call(f_00271500, 0x380288, v30);
                call(f_00271420, 0x380290, v18);
                v18 = v10 + 0x14;
                v38 = v18;
            }
            ++v10;
            call(f_00271500, 0x3802A0, v38);
            v42 = v18;
        }
        call(f_00271420, 0x3802FC, v42);
        v18 = v10 + 0x14;
        if (v10 < 9) goto L3802A8;
    }
    return tail(frame, f_0037FE28);
}
DECOMP_PORT(003801F8, 0)
