// Shadows under cars: the box around a body and its outline on the ground.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012F718(void), f_00206F98(void), f_00207150(void), f_00207660(void), f_00207B00(void), f_00207CC8(void);
void f_0034B968(void), f_0034BF78(void), f_0034DB70(void), f_0034E7E8(void), f_0034E818(void), f_0034F888(void), f_0034F8D0(void);
void f_0034FC68(void), f_0035DF10(void), f_00361708(void), f_00361BC8(void);
}

using namespace decomp_lang;

static void decomp_00206F90(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0012F718, self, b);
}
DECOMP_PORT(00206F90, 0)

static void decomp_00206F98(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r27;
    Num r47;
    int32_t v2 = i32(self + 8);
    u64(b + 0x18) = u64(self);
    i32(b + 0x20) = v2;
    if (abs(f32(self)) < 0.01f && abs(f32(self + 8)) < 0.01f) {
        i32(frame.sp) = 0;
        f32(frame.sp + 8) = 1.0f;
        i32(frame.sp + 4) = 0;
    } else {
        i32(frame.sp) = 0;
        f32(frame.sp + 4) = 1.0f;
        i32(frame.sp + 8) = 0;
    }
    if (b != frame.sp && b != b + 0x18) {
        Num r23 = f32(frame.sp + 4);
        Num r24 = f32(frame.sp + 8);
        r27 = f32(b + 0x18);
        f32(b) = r23 * f32(b + 0x20) - r24 * f32(b + 0x1C);
        Num r28 = f32(frame.sp);
        f32(b + 4) = r24 * r27 - r28 * f32(b + 0x20);
        f32(b + 8) = r28 * f32(b + 0x1C) - r23 * r27;
    } else {
        Num r35 = f32(b + 0x20);
        Num r36 = f32(b + 0x1C);
        Num r37 = f32(frame.sp + 4);
        Num r38 = f32(frame.sp + 8);
        Num r39 = f32(frame.sp);
        r27 = f32(b + 0x18);
        f32(b) = r37 * r35 - r38 * r36;
        f32(b + 4) = r38 * r27 - r39 * r35;
        f32(b + 8) = r39 * r36 - r37 * r27;
    }
    if (b + 0xC == b + 0x18) {
        r47 = f32(b + 0x20);
    } else {
        if (b + 0xC != b) {
            Num r50 = f32(b + 8);
            f32(b + 0xC) = f32(b + 0x1C) * r50 - f32(b + 0x20) * f32(b + 4);
            f32(b + 0x10) = f32(b + 0x20) * f32(b) - r27 * r50;
            f32(b + 0x14) = f32(b + 0x18) * f32(b + 4) - f32(b + 0x1C) * f32(b);
            return ret(b + 0x18);
        }
        r47 = f32(b + 0x20);
    }
    Num r64 = f32(b + 0x1C);
    Num r65 = f32(b + 8);
    Num r66 = f32(b + 4);
    Num r67 = f32(b);
    f32(b + 0xC) = r64 * r65 - r47 * r66;
    f32(b + 0x14) = r27 * r66 - r64 * r67;
    f32(b + 0x10) = r47 * r67 - r27 * r65;
    return ret(b + 0x18);
}
DECOMP_PORT(00206F98, kDiffNoResult)

static void decomp_00207150(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_0034F8D0, 0x207198, -1);
    if (call(f_0035DF10, 0x2071A0, 0x11) != 0) {
        i32(frame.sp) = 0;
        i32(frame.sp + 4) = 0;
        Num r30 = f32(frame.sp);
        int32_t i = 0;
        i32(frame.sp + 8) = 0;
        int32_t v37 = 0;
        for (;;) {
            Num r39 = -1.0f;
            int32_t v43 = i & 2;
            if (((i + v37) & 1) != 0) r39 = 1.0f;
            Num r46 = -1.0f;
            f32(frame.sp + 0x10) = r39;
            if (v43 != 0) r46 = 1.0f;
            f32(frame.sp + 0x14) = r46;
            f32(frame.sp + 0x18) = -1.0f;
            Num r52 = f32(frame.sp + 0x10);
            Num r53 = f32(frame.sp + 0x14);
            Num r54 = f32(frame.sp + 0x18);
            Num r58 = f32(self + 4);
            Num r59 = f32(self + 0x1C);
            Num r60 = f32(self + 0x10);
            Num r64 = f32(self + 8);
            Num r65 = f32(self + 0x14);
            Num r66 = f32(self + 0x20);
            f32(frame.sp) = r52 * f32(self) + r53 * f32(self + 0xC) + r54 * f32(self + 0x18);
            f32(frame.sp + 4) = r52 * r58 + r53 * r60 + r54 * r59;
            f32(frame.sp + 8) = r52 * r64 + r53 * r65 + r54 * r66;
            ++i;
            f32(frame.sp) = f32(frame.sp) + f32(self + 0x24);
            f32(frame.sp + 4) = f32(frame.sp + 4) + f32(self + 0x28);
            f32(frame.sp + 8) = f32(frame.sp + 8) + f32(self + 0x2C);
            call(f_00361708, 0x2072D0, b, 1, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), r30, r30);
            Num r89 = f32(self + 0x18);
            Num r98 = f32(frame.sp) + (r89 + r89);
            f32(frame.sp) = r98;
            Num r99 = f32(self + 0x1C);
            Num r101 = f32(frame.sp + 4) + (r99 + r99);
            f32(frame.sp + 4) = r101;
            Num r102 = f32(self + 0x20);
            Num r104 = f32(frame.sp + 8) + (r102 + r102);
            f32(frame.sp + 8) = r104;
            call(f_00361708, 0x207324, c, 1, r98, r101, r104, r30, r30);
            v37 = i >> 1;
            if (i >= 5) {
                Num r110 = f32(self);
                Num r112 = f32(self + 4);
                Num r114 = f32(self + 8);
                Num r121 = f32(frame.sp) + (r110 + r110);
                Num r122 = f32(frame.sp + 4) + (r112 + r112);
                Num r124 = f32(frame.sp + 8) + (r114 + r114);
                f32(frame.sp) = r121;
                f32(frame.sp + 4) = r122;
                f32(frame.sp + 8) = r124;
                call(f_00361708, 0x20738C, c, 0, r121, r122, r124, r30, r30);
                Num r134 = f32(self + 0xC);
                Num r136 = f32(self + 0x10);
                Num r139 = f32(self + 0x14);
                Num r156 = f32(frame.sp) + (r134 + r134) + f32(self) * -2.0f;
                Num r157 = f32(frame.sp + 4) + (r136 + r136) + f32(self + 4) * -2.0f;
                Num r158 = f32(frame.sp + 8) + (r139 + r139) + f32(self + 8) * -2.0f;
                f32(frame.sp) = r156;
                f32(frame.sp + 4) = r157;
                f32(frame.sp + 8) = r158;
                call(f_00361708, 0x207414, c, 1, r156, r157, r158, r30, r30);
                Num r165 = f32(self);
                Num r167 = f32(self + 4);
                Num r169 = f32(self + 8);
                Num r176 = f32(frame.sp) + (r165 + r165);
                Num r177 = f32(frame.sp + 4) + (r167 + r167);
                Num r179 = f32(frame.sp + 8) + (r169 + r169);
                f32(frame.sp) = r176;
                f32(frame.sp + 4) = r177;
                f32(frame.sp + 8) = r179;
                call(f_00361708, 0x207470, c, 1, r176, r177, r179, r30, r30);
                Num r199 = f32(frame.sp) + f32(self + 0x18) * -2.0f;
                Num r201 = f32(frame.sp + 4) + f32(self + 0x1C) * -2.0f;
                Num r202 = f32(frame.sp + 8) + f32(self + 0x20) * -2.0f;
                f32(frame.sp) = r199;
                f32(frame.sp + 4) = r201;
                f32(frame.sp + 8) = r202;
                call(f_00361708, 0x2074CC, b, 0, r199, r201, r202, r30, r30);
                Num r220 = f32(frame.sp) + f32(self) * -2.0f;
                Num r221 = f32(frame.sp + 4) + f32(self + 4) * -2.0f;
                Num r223 = f32(frame.sp + 8) + f32(self + 8) * -2.0f;
                f32(frame.sp) = r220;
                f32(frame.sp + 4) = r221;
                f32(frame.sp + 8) = r223;
                call(f_00361708, 0x207528, b, 0, r220, r221, r223, r30, r30);
                Num r240 = f32(self);
                Num r242 = f32(self + 4);
                Num r243 = f32(self + 8);
                Num r253 = f32(frame.sp) + f32(self + 0xC) * -2.0f + (r240 + r240);
                Num r254 = f32(frame.sp + 4) + f32(self + 0x10) * -2.0f + (r242 + r242);
                Num r255 = f32(frame.sp + 8) + f32(self + 0x14) * -2.0f + (r243 + r243);
                f32(frame.sp) = r253;
                f32(frame.sp + 4) = r254;
                f32(frame.sp + 8) = r255;
                call(f_00361708, 0x2075A8, b, 1, r253, r254, r255, r30, r30);
                Num r274 = f32(frame.sp) + f32(self) * -2.0f;
                Num r276 = f32(frame.sp + 4) + f32(self + 4) * -2.0f;
                Num r277 = f32(frame.sp + 8) + f32(self + 8) * -2.0f;
                f32(frame.sp) = r274;
                f32(frame.sp + 4) = r276;
                f32(frame.sp + 8) = r277;
                call(f_00361708, 0x207604, b, 1, r274, r276, r277, r30, r30);
                call(f_00361BC8, 0x20760C);
                break;
            }
        }
    }
    return ret(call(f_0034F888, 0x207614));
}
DECOMP_PORT(00207150, 0)

static void decomp_00207650(void) {
    return tail(f_0034B968, i32(0x3D192C));
}
DECOMP_PORT(00207650, kDiffNoResult)

static void decomp_00207660(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    Num r39;
    int32_t v61;
    Num r83;
    call(f_00206F98, 0x207694, b, frame.sp);
    Num r21 = f32(frame.sp + 0x18);
    Num r22 = f32(frame.sp + 0x20);
    Num r24 = f32(frame.sp + 0x1C);
    Num r31 = sqrt(r21 * r21 + r24 * r24 + r22 * r22);
    if (!(abs(r31) <= 1.1920929e-07f)) {
        Num r41 = -x0 / r31;
        f32(frame.sp + 0x18) = r21 * r41;
        f32(frame.sp + 0x1C) = f32(frame.sp + 0x1C) * r41;
        f32(frame.sp + 0x20) = f32(frame.sp + 0x20) * r41;
        r39 = f32(frame.sp);
    } else {
        r39 = f32(frame.sp);
    }
    Num r48 = f32(frame.sp + 4);
    Num r49 = f32(frame.sp + 8);
    Num r55 = sqrt(r39 * r39 + r48 * r48 + r49 * r49);
    Num r58 = x0 * 0.66f * 0.5f;
    if (!(abs(r55) <= 1.1920929e-07f)) {
        v61 = frame.sp + 0xC;
        Num r63 = r58 / r55;
        f32(frame.sp + 8) = r49 * r63;
        f32(frame.sp) = r39 * r63;
        f32(frame.sp + 4) = r48 * r63;
    } else {
        v61 = frame.sp + 0xC;
    }
    Num r67 = f32(frame.sp + 0xC);
    Num r68 = f32(v61 + 8);
    Num r70 = f32(v61 + 4);
    Num r74 = sqrt(r67 * r67 + r70 * r70 + r68 * r68);
    if (abs(r74) <= 1.1920929e-07f) {
        r83 = f32(frame.sp + 0x18);
    } else {
        Num r77 = r58 / r74;
        f32(frame.sp + 0xC) = r67 * r77;
        f32(v61 + 4) = f32(v61 + 4) * r77;
        f32(v61 + 8) = f32(v61 + 8) * r77;
        r67 = f32(frame.sp + 0xC);
        r83 = f32(frame.sp + 0x18);
    }
    Num r86 = f32(frame.sp + 0x1C);
    Num r88 = f32(frame.sp + 0x20);
    Num r91 = f32(frame.sp + 4);
    Num r92 = f32(frame.sp + 8);
    Num r94 = f32(frame.sp);
    Num r96 = f32(frame.sp + 0x10);
    Num r98 = f32(frame.sp + 0x14);
    i32(frame.sp + 0x30) = 0;
    Num r104 = f32(self);
    Num r106 = f32(frame.sp + 0x30);
    f32(frame.sp + 0x70) = r83 + r94;
    f32(frame.sp + 0x74) = r86 + r91;
    f32(frame.sp + 0x54) = r86 - r91;
    f32(frame.sp + 0x50) = r83 - r94;
    int32_t v110 = frame.sp + 0x50;
    f32(frame.sp + 0x58) = r88 - r92;
    int32_t v111 = frame.sp + 0x6C;
    f32(frame.sp + 0x78) = r88 + r92;
    int32_t v112 = frame.sp + 0x68;
    f32(frame.sp + 0x90) = r83 - r67;
    int32_t v113 = frame.sp + 0x5C;
    f32(frame.sp + 0x94) = r86 - r96;
    int32_t v114 = frame.sp + 0x64;
    f32(frame.sp + 0x98) = r88 - r98;
    int32_t v115 = frame.sp + 0x60;
    f32(frame.sp + 0xB0) = r83 + r67;
    int32_t v116 = 1;
    f32(frame.sp + 0xB4) = r86 + r96;
    f32(frame.sp + 0xB8) = r88 + r98;
    f32(frame.sp + 0x4C) = r106;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x40) = c;
    i32(frame.sp + 0x44) = (int32_t)0xFF000000u;
    i32(frame.sp + 0x3C) = 0;
    f32(frame.sp + 0x48) = r106;
    f32(frame.sp + 0x30) = r104;
    Num r120 = f32(self + 4);
    Num r122 = f32(self + 8);
    f32(frame.sp + 0x34) = f32(frame.sp + 0x34) + r120;
    f32(frame.sp + 0x38) = f32(frame.sp + 0x38) + r122;
    for (;;) {
        i32(v115) = c;
        i32(v114) = (int32_t)0xFF000000u;
        int32_t v128 = v116 + 1;
        i32(v113) = 0;
        Num r131 = to_float(v116) * 0.1f;
        int32_t v132 = v110 + 0x20;
        v116 += 2;
        Num r133 = to_float(v128) * 0.1f;
        f32(v112) = r131;
        f32(v111) = r131;
        f32(v110) = f32(v110) + r104;
        f32(v110 + 4) = f32(v110 + 4) + r120;
        f32(v110 + 8) = f32(v110 + 8) + r122;
        i32(v115 + 0x20) = c;
        i32(v114 + 0x20) = (int32_t)0xFF000000u;
        v115 += 0x40;
        i32(v113 + 0x20) = 0;
        v114 += 0x40;
        f32(v112 + 0x20) = r133;
        v113 += 0x40;
        f32(v111 + 0x20) = r133;
        v112 += 0x40;
        v111 += 0x40;
        f32(v110 + 0x20) = f32(v110 + 0x20) + r104;
        v110 += 0x40;
        f32(v132 + 4) = f32(v132 + 4) + r120;
        f32(v132 + 8) = f32(v132 + 8) + r122;
        if ((uint32_t)v116 >= (uint32_t)5) {
            int32_t v152 = ((int32_t)((uint32_t)c >> 1) & 0x7F7F7F) | (c & (int32_t)0xFF000000u);
            i32(frame.sp + 0xA0) = v152;
            i32(frame.sp + 0xC0) = v152;
            i32(frame.sp + 0x40) = ((int32_t)((uint32_t)v152 >> 1) & 0x7F7F7F) | (v152 & (int32_t)0xFF000000u);
            int32_t v160 = i32(0x4059B8);
            u64(frame.sp + 0xD0) = u64(0x4059B0);
            i32(frame.sp + 0xD8) = v160;
            call(f_0034E818, 0x207A08);
            call(f_0034F8D0, 0x207A10, -1);
            call(f_0034DB70, 0x207A24, frame.sp + 0x30, kKeep, frame.sp + 0xD0, 6);
            call(f_0034F888, 0x207A2C);
            return ret(call(f_0034E7E8, 0x207A34));
        }
    }
}
DECOMP_PORT(00207660, 0)

static void decomp_00207A58(void) {
    Frame frame(0x2610);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r3 = f32(0x3D1930);
    f32(frame.sp + 0x20) = 1.0f;
    Num r8 = x0 / r3;
    f32(frame.sp) = 1.0f;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = 1.0f;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x2C) = 0;
    i32(frame.sp + 0x28) = 0;
    f32(frame.sp + 0x20) = r8;
    f32(frame.sp) = r8;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    f32(frame.sp + 0x10) = r8;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    int32_t v14 = i32(self + 8);
    u64(frame.sp + 0x24) = u64(self);
    i32(frame.sp + 0x2C) = v14;
    return ret(call(f_0034BF78, 0x207AF4, i32(0x3D192C), frame.sp));
}
DECOMP_PORT(00207A58, kDiffNoResult)

static void decomp_00207B00(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    Num r79;
    int32_t v54;
    Num r19 = f32(b + 8);
    Num r21 = f32(b + 4);
    Num r24 = f32(self + 4);
    Num r25 = f32(self + 8);
    f32(frame.sp) = f32(b) - f32(self);
    f32(frame.sp + 4) = r21 - r24;
    f32(frame.sp + 8) = r19 - r25;
    call(f_00206F98, 0x207B6C, frame.sp, frame.sp + 0x10);
    Num r37 = x0 * 0.5f;
    Num r41 = f32(frame.sp + 0x10);
    f32(frame.sp + 0x28) = f32(frame.sp) * 0.5f;
    f32(frame.sp + 0x2C) = f32(frame.sp + 4) * 0.5f;
    f32(frame.sp + 0x30) = f32(frame.sp + 8) * 0.5f;
    Num r45 = f32(frame.sp + 0x18);
    Num r46 = f32(frame.sp + 0x14);
    Num r50 = sqrt(r41 * r41 + r46 * r46 + r45 * r45);
    if (abs(r50) <= 1.1920929e-07f) {
        v54 = frame.sp + 0x1C;
    } else {
        v54 = frame.sp + 0x1C;
        Num r55 = r37 / r50;
        f32(frame.sp + 0x10) = r41 * r55;
        f32(frame.sp + 0x14) = f32(frame.sp + 0x14) * r55;
        f32(frame.sp + 0x18) = f32(frame.sp + 0x18) * r55;
    }
    Num r63 = f32(frame.sp + 0x1C);
    Num r64 = f32(v54 + 8);
    Num r66 = f32(v54 + 4);
    Num r70 = sqrt(r63 * r63 + r66 * r66 + r64 * r64);
    if (abs(r70) <= 1.1920929e-07f) {
        r79 = f32(self + 8);
    } else {
        Num r73 = r37 / r70;
        f32(frame.sp + 0x1C) = r63 * r73;
        f32(v54 + 4) = f32(v54 + 4) * r73;
        f32(v54 + 8) = f32(v54 + 8) * r73;
        r79 = f32(self + 8);
    }
    Num r84 = f32(self + 4);
    f32(frame.sp + 0x34) = f32(self) + f32(frame.sp + 0x28);
    f32(frame.sp + 0x38) = r84 + f32(frame.sp + 0x2C);
    f32(frame.sp + 0x3C) = r79 + f32(frame.sp + 0x30);
    return ret(call(f_00207150, 0x207CA4, frame.sp + 0x10, c, d));
}
DECOMP_PORT(00207B00, 0)

static void decomp_00207CC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    return tail(f_00207B00, self, b, c, c, x0);
}
DECOMP_PORT(00207CC8, 0)

static void decomp_00207CD0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    i32(frame.sp + 0x10) = b;
    f32(frame.sp + 0x18) = 0.0f;
    i32(frame.sp + 0x14) = (int32_t)0xFF000000u;
    f32(frame.sp + 0x1C) = 0.0f;
    i32(frame.sp + 0xC) = 0;
    u64(frame.sp + 0x20) = u64(frame.sp);
    u64(frame.sp + 0x28) = u64(frame.sp + 8);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x10);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x18);
    u64(frame.sp + 0x40) = u64(frame.sp);
    u64(frame.sp + 0x48) = u64(frame.sp + 8);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x10);
    u64(frame.sp + 0x58) = u64(frame.sp + 0x18);
    u64(frame.sp + 0x60) = u64(frame.sp);
    u64(frame.sp + 0x68) = u64(frame.sp + 8);
    u64(frame.sp + 0x70) = u64(frame.sp + 0x10);
    u64(frame.sp + 0x78) = u64(frame.sp + 0x18);
    int32_t v30 = i16(0x4059C4);
    i32(frame.sp + 0x80) = i32(0x4059C0);
    i16(frame.sp + 0x84) = v30;
    int32_t v32 = call(f_0034FC68, 0x207DF8);
    Num r37 = f32(self);
    Num r38 = -x0;
    Num r40 = f32(self + 4);
    Num r41 = f32(self + 8);
    Num r48 = r38 * 0.5f;
    Num r49 = x0 * 0.866f;
    f32(frame.sp + 0x20) = r37 + f32(v32 + 0xC) * x0;
    Num r50 = r38 * 0.866f;
    f32(frame.sp + 0x24) = r40 + f32(v32 + 0x10) * x0;
    f32(frame.sp + 0x28) = r41 + f32(v32 + 0x14) * x0;
    Num r59 = r37 + f32(v32 + 0xC) * r48;
    f32(frame.sp + 0x40) = r59;
    Num r62 = r40 + f32(v32 + 0x10) * r48;
    f32(frame.sp + 0x44) = r62;
    Num r65 = r41 + f32(v32 + 0x14) * r48;
    f32(frame.sp + 0x48) = r65;
    f32(frame.sp + 0x40) = r59 + f32(v32) * r49;
    f32(frame.sp + 0x44) = r62 + f32(v32 + 4) * r49;
    f32(frame.sp + 0x48) = r65 + f32(v32 + 8) * r49;
    Num r77 = r37 + f32(v32 + 0xC) * r48;
    f32(frame.sp + 0x60) = r77;
    Num r80 = r40 + f32(v32 + 0x10) * r48;
    f32(frame.sp + 0x64) = r80;
    Num r83 = r41 + f32(v32 + 0x14) * r48;
    f32(frame.sp + 0x68) = r83;
    f32(frame.sp + 0x60) = r77 + f32(v32) * r50;
    f32(frame.sp + 0x64) = r80 + f32(v32 + 4) * r50;
    f32(frame.sp + 0x68) = r83 + f32(v32 + 8) * r50;
    call(f_0034E818, 0x207F24);
    call(f_0034F8D0, 0x207F2C, -1);
    call(f_0034DB70, 0x207F40, frame.sp + 0x20, kKeep, frame.sp + 0x80, 3);
    call(f_0034F888, 0x207F48);
    return ret(call(f_0034E7E8, 0x207F50));
}
DECOMP_PORT(00207CD0, kDiffNoResult)

static void decomp_00207F70(void) {
    Frame frame(0x10);
    call(f_00119290, 0x207F84, 0x495188);
    i32(0x495180) = (int32_t)0xFFFF0000u;
    return ret((int32_t)0xFFFF0000u);
}
DECOMP_PORT(00207F70, 0)

static void decomp_00207FA0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    Num r5 = f32(self);
    Num r6 = f32(self + 4);
    Num r7 = f32(self + 8);
    Num r10 = f32(self + 0xC);
    int32_t v14 = i32(self + 0x2C);
    u64(frame.sp + 0x24) = u64(self + 0x24);
    i32(frame.sp + 0x2C) = v14;
    f32(frame.sp) = r5 * x0;
    f32(frame.sp + 4) = r6 * x0;
    f32(frame.sp + 8) = r7 * x0;
    f32(frame.sp + 0xC) = r10 * x1;
    Num r20 = f32(self + 0x18);
    f32(frame.sp + 0x10) = f32(self + 0x10) * x1;
    Num r26 = f32(self + 0x14);
    f32(frame.sp + 0x18) = r20 * x2;
    f32(frame.sp + 0x14) = r26 * x1;
    f32(frame.sp + 0x1C) = f32(self + 0x1C) * x2;
    f32(frame.sp + 0x20) = f32(self + 0x20) * x2;
    return ret(call(f_00207150, 0x208040, frame.sp, b, b));
}
DECOMP_PORT(00207FA0, kDiffNoResult)

static void decomp_00208050(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    Num r8 = f32(b + 8);
    Num r11 = f32(b + 4);
    Num r12 = f32(self + 4);
    Num r14 = f32(self + 8);
    f32(frame.sp) = f32(b) + f32(self);
    f32(frame.sp + 4) = r11 + r12;
    f32(frame.sp + 8) = r8 + r14;
    return ret(call(f_00207CC8, 0x208098, self, frame.sp, c, x0));
}
DECOMP_PORT(00208050, 0)

static void decomp_002080A8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r22 = f32(self + 4);
    Num r23 = f32(self + 8);
    f32(frame.sp) = f32(self + 0x24) + f32(self) * x0;
    f32(frame.sp + 4) = f32(self + 0x28) + r22 * x0;
    f32(frame.sp + 8) = f32(self + 0x2C) + r23 * x0;
    call(f_00207CC8, 0x208128, self + 0x24, frame.sp, (int32_t)0xFFFF0000u, Num(0.1f));
    f32(frame.sp) = f32(self + 0x24) + f32(self + 0xC) * x0;
    f32(frame.sp + 4) = f32(self + 0x28) + f32(self + 0x10) * x0;
    f32(frame.sp + 8) = f32(self + 0x2C) + f32(self + 0x14) * x0;
    call(f_00207CC8, 0x208180, self + 0x24, frame.sp, (int32_t)0xFF00FF00u, Num(0.1f));
    f32(frame.sp) = f32(self + 0x24) + f32(self + 0x18) * x0;
    f32(frame.sp + 4) = f32(self + 0x28) + f32(self + 0x1C) * x0;
    f32(frame.sp + 8) = f32(self + 0x2C) + f32(self + 0x20) * x0;
    return ret(call(f_00207CC8, 0x2081D8, self + 0x24, frame.sp, (int32_t)0xFF0000FFu, Num(0.1f)));
}
DECOMP_PORT(002080A8, kDiffNoResult)

static void decomp_002081F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    i32(frame.sp) = 0;
    f32(frame.sp + 4) = -1.0f;
    i32(frame.sp + 8) = 0;
    return ret(call(f_00207660, 0x208220, self, frame.sp, b, x0));
}
DECOMP_PORT(002081F8, 0)
