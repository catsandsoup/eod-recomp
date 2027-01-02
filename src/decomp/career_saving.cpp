// Saving a Career.
// Pages only; the bytes are written by career_data and the memory card code.
// Files: tusave.lyt.
// Names it looks up (settings, widgets, parts): Save, tablist, rank, pbar, title, msg, money, opt2, opt1, opt3, opt4, op1, op2, op3, op4.
// State: 0x3E5C5C, 0x42E5DC, 0x42E5DD, 0x4DDCD8, 0x4DDCC8, 0x4DDCD0, 0x3E5C58, 0x4DDCC0, 0x4DDCCC, 0x4DDCD4.
// Called by: career_run, career_choice, town.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/page.h"
#ifndef DECOMP_PARITY_TEST
#include "../career_trace.h"
#endif

extern "C" {
void f_001111E8(void), f_00119290(void), f_0012DC30(void), f_00270C10(void), f_00271420(void), f_00271490(void), f_00271500(void);
void f_00275420(void), f_002754E8(void), f_0028D6E8(void), f_002979A8(void), f_00297BD0(void), f_002E0138(void), f_002E0F10(void);
void f_002E1D98(void), f_002E2850(void), f_002E2A70(void), f_00331E48(void), f_00337718(void), f_00338C70(void), f_0033A400(void);
void f_00369838(void), f_00382CC0(void), f_00382D70(void), f_00382F10(void), f_00382F68(void), f_00382F88(void), f_00383040(void);
void f_003A5FD0(void), f_003A7068(void), f_003A778C(void);
}

using namespace decomp_lang;

// CareerSaveRun
static void decomp_00382380(void) {
    Frame frame(0x10);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("CareerSaveRun", 0x00382380u, "trigger=CareerSaveRun");
#endif
    call(f_00369838, 0x382390);
    call(f_002E0138, 0x382398);
    return tail(frame, f_00338C70);
}
DECOMP_PORT(00382380, kDiffNoResult)

// CareerSavingStaticInit
static void decomp_003823A8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x3823BC, 0x4DDCE0);
    i32(0x4DDCC0) = 0x7F000000;
    i32(0x4DDCCC) = 0x7B;
    i32(0x4DDCD8) = 0;
    i32(0x4DDCD4) = 0;
    i32(0x4DDCB0) = 0x42E6A8;
    i32(0x3E5C5C) = 0x4DDCB0;
    i32(0x4DDCC8) = 0;
    i32(0x4DDCD0) = 0;
    i32(0x4DDCB4) = 0;
    i32(0x4DDCB8) = 0;
    return ret(0x7F000000);
}
DECOMP_PORT(003823A8, 0)

// CareerSaveDialogOff
static void decomp_00382418(void) {
    Frame frame(0x10);
    call(f_0033A400, 0x382428, 0);
    i32(0x3E5C58) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(00382418, kDiffNoResult)

// CareerSaveDialogOn
static void decomp_00382440(void) {
    Frame frame(0x10);
    call(f_0033A400, 0x382454, 0x4DDCB0);
    i32(0x3E5C58) = 1;
    return ret(1);
}
DECOMP_PORT(00382440, kDiffNoResult)

// CareerSaveDialogProgress
static void decomp_00382470(void) {
    Frame frame(0x480);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("CareerSaveDialogProgress", 0x00382470u, "layout=tusave.lyt");
#endif
    i32(self + 0xC) = 0;
    call(f_003A778C, 0x3824A8, frame.sp, i32(b));
    call(f_003A778C, 0x3824B8, frame.sp + 0x80, i32(b + 4));
    call(f_00382D70, 0x3824D0, kKeep, frame.sp + 0x280, frame.sp + 0x290);
    Num r32 = f32(b + 8);
    i32(frame.sp + 0x2B4) = 0x42E6C0;
    f32(frame.sp + 0x2B8) = r32;
    i32(frame.sp + 0x400) = 0x42E5E0 /* "Save" */;
    i32(frame.sp + 0x2B0) = 0;
    call(f_00275420, 0x38250C, frame.sp + 0x2D0, frame.sp + 0x400, 1, 0);
    i32(frame.sp + 0x324) = 8;
    i32(frame.sp + 0x32C) = 0;
    i32(frame.sp + 0x330) = 0;
    i32(frame.sp + 0x328) = 0x382D00;
    i32(frame.sp + 0x338) = 0xF;
    i32(frame.sp + 0x33C) = frame.sp + 0x2D0;
    i32(frame.sp + 0x344) = 0;
    i32(frame.sp + 0x340) = 0;
    i32(frame.sp + 0x34C) = 3;
    i32(frame.sp + 0x354) = 0x80;
    i32(frame.sp + 0x350) = frame.sp;
    i32(frame.sp + 0x358) = 0;
    i32(frame.sp + 0x360) = 3;
    i32(frame.sp + 0x364) = frame.sp + 0x80;
    i32(frame.sp + 0x368) = 0x200;
    i32(frame.sp + 0x36C) = 0;
    i32(frame.sp + 0x374) = 3;
    i32(frame.sp + 0x378) = frame.sp + 0x280;
    i32(frame.sp + 0x37C) = 0x10;
    i32(frame.sp + 0x380) = 0;
    i32(frame.sp + 0x320) = 0x42E5D0;
    i32(frame.sp + 0x388) = 3;
    i32(frame.sp + 0x38C) = frame.sp + 0x290;
    i32(frame.sp + 0x390) = 0x10;
    i32(frame.sp + 0x394) = 0;
    i32(frame.sp + 0x334) = 0x42E5E8 /* "tablist" */;
    i32(frame.sp + 0x39C) = 5;
    i32(frame.sp + 0x384) = 0x42E648 /* "rank" */;
    i32(frame.sp + 0x398) = 0x42E678 /* "pbar" */;
    i32(frame.sp + 0x348) = 0x42E5F0 /* "title" */;
    i32(frame.sp + 0x35C) = 0x42E5F8 /* "msg" */;
    i32(frame.sp + 0x370) = 0x42E640 /* "money" */;
    i32(frame.sp + 0x3A0) = frame.sp + 0x2A0;
    i32(frame.sp + 0x3A4) = 0;
    i32(frame.sp + 0x3A8) = 0;
    uint64_t v82 = u64(0x4DDCD0);
    int32_t v83 = i32(0x4DDCD8);
    u64(frame.sp + 0x3AC) = u64(0x4DDCC8);
    u64(frame.sp + 0x3B4) = v82;
    i32(frame.sp + 0x3BC) = v83;
    call(f_003A5FD0, 0x382658, frame.sp + 0x3E0, 0, 0x14);
    i32(frame.sp + 0x3E4) = frame.sp + 0x320;
    i32(frame.sp + 0x3E0) = 0x42E650 /* "tusave.lyt" */;
    i32(frame.sp + 0x3E8) = 0x382D10;
    u64(frame.sp + 0x3C0) = u64(frame.sp + 0x3E0);
    u64(frame.sp + 0x3C8) = u64(frame.sp + 0x3E8);
    i32(frame.sp + 0x3D0) = i32(frame.sp + 0x3F0);
    call(f_00270C10, 0x3826B0, frame.sp + 0x3C0, -999, -999, 3);
    call(f_002754E8, 0x3826BC, frame.sp + 0x2D0, 2);
    return ret(call(f_00382CC0, 0x3826C8, frame.sp + 0x2A0, 2));
}
DECOMP_PORT(00382470, 0)

// CareerSaveDialogAsk
static void decomp_003826F0(void) {
    Frame frame(0x670);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp + 0x574) = self;
    i32(self + 4) = b;
    call(f_003A778C, 0x38273C, frame.sp, i32(b));
    i32(frame.sp + 0x578) = frame.sp + 0x80;
    call(f_003A778C, 0x382750, frame.sp + 0x80, i32(b + 4));
    i32(frame.sp + 0x5A4) = frame.sp + 0x390;
    i32(frame.sp + 0x5B0) = frame.sp + 0x3A0;
    i32(frame.sp + 0x5B8) = frame.sp + 0x3B0;
    i32(frame.sp + 0x59C) = frame.sp + 0x570;
    i32(frame.sp + 0x5A0) = frame.sp + 0x400;
    i32(frame.sp + 0x5CC) = frame.sp + 0x43C;
    i32(frame.sp + 0x580) = frame.sp + 0x450;
    i32(frame.sp + 0x58C) = frame.sp + 0x464;
    i32(frame.sp + 0x598) = frame.sp + 0x478;
    i32(frame.sp + 0x5AC) = frame.sp + 0x48C;
    i32(frame.sp + 0x5B4) = frame.sp + 0x4A0;
    i32(frame.sp + 0x5C4) = frame.sp + 0x4B4;
    i32(frame.sp + 0x5BC) = frame.sp + 0x2C0;
    i32(frame.sp + 0x57C) = frame.sp + 0x4C8;
    i32(frame.sp + 0x590) = frame.sp + 0x300;
    i32(frame.sp + 0x588) = frame.sp + 0x4DC;
    i32(frame.sp + 0x5C0) = frame.sp + 0x340;
    i32(frame.sp + 0x594) = frame.sp + 0x4F0;
    i32(frame.sp + 0x5A8) = frame.sp + 0x504;
    i32(frame.sp + 0x584) = frame.sp + 0x550;
    i32(frame.sp + 0x5C8) = frame.sp + 0x530;
    if (i32(b + 0x10) <= 0) {
        int32_t v65 = i8(0x42E5DC);
        int32_t v66 = i8(0x42E5DD);
        i32(frame.sp + 0x280) = i32(0x42E5D8 /* "a bug" */);
        i8(frame.sp + 0x284) = v65;
        i8(frame.sp + 0x285) = v66;
        i32(frame.sp + 0x380) = -1;
    } else {
        call(f_003A778C, 0x382828, frame.sp + 0x280, i32(b + 0x14));
        i32(frame.sp + 0x380) = i32(b + 0x18);
    }
    if (1 >= i32(b + 0x10)) {
        int32_t v79 = i8(0x42E5DC);
        int32_t v80 = i8(0x42E5DD);
        i32(frame.sp + 0x2C0) = i32(0x42E5D8 /* "a bug" */);
        i8(frame.sp + 0x2C4) = v79;
        i8(frame.sp + 0x2C5) = v80;
        i32(frame.sp + 0x384) = -1;
    } else {
        call(f_003A778C, 0x382880, frame.sp + 0x2C0, i32(b + 0x1C));
        i32(frame.sp + 0x384) = i32(b + 0x20);
    }
    if (2 >= i32(b + 0x10)) {
        int32_t v93 = i8(0x42E5DC);
        int32_t v94 = i8(0x42E5DD);
        i32(frame.sp + 0x300) = i32(0x42E5D8 /* "a bug" */);
        i8(frame.sp + 0x304) = v93;
        i8(frame.sp + 0x305) = v94;
        i32(frame.sp + 0x388) = -1;
    } else {
        call(f_003A778C, 0x3828D4, frame.sp + 0x300, i32(b + 0x24));
        i32(frame.sp + 0x388) = i32(b + 0x28);
    }
    if (3 >= i32(b + 0x10)) {
        int32_t v107 = i8(0x42E5DC);
        int32_t v108 = i8(0x42E5DD);
        i32(frame.sp + 0x340) = i32(0x42E5D8 /* "a bug" */);
        i8(frame.sp + 0x344) = v107;
        i8(frame.sp + 0x345) = v108;
        i32(frame.sp + 0x38C) = -1;
    } else {
        call(f_003A778C, 0x382928, frame.sp + 0x340, i32(b + 0x2C));
        i32(frame.sp + 0x38C) = i32(b + 0x30);
    }
    call(f_00382D70, 0x382980, kKeep, i32(frame.sp + 0x5A4), i32(frame.sp + 0x5B0));
    int32_t v121 = call(f_00337718, 0x382988);
    i32(i32(frame.sp + 0x574) + 8) = v121;
    i32(frame.sp + 0x570) = 0x42E5E0 /* "Save" */;
    call(f_00275420, 0x3829B0, i32(frame.sp + 0x5B8), i32(frame.sp + 0x59C), 1, 0);
    int32_t v134 = i32(frame.sp + 0x5A0);
    i32(v134 + 4) = 8;
    i32(v134 + 0xC) = 0;
    i32(v134 + 0x10) = 0;
    i32(frame.sp + 0x418) = 0xF;
    i32(frame.sp + 0x424) = 0;
    i32(frame.sp + 0x420) = 0;
    i32(frame.sp + 0x42C) = 3;
    i32(frame.sp + 0x434) = 0x80;
    i32(frame.sp + 0x438) = 0;
    int32_t v149 = i32(frame.sp + 0x5CC);
    i32(v149 + 0xC) = 0x200;
    i32(v149 + 0x10) = 0;
    i32(i32(frame.sp + 0x5CC) + 4) = 3;
    i32(i32(frame.sp + 0x5A0) + 8) = 0x382D38;
    int32_t v169 = i32(frame.sp + 0x380);
    int32_t v170 = i32(frame.sp + 0x580);
    i32(v170 + 0x10) = 0;
    i32(v170 + 4) = 0;
    i32(v170 + 0xC) = v169;
    i32(frame.sp + 0x41C) = i32(frame.sp + 0x5B8);
    int32_t v172 = i32(frame.sp + 0x384);
    i32(frame.sp + 0x430) = frame.sp;
    i32(i32(frame.sp + 0x5CC) + 8) = i32(frame.sp + 0x578);
    int32_t v176 = i32(frame.sp + 0x58C);
    i32(v176 + 0xC) = v172;
    i32(v176 + 0x10) = 0;
    int32_t v177 = i32(frame.sp + 0x584);
    i32(i32(frame.sp + 0x58C) + 4) = 0;
    i32(i32(frame.sp + 0x580) + 8) = 0;
    i32(frame.sp + 0x464) = 0x42E608 /* "opt2" */;
    i32(frame.sp + 0x43C) = 0x42E5F8 /* "msg" */;
    i32(frame.sp + 0x450) = 0x42E600 /* "opt1" */;
    int32_t v181 = i32(frame.sp + 0x388);
    i32(frame.sp + 0x400) = 0x42E5D0;
    i32(frame.sp + 0x414) = 0x42E5E8 /* "tablist" */;
    i32(frame.sp + 0x428) = 0x42E5F0 /* "title" */;
    i32(i32(frame.sp + 0x58C) + 8) = 0;
    int32_t v182 = i32(frame.sp + 0x598);
    i32(v182 + 4) = 0;
    i32(v182 + 0xC) = v181;
    i32(v182 + 0x10) = 0;
    i32(v182 + 8) = 0;
    int32_t v183 = i32(frame.sp + 0x5AC);
    int32_t v184 = i32(frame.sp + 0x38C);
    i32(v183 + 0x10) = 0;
    i32(v183 + 4) = 0;
    i32(v183 + 8) = 0;
    i32(v183 + 0xC) = v184;
    int32_t v185 = i32(frame.sp + 0x5B4);
    i32(v185 + 4) = 3;
    i32(v185 + 0xC) = 0x40;
    i32(v185 + 0x10) = 0;
    i32(v185 + 8) = frame.sp + 0x280;
    int32_t v186 = i32(frame.sp + 0x5C4);
    i32(v186 + 0x10) = 0;
    int32_t v187 = i32(frame.sp + 0x5BC);
    i32(v186 + 4) = 3;
    i32(v186 + 0xC) = 0x40;
    i32(v186 + 8) = v187;
    int32_t v188 = i32(frame.sp + 0x57C);
    i32(v188 + 0x10) = 0;
    int32_t v189 = i32(frame.sp + 0x590);
    i32(v188 + 4) = 3;
    i32(v188 + 0xC) = 0x40;
    i32(v188 + 8) = v189;
    int32_t v190 = i32(frame.sp + 0x588);
    i32(v190 + 0xC) = 0x40;
    int32_t v191 = i32(frame.sp + 0x5C0);
    i32(v190 + 0x10) = 0;
    i32(v190 + 4) = 3;
    i32(v190 + 8) = v191;
    i32(frame.sp + 0x478) = 0x42E610 /* "opt3" */;
    int32_t v192 = i32(frame.sp + 0x5A4);
    int32_t v193 = i32(frame.sp + 0x594);
    i32(frame.sp + 0x48C) = 0x42E618 /* "opt4" */;
    i32(frame.sp + 0x4A0) = 0x42E620 /* "op1" */;
    i32(frame.sp + 0x4B4) = 0x42E628 /* "op2" */;
    i32(frame.sp + 0x4C8) = 0x42E630 /* "op3" */;
    i32(frame.sp + 0x4DC) = 0x42E638 /* "op4" */;
    i32(frame.sp + 0x4F0) = 0x42E640 /* "money" */;
    i32(v193 + 4) = 3;
    i32(v193 + 8) = v192;
    i32(v193 + 0xC) = 0x10;
    i32(v193 + 0x10) = 0;
    int32_t v195 = i32(frame.sp + 0x5A8);
    i32(v195 + 4) = 3;
    int32_t v196 = i32(frame.sp + 0x5B0);
    i32(frame.sp + 0x504) = 0x42E648 /* "rank" */;
    i32(v195 + 0xC) = 0x10;
    i32(v195 + 8) = v196;
    i32(v195 + 0x10) = 0;
    uint64_t v199 = u64(0x4DDCD0);
    int32_t v200 = i32(0x4DDCD8);
    u64(frame.sp + 0x518) = u64(0x4DDCC8);
    u64(frame.sp + 0x520) = v199;
    i32(frame.sp + 0x528) = v200;
    call(f_003A5FD0, 0x382BF8, v177, 0, 0x14);
    i32(frame.sp + 0x550) = 0x42E650 /* "tusave.lyt" */;
    i32(frame.sp + 0x554) = i32(frame.sp + 0x5A0);
    i32(frame.sp + 0x558) = 0x382D48;
    u64(frame.sp + 0x530) = u64(frame.sp + 0x550);
    u64(frame.sp + 0x538) = u64(frame.sp + 0x558);
    i32(frame.sp + 0x540) = i32(frame.sp + 0x560);
    int32_t v217 = call(f_00270C10, 0x382C54, i32(frame.sp + 0x5C8), -999, -999, 3);
    call(f_00331E48, 0x382C68, 0x42E660 /* "Dialog returned %d" */, v217);
    i32(i32(frame.sp + 0x574) + 4) = 0;
    call(f_002754E8, 0x382C7C, i32(frame.sp + 0x5B8), 2);
    return ret(v217);
}
DECOMP_PORT(003826F0, 0)

// CareerSaveDialogNothing1
static void decomp_00382CB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382CB0, 0)

// CareerSaveDialogNothing2
static void decomp_00382CB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382CB8, 0)

// SaveProgressPageDestroy
static void decomp_00382CC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x42E6C0;
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(00382CC0, 0)

// PageDestroy28
static void decomp_00382CD8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00382CD8, 0)

// CareerSaveDialogHideAllJump
static void decomp_00382D00(void) {
    return tail(f_00382F10);
}
DECOMP_PORT(00382D00, 0)

// CareerSaveDialogWaitTwoJump
static void decomp_00382D10(void) {
    Frame frame(0x10);
    return ret(call(f_00382F68, 0x382D28, i32(0x3E5C5C)));
}
DECOMP_PORT(00382D10, 0)

// CareerSaveDialogShowJump
static void decomp_00382D38(void) {
    return tail(f_00382F88, i32(0x3E5C5C));
}
DECOMP_PORT(00382D38, 0)

// CareerSaveDialogPollJump
static void decomp_00382D48(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    return ret(call(f_00383040, 0x382D64, i32(0x3E5C5C), self, kKeep, d));
}
DECOMP_PORT(00382D48, 0)

// CareerSaveDialogTexts
static void decomp_00382D70(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10 = call(f_002E1D98, 0x382D90);
    call(f_002E2850, 0x382D9C, v10, b);
    int32_t v20 = call(f_002E0F10, 0x382DA8);
    int32_t v24 = call(f_002E0F10, 0x382DB0);
    int32_t v28 = call(f_002E2A70, 0x382DB8, v24 + 1);
    return tail(frame, f_003A7068, c, 0x42E680 /* "%d%s" */, v20 + 1, v28);
}
DECOMP_PORT(00382D70, kDiffNoResult)

// SaveProgressPageDraw
static void decomp_00382DE0(void) {
    const int32_t self = arg(0);
    return tail(f_00297BD0, (int32_t)0x9CD29E00u, Num(f32(self + 0x1C)), Num(f32(self + 0x20)), Num(f32(self + 0x24)), Num(f32(self + 0x28)), Num(0.0f));
}
DECOMP_PORT(00382DE0, kDiffFloatRet)

// SaveProgressPageOpen
static void decomp_00382E08(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10 = call(f_002979A8, 0x382E2C, self + 0x1C, self + 0x20, page::left(self), page::top(self));
    Num r22 = f32(self + 0x20) - to_float(page::height(self));
    f32(self + 0x28) = r22;
    f32(self + 0x24) = f32(self + 0x1C) + to_float(page::width(self)) * f32(self + 0x18);
    return ret_f(r22, v10);
}
DECOMP_PORT(00382E08, kDiffFloatRet)

// CareerSavingUnusedZero1
static void decomp_00382E70(void) {
    return ret(0);
}
DECOMP_PORT(00382E70, 0)

// CareerSavingUnusedZero2
static void decomp_00382E78(void) {
    return ret(0);
}
DECOMP_PORT(00382E78, 0)

// CareerSavingUnusedZero3
static void decomp_00382E80(void) {
    return ret(0);
}
DECOMP_PORT(00382E80, 0)

// CareerSavingUnusedNothing1
static void decomp_00382E88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382E88, 0)

// CareerSavingUnusedNothing2
static void decomp_00382E90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382E90, 0)

// CareerSavingUnusedNothing3
static void decomp_00382E98(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382E98, 0)

// CareerSavingUnusedNothing4
static void decomp_00382EA0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382EA0, 0)

// CareerSavingUnusedNothing5
static void decomp_00382EA8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382EA8, 0)

// CareerSavingUnusedNothing6
static void decomp_00382EB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382EB0, 0)

// CareerSavingUnusedNothing7
static void decomp_00382EB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382EB8, 0)

// CareerSavingUnusedNothing8
static void decomp_00382EC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382EC0, 0)

// CareerSavingUnusedNothing9
static void decomp_00382EC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382EC8, 0)

// CareerSavingUnusedNothing10
static void decomp_00382ED0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382ED0, 0)

// CareerSavingUnusedNothing11
static void decomp_00382ED8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382ED8, 0)

// CareerSavingUnusedNothing12
static void decomp_00382EE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382EE0, 0)

// CareerSavingUnusedNothing13
static void decomp_00382EE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382EE8, 0)

// CareerSavingUnusedRedraw1
static void decomp_00382EF0(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(00382EF0, 0)

// CareerSavingUnusedNothing14
static void decomp_00382EF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382EF8, 0)

// CareerSavingUnusedNothing15
static void decomp_00382F00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382F00, 0)

// CareerSavingUnusedNothing16
static void decomp_00382F08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00382F08, 0)

// CareerSaveDialogHideAll
static void decomp_00382F10(void) {
    Frame frame(0x10);
    call(f_00271500, 0x382F20, 1);
    call(f_00271420, 0x382F28, 1);
    call(f_00271500, 0x382F30, 2);
    call(f_00271420, 0x382F38, 2);
    call(f_00271500, 0x382F40, 3);
    call(f_00271420, 0x382F48, 3);
    call(f_00271500, 0x382F50, 4);
    call(f_00271420, 0x382F58, 4);
    return tail(frame, f_00271490, 0xA);
}
DECOMP_PORT(00382F10, 0)

// CareerSaveDialogWaitTwo
static void decomp_00382F68(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0xC);
    i32(self + 0xC) = v1 + 1;
    return ret(v1 >= 2);
}
DECOMP_PORT(00382F68, 0)

// CareerSaveDialogShow
static void decomp_00382F88(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v27;
    int32_t v38;
    if (i32(i32(self + 4) + 0x10) > 0) {
        v16 = i32(self + 4);
    } else {
        call(f_00271500, 0x382FB0, 1);
        call(f_00271420, 0x382FB8, 1);
        v16 = i32(self + 4);
    }
    if (i32(v16 + 0x10) >= 2) {
        v27 = i32(self + 4);
    } else {
        call(f_00271500, 0x382FD8, 2);
        call(f_00271420, 0x382FE0, 2);
        v27 = i32(self + 4);
    }
    if (i32(v27 + 0x10) >= 3) {
        v38 = i32(self + 4);
    } else {
        call(f_00271500, 0x382FFC, 3);
        call(f_00271420, 0x383004, 3);
        v38 = i32(self + 4);
    }
    if (i32(v38 + 0x10) < 4) {
        call(f_00271500, 0x383020, 4);
        call(f_00271420, 0x383028, 4);
    }
    return tail(frame, f_00271420, 0xA);
}
DECOMP_PORT(00382F88, 0)
