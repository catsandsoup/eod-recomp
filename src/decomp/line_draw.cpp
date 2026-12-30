// Lines and circles drawn on the ground, for arenas and events.
// Files: efx_line.tex.
// State: 0x3DC140, 0x4AEFD0, 0x3DC144, 0x4AEFD8, 0x4AEFD4, 0x4AEFC0.
// Called by: soccer, arena, king_of_the_ring, capture_the_flag, dares, effects.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_00327610(void), f_00327868(void), f_00331E48(void), f_0034DFE0(void), f_0034E4D8(void), f_0034E518(void);
void f_0034F710(void), f_0034F760(void), f_0034F888(void), f_0034F8D0(void), f_00351320(void), f_00355290(void), f_0035DF10(void);
void f_00361708(void), f_00361BC8(void);
}

using namespace decomp_lang;

// LineTextureLoad
static void decomp_00327588(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_00355290, 0x3275A0, 0x423798 /* "efx_line.tex" */, 0);
    i32(0x3DC140) = v6;
    int32_t v11 = call(f_00327868, 0x3275B0, v6);
    if (v11 != 0) return ret(v11);
    return tail(frame, f_00331E48, 0x4237A8 /* "drawline: Couldn't get the line texture" */);
}
DECOMP_PORT(00327588, kDiffNoResult)

// LineTextureFree
static void decomp_003275D0(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_00327868, 0x3275E8, i32(0x3DC140));
    if (v6 == 0) return ret(v6);
    return tail(frame, f_00351320, i32(0x3DC140));
}
DECOMP_PORT(003275D0, kDiffNoResult)

// LineDrawTwoColours
static void decomp_00327610(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v2 = 0x3E0000;
    if (i32(0x3DC144) != 0) {
        int32_t v21 = i32(0x4AEFD8);
        if (v21 != 0) {
            Num r23 = f32(self);
            Num r24 = f32(self + 8);
            Num r25 = f32(b);
            Num r26 = f32(b + 8);
            Num r27 = r25 - r23;
            Num r31 = r26 - r24;
            f32(frame.sp) = r23;
            f32(frame.sp + 4) = r24;
            Num r34 = sqrt(r27 * r27 + r31 * r31);
            f32(frame.sp + 0x10) = r25;
            f32(frame.sp + 0x14) = r26;
            f32(frame.sp + 0x60) = r27;
            f32(frame.sp + 0x64) = r31;
            if (0.1f <= r34) {
                Num r36 = -r31;
                Num r43 = rsqrt(1.0f, r36 * r36 + r27 * r27);
                v2 = i32(0x4AEFD4);
                Num r44 = r27 * r43;
                Num r47 = r36 * r43;
                int32_t v48 = i32(0x4AEFD0);
                Num r49 = r44 * 0.5f;
                f32(frame.sp + 0x64) = r44;
                Num r50 = r47 * 0.5f;
                f32(frame.sp + 0x60) = r47;
                Num r51 = r44 * -0.5f;
                Num r53 = r47 * -0.5f;
                f32(frame.sp + 0x54) = r26 + r49;
                f32(frame.sp + 0x50) = r25 + r50;
                f32(frame.sp + 0x30) = r23 + r50;
                f32(frame.sp + 0x40) = r25 + r53;
                f32(frame.sp + 0x44) = r26 + r51;
                f32(frame.sp + 0x34) = r24 + r49;
                f32(frame.sp + 0x20) = r23 + r53;
                f32(frame.sp + 0x24) = r24 + r51;
                if (v48 == v2) {
                    call(f_00361BC8, 0x327754);
                    v2 = call(f_0035DF10, 0x32775C, i32(0x4AEFD4));
                    i32(0x4AEFD0) = 0;
                    v21 = v2;
                    i32(0x4AEFD8) = v2;
                }
                if (v21 != 0) {
                    call(f_00361708, 0x327790, c, 0, Num(f32(frame.sp + 0x20)), Num(f32(self + 4)), Num(f32(frame.sp + 0x24)), Num(0.0f), Num(0.0f));
                    call(f_00361708, 0x3277B0, c, 0, Num(f32(frame.sp + 0x30)), Num(f32(self + 4)), Num(f32(frame.sp + 0x34)), Num(0.0f), Num(1.0f));
                    call(f_00361708, 0x3277D0, c, 1, Num(f32(frame.sp + 0x40)), Num(f32(b + 4)), Num(f32(frame.sp + 0x44)), r34, Num(0.0f));
                    v2 = call(f_00361708, 0x3277F0, c, 1, Num(f32(frame.sp + 0x50)), Num(f32(b + 4)), Num(f32(frame.sp + 0x54)), r34, Num(1.0f));
                    i32(0x4AEFD0) = i32(0x4AEFD0) + 4;
                }
            }
        }
    }
    return ret(v2);
}
DECOMP_PORT(00327610, kDiffNoResult)

// LineDraw
static void decomp_00327828(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00327610, self, b, -1);
}
DECOMP_PORT(00327828, kDiffNoResult)

// LineDrawStaticInit
static void decomp_00327838(void) {
    Frame frame(0x10);
    call(f_00119290, 0x32784C, 0x4AEFC8);
    i32(0x4AEFC0) = (int32_t)0xFFFF0000u;
    return ret((int32_t)0xFFFF0000u);
}
DECOMP_PORT(00327838, 0)

// TextureIsReal
static void decomp_00327868(void) {
    const int32_t self = arg(0);
    return ret((uint32_t)1 < (uint32_t)(self + 2));
}
DECOMP_PORT(00327868, 0)

// LinesEnd
static void decomp_00327878(void) {
    Frame frame(0x20);
    int32_t v7 = 0x4B0000;
    if (i32(0x3DC144) != 0) {
        if (i32(v7 - 0x1028) != 0) call(f_00361BC8, 0x3278A8);
        call(f_0034F888, 0x3278B0);
        call(f_0034E518, 0x3278B8);
        v7 = call(f_0034F710, 0x3278C0);
        i32(0x3DC144) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(00327878, 0)

// LinesBegin
static void decomp_003278D8(void) {
    Frame frame(0x40);
    int32_t v8 = call(f_00327868, 0x3278F8, i32(0x3DC140));
    if (v8 != 0) {
        call(f_0034F760, 0x327908);
        call(f_0034E4D8, 0x32791C, Num(1.1f));
        call(f_0034DFE0, 0x327924, 8);
        call(f_0034F8D0, 0x32792C, i32(0x3DC140));
        i32(0x3DC144) = 1;
        i32(0x4AEFD4) = 0x20;
        v8 = call(f_0035DF10, 0x327948, 0x20);
        i32(0x4AEFD8) = v8;
        i32(0x4AEFD0) = 0;
    }
    return ret(v8);
}
DECOMP_PORT(003278D8, kDiffNoResult)
