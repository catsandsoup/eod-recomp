// Shapes drawn for the makers of the game: spheres and arrows.
// Files: sfsquare.tex.
// State: 0x3DC1C0, 0x3DC1C4, 0x3DC1C8, 0x3DC1CC, 0x4AF1A8.
// Called by: effects.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_00120C80(void), f_00125388(void), f_0012D760(void), f_0012DA58(void), f_00135FC8(void), f_0013A2B0(void);
void f_0013BBD8(void), f_00212600(void), f_00212778(void), f_00330AA0(void), f_00331860(void), f_00331EE8(void), f_00331F48(void);
void f_00331FD0(void), f_00335768(void), f_00335D20(void), f_00336370(void), f_003369C8(void), f_003370A8(void), f_00337148(void);
void f_003378E0(void), f_0033A610(void), f_0033C138(void), f_0033C2C0(void), f_0033CA30(void), f_0033CEF8(void), f_0034F010(void);
void f_0034F018(void), f_0034F110(void), f_0034F188(void), f_0034F888(void), f_0034F8D0(void), f_00351320(void), f_00355290(void);
void f_0039C890(void), f_003B1BD0(void);
}

using namespace decomp_lang;

// StartLineBegin
static void decomp_0032E220(void) {
    Frame frame(0x1B0);
    int32_t v128;
    int32_t v129;
    Num r131;
    Num r134;
    Num r135;
    int32_t v138;
    Num r139;
    Num r141;
    Num r142;
    int32_t v15;
    int32_t v19;
    int32_t v22;
    int32_t v151;
    int32_t i;
    int32_t v153;
    Num r156;
    Num r157;
    int32_t v160;
    Num r162;
    Num r163;
    Num r164;
    Num r170;
    Num r171;
    Num r180;
    Num r183;
    int32_t v184;
    int32_t v57;
    Num r58;
    int32_t v62;
    int32_t v200;
    Num r77;
    Num r82;
    int32_t v84;
    int32_t v85;
    Num r86;
    Num r91;
    Num r96;
    Num r100;
    Num r101;
    int32_t v104;
    Num r109;
    Num r112;
    Num r116;
    int32_t v122;
    v15 = call(f_00120C80, 0x32E25C);
    v19 = call(f_00125388, 0x32E264, v15);
    v22 = i32(v19 + 8);
    if (v22 != 0x42119 && ((v22 & 0x100) != 0 || v22 == 0x4214 || v22 == 0x9002223)) {
        i32(0x3DC1C4) = call(f_00355290, 0x32E2BC, 0x4240C8 /* "sfsquare.tex" */, 0);
        call(f_0013A2B0, 0x32E2D8, frame.sp, 0, 4);
        i32(frame.sp + 0x74) = 0;
        v57 = i32(i32(frame.sp + 0x2C) + 0x20);
        r58 = f32(v57 + 0x28);
        i32(frame.sp + 0x70) = v57;
        i32(frame.sp + 0x78) = 0;
        v62 = to_int(r58 * 0.6666667f) | 1;
        i32(0x3DC1C0) = call(f_0034F188, 0x32E32C, v62 * 6);
        r77 = call_f(f_0039C890, 0x32E340, Num(0.33333334f));
        r82 = f32(frame.sp + 0x74);
        v84 = i32(frame.sp + 0x70);
        f32(0x3DC1C8) = r77 * 1.442695f;
        v85 = i32(v84 + 0x14);
        r86 = f32(v84);
        f32(frame.sp + 0x80) = r86 + (f32(v85) - r86) * r82;
        r91 = f32(v84 + 4);
        f32(frame.sp + 0x84) = r91 + (f32(v85 + 4) - r91) * r82;
        r96 = f32(v84 + 8);
        r100 = r96 + (f32(v85 + 8) - r96) * r82;
        f32(frame.sp + 0x90) = r100;
        r101 = f32(v84 + 0xC);
        v104 = 0;
        r109 = r101 + (f32(v85 + 0xC) - r101) * r82;
        r112 = rsqrt(1.0f, r100 * r100 + r109 * r109);
        f32(frame.sp + 0x94) = r109 * r112;
        f32(frame.sp + 0x90) = r100 * r112;
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x90);
        r116 = f32(frame.sp + 0xA0);
        f32(frame.sp + 0xA0) = f32(frame.sp + 0xA4);
        f32(frame.sp + 0xA4) = -r116;
        call(f_00212778, 0x32E414, frame.sp + 0xB0);
        v122 = frame.sp;
        if (v62 > 0) {
            for (;;) {
                v128 = 0;
                v129 = v104 + 1;
                r131 = to_float(v104) * 1.5f - to_float(v62) * 1.5f * 0.5f;
                for (;;) {
                    r134 = f32(frame.sp + 0x94);
                    r135 = f32(frame.sp + 0x90);
                    v138 = (v104 + v128) & 1;
                    r139 = to_float(v128) * 1.5f;
                    r141 = f32(frame.sp + 0xA0);
                    r142 = f32(frame.sp + 0xA4);
                    f32(frame.sp + 0xC0) = f32(frame.sp + 0x80) + r135 * r139 + r141 * r131;
                    f32(frame.sp + 0xC4) = f32(frame.sp + 0x84) + r134 * r139 + r142 * r131;
                    if (v138 == 0) {
                        ++v128;
                    } else {
                        v151 = v128 + 1;
                        i = 0;
                        v153 = 0;
                        for (;;) {
                            r156 = 1.5f;
                            r157 = r134 * 1.5f;
                            for (;;) {
                                v160 = i & 2;
                                r162 = 0.0f;
                                r163 = f32(frame.sp + 0xC4) + r157;
                                r164 = f32(frame.sp + 0xC0) + r135 * r156;
                                f32(frame.sp + 0xD4) = r163;
                                f32(frame.sp + 0xD0) = r164;
                                if (v160 == 0) r162 = 1.5f;
                                i32(frame.sp + 0xE4) = 0;
                                r170 = r163 + r142 * r162;
                                r171 = r164 + r141 * r162;
                                f32(frame.sp + 0xE8) = r170;
                                f32(frame.sp + 0xE0) = r171;
                                f32(frame.sp + 0xD0) = r171;
                                f32(frame.sp + 0xD4) = r170;
                                call(f_00212600, 0x32E548, frame.sp + 0xB0, frame.sp + 0xE0);
                                r180 = 0.0f;
                                if (v153 != 0) r180 = 1.0f;
                                r183 = 0.0f;
                                v184 = i < 2;
                                if (v160 != 0) r183 = 1.0f;
                                ++i;
                                call(f_0034F010, 0x32E5A0, i32(0x3DC1C0), (v138 != 0 ? 0xFFFFFF : 0) | (int32_t)0x80000000u, v184 ^ 1, Num(f32(frame.sp + 0xE0)), Num(f32(frame.sp + 0xE4)), Num(f32(frame.sp + 0xE8)), r180, r183);
                                r135 = f32(frame.sp + 0x90);
                                if (i >= 4) {
                                    v128 = v151;
                                    goto L32E5BC;
                                }
                                r141 = f32(frame.sp + 0xA0);
                                r142 = f32(frame.sp + 0xA4);
                                r134 = f32(frame.sp + 0x94);
                                v153 = i & 1;
                                r156 = 0.0f;
                                if (v153 == 0) break;
                                r157 = r134 * r156;
                            }
                        }
                    }
L32E5BC:
                    if (v128 >= 3) {
                        v104 = v129;
                        v122 = frame.sp;
                        if (v129 < v62) break;
                        goto L32E5D4;
                    }
                }
            }
        }
L32E5D4:
        v200 = call(f_0013BBD8, 0x32E5DC, v122, 2);
    } else {
        v200 = 0x3E0000;
        i32(0x3DC1C0) = 0;
        i32(0x3DC1C4) = -2;
    }
    return ret(v200);
}
DECOMP_PORT(0032E220, kDiffNoResult)

// StartLineDraw
static void decomp_0032E638(void) {
    Frame frame(0x20);
    int32_t v5 = i32(0x3DC1C0);
    if (v5 == 0) return ret(v5);
    call(f_0034F8D0, 0x32E660, i32(0x3DC1C4));
    call(f_0034F018, 0x32E668, i32(0x3DC1C0));
    return tail(frame, f_0034F888);
}
DECOMP_PORT(0032E638, kDiffNoResult)

// DebugShapesStaticInit
static void decomp_0032E688(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x32E69C, 0x4AF198));
}
DECOMP_PORT(0032E688, 0)

// StartLineEnd
static void decomp_0032E6A8(void) {
    Frame frame(0x30);
    int32_t v8 = result();
    int32_t v5 = i32(0x3DC1C4);
    if (v5 != -2) {
        v8 = call(f_00351320, 0x32E6D0, v5);
        i32(0x3DC1C4) = -2;
    }
    int32_t v12 = i32(0x3DC1C0);
    if (v12 != 0) {
        v8 = call(f_0034F110, 0x32E6EC, v12);
        i32(0x3DC1C0) = 0;
    }
    return ret(v8);
}
DECOMP_PORT(0032E6A8, kDiffNoResult)

// PlatformBegin
static void decomp_0032E708(void) {
    Frame frame(0x90);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    i32(0x3DC1CC) = 0;
    call(f_003B1BD0, 0x32E734, 0x4240D8, i32(0x1F80000), i32(0x80000), d, e, f, g, h);
    call(f_00335D20, 0x32E73C);
    call(f_00336370, 0x32E744);
    call(f_00335768, 0x32E74C);
    call(f_00331860, 0x32E754);
    call(f_00330AA0, 0x32E75C);
    call(f_003378E0, 0x32E764);
    call(f_00331FD0, 0x32E76C);
    call(f_00331F48, 0x32E774);
    call(f_0012DA58, 0x32E77C);
    call(f_0033CA30, 0x32E784);
    call(f_00331EE8, 0x32E78C);
    call(f_00337148, 0x32E794);
    call(f_0012D760, 0x32E79C);
    call(f_0033C2C0, 0x32E7A4);
    call(f_0033C138, 0x32E7AC);
    call(f_003369C8, 0x32E7B4);
    call(f_003370A8, 0x32E7BC);
    call(f_0033A610, 0x32E7C4);
    call(f_0033CEF8, 0x32E7CC);
    i32(0x4AF1A8) = 1;
    call(f_00135FC8, 0x32E7E4, frame.sp, 0x80);
    return ret(1);
}
DECOMP_PORT(0032E708, kDiffNoResult)
