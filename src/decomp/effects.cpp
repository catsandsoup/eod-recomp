// Effects of a race: started, moved and drawn in one place, and which effects a car has (efx.val).
// The one door for the race: start, each step, each view, and end of all effects. A car's efx.val says where its engine, exhausts and radiator are.
// Files: %s.car/efx.val.
// Names it looks up (settings, widgets, parts): EfxUpdate, exhaust%d_%d, exhaust%d.
// State: 0x3D9428, 0x3D943C, 0x3D9420, 0x3D942C, 0x3D9438, 0x3D9424, 0x4AE510, 0x406408, 0x4AE500.
// Called by: fire, smoke, debris, particles, skid_marks, race_frame, car_flags, effect_meshes, fireworks.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/effects.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_001326F8(void), f_00134D60(void), f_00134DD0(void);
void f_001714A8(void), f_001DA270(void), f_00205A58(void), f_002114F8(void), f_002131D0(void), f_00213238(void), f_00213260(void);
void f_0021C558(void), f_0021C658(void), f_002E73F0(void), f_002E7450(void), f_002E75C0(void), f_002E7748(void), f_002E7CD0(void);
void f_002E7CE0(void), f_002E7D28(void), f_002E7D90(void), f_002E84B0(void), f_002E87C0(void), f_002E87F8(void), f_002E88E8(void);
void f_002E8A08(void), f_002E8A70(void), f_002EDB00(void), f_002EDD50(void), f_002EDE48(void), f_002EE118(void), f_002EEAD8(void);
void f_002EEB08(void), f_002EEB80(void), f_002EEC20(void), f_002EEC70(void), f_002EFE58(void), f_002EFEF8(void), f_002F0040(void);
void f_002F0048(void), f_002F0050(void), f_002F0078(void), f_002F0098(void), f_003031C8(void), f_00303280(void), f_00304448(void);
void f_003053D8(void), f_003054C0(void), f_003056F8(void), f_00305728(void), f_00305958(void), f_00305B30(void), f_00306930(void);
void f_00306938(void), f_00307AF0(void), f_00307AF8(void), f_00307B00(void), f_00307DA8(void), f_00307E38(void), f_00307F28(void);
void f_00308568(void), f_00308570(void), f_00308578(void), f_0030AA70(void), f_0030AA78(void), f_0030AAA0(void), f_0030AC18(void);
void f_0030AD28(void), f_0030AE30(void), f_0030AEA0(void), f_00310ED8(void), f_00310F60(void), f_003147C8(void), f_003147D0(void);
void f_003147D8(void), f_00314860(void), f_003148A0(void), f_0031BB18(void), f_0031BB90(void), f_0031BB98(void), f_0031BC18(void);
void f_00325E40(void), f_00326168(void), f_00326468(void), f_003264A0(void), f_003264A8(void), f_00327588(void), f_003275D0(void);
void f_0032A640(void), f_0032A6D0(void), f_0032A798(void), f_0032A828(void), f_0032A830(void), f_0032A978(void), f_0032AA90(void);
void f_0032BDA8(void), f_0032BEC0(void), f_0032BF90(void), f_0032C1D8(void), f_0032C1E0(void), f_0032C348(void), f_0032C4C0(void);
void f_0032C4C8(void), f_0032C4E8(void), f_0032E168(void), f_0032E220(void), f_0032E6A8(void), f_00331DF0(void), f_00331E48(void);
void f_00337820(void), f_00337898(void), f_0033C6C8(void), f_0033C7C8(void), f_0033CA08(void), f_0033CA18(void), f_003A22E8(void);
void f_003A3CC8(void), f_003A5FD0(void), f_003A7068(void);
}

using namespace decomp_lang;

// EfxStart
static void decomp_002E7000(void) {
    Frame frame(0x20);
    call(f_00303280, 0x2E7014);
    call(f_0030AAA0, 0x2E701C);
    call(f_003054C0, 0x2E7024);
    call(f_003147D8, 0x2E702C);
    call(f_003264A8, 0x2E7034);
    call(f_00310F60, 0x2E703C);
    call(f_0032A830, 0x2E7044);
    return tail(frame, f_00307F28);
}
DECOMP_PORT(002E7000, kDiffNoResult)

// EfxFinish
static void decomp_002E7058(void) {
    Frame frame(0x10);
    call(f_0032A828, 0x2E7068);
    call(f_0031BB90, 0x2E7070);
    call(f_00304448, 0x2E7078);
    call(f_0030AA78, 0x2E7080);
    return tail(frame, f_002F0048);
}
DECOMP_PORT(002E7058, kDiffNoResult)

// EfxRaceBegin
static void decomp_002E7090(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002E75C0, 0x2E70A4, self);
    call(f_002E7450, 0x2E70AC);
    call(f_003056F8, 0x2E70B4);
    call(f_00308578, 0x2E70BC);
    call(f_003031C8, 0x2E70C4);
    call(f_002E87F8, 0x2E70CC);
    call(f_002EDB00, 0x2E70D4);
    call(f_002EEB80, 0x2E70DC);
    call(f_00307AF0, 0x2E70E4);
    call(f_0030AC18, 0x2E70EC);
    call(f_003147D0, 0x2E70F4);
    call(f_0031BC18, 0x2E70FC);
    call(f_003264A0, 0x2E7104);
    call(f_00327588, 0x2E710C);
    call(f_00305958, 0x2E7114);
    call(f_0032A978, 0x2E711C);
    call(f_0032BEC0, 0x2E7124);
    call(f_0032C348, 0x2E712C);
    call(f_0032E220, 0x2E7134);
    i32(0x4AE510) = call(f_002114F8, 0x2E713C, 0) >= 2;
    return tail(frame, f_002E7CD0, 0);
}
DECOMP_PORT(002E7090, kDiffNoResult)

// EfxRaceEnd
static void decomp_002E7160(void) {
    Frame frame(0x10);
    call(f_0032E6A8, 0x2E7170);
    call(f_0032E168, 0x2E7178);
    call(f_0032C1E0, 0x2E7180);
    call(f_0032BDA8, 0x2E7188);
    call(f_00306938, 0x2E7190);
    call(f_003275D0, 0x2E7198);
    call(f_00326468, 0x2E71A0);
    call(f_0031BB98, 0x2E71A8);
    call(f_003147C8, 0x2E71B0);
    call(f_00308568, 0x2E71B8);
    call(f_0030AD28, 0x2E71C0);
    call(f_00307E38, 0x2E71C8);
    call(f_002EFEF8, 0x2E71D0);
    call(f_002EDD50, 0x2E71D8);
    call(f_002E88E8, 0x2E71E0);
    call(f_002F0040, 0x2E71E8);
    call(f_00305728, 0x2E71F0);
    call(f_002E7D90, 0x2E71F8);
    return tail(frame, f_002E7D28);
}
DECOMP_PORT(002E7160, kDiffNoResult)

// EfxRaceReset
static void decomp_002E7208(void) {
    Frame frame(0x10);
    call(f_002F0098, 0x2E7218);
    call(f_00310ED8, 0x2E7220);
    call(f_002EEB08, 0x2E7228);
    call(f_002EEC20, 0x2E7230);
    call(f_003053D8, 0x2E7238);
    call(f_00307DA8, 0x2E7240);
    call(f_00308570, 0x2E7248);
    call(f_003148A0, 0x2E7250);
    call(f_0032A798, 0x2E7258);
    call(f_00306930, 0x2E7260);
    call(f_0032C4C0, 0x2E7268);
    return tail(frame, f_002E7CD0, 0);
}
DECOMP_PORT(002E7208, kDiffNoResult)

// EfxUpdate
static void decomp_002E7278(void) {
    Frame frame(0x10);
    call(f_002E7748, 0x2E7288);
    call(f_002F0050, 0x2E7290);
    call(f_0030AEA0, 0x2E7298);
    call(f_002E8A70, 0x2E72A0);
    call(f_002EDE48, 0x2E72A8);
    call(f_002EFE58, 0x2E72B0);
    call(f_0030AA70, 0x2E72B8);
    call(f_00307AF8, 0x2E72C0);
    call(f_0031BB18, 0x2E72C8);
    call(f_00325E40, 0x2E72D0);
    call(f_0032A6D0, 0x2E72D8);
    call(f_00305B30, 0x2E72E0);
    call(f_0032C1D8, 0x2E72E8);
    call(f_0032C4C8, 0x2E72F0);
    return tail(frame, f_002E7CE0);
}
DECOMP_PORT(002E7278, kDiffNoResult)

// EfxDrawBeforeCars
static void decomp_002E7300(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    if (self == 1) {
        if (i32(0x4AE510) == 0) return ret(0x4B0000);
        return tail(frame, f_002EEC70);
    }
    call(f_002EEC70, 0x2E7334);
    call(f_0032BF90, 0x2E733C);
    call(f_0032C4E8, 0x2E7344);
    call(f_001DA270, 0x2E734C);
    call(f_001714A8, 0x2E7354);
    return tail(frame, f_0032AA90);
}
DECOMP_PORT(002E7300, kDiffNoResult)

// EfxDrawAfterCars
static void decomp_002E7368(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    if (self == 1 && i32(0x4AE510) == 0) return ret(0x4B0000);
    call(f_002EE118, 0x2E7398);
    call(f_002F0078, 0x2E73A0);
    call(f_002E8A08, 0x2E73A8);
    call(f_0030AE30, 0x2E73B0);
    call(f_00307B00, 0x2E73B8);
    call(f_00314860, 0x2E73C0);
    call(f_0032A640, 0x2E73C8);
    return tail(frame, f_00326168);
}
DECOMP_PORT(002E7368, kDiffNoResult)

// EfxDrawLast
static void decomp_002E73E8(void) {
    return tail(f_002EEAD8);
}
DECOMP_PORT(002E73E8, kDiffNoResult)

// EfxCarDestroy
static void decomp_002E73F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) {
        call(f_00134D60, 0x2E7418, v7);
        i32(self) = 0;
    }
    int32_t v13 = b & 1;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002E73F0, kDiffNoResult)

// EfxReadModels
static void decomp_002E7450(void) {
    Frame frame(0xD0);
    int32_t v48;
    int32_t v13 = call(f_00213260, 0x2E7484);
    int32_t v23 = call(f_0012E7D0, 0x2E749C, v13 * 0x28 + 0x10, 0x41F9E0 /* "efx car tab" */);
    int32_t v27 = call(f_00213260, 0x2E74A4);
    i32(v23) = v27;
    int32_t v31 = v23 + 0x10;
    int32_t v32 = v27 - 1;
    if (v27 != 0) {
        for (;;) {
            i32(v31) = 0;
            call(f_003A5FD0, 0x2E74D4, v31 + 4, 0, 0x20);
            --v32;
            i32(v31 + 0x24) = 0;
            v31 += 0x28;
            if (v32 == -1) break;
        }
    }
    efx_lists::models() = v23 + 0x10;
    int32_t v42 = 0x3D1C90;
    int32_t i = 0;
    int32_t v44 = 0;
    for (;;) {
        v48 = i < call(f_00213260, 0x2E7584);
        int32_t v49 = i;
        if (v48 == 0) return ret(v48);
        ++i;
        int32_t v60 = call(f_00213238, 0x2E7518, v49);
        int32_t v63 = visual_car(v42);
        v42 += 4;
        int32_t v66 = call(f_0021C658, 0x2E752C, v63);
        int32_t v72 = i32(v60 + 0x128);
        int32_t v73 = v44 + efx_lists::models();
        v44 += 0x28;
        call(f_003A7068, 0x2E7550, frame.sp, 0x41F988 /* "%s.car/efx.val" */, v60 + 0xF8);
        if (call(f_001326F8, 0x2E7558, frame.sp) != 0) i32(v73) = call(f_00134DD0, 0x2E7568, frame.sp);
        call(f_002E84B0, 0x2E757C, v73, v66, v72);
    }
}
DECOMP_PORT(002E7450, kDiffNoResult)

// EfxCarsBegin
static void decomp_002E75C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v17 = call(f_0012E7D0, 0x2E75FC, i32(setup_fix(self + 0x98C)) * 0x120, 0x41F9F0 /* "EfxCarInfo tab" */);
    int32_t v21 = i32(setup_fix(self + 0x98C));
    if (v21 != 0) {
        int32_t v25 = v21 - 2;
        int32_t v27 = 3;
        for (;;) {
            v27 -= 4;
            if (v27 == -1) {
                int32_t v28 = v25;
                if (v28 == -1) break;
                v25 = v28 - 1;
                v27 = 3;
            }
        }
    }
    efx_lists::cars() = v17;
    efx_car::racer_count() = call(f_00213260, 0x2E7680);
    int32_t v44 = i32(setup_fix(self + 0x98C));
    efx_car::is_in_fast_memory() = 0;
    efx_car::count() = v44;
    int32_t v48 = call(f_003A5FD0, 0x2E76AC, efx_lists::cars(), 0, v44 * 0x120);
    int32_t v52 = efx_car::racer_count();
    if (v52 < efx_car::count()) {
        for (;;) {
            int32_t v60 = v52 * 0x120;
            int32_t v64 = u16(0x406408);
            ++v52;
            v48 = efx_lists::cars() + v60;
            int32_t v66 = v52 < efx_car::count();
            f32(v48 + 0x20) = 1.0f;
            f32(v48) = 1.0f;
            i32(v48 + 4) = 0;
            i32(v48 + 8) = 0;
            i32(v48 + 0xC) = 0;
            f32(v48 + 0x10) = 1.0f;
            i32(v48 + 0x14) = 0;
            i32(v48 + 0x18) = 0;
            i32(v48 + 0x1C) = 0;
            i32(v48 + 0x24) = 0;
            i16(v48 + 0x30) = v64;
            i32(v48 + 0x2C) = 0;
            i32(v48 + 0x28) = 0;
            if (v66 == 0) break;
        }
    }
    return ret(v48);
}
DECOMP_PORT(002E75C0, kDiffNoResult)

// EfxCarsUpdate
static void decomp_002E7748(void) {
    Frame frame(0x110);
    int32_t v130;
    int32_t v131;
    Num r132;
    Num r135;
    int32_t v136;
    int32_t v137;
    int32_t v139;
    int32_t v140;
    int32_t v141;
    int32_t v21;
    int32_t v151;
    int32_t v31;
    int32_t v33;
    int32_t v41;
    uint64_t v48;
    uint64_t v49;
    uint64_t v50;
    uint64_t v52;
    int32_t v55;
    Num r56;
    Num r57;
    Num r58;
    Num r61;
    Num r67;
    Num r75;
    int32_t v78;
    int32_t v80;
    Num r81;
    int32_t v82;
    int32_t v83;
    int32_t v84;
    int32_t v85;
    int32_t v87;
    int32_t v88;
    int32_t v89;
    int32_t v90;
    Num r91;
    int32_t v93;
    int32_t v94;
    int32_t v95;
    int32_t v96;
    int32_t v97;
    int32_t v99;
    int32_t v100;
    int32_t v103;
    int32_t v105;
    int32_t v106;
    Num r107;
    Num r110;
    int32_t v111;
    int32_t v112;
    int32_t v114;
    int32_t v115;
    int32_t v116;
    int32_t v117;
    int32_t v123;
    int32_t v126;
    int32_t v127;
    v21 = efx_lists::cars();
    if ((uint32_t)(efx_car::count() * 0x120) >= (uint32_t)0x4001) {
        efx_car::is_in_fast_memory() = 0;
    } else {
        v21 = 0x70000000;
        call(f_0033CA18, 0x2E77A8, 0x41FA00 /* "EfxUpdate" */);
        efx_car::is_in_fast_memory() = 1;
    }
    v31 = 0;
    if (efx_car::count() > 0) {
        for (;;) {
            v33 = call(f_002131D0, 0x2E77D8, v31);
            v41 = i32(v33 + 8);
            i32(frame.sp) = visual_car(v31 * 4 + 0x3D1C90);
            v48 = u64(v41 + 8);
            v49 = u64(v41 + 0x10);
            v50 = u64(v41 + 0x18);
            u64(v21) = u64(v41);
            u64(v21 + 8) = v48;
            u64(v21 + 0x10) = v49;
            u64(v21 + 0x18) = v50;
            v52 = u64(v41 + 0x28);
            u64(v21 + 0x20) = u64(v41 + 0x20);
            u64(v21 + 0x28) = v52;
            i16(v21 + 0x30) = u16(v41 + 0x30);
            v55 = i32(v41 + 0x78);
            u64(v21 + 0x34) = u64(v41 + 0x70);
            i32(v21 + 0x3C) = v55;
            r56 = f32(v41 + 0x70);
            r57 = f32(v41 + 0x74);
            r58 = f32(v41 + 0x78);
            r61 = r56 * r56 + r57 * r57 + r58 * r58;
            if (abs(r61) <= 1.1920929e-07f) {
                i32(v21 + 0x40) = 0;
                i32(v21 + 0x48) = 0;
                i32(v21 + 0x44) = 0;
            } else {
                r67 = rsqrt(1.0f, r61);
                f32(v21 + 0x40) = r56 * r67;
                f32(v21 + 0x44) = f32(v41 + 0x74) * r67;
                f32(v21 + 0x48) = f32(v41 + 0x78) * r67;
            }
            r75 = f32(v41 + 0x64);
            i32(frame.sp + 8) = v31 + 1;
            f32(v21 + 0x4C) = r75;
            v78 = v41;
            v80 = 1;
            r81 = f32(v41 + 0x34);
            v82 = 0;
            i32(v21 + 0x58) = i32(v41 + 0x258);
            v83 = v21 + 0x90;
            i32(frame.sp + 4) = v21 + 0x120;
            v84 = v21 + 0x8C;
            f32(v21 + 0x50) = r81;
            v85 = v41 + 0xD4;
            v87 = v41 + 0xD0;
            v88 = i32(v41 + 0x280);
            v89 = v21 + 0x88;
            v90 = i32(v33) != 0;
            r91 = f32(v41 + 0x38);
            v93 = v21 + 0x84;
            i32(frame.sp + 0xC) = v90 | 2;
            v94 = v41 + 0xA8;
            i32(v21 + 0x5C) = v88;
            v95 = v21 + 0x80;
            f32(v21 + 0x54) = r91;
            v96 = v41 + 0xA0;
            v97 = v21;
            for (;;) {
                v99 = i32(v78 + 0x84);
                u64(v97 + 0x68) = u64(v78 + 0x7C);
                i32(v97 + 0x70) = v99;
                v100 = i32(frame.sp);
                v103 = i32(v78 + 0x90);
                u64(v97 + 0x74) = u64(v78 + 0x88);
                i32(v97 + 0x7C) = v103;
                v105 = i32(v87);
                f32(v95) = f32(v96);
                v106 = i32(v85);
                r107 = f32(v94);
                i32(v89) = v105;
                f32(v93) = r107;
                i32(v84) = v106;
                i32(frame.sp + 0x10) = v89;
                i32(frame.sp + 0x20) = v84;
                i32(frame.sp + 0x30) = v83;
                i32(frame.sp + 0x40) = v82;
                i32(frame.sp + 0x50) = v90;
                i32(frame.sp + 0x60) = v80;
                r110 = call_f(f_0021C558, 0x2E79EC, v100, v82);
                v111 = i32(frame.sp + 0x30);
                v112 = 0;
                f32(v111) = r110;
                v114 = i32(frame.sp + 0x10);
                v115 = i32(frame.sp + 0x20);
                v116 = i32(frame.sp + 0x40);
                v117 = i32(frame.sp + 0x50);
                if (i32(frame.sp + 0x60) != 0) v112 = i32(v85) != 0;
                v123 = i32(v78 + 0xE0);
                u64(v97 + 0x94) = u64(v78 + 0xD8);
                i32(v97 + 0x9C) = v123;
                v126 = i32(v78 + 0xEC);
                u64(v97 + 0xA0) = u64(v78 + 0xE4);
                i32(v97 + 0xA8) = v126;
                v127 = i32(frame.sp);
                v130 = i32(v87 + 0x5C);
                f32(v95 + 0x2C) = f32(v96 + 0x5C);
                v131 = i32(v85 + 0x5C);
                r132 = f32(v94 + 0x5C);
                i32(v114 + 0x2C) = v130;
                f32(v93 + 0x2C) = r132;
                i32(v115 + 0x2C) = v131;
                i32(frame.sp + 0x10) = v114;
                i32(frame.sp + 0x20) = v115;
                i32(frame.sp + 0x30) = v111;
                i32(frame.sp + 0x40) = v116;
                i32(frame.sp + 0x50) = v117;
                i32(frame.sp + 0x60) = v112;
                r135 = call_f(f_0021C558, 0x2E7A9C, v127, v116 + 1);
                v136 = i32(frame.sp + 0x30);
                v137 = 0;
                f32(v136 + 0x2C) = r135;
                v139 = i32(frame.sp + 0x10);
                v140 = i32(frame.sp + 0x20);
                v141 = i32(frame.sp + 0x40);
                v90 = i32(frame.sp + 0x50);
                if (i32(frame.sp + 0x60) != 0) v137 = i32(v85 + 0x5C) != 0;
                v82 = v141 + 2;
                v80 = v137;
                v83 = v136 + 0x58;
                v84 = v140 + 0x58;
                v85 += 0xB8;
                v89 = v139 + 0x58;
                v87 += 0xB8;
                v93 += 0x58;
                v94 += 0xB8;
                v95 += 0x58;
                v96 += 0xB8;
                v78 += 0xB8;
                v97 += 0x58;
                if (v82 >= 4) {
                    i32(v21 + 0x60) = v137 != 0 ? (int32_t)i32(frame.sp + 0xC) : v90;
                    v31 = i32(frame.sp + 8);
                    v21 = i32(frame.sp + 4);
                    if (v31 < efx_car::count()) break;
                    goto L2E7B38;
                }
            }
        }
    }
L2E7B38:
    v151 = efx_car::is_in_fast_memory();
    if (v151 == 0) return ret(v151);
    return tail(frame, f_0033C7C8, efx_lists::cars(), 0x70000000, efx_car::count() * 0x120);
}
DECOMP_PORT(002E7748, kDiffNoResult)

// EfxTimeRandom
static void decomp_002E7BB8(void) {
    Frame frame(0x440);
    int32_t v37;
    call(f_00337898, 0x2E7BD4, frame.sp + 0x400);
    int32_t v18 = 0x186A0;
    for (;;) {
        v18 -= 4;
        v37 = ((((((i32(0x3D9438) * 0x12B9B0A1 + 0x1CCE8AC1) & 0x7FFFFFFF) * 0x12B9B0A1 + 0x1CCE8AC1) & 0x7FFFFFFF) * 0x12B9B0A1 + 0x1CCE8AC1) & 0x7FFFFFFF) * 0x12B9B0A1;
        i32(0x3D9438) = (v37 + 0x1CCE8AC1) & 0x7FFFFFFF;
        if (v18 == 0) {
            int32_t v41 = call(f_00337820, 0x2E7C40, frame.sp + 0x400, kKeep, kKeep, v37);
            Num r51 = call_f(f_003A22E8, 0x2E7C54, v41);
            uint64_t v56 = call_wide(f_003A3CC8, 0x2E7C68, Num(r51 * 1e-05f));
            return ret(call(f_00331E48, 0x2E7C80, 0x41FA78 /* "EFX RANDOM took %d usec for %d calls (%0.4f usec per call)" */, v41, 0x186A0, v56));
        }
    }
}
DECOMP_PORT(002E7BB8, 0)

// EffectsStaticInit
static void decomp_002E7C98(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2E7CAC, 0x4AE508);
    f32(0x4AE500) = 0.78539824f;
    return ret_f(0.78539824f, 0x4B0000);
}
DECOMP_PORT(002E7C98, kDiffFloatRet)

// EfxRandomSeed
static void decomp_002E7CD0(void) {
    const int32_t self = arg(0);
    i32(0x3D9438) = self;
    return ret(0x3E0000);
}
DECOMP_PORT(002E7CD0, kDiffNoResult)

// EfxScratchEnd
static void decomp_002E7CE0(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3E0000;
    if (efx_car::is_in_fast_memory() != 0) {
        call(f_0033C6C8, 0x2E7D08);
        v2 = call(f_0033CA08, 0x2E7D10);
        efx_car::is_in_fast_memory() = 0;
    }
    return ret(v2);
}
DECOMP_PORT(002E7CE0, kDiffNoResult)

// EfxCarsEnd
static void decomp_002E7D28(void) {
    Frame frame(0x30);
    int32_t v8 = result();
    int32_t v5 = efx_lists::cars();
    if (v5 != 0) v8 = call(f_0012DC38, 0x2E7D50, v5);
    efx_lists::cars() = 0;
    efx_car::is_in_fast_memory() = 0;
    efx_car::count() = 0;
    efx_car::racer_count() = 0;
    return ret(v8);
}
DECOMP_PORT(002E7D28, kDiffNoResult)

// EfxModelOfCar
static void decomp_002E7D78(void) {
    const int32_t self = arg(0);
    return ret(efx_lists::models() + self * 0x28);
}
DECOMP_PORT(002E7D78, 0)

// EfxModelsEnd
static void decomp_002E7D90(void) {
    Frame frame(0x30);
    int32_t v23 = result();
    int32_t v5 = efx_lists::models();
    if (v5 != 0) {
        int32_t v12 = i32(v5 - 0x10) * 0x28 + v5;
        int32_t v13 = efx_lists::models();
        if (v5 != v12) {
            int32_t v14 = v12 - 0x28;
            for (;;) {
                call(f_002E73F0, 0x2E7DD4, v14, 0);
                int32_t v21 = efx_lists::models() != v14;
                v14 -= 0x28;
                if (v21 == 0) {
                    v13 = efx_lists::models();
                    break;
                }
            }
        }
        v23 = call(f_0012DC38, 0x2E7DEC, v13 - 0x10);
    }
    efx_lists::models() = 0;
    return ret(v23);
}
DECOMP_PORT(002E7D90, kDiffNoResult)

// EfxExhaustOf
static void decomp_002E7E08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 4 + 4));
}
DECOMP_PORT(002E7E08, 0)

// EfxReadPoint
static void decomp_002E7E18(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v28;
    int32_t v17 = i32(b);
    int32_t v20 = i32(e + 8);
    u64(frame.sp) = u64(e);
    i32(frame.sp + 8) = v20;
    if (v17 != 0 && call_at(i32(i32(v17) + 8), 0x2E7E78, v17, c, c, d, e) != 0) {
        v28 = i32(b);
    } else {
        call(f_00331DF0, 0x2E7E90, 0x41F9B8 /* "efx: this model doesn't support '%s'" */, c);
        v28 = i32(b);
    }
    int32_t v39 = call_at(i32(i32(v28) + 8), 0x2E7EA4, v28, c);
    call_at(i32(i32(v39) + 0x38), 0x2E7EC0, self, v39, d, frame.sp);
    return ret(self);
}
DECOMP_PORT(002E7E18, kDiffNoResult)

// EfxReadPointOr
static void decomp_002E7EE8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v23;
    int32_t v13 = i32(b);
    if (v13 != 0 && call_at(i32(i32(v13) + 8), 0x2E7F28, v13, c, c, d) != 0) {
        v23 = i32(b);
    } else {
        call(f_00331DF0, 0x2E7F40, 0x41F9B8 /* "efx: this model doesn't support '%s'" */, c);
        v23 = i32(b);
    }
    int32_t v34 = call_at(i32(i32(v23) + 8), 0x2E7F54, v23, c);
    return ret_f(call_f_at(i32(i32(v34) + 0x34), 0x2E7F6C, self, v34, d), self);
}
DECOMP_PORT(002E7EE8, kDiffFloatRet | kDiffNoResult)

// EfxReadNumber
static void decomp_002E7F90(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v22;
    int32_t v13 = i32(self);
    if (v13 != 0 && call_at(i32(i32(v13) + 8), 0x2E7FD0, v13, b, c, x0) != 0) {
        v22 = i32(self);
    } else {
        call(f_00331DF0, 0x2E7FE8, 0x41F9B8 /* "efx: this model doesn't support '%s'" */, b);
        v22 = i32(self);
    }
    int32_t v33 = call_at(i32(i32(v22) + 8), 0x2E7FFC, v22, b);
    return ret(call_at(i32(i32(v33) + 0x28), 0x2E8014, v33, c, x0));
}
DECOMP_PORT(002E7F90, 0)

// EfxReadWhole
static void decomp_002E8030(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v19;
    int32_t v10 = i32(self);
    if (v10 != 0 && call_at(i32(i32(v10) + 8), 0x2E8068, v10, b, c) != 0) {
        v19 = i32(self);
    } else {
        call(f_00331DF0, 0x2E8080, 0x41F9B8 /* "efx: this model doesn't support '%s'" */, b);
        v19 = i32(self);
    }
    int32_t v30 = call_at(i32(i32(v19) + 8), 0x2E8094, v19, b);
    return ret(call_at(i32(i32(v30) + 0x24), 0x2E80A8, v30, c));
}
DECOMP_PORT(002E8030, 0)

// EfxReadWholeOr
static void decomp_002E80C0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v22;
    int32_t v13 = i32(self);
    if (v13 != 0 && call_at(i32(i32(v13) + 8), 0x2E8100, v13, b, c, d) != 0) {
        v22 = i32(self);
    } else {
        call(f_00331DF0, 0x2E8118, 0x41F9B8 /* "efx: this model doesn't support '%s'" */, b);
        v22 = i32(self);
    }
    int32_t v33 = call_at(i32(i32(v22) + 8), 0x2E812C, v22, b);
    return ret(call_at(i32(i32(v33) + 0x30), 0x2E8144, v33, c, d));
}
DECOMP_PORT(002E80C0, 0)

// EfxReadSwitch
static void decomp_002E8160(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v19;
    int32_t v10 = i32(self);
    if (v10 != 0 && call_at(i32(i32(v10) + 8), 0x2E8198, v10, b, c) != 0) {
        v19 = i32(self);
    } else {
        call(f_00331DF0, 0x2E81B0, 0x41F9B8 /* "efx: this model doesn't support '%s'" */, b);
        v19 = i32(self);
    }
    int32_t v30 = call_at(i32(i32(v19) + 8), 0x2E81C4, v19, b);
    return ret(call_at(i32(i32(v30) + 0x2C), 0x2E81D8, v30, c));
}
DECOMP_PORT(002E8160, 0)

// EfxReadSwitchOr
static void decomp_002E81F0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v22;
    int32_t v13 = i32(self);
    if (v13 != 0 && call_at(i32(i32(v13) + 8), 0x2E8230, v13, b, c, d) != 0) {
        v22 = i32(self);
    } else {
        call(f_00331DF0, 0x2E8248, 0x41F9B8 /* "efx: this model doesn't support '%s'" */, b);
        v22 = i32(self);
    }
    int32_t v33 = call_at(i32(i32(v22) + 8), 0x2E825C, v22, b);
    return ret(call_at(i32(i32(v33) + 0x20), 0x2E8274, v33, c, d));
}
DECOMP_PORT(002E81F0, 0)

// EfxReadText
static void decomp_002E8290(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v19;
    int32_t v10 = i32(self);
    if (v10 != 0 && call_at(i32(i32(v10) + 8), 0x2E82C8, v10, b, c) != 0) {
        v19 = i32(self);
    } else {
        call(f_00331DF0, 0x2E82E0, 0x41F9B8 /* "efx: this model doesn't support '%s'" */, b);
        v19 = i32(self);
    }
    int32_t v30 = call_at(i32(i32(v19) + 8), 0x2E82F4, v19, b);
    return ret(call_at(i32(i32(v30) + 0x1C), 0x2E8308, v30, c));
}
DECOMP_PORT(002E8290, 0)

// EfxReadTextOr
static void decomp_002E8320(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v22;
    int32_t v13 = i32(self);
    if (v13 != 0 && call_at(i32(i32(v13) + 8), 0x2E8360, v13, b, c, d) != 0) {
        v22 = i32(self);
    } else {
        call(f_00331DF0, 0x2E8378, 0x41F9B8 /* "efx: this model doesn't support '%s'" */, b);
        v22 = i32(self);
    }
    int32_t v33 = call_at(i32(i32(v22) + 8), 0x2E838C, v22, b);
    return ret(call_at(i32(i32(v33) + 0x18), 0x2E83A4, v33, c, d));
}
DECOMP_PORT(002E8320, 0)

// EfxReadTable
static void decomp_002E83C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v19;
    int32_t v10 = i32(self);
    if (v10 != 0 && call_at(i32(i32(v10) + 8), 0x2E83F8, v10, b, c) != 0) {
        v19 = i32(self);
    } else {
        call(f_00331DF0, 0x2E8410, 0x41F9B8 /* "efx: this model doesn't support '%s'" */, b);
        v19 = i32(self);
    }
    int32_t v30 = call_at(i32(i32(v19) + 8), 0x2E8424, v19, b);
    return ret(call_at(i32(i32(v30) + 0x14), 0x2E8438, v30, c));
}
DECOMP_PORT(002E83C0, 0)

// EfxHasSetting
static void decomp_002E8450(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self);
    return ret(call_at(i32(i32(v4) + 8), 0x2E846C, v4));
}
DECOMP_PORT(002E8450, 0)

// EfxHasTable
static void decomp_002E8478(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self);
    int32_t v5 = 0;
    if (v4 != 0) v5 = call_at(i32(i32(v4) + 0x10), 0x2E849C, v4);
    return ret(v5);
}
DECOMP_PORT(002E8478, 0)

// EfxReadExhausts
static void decomp_002E84B0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v23;
    int32_t v7 = 0x41F998 /* "exhaust%d_%d" */;
    int32_t v12 = (c >> 0x14) & 1;
    int32_t v16 = 0;
    int32_t i = 0x14;
    for (;;) {
        if (v12 != 0) {
            v16 = 1;
            break;
        }
        ++i;
        int32_t v20 = c >> (i & 0x1F);
        if (i >= 0x1B) break;
        v12 = v20 & 1;
    }
    i32(self + 0x24) = 0;
    if (v16 == 0) v7 = 0x41F9A8 /* "exhaust%d" */;
    for (;;) {
        int32_t v22 = i32(self + 0x24);
        v23 = v22 < 8;
        if (v23 == 0) break;
        call(f_003A7068, 0x2E8548, frame.sp, v7, v22 + 1, i);
        v23 = call(f_00205A58, 0x2E8564, b, frame.sp, self + i32(self + 0x24) * 4 + 4);
        if (v23 == 0) break;
        i32(self + 0x24) = i32(self + 0x24) + 1;
    }
    return ret(v23);
}
DECOMP_PORT(002E84B0, 0)

// EfxCarRead
static void decomp_002E8588(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    call(f_003A7068, 0x2E85C0, frame.sp, 0x41F988 /* "%s.car/efx.val" */, b, d);
    int32_t v25 = self;
    if (call(f_001326F8, 0x2E85C8, frame.sp) != 0) {
        i32(self) = call(f_00134DD0, 0x2E85D8, frame.sp);
        v25 = self;
    }
    return ret(call(f_002E84B0, 0x2E85EC, v25, c, d));
}
DECOMP_PORT(002E8588, 0)

// EfxCarInit
static void decomp_002E8608(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self) = 0;
    call(f_003A5FD0, 0x2E862C, self + 4, 0, 0x20);
    i32(self + 0x24) = 0;
    return ret(self);
}
DECOMP_PORT(002E8608, 0)

// RandomFloatBetween
static void decomp_002E8648(void) {
    Frame frame(0x20);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r23;
    int32_t v9 = call(f_002E87C0, 0x2E8664);
    int32_t v18 = 0x1FFFF;
    int32_t v19 = v9 & 0x1FFFF;
    Num r20 = (x1 - x0) * 7.629453e-06f;
    if (v19 < 0) {
        v18 = (v9 & 1) | (int32_t)((uint32_t)v19 >> 1);
        Num r27 = to_float(v18);
        r23 = r20 * (r27 + r27);
    } else {
        r23 = r20 * to_float(v19);
    }
    return ret_f(x0 + r23, v18);
}
DECOMP_PORT(002E8648, kDiffFloatRet | kDiffNoResult)

// EfxRandomBetween
static void decomp_002E86D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(self + (int32_t)((uint32_t)call(f_002E87C0, 0x2E86F4) % (uint32_t)(b - self)));
}
DECOMP_PORT(002E86D8, 0)

// EfxRandomBelow
static void decomp_002E8718(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    return ret((int32_t)((uint32_t)call(f_002E87C0, 0x2E872C) % (uint32_t)self));
}
DECOMP_PORT(002E8718, 0)

// EfxRandom
static void decomp_002E8748(void) {
    Frame frame(0x10);
    return ret(call(f_002E87C0, 0x2E8758));
}
DECOMP_PORT(002E8748, 0)

// EfxCarInfo
static void decomp_002E8768(void) {
    const int32_t self = arg(0);
    if (efx_car::is_in_fast_memory() == 0) return ret(efx_lists::cars() + self * 0x120);
    return ret(self * 0x120 + 0x70000000);
}
DECOMP_PORT(002E8768, 0)

// EfxCarCount
static void decomp_002E87A0(void) {
    return ret(efx_car::count());
}
DECOMP_PORT(002E87A0, 0)

// EfxRacerCount
static void decomp_002E87B0(void) {
    return ret(efx_car::racer_count());
}
DECOMP_PORT(002E87B0, 0)

// EfxRandomStep
static void decomp_002E87C0(void) {
    int32_t v12 = (i32(0x3D9438) * 0x12B9B0A1 + 0x1CCE8AC1) & 0x7FFFFFFF;
    i32(0x3D9438) = v12;
    return ret(v12);
}
DECOMP_PORT(002E87C0, 0)
