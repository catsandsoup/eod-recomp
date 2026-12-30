// Masses, springs and constants the car solver works with.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0012E7D0(void), f_001DD500(void), f_001DD760(void), f_001E08A0(void), f_001E0950(void), f_00212500(void), f_00212778(void);
void f_0034DB70(void), f_0034F888(void), f_0034F8D0(void), f_0039BB28(void), f_0039BD68(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_001DD050(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v24;
    int32_t v28;
    int32_t v29;
    int32_t v35;
    int32_t v42;
    int32_t v45;
    int32_t v47;
    int32_t v48;
    int32_t v50;
    int32_t v90;
    int32_t v93;
    int32_t v95;
    int32_t v96;
    int32_t v98;
    i32(0x494D28) = 0;
    i32(0x494D2C) = self;
    v24 = call(f_0012E7D0, 0x1DD0B0, self * 0xB0, 0x400AE8 /* "masslist" */);
    v28 = i32(0x494D2C);
    v29 = v28 - 1;
    if (v28 == 0) {
        v35 = i32(0x494D2C);
    } else {
        for (;;) {
            --v29;
            if (v29 == -1) {
                v35 = i32(0x494D2C);
                break;
            }
        }
    }
    i32(0x494D30) = v24;
    v42 = call(f_0012E7D0, 0x1DD124, v35 * 0x1F0, 0x400AF8 /* "cslist" */);
    v45 = i32(0x494D2C);
    v47 = v42;
    v48 = v45 - 1;
    if (v45 != 0) {
        v50 = ~v48 & 3;
        if (v50 != 0) {
            if (v50 < 3) {
                if (v50 < 2) {
                    v48 = v45 - 2;
                    call(f_001E08A0, 0x1DD164, v42);
                    v47 = v42 + 0x1F0;
                }
                --v48;
                call(f_001E08A0, 0x1DD174, v47);
                v47 += 0x1F0;
            }
            --v48;
            call(f_001E08A0, 0x1DD184, v47);
            v47 += 0x1F0;
            if (v48 == -1) goto L1DD1BC;
        }
        for (;;) {
            v48 -= 4;
            call(f_001E08A0, 0x1DD19C, v47);
            call(f_001E08A0, 0x1DD1A4, v47 + 0x1F0);
            call(f_001E08A0, 0x1DD1AC, v47 + 0x3E0);
            call(f_001E08A0, 0x1DD1B4, v47 + 0x5D0);
            v47 += 0x7C0;
            if (v48 == -1) break;
        }
    }
L1DD1BC:
    i32(0x494D34) = v42;
    v90 = call(f_0012E7D0, 0x1DD1DC, i32(0x494D2C) * 0x180, 0x400B00 /* "cclist" */);
    v93 = i32(0x494D2C);
    v95 = v90;
    v96 = v93 - 1;
    if (v93 != 0) {
        v98 = ~v96 & 3;
        if (v98 != 0) {
            if (v98 < 3) {
                if (v98 < 2) {
                    v96 = v93 - 2;
                    call(f_001E0950, 0x1DD21C, v90);
                    v95 = v90 + 0x180;
                }
                --v96;
                call(f_001E0950, 0x1DD22C, v95);
                v95 += 0x180;
            }
            --v96;
            call(f_001E0950, 0x1DD23C, v95);
            v95 += 0x180;
            if (v96 == -1) goto L1DD274;
        }
        for (;;) {
            v96 -= 4;
            call(f_001E0950, 0x1DD254, v95);
            call(f_001E0950, 0x1DD25C, v95 + 0x180);
            call(f_001E0950, 0x1DD264, v95 + 0x300);
            call(f_001E0950, 0x1DD26C, v95 + 0x480);
            v95 += 0x600;
            if (v96 == -1) break;
        }
    }
L1DD274:
    i32(0x494D38) = v90;
    i32(0x494D18) = call(f_0012E7D0, 0x1DD294, i32(0x494D2C) * 0x14, 0x400B08 /* "cxlist" */);
    i32(0x494D3C) = call(f_0012E7D0, 0x1DD2B0, i32(0x494D2C) * 4, 0x400B10 /* "alist" */);
    i32(0x494D1C) = 1;
    return ret(1);
}
DECOMP_PORT(001DD050, kDiffNoResult)

static void decomp_001DD2F8(void) {
    Frame frame(0x160);
    int32_t v3 = i32(0x494D28);
    int32_t v32 = i32(0x494D30) + v3 * 0xB0;
    int32_t v33 = i32(0x494D38);
    int32_t v35 = i32(0x494D34) + v3 * 0x1F0;
    i32(0x494D28) = v3 + 1;
    int32_t v40 = i32(0x494D18) + v3 * 0x14;
    call(f_003A5FD0, 0x1DD398, v32, 0, 0xB0);
    R128 v52 = low_words(0, 0);
    call(f_003A5FD0, 0x1DD3B0, v35, 0, 0x1F0);
    call(f_003A5FD0, 0x1DD3C0, v33 + v3 * 0x180, 0, 0x180);
    call(f_003A5FD0, 0x1DD3D0, v40, 0, 0x14);
    call(f_00212778, 0x1DD3D8, v40);
    R128 v81 = low_halves(0, v52);
    q128(v32 + 0xA0) = v81;
    q128(v32) = low_halves(0, low_words(0x40000000, 0));
    q128(v32 + 0x60) = low_halves(0x38D1B717, v52);
    q128(v32 + 0x50) = v81;
    Num r89 = call_f(f_0039BD68, 0x1DD424, Num(0.0f));
    Num r94 = call_f(f_0039BB28, 0x1DD430, Num(0.0f));
    f32(frame.sp + 8) = r89;
    f32(frame.sp) = 0.0f;
    f32(frame.sp + 4) = 0.0f;
    f32(frame.sp + 0xC) = r94;
    R128 v103 = q128(frame.sp);
    q128(v32 + 0x30) = low_halves(0x3F800000, v52);
    q128(v32 + 0x40) = v103;
    q128(v32 + 0x10) = low_halves(0, low_words(0, 0x3F800000));
    q128(v32 + 0x20) = low_halves(0, low_words(0x3F800000, 0));
    f32(frame.sp) = 0.0f;
    f32(frame.sp + 4) = 0.0f;
    f32(frame.sp + 8) = 0.0f;
    f32(frame.sp + 0xC) = 0.0f;
    q128(v35 + 0x190) = q128(frame.sp);
    f32(frame.sp) = 0.0f;
    f32(frame.sp + 4) = 0.0f;
    f32(frame.sp + 8) = 0.0f;
    f32(frame.sp + 0xC) = 0.0f;
    q128(v35 + 0x1A0) = q128(frame.sp);
    f32(frame.sp + 0xC) = 0.0f;
    f32(frame.sp) = 0.0f;
    f32(frame.sp + 4) = 0.0f;
    f32(frame.sp + 8) = 0.0f;
    q128(v35 + 0x30) = q128(frame.sp);
    call(f_001DD500, 0x1DD4C8, frame.sp + 0x10);
    return ret(call(f_001DD760, 0x1DD4D4, v3, frame.sp + 0x10));
}
DECOMP_PORT(001DD2F8, kDiffNoResult)

static void decomp_001DD500(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x1DD52C, self, 0, 0xCC);
    f32(self) = 1477.125f;
    f32(self + 8) = 2705.9114f;
    f32(self + 0xC) = 422.79865f;
    f32(self + 0x14) = 1.5239999f;
    f32(self + 0x18) = 2.7432f;
    f32(self + 0x1C) = 0.5f;
    f32(self + 0x28) = 1.0f;
    f32(self + 0x20) = 0.254f;
    f32(self + 0x24) = 0.55815005f;
    f32(self + 0x2C) = 21023.623f;
    f32(self + 0x30) = 10511.812f;
    f32(self + 0x34) = 339.3125f;
    f32(self + 0x38) = 223800.0f;
    f32(self + 0x3C) = 4800.0f;
    f32(self + 0x40) = 8000.0f;
    f32(self + 0x44) = 0.21601301f;
    f32(self + 4) = 2705.9114f;
    f32(self + 0x10) = 1.5239999f;
    f32(self + 0x48) = 0.127f;
    f32(self + 0x58) = 0.3556f;
    f32(self + 0x4C) = 70078.734f;
    f32(self + 0x50) = 1896.7213f;
    f32(self + 0x54) = 6127.868f;
    f32(self + 0x5C) = 350393.72f;
    f32(self + 0x60) = 8754.098f;
    f32(self + 0x64) = 0.127f;
    f32(self + 0x68) = 70078.734f;
    f32(self + 0x74) = 0.3556f;
    f32(self + 0x6C) = 1896.7213f;
    f32(self + 0x70) = 6127.868f;
    f32(self + 0x78) = 350393.72f;
    f32(self + 0x7C) = 8754.098f;
    f32(self + 0x80) = 0.127f;
    f32(self + 0x90) = 0.3556f;
    f32(self + 0x84) = 43799.215f;
    f32(self + 0x88) = 1896.7213f;
    f32(self + 0x8C) = 6127.868f;
    f32(self + 0x94) = 350393.72f;
    f32(self + 0x98) = 8754.098f;
    f32(self + 0x9C) = 0.127f;
    f32(self + 0xAC) = 0.3556f;
    f32(self + 0xA0) = 43799.215f;
    f32(self + 0xA4) = 1896.7213f;
    f32(self + 0xA8) = 6127.868f;
    f32(self + 0xB0) = 350393.72f;
    f32(self + 0xB4) = 8754.098f;
    f32(self + 0xC0) = 1.0f;
    f32(self + 0xC8) = 2714.5f;
    f32(self + 0xC4) = 0.7f;
    f32(self + 0xB8) = 1.0f;
    f32(self + 0xBC) = 1.0f;
    return ret(self + 0x48);
}
DECOMP_PORT(001DD500, kDiffNoResult)

static void decomp_001DD760(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r221;
    Num r252;
    int32_t v30 = i32(0x494D38);
    Num r31 = f32(b + 0xC);
    Num r32 = f32(b);
    Num r33 = f32(b + 4);
    Num r34 = f32(b + 8);
    int32_t v37 = i32(0x494D30);
    i32(self * 4 + i32(0x494D3C)) = 0;
    f32(frame.sp + 8) = r31;
    f32(frame.sp + 0xC) = r32;
    f32(frame.sp) = r33;
    f32(frame.sp + 4) = r34;
    int32_t v42 = v37 + self * 0xB0;
    q128(v42 + 0x70) = q128(frame.sp);
    f32(frame.sp) = 1.0f / r33;
    f32(frame.sp + 4) = 1.0f / r34;
    int32_t v54 = v30 + self * 0x180;
    f32(frame.sp + 8) = 1.0f / r31;
    f32(frame.sp + 0xC) = 1.0f / r32;
    q128(v42 + 0x80) = q128(frame.sp);
    f32(frame.sp + 0xC) = 0.0440044f;
    f32(frame.sp) = 0.0440044f;
    f32(frame.sp + 4) = 0.0440044f;
    f32(frame.sp + 8) = 0.0440044f;
    q128(v54 + 0x40) = q128(frame.sp);
    f32(frame.sp + 0xC) = 0.18921535f;
    f32(frame.sp) = 0.18921535f;
    f32(frame.sp + 4) = 0.18921535f;
    f32(frame.sp + 8) = 0.18921535f;
    q128(v54 + 0x50) = q128(frame.sp);
    q128(v54) = low_halves(0x3FAF9097, low_words((int32_t)0xBE020C4Au, (int32_t)0xBF43126Eu));
    q128(v54 + 0x10) = low_halves(0x3FAF9097, low_words((int32_t)0xBE020C4Au, 0x3F43126E));
    q128(v54 + 0x20) = low_halves((int32_t)0xBFAF9097u, low_words((int32_t)0xBE020C4Au, (int32_t)0xBF43126Eu));
    q128(v54 + 0x30) = low_halves((int32_t)0xBFAF9097u, low_words((int32_t)0xBE020C4Au, 0x3F43126E));
    Num r98 = call_f(f_0039BD68, 0x1DD938, Num(0.4799656f));
    f32(frame.sp + 4) = r98;
    f32(frame.sp) = r98;
    int32_t v100 = 0;
    i32(frame.sp + 8) = 0;
    int32_t v101 = v54;
    i32(frame.sp + 0xC) = 0;
    int32_t v102 = b + 0x48;
    q128(v54 + 0x100) = q128(frame.sp);
    f32(frame.sp + 8) = 0.0017453295f;
    f32(frame.sp + 0xC) = -0.0017453295f;
    f32(frame.sp) = -0.0017453295f;
    f32(frame.sp + 4) = 0.0017453295f;
    Num r113 = f32(b + 0x24);
    q128(v54 + 0x110) = q128(frame.sp);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    Num r119 = f32(b + 0xC8);
    q128(v54 + 0x120) = q128(frame.sp);
    f32(frame.sp + 8) = 0.5f;
    f32(frame.sp + 0xC) = 0.5f;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    Num r124 = f32(b + 0xC4);
    q128(v54 + 0x130) = q128(frame.sp);
    f32(frame.sp) = r113 * 0.645f;
    Num r125 = r119 * r124;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    Num r130 = r119 * (1.0f - r124);
    q128(v54 + 0x60) = q128(frame.sp);
    f32(frame.sp) = r125;
    Num r136 = f32(b + 0x1C);
    Num r137 = f32(b + 0x4C);
    Num r138 = f32(b + 0x68);
    Num r140 = f32(b + 0x84);
    Num r141 = f32(b + 0xA0);
    Num r142 = f32(b + 0x50);
    Num r143 = f32(b + 0x6C);
    Num r144 = f32(b + 0x88);
    Num r145 = f32(b + 0xA4);
    f32(frame.sp + 0x1C) = f32(b + 0x54);
    f32(frame.sp + 0x2C) = f32(b + 0x70);
    f32(frame.sp + 0x3C) = f32(b + 0x8C);
    f32(frame.sp + 0x4C) = f32(b + 0xA8);
    f32(frame.sp + 0x14) = f32(b + 0x2C);
    f32(frame.sp + 0x18) = f32(b + 0x30);
    f32(frame.sp + 0x24) = f32(b + 0x5C);
    f32(frame.sp + 0x34) = f32(b + 0x78);
    f32(frame.sp + 0x44) = f32(b + 0x94);
    f32(frame.sp + 0x54) = f32(b + 0xB0);
    f32(frame.sp + 0x28) = f32(b + 0x60);
    f32(frame.sp + 0x38) = f32(b + 0x7C);
    f32(frame.sp + 0x48) = f32(b + 0x98);
    f32(frame.sp + 0x58) = f32(b + 0xB4);
    f32(frame.sp + 0x20) = f32(b + 0x58);
    f32(frame.sp + 0x30) = f32(b + 0x74);
    f32(frame.sp + 0x40) = f32(b + 0x90);
    f32(frame.sp + 0x50) = f32(b + 0xAC);
    f32(frame.sp + 0x10) = f32(b + 0x28);
    Num r173 = f32(b + 0x20);
    Num r176 = f32(b + 0xBC) * 0.25f;
    Num r177 = f32(b + 0xC0);
    Num r178 = f32(b + 0xB8) * 0.9f;
    Num r186 = f32(b + 0x34);
    Num r188 = f32(b + 0x3C);
    Num r189 = r177 * 3559.9998f;
    Num r192 = r178 * 1.46f;
    Num r193 = f32(b + 0x38);
    Num r194 = r178 * (r176 * 104856.31f);
    Num r195 = f32(b + 0x40);
    Num r197 = f32(b);
    Num r199 = f32(b + 0x18);
    f32(frame.sp + 4) = r125;
    Num r201 = r177 * 8900.0f - r189;
    f32(frame.sp + 0xC) = r130;
    f32(frame.sp + 8) = r130;
    Num r205 = (r178 * (r176 * 161887.92f) - r194) / r201;
    Num r206 = (r178 * 1.25f - r192) / r201;
    q128(v54 + 0x140) = q128(frame.sp);
    f32(frame.sp + 0xC) = r205;
    f32(frame.sp + 4) = r206;
    f32(frame.sp + 8) = r194 - r205 * r189;
    f32(frame.sp) = r192 - r206 * r189;
    R128 v211 = q128(frame.sp);
    q128(v54 + 0xB0) = v211;
    q128(v54 + 0xA0) = v211;
    for (;;) {
        int32_t v213 = v100 ^ 1;
        int32_t v216 = ((v100 >> 1) ^ 1) & 1;
        Num r217 = r136;
        if (v216 == 0) r217 = 1.0f - r136;
        Num r220 = r217 * 9.81f * (r197 * 0.5f);
        if (v216 == 0) {
            r221 = f32(b + 0x14);
        } else {
            r221 = f32(b + 0x10);
        }
        Num r222 = r221 * 0.5f;
        if ((v213 & 1) != 0) r222 = -r222;
        Num r224 = (1.0f - r217) * r199;
        if (v216 == 0) r224 = -r224;
        int32_t v226 = v100 + 1;
        int32_t v238 = ((v226 >> 1) ^ 1) & 1;
        int32_t v240 = v101 + 0x10;
        int32_t v241 = v102 + 0x1C;
        Num r242 = r136;
        q128(v101) = low_halves(bits_of(r224), low_words(bits_of(f32(v102 + 0x10) - f32(v102) - r173 - r220 / f32(v102 + 4) - r220 / f32(v102 + 0x14)), bits_of(r222)));
        if (v238 == 0) r242 = 1.0f - r136;
        Num r251 = r242 * 9.81f * (r197 * 0.5f);
        if (v238 == 0) {
            r252 = f32(b + 0x14);
        } else {
            r252 = f32(b + 0x10);
        }
        Num r253 = r252 * 0.5f;
        if (((v226 ^ 1) & 1) != 0) r253 = -r253;
        Num r255 = (1.0f - r242) * r199;
        if (v238 == 0) r255 = -r255;
        v100 += 2;
        v101 += 0x20;
        v102 += 0x38;
        q128(v240) = low_halves(bits_of(r255), low_words(bits_of(f32(v241 + 0x10) - f32(v241) - r173 - r251 / f32(v241 + 4) - r251 / f32(v241 + 0x14)), bits_of(r253)));
        if (v100 >= 4) {
            f32(frame.sp) = r137;
            Num r272 = r195 * r195;
            f32(frame.sp + 8) = r140;
            Num r273 = r188 * r188;
            f32(frame.sp + 4) = r138;
            f32(frame.sp + 0xC) = r141;
            Num r274 = r272 * r195;
            Num r277 = r272 * r272;
            Num r279 = r273 * r188;
            Num r283 = r272 * 3.0f;
            Num r287 = r274 * 3.0f;
            q128(v54 + 0xC0) = q128(frame.sp);
            Num r292 = r186 * 0.736784f;
            Num r293 = r193 * 0.0013404826f;
            f32(frame.sp) = r142;
            f32(frame.sp + 8) = r144;
            f32(frame.sp + 4) = r143;
            f32(frame.sp + 0xC) = r145;
            q128(v54 + 0xD0) = q128(frame.sp);
            f32(frame.sp) = f32(frame.sp + 0x1C);
            f32(frame.sp + 8) = f32(frame.sp + 0x3C);
            f32(frame.sp + 4) = f32(frame.sp + 0x2C);
            f32(frame.sp + 0xC) = f32(frame.sp + 0x4C);
            q128(v54 + 0xE0) = q128(frame.sp);
            Num r333 = r293 * r195;
            i32(frame.sp + 4) = 0;
            f32(frame.sp) = f32(frame.sp + 0x14);
            f32(frame.sp + 8) = f32(frame.sp + 0x18);
            i32(frame.sp + 0xC) = 0;
            q128(v54 + 0xF0) = q128(frame.sp);
            f32(frame.sp) = f32(frame.sp + 0x24);
            f32(frame.sp + 4) = f32(frame.sp + 0x34);
            f32(frame.sp + 8) = f32(frame.sp + 0x44);
            f32(frame.sp + 0xC) = f32(frame.sp + 0x54);
            q128(v54 + 0x80) = q128(frame.sp);
            Num r382 = r188 * (r277 * 3.0f) - r277 * r195 - r273 * r287 + r279 * r272;
            f32(frame.sp) = f32(frame.sp + 0x28);
            f32(frame.sp + 8) = f32(frame.sp + 0x48);
            f32(frame.sp + 4) = f32(frame.sp + 0x38);
            f32(frame.sp + 0xC) = f32(frame.sp + 0x58);
            q128(v54 + 0x90) = q128(frame.sp);
            f32(frame.sp) = f32(frame.sp + 0x20);
            f32(frame.sp + 4) = f32(frame.sp + 0x30);
            f32(frame.sp + 8) = f32(frame.sp + 0x40);
            f32(frame.sp + 0xC) = f32(frame.sp + 0x50);
            q128(v54 + 0x70) = q128(frame.sp);
            Num r423 = f32(frame.sp + 0x10);
            Num r427 = r423 * 0.5f;
            Num r429 = (1.0f - r423) * 0.5f;
            f32(frame.sp + 0xC) = r427;
            f32(frame.sp + 8) = r427;
            f32(frame.sp + 4) = r429;
            f32(frame.sp) = r429;
            q128(v54 + 0x130) = q128(frame.sp);
            f32(frame.sp) = -((r292 + r292) * r272 - r293 * (r195 * 15756.0f) + r293 * (r188 * 5252.0f)) / r382 * 1.35725f / 0.0011483809f;
            f32(frame.sp + 4) = (r292 * r287 + r188 * (r292 * r283 - r293 * (r195 * 21008.0f)) - r293 * (r272 * 21008.0f) + r293 * (r273 * 10504.0f)) / r382 * 1.35725f / 0.010966229f;
            f32(frame.sp + 8) = -(r188 * (r292 * (r274 * 6.0f) - r293 * (r272 * 42016.0f)) + r333 * (r273 * 5252.0f) + r293 * (r279 * 5252.0f)) / r382 * 12.960781f + 0.21601301f;
            f32(frame.sp + 0xC) = (-r292 * r277 + r292 * r274 * (r188 * 3.0f) - r333 * (r273 * 21008.0f) + r293 * (r279 * 10504.0f)) / (r188 * r287 - r277 - r273 * r283 + r279 * r195) * 1.35725f;
            q128(v54 + 0x150) = q128(frame.sp);
            f32(frame.sp) = 1.2960781f;
            f32(frame.sp + 0xC) = 0.21601301f;
            i32(frame.sp + 4) = 0;
            i32(frame.sp + 8) = 0;
            R128 v435 = q128(frame.sp);
            q128(v54 + 0x160) = v435;
            return ret(v435);
        }
    }
}
DECOMP_PORT_INSIDE(001DD760, kDiffNoResult)

static void decomp_001DE0D0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r51;
    Num r53;
    Num r54;
    Num r55;
    Num r15 = f32(b);
    Num r17 = f32(b + 0x10);
    Num r21 = f32(b + 0x20);
    int32_t v27 = i32(0x494D30) + self * 0xB0;
    Num r29 = r15 + r17 + r21;
    int32_t v39 = i32(0x494D18) + self * 0x14;
    int32_t v41 = i32(0x494D34) + self * 0x1F0;
    q128(v27) = low_halves(i32(b + 0x2C), low_words(i32(b + 0x28), i32(b + 0x24)));
    if (!(0.0f < r29)) {
        int32_t v64 = 0;
        if (r15 < r17) v64 = 1;
        int32_t v65 = v64 * 0x10;
        if (f32(v65 + b) < r21) {
            v64 = 2;
            v65 = 0x20;
        }
        r51 = f32(b + 0x18);
        r53 = f32(b + 8);
        r54 = f32(b + 4);
        r55 = f32(b + 0xC);
        int32_t v85 = v64 * 4;
        int32_t v89 = v64 * 0xC + b;
        int32_t v97 = modulo(v64 + 1, 3) * 4;
        int32_t v102 = modulo(v64 + 1, 3) * 0xC + b;
        Num r104 = f32(v97 + v89);
        int32_t v105 = modulo(modulo(v64 + 1, 3) + 1, 3) * 0xC + b;
        Num r108 = f32(v85 + v102);
        Num r111 = f32(v97 + v105);
        int32_t v115 = modulo(modulo(v64 + 1, 3) + 1, 3) * 4;
        Num r119 = f32(v115 + v89);
        Num r120 = f32(v85 + v105);
        Num r122 = f32(v115 + v102);
        Num r127 = sqrt(f32(v65 + b) - (f32(modulo(v64 + 1, 3) * 0x10 + b) + f32(modulo(modulo(v64 + 1, 3) + 1, 3) * 0x10 + b)) + 1.0f);
        Num r128 = 0.5f / r127;
        f32(v85 + frame.sp) = r127 * 0.5f;
        f32(frame.sp + 0xC) = (r122 - r111) * r128;
        f32(v97 + frame.sp) = (r104 + r108) * r128;
        f32(v115 + frame.sp) = (r119 + r120) * r128;
    } else {
        Num r45 = f32(b + 0x1C);
        Num r47 = f32(b + 0x14);
        r51 = f32(b + 0x18);
        Num r52 = sqrt(r29 + 1.0f);
        r53 = f32(b + 8);
        r54 = f32(b + 4);
        r55 = f32(b + 0xC);
        Num r58 = 0.5f / r52;
        f32(frame.sp + 0xC) = r52 * 0.5f;
        f32(frame.sp + 8) = (r54 - r55) * r58;
        f32(frame.sp) = (r47 - r45) * r58;
        f32(frame.sp + 4) = (r51 - r53) * r58;
    }
    Num r135 = r51 * x0;
    f32(frame.sp + 0x10) = -f32(frame.sp);
    int32_t v144 = v41 + 0x110;
    f32(frame.sp + 0x14) = -f32(frame.sp + 4);
    f32(frame.sp + 0x18) = -f32(frame.sp + 8);
    f32(frame.sp + 0x1C) = f32(frame.sp + 0xC);
    Num r147 = f32(b + 0x10);
    Num r151 = f32(b + 0x14);
    Num r153 = f32(b + 0x1C);
    Num r154 = f32(b + 0x20);
    f32(frame.sp) = r135;
    Num r166 = f32(b + 0x1C) * x0;
    q128(v27 + 0x40) = q128(frame.sp + 0x10);
    q128(v27 + 0x10) = low_halves(bits_of(r53), low_words(bits_of(r54), bits_of(r15)));
    q128(v27 + 0x20) = low_halves(bits_of(r151), low_words(bits_of(r147), bits_of(r55)));
    q128(v27 + 0x30) = low_halves(bits_of(r154), low_words(bits_of(r153), bits_of(r51)));
    int32_t v172 = 3;
    f32(frame.sp + 4) = r166;
    Num r176 = f32(b + 0x20) * x0;
    R128 v177 = low_halves(0, low_words(0, 0));
    q128(v27 + 0x60) = v177;
    q128(v27 + 0xA0) = v177;
    q128(v27 + 0x90) = v177;
    q128(v27 + 0x50) = low_halves(bits_of(r176), low_words(bits_of(r166), bits_of(r135)));
    f32(frame.sp + 0x10) = 0.0f;
    f32(frame.sp + 0x14) = 0.0f;
    R128 v188 = low_halves(0, low_words((int32_t)0xC2C80000u, 0));
    f32(frame.sp + 0x18) = 0.0f;
    f32(frame.sp + 0x1C) = 0.0f;
    f32(frame.sp + 8) = r176;
    q128(v41) = q128(frame.sp + 0x10);
    f32(frame.sp + 0x10) = 0.0f;
    f32(frame.sp + 0x14) = 0.0f;
    f32(frame.sp + 0x18) = 0.0f;
    f32(frame.sp + 0x1C) = 0.0f;
    q128(v41 + 0x20) = q128(frame.sp + 0x10);
    f32(frame.sp + 0x10) = 0.0f;
    f32(frame.sp + 0x14) = 0.0f;
    f32(frame.sp + 0x18) = 0.0f;
    f32(frame.sp + 0x1C) = 0.0f;
    q128(v41 + 0x10) = q128(frame.sp + 0x10);
    f32(frame.sp + 0x10) = 0.0f;
    f32(frame.sp + 0x14) = 0.0f;
    f32(frame.sp + 0x18) = 0.0f;
    f32(frame.sp + 0x1C) = 0.0f;
    q128(v41 + 0x30) = q128(frame.sp + 0x10);
    f32(frame.sp + 0x10) = 0.0f;
    f32(frame.sp + 0x14) = 0.0f;
    f32(frame.sp + 0x18) = 0.0f;
    f32(frame.sp + 0x1C) = 0.0f;
    q128(v41 + 0x80) = q128(frame.sp + 0x10);
    f32(frame.sp + 0x10) = 0.0f;
    f32(frame.sp + 0x14) = 0.0f;
    f32(frame.sp + 0x18) = 0.0f;
    f32(frame.sp + 0x1C) = 0.0f;
    q128(v41 + 0x190) = q128(frame.sp + 0x10);
    f32(frame.sp + 0x10) = 0.0f;
    f32(frame.sp + 0x14) = 0.0f;
    f32(frame.sp + 0x18) = 0.0f;
    f32(frame.sp + 0x1C) = 0.0f;
    q128(v41 + 0x1A0) = q128(frame.sp + 0x10);
    for (;;) {
        i32(frame.sp + 0x10) = 0;
        v172 -= 2;
        f32(frame.sp + 0x14) = 1.0f;
        i32(frame.sp + 0x18) = 0;
        f32(frame.sp + 0x1C) = -100.0f;
        R128 v198 = q128(frame.sp + 0x10);
        q128(v144 + 0x40) = v188;
        q128(v144) = v198;
        q128(v144 - 0x40) = v177;
        f32(frame.sp + 0x10) = 0.0f;
        f32(frame.sp + 0x18) = 0.0f;
        f32(frame.sp + 0x14) = 0.0f;
        f32(frame.sp + 0x1C) = 0.0f;
        q128(v144 - 0x80) = q128(frame.sp + 0x10);
        i32(frame.sp + 0x10) = 0;
        f32(frame.sp + 0x14) = 1.0f;
        i32(frame.sp + 0x18) = 0;
        f32(frame.sp + 0x1C) = -100.0f;
        R128 v200 = q128(frame.sp + 0x10);
        q128(v144 + 0x50) = v188;
        q128(v144 + 0x10) = v200;
        q128(v144 - 0x30) = v177;
        f32(frame.sp + 0x10) = 0.0f;
        f32(frame.sp + 0x14) = 0.0f;
        f32(frame.sp + 0x18) = 0.0f;
        f32(frame.sp + 0x1C) = 0.0f;
        q128(v144 - 0x70) = q128(frame.sp + 0x10);
        v144 += 0x20;
        if (v172 < 0) {
            call(f_003A5FD0, 0x1DE55C, v39, 0, 0x14);
            call(f_00212778, 0x1DE564, v39);
            i32(0x494D1C) = 1;
            return ret(0x490000);
        }
    }
}
DECOMP_PORT(001DE0D0, kDiffNoResult)

static void decomp_001DE580(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r12 = f32(c + 8);
    Num r13 = f32(c);
    Num r15 = f32(c + 4);
    int32_t v16 = b * 0x10 + (i32(0x494D34) + self * 0x1F0);
    Num r18 = f32(d + 4);
    q128(frame.sp + 0x20) = q128(v16 + 0x150);
    Num r23 = f32(d);
    Num r24 = f32(frame.sp + 0x20);
    Num r25 = f32(frame.sp + 0x24);
    Num r26 = f32(frame.sp + 0x28);
    Num r27 = r13 - r24;
    Num r28 = f32(d + 8);
    Num r29 = r15 - r25;
    f32(frame.sp) = r24;
    Num r30 = r12 - r26;
    f32(frame.sp + 4) = r25;
    Num r33 = r27 * r23 + r29 * r18 + r30 * r28;
    f32(frame.sp + 8) = r26;
    R128 v35 = q128(v16 + 0x110);
    q128(frame.sp + 0x20) = v35;
    f32(frame.sp + 0x10) = f32(frame.sp + 0x20);
    f32(frame.sp + 0x14) = f32(frame.sp + 0x24);
    f32(frame.sp + 0x18) = f32(frame.sp + 0x28);
    f32(frame.sp + 0x20) = r27;
    f32(frame.sp + 0x24) = r29;
    f32(frame.sp + 0x28) = r30;
    if (-0.07f < r33) {
        f32(frame.sp + 0x30) = r24 + r23 * r33;
        f32(frame.sp + 0x34) = r25 + r18 * r33;
        f32(frame.sp + 0x38) = r26 + r28 * r33;
        int32_t v50 = i32(d + 8);
        u64(frame.sp + 0x40) = u64(d);
        i32(frame.sp + 0x48) = v50;
        Num r51 = f32(frame.sp + 0x40);
        if (r33 < 0.07f) {
            Num r61 = r33 * 7.142857f + 0.5f;
            Num r65 = 1.0f - r61;
            Num r79 = f32(frame.sp + 0x48) * r61 + f32(frame.sp + 0x18) * r65;
            Num r80 = r51 * r61 + f32(frame.sp + 0x10) * r65;
            Num r81 = f32(frame.sp + 0x44) * r61 + f32(frame.sp + 0x14) * r65;
            Num r87 = rsqrt(1.0f, r80 * r80 + r81 * r81 + r79 * r79);
            f32(frame.sp + 0x30) = f32(frame.sp + 0x30) * r61 + f32(frame.sp) * r65;
            f32(frame.sp + 0x34) = f32(frame.sp + 0x34) * r61 + f32(frame.sp + 4) * r65;
            f32(frame.sp + 0x38) = f32(frame.sp + 0x38) * r61 + f32(frame.sp + 8) * r65;
            f32(frame.sp + 0x48) = r79 * r87;
            f32(frame.sp + 0x40) = r80 * r87;
            f32(frame.sp + 0x44) = r81 * r87;
        }
        v35 = low_halves(i32(frame.sp + 0x48), low_words(i32(frame.sp + 0x44), i32(frame.sp + 0x40)));
        q128(v16 + 0x150) = low_halves(i32(frame.sp + 0x38), low_words(i32(frame.sp + 0x34), i32(frame.sp + 0x30)));
        q128(v16 + 0x110) = v35;
    }
    return ret(v35);
}
DECOMP_PORT(001DE580, kDiffNoResult)

static void decomp_001DF480(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    int32_t v112;
    int32_t v8 = 0;
    call(f_0034F8D0, 0x1DF4D0, self);
    int32_t v42 = 0x4931F0;
    for (;;) {
        Num r43 = bits(v8);
        int32_t v45 = 0;
        int32_t v46 = v8 & 1;
        int32_t v47 = v8 + 1;
        for (;;) {
            f32(frame.sp + 0x20) = to_float(bits_of(r43)) * 4.0f + -50.0f;
            i32(frame.sp + 0x24) = 0;
            i32(frame.sp + 0x40) = 0;
            f32(frame.sp + 0x28) = to_float(v45) * 4.0f + -50.0f;
            f32(frame.sp + 0x44) = 0.2f;
            f32(frame.sp + 0x48) = 0.9f;
            int32_t v58 = call(f_00212500, 0x1DF580, 0, frame.sp + 0x20, frame.sp + 0x30, frame.sp + 0x50);
            Num r61 = f32(frame.sp + 0x48);
            if (v58 == 0) {
                i32(frame.sp + 0x30) = 0;
                f32(frame.sp + 0x34) = 1.0f;
                i32(frame.sp + 0x38) = 0;
                f32(frame.sp + 0x24) = -100.0f;
                r61 = f32(frame.sp + 0x48);
            }
            u64(frame.sp) = u64(frame.sp + 0x20);
            i32(frame.sp + 8) = i32(frame.sp + 0x28);
            int32_t v91 = to_int(max(0.0f, min((f32(frame.sp + 0x40) * f32(frame.sp + 0x30) + f32(frame.sp + 0x44) * f32(frame.sp + 0x34) + r61 * f32(frame.sp + 0x38)) * 0.8f + 0.25f, 1.0f)) * 255.0f) & 0xFF;
            i32(frame.sp + 0x10) = v91 | (int32_t)0xFF000000u | ((v91 * 0x100) | (v91 << 0x10));
            if (v46 == 0) {
                i32(frame.sp + 0x18) = 0;
            } else {
                f32(frame.sp + 0x18) = 1.0f;
            }
            if ((v45 & 1) == 0) {
                i32(frame.sp + 0x1C) = 0;
            } else {
                f32(frame.sp + 0x1C) = 1.0f;
            }
            int32_t v105 = v45 * 0x19 + v8;
            int32_t v107 = v105 * 0x20 + 0x48E3D0;
            uint64_t v109 = u64(frame.sp + 8);
            uint64_t v110 = u64(frame.sp + 0x10);
            uint64_t v111 = u64(frame.sp + 0x18);
            u64(v107) = u64(frame.sp);
            u64(v107 + 8) = v109;
            u64(v107 + 0x10) = v110;
            u64(v107 + 0x18) = v111;
            if (v47 >= 0x19) {
                v112 = v45 + 1;
            } else {
                v112 = v45 + 1;
                int32_t v115 = v105 & 0xFFFF;
                if (v112 < 0x19) {
                    i16(v42) = v115;
                    int32_t v117 = (v115 + 1) & 0xFFFF;
                    i16(v42 + 2) = v117;
                    int32_t v120 = (v115 + 0x19) & 0xFFFF;
                    i16(v42 + 4) = v120;
                    i16(v42 + 6) = v120;
                    i16(v42 + 8) = v117;
                    i16(v42 + 0xA) = v120 + 1;
                    v42 += 0xC;
                }
            }
            v45 = v112;
            if (v45 >= 0x19) {
                v8 = v47;
                if (v47 < 0x19) break;
                call(f_0034DB70, 0x1DF754, 0x48E3D0, kKeep, 0x4931F0, 0xD80);
                return ret(call(f_0034F888, 0x1DF75C));
            }
        }
    }
}
DECOMP_PORT(001DF480, 0)
