// Drones: things that travel along a path on a track.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_0012F3C8(void), f_0012F4F0(void), f_00133568(void), f_00134D60(void);
void f_00134DD0(void), f_002114B0(void), f_00223D00(void), f_00224E20(void), f_00230E20(void), f_00230E78(void), f_00231348(void);
void f_002313A0(void), f_00231420(void), f_00231580(void), f_00231738(void), f_002319D8(void), f_002322C0(void), f_00232678(void);
void f_002327E0(void), f_00232960(void), f_00232AE0(void), f_00232C90(void), f_00232FB0(void), f_002330E8(void), f_00233200(void);
void f_002332B8(void), f_00233400(void), f_00233458(void), f_002334A8(void), f_002336C0(void), f_00233830(void), f_002339C0(void);
void f_00233B30(void), f_00327968(void), f_0032A4C8(void), f_00331DF0(void), f_0034BF78(void), f_0034CC98(void), f_0034F570(void);
void f_00359280(void), f_0039BB28(void), f_0039BD68(void), f_003A5FD0(void), f_003A72D8(void), f_003A7C70(void);
}

using namespace decomp_lang;

static void decomp_00230E20(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x40);
    if (v7 != 0) call(f_0032A4C8, 0x230E48, v7);
    int32_t v13 = b & 1;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00230E20, kDiffNoResult)

static void decomp_00230E78(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v132;
    int32_t v77;
    int32_t v10 = i32(self + 0x3C);
    int32_t v11 = i32(self + 4);
    Num r13 = f32(self + 0x30);
    int32_t v15 = v11 + 0x20;
    int32_t v16 = v11 + v10 * 0x20 + 0x10;
    int32_t v17 = v15 + v10 * 0x20 + 0x10;
    Num r20 = f32(v17) - f32(v16);
    f32(frame.sp) = r20;
    Num r23 = f32(v17 + 4) - f32(v16 + 4);
    f32(frame.sp + 4) = r23;
    Num r26 = f32(v17 + 8) - f32(v16 + 8);
    Num r30 = rsqrt(1.0f, r20 * r20 + r23 * r23 + r26 * r26);
    f32(frame.sp + 8) = r26;
    Num r32 = r13 - f32(v16);
    f32(frame.sp + 0x10) = r32;
    Num r35 = f32(self + 0x34) - f32(v16 + 4);
    f32(frame.sp + 0x14) = r35;
    Num r38 = f32(self + 0x38) - f32(v16 + 8);
    f32(frame.sp + 0x18) = r38;
    Num r43 = f32(v16 + 0x18);
    Num r51 = x0 * (r43 + (f32(v16 + 0x1C) - r43) * (sqrt(r32 * r32 + r35 * r35 + r38 * r38) * r30)) * r30;
    Num r55 = r13 + r20 * r51;
    f32(frame.sp + 0x10) = r55;
    Num r57 = f32(self + 0x34) + r23 * r51;
    f32(frame.sp + 0x14) = r57;
    Num r59 = f32(self + 0x38) + r26 * r51;
    f32(frame.sp + 0x18) = r59;
    Num r61 = f32(v17) - r55;
    f32(frame.sp + 0x20) = r61;
    Num r63 = f32(v17 + 4) - r57;
    f32(frame.sp + 0x24) = r63;
    Num r65 = f32(v17 + 8) - r59;
    f32(frame.sp + 0x28) = r65;
    if (!(r20 * r61 + r23 * r63 + r26 * r65 <= 0.0f)) {
        int32_t v117 = i32(frame.sp + 0x18);
        u64(self + 0x30) = u64(frame.sp + 0x10);
        i32(self + 0x38) = v117;
        v11 = i32(self + 4);
    } else {
        i32(self + 0x3C) = v10 + 1;
        if (v10 + 1 >= i32(v11 + 0x310) - 1) {
            v77 = call(f_002327E0, 0x230FE0, self);
            int32_t v80 = i32(self + 0x40);
            i32(self + 4) = 0;
            if (v80 == 0) return ret(v77);
            v77 = call_at(i32(i32(v80) + 0x20), 0x230FFC, v80, 0);
            return ret(v77);
        }
        v16 = v17;
        v17 = v15 + v10 * 0x20 + 0x30;
        Num r95 = f32(v17) - f32(v16);
        f32(frame.sp) = r95;
        Num r98 = f32(v17 + 4) - f32(v16 + 4);
        f32(frame.sp + 4) = r98;
        Num r101 = f32(v17 + 8) - f32(v16 + 8);
        r30 = rsqrt(1.0f, r95 * r95 + r98 * r98 + r101 * r101);
        f32(frame.sp + 8) = r101;
        Num r106 = sqrt(r61 * r61 + r63 * r63 + r65 * r65) * r30;
        f32(self + 0x30) = f32(v16) + r95 * r106;
        f32(self + 0x34) = f32(v16 + 4) + r98 * r106;
        f32(self + 0x38) = f32(v16 + 8) + f32(frame.sp + 8) * r106;
    }
    int32_t v118 = i32(self + 0x3C);
    if (v118 + 2 >= i32(v11 + 0x310)) {
        v132 = self + 0x24;
        Num r198 = f32(frame.sp + 4);
        Num r199 = f32(frame.sp) * r30;
        int32_t v201 = i32(v16 + 0x14);
        u64(self + 0xC) = u64(v16 + 0xC);
        i32(self + 0x14) = v201;
        f32(self + 0x24) = r199;
        f32(v132 + 4) = r198 * r30;
        f32(v132 + 8) = f32(frame.sp + 8) * r30;
    } else {
        int32_t v125 = v118 * 0x20 + v11;
        Num r126 = f32(self + 0x30);
        Num r131 = f32(frame.sp);
        v132 = self + 0x24;
        Num r133 = f32(v125 + 0x50) - f32(v17);
        Num r134 = f32(frame.sp + 4);
        Num r135 = f32(frame.sp + 8);
        f32(frame.sp + 0x30) = r133;
        Num r141 = f32(v125 + 0x54) - f32(v17 + 4);
        f32(frame.sp + 0x34) = r141;
        Num r145 = f32(v125 + 0x58) - f32(v17 + 8);
        f32(frame.sp + 0x38) = r145;
        Num r148 = r126 - f32(v16);
        f32(frame.sp + 0x40) = r148;
        Num r151 = f32(self + 0x34) - f32(v16 + 4);
        f32(frame.sp + 0x44) = r151;
        Num r154 = f32(self + 0x38) - f32(v16 + 8);
        f32(frame.sp + 0x48) = r154;
        Num r159 = f32(v16 + 0xC);
        Num r160 = f32(v16 + 0x14);
        Num r162 = f32(v17 + 0x14);
        Num r163 = sqrt(r148 * r148 + r151 * r151 + r154 * r154) * r30;
        Num r164 = f32(v16 + 0x10);
        Num r166 = f32(v17 + 0x10);
        f32(frame.sp + 0x40) = r159 + (f32(v17 + 0xC) - r159) * r163;
        f32(frame.sp + 0x48) = r160 + (r162 - r160) * r163;
        f32(frame.sp + 0x44) = r164 + (r166 - r164) * r163;
        int32_t v181 = i32(frame.sp + 0x48);
        u64(self + 0xC) = u64(frame.sp + 0x40);
        i32(self + 0x14) = v181;
        f32(frame.sp + 0x40) = r131 + (r133 - r131) * r163;
        f32(frame.sp + 0x44) = r134 + (r141 - r134) * r163;
        f32(frame.sp + 0x48) = r135 + (r145 - r135) * r163;
        int32_t v184 = i32(frame.sp + 0x48);
        u64(self + 0x24) = u64(frame.sp + 0x40);
        i32(self + 0x2C) = v184;
        Num r185 = f32(self + 0x24);
        Num r186 = f32(v132 + 8);
        Num r187 = f32(v132 + 4);
        Num r191 = rsqrt(1.0f, r185 * r185 + r187 * r187 + r186 * r186);
        f32(self + 0x24) = r185 * r191;
        f32(v132 + 4) = f32(v132 + 4) * r191;
        f32(v132 + 8) = f32(v132 + 8) * r191;
    }
    v77 = self + 0xC;
    if (self + 0x18 != v132 && self + 0x18 != v77) {
        f32(self + 0x18) = f32(v132 + 4) * f32(v77 + 8) - f32(v132 + 8) * f32(v77 + 4);
        f32(self + 0x1C) = f32(v132 + 8) * f32(self + 0xC) - f32(self + 0x24) * f32(v77 + 8);
        f32(self + 0x20) = f32(self + 0x24) * f32(v77 + 4) - f32(v132 + 4) * f32(self + 0xC);
    } else {
        Num r224 = f32(v132 + 8);
        Num r225 = f32(v77 + 4);
        Num r226 = f32(v132 + 4);
        Num r227 = f32(v77 + 8);
        Num r228 = f32(self + 0xC);
        Num r231 = f32(self + 0x24);
        f32(self + 0x18) = r226 * r227 - r224 * r225;
        f32(self + 0x20) = r231 * r225 - r226 * r228;
        f32(self + 0x1C) = r224 * r228 - r231 * r227;
    }
    return ret(v77);
}
DECOMP_PORT(00230E78, kDiffNoResult)

static void decomp_00231348(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x70);
    if (v7 != 0) call(f_0032A4C8, 0x231370, v7);
    int32_t v13 = b & 1;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00231348, kDiffNoResult)

static void decomp_002313A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 4);
    if (v7 == 0) return ret(v7);
    Num r12 = call_f(f_0034F570, 0x2313C8, Num(f32(self + 0x6C)));
    call(f_0034BF78, 0x2313D8, i32(self + 8), self + 0xC);
    int32_t v19 = i32(self + 0x70);
    Num r20 = r12;
    if (v19 != 0) {
        call_at(i32(i32(v19) + 0x18), 0x2313F4, v19, r20);
        r20 = r12;
    }
    return tail(frame, f_0034F570, r20);
}
DECOMP_PORT(002313A0, kDiffNoResult)

static void decomp_00231420(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x40) = 0;
    int32_t v8 = i32(b);
    i32(self + 4) = b;
    i32(self + 0x3C) = 0;
    uint64_t v10 = u64(v8 + 0x24);
    u64(self + 0x44) = u64(v8 + 0x1C);
    u64(self + 0x4C) = v10;
    int32_t v11 = i32(b);
    uint64_t v13 = u64(v11 + 0x48);
    u64(self + 0x54) = u64(v11 + 0x40);
    u64(self + 0x5C) = v13;
    int32_t v14 = i32(b);
    Num r15 = f32(v14 + 0x2C);
    f32(self + 0x64) = r15;
    Num r16 = f32(v14 + 0x50);
    f32(self + 0x6C) = r15;
    f32(self + 0x68) = r16;
    int32_t v18 = i32(v14 + 0x18);
    u64(self + 0x30) = u64(v14 + 0x10);
    i32(self + 0x38) = v18;
    int32_t v19 = i32(b);
    int32_t v20 = i32(self + 0x70);
    Num r22 = f32(v19 + 0x1C);
    Num r23 = f32(v19 + 0x20);
    Num r24 = f32(v19 + 0x24);
    Num r25 = r22 + r22;
    Num r26 = r23 + r23;
    Num r27 = f32(v19 + 0x28);
    Num r28 = r24 + r24;
    Num r29 = r22 * r25;
    Num r30 = r23 * r26;
    Num r31 = r24 * r28;
    Num r32 = r27 * r28;
    Num r34 = r22 * r28;
    Num r35 = r27 * r25;
    Num r36 = r23 * r28;
    Num r37 = r27 * r26;
    Num r38 = r22 * r26;
    f32(self + 0xC) = 1.0f - (r30 + r31);
    f32(self + 0x14) = r34 - r37;
    f32(self + 0x10) = r38 + r32;
    f32(self + 0x20) = r36 + r35;
    f32(self + 0x2C) = 1.0f - (r29 + r30);
    f32(self + 0x1C) = 1.0f - (r29 + r31);
    f32(self + 0x18) = r38 - r32;
    f32(self + 0x24) = r34 + r37;
    f32(self + 0x28) = r36 - r35;
    if (v20 != 0) v19 = call_at(i32(i32(v20) + 0x20), 0x231570, v20, 1, self + 0xC, v20, r32);
    return ret(v19);
}
DECOMP_PORT(00231420, kDiffNoResult)

static void decomp_00231580(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    Num r7;
    Num r9;
    Num r10;
    Num r15;
    Num r17;
    Num r18;
    if (b == 0) {
        r15 = f32(c + 8);
        r7 = f32(d + 4);
        r18 = f32(c + 4);
        r9 = f32(d + 8);
        r10 = f32(d);
        r17 = f32(c);
        f32(frame.sp + 4) = r7 - r18;
        f32(frame.sp + 8) = r9 - r15;
        f32(frame.sp) = r10 - r17;
    } else {
        r7 = f32(d + 4);
        r9 = f32(d + 8);
        r10 = f32(d);
        Num r13 = r9 - f32(b + 8);
        r15 = f32(c + 8);
        Num r16 = r10 - f32(b);
        f32(frame.sp + 4) = r7 - f32(b + 4);
        f32(frame.sp + 8) = r13;
        r17 = f32(c);
        f32(frame.sp) = r16;
        r18 = f32(c + 4);
    }
    if (e == 0) {
        f32(frame.sp + 0x14) = r7 - r18;
        f32(frame.sp + 0x18) = r9 - r15;
        f32(frame.sp + 0x10) = r10 - r17;
    } else {
        Num r27 = f32(e + 4) - r18;
        Num r28 = f32(e) - r17;
        f32(frame.sp + 0x18) = f32(e + 8) - r15;
        f32(frame.sp + 0x14) = r27;
        f32(frame.sp + 0x10) = r28;
    }
    Num r32 = x0 * x0;
    Num r41 = x0 * r32;
    Num r46 = r32 * 3.0f;
    Num r49 = f32(frame.sp + 4);
    Num r51 = f32(frame.sp + 8);
    Num r53 = f32(frame.sp + 0x14);
    Num r55 = f32(frame.sp + 0x18);
    Num r57 = (r41 - r32) * 0.5f;
    Num r58 = r41 + r41 - r46 + 1.0f;
    Num r59 = (r41 - (r32 + r32) + x0) * 0.5f;
    Num r63 = r41 * -2.0f + r46;
    Num r68 = r17 * r58 + f32(frame.sp) * r59 + f32(frame.sp + 0x10) * r57;
    f32(frame.sp + 0x20) = r68;
    f32(self + 0x30) = r68 + r10 * r63;
    Num r76 = f32(d + 4);
    Num r78 = r18 * r58 + r49 * r59 + r53 * r57;
    f32(frame.sp + 0x24) = r78;
    f32(frame.sp + 0x28) = r15 * r58 + r51 * r59 + r55 * r57;
    f32(self + 0x34) = r78 + r76 * r63;
    f32(self + 0x38) = f32(frame.sp + 0x28) + f32(d + 8) * r63;
    return ret(self + 0x30);
}
DECOMP_PORT(00231580, kDiffNoResult)

static void decomp_00231738(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v10 = i32(self + 4);
    int32_t v11 = i32(self + 0x3C);
    int32_t v12 = i32(v10);
    Num r13 = f32(self + 0x40);
    int32_t v14 = i32(v12 + 0x6D0);
    Num r16 = r13 + x0;
    int32_t v25 = v12 + modulo(v14 + v11, v14) * 0x24 + 0x10;
    Num r26 = f32(v25 + 0x20);
    Num r27 = r16 * r26;
    int32_t v29 = v11 + 1;
    if (!(r27 < 1.0f)) {
        r27 -= 1.0f;
        f32(self + 0x40) = r13 + (x0 - 1.0f / r26);
        i32(self + 0x3C) = modulo(v29, v14);
        int32_t v36 = i32(v12 + 0x6D0);
        u64(self + 0x44) = u64(self + 0x54);
        u64(self + 0x4C) = u64(self + 0x5C);
        int32_t v44 = i32(i32(self + 4));
        int32_t v47 = i32(v44 + 0x6D0);
        f32(self + 0x64) = f32(self + 0x68);
        v25 = v12 + modulo(v36 + modulo(v29, v14), v36) * 0x24 + 0x10;
        int32_t v61 = v44 + modulo(v47 + i32(self + 0x3C) + 1, v47) * 0x24 + 0x10;
        uint64_t v63 = u64(v61 + 0x14);
        u64(self + 0x54) = u64(v61 + 0xC);
        u64(self + 0x5C) = v63;
        v10 = i32(self + 4);
        v11 = i32(self + 0x3C);
        int32_t v64 = i32(v10);
        int32_t v66 = i32(v64 + 0x6D0);
        f32(self + 0x68) = f32(modulo(v66 + v11 + 1, v66) * 0x24 + v64 + 0x2C);
    } else {
        f32(self + 0x40) = r16;
    }
    int32_t v76 = i32(v10);
    int32_t v80 = i32(v76 + 0x6D0);
    call(f_00231580, 0x2318F8, self, v76 + modulo(v80 + v11 - 1, v80) * 0x24 + 0x10, v25, v76 + modulo(v80 + v11 + 1, v80) * 0x24 + 0x10, v76 + modulo(v80 + v11 + 2, v80) * 0x24 + 0x10, r27);
    call(f_00133568, 0x23190C, frame.sp, self + 0x44, self + 0x54, r27);
    Num r122 = f32(frame.sp + 4);
    Num r124 = f32(frame.sp + 8);
    Num r125 = f32(frame.sp);
    Num r126 = r122 + r122;
    Num r127 = r124 + r124;
    Num r128 = f32(frame.sp + 0xC);
    Num r129 = r125 + r125;
    Num r132 = r122 * r126;
    Num r134 = r124 * r127;
    Num r135 = r125 * r129;
    Num r136 = r128 * r127;
    Num r137 = r125 * r127;
    Num r138 = r128 * r129;
    Num r140 = r128 * r126;
    Num r141 = r122 * r127;
    Num r142 = r125 * r126;
    f32(self + 0xC) = 1.0f - (r132 + r134);
    f32(self + 0x14) = r137 - r140;
    f32(self + 0x10) = r142 + r136;
    f32(self + 0x20) = r141 + r138;
    f32(self + 0x2C) = 1.0f - (r135 + r132);
    f32(self + 0x1C) = 1.0f - (r135 + r134);
    f32(self + 0x18) = r142 - r136;
    f32(self + 0x24) = r137 + r140;
    f32(self + 0x28) = r141 - r138;
    Num r154 = f32(self + 0x64);
    f32(self + 0x6C) = r154 + (f32(self + 0x68) - r154) * r27;
    return ret(self + 0xC);
}
DECOMP_PORT(00231738, kDiffNoResult)

static void decomp_002319D8(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v13;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v19;
    int32_t v20;
    int32_t v23;
    int32_t v24;
    int32_t v29;
    int32_t v36;
    int32_t v40;
    Num r41;
    Num r42;
    Num r44;
    Num r47;
    int32_t v50;
    int32_t v54;
    int32_t v55;
    int32_t v59;
    int32_t v62;
    int32_t v70;
    int32_t v88;
    int32_t v89;
    int32_t v90;
    int32_t v93;
    int32_t v94;
    int32_t v96;
    int32_t v104;
    int32_t v115;
    uint64_t v122;
    int32_t v123;
    int32_t v124;
    int32_t v125;
    int32_t v126;
    int32_t v127;
    int32_t v129;
    int32_t v130;
    int32_t v138;
    int32_t v149;
    Num r162;
    Num r163;
    Num r165;
    Num r166;
    Num r167;
    Num r168;
    Num r169;
    Num r172;
    Num r176;
    int32_t v177;
    Num r178;
    Num r179;
    Num r180;
    Num r181;
    Num r183;
    Num r184;
    Num r185;
    Num r199;
    Num r206;
    Num r208;
    Num r209;
    Num r210;
    Num r211;
    Num r212;
    Num r213;
    Num r214;
    Num r215;
    Num r216;
    Num r217;
    Num r218;
    Num r222;
    Num r225;
    Num r226;
    Num r229;
    Num r230;
    Num r234;
    Num r242;
    Num r243;
    Num r244;
    Num r247;
    Num r254;
    Num r260;
    Num r262;
    Num r265;
    Num r266;
    int32_t v276;
    int32_t v277;
    int32_t v288;
    int32_t v299;
    int32_t v309;
    int32_t v315;
    int32_t v317;
    int32_t v320;
    Num r328;
    Num r330;
    int32_t v347;
    int32_t v348;
    int32_t v349;
    int32_t v350;
    int32_t v352;
    int32_t v353;
    int32_t v361;
    int32_t v372;
    int32_t v378;
    int32_t v379;
    int32_t v380;
    int32_t v382;
    int32_t v383;
    int32_t v391;
    int32_t v402;
    int32_t v408;
    int32_t v409;
    int32_t v410;
    int32_t v412;
    int32_t v413;
    int32_t v421;
    int32_t v433;
    Num r452;
    Num r454;
    Num r455;
    Num r456;
    Num r457;
    Num r458;
    Num r459;
    Num r462;
    Num r464;
    Num r466;
    Num r468;
    Num r470;
    Num r472;
    Num r476;
    Num r477;
    Num r478;
    Num r490;
    v13 = i32(self + 4);
    v14 = i32(self + 0x3C);
    v15 = i32(v13);
    v16 = v14;
    v17 = i32(v15 + 0x6D0);
    v19 = v15 + 0x6D0;
    if (v14 >= v17) {
        v20 = v17 * 2;
        v23 = v20 - v14;
        if (v14 < v20) {
            v24 = v17;
            v29 = v23 * 0x24 - 0x14;
            goto L231A7C;
        }
    }
    if (v16 < 0) {
        v36 = (0 - v16) * 0x24;
        v15 = i32(v13);
        v24 = i32(v19);
    } else {
        v24 = i32(v19);
        v15 = i32(v13);
        v36 = modulo(v16, v24) * 0x24;
    }
    v29 = v36 + 0x10;
L231A7C:
    v40 = v15 + v29;
    r41 = f32(self + 0x40);
    r42 = f32(v40 + 0x20);
    r44 = r41 + x0;
    r47 = r44 * r42;
    if (!(r47 < 1.0f)) {
        v50 = v24 * 2;
        v54 = i32(v13);
        r47 -= 1.0f;
        v55 = v54 + 0x6D0;
        f32(self + 0x40) = r41 + (x0 - 1.0f / r42);
        i32(self + 0x3C) = modulo(v16 + 1, v50);
        v59 = i32(v54 + 0x6D0);
        if (modulo(v16 + 1, v50) >= v59) {
            v62 = v59 * 2;
            if (modulo(v16 + 1, v50) < v62) {
                v70 = (v62 - modulo(v16 + 1, v50)) * 0x24 - 0x14;
                goto L231B4C;
            }
        }
        if (modulo(v16 + 1, v50) >= 0) {
            v40 = i32(v13) + modulo(modulo(v16 + 1, v50), i32(v55)) * 0x24 + 0x10;
            goto L231B50;
        }
        v54 = i32(v13);
        v70 = (0 - modulo(v16 + 1, v50)) * 0x24 + 0x10;
L231B4C:
        v40 = v54 + v70;
L231B50:
        u64(self + 0x44) = u64(self + 0x54);
        u64(self + 0x4C) = u64(self + 0x5C);
        v88 = i32(self + 4);
        v89 = i32(self + 0x3C);
        v90 = i32(v88);
        v93 = i32(v90 + 0x6D0);
        v94 = v90 + 0x6D0;
        f32(self + 0x64) = f32(self + 0x68);
        if (v89 + 1 >= v93) {
            v96 = v93 * 2;
            if (v89 + 1 < v96) {
                v104 = (v96 - (v89 + 1)) * 0x24 - 0x14;
                goto L231BF4;
            }
        }
        if (v89 + 1 >= 0) {
            v115 = i32(v88) + modulo(v89 + 1, i32(v94)) * 0x24 + 0x10;
            goto L231BF8;
        }
        v90 = i32(v88);
        v104 = (0 - (v89 + 1)) * 0x24 + 0x10;
L231BF4:
        v115 = v90 + v104;
L231BF8:
        v122 = u64(v115 + 0x14);
        u64(self + 0x54) = u64(v115 + 0xC);
        u64(self + 0x5C) = v122;
        v123 = i32(self + 4);
        v14 = i32(self + 0x3C);
        v124 = i32(v123);
        v125 = v14 + 1;
        v126 = v14;
        v127 = i32(v124 + 0x6D0);
        v129 = v124 + 0x6D0;
        if (v125 >= v127) {
            v130 = v127 * 2;
            if (v125 < v130) {
                v138 = (v130 - v125) * 0x24 - 0x14;
                goto L231C98;
            }
        }
        if (v125 >= 0) {
            v149 = i32(v123) + modulo(v125, i32(v129)) * 0x24 + 0x10;
            goto L231C9C;
        }
        v124 = i32(v123);
        v138 = (0 - v125) * 0x24 + 0x10;
L231C98:
        v149 = v124 + v138;
L231C9C:
        v24 = i32(v19);
        f32(self + 0x68) = f32(v149 + 0x1C);
        if (v126 + 1 >= v24 && v126 + 1 < v24 * 2) {
            r162 = f32(self + 0x54);
            r163 = f32(self + 0x58);
            r165 = f32(self + 0x5C);
            r166 = r162 + r162;
            r167 = r163 + r163;
            r168 = f32(self + 0x60);
            r169 = r165 + r165;
            r172 = r162 * r166;
            r176 = r163 * r167;
            v177 = self + 0x54;
            r178 = r165 * r169;
            r179 = r168 * r169;
            r180 = r162 * r169;
            r181 = r168 * r166;
            r183 = r163 * r169;
            r184 = r168 * r167;
            r185 = r162 * r167;
            f32(frame.sp + 8) = r180 - r184;
            f32(frame.sp + 4) = r185 + r179;
            f32(frame.sp + 0x14) = r183 + r181;
            f32(frame.sp) = 1.0f - (r176 + r178);
            f32(frame.sp + 0x10) = 1.0f - (r172 + r178);
            f32(frame.sp + 0x20) = 1.0f - (r172 + r176);
            f32(frame.sp + 0xC) = r185 - r179;
            f32(frame.sp + 0x18) = r180 + r184;
            f32(frame.sp + 0x1C) = r183 - r181;
            r199 = call_f(f_0039BB28, 0x231D78, Num(3.1415927f));
            r206 = call_f(f_0039BD68, 0x231D8C, Num(3.1415927f));
            f32(frame.sp + 0x30) = r199;
            i32(frame.sp + 0x34) = 0;
            i32(frame.sp + 0x3C) = 0;
            f32(frame.sp + 0x38) = -r206;
            f32(frame.sp + 0x40) = 1.0f;
            f32(frame.sp + 0x48) = r206;
            f32(frame.sp + 0x50) = r199;
            i32(frame.sp + 0x44) = 0;
            i32(frame.sp + 0x4C) = 0;
            r208 = f32(frame.sp + 0x18);
            r209 = f32(frame.sp + 0x34);
            r210 = f32(frame.sp + 0x38);
            r211 = f32(frame.sp + 0x3C);
            r212 = f32(frame.sp + 0x40);
            r213 = f32(frame.sp + 0x44);
            r214 = f32(frame.sp + 0x10);
            r215 = f32(frame.sp + 0x1C);
            r216 = f32(frame.sp);
            r217 = f32(frame.sp + 0xC);
            r218 = f32(frame.sp + 4);
            r222 = f32(frame.sp + 0x30);
            r225 = r218 * r211 + r214 * r212 + r215 * r213;
            r226 = f32(frame.sp + 0x50);
            r229 = r216 * r222 + r217 * r209 + r208 * r210;
            r230 = f32(frame.sp + 0x48);
            r234 = f32(frame.sp + 0x4C);
            r242 = f32(frame.sp + 0x20);
            r243 = f32(frame.sp + 8);
            r244 = f32(frame.sp + 0x14);
            r247 = r243 * r230 + r244 * r234 + r242 * r226;
            f32(frame.sp + 0xC) = r216 * r211 + r217 * r212 + r208 * r213;
            f32(frame.sp + 0x18) = r216 * r230 + r217 * r234 + r208 * r226;
            r254 = r229 + r225 + r247;
            f32(frame.sp + 4) = r218 * r222 + r214 * r209 + r215 * r210;
            f32(frame.sp + 0x1C) = r218 * r230 + r214 * r234 + r215 * r226;
            f32(frame.sp) = r229;
            f32(frame.sp + 0x10) = r225;
            f32(frame.sp + 8) = r243 * r222 + r244 * r209 + r242 * r210;
            f32(frame.sp + 0x14) = r243 * r211 + r244 * r212 + r242 * r213;
            f32(frame.sp + 0x20) = r247;
            if (f32(frame.sp + 0x44) < r254) {
                v24 = i32(v19);
                v14 = i32(self + 0x3C);
                r260 = sqrt(r254 + 1.0f);
                r262 = 0.5f / r260;
                f32(v177 + 0xC) = r260 * 0.5f;
                r265 = f32(frame.sp + 0x18);
                r266 = f32(frame.sp + 8);
                f32(self + 0x54) = (f32(frame.sp + 0x14) - f32(frame.sp + 0x1C)) * r262;
                f32(v177 + 4) = (r265 - r266) * r262;
                f32(v177 + 8) = (f32(frame.sp + 4) - f32(frame.sp + 0xC)) * r262;
                goto L232034;
            }
            v276 = 0;
            if (r229 < r225) v276 = 1;
            v277 = v276 * 0x10;
            if (f32(v277 + frame.sp) < r247) {
                v276 = 2;
                v277 = 0x20;
            }
            v288 = v276 * 4;
            v24 = i32(v19);
            v14 = i32(self + 0x3C);
            v299 = v276 * 0xC + frame.sp;
            v309 = modulo(v276 + 1, 3) * 4;
            v315 = modulo(modulo(v276 + 1, 3) + 1, 3) * 4;
            v317 = modulo(v276 + 1, 3) * 0xC + frame.sp;
            v320 = modulo(modulo(v276 + 1, 3) + 1, 3) * 0xC + frame.sp;
            r328 = sqrt(f32(v277 + frame.sp) - (f32(modulo(v276 + 1, 3) * 0x10 + frame.sp) + f32(modulo(modulo(v276 + 1, 3) + 1, 3) * 0x10 + frame.sp)) + 1.0f);
            r330 = 0.5f / r328;
            f32(v288 + v177) = r328 * 0.5f;
            f32(v177 + 0xC) = (f32(v315 + v317) - f32(v309 + v320)) * r330;
            f32(v309 + v177) = (f32(v309 + v299) + f32(v288 + v317)) * r330;
            f32(v315 + v177) = (f32(v315 + v299) + f32(v288 + v320)) * r330;
            goto L232034;
        }
    } else {
        f32(self + 0x40) = r44;
    }
    v177 = self + 0x54;
L232034:
    v347 = v14 - 1;
    if (modulo(v14, v24) != v24 - 1) {
        v348 = i32(self + 4);
        v349 = i32(v348);
        v350 = i32(v349 + 0x6D0);
        v352 = v349 + 0x6D0;
        if (v347 >= v350) {
            v353 = v350 * 2;
            if (v347 < v353) {
                v361 = (v353 - v347) * 0x24 - 0x14;
                goto L2320BC;
            }
        }
        if (v347 >= 0) {
            v372 = i32(v348) + modulo(v347, i32(v352)) * 0x24 + 0x10;
            goto L2320C0;
        }
        v349 = i32(v348);
        v361 = (0 - v347) * 0x24 + 0x10;
L2320BC:
        v372 = v349 + v361;
L2320C0:
        v378 = i32(v348);
        v379 = v14 + 1;
        v380 = i32(v378 + 0x6D0);
        v382 = v378 + 0x6D0;
        if (v379 >= v380) {
            v383 = v380 * 2;
            if (v379 < v383) {
                v391 = (v383 - v379) * 0x24 - 0x14;
                goto L232134;
            }
        }
        if (v379 >= 0) {
            v402 = i32(v348) + modulo(v379, i32(v382)) * 0x24 + 0x10;
            goto L232138;
        }
        v378 = i32(v348);
        v391 = (0 - v379) * 0x24 + 0x10;
L232134:
        v402 = v378 + v391;
L232138:
        v408 = i32(v348);
        v409 = v14 + 2;
        v410 = i32(v408 + 0x6D0);
        v412 = v408 + 0x6D0;
        if (v409 >= v410) {
            v413 = v410 * 2;
            if (v409 < v413) {
                v421 = (v413 - v409) * 0x24 - 0x14;
                goto L2321AC;
            }
        }
        if (v409 >= 0) {
            v433 = i32(v348) + modulo(v409, i32(v412)) * 0x24 + 0x10;
            goto L2321B0;
        }
        v408 = i32(v348);
        v421 = (0 - v409) * 0x24 + 0x10;
L2321AC:
        v433 = v408 + v421;
L2321B0:
        call(f_00231580, 0x2321C4, self, v372, v40, v402, v433, r47);
    }
    call(f_00133568, 0x2321D8, frame.sp, self + 0x44, v177, r47);
    r452 = f32(frame.sp + 4);
    r454 = f32(frame.sp + 8);
    r455 = f32(frame.sp);
    r456 = r452 + r452;
    r457 = r454 + r454;
    r458 = f32(frame.sp + 0xC);
    r459 = r455 + r455;
    r462 = r452 * r456;
    r464 = r454 * r457;
    r466 = r455 * r459;
    r468 = r458 * r457;
    r470 = r455 * r457;
    r472 = r458 * r459;
    r476 = r458 * r456;
    r477 = r452 * r457;
    r478 = r455 * r456;
    f32(self + 0xC) = 1.0f - (r462 + r464);
    f32(self + 0x14) = r470 - r476;
    f32(self + 0x10) = r478 + r468;
    f32(self + 0x20) = r477 + r472;
    f32(self + 0x2C) = 1.0f - (r466 + r462);
    f32(self + 0x1C) = 1.0f - (r466 + r464);
    f32(self + 0x18) = r478 - r468;
    f32(self + 0x24) = r470 + r476;
    f32(self + 0x28) = r477 - r472;
    r490 = f32(self + 0x64);
    f32(self + 0x6C) = r490 + (f32(self + 0x68) - r490) * r47;
    return ret(self + 0xC);
}
DECOMP_PORT(002319D8, kDiffNoResult)

static void decomp_002322C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v21;
    int32_t v61;
    int32_t v74;
    int32_t v86;
    int32_t v97;
    int32_t v108;
    int32_t v122;
    int32_t v7 = i32(self + 4);
    int32_t v8 = i32(self + 0x3C);
    int32_t v9 = i32(v7);
    int32_t v10 = v7;
    int32_t v11 = v8;
    if (v8 >= 0 && v8 < i32(v9 + 0x6D0)) {
        v21 = v9 + v8 * 0x24 + 0x10;
    } else {
        v21 = 0;
    }
    Num r22 = f32(self + 0x40);
    Num r23 = f32(v21 + 0x20);
    Num r25 = r22 + x0;
    Num r28 = r25 * r23;
    if (!(r28 < 1.0f)) {
        int32_t v33 = v8 + 1;
        if (v11 + 2 >= i32(v9 + 0x6D0)) {
            call(f_00232960, 0x232468, self);
            v122 = -1;
            i32(self + 4) = 0;
            i32(self + 0x3C) = -1;
            return ret(v122);
        }
        int32_t v35 = i32(v10);
        r28 -= 1.0f;
        i32(self + 0x3C) = v33;
        f32(self + 0x40) = r22 + (x0 - 1.0f / r23);
        if (v33 >= 0 && v33 < i32(v35 + 0x6D0)) {
            v21 = v35 + v33 * 0x24 + 0x10;
        } else {
            v21 = 0;
        }
        u64(self + 0x44) = u64(self + 0x54);
        u64(self + 0x4C) = u64(self + 0x5C);
        int32_t v49 = i32(self + 0x3C);
        f32(self + 0x64) = f32(self + 0x68);
        int32_t v52 = i32(i32(self + 4));
        if (v49 + 1 >= 0 && v49 + 1 < i32(v52 + 0x6D0)) {
            v61 = v52 + v49 * 0x24 + 0x34;
        } else {
            v61 = 0;
        }
        uint64_t v63 = u64(v61 + 0x14);
        u64(self + 0x54) = u64(v61 + 0xC);
        u64(self + 0x5C) = v63;
        v8 = i32(self + 0x3C);
        v7 = i32(self + 4);
        int32_t v64 = v8 + 1;
        int32_t v65 = i32(v7);
        if (v64 >= 0 && v64 < i32(v65 + 0x6D0)) {
            v74 = v65 + v64 * 0x24 + 0x10;
        } else {
            v74 = 0;
        }
        f32(self + 0x68) = f32(v74 + 0x1C);
    } else {
        f32(self + 0x40) = r25;
    }
    int32_t v76 = v8 - 1;
    int32_t v77 = i32(v7);
    if (v76 >= 0 && v76 < i32(v77 + 0x6D0)) {
        v86 = v77 + v76 * 0x24 + 0x10;
    } else {
        v86 = 0;
    }
    int32_t v87 = v8 + 1;
    int32_t v88 = i32(v7);
    if (v87 >= 0 && v87 < i32(v88 + 0x6D0)) {
        v97 = v88 + v87 * 0x24 + 0x10;
    } else {
        v97 = 0;
    }
    int32_t v98 = v8 + 2;
    int32_t v99 = i32(v7);
    if (v98 >= 0 && v98 < i32(v99 + 0x6D0)) {
        v108 = v99 + v98 * 0x24 + 0x10;
    } else {
        v108 = 0;
    }
    call(f_00231580, 0x232514, self, v86, v21, v97, v108, r28);
    call(f_00133568, 0x232528, frame.sp, self + 0x44, self + 0x54, r28);
    Num r121 = f32(frame.sp + 4);
    v122 = self + 0xC;
    Num r123 = f32(frame.sp + 8);
    Num r124 = f32(frame.sp);
    Num r125 = r121 + r121;
    Num r126 = r123 + r123;
    Num r127 = f32(frame.sp + 0xC);
    Num r128 = r124 + r124;
    Num r131 = r121 * r125;
    Num r132 = r123 * r126;
    Num r133 = r124 * r128;
    Num r134 = r124 * r126;
    Num r135 = r127 * r126;
    Num r137 = r127 * r128;
    Num r138 = r121 * r126;
    Num r139 = r127 * r125;
    Num r140 = r124 * r125;
    f32(self + 0xC) = 1.0f - (r131 + r132);
    f32(v122 + 8) = r134 - r139;
    f32(v122 + 4) = r140 + r135;
    f32(v122 + 0x14) = r138 + r137;
    f32(v122 + 0x20) = 1.0f - (r133 + r131);
    f32(v122 + 0x10) = 1.0f - (r133 + r132);
    f32(v122 + 0xC) = r140 - r135;
    f32(v122 + 0x18) = r134 + r139;
    f32(v122 + 0x1C) = r138 - r137;
    Num r152 = f32(self + 0x64);
    f32(self + 0x6C) = r152 + (f32(self + 0x68) - r152) * r28;
    return ret(v122);
}
DECOMP_PORT(002322C0, kDiffNoResult)

static void decomp_002325F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x34);
    if (v7 >= 6) {
        call(f_00331DF0, 0x23262C, 0x409868 /* "exceeded limit of %d paths" */, 6);
        v7 = i32(self + 0x34);
    }
    Num r18 = f32(b + 0x344);
    Num r20 = f32(b + 0x340);
    i32(self + v7 * 8 + 4) = b + 0x2C;
    Num chance = call_f(f_0012F3C8, 0x23264C, 0, r20, r18);
    int32_t v25 = i32(self + 0x34);
    i32(self + 0x34) = v25 + 1;
    f32(self + v25 * 8 + 8) = chance;
    return ret_f(chance, v25 + 1);
}
DECOMP_PORT(002325F8, kDiffFloatRet)

static void decomp_00232678(void) {
    Frame frame(0x70);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v36;
    int32_t v17 = call(f_00134DD0, 0x2326B4, c);
    if (call_at(i32(i32(v17) + 0x10), 0x2326CC, v17, i32(b)) != 0) {
        v36 = i32(v17);
    } else {
        call(f_00331DF0, 0x2326E8, 0x409920 /* "path: hermite paths must have an entry in %s" */, i32(0x3D21A8));
        v36 = i32(v17);
    }
    int32_t v42 = call_at(i32(v36 + 8), 0x232700, v17, i32(b));
    int32_t v52 = call_at(i32(i32(v42) + 0x14), 0x23271C, v42, 0x409950 /* "pool" */);
    call(f_003A7C70, 0x23272C, b + 4, v52, 0x10);
    i8(b + 0x13) = 0;
    int32_t v68 = call_at(i32(i32(v42) + 0x4C), 0x23274C, v42, 0x409958 /* "start" */, 0x4098F8 /* "init" */);
    int32_t v71 = i32(v42);
    i16(b + 0x14) = v68;
    i16(b + 0x16) = call_at(i32(v71 + 0x4C), 0x23276C, v42, 0x409960 /* "finish" */, 0x409908 /* "loop" */);
    if (u16(b + 0x14) == 1) {
        Num r91 = call_f_at(i32(i32(v42) + 0x24), 0x232794, v42, 0x409968 /* "interval_min" */);
        int32_t v92 = i32(v42);
        f32(b + 0x18) = r91;
        f32(b + 0x1C) = call_f_at(i32(v92 + 0x24), 0x2327B0, v42, 0x409978 /* "interval_max" */);
        i32(b + 0x20) = 0;
    }
    return tail(frame, f_00134D60, v17);
}
DECOMP_PORT(00232678, kDiffNoResult)

static void decomp_002327E0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v13;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v25;
    int32_t v32;
    int32_t v33;
    int32_t v35;
    int32_t v38;
    int32_t v41;
    int32_t v42;
    int32_t v51;
    int32_t v53;
    int32_t v56;
    int32_t v59;
    int32_t v63;
    i = 0;
    v13 = i32(0x3D21AC);
    v15 = i32(self);
    if (i32(v13 + 0x4C0) > 0) {
        v16 = v13;
        for (;;) {
            v17 = v16;
            if (call(f_003A72D8, 0x232830, v15, v17) == 0) {
                if (v16 == 0) goto L232858;
                v25 = i32(v16 + 0x94);
                goto L23286C;
            }
            ++i;
            v16 = v17 + 0x98;
            if (i >= i32(v13 + 0x4C0)) break;
        }
    }
    v16 = 0;
L232858:
    call(f_00331DF0, 0x232868, 0x409988 /* "path: restocking object with invalid pool %s" */, i32(self));
    v25 = i32(v16 + 0x94);
L23286C:
    v32 = 0;
    v33 = v25;
    if (v25 <= 0) {
        v35 = v16 + 0x10;
    } else {
        v35 = v16 + 0x10;
        if (i32(v16 + 0x50) == self) {
            v41 = v32 < v33;
        } else {
            ++v32;
            for (;;) {
                v38 = v32 * 4;
                if (v32 >= v33) goto L2328C8;
                if (i32(v16 + v38 + 0x50) == self) {
                    v41 = v32 < v33;
                    break;
                }
                ++v32;
            }
        }
        v42 = v32 + 1;
        if (v41 != 0) goto L2328E0;
    }
L2328C8:
    call(f_00331DF0, 0x2328D8, 0x4099B8 /* "path: object mismatch; in_use=%d, unused=%d" */, i32(v16 + 0x94), i32(v16 + 0x90), v25);
    v25 = i32(v16 + 0x94);
    v42 = v32 + 1;
L2328E0:
    if (v42 >= v25) {
        v59 = i32(v16 + 0x90);
    } else {
        v51 = v16 + 0x50;
        for (;;) {
            v53 = v42 - 1;
            v56 = i32(v51 + v42 * 4);
            ++v42;
            i32(v51 + v53 * 4) = v56;
            if (v42 >= v25) {
                v59 = i32(v16 + 0x90);
                break;
            }
        }
    }
    i32(v16 + 0x94) = v25 - 1;
    v63 = v35 + v59 * 4;
    i32(v63) = self;
    i32(v16 + 0x90) = v59 + 1;
    return ret(v63);
}
DECOMP_PORT(002327E0, kDiffNoResult)

static void decomp_00232960(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v13;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v25;
    int32_t v32;
    int32_t v33;
    int32_t v35;
    int32_t v38;
    int32_t v41;
    int32_t v42;
    int32_t v51;
    int32_t v53;
    int32_t v56;
    int32_t v59;
    int32_t v63;
    i = 0;
    v13 = i32(0x3D21B0);
    v15 = i32(self);
    if (i32(v13 + 0x2C0) > 0) {
        v16 = v13;
        for (;;) {
            v17 = v16;
            if (call(f_003A72D8, 0x2329B0, v15, v17) == 0) {
                if (v16 == 0) goto L2329D8;
                v25 = i32(v16 + 0x54);
                goto L2329EC;
            }
            ++i;
            v16 = v17 + 0x58;
            if (i >= i32(v13 + 0x2C0)) break;
        }
    }
    v16 = 0;
L2329D8:
    call(f_00331DF0, 0x2329E8, 0x409988 /* "path: restocking object with invalid pool %s" */, i32(self));
    v25 = i32(v16 + 0x54);
L2329EC:
    v32 = 0;
    v33 = v25;
    if (v25 <= 0) {
        v35 = v16 + 0x10;
    } else {
        v35 = v16 + 0x10;
        if (i32(v16 + 0x30) == self) {
            v41 = v32 < v33;
        } else {
            ++v32;
            for (;;) {
                v38 = v32 * 4;
                if (v32 >= v33) goto L232A48;
                if (i32(v16 + v38 + 0x30) == self) {
                    v41 = v32 < v33;
                    break;
                }
                ++v32;
            }
        }
        v42 = v32 + 1;
        if (v41 != 0) goto L232A60;
    }
L232A48:
    call(f_00331DF0, 0x232A58, 0x4099B8 /* "path: object mismatch; in_use=%d, unused=%d" */, i32(v16 + 0x54), i32(v16 + 0x50), v25);
    v25 = i32(v16 + 0x54);
    v42 = v32 + 1;
L232A60:
    if (v42 >= v25) {
        v59 = i32(v16 + 0x50);
    } else {
        v51 = v16 + 0x30;
        for (;;) {
            v53 = v42 - 1;
            v56 = i32(v51 + v42 * 4);
            ++v42;
            i32(v51 + v53 * 4) = v56;
            if (v42 >= v25) {
                v59 = i32(v16 + 0x50);
                break;
            }
        }
    }
    i32(v16 + 0x54) = v25 - 1;
    v63 = v35 + v59 * 4;
    i32(v63) = self;
    i32(v16 + 0x50) = v59 + 1;
    return ret(v63);
}
DECOMP_PORT(00232960, kDiffNoResult)

static void decomp_00232AE0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v64;
    int32_t v11;
    int32_t i;
    int32_t v14;
    int32_t v15;
    int32_t v18;
    int32_t v23;
    int32_t roll;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    int32_t v45;
    int32_t v48;
    int32_t v55;
    int32_t v56;
    v11 = i32(0x3D21AC);
    i = 0;
    if (i32(v11 + 0x4C0) > 0) {
        v14 = v11;
        for (;;) {
            v15 = v14;
            v18 = call(f_003A72D8, 0x232B28, self, v15);
            if (v18 == 0) {
                if (v14 == 0) goto L232B50;
                v23 = i32(v14 + 0x90);
                goto L232B64;
            }
            ++i;
            v14 = v15 + 0x98;
            if (i >= i32(v11 + 0x4C0)) break;
        }
    }
    v14 = 0;
L232B50:
    v18 = call(f_00331DF0, 0x232B60, 0x409A28 /* "path: could not find pool %s" */, self);
    v23 = i32(v14 + 0x90);
L232B64:
    if (v23 > 0) {
        roll = call(f_0012F4F0, 0x232B74, 0, v23);
        v35 = v14 + 0x10;
        v36 = i32(v14 + 0x90);
        v37 = roll + 1;
        v40 = i32(v35 + roll * 4);
        if (v37 >= v36) {
            v41 = v40 + 0xC;
            v42 = v40 + 0x30;
            v43 = v14 + 0x50;
        } else {
            v41 = v40 + 0xC;
            v42 = v40 + 0x30;
            v43 = v14 + 0x50;
            for (;;) {
                v45 = v37 - 1;
                v48 = i32(v35 + v37 * 4);
                ++v37;
                i32(v35 + v45 * 4) = v48;
                if (v37 >= v36) break;
            }
        }
        i32(v14 + 0x90) = v36 - 1;
        f32(v40 + 0xC) = 1.0f;
        f32(v41 + 0x20) = 1.0f;
        i32(v41 + 4) = 0;
        i32(v41 + 8) = 0;
        i32(v41 + 0xC) = 0;
        f32(v41 + 0x10) = 1.0f;
        i32(v41 + 0x14) = 0;
        i32(v41 + 0x18) = 0;
        i32(v41 + 0x1C) = 0;
        i32(v40 + 0x30) = 0;
        i32(v42 + 8) = 0;
        i32(v40 + 4) = self;
        i32(v40 + 0x3C) = 0;
        i32(v42 + 4) = 0;
        v55 = i32(self + 0x18);
        u64(v40 + 0x30) = u64(self + 0x10);
        i32(v40 + 0x38) = v55;
        v56 = i32(v40 + 0x40);
        if (v56 == 0) {
            v64 = i32(v14 + 0x94);
        } else {
            call_at(i32(i32(v56) + 0x20), 0x232C58, v56, 1, v41, v35, v36, v42);
            v64 = i32(v14 + 0x94);
        }
        v18 = v43 + v64 * 4;
        i32(v18) = v40;
        i32(v14 + 0x94) = v64 + 1;
    }
    return ret(v18);
}
DECOMP_PORT(00232AE0, kDiffNoResult)

static void decomp_00232C90(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t i;
    int32_t v16;
    int32_t v17;
    int32_t v20;
    int32_t v25;
    int32_t v26;
    int32_t roll;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v43;
    int32_t v44;
    int32_t v46;
    int32_t v49;
    int32_t v52;
    int32_t v58;
    v13 = i32(0x3D21B0);
    i = 0;
    if (i32(v13 + 0x2C0) > 0) {
        v16 = v13;
        for (;;) {
            v17 = v16;
            v20 = call(f_003A72D8, 0x232CE0, self + 4, v17);
            ++i;
            if (v20 == 0) {
                v25 = v16;
                if (v25 == 0) goto L232D04;
                v26 = i32(v25 + 0x50);
                goto L232D18;
            }
            v16 = v17 + 0x58;
            if (i >= i32(v13 + 0x2C0)) break;
        }
    }
    v25 = 0;
L232D04:
    v20 = call(f_00331DF0, 0x232D14, 0x409A28 /* "path: could not find pool %s" */, self + 4);
    v26 = i32(v25 + 0x50);
L232D18:
    if (v26 > 0) {
        roll = call(f_0012F4F0, 0x232D28, 0, v26);
        v38 = v25 + 0x10;
        v39 = i32(v25 + 0x50);
        v40 = roll + 1;
        v43 = i32(v38 + roll * 4);
        if (v40 >= v39) {
            v44 = v25 + 0x30;
            v52 = v39 - 1;
        } else {
            v44 = v25 + 0x30;
            for (;;) {
                v46 = v40 - 1;
                v49 = i32(v38 + v40 * 4);
                ++v40;
                i32(v38 + v46 * 4) = v49;
                if (v40 >= v39) {
                    v52 = v39 - 1;
                    break;
                }
            }
        }
        i32(v25 + 0x50) = v52;
        call(f_00231420, 0x232DA0, v43, self);
        v58 = i32(v25 + 0x54);
        v20 = v44 + v58 * 4;
        i32(v20) = v43;
        i32(v25 + 0x54) = v58 + 1;
    }
    return ret(v20);
}
DECOMP_PORT(00232C90, kDiffNoResult)

static void decomp_00232DE0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x232DF4, 0x496538);
    i32(0x496530) = (int32_t)0xFFFF0000u;
    return ret((int32_t)0xFFFF0000u);
}
DECOMP_PORT(00232DE0, 0)

static void decomp_00232E10(void) {
    Frame frame(0x60);
    int32_t v32 = result();
    const int32_t self = arg(0);
    int32_t v10 = i32(self + 0x94);
    int32_t v11 = 0;
    if (v10 > 0) {
        int32_t v14 = self + 4;
        for (;;) {
            if (u16(v14 + 0x14) != 1) {
                ++v11;
            } else {
                Num r18 = call_f(f_002114B0, 0x232E5C);
                Num r20 = f32(v14 + 0x20) - r18;
                f32(v14 + 0x20) = r20;
                if (r20 < 0.0f) {
                    call(f_00232C90, 0x232E7C, v14);
                    f32(v14 + 0x20) = call_f(f_0012F3C8, 0x232E8C, 0, Num(f32(v14 + 0x18)), Num(f32(v14 + 0x1C)));
                }
                v10 = i32(self + 0x94);
                ++v11;
            }
            v32 = v11 < v10;
            v14 += 0x24;
            if (v32 == 0) break;
        }
    }
    return ret(v32);
}
DECOMP_PORT(00232E10, 0)

static void decomp_00232EC8(void) {
    Frame frame(0x40);
    int32_t v16 = result();
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x94);
    int32_t v9 = 0;
    if (v8 > 0) {
        int32_t v10 = self + 4;
        for (;;) {
            if (u16(v10 + 0x14) != 0) {
                ++v9;
            } else {
                call(f_00232C90, 0x232F04, v10);
                v8 = i32(self + 0x94);
                ++v9;
            }
            v16 = v9 < v8;
            v10 += 0x24;
            if (v16 == 0) break;
        }
    }
    return ret(v16);
}
DECOMP_PORT(00232EC8, 0)

static void decomp_00232F30(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x94);
    if (v7 >= 4) {
        call(f_00331DF0, 0x232F60, 0x4098D0 /* "path: exceeded hermite path limit" */, b);
        v7 = i32(self + 0x94);
    }
    int32_t v21 = i32(0x3D21A8);
    int32_t v24 = self + v7 * 0x24 + 4;
    i32(v24) = b + 0x2C;
    call(f_00232678, 0x232F88, kKeep, v24, v21);
    int32_t v28 = i32(self + 0x94);
    i32(self + 0x94) = v28 + 1;
    return ret(v28 + 1);
}
DECOMP_PORT(00232F30, 0)

static void decomp_00232FA8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00232FA8, 0)

static void decomp_00232FB0(void) {
    const int32_t self = arg(0);
    i32(self + 0x94) = 0;
    i32(self) = 0x409A88;
    return ret(self);
}
DECOMP_PORT(00232FB0, 0)

static void decomp_00232FC8(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t b = arg(1);
    int32_t v4 = b;
    if (v4 != 0) {
        for (;;) {
            v7 = call(f_0034CC98, 0x232FE8, i32(v4 + 4));
            v4 = i32(v4 + 0xC);
            if (v4 == 0) break;
        }
    }
    return ret(v7);
}
DECOMP_PORT(00232FC8, 0)

static void decomp_00233008(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    Num r12 = call_f(f_002114B0, 0x23302C);
    Num r16 = abs(r12);
    int32_t v18 = 0;
    if (!(r16 <= 1.1920929e-07f)) {
        int32_t v21 = i32(self + 0x34);
        int32_t i = 0;
        if (v21 > 0) {
            int32_t v24 = self + 4;
            for (;;) {
                r16 = f32(v24 + 4) - r12;
                f32(v24 + 4) = r16;
                if (r16 <= 0.0f) {
                    call(f_00232AE0, 0x233090, i32(v24));
                    int32_t v31 = i32(v24);
                    r16 = call_f(f_0012F3C8, 0x2330A4, 0, Num(f32(v31 + 0x314)), Num(f32(v31 + 0x318)));
                    f32(v24 + 4) = r16;
                    v21 = i32(self + 0x34);
                }
                ++i;
                v18 = i < v21;
                v24 += 8;
                if (v18 == 0) break;
            }
        }
    } else {
        v18 = 1;
    }
    return ret_f(r16, v18);
}
DECOMP_PORT(00233008, kDiffFloatRet)

static void decomp_002330E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002330E0, 0)

static void decomp_002330E8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self) = 0x409AB8;
    call(f_003A5FD0, 0x233114, self + 4, 0, 0x30);
    i32(self + 0x34) = 0;
    return ret(self);
}
DECOMP_PORT(002330E8, 0)

static void decomp_00233130(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    call(f_00133568, 0x233150, frame.sp, self + 0x44, self + 0x54, x0);
    Num r13 = f32(frame.sp + 4);
    Num r15 = f32(frame.sp + 8);
    Num r16 = f32(frame.sp);
    Num r17 = r13 + r13;
    Num r18 = r15 + r15;
    Num r19 = f32(frame.sp + 0xC);
    Num r20 = r16 + r16;
    Num r23 = r13 * r17;
    Num r25 = r15 * r18;
    Num r26 = r16 * r20;
    Num r27 = r19 * r18;
    Num r28 = r16 * r18;
    Num r29 = r19 * r20;
    Num r31 = r19 * r17;
    Num r32 = r13 * r18;
    Num r33 = r16 * r17;
    f32(self + 0xC) = 1.0f - (r23 + r25);
    f32(self + 0x14) = r28 - r31;
    Num r43 = r33 - r27;
    f32(self + 0x10) = r33 + r27;
    f32(self + 0x20) = r32 + r29;
    f32(self + 0x2C) = 1.0f - (r26 + r23);
    f32(self + 0x1C) = 1.0f - (r26 + r25);
    f32(self + 0x18) = r43;
    f32(self + 0x24) = r28 + r31;
    f32(self + 0x28) = r32 - r29;
    return ret_f(r43, self + 0xC);
}
DECOMP_PORT(00233130, kDiffFloatRet)

static void decomp_00233200(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v18;
    int32_t v6;
    int32_t v7;
    int32_t v8;
    int32_t v13;
    v6 = i32(self + 4);
    v7 = 1;
    if (v6 != 0) {
        v8 = u16(v6 + 0x16);
        if (v8 == v7) {
            v7 = call(f_002319D8, 0x233268, self, x0);
            v18 = i32(self + 0x70);
        } else {
            if (v8 >= 2) {
                if (v8 == 2) {
                    v7 = call(f_002322C0, 0x233278, self, x0);
                    v18 = i32(self + 0x70);
                    goto L233290;
                }
                v13 = u16(v6 + 0x16);
            } else {
                if (v8 == 0) {
                    v7 = call(f_00231738, 0x233258, self, x0);
                    v18 = i32(self + 0x70);
                    goto L233290;
                }
                v13 = u16(v6 + 0x16);
            }
            v7 = call(f_00331DF0, 0x23328C, 0x409830 /* "path: unknown end behavior %d" */, v13, x0);
            v18 = i32(self + 0x70);
        }
L233290:
        if (v18 != 0) v7 = call_at(i32(i32(v18) + 0x24), 0x2332A8, v18, self + 0xC);
    }
    return ret(v7);
}
DECOMP_PORT(00233200, kDiffNoResult)

static void decomp_002332B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self) = c;
    i32(self + 4) = 0;
    int32_t v14 = i32(b + 4);
    f32(self + 0xC) = 1.0f;
    f32(self + 0x2C) = 1.0f;
    i32(self + 0x10) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x18) = 0;
    f32(self + 0x1C) = 1.0f;
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x34) = 0;
    i32(self + 8) = v14;
    i32(self + 0x3C) = -1;
    i32(self + 0x40) = 0;
    int32_t v15 = i8(c + 0x10);
    if (v15 == 0) {
        i32(self + 0x70) = 0;
    } else {
        v15 = call(f_00327968, 0x23333C, c + 0x10);
        i32(self + 0x70) = v15;
        if (v15 != 0) v15 = call_at(i32(i32(v15) + 0x20), 0x233358, v15, 0);
    }
    return ret(v15);
}
DECOMP_PORT(002332B8, kDiffNoResult)

static void decomp_00233370(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    f32(self + 0xC) = 1.0f;
    f32(self + 0x2C) = 1.0f;
    i32(self + 0x10) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x18) = 0;
    f32(self + 0x1C) = 1.0f;
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x30) = 0;
    i32(self + 4) = b;
    i32(self + 0x3C) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x34) = 0;
    uint64_t v9 = u64(b + 0x10);
    int32_t v10 = i32(b + 0x18);
    u64(self + 0x30) = v9;
    i32(self + 0x38) = v10;
    int32_t v11 = i32(self + 0x40);
    if (v11 != 0) v9 = call_at(i32(i32(v11) + 0x20), 0x2333F4, v11, 1);
    return ret(v9);
}
DECOMP_PORT(00233370, 0)

static void decomp_00233400(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 4);
    if (v6 != 0) {
        v6 = call(f_0034BF78, 0x233428, i32(self + 8), self + 0xC);
        int32_t v12 = i32(self + 0x40);
        if (v12 != 0) v6 = call_at(i32(i32(v12) + 0x18), 0x233444, v12);
    }
    return ret(v6);
}
DECOMP_PORT(00233400, kDiffNoResult)

static void decomp_00233458(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v6 = i32(self + 4);
    if (v6 != 0) {
        v6 = call(f_00230E78, 0x23347C, self, x0);
        int32_t v11 = i32(self + 0x40);
        if (v11 != 0) v6 = call_at(i32(i32(v11) + 0x24), 0x233498, v11, self + 0xC);
    }
    return ret(v6);
}
DECOMP_PORT(00233458, kDiffNoResult)

static void decomp_002334A8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self) = c;
    i32(self + 4) = 0;
    int32_t v14 = i32(b + 4);
    f32(self + 0xC) = 1.0f;
    f32(self + 0x2C) = 1.0f;
    i32(self + 0x10) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x18) = 0;
    f32(self + 0x1C) = 1.0f;
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x30) = 0;
    i32(self + 8) = v14;
    i32(self + 0x38) = 0;
    i32(self + 0x3C) = -1;
    i32(self + 0x34) = 0;
    int32_t v15 = i8(c + 0x10);
    if (v15 == 0) {
        i32(self + 0x40) = 0;
    } else {
        v15 = call(f_00327968, 0x233528, c + 0x10);
        i32(self + 0x40) = v15;
        if (v15 != 0) v15 = call_at(i32(i32(v15) + 0x20), 0x233544, v15, 0);
    }
    return ret(v15);
}
DECOMP_PORT(002334A8, kDiffNoResult)

static void decomp_00233560(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x233578, 8, 0x4097D0 /* "HermiteDroneTMH" */);
    i32(v6) = 0x409B90;
    i32(v6 + 4) = 0;
    return ret(v6);
}
DECOMP_PORT(00233560, 0)

static void decomp_00233598(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x2335B0, 0x98, 0x4097C0 /* "HermitePathTMH" */);
    return ret(call(f_00232FB0, 0x2335B8, v6));
}
DECOMP_PORT(00233598, 0)

static void decomp_002335C8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x2335E0, 8, 0x4097B0 /* "LinearDroneTMH" */);
    i32(v6) = 0x409BC0;
    i32(v6 + 4) = 0;
    return ret(v6);
}
DECOMP_PORT(002335C8, 0)

static void decomp_00233600(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x233618, 0x38, 0x4097A0 /* "LinearPathTMH" */);
    return ret(call(f_002330E8, 0x233620, v6));
}
DECOMP_PORT(00233600, 0)

static void decomp_00233630(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00233630, 0)

static void decomp_00233638(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00233638, 0)

static void decomp_00233640(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00233640, 0)

static void decomp_00233648(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v3 = i32(self);
    return ret(call_at(i32(v3 + 0x28), 0x233668, self, c, b, kKeep, v3));
}
DECOMP_PORT(00233648, 0)

static void decomp_00233678(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00233678, 0)

static void decomp_00233680(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00233680, 0)

static void decomp_00233688(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00233688, 0)

static void decomp_00233690(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00233690, 0)

static void decomp_00233698(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4084B0;
    if ((b & 1) == 0) return ret(0x4084B0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00233698, 0)

static void decomp_002336C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3D21B0) = 0;
    if ((b & 1) == 0) return ret(0x3D0000);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002336C0, kDiffNoResult)

static void decomp_002336E0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    call(f_002336C0, 0x233710, self + 0xE88, 2);
    int32_t v17 = self + 0xE84;
    if (self != -4) {
        v18 = self;
        if (self + 4 == v17) return tail(frame, f_00224E20, v18, b);
        int32_t v19 = v17 - 0x74;
        for (;;) {
            call(f_00231348, 0x233730, v19, 0);
            call(f_00231348, 0x23373C, v17 - 0xE8, 0);
            call(f_00231348, 0x233748, v17 - 0x15C, 0);
            call(f_00231348, 0x233754, v17 - 0x1D0, 0);
            call(f_00231348, 0x233760, v17 - 0x244, 0);
            call(f_00231348, 0x23376C, v17 - 0x2B8, 0);
            call(f_00231348, 0x233778, v17 - 0x32C, 0);
            call(f_00231348, 0x233784, v17 - 0x3A0, 0);
            call(f_00231348, 0x233790, v17 - 0x414, 0);
            call(f_00231348, 0x23379C, v17 - 0x488, 0);
            call(f_00231348, 0x2337A8, v17 - 0x4FC, 0);
            call(f_00231348, 0x2337B4, v17 - 0x570, 0);
            call(f_00231348, 0x2337C0, v17 - 0x5E4, 0);
            call(f_00231348, 0x2337CC, v17 - 0x658, 0);
            call(f_00231348, 0x2337D8, v17 - 0x6CC, 0);
            v17 -= 0x740;
            call(f_00231348, 0x2337E8, v17, 0);
            v19 = v17 - 0x74;
            if (self + 4 == v17) break;
        }
    }
    v18 = self;
    return tail(frame, f_00224E20, v18, b);
}
DECOMP_PORT(002336E0, 0)

static void decomp_00233818(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x409B90;
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00233818, 0)

static void decomp_00233830(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v13;
    int32_t v77;
    int32_t v88;
    int32_t i;
    int32_t v35;
    int32_t v42;
    int32_t v43;
    int32_t v51;
    int32_t v53;
    v13 = i32(self + 0xE84);
    if (v13 >= 0x20) {
        call(f_00331DF0, 0x233874, 0x409AF8 /* "path: exceeded total drone limit" */, b, c);
        v13 = i32(self + 0xE84);
    }
    i = 0;
    call(f_002332B8, 0x23389C, self + v13 * 0x74 + 4, b, c);
    v35 = i32(self + 0xE84);
    v42 = i32(v35 * 0x74 + self + 4);
    if (i32(self + 0x1148) > 0) {
        v43 = self + 0xE88;
        for (;;) {
            if (call(f_003A72D8, 0x2338CC, v42, v43) == 0) {
                if (v43 == 0) break;
                v51 = i32(v43 + 0x50);
                goto L233950;
            }
            ++i;
            v43 += 0x58;
            if (i >= i32(self + 0x1148)) break;
        }
    }
    v53 = i32(self + 0x1148);
    if (v53 >= 8) {
        call(f_00331DF0, 0x233914, 0x409B20 /* "path: exceeded pool limit (%d)" */, 8);
        v53 = i32(self + 0x1148);
    }
    v43 = v53 * 0x58 + self + 0xE88;
    call(f_003A7C70, 0x233934, v43, i32(v35 * 0x74 + self + 4), 0x10);
    i8(v43 + 0xF) = 0;
    i32(v43 + 0x50) = 0;
    i32(v43 + 0x54) = 0;
    i32(self + 0x1148) = i32(self + 0x1148) + 1;
    v51 = i32(v43 + 0x50);
L233950:
    v77 = v51 * 4;
    if (v51 + 1 >= 9) {
        call(f_00331DF0, 0x233970, 0x409B40 /* "path: exceeded pool_object limit of %d" */, 8);
        v51 = i32(v43 + 0x50);
        v77 = v51 * 4;
    }
    i32(v43 + v77 + 0x10) = v35 * 0x74 + self + 4;
    i32(v43 + 0x50) = v51 + 1;
    v88 = i32(self + 0xE84);
    i32(self + 0xE84) = v88 + 1;
    return ret(v88 + 1);
}
DECOMP_PORT(00233830, 0)

static void decomp_002339B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002339B8, 0)

static void decomp_002339C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3D21AC) = 0;
    if ((b & 1) == 0) return ret(0x3D0000);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002339C0, kDiffNoResult)

static void decomp_002339E0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    call(f_002339C0, 0x233A10, self + 0x1108, 2);
    int32_t v17 = self + 0x1104;
    if (self != -4) {
        v18 = self;
        if (self + 4 == v17) return tail(frame, f_00224E20, v18, b);
        int32_t v19 = v17 - 0x44;
        for (;;) {
            call(f_00230E20, 0x233A30, v19, 0);
            call(f_00230E20, 0x233A3C, v17 - 0x88, 0);
            call(f_00230E20, 0x233A48, v17 - 0xCC, 0);
            call(f_00230E20, 0x233A54, v17 - 0x110, 0);
            call(f_00230E20, 0x233A60, v17 - 0x154, 0);
            call(f_00230E20, 0x233A6C, v17 - 0x198, 0);
            call(f_00230E20, 0x233A78, v17 - 0x1DC, 0);
            call(f_00230E20, 0x233A84, v17 - 0x220, 0);
            call(f_00230E20, 0x233A90, v17 - 0x264, 0);
            call(f_00230E20, 0x233A9C, v17 - 0x2A8, 0);
            call(f_00230E20, 0x233AA8, v17 - 0x2EC, 0);
            call(f_00230E20, 0x233AB4, v17 - 0x330, 0);
            call(f_00230E20, 0x233AC0, v17 - 0x374, 0);
            call(f_00230E20, 0x233ACC, v17 - 0x3B8, 0);
            call(f_00230E20, 0x233AD8, v17 - 0x3FC, 0);
            v17 -= 0x440;
            call(f_00230E20, 0x233AE8, v17, 0);
            v19 = v17 - 0x44;
            if (self + 4 == v17) break;
        }
    }
    v18 = self;
    return tail(frame, f_00224E20, v18, b);
}
DECOMP_PORT(002339E0, 0)

static void decomp_00233B18(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x409BC0;
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00233B18, 0)

static void decomp_00233B30(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v13;
    int32_t v77;
    int32_t v88;
    int32_t i;
    int32_t v35;
    int32_t v42;
    int32_t v43;
    int32_t v51;
    int32_t v53;
    v13 = i32(self + 0x1104);
    if (v13 >= 0x40) {
        call(f_00331DF0, 0x233B74, 0x409AF8 /* "path: exceeded total drone limit" */, b, c);
        v13 = i32(self + 0x1104);
    }
    i = 0;
    call(f_002334A8, 0x233B9C, self + v13 * 0x44 + 4, b, c);
    v35 = i32(self + 0x1104);
    v42 = i32(v35 * 0x44 + self + 4);
    if (i32(self + 0x15C8) > 0) {
        v43 = self + 0x1108;
        for (;;) {
            if (call(f_003A72D8, 0x233BCC, v42, v43) == 0) {
                if (v43 == 0) break;
                v51 = i32(v43 + 0x90);
                goto L233C50;
            }
            ++i;
            v43 += 0x98;
            if (i >= i32(self + 0x15C8)) break;
        }
    }
    v53 = i32(self + 0x15C8);
    if (v53 >= 8) {
        call(f_00331DF0, 0x233C14, 0x409B20 /* "path: exceeded pool limit (%d)" */, 8);
        v53 = i32(self + 0x15C8);
    }
    v43 = v53 * 0x98 + self + 0x1108;
    call(f_003A7C70, 0x233C34, v43, i32(v35 * 0x44 + self + 4), 0x10);
    i8(v43 + 0xF) = 0;
    i32(v43 + 0x90) = 0;
    i32(v43 + 0x94) = 0;
    i32(self + 0x15C8) = i32(self + 0x15C8) + 1;
    v51 = i32(v43 + 0x90);
L233C50:
    v77 = v51 * 4;
    if (v51 + 1 >= 0x11) {
        call(f_00331DF0, 0x233C70, 0x409B40 /* "path: exceeded pool_object limit of %d" */, 0x10);
        v51 = i32(v43 + 0x90);
        v77 = v51 * 4;
    }
    i32(v43 + v77 + 0x10) = v35 * 0x44 + self + 4;
    i32(v43 + 0x90) = v51 + 1;
    v88 = i32(self + 0x1104);
    i32(self + 0x1104) = v88 + 1;
    return ret(v88 + 1);
}
DECOMP_PORT(00233B30, 0)

static void decomp_00233CB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00233CB8, 0)

static void decomp_00233CC0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (i32(self + 4) == 0) {
        int32_t v18 = call(f_0012E870, 0x233D00, 0x15CC, 0x409AE8 /* "DroneManager" */);
        int32_t v26 = v18 + 4;
        i32(v18) = 0x409C20;
        int32_t v27 = 0x3F;
        for (;;) {
            i32(v26 + 4) = 0;
            i32(v26 + 0x40) = 0;
            i32(v26 + 0x84) = 0;
            i32(v26 + 0x48) = 0;
            i32(v26 + 0xC8) = 0;
            i32(v26 + 0x8C) = 0;
            i32(v26 + 0x10C) = 0;
            i32(v26 + 0xD0) = 0;
            i32(v26 + 0x150) = 0;
            i32(v26 + 0x114) = 0;
            i32(v26 + 0x194) = 0;
            i32(v26 + 0x158) = 0;
            i32(v26 + 0x1D8) = 0;
            i32(v26 + 0x19C) = 0;
            i32(v26 + 0x21C) = 0;
            int32_t v42 = v26 + 0x3FC;
            i32(v26 + 0x1E0) = 0;
            v27 -= 0x10;
            i32(v26 + 0x260) = 0;
            i32(v26 + 0x224) = 0;
            i32(v26 + 0x2A4) = 0;
            i32(v26 + 0x268) = 0;
            i32(v26) = 0;
            i32(v26 + 0x44) = 0;
            i32(v26 + 0x88) = 0;
            i32(v26 + 0xCC) = 0;
            i32(v26 + 0x110) = 0;
            i32(v26 + 0x154) = 0;
            i32(v26 + 0x198) = 0;
            i32(v26 + 0x1DC) = 0;
            i32(v26 + 0x220) = 0;
            i32(v26 + 0x264) = 0;
            i32(v26 + 0x2A8) = 0;
            i32(v26 + 0x2E8) = 0;
            i32(v26 + 0x2AC) = 0;
            i32(v26 + 0x2EC) = 0;
            i32(v26 + 0x32C) = 0;
            i32(v26 + 0x2F0) = 0;
            i32(v26 + 0x370) = 0;
            i32(v26 + 0x334) = 0;
            i32(v26 + 0x3B4) = 0;
            i32(v26 + 0x378) = 0;
            i32(v26 + 0x3F8) = 0;
            i32(v26 + 0x330) = 0;
            i32(v26 + 0x374) = 0;
            i32(v26 + 0x3B8) = 0;
            i32(v26 + 0x3BC) = 0;
            i32(v26 + 0x3FC) = 0;
            i32(v42 + 0x40) = 0;
            v26 += 0x440;
            i32(v42 + 4) = 0;
            if (v27 == -1) {
                i32(v18 + 0x1104) = 0;
                i32(0x3D21AC) = v18 + 0x1108;
                i32(v18 + 0x15C8) = 0;
                i32(self + 4) = v18;
                call(f_00359280, 0x233E48, b, v18);
                break;
            }
        }
    }
    return ret(call(f_00233B30, 0x233E58, i32(self + 4), c, c + 0x2C));
}
DECOMP_PORT(00233CC0, 0)

static void decomp_00233E78(void) {
    Frame frame(0x10);
    int32_t v10 = result();
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    if (v4 != 0) v10 = call_at(i32(i32(v4) + 0x14), 0x233E9C, v4, 0);
    return ret(v10);
}
DECOMP_PORT(00233E78, 0)

static void decomp_00233EA8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00233EA8, 0)

static void decomp_00233EB0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00233EB0, 0)

static void decomp_00233EB8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (i32(self + 4) == 0) {
        int32_t v18 = call(f_0012E870, 0x233EF8, 0x114C, 0x409AE8 /* "DroneManager" */);
        int32_t v26 = v18 + 4;
        i32(v18) = 0x409C38;
        int32_t v27 = 0x1F;
        for (;;) {
            i32(v26 + 4) = 0;
            i32(v26 + 0x70) = 0;
            i32(v26 + 0xE4) = 0;
            i32(v26 + 0x78) = 0;
            i32(v26 + 0x158) = 0;
            i32(v26 + 0xEC) = 0;
            i32(v26 + 0x1CC) = 0;
            i32(v26 + 0x160) = 0;
            i32(v26 + 0x240) = 0;
            i32(v26 + 0x1D4) = 0;
            i32(v26 + 0x2B4) = 0;
            i32(v26 + 0x248) = 0;
            i32(v26 + 0x328) = 0;
            i32(v26 + 0x2BC) = 0;
            i32(v26 + 0x39C) = 0;
            int32_t v42 = v26 + 0x6CC;
            i32(v26 + 0x330) = 0;
            v27 -= 0x10;
            i32(v26 + 0x410) = 0;
            i32(v26 + 0x3A4) = 0;
            i32(v26 + 0x484) = 0;
            i32(v26 + 0x418) = 0;
            i32(v26) = 0;
            i32(v26 + 0x74) = 0;
            i32(v26 + 0xE8) = 0;
            i32(v26 + 0x15C) = 0;
            i32(v26 + 0x1D0) = 0;
            i32(v26 + 0x244) = 0;
            i32(v26 + 0x2B8) = 0;
            i32(v26 + 0x32C) = 0;
            i32(v26 + 0x3A0) = 0;
            i32(v26 + 0x414) = 0;
            i32(v26 + 0x488) = 0;
            i32(v26 + 0x4F8) = 0;
            i32(v26 + 0x48C) = 0;
            i32(v26 + 0x4FC) = 0;
            i32(v26 + 0x56C) = 0;
            i32(v26 + 0x500) = 0;
            i32(v26 + 0x5E0) = 0;
            i32(v26 + 0x574) = 0;
            i32(v26 + 0x654) = 0;
            i32(v26 + 0x5E8) = 0;
            i32(v26 + 0x6C8) = 0;
            i32(v26 + 0x570) = 0;
            i32(v26 + 0x5E4) = 0;
            i32(v26 + 0x658) = 0;
            i32(v26 + 0x65C) = 0;
            i32(v26 + 0x6CC) = 0;
            i32(v42 + 0x70) = 0;
            v26 += 0x740;
            i32(v42 + 4) = 0;
            if (v27 == -1) {
                i32(v18 + 0xE84) = 0;
                i32(0x3D21B0) = v18 + 0xE88;
                i32(v18 + 0x1148) = 0;
                i32(self + 4) = v18;
                call(f_00359280, 0x234040, b, v18);
                break;
            }
        }
    }
    return ret(call(f_00233830, 0x234050, i32(self + 4), c, c + 0x2C));
}
DECOMP_PORT(00233EB8, 0)

static void decomp_00234070(void) {
    Frame frame(0x10);
    int32_t v10 = result();
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    if (v4 != 0) v10 = call_at(i32(i32(v4) + 0x14), 0x234094, v4, 0);
    return ret(v10);
}
DECOMP_PORT(00234070, 0)

static void decomp_002340A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002340A0, 0)

static void decomp_002340A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002340A8, 0)

static void decomp_002340B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002340B0, 0)

static void decomp_002340B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002340B8, 0)

static void decomp_002340C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002340C0, 0)

static void decomp_002340C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4084E0;
    if ((b & 1) == 0) return ret(0x4084E0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002340C8, 0)

static void decomp_002340F0(void) {
    return ret(3);
}
DECOMP_PORT(002340F0, 0)

static void decomp_002340F8(void) {
    return ret(3);
}
DECOMP_PORT(002340F8, 0)

static void decomp_00234100(void) {
    Frame frame(0x70);
    int32_t v16 = result();
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v11 = i32(self + 0x15C8);
    int32_t v12 = 0;
    if (v11 > 0) {
        v16 = v12 * 0x98;
        for (;;) {
            int32_t v17 = v16 + self + 0x1108;
            int32_t i = 0;
            if (i32(v17 + 0x94) <= 0) {
                v20 = v12 + 1;
            } else {
                v20 = v12 + 1;
                int32_t v22 = i * 4;
                for (;;) {
                    ++i;
                    call(f_00233400, 0x234168, i32(v17 + v22 + 0x50));
                    v22 = i * 4;
                    if (i >= i32(v17 + 0x94)) {
                        v11 = i32(self + 0x15C8);
                        break;
                    }
                }
            }
            v12 = v20;
            v16 = v12 * 0x98;
            if (v12 >= v11) break;
        }
    }
    return ret(v16);
}
DECOMP_PORT(00234100, 0)

static void decomp_002341B8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v32;
    Num r14 = call_f(f_002114B0, 0x2341E4);
    int32_t v20 = 0;
    if (!(abs(r14) <= 1.1920929e-07f)) {
        int32_t v24 = i32(self + 0x15C8);
        int32_t v25 = 0;
        if (v24 > 0) {
            v20 = v25 * 0x98;
            for (;;) {
                int32_t v29 = v20 + self + 0x1108;
                int32_t i = 0;
                if (i32(v29 + 0x94) <= 0) {
                    v32 = v25 + 1;
                } else {
                    v32 = v25 + 1;
                    int32_t v34 = i * 4;
                    for (;;) {
                        ++i;
                        call(f_00233458, 0x23425C, i32(v29 + v34 + 0x50), r14);
                        v34 = i * 4;
                        if (i >= i32(v29 + 0x94)) {
                            v24 = i32(self + 0x15C8);
                            break;
                        }
                    }
                }
                v25 = v32;
                v20 = v25 * 0x98;
                if (v25 >= v24) break;
            }
        }
    } else {
        v20 = 1;
    }
    return ret(v20);
}
DECOMP_PORT(002341B8, 0)

static void decomp_002342B0(void) {
    Frame frame(0x70);
    int32_t v16 = result();
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v11 = i32(self + 0x1148);
    int32_t v12 = 0;
    if (v11 > 0) {
        v16 = v12 * 0x58;
        for (;;) {
            int32_t v17 = v16 + self + 0xE88;
            int32_t i = 0;
            if (i32(v17 + 0x54) <= 0) {
                v20 = v12 + 1;
            } else {
                v20 = v12 + 1;
                int32_t v22 = i * 4;
                for (;;) {
                    ++i;
                    call(f_002313A0, 0x234318, i32(v17 + v22 + 0x30));
                    v22 = i * 4;
                    if (i >= i32(v17 + 0x54)) {
                        v11 = i32(self + 0x1148);
                        break;
                    }
                }
            }
            v12 = v20;
            v16 = v12 * 0x58;
            if (v12 >= v11) break;
        }
    }
    return ret(v16);
}
DECOMP_PORT(002342B0, 0)

static void decomp_00234368(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v32;
    Num r14 = call_f(f_002114B0, 0x234394);
    int32_t v20 = 0;
    if (!(abs(r14) <= 1.1920929e-07f)) {
        int32_t v24 = i32(self + 0x1148);
        int32_t v25 = 0;
        if (v24 > 0) {
            v20 = v25 * 0x58;
            for (;;) {
                int32_t v29 = v20 + self + 0xE88;
                int32_t i = 0;
                if (i32(v29 + 0x54) <= 0) {
                    v32 = v25 + 1;
                } else {
                    v32 = v25 + 1;
                    int32_t v34 = i * 4;
                    for (;;) {
                        ++i;
                        call(f_00233200, 0x23440C, i32(v29 + v34 + 0x30), r14);
                        v34 = i * 4;
                        if (i >= i32(v29 + 0x54)) {
                            v24 = i32(self + 0x1148);
                            break;
                        }
                    }
                }
                v25 = v32;
                v20 = v25 * 0x58;
                if (v25 >= v24) break;
            }
        }
    } else {
        v20 = 1;
    }
    return ret(v20);
}
DECOMP_PORT(00234368, 0)

static void decomp_00234460(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00234460, 0)

static void decomp_00234468(void) {
    return ret(-1);
}
DECOMP_PORT(00234468, 0)
