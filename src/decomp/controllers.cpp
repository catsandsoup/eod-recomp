// Controllers: buttons, sticks, rumble and which player holds which.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/view.h"

extern "C" {
void f_00119290(void), f_00134708(void), f_00179C40(void), f_00179CE8(void), f_0017AEC8(void), f_0017AF58(void), f_0017D338(void);
void f_00189380(void), f_00189648(void), f_0018A608(void), f_001A4CB8(void), f_001A5840(void), f_001A59D0(void), f_001A63F8(void);
void f_001A6F78(void), f_001A8C30(void), f_001A9018(void), f_001A93B8(void), f_001A9758(void), f_001A9E58(void), f_001AA038(void);
void f_001AA100(void), f_00210F98(void), f_002CE240(void), f_00331AB8(void), f_00331DF0(void), f_003332D0(void), f_00337718(void);
void f_0033C2B0(void), f_0033C4C0(void), f_003A2E28(void), f_003A3CC8(void), f_003A5FD0(void), f_003A72D8(void);
}

using namespace decomp_lang;

static void decomp_001A6558(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_0017D338, self, b, c);
}
DECOMP_PORT(001A6558, 0)

static void decomp_001A6560(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    return tail(f_00189648, self, b, c, d, e);
}
DECOMP_PORT(001A6560, 0)

static void decomp_001A6568(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1A657C, 0x4827D8);
    Num r10 = f32(0x3F0FF4);
    f32(0x4827D0) = r10;
    i32(0x4827CC) = (int32_t)0xFFFF0000u;
    f32(0x4827D4) = r10;
    return ret_f(r10, (int32_t)0xFFFF0000u);
}
DECOMP_PORT(001A6568, kDiffFloatRet)

static void decomp_001A65B0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v12;
    call(f_00189380, 0x1A65CC, self, b);
    v12 = i32(self + 4);
    if (i32(self + 0x1C7C) == 0) {
        v18 = 0;
        if (i32(self + 0x1C10) >= 3) goto L1A65F0;
    }
    v18 = 0x40;
L1A65F0:
    i32(b + v12 + 0x280) = v18;
    return ret(v18);
}
DECOMP_PORT(001A65B0, 0)

static void decomp_001A6608(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_0018A608, 0x1A6618, self, b));
}
DECOMP_PORT(001A6608, 0)

static void decomp_001A6628(void) {
    // reads register 2 on entry: v3
    return ret_f(0.9f);
}
DECOMP_PORT(001A6628, kDiffFloatRet)

static void decomp_001A6640(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v11
    f32(self) = f32(b) * x0;
    f32(self + 4) = f32(b + 4) * x0;
    f32(self + 8) = f32(b + 8) * x0;
    f32(self + 0xC) = f32(b + 0xC) * x0;
    return;
}
DECOMP_PORT(001A6640, kDiffNoResult)

static void decomp_001A6678(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v34;
    if (i32(self + 0x1C68) != 0) {
        v34 = i32(self + 0x1C0C);
    } else {
        int32_t v7 = call(f_002CE240, 0x1A669C);
        if (!(0.5f < to_float(v7 - i32(self + 0x1C74)) * 0.001f)) {
            v34 = i32(self + 0x1C0C);
        } else {
            call(f_001A63F8, 0x1A66E0, self);
            call(f_001A4CB8, 0x1A66E8, self);
            call(f_001A59D0, 0x1A66F0, self);
            v34 = i32(self + 0x1C0C);
        }
    }
    if (i32(v34 + 0x54) != 0) {
        call(f_001A5840, 0x1A6708, self);
        v34 = i32(self + 0x1C0C);
        i32(v34 + 0x54) = 0;
    }
    return ret(v34);
}
DECOMP_PORT(001A6678, kDiffNoResult)

static void decomp_001A6720(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1B60));
}
DECOMP_PORT(001A6720, kDiffFloatRet)

static void decomp_001A6728(void) {
    const int32_t self = arg(0);
    i32(self + 0x1C10) = 1;
    i32(i32(self + 0x1C0C)) = (int32_t)0xFFF0BDC1u;
    f32(self + 0x108) = -1.0f;
    return ret((int32_t)0xFFF0BDC1u);
}
DECOMP_PORT(001A6728, 0)

static void decomp_001A6750(void) {
    Frame frame(0x20);
    return ret(call(f_002CE240, 0x1A6764));
}
DECOMP_PORT(001A6750, 0)

static void decomp_001A6778(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v25;
    if (i32(self + 0x1C10) <= 0) {
        int32_t v27 = call(f_00210F98, 0x1A67F8);
        v25 = 0;
        if (v27 == 1) {
            int32_t v34 = call(f_00337718, 0x1A6810);
            v25 = v34 - i32(self + 0x20BC) < 0x7D1 ? 0 : v27;
        }
    } else {
        int32_t v9 = call(f_002CE240, 0x1A67A4);
        int32_t v24 = 1;
        if (!(2.0f < to_float(v9 - i32(i32(self + 0x1C0C))) * 0.001f)) v24 = 0;
        v25 = v24;
    }
    return ret(v25);
}
DECOMP_PORT(001A6778, 0)

static void decomp_001A6840(void) {
    const int32_t self = arg(0);
    i32(self + 8) = 0;
    i32(self + 4) = 0;
    i32(self) = 0;
    return ret(self);
}
DECOMP_PORT(001A6840, 0)

static void decomp_001A6858(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v22 = 1;
    Num r24 = to_float(call(f_002CE240, 0x1A6874) - self) * 0.001f - 0.7f;
    f32(b) = r24;
    if (!(0.0f < r24)) v22 = 0;
    return ret_f(r24, v22);
}
DECOMP_PORT(001A6858, kDiffFloatRet)

static void decomp_001A68D8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r1 = f32(b + 8);
    Num r4 = f32(b);
    Num r7 = f32(b + 4);
    Num r11 = f32(c + 4);
    Num r18 = f32(d + 4);
    Num r20 = (f32(c) - r4) * f32(d);
    f32(frame.sp + 8) = r1 + (f32(c + 8) - r1) * f32(d + 8);
    f32(frame.sp) = r4 + r20;
    f32(frame.sp + 4) = r7 + (r11 - r7) * r18;
    int32_t v26 = i32(frame.sp + 8);
    u64(self) = u64(frame.sp);
    i32(self + 8) = v26;
    return ret_f(r20, self);
}
DECOMP_PORT(001A68D8, kDiffFloatRet)

static void decomp_001A6958(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r8;
    int32_t v6;
    i32(self + 0x1C68) = 0;
    call(f_00337718, 0x1A6970);
    v6 = result();
    r8 = result_f();
    i32(self + 0x1C74) = v6;
    return ret_f(r8, v6);
}
DECOMP_PORT(001A6958, kDiffFloatRet)

static void decomp_001A6988(void) {
    const int32_t self = arg(0);
    i32(self + 0x1C68) = 1;
    return ret(1);
}
DECOMP_PORT(001A6988, 0)

static void decomp_001A6998(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x20C0));
}
DECOMP_PORT(001A6998, 0)

static void decomp_001A69A0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x20C0) ^ 1);
}
DECOMP_PORT(001A69A0, 0)

static void decomp_001A69B0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x20C0) ^ 1);
}
DECOMP_PORT(001A69B0, 0)

static void decomp_001A69C0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x20C0));
}
DECOMP_PORT(001A69C0, 0)

static void decomp_001A69C8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r130;
    Num r136;
    Num r137;
    Num r138;
    Num r142;
    int32_t v18;
    int32_t v21;
    Num r151;
    Num r26;
    Num r154;
    Num r155;
    Num r156;
    Num r157;
    Num r158;
    Num r159;
    Num r33;
    Num r163;
    Num r164;
    Num r165;
    Num r38;
    Num r166;
    Num r40;
    Num r41;
    Num r42;
    Num r167;
    Num r168;
    Num r172;
    Num r173;
    int32_t v49;
    Num r187;
    Num r192;
    Num r67;
    Num r68;
    Num r69;
    Num r70;
    Num r73;
    Num r78;
    Num r97;
    Num r98;
    Num r99;
    Num r100;
    Num r103;
    Num r108;
    Num r110;
    Num r112;
    Num r118;
    Num r124;
    Num r125;
    Num r126;
    call(f_00179C40, 0x1A69F4, self, b);
    v18 = i32(b + 0x10);
    u64(self + 0x9C) = u64(b + 8);
    i32(self + 0xA4) = v18;
    v21 = i32(b + 0x1C);
    u64(self + 0xA8) = u64(b + 0x14);
    i32(self + 0xB0) = v21;
    r26 = f32(self + 0x9C);
    r33 = f32(self + 0xA8) - r26;
    f32(frame.sp) = r33;
    r38 = f32(self + 0xAC) - f32(self + 0xA0);
    f32(frame.sp + 4) = r38;
    r40 = f32(self + 0xA4);
    r41 = f32(self + 0xB0);
    f32(frame.sp + 0x10) = r26 + r33 * 0.5f;
    r42 = r41 - r40;
    f32(frame.sp + 8) = r42;
    f32(frame.sp + 0x14) = f32(self + 0xA0) + r38 * 0.5f;
    f32(frame.sp + 0x18) = f32(self + 0xA4) + r42 * 0.5f;
    v49 = i32(frame.sp + 8);
    u64(self + 0x64) = u64(frame.sp);
    i32(self + 0x6C) = v49;
    i32(self + 0x70) = 0;
    f32(self + 0x74) = 1.0f;
    i32(self + 0x78) = 0;
    if (self + 0x7C != self + 0x64 && self + 0x7C != self + 0x70) {
        f32(self + 0x7C) = f32(self + 0x68) * f32(self + 0x78) - f32(self + 0x6C) * 1.0f;
        f32(self + 0x80) = f32(self + 0x6C) * f32(self + 0x70) - f32(self + 0x64) * f32(self + 0x78);
        f32(self + 0x84) = f32(self + 0x64) * f32(self + 0x74) - f32(self + 0x68) * f32(self + 0x70);
    } else {
        r67 = f32(self + 0x68);
        r68 = f32(self + 0x78);
        r69 = f32(self + 0x6C);
        r70 = f32(self + 0x70);
        r73 = f32(self + 0x64);
        f32(self + 0x7C) = r67 * r68 - r69 * 1.0f;
        f32(self + 0x84) = r73 * 1.0f - r67 * r70;
        f32(self + 0x80) = r69 * r70 - r73 * r68;
    }
    if (self + 0x70 == self + 0x7C) {
        r78 = f32(self + 0x84);
    } else {
        if (self + 0x70 != self + 0x64) {
            f32(self + 0x70) = f32(self + 0x80) * f32(self + 0x6C) - f32(self + 0x84) * f32(self + 0x68);
            f32(self + 0x74) = f32(self + 0x84) * f32(self + 0x64) - f32(self + 0x7C) * f32(self + 0x6C);
            f32(self + 0x78) = f32(self + 0x7C) * f32(self + 0x68) - f32(self + 0x80) * f32(self + 0x64);
            goto L1A6C04;
        }
        r78 = f32(self + 0x84);
    }
    r97 = f32(self + 0x68);
    r98 = f32(self + 0x80);
    r99 = f32(self + 0x6C);
    r100 = f32(self + 0x64);
    r103 = f32(self + 0x7C);
    f32(self + 0x70) = r98 * r99 - r78 * r97;
    f32(self + 0x78) = r103 * r97 - r98 * r100;
    f32(self + 0x74) = r78 * r100 - r103 * r99;
L1A6C04:
    r108 = f32(self + 0x6C);
    r110 = f32(self + 0x64);
    r112 = f32(self + 0x68);
    r118 = rsqrt(1.0f, r110 * r110 + r112 * r112 + r108 * r108);
    f32(self + 0x64) = r110 * r118;
    f32(self + 0x68) = f32(self + 0x68) * r118;
    f32(self + 0x6C) = f32(self + 0x6C) * r118;
    r124 = f32(self + 0x70);
    r125 = f32(self + 0x78);
    r126 = f32(self + 0x74);
    r130 = rsqrt(1.0f, r124 * r124 + r126 * r126 + r125 * r125);
    f32(self + 0x70) = r124 * r130;
    f32(self + 0x74) = f32(self + 0x74) * r130;
    f32(self + 0x78) = f32(self + 0x78) * r130;
    r136 = f32(self + 0x7C);
    r137 = f32(self + 0x84);
    r138 = f32(self + 0x80);
    r142 = rsqrt(1.0f, r136 * r136 + r138 * r138 + r137 * r137);
    f32(self + 0x7C) = r136 * r142;
    f32(self + 0x80) = f32(self + 0x80) * r142;
    f32(self + 0x84) = f32(self + 0x84) * r142;
    call(f_0017AF58, 0x1A6CD0, self, frame.sp + 0x10);
    r151 = f32(self + 0x88);
    r154 = f32(self + 0x84);
    r155 = f32(self + 0x9C) - r151;
    r156 = f32(self + 0x64);
    r157 = f32(self + 0x68);
    r158 = f32(self + 0xA8);
    f32(frame.sp + 0x20) = r155;
    r159 = r158 - r151;
    r163 = f32(self + 0x6C);
    r164 = f32(self + 0xA0) - f32(self + 0x8C);
    r165 = f32(self + 0x70);
    r166 = f32(self + 0x74);
    r167 = f32(self + 0x78);
    r168 = f32(self + 0x7C);
    f32(frame.sp + 0x24) = r164;
    r172 = f32(self + 0x80);
    r173 = f32(self + 0xA4) - f32(self + 0x90);
    f32(frame.sp + 0x30) = r159;
    f32(frame.sp + 0x20) = r155 * r156 + r164 * r157 + r173 * r163;
    f32(frame.sp + 0x24) = r155 * r165 + r164 * r166 + r173 * r167;
    f32(frame.sp + 0x28) = r155 * r168 + r164 * r172 + r173 * r154;
    r187 = f32(self + 0xAC) - f32(self + 0x8C);
    f32(frame.sp + 0x34) = r187;
    r192 = f32(self + 0xB0) - f32(self + 0x90);
    f32(frame.sp + 0x30) = r159 * r156 + r187 * r157 + r192 * r163;
    f32(frame.sp + 0x34) = r159 * r165 + r187 * r166 + r192 * r167;
    f32(frame.sp + 0x38) = r159 * r168 + r187 * r172 + r192 * r154;
    return ret_f(r192, self + 0x88);
}
DECOMP_PORT(001A69C8, kDiffFloatRet)

static void decomp_001A6DD0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v30;
    Num r1 = f32(self + 0x9C);
    Num r4 = f32(self + 0xA4);
    Num r5 = f32(self + 0xA8);
    Num r7 = f32(c + 8);
    Num r8 = f32(self + 0xB0);
    Num r9 = r5 - r1;
    Num r10 = f32(c);
    Num r11 = r7 - r4;
    Num r13 = f32(b + 8);
    Num r14 = r8 - r4;
    Num r15 = f32(b);
    Num r16 = r10 - r1;
    Num r20 = r1 - r5;
    f32(frame.sp + 0x30) = r9;
    Num r21 = r15 - r1;
    f32(frame.sp) = r14;
    Num r22 = r13 - r4;
    f32(frame.sp + 0x20) = r16;
    f32(frame.sp + 4) = r20;
    f32(frame.sp + 0x10) = r21;
    f32(frame.sp + 0x14) = r22;
    f32(frame.sp + 0x24) = r11;
    f32(frame.sp + 0x34) = r14;
    if (0.0f < r9 * r16 + r14 * r11) {
        r1 = r10 - r5;
        Num r24 = r7 - r8;
        f32(frame.sp + 0x40) = r1;
        f32(frame.sp + 0x44) = r24;
        if (r9 * r1 + r14 * r24 < 0.0f) {
            r1 = r21 * r14 + r22 * r20;
            v30 = 0;
            if (!(0.0f < r1)) return ret_f(r1, v30);
            r1 = r16 * r14 + r11 * r20;
            if (!(r1 < 0.0f)) return ret_f(r1, v30);
            v30 = 1;
            return ret_f(r1, v30);
        }
    }
    v30 = 0;
    return ret_f(r1, v30);
}
DECOMP_PORT(001A6DD0, kDiffFloatRet)

static void decomp_001A6EA8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1A6EBC, 0x4827F8);
    Num r10 = f32(0x3F0FF4);
    f32(0x4827F0) = r10;
    f32(0x4827F4) = r10;
    return ret_f(r10, 0x480000);
}
DECOMP_PORT(001A6EA8, kDiffFloatRet)

static void decomp_001A6EE0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017AEC8, 0x1A6EF4, self);
    i32(self + 0x98) = 0x3FB310;
    return ret(self);
}
DECOMP_PORT(001A6EE0, 0)

static void decomp_001A6F18(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0xA4);
    u64(frame.sp) = u64(self + 0x9C);
    i32(frame.sp + 8) = v4;
    u64(self + 0x9C) = u64(self + 0xA8);
    i32(self + 0xA4) = i32(self + 0xB0);
    uint64_t v7 = u64(frame.sp);
    int32_t v8 = i32(frame.sp + 8);
    u64(self + 0xA8) = v7;
    i32(self + 0xB0) = v8;
    return ret(v7);
}
DECOMP_PORT(001A6F18, 0)

static void decomp_001A6F70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00179CE8, self, b);
}
DECOMP_PORT(001A6F70, 0)

static void decomp_001A6F78(void) {
    Frame frame(0xC00);
    if (i32(0x3CE7D0) == 0) {
        call(f_003A5FD0, 0x1A6FC4, frame.sp, 0, 0x18);
        i32(frame.sp) = 0x3FB360 /* "Joy AX+" */;
        i32(frame.sp + 4) = 0x3FB368 /* "JoyAXPlus" */;
        i32(frame.sp + 8) = 2;
        i32(frame.sp + 0xC) = 0x10;
        call(f_003A5FD0, 0x1A6FFC, frame.sp + 0x18, 0, 0x18);
        i32(frame.sp + 0x18) = 0x3FB378 /* "Joy AY+" */;
        i32(frame.sp + 0x1C) = 0x3FB380 /* "JoyAYPlus" */;
        i32(frame.sp + 0x20) = 2;
        i32(frame.sp + 0x24) = 0x11;
        call(f_003A5FD0, 0x1A7034, frame.sp + 0x30, 0, 0x18);
        i32(frame.sp + 0x30) = 0x3FB390 /* "Joy BX+" */;
        i32(frame.sp + 0x34) = 0x3FB398 /* "JoyBXPlus" */;
        i32(frame.sp + 0x38) = 2;
        i32(frame.sp + 0x3C) = 0x12;
        call(f_003A5FD0, 0x1A706C, frame.sp + 0x48, 0, 0x18);
        i32(frame.sp + 0x48) = 0x3FB3A8 /* "Joy BY+" */;
        i32(frame.sp + 0x4C) = 0x3FB3B0 /* "JoyBYPlus" */;
        i32(frame.sp + 0x50) = 2;
        i32(frame.sp + 0x54) = 0x13;
        call(f_003A5FD0, 0x1A70A4, frame.sp + 0x60, 0, 0x18);
        i32(frame.sp + 0x60) = 0x3FB3C0 /* "Joy AX-" */;
        i32(frame.sp + 0x64) = 0x3FB3C8 /* "JoyAXMinus" */;
        i32(frame.sp + 0x68) = 2;
        i32(frame.sp + 0x6C) = 0x18;
        call(f_003A5FD0, 0x1A70DC, frame.sp + 0x78, 0, 0x18);
        i32(frame.sp + 0x7C) = 0x3FB3E0 /* "JoyAYMinus" */;
        i32(frame.sp + 0x78) = 0x3FB3D8 /* "Joy AY-" */;
        i32(frame.sp + 0x80) = 2;
        i32(frame.sp + 0x84) = 0x19;
        call(f_003A5FD0, 0x1A7114, frame.sp + 0x90, 0, 0x18);
        i32(frame.sp + 0x90) = 0x3FB3F0 /* "Joy BX-" */;
        i32(frame.sp + 0x94) = 0x3FB3F8 /* "JoyBXMinus" */;
        i32(frame.sp + 0x98) = 2;
        i32(frame.sp + 0x9C) = 0x1A;
        call(f_003A5FD0, 0x1A714C, frame.sp + 0xA8, 0, 0x18);
        i32(frame.sp + 0xA8) = 0x3FB408 /* "Joy BY-" */;
        i32(frame.sp + 0xAC) = 0x3FB410 /* "JoyBYMinus" */;
        i32(frame.sp + 0xB0) = 2;
        i32(frame.sp + 0xB4) = 0x1B;
        call(f_003A5FD0, 0x1A7180, frame.sp + 0xC0, 0, 0x18);
        i32(frame.sp + 0xC0) = 0x3FB420 /* "Joy Left" */;
        i32(frame.sp + 0xC4) = 0x3FB430 /* "JoyALeft" */;
        i32(frame.sp + 0xC8) = 2;
        call(f_003A5FD0, 0x1A71AC, frame.sp + 0xD8, 0, 0x18);
        i32(frame.sp + 0xD8) = 0x3FB440 /* "Joy Right" */;
        i32(frame.sp + 0xDC) = 0x3FB450 /* "JoyARight" */;
        i32(frame.sp + 0xE0) = 2;
        i32(frame.sp + 0xE4) = 1;
        call(f_003A5FD0, 0x1A71DC, frame.sp + 0xF0, 0, 0x18);
        i32(frame.sp + 0xF0) = 0x3FB460 /* "Joy Up" */;
        i32(frame.sp + 0xF4) = 0x3FB468 /* "JoyAUp" */;
        i32(frame.sp + 0xF8) = 2;
        i32(frame.sp + 0xFC) = 2;
        call(f_003A5FD0, 0x1A720C, frame.sp + 0x108, 0, 0x18);
        i32(frame.sp + 0x114) = 3;
        i32(frame.sp + 0x108) = 0x3FB470 /* "Joy Down" */;
        i32(frame.sp + 0x10C) = 0x3FB480 /* "JoyADown" */;
        i32(frame.sp + 0x110) = 2;
        call(f_003A5FD0, 0x1A723C, frame.sp + 0x120, 0, 0x18);
        i32(frame.sp + 0x120) = 0x3FB490 /* "JB Left" */;
        i32(frame.sp + 0x124) = 0x3FB498 /* "JoyBLeft" */;
        i32(frame.sp + 0x128) = 2;
        i32(frame.sp + 0x12C) = 4;
        call(f_003A5FD0, 0x1A726C, frame.sp + 0x138, 0, 0x18);
        i32(frame.sp + 0x138) = 0x3FB4A8 /* "JB Right" */;
        i32(frame.sp + 0x13C) = 0x3FB4B8 /* "JoyBRight" */;
        i32(frame.sp + 0x140) = 2;
        i32(frame.sp + 0x144) = 5;
        call(f_003A5FD0, 0x1A729C, frame.sp + 0x150, 0, 0x18);
        i32(frame.sp + 0x150) = 0x3FB4C8 /* "JB Up" */;
        i32(frame.sp + 0x154) = 0x3FB4D0 /* "JoyBUp" */;
        i32(frame.sp + 0x158) = 2;
        i32(frame.sp + 0x15C) = 6;
        call(f_003A5FD0, 0x1A72CC, frame.sp + 0x168, 0, 0x18);
        i32(frame.sp + 0x168) = 0x3FB4D8 /* "JB Down" */;
        i32(frame.sp + 0x16C) = 0x3FB4E0 /* "JoyBDown" */;
        i32(frame.sp + 0x170) = 2;
        i32(frame.sp + 0x174) = 7;
        call(f_003A5FD0, 0x1A7300, frame.sp + 0x180, 0, 0x18);
        i32(frame.sp + 0x180) = 0x3FB4F0 /* "JC Left" */;
        i32(frame.sp + 0x184) = 0x3FB4F8 /* "JoyCLeft" */;
        i32(frame.sp + 0x188) = 2;
        i32(frame.sp + 0x18C) = 8;
        call(f_003A5FD0, 0x1A7334, frame.sp + 0x198, 0, 0x18);
        i32(frame.sp + 0x19C) = 0x3FB518 /* "JoyCRight" */;
        i32(frame.sp + 0x198) = 0x3FB508 /* "JC Right" */;
        i32(frame.sp + 0x1A0) = 2;
        i32(frame.sp + 0x1A4) = 9;
        call(f_003A5FD0, 0x1A7368, frame.sp + 0x1B0, 0, 0x18);
        i32(frame.sp + 0x1B0) = 0x3FB528 /* "JC Up" */;
        i32(frame.sp + 0x1B4) = 0x3FB530 /* "JoyCUp" */;
        i32(frame.sp + 0x1B8) = 2;
        i32(frame.sp + 0x1BC) = 0xA;
        call(f_003A5FD0, 0x1A739C, frame.sp + 0x1C8, 0, 0x18);
        i32(frame.sp + 0x1C8) = 0x3FB538 /* "JC Down" */;
        i32(frame.sp + 0x1CC) = 0x3FB540 /* "JoyCDown" */;
        i32(frame.sp + 0x1D0) = 2;
        i32(frame.sp + 0x1D4) = 0xB;
        call(f_003A5FD0, 0x1A73D0, frame.sp + 0x1E0, 0, 0x18);
        i32(frame.sp + 0x1E8) = 2;
        i32(frame.sp + 0x1EC) = 0x14;
        i32(frame.sp + 0x1E4) = 0x3FB550 /* "Joy CX+" */;
        i32(frame.sp + 0x1E0) = 0x3FB550 /* "Joy CX+" */;
        call(f_003A5FD0, 0x1A73FC, frame.sp + 0x1F8, 0, 0x18);
        i32(frame.sp + 0x200) = 2;
        i32(frame.sp + 0x204) = 0x1C;
        i32(frame.sp + 0x1FC) = 0x3FB558 /* "Joy CX-" */;
        i32(frame.sp + 0x1F8) = 0x3FB558 /* "Joy CX-" */;
        call(f_003A5FD0, 0x1A7428, frame.sp + 0x210, 0, 0x18);
        i32(frame.sp + 0x218) = 2;
        i32(frame.sp + 0x21C) = 0x15;
        i32(frame.sp + 0x214) = 0x3FB560 /* "Joy CY+" */;
        i32(frame.sp + 0x210) = 0x3FB560 /* "Joy CY+" */;
        call(f_003A5FD0, 0x1A7454, frame.sp + 0x228, 0, 0x18);
        i32(frame.sp + 0x230) = 2;
        i32(frame.sp + 0x234) = 0x1D;
        i32(frame.sp + 0x22C) = 0x3FB568 /* "Joy CY-" */;
        i32(frame.sp + 0x228) = 0x3FB568 /* "Joy CY-" */;
        call(f_003A5FD0, 0x1A7480, frame.sp + 0x240, 0, 0x18);
        i32(frame.sp + 0x240) = 0x3FB570 /* "JD Left" */;
        i32(frame.sp + 0x244) = 0x3FB578 /* "JoyDLeft" */;
        i32(frame.sp + 0x248) = 2;
        i32(frame.sp + 0x24C) = 0xC;
        call(f_003A5FD0, 0x1A74B0, frame.sp + 0x258, 0, 0x18);
        i32(frame.sp + 0x258) = 0x3FB588 /* "JD Right" */;
        i32(frame.sp + 0x25C) = 0x3FB598 /* "JoyDRight" */;
        i32(frame.sp + 0x260) = 2;
        i32(frame.sp + 0x264) = 0xD;
        call(f_003A5FD0, 0x1A74E0, frame.sp + 0x270, 0, 0x18);
        i32(frame.sp + 0x270) = 0x3FB5A8 /* "JD Up" */;
        i32(frame.sp + 0x274) = 0x3FB5B0 /* "JoyDUp" */;
        i32(frame.sp + 0x278) = 2;
        i32(frame.sp + 0x27C) = 0xE;
        call(f_003A5FD0, 0x1A7514, frame.sp + 0x288, 0, 0x18);
        i32(frame.sp + 0x28C) = 0x3FB5C0 /* "JoyDDown" */;
        i32(frame.sp + 0x288) = 0x3FB5B8 /* "JD Down" */;
        i32(frame.sp + 0x290) = 2;
        i32(frame.sp + 0x294) = 0xF;
        call(f_003A5FD0, 0x1A7548, frame.sp + 0x2A0, 0, 0x18);
        i32(frame.sp + 0x2A8) = 2;
        i32(frame.sp + 0x2AC) = 0x16;
        i32(frame.sp + 0x2A4) = 0x3FB5D0 /* "Joy DX+" */;
        i32(frame.sp + 0x2A0) = 0x3FB5D0 /* "Joy DX+" */;
        call(f_003A5FD0, 0x1A7574, frame.sp + 0x2B8, 0, 0x18);
        i32(frame.sp + 0x2C0) = 2;
        i32(frame.sp + 0x2C4) = 0x1E;
        i32(frame.sp + 0x2BC) = 0x3FB5D8 /* "Joy DX-" */;
        i32(frame.sp + 0x2B8) = 0x3FB5D8 /* "Joy DX-" */;
        call(f_003A5FD0, 0x1A75A0, frame.sp + 0x2D0, 0, 0x18);
        i32(frame.sp + 0x2D8) = 2;
        i32(frame.sp + 0x2DC) = 0x17;
        i32(frame.sp + 0x2D4) = 0x3FB5E0 /* "Joy DY+" */;
        i32(frame.sp + 0x2D0) = 0x3FB5E0 /* "Joy DY+" */;
        call(f_003A5FD0, 0x1A75CC, frame.sp + 0x2E8, 0, 0x18);
        i32(frame.sp + 0x2F0) = 2;
        i32(frame.sp + 0x2F4) = 0x1F;
        i32(frame.sp + 0x2EC) = 0x3FB5E8 /* "Joy DY-" */;
        i32(frame.sp + 0x2E8) = 0x3FB5E8 /* "Joy DY-" */;
        call(f_003A5FD0, 0x1A75F8, frame.sp + 0x300, 0, 0x18);
        i32(frame.sp + 0x308) = 3;
        i32(frame.sp + 0x300) = 0x3FB5F0 /* "Button 1" */;
        i32(frame.sp + 0x304) = 0x3FB600 /* "Button1" */;
        call(f_003A5FD0, 0x1A7624, frame.sp + 0x318, 0, 0x18);
        i32(frame.sp + 0x320) = 3;
        i32(frame.sp + 0x318) = 0x3FB608 /* "Button 2" */;
        i32(frame.sp + 0x31C) = 0x3FB618 /* "Button2" */;
        i32(frame.sp + 0x324) = 1;
        call(f_003A5FD0, 0x1A7654, frame.sp + 0x330, 0, 0x18);
        i32(frame.sp + 0x338) = 3;
        i32(frame.sp + 0x330) = 0x3FB620 /* "Button 3" */;
        i32(frame.sp + 0x334) = 0x3FB630 /* "Button3" */;
        i32(frame.sp + 0x33C) = 2;
        call(f_003A5FD0, 0x1A7684, frame.sp + 0x348, 0, 0x18);
        i32(frame.sp + 0x350) = 3;
        i32(frame.sp + 0x354) = 3;
        i32(frame.sp + 0x348) = 0x3FB638 /* "Button 4" */;
        i32(frame.sp + 0x34C) = 0x3FB648 /* "Button4" */;
        call(f_003A5FD0, 0x1A76B4, frame.sp + 0x360, 0, 0x18);
        i32(frame.sp + 0x368) = 3;
        i32(frame.sp + 0x360) = 0x3FB650 /* "Button 5" */;
        i32(frame.sp + 0x364) = 0x3FB660 /* "Button5" */;
        i32(frame.sp + 0x36C) = 4;
        call(f_003A5FD0, 0x1A76E4, frame.sp + 0x378, 0, 0x18);
        i32(frame.sp + 0x380) = 3;
        i32(frame.sp + 0x378) = 0x3FB668 /* "Button 6" */;
        i32(frame.sp + 0x37C) = 0x3FB678 /* "Button6" */;
        i32(frame.sp + 0x384) = 5;
        call(f_003A5FD0, 0x1A7714, frame.sp + 0x390, 0, 0x18);
        i32(frame.sp + 0x398) = 3;
        i32(frame.sp + 0x390) = 0x3FB680 /* "Button 7" */;
        i32(frame.sp + 0x394) = 0x3FB690 /* "Button7" */;
        i32(frame.sp + 0x39C) = 6;
        call(f_003A5FD0, 0x1A7744, frame.sp + 0x3A8, 0, 0x18);
        i32(frame.sp + 0x3A8) = 0x3FB698 /* "Button 8" */;
        i32(frame.sp + 0x3B0) = 3;
        i32(frame.sp + 0x3AC) = 0x3FB6A8 /* "Button8" */;
        i32(frame.sp + 0x3B4) = 7;
        call(f_003A5FD0, 0x1A7778, frame.sp + 0x3C0, 0, 0x18);
        i32(frame.sp + 0x3C8) = 3;
        i32(frame.sp + 0x3C0) = 0x3FB6B0 /* "Button 9" */;
        i32(frame.sp + 0x3C4) = 0x3FB6C0 /* "Button9" */;
        i32(frame.sp + 0x3CC) = 8;
        call(f_003A5FD0, 0x1A77AC, frame.sp + 0x3D8, 0, 0x18);
        i32(frame.sp + 0x3E0) = 3;
        i32(frame.sp + 0x3D8) = 0x3FB6C8 /* "Button 10" */;
        i32(frame.sp + 0x3DC) = 0x3FB6D8 /* "Button10" */;
        i32(frame.sp + 0x3E4) = 9;
        call(f_003A5FD0, 0x1A77E0, frame.sp + 0x3F0, 0, 0x18);
        i32(frame.sp + 0x3F8) = 3;
        i32(frame.sp + 0x3F0) = 0x3FB6E8 /* "Button 11" */;
        i32(frame.sp + 0x3F4) = 0x3FB6F8 /* "Button11" */;
        i32(frame.sp + 0x3FC) = 0xA;
        call(f_003A5FD0, 0x1A7814, frame.sp + 0x408, 0, 0x18);
        i32(frame.sp + 0x40C) = 0x3FB718 /* "Button12" */;
        i32(frame.sp + 0x410) = 3;
        i32(frame.sp + 0x408) = 0x3FB708 /* "Button 12" */;
        i32(frame.sp + 0x414) = 0xB;
        call(f_003A5FD0, 0x1A7848, frame.sp + 0x420, 0, 0x18);
        i32(frame.sp + 0x428) = 3;
        i32(frame.sp + 0x420) = 0x3FB728 /* "Button 13" */;
        i32(frame.sp + 0x424) = 0x3FB738 /* "Button13" */;
        i32(frame.sp + 0x42C) = 0xC;
        call(f_003A5FD0, 0x1A7878, frame.sp + 0x438, 0, 0x18);
        i32(frame.sp + 0x440) = 3;
        i32(frame.sp + 0x438) = 0x3FB748 /* "Button 14" */;
        i32(frame.sp + 0x43C) = 0x3FB758 /* "Button14" */;
        i32(frame.sp + 0x444) = 0xD;
        call(f_003A5FD0, 0x1A78A8, frame.sp + 0x450, 0, 0x18);
        i32(frame.sp + 0x450) = 0x3FB768 /* "Button 15" */;
        i32(frame.sp + 0x458) = 3;
        i32(frame.sp + 0x454) = 0x3FB778 /* "Button15" */;
        i32(frame.sp + 0x45C) = 0xE;
        call(f_003A5FD0, 0x1A78DC, frame.sp + 0x468, 0, 0x18);
        i32(frame.sp + 0x470) = 3;
        i32(frame.sp + 0x468) = 0x3FB788 /* "Button 16" */;
        i32(frame.sp + 0x46C) = 0x3FB798 /* "Button16" */;
        i32(frame.sp + 0x474) = 0xF;
        call(f_003A5FD0, 0x1A7910, frame.sp + 0x480, 0, 0x18);
        i32(frame.sp + 0x488) = 3;
        i32(frame.sp + 0x480) = 0x3FB7A8 /* "Button 17" */;
        i32(frame.sp + 0x484) = 0x3FB7B8 /* "Btn17" */;
        i32(frame.sp + 0x48C) = 0x10;
        call(f_003A5FD0, 0x1A7944, frame.sp + 0x498, 0, 0x18);
        i32(frame.sp + 0x4A0) = 3;
        i32(frame.sp + 0x498) = 0x3FB7C0 /* "Button 18" */;
        i32(frame.sp + 0x49C) = 0x3FB7D0 /* "Btn18" */;
        i32(frame.sp + 0x4A4) = 0x11;
        call(f_003A5FD0, 0x1A7978, frame.sp + 0x4B0, 0, 0x18);
        i32(frame.sp + 0x4B4) = 0x3FB7E8 /* "Btn19" */;
        i32(frame.sp + 0x4B8) = 3;
        i32(frame.sp + 0x4B0) = 0x3FB7D8 /* "Button 19" */;
        i32(frame.sp + 0x4BC) = 0x12;
        call(f_003A5FD0, 0x1A79AC, frame.sp + 0x4C8, 0, 0x18);
        i32(frame.sp + 0x4C8) = 0x3FB7F0 /* "Button 20" */;
        i32(frame.sp + 0x4D0) = 3;
        i32(frame.sp + 0x4CC) = 0x3FB800 /* "Btn20" */;
        i32(frame.sp + 0x4D4) = 0x13;
        call(f_003A5FD0, 0x1A79E0, frame.sp + 0x4E0, 0, 0x18);
        i32(frame.sp + 0x4E8) = 3;
        i32(frame.sp + 0x4E0) = 0x3FB808 /* "Button 21" */;
        i32(frame.sp + 0x4E4) = 0x3FB818 /* "Btn21" */;
        i32(frame.sp + 0x4EC) = 0x14;
        call(f_003A5FD0, 0x1A7A14, frame.sp + 0x4F8, 0, 0x18);
        i32(frame.sp + 0x500) = 3;
        i32(frame.sp + 0x4F8) = 0x3FB820 /* "Button 22" */;
        i32(frame.sp + 0x4FC) = 0x3FB830 /* "Btn22" */;
        i32(frame.sp + 0x504) = 0x15;
        call(f_003A5FD0, 0x1A7A48, frame.sp + 0x510, 0, 0x18);
        i32(frame.sp + 0x518) = 3;
        i32(frame.sp + 0x510) = 0x3FB838 /* "Button 23" */;
        i32(frame.sp + 0x514) = 0x3FB848 /* "Btn23" */;
        i32(frame.sp + 0x51C) = 0x16;
        call(f_003A5FD0, 0x1A7A7C, frame.sp + 0x528, 0, 0x18);
        i32(frame.sp + 0x52C) = 0x3FB860 /* "Btn24" */;
        i32(frame.sp + 0x530) = 3;
        i32(frame.sp + 0x528) = 0x3FB850 /* "Button 24" */;
        i32(frame.sp + 0x534) = 0x17;
        call(f_003A5FD0, 0x1A7AB0, frame.sp + 0x540, 0, 0x18);
        i32(frame.sp + 0x540) = 0x3FB868 /* "Button 25" */;
        i32(frame.sp + 0x548) = 3;
        i32(frame.sp + 0x544) = 0x3FB878 /* "Btn26" */;
        i32(frame.sp + 0x54C) = 0x18;
        call(f_003A5FD0, 0x1A7AE4, frame.sp + 0x558, 0, 0x18);
        i32(frame.sp + 0x560) = 3;
        i32(frame.sp + 0x558) = 0x3FB880 /* "Button 26" */;
        i32(frame.sp + 0x55C) = 0x3FB890 /* "Btn27" */;
        i32(frame.sp + 0x564) = 0x19;
        call(f_003A5FD0, 0x1A7B18, frame.sp + 0x570, 0, 0x18);
        i32(frame.sp + 0x578) = 3;
        i32(frame.sp + 0x570) = 0x3FB898 /* "Button 27" */;
        i32(frame.sp + 0x574) = 0x3FB8A8 /* "Btn28" */;
        i32(frame.sp + 0x57C) = 0x1A;
        call(f_003A5FD0, 0x1A7B4C, frame.sp + 0x588, 0, 0x18);
        i32(frame.sp + 0x590) = 3;
        i32(frame.sp + 0x588) = 0x3FB8B0 /* "Button 28" */;
        i32(frame.sp + 0x58C) = 0x3FB8C0 /* "Btn29" */;
        i32(frame.sp + 0x594) = 0x1B;
        call(f_003A5FD0, 0x1A7B80, frame.sp + 0x5A0, 0, 0x18);
        i32(frame.sp + 0x5A4) = 0x3FB8D8 /* "Btn30" */;
        i32(frame.sp + 0x5A8) = 3;
        i32(frame.sp + 0x5A0) = 0x3FB8C8 /* "Button 29" */;
        i32(frame.sp + 0x5AC) = 0x1C;
        call(f_003A5FD0, 0x1A7BB4, frame.sp + 0x5B8, 0, 0x18);
        i32(frame.sp + 0x5B8) = 0x3FB8E0 /* "Button 30" */;
        i32(frame.sp + 0x5C0) = 3;
        i32(frame.sp + 0x5BC) = 0x3FB8F0 /* "Btn31" */;
        i32(frame.sp + 0x5C4) = 0x1D;
        call(f_003A5FD0, 0x1A7BE8, frame.sp + 0x5D0, 0, 0x18);
        i32(frame.sp + 0x5D8) = 3;
        i32(frame.sp + 0x5D0) = 0x3FB8F8 /* "Button 31" */;
        i32(frame.sp + 0x5D4) = 0x3FB908 /* "Btn32" */;
        i32(frame.sp + 0x5DC) = 0x1E;
        call(f_003A5FD0, 0x1A7C1C, frame.sp + 0x5E8, 0, 0x18);
        i32(frame.sp + 0x5F0) = 3;
        i32(frame.sp + 0x5E8) = 0x3FB910 /* "Button 32" */;
        i32(frame.sp + 0x5EC) = 0x3FB920 /* "BtnXX" */;
        i32(frame.sp + 0x5F4) = 0x1F;
        call(f_003A5FD0, 0x1A7C50, frame.sp + 0x600, 0, 0x18);
        i32(frame.sp + 0x600) = 0x3FB928 /* "POV Left" */;
        i32(frame.sp + 0x604) = 0x3FB938 /* "POVLeft" */;
        i32(frame.sp + 0x60C) = 8;
        i32(frame.sp + 0x608) = 4;
        call(f_003A5FD0, 0x1A7C84, frame.sp + 0x618, 0, 0x18);
        i32(frame.sp + 0x618) = 0x3FB940 /* "POV Front" */;
        i32(frame.sp + 0x61C) = 0x3FB950 /* "POVFront" */;
        i32(frame.sp + 0x620) = 4;
        i32(frame.sp + 0x624) = 1;
        call(f_003A5FD0, 0x1A7CB4, frame.sp + 0x630, 0, 0x18);
        i32(frame.sp + 0x630) = 0x3FB960 /* "POV Right" */;
        i32(frame.sp + 0x634) = 0x3FB970 /* "POVRight" */;
        i32(frame.sp + 0x638) = 4;
        i32(frame.sp + 0x63C) = 2;
        call(f_003A5FD0, 0x1A7CE4, frame.sp + 0x648, 0, 0x18);
        i32(frame.sp + 0x648) = 0x3FB980 /* "POV Back" */;
        i32(frame.sp + 0x64C) = 0x3FB990 /* "POVBack" */;
        i32(frame.sp + 0x654) = 4;
        i32(frame.sp + 0x650) = 4;
        call(f_003A5FD0, 0x1A7D14, frame.sp + 0x660, 0, 0x18);
        i32(frame.sp + 0x660) = 0x3FB998 /* "M Up" */;
        i32(frame.sp + 0x664) = 0x3FB9A0 /* "MouseUp" */;
        i32(frame.sp + 0x66C) = 2;
        i32(frame.sp + 0x668) = 5;
        call(f_003A5FD0, 0x1A7D44, frame.sp + 0x678, 0, 0x18);
        i32(frame.sp + 0x684) = 3;
        i32(frame.sp + 0x678) = 0x3FB9A8 /* "M Down" */;
        i32(frame.sp + 0x67C) = 0x3FB9B0 /* "MouseDown" */;
        i32(frame.sp + 0x680) = 5;
        call(f_003A5FD0, 0x1A7D74, frame.sp + 0x690, 0, 0x18);
        i32(frame.sp + 0x690) = 0x3FB9C0 /* "M Left" */;
        i32(frame.sp + 0x694) = 0x3FB9C8 /* "MouseLeft" */;
        i32(frame.sp + 0x698) = 5;
        call(f_003A5FD0, 0x1A7DA0, frame.sp + 0x6A8, 0, 0x18);
        i32(frame.sp + 0x6A8) = 0x3FB9D8 /* "M Right" */;
        i32(frame.sp + 0x6AC) = 0x3FB9E0 /* "MouseRight" */;
        i32(frame.sp + 0x6B0) = 5;
        i32(frame.sp + 0x6B4) = 1;
        call(f_003A5FD0, 0x1A7DD0, frame.sp + 0x6C0, 0, 0x18);
        i32(frame.sp + 0x6CC) = 0x1E;
        i32(frame.sp + 0x6C8) = 1;
        i32(frame.sp + 0x6C0) = 0x3FB9F0 /* "Key_A" */;
        i8(frame.sp + 0x6D0) = call(f_0033C4C0, 0x1A7DF0);
        call(f_003A5FD0, 0x1A7E04, frame.sp + 0x6D8, 0, 0x18);
        i32(frame.sp + 0x6E4) = 0x30;
        i32(frame.sp + 0x6D8) = 0x3FB9F8 /* "Key_B" */;
        i32(frame.sp + 0x6E0) = 1;
        i8(frame.sp + 0x6E8) = call(f_0033C4C0, 0x1A7E24);
        call(f_003A5FD0, 0x1A7E38, frame.sp + 0x6F0, 0, 0x18);
        i32(frame.sp + 0x6F8) = 1;
        i32(frame.sp + 0x6F0) = 0x3FBA00 /* "Key_C" */;
        i32(frame.sp + 0x6FC) = 0x2E;
        i8(frame.sp + 0x700) = call(f_0033C4C0, 0x1A7E58);
        call(f_003A5FD0, 0x1A7E6C, frame.sp + 0x708, 0, 0x18);
        i32(frame.sp + 0x714) = 0x20;
        i32(frame.sp + 0x708) = 0x3FBA08 /* "Key_D" */;
        i32(frame.sp + 0x710) = 1;
        i8(frame.sp + 0x718) = call(f_0033C4C0, 0x1A7E8C);
        call(f_003A5FD0, 0x1A7EA0, frame.sp + 0x720, 0, 0x18);
        i32(frame.sp + 0x72C) = 0x12;
        i32(frame.sp + 0x720) = 0x3FBA10 /* "Key_E" */;
        i32(frame.sp + 0x728) = 1;
        i8(frame.sp + 0x730) = call(f_0033C4C0, 0x1A7EC0);
        call(f_003A5FD0, 0x1A7ED4, frame.sp + 0x738, 0, 0x18);
        i32(frame.sp + 0x744) = 0x21;
        i32(frame.sp + 0x738) = 0x3FBA18 /* "Key_F" */;
        i32(frame.sp + 0x740) = 1;
        i8(frame.sp + 0x748) = call(f_0033C4C0, 0x1A7EF4);
        call(f_003A5FD0, 0x1A7F08, frame.sp + 0x750, 0, 0x18);
        i32(frame.sp + 0x75C) = 0x22;
        i32(frame.sp + 0x750) = 0x3FBA20 /* "Key_G" */;
        i32(frame.sp + 0x758) = 1;
        i8(frame.sp + 0x760) = call(f_0033C4C0, 0x1A7F28);
        call(f_003A5FD0, 0x1A7F3C, frame.sp + 0x768, 0, 0x18);
        i32(frame.sp + 0x774) = 0x23;
        i32(frame.sp + 0x768) = 0x3FBA28 /* "Key_H" */;
        i32(frame.sp + 0x770) = 1;
        i8(frame.sp + 0x778) = call(f_0033C4C0, 0x1A7F5C);
        call(f_003A5FD0, 0x1A7F70, frame.sp + 0x780, 0, 0x18);
        i32(frame.sp + 0x78C) = 0x17;
        i32(frame.sp + 0x780) = 0x3FBA30 /* "Key_I" */;
        i32(frame.sp + 0x788) = 1;
        i8(frame.sp + 0x790) = call(f_0033C4C0, 0x1A7F90);
        call(f_003A5FD0, 0x1A7FA4, frame.sp + 0x798, 0, 0x18);
        i32(frame.sp + 0x7A4) = 0x24;
        i32(frame.sp + 0x798) = 0x3FBA38 /* "Key_J" */;
        i32(frame.sp + 0x7A0) = 1;
        i8(frame.sp + 0x7A8) = call(f_0033C4C0, 0x1A7FC4);
        call(f_003A5FD0, 0x1A7FD8, frame.sp + 0x7B0, 0, 0x18);
        i32(frame.sp + 0x7BC) = 0x25;
        i32(frame.sp + 0x7B0) = 0x3FBA40 /* "Key_K" */;
        i32(frame.sp + 0x7B8) = 1;
        i8(frame.sp + 0x7C0) = call(f_0033C4C0, 0x1A7FF8);
        call(f_003A5FD0, 0x1A800C, frame.sp + 0x7C8, 0, 0x18);
        i32(frame.sp + 0x7D4) = 0x26;
        i32(frame.sp + 0x7C8) = 0x3FBA48 /* "Key_L" */;
        i32(frame.sp + 0x7D0) = 1;
        i8(frame.sp + 0x7D8) = call(f_0033C4C0, 0x1A802C);
        call(f_003A5FD0, 0x1A8040, frame.sp + 0x7E0, 0, 0x18);
        i32(frame.sp + 0x7EC) = 0x32;
        i32(frame.sp + 0x7E0) = 0x3FBA50 /* "Key_M" */;
        i32(frame.sp + 0x7E8) = 1;
        i8(frame.sp + 0x7F0) = call(f_0033C4C0, 0x1A8060);
        call(f_003A5FD0, 0x1A8074, frame.sp + 0x7F8, 0, 0x18);
        i32(frame.sp + 0x804) = 0x31;
        i32(frame.sp + 0x7F8) = 0x3FBA58 /* "Key_N" */;
        i32(frame.sp + 0x800) = 1;
        i8(frame.sp + 0x808) = call(f_0033C4C0, 0x1A8094);
        call(f_003A5FD0, 0x1A80A8, frame.sp + 0x810, 0, 0x18);
        i32(frame.sp + 0x81C) = 0x18;
        i32(frame.sp + 0x810) = 0x3FBA60 /* "Key_O" */;
        i32(frame.sp + 0x818) = 1;
        i8(frame.sp + 0x820) = call(f_0033C4C0, 0x1A80C8);
        call(f_003A5FD0, 0x1A80DC, frame.sp + 0x828, 0, 0x18);
        i32(frame.sp + 0x834) = 0x10;
        i32(frame.sp + 0x828) = 0x3FBA68 /* "Key_Q" */;
        i32(frame.sp + 0x830) = 1;
        i8(frame.sp + 0x838) = call(f_0033C4C0, 0x1A80FC);
        call(f_003A5FD0, 0x1A8110, frame.sp + 0x840, 0, 0x18);
        i32(frame.sp + 0x84C) = 0x13;
        i32(frame.sp + 0x840) = 0x3FBA70 /* "Key_R" */;
        i32(frame.sp + 0x848) = 1;
        i8(frame.sp + 0x850) = call(f_0033C4C0, 0x1A8130);
        call(f_003A5FD0, 0x1A8144, frame.sp + 0x858, 0, 0x18);
        i32(frame.sp + 0x864) = 0x1F;
        i32(frame.sp + 0x858) = 0x3FBA78 /* "Key_S" */;
        i32(frame.sp + 0x860) = 1;
        i8(frame.sp + 0x868) = call(f_0033C4C0, 0x1A8164);
        call(f_003A5FD0, 0x1A8178, frame.sp + 0x870, 0, 0x18);
        i32(frame.sp + 0x87C) = 0x16;
        i32(frame.sp + 0x870) = 0x3FBA80 /* "Key_U" */;
        i32(frame.sp + 0x878) = 1;
        i8(frame.sp + 0x880) = call(f_0033C4C0, 0x1A8198);
        call(f_003A5FD0, 0x1A81AC, frame.sp + 0x888, 0, 0x18);
        i32(frame.sp + 0x894) = 0x2F;
        i32(frame.sp + 0x888) = 0x3FBA88 /* "Key_V" */;
        i32(frame.sp + 0x890) = 1;
        i8(frame.sp + 0x898) = call(f_0033C4C0, 0x1A81CC);
        call(f_003A5FD0, 0x1A81E0, frame.sp + 0x8A0, 0, 0x18);
        i32(frame.sp + 0x8AC) = 0x11;
        i32(frame.sp + 0x8A0) = 0x3FBA90 /* "Key_W" */;
        i32(frame.sp + 0x8A8) = 1;
        i8(frame.sp + 0x8B0) = call(f_0033C4C0, 0x1A8200);
        call(f_003A5FD0, 0x1A8214, frame.sp + 0x8B8, 0, 0x18);
        i32(frame.sp + 0x8C4) = 0x2D;
        i32(frame.sp + 0x8B8) = 0x3FBA98 /* "Key_X" */;
        i32(frame.sp + 0x8C0) = 1;
        i8(frame.sp + 0x8C8) = call(f_0033C4C0, 0x1A8234);
        call(f_003A5FD0, 0x1A8248, frame.sp + 0x8D0, 0, 0x18);
        i32(frame.sp + 0x8DC) = 0x15;
        i32(frame.sp + 0x8D0) = 0x3FBAA0 /* "Key_Y" */;
        i32(frame.sp + 0x8D8) = 1;
        i8(frame.sp + 0x8E0) = call(f_0033C4C0, 0x1A8268);
        call(f_003A5FD0, 0x1A827C, frame.sp + 0x8E8, 0, 0x18);
        i32(frame.sp + 0x8F4) = 0x2C;
        i32(frame.sp + 0x8E8) = 0x3FBAA8 /* "Key_Z" */;
        i32(frame.sp + 0x8F0) = 1;
        i8(frame.sp + 0x8F8) = call(f_0033C4C0, 0x1A829C);
        call(f_003A5FD0, 0x1A82B0, frame.sp + 0x900, 0, 0x18);
        i32(frame.sp + 0x90C) = 7;
        i32(frame.sp + 0x900) = 0x3FBAB0 /* "Key_6" */;
        i32(frame.sp + 0x908) = 1;
        i8(frame.sp + 0x910) = call(f_0033C4C0, 0x1A82D0);
        call(f_003A5FD0, 0x1A82E4, frame.sp + 0x918, 0, 0x18);
        i32(frame.sp + 0x924) = 8;
        i32(frame.sp + 0x918) = 0x3FBAB8 /* "Key_7" */;
        i32(frame.sp + 0x920) = 1;
        i8(frame.sp + 0x928) = call(f_0033C4C0, 0x1A8304);
        call(f_003A5FD0, 0x1A8318, frame.sp + 0x930, 0, 0x18);
        i32(frame.sp + 0x93C) = 9;
        i32(frame.sp + 0x930) = 0x3FBAC0 /* "Key_8" */;
        i32(frame.sp + 0x938) = 1;
        i8(frame.sp + 0x940) = call(f_0033C4C0, 0x1A8338);
        call(f_003A5FD0, 0x1A834C, frame.sp + 0x948, 0, 0x18);
        i32(frame.sp + 0x954) = 0xA;
        i32(frame.sp + 0x948) = 0x3FBAC8 /* "Key_9" */;
        i32(frame.sp + 0x950) = 1;
        i8(frame.sp + 0x958) = call(f_0033C4C0, 0x1A836C);
        call(f_003A5FD0, 0x1A8380, frame.sp + 0x960, 0, 0x18);
        i32(frame.sp + 0x96C) = 0xB;
        i32(frame.sp + 0x960) = 0x3FBAD0 /* "Key_0" */;
        i32(frame.sp + 0x968) = 1;
        i8(frame.sp + 0x970) = call(f_0033C4C0, 0x1A83A0);
        call(f_003A5FD0, 0x1A83B4, frame.sp + 0x978, 0, 0x18);
        i32(frame.sp + 0x984) = 0x1A;
        i32(frame.sp + 0x978) = 0x3FBAD8 /* "Key_LBRACKET" */;
        i32(frame.sp + 0x980) = 1;
        i8(frame.sp + 0x988) = call(f_0033C4C0, 0x1A83D4);
        call(f_003A5FD0, 0x1A83E8, frame.sp + 0x990, 0, 0x18);
        i32(frame.sp + 0x99C) = 0x1B;
        i32(frame.sp + 0x990) = 0x3FBAE8 /* "Key_RBRACKET" */;
        i32(frame.sp + 0x998) = 1;
        i8(frame.sp + 0x9A0) = call(f_0033C4C0, 0x1A8408);
        call(f_003A5FD0, 0x1A841C, frame.sp + 0x9A8, 0, 0x18);
        i32(frame.sp + 0x9B4) = 0x27;
        i32(frame.sp + 0x9A8) = 0x3FBAF8 /* "Key_SEMICOLON" */;
        i32(frame.sp + 0x9B0) = 1;
        i8(frame.sp + 0x9B8) = call(f_0033C4C0, 0x1A843C);
        call(f_003A5FD0, 0x1A8450, frame.sp + 0x9C0, 0, 0x18);
        i32(frame.sp + 0x9CC) = 0x28;
        i32(frame.sp + 0x9C0) = 0x3FBB08 /* "Key_QUOTE" */;
        i32(frame.sp + 0x9C8) = 1;
        i8(frame.sp + 0x9D0) = call(f_0033C4C0, 0x1A8470);
        call(f_003A5FD0, 0x1A8484, frame.sp + 0x9D8, 0, 0x18);
        i32(frame.sp + 0x9E4) = 0x33;
        i32(frame.sp + 0x9D8) = 0x3FBB18 /* "Key_COMMA" */;
        i32(frame.sp + 0x9E0) = 1;
        i8(frame.sp + 0x9E8) = call(f_0033C4C0, 0x1A84A4);
        call(f_003A5FD0, 0x1A84B8, frame.sp + 0x9F0, 0, 0x18);
        i32(frame.sp + 0x9FC) = 0x34;
        i32(frame.sp + 0x9F0) = 0x3FBB28 /* "Key_PERIOD" */;
        i32(frame.sp + 0x9F8) = 1;
        i8(frame.sp + 0xA00) = call(f_0033C4C0, 0x1A84D8);
        call(f_003A5FD0, 0x1A84EC, frame.sp + 0xA08, 0, 0x18);
        i32(frame.sp + 0xA14) = 0x35;
        i32(frame.sp + 0xA08) = 0x3FBB38 /* "Key_SLASH" */;
        i32(frame.sp + 0xA10) = 1;
        i8(frame.sp + 0xA18) = call(f_0033C4C0, 0x1A850C);
        call(f_003A5FD0, 0x1A8520, frame.sp + 0xA20, 0, 0x18);
        i32(frame.sp + 0xA2C) = 0xC;
        i32(frame.sp + 0xA20) = 0x3FBB48 /* "Key_MINUS" */;
        i32(frame.sp + 0xA28) = 1;
        i8(frame.sp + 0xA30) = call(f_0033C4C0, 0x1A8540);
        call(f_003A5FD0, 0x1A8554, frame.sp + 0xA38, 0, 0x18);
        i32(frame.sp + 0xA44) = 0xD;
        i32(frame.sp + 0xA38) = 0x3FBB58 /* "Key_EQUAL" */;
        i32(frame.sp + 0xA40) = 1;
        i8(frame.sp + 0xA48) = call(f_0033C4C0, 0x1A8574);
        call(f_003A5FD0, 0x1A8588, frame.sp + 0xA50, 0, 0x18);
        i32(frame.sp + 0xA5C) = 0xFD;
        i32(frame.sp + 0xA50) = 0x3FBB68 /* "Key_SHIFT" */;
        i32(frame.sp + 0xA54) = 0x3FBB78 /* "KeySHIFT" */;
        i32(frame.sp + 0xA58) = 1;
        call(f_003A5FD0, 0x1A85BC, frame.sp + 0xA68, 0, 0x18);
        i32(frame.sp + 0xA74) = 0xFE;
        i32(frame.sp + 0xA68) = 0x3FBB88 /* "Key_CTRL" */;
        i32(frame.sp + 0xA6C) = 0x3FBB98 /* "KeyCTRL" */;
        i32(frame.sp + 0xA70) = 1;
        call(f_003A5FD0, 0x1A85F0, frame.sp + 0xA80, 0, 0x18);
        i32(frame.sp + 0xA8C) = 0x36;
        i32(frame.sp + 0xA80) = 0x3FBBA0 /* "Key_RSHIFT" */;
        i32(frame.sp + 0xA84) = 0x3FBBB0 /* "KeyRSHIFT" */;
        i32(frame.sp + 0xA88) = 1;
        call(f_003A5FD0, 0x1A8624, frame.sp + 0xA98, 0, 0x18);
        i32(frame.sp + 0xAA4) = 0x9D;
        i32(frame.sp + 0xA98) = 0x3FBBC0 /* "Key_RCTRL" */;
        i32(frame.sp + 0xA9C) = 0x3FBBD0 /* "KeyRCTRL" */;
        i32(frame.sp + 0xAA0) = 1;
        call(f_003A5FD0, 0x1A8658, frame.sp + 0xAB0, 0, 0x18);
        i32(frame.sp + 0xABC) = 0xD2;
        i32(frame.sp + 0xAB0) = 0x3FBBE0 /* "Key_INS" */;
        i32(frame.sp + 0xAB4) = 0x3FBBE8 /* "KeyINS" */;
        i32(frame.sp + 0xAB8) = 1;
        call(f_003A5FD0, 0x1A868C, frame.sp + 0xAC8, 0, 0x18);
        i32(frame.sp + 0xAD4) = 0xD3;
        i32(frame.sp + 0xAC8) = 0x3FBBF0 /* "Key_DEL" */;
        i32(frame.sp + 0xACC) = 0x3FBBF8 /* "KeyDEL" */;
        i32(frame.sp + 0xAD0) = 1;
        call(f_003A5FD0, 0x1A86C0, frame.sp + 0xAE0, 0, 0x18);
        i32(frame.sp + 0xAEC) = 0x39;
        i32(frame.sp + 0xAE0) = 0x3FBC00 /* "Key_SPACE" */;
        i32(frame.sp + 0xAE4) = 0x3FBC10 /* "KeySPACE" */;
        i32(frame.sp + 0xAE8) = 1;
        i32(frame.sp + 0xAF4) = 1;
        call(f_003A5FD0, 0x1A86F8, frame.sp + 0xAF8, 0, 0x18);
        i32(frame.sp + 0xB04) = 0xC8;
        i32(frame.sp + 0xAF8) = 0x3FBC20 /* "Key_UP" */;
        i32(frame.sp + 0xAFC) = 0x3FBC28 /* "KeyUP" */;
        i32(frame.sp + 0xB00) = 1;
        call(f_003A5FD0, 0x1A872C, frame.sp + 0xB10, 0, 0x18);
        i32(frame.sp + 0xB1C) = 0xD0;
        i32(frame.sp + 0xB10) = 0x3FBC30 /* "Key_DOWN" */;
        i32(frame.sp + 0xB14) = 0x3FBC40 /* "KeyDOWN" */;
        i32(frame.sp + 0xB18) = 1;
        call(f_003A5FD0, 0x1A8760, frame.sp + 0xB28, 0, 0x18);
        i32(frame.sp + 0xB34) = 0xCB;
        i32(frame.sp + 0xB28) = 0x3FBC48 /* "Key_LEFT" */;
        i32(frame.sp + 0xB2C) = 0x3FBC58 /* "KeyLEFT" */;
        i32(frame.sp + 0xB30) = 1;
        call(f_003A5FD0, 0x1A8798, frame.sp + 0xB40, 0, 0x18);
        int32_t v1389 = 0x482800;
        i32(frame.sp + 0xB40) = 0x3FBC60 /* "Key_RIGHT" */;
        int32_t v1391 = frame.sp;
        i32(frame.sp + 0xB44) = 0x3FBC70 /* "KeyRIGHT" */;
        i32(frame.sp + 0xB48) = 1;
        i32(frame.sp + 0xB4C) = 0xCD;
        for (;;) {
            uint64_t v1400 = u64(v1391 + 8);
            uint64_t v1401 = u64(v1391 + 0x10);
            uint64_t v1402 = u64(v1391 + 0x18);
            u64(v1389) = u64(v1391);
            u64(v1389 + 8) = v1400;
            u64(v1389 + 0x10) = v1401;
            u64(v1389 + 0x18) = v1402;
            v1391 += 0x20;
            v1389 += 0x20;
            if (v1391 == frame.sp + 0xB40) {
                uint64_t v1404 = u64(v1391 + 8);
                uint64_t v1405 = u64(v1391 + 0x10);
                u64(v1389) = u64(v1391);
                u64(v1389 + 8) = v1404;
                u64(v1389 + 0x10) = v1405;
                i32(0x3CE7D0) = 1;
                break;
            }
        }
    }
    i32(0x483E0C) = 0x482800;
    i32(0x483E10) = 0x79;
    return ret(0x482800);
}
DECOMP_PORT(001A6F78, kDiffNoResult)

static void decomp_001A8900(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v97;
    if (self == 0) {
        v14 = frame.sp + 8;
        v97 = frame.sp + 4;
    } else {
        v14 = frame.sp + 8;
        call(f_003A5FD0, 0x1A8954, 0x4836D0, 0, 0xB4);
        call(f_003332D0, 0x1A8964, 0x4836D0, 0);
        call(f_003A5FD0, 0x1A8974, 0x483784, 0, 0xB4);
        call(f_003332D0, 0x1A8980, 0x483784, 1);
        call(f_003A5FD0, 0x1A8994, 0x483838, 0, 0xB4);
        call(f_003332D0, 0x1A89A0, 0x483838, 2);
        call(f_003A5FD0, 0x1A89B4, 0x4838EC, 0, 0xB4);
        call(f_003332D0, 0x1A89C0, 0x4838EC, 3);
        call(f_003A5FD0, 0x1A89D4, 0x4839A0, 0, 0xB4);
        call(f_003332D0, 0x1A89E0, 0x4839A0, 4);
        v97 = frame.sp + 4;
    }
    call(f_00331AB8, 0x1A8A0C, frame.sp, v97, v14);
    int32_t v104 = view::screen_width();
    int32_t v106 = view::screen_height();
    int32_t v111 = (v104 + (int32_t)((uint32_t)v104 >> 0x1F)) >> 1;
    int32_t v112 = i32(frame.sp + 4);
    int32_t v115 = (v106 + (int32_t)((uint32_t)v106 >> 0x1F)) >> 1;
    int32_t v123 = i32(frame.sp + 8);
    int32_t v130 = (v123 >> 2) & 1;
    f32(0x483DE0) = to_float(i32(frame.sp) - v111) / to_float(v111);
    i32(0x483DF0) = v130;
    i32(0x483DE8) = v123 & 1;
    i32(0x483DEC) = (v123 >> 1) & 1;
    f32(0x483DE4) = to_float(v112 - v115) / to_float(v115);
    return ret(v130);
}
DECOMP_PORT(001A8900, kDiffNoResult)

static void decomp_001A8AD0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    uint64_t v71;
    int32_t v72;
    int32_t v9;
    int32_t v22;
    int32_t v24;
    int32_t v38;
    int32_t v43;
    Num r50;
    Num r55;
    uint64_t v57;
    int32_t v63;
    v9 = 0;
    call(f_001A6F78, 0x1A8AFC);
    if (i32(0x483E10) > 0) {
        for (;;) {
            v22 = v9 * 0x18 + i32(0x483E0C);
            v24 = i32(0x483E10);
            if (i32(v22 + 0x14) == 0) {
                i32(frame.sp + 4) = 0;
                i32(frame.sp + 0xC) = 0;
                call(f_001A9E58, 0x1A8B38, frame.sp, v22);
                v24 = i32(0x483E10);
                if ((uint32_t)(i32(frame.sp) - 5) >= (uint32_t)2) {
                    if (call(f_001AA038, 0x1A8B54, frame.sp) == 0) {
                        r50 = call_f(f_001A8C30, 0x1A8B8C, frame.sp);
                        r55 = call_f(f_001A9018, 0x1A8B98, frame.sp);
                        v57 = call_wide(f_003A3CC8, 0x1A8BA0, Num(abs(r55)));
                        v63 = call(f_003A2E28, 0x1A8BB0, v57, (uint64_t)((int64_t)0xFF40 << 0x2E));
                        v24 = i32(0x483E10);
                        if (v63 >= 0) goto L1A8BFC;
                        ++v9;
                        if (!(0.5f < r50)) goto L1A8C00;
                    } else {
                        v38 = call(f_001AA100, 0x1A8B64, frame.sp);
                        v24 = i32(0x483E10);
                        if (v38 == 0) goto L1A8BFC;
                        v43 = call(f_001A93B8, 0x1A8B74, frame.sp);
                        v24 = i32(0x483E10);
                        if (v43 != 0) goto L1A8BFC;
                    }
                    v71 = u64(frame.sp + 8);
                    u64(self) = u64(frame.sp);
                    u64(self + 8) = v71;
                    v72 = 1;
                    return ret(v72);
                }
            }
L1A8BFC:
            ++v9;
L1A8C00:
            if (v9 >= v24) break;
        }
    }
    v72 = 0;
    return ret(v72);
}
DECOMP_PORT(001A8AD0, 0)

static void decomp_001A8C30(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r98;
    int32_t v68;
    int32_t v69;
    int32_t v6;
    int32_t v38;
    int32_t v74;
    int32_t v11;
    Num r47;
    Num r81;
    int32_t v18;
    Num r50;
    Num r53;
    Num r29;
    int32_t v30;
    v6 = call(f_001A9758, 0x1A8C44, self);
    if (v6 != 0) {
        v11 = i32(self);
        v6 = 0x4836D0;
        v18 = i32(self + 4) * 0xB4 + 0x4836D0;
        if ((uint32_t)(v11 - 1) < (uint32_t)6) {
            if (v11 != 2) {
                if (v11 == 3) {
                    v68 = i32(self + 8);
                    v6 = (uint32_t)v68 < (uint32_t)0x20;
                    if (v68 < 0) goto L1A9004;
                    v69 = v6 == 0;
                    v6 = v68 * 4;
                    if (v69 != 0) goto L1A9004;
                    r29 = 0.0f;
                    v6 = v18 + v6;
                    if (i32(v6 + 0x20) == 0) return ret_f(r29, v6);
                    r29 = 1.0f;
                    return ret_f(r29, v6);
                }
                if (v11 == 4) {
                    r29 = 0.0f;
                    v6 = i32(v18 + 0xA0) & i32(self + 8);
                } else {
                    if (v11 == 5) {
                        v38 = i32(self + 8);
                        v6 = 0x400000 /* "rdtrdmg.sfx" */;
                        if ((uint32_t)v38 >= (uint32_t)8) goto L1A9004;
                        if (v38 == 1) {
                            v6 = 0x480000;
                            r29 = max(f32(0x483DE0), 0.0f);
                            return ret_f(r29, v6);
                        }
                        if (v38 == 2) {
                            v6 = 0x480000;
                            r47 = f32(0x483DE4);
                            goto L1A8EEC;
                        }
                        if (v38 == 3) {
                            v6 = 0x480000;
                            r29 = max(f32(0x483DE4), 0.0f);
                            return ret_f(r29, v6);
                        }
                        if (v38 == 4) {
                            v6 = 0x480000;
                            r53 = f32(0x483DE0);
                            goto L1A8F30;
                        }
                        if (v38 == 5) {
                            v6 = 0x480000;
                            r50 = f32(0x483DE0);
                        } else {
                            if (v38 == 6) {
                                v6 = 0x480000;
                                r53 = f32(0x483DE4);
                                goto L1A8F30;
                            }
                            if (v38 != 7) {
                                v6 = 0x480000;
                                r47 = f32(0x483DE0);
                                goto L1A8EEC;
                            }
                            v6 = 0x480000;
                            r50 = f32(0x483DE4);
                        }
                        r29 = (r50 + 1.0f) * 0.5f;
                        return ret_f(r29, v6);
                    }
                    if (v11 == 6) {
                        v30 = i32(self + 8);
                        v6 = v30 < 2;
                        if (v30 == 1) {
                            r29 = 0.0f;
                            v6 = i32(0x483DF0);
                        } else if (v6 == 0) {
                            v6 = 2;
                            if (v30 != 2) goto L1A9004;
                            r29 = 0.0f;
                            v6 = i32(0x483DEC);
                        } else {
                            if (v30 != 0) goto L1A9004;
                            r29 = 0.0f;
                            v6 = i32(0x483DE8);
                        }
                    } else {
                        v6 = 0x480000;
                        if (i32(0x483DDC) != 0) goto L1A9004;
                        v6 = call(f_0033C2B0, 0x1A8FF8);
                        r29 = 0.0f;
                    }
                }
                if (v6 == 0) return ret_f(r29, v6);
                r29 = 1.0f;
                return ret_f(r29, v6);
            }
            v74 = i32(self + 8);
            v6 = 0x400000 /* "rdtrdmg.sfx" */;
            if ((uint32_t)v74 >= (uint32_t)0x20) goto L1A9004;
            v6 -= 0x4350;
            if (v74 == 1) {
                r98 = f32(v18);
            } else {
                if (v74 == 2) {
                    r47 = f32(v18 + 4);
                    goto L1A8EEC;
                }
                if (v74 == 3) {
                    r98 = f32(v18 + 4);
                } else {
                    if (v74 == 4) {
                        r47 = f32(v18 + 0xC);
                        goto L1A8EEC;
                    }
                    if (v74 == 5) {
                        r98 = f32(v18 + 0xC);
                    } else {
                        if (v74 == 6) {
                            r47 = f32(v18 + 8);
                            goto L1A8EEC;
                        }
                        if (v74 == 7) {
                            r98 = f32(v18 + 8);
                        } else {
                            if (v74 == 8) {
                                r47 = f32(v18 + 0x10);
                                goto L1A8EEC;
                            }
                            if (v74 == 9) {
                                r98 = f32(v18 + 0x10);
                            } else {
                                if (v74 == 0xA) {
                                    r47 = f32(v18 + 0x14);
                                    goto L1A8EEC;
                                }
                                if (v74 == 0xB) {
                                    r98 = f32(v18 + 0x14);
                                } else {
                                    if (v74 == 0xC) {
                                        r47 = f32(v18 + 0x18);
                                        goto L1A8EEC;
                                    }
                                    if (v74 == 0xD) {
                                        r98 = f32(v18 + 0x18);
                                    } else {
                                        if (v74 == 0xE) {
                                            r47 = f32(v18 + 0x1C);
                                            goto L1A8EEC;
                                        }
                                        if (v74 != 0xF) {
                                            if (v74 == 0x10) {
                                                r53 = f32(v18);
                                                goto L1A8F30;
                                            }
                                            if (v74 == 0x11) {
                                                r53 = f32(v18 + 4);
                                                goto L1A8F30;
                                            }
                                            if (v74 == 0x12) {
                                                r53 = f32(v18 + 0xC);
                                                goto L1A8F30;
                                            }
                                            if (v74 == 0x13) {
                                                r53 = f32(v18 + 8);
                                                goto L1A8F30;
                                            }
                                            if (v74 == 0x14) {
                                                r53 = f32(v18 + 0x10);
                                                goto L1A8F30;
                                            }
                                            if (v74 == 0x15) {
                                                r53 = f32(v18 + 0x14);
                                                goto L1A8F30;
                                            }
                                            if (v74 == 0x16) {
                                                r53 = f32(v18 + 0x18);
                                                goto L1A8F30;
                                            }
                                            if (v74 == 0x17) {
                                                r53 = f32(v18 + 0x1C);
                                                goto L1A8F30;
                                            }
                                            if (v74 == 0x18) {
                                                r81 = f32(v18);
                                            } else if (v74 == 0x19) {
                                                r81 = f32(v18 + 4);
                                            } else if (v74 == 0x1A) {
                                                r81 = f32(v18 + 0xC);
                                            } else if (v74 == 0x1B) {
                                                r81 = f32(v18 + 8);
                                            } else if (v74 == 0x1C) {
                                                r81 = f32(v18 + 0x10);
                                            } else if (v74 == 0x1D) {
                                                r81 = f32(v18 + 0x14);
                                            } else if (v74 == 0x1E) {
                                                r81 = f32(v18 + 0x18);
                                            } else {
                                                if (v74 != 0x1F) {
                                                    r47 = f32(v18);
                                                    goto L1A8EEC;
                                                }
                                                r81 = f32(v18 + 0x1C);
                                            }
                                            r29 = (r81 + 1.0f) * 0.5f;
                                            return ret_f(r29, v6);
                                        }
                                        r98 = f32(v18 + 0x1C);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            r29 = max(r98, 0.0f);
            return ret_f(r29, v6);
L1A8F30:
            r29 = (1.0f - r53) * 0.5f;
            return ret_f(r29, v6);
L1A8EEC:
            r29 = max(-r47, 0.0f);
            return ret_f(r29, v6);
        }
    }
L1A9004:
    r29 = 0.0f;
    return ret_f(r29, v6);
}
DECOMP_PORT(001A8C30, kDiffFloatRet | kDiffNoResult)

static void decomp_001A9018(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    int32_t v27;
    int32_t v10 = i32(self);
    Num result = 0.0f;
    if (v10 != 1) {
        int32_t v13 = i32(self + 4);
        int32_t v20 = v13 * 0xB4 + 0x4836D0;
        int32_t v22 = frame.sp;
        if ((v20 & 7) == 0) {
            int32_t v33 = v20 + 0xA0;
            v27 = frame.sp + 0xA0;
            for (;;) {
                uint64_t v35 = u64(v20 + 8);
                uint64_t v36 = u64(v20 + 0x10);
                uint64_t v37 = u64(v20 + 0x18);
                u64(v22) = u64(v20);
                u64(v22 + 8) = v35;
                u64(v22 + 0x10) = v36;
                u64(v22 + 0x18) = v37;
                v20 += 0x20;
                v22 += 0x20;
                if (v20 == v33) break;
            }
        } else {
            int32_t v23 = v20 + 0xA0;
            v27 = frame.sp + 0xA0;
            for (;;) {
                uint64_t v29 = u64(v20 + 8);
                uint64_t v30 = u64(v20 + 0x10);
                uint64_t v31 = u64(v20 + 0x18);
                u64(v22) = u64(v20);
                u64(v22 + 8) = v29;
                u64(v22 + 0x10) = v30;
                u64(v22 + 0x18) = v31;
                v20 += 0x20;
                v22 += 0x20;
                if (v20 == v23) break;
            }
        }
        uint64_t v39 = u64(v20 + 8);
        int32_t v40 = i32(v20 + 0x10);
        u64(v22) = u64(v20);
        u64(v22 + 8) = v39;
        int32_t v43 = v13 * 0xB4;
        i32(v22 + 0x10) = v40;
        uint64_t v47 = u64(0x483DE8);
        int32_t v48 = i32(0x483DF0);
        u64(frame.sp + 0xC0) = u64(0x483DE0);
        u64(frame.sp + 0xC8) = v47;
        i32(frame.sp + 0xD0) = v48;
        int32_t v50 = v43 + 0x483A58;
        int32_t v51 = v43 + 0x4836D0;
        int32_t v55 = v50 + 0xA0;
        if (((v50 | v51) & 7) == 0) {
            for (;;) {
                uint64_t v61 = u64(v50 + 8);
                uint64_t v62 = u64(v50 + 0x10);
                uint64_t v63 = u64(v50 + 0x18);
                u64(v51) = u64(v50);
                u64(v51 + 8) = v61;
                u64(v51 + 0x10) = v62;
                u64(v51 + 0x18) = v63;
                v50 += 0x20;
                v51 += 0x20;
                if (v50 == v55) break;
            }
        } else {
            for (;;) {
                uint64_t v57 = u64(v50 + 8);
                uint64_t v58 = u64(v50 + 0x10);
                uint64_t v59 = u64(v50 + 0x18);
                u64(v51) = u64(v50);
                u64(v51 + 8) = v57;
                u64(v51 + 0x10) = v58;
                u64(v51 + 0x18) = v59;
                v50 += 0x20;
                v51 += 0x20;
                if (v50 == v55) break;
            }
        }
        uint64_t v65 = u64(v50 + 8);
        int32_t v66 = i32(v50 + 0x10);
        u64(v51) = u64(v50);
        u64(v51 + 8) = v65;
        i32(v51 + 0x10) = v66;
        u64(0x483DE0) = u64(0x483DF8);
        u64(0x483DE8) = u64(0x483E00);
        i32(0x483DF0) = i32(0x483E08);
        result = call_f(f_001A8C30, 0x1A9298, self);
        v10 = v13 * 0xB4 + 0x4836D0;
        int32_t v82 = frame.sp;
        if ((v10 & 7) == 0) {
            for (;;) {
                uint64_t v88 = u64(v82 + 8);
                uint64_t v89 = u64(v82 + 0x10);
                uint64_t v90 = u64(v82 + 0x18);
                u64(v10) = u64(v82);
                u64(v10 + 8) = v88;
                u64(v10 + 0x10) = v89;
                u64(v10 + 0x18) = v90;
                v82 += 0x20;
                v10 += 0x20;
                if (v82 == v27) break;
            }
        } else {
            for (;;) {
                uint64_t v84 = u64(v82 + 8);
                uint64_t v85 = u64(v82 + 0x10);
                uint64_t v86 = u64(v82 + 0x18);
                u64(v10) = u64(v82);
                u64(v10 + 8) = v84;
                u64(v10 + 0x10) = v85;
                u64(v10 + 0x18) = v86;
                v82 += 0x20;
                v10 += 0x20;
                if (v82 == v27) break;
            }
        }
        uint64_t v92 = u64(v82 + 8);
        int32_t v93 = i32(v82 + 0x10);
        u64(v10) = u64(v82);
        u64(v10 + 8) = v92;
        i32(v10 + 0x10) = v93;
        uint64_t v96 = u64(frame.sp + 0xC8);
        int32_t v97 = i32(frame.sp + 0xD0);
        u64(0x483DE0) = u64(frame.sp + 0xC0);
        u64(0x483DE8) = v96;
        i32(0x483DF0) = v97;
    }
    return ret_f(result, v10);
}
DECOMP_PORT(001A9018, kDiffFloatRet | kDiffNoResult)

static void decomp_001A93B8(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    int32_t v11;
    int32_t v26;
    if (i32(self) != 1) {
        int32_t v12 = i32(self + 4);
        int32_t v19 = v12 * 0xB4 + 0x4836D0;
        int32_t v21 = frame.sp;
        if ((v19 & 7) == 0) {
            int32_t v32 = v19 + 0xA0;
            v26 = frame.sp + 0xA0;
            for (;;) {
                uint64_t v34 = u64(v19 + 8);
                uint64_t v35 = u64(v19 + 0x10);
                uint64_t v36 = u64(v19 + 0x18);
                u64(v21) = u64(v19);
                u64(v21 + 8) = v34;
                u64(v21 + 0x10) = v35;
                u64(v21 + 0x18) = v36;
                v19 += 0x20;
                v21 += 0x20;
                if (v19 == v32) break;
            }
        } else {
            int32_t v22 = v19 + 0xA0;
            v26 = frame.sp + 0xA0;
            for (;;) {
                uint64_t v28 = u64(v19 + 8);
                uint64_t v29 = u64(v19 + 0x10);
                uint64_t v30 = u64(v19 + 0x18);
                u64(v21) = u64(v19);
                u64(v21 + 8) = v28;
                u64(v21 + 0x10) = v29;
                u64(v21 + 0x18) = v30;
                v19 += 0x20;
                v21 += 0x20;
                if (v19 == v22) break;
            }
        }
        uint64_t v38 = u64(v19 + 8);
        int32_t v39 = i32(v19 + 0x10);
        u64(v21) = u64(v19);
        u64(v21 + 8) = v38;
        int32_t v42 = v12 * 0xB4;
        i32(v21 + 0x10) = v39;
        uint64_t v46 = u64(0x483DE8);
        int32_t v47 = i32(0x483DF0);
        u64(frame.sp + 0xC0) = u64(0x483DE0);
        u64(frame.sp + 0xC8) = v46;
        i32(frame.sp + 0xD0) = v47;
        int32_t v49 = v42 + 0x483A58;
        int32_t v50 = v42 + 0x4836D0;
        int32_t v54 = v49 + 0xA0;
        if (((v49 | v50) & 7) == 0) {
            for (;;) {
                uint64_t v60 = u64(v49 + 8);
                uint64_t v61 = u64(v49 + 0x10);
                uint64_t v62 = u64(v49 + 0x18);
                u64(v50) = u64(v49);
                u64(v50 + 8) = v60;
                u64(v50 + 0x10) = v61;
                u64(v50 + 0x18) = v62;
                v49 += 0x20;
                v50 += 0x20;
                if (v49 == v54) break;
            }
        } else {
            for (;;) {
                uint64_t v56 = u64(v49 + 8);
                uint64_t v57 = u64(v49 + 0x10);
                uint64_t v58 = u64(v49 + 0x18);
                u64(v50) = u64(v49);
                u64(v50 + 8) = v56;
                u64(v50 + 0x10) = v57;
                u64(v50 + 0x18) = v58;
                v49 += 0x20;
                v50 += 0x20;
                if (v49 == v54) break;
            }
        }
        uint64_t v64 = u64(v49 + 8);
        int32_t v65 = i32(v49 + 0x10);
        u64(v50) = u64(v49);
        u64(v50 + 8) = v64;
        i32(v50 + 0x10) = v65;
        u64(0x483DE0) = u64(0x483DF8);
        u64(0x483DE8) = u64(0x483E00);
        i32(0x483DF0) = i32(0x483E08);
        int32_t v72 = call(f_001AA100, 0x1A9634, self);
        int32_t v81 = v12 * 0xB4 + 0x4836D0;
        int32_t v83 = frame.sp;
        if ((v81 & 7) == 0) {
            for (;;) {
                uint64_t v89 = u64(v83 + 8);
                uint64_t v90 = u64(v83 + 0x10);
                uint64_t v91 = u64(v83 + 0x18);
                u64(v81) = u64(v83);
                u64(v81 + 8) = v89;
                u64(v81 + 0x10) = v90;
                u64(v81 + 0x18) = v91;
                v83 += 0x20;
                v81 += 0x20;
                if (v83 == v26) break;
            }
        } else {
            for (;;) {
                uint64_t v85 = u64(v83 + 8);
                uint64_t v86 = u64(v83 + 0x10);
                uint64_t v87 = u64(v83 + 0x18);
                u64(v81) = u64(v83);
                u64(v81 + 8) = v85;
                u64(v81 + 0x10) = v86;
                u64(v81 + 0x18) = v87;
                v83 += 0x20;
                v81 += 0x20;
                if (v83 == v26) break;
            }
        }
        uint64_t v93 = u64(v83 + 8);
        int32_t v94 = i32(v83 + 0x10);
        u64(v81) = u64(v83);
        u64(v81 + 8) = v93;
        i32(v81 + 0x10) = v94;
        v11 = v72;
        uint64_t v97 = u64(frame.sp + 0xC8);
        int32_t v98 = i32(frame.sp + 0xD0);
        u64(0x483DE0) = u64(frame.sp + 0xC0);
        u64(0x483DE8) = v97;
        i32(0x483DF0) = v98;
    } else {
        v11 = 0;
    }
    return ret(v11);
}
DECOMP_PORT(001A93B8, 0)

static void decomp_001A9758(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v19;
    int32_t v10 = i32(self);
    int32_t v14 = i32(self + 4) * 0xB4 + 0x483774;
    uint64_t v16 = u64(v14 + 8);
    u64(frame.sp) = u64(v14);
    u64(frame.sp + 8) = v16;
    if (v10 != 4) {
        if (v10 != 3) {
            v19 = v10 != 0;
            if (v10 == 2) {
                int32_t v26 = i32(self + 8);
                if ((uint32_t)v26 >= (uint32_t)0x20) {
                    call(f_00331DF0, 0x1A9890, 0x3FBD50 /* "ControlExists: unhandled axis %d" */, v26, v10, self);
                    v19 = 0;
                } else if (v26 != 2 && v26 != 3 && v26 != 0x11 && v26 != 0x19) {
                    if (v26 != 4 && v26 != 5 && v26 != 0x12 && v26 != 0x1A) {
                        if (v26 != 6 && v26 != 7 && v26 != 0x13 && v26 != 0x1B) {
                            if (v26 != 8 && v26 != 9 && v26 != 0x14 && v26 != 0x1C) {
                                if (v26 != 0xA && v26 != 0xB && v26 != 0x15 && v26 != 0x1D) {
                                    if (v26 != 0xC && v26 != 0xD && v26 != 0x16 && v26 != 0x1E) {
                                        if (v26 != 0xE && v26 != 0xF && v26 != 0x17 && v26 != 0x1F) {
                                            v19 = i32(frame.sp) & 1;
                                        } else {
                                            v19 = (i32(frame.sp) >> 7) & 1;
                                        }
                                    } else {
                                        v19 = (i32(frame.sp) >> 6) & 1;
                                    }
                                } else {
                                    v19 = (i32(frame.sp) >> 5) & 1;
                                }
                            } else {
                                v19 = (i32(frame.sp) >> 4) & 1;
                            }
                        } else {
                            v19 = (i32(frame.sp) >> 2) & 1;
                        }
                    } else {
                        v19 = (i32(frame.sp) >> 3) & 1;
                    }
                } else {
                    v19 = (i32(frame.sp) >> 1) & 1;
                }
            }
        } else {
            v19 = (int32_t)((uint32_t)i32(frame.sp + 4) >> (i32(self + 8) & 0x1F)) & 1;
        }
    } else {
        v19 = (i32(frame.sp) >> 0xF) & 1;
    }
    return ret(v19);
}
DECOMP_PORT(001A9758, 0)

static void decomp_001A98A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v64;
    int32_t v65;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    call(f_001A6F78, 0x1A98B4);
    int32_t i = 0;
    if (i32(0x483E10) > 0) {
        int32_t v12 = i32(self);
        for (;;) {
            int32_t v20 = i32(i * 0x18 + i32(0x483E0C) + 8);
            if (v20 != v12) {
                v64 = i32(0x483E10);
            } else {
                if ((uint32_t)(v20 - 1) >= (uint32_t)6) {
                    v64 = i32(0x483E10);
                } else {
                    if (v20 == 2) {
                        v35 = i32(self + 8);
                        v36 = i * 0x18 + i32(0x483E0C);
                        v37 = i32(v36 + 0xC);
                    } else if (v20 == 3) {
                        v35 = i32(self + 8);
                        v36 = i * 0x18 + i32(0x483E0C);
                        v37 = i32(v36 + 0xC);
                    } else if (v20 == 4) {
                        v35 = i32(self + 8);
                        v36 = i * 0x18 + i32(0x483E0C);
                        v37 = i32(v36 + 0xC);
                    } else if (v20 == 5) {
                        v35 = i32(self + 8);
                        v36 = i * 0x18 + i32(0x483E0C);
                        v37 = i32(v36 + 0xC);
                    } else if (v20 == 6) {
                        v35 = i32(self + 8);
                        v36 = i * 0x18 + i32(0x483E0C);
                        v37 = i32(v36 + 0xC);
                    } else {
                        v35 = u8(self + 8);
                        v36 = i * 0x18 + i32(0x483E0C);
                        v37 = u8(v36 + 0xC);
                    }
                    v64 = i32(0x483E10);
                    if (v35 == v37) {
                        v65 = v36;
                        return ret(v65);
                    }
                }
            }
            ++i;
            if (i >= v64) break;
        }
    }
    v65 = 0;
    return ret(v65);
}
DECOMP_PORT(001A98A0, 0)

static void decomp_001A99F0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1A9A04, 0x4836C8);
    call(f_00134708, 0x1A9A18, 0x4836B8, 0x3FBE18 /* "ControlStrings:JoyAXPlus" */);
    call(f_00134708, 0x1A9A2C, 0x4836A8, 0x3FBE38 /* "ControlStrings:JoyAYPlus" */);
    call(f_00134708, 0x1A9A40, 0x483698, 0x3FBE58 /* "ControlStrings:JoyBXPlus" */);
    call(f_00134708, 0x1A9A54, 0x483688, 0x3FBE78 /* "ControlStrings:JoyBYPlus" */);
    call(f_00134708, 0x1A9A68, 0x483678, 0x3FBE98 /* "ControlStrings:JoyAXMinus" */);
    call(f_00134708, 0x1A9A7C, 0x483668, 0x3FBEB8 /* "ControlStrings:JoyAYMinus" */);
    call(f_00134708, 0x1A9A90, 0x483658, 0x3FBED8 /* "ControlStrings:JoyBXMinus" */);
    call(f_00134708, 0x1A9AA4, 0x483648, 0x3FBEF8 /* "ControlStrings:JoyBYMinus" */);
    call(f_00134708, 0x1A9AB8, 0x483638, 0x3FBF18 /* "ControlStrings:JoyALeft" */);
    call(f_00134708, 0x1A9ACC, 0x483628, 0x3FBF30 /* "ControlStrings:JoyARight" */);
    call(f_00134708, 0x1A9AE0, 0x483618, 0x3FBF50 /* "ControlStrings:JoyAUp" */);
    call(f_00134708, 0x1A9AF4, 0x483608, 0x3FBF68 /* "ControlStrings:JoyADown" */);
    call(f_00134708, 0x1A9B08, 0x4835F8, 0x3FBF80 /* "ControlStrings:JoyBLeft" */);
    call(f_00134708, 0x1A9B1C, 0x4835E8, 0x3FBF98 /* "ControlStrings:JoyBRight" */);
    call(f_00134708, 0x1A9B30, 0x4835D8, 0x3FBFB8 /* "ControlStrings:JoyBUp" */);
    call(f_00134708, 0x1A9B44, 0x4835C8, 0x3FBFD0 /* "ControlStrings:JoyBDown" */);
    call(f_00134708, 0x1A9B58, 0x4835B8, 0x3FBFE8 /* "ControlStrings:Button1" */);
    call(f_00134708, 0x1A9B6C, 0x4835A8, 0x3FC000 /* "ControlStrings:Button2" */);
    call(f_00134708, 0x1A9B80, 0x483598, 0x3FC018 /* "ControlStrings:Button3" */);
    call(f_00134708, 0x1A9B94, 0x483588, 0x3FC030 /* "ControlStrings:Button4" */);
    call(f_00134708, 0x1A9BA8, 0x483578, 0x3FC048 /* "ControlStrings:Button5" */);
    call(f_00134708, 0x1A9BBC, 0x483568, 0x3FC060 /* "ControlStrings:Button6" */);
    call(f_00134708, 0x1A9BD0, 0x483558, 0x3FC078 /* "ControlStrings:Button7" */);
    call(f_00134708, 0x1A9BE4, 0x483548, 0x3FC090 /* "ControlStrings:Button8" */);
    call(f_00134708, 0x1A9BF8, 0x483538, 0x3FC0A8 /* "ControlStrings:Button9" */);
    call(f_00134708, 0x1A9C0C, 0x483528, 0x3FC0C0 /* "ControlStrings:Button10" */);
    call(f_00134708, 0x1A9C20, 0x483518, 0x3FC0D8 /* "ControlStrings:Button11" */);
    call(f_00134708, 0x1A9C34, 0x483508, 0x3FC0F0 /* "ControlStrings:Button12" */);
    call(f_00134708, 0x1A9C48, 0x4834F8, 0x3FC108 /* "ControlStrings:Button13" */);
    call(f_00134708, 0x1A9C5C, 0x4834E8, 0x3FC120 /* "ControlStrings:Button14" */);
    call(f_00134708, 0x1A9C70, 0x4834D8, 0x3FC138 /* "ControlStrings:Button15" */);
    call(f_00134708, 0x1A9C84, 0x4834C8, 0x3FC150 /* "ControlStrings:Button16" */);
    call(f_00134708, 0x1A9C98, 0x4834B8, 0x3FC168 /* "ControlStrings:POVLeft" */);
    call(f_00134708, 0x1A9CAC, 0x4834A8, 0x3FC180 /* "ControlStrings:POVRight" */);
    call(f_00134708, 0x1A9CC0, 0x483498, 0x3FC198 /* "ControlStrings:POVFront" */);
    call(f_00134708, 0x1A9CD4, 0x483488, 0x3FC1B0 /* "ControlStrings:POVBack" */);
    call(f_00134708, 0x1A9CE8, 0x483478, 0x3FC1C8 /* "ControlStrings:MouseUp" */);
    call(f_00134708, 0x1A9CFC, 0x483468, 0x3FC1E0 /* "ControlStrings:MouseDown" */);
    call(f_00134708, 0x1A9D10, 0x483458, 0x3FC200 /* "ControlStrings:MouseLeft" */);
    call(f_00134708, 0x1A9D24, 0x483448, 0x3FC220 /* "ControlStrings:MouseRight" */);
    call(f_00134708, 0x1A9D38, 0x483438, 0x3FC240 /* "ControlStrings:MouseButtonLeft" */);
    call(f_00134708, 0x1A9D4C, 0x483428, 0x3FC260 /* "ControlStrings:MouseButtonMiddle" */);
    call(f_00134708, 0x1A9D60, 0x483418, 0x3FC288 /* "ControlStrings:MouseButtonRight" */);
    call(f_00134708, 0x1A9D74, 0x483408, 0x3FC2A8 /* "ControlStrings:KeySHIFT" */);
    call(f_00134708, 0x1A9D88, 0x4833F8, 0x3FC2C0 /* "ControlStrings:KeyCTRL" */);
    call(f_00134708, 0x1A9D9C, 0x4833E8, 0x3FC2D8 /* "ControlStrings:KeyRSHIFT" */);
    call(f_00134708, 0x1A9DB0, 0x4833D8, 0x3FC2F8 /* "ControlStrings:KeyRCTRL" */);
    call(f_00134708, 0x1A9DC4, 0x4833C8, 0x3FC310 /* "ControlStrings:KeyINS" */);
    call(f_00134708, 0x1A9DD8, 0x4833B8, 0x3FC328 /* "ControlStrings:KeyDEL" */);
    call(f_00134708, 0x1A9DEC, 0x4833A8, 0x3FC340 /* "ControlStrings:KeySPACE" */);
    call(f_00134708, 0x1A9E00, 0x483398, 0x3FC358 /* "ControlStrings:KeyUP" */);
    call(f_00134708, 0x1A9E14, 0x483388, 0x3FC370 /* "ControlStrings:KeyDOWN" */);
    call(f_00134708, 0x1A9E28, 0x483378, 0x3FC388 /* "ControlStrings:KeyLEFT" */);
    call(f_00134708, 0x1A9E3C, 0x483368, 0x3FC3A0 /* "ControlStrings:KeyRIGHT" */);
    return tail(frame, f_00134708, 0x483358, 0x3FC3B8 /* "ControlStrings:Unknown" */);
}
DECOMP_PORT(001A99F0, 0)

static void decomp_001A9E58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(b + 8);
    int32_t v5 = (uint32_t)(v1 - 1) < (uint32_t)6;
    i32(self) = v1;
    if (v5 != 0) {
        if (v1 != 1) {
            int32_t v12 = i32(b + 0xC);
            i32(self + 8) = v12;
            return ret(v12);
        }
        v5 = u8(b + 0xC);
        i8(self + 8) = v5;
    }
    return ret(v5);
}
DECOMP_PORT(001A9E58, kDiffNoResult)

static void decomp_001A9EA8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v24;
    int32_t i = 0;
    call(f_001A6F78, 0x1A9EDC);
    int32_t v18 = i32(0x483E10);
    if (v18 > 0) {
        for (;;) {
            v24 = i * 0x18;
            int32_t v28 = call(f_003A72D8, 0x1A9F08, i32(v24 + i32(0x483E0C)), b);
            int32_t v32 = i32(0x483E10);
            if (v28 == 0) {
                v18 = call(f_001A9E58, 0x1A9F20, self, i32(0x483E0C) + v24);
                return ret(v18);
            }
            ++i;
            v18 = i < v32;
            if (v18 == 0) break;
        }
    }
    i32(self) = 0;
    return ret(v18);
}
DECOMP_PORT(001A9EA8, kDiffNoResult)

static void decomp_001A9F60(void) {
    int32_t self = arg(0);
    int32_t v1 = 0x4836D0;
    if (((self | 0x4836D0) & 7) == 0) {
        for (;;) {
            uint64_t v12 = u64(v1 + 8);
            uint64_t v13 = u64(v1 + 0x10);
            uint64_t v14 = u64(v1 + 0x18);
            u64(self) = u64(v1);
            u64(self + 8) = v12;
            u64(self + 0x10) = v13;
            u64(self + 0x18) = v14;
            v1 += 0x20;
            self += 0x20;
            if (v1 == 0x483770) break;
        }
    } else {
        for (;;) {
            uint64_t v8 = u64(v1 + 8);
            uint64_t v9 = u64(v1 + 0x10);
            uint64_t v10 = u64(v1 + 0x18);
            u64(self) = u64(v1);
            u64(self + 8) = v8;
            u64(self + 0x10) = v9;
            u64(self + 0x18) = v10;
            v1 += 0x20;
            self += 0x20;
            if (v1 == 0x483770) break;
        }
    }
    uint64_t v15 = u64(v1);
    uint64_t v16 = u64(v1 + 8);
    int32_t v17 = i32(v1 + 0x10);
    u64(self) = v15;
    u64(self + 8) = v16;
    i32(self + 0x10) = v17;
    return ret(v15);
}
DECOMP_PORT(001A9F60, 0)
