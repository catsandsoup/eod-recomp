// A car in a race: controls, damage, wreck state, panels and return to the track.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012F4F0(void), f_0013B210(void), f_0017AEB8(void), f_0017B020(void), f_0017D470(void), f_0017D4C0(void);
void f_0017D680(void), f_0017D770(void), f_0018C148(void), f_0018D878(void), f_001E0648(void), f_001E06A8(void), f_00203238(void);
void f_002122D0(void), f_0039BB28(void), f_0039BD68(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_00188FB0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v26;
    Num r33;
    call(f_0017AEB8, 0x188FC8);
    int32_t v10 = i32(self + 0x1B50);
    if (v10 == 0) {
        v26 = i32(self + 0x1B54);
    } else {
        int32_t v11 = i32(self + 0x260);
        int32_t v15 = i32(v10);
        int32_t v16 = call_at(i32(i32(v11) + 0x3C), 0x188FE8, v11);
        call_at(i32(v15 + 0xC), 0x188FF8, i32(self + 0x1B50), v16);
        v26 = i32(self + 0x1B54);
    }
    if (v26 == 0) {
        r33 = f32(self + 0x1BF8);
    } else {
        call_at(i32(i32(v26) + 0xC), 0x189018, v26);
        r33 = f32(self + 0x1BF8);
    }
    if (!(r33 < 0.5f)) {
        f32(self + 0x1BF0) = min(f32(self + 0x1BF0) + 0.008341676f, f32(self + 0x1BEC));
    } else {
        f32(self + 0x1BF8) = r33 + 0.016683351f;
    }
    if (frame.sp != self + 0x158) {
        Num r71 = f32(self + 0x158);
        Num r80 = f32(self + 0x70);
        f32(frame.sp) = r71 * f32(self + 0x64) + f32(self + 0x15C) * f32(self + 0x68) + f32(self + 0x160) * f32(self + 0x6C);
        Num r88 = f32(self + 0x84);
        f32(frame.sp + 4) = r71 * r80 + f32(self + 0x15C) * f32(self + 0x74) + f32(self + 0x160) * f32(self + 0x78);
        f32(frame.sp + 8) = r71 * f32(self + 0x7C) + f32(self + 0x15C) * f32(self + 0x80) + f32(self + 0x160) * r88;
    } else {
        Num r52 = f32(frame.sp);
        Num r53 = f32(frame.sp + 4);
        Num r54 = f32(frame.sp + 8);
        Num r59 = f32(self + 0x70);
        Num r60 = f32(self + 0x74);
        Num r61 = f32(self + 0x78);
        Num r62 = f32(self + 0x84);
        Num r66 = f32(self + 0x7C);
        Num r67 = f32(self + 0x80);
        f32(frame.sp) = r52 * f32(self + 0x64) + r53 * f32(self + 0x68) + r54 * f32(self + 0x6C);
        f32(frame.sp + 4) = r52 * r59 + r53 * r60 + r54 * r61;
        f32(frame.sp + 8) = r52 * r66 + r53 * r67 + r54 * r62;
    }
    Num r98 = f32(self + 0x1BD4);
    Num r102 = -f32(frame.sp);
    f32(frame.sp) = r102;
    Num r107 = -f32(frame.sp + 4);
    Num r108 = -f32(frame.sp + 8);
    Num r111 = r102 + r98 * -1.5f;
    Num r112 = f32(self + 0x1BBC);
    f32(frame.sp + 4) = r107;
    f32(frame.sp + 8) = r108;
    f32(frame.sp + 0x10) = r111;
    Num r117 = r111 + r112 * -5.0f;
    Num r130 = r107 + f32(self + 0x1BD8) * -1.5f;
    Num r134 = r117 + f32(self + 0x1BC8) * -100.0f;
    f32(frame.sp + 0x14) = r130;
    Num r139 = f32(self + 0x1BDC);
    f32(frame.sp + 0x10) = r117;
    Num r142 = r108 + r139 * -1.5f;
    f32(frame.sp + 0x18) = r142;
    Num r145 = r130 + f32(self + 0x1BC0) * -5.0f;
    f32(frame.sp + 0x14) = r145;
    Num r146 = f32(self + 0x1BC4);
    f32(frame.sp + 0x10) = r134;
    Num r148 = r142 + r146 * -5.0f;
    f32(frame.sp + 0x18) = r148;
    Num r151 = r145 + f32(self + 0x1BCC) * -100.0f;
    f32(frame.sp + 0x14) = r151;
    f32(self + 0x1BBC) = r112 + r134 * 0.016683351f;
    f32(frame.sp + 0x18) = r148 + f32(self + 0x1BD0) * -100.0f;
    f32(self + 0x1BC0) = f32(self + 0x1BC0) + r151 * 0.016683351f;
    f32(self + 0x1BC4) = f32(self + 0x1BC4) + f32(frame.sp + 0x18) * 0.016683351f;
    f32(self + 0x1BC8) = f32(self + 0x1BC8) + f32(self + 0x1BBC) * 0.016683351f;
    f32(self + 0x1BCC) = f32(self + 0x1BCC) + f32(self + 0x1BC0) * 0.016683351f;
    f32(self + 0x1BD0) = f32(self + 0x1BD0) + f32(self + 0x1BC4) * 0.016683351f;
    f32(self + 0x1BD4) = f32(self + 0x1BD4) * 0.95f;
    f32(self + 0x1BD8) = f32(self + 0x1BD8) * 0.95f;
    f32(self + 0x1BDC) = f32(self + 0x1BDC) * 0.95f;
    Num r183 = f32(frame.sp + 4);
    f32(self + 0x1BD4) = f32(self + 0x1BD4) + f32(frame.sp) * 0.050000012f;
    f32(self + 0x1BD8) = f32(self + 0x1BD8) + r183 * 0.050000012f;
    f32(self + 0x1BDC) = f32(self + 0x1BDC) + f32(frame.sp + 8) * 0.050000012f;
    i32(self + 0x1BDC) = 0;
    Num r192 = f32(self + 0x1BD0);
    i32(self + 0x1BD8) = 0;
    if (r192 < -0.043633237f) {
        r192 = -0.043633237f;
        f32(self + 0x1BD0) = -0.043633237f;
        f32(self + 0x1BC4) = max(f32(self + 0x1BDC), f32(self + 0x1BC4));
    }
    f32(self + 0x1BD0) = min(r192, 0.26179942f);
    return ret(self + 0x1BBC);
}
DECOMP_PORT(00188FB0, 0)

static void decomp_00189380(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v81;
    int32_t v13 = b + i32(self + 4);
    call(f_003A5FD0, 0x1893B4, v13, 0, 0xBCC);
    int32_t v20 = call(f_0017B020, 0x1893C0, self, b);
    uint64_t v24 = u64(self + 0x3C);
    uint64_t v25 = u64(self + 0x44);
    uint64_t v26 = u64(self + 0x4C);
    u64(v20) = u64(self + 0x34);
    u64(v20 + 8) = v24;
    u64(v20 + 0x10) = v25;
    u64(v20 + 0x18) = v26;
    uint64_t v28 = u64(self + 0x5C);
    u64(v20 + 0x20) = u64(self + 0x54);
    u64(v20 + 0x28) = v28;
    int32_t v34 = v13 + 0x7C;
    int32_t v35 = i32(self + 0x1B9C);
    int32_t v36 = self + 0x1A00;
    f32(v13 + 0x34) = f32(self + 0x1B60);
    int32_t v37 = 3;
    int32_t v38 = u16(self + 0x94);
    f32(v13 + 0x4C) = f32(self + 0x1B64);
    i32(v13 + 0x48) = v35;
    Num r43 = f32(self + 0x1B80);
    i16(v20 + 0x30) = v38;
    f32(v13 + 0x3C) = r43;
    f32(v13 + 0x38) = f32(self + 0x1B84);
    f32(v13 + 0x40) = f32(self + 0x1B74);
    Num r47 = f32(self + 0x1B88);
    f32(v13 + 0x50) = 100.0f;
    f32(v13 + 0x44) = r47;
    f32(v13 + 0x1EC) = 1.0f;
    int32_t v49 = i32(self + 0x10C);
    u64(v13 + 0x70) = u64(self + 0x104);
    i32(v13 + 0x78) = v49;
    int32_t v51 = i32(self + 0x1BE8);
    f32(v13 + 0x64) = f32(self + 0x1B64);
    i32(v13 + 0x258) = v51;
    int32_t v53 = i32(self + 0x3D4);
    f32(v13 + 0x24C) = f32(self + 0x1BEC);
    f32(v13 + 0x250) = f32(self + 0x1BF0);
    f32(v13 + 0x254) = f32(self + 0x1BF4);
    i32(v13 + 0x25C) = v53;
    int32_t v57 = i32(self + 0x1BD0);
    u64(v13 + 0x1F8) = u64(self + 0x1BC8);
    i32(v13 + 0x200) = v57;
    for (;;) {
        int32_t v59 = i32(v36 + 0x34);
        u64(frame.sp) = u64(v36 + 0x2C);
        i32(frame.sp + 8) = v59;
        --v37;
        Num r62 = f32(self + 0x28);
        Num r64 = f32(self + 0x30);
        f32(frame.sp + 4) = f32(frame.sp + 4) - f32(self + 0x2C) + f32(v36 + 0xC);
        f32(frame.sp) = f32(frame.sp) - r62;
        f32(frame.sp + 8) = f32(frame.sp + 8) - r64;
        int32_t v72 = i32(frame.sp + 8);
        u64(v34) = u64(frame.sp);
        i32(v34 + 8) = v72;
        i32(frame.sp + 0x10) = 0;
        f32(frame.sp + 0x14) = 1.0f;
        i32(frame.sp + 0x18) = 0;
        int32_t v74 = i32(frame.sp + 0x18);
        u64(v34 + 0xC) = u64(frame.sp + 0x10);
        i32(v34 + 0x14) = v74;
        f32(v34 + 0x18) = f32(v36 + 0xC);
        f32(v34 + 0x1C) = f32(v36 + 0x14);
        f32(v34 + 0x20) = f32(v36 + 0x18);
        f32(v34 + 0x24) = f32(v36);
        f32(v34 + 0x28) = f32(v36 + 8);
        f32(v34 + 0x2C) = f32(v36 + 0x48);
        v81 = u64(v36 + 0x3C);
        u64(v34 + 0x30) = v81;
        f32(v34 + 0x38) = f32(v36 + 0x10);
        int32_t v84 = i32(v36 + 0x1C);
        i32(v34 + 0x54) = i32(v36 + 0x50);
        v36 += 0x54;
        i32(v34 + 0x58) = v84;
        i32(v34 + 0x3C) = 0;
        f32(v34 + 0x48) = 0.0f;
        f32(v34 + 0x44) = 0.0f;
        f32(v34 + 0x40) = 0.0f;
        f32(v34 + 0x4C) = 0.0f;
        f32(v34 + 0x50) = 0.0f;
        v34 += 0x5C;
        if (v37 < 0) {
            int32_t v85 = i32(self + 0x260);
            int32_t v89 = call_at(i32(i32(v85) + 0x18), 0x189618, v85, v34, v36, self + 0x28, v37, frame.sp + 0x10, v81);
            f32(v13 + 0x288) = f32(v89 + 0x4C);
            return ret(call(f_0018C148, 0x18962C, self, v13));
        }
    }
}
DECOMP_PORT(00189380, 0)

static void decomp_00189F50(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v7 = call(f_00203238, 0x189F68);
    call(f_0018D878, 0x189F7C, self, v7 != 0 ? self + 0x1754 : self + 0x14A8);
    int32_t v21 = i32(self + 0x1AA4);
    int32_t v24 = i32(self + 0x1AF8);
    int32_t v26 = i32(self + 0x1B4C);
    i32(self + 0x1A50) = i32(self + 0x1A50) & -129;
    Num r28 = f32(self + 0x1A8C);
    Num r30 = f32(self + 0x1AE0);
    Num r31 = f32(self + 0x1B34);
    f32(frame.sp) = f32(self + 0x1A38);
    i32(self + 0x1AA4) = v21 & -129;
    f32(frame.sp + 4) = r28;
    i32(self + 0x1AF8) = v24 & -129;
    f32(frame.sp + 8) = r30;
    i32(self + 0x1B4C) = v26 & -129;
    f32(frame.sp + 0xC) = r31;
    call(f_001E06A8, 0x189FE4, i32(self + 0x1DC), frame.sp + 0x20);
    f32(frame.sp + 0x10) = f32(frame.sp);
    f32(frame.sp + 0x14) = f32(frame.sp + 4);
    f32(frame.sp + 0x18) = f32(frame.sp + 8);
    f32(frame.sp + 0x1C) = f32(frame.sp + 0xC);
    int32_t v41 = i32(frame.sp + 0x20);
    int32_t v43 = i32(self + 0x1C04);
    q128(v41 + 0x70) = q128(frame.sp + 0x10);
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    q128(v41 + 0x110) = q128(frame.sp + 0x10);
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    q128(v41 + 0x120) = q128(frame.sp + 0x10);
    if (v43 >= 0) i32(self + 0x1C04) = -1;
    return ret(0);
}
DECOMP_PORT(00189F50, kDiffNoResult)

static void decomp_0018A068(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    Num r263;
    Num r138;
    int32_t v268;
    Num r142;
    Num r143;
    int32_t v270;
    int32_t v274;
    int32_t v278;
    int32_t v279;
    int32_t v280;
    Num r154;
    int32_t v282;
    int32_t v283;
    int32_t v32;
    int32_t v284;
    Num r42;
    Num r43;
    int32_t v44;
    Num r45;
    Num r168;
    Num r53;
    int32_t v71;
    int32_t v73;
    int32_t v74;
    Num r202;
    Num r203;
    Num r204;
    Num r223;
    Num r224;
    Num r226;
    int32_t v252;
    Num r246;
    Num r119;
    int32_t v124;
    int32_t v125;
    if (((int32_t)((uint32_t)(((uint64_t)((int64_t)u8(c + 0x39) << 8) | u8(c + 0x38)) & 0xFFFF) >> 9) & 1) == 0) {
        call(f_0017D4C0, 0x18A0EC, self, b, c, d, e, x0);
        v32 = self + 0x104;
    } else {
        call(f_0017D4C0, 0x18A0C8, self, b, b, d, e, x0);
        v32 = self + 0x104;
    }
    r42 = f32(self + 0x104);
    r43 = f32(v32 + 8);
    v44 = c + 0x24;
    r45 = f32(v32 + 4);
    r53 = sqrt(r42 * r42 + r45 * r45 + r43 * r43);
    v71 = b + 0x24;
    f32(self + 0x1B64) = r53;
    f32(self + 0x1B68) = r53;
    v73 = self + 0x1A00;
    f32(self + 0x1B5C) = r53;
    v74 = 3;
    r119 = max(0.0f, min(to_float(((uint64_t)((int64_t)u8(b + 0x1F) << 8) | u8(b + 0x1E)) & 0xFFFF) / 65535.0f, 1.0f)) * 14000.0f + -2000.0f;
    f32(self + 0x1B60) = r119 + (max(0.0f, min(to_float(((uint64_t)((int64_t)u8(c + 0x1F) << 8) | u8(c + 0x1E)) & 0xFFFF) / 65535.0f, 1.0f)) * 14000.0f + -2000.0f - r119) * x0;
    v124 = u8(b + 0x20);
    v125 = u8(c + 0x20);
    f32(self + 0x1ABC) = 0.0f;
    f32(self + 0x1B10) = 0.0f;
    f32(self + 0x1B88) = 1.0f;
    f32(self + 0x1B78) = 1.0f;
    r138 = max(0.0f, min(to_float(v124) / 255.0f, 1.0f)) * 2.4f + -1.2f;
    r142 = r138 + (max(0.0f, min(to_float(v125) / 255.0f, 1.0f)) * 2.4f + -1.2f - r138) * x0;
    r143 = r142 * f32(self + 0x484);
    f32(self + 0x1B80) = r142;
    f32(self + 0x1B6C) = r142;
    f32(self + 0x1A68) = r143;
    f32(self + 0x1A14) = r143;
    r154 = max(0.0f, min(to_float(u8(b + 0x21)) / 255.0f, 1.0f));
    f32(self + 0x1B70) = r154 + (max(0.0f, min(to_float(u8(c + 0x21)) / 255.0f, 1.0f)) - r154) * x0;
    r168 = max(0.0f, min(to_float(u8(b + 0x22)) / 255.0f, 1.0f));
    f32(self + 0x1B74) = r168 + (max(0.0f, min(to_float(u8(c + 0x22)) / 255.0f, 1.0f)) - r168) * x0;
    i32(self) = (((uint64_t)((int64_t)u8(b + 0x39) << 8) | u8(b + 0x38)) & 0xFFFF) | (((uint64_t)((int64_t)u8(c + 0x39) << 8) | u8(c + 0x38)) & 0xFFFF);
    i32(self + 0x1BA4) = (int32_t)((uint32_t)(((uint64_t)((int64_t)u8(b + 0x39) << 8) | u8(b + 0x38)) & 0xFFFF) >> 8) & 1;
    for (;;) {
        r202 = max(0.0f, min(to_float(u8(v71 + 2)) / 255.0f, 1.0f));
        r203 = max(0.0f, min(to_float(u8(v44 + 2)) / 255.0f, 1.0f));
        r204 = r202 + r202;
        f32(v73 + 0xC) = r204 + (r203 + r203 - r204) * x0;
        r223 = max(0.0f, min(to_float(u8(v71)) / 255.0f, 1.0f)) * 12.566371f + -6.2831855f;
        r224 = max(0.0f, min(to_float(u8(v44)) / 255.0f, 1.0f)) * 12.566371f + -6.2831855f;
        if (!(r223 < r224)) {
            if (3.1415927f < r223 - r224) r224 += 6.2831855f;
        } else {
            r226 = r224 - r223;
            if (!(3.1415927f < r226)) {
                --v74;
                goto L18A484;
            }
            r223 += 6.2831855f;
        }
        r226 = r224 - r223;
        --v74;
L18A484:
        f32(v73 + 8) = r223 + r226 * x0;
        r246 = max(0.0f, min(to_float(u8(v71 + 1)) / 255.0f, 1.0f)) * 200.0f + -100.0f;
        f32(v73) = r246 + (max(0.0f, min(to_float(u8(v44 + 1)) / 255.0f, 1.0f)) * 200.0f + -100.0f - r246) * x0;
        v252 = u8(v44 + 3);
        v44 += 5;
        r263 = max(0.0f, min(to_float(u8(v71 + 3)) / 255.0f, 1.0f)) * 10.0f;
        f32(v73 + 0x48) = r263 + (max(0.0f, min(to_float(v252) / 255.0f, 1.0f)) * 10.0f - r263) * x0;
        v268 = u8(v71 + 4);
        i32(v73 + 0x50) = v268;
        v270 = u8(v71 + 4);
        i32(v73 + 0x1C) = (v268 >> 3) & 1;
        v71 += 5;
        i8(v73 + 0x4C) = (int32_t)((uint32_t)v270 >> 5) & 1;
        v73 += 0x54;
        if (v74 < 0) {
            v274 = i8(b + 0x23);
            i32(self + 0x1B90) = v274;
            i32(self + 0x1B9C) = v274;
            i32(self + 0x1BE0) = i32(b + 0x3C);
            i32(e) = 0x40;
            i32(d) = 0x40;
            v278 = u8(c + 9);
            v279 = u8(c + 7);
            v280 = u8(c + 8);
            i8(frame.sp) = u8(c + 6);
            i8(frame.sp + 1) = v279;
            i8(frame.sp + 2) = v280;
            i8(frame.sp + 3) = v278;
            v282 = u8(c + 0x11);
            v283 = u8(c + 0xF);
            v284 = u8(c + 0x10);
            i8(frame.sp + 4) = u8(c + 0xE);
            i8(frame.sp + 5) = v283;
            i8(frame.sp + 6) = v284;
            i8(frame.sp + 7) = v282;
            return ret(call(f_002122D0, 0x18A5E0, self + 0x94, Num(f32(frame.sp)), Num(f32(frame.sp + 4))));
        }
    }
}
DECOMP_PORT(0018A068, 0)

static void decomp_0018A608(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v83;
    call(f_0017D470, 0x18A624, self, b);
    int32_t v42 = to_int(max(0.0f, min((f32(self + 0x1B60) - -2000.0f) / 14000.0f, 1.0f)) * 65535.0f + 0.5f);
    i8(b + 0x1E) = v42;
    i8(b + 0x1F) = ((uint64_t)(int64_t)v42 >> 8);
    i8(b + 0x20) = to_int(max(0.0f, min((f32(self + 0x1B80) - -1.2f) / 2.4f, 1.0f)) * 255.0f + 0.5f);
    i8(b + 0x21) = to_int(max(0.0f, min(f32(self + 0x1B84), 1.0f)) * 255.0f + 0.5f);
    Num r60 = f32(self + 0x1B74);
    i8(b + 0x3A) = 0xFF;
    i8(b + 0x22) = to_int(max(0.0f, min(r60, 1.0f)) * 255.0f + 0.5f);
    int32_t v67 = i32(self + 0x260);
    int32_t v71 = call_at(i32(i32(v67) + 0x18), 0x18A740, v67);
    int32_t v77 = 0;
    if (i32(v71 + 0x6C) == 0) v77 = call(f_0013B210, 0x18A758, v71, v71);
    i32(b + 0x3C) = v77;
    if (u8(b + 0x3A) != 0) {
        v83 = i32(self);
    } else {
        i8(b + 0x3A) = 1;
        v83 = i32(self);
    }
    int32_t v84 = b + 0x24;
    int32_t v87 = self + 0x1A00;
    i8(b + 0x38) = v83;
    i8(b + 0x39) = ((uint64_t)(int64_t)v83 >> 8);
    int32_t v89 = 3;
    i8(b + 0x23) = u8(self + 0x1B9C);
    for (;;) {
        --v89;
        int32_t v111 = i32(v87 + 0x50);
        int32_t v113 = i32(v87 + 0x1C);
        i8(v84 + 2) = to_int(max(0.0f, min(f32(v87 + 0xC) / 2.0f, 1.0f)) * 255.0f + 0.5f);
        i8(v84) = to_int(max(0.0f, min((f32(v87 + 8) - -6.2831855f) / 12.566371f, 1.0f)) * 255.0f + 0.5f);
        i8(v84 + 1) = to_int(max(0.0f, min((f32(v87) - -100.0f) / 200.0f, 1.0f)) * 255.0f + 0.5f);
        Num r140 = f32(v87 + 0x48);
        i8(v84 + 4) = v113 != 0 ? v111 | 8 : v111;
        v87 += 0x54;
        i8(v84 + 3) = to_int(max(0.0f, min(r140 / 10.0f, 1.0f)) * 255.0f + 0.5f);
        v84 += 5;
        if (v89 < 0) return ret(0x40);
    }
}
DECOMP_PORT(0018A608, 0)

static void decomp_0018A8D8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x18A8EC, 0x44AE60);
    Num r10 = f32(0x3F0FF4);
    i32(0x44AE58) = 0x7F000000;
    f32(0x44AE50) = r10;
    i32(0x44AE4C) = (int32_t)0xFFFF0000u;
    f32(0x44AE54) = r10;
    return ret_f(r10, (int32_t)0xFFFF0000u);
}
DECOMP_PORT(0018A8D8, kDiffFloatRet)

static void decomp_0018A928(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018A928, 0)

static void decomp_0018A930(void) {
    return ret(0);
}
DECOMP_PORT(0018A930, 0)

static void decomp_0018A938(void) {
    const int32_t self = arg(0);
    i32(self) = 0x3FFFF;
    return ret(0x3FFFF);
}
DECOMP_PORT(0018A938, kDiffNoResult)

static void decomp_0018A948(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018A948, 0)

static void decomp_0018A950(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x1BA8) = b;
    return;
}
DECOMP_PORT(0018A950, 0)

static void decomp_0018A958(void) {
    return ret(0x44AD88);
}
DECOMP_PORT(0018A958, 0)

static void decomp_0018A968(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018A968, kDiffNoResult)

static void decomp_0018A970(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018A970, kDiffNoResult)

static void decomp_0018A978(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018A978, 0)

static void decomp_0018A980(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018A980, kDiffNoResult)

static void decomp_0018A988(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018A988, 0)

static void decomp_0018A990(void) {
    // reads register 2 on entry: v2
    return ret_f(1.0f);
}
DECOMP_PORT(0018A990, kDiffFloatRet | kDiffNoResult)

static void decomp_0018A9A0(void) {
    // reads register 2 on entry: v2
    return ret_f(1.0f);
}
DECOMP_PORT(0018A9A0, kDiffFloatRet)

static void decomp_0018A9B0(void) {
    if (i32(0x3CE4E4) == 0) i32(0x3CE4E4) = 1;
    return ret(0x44AD78);
}
DECOMP_PORT(0018A9B0, 0)

static void decomp_0018A9D8(void) {
    return ret(0);
}
DECOMP_PORT(0018A9D8, 0)

static void decomp_0018A9E0(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(0018A9E0, kDiffFloatRet | kDiffNoResult)

static void decomp_0018A9F0(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(0018A9F0, kDiffFloatRet)

static void decomp_0018AA00(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(0018AA00, kDiffFloatRet | kDiffNoResult)

static void decomp_0018AA10(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(0018AA10, kDiffFloatRet | kDiffNoResult)

static void decomp_0018AA20(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x1BA4) = b;
    return;
}
DECOMP_PORT(0018AA20, kDiffNoResult)

static void decomp_0018AA28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AA28, 0)

static void decomp_0018AA30(void) {
    const int32_t self = arg(0);
    i32(self + 0x1B90) = -10;
    return ret(-10);
}
DECOMP_PORT(0018AA30, kDiffNoResult)

static void decomp_0018AA40(void) {
    const int32_t self = arg(0);
    i32(self + 0x1B90) = -10;
    return ret(-10);
}
DECOMP_PORT(0018AA40, kDiffNoResult)

static void decomp_0018AA50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x1B90) = b;
    return;
}
DECOMP_PORT(0018AA50, kDiffNoResult)

static void decomp_0018AA58(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    f32(self + 0x1B7C) = x0;
    return;
}
DECOMP_PORT(0018AA58, kDiffNoResult)

static void decomp_0018AA60(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    f32(self + 0x1B78) = x0;
    return;
}
DECOMP_PORT(0018AA60, kDiffNoResult)

static void decomp_0018AA78(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    f32(self + 0x1B6C) = x0;
    return;
}
DECOMP_PORT(0018AA78, 0)

// CarSetSteering
static void decomp_0018AA80(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    f32(self + 0x1B6C) = x0;
    return;
}
DECOMP_PORT(0018AA80, 0)

static void decomp_0018AA88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AA88, kDiffNoResult)

static void decomp_0018AA90(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x1C00);
    if (v6 != 0) {
        i32(self + 0x1C00) = 0;
        v6 = call(f_001E0648, 0x18AAB8, i32(self + 0x1DC), 0);
    }
    i32(self + 0x1BFC) = 0;
    return ret(v6);
}
DECOMP_PORT(0018AA90, 0)

static void decomp_0018AB88(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v29
    Num r13;
    Num r1 = f32(self + 0x1C);
    if (!(f32(self + 0x28) < r1)) {
        r13 = f32(self + 0xC) * (r1 * r1) + f32(self + 0x10) * r1 + f32(self + 0x14);
    } else {
        r13 = max(f32(self) * (r1 * r1) + f32(self + 4) * r1 + f32(self + 8), f32(self + 0x24));
    }
    return ret_f((r13 - f32(self + 0x18) * r1) * 0.104719765f * r1);
}
DECOMP_PORT(0018AB88, kDiffFloatRet)

static void decomp_0018AC10(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v54
    Num r8 = f32(b + 0x14) * 1.3515152f;
    f32(self + 0x18) = r8;
    Num r18 = f32(b + 0xC);
    f32(self + 0x28) = r18;
    Num r21 = f32(b + 4);
    f32(self + 0x1C) = r21;
    Num r22 = f32(b);
    Num r23 = f32(b + 4);
    Num r25 = f32(b + 0xC);
    Num r26 = f32(b + 8);
    Num r27 = r21 - r25;
    i32(self + 0x24) = 0;
    Num r29 = r26 * 1.3515152f;
    Num r33 = r22 * 5252.0f / r23 * 1.3515152f;
    Num r36 = (r33 - r29) / (r27 * r27);
    f32(self + 0x20) = r33 * 0.000125f;
    f32(self) = r36;
    f32(self + 8) = r36 * (r25 * r25) + r29;
    f32(self + 4) = r36 * (r25 * -2.0f) + r8;
    Num r41 = f32(b + 8);
    Num r44 = r41 * 1.3515152f;
    Num r45 = f32(b + 0x10) - r18;
    Num r47 = r45 * r45;
    Num r49 = (r41 * 0.3f * 1.3515152f - r44) / r47;
    f32(self + 0xC) = r49;
    f32(self + 0x14) = r49 * (r18 * r18) + r44;
    f32(self + 0x10) = r49 * (r18 * -2.0f) + r8;
    return ret_f(r47);
}
DECOMP_PORT(0018AC10, kDiffFloatRet)

static void decomp_0018AD18(void) {
    const int32_t self = arg(0);
    return ret(self + 0x1E0);
}
DECOMP_PORT(0018AD18, 0)

static void decomp_0018AD48(void) {
    return ret(0x40);
}
DECOMP_PORT(0018AD48, 0)

static void decomp_0018AD50(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1BA8));
}
DECOMP_PORT(0018AD50, 0)

static void decomp_0018AD58(void) {
    // reads register 2 on entry: v2
    return ret_f(1.0f);
}
DECOMP_PORT(0018AD58, kDiffFloatRet)

static void decomp_0018AD68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AD68, 0)

static void decomp_0018AD70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AD70, 0)

static void decomp_0018AD78(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AD78, 0)

static void decomp_0018AD80(void) {
    return ret(0);
}
DECOMP_PORT(0018AD80, 0)

static void decomp_0018AD88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AD88, 0)

static void decomp_0018AD90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AD90, 0)

static void decomp_0018AD98(void) {
    return ret(0);
}
DECOMP_PORT(0018AD98, 0)

static void decomp_0018ADA0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018ADA0, 0)

static void decomp_0018ADA8(void) {
    return ret(0);
}
DECOMP_PORT(0018ADA8, 0)

static void decomp_0018ADB0(void) {
    return ret(0);
}
DECOMP_PORT(0018ADB0, 0)

static void decomp_0018ADB8(void) {
    const int32_t self = arg(0);
    return ret(self + 0x1A00);
}
DECOMP_PORT(0018ADB8, 0)

static void decomp_0018ADC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018ADC0, 0)

static void decomp_0018ADC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018ADC8, 0)

static void decomp_0018ADD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018ADD0, 0)

static void decomp_0018ADD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018ADD8, 0)

static void decomp_0018ADE0(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(0018ADE0, kDiffFloatRet)

static void decomp_0018ADF0(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(0018ADF0, kDiffFloatRet)

static void decomp_0018AE00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AE00, 0)

static void decomp_0018AE08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AE08, 0)

static void decomp_0018AE10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AE10, 0)

static void decomp_0018AE18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AE18, 0)

static void decomp_0018AE20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AE20, 0)

static void decomp_0018AE28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AE28, 0)

static void decomp_0018AE30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AE30, 0)

static void decomp_0018AE38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AE38, 0)

static void decomp_0018AE40(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1C00));
}
DECOMP_PORT(0018AE40, 0)

static void decomp_0018AE48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x1BE4) = b;
    return;
}
DECOMP_PORT(0018AE48, 0)

static void decomp_0018AE50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AE50, 0)

static void decomp_0018AE58(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x25C));
}
DECOMP_PORT(0018AE58, 0)

static void decomp_0018AE60(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x3D0));
}
DECOMP_PORT(0018AE60, 0)

static void decomp_0018AE68(void) {
    const int32_t self = arg(0);
    return ret(self + 0x264);
}
DECOMP_PORT(0018AE68, 0)

static void decomp_0018AE70(void) {
    const int32_t self = arg(0);
    return ret(self + 0x1E0);
}
DECOMP_PORT(0018AE70, 0)

static void decomp_0018AE78(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x260));
}
DECOMP_PORT(0018AE78, 0)

static void decomp_0018AE80(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1DC));
}
DECOMP_PORT(0018AE80, 0)

static void decomp_0018AE88(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x410));
}
DECOMP_PORT(0018AE88, 0)

static void decomp_0018AE90(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x484));
}
DECOMP_PORT(0018AE90, kDiffFloatRet)

static void decomp_0018AE98(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x48C));
}
DECOMP_PORT(0018AE98, kDiffFloatRet)

static void decomp_0018AEA0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x488));
}
DECOMP_PORT(0018AEA0, kDiffFloatRet)

static void decomp_0018AEA8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1BE0));
}
DECOMP_PORT(0018AEA8, 0)

static void decomp_0018AEB0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x494));
}
DECOMP_PORT(0018AEB0, kDiffFloatRet)

static void decomp_0018AEB8(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(0018AEB8, kDiffFloatRet)

static void decomp_0018AEC8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1BA0));
}
DECOMP_PORT(0018AEC8, 0)

static void decomp_0018AED0(void) {
    const int32_t self = arg(0);
    return ret(self + 0x4A4);
}
DECOMP_PORT(0018AED0, 0)

static void decomp_0018AED8(void) {
    const int32_t self = arg(0);
    return ret(self + 0x498);
}
DECOMP_PORT(0018AED8, 0)

static void decomp_0018AEE0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r1 = f32(b + 0x490);
    Num r9 = f32(b + 0x5C);
    Num r10 = f32(b + 0x60);
    f32(frame.sp) = f32(b + 0x58) + f32(b + 0x7C) * r1;
    f32(frame.sp + 4) = r9 + f32(b + 0x80) * r1;
    Num r18 = f32(b + 0x84) * r1;
    f32(frame.sp + 8) = r10 + r18;
    int32_t v21 = i32(frame.sp + 8);
    u64(self) = u64(frame.sp);
    i32(self + 8) = v21;
    return ret_f(r18, self);
}
DECOMP_PORT(0018AEE0, kDiffFloatRet)

static void decomp_0018AF50(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1BB8));
}
DECOMP_PORT(0018AF50, 0)

static void decomp_0018AF58(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1B88));
}
DECOMP_PORT(0018AF58, kDiffFloatRet)

static void decomp_0018AF60(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1B84));
}
DECOMP_PORT(0018AF60, kDiffFloatRet)

static void decomp_0018AF68(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1B74));
}
DECOMP_PORT(0018AF68, kDiffFloatRet)

static void decomp_0018AF70(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1B80));
}
DECOMP_PORT(0018AF70, kDiffFloatRet)

static void decomp_0018AF78(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1BF0));
}
DECOMP_PORT(0018AF78, kDiffFloatRet)

static void decomp_0018AF80(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1BE8));
}
DECOMP_PORT(0018AF80, 0)

static void decomp_0018AF88(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1BF4));
}
DECOMP_PORT(0018AF88, kDiffFloatRet)

static void decomp_0018AF90(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1BEC));
}
DECOMP_PORT(0018AF90, kDiffFloatRet)

static void decomp_0018AF98(void) {
    // reads register 2 on entry: v2
    return ret_f(100.0f);
}
DECOMP_PORT(0018AF98, kDiffFloatRet)

static void decomp_0018AFA8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1B60));
}
DECOMP_PORT(0018AFA8, kDiffFloatRet)

static void decomp_0018AFB0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1B9C));
}
DECOMP_PORT(0018AFB0, 0)

static void decomp_0018AFB8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1B5C));
}
DECOMP_PORT(0018AFB8, kDiffFloatRet)

static void decomp_0018AFC0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1B68));
}
DECOMP_PORT(0018AFC0, kDiffFloatRet)

static void decomp_0018AFC8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1B64));
}
DECOMP_PORT(0018AFC8, kDiffFloatRet)

static void decomp_0018AFD0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x1BA0) = b;
    return;
}
DECOMP_PORT(0018AFD0, 0)

static void decomp_0018AFD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0018AFD8, 0)

static void decomp_0018B728(void) {
    Frame frame(0x1E0);
    const int32_t self = arg(0);
    int32_t v263;
    int32_t v271;
    Num r273;
    Num r274;
    Num r275;
    Num r277;
    int32_t v26;
    Num r282;
    Num r283;
    Num r284;
    Num r288;
    Num r289;
    Num r290;
    int32_t v45;
    Num r302;
    int32_t v51;
    int32_t v55;
    int32_t v56;
    Num r311;
    int32_t v59;
    Num r60;
    Num r64;
    Num r65;
    Num r66;
    int32_t v323;
    uint64_t v68;
    uint64_t v69;
    uint64_t v70;
    Num r327;
    uint64_t v72;
    Num r73;
    Num r328;
    Num r330;
    Num r332;
    Num r77;
    int32_t v333;
    Num r82;
    Num r342;
    Num r87;
    Num r92;
    Num r349;
    Num r95;
    Num r96;
    Num r97;
    Num r98;
    Num r99;
    Num r100;
    Num r101;
    Num r102;
    Num r103;
    Num r355;
    Num r107;
    Num r111;
    Num r115;
    Num r116;
    Num r117;
    Num r118;
    Num r122;
    Num r126;
    int32_t roll;
    Num r394;
    Num r141;
    Num r146;
    Num r150;
    Num r151;
    Num r152;
    Num r153;
    Num r154;
    Num r155;
    Num r156;
    Num r157;
    Num r158;
    Num r159;
    Num r407;
    Num r408;
    Num r409;
    Num r163;
    Num r412;
    Num r413;
    Num r420;
    Num r421;
    Num r422;
    Num r170;
    Num r171;
    Num r172;
    Num r429;
    Num r430;
    Num r431;
    Num r176;
    Num r435;
    Num r180;
    Num r181;
    Num r436;
    Num r437;
    Num r194;
    Num r195;
    Num r196;
    Num r197;
    Num r198;
    Num r199;
    Num r200;
    Num r201;
    Num r202;
    Num r203;
    Num r453;
    Num r456;
    Num r207;
    Num r463;
    Num r211;
    Num r212;
    Num r216;
    Num r217;
    Num r218;
    Num r222;
    Num r226;
    Num r484;
    int32_t v494;
    Num r239;
    Num r240;
    Num r241;
    Num r406;
    i32(frame.sp + 0xD8) = frame.sp + 0x70;
    v26 = frame.sp + 0x40;
    i32(frame.sp + 0xCC) = self + 0x88;
    i32(frame.sp + 0xC8) = self + 0x88;
    i32(frame.sp + 0xC0) = 0;
    i32(frame.sp + 0xD0) = frame.sp + 0x50;
    i32(frame.sp + 0xD4) = frame.sp + 0x60;
    i32(frame.sp + 0xDC) = frame.sp + 0x80;
    i32(frame.sp + 0xE0) = frame.sp + 0xB0;
    for (;;) {
        v45 = i32(frame.sp + 0xC0);
        v51 = v45 * 0x40;
        v55 = self + v45 * 0x18 + 0x13E8;
        v56 = i32(v55);
        if (v56 != 0) {
            v59 = v45 + 1;
            if (i32(v55 + 0x14) != 2) goto L18C0E8;
            r60 = f32(v55 + 0xC);
            i32(frame.sp + 0xC4) = v51 + 0x44AE74;
            r64 = f32(v51 + 0x44AE7C);
            r65 = f32(v51 + 0x44AE74) * r60;
            r66 = f32(v51 + 0x44AE78) * r60;
            v68 = u64(v56 + 8);
            v69 = u64(v56 + 0x10);
            v70 = u64(v56 + 0x18);
            u64(frame.sp) = u64(v56);
            u64(frame.sp + 8) = v68;
            u64(frame.sp + 0x10) = v69;
            u64(frame.sp + 0x18) = v70;
            v72 = u64(v56 + 0x28);
            u64(frame.sp + 0x20) = u64(v56 + 0x20);
            u64(frame.sp + 0x28) = v72;
            r73 = r64 * r60;
            f32(frame.sp + 0x30) = r65;
            f32(frame.sp + 0x34) = r66;
            f32(frame.sp + 0x38) = r73;
            r77 = call_f(f_0039BB28, 0x18B8CC, r66);
            r82 = call_f(f_0039BD68, 0x18B8D8, r66);
            f32(frame.sp + 0x40) = r77;
            i32(frame.sp + 0x44) = 0;
            i32(frame.sp + 0x4C) = 0;
            f32(frame.sp + 0x48) = -r82;
            f32(v26 + 0x10) = 1.0f;
            f32(frame.sp + 0x58) = r82;
            f32(frame.sp + 0x60) = r77;
            i32(frame.sp + 0x54) = 0;
            i32(frame.sp + 0x5C) = 0;
            r87 = call_f(f_0039BB28, 0x18B908, r65);
            r92 = call_f(f_0039BD68, 0x18B914, r65);
            f32(frame.sp + 0x90) = r87;
            f32(frame.sp + 0x80) = r87;
            i32(frame.sp + 0x74) = 0;
            i32(frame.sp + 0x78) = 0;
            i32(frame.sp + 0x7C) = 0;
            f32(frame.sp + 0x8C) = -r92;
            f32(frame.sp + 0x84) = r92;
            i32(frame.sp + 0x88) = 0;
            f32(frame.sp + 0x70) = 1.0f;
            r95 = f32(frame.sp + 0x40);
            r96 = f32(frame.sp + 0x78);
            r97 = f32(frame.sp + 0x80);
            r98 = f32(frame.sp + 0x84);
            r99 = f32(frame.sp + 0x74);
            r100 = f32(frame.sp + 0x7C);
            r101 = f32(v26 + 0xC);
            r102 = f32(v26 + 0x18);
            r103 = f32(frame.sp + 0x88);
            r107 = f32(frame.sp + 0x8C);
            r111 = f32(frame.sp + 0x90);
            r115 = f32(v26 + 0x10);
            r116 = f32(v26 + 0x1C);
            r117 = f32(v26 + 4);
            r118 = f32(v26 + 8);
            r122 = f32(v26 + 0x14);
            r126 = f32(v26 + 0x20);
            f32(frame.sp + 0x40) = r95 * 1.0f + r101 * r99 + r102 * r96;
            f32(v26 + 0xC) = r95 * r100 + r101 * r97 + r102 * r98;
            f32(v26 + 0x18) = r95 * r103 + r101 * r107 + r102 * r111;
            f32(v26 + 4) = r117 * 1.0f + r115 * r99 + r116 * r96;
            f32(v26 + 0x10) = r117 * r100 + r115 * r97 + r116 * r98;
            f32(v26 + 0x1C) = r117 * r103 + r115 * r107 + r116 * r111;
            f32(v26 + 8) = r118 * 1.0f + r122 * r99 + r126 * r96;
            f32(v26 + 0x14) = r118 * r100 + r122 * r97 + r126 * r98;
            f32(v26 + 0x20) = r118 * r103 + r122 * r107 + r126 * r111;
            r141 = call_f(f_0039BB28, 0x18BA18, r73);
            r146 = call_f(f_0039BD68, 0x18BA24, r73);
            f32(frame.sp + 0x70) = r141;
            f32(frame.sp + 0x80) = r141;
            f32(frame.sp + 0x74) = r146;
            i32(frame.sp + 0x78) = 0;
            f32(frame.sp + 0x7C) = -r146;
            i32(frame.sp + 0x84) = 0;
            i32(frame.sp + 0x88) = 0;
            i32(frame.sp + 0x8C) = 0;
            f32(frame.sp + 0x90) = 1.0f;
            r150 = f32(frame.sp + 0x74);
            r151 = f32(frame.sp + 0x78);
            r152 = f32(frame.sp + 0x80);
            r153 = f32(frame.sp + 0x84);
            r154 = f32(frame.sp + 0x40);
            r155 = f32(frame.sp + 0x7C);
            r156 = f32(frame.sp + 0x70);
            r157 = f32(v26 + 0xC);
            r158 = f32(v26 + 0x18);
            r159 = f32(frame.sp + 0x88);
            r163 = f32(frame.sp + 0x8C);
            r170 = f32(v26 + 0x10);
            r171 = f32(v26 + 0x1C);
            r172 = f32(v26 + 4);
            r176 = f32(v26 + 8);
            r180 = f32(v26 + 0x14);
            r181 = f32(v26 + 0x20);
            f32(frame.sp + 0x40) = r154 * r156 + r157 * r150 + r158 * r151;
            f32(v26 + 0xC) = r154 * r155 + r157 * r152 + r158 * r153;
            f32(v26 + 0x18) = r154 * r159 + r157 * r163 + r158 * 1.0f;
            f32(v26 + 4) = r172 * r156 + r170 * r150 + r171 * r151;
            f32(v26 + 0x10) = r172 * r155 + r170 * r152 + r171 * r153;
            f32(v26 + 0x1C) = r172 * r159 + r170 * r163 + r171 * 1.0f;
            f32(v26 + 8) = r176 * r156 + r180 * r150 + r181 * r151;
            f32(v26 + 0x14) = r176 * r155 + r180 * r152 + r181 * r153;
            f32(v26 + 0x20) = r176 * r159 + r180 * r163 + r181 * 1.0f;
            v26 = frame.sp + 0x40;
            r194 = f32(frame.sp + 0x40);
            r195 = f32(frame.sp + 0x44);
            r196 = f32(frame.sp + 0x48);
            r197 = f32(frame.sp + 0x58);
            r198 = f32(frame.sp + 0x5C);
            r199 = f32(frame.sp + 0x60);
            r200 = f32(frame.sp + 0xC);
            r201 = f32(frame.sp + 0x18);
            r202 = f32(frame.sp);
            r203 = f32(frame.sp + 0x4C);
            r207 = f32(frame.sp + 0x50);
            r211 = f32(frame.sp + 0x54);
            r212 = f32(frame.sp + 4);
            r216 = f32(frame.sp + 0x10);
            r217 = f32(frame.sp + 0x1C);
            r218 = f32(frame.sp + 8);
            r222 = f32(frame.sp + 0x14);
            r226 = f32(frame.sp + 0x20);
            f32(frame.sp) = r202 * r194 + r200 * r195 + r201 * r196;
            f32(frame.sp + 0xC) = r202 * r203 + r200 * r207 + r201 * r211;
            f32(frame.sp + 0x18) = r202 * r197 + r200 * r198 + r201 * r199;
            f32(frame.sp + 4) = r212 * r194 + r216 * r195 + r217 * r196;
            f32(frame.sp + 0x10) = r212 * r203 + r216 * r207 + r217 * r211;
            f32(frame.sp + 0x1C) = r212 * r197 + r216 * r198 + r217 * r199;
            f32(frame.sp + 8) = r218 * r194 + r222 * r195 + r226 * r196;
            f32(frame.sp + 0x14) = r218 * r203 + r222 * r207 + r226 * r211;
            f32(frame.sp + 0x20) = r218 * r197 + r222 * r198 + r226 * r199;
            r239 = f32(v51 + 0x44AE88);
            r240 = f32(v51 + 0x44AE80);
            r241 = f32(v51 + 0x44AE84);
            f32(frame.sp + 0x40) = r240 * f32(frame.sp) + r241 * f32(frame.sp + 0xC) + r239 * f32(frame.sp + 0x18);
            f32(frame.sp + 0x44) = r240 * f32(frame.sp + 4) + r241 * f32(frame.sp + 0x10) + r239 * f32(frame.sp + 0x1C);
            f32(frame.sp + 0x48) = r240 * f32(frame.sp + 8) + r241 * f32(frame.sp + 0x14) + r239 * f32(frame.sp + 0x20);
            v263 = i32(v55);
            f32(frame.sp + 0x40) = f32(frame.sp + 0x40) + f32(frame.sp + 0x24);
            f32(frame.sp + 0x44) = f32(frame.sp + 0x44) + f32(frame.sp + 0x28);
            v271 = i32(frame.sp + 0xD0);
            f32(frame.sp + 0x48) = f32(frame.sp + 0x48) + f32(frame.sp + 0x2C);
            if (v271 != v263 + 0x24) {
                r277 = f32(self + 0x64);
                r302 = f32(self + 0x68);
                f32(frame.sp + 0x50) = f32(v263 + 0x24) * r277 + f32(v263 + 0x28) * f32(self + 0x70) + f32(v263 + 0x2C) * f32(self + 0x7C);
                r311 = f32(self + 0x6C);
                f32(frame.sp + 0x54) = f32(v263 + 0x24) * r302 + f32(v263 + 0x28) * f32(self + 0x74) + f32(v263 + 0x2C) * f32(self + 0x80);
                f32(frame.sp + 0x58) = f32(v263 + 0x24) * r311 + f32(v263 + 0x28) * f32(self + 0x78) + f32(v263 + 0x2C) * f32(self + 0x84);
            } else {
                r273 = f32(v263 + 0x24);
                r274 = f32(v271 + 4);
                r275 = f32(v271 + 8);
                r277 = f32(self + 0x64);
                r282 = f32(self + 0x68);
                r283 = f32(self + 0x80);
                r284 = f32(self + 0x74);
                r288 = f32(self + 0x6C);
                r289 = f32(self + 0x78);
                r290 = f32(self + 0x84);
                f32(frame.sp + 0x50) = r273 * r277 + r274 * f32(self + 0x70) + r275 * f32(self + 0x7C);
                f32(frame.sp + 0x54) = r273 * r282 + r274 * r284 + r275 * r283;
                f32(frame.sp + 0x58) = r273 * r288 + r274 * r289 + r275 * r290;
            }
            v323 = i32(frame.sp + 0xC8);
            r327 = f32(frame.sp + 0x40);
            f32(frame.sp + 0x50) = f32(frame.sp + 0x50) + f32(self + 0x88);
            r328 = f32(frame.sp + 0x44);
            r330 = f32(self + 0x88);
            r332 = f32(frame.sp + 0x48);
            v333 = i32(frame.sp + 0xCC);
            f32(frame.sp + 0x54) = f32(frame.sp + 0x54) + f32(v323 + 4);
            f32(frame.sp + 0x58) = f32(frame.sp + 0x58) + f32(v323 + 8);
            r342 = r327 * r277 + r328 * f32(self + 0x70) + r332 * f32(self + 0x7C);
            f32(frame.sp + 0x60) = r342;
            r349 = r327 * f32(self + 0x68) + r328 * f32(self + 0x74) + r332 * f32(self + 0x80);
            f32(frame.sp + 0x64) = r349;
            r355 = r327 * f32(self + 0x6C) + r328 * f32(self + 0x78) + r332 * f32(self + 0x84);
            f32(frame.sp + 0x60) = r342 + r330;
            f32(frame.sp + 0x68) = r355;
            f32(frame.sp + 0x64) = r349 + f32(v333 + 4);
            f32(frame.sp + 0x68) = r355 + f32(v333 + 8);
            call(f_0017D770, 0x18BE4C, self, i32(frame.sp + 0xD8), i32(frame.sp + 0xD4));
            call(f_0017D680, 0x18BE5C, self, i32(frame.sp + 0xDC), i32(frame.sp + 0xD0));
            f32(frame.sp + 0x90) = f32(frame.sp + 0x60) - f32(frame.sp + 0x50);
            f32(frame.sp + 0x80) = f32(frame.sp + 0x80) * 0.4f;
            f32(frame.sp + 0x94) = f32(frame.sp + 0x64) - f32(frame.sp + 0x54);
            f32(frame.sp + 0x84) = (f32(frame.sp + 0x84) + 9.81f) * 0.4f;
            f32(frame.sp + 0x98) = f32(frame.sp + 0x68) - f32(frame.sp + 0x58);
            f32(frame.sp + 0x88) = f32(frame.sp + 0x88) * 0.4f;
            roll = call(f_0012F4F0, 0x18BECC, 4, 4);
            r394 = f32(frame.sp + 0x70);
            if (roll < 3) {
                f32(frame.sp + 0x80) = f32(frame.sp + 0x80) + r394 * 0.3f;
                f32(frame.sp + 0x84) = f32(frame.sp + 0x84) + f32(frame.sp + 0x74) * 0.3f;
                f32(frame.sp + 0x88) = f32(frame.sp + 0x88) + f32(frame.sp + 0x78) * 0.3f;
            }
            r406 = f32(frame.sp + 0x94);
            r407 = f32(frame.sp + 0x88);
            r408 = f32(frame.sp + 0x98);
            r409 = f32(frame.sp + 0x84);
            r412 = f32(frame.sp + 0x80);
            r413 = f32(frame.sp + 0x90);
            f32(frame.sp + 0xA0) = r406 * r407 - r408 * r409;
            f32(frame.sp + 0xA4) = r408 * r412 - r413 * r407;
            f32(frame.sp + 0xA8) = r413 * r409 - r406 * r412;
            r420 = f32(v51 + 0x44AE74);
            r421 = f32(v51 + 0x44AE7C);
            r422 = f32(v51 + 0x44AE78);
            r429 = f32(self + 0x68);
            r430 = f32(self + 0x80);
            r431 = f32(self + 0x74);
            r435 = f32(self + 0x6C);
            r436 = f32(self + 0x78);
            r437 = f32(self + 0x84);
            f32(frame.sp + 0xB0) = r420 * f32(self + 0x64) + r422 * f32(self + 0x70) + r421 * f32(self + 0x7C);
            f32(frame.sp + 0xB4) = r420 * r429 + r422 * r431 + r421 * r430;
            f32(frame.sp + 0xB8) = r420 * r435 + r422 * r436 + r421 * r437;
            r453 = -(f32(frame.sp + 0xA0) * f32(frame.sp + 0xB0) + f32(frame.sp + 0xA4) * f32(frame.sp + 0xB4) + f32(frame.sp + 0xA8) * f32(frame.sp + 0xB8));
            r456 = f32(v55 + 0xC);
            r463 = max(-20.0f, min(r453 - r453 * 3.3366703e-06f, 20.0f));
            f32(v55 + 0x10) = r463;
            if (!(1.0f < r456)) {
                if (!(r456 < 0.044999998f)) {
                    r484 = f32(v55 + 0x10);
                    goto L18C0B4;
                }
                if (r463 < 0.0f) {
                    if (call(f_0012F4F0, 0x18C068, 4, 0xA) <= 0) {
                        i32(v55 + 0xC) = 0;
                        i32(v55 + 0x10) = 0;
                        i32(v55 + 0x14) = 0;
                        r456 = f32(v55 + 0xC);
                        goto L18C0B0;
                    }
                    r456 = f32(v55 + 0xC);
                }
                f32(v55 + 0x10) = f32(v55 + 0x10) + (0.044999998f - r456) * 33.366703f;
            } else {
                r456 = 1.0f;
                f32(v55 + 0x10) = min(0.0f, r463);
                f32(v55 + 0xC) = 1.0f;
            }
L18C0B0:
            r484 = f32(v55 + 0x10);
L18C0B4:
            f32(v55 + 0xC) = max(-0.044999998f, r456 + r484 * 0.016683351f);
            v45 = i32(frame.sp + 0xC0);
        }
        v59 = v45 + 1;
L18C0E8:
        v494 = v59 < 8;
        i32(frame.sp + 0xC0) = v59;
        if (v494 == 0) return ret(v494);
    }
}
DECOMP_PORT(0018B728, kDiffNoResult)

// CarInitDetachablePanelTable
static void decomp_0018DBF8(void) {
    Frame frame(0x90);
    call(f_00119290, 0x18DC24, 0x44B070);
    Num r19 = f32(0x3F0FF4);
    f32(0x44B068) = r19;
    f32(0x44B06C) = r19;
    call(f_003A5FD0, 0x18DC58, frame.sp, 0, 0x40);
    f32(frame.sp + 0x1C) = 0.254f;
    f32(frame.sp + 0x20) = -0.508f;
    f32(frame.sp + 0x28) = 0.254f;
    f32(frame.sp + 0x2C) = -0.508f;
    f32(frame.sp + 0x30) = 0.0762f;
    i32(frame.sp + 0x3C) = 1;
    i32(frame.sp + 4) = 0x3FA098 /* "left door hinge" */;
    i32(frame.sp + 8) = 6;
    f32(frame.sp + 0x10) = 1.2217306f;
    f32(frame.sp + 0x24) = -0.0762f;
    f32(frame.sp + 0x18) = -0.0762f;
    uint64_t v49 = u64(frame.sp + 8);
    uint64_t v50 = u64(frame.sp + 0x10);
    u64(0x44AE68) = u64(frame.sp);
    u64(0x44AE70) = v49;
    u64(0x44AE78) = v50;
    uint64_t v52 = u64(frame.sp + 0x20);
    uint64_t v53 = u64(frame.sp + 0x28);
    u64(0x44AE80) = u64(frame.sp + 0x18);
    u64(0x44AE88) = v52;
    u64(0x44AE90) = v53;
    uint64_t v55 = u64(frame.sp + 0x38);
    u64(0x44AE98) = u64(frame.sp + 0x30);
    u64(0x44AEA0) = v55;
    call(f_003A5FD0, 0x18DD60, frame.sp, 0, 0x40);
    f32(frame.sp + 0x28) = 0.254f;
    f32(frame.sp + 0x30) = 0.0762f;
    i32(frame.sp + 0x3C) = 1;
    i32(frame.sp) = 1;
    f32(frame.sp + 0x18) = 0.0762f;
    f32(frame.sp + 0x1C) = 0.254f;
    f32(frame.sp + 0x20) = -0.508f;
    f32(frame.sp + 0x24) = 0.0762f;
    f32(frame.sp + 0x2C) = -0.508f;
    i32(frame.sp + 4) = 0x3FA0A8 /* "right door hinge" */;
    i32(frame.sp + 8) = 5;
    f32(frame.sp + 0x10) = -1.2217306f;
    uint64_t v70 = u64(frame.sp + 8);
    uint64_t v71 = u64(frame.sp + 0x10);
    uint64_t v72 = u64(frame.sp + 0x18);
    u64(0x44AEA8) = u64(frame.sp);
    u64(0x44AEB0) = v70;
    u64(0x44AEB8) = v71;
    u64(0x44AEC0) = v72;
    uint64_t v74 = u64(frame.sp + 0x28);
    uint64_t v75 = u64(frame.sp + 0x30);
    uint64_t v76 = u64(frame.sp + 0x38);
    u64(0x44AEC8) = u64(frame.sp + 0x20);
    u64(0x44AED0) = v74;
    u64(0x44AED8) = v75;
    u64(0x44AEE0) = v76;
    call(f_003A5FD0, 0x18DE38, frame.sp, 0, 0x40);
    f32(frame.sp + 0x18) = -0.508f;
    f32(frame.sp + 0x24) = -0.508f;
    i32(frame.sp + 4) = 0x3FA0C0 /* "right hood hinge" */;
    i32(frame.sp + 8) = 2;
    f32(frame.sp + 0xC) = -0.6981318f;
    f32(frame.sp + 0x20) = 0.508f;
    f32(frame.sp + 0x28) = 0.1016f;
    f32(frame.sp + 0x2C) = 1.5239999f;
    f32(frame.sp + 0x30) = 0.127f;
    i32(frame.sp) = 2;
    f32(frame.sp + 0x1C) = 0.1016f;
    uint64_t v103 = u64(frame.sp + 8);
    uint64_t v104 = u64(frame.sp + 0x10);
    uint64_t v105 = u64(frame.sp + 0x18);
    u64(0x44AEE8) = u64(frame.sp);
    u64(0x44AEF0) = v103;
    u64(0x44AEF8) = v104;
    u64(0x44AF00) = v105;
    uint64_t v107 = u64(frame.sp + 0x28);
    uint64_t v108 = u64(frame.sp + 0x30);
    uint64_t v109 = u64(frame.sp + 0x38);
    u64(0x44AF08) = u64(frame.sp + 0x20);
    u64(0x44AF10) = v107;
    u64(0x44AF18) = v108;
    u64(0x44AF20) = v109;
    call(f_003A5FD0, 0x18DF40, frame.sp, 0, 0x40);
    i32(frame.sp) = 3;
    i32(frame.sp + 4) = 0x3FA0D8 /* "right decklid hinge" */;
    f32(frame.sp + 0x24) = -0.508f;
    f32(frame.sp + 0x18) = -0.508f;
    f32(frame.sp + 0x20) = -0.508f;
    i32(frame.sp + 8) = 0xB;
    f32(frame.sp + 0xC) = 0.6981318f;
    f32(frame.sp + 0x28) = -0.2032f;
    f32(frame.sp + 0x2C) = -1.5239999f;
    f32(frame.sp + 0x30) = 0.0381f;
    f32(frame.sp + 0x1C) = -0.2032f;
    uint64_t v135 = u64(frame.sp + 8);
    uint64_t v136 = u64(frame.sp + 0x10);
    uint64_t v137 = u64(frame.sp + 0x18);
    u64(0x44AF28) = u64(frame.sp);
    u64(0x44AF30) = v135;
    u64(0x44AF38) = v136;
    u64(0x44AF40) = v137;
    uint64_t v139 = u64(frame.sp + 0x28);
    uint64_t v140 = u64(frame.sp + 0x30);
    uint64_t v141 = u64(frame.sp + 0x38);
    u64(0x44AF48) = u64(frame.sp + 0x20);
    u64(0x44AF50) = v139;
    u64(0x44AF58) = v140;
    u64(0x44AF60) = v141;
    u64(0x44AF68) = u64(0x3FA108);
    u64(0x44AF70) = u64(0x3FA110);
    u64(0x44AF78) = u64(0x3FA118);
    u64(0x44AF80) = u64(0x3FA120);
    u64(0x44AF88) = u64(0x3FA128);
    u64(0x44AF90) = u64(0x3FA130);
    u64(0x44AF98) = u64(0x3FA138);
    u64(0x44AFA0) = u64(0x3FA140);
    u64(0x44AFA8) = u64(0x3FA160);
    u64(0x44AFB0) = u64(0x3FA168);
    u64(0x44AFB8) = u64(0x3FA170);
    u64(0x44AFC0) = u64(0x3FA178);
    u64(0x44AFC8) = u64(0x3FA180);
    u64(0x44AFD0) = u64(0x3FA188);
    u64(0x44AFD8) = u64(0x3FA190);
    u64(0x44AFE0) = u64(0x3FA198);
    u64(0x44AFE8) = u64(0x3FA1A0);
    u64(0x44AFF0) = u64(0x3FA1A8);
    u64(0x44AFF8) = u64(0x3FA1B0);
    u64(0x44B000) = u64(0x3FA1B8);
    u64(0x44B008) = u64(0x3FA1C0);
    u64(0x44B010) = u64(0x3FA1C8);
    u64(0x44B018) = u64(0x3FA1D0);
    u64(0x44B020) = u64(0x3FA1D8);
    u64(0x44B028) = u64(0x3FA1E0);
    u64(0x44B030) = u64(0x3FA1E8);
    u64(0x44B038) = u64(0x3FA1F0);
    u64(0x44B040) = u64(0x3FA1F8);
    u64(0x44B048) = u64(0x3FA200);
    u64(0x44B050) = u64(0x3FA208);
    u64(0x44B058) = u64(0x3FA210);
    u64(0x44B060) = u64(0x3FA218);
    return ret_f(0.6981318f, 0x400000 /* "rdtrdmg.sfx" */);
}
DECOMP_PORT(0018DBF8, kDiffFloatRet)
