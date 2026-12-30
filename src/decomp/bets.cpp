// Bets with other drivers in the malt shop.
// Files: tuupgdrive.lyt, tuupgpaint.lyt, maltmain.lyt, maltdrive.lyt, maltconf.lyt.
// Names it looks up (settings, widgets, parts): tablist, drive, paintshop, paint, hometown, bet, tab_list, pack, rank, car1, car2, car3, car4, car5,
// losses, chassis, money, Confirmation, back, alone, name, prompt, malt%d, Unranked, maltmain.
// State: 0x3E5C50, 0x4DDBC0, 0x4DDBC8, 0x4DDBB8, 0x4DDBD8, 0x4DDBA0, 0x4DDBA8, 0x4DDB98, 0x3E5C34, 0x3E5C54.
// Called by: upgrades, tutorial, town.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/career_pages.h"
#include "layout/page.h"

extern "C" {
void f_001111E8(void), f_00119290(void), f_0012A508(void), f_0012A560(void), f_0012DC30(void), f_001D2DC8(void), f_00213238(void);
void f_00270C10(void), f_00271420(void), f_00271500(void), f_00271808(void), f_00271878(void), f_002718F8(void), f_00275420(void);
void f_002754E8(void), f_0028D6E8(void), f_002979A8(void), f_00297BD0(void), f_002E0CE0(void), f_002E1D98(void), f_002E2850(void);
void f_002E2A70(void), f_002E5128(void), f_002E55B0(void), f_002E60C8(void), f_002E6180(void), f_002E62E0(void), f_002E6360(void);
void f_00331DF0(void), f_00351320(void), f_0036DEE0(void), f_0036E118(void), f_0037FE28(void), f_00380D90(void), f_00381338(void);
void f_00381498(void), f_003818E8(void), f_00381CE8(void), f_00383A98(void), f_003A5FD0(void), f_003A7068(void), f_003A778C(void);
}

using namespace decomp_lang;

// UpgraderDriveScreen
static void decomp_00380328(void) {
    Frame frame(0x120);
    call(f_00275420, 0x38034C, frame.sp, 0x3E5C20, 3, 2);
    i32(frame.sp + 0x54) = 0xF;
    i32(frame.sp + 0x5C) = 0;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x58) = frame.sp;
    i32(frame.sp + 0x70) = -47;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x68) = 0;
    i32(frame.sp + 0x6C) = 0;
    i32(frame.sp + 0x88) = 0x125;
    i32(frame.sp + 0x84) = -49;
    i32(frame.sp + 0x7C) = 6;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x50) = 0x42DF90 /* "tablist" */;
    i32(frame.sp + 0x9C) = 0x127;
    i32(frame.sp + 0x64) = 0x42E180 /* "drive" */;
    i32(frame.sp + 0x90) = 6;
    i32(frame.sp + 0x8C) = 0x42DEE0;
    i32(frame.sp + 0x98) = -50;
    i32(frame.sp + 0x78) = 0x42DEE0;
    i32(frame.sp + 0x94) = 0;
    uint64_t v34 = u64(0x4DDBA0);
    int32_t v35 = i32(0x4DDBA8);
    u64(frame.sp + 0xA0) = u64(0x4DDB98);
    u64(frame.sp + 0xA8) = v34;
    i32(frame.sp + 0xB0) = v35;
    call(f_003A5FD0, 0x380420, frame.sp + 0xE0, 0, 0x14);
    i32(frame.sp + 0xE4) = frame.sp + 0x50;
    i32(frame.sp + 0xE0) = 0x42E188 /* "tuupgdrive.lyt" */;
    u64(frame.sp + 0xC0) = u64(frame.sp + 0xE0);
    u64(frame.sp + 0xC8) = u64(frame.sp + 0xE8);
    i32(frame.sp + 0xD0) = i32(frame.sp + 0xF0);
    int32_t v49 = call(f_00270C10, 0x38046C, frame.sp + 0xC0, -999, -999, 3);
    call(f_002754E8, 0x38047C, frame.sp, 2);
    return ret(v49);
}
DECOMP_PORT(00380328, 0)

// UpgraderPaintScreen
static void decomp_00380490(void) {
    Frame frame(0x120);
    call(f_001D2DC8, 0x3804B4, 0x42E198 /* "paintshop" */, i32(0x3E5C34) == 0);
    i32(0x3E5C34) = 0;
    call(f_00275420, 0x3804D0, frame.sp, 0x3E5C20, 3, 1);
    i32(frame.sp + 0x54) = 0xF;
    i32(frame.sp + 0x5C) = 0;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x58) = frame.sp;
    i32(frame.sp + 0x70) = -46;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x68) = 0;
    i32(frame.sp + 0x6C) = 0;
    i32(frame.sp + 0x88) = 0x125;
    i32(frame.sp + 0x84) = -50;
    i32(frame.sp + 0x7C) = 6;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x50) = 0x42DF90 /* "tablist" */;
    i32(frame.sp + 0x9C) = 0x127;
    i32(frame.sp + 0x64) = 0x42E1A8 /* "paint" */;
    i32(frame.sp + 0x90) = 6;
    i32(frame.sp + 0x8C) = 0x42DEE0;
    i32(frame.sp + 0x98) = -48;
    i32(frame.sp + 0x78) = 0x42DEE0;
    i32(frame.sp + 0x94) = 0;
    uint64_t v42 = u64(0x4DDBA0);
    int32_t v43 = i32(0x4DDBA8);
    u64(frame.sp + 0xA0) = u64(0x4DDB98);
    u64(frame.sp + 0xA8) = v42;
    i32(frame.sp + 0xB0) = v43;
    call(f_003A5FD0, 0x3805A4, frame.sp + 0xE0, 0, 0x14);
    i32(frame.sp + 0xE4) = frame.sp + 0x50;
    i32(frame.sp + 0xE0) = 0x42E1B0 /* "tuupgpaint.lyt" */;
    u64(frame.sp + 0xC0) = u64(frame.sp + 0xE0);
    u64(frame.sp + 0xC8) = u64(frame.sp + 0xE8);
    i32(frame.sp + 0xD0) = i32(frame.sp + 0xF0);
    int32_t v57 = call(f_00270C10, 0x3805F0, frame.sp + 0xC0, -999, -999, 3);
    call(f_002754E8, 0x380600, frame.sp, 2);
    return ret(v57);
}
DECOMP_PORT(00380490, 0)

// BetsStaticInit
static void decomp_00380618(void) {
    Frame frame(0x10);
    call(f_00119290, 0x38062C, 0x4DDBB0);
    i32(0x4DDB9C) = 0x7B;
    i32(0x4DDB90) = 0x7F000000;
    i32(0x4DDB98) = 0;
    i32(0x4DDBA8) = 0;
    i32(0x4DDBA0) = 0;
    i32(0x4DDBA4) = 0;
    return ret(0x4DDB98);
}
DECOMP_PORT(00380618, 0)

// UpgraderStep
static void decomp_00380668(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00271878, 0x380678);
    i32(i32(0x3E5C18) + 0x35C) = v3;
    call(f_0037FE28, 0x380688);
    return ret(0);
}
DECOMP_PORT(00380668, 0)

// UpgraderKeepsCamera
static void decomp_00380698(void) {
    return ret(i32(0x3E5C34));
}
DECOMP_PORT(00380698, 0)

// StatNumberDrawPart
static void decomp_003806A8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v15;
    call(f_0036DEE0, 0x3806BC, self);
    Num r9 = stat_number::upgraded_shown(self);
    Num r12 = abs(r9);
    if (!(r12 <= 1.1920929e-07f)) {
        Num r23 = stat_number::shown(self) + r9;
        Num r32 = stat_number::x0(self);
        Num r37 = r32 + to_float(stat_number::width(self)) * max(0.0f, min(r23, 10.0f)) * 0.1f;
        if (!(10.1f < r23)) {
            Num r45 = stat_number::x1(self);
            if (!(r45 < r37)) {
                call(f_00297BD0, 0x3807AC, (int32_t)0xFFD6003Cu, r37, Num(stat_number::y0(self)), r45, Num(stat_number::y1(self)), Num(0.0f));
                v15 = result();
                r12 = result_f();
            } else {
                call(f_00297BD0, 0x38078C, (int32_t)0xFF3C9600u, r45, Num(stat_number::y0(self)), r37, Num(stat_number::y1(self)), Num(0.0f));
                v15 = result();
                r12 = result_f();
            }
        } else {
            call(f_00297BD0, 0x380758, (int32_t)0xFFD6003Cu, r32, Num(stat_number::y0(self)), Num(stat_number::x1(self)), Num(stat_number::y1(self)), Num(0.0f));
            v15 = result();
            r12 = result_f();
        }
    } else {
        v15 = 1;
    }
    return ret_f(r12, v15);
}
DECOMP_PORT(003806A8, kDiffFloatRet)

// StatNumberStepUpgrade
static void decomp_003807C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v78;
    Num r82;
    Num r22;
    if (!(stat_number::shown(self) < to_float(stat_number::goal(self)))) {
        Num r25 = call_f(f_002718F8, 0x380828);
        r22 = max(to_float(stat_number::goal(self)), stat_number::shown(self) - r25 * 20.0f);
    } else {
        Num r14 = call_f(f_002718F8, 0x3807FC);
        r22 = min(to_float(stat_number::goal(self)), stat_number::shown(self) + r14 * 20.0f);
    }
    stat_number::shown(self) = r22;
    call(f_003A7068, 0x380864, self + 0x30, 0x42DEE8 /* "%2d" */, stat_number::goal(self));
    call(f_002979A8, 0x380878, self + 0x18, self + 0x1C, stat_number::left(self), stat_number::top(self));
    stat_number::y1(self) = stat_number::y0(self) - to_float(stat_number::height(self));
    stat_number::x1(self) = stat_number::x0(self) + to_float(stat_number::width(self)) * max(0.0f, min(stat_number::shown(self), 10.0f)) * 0.1f;
    if (!(stat_number::upgraded_shown(self) < to_float(stat_number::upgraded_goal(self)))) {
        Num r85 = call_f(f_002718F8, 0x380920);
        v78 = stat_number::upgraded_goal(self);
        r82 = max(to_float(v78), stat_number::upgraded_shown(self) - r85 * 6.0f);
    } else {
        Num r73 = call_f(f_002718F8, 0x3808EC);
        v78 = stat_number::upgraded_goal(self);
        r82 = min(to_float(v78), stat_number::upgraded_shown(self) + r73 * 6.0f);
    }
    stat_number::upgraded_shown(self) = r82;
    return tail(frame, f_003A7068, self + 0x30, 0x42DEE8 /* "%2d" */, stat_number::goal(self) + v78);
}
DECOMP_PORT(003807C0, 0)

// StatNumberDestroy
static void decomp_00380978(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x14) = 0x42E1C0;
    return tail(f_0036E118, self, b);
}
DECOMP_PORT(00380978, 0)

// StatNumberDrawBox2
static void decomp_00380990(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v14 = -21504;
    if (10.0f < stat_number::shown(self)) v14 = (int32_t)0xFFD6003Cu;
    call(f_00297BD0, 0x3809F8, v14, Num(stat_number::x0(self)), Num(stat_number::y0(self)), Num(stat_number::x1(self)), Num(stat_number::y1(self)), Num(0.0f));
    Num r28 = to_float(stat_number::width(self));
    Num r29 = stat_number::x0(self);
    Num r30 = stat_number::y0(self);
    call(f_00297BD0, 0x380A28, (int32_t)0xFF000000u, Num(r29 - 2.0f), Num(r30 + 2.0f), Num(r29 + r28 + 2.0f), r30, Num(0.0f));
    Num r41 = stat_number::x0(self);
    call(f_00297BD0, 0x380A44, (int32_t)0xFF000000u, Num(r41 - 2.0f), Num(stat_number::y0(self)), r41, Num(stat_number::y1(self)), Num(0.0f));
    Num r50 = stat_number::x0(self);
    Num r52 = stat_number::y1(self);
    call(f_00297BD0, 0x380A68, (int32_t)0xFF000000u, Num(r50 - 2.0f), r52, Num(r50 + r28 + 2.0f), Num(r52 - 2.0f), Num(0.0f));
    Num r65 = stat_number::x0(self) + r28;
    return tail(frame, f_00297BD0, (int32_t)0xFF000000u, r65, Num(stat_number::y0(self)), Num(r65 + 2.0f), Num(stat_number::y1(self)), Num(0.0f));
}
DECOMP_PORT(00380990, kDiffFloatRet)

// StatNumberStep2
static void decomp_00380AA0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r20;
    if (!(stat_number::shown(self) < to_float(stat_number::goal(self)))) {
        Num r23 = call_f(f_002718F8, 0x380B00);
        r20 = max(to_float(stat_number::goal(self)), stat_number::shown(self) - r23 * 20.0f);
    } else {
        Num r12 = call_f(f_002718F8, 0x380AD4);
        r20 = min(to_float(stat_number::goal(self)), stat_number::shown(self) + r12 * 20.0f);
    }
    stat_number::shown(self) = r20;
    call(f_003A7068, 0x380B38, self + 0x30, 0x42DEE8 /* "%2d" */, stat_number::goal(self));
    int32_t v42 = call(f_002979A8, 0x380B4C, self + 0x18, self + 0x1C, stat_number::left(self), stat_number::top(self));
    Num r62 = stat_number::y0(self) - to_float(stat_number::height(self));
    stat_number::y1(self) = r62;
    stat_number::x1(self) = stat_number::x0(self) + to_float(stat_number::width(self)) * max(0.0f, min(stat_number::shown(self), 10.0f)) * 0.1f;
    return ret_f(r62, v42);
}
DECOMP_PORT(00380AA0, kDiffFloatRet)

// StatNumberClear2
static void decomp_00380BB8(void) {
    const int32_t self = arg(0);
    return tail(f_003A5FD0, self + 0x30, 0, 3);
}
DECOMP_PORT(00380BB8, 0)

// BetsChoiceDestroy
static void decomp_00380BC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001111E8, self, b);
}
DECOMP_PORT(00380BC8, 0)

// BetsUnusedZero1
static void decomp_00380BD0(void) {
    return ret(0);
}
DECOMP_PORT(00380BD0, 0)

// BetsUnusedZero2
static void decomp_00380BD8(void) {
    return ret(0);
}
DECOMP_PORT(00380BD8, 0)

// BetsUnusedZero3
static void decomp_00380BE0(void) {
    return ret(0);
}
DECOMP_PORT(00380BE0, 0)

// BetsUnusedNothing1
static void decomp_00380BE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380BE8, 0)

// BetsUnusedNothing2
static void decomp_00380BF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380BF0, 0)

// BetsUnusedNothing3
static void decomp_00380BF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380BF8, 0)

// BetsUnusedNothing4
static void decomp_00380C00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C00, 0)

// BetsUnusedNothing5
static void decomp_00380C08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C08, 0)

// BetsUnusedNothing6
static void decomp_00380C10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C10, 0)

// BetsUnusedNothing7
static void decomp_00380C18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C18, 0)

// BetsUnusedNothing8
static void decomp_00380C20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C20, 0)

// BetsUnusedNothing9
static void decomp_00380C28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C28, 0)

// BetsUnusedNothing10
static void decomp_00380C30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C30, 0)

// BetsUnusedNothing11
static void decomp_00380C38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C38, 0)

// BetsUnusedRedraw1
static void decomp_00380C40(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(00380C40, 0)

// BetsUnusedNothing12
static void decomp_00380C48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C48, 0)

// BetsUnusedNothing13
static void decomp_00380C50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C50, 0)

// PageDestroy27
static void decomp_00380C58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    page::kind(self) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00380C58, 0)

// BetsUnusedNothing14
static void decomp_00380C80(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C80, 0)

// BetsUnusedNothing15
static void decomp_00380C88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C88, 0)

// BetsUnusedNothing16
static void decomp_00380C90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00380C90, 0)

// TUDualistMenuDo
static void decomp_00380C98(void) {
    Frame frame(0x50);
    int32_t v16;
    int32_t v25;
    int32_t v27;
    int32_t v37;
    int32_t v47;
    call(f_00383A98, 0x380CB8, 5);
    if (call(f_002E60C8, 0x380CC0) == 0) {
        i32(0x3E5C50) = 0;
        v16 = 0;
    } else {
        v16 = 0;
        call(f_002E55B0, 0x380CD0);
        i32(0x3E5C50) = 1;
    }
    for (;;) {
        v25 = v16 < 2;
        if (v16 == 1) {
            v16 = call(f_00381338, 0x380D48);
        } else {
            v27 = v16 < 4;
            if (v25 == 0) {
                if (v27 != 0) {
                    call(f_00331DF0, 0x380D28, 0x42E350 /* "TUDualistMenuDo: Shouldn't have looped %d" */, v16);
                    v37 = v16 - 2;
                    goto L380D60;
                }
            } else if (v16 == 0) {
                v16 = call(f_00380D90, 0x380D38);
                goto L380D5C;
            }
            call(f_00331DF0, 0x380D5C, 0x42E380 /* "TUDualistMenuDo: unrecognized mode %d" */, v16);
        }
L380D5C:
        v37 = v16 - 2;
L380D60:
        v47 = v16 ^ 2;
        if ((uint32_t)v37 < (uint32_t)2) return ret(v47 == 0);
    }
}
DECOMP_PORT(00380C98, 0)

// MaltshopScreen
static void decomp_00380D90(void) {
    Frame frame(0x4C0);
    int32_t v236;
    i32(frame.sp + 0x3C0) = frame.sp + 0x140;
    i32(frame.sp + 0x3F4) = frame.sp + 0x190;
    i32(frame.sp + 0x3B0) = frame.sp + 0x1B0;
    i32(frame.sp + 0x3B8) = frame.sp + 0x1C4;
    i32(frame.sp + 0x3D0) = frame.sp + 0x40;
    i32(frame.sp + 0x3F8) = frame.sp + 0x80;
    i32(frame.sp + 0x3C8) = frame.sp + 0xC0;
    i32(frame.sp + 0x3EC) = frame.sp + 0x100;
    i32(frame.sp + 0x3D4) = frame.sp + 0x278;
    i32(frame.sp + 0x3E0) = frame.sp + 0x28C;
    i32(frame.sp + 0x3E8) = frame.sp + 0x2A0;
    i32(frame.sp + 0x3FC) = frame.sp + 0x2B4;
    i32(frame.sp + 0x3B4) = frame.sp + 0x2C8;
    i32(frame.sp + 0x3BC) = frame.sp + 0x2DC;
    i32(frame.sp + 0x3CC) = frame.sp + 0x2F0;
    i32(frame.sp + 0x3D8) = frame.sp + 0x304;
    i32(frame.sp + 0x3E4) = frame.sp + 0x318;
    i32(frame.sp + 0x3F0) = frame.sp + 0x32C;
    i32(frame.sp + 0x400) = frame.sp + 0x340;
    i32(frame.sp + 0x3DC) = frame.sp + 0x390;
    i32(frame.sp + 0x3C4) = frame.sp + 0x370;
    int32_t v43 = call(f_00381CE8, 0x380E90, 0);
    int32_t v47 = call(f_0012A560, 0x380E98, v43);
    call(f_003A7068, 0x380EA8, frame.sp, 0x42E3A8, v47 + 8);
    int32_t v57 = call(f_00381CE8, 0x380EB0, 1);
    int32_t v61 = call(f_0012A560, 0x380EB8, v57);
    call(f_003A7068, 0x380EC8, i32(frame.sp + 0x3D0), 0x42E3A8, v61 + 8);
    int32_t v71 = call(f_00381CE8, 0x380ED0, 2);
    int32_t v75 = call(f_0012A560, 0x380ED8, v71);
    call(f_003A7068, 0x380EE8, i32(frame.sp + 0x3F8), 0x42E3A8, v75 + 8);
    int32_t v85 = call(f_00381CE8, 0x380EF0, 3);
    int32_t v89 = call(f_0012A560, 0x380EF8, v85);
    call(f_003A7068, 0x380F08, i32(frame.sp + 0x3C8), 0x42E3A8, v89 + 8);
    int32_t v99 = call(f_00381CE8, 0x380F10, 4);
    int32_t v103 = call(f_0012A560, 0x380F18, v99);
    call(f_003A7068, 0x380F28, i32(frame.sp + 0x3EC), 0x42E3A8, v103 + 8);
    call(f_00275420, 0x380F44, i32(frame.sp + 0x3C0), 0x3E5C48, 2, 0);
    int32_t v121 = call(f_002E1D98, 0x380F4C);
    call(f_002E2850, 0x380F58, v121, i32(frame.sp + 0x3F4));
    int32_t v130 = i32(frame.sp + 0x3B0);
    i32(frame.sp + 0x410) = 0x381B08;
    i32(v130 + 4) = 8;
    i32(v130 + 0xC) = 0;
    i32(v130 + 0x10) = 0;
    i32(v130 + 8) = 0x381B08;
    i32(i32(frame.sp + 0x3B8) + 4) = 0xF;
    int32_t v142 = i32(frame.sp + 0x3B8);
    i32(v142 + 0x10) = 0;
    i32(v142 + 0xC) = 0;
    i32(frame.sp + 0x1D8) = 0x42E330;
    i32(frame.sp + 0x1E8) = 0x127;
    i32(v142 + 8) = i32(frame.sp + 0x3C0);
    i32(frame.sp + 0x1DC) = 6;
    i32(frame.sp + 0x1E4) = 1;
    i32(frame.sp + 0x1E0) = 0;
    i32(frame.sp + 0x1FC) = 0x125;
    i32(frame.sp + 0x1F0) = 6;
    i32(frame.sp + 0x1F8) = 1;
    i32(frame.sp + 0x1F4) = 0;
    i32(frame.sp + 0x204) = 3;
    i32(frame.sp + 0x20C) = 0x40;
    i32(frame.sp + 0x210) = 0;
    i32(frame.sp + 0x208) = frame.sp;
    i32(frame.sp + 0x218) = 3;
    i32(frame.sp + 0x21C) = i32(frame.sp + 0x3D0);
    i32(frame.sp + 0x224) = 0;
    i32(frame.sp + 0x2C8) = 0x42E3E8 /* "hometown" */;
    i32(frame.sp + 0x220) = 0x40;
    i32(frame.sp + 0x2DC) = 0x42E3F8 /* "bet" */;
    i32(frame.sp + 0x1C4) = 0x42E3B0 /* "tab_list" */;
    i32(frame.sp + 0x2F0) = 0x42E400 /* "pack" */;
    i32(frame.sp + 0x1EC) = i32(frame.sp + 0x1D8);
    i32(frame.sp + 0x304) = 0x42E408 /* "rank" */;
    i32(frame.sp + 0x230) = i32(frame.sp + 0x3F8);
    i32(frame.sp + 0x200) = 0x42E3C0 /* "car1" */;
    int32_t v179 = i32(frame.sp + 0x3DC);
    i32(frame.sp + 0x1B0) = i32(frame.sp + 0x1D8);
    i32(frame.sp + 0x214) = 0x42E3C8 /* "car2" */;
    i32(frame.sp + 0x22C) = 3;
    i32(frame.sp + 0x228) = 0x42E3D0 /* "car3" */;
    i32(frame.sp + 0x234) = 0x40;
    i32(frame.sp + 0x238) = 0;
    i32(frame.sp + 0x240) = 3;
    i32(frame.sp + 0x248) = 0x40;
    i32(frame.sp + 0x24C) = 0;
    i32(frame.sp + 0x260) = 0;
    i32(frame.sp + 0x25C) = 0x40;
    i32(frame.sp + 0x254) = 3;
    i32(frame.sp + 0x274) = 0;
    i32(frame.sp + 0x244) = i32(frame.sp + 0x3C8);
    i32(frame.sp + 0x270) = 4;
    i32(frame.sp + 0x268) = 0;
    i32(frame.sp + 0x258) = i32(frame.sp + 0x3EC);
    int32_t v186 = i32(frame.sp + 0x3D4);
    i32(frame.sp + 0x26C) = 0;
    i32(v186 + 0xC) = 5;
    i32(v186 + 0x10) = 0;
    i32(v186 + 4) = 0;
    int32_t v187 = i32(frame.sp + 0x3E0);
    i32(v187 + 0xC) = 6;
    i32(v187 + 0x10) = 0;
    i32(v187 + 4) = 0;
    i32(i32(frame.sp + 0x3D4) + 8) = 0;
    int32_t v189 = i32(frame.sp + 0x3E8);
    i32(v187 + 8) = 0;
    i32(v189 + 0xC) = 7;
    i32(v189 + 0x10) = 0;
    i32(v189 + 4) = 0;
    i32(frame.sp + 0x264) = 0x42E3C0 /* "car1" */;
    i32(frame.sp + 0x278) = 0x42E3C8 /* "car2" */;
    i32(frame.sp + 0x28C) = 0x42E3D0 /* "car3" */;
    i32(frame.sp + 0x2A0) = 0x42E3D8 /* "car4" */;
    i32(frame.sp + 0x2B4) = 0x42E3E0 /* "car5" */;
    i32(frame.sp + 0x23C) = 0x42E3D8 /* "car4" */;
    i32(frame.sp + 0x250) = 0x42E3E0 /* "car5" */;
    i32(v189 + 8) = 0;
    int32_t v190 = i32(frame.sp + 0x3FC);
    i32(v190 + 4) = 0;
    i32(v190 + 8) = 0;
    i32(v190 + 0xC) = 8;
    i32(v190 + 0x10) = 0;
    int32_t v192 = i32(frame.sp + 0x3B4);
    i32(v192 + 4) = 3;
    i32(v192 + 0xC) = 0x20;
    i32(v192 + 0x10) = 0;
    int32_t v194 = i32(frame.sp + 0x3BC);
    i32(v192 + 8) = 0x4DDBDC;
    i32(v194 + 4) = 3;
    i32(v194 + 0xC) = 0x20;
    i32(v194 + 0x10) = 0;
    int32_t v195 = i32(frame.sp + 0x3CC);
    i32(v195 + 0x10) = 0;
    i32(v194 + 8) = 0x4DDBFC;
    i32(v195 + 0xC) = 0x20;
    i32(v195 + 4) = 3;
    int32_t v196 = i32(frame.sp + 0x3D8);
    i32(v195 + 8) = 0x4DDC1C;
    i32(v196 + 0xC) = 0x20;
    i32(v196 + 0x10) = 0;
    i32(v196 + 4) = 3;
    int32_t v199 = i32(frame.sp + 0x3E4);
    i32(v196 + 8) = 0x4DDC3C;
    i32(v199 + 0xC) = 0x20;
    i32(v199 + 0x10) = 0;
    i32(v199 + 4) = 3;
    i32(v199 + 8) = 0x4DDC5C;
    int32_t v204 = i32(frame.sp + 0x3F0);
    i32(v204 + 0xC) = 0x20;
    i32(v204 + 0x10) = 0;
    i32(v204 + 4) = 3;
    i32(frame.sp + 0x318) = 0x42E410 /* "losses" */;
    i32(frame.sp + 0x32C) = 0x42E418 /* "chassis" */;
    i32(v204 + 8) = 0x4DDC7C;
    int32_t v205 = i32(frame.sp + 0x400);
    i32(v205 + 4) = 3;
    i32(frame.sp + 0x340) = 0x42E420 /* "money" */;
    int32_t v206 = i32(frame.sp + 0x3F4);
    i32(v205 + 0xC) = 0x20;
    i32(v205 + 8) = v206;
    i32(v205 + 0x10) = 0;
    uint64_t v210 = u64(0x4DDBC0);
    int32_t v211 = i32(0x4DDBC8);
    u64(frame.sp + 0x354) = u64(0x4DDBB8);
    u64(frame.sp + 0x35C) = v210;
    i32(frame.sp + 0x364) = v211;
    call(f_003A5FD0, 0x381270, v179, 0, 0x14);
    i32(frame.sp + 0x394) = i32(frame.sp + 0x3B0);
    i32(frame.sp + 0x390) = 0x42E428 /* "maltmain.lyt" */;
    i32(frame.sp + 0x398) = 0x381CC0;
    u64(frame.sp + 0x370) = u64(frame.sp + 0x390);
    u64(frame.sp + 0x378) = u64(frame.sp + 0x398);
    i32(frame.sp + 0x380) = i32(frame.sp + 0x3A0);
    int32_t v228 = call(f_00270C10, 0x3812CC, i32(frame.sp + 0x3C4), -999, -999, 3);
    int32_t v231 = i32(frame.sp + 0x3C0);
    if (v228 != 1) {
        int32_t v238 = call(f_00381498, 0x3812F0, v228 - 4);
        call(f_002754E8, 0x381300, i32(frame.sp + 0x3C0), 2);
        v236 = v238;
    } else {
        call(f_002754E8, 0x3812DC, v231, 2);
        v236 = 1;
    }
    return ret(v236);
}
DECOMP_PORT(00380D90, 0)

// MaltshopDriveScreen
static void decomp_00381338(void) {
    Frame frame(0x120);
    call(f_00275420, 0x38135C, frame.sp, 0x3E5C48, 2, 1);
    i32(frame.sp + 0x54) = 0xF;
    i32(frame.sp + 0x5C) = 0;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x58) = frame.sp;
    i32(frame.sp + 0x74) = 0x127;
    i32(frame.sp + 0x68) = 6;
    i32(frame.sp + 0x6C) = 0;
    i32(frame.sp + 0x70) = 0;
    i32(frame.sp + 0x88) = 0x125;
    i32(frame.sp + 0x7C) = 6;
    i32(frame.sp + 0x80) = 0;
    i32(frame.sp + 0x84) = 0;
    i32(frame.sp + 0x50) = 0x42E3B0 /* "tab_list" */;
    i32(frame.sp + 0x78) = 0x42E330;
    i32(frame.sp + 0x8C) = 0x42E438 /* "drive" */;
    i32(frame.sp + 0x98) = 3;
    i32(frame.sp + 0x9C) = 0;
    i32(frame.sp + 0x64) = 0x42E330;
    i32(frame.sp + 0x90) = 0;
    i32(frame.sp + 0x94) = 0;
    uint64_t v32 = u64(0x4DDBC0);
    int32_t v33 = i32(0x4DDBC8);
    u64(frame.sp + 0xA0) = u64(0x4DDBB8);
    u64(frame.sp + 0xA8) = v32;
    i32(frame.sp + 0xB0) = v33;
    call(f_003A5FD0, 0x381428, frame.sp + 0xE0, 0, 0x14);
    i32(frame.sp + 0xE4) = frame.sp + 0x50;
    i32(frame.sp + 0xE0) = 0x42E440 /* "maltdrive.lyt" */;
    u64(frame.sp + 0xC0) = u64(frame.sp + 0xE0);
    u64(frame.sp + 0xC8) = u64(frame.sp + 0xE8);
    i32(frame.sp + 0xD0) = i32(frame.sp + 0xF0);
    int32_t v47 = call(f_00270C10, 0x381474, frame.sp + 0xC0, -999, -999, 3);
    call(f_002754E8, 0x381484, frame.sp, 2);
    return ret(v47);
}
DECOMP_PORT(00381338, 0)

// MaltshopAskBet
static void decomp_00381498(void) {
    Frame frame(0x410);
    const int32_t self = arg(0);
    int32_t v66;
    int32_t v202;
    int32_t v88;
    int32_t v99;
    i32(0x3E5C54) = self;
    int32_t v14 = call(f_00381CE8, 0x3814D0, self);
    int32_t v19 = call(f_002E6360, 0x3814DC, v14);
    int32_t v24 = call(f_0012A560, 0x3814E8, v14);
    call(f_003A778C, 0x381500, frame.sp, v24 + 8);
    i32(frame.sp + 0x364) = frame.sp + 0x40;
    int32_t v37 = call(f_0012A508, 0x381510, i32(v24 + 0x4C));
    call(f_003A778C, 0x38151C, i32(frame.sp + 0x364), v37 + 8);
    int32_t v50 = call(f_002E2850, 0x381534, i32(v19 + 8), frame.sp + 0x80);
    call(f_003A7068, 0x381544, frame.sp + 0x80, 0x42E450 /* "%s bet" */, v50);
    int32_t v59 = i32(v19 + 0x30);
    if (v59 != 3) {
        v66 = 0x42E468;
    } else {
        v66 = 0x42E330;
    }
    call(f_003A7068, 0x381584, frame.sp + 0xA0, 0x42E458 /* "%d friend%s" */, v59 - 2, v66);
    int32_t v73 = call(f_002E1D98, 0x38158C);
    call(f_002E2850, 0x38159C, v73, frame.sp + 0xC0);
    int32_t v82 = call(f_002E1D98, 0x3815A4);
    if (v82 >= i32(v19 + 8)) {
        if (v59 - 2 <= 0) {
            v88 = frame.sp + 0xE0;
            call(f_003A7068, 0x381640, v88, 0x42E4B8 /* "Bet you can beat %s?" */, v24 + 8);
        } else {
            v88 = frame.sp + 0xE0;
            int32_t v98 = v88;
            if (v59 != 3) {
                v99 = 0x42E468;
            } else {
                v99 = 0x42E330;
            }
            call(f_003A7068, 0x381620, v98, 0x42E490 /* "Bet you can beat %s and %d friend%s?" */, v24 + 8, v59 - 2, v99);
        }
    } else {
        v88 = frame.sp + 0xE0;
        int32_t v91 = u8(0x42E48A);
        uint64_t v92 = u64(0x42E478 /* "ot afford this bet" */);
        uint64_t v93 = u64(0x42E480 /* "d this bet" */);
        int32_t v94 = u16(0x42E488);
        u64(frame.sp + 0xE0) = u64(0x42E470 /* "You cannot afford this bet" */);
        u64(frame.sp + 0xE8) = v92;
        u64(frame.sp + 0xF0) = v93;
        i16(frame.sp + 0xF8) = v94;
        i8(frame.sp + 0xFA) = v91;
    }
    i32(frame.sp + 0x360) = 0x42E4D0 /* "Confirmation" */;
    call(f_00275420, 0x381664, frame.sp + 0x1E0, frame.sp + 0x360, 1, 0);
    i32(frame.sp + 0x234) = 8;
    i32(frame.sp + 0x23C) = 0;
    i32(frame.sp + 0x240) = 0;
    i32(frame.sp + 0x238) = 0x381C18;
    i32(frame.sp + 0x248) = 0xF;
    i32(frame.sp + 0x24C) = frame.sp + 0x1E0;
    i32(frame.sp + 0x254) = 0;
    i32(frame.sp + 0x250) = 0;
    i32(frame.sp + 0x264) = 6;
    i32(frame.sp + 0x25C) = 0;
    i32(frame.sp + 0x260) = 0;
    i32(frame.sp + 0x268) = 0;
    i32(frame.sp + 0x278) = 4;
    i32(frame.sp + 0x270) = 0;
    i32(frame.sp + 0x274) = 0;
    i32(frame.sp + 0x27C) = 0;
    i32(frame.sp + 0x28C) = 5;
    i32(frame.sp + 0x284) = 0;
    i32(frame.sp + 0x288) = 0;
    i32(frame.sp + 0x290) = 0;
    i32(frame.sp + 0x230) = 0x42E330;
    i32(frame.sp + 0x298) = 3;
    i32(frame.sp + 0x29C) = frame.sp;
    i32(frame.sp + 0x2A0) = 0x40;
    i32(frame.sp + 0x2A4) = 0;
    i32(frame.sp + 0x2A8) = 0x42E418 /* "chassis" */;
    i32(frame.sp + 0x244) = 0x42E4E0 /* "tablist" */;
    i32(frame.sp + 0x258) = 0x42E4E8 /* "back" */;
    i32(frame.sp + 0x280) = 0x42E4F0 /* "alone" */;
    i32(frame.sp + 0x294) = 0x42E4F8 /* "name" */;
    i32(frame.sp + 0x2B0) = i32(frame.sp + 0x364);
    i32(frame.sp + 0x2AC) = 3;
    i32(frame.sp + 0x26C) = 0x42E400 /* "pack" */;
    i32(frame.sp + 0x2B4) = 0x40;
    i32(frame.sp + 0x2B8) = 0;
    i32(frame.sp + 0x2BC) = 0x42E3F8 /* "bet" */;
    i32(frame.sp + 0x2C4) = frame.sp + 0x80;
    i32(frame.sp + 0x2CC) = 0;
    i32(frame.sp + 0x2C0) = 3;
    i32(frame.sp + 0x2C8) = 0x20;
    i32(frame.sp + 0x2D0) = 0x42E400 /* "pack" */;
    i32(frame.sp + 0x2D8) = frame.sp + 0xA0;
    i32(frame.sp + 0x2E0) = 0;
    i32(frame.sp + 0x2D4) = 3;
    i32(frame.sp + 0x2DC) = 0x20;
    i32(frame.sp + 0x2E4) = 0x42E420 /* "money" */;
    i32(frame.sp + 0x2EC) = frame.sp + 0xC0;
    i32(frame.sp + 0x2F0) = 0x20;
    i32(frame.sp + 0x2F4) = 0;
    i32(frame.sp + 0x2E8) = 3;
    i32(frame.sp + 0x2F8) = 0x42E500 /* "prompt" */;
    i32(frame.sp + 0x2FC) = 3;
    i32(frame.sp + 0x300) = v88;
    i32(frame.sp + 0x304) = 0x100;
    i32(frame.sp + 0x308) = 0;
    uint64_t v171 = u64(0x4DDBC0);
    int32_t v172 = i32(0x4DDBC8);
    u64(frame.sp + 0x30C) = u64(0x4DDBB8);
    u64(frame.sp + 0x314) = v171;
    i32(frame.sp + 0x31C) = v172;
    call(f_003A5FD0, 0x38182C, frame.sp + 0x340, 0, 0x14);
    i32(frame.sp + 0x344) = frame.sp + 0x230;
    i32(frame.sp + 0x340) = 0x42E508 /* "maltconf.lyt" */;
    u64(frame.sp + 0x320) = u64(frame.sp + 0x340);
    u64(frame.sp + 0x328) = u64(frame.sp + 0x348);
    i32(frame.sp + 0x330) = i32(frame.sp + 0x350);
    int32_t v186 = call(f_00270C10, 0x381878, frame.sp + 0x320, -999, -999, 3);
    if ((uint32_t)(v186 - 4) >= (uint32_t)2) {
        call(f_002754E8, 0x3818B4, frame.sp + 0x1E0, 2);
        v202 = 0;
    } else {
        call(f_002E6180, 0x381894, i32(v19), v186 == 5);
        call(f_002754E8, 0x3818A0, frame.sp + 0x1E0, 2);
        v202 = 2;
    }
    return ret(v202);
}
DECOMP_PORT(00381498, 0)

// MaltshopShowRival
static void decomp_003818E8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v141;
    int32_t v51;
    int32_t v123;
    int32_t v11 = i32(0x3E5C50) == 0;
    i32(0x3E5C50) = 0;
    if (self != -1) {
        v51 = i32(0x4DDBD8);
        if (self != v51) {
            call(f_003A7068, 0x3819B8, frame.sp, 0x42E530 /* "malt%d" */, self + 1);
            call(f_001D2DC8, 0x3819C4, frame.sp, v11);
            i32(0x4DDBD8) = self;
            int32_t v70 = call(f_00213238, 0x3819D0, self);
            int32_t v73 = i32(v70 + 0x11C);
            int32_t v75 = call(f_002E6360, 0x3819DC, v73);
            int32_t v80 = call(f_0012A560, 0x3819E8, v73);
            call(f_003A778C, 0x3819F8, 0x4DDBDC, v75 + 0xC);
            call(f_002E2850, 0x381A04, i32(v75 + 8), 0x4DDBFC);
            call(f_003A7068, 0x381A1C, 0x4DDC1C, 0x42E538, i32(v75 + 0x30) - 2);
            int32_t v104 = call(f_002E5128, 0x381A28, v80 + 8, frame.sp + 0x10);
            int32_t v107 = i32(frame.sp + 0x10);
            if (v104 == 0) {
                u64(0x4DDC3C) = u64(0x42E548 /* "Unranked" */);
                i8(0x4DDC44) = i8(0x42E550);
                v123 = i32(v75);
            } else {
                int32_t v113 = call(f_002E2A70, 0x381A48, v107 + 1);
                call(f_003A7068, 0x381A5C, 0x4DDC3C, 0x42E540 /* "%d%s" */, v107 + 1, v113);
                v123 = i32(v75);
            }
            call(f_002E0CE0, 0x381A98, v123, frame.sp + 0x14, frame.sp + 0x18, frame.sp + 0x1C);
            int32_t v137 = i32(frame.sp + 0x1C);
            if (v137 != 1) {
                v141 = 0x42E468;
            } else {
                v141 = 0x42E330;
            }
            call(f_003A7068, 0x381AD0, 0x4DDC5C, 0x42E558 /* "%d time%s" */, v137, v141);
            int32_t v149 = call(f_0012A508, 0x381ADC, i32(v80 + 0x4C));
            v51 = call(f_003A778C, 0x381AE8, 0x4DDC7C, v149 + 8);
        }
    } else {
        call(f_001D2DC8, 0x381930, 0x42E518 /* "maltmain" */, v11);
        i32(0x4DDBD8) = 0;
        call(f_003A778C, 0x381950, 0x4DDBDC, 0x42E528);
        call(f_003A778C, 0x38195C, 0x4DDBFC, 0x42E528);
        call(f_003A778C, 0x381968, 0x4DDC1C, 0x42E528);
        call(f_003A778C, 0x381974, 0x4DDC3C, 0x42E528);
        call(f_003A778C, 0x381980, 0x4DDC5C, 0x42E528);
        v51 = call(f_003A778C, 0x38198C, 0x4DDC7C, 0x42E528);
    }
    return ret(v51);
}
DECOMP_PORT(003818E8, 0)

// MaltshopFirstOpen
static void decomp_00381B08(void) {
    Frame frame(0x90);
    int32_t v33;
    int32_t v8 = -1;
    int32_t v10 = 0;
    int32_t v14 = 0;
    for (;;) {
        int32_t v15 = v10 + 1;
        int32_t v16 = call(f_00213238, 0x381B48, v14);
        int32_t v19 = 1;
        int32_t v21 = call(f_002E6360, 0x381B54, i32(v16 + 0x11C));
        if (call(f_002E62E0, 0x381B60, i32(v21)) != 0) {
            v33 = i32(v21);
        } else {
            v19 = 0;
            call(f_00271420, 0x381B74, v15);
            v33 = i32(v21);
        }
        call(f_002E0CE0, 0x381B88, v33, frame.sp, frame.sp + 4, frame.sp + 8);
        if (i32(frame.sp) == 0 && i32(frame.sp + 4) == 0) {
            int32_t v43 = ~v8;
            if (v19 != 0) v8 = v43 == 0 ? v10 : v8;
            v10 = v15;
        } else {
            call(f_00271500, 0x381BA4, v15);
            v10 = v15;
        }
        v14 = v10;
        if (v10 >= 5) {
            if (v8 != -1) call(f_00271808, 0x381BDC, v8);
            i32(0x4DDBD8) = -1;
            return ret(call(f_003818E8, 0x381BEC, v8));
        }
    }
}
DECOMP_PORT(00381B08, 0)

// MaltshopCheckMoney
static void decomp_00381C18(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_00213238, 0x381C34, i32(0x3E5C54));
    int32_t v10 = call(f_002E6360, 0x381C3C, i32(v6 + 0x11C));
    int32_t v14 = call(f_002E1D98, 0x381C44);
    int32_t v18 = v14 < i32(v10 + 8);
    if (v18 == 0) return ret(v18);
    call(f_00271500, 0x381C5C, 1);
    return tail(frame, f_00271808, 1);
}
DECOMP_PORT(00381C18, 0)

// BetsStaticInit2
static void decomp_00381C80(void) {
    Frame frame(0x10);
    call(f_00119290, 0x381C94, 0x4DDBD0);
    i32(0x4DDBB8) = 0;
    i32(0x4DDBBC) = 0x7B;
    i32(0x4DDBC8) = 0;
    i32(0x4DDBC0) = 0;
    i32(0x4DDBC4) = 0;
    return ret(0x4DDBB8);
}
DECOMP_PORT(00381C80, 0)

// MaltshopStep
static void decomp_00381CC0(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00271878, 0x381CD0);
    call(f_003818E8, 0x381CD8, v3);
    return ret(0);
}
DECOMP_PORT(00381CC0, 0)

// MaltshopTitleAt
static void decomp_00381CE8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = call(f_00213238, 0x381CF8, self);
    return ret(i32(v4 + 0x11C));
}
DECOMP_PORT(00381CE8, 0)

// TextIconsDelete
static void decomp_00381D08(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00351320, 0x381D20, i32(self));
    call(f_00351320, 0x381D28, i32(self + 4));
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00381D08, kDiffNoResult)
