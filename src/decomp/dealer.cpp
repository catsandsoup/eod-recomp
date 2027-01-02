// The dealer: buying and selling cars.
// Files: buy_car.lyt, sell_car.lyt, buytrade.lyt, buydrive.lyt.
// Names it looks up (settings, widgets, parts): is_demo3, speed_bar, is_demo4, price, is_demo5, money, desc, speed, handling, handling_bar,
// cur_speed_bar, cur_handling_bar, durability, cur_speed, cur_handling, durability_bar, cur_durability_bar, cur_chassis, owned_car1, owned_car2,
// owned_car3, cur_durability, owned_car4, buy1, cost1, tablist, is_demo1, buy2, cost2, buy3, is_demo2, cost3, buy4, cost4, buy5, cost5, title, sell,
// base_value, upgrade_value, repair_cost, final_value, car, buy%d, Trade, new_car, trade_car, trade_price, total_cost, cash, trade, back, ney,
// drive.
// State: 0x3E5B44, 0x3E5B4C, 0x3E5B48, 0x4DD370, 0x4DD378, 0x4DD368, 0x4DD608, 0x4DD694, 0x4DD690, 0x42B918.
// Called by: town.
// Native code around it: hle_career.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "panic_guards_141.h"
#include "layout/career_pages.h"
#include <cstdio>
#include "layout/page.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_0012C5D8(void), f_0012C828(void), f_0012C898(void), f_0012DC30(void), f_0016F480(void);
void f_0016F4E8(void), f_001D2DC8(void), f_00213238(void), f_00213260(void), f_00270C10(void), f_00271420(void), f_00271500(void);
void f_00271808(void), f_00271878(void), f_002718F8(void), f_00271930(void), f_00271D08(void), f_00275420(void), f_002754E8(void);
void f_0028D6E8(void), f_002979A8(void), f_00297BD0(void), f_002E1B90(void), f_002E1BA0(void), f_002E1BB0(void), f_002E1D18(void);
void f_002E1D48(void), f_002E1D60(void), f_002E1D98(void), f_002E2420(void), f_002E2708(void), f_002E2850(void), f_002E2EC8(void);
void f_002E40F0(void), f_002E4128(void), f_002E4150(void), f_002E4178(void), f_002E41C0(void), f_002E41E0(void), f_002E41F0(void);
void f_002E4280(void), f_002E4298(void), f_002E4370(void), f_002E4440(void), f_00331DF0(void), f_00331E48(void), f_0036E118(void);
void f_0036E9C0(void), f_0036FA10(void), f_003702F0(void), f_00370608(void), f_00370BB8(void), f_00370D68(void), f_00370DD8(void);
void f_00383A98(void), f_003A5FD0(void), f_003A7068(void), f_003A778C(void);
}

using namespace decomp_lang;

// DealerRun
static void decomp_0036E8A8(void) {
    Frame frame(0x90);
    int32_t v36;
    int32_t v16 = 0;
    i32(frame.sp) = -1;
    call(f_00383A98, 0x36E8F4, 2);
    call(f_00383A98, 0x36E8FC, 3);
    int32_t v25 = i32(frame.sp);
    for (;;) {
        int32_t v26 = v25 < -2;
        if (v25 == -3) {
            if (call(f_002E1BA0, 0x36E948) == 0) {
                call(f_00331E48, 0x36E970, 0x42B940 /* "dealer: You don't own any cars" */);
            } else {
                v36 = 1;
                if (call(f_0036FA10, 0x36E958, frame.sp) == 1) break;
            }
        } else if (v26 == 0) {
            if (v25 == -1) {
                v36 = 0;
                if (call(f_0036E9C0, 0x36E930, frame.sp) == 0) break;
            }
        } else if (v25 == -10) {
            int32_t v27 = call(f_00370BB8, 0x36E980);
            i32(frame.sp) = v27;
            v16 = v27 == v25 ? 1 : v16;
        }
        v25 = i32(frame.sp);
        if (v16 != 0) {
            v36 = 2;
            break;
        }
    }
    return ret(v36);
}
DECOMP_PORT(0036E8A8, 0)

// DealerBuyScreen
static void decomp_0036E9C0(void) {
    Frame frame(0x980);
    const int32_t self = arg(0);
    int32_t v513;
    int32_t v519;
    int32_t v522;
    int32_t v523;
    int32_t v529;
    int32_t v532;
    int32_t v535;
    int32_t v540;
    int32_t v544;
    int32_t v552;
    int32_t v555;
    int32_t v44;
    int32_t v560;
    int32_t v53;
    uint64_t v564;
    int32_t v565;
    int32_t v582;
    int32_t v601;
    int32_t v621;
    int32_t v156;
    int32_t v157;
    int32_t v162;
    int32_t v163;
    int32_t v164;
    int32_t v165;
    int32_t v166;
    int32_t v168;
    int32_t v173;
    int32_t v180;
    int32_t v185;
    int32_t v194;
    int32_t v195;
    int32_t v206;
    int32_t v210;
    int32_t v218;
    int32_t v219;
    int32_t v229;
    int32_t v234;
    int32_t v252;
    int32_t v253;
    int32_t v259;
    int32_t v260;
    int32_t v261;
    int32_t v269;
    int32_t v274;
    int32_t i;
    int32_t v292;
    int32_t v298;
    int32_t v302;
    int32_t v305;
    int32_t v325;
    int32_t v333;
    int32_t v342;
    int32_t v343;
    int32_t v353;
    int32_t v369;
    int32_t v372;
    int32_t v384;
    int32_t v401;
    int32_t v406;
    int32_t v408;
    int32_t v411;
    int32_t v412;
    int32_t v414;
    int32_t v416;
    int32_t v419;
    int32_t v425;
    int32_t v428;
    int32_t v429;
    int32_t v432;
    int32_t v434;
    int32_t v436;
    int32_t v438;
    int32_t v441;
    int32_t v444;
    int32_t v447;
    int32_t v448;
    int32_t v450;
    int32_t v453;
    int32_t v455;
    int32_t v462;
    int32_t v467;
    int32_t v471;
    int32_t v473;
    int32_t v474;
    int32_t v475;
    int32_t v476;
    int32_t v481;
    int32_t v487;
    int32_t v489;
    int32_t v493;
    int32_t v494;
    int32_t v495;
    int32_t v497;
    int32_t v500;
    int32_t v507;
    i32(frame.sp + 0x790) = self;
    call(f_0012C5D8, 0x36E9F8);
    i32(frame.sp + 0x130) = 0;
    i32(frame.sp + 0x148) = 0;
    i32(frame.sp + 0x134) = 0x42B648;
    i32(frame.sp + 0x14C) = 0;
    call(f_003A5FD0, 0x36EA20, frame.sp + 0x150, 0, 3);
    i32(frame.sp + 0x79C) = frame.sp + 0x120;
    i32(frame.sp + 0x170) = 0;
    i32(0x3E5B44) = frame.sp + 0x120;
    i32(frame.sp + 0x174) = 0x42B648;
    i32(frame.sp + 0x188) = 0;
    i32(frame.sp + 0x18C) = 0;
    call(f_003A5FD0, 0x36EA50, frame.sp + 0x190, 0, 3);
    i32(0x3E5B4C) = frame.sp + 0x160;
    i32(frame.sp + 0x7A0) = frame.sp + 0x160;
    i32(frame.sp + 0x1B0) = 0;
    i32(frame.sp + 0x1B4) = 0x42B648;
    i32(frame.sp + 0x1C8) = 0;
    i32(frame.sp + 0x1CC) = 0;
    i32(frame.sp + 0x794) = 2;
    call(f_003A5FD0, 0x36EA88, frame.sp + 0x1D0, 0, 3);
    i32(frame.sp + 0x798) = 0;
    i32(frame.sp + 0x7A4) = frame.sp + 0x1A0;
    i32(0x3E5B48) = frame.sp + 0x1A0;
    v44 = call(f_002E41C0, 0x36EAA0);
    i32(frame.sp + 0x7A8) = frame.sp + 0x1E0;
    call(f_003A778C, 0x36EAB4, frame.sp + 0x1E0, i32(v44 + 0xC));
    v53 = call(f_002E2EC8, 0x36EABC);
    call(f_002E2708, 0x36EAC8, v53, frame.sp + 0x220);
    i32(frame.sp + 0x250) = 0;
    i32(frame.sp + 0x254) = 0x42B648;
    i32(frame.sp + 0x268) = 0;
    i32(frame.sp + 0x26C) = 0;
    call(f_003A5FD0, 0x36EAE8, frame.sp + 0x270, 0, 3);
    i32(frame.sp + 0x7AC) = frame.sp + 0x240;
    i32(frame.sp + 0x290) = 0;
    i32(frame.sp + 0x268) = i32(frame.sp + 0x224);
    i32(frame.sp + 0x294) = 0x42B648;
    i32(frame.sp + 0x2A8) = 0;
    i32(frame.sp + 0x2AC) = 0;
    call(f_003A5FD0, 0x36EB18, frame.sp + 0x2B0, 0, 3);
    i32(frame.sp + 0x7B0) = frame.sp + 0x280;
    i32(frame.sp + 0x2D4) = 0x42B648;
    i32(frame.sp + 0x2A8) = i32(frame.sp + 0x228);
    i32(frame.sp + 0x2D0) = 0;
    i32(frame.sp + 0x2E8) = 0;
    i32(frame.sp + 0x2EC) = 0;
    call(f_003A5FD0, 0x36EB48, frame.sp + 0x2F0, 0, 3);
    i32(frame.sp + 0x7CC) = frame.sp + 0x310;
    i32(frame.sp + 0x7B4) = frame.sp + 0x2C0;
    i32(frame.sp + 0x7DC) = frame.sp + 0x20;
    i32(frame.sp + 0x844) = frame.sp + 0xC0;
    i32(frame.sp + 0x870) = frame.sp + 0xE0;
    i32(frame.sp + 0x7C4) = frame.sp + 0x300;
    i32(frame.sp + 0x804) = frame.sp + 0x374;
    i32(frame.sp + 0x810) = frame.sp + 0x388;
    i32(frame.sp + 0x820) = frame.sp + 0x39C;
    i32(frame.sp + 0x830) = frame.sp + 0x3B0;
    i32(frame.sp + 0x83C) = frame.sp + 0x3C4;
    i32(frame.sp + 0x858) = frame.sp + 0x3D8;
    i32(frame.sp + 0x874) = frame.sp + 0x3EC;
    i32(frame.sp + 0x88C) = frame.sp + 0x400;
    i32(frame.sp + 0x8A0) = frame.sp + 0x414;
    i32(frame.sp + 0x864) = frame.sp + 0x270;
    i32(frame.sp + 0x8AC) = frame.sp + 0x428;
    i32(frame.sp + 0x8B4) = frame.sp + 0x43C;
    i32(frame.sp + 0x86C) = frame.sp + 0x2B0;
    i32(frame.sp + 0x8C0) = frame.sp + 0x450;
    i32(frame.sp + 0x8C8) = frame.sp + 0x464;
    i32(frame.sp + 0x87C) = frame.sp + 0x2F0;
    i32(frame.sp + 0x7BC) = frame.sp + 0x478;
    i32(frame.sp + 0x7C8) = frame.sp + 0x48C;
    i32(frame.sp + 0x7D4) = frame.sp + 0x4A0;
    i32(frame.sp + 0x7E0) = frame.sp + 0x4B4;
    i32(frame.sp + 0x7E8) = frame.sp + 0x4C8;
    i32(frame.sp + 0x7F4) = frame.sp + 0x4DC;
    i32(frame.sp + 0x800) = frame.sp + 0x4F0;
    i32(frame.sp + 0x80C) = frame.sp + 0x504;
    i32(frame.sp + 0x81C) = frame.sp + 0x518;
    i32(frame.sp + 0x828) = frame.sp + 0x52C;
    i32(frame.sp + 0x838) = frame.sp + 0x540;
    i32(frame.sp + 0x84C) = frame.sp + 0x554;
    i32(frame.sp + 0x868) = frame.sp + 0x568;
    i32(frame.sp + 0x7EC) = frame.sp + 0x40;
    i32(frame.sp + 0x884) = frame.sp + 0x57C;
    i32(frame.sp + 0x898) = frame.sp + 0x590;
    i32(frame.sp + 0x848) = frame.sp + 0xC4;
    i32(frame.sp + 0x8A8) = frame.sp + 0x5A4;
    i32(frame.sp + 0x880) = frame.sp + 0xEA;
    i32(frame.sp + 0x8B0) = frame.sp + 0x5B8;
    i32(frame.sp + 0x8BC) = frame.sp + 0x5CC;
    i32(frame.sp + 0x7FC) = frame.sp + 0x60;
    i32(frame.sp + 0x8C4) = frame.sp + 0x5E0;
    i32(frame.sp + 0x8D0) = frame.sp + 0x5F4;
    i32(frame.sp + 0x850) = frame.sp + 0xC8;
    i32(frame.sp + 0x7C0) = frame.sp + 0x608;
    i32(frame.sp + 0x888) = frame.sp + 0xF4;
    i32(frame.sp + 0x7D0) = frame.sp + 0x61C;
    i32(frame.sp + 0x7D8) = frame.sp + 0x630;
    i32(frame.sp + 0x814) = frame.sp + 0x80;
    i32(frame.sp + 0x7E4) = frame.sp + 0x644;
    i32(frame.sp + 0x7F0) = frame.sp + 0x658;
    i32(frame.sp + 0x854) = frame.sp + 0xCC;
    i32(frame.sp + 0x7F8) = frame.sp + 0x66C;
    i32(frame.sp + 0x894) = frame.sp + 0xFE;
    i32(frame.sp + 0x808) = frame.sp + 0x680;
    i32(frame.sp + 0x818) = frame.sp + 0x694;
    i32(frame.sp + 0x82C) = frame.sp + 0xA0;
    i32(frame.sp + 0x824) = frame.sp + 0x6A8;
    i32(frame.sp + 0x834) = frame.sp + 0x6BC;
    i32(frame.sp + 0x85C) = frame.sp + 0xD0;
    i32(frame.sp + 0x840) = frame.sp + 0x6D0;
    i32(frame.sp + 0x89C) = frame.sp + 0x108;
    i32(frame.sp + 0x860) = frame.sp + 0x6E4;
    i32(frame.sp + 0x878) = frame.sp + 0x6F8;
    i32(frame.sp + 0x890) = frame.sp + 0x70C;
    i32(frame.sp + 0x8A4) = frame.sp + 0x720;
    i32(frame.sp + 0x8CC) = frame.sp + 0x770;
    i32(frame.sp + 0x8B8) = frame.sp + 0x750;
    i32(frame.sp + 0x7B8) = frame.sp + 0x360;
    i32(frame.sp + 0x2E8) = i32(frame.sp + 0x22C);
    for (;;) {
        v156 = 0;
        v157 = call(f_002E41E0, 0x36ED98);
        if (v157 > 0) {
            v162 = frame.sp;
            v163 = i32(frame.sp + 0x870);
            v164 = i32(frame.sp + 0x844);
            v165 = i32(frame.sp + 0x7DC);
            if (v157 > 0 && (v157 & 1) == 0) {
                v166 = v156;
L36EE34:
                for (;;) {
                    v194 = v165 + 0x20;
                    v195 = call(f_002E41F0, 0x36EE3C, v166);
                    i32(frame.sp + 0x8D4) = v163 + 0xA;
                    call(f_003A778C, 0x36EE54, v165, i32(v195 + 0xC));
                    v206 = call(f_0012C898, 0x36EE5C, v165);
                    v165 += 0x40;
                    v210 = v163;
                    v163 += 0x14;
                    i32(v164) = i32(v206 + 0x10) != 0;
                    call(f_002E2850, 0x36EE80, i32(v195 + 8), v210);
                    v218 = v156 + 1;
                    v156 += 2;
                    i32(v162) = i32(v195);
                    v219 = call(f_002E41F0, 0x36EE94, v218);
                    call(f_003A778C, 0x36EEA4, v194, i32(v219 + 0xC));
                    v229 = call(f_0012C898, 0x36EEAC, v194);
                    v234 = i32(frame.sp + 0x8D4);
                    i32(v164 + 4) = i32(v229 + 0x10) != 0;
                    v164 += 8;
                    call(f_002E2850, 0x36EECC, i32(v219 + 8), v234);
                    i32(v162 + 4) = i32(v219);
                    v162 += 8;
                    if (v156 < v157) break;
                    if (v156 >= 5) goto L36EFE0;
                    goto L36EEEC;
                }
            } else {
                v156 = 1;
                v168 = call(f_002E41F0, 0x36EDCC, 0);
                v173 = i32(frame.sp + 0x7DC);
                v163 = i32(frame.sp + 0x870) + 0xA;
                v165 = v173 + 0x20;
                v164 = i32(frame.sp + 0x844) + 4;
                call(f_003A778C, 0x36EDF0, v173, i32(v168 + 0xC));
                v180 = call(f_0012C898, 0x36EDF8, i32(frame.sp + 0x7DC));
                v185 = i32(frame.sp + 0x870);
                i32(i32(frame.sp + 0x844)) = i32(v180 + 0x10) != 0;
                call(f_002E2850, 0x36EE18, i32(v168 + 8), v185);
                v162 = frame.sp + 4;
                i32(frame.sp) = i32(v168);
                if (1 >= v157) goto L36EEEC;
            }
            v166 = v156;
            goto L36EE34;
        }
L36EEEC:
        v252 = (5 - v156) & 3;
        v253 = u8(0x42B918);
        v259 = frame.sp + v156 * 0xA + 0xE0;
        v260 = frame.sp + v156 * 0x20 + 0x20;
        v261 = v156 * 4 + i32(frame.sp + 0x844);
        if (v252 != 0) {
            i8(v260) = v253;
            if (v252 >= 2) {
                if (v252 >= 3) {
                    ++v156;
                    i32(v261) = 0;
                    v260 += 0x20;
                    i8(v259) = v253;
                    v261 += 4;
                    v259 += 0xA;
                    i8(v260) = v253;
                }
                ++v156;
                i32(v261) = 0;
                v260 += 0x20;
                i8(v259) = v253;
                v261 += 4;
                v259 += 0xA;
                i8(v260) = v253;
            }
            ++v156;
            i32(v261) = 0;
            v260 += 0x20;
            i8(v259) = v253;
            v261 += 4;
            v259 += 0xA;
            if (v156 >= 5) goto L36EFE0;
        }
        for (;;) {
            i8(v260) = v253;
            v156 += 4;
            i32(v261) = 0;
            i8(v259) = v253;
            i8(v260 + 0x20) = v253;
            i32(v261 + 4) = 0;
            i8(v259 + 0xA) = v253;
            i8(v260 + 0x40) = v253;
            i32(v261 + 8) = 0;
            i8(v259 + 0x14) = v253;
            i8(v260 + 0x60) = v253;
            i32(v261 + 0xC) = 0;
            v260 += 0x80;
            i8(v259 + 0x1E) = v253;
            v261 += 0x10;
            v259 += 0x28;
            if (v156 >= 5) break;
        }
L36EFE0:
        i32(0x4DD608) = -1;
        v269 = call(f_002E1D98, 0x36EFF4);
        v274 = call(f_002E2850, 0x36F000, v269, i32(frame.sp + 0x7C4));
        call(f_003A7068, 0x36F01C, 0x4DD4C8, 0x42B960 /* "Money: %s" */, v274, 0x4DD388, 0x430000);
        if (call(f_002E1BA0, 0x36F024) != 0) {
            i = 0;
            v292 = 0x4DD508;
            for (;;) {
                if (i >= call(f_002E1BB0, 0x36F064)) break;
                v298 = call(f_002E1D18, 0x36F040, i);
                ++i;
                v302 = call(f_002E4440, 0x36F04C, v298);
                v305 = v292;
                v292 += 0x40;
                call(f_003A778C, 0x36F05C, v305, i32(v302 + 0xC));
            }
        }
        call(f_00275420, 0x36F088, frame.sp + 0x310, 0x3E5B38, 3, 0);
        i32(i32(frame.sp + 0x7B8) + 4) = 3;
        v325 = i32(frame.sp + 0x7B8);
        i32(v325 + 0xC) = 0x40;
        i32(v325 + 0x10) = 0;
        v333 = i32(frame.sp + 0x804);
        i32(v333 + 4) = 3;
        i32(v333 + 0x10) = 0;
        i32(v333 + 0xC) = 0x40;
        i32(i32(frame.sp + 0x7B8) + 8) = 0x4DD388;
        v342 = i32(frame.sp + 0x810);
        v343 = i32(0x3E5B44);
        i32(v342 + 0xC) = 0x100;
        i32(v342 + 4) = 3;
        i32(v342 + 0x10) = 0;
        i32(i32(frame.sp + 0x804) + 8) = 0x4DD4C8;
        v353 = i32(frame.sp + 0x820);
        i32(v353 + 4) = 3;
        i32(v353 + 0xC) = 3;
        i32(i32(frame.sp + 0x820) + 0x10) = 0;
        i32(i32(frame.sp + 0x810) + 8) = 0x4DD3C8;
        v369 = i32(0x3E5B4C);
        i32(i32(frame.sp + 0x820) + 8) = v343 + 0x30;
        v372 = i32(frame.sp + 0x830);
        i32(v372 + 0xC) = 0;
        i32(v372 + 4) = 5;
        i32(i32(frame.sp + 0x830) + 0x10) = 0;
        i32(i32(frame.sp + 0x830) + 8) = v343;
        v384 = i32(frame.sp + 0x83C);
        i32(v384 + 4) = 3;
        i32(v384 + 0xC) = 3;
        i32(frame.sp + 0x5F4) = 0x42BAF0 /* "is_demo3" */;
        i32(v384 + 0x10) = 0;
        i32(frame.sp + 0x3B0) = 0x42B990 /* "speed_bar" */;
        i32(frame.sp + 0x658) = 0x42BB10 /* "is_demo4" */;
        i32(i32(frame.sp + 0x83C) + 8) = v369 + 0x30;
        i32(frame.sp + 0x360) = 0x42B970 /* "price" */;
        i32(frame.sp + 0x6BC) = 0x42BB30 /* "is_demo5" */;
        i32(frame.sp + 0x374) = 0x42B978 /* "money" */;
        i32(frame.sp + 0x388) = 0x42B980 /* "desc" */;
        v401 = i32(frame.sp + 0x858);
        i32(frame.sp + 0x39C) = 0x42B988 /* "speed" */;
        i32(frame.sp + 0x3C4) = 0x42B9A0 /* "handling" */;
        i32(v401 + 4) = 5;
        i32(frame.sp + 0x3D8) = 0x42B9B0 /* "handling_bar" */;
        v406 = i32(0x3E5B48);
        v408 = i32(frame.sp + 0x8CC);
        i32(v401 + 0xC) = 0;
        i32(v401 + 8) = v369;
        i32(i32(frame.sp + 0x858) + 0x10) = 0;
        v411 = i32(frame.sp + 0x874);
        i32(v411 + 4) = 3;
        i32(v411 + 0xC) = 3;
        i32(v411 + 0x10) = 0;
        i32(v411 + 8) = v406 + 0x30;
        v412 = i32(frame.sp + 0x88C);
        i32(v412 + 8) = v406;
        i32(v412 + 0xC) = 0;
        i32(v412 + 4) = 5;
        i32(v412 + 0x10) = 0;
        v414 = i32(frame.sp + 0x8A0);
        i32(v414 + 4) = 3;
        i32(v414 + 0xC) = 3;
        i32(v414 + 0x10) = 0;
        i32(v414 + 8) = i32(frame.sp + 0x864);
        v416 = i32(frame.sp + 0x8AC);
        i32(v416 + 4) = 5;
        i32(v416 + 0xC) = 0;
        i32(v416 + 0x10) = 0;
        i32(v416 + 8) = i32(frame.sp + 0x7AC);
        v419 = i32(frame.sp + 0x8B4);
        i32(v419 + 4) = 3;
        i32(v419 + 0xC) = 3;
        i32(v419 + 0x10) = 0;
        i32(v419 + 8) = i32(frame.sp + 0x86C);
        i32(frame.sp + 0x428) = 0x42B9F0 /* "cur_speed_bar" */;
        i32(frame.sp + 0x450) = 0x42BA10 /* "cur_handling_bar" */;
        v425 = i32(frame.sp + 0x8C0);
        i32(frame.sp + 0x3EC) = 0x42B9C0 /* "durability" */;
        i32(frame.sp + 0x414) = 0x42B9E0 /* "cur_speed" */;
        i32(frame.sp + 0x43C) = 0x42BA00 /* "cur_handling" */;
        i32(frame.sp + 0x400) = 0x42B9D0 /* "durability_bar" */;
        i32(v425 + 4) = 5;
        v428 = i32(frame.sp + 0x7B0);
        i32(v425 + 0xC) = 0;
        i32(v425 + 8) = v428;
        i32(v425 + 0x10) = 0;
        v429 = i32(frame.sp + 0x8C8);
        i32(v429 + 4) = 3;
        i32(v429 + 0xC) = 3;
        i32(v429 + 0x10) = 0;
        i32(v429 + 8) = i32(frame.sp + 0x87C);
        v432 = i32(frame.sp + 0x7BC);
        i32(v432 + 0xC) = 0;
        i32(v432 + 0x10) = 0;
        i32(v432 + 4) = 5;
        i32(v432 + 8) = i32(frame.sp + 0x7B4);
        v434 = i32(frame.sp + 0x7C8);
        i32(v434 + 0xC) = 0x40;
        i32(v434 + 4) = 3;
        i32(v434 + 0x10) = 0;
        i32(v434 + 8) = i32(frame.sp + 0x7A8);
        v436 = i32(frame.sp + 0x7D4);
        i32(v436 + 0xC) = 0x40;
        i32(v436 + 4) = 3;
        i32(v436 + 0x10) = 0;
        i32(v436 + 8) = 0x4DD508;
        v438 = i32(frame.sp + 0x7E0);
        i32(v438 + 0xC) = 0x40;
        i32(v438 + 4) = 3;
        i32(v438 + 0x10) = 0;
        i32(v438 + 8) = 0x4DD548;
        v441 = i32(frame.sp + 0x7E8);
        i32(v441 + 8) = 0x4DD588;
        i32(v441 + 0xC) = 0x40;
        i32(v441 + 4) = 3;
        i32(v441 + 0x10) = 0;
        i32(frame.sp + 0x478) = 0x42BA38 /* "cur_durability_bar" */;
        i32(frame.sp + 0x48C) = 0x42BA50 /* "cur_chassis" */;
        i32(frame.sp + 0x4A0) = 0x42BA60 /* "owned_car1" */;
        i32(frame.sp + 0x4B4) = 0x42BA70 /* "owned_car2" */;
        i32(frame.sp + 0x4C8) = 0x42BA80 /* "owned_car3" */;
        v444 = i32(frame.sp + 0x7F4);
        i32(frame.sp + 0x464) = 0x42BA28 /* "cur_durability" */;
        i32(frame.sp + 0x4DC) = 0x42BA90 /* "owned_car4" */;
        i32(v444 + 4) = 3;
        i32(v444 + 8) = 0x4DD5C8;
        i32(v444 + 0xC) = 0x40;
        i32(v444 + 0x10) = 0;
        v447 = i32(frame.sp + 0x800);
        i32(v447 + 4) = 0xF;
        i32(v447 + 0xC) = 0;
        i32(v447 + 0x10) = 0;
        v448 = i32(frame.sp + 0x80C);
        i32(v447 + 8) = frame.sp + 0x310;
        i32(v448 + 4) = 3;
        i32(v448 + 0xC) = 0x20;
        i32(v448 + 0x10) = 0;
        v450 = i32(frame.sp + 0x81C);
        i32(v450 + 0xC) = i32(frame.sp);
        i32(v450 + 4) = 0;
        i32(v450 + 0x10) = 0;
        i32(v448 + 8) = i32(frame.sp + 0x7DC);
        v453 = i32(frame.sp + 0x828);
        i32(v450 + 8) = 0;
        i32(v453 + 4) = 2;
        i32(v453 + 0xC) = 0;
        i32(v453 + 0x10) = 0;
        v455 = i32(frame.sp + 0x838);
        i32(v455 + 0xC) = 0xA;
        i32(v455 + 4) = 3;
        i32(v455 + 0x10) = 0;
        i32(v453 + 8) = i32(frame.sp + 0x844);
        i32(v455 + 8) = i32(frame.sp + 0x870);
        v462 = i32(frame.sp + 0x84C);
        i32(v462 + 4) = 2;
        i32(v462 + 0xC) = 0;
        i32(v462 + 0x10) = 0;
        i32(frame.sp + 0x504) = 0x42BAA8 /* "buy1" */;
        i32(frame.sp + 0x518) = 0x42BAA8 /* "buy1" */;
        i32(frame.sp + 0x540) = 0x42BAC0 /* "cost1" */;
        i32(frame.sp + 0x554) = 0x42BAC0 /* "cost1" */;
        i32(frame.sp + 0x4F0) = 0x42BAA0 /* "tablist" */;
        i32(frame.sp + 0x52C) = 0x42BAB0 /* "is_demo1" */;
        i32(v462 + 8) = 0x4DD698;
        v467 = i32(frame.sp + 0x868);
        i32(v467 + 4) = 3;
        i32(frame.sp + 0x568) = 0x42BAC8 /* "buy2" */;
        i32(v467 + 0xC) = 0x20;
        i32(v467 + 0x10) = 0;
        i32(v467 + 8) = i32(frame.sp + 0x7EC);
        v471 = i32(frame.sp + 4);
        v473 = i32(frame.sp + 0x884);
        i32(v473 + 4) = 0;
        i32(v473 + 0x10) = 0;
        i32(v473 + 0xC) = v471;
        v474 = i32(frame.sp + 0x898);
        i32(v474 + 4) = 2;
        i32(v474 + 0xC) = 0;
        i32(v474 + 0x10) = 0;
        v475 = i32(frame.sp + 0x8A8);
        i32(v475 + 0xC) = 0xA;
        i32(v475 + 4) = 3;
        i32(v475 + 0x10) = 0;
        i32(v473 + 8) = 0;
        v476 = i32(frame.sp + 0x8B0);
        i32(v476 + 0xC) = 0;
        i32(v476 + 0x10) = 0;
        i32(v476 + 4) = 2;
        i32(v474 + 8) = i32(frame.sp + 0x848);
        i32(v475 + 8) = i32(frame.sp + 0x880);
        v481 = i32(frame.sp + 0x8BC);
        i32(v481 + 4) = 3;
        i32(v481 + 0xC) = 0x20;
        i32(v481 + 0x10) = 0;
        i32(i32(frame.sp + 0x8B0) + 8) = 0x4DD69C;
        v487 = i32(frame.sp + 8);
        i32(v481 + 8) = i32(frame.sp + 0x7FC);
        v489 = i32(frame.sp + 0x8C4);
        i32(frame.sp + 0x57C) = 0x42BAC8 /* "buy2" */;
        i32(frame.sp + 0x5A4) = 0x42BAE0 /* "cost2" */;
        i32(frame.sp + 0x5B8) = 0x42BAE0 /* "cost2" */;
        i32(frame.sp + 0x5CC) = 0x42BAE8 /* "buy3" */;
        i32(frame.sp + 0x5E0) = 0x42BAE8 /* "buy3" */;
        i32(frame.sp + 0x590) = 0x42BAD0 /* "is_demo2" */;
        i32(v489 + 4) = 0;
        i32(v489 + 8) = 0;
        i32(v489 + 0xC) = v487;
        i32(v489 + 0x10) = 0;
        v493 = i32(frame.sp + 0x8D0);
        i32(v493 + 4) = 2;
        i32(v493 + 0xC) = 0;
        i32(v493 + 0x10) = 0;
        v494 = i32(frame.sp + 0x7C0);
        i32(v494 + 4) = 3;
        i32(v494 + 0xC) = 0xA;
        i32(v494 + 0x10) = 0;
        v495 = i32(frame.sp + 0x7D0);
        i32(v495 + 4) = 2;
        i32(v495 + 0xC) = 0;
        i32(v495 + 0x10) = 0;
        v497 = i32(frame.sp + 0x7D8);
        i32(v497 + 4) = 3;
        i32(v497 + 0xC) = 0x20;
        i32(v497 + 0x10) = 0;
        i32(i32(frame.sp + 0x8D0) + 8) = i32(frame.sp + 0x850);
        v500 = i32(frame.sp + 0xC);
        i32(i32(frame.sp + 0x7C0) + 8) = i32(frame.sp + 0x888);
        i32(i32(frame.sp + 0x7D0) + 8) = 0x4DD6A0;
        v507 = i32(frame.sp + 0x7E4);
        i32(v507 + 0xC) = v500;
        i32(v507 + 4) = 0;
        i32(v507 + 0x10) = 0;
        i32(i32(frame.sp + 0x7D8) + 8) = i32(frame.sp + 0x814);
        i32(v507 + 8) = 0;
        v513 = i32(frame.sp + 0x7F0);
        i32(v513 + 4) = 2;
        i32(v513 + 0xC) = 0;
        i32(v513 + 0x10) = 0;
        i32(frame.sp + 0x608) = 0x42BB00 /* "cost3" */;
        i32(frame.sp + 0x61C) = 0x42BB00 /* "cost3" */;
        i32(frame.sp + 0x630) = 0x42BB08 /* "buy4" */;
        i32(frame.sp + 0x644) = 0x42BB08 /* "buy4" */;
        i32(v513 + 8) = i32(frame.sp + 0x854);
        v519 = i32(frame.sp + 0x7F8);
        i32(v519 + 4) = 3;
        i32(frame.sp + 0x66C) = 0x42BB20 /* "cost4" */;
        i32(v519 + 0xC) = 0xA;
        i32(v519 + 0x10) = 0;
        v522 = i32(frame.sp + 0x808);
        i32(v522 + 4) = 2;
        i32(v522 + 0xC) = 0;
        i32(v522 + 0x10) = 0;
        v523 = i32(frame.sp + 0x818);
        i32(v523 + 4) = 3;
        i32(v523 + 0xC) = 0x20;
        i32(v523 + 0x10) = 0;
        i32(i32(frame.sp + 0x7F8) + 8) = i32(frame.sp + 0x894);
        i32(i32(frame.sp + 0x808) + 8) = 0x4DD6A4;
        v529 = i32(frame.sp + 0x10);
        i32(i32(frame.sp + 0x818) + 8) = i32(frame.sp + 0x82C);
        v532 = i32(frame.sp + 0x824);
        i32(v532 + 0xC) = v529;
        i32(v532 + 4) = 0;
        i32(v532 + 0x10) = 0;
        i32(v532 + 8) = 0;
        v535 = i32(frame.sp + 0x834);
        i32(v535 + 4) = 2;
        i32(v535 + 0xC) = 0;
        i32(v535 + 0x10) = 0;
        i32(v535 + 8) = i32(frame.sp + 0x85C);
        v540 = i32(frame.sp + 0x840);
        i32(v540 + 4) = 3;
        i32(v540 + 0xC) = 0xA;
        i32(v540 + 0x10) = 0;
        i32(v540 + 8) = i32(frame.sp + 0x89C);
        i32(frame.sp + 0x680) = 0x42BB20 /* "cost4" */;
        v544 = i32(frame.sp + 0x860);
        i32(frame.sp + 0x694) = 0x42BB28 /* "buy5" */;
        i32(frame.sp + 0x6A8) = 0x42BB28 /* "buy5" */;
        i32(frame.sp + 0x6D0) = 0x42BB40 /* "cost5" */;
        i32(frame.sp + 0x6E4) = 0x42BB40 /* "cost5" */;
        i32(v544 + 4) = 2;
        i32(v544 + 0xC) = 0;
        i32(v544 + 8) = 0x4DD6A8;
        i32(v544 + 0x10) = 0;
        v552 = i32(frame.sp + 0x878);
        i32(v552 + 0xC) = -3;
        i32(v552 + 0x10) = 0x127;
        i32(v552 + 4) = 6;
        i32(v552 + 8) = 0;
        v555 = i32(frame.sp + 0x890);
        i32(v555 + 0x10) = 0x125;
        i32(v555 + 0xC) = -10;
        i32(v555 + 4) = 6;
        i32(v555 + 8) = 0;
        v560 = i32(frame.sp + 0x8A4);
        i32(v560 + 4) = 8;
        i32(v560 + 8) = 0x370488;
        i32(frame.sp + 0x6F8) = 0x42B918;
        i32(frame.sp + 0x70C) = 0x42B918;
        i32(frame.sp + 0x720) = 0x42B918;
        i32(v560 + 0xC) = 0;
        i32(v560 + 0x10) = 0;
        v564 = u64(0x4DD370);
        v565 = i32(0x4DD378);
        u64(frame.sp + 0x734) = u64(0x4DD368);
        u64(frame.sp + 0x73C) = v564;
        i32(frame.sp + 0x744) = v565;
        call(f_003A5FD0, 0x36F860, v408, 0, 0x14);
        i32(frame.sp + 0x774) = i32(frame.sp + 0x7B8);
        i32(frame.sp + 0x770) = 0x42BB48 /* "buy_car.lyt" */;
        i32(frame.sp + 0x778) = 0x370EC0;
        u64(frame.sp + 0x750) = u64(frame.sp + 0x770);
        u64(frame.sp + 0x758) = u64(frame.sp + 0x778);
        i32(frame.sp + 0x760) = i32(frame.sp + 0x780);
        v582 = call(f_00270C10, 0x36F8BC, i32(frame.sp + 0x8B8), -999, -999, 3);
        if (v582 == -10) {
            i32(i32(frame.sp + 0x790)) = v582;
            i32(frame.sp + 0x798) = 1;
        } else {
            if (v582 >= -9) {
                if (v582 == -3) {
                    i32(i32(frame.sp + 0x790)) = v582;
                    i32(frame.sp + 0x798) = 1;
                    goto L36F950;
                }
            } else if (v582 == -11) {
                call(f_00331E48, 0x36F924, 0x42BB58 /* "Dealer: Cheating! give the player an extra $10,000" */);
                call(f_002E1D60, 0x36F92C, 0x2710);
                v601 = i32(frame.sp + 0x7CC);
                goto L36F954;
            }
            if (call(f_00370608, 0x36F940, v582) != 0) {
                i32(frame.sp + 0x794) = 0;
                i32(frame.sp + 0x798) = 1;
            }
        }
L36F950:
        v601 = i32(frame.sp + 0x7CC);
L36F954:
        call(f_002754E8, 0x36F95C, v601, 2);
        if (i32(frame.sp + 0x798) != 0) {
            v621 = i32(frame.sp + 0x794);
            i32(0x3E5B44) = 0;
            i32(0x3E5B4C) = 0;
            i32(0x3E5B48) = 0;
            if (v621 != 0) call(f_0016F480, 0x36F98C);
            call(f_0012C828, 0x36F994);
            call(f_0036E118, 0x36F9A0, i32(frame.sp + 0x7B4), 2);
            call(f_0036E118, 0x36F9AC, i32(frame.sp + 0x7B0), 2);
            call(f_0036E118, 0x36F9B8, i32(frame.sp + 0x7AC), 2);
            call(f_0036E118, 0x36F9C4, i32(frame.sp + 0x7A4), 2);
            call(f_0036E118, 0x36F9D0, i32(frame.sp + 0x7A0), 2);
            call(f_0036E118, 0x36F9DC, i32(frame.sp + 0x79C), 2);
            return ret(i32(frame.sp + 0x794));
        }
    }
}
DECOMP_PORT_INSIDE(0036E9C0, 0)

// DealerSellScreen
static void decomp_0036FA10(void) {
    Frame frame(0x650);
    const int32_t self = arg(0);
    int32_t v79;
    int32_t v86;
    uint64_t v91;
    int32_t v94;
    uint64_t v96;
    int32_t v97;
    int32_t v103;
    int32_t v108;
    int32_t v120;
    uint64_t v125;
    uint64_t v126;
    int32_t v128;
    int32_t v136;
    int32_t v144;
    int32_t v156;
    int32_t v158;
    int32_t v161;
    int32_t v169;
    int32_t v184;
    int32_t v199;
    int32_t v217;
    int32_t v225;
    int32_t v233;
    int32_t v235;
    int32_t v237;
    int32_t v242;
    int32_t v245;
    int32_t v248;
    int32_t v262;
    int32_t v264;
    int32_t v265;
    int32_t v267;
    int32_t v270;
    int32_t v271;
    int32_t v275;
    int32_t v284;
    int32_t v289;
    int32_t v291;
    int32_t v295;
    uint64_t v313;
    int32_t v314;
    int32_t v328;
    int32_t i;
    int32_t v346;
    int32_t v350;
    int32_t v357;
    int32_t v362;
    int32_t v366;
    int32_t v374;
    int32_t v402;
    i32(frame.sp + 0x520) = self;
    call(f_0012C5D8, 0x36FA44);
    i32(frame.sp + 0x90) = 0;
    i32(frame.sp + 0xA8) = 0;
    i32(frame.sp + 0x94) = 0x42B648;
    i32(frame.sp + 0xAC) = 0;
    call(f_003A5FD0, 0x36FA6C, frame.sp + 0xB0, 0, 3);
    i32(frame.sp + 0xD4) = 0x42B648;
    i32(frame.sp + 0x528) = frame.sp + 0x80;
    i32(frame.sp + 0xD0) = 0;
    i32(0x3E5B44) = frame.sp + 0x80;
    i32(frame.sp + 0xE8) = 0;
    i32(frame.sp + 0xEC) = 0;
    call(f_003A5FD0, 0x36FA9C, frame.sp + 0xF0, 0, 3);
    i32(0x3E5B4C) = frame.sp + 0xC0;
    i32(frame.sp + 0x52C) = frame.sp + 0xC0;
    i32(frame.sp + 0x114) = 0x42B648;
    i32(frame.sp + 0x110) = 0;
    i32(frame.sp + 0x128) = 0;
    i32(frame.sp + 0x12C) = 0;
    call(f_003A5FD0, 0x36FAD0, frame.sp + 0x130, 0, 3);
    i32(frame.sp + 0x558) = frame.sp + 0x40;
    i32(frame.sp + 0x530) = frame.sp + 0x100;
    i32(frame.sp + 0x588) = frame.sp + 0x2D0;
    i32(frame.sp + 0x560) = frame.sp + 0x140;
    i32(frame.sp + 0x57C) = frame.sp + 0x3AC;
    i32(frame.sp + 0x584) = frame.sp + 0x1D1;
    i32(frame.sp + 0x594) = frame.sp + 0x1F0;
    i32(frame.sp + 0x55C) = frame.sp + 0x334;
    i32(frame.sp + 0x568) = frame.sp + 0x348;
    i32(frame.sp + 0x56C) = frame.sp + 0x35C;
    i32(frame.sp + 0x570) = frame.sp + 0x370;
    i32(frame.sp + 0x574) = frame.sp + 0x384;
    i32(frame.sp + 0x578) = frame.sp + 0x398;
    i32(frame.sp + 0x590) = frame.sp + 0x4E0;
    i32(frame.sp + 0x580) = frame.sp + 0x3C0;
    i32(frame.sp + 0x58C) = frame.sp + 0x3D4;
    i32(frame.sp + 0x598) = frame.sp + 0x3E8;
    i32(frame.sp + 0x59C) = frame.sp + 0x3FC;
    i32(frame.sp + 0x550) = frame.sp + 0x410;
    i32(frame.sp + 0x554) = frame.sp + 0x424;
    i32(frame.sp + 0x564) = frame.sp + 0x438;
    i32(frame.sp + 0x5A0) = frame.sp + 0x500;
    i32(frame.sp + 0x534) = frame.sp + 0x1D0;
    i32(frame.sp + 0x538) = frame.sp + 0x250;
    i32(frame.sp + 0x53C) = frame.sp + 0x210;
    i32(frame.sp + 0x540) = frame.sp + 0x270;
    i32(frame.sp + 0x544) = frame.sp + 0x230;
    i32(frame.sp + 0x548) = frame.sp + 0x290;
    i32(frame.sp + 0x54C) = frame.sp + 0x2B0;
    i32(0x3E5B48) = i32(frame.sp + 0x530);
    i32(frame.sp + 0x524) = 0;
    for (;;) {
        v79 = -9876;
        if (call(f_002E1BB0, 0x36FBF0) < 2) {
            v120 = u8(0x42B918);
            v125 = u64(0x42BBD0 /* "ll your only car!" */);
            v126 = u64(0x42BBD8 /* "only car!" */);
            v128 = u16(0x42BBE0);
            u64(frame.sp + 0x140) = u64(0x42BBC8 /* "Can't sell your only car!" */);
            u64(frame.sp + 0x148) = v125;
            u64(frame.sp + 0x150) = v126;
            i16(frame.sp + 0x158) = v128;
            i8(frame.sp + 0x40) = v120;
            i8(frame.sp) = v120;
        } else {
            v86 = call(f_002E41C0, 0x36FC04);
            v79 = i32(v86);
            v91 = u64(0x42BB90 /* "Yes, I want to sell!" */);
            v94 = i32(0x42BBA0 /* "ell!" */);
            v96 = u64(0x42BB98 /* "ant to sell!" */);
            v97 = u8(0x42BBA4);
            u64(frame.sp) = v91;
            u64(frame.sp + 8) = v96;
            i32(frame.sp + 0x10) = v94;
            i8(frame.sp + 0x14) = v97;
            call(f_003A7068, 0x36FC48, i32(frame.sp + 0x560), 0x42BBA8 /* "Sell the %s?" */, i32(v86 + 0xC), v96, v91);
            v103 = call(f_002E4178, 0x36FC50);
            v108 = call(f_002E2850, 0x36FC5C, v103, frame.sp + 0x1C0);
            call(f_003A7068, 0x36FC70, i32(frame.sp + 0x558), 0x42BBB8 /* "Value: %s" */, v108);
        }
        i8(frame.sp + 0x1D0) = u8(0x42BBE8);
        call(f_003A5FD0, 0x36FCD4, i32(frame.sp + 0x584), 0, 0x1F);
        v136 = call(f_002E41C0, 0x36FCDC);
        call(f_003A778C, 0x36FCE8, i32(frame.sp + 0x534), i32(v136 + 0xC));
        v144 = call(f_002E2EC8, 0x36FCF0);
        call(f_002E2708, 0x36FCFC, v144, i32(frame.sp + 0x594));
        v156 = i32(0x3E5B4C);
        i32(i32(0x3E5B44) + 0x28) = i32(frame.sp + 0x1F4);
        v158 = i32(0x3E5B48);
        i32(v156 + 0x28) = i32(frame.sp + 0x1F8);
        i32(v158 + 0x28) = i32(frame.sp + 0x1FC);
        v161 = call(f_002E4150, 0x36FD30);
        call(f_002E2850, 0x36FD3C, v161, i32(frame.sp + 0x538));
        v169 = call(f_002E4128, 0x36FD44);
        call(f_002E2850, 0x36FD50, v169, i32(frame.sp + 0x53C));
        call(f_003A7068, 0x36FD64, i32(frame.sp + 0x540), 0x42BBF0 /* "+ %s" */, i32(frame.sp + 0x53C));
        v184 = call(f_002E40F0, 0x36FD6C);
        call(f_002E2850, 0x36FD78, v184, i32(frame.sp + 0x544));
        call(f_003A7068, 0x36FD8C, i32(frame.sp + 0x548), 0x42BBF8 /* "- %s" */, i32(frame.sp + 0x544));
        v199 = call(f_002E4178, 0x36FD94);
        call(f_002E2850, 0x36FDA0, v199, i32(frame.sp + 0x54C));
        call(f_00275420, 0x36FDB8, frame.sp + 0x2D0, 0x3E5B38, 3, 1);
        v217 = i32(0x3E5B44);
        i32(frame.sp + 0x32C) = 0x40;
        i32(frame.sp + 0x324) = 3;
        i32(frame.sp + 0x330) = 0;
        i32(frame.sp + 0x328) = 0x4DD4C8;
        v225 = i32(frame.sp + 0x55C);
        i32(v225 + 4) = 3;
        i32(v225 + 0x10) = 0;
        i32(v225 + 8) = 0x4DD3C8;
        i32(v225 + 0xC) = 0x100;
        v233 = i32(frame.sp + 0x568);
        v235 = i32(0x3E5B4C);
        v237 = i32(frame.sp + 0x5A0);
        i32(v233 + 4) = 3;
        i32(v233 + 0xC) = 3;
        i32(v233 + 0x10) = 0;
        i32(v233 + 8) = v217 + 0x30;
        v242 = i32(frame.sp + 0x56C);
        i32(v242 + 8) = v217;
        i32(v242 + 0xC) = 0;
        i32(v242 + 4) = 5;
        i32(v242 + 0x10) = 0;
        v245 = i32(frame.sp + 0x570);
        i32(v245 + 8) = v235 + 0x30;
        i32(v245 + 4) = 3;
        i32(v245 + 0xC) = 3;
        i32(v245 + 0x10) = 0;
        v248 = i32(0x3E5B48);
        i32(i32(frame.sp + 0x574) + 8) = v235;
        i32(frame.sp + 0x334) = 0x42B980 /* "desc" */;
        i32(frame.sp + 0x320) = 0x42B978 /* "money" */;
        i32(frame.sp + 0x348) = 0x42B988 /* "speed" */;
        i32(frame.sp + 0x35C) = 0x42B990 /* "speed_bar" */;
        i32(frame.sp + 0x370) = 0x42B9A0 /* "handling" */;
        i32(frame.sp + 0x384) = 0x42B9B0 /* "handling_bar" */;
        v262 = i32(frame.sp + 0x574);
        i32(v262 + 0xC) = 0;
        i32(v262 + 0x10) = 0;
        i32(v262 + 4) = 5;
        v264 = i32(frame.sp + 0x578);
        i32(v264 + 4) = 3;
        i32(v264 + 0xC) = 3;
        i32(v264 + 0x10) = 0;
        i32(v264 + 8) = v248 + 0x30;
        v265 = i32(frame.sp + 0x57C);
        i32(v265 + 4) = 5;
        i32(v265 + 0xC) = 0;
        i32(v265 + 0x10) = 0;
        i32(v265 + 8) = v248;
        v267 = i32(frame.sp + 0x580);
        i32(v267 + 0xC) = 0x80;
        i32(v267 + 4) = 3;
        i32(v267 + 0x10) = 0;
        i32(v267 + 8) = i32(frame.sp + 0x560);
        v270 = i32(frame.sp + 0x58C);
        i32(v270 + 0xC) = 0x40;
        i32(v270 + 4) = 3;
        i32(v270 + 0x10) = 0;
        i32(v270 + 8) = frame.sp;
        v271 = i32(frame.sp + 0x598);
        i32(v271 + 0xC) = 0x20;
        i32(v271 + 4) = 3;
        i32(v271 + 0x10) = 0;
        i32(v271 + 8) = i32(frame.sp + 0x538);
        v275 = i32(frame.sp + 0x59C);
        i32(v275 + 4) = 3;
        i32(v275 + 0xC) = 0x20;
        i32(v275 + 0x10) = 0;
        i32(v275 + 8) = i32(frame.sp + 0x540);
        i32(frame.sp + 0x3AC) = 0x42B9D0 /* "durability_bar" */;
        i32(frame.sp + 0x398) = 0x42B9C0 /* "durability" */;
        v284 = i32(frame.sp + 0x550);
        i32(frame.sp + 0x3C0) = 0x42BC00 /* "title" */;
        i32(frame.sp + 0x3D4) = 0x42BC08 /* "sell" */;
        i32(frame.sp + 0x3E8) = 0x42BC10 /* "base_value" */;
        i32(frame.sp + 0x3FC) = 0x42BC20 /* "upgrade_value" */;
        i32(frame.sp + 0x410) = 0x42BC30 /* "repair_cost" */;
        i32(v284 + 4) = 3;
        v289 = i32(frame.sp + 0x548);
        i32(v284 + 0xC) = 0x20;
        i32(v284 + 8) = v289;
        i32(v284 + 0x10) = 0;
        v291 = i32(frame.sp + 0x554);
        i32(v291 + 4) = 3;
        i32(v291 + 0xC) = 0x20;
        i32(v291 + 0x10) = 0;
        i32(v291 + 8) = i32(frame.sp + 0x54C);
        v295 = i32(frame.sp + 0x564);
        i32(v295 + 0xC) = 0x40;
        i32(v295 + 4) = 3;
        i32(v295 + 0x10) = 0;
        i32(frame.sp + 0x450) = 3;
        i32(frame.sp + 0x45C) = 0;
        i32(v295 + 8) = i32(frame.sp + 0x558);
        i32(frame.sp + 0x458) = 0x20;
        i32(frame.sp + 0x454) = i32(frame.sp + 0x534);
        i32(frame.sp + 0x464) = 0xF;
        i32(frame.sp + 0x46C) = 0;
        i32(frame.sp + 0x470) = 0;
        i32(frame.sp + 0x480) = v79;
        i32(frame.sp + 0x478) = 0;
        i32(frame.sp + 0x484) = 0;
        i32(frame.sp + 0x48C) = 6;
        i32(frame.sp + 0x468) = frame.sp + 0x2D0;
        i32(frame.sp + 0x47C) = 0;
        i32(frame.sp + 0x494) = -1;
        i32(frame.sp + 0x498) = 0x125;
        i32(frame.sp + 0x490) = 0;
        i32(frame.sp + 0x424) = 0x42BC40 /* "final_value" */;
        i32(frame.sp + 0x44C) = 0x42BC50 /* "car" */;
        i32(frame.sp + 0x460) = 0x42BAA0 /* "tablist" */;
        i32(frame.sp + 0x438) = 0x42B970 /* "price" */;
        i32(frame.sp + 0x474) = 0x42BC08 /* "sell" */;
        i32(frame.sp + 0x488) = 0x42B918;
        i32(frame.sp + 0x49C) = 0x42B918;
        i32(frame.sp + 0x4A0) = 6;
        i32(frame.sp + 0x4A4) = 0;
        i32(frame.sp + 0x4A8) = -10;
        i32(frame.sp + 0x4AC) = 0x127;
        i32(frame.sp + 0x4B4) = 8;
        i32(frame.sp + 0x4B8) = 0x3705C8;
        i32(frame.sp + 0x4B0) = 0x42B918;
        i32(frame.sp + 0x4BC) = 0;
        i32(frame.sp + 0x4C0) = 0;
        v313 = u64(0x4DD370);
        v314 = i32(0x4DD378);
        u64(frame.sp + 0x4C4) = u64(0x4DD368);
        u64(frame.sp + 0x4CC) = v313;
        i32(frame.sp + 0x4D4) = v314;
        call(f_003A5FD0, 0x370110, v237, 0, 0x14);
        i32(frame.sp + 0x504) = frame.sp + 0x320;
        i32(frame.sp + 0x500) = 0x42BC58 /* "sell_car.lyt" */;
        u64(frame.sp + 0x4E0) = u64(frame.sp + 0x500);
        u64(frame.sp + 0x4E8) = u64(frame.sp + 0x508);
        i32(frame.sp + 0x4F0) = i32(frame.sp + 0x510);
        v328 = call(f_00270C10, 0x37015C, i32(frame.sp + 0x590), -999, -999, 3);
        if (v328 != -10) {
            if (v328 >= -9) {
                if (v328 == -1) {
                    i32(i32(frame.sp + 0x520)) = v328;
                    i32(frame.sp + 0x524) = 1;
                    goto L370268;
                }
            } else if (v328 == -9876) goto L370268;
            i = 0;
            call(f_00271930, 0x3701C0, 5);
            v346 = call(f_002E4440, 0x3701C8, v328);
            v350 = call(f_002E4178, 0x3701D0);
            call(f_002E1D60, 0x3701D8, v350);
            v357 = i32(v346 + 4);
            call(f_002E4298, 0x3701E4, v328);
            v362 = call(f_002E1BB0, 0x3701EC);
            v366 = 0;
            for (;;) {
                if (i >= v362) {
                    v374 = i32(v366 + 4);
                    break;
                }
                v366 = call(f_002E4280, 0x37020C, v362 - 1 - i);
                ++i;
                if (i32(v366 + 4) != v357) {
                    v374 = i32(v366 + 4);
                    break;
                }
            }
            call(f_00370D68, 0x370228, v374, -3);
            call(f_0012C828, 0x370230);
            call(f_002754E8, 0x37023C, i32(frame.sp + 0x588), 2);
            call(f_0036E118, 0x370248, i32(frame.sp + 0x530), 2);
            call(f_0036E118, 0x370254, i32(frame.sp + 0x52C), 2);
            call(f_0036E118, 0x370260, i32(frame.sp + 0x528), 2);
            v402 = 1;
            return ret(v402);
        }
        i32(i32(frame.sp + 0x520)) = v328;
        i32(frame.sp + 0x524) = 1;
L370268:
        call(f_002754E8, 0x370274, i32(frame.sp + 0x588), 2);
        if (i32(frame.sp + 0x524) == 0) continue;
        i32(0x3E5B44) = 0;
        i32(0x3E5B4C) = 0;
        i32(0x3E5B48) = 0;
        call(f_0012C828, 0x370298);
        call(f_0036E118, 0x3702A4, i32(frame.sp + 0x530), 2);
        call(f_0036E118, 0x3702B0, i32(frame.sp + 0x52C), 2);
        call(f_0036E118, 0x3702BC, i32(frame.sp + 0x528), 2);
        v402 = 2;
        return ret(v402);
    }
}
DECOMP_PORT(0036FA10, 0)

// AutoShopUpdateSelection
static void decomp_003702F0(void) {
    Frame frame(0x80);
    int32_t v7 = call(f_00271878, 0x37030C);
    int32_t v11 = 0x4E0000;
    if (v7 != i32(0x4DD608)) {
        i32(0x4DD608) = v7;
        if (call(f_002E41E0, 0x37032C) != 0) {
            int32_t v37 = call(f_002E41F0, 0x370394, i32(0x4DD608));
            int32_t v42 = call(f_00370DD8, 0x3703A0, i32(v37 + 4));
            call(f_003A7068, 0x3703B4, frame.sp, 0x42BC70 /* "buy%d" */, v42 + 1);
            call(f_001D2DC8, 0x3703C0, frame.sp, 1);
            int32_t v61 = call(f_002E2850, 0x3703D4, i32(v37 + 8), frame.sp + 0x20);
            call(f_003A7068, 0x3703E4, 0x4DD388, 0x42BC78 /* "Price: %s" */, v61);
            int32_t v71 = call(f_0012C898, 0x3703EC, i32(v37 + 0xC));
            if (v71 != 0) {
                int32_t v79 = i32(0x3E5B4C);
                i32(i32(0x3E5B44) + 0x28) = i32(v71 + 4);
                int32_t v81 = i32(0x3E5B48);
                i32(v79 + 0x28) = i32(v71 + 8);
                i32(v81 + 0x28) = i32(v71 + 0xC);
            }
            i32(0x4DD698) = v7 == 0;
            v11 = v7 == 4;
            i32(0x4DD69C) = v7 == 1;
            i32(0x4DD6A8) = v11;
            i32(0x4DD6A0) = v7 == 2;
            i32(0x4DD6A4) = v7 == 3;
        } else {
            call(f_001D2DC8, 0x370344, 0x42BAA8 /* "buy1" */, 1);
            call(f_003A778C, 0x370354, 0x4DD388, 0x42BC68);
            int32_t v31 = i32(0x3E5B44);
            if (v31 != 0) i32(v31 + 0x28) = 0;
            int32_t v33 = i32(0x3E5B4C);
            if (v33 != 0) i32(v33 + 0x28) = 0;
            v11 = i32(0x3E5B48);
            if (v11 != 0) i32(v11 + 0x28) = 0;
        }
    }
    return ret(v11);
}
DECOMP_PORT_INSIDE(003702F0, 0)

// DealerHideRows
static void decomp_00370488(void) {
    Frame frame(0x70);
    int32_t v9;
    int32_t v14;
    int32_t v17;
    int32_t v18;
    int32_t v20;
    int32_t v41;
    int32_t v42;
    int32_t v44;
    int32_t v48;
    v9 = call(f_002E41E0, 0x3704AC);
    v14 = v9;
    if (v9 < 5) {
        v17 = (5 - v9) & 3;
        v18 = v14 + 0x15;
        if (v17 == 0) {
L370530:
            for (;;) {
                v42 = v14 + 0x16;
                v44 = v14 + 0x17;
                call(f_00271500, 0x370540, v18);
                v48 = v14 + 0x18;
                v14 += 4;
                call(f_00271420, 0x370550, v18);
                call(f_00271500, 0x370558, v42);
                call(f_00271420, 0x370560, v42);
                call(f_00271500, 0x370568, v44);
                call(f_00271420, 0x370570, v44);
                call(f_00271500, 0x370578, v48);
                v41 = v48;
                break;
            }
        } else {
            v20 = v18;
            if (v17 >= 2) {
                if (v17 >= 3) {
                    v14 = v9 + 1;
                    call(f_00271500, 0x3704F8, v9 + 0x15);
                    call(f_00271420, 0x370500, v9 + 0x15);
                    v18 = v14 + 0x15;
                    v20 = v18;
                }
                ++v14;
                call(f_00271500, 0x370510, v20);
                call(f_00271420, 0x370518, v18);
                v18 = v14 + 0x15;
                v20 = v18;
            }
            ++v14;
            call(f_00271500, 0x370528, v20);
            v41 = v18;
        }
        call(f_00271420, 0x370584, v41);
        v18 = v14 + 0x15;
        if (v14 < 5) goto L370530;
    }
    if (v9 == 0) call(f_00271808, 0x3705A0, 5);
    return tail(frame, f_003702F0);
}
DECOMP_PORT(00370488, 0)

// DealerSellCheck
static void decomp_003705C8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_002E1BB0, 0x3705D8) < 2;
    if (v6 == 0) return ret(v6);
    call(f_00271420, 0x3705EC, 0x15);
    return tail(frame, f_00271500, 0x15);
}
DECOMP_PORT(003705C8, 0)

// DealerBuySelected
static void decomp_00370608(void) {
    Frame frame(0x480);
    const int32_t self = arg(0);
    int32_t v306;
    int32_t v243;
    i32(frame.sp + 0x3C4) = self;
    int32_t v13 = call(f_002E1D98, 0x370640);
    call(f_002E2850, 0x37064C, v13, frame.sp);
    int32_t v22 = call(f_002E4440, 0x370654, i32(frame.sp + 0x3C4));
    i32(frame.sp + 0x3C8) = v22;
    int32_t v27 = i32(v22 + 8);
    i32(0x4DD694) = v27;
    call(f_002E2850, 0x370678, v27, frame.sp + 0x40);
    call(f_003A778C, 0x37068C, frame.sp + 0x80, i32(i32(frame.sp + 0x3C8) + 0xC));
    i32(frame.sp + 0x3CC) = call(f_002E41C0, 0x370694);
    int32_t v44 = call(f_002E4178, 0x37069C);
    i32(frame.sp + 0x3D0) = frame.sp + 0xC0;
    int32_t v50 = i32(frame.sp + 0x3CC);
    i32(0x4DD690) = v44;
    call(f_003A7068, 0x3706C8, i32(frame.sp + 0x3D0), 0x42BC88 /* "Trade in the %s" */, i32(v50 + 0xC), v50, 0x4DD610);
    int32_t v58 = call(f_002E4150, 0x3706D0);
    call(f_002E2850, 0x3706E0, v58, frame.sp + 0x140);
    int32_t v67 = call(f_002E4128, 0x3706E8);
    call(f_002E2850, 0x3706F8, v67, frame.sp + 0x100);
    call(f_003A7068, 0x370710, frame.sp + 0x160, 0x42BBF0 /* "+ %s" */, frame.sp + 0x100);
    int32_t v84 = call(f_002E40F0, 0x370718);
    call(f_002E2850, 0x370728, v84, frame.sp + 0x120);
    call(f_003A7068, 0x370740, frame.sp + 0x180, 0x42BBF8 /* "- %s" */, frame.sp + 0x120);
    int32_t v102 = call(f_002E4178, 0x370748);
    call(f_002E2850, 0x370758, v102, frame.sp + 0x1A0);
    i32(frame.sp + 0x3C0) = 0x42BC98 /* "Trade" */;
    call(f_00275420, 0x37077C, frame.sp + 0x1C0, frame.sp + 0x3C0, 1, 0);
    i32(frame.sp + 0x214) = 0xF;
    i32(frame.sp + 0x21C) = 0;
    i32(frame.sp + 0x220) = 0;
    i32(frame.sp + 0x218) = frame.sp + 0x1C0;
    i32(frame.sp + 0x228) = 3;
    i32(frame.sp + 0x22C) = frame.sp;
    i32(frame.sp + 0x230) = 0x40;
    i32(frame.sp + 0x234) = 0;
    i32(frame.sp + 0x240) = frame.sp + 0x40;
    i32(frame.sp + 0x23C) = 3;
    i32(frame.sp + 0x244) = 0x40;
    i32(frame.sp + 0x248) = 0;
    i32(frame.sp + 0x254) = frame.sp + 0x80;
    i32(frame.sp + 0x250) = 3;
    i32(frame.sp + 0x258) = 0x40;
    i32(frame.sp + 0x25C) = 0;
    i32(frame.sp + 0x210) = 0x42BAA0 /* "tablist" */;
    i32(frame.sp + 0x264) = 3;
    i32(frame.sp + 0x268) = i32(frame.sp + 0x3D0);
    i32(frame.sp + 0x26C) = 0x40;
    i32(frame.sp + 0x270) = 0;
    i32(frame.sp + 0x224) = 0x42B978 /* "money" */;
    i32(frame.sp + 0x278) = 3;
    i32(frame.sp + 0x280) = 0x40;
    i32(frame.sp + 0x27C) = 0x4DD610;
    i32(frame.sp + 0x284) = 0;
    i32(frame.sp + 0x238) = 0x42B970 /* "price" */;
    i32(frame.sp + 0x290) = 0x4DD650;
    i32(frame.sp + 0x24C) = 0x42BCA0 /* "new_car" */;
    i32(frame.sp + 0x260) = 0x42BCA8 /* "trade_car" */;
    i32(frame.sp + 0x274) = 0x42BCB8 /* "trade_price" */;
    i32(frame.sp + 0x288) = 0x42BCC8 /* "total_cost" */;
    i32(frame.sp + 0x28C) = 3;
    i32(frame.sp + 0x294) = 0x40;
    i32(frame.sp + 0x298) = 0;
    i32(frame.sp + 0x29C) = 0x42BC10 /* "base_value" */;
    i32(frame.sp + 0x2A0) = 3;
    i32(frame.sp + 0x2A4) = frame.sp + 0x140;
    i32(frame.sp + 0x2AC) = 0;
    i32(frame.sp + 0x2A8) = 0x20;
    i32(frame.sp + 0x2B0) = 0x42BC20 /* "upgrade_value" */;
    i32(frame.sp + 0x2B4) = 3;
    i32(frame.sp + 0x2B8) = frame.sp + 0x160;
    i32(frame.sp + 0x2C0) = 0;
    i32(frame.sp + 0x2BC) = 0x20;
    i32(frame.sp + 0x2C4) = 0x42BC30 /* "repair_cost" */;
    i32(frame.sp + 0x2C8) = 3;
    i32(frame.sp + 0x2CC) = frame.sp + 0x180;
    i32(frame.sp + 0x2D4) = 0;
    i32(frame.sp + 0x2D0) = 0x20;
    i32(frame.sp + 0x2D8) = 0x42BC40 /* "final_value" */;
    i32(frame.sp + 0x2DC) = 3;
    i32(frame.sp + 0x2E0) = frame.sp + 0x1A0;
    i32(frame.sp + 0x2E4) = 0x20;
    i32(frame.sp + 0x2E8) = 0;
    i32(frame.sp + 0x2EC) = 0x42BCD8 /* "cash" */;
    i32(frame.sp + 0x2F8) = -1;
    i32(frame.sp + 0x2FC) = 0;
    i32(frame.sp + 0x2F0) = 0;
    i32(frame.sp + 0x2F4) = 0;
    i32(frame.sp + 0x300) = 0x42BCE0 /* "trade" */;
    i32(frame.sp + 0x30C) = -2;
    i32(frame.sp + 0x310) = 0;
    i32(frame.sp + 0x304) = 0;
    i32(frame.sp + 0x308) = 0;
    i32(frame.sp + 0x314) = 0x42BCE8 /* "back" */;
    i32(frame.sp + 0x318) = 0;
    i32(frame.sp + 0x31C) = 0;
    i32(frame.sp + 0x324) = 0;
    i32(frame.sp + 0x320) = -10;
    uint64_t v180 = u64(0x4DD370);
    int32_t v181 = i32(0x4DD378);
    u64(frame.sp + 0x328) = u64(0x4DD368);
    u64(frame.sp + 0x330) = v180;
    i32(frame.sp + 0x338) = v181;
    call(f_003A5FD0, 0x3709AC, frame.sp + 0x360, 0, 0x14);
    i32(frame.sp + 0x360) = 0x42BCF0 /* "buytrade.lyt" */;
    i32(frame.sp + 0x364) = frame.sp + 0x210;
    i32(frame.sp + 0x368) = 0x370E58;
    u64(frame.sp + 0x340) = u64(frame.sp + 0x360);
    u64(frame.sp + 0x348) = u64(frame.sp + 0x368);
    i32(frame.sp + 0x350) = i32(frame.sp + 0x370);
    int32_t v197 = call(f_00270C10, 0x370A04, frame.sp + 0x340, -999, -999, 3);
    if (v197 != -10) {
        int32_t v207 = 0;
        i8(frame.sp + 0x380) = u8(0x42BBE8);
        int32_t v208 = 0;
        call(f_003A5FD0, 0x370A34, frame.sp + 0x381, 0, 0x3F);
        int32_t v215 = call(f_002E1BB0, 0x370A3C);
        if (v197 == -2) {
            --v215;
            v208 = i32(0x4DD690);
        }
        int32_t v219 = call(f_002E1D98, 0x370A60);
        int32_t v228 = v215 < 4;
        if (v219 - (i32(0x4DD694) - v208) < 0) {
            v207 = 1;
            int32_t v232 = i32(0x42BD38 /* "ney" */);
            uint64_t v233 = u64(0x42BD28 /* "t have enough money" */);
            uint64_t v234 = u64(0x42BD30 /* "nough money" */);
            u64(frame.sp + 0x380) = u64(0x42BD20 /* "You don't have enough money" */);
            u64(frame.sp + 0x388) = v233;
            u64(frame.sp + 0x390) = v234;
            i32(frame.sp + 0x398) = v232;
            v228 = v215 < 4;
        }
        if (v228 != 0) {
            v243 = frame.sp + 0x380;
            if (v207 == 0) {
                if (call(f_002E1BA0, 0x370B0C) == 0) {
                    int32_t v261 = call(f_002E4280, 0x370B1C, 0);
                    call(f_002E4298, 0x370B24, i32(v261));
                    call(f_002E1B90, 0x370B2C, 1);
                }
                int32_t v272 = i32(frame.sp + 0x3CC);
                if (v197 == -2) {
                    call(f_002E4298, 0x370B40, i32(v272));
                    call(f_002E1D60, 0x370B48, v208);
                }
                call(f_00271930, 0x370B50, 5);
                call(f_002E4370, 0x370B58, i32(frame.sp + 0x3C4));
                call(f_002E1D48, 0x370B68, i32(0x4DD694));
                call(f_00370D68, 0x370B78, i32(i32(frame.sp + 0x3C8) + 4), v197);
                call(f_002754E8, 0x370B84, frame.sp + 0x1C0, 2);
                v306 = 1;
                return ret(v306);
            }
        } else {
            call(f_003A7068, 0x370AC8, frame.sp + 0x380, 0x42BD40 /* "You can't own more than %d cars" */, 4);
            v243 = frame.sp + 0x380;
        }
        call(f_00271D08, 0x370AE0, 0x42BD60 /* "Sorry!" */, v243);
        call(f_00331E48, 0x370AF0, 0x42BD68 /* "dealer: Can't buy car: %s" */, v243);
    }
    call(f_002754E8, 0x370AFC, frame.sp + 0x1C0, 2);
    v306 = 0;
    return ret(v306);
}
DECOMP_PORT_INSIDE(00370608, 0)

// DealerDriveScreen
static void decomp_00370BB8(void) {
    Frame frame(0x180);
    int32_t v5 = call(f_002E1D98, 0x370BD0);
    call(f_002E2850, 0x370BDC, v5, frame.sp);
    call(f_00275420, 0x370BF8, frame.sp + 0x40, 0x3E5B38, 3, 2);
    i32(frame.sp + 0x9C) = 0x40;
    i32(frame.sp + 0x94) = 3;
    i32(frame.sp + 0xA0) = 0;
    i32(frame.sp + 0x98) = frame.sp;
    i32(frame.sp + 0xA8) = 0xF;
    i32(frame.sp + 0xAC) = frame.sp + 0x40;
    i32(frame.sp + 0xB4) = 0;
    i32(frame.sp + 0xB0) = 0;
    i32(frame.sp + 0xC8) = 0x125;
    i32(frame.sp + 0xC4) = -3;
    i32(frame.sp + 0xBC) = 6;
    i32(frame.sp + 0xC0) = 0;
    i32(frame.sp + 0xDC) = 0x127;
    i32(frame.sp + 0xD0) = 6;
    i32(frame.sp + 0xD8) = -1;
    i32(frame.sp + 0xD4) = 0;
    i32(frame.sp + 0x90) = 0x42B978 /* "money" */;
    i32(frame.sp + 0xA4) = 0x42BAA0 /* "tablist" */;
    i32(frame.sp + 0xCC) = 0x42B918;
    i32(frame.sp + 0xE0) = 0x42BDA0 /* "drive" */;
    i32(frame.sp + 0xEC) = -10;
    i32(frame.sp + 0xF0) = 0;
    i32(frame.sp + 0xB8) = 0x42B918;
    i32(frame.sp + 0xE4) = 0;
    i32(frame.sp + 0xE8) = 0;
    uint64_t v49 = u64(0x4DD370);
    int32_t v50 = i32(0x4DD378);
    u64(frame.sp + 0xF4) = u64(0x4DD368);
    u64(frame.sp + 0xFC) = v49;
    i32(frame.sp + 0x104) = v50;
    call(f_003A5FD0, 0x370CF4, frame.sp + 0x130, 0, 0x14);
    i32(frame.sp + 0x134) = frame.sp + 0x90;
    i32(frame.sp + 0x130) = 0x42BDA8 /* "buydrive.lyt" */;
    u64(frame.sp + 0x110) = u64(frame.sp + 0x130);
    u64(frame.sp + 0x118) = u64(frame.sp + 0x138);
    i32(frame.sp + 0x120) = i32(frame.sp + 0x140);
    int32_t v64 = call(f_00270C10, 0x370D40, frame.sp + 0x110, -999, -999, 3);
    call(f_002754E8, 0x370D50, frame.sp + 0x40, 2);
    return ret(v64);
}
DECOMP_PORT(00370BB8, 0)

// DealerCarMenuStep
static void decomp_00370D68(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002E2420, self, 3, (uint32_t)1 < (uint32_t)(b + 3) ? 0 : 2);
}
DECOMP_PORT(00370D68, kDiffNoResult)

// DealerStaticInit
static void decomp_00370D88(void) {
    Frame frame(0x10);
    call(f_00119290, 0x370D9C, 0x4DD380);
    i32(0x4DD36C) = 0x7B;
    i32(0x4DD360) = 0x7F000000;
    i32(0x4DD368) = 0;
    i32(0x4DD378) = 0;
    i32(0x4DD370) = 0;
    i32(0x4DD374) = 0;
    return ret(0x4DD368);
}
DECOMP_PORT(00370D88, 0)

// DealerGetSlotForCar
static void decomp_00370DD8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t i = 0;
    for (;;) {
        if (i >= call(f_00213260, 0x370E24)) {
#ifdef DECOMP_PARITY_TEST
            call(f_00331DF0, 0x370E3C, 0x42BE30 /* "dealer: get_slot_for_car: couldn't find vehicle_id %d" */, self);
            v18 = 0;
#else
            std::fprintf(stderr, "[decomp] dealer: get_slot_for_car: vehicle_id %d not on lot, focusing bay 0\n", self);
            v18 = decomp_guards::dealer_missing_car_fallback_bay(self);
#endif
            break;
        }
        int32_t v21 = call(f_00213238, 0x370E00, i);
        if (i32(v21 + 0x120) == self) {
            v18 = call(f_0016F4E8, 0x370E14, i);
            break;
        }
        ++i;
    }
    return ret(v18);
}
DECOMP_PORT(00370DD8, 0)

// DealerSellMoney
static void decomp_00370E58(void) {
    Frame frame(0x30);
    int32_t v4 = 0;
    if (call(f_00271878, 0x370E70) == 1) v4 = i32(0x4DD690);
    call(f_002E2850, 0x370E94, v4, 0x4DD610);
    call(f_002E2850, 0x370EA4, i32(0x4DD694) - v4, 0x4DD650);
    return ret(0);
}
DECOMP_PORT(00370E58, 0)

// DealerBuyStep
static void decomp_00370EC0(void) {
    Frame frame(0x10);
    call(f_003702F0, 0x370ED0);
    return ret(0);
}
DECOMP_PORT(00370EC0, 0)

// StatNumberDrawBox
static void decomp_00370EE0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v14 = -21504;
    if (10.0f < stat_number::shown(self)) v14 = (int32_t)0xFFD6003Cu;
    call(f_00297BD0, 0x370F48, v14, Num(stat_number::x0(self)), Num(stat_number::y0(self)), Num(stat_number::x1(self)), Num(stat_number::y1(self)), Num(0.0f));
    Num r28 = to_float(stat_number::width(self));
    Num r29 = stat_number::x0(self);
    Num r30 = stat_number::y0(self);
    call(f_00297BD0, 0x370F78, (int32_t)0xFF000000u, Num(r29 - 2.0f), Num(r30 + 2.0f), Num(r29 + r28 + 2.0f), r30, Num(0.0f));
    Num r41 = stat_number::x0(self);
    call(f_00297BD0, 0x370F94, (int32_t)0xFF000000u, Num(r41 - 2.0f), Num(stat_number::y0(self)), r41, Num(stat_number::y1(self)), Num(0.0f));
    Num r50 = stat_number::x0(self);
    Num r52 = stat_number::y1(self);
    call(f_00297BD0, 0x370FB8, (int32_t)0xFF000000u, Num(r50 - 2.0f), r52, Num(r50 + r28 + 2.0f), Num(r52 - 2.0f), Num(0.0f));
    Num r65 = stat_number::x0(self) + r28;
    return tail(frame, f_00297BD0, (int32_t)0xFF000000u, r65, Num(stat_number::y0(self)), Num(r65 + 2.0f), Num(stat_number::y1(self)), Num(0.0f));
}
DECOMP_PORT(00370EE0, kDiffFloatRet)

// StatNumberStep
static void decomp_00370FF0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r20;
    if (!(stat_number::shown(self) < to_float(stat_number::goal(self)))) {
        Num r23 = call_f(f_002718F8, 0x371050);
        r20 = max(to_float(stat_number::goal(self)), stat_number::shown(self) - r23 * 20.0f);
    } else {
        Num r12 = call_f(f_002718F8, 0x371024);
        r20 = min(to_float(stat_number::goal(self)), stat_number::shown(self) + r12 * 20.0f);
    }
    stat_number::shown(self) = r20;
    call(f_003A7068, 0x371088, self + 0x30, 0x42B920 /* "%2d" */, stat_number::goal(self));
    int32_t v42 = call(f_002979A8, 0x37109C, self + 0x18, self + 0x1C, stat_number::left(self), stat_number::top(self));
    Num r62 = stat_number::y0(self) - to_float(stat_number::height(self));
    stat_number::y1(self) = r62;
    stat_number::x1(self) = stat_number::x0(self) + to_float(stat_number::width(self)) * max(0.0f, min(stat_number::shown(self), 10.0f)) * 0.1f;
    return ret_f(r62, v42);
}
DECOMP_PORT(00370FF0, kDiffFloatRet)

// StatNumberClear
static void decomp_00371108(void) {
    const int32_t self = arg(0);
    return tail(f_003A5FD0, self + 0x30, 0, 3);
}
DECOMP_PORT(00371108, 0)

// DealerChoiceDestroy
static void decomp_00371118(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(00371118, 0)

// DealerUnusedZero1
static void decomp_00371120(void) {
    return ret(0);
}
DECOMP_PORT(00371120, 0)

// DealerUnusedZero2
static void decomp_00371128(void) {
    return ret(0);
}
DECOMP_PORT(00371128, 0)

// DealerUnusedZero3
static void decomp_00371130(void) {
    return ret(0);
}
DECOMP_PORT(00371130, 0)

// DealerUnusedNothing1
static void decomp_00371138(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371138, 0)

// DealerUnusedNothing2
static void decomp_00371140(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371140, 0)

// DealerUnusedNothing3
static void decomp_00371148(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371148, 0)

// DealerUnusedNothing4
static void decomp_00371150(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371150, 0)

// DealerUnusedNothing5
static void decomp_00371158(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371158, 0)

// DealerUnusedNothing6
static void decomp_00371160(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371160, 0)

// DealerUnusedNothing7
static void decomp_00371168(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371168, 0)

// DealerUnusedNothing8
static void decomp_00371170(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371170, 0)

// DealerUnusedNothing9
static void decomp_00371178(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371178, 0)

// DealerUnusedNothing10
static void decomp_00371180(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371180, 0)

// DealerUnusedNothing11
static void decomp_00371188(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371188, 0)

// DealerUnusedRedraw1
static void decomp_00371190(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(00371190, 0)

// DealerUnusedNothing12
static void decomp_00371198(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00371198, 0)

// DealerUnusedNothing13
static void decomp_003711A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(003711A0, 0)

// PageDestroy23
static void decomp_003711A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(003711A8, 0)

// DealerUnusedNothing14
static void decomp_003711D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(003711D0, 0)

// DealerUnusedNothing15
static void decomp_003711D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(003711D8, 0)

// DealerUnusedNothing16
static void decomp_003711E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(003711E0, 0)
