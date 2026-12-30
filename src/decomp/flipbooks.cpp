// Pictures shown one after the other, and sequences of effects over time.
// Names it looks up (settings, widgets, parts): name, t%d, color, alpha, red, green, blue, tex, size, offset, blend, FlipBookFrame, frame, default,
// start_t, FXSeqNodes, seq, resource, config.
// Memory it takes, bytes: "FlipBook" 48, "FXSequence" 12, "FlipBookElem" 8.
// State: 0x3DC048, 0x421A70, 0x421A78, 0x421A68, 0x421A80, 0x3DC054, 0x3DC050, 0x4AE948, 0x421A18, 0x421A10.
// Called by: smoke, fire, debris, fireworks, effects, particles.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/effects.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_001326F8(void), f_00134D60(void);
void f_00134DD0(void), f_00308580(void), f_00308878(void), f_00308D08(void), f_00308E10(void), f_003091D0(void), f_00309608(void);
void f_00309648(void), f_00309C90(void), f_0030A2C8(void), f_0030A558(void), f_00331DF0(void), f_00331E48(void), f_0034DB70(void);
void f_0034DFE0(void), f_0034F710(void), f_0034F760(void), f_0034F888(void), f_0034F8D0(void), f_0034FC68(void), f_00351320(void);
void f_00355290(void), f_003A3CC8(void), f_003A5FD0(void), f_003A7068(void), f_003A70E0(void), f_003A72D8(void), f_003A778C(void);
void f_003A7C70(void), f_003A7E80(void), f_003A9110(void);
}

using namespace decomp_lang;

// CarLightTextureRead
static void decomp_00308318(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r53;
    Num r73;
    Num r93;
    Num r113;
    int32_t v11 = i32(self + 0x1A0);
    int32_t v12 = (uint32_t)v11 < (uint32_t)8;
    if (v12 != 0) {
        i32(self + 0x1A0) = v11 + 1;
        int32_t v25 = 0;
        int32_t v27 = v11 * 0x34 + self;
        int32_t v31 = call_at(i32(i32(b) + 0x14), 0x308388, b, 0x421520 /* "name" */, self);
        call(f_003A778C, 0x308394, v27, v31);
        i32(v27 + 0x30) = 0;
        for (;;) {
            call(f_003A7068, 0x3083A8, frame.sp, 0x421528 /* "t%d" */, v25);
            call_at(i32(i32(b) + 0x28), 0x3083C4, b, frame.sp, Num(-1.0f));
            v12 = result();
            r53 = result_f();
            if (!(0.0f <= r53)) break;
            int32_t v56 = i32(v27 + 0x30);
            f32(v27 + v56 * 4 + 0x10) = r53;
            i32(v27 + 0x30) = v56 + 1;
            call(f_003A7068, 0x3083F8, frame.sp, 0x421528 /* "t%d" */, v25 + 1);
            call_at(i32(i32(b) + 0x28), 0x308414, b, frame.sp, Num(-1.0f));
            v12 = result();
            r73 = result_f();
            if (!(0.0f <= r73)) break;
            int32_t v76 = i32(v27 + 0x30);
            f32(v27 + v76 * 4 + 0x10) = r73;
            i32(v27 + 0x30) = v76 + 1;
            call(f_003A7068, 0x308448, frame.sp, 0x421528 /* "t%d" */, v25 + 2);
            call_at(i32(i32(b) + 0x28), 0x308464, b, frame.sp, Num(-1.0f));
            v12 = result();
            r93 = result_f();
            if (!(0.0f <= r93)) break;
            int32_t v96 = i32(v27 + 0x30);
            f32(v27 + v96 * 4 + 0x10) = r93;
            i32(v27 + 0x30) = v96 + 1;
            call(f_003A7068, 0x308498, frame.sp, 0x421528 /* "t%d" */, v25 + 3);
            call_at(i32(i32(b) + 0x28), 0x3084B4, b, frame.sp, Num(-1.0f));
            v12 = result();
            r113 = result_f();
            v25 += 4;
            if (!(0.0f <= r113)) break;
            int32_t v115 = i32(v27 + 0x30);
            v12 = v115 + 1;
            f32(v27 + v115 * 4 + 0x10) = r113;
            i32(v27 + 0x30) = v12;
            if ((uint32_t)v25 >= (uint32_t)8) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00308318, 0)

// FlipbooksStaticInit
static void decomp_00308508(void) {
    Frame frame(0x10);
    call(f_00119290, 0x30851C, 0x4AE950);
    i32(0x4AE948) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(00308508, 0)

// FlipbooksUnusedNothing1
static void decomp_00308538(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00308538, 0)

// FlipbooksUnusedNothing2
static void decomp_00308540(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00308540, 0)

// FlipbooksUnusedNothing3
static void decomp_00308548(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00308548, 0)

// LightsNothing1
static void decomp_00308550(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00308550, 0)

// LightsZero
static void decomp_00308558(void) {
    return ret(0);
}
DECOMP_PORT(00308558, 0)

// LightsNothing2
static void decomp_00308560(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00308560, kDiffNoResult)

// LightsNothing3
static void decomp_00308568(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00308568, kDiffNoResult)

// LightsNothing4
static void decomp_00308570(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00308570, kDiffNoResult)

// LightsNothing5
static void decomp_00308578(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00308578, kDiffNoResult)

// LightQuadCorners
static void decomp_00308580(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t v30 = call(f_0034FC68, 0x3085D8);
    Num r33 = -x0;
    Num r35 = f32(self + 8);
    Num r37 = f32(self);
    Num r38 = x0 + x0;
    Num r39 = f32(v30) * r33;
    Num r40 = f32(self + 4);
    f32(frame.sp + 0x80) = r39;
    Num r43 = f32(v30 + 4) * r33;
    f32(frame.sp + 0x84) = r43;
    Num r45 = f32(v30 + 8) * r33;
    f32(frame.sp + 0x88) = r45;
    Num r48 = r39 + f32(v30 + 0xC) * x0;
    f32(frame.sp + 0x80) = r48;
    Num r53 = r43 + f32(v30 + 0x10) * x0;
    f32(frame.sp + 0x84) = r53;
    Num r56 = f32(v30 + 0x14);
    f32(frame.sp + 4) = r40 + r53;
    f32(frame.sp + 0x44) = r40 - r53;
    f32(frame.sp) = r37 + r48;
    f32(frame.sp + 0x40) = r37 - r48;
    Num r58 = r45 + r56 * x0;
    f32(frame.sp + 0x88) = r58;
    f32(frame.sp + 8) = r35 + r58;
    f32(frame.sp + 0x48) = r35 - r58;
    Num r63 = r48 + f32(v30) * r38;
    f32(frame.sp + 0x80) = r63;
    Num r68 = r53 + f32(v30 + 4) * r38;
    f32(frame.sp + 0x84) = r68;
    Num r71 = f32(v30 + 8);
    f32(frame.sp + 0x20) = r37 + r63;
    f32(frame.sp + 0x24) = r40 + r68;
    f32(frame.sp + 0x60) = r37 - r63;
    f32(frame.sp + 0x64) = r40 - r68;
    Num r73 = r58 + r71 * r38;
    f32(frame.sp + 0x88) = r73;
    f32(frame.sp + 0x68) = r35 - r73;
    f32(frame.sp + 0x28) = r35 + r73;
    f32(frame.sp + 0xBC) = x3;
    f32(frame.sp + 0xC0) = x2;
    f32(frame.sp + 0xC8) = x1;
    f32(frame.sp + 0xCC) = x4;
    f32(frame.sp + 0xB0) = x1;
    f32(frame.sp + 0xB4) = x3;
    f32(frame.sp + 0xB8) = x2;
    f32(frame.sp + 0xC4) = x4;
    u64(frame.sp + 0x90) = u64(frame.sp + 0xB0);
    u64(frame.sp + 0x98) = u64(frame.sp + 0xB8);
    u64(frame.sp + 0xA0) = u64(frame.sp + 0xC0);
    u64(frame.sp + 0xA8) = u64(frame.sp + 0xC8);
    i32(frame.sp + 0x10) = b;
    f32(frame.sp + 0x18) = f32(frame.sp + 0x90);
    f32(frame.sp + 0x1C) = f32(frame.sp + 0x94);
    f32(frame.sp + 0x38) = f32(frame.sp + 0x98);
    f32(frame.sp + 0x3C) = f32(frame.sp + 0x9C);
    f32(frame.sp + 0x58) = f32(frame.sp + 0xA0);
    f32(frame.sp + 0x5C) = f32(frame.sp + 0xA4);
    i32(frame.sp + 0x70) = b;
    f32(frame.sp + 0x78) = f32(frame.sp + 0xA8);
    f32(frame.sp + 0x7C) = f32(frame.sp + 0xAC);
    i32(frame.sp + 0x30) = b;
    i32(frame.sp + 0x50) = b;
    call(f_0034F760, 0x30878C);
    call(f_0034DFE0, 0x308794, 8);
    call(f_0034F8D0, 0x30879C, c);
    int32_t v102 = i32(0x421A18);
    u64(frame.sp + 0xD0) = u64(0x421A10);
    i32(frame.sp + 0xD8) = v102;
    call(f_0034DB70, 0x3087D4, frame.sp, kKeep, frame.sp + 0xD0, 6);
    call(f_0034F888, 0x3087DC);
    return ret(call(f_0034F710, 0x3087E4));
}
DECOMP_PORT(00308580, kDiffNoResult)

// FlipBookPrintFrame
static void decomp_00308818(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    uint64_t v11 = call_wide(f_003A3CC8, 0x308840, Num(f32(self)));
    uint64_t v16 = call_wide(f_003A3CC8, 0x30884C, Num(f32(self + 0x1C)));
    return tail(frame, f_00331E48, 0x421A88 /* "dump_frame: %5.2fs: texid %5d rad %4.1f" */, v11, i32(self + 0x18), v16);
}
DECOMP_PORT(00308818, 0)

// FlipBookFrameRead
static void decomp_00308878(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v257;
    int32_t v265;
    int32_t v139;
    int32_t v142;
    int32_t v271;
    uint64_t v274;
    uint64_t v275;
    uint64_t v276;
    int32_t v281;
    int32_t v164;
    int32_t v292;
    int32_t v167;
    int32_t v296;
    int32_t v299;
    int32_t v303;
    int32_t v306;
    int32_t v310;
    int32_t v189;
    Num r63;
    int32_t v192;
    int32_t v67;
    int32_t v68;
    int32_t v73;
    int32_t v212;
    int32_t v96;
    int32_t v100;
    int32_t v114;
    Num r242;
    int32_t v243;
    int32_t v117;
    int32_t v246;
    f32(self) = call_f_at(i32(i32(b) + 0x28), 0x3088BC, b, 0x421AB0, c, Num(f32(c)));
    f32(self + 4) = call_f_at(i32(i32(b) + 0x28), 0x3088DC, b, 0x421AB8, Num(f32(c + 4)));
    f32(self + 8) = call_f_at(i32(i32(b) + 0x28), 0x3088FC, b, 0x421AC0, Num(f32(c + 8)));
    f32(self + 0xC) = call_f_at(i32(i32(b) + 0x28), 0x30891C, b, 0x421AC8, Num(f32(c + 0xC)));
    r63 = call_f_at(i32(i32(b) + 0x28), 0x30893C, b, 0x421AD0, Num(f32(c + 0x10)));
    v67 = i32(c + 0x14);
    v68 = i32(i32(b) + 0x18);
    f32(self + 0x10) = r63;
    v73 = call_at(v68, 0x308964, b, 0x421A50 /* "color" */, 0x421A30);
    if (i8(v73) != 0x30) {
        i32(frame.sp + 0x40) = v67;
    } else {
        if (call(f_003A9110, 0x308980, i8(v73 + 1)) == 0x78) {
            call(f_003A70E0, 0x3089A0, v73 + 2, 0x421A38, frame.sp + 0x40);
            v96 = i32(b);
            goto L3089AC;
        }
        i32(frame.sp + 0x40) = v67;
    }
    v96 = i32(b);
L3089AC:
    v100 = i32(v96 + 0xC);
    i32(self + 0x14) = i32(frame.sp + 0x40);
    if (call_at(v100, 0x3089CC, b, 0x421AD8 /* "alpha" */) != 0) {
        v114 = i32(i32(b) + 0x1C);
        i32(self + 0x14) = i32(self + 0x14) & 0xFFFFFF;
        v117 = call_at(v114, 0x3089F8, b, 0x421AD8 /* "alpha" */);
        i32(self + 0x14) = i32(self + 0x14) | (v117 << 0x18);
    }
    if (call_at(i32(i32(b) + 0xC), 0x308A24, b, 0x421AE0 /* "red" */) != 0) {
        v139 = i32(i32(b) + 0x1C);
        i32(self + 0x14) = i32(self + 0x14) & (int32_t)0xFF00FFFFu;
        v142 = call_at(v139, 0x308A50, b, 0x421AE0 /* "red" */);
        i32(self + 0x14) = i32(self + 0x14) | (v142 << 0x10);
    }
    if (call_at(i32(i32(b) + 0xC), 0x308A7C, b, 0x421AE8 /* "green" */) != 0) {
        v164 = i32(i32(b) + 0x1C);
        i32(self + 0x14) = i32(self + 0x14) & -65281;
        v167 = call_at(v164, 0x308AA8, b, 0x421AE8 /* "green" */);
        i32(self + 0x14) = i32(self + 0x14) | (v167 * 0x100);
    }
    if (call_at(i32(i32(b) + 0xC), 0x308AD4, b, 0x421AF0 /* "blue" */) != 0) {
        v189 = i32(i32(b) + 0x1C);
        i32(self + 0x14) = i32(self + 0x14) & -256;
        v192 = call_at(v189, 0x308B00, b, 0x421AF0 /* "blue" */);
        i32(self + 0x14) = i32(self + 0x14) | v192;
    }
    if (call_at(i32(i32(b) + 0xC), 0x308B28, b, 0x421A58 /* "tex" */) == 0) {
        i32(self + 0x18) = i32(c + 0x18);
    } else {
        v212 = call_at(i32(i32(b) + 0x14), 0x308B40, b, 0x421A58 /* "tex" */);
        i32(self + 0x18) = call(f_00355290, 0x308B4C, v212, 0);
    }
    if (call_at(i32(i32(b) + 0xC), 0x308B78, b, 0x421AF8 /* "size" */) == 0) {
        r242 = f32(c + 0x1C);
    } else {
        r242 = call_f_at(i32(i32(b) + 0x24), 0x308B90, b, 0x421AF8 /* "size" */) * 0.3536068f;
    }
    f32(self + 0x1C) = r242;
    v243 = i32(b);
    v246 = i32(c + 0x28);
    u64(frame.sp + 0x10) = u64(c + 0x20);
    i32(frame.sp + 0x18) = v246;
    call_at(i32(v243 + 0x38), 0x308BE4, frame.sp, b, 0x421B00 /* "offset" */, frame.sp + 0x10);
    v257 = i32(frame.sp + 8);
    u64(self + 0x20) = u64(frame.sp);
    i32(self + 0x28) = v257;
    v265 = i32(c + 0x2C);
    if (call_at(i32(i32(b) + 0xC), 0x308C1C, b, 0x421A40 /* "blend" */) != 0) {
        v271 = i32(b);
        v274 = u64(0x421A70);
        v275 = u64(0x421A78);
        u64(frame.sp + 0x20) = u64(0x421A68);
        u64(frame.sp + 0x28) = v274;
        u64(frame.sp + 0x30) = v275;
        v276 = u64(0x421A80);
        u64(frame.sp + 0x38) = v276;
        v265 = 0;
        v281 = call_at(i32(v271 + 0x14), 0x308C80, b, 0x421A40 /* "blend" */, v276, v274);
        if (call(f_003A7E80, 0x308C90, v281, i32(frame.sp + 0x24)) != 0) v265 = i32(frame.sp + 0x20);
        v292 = call(f_003A7E80, 0x308CA4, v281, i32(frame.sp + 0x2C));
        v296 = i32(frame.sp + 0x28);
        if (v292 != 0) v265 |= v296;
        v299 = call(f_003A7E80, 0x308CBC, v281, i32(frame.sp + 0x34));
        v303 = i32(frame.sp + 0x30);
        if (v299 != 0) v265 |= v303;
        v306 = call(f_003A7E80, 0x308CD4, v281, i32(frame.sp + 0x3C));
        v310 = i32(frame.sp + 0x38);
        if (v306 != 0) v265 |= v310;
    }
    i32(self + 0x2C) = v265;
    return ret(1);
}
DECOMP_PORT(00308878, 0)

// ColourToFloats
static void decomp_00308D08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r7 = to_float((int32_t)((uint32_t)self >> 0x10) & 0xFF);
    Num r17 = to_float((int32_t)((uint32_t)self >> 8) & 0xFF);
    Num r23 = to_float((int32_t)((uint32_t)self >> 0x18));
    Num r29 = to_float(self & 0xFF);
    return ret((to_int(r23 + (to_float((int32_t)((uint32_t)b >> 0x18)) - r23) * x0) << 0x18) | (to_int(r29 + (to_float(b & 0xFF) - r29) * x0) & 0xFF) | (((to_int(r17 + (to_float((int32_t)((uint32_t)b >> 8) & 0xFF) - r17) * x0) & 0xFF) * 0x100) | ((to_int(r7 + (to_float((int32_t)((uint32_t)b >> 0x10) & 0xFF) - r7) * x0) & 0xFF) << 0x10)));
}
DECOMP_PORT(00308D08, 0)

// FlipBookRead
static void decomp_00308E10(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t j;
    int32_t v134;
    int32_t v135;
    int32_t v8;
    int32_t v141;
    int32_t v18;
    int32_t v149;
    int32_t v23;
    int32_t v24;
    int32_t v25;
    int32_t i;
    int32_t v32;
    int32_t v35;
    int32_t v169;
    int32_t v174;
    int32_t v175;
    int32_t k;
    int32_t v178;
    int32_t v179;
    int32_t v180;
    int32_t v61;
    int32_t v69;
    int32_t v82;
    int32_t v114;
    int32_t v118;
    int32_t v120;
    int32_t v123;
    v8 = flipbooks::first();
    if (v8 != 0) {
        v18 = self;
        for (;;) {
            v23 = v8;
            if (call(f_003A72D8, 0x308E60, v18, v8) == 0) {
                if (v23 == 0) goto L308E80;
                v24 = i32(v23 + 0x28);
                goto L30917C;
            }
            v8 = i32(v8 + 0x20);
            v18 = self;
            if (v8 == 0) break;
        }
    }
    v23 = 0;
L308E80:
    v25 = 0;
    if (call(f_001326F8, 0x308E8C, self) != 0) {
        i = 0;
        v32 = call(f_00134DD0, 0x308EA0, self);
        v35 = 0;
        call(f_003A5FD0, 0x308EB8, frame.sp, 0, 0x30);
        f32(frame.sp + 8) = 1.0f;
        f32(frame.sp) = 0.1f;
        f32(frame.sp + 0x1C) = 0.7072136f;
        i32(frame.sp + 0x18) = -1;
        i32(frame.sp + 0x2C) = 0xA;
        i32(frame.sp + 0x14) = -1;
        f32(frame.sp + 0x10) = 1.0f;
        for (;;) {
            v61 = call_at(i32(i32(v32) + 0xC), 0x308F1C, v32, i + v35);
            if (v61 == 0) {
                if (b != 0) call(f_00308878, 0x308FA4, frame.sp, b, frame.sp);
                if (i != 0) {
                    v25 = 1;
                    v23 = call(f_0012E870, 0x308FBC, 0x30, 0x421B08 /* "FlipBook" */);
                    v114 = call(f_0012E7D0, 0x308FD8, i * 0x30, 0x421B18 /* "FlipBookFrame" */);
                    v118 = i - 1;
                    if (i != 0) {
                        v120 = ~v118 & 3;
                        if (v120 != 0) {
                            v123 = v25 < v120;
                            if (v120 < 3) v118 = (v123 == 0 ? i - 2 : v118) - 1;
                            --v118;
                            if (v118 == -1) {
                                i32(v23 + 0x24) = v114;
                                goto L309038;
                            }
                        }
                        for (;;) {
                            v118 -= 4;
                            if (v118 == -1) break;
                        }
                    }
                    i32(v23 + 0x24) = v114;
L309038:
                    i32(v23 + 0x2C) = i;
                    i32(v23 + 0x28) = 0;
                    if (b == 0) {
                        call(f_003A7C70, 0x30905C, v23, self, 0x20);
                    } else {
                        i8(v23) = 0;
                    }
                    j = 0;
                    v134 = 0;
                    v135 = 0;
                    for (;;) {
                        v141 = call_at(i32(i32(v32) + 0xC), 0x309084, v32, j);
                        if (v141 == 0) break;
                        v149 = call_at(i32(i32(v141) + 8), 0x3090A0, v141);
                        if (call(f_003A72D8, 0x3090AC, v149, 0x421A20 /* "frame" */) != 0) {
                            v135 += 0x30;
                        } else {
                            v25 = call(f_00308878, 0x3090CC, i32(v23 + 0x24) + v134 - v135, v141, frame.sp) == 0 ? 0 : v25;
                        }
                        v134 += 0x30;
                        ++j;
                        if (v25 == 0) break;
                    }
                }
                call(f_00134D60, 0x3090E4, v32);
                if (v25 == 0) break;
                v169 = v23;
                if (v23 == 0) return ret(v169);
                v24 = i32(v23 + 0x28);
                goto L30917C;
            }
            v69 = call_at(i32(i32(v61) + 8), 0x308F38, v61);
            if (call(f_003A72D8, 0x308F48, v69, 0x421A20 /* "frame" */) != 0) {
                v82 = call_at(i32(i32(v61) + 8), 0x308F64, v61);
                if (call(f_003A72D8, 0x308F70, v82, 0x421A28 /* "default" */) != 0) {
                    ++v35;
                } else {
                    call(f_00308878, 0x308F88, frame.sp, v61, frame.sp);
                    ++v35;
                }
            } else {
                ++i;
            }
        }
    }
    if (v23 == 0) {
        v169 = 0;
        return ret(v169);
    }
    v174 = i32(v23 + 0x24);
    if (v174 != 0) {
        v175 = i32(v23 + 0x2C);
        k = 0;
        if (v175 > 0) {
            v178 = 0;
            for (;;) {
                v179 = v174 + v178;
                v180 = i32(v179 + 0x18);
                ++k;
                if ((uint32_t)(v180 + 2) >= (uint32_t)2) {
                    call(f_00351320, 0x309138, v180);
                    i32(v179 + 0x18) = -2;
                    v174 = i32(v23 + 0x24);
                    v175 = i32(v23 + 0x2C);
                }
                v178 += 0x30;
                if (k >= v175) break;
            }
        }
        if (v174 == 0) {
            i32(v23 + 0x24) = 0;
        } else {
            call(f_0012DC38, 0x309160, v174);
            i32(v23 + 0x24) = 0;
        }
    }
    call(f_0012DC30, 0x30916C, v23);
    v169 = 0;
    return ret(v169);
L30917C:
    i32(v23 + 0x28) = v24 + 1;
    if (v24 == 0) {
        i32(v23 + 0x20) = flipbooks::first();
        flipbooks::first() = v23;
    }
    v169 = v23;
    return ret(v169);
}
DECOMP_PORT(00308E10, 0)

// FlipBookDraw
static void decomp_003091D0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r133;
    Num r134;
    int32_t v139;
    Num r140;
    Num r144;
    int32_t v24;
    Num r25;
    int32_t i;
    int32_t v27;
    Num r28;
    int32_t v29;
    int32_t v30;
    int32_t v151;
    Num r154;
    int32_t v156;
    int32_t v37;
    int32_t v38;
    int32_t v170;
    Num r47;
    Num r48;
    int32_t v53;
    int32_t v55;
    Num r60;
    int32_t v190;
    Num r69;
    int32_t v78;
    int32_t v79;
    Num r80;
    Num r84;
    int32_t v85;
    Num r86;
    Num r90;
    int32_t v91;
    Num r92;
    Num r96;
    int32_t v97;
    Num r98;
    Num r102;
    int32_t v105;
    int32_t v112;
    int32_t v113;
    int32_t v114;
    Num r115;
    Num r119;
    int32_t v120;
    Num r122;
    Num r124;
    Num r125;
    call(f_003A5FD0, 0x309218, frame.sp, 0, 8);
    v24 = i32(self + 0x2C);
    r25 = 0.0f;
    i = 0;
    if (v24 > 0) {
        v27 = i32(self + 0x24);
        r28 = f32(v27);
        v29 = x0 < r28;
        v30 = v27;
        for (;;) {
            if (v29 != 0) {
                i32(frame.sp) = v27;
                break;
            }
            ++i;
            r25 += r28;
            if (i >= v24) break;
            v27 = i * 0x30 + v30;
            r28 = f32(v27);
            v29 = x0 < r25 + r28;
        }
    }
    v37 = i32(frame.sp);
    v38 = v37;
    if (v37 == 0) {
        v190 = 0;
    } else {
        r47 = -1.0f;
        r48 = (r25 - x0) / f32(v37);
        v53 = v37 == i32(self + 0x24) + v24 * 0x30 - 0x30 ? v37 : v37 + 0x30;
        v55 = i32(v53 + 0x2C);
        i32(frame.sp + 4) = v53;
        if (!(r48 < -1.0f)) {
            r47 = 1.0f;
            if (!(1.0f < r48)) {
                r60 = r48 * r48;
                if (!(0.0f < r48)) {
                    r69 = r60 * (r48 * -2.0f) - r48 * (r48 * 3.0f);
                    goto L309354;
                }
                r69 = r60 * (r48 * -2.0f) + r48 * (r48 * 3.0f);
                goto L309354;
            }
        }
        r69 = r47;
L309354:
        v78 = v55 & 1;
        v79 = i32(frame.sp + 4);
        if (v78 == 0) {
            r84 = f32(v38 + 4);
        } else {
            r80 = f32(v38 + 4);
            r84 = r80 + (f32(v79 + 4) - r80) * r69;
        }
        v85 = i32(frame.sp + 4);
        if (v78 == 0) {
            r90 = f32(v38 + 8);
        } else {
            r86 = f32(v38 + 8);
            r90 = r86 + (f32(v85 + 8) - r86) * r69;
        }
        v91 = i32(frame.sp + 4);
        if (v78 == 0) {
            r96 = f32(v38 + 0xC);
        } else {
            r92 = f32(v38 + 0xC);
            r96 = r92 + (f32(v91 + 0xC) - r92) * r69;
        }
        v97 = i32(frame.sp + 4);
        if (v78 == 0) {
            r102 = f32(v38 + 0x10);
        } else {
            r98 = f32(v38 + 0x10);
            r102 = r98 + (f32(v97 + 0x10) - r98) * r69;
        }
        v105 = i32(frame.sp + 4);
        if ((v55 & 2) == 0) {
            v112 = i32(v38 + 0x14);
        } else {
            v112 = call(f_00308D08, 0x309404, i32(v38 + 0x14), i32(v105 + 0x14), r69);
            v37 = i32(frame.sp);
        }
        v113 = v55 & 8;
        v114 = i32(frame.sp + 4);
        if (v113 == 0) {
            r119 = f32(v37 + 0x1C);
        } else {
            r115 = f32(v37 + 0x1C);
            r119 = r115 + (f32(v114 + 0x1C) - r115) * r69;
        }
        v120 = i32(frame.sp + 4);
        if (v113 == 0) {
            v139 = i32(v37 + 0x28);
            u64(frame.sp + 0x10) = u64(v37 + 0x20);
            i32(frame.sp + 0x18) = v139;
            v37 = i32(frame.sp);
        } else {
            r122 = f32(v37 + 0x28);
            r124 = f32(v37 + 0x20);
            r125 = f32(v37 + 0x24);
            r133 = (f32(v120 + 0x28) - r122) * r69;
            r134 = (f32(v120 + 0x24) - r125) * r69;
            f32(frame.sp + 0x10) = r124 + (f32(v120 + 0x20) - r124) * r69;
            f32(frame.sp + 0x18) = r122 + r133;
            f32(frame.sp + 0x14) = r125 + r134;
        }
        r140 = f32(b + 8);
        r144 = f32(b + 4);
        f32(frame.sp + 0x20) = f32(frame.sp + 0x10) + f32(b);
        f32(frame.sp + 0x24) = f32(frame.sp + 0x14) + r144;
        f32(frame.sp + 0x28) = f32(frame.sp + 0x18) + r140;
        if (((v55 >> 2) & 1) == 0) {
            call(f_00308580, 0x3095AC, frame.sp + 0x20, v112, i32(v37 + 0x18), r119, r84, r90, r96, r102);
            v190 = 1;
        } else {
            v151 = (int32_t)((uint32_t)v112 >> 0x18);
            r154 = to_float(v151);
            v156 = v112 & 0xFFFFFF;
            v170 = to_int(r154 + -r154 * r69) & 0xFF;
            call(f_00308580, 0x30955C, frame.sp + 0x20, v156 | (v170 << 0x18), i32(v37 + 0x18), r119, r84, r90, r96, r102);
            call(f_00308580, 0x309584, frame.sp + 0x20, v156 | ((v151 - v170) << 0x18), i32(i32(frame.sp + 4) + 0x18), r119, r84, r90, r96, r102);
            v190 = 1;
        }
    }
    return ret(v190);
}
DECOMP_PORT(003091D0, 0)

// FlipbooksStaticInit2
static void decomp_003095E8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x3095FC, 0x4AE958));
}
DECOMP_PORT(003095E8, 0)

// FlipBookLength
static void decomp_00309608(void) {
    int32_t v9 = result();
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x2C);
    Num r2 = 0.0f;
    int32_t i = 0;
    if (v1 > 0) {
        int32_t v4 = i32(self + 0x24);
        for (;;) {
            int32_t v8 = i * 0x30;
            ++i;
            v9 = v8 + v4;
            r2 += f32(v9);
            if (i >= v1) break;
        }
    }
    return ret(v9);
}
DECOMP_PORT(00309608, 0)

// FlipBookRelease
static void decomp_00309648(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x28) - 1;
    i32(self + 0x28) = v11;
    if (v11 == 0) {
        int32_t v13 = flipbooks::first();
        if (v13 != 0) {
            if (v13 != self) {
                int32_t v16 = flipbooks::first();
                for (;;) {
                    int32_t v17 = i32(v16 + 0x20);
                    int32_t v18 = v16 + 0x20;
                    if (v17 == 0) break;
                    if (v17 == self) {
                        i32(v16 + 0x20) = i32(self + 0x20);
                        break;
                    }
                    v16 = i32(v18);
                }
            } else {
                flipbooks::first() = i32(self + 0x20);
            }
        }
        v11 = self;
        if (v11 != 0) {
            int32_t v21 = i32(v11 + 0x24);
            if (v21 != 0) {
                int32_t v22 = i32(v11 + 0x2C);
                int32_t i = 0;
                if (v22 > 0) {
                    int32_t v25 = 0;
                    for (;;) {
                        int32_t v26 = v21 + v25;
                        int32_t v27 = i32(v26 + 0x18);
                        ++i;
                        if ((uint32_t)(v27 + 2) >= (uint32_t)2) {
                            call(f_00351320, 0x309708, v27);
                            i32(v26 + 0x18) = -2;
                            v21 = i32(self + 0x24);
                            v22 = i32(self + 0x2C);
                        }
                        v25 += 0x30;
                        if (i >= v22) break;
                    }
                }
                if (v21 == 0) {
                    i32(self + 0x24) = 0;
                } else {
                    call(f_0012DC38, 0x309730, v21);
                    i32(self + 0x24) = 0;
                }
            }
            v11 = call(f_0012DC30, 0x30973C, self);
        }
    }
    return ret(v11);
}
DECOMP_PORT(00309648, kDiffNoResult)

// FlipBookFrameInit
static void decomp_00309760(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x30977C, self, 0, 0x30);
    f32(self + 8) = 1.0f;
    i32(self + 0x14) = -1;
    f32(self) = 0.1f;
    f32(self + 0x1C) = 0.7072136f;
    i32(self + 0x18) = -1;
    i32(self + 0x2C) = 0xA;
    f32(self + 0x10) = 1.0f;
    return ret_f(0.7072136f, -1);
}
DECOMP_PORT(00309760, kDiffFloatRet)

// ByteBetween
static void decomp_003097D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r5 = to_float(self & 0xFF);
    Num r12 = bits(to_int(r5 + (to_float(b & 0xFF) - r5) * x0));
    return ret_f(r12, bits_of(r12) & 0xFF);
}
DECOMP_PORT(003097D8, kDiffFloatRet)

// FlipBookFind
static void decomp_00309818(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v5 = flipbooks::first();
    if (v5 != 0) {
        int32_t v9 = self;
        for (;;) {
            if (call(f_003A72D8, 0x309848, v9, v5) == 0) {
                v14 = v5;
                return ret(v14);
            }
            v5 = i32(v5 + 0x20);
            v9 = self;
            if (v5 == 0) break;
        }
    }
    v14 = 0;
    return ret(v14);
}
DECOMP_PORT(00309818, 0)

// FlipBookFree
static void decomp_00309878(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x28) - 1;
    i32(self + 0x28) = v11;
    if (v11 == 0) {
        int32_t v13 = flipbooks::first();
        if (v13 != 0) {
            if (v13 != self) {
                int32_t v16 = flipbooks::first();
                for (;;) {
                    int32_t v17 = i32(v16 + 0x20);
                    int32_t v18 = v16 + 0x20;
                    if (v17 == 0) break;
                    if (v17 == self) {
                        i32(v16 + 0x20) = i32(self + 0x20);
                        break;
                    }
                    v16 = i32(v18);
                }
            } else {
                flipbooks::first() = i32(self + 0x20);
            }
        }
        v11 = self;
        if (v11 != 0) {
            int32_t v21 = i32(v11 + 0x24);
            if (v21 != 0) {
                int32_t v22 = i32(v11 + 0x2C);
                int32_t i = 0;
                if (v22 > 0) {
                    int32_t v25 = 0;
                    for (;;) {
                        int32_t v26 = v21 + v25;
                        int32_t v27 = i32(v26 + 0x18);
                        ++i;
                        if ((uint32_t)(v27 + 2) >= (uint32_t)2) {
                            call(f_00351320, 0x309938, v27);
                            i32(v26 + 0x18) = -2;
                            v21 = i32(self + 0x24);
                            v22 = i32(self + 0x2C);
                        }
                        v25 += 0x30;
                        if (i >= v22) break;
                    }
                }
                if (v21 == 0) {
                    i32(self + 0x24) = 0;
                } else {
                    call(f_0012DC38, 0x309960, v21);
                    i32(self + 0x24) = 0;
                }
            }
            v11 = call(f_0012DC30, 0x30996C, self);
        }
    }
    return ret(v11);
}
DECOMP_PORT(00309878, 0)

// FlipBookHold
static void decomp_00309990(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(self + 0x28) + 1;
    i32(self + 0x28) = v3;
    if (v3 == 1) {
        v3 = flipbooks::first();
        i32(self + 0x20) = v3;
        flipbooks::first() = self;
    }
    return ret(v3);
}
DECOMP_PORT(00309990, 0)

// FlipBookNeedTextures
static void decomp_003099C0(void) {
    Frame frame(0x60);
    int32_t v28 = result();
    const int32_t self = arg(0);
    if (self != 0) {
        int32_t v10 = i32(self + 0x24);
        if (v10 != 0) {
            int32_t v11 = i32(self + 0x2C);
            int32_t i = 0;
            if (v11 > 0) {
                int32_t v14 = 0;
                for (;;) {
                    int32_t v15 = v10 + v14;
                    int32_t v16 = i32(v15 + 0x18);
                    ++i;
                    if ((uint32_t)(v16 + 2) >= (uint32_t)2) {
                        call(f_00351320, 0x309A28, v16);
                        i32(v15 + 0x18) = -2;
                        v10 = i32(self + 0x24);
                        v11 = i32(self + 0x2C);
                    }
                    v14 += 0x30;
                    if (i >= v11) break;
                }
            }
            if (v10 == 0) {
                i32(self + 0x24) = 0;
            } else {
                call(f_0012DC38, 0x309A50, v10);
                i32(self + 0x24) = 0;
            }
        }
        v28 = call(f_0012DC30, 0x309A5C, self);
    }
    return ret(v28);
}
DECOMP_PORT(003099C0, 0)

// FlipBookReadBlend
static void decomp_00309A80(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = b;
    if (call_at(i32(i32(self) + 0xC), 0x309AB4, self, 0x421A40 /* "blend" */) != 0) {
        int32_t v21 = i32(self);
        uint64_t v24 = u64(0x421A70);
        uint64_t v25 = u64(0x421A78);
        u64(frame.sp) = u64(0x421A68);
        u64(frame.sp + 8) = v24;
        u64(frame.sp + 0x10) = v25;
        u64(frame.sp + 0x18) = u64(0x421A80);
        v11 = 0;
        int32_t v31 = call_at(i32(v21 + 0x14), 0x309B18, self, 0x421A40 /* "blend" */, v25, 0x421A68);
        if (call(f_003A7E80, 0x309B28, v31, i32(frame.sp + 4)) != 0) v11 = i32(frame.sp);
        int32_t v42 = call(f_003A7E80, 0x309B3C, v31, i32(frame.sp + 0xC));
        int32_t v46 = i32(frame.sp + 8);
        if (v42 != 0) v11 |= v46;
        int32_t v49 = call(f_003A7E80, 0x309B54, v31, i32(frame.sp + 0x14));
        int32_t v53 = i32(frame.sp + 0x10);
        if (v49 != 0) v11 |= v53;
        int32_t v56 = call(f_003A7E80, 0x309B6C, v31, i32(frame.sp + 0x1C));
        int32_t v60 = i32(frame.sp + 0x18);
        if (v56 != 0) v11 |= v60;
    }
    return ret(v11);
}
DECOMP_PORT(00309A80, 0)

// FlipBookReadColour
static void decomp_00309B98(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    int32_t v36;
    int32_t v13 = call_at(i32(i32(self) + 0x18), 0x309BC0, self, kKeep, 0x421A30);
    if (i8(v13) != 0x30) {
        i32(frame.sp) = c;
    } else {
        if (call(f_003A9110, 0x309BDC, i8(v13 + 1)) == 0x78) {
            call(f_003A70E0, 0x309BFC, v13 + 2, 0x421A38, frame.sp);
            v36 = i32(frame.sp);
            return ret(v36);
        }
        i32(frame.sp) = c;
    }
    v36 = i32(frame.sp);
    return ret(v36);
}
DECOMP_PORT(00309B98, 0)

// NodeIsDefault
static void decomp_00309C20(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7 = call_at(i32(i32(self) + 8), 0x309C38, self);
    return ret(call(f_003A72D8, 0x309C48, v7, 0x421A28 /* "default" */) == 0);
}
DECOMP_PORT(00309C20, 0)

// NodeIsFrame
static void decomp_00309C58(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7 = call_at(i32(i32(self) + 8), 0x309C70, self);
    return ret(call(f_003A72D8, 0x309C80, v7, 0x421A20 /* "frame" */) == 0);
}
DECOMP_PORT(00309C58, 0)

// FlipBookElemRead
static void decomp_00309C90(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = 0;
    int32_t v22 = call_at(i32(i32(b) + 0x14), 0x309CDC, b, 0x421B50 /* "name" */);
    if (call(f_003A72D8, 0x309D04, i32(0x3DC054), v22) != 0) {
        call(f_00331DF0, 0x309D34, 0x421B58 /* "efx-seq: Don't recognize type %s" */, v22);
    } else {
        v10 = call_at(i32(0x3DC050), 0x309D1C, b);
    }
    if (v10 != 0) {
        Num r60 = call_f_at(i32(i32(b) + 0x24), 0x309D50, b, 0x421B80 /* "start_t" */);
        i32(frame.sp + 0x20) = 0;
        i32(frame.sp + 0x24) = 0;
        i32(frame.sp + 0x28) = 0;
        int32_t v65 = i32(b);
        u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
        i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
        f32(self) = r60;
        call_at(i32(v65 + 0x38), 0x309D98, frame.sp, b, 0x421B88 /* "offset" */, frame.sp + 0x10);
        int32_t v75 = i32(frame.sp + 8);
        u64(self + 4) = u64(frame.sp);
        i32(self + 0xC) = v75;
        i32(self + 0x10) = v10;
        Num r82 = call_f_at(i32(i32(v10) + 0x10), 0x309DC4, v10);
        f32(self + 0x14) = f32(self) + r82;
    }
    return ret(v10 != 0);
}
DECOMP_PORT(00309C90, 0)

// FlipBookSequenceRead
static void decomp_00309E00(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v7;
    int32_t v135;
    Num r136;
    int32_t k;
    int32_t v138;
    int32_t v142;
    int32_t v18;
    int32_t v20;
    int32_t v21;
    int32_t i;
    int32_t v32;
    int32_t v39;
    int32_t v61;
    int32_t v65;
    int32_t v67;
    int32_t v68;
    int32_t v70;
    int32_t j;
    int32_t v77;
    int32_t v79;
    int32_t v84;
    int32_t v92;
    int32_t v104;
    int32_t v112;
    int32_t v118;
    int32_t v120;
    int32_t v126;
    v7 = 0;
    v18 = 0;
    if (call(f_001326F8, 0x309E34, self) != 0) {
        v20 = 0;
        v21 = call(f_00134DD0, 0x309E48, self);
        i = 0;
        for (;;) {
            v32 = call_at(i32(i32(v21) + 0xC), 0x309E6C, v21, i);
            if (v32 == 0) {
                if (v20 != 0) {
                    v7 = call(f_0012E870, 0x309EB0, 0xC, 0x421B98 /* "FXSequence" */);
                    i32(v7 + 4) = v20;
                    v61 = call(f_0012E7D0, 0x309ED0, v20 * 0x18 + 0x10, 0x421BA8 /* "FXSeqNodes" */);
                    v65 = i32(v7 + 4);
                    i32(v61) = v65;
                    v67 = v61 + 0x10;
                    v68 = v65 - 1;
                    if (v65 != 0) {
                        v70 = ~v68 & 3;
                        if (v70 != 0) {
                            if (v70 < 3) {
                                if (v70 >= 2) {
                                    i32(v67 + 0x10) = 0;
                                } else {
                                    i32(v61 + 0x20) = 0;
                                    v67 = v61 + 0x28;
                                    v68 = v65 - 2;
                                    i32(v67 + 0x10) = 0;
                                }
                                --v68;
                                v67 += 0x18;
                            }
                            i32(v67 + 0x10) = 0;
                            --v68;
                            v67 += 0x18;
                            if (v68 == -1) goto L309F58;
                        }
                        for (;;) {
                            i32(v67 + 0x10) = 0;
                            v68 -= 4;
                            i32(v67 + 0x28) = 0;
                            i32(v67 + 0x40) = 0;
                            i32(v67 + 0x58) = 0;
                            v67 += 0x60;
                            if (v68 == -1) break;
                        }
                    }
L309F58:
                    i32(v7) = v61 + 0x10;
                    j = 0;
                    v77 = 0;
                    if (i > 0) {
                        v79 = i32(v21);
                        for (;;) {
                            v84 = call_at(i32(v79 + 0xC), 0x309F88, v21, v77);
                            v92 = call_at(i32(i32(v84) + 8), 0x309F9C, v84);
                            if (call(f_003A72D8, 0x309FA8, v92, 0x421B90 /* "seq" */) != 0) {
                                ++v77;
                            } else {
                                v104 = j * 0x18;
                                ++j;
                                ++v77;
                                if (call(f_00309C90, 0x309FCC, i32(v7) + v104, v84) == 0) {
                                    v112 = i32(v7);
                                    if (v112 != 0) {
                                        v118 = i32(v112 - 0x10) * 0x18 + v112;
                                        v120 = v118 - 0x18;
                                        if (v112 != v118) {
                                            for (;;) {
                                                call(f_0030A2C8, 0x30A05C, v120, 0);
                                                v112 = i32(v7);
                                                v126 = v112 != v120;
                                                v120 -= 0x18;
                                                if (v126 == 0) break;
                                            }
                                        }
                                        call(f_0012DC38, 0x30A070, v112 - 0x10);
                                    }
                                    call(f_0012DC30, 0x30A078, v7);
                                    v7 = 0;
                                    goto L30A07C;
                                }
                            }
                            if (v77 >= i) break;
                            v79 = i32(v21);
                        }
                    }
                    v135 = i32(v7 + 4);
                    r136 = 0.0f;
                    k = 0;
                    if (v135 > 0) {
                        v138 = i32(v7);
                        for (;;) {
                            v142 = k * 0x18;
                            ++k;
                            r136 = max(f32(v142 + v138 + 0x14), r136);
                            if (k >= v135) break;
                        }
                    }
                    f32(v7 + 8) = r136;
                }
L30A07C:
                call(f_00134D60, 0x30A084, v21);
                v18 = v7;
                break;
            }
            ++i;
            v39 = call_at(i32(i32(v32) + 8), 0x309E84, v32);
            v20 = call(f_003A72D8, 0x309E90, v39, 0x421B90 /* "seq" */) == 0 ? v20 + 1 : v20;
        }
    }
    return ret(v18);
}
DECOMP_PORT(00309E00, 0)

// FlipBookSequenceFree
static void decomp_0030A0B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self);
    if (v7 != 0) {
        int32_t v13 = i32(v7 - 0x10) * 0x18 + v7;
        int32_t v15 = v13 - 0x18;
        if (v7 != v13) {
            for (;;) {
                call(f_0030A2C8, 0x30A0FC, v15, 0);
                v7 = i32(self);
                int32_t v21 = v7 != v15;
                v15 -= 0x18;
                if (v21 == 0) break;
            }
        }
        call(f_0012DC38, 0x30A110, v7 - 0x10);
    }
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0030A0B8, kDiffNoResult)

// FlipbooksStaticInit3
static void decomp_0030A128(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x30A13C, 0x4AE960));
}
DECOMP_PORT(0030A128, 0)

// FlipBookSequenceDraw
static void decomp_0030A148(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v10 = 0;
    int32_t v13 = i32(self + 4);
    if (v13 > 0) {
        int32_t v16 = 0;
        for (;;) {
            int32_t v18 = i32(self) + v16;
            if (!(f32(v18) <= x0)) {
                ++v10;
            } else {
                if (x0 <= f32(v18 + 0x14)) {
                    int32_t v27 = i32(v18 + 0x10);
                    Num r29 = f32(b + 4);
                    Num r30 = f32(b + 8);
                    f32(frame.sp) = f32(b) + f32(v18 + 4);
                    int32_t v35 = i32(i32(v27) + 0x14);
                    f32(frame.sp + 4) = r29 + f32(v18 + 8);
                    f32(frame.sp + 8) = r30 + f32(v18 + 0xC);
                    call_at(v35, 0x30A200, v27, frame.sp, v18 + 4, v18, Num(x0 - f32(v18)));
                    v13 = i32(self + 4);
                }
                ++v10;
            }
            v16 += 0x18;
            if (v10 >= v13) break;
        }
    }
    int32_t v47 = 1;
    if (!(x0 < f32(self + 8))) v47 = 0;
    return ret(v47);
}
DECOMP_PORT(0030A148, 0)

// FlipBookSequenceLength
static void decomp_0030A250(void) {
    int32_t v9 = result();
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 4);
    Num r2 = 0.0f;
    int32_t i = 0;
    if (v1 > 0) {
        int32_t v4 = i32(self);
        for (;;) {
            int32_t v8 = i * 0x18;
            ++i;
            v9 = v8 + v4;
            r2 = max(f32(v9 + 0x14), r2);
            if (i >= v1) break;
        }
    }
    return ret_f(r2, v9);
}
DECOMP_PORT(0030A250, kDiffFloatRet)

// NodeIsSequence
static void decomp_0030A290(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7 = call_at(i32(i32(self) + 8), 0x30A2A8, self);
    return ret(call(f_003A72D8, 0x30A2B8, v7, 0x421B90 /* "seq" */) == 0);
}
DECOMP_PORT(0030A290, 0)

// FlipBookNodeDestroy
static void decomp_0030A2C8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x10);
    if (v7 != 0) {
        call_at(i32(i32(v7) + 8), 0x30A2F8, v7, 3);
        i32(self + 0x10) = 0;
    }
    int32_t v17 = b & 1;
    if (v17 == 0) return ret(v17);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0030A2C8, kDiffNoResult)

// FlipBookNodeRead
static void decomp_0030A330(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v41;
    int32_t v18 = call_at(i32(i32(self) + 0x14), 0x30A370, self, 0x421B50 /* "name" */);
    if (call(f_003A72D8, 0x30A394, i32(0x3DC054), v18) != 0) {
        call(f_00331DF0, 0x30A3C8, 0x421B58 /* "efx-seq: Don't recognize type %s" */, v18);
        v41 = 0;
    } else {
        v41 = call_at(i32(0x3DC050), 0x30A3AC, self);
    }
    return ret(v41);
}
DECOMP_PORT(0030A330, 0)

// FlipBookElemMake
static void decomp_0030A3F0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v51;
    int32_t v12 = call(f_0012E870, 0x30A41C, 8, 0x421B40 /* "FlipBookElem" */);
    int32_t v20 = i32(i32(self) + 0x14);
    i32(v12) = 0x421BB8;
    int32_t v24 = v12;
    int32_t v25 = call_at(v20, 0x30A448, self, 0x421B28 /* "resource" */);
    int32_t v35 = call_at(i32(i32(self) + 0x54), 0x30A464, self, 0x421B38 /* "config" */);
    i32(v12 + 4) = call(f_00308E10, 0x30A470, v25, v35);
    if (v24 != 0) {
        v51 = v24;
        if (call_at(i32(i32(v24) + 0xC), 0x30A488, v24) != 0) return ret(v51);
        int32_t v53 = v24;
        int32_t v55 = i32(i32(v24) + 8);
        v24 = 0;
        call_at(v55, 0x30A4A8, v53, 3);
    }
    v51 = v24;
    return ret(v51);
}
DECOMP_PORT(0030A3F0, 0)

// FlipBookElemLength
static void decomp_0030A4C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_00309608, 0x30A4D8, i32(self + 4)));
}
DECOMP_PORT(0030A4C8, 0)

// FlipBookElemDraw
static void decomp_0030A4E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    return tail(f_003091D0, i32(self + 4), b, x0);
}
DECOMP_PORT(0030A4E8, 0)

// FlipBookElemIsReady
static void decomp_0030A4F0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4) != 0);
}
DECOMP_PORT(0030A4F0, 0)

// FlipBookElemDestroy
static void decomp_0030A500(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x421BB8;
    int32_t v9 = i32(self + 4);
    if (v9 != 0) call(f_00309648, 0x30A534, v9);
    i32(self + 4) = 0;
    return tail(frame, f_0030A558, self, b);
}
DECOMP_PORT(0030A500, 0)

// FlipBookPartDestroy
static void decomp_0030A558(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x421BD0;
    if ((b & 1) == 0) return ret(0x421BD0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0030A558, 0)
