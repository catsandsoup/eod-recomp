// Jump for Dough and Accuracy Jump, two events that were cut from the menus.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011B960(void), f_0011DBF0(void), f_0011DC10(void), f_0011DC90(void), f_00125388(void), f_0012DC30(void);
void f_0012E870(void), f_00146B00(void), f_00151408(void), f_00151700(void), f_00151758(void), f_00151768(void), f_00151878(void);
void f_00151BA0(void), f_0015BCD0(void), f_00176798(void), f_00179920(void), f_00179A08(void), f_001DA9C8(void), f_00211CB8(void);
void f_00331DF0(void), f_00331E48(void), f_003A3CC8(void), f_003A5FD0(void), f_003A7E80(void);
}

using namespace decomp_lang;

static void decomp_00145B78(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    int32_t v159;
    int32_t v103;
    int32_t v123;
    int32_t v17 = call(f_0012E870, 0x145BB8, 0x158, 0x3F4410 /* "stunt_mstr" */);
    int32_t v21 = i32(setup_fix(self + 0x9D0));
    i32(v17) = 0x3F44D0;
    int32_t v25 = call(f_00125388, 0x145BD4, v21);
    int32_t v28 = i32(v25 + 0x20);
    int32_t v33 = i32(v28);
    f32(v17 + 0x2C) = -1.0f;
    call_at(i32(v33 + 0x3C), 0x145C00, frame.sp, v28, 0x3F4210 /* "stunt_start" */);
    u64(v17 + 0x10) = u64(frame.sp);
    call_at(i32(i32(v28) + 0x34), 0x145C2C, frame.sp + 0x20, v28, 0x3F42C8 /* "jump_start" */);
    f32(frame.sp + 0x30) = f32(frame.sp + 0x20);
    f32(frame.sp + 0x34) = f32(frame.sp + 0x24);
    f32(frame.sp + 0x38) = f32(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    i32(frame.sp + 0x18) = i32(frame.sp + 0x38);
    uint64_t v60 = u64(frame.sp + 0x10);
    int32_t v61 = i32(frame.sp + 0x18);
    u64(v17 + 4) = v60;
    i32(v17 + 0xC) = v61;
    call_at(i32(i32(v28) + 0x3C), 0x145C90, frame.sp, v28, 0x3F42D8 /* "jump_stop" */, v60, v61);
    u64(v17 + 0x18) = u64(frame.sp);
    f32(v17 + 0x20) = 10.0f;
    i32(v17) = 0x3F4430;
    f32(v17 + 0x24) = f32(v17 + 0x18) - f32(v17 + 4);
    i32(v17 + 0x30) = 0;
    f32(v17 + 0x28) = f32(v17 + 0x1C) - f32(v17 + 8);
    i32(v17 + 0x28) = 0;
    Num r85 = f32(v17 + 0x24);
    Num r86 = f32(v17 + 0x28);
    Num r89 = rsqrt(1.0f, r85 * r85 + r86 * r86);
    f32(v17 + 0x24) = r85 * r89;
    f32(v17 + 0x28) = f32(v17 + 0x28) * r89;
    i32(v17 + 0x4C) = 0;
    i32(v17 + 0x48) = 0;
    call(f_00151768, 0x145D34, frame.sp + 0x40, 0x3F4390 /* "dough" */, 0x3F4398 /* "targets" */);
    if (call(f_00151758, 0x145D3C) == 0) {
        int32_t v105 = call(f_00125388, 0x145D58, i32(setup_fix(self + 0x9D0)));
        v103 = i32(v105 + 0x20);
    } else {
        v103 = i32(frame.sp + 0x40);
    }
    call(f_00151700, 0x145D68, frame.sp + 0x40, 2);
    int32_t i = 0;
    i32(v17 + 0x150) = 0;
    for (;;) {
        int32_t v118 = i32(v103);
        for (;;) {
            int32_t v119 = i;
            ++i;
            v123 = call_at(i32(v118 + 0x58), 0x145EA8, v103, v119);
            if (v123 == 0) return ret(v17);
            int32_t v143 = call_at(i32(i32(v123) + 8), 0x145D94, v123);
            if (call(f_003A7E80, 0x145DA4, v143, 0x3F43A0 /* "target" */) != 0) {
                int32_t v152 = i32(v17 + 0x150);
                if (v152 < 0x10) {
                    v159 = i32(v123);
                } else {
                    call(f_00331DF0, 0x145DC8, 0x3F43A8 /* "stunts: too many targets!" */);
                    v152 = i32(v17 + 0x150);
                    v159 = i32(v123);
                }
                int32_t v161 = v152 * 0x10 + v17;
                call_at(i32(v159 + 0x34), 0x145DEC, frame.sp + 0x60, v123, 0x3F43C8 /* "circle" */);
                f32(frame.sp + 0x70) = f32(frame.sp + 0x60);
                f32(frame.sp + 0x74) = f32(frame.sp + 0x64);
                f32(frame.sp + 0x78) = f32(frame.sp + 0x68);
                int32_t v175 = i32(frame.sp + 0x78);
                u64(frame.sp + 0x50) = u64(frame.sp + 0x70);
                i32(frame.sp + 0x58) = v175;
                int32_t v177 = i32(frame.sp + 0x58);
                u64(v161 + 0x50) = u64(frame.sp + 0x50);
                i32(v161 + 0x58) = v177;
                int32_t v182 = call_at(i32(i32(v123) + 0x1C), 0x145E48, v123, 0x3F43D0 /* "value" */, v175);
                int32_t v187 = i32(v123);
                int32_t v190 = i32(v187 + 8);
                i32(v17 + i32(v17 + 0x150) * 0x10 + 0x5C) = v182;
                int32_t v192 = call_at(v190, 0x145E68, v123, v190, v187);
                call(f_00331E48, 0x145E84, 0x3F43D8 /* "target: %s (%d)" */, v192, i32(v17 + i32(v17 + 0x150) * 0x10 + 0x5C));
                i32(v17 + 0x150) = i32(v17 + 0x150) + 1;
                break;
            }
            v118 = i32(v103);
        }
    }
}
DECOMP_PORT(00145B78, 0)

static void decomp_00145EE8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v11 = call(f_0012E870, 0x145F10, 0x5C, 0x3F4420 /* "acc_master" */);
    int32_t v19 = i32(setup_fix(self + 0x9D0));
    i32(v11) = 0x3F4570;
    int32_t v20 = call(f_00125388, 0x145F30, v19);
    int32_t v24 = i32(v20 + 0x20);
    i32(v11 + 0x1C) = call(f_00151BA0, 0x145F40, 0x3F41D0 /* "takeoff_1" */);
    i32(v11 + 0x20) = call(f_00151BA0, 0x145F50, 0x3F41E0 /* "takeoff_2" */);
    i32(v11 + 0x24) = call(f_00151BA0, 0x145F60, 0x3F41F0 /* "legal_landing" */);
    int32_t v41 = call(f_00151BA0, 0x145F70, 0x3F4200 /* "good_landing" */);
    i32(v11 + 0x28) = v41;
    call(f_00151408, 0x145F80, frame.sp, v41);
    call(f_00151408, 0x145F8C, frame.sp + 0x10, i32(v11 + 0x20));
    int32_t v62 = i32(v24);
    Num r64 = f32(frame.sp + 4) - f32(frame.sp + 0x14);
    f32(v11 + 0x14) = f32(frame.sp) - f32(frame.sp + 0x10);
    int32_t v66 = i32(v62 + 0x3C);
    f32(v11 + 0x18) = r64;
    Num r67 = f32(v11 + 0x14);
    Num r70 = rsqrt(1.0f, r67 * r67 + r64 * r64);
    f32(v11 + 0x14) = r67 * r70;
    f32(v11 + 0x18) = f32(v11 + 0x18) * r70;
    call_at(v66, 0x145FF0, frame.sp, v24, 0x3F4210 /* "stunt_start" */, v66);
    u64(v11 + 4) = u64(frame.sp);
    u64(frame.sp + 0x20) = u64(v11 + 0x14);
    call_at(i32(i32(v24) + 0x40), 0x146030, frame.sp, v24, 0x3F4220 /* "stunt_dir" */, frame.sp + 0x20);
    u64(v11 + 0xC) = u64(frame.sp);
    Num r94 = f32(v11 + 0xC);
    Num r96 = f32(v11 + 0x10);
    Num r101 = rsqrt(1.0f, r94 * r94 + r96 * r96);
    int32_t v105 = i32(i32(v24) + 0x28);
    f32(v11 + 0xC) = r94 * r101;
    f32(v11 + 0x10) = f32(v11 + 0x10) * r101;
    Num r111 = call_f_at(v105, 0x14608C, v24, 0x3F4230 /* "time_limit" */, v105, Num(-1.0f));
    f32(v11 + 0x30) = r111;
    i32(v11 + 0x38) = 0;
    i32(v11 + 0x58) = call(f_0015BCD0, 0x1460BC, 0xC, 6, Num(15.0f), Num(r111 * 1.2f), r111);
    return ret(v11);
}
DECOMP_PORT(00145EE8, 0)

static void decomp_001460E0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1460F4, 0x446DD0);
    Num r10 = f32(0x3F0FF4);
    f32(0x446DC4) = r10;
    i32(0x446DA8) = 0x7F000000;
    f32(0x446DC8) = r10;
    i32(0x446DB4) = 0x7B;
    i32(0x446DB0) = 0;
    i32(0x446DC0) = 0;
    i32(0x446DB8) = 0;
    i32(0x446DBC) = 0;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(001460E0, kDiffFloatRet)

static void decomp_00146148(void) {
    Frame frame(0x20);
    int32_t v31 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = i32(self + 0x150);
    int32_t i = 0;
    if (v5 > 0) {
        Num r8 = f32(b + 4);
        Num r10 = f32(b);
        int32_t v11 = i * 0x10;
        for (;;) {
            int32_t v14 = v11 + self;
            Num r17 = f32(self + v11 + 0x58);
            Num r21 = r8 - f32(v14 + 0x54);
            Num r22 = r10 - f32(v14 + 0x50);
            f32(frame.sp + 4) = r21;
            f32(frame.sp) = r22;
            if (r22 * r22 + r21 * r21 + 3.0f < r17 * r17) {
                i32(self + 0x154) = i;
                v31 = call(f_00331E48, 0x1461D4, 0x3F4400 /* "HIT TARGET %d!" */, i32(self + v11 + 0x5C), i, self, self + 0x58, v5);
                break;
            }
            ++i;
            v31 = i < v5;
            v11 = i * 0x10;
            if (v31 == 0) break;
        }
    }
    return ret(v31);
}
DECOMP_PORT(00146148, 0)

static void decomp_001461F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0x154);
    if (v7 < 0) return ret(v7);
    Num r12 = call_f(f_0011DC10, 0x146220, 0);
    Num r17 = call_f(f_0011DC90, 0x14622C, 0);
    return tail(frame, f_0011B960, -1, 0x14, 0x3F43E8 /* "Target: %d Points!" */, i32(self + i32(self + 0x154) * 0x10 + 0x5C), Num(2.0f), r12, Num(r17 - 100.0f));
}
DECOMP_PORT(001461F8, 0)

static void decomp_00146290(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t slot = call(f_00179920, 0x1462A8, 0);
    int32_t car = call(f_00179A08, 0x1462B0, slot);
    Num r14 = f32(car + 0x58);
    i32(self + 0x30) = car;
    f32(frame.sp + 0x10) = r14;
    Num r17 = f32(car + 0x60);
    f32(frame.sp + 0x14) = r17;
    u64(frame.sp) = u64(frame.sp + 0x10);
    uint64_t v19 = u64(frame.sp);
    u64(self + 0x38) = v19;
    i32(self + 0x154) = -1;
    i32(self + 0x34) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x48) = 0;
    return ret_f(r17, v19);
}
DECOMP_PORT(00146290, kDiffFloatRet)

static void decomp_00146310(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00146B00, self, b);
}
DECOMP_PORT(00146310, 0)

static void decomp_00146318(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00146318, 0)

static void decomp_00146320(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00146320, 0)

static void decomp_00146328(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    int32_t v9 = call(f_003A5FD0, 0x146348, b, 0, 0x620);
    i32(b + 0x10) = 0;
    i32(b + 4) = 1;
    i8(b + 8) = 0;
    i32(b) = 1;
    return ret(v9);
}
DECOMP_PORT(00146328, 0)

static void decomp_00146370(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x146398, b, 0, 0x50);
    Num r15 = f32(self + 0x10);
    Num r17 = f32(self + 0x14);
    i32(b + 0x48) = 0;
    i32(b + 0x44) = 2;
    f32(frame.sp + 0x24) = r15;
    f32(frame.sp + 0x2C) = r17;
    i32(frame.sp + 0x28) = 0;
    call(f_00211CB8, 0x1463C0, frame.sp + 0x24);
    Num r28 = f32(self + 0x28);
    f32(frame.sp + 0x18) = f32(self + 0x24);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + 0.8f;
    f32(frame.sp + 0x20) = r28;
    f32(frame.sp + 0x34) = 1.0f;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x38) = 0;
    u64(frame.sp + 0xC) = u64(frame.sp + 0x30);
    i32(frame.sp + 0x14) = i32(frame.sp + 0x38);
    Num r35 = f32(frame.sp + 0x10);
    Num r36 = f32(frame.sp + 0x20);
    Num r37 = f32(frame.sp + 0x14);
    Num r38 = f32(frame.sp + 0x1C);
    Num r41 = f32(frame.sp + 0x18);
    Num r42 = f32(frame.sp + 0xC);
    f32(frame.sp) = r35 * r36 - r37 * r38;
    f32(frame.sp + 4) = r37 * r41 - r42 * r36;
    f32(frame.sp + 8) = r42 * r38 - r35 * r41;
    Num r47 = f32(frame.sp);
    Num r49 = f32(frame.sp + 4);
    Num r50 = f32(frame.sp + 8);
    Num r52 = r41 * r49 - r38 * r47;
    Num r54 = r36 * r47 - r41 * r50;
    Num r59 = r38 * r50 - r36 * r49;
    Num r65 = rsqrt(1.0f, r47 * r47 + r49 * r49 + r50 * r50);
    Num r66 = rsqrt(1.0f, r59 * r59 + r54 * r54 + r52 * r52);
    Num r67 = r47 * r65;
    Num r68 = r52 * r66;
    Num r70 = r50 * r65;
    Num r72 = r49 * r65;
    f32(frame.sp) = r67;
    Num r73 = r59 * r66;
    f32(frame.sp + 0x14) = r68;
    Num r74 = r54 * r66;
    Num r76 = r70 * r73 - r67 * r68;
    Num r78 = r72 * r68 - r70 * r74;
    Num r80 = r67 * r74 - r72 * r73;
    f32(frame.sp + 8) = r70;
    f32(frame.sp + 4) = r72;
    f32(frame.sp + 0xC) = r73;
    f32(frame.sp + 0x10) = r74;
    f32(frame.sp + 0x18) = r78;
    f32(frame.sp + 0x1C) = r76;
    f32(frame.sp + 0x20) = r80;
    f32(frame.sp + 0x40) = r67;
    f32(frame.sp + 0x44) = r72;
    f32(frame.sp + 0x48) = r70;
    f32(frame.sp + 0x50) = r73;
    f32(frame.sp + 0x54) = r74;
    f32(frame.sp + 0x58) = r68;
    f32(frame.sp + 0x60) = r78;
    f32(frame.sp + 0x64) = r76;
    f32(frame.sp + 0x68) = r80;
    uint64_t v82 = u64(frame.sp + 8);
    uint64_t v83 = u64(frame.sp + 0x10);
    uint64_t v84 = u64(frame.sp + 0x18);
    u64(b) = u64(frame.sp);
    u64(b + 8) = v82;
    u64(b + 0x10) = v83;
    u64(b + 0x18) = v84;
    uint64_t v86 = u64(frame.sp + 0x28);
    u64(b + 0x20) = u64(frame.sp + 0x20);
    u64(b + 0x28) = v86;
    return ret_f(r78, 1);
}
DECOMP_PORT(00146370, kDiffFloatRet)

static void decomp_00146598(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v58;
    int32_t v12 = i32(self + 0x34);
    if (v12 != 3) {
        v58 = 4;
        if (v12 == 4) {
            Num r114 = call_f(f_0011DC10, 0x146714, 0);
            Num r119 = call_f(f_0011DC90, 0x146720, 0);
            return tail(frame, f_0011B960, -1, 0x14, 0x3F4380 /* "Out of time!" */, Num(2.0f), r114, Num(r119 - 100.0f));
        }
    } else {
        Num r19 = call_f(f_0011DC10, 0x1465E0, 0);
        Num r26 = call_f(f_0011DC90, 0x1465F4, 0);
        uint64_t v34 = call_wide(f_003A3CC8, 0x146614, Num(f32(self + 0x48) * 3.2786884f));
        call(f_0011B960, 0x146638, -1, 0x14, 0x3F4360 /* "Jump: %1.1f'" */, v34, Num(2.0f), r19, Num(r26 - 100.0f));
        Num r52 = f32(self + 0x4C);
        if (!(abs(r52) <= 1.1920929e-07f)) {
            if (!(abs(r52 - f32(self + 0x48)) <= 1.1920929e-07f)) {
                Num r71 = call_f(f_0011DC10, 0x146694, 0);
                Num r76 = call_f(f_0011DC90, 0x1466A0, 0);
                uint64_t v84 = call_wide(f_003A3CC8, 0x1466C0, Num(f32(self + 0x4C) * 3.2786884f));
                return tail(frame, f_0011B960, -256, 0x14, 0x3F4370 /* "Best: %1.1f'" */, v84, Num(2.0f), r71, Num(r76 - 126.0f));
            }
            v58 = 1;
        } else {
            v58 = 1;
        }
    }
    return ret(v58);
}
DECOMP_PORT(00146598, 0)

static void decomp_00146790(void) {
    const int32_t self = arg(0);
    int32_t v4 = 0;
    if ((uint32_t)(i32(self + 0x34) - 3) < (uint32_t)2 && 2.0f < f32(self + 0x40)) v4 = 1;
    return ret(v4);
}
DECOMP_PORT(00146790, 0)

static void decomp_001467D0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x28), 0x1467E8, self) ^ 1);
}
DECOMP_PORT(001467D0, 0)

static void decomp_001467F8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t slot = call(f_00179920, 0x146810, 0);
    int32_t car = call(f_00179A08, 0x146818, slot);
    Num r14 = f32(car + 0x58);
    i32(self + 0x30) = car;
    f32(frame.sp + 0x10) = r14;
    Num r16 = f32(car + 0x60);
    f32(frame.sp + 0x14) = r16;
    u64(frame.sp) = u64(frame.sp + 0x10);
    uint64_t v18 = u64(frame.sp);
    u64(self + 0x38) = v18;
    i32(self + 0x48) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x44) = 0;
    return ret_f(r16, v18);
}
DECOMP_PORT(001467F8, kDiffFloatRet)

static void decomp_00146870(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v12;
    Num r15;
    Num r16;
    Num r17;
    int32_t v18;
    Num r20;
    uint64_t v21;
    Num r24;
    Num r25;
    Num r27;
    Num r30;
    Num r32;
    Num r33;
    Num r38;
    Num r40;
    Num r43;
    int32_t v58;
    uint64_t v90;
    Num r109;
    int32_t v111;
    int32_t v112;
    v12 = i32(self + 0x30);
    r15 = f32(self + 4);
    r16 = f32(self + 0x40) + 0.016683351f;
    r17 = f32(self + 0x24);
    v18 = i32(self + 0x34);
    f32(frame.sp + 0x10) = f32(v12 + 0x58);
    r20 = f32(self + 0x44);
    f32(frame.sp + 0x14) = f32(v12 + 0x60);
    v21 = u64(frame.sp + 0x10);
    u64(frame.sp) = v21;
    r24 = f32(frame.sp + 4);
    r25 = f32(frame.sp) - r15;
    f32(frame.sp + 0x10) = r25;
    r27 = r24 - f32(self + 8);
    f32(frame.sp + 0x14) = r27;
    r30 = r25 * r17 + r27 * f32(self + 0x28);
    f32(self + 0x44) = r20 + 0.016683351f;
    f32(self + 0x40) = r16;
    if (v18 != 0) {
        if (v18 != 1) {
            if (v18 != 2 || !(1.0f < r16) || i32(v12 + 0x1BB8) == 0) goto L146A84;
            f32(self + 0x48) = r30;
            f32(self + 0x4C) = max(f32(self + 0x4C), r30);
            call(f_00331E48, 0x146A48, 0x3F4320 /* "stunts: landed!" */, self + 0x24, v21);
            v90 = call_wide(f_003A3CC8, 0x146A58, Num(f32(self + 0x48)));
            call(f_00331E48, 0x146A64, 0x3F4330 /* "JUMP DIST: %1.1f meters" */, v90);
            i32(self + 0x34) = 3;
            call_at(i32(i32(self) + 0x9C), 0x146A80, self, frame.sp);
        } else {
            if (i32(v12 + 0x1BB8) == 0) {
                call(f_00331E48, 0x1469C4, 0x3F42F8 /* "stunt: jumping!" */, self + 0x24, v21);
                v58 = 2;
                goto L1469C8;
            }
            if (!(1.0f < r16)) goto L146A84;
            call(f_00331E48, 0x1469F8, 0x3F4308 /* "stunt: jump timed out" */, self + 0x24, v21);
            i32(self + 0x34) = 0;
        }
        i32(self + 0x40) = 0;
        goto L146A84;
    }
    r32 = f32(self + 0x3C);
    r33 = f32(self + 0x38) - r15;
    f32(frame.sp + 0x10) = r33;
    r38 = r32 - f32(self + 8);
    f32(frame.sp + 0x14) = r38;
    r40 = f32(self + 0x28);
    r43 = r24 - f32(self + 8);
    f32(frame.sp + 0x10) = r25;
    f32(frame.sp + 0x14) = r43;
    if (!(r33 * r17 + r38 * r40 < 0.01f) || !(-0.01f < r30) || !(r25 * r25 + r43 * r43 < f32(self + 0x20))) goto L146A84;
    call(f_00331E48, 0x14699C, 0x3F42E8 /* "stunt: crossed!" */, self + 0x24, v21);
    v58 = 1;
L1469C8:
    i32(self + 0x40) = 0;
    i32(self + 0x34) = v58;
L146A84:
    u64(self + 0x38) = u64(frame.sp);
    r109 = f32(self + 0x2C);
    v111 = 3;
    if (0.0f < r109) {
        v112 = i32(self + 0x34);
        if (v112 != v111 && v112 != 4 && r109 < f32(self + 0x44)) {
            v111 = call(f_00331E48, 0x146AE0, 0x3F4348 /* "stunts: event timed out" */);
            i32(self + 0x34) = 4;
        }
    }
    return ret(v111);
}
DECOMP_PORT(00146870, 0)

static void decomp_00146AF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00146AF8, 0)

static void decomp_00146B00(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001DA9C8, self, b);
}
DECOMP_PORT(00146B00, 0)

static void decomp_00146B08(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    int32_t v4 = i32(self + 0x58);
    return ret(call_at(i32(i32(v4) + 0x40), 0x146B24, v4, c & 0xFFFF, c));
}
DECOMP_PORT(00146B08, 0)

static void decomp_00146B30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00146B30, 0)

static void decomp_00146B38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00146B38, 0)

static void decomp_00146B40(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    int32_t v9 = call(f_003A5FD0, 0x146B60, b, 0, 0x620);
    i32(b + 0x10) = 0;
    i32(b + 4) = 1;
    i8(b + 8) = 0;
    i32(b) = 1;
    return ret(v9);
}
DECOMP_PORT(00146B40, 0)

static void decomp_00146B88(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x146BB0, b, 0, 0x50);
    Num r15 = f32(self + 4);
    Num r17 = f32(self + 8);
    i32(b + 0x48) = 0;
    i32(b + 0x44) = 2;
    f32(frame.sp + 0x24) = r15;
    f32(frame.sp + 0x2C) = r17;
    i32(frame.sp + 0x28) = 0;
    call(f_00211CB8, 0x146BD8, frame.sp + 0x24);
    Num r28 = f32(self + 0x10);
    f32(frame.sp + 0x18) = f32(self + 0xC);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + 0.8f;
    f32(frame.sp + 0x20) = r28;
    f32(frame.sp + 0x34) = 1.0f;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x38) = 0;
    u64(frame.sp + 0xC) = u64(frame.sp + 0x30);
    i32(frame.sp + 0x14) = i32(frame.sp + 0x38);
    Num r35 = f32(frame.sp + 0x10);
    Num r36 = f32(frame.sp + 0x20);
    Num r37 = f32(frame.sp + 0x14);
    Num r38 = f32(frame.sp + 0x1C);
    Num r41 = f32(frame.sp + 0x18);
    Num r42 = f32(frame.sp + 0xC);
    f32(frame.sp) = r35 * r36 - r37 * r38;
    f32(frame.sp + 4) = r37 * r41 - r42 * r36;
    f32(frame.sp + 8) = r42 * r38 - r35 * r41;
    Num r47 = f32(frame.sp);
    Num r49 = f32(frame.sp + 4);
    Num r50 = f32(frame.sp + 8);
    Num r52 = r41 * r49 - r38 * r47;
    Num r54 = r36 * r47 - r41 * r50;
    Num r59 = r38 * r50 - r36 * r49;
    Num r65 = rsqrt(1.0f, r47 * r47 + r49 * r49 + r50 * r50);
    Num r66 = rsqrt(1.0f, r59 * r59 + r54 * r54 + r52 * r52);
    Num r67 = r47 * r65;
    Num r68 = r52 * r66;
    Num r70 = r50 * r65;
    Num r72 = r49 * r65;
    f32(frame.sp) = r67;
    Num r73 = r59 * r66;
    f32(frame.sp + 0x14) = r68;
    Num r74 = r54 * r66;
    Num r76 = r70 * r73 - r67 * r68;
    Num r78 = r72 * r68 - r70 * r74;
    Num r80 = r67 * r74 - r72 * r73;
    f32(frame.sp + 8) = r70;
    f32(frame.sp + 4) = r72;
    f32(frame.sp + 0xC) = r73;
    f32(frame.sp + 0x10) = r74;
    f32(frame.sp + 0x18) = r78;
    f32(frame.sp + 0x1C) = r76;
    f32(frame.sp + 0x20) = r80;
    f32(frame.sp + 0x40) = r67;
    f32(frame.sp + 0x44) = r72;
    f32(frame.sp + 0x48) = r70;
    f32(frame.sp + 0x50) = r73;
    f32(frame.sp + 0x54) = r74;
    f32(frame.sp + 0x58) = r68;
    f32(frame.sp + 0x60) = r78;
    f32(frame.sp + 0x64) = r76;
    f32(frame.sp + 0x68) = r80;
    uint64_t v82 = u64(frame.sp + 8);
    uint64_t v83 = u64(frame.sp + 0x10);
    uint64_t v84 = u64(frame.sp + 0x18);
    u64(b) = u64(frame.sp);
    u64(b + 8) = v82;
    u64(b + 0x10) = v83;
    u64(b + 0x18) = v84;
    uint64_t v86 = u64(frame.sp + 0x28);
    u64(b + 0x20) = u64(frame.sp + 0x20);
    u64(b + 0x28) = v86;
    return ret_f(r78, 1);
}
DECOMP_PORT(00146B88, kDiffFloatRet)

static void decomp_00146DB0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = i32(self + 0x58);
    int32_t v16 = call_at(i32(i32(v10) + 0x14), 0x146DE4, v10, b);
    if (v16 != 0) {
        int32_t v20 = i32(self + 0x58);
        v16 = call_at(i32(i32(v20) + 0x1C), 0x146E00, v20);
        if (v16 == 0) {
            int32_t v27 = i32(self + 0x3C);
            if (v27 == 8) v27 = i32(self + 0x40);
            int32_t v31 = v27 < 0xA;
            if (v27 == 9) {
                Num r151 = call_f(f_0011DC10, 0x146ECC, 0);
                Num r156 = call_f(f_0011DC90, 0x146ED8, 0);
                uint64_t v165 = call_wide(f_003A3CC8, 0x146EFC, Num(f32(self + 0x54) + f32(self + 0x34)));
                call(f_0011B960, 0x146F24, -256, 0x14, 0x3F4270 /* "Your Time: %.2f" */, v165, Num(2.0f), r151, Num(r156 - 100.0f));
                Num r187 = call_f(f_0011DC10, 0x146F2C, 0);
                Num r192 = call_f(f_0011DC90, 0x146F38, 0);
                uint64_t v199 = call_wide(f_003A3CC8, 0x146F54, Num(f32(self + 0x54)));
                call(f_0011B960, 0x146F78, -1, 0x14, 0x3F4280 /* "time taken: %.2f" */, v199, Num(1.0f), r187, Num(r192 - 130.0f));
                Num r220 = call_f(f_0011DC10, 0x146F80, 0);
                Num r225 = call_f(f_0011DC90, 0x146F8C, 0);
                uint64_t v232 = call_wide(f_003A3CC8, 0x146FA8, Num(f32(self + 0x34)));
                return tail(frame, f_0011B960, (int32_t)0xFFD6003Cu, 0x14, 0x3F4298 /* "time bonus: %.2f" */, v232, Num(1.0f), r220, Num(r225 - 150.0f));
            }
            int32_t v33 = v27 < 2;
            if (v31 == 0) {
                if (v27 == 0xA) {
                    Num r114 = call_f(f_0011DC10, 0x146FF0, 0);
                    Num r119 = call_f(f_0011DC90, 0x146FFC, 0);
                    return tail(frame, f_0011B960, -1, 0x14, 0x3F42B0 /* "Out of Time!" */, Num(2.0f), r114, Num(r119 - 100.0f));
                }
            } else if (v33 != 0 && v27 >= 0) {
                Num r37 = call_f(f_0011DC10, 0x146E44, b);
                Num r42 = call_f(f_0011DBF0, 0x146E50, b);
                return tail(frame, f_0011B960, -256, 0x14, 0x3F4268, 3 - to_int(f32(self + 0x4C)), Num(2.0f), r37, r42);
            }
            Num r75 = call_f(f_0011DC10, 0x147050, b);
            Num r80 = call_f(f_0011DC90, 0x14705C, b);
            uint64_t v85 = call_wide(f_003A3CC8, 0x147070, Num(f32(self + 0x54)));
            return tail(frame, f_0011B960, -256, 0xC, 0x3F42C0 /* "%.2f" */, v85, Num(2.0f), r75, r80);
        }
    }
    return ret(v16);
}
DECOMP_PORT(00146DB0, 0)

static void decomp_001470D0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x3C) == 0xB);
}
DECOMP_PORT(001470D0, 0)

static void decomp_001470E0(void) {
    const int32_t self = arg(0);
    return ret((uint32_t)(i32(self + 0x3C) - 3) < (uint32_t)4);
}
DECOMP_PORT(001470E0, 0)

static void decomp_001470F0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v27;
    int32_t slot = call(f_00179920, 0x147108, 0);
    int32_t car = call(f_00179A08, 0x147110, slot);
    Num r14 = f32(car + 0x58);
    i32(self + 0x38) = car;
    f32(frame.sp + 0x10) = r14;
    f32(frame.sp + 0x14) = f32(car + 0x60);
    u64(frame.sp) = u64(frame.sp + 0x10);
    u64(self + 0x44) = u64(frame.sp);
    i32(self + 0x3C) = 0;
    i32(self + 0x4C) = 0;
    i32(self + 0x50) = 0;
    i32(self + 0x54) = 0;
    i32(self + 0x34) = 0;
    f32(self + 0x2C) = -1.0f;
    int32_t mode_state = call(f_00176798, 0x147168);
    int32_t v23 = i32(self + 0x58);
    if (mode_state != 0) {
        v27 = call_at(i32(i32(v23) + 0x10), 0x147198, v23);
    } else {
        v27 = call_at(i32(i32(v23) + 0xC), 0x147180, v23);
    }
    return ret(v27);
}
DECOMP_PORT(001470F0, 0)

static void decomp_001471A8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v6;
    int32_t v135;
    int32_t v10;
    int32_t v13;
    int32_t v142;
    int32_t v17;
    int32_t v83;
    Num r86;
    Num r88;
    int32_t v89;
    int32_t v27;
    int32_t v28;
    int32_t v33;
    int32_t v53;
    int32_t v124;
    int32_t v62;
    Num r63;
    v6 = i32(self + 0x58);
    v10 = call_at(i32(i32(v6) + 0x14), 0x1471CC, v6);
    v13 = i32(self + 0x58);
    if (v10 != 0) {
        if (call_at(i32(i32(v13) + 0x1C), 0x1471FC, v13) != 0) {
            v135 = i32(self + 0x58);
            call_at(i32(i32(v135) + 0x24), 0x1474D4, v135);
            v142 = i32(self + 0x58);
            v17 = 0xB;
            if (call_at(i32(i32(v142) + 0x18), 0x1474E8, v142) != 0) i32(self + 0x3C) = v17;
        } else {
            v27 = i32(self + 0x38);
            v28 = i32(self + 0x3C);
            f32(frame.sp + 0x10) = f32(v27 + 0x58);
            f32(frame.sp + 0x14) = f32(v27 + 0x60);
            u64(frame.sp) = u64(frame.sp + 0x10);
            v33 = v28;
            if (v28 >= 2) {
                if (v28 >= 7) {
                    f32(self + 0x50) = f32(self + 0x50) + 0.016683351f;
                } else {
                    f32(self + 0x54) = f32(self + 0x54) + 0.016683351f;
                }
            } else {
                f32(self + 0x4C) = f32(self + 0x4C) + 0.016683351f;
            }
            if ((uint32_t)v33 < (uint32_t)0xB) {
                v53 = v28;
                if (v53 == 0) {
                    i32(self + 0x4C) = 0;
                    i32(self + 0x3C) = 1;
                    v28 = 1;
                    goto L147454;
                }
                if (v53 == 1) {
                    if (!(3.0f < f32(self + 0x4C))) goto L147454;
                    i32(self + 0x54) = 0;
                    i32(self + 0x3C) = 3;
                    v28 = 3;
                    goto L147454;
                }
                if (v53 == 3) {
                    if (call(f_00151878, 0x147310, i32(self + 0x1C), Num(f32(frame.sp)), Num(f32(frame.sp + 4))) == 0) goto L147450;
                    v28 = 4;
                    i32(self + 0x3C) = 4;
                    goto L147454;
                }
                if (v53 == 4) {
                    if (call(f_00151878, 0x147334, i32(self + 0x20), Num(f32(frame.sp)), Num(f32(frame.sp + 4))) != 0) {
                        v28 = 5;
                        i32(self + 0x3C) = 5;
                        goto L147454;
                    }
                    r86 = f32(frame.sp);
                    r88 = f32(frame.sp + 4);
                    v89 = i32(self + 0x1C);
                } else {
                    if (v53 != 5) {
                        if (v53 != 6) {
                            if (v53 != 8) {
                                if (v53 != 9 && v53 != 0xA) goto L147440;
                                goto L147454;
                            }
                            if (!(1.0f < f32(self + 0x50))) {
                                r63 = f32(self + 0x30);
                                goto L147458;
                            }
                            v62 = i32(self + 0x40);
                            v28 = v62;
                            i32(self + 0x3C) = v62;
                            goto L147454;
                        }
                        if (i32(v27 + 0x1BB8) < 3) {
                            r63 = f32(self + 0x30);
                            goto L147458;
                        }
                        if (call(f_00151878, 0x1473BC, i32(self + 0x28), Num(f32(frame.sp)), Num(f32(frame.sp + 4))) == 0) {
                            v83 = 9;
                            if (call(f_00151878, 0x1473E8, i32(self + 0x24), Num(f32(frame.sp)), Num(f32(frame.sp + 4))) == 0) v83 = 3;
                            i32(self + 0x3C) = v83;
                        } else {
                            i32(self + 0x3C) = 9;
                            f32(self + 0x34) = -2.0f;
                        }
                        v28 = i32(self + 0x3C);
                        if (v28 == 9) {
                            i32(self + 0x50) = 0;
                            goto L147454;
                        }
                        r63 = f32(self + 0x30);
                        goto L147458;
                    }
                    r86 = f32(frame.sp);
                    if (i32(v27 + 0x1BB8) == 0) {
                        v28 = 6;
                        i32(self + 0x3C) = 6;
                        goto L147454;
                    }
                    r88 = f32(frame.sp + 4);
                    v89 = i32(self + 0x20);
                }
                if (call(f_00151878, 0x147384, v89, r86, r88) != 0) {
                    v28 = i32(self + 0x3C);
                    goto L147454;
                }
                v28 = 3;
                i32(self + 0x3C) = 3;
                goto L147454;
            }
L147440:
            call(f_00331DF0, 0x147450, 0x3F4240 /* "AccuracyJumpEventMaster: BAD STATE %d!" */, i32(self + 0x3C), v27);
L147450:
            v28 = i32(self + 0x3C);
L147454:
            r63 = f32(self + 0x30);
L147458:
            v124 = v28 - 9;
            if (0.0f < r63) {
                if (r63 < f32(self + 0x54) && v28 < 7) {
                    i32(self + 0x40) = 0xA;
                    v28 = 8;
                    i32(self + 0x3C) = 8;
                    f32(self + 0x50) = 0.0f;
                }
                v124 = v28 - 9;
            }
            v17 = (uint32_t)v124 < (uint32_t)2;
            if (v17 != 0) f32(self + 0x2C) = f32(self + 0x54) + f32(self + 0x34);
        }
    } else {
        v17 = call_at(i32(i32(v13) + 0x24), 0x1471E4, v13);
    }
    return ret(v17);
}
DECOMP_PORT(001471A8, 0)

static void decomp_00147508(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    call_at(i32(i32(self) + 0x40), 0x147520, self);
    return ret(1);
}
DECOMP_PORT(00147508, 0)

static void decomp_00147530(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x58);
    call_at(i32(i32(v6) + 0x28), 0x147554, v6);
    int32_t v13 = i32(self + 0x58);
    return ret(call_at(i32(i32(v13) + 0x18), 0x147568, v13) ^ 1);
}
DECOMP_PORT(00147530, 0)

static void decomp_00147580(void) {
    return ret(1);
}
DECOMP_PORT(00147580, 0)

static void decomp_00147588(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x58);
    call_at(i32(i32(v6) + 0x28), 0x1475AC, v6);
    int32_t v13 = i32(self + 0x58);
    return ret(call_at(i32(i32(v13) + 0x14), 0x1475C0, v13) ^ 1);
}
DECOMP_PORT(00147588, 0)

static void decomp_001475D8(void) {
    return ret(1);
}
DECOMP_PORT(001475D8, 0)

static void decomp_001475E0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    call_at(i32(i32(self) + 0x40), 0x1475F8, self);
    return ret(1);
}
DECOMP_PORT(001475E0, 0)

static void decomp_00147608(void) {
    // reads register 2 on entry: v2
    return ret_f(3.0f);
}
DECOMP_PORT(00147608, kDiffFloatRet)

static void decomp_00147618(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x58);
    int32_t v6 = i32(v4);
    return ret(call_at(i32(v6 + 0x20), 0x147638, v4, v6, Num(f32(self + 0x2C))));
}
DECOMP_PORT(00147618, 0)

static void decomp_00147648(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v35;
    i32(self) = 0x3F4570;
    call(f_0012DC30, 0x147674, i32(self + 0x1C));
    call(f_0012DC30, 0x14767C, i32(self + 0x20));
    call(f_0012DC30, 0x147684, i32(self + 0x24));
    call(f_0012DC30, 0x14768C, i32(self + 0x28));
    int32_t v27 = i32(self + 0x58);
    if (v27 == 0) {
        v35 = self;
    } else {
        call_at(i32(i32(v27) + 8), 0x1476A8, v27, 3);
        v35 = self;
    }
    return tail(frame, f_001DA9C8, v35, b);
}
DECOMP_PORT(00147648, 0)
