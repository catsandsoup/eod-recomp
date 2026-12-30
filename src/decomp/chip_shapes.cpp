// Old graphics chip: single triangles, sprites and particles, written as packets.
// Builds packets for the old graphics chip, so it is not counted as done: triangles from ImmediateBegin/Vertex/End, sprites, batches of particles,
// shadow volumes, rectangles that clear colour or depth, and the draw state (blend, depth test, texture) before them. Its data: position, colour and
// texture place of each corner, and the state at 0x4D8B74.
// Files: rdtrdmg.sfx.
// State: 0x4D8B74, 0x4D8B7C, 0x4D8BC8, 0x4D8BD0, 0x4D8BD4, 0x4D8BCC, 0x4D8BD8, 0x3E57B4, 0x3E57A8, 0x3E57AC.
// Called by: chip_video, chip_packets, view, particle_systems, chip_textures, effect_meshes, fireworks, track_effects.
// Native code around it: native_fog.cpp, native_material_state.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/draw_state.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_00331DF0(void), f_0034F488(void), f_0034F498(void), f_0035A528(void);
void f_0035CA98(void), f_0035E000(void), f_0035E200(void), f_0035E300(void), f_003609E0(void), f_003609F0(void), f_00360A28(void);
void f_00360A38(void), f_00360EF0(void), f_00361098(void), f_00361BD8(void), f_00361F80(void), f_003620A8(void), f_00362968(void);
void f_00362E70(void), f_00365270(void), f_00365308(void), f_00366CD0(void), f_00366D30(void), f_0039BB28(void), f_0039BD68(void);
}

using namespace decomp_lang;

// GsStateInit
static void decomp_00360E18(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x4D8BD0) = self;
    i32(0x4D8BD4) = b;
    call(f_00365270, 0x360E3C);
    i32(0x4D8B78) = 1;
    draw_state::writes_depth() = 1;
    i32(0x4D8BC0) = 1;
    i32(0x4D8B80) = 0xFF;
    f32(0x4D8B8C) = 0.5f;
    i32(0x4D8BC4) = 0x80;
    f32(0x4D8B84) = 200.0f;
    f32(0x4D8B88) = 1000.0f;
    i32(0x4D8BB0) = 0;
    i32(0x4D8BAC) = 0;
    call(f_00365308, 0x360EB0, Num(1.0f));
    i32(0x4D8B70) = 1;
    i32(0x4D8BBC) = 1;
    draw_state::changed() = 0x1FFFFF;
    i32(0x4D8BFC) = 0;
    i32(0x4D8C18) = 0;
    return ret(0x1FFFFF);
}
DECOMP_PORT_INSIDE(00360E18, kDiffNoResult)

// ClearRect
static void decomp_00360EF0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v29 = i32(frame.sp + 0xA0);
    int32_t v30;
    {   // what scene_clear_inputs() in src/render_trace.cpp draws from
        const Shown left(16, self), top(17, b), red(18, e & 0xFF), right(19, c), green(20, f & 0xFF), blue(21, g & 0xFF), alpha(22, h & 0xFF), colour_too(23, v29), bottom(30, d);
        v30 = call(f_00366D30, 0x360F48, 7);
    }
    int32_t v33 = v30;
    if (v33 != 0) {
        i32(v33) = 0x10000006;
        i32(v33 + 0xC) = 0x50000006;
        i32(v33 + 8) = 0x11000000;
        i32(v33 + 4) = 0;
        i32(v33 + 0x10) = 0x8001;
        i32(v33 + 0x14) = 0x50034000;
        i32(v33 + 0x18) = 0x551EE;
        i32(v33 + 0x1C) = 0;
        int32_t v47 = 0x30000;
        if (v29 == 0) v47 = 0x32001;
        u64(v33 + 0x20) = v47;
        uint64_t v51 = u32(0x4D8BD4);
        uint64_t v53 = u32(0x4D8BD0);
        u64(v33 + 0x28) = 0x47;
        u64(v33 + 0x30) = (v53 & 0x1FF) | (uint64_t)((int64_t)(v51 & 0xF) << 0x18);
        u64(v33 + 0x38) = 0x4E;
        i32(v33 + 0x40) = e & 0xFF;
        i32(v33 + 0x44) = f & 0xFF;
        i32(v33 + 0x48) = g & 0xFF;
        i32(v33 + 0x4C) = h & 0xFF;
        i32(v33 + 0x50) = self * 0x10;
        i32(v33 + 0x54) = b * 0x10;
        u64(v33 + 0x58) = 0;
        i32(v33 + 0x60) = c * 0x10;
        i32(v33 + 0x64) = d * 0x10;
        u64(v33 + 0x68) = 0;
        call(f_00366CD0, 0x361044, (v33 + 0x70 - v33) >> 4);
        v30 = i32(0x4D8BCC) | 0x80;
        i32(0x4D8BCC) = v30;
        draw_state::changed() = draw_state::changed() | 0x40;
    }
    return ret(v30);
}
DECOMP_PORT(00360EF0, kDiffNoResult)

// ClearRectStrips
static void decomp_00361098(void) {
    Frame frame(0xC0);
    show_return(frame, 0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v111;
    int32_t v3 = h & 0xFF;
    int32_t v10 = c - self;
    int32_t v13 = f & 0xFF;
    int32_t v16 = e & 0xFF;
    int32_t v19 = g & 0xFF;
    i32(frame.sp + 0x10) = v3;
    int32_t v29 = i32(frame.sp + 0xC0);
    if ((v10 & 0x1F) != 0) return tail(frame, f_00360EF0, self, b, c, d, v16, v13, v19, v3);
    int32_t v52 = (-1 < v10 ? v10 : v10 + 0x1F) >> 5;
    int32_t v53 = v52 * 2;
    int32_t v55;
    {   // what scene_clear_inputs() in src/render_trace.cpp draws from
        const Shown strips(17, v52), x(18, self), top(19, b), bottom(20, d), colour_too(21, v29), red(22, v16), green(23, v13), blue(30, v19);
        g_ee.r[11].sd[0] = v3;  // alpha
        v55 = call(f_00366D30, 0x361154, v53 + 6);
    }
    int32_t v58 = v55;
    if (v58 != 0) {
        i32(v58) = ((v53 + 5) & 0xFFFF) | 0x10000000;
        i32(v58 + 8) = 0x11000000;
        i32(v58 + 0xC) = (int32_t)(((v53 + 5) & 0xFFFF) | 0x50000000);
        i32(v58 + 4) = 0;
        i32(v58 + 0x10) = 1;
        i32(v58 + 0x14) = 0x30034000;
        i32(v58 + 0x18) = 0x1EE;
        i32(v58 + 0x1C) = 0;
        int32_t v76 = 0x30000;
        if (v29 == 0) v76 = 0x32001;
        u64(v58 + 0x20) = v76;
        uint64_t v80 = u32(0x4D8BD4);
        uint64_t v82 = u32(0x4D8BD0);
        u64(v58 + 0x28) = 0x47;
        u64(v58 + 0x30) = (v82 & 0x1FF) | (uint64_t)((int64_t)(v80 & 0xF) << 0x18);
        u64(v58 + 0x38) = 0x4E;
        i32(v58 + 0x40) = v16;
        i32(v58 + 0x44) = v13;
        int32_t v94 = 0;
        i32(v58 + 0x48) = v19;
        i32(v58 + 0x4C) = i32(frame.sp + 0x10);
        i32(v58 + 0x50) = (v52 & 0x7FFF) | 0x8000;
        i32(v58 + 0x54) = 0x20000000;
        i32(v58 + 0x58) = 0x55;
        i32(v58 + 0x5C) = 0;
        int32_t v97 = v58 + 0x60;
        if (v52 <= 0) {
            v111 = v97 - v58;
        } else {
            for (;;) {
                int32_t v103 = v94 + 1;
                i32(v97 + 4) = b * 0x10;
                i32(v97) = (self + v94 * 0x20) * 0x10;
                u64(v97 + 8) = 0;
                v94 = v103;
                i32(v97 + 0x10) = (self + v103 * 0x20) * 0x10;
                i32(v97 + 0x14) = d * 0x10;
                u64(v97 + 0x18) = 0;
                v97 += 0x20;
                if (v94 >= v52) {
                    v111 = v97 - v58;
                    break;
                }
            }
        }
        call(f_00366CD0, 0x3612CC, v111 >> 4);
        v55 = i32(0x4D8BCC) | 0x80;
        i32(0x4D8BCC) = v55;
        draw_state::changed() = draw_state::changed() | 0x40;
    }
    return ret(v55);
}
DECOMP_PORT(00361098, kDiffNoResult)

// ClearRectShown
static void decomp_00361318(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v25 = i32(frame.sp + 0xB0);
    call(f_003620A8, 0x36136C);
    i32(frame.sp + 0xB0) = v25;
    return tail(frame, f_00361098, self, b, c, d, e & 0xFF, f & 0xFF, g & 0xFF, h & 0xFF);
}
DECOMP_PORT(00361318, kDiffNoResult)

// DrawFlagsSend
static void decomp_003613C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_00366D30, 0x3613E0, 1);
    if (v10 == 0) return ret(v10);
    int32_t v17 = i32(0x4D8BC0);
    int32_t v19 = i32(0x4D8BC4);
    i32(v10 + 0xC) = 0x5000000;
    i32(v10) = (b & 0xFFFF) | 0x30000000;
    i32(v10 + 4) = self & 0x7FFFFFFF;
    i32(v10 + 8) = (int32_t)(((v17 | v19) & 0x3FF) | 0x4000000);
    return tail(frame, f_00366CD0, 1);
}
DECOMP_PORT(003613C0, 0)

// PacketBufferDestroy
static void decomp_00361BD8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call(f_0012DC38, 0x361C00, v7);
    int32_t v13 = b & 1;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00361BD8, 0)

// QuadPacketHeader
static void decomp_00361C98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self + 0x1C);
    int32_t v9 = i32(self + 0x18);
    int32_t v10 = i32(self) + i32(self + 0x10) * 0x10;
    i32(v10) = 0x1000202;
    i32(v10 + 4) = 0x5000000;
    i32(v10 + 8) = 0x6102C0C6;
    i32(v10 + 0xC) = i32(0x4D8BB8);
    i32(v10 + 0x10) = 0x6001C000;
    i32(v10 + 0x14) = b | 0x8000;
    i32(self + 0xC) = v10 + 0x14;
    i32(v10 + 0x18) = 0x1000103;
    i32(v10 + 0x1C) = (int32_t)((uint64_t)((int64_t)(b & 0xFF) << 0x10) | 0x60000000 | 0xE00C001);
    i32(self + 4) = v10 + 0x20;
    int32_t v41 = v10 + b * 4 + 0x20;
    if (v8 == v9) {
        i32(v41) = 0x20000000;
        i32(v41 + 4) = 0x40404040;
        i32(v41 + 8) = 0x30000000;
        i32(v41 + 0xC) = 0;
        i32(v41 + 0x10) = 0;
        i32(v41 + 0x14) = 0;
        i32(v41 + 0x18) = 0x3F800000;
        v41 += 0x1C;
    }
    i32(v41) = 0x1000203;
    i32(v41 + 4) = 0x5000001;
    i32(v41 + 8) = (int32_t)((uint64_t)((int64_t)((b * 2) & 0xFE) << 0x10) | 0x60000000 | 0x10000002 | 0x800C000);
    i32(self + 8) = v41 + 0xC;
    int32_t v93 = b * 0x18 + v41 + 0xC;
    i32(v93) = (int32_t)0x1400004E;
    int32_t v94 = v93 + 4;
    int32_t v95 = v94 - v10;
    int32_t v98 = v95;
    if (((v95 >> 2) & 3) != 0) {
        for (;;) {
            v98 += 4;
            i32(v94) = 0;
            v95 = v98;
            v94 += 4;
            if (((v95 >> 2) & 3) == 0) break;
        }
    }
    int32_t v101 = v95 >> 2;
    int32_t v107 = (-1 < v101 ? v101 : v101 + 3) >> 2;
    i32(self + 0x10) = i32(self + 0x10) + v107;
    return ret(v107);
}
DECOMP_PORT(00361C98, kDiffNoResult)

// PacketBufferFree
static void decomp_00361EC0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v5
    if (self == 0) return;
    return tail(f_00361BD8, self, 3);
}
DECOMP_PORT(00361EC0, 0)

// GeometryUnitFlush
static void decomp_00361F00(void) {
    Frame frame(0x10);
    int32_t v4 = call(f_00366D30, 0x361F10, 1);
    if (v4 == 0) return ret(v4);
    i32(v4) = 0x10000000;
    i32(v4 + 4) = 0;
    i32(v4 + 8) = 0;
    i32(v4 + 0xC) = (int32_t)0x1400049D;
    return tail(frame, f_00366CD0, 1);
}
DECOMP_PORT(00361F00, 0)

// RenderStateCommit
static void decomp_00361F80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v12;
    if (b == 0) return ret(0);
    int32_t v10 = d == 0 ? 3 : 2;
    int32_t v11 = 0;
    if (d != 0) {
        v12 = b + v10;
    } else {
        v12 = b + v10;
        i32(self + 4) = 0;
        i32(self) = v12 | 0x10000000;
        v11 = 1;
        i32(self + 8) = 0;
        i32(self + 0xC) = 0;
    }
    int32_t v35 = v11 * 0x10 + self;
    i32(v35 + 0xC) = (int32_t)((uint64_t)((int64_t)((b + 1) & 0xFF) << 0x10) | 0x60000000 | 0xC00C000);
    i32(v35) = 0x1000101;
    i32(v35 + 4) = 0x5000000;
    i32(v35 + 8) = 0x1337;
    int32_t v46 = self + v11 * 0x10 + 0x10;
    i32(v46) = b | 0x8000;
    int32_t v51 = v46 + b * 0x10 + 0x10;
    i32(v46 + 4) = 0x10000000;
    i32(v46 + 8) = 0xE;
    i32(v46 + 0xC) = 0;
    i32(v51 + 0xC) = (int32_t)0x140004A7;
    i32(v51 + 8) = c;
    i32(v51) = 0;
    i32(v51 + 4) = 0;
    return ret(v12 + 1);
}
DECOMP_PORT_INSIDE(00361F80, 0)

// DrawStatesSend
static void decomp_003620A8(void) {
    Frame frame(0x90);
    int32_t v134;
    uint64_t v136;
    int32_t v141;
    int32_t v15;
    int32_t v272;
    int32_t v19;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v28;
    int32_t v29;
    uint64_t v159;
    int32_t v287;
    int32_t v165;
    uint64_t v293;
    uint64_t v296;
    int32_t v297;
    int32_t v42;
    int32_t v298;
    uint64_t v173;
    int32_t v46;
    int32_t v304;
    int32_t v49;
    int32_t v50;
    uint64_t v308;
    int32_t v55;
    uint64_t v311;
    int32_t v312;
    int32_t v313;
    uint64_t v62;
    int32_t v319;
    int32_t v196;
    int32_t v78;
    int32_t v207;
    int32_t v80;
    int32_t v209;
    int32_t v337;
    int32_t v340;
    int32_t v347;
    uint64_t v94;
    int32_t v350;
    uint64_t v224;
    uint64_t v227;
    int32_t v101;
    int32_t v235;
    uint64_t v242;
    uint64_t v115;
    int32_t v123;
    int32_t v125;
    v15 = (i32(0x4D8BC8) ^ i32(0x4D8BCC)) & 0x3FFF;
    v19 = (v15 | draw_state::changed()) & -32781;
    if (v19 != 0) {
        v15 = call(f_00366D30, 0x362104, 0x40);
        v24 = v15;
        v25 = v24 + 0x30;
        if (v24 != 0) {
            v26 = 0;
            v28 = v25;
            if ((v19 & 0x30) != 0) {
                v29 = i32(0x4D8BC8);
                v19 &= -49;
                u64(v24 + 0x30) = (((uint64_t)((int64_t)v29 >> 4) ^ 1) & 1) | (uint64_t)((int64_t)(((uint64_t)((int64_t)v29 >> 5) ^ 1) & 1) << 2);
                u64(v25 + 8) = 8;
                v25 = v24 + 0x40;
            }
            if ((v19 & 0x400) != 0) {
                v26 = 0x200000;
                v19 &= -1025;
                v42 = v19 & 0x109;
            } else {
                v42 = v19 & 0x109;
                if (v19 == 0) goto L36256C;
            }
            if (v42 != 0) {
                v26 |= 0x400000 /* "rdtrdmg.sfx" */;
                v19 &= -265;
                v46 = v19 & 0x241;
            } else {
                v46 = v19 & 0x241;
                if (v19 == 0) goto L36256C;
            }
            v49 = i32(0x4D8BC8);
            if (v46 != 0) {
                v55 = (v49 & 0x40) == 0 ? 1 : 2;
                if ((v49 & 0x200) != 0) {
                    if ((v49 & 1) == 0) {
                        v62 = (uint64_t)((int64_t)v55 << 0x11) | 0x10000;
                    } else {
                        v62 = (uint64_t)((int64_t)v55 << 0x11) | 1 | 0x1000 | 0x1060A;
                    }
                } else {
                    v62 = (uint64_t)((int64_t)v55 << 0x11) | 1 | 0x2000 | 0x10000;
                }
                u64(frame.sp) = v62;
                u64(frame.sp + 8) = 0x47;
                u64(v25) = v62;
                v19 &= -578;
                u64(v25 + 8) = u64(frame.sp + 8);
                v25 += 0x10;
                v50 = v19 & 0x80;
            } else {
                v50 = v19 & 0x80;
                if (v19 == 0) goto L36256C;
            }
            v78 = i32(0x4D8BC8);
            if (v50 != 0) {
                v94 = (u32(0x4D8BD0) & 0x1FF) | (uint64_t)((int64_t)(u32(0x4D8BD4) & 0xF) << 0x18) | (uint64_t)((int64_t)(((uint64_t)((int64_t)v78 >> 7) ^ 1) & 1) << 0x20);
                u64(frame.sp + 8) = 0x4E;
                u64(frame.sp) = v94;
                u64(v25) = v94;
                v19 &= -129;
                u64(v25 + 8) = u64(frame.sp + 8);
                v25 += 0x10;
                v80 = v19 & 0x20000;
            } else {
                if (v19 == 0) goto L36256C;
                v80 = v19 & 0x20000;
            }
            if (v80 != 0) {
                v115 = (u32(0x4D8B90) & 0x1FF) | ((uint64_t)((int64_t)(u32(0x4D8B94) & 0x3F) << 0x18) | (uint64_t)((int64_t)((int32_t)((uint32_t)i32(0x4D8B98) >> 6) & 0x3F) << 0x10));
                u64(frame.sp + 8) = 0x4C;
                u64(frame.sp) = v115;
                u64(v25) = v115;
                v19 &= (int32_t)0xFFFDFFFFu;
                u64(v25 + 8) = u64(frame.sp + 8);
                v25 += 0x10;
                v101 = v19 & 0x80000;
            } else {
                if (v19 == 0) goto L36256C;
                v101 = v19 & 0x80000;
            }
            if (v101 != 0) {
                v125 = i32(0x4D8B78);
                u64(v25 + 8) = 0x42;
                u64(v25) = v125 == 0 ? 0x48 : 0x44;
                v19 &= (int32_t)0xFFF7FFFFu;
                v25 += 0x10;
                v123 = v19 & 0x10000;
            } else {
                if (v19 == 0) goto L36256C;
                v123 = v19 & 0x10000;
            }
            if (v123 != 0) {
                v136 = u32(0x4D8B80);
                u64(v25 + 8) = 0x3D;
                u64(v25) = v136;
                v19 &= (int32_t)0xFFFEFFFFu;
                v25 += 0x10;
                v134 = v19 & 0x40000;
            } else {
                if (v19 == 0) goto L36256C;
                v134 = v19 & 0x40000;
            }
            if (v134 != 0) {
                v159 = (i32(0x4D8B9C) & 0x7FF) | (uint64_t)((int64_t)(i32(0x4D8BA8) & 0x7FF) << 0x30) | ((uint64_t)((int64_t)(i32(0x4D8BA4) & 0x7FF) << 0x20) | (uint64_t)((int64_t)(i32(0x4D8BA0) & 0x7FF) << 0x10));
                u64(frame.sp + 8) = 0x40;
                u64(frame.sp) = v159;
                u64(v25) = v159;
                v19 &= (int32_t)0xFFFBFFFFu;
                u64(v25 + 8) = u64(frame.sp + 8);
                v25 += 0x10;
                v141 = v19 & 0x4000;
            } else {
                v141 = v19 & 0x4000;
                if (v19 == 0) goto L36256C;
            }
            if (v141 != 0) {
                u64(v25 + 8) = 0x45;
                u64(v25) = 0;
                v19 &= -16385;
                v25 += 0x10;
                v165 = v19 & 0x100000;
            } else {
                if (v19 == 0) goto L36256C;
                v165 = v19 & 0x100000;
            }
            if (v165 != 0) {
                v173 = (uint64_t)((int64_t)0x71FF << 0x20) | 0x6BFF;
                u64(frame.sp + 8) = 0x18;
                u64(frame.sp) = v173;
                u64(v25) = v173;
                u64(v25 + 8) = u64(frame.sp + 8);
                u64(v25 + 0x18) = 0x1A;
                u64(v25 + 0x10) = 1;
                v19 &= (int32_t)0xFFEFFFFFu;
                u64(v25 + 0x28) = 0x49;
                v26 |= 0xC00000;
                u64(v25 + 0x20) = 0;
                u64(v25 + 0x30) = (uint64_t)((int64_t)0x8000 << 0x18);
                u64(v25 + 0x38) = 0x3B;
                u64(frame.sp + 8) = 0x4A;
                u64(frame.sp) = 0;
                u64(v25 + 0x40) = 0;
                u64(v25 + 0x48) = u64(frame.sp + 8);
                u64(v25 + 0x50) = 0x48;
                u64(v25 + 0x58) = 0x43;
                u64(v25 + 0x60) = 1;
                u64(v25 + 0x68) = 0x46;
                v25 += 0x70;
            }
L36256C:
            v196 = v19 | v26;
            v207 = v24 + call(f_00361F80, 0x362588, v24, (v25 - v28) >> 4, 0, 0) * 0x10;
            if ((v196 & 0x200000) != 0) {
                v224 = u32(0x4D8BAC);
                i32(v207) = 0x10000004;
                v227 = u32(0x4D8BBC);
                i32(v207 + 8) = 0x5000000;
                i32(v207 + 0xC) = 0x1000101;
                i32(v207 + 4) = 0;
                v235 = (int32_t)0x1400049B;
                i32(v207 + 0x18) = v235;
                i32(v207 + 0x1C) = 0x6C034014;
                i32(v207 + 0x14) = v235;
                i32(v207 + 0x10) = 0;
                v242 = (uint64_t)((int64_t)(v224 & 0xFFF) << 0x20) | 0x120 | (uint64_t)((int64_t)(v227 & 7) << 2);
                i32(v207 + 0x20) = 0x8001;
                i32(v207 + 0x24) = 0x10000000;
                i32(v207 + 0x28) = 0xE;
                i32(v207 + 0x2C) = 0;
                v196 &= (int32_t)0xFFDFFFFFu;
                u64(frame.sp + 8) = 0x14;
                u64(frame.sp) = v242;
                u64(v207 + 0x30) = v242;
                u64(v207 + 0x38) = u64(frame.sp + 8);
                u64(v207 + 0x40) = u64(frame.sp);
                u64(v207 + 0x48) = u64(frame.sp + 8);
                v207 += 0x50;
            } else if (v196 == 0) {
                v209 = i32(0x4D8BC8);
                goto L362930;
            }
            if ((v196 & 0x400000 /* "rdtrdmg.sfx" */) != 0) {
                i32(v207 + 8) = 0x1000404;
                i32(v207 + 0xC) = 0x5000000;
                i32(v207 + 0x10) = 0x6C02C000;
                i32(v207) = 0x10000003;
                i32(v207 + 4) = 0;
                v272 = i32(0x4D8BC8);
                v287 = (int32_t)(((v272 & 0x100) != 0 ? 2 : 4) | ((uint64_t)((int64_t)v272 << 2) & 0x20) | ((uint64_t)((int64_t)(v272 & 1) << 6) | 0x18));
                v293 = u64(0x42A198);
                u64(frame.sp) = u64(0x42A190);
                u64(frame.sp + 8) = v293;
                v296 = u64(0x42A1A8);
                u64(frame.sp + 0x10) = u64(0x42A1A0);
                u64(frame.sp + 0x18) = v296;
                i32(v207 + 0x14) = 0x8000;
                v297 = i32(frame.sp);
                v298 = i32(frame.sp + 0x10);
                i32(v207 + 0x1C) = 0x412;
                v304 = (((v297 | v287) & ~v298 & 0x7FF) << 0xF) | 0x30004000;
                i32(v207 + 0x18) = v304;
                i32(v207 + 0x20) = v304 + 0x10000000;
                v308 = u64(0x42A198);
                u64(frame.sp) = u64(0x42A190);
                u64(frame.sp + 8) = v308;
                v311 = u64(0x42A1A8);
                u64(frame.sp + 0x10) = u64(0x42A1A0);
                u64(frame.sp + 0x18) = v311;
                i32(v207 + 0x24) = 0x8000;
                v312 = i32(frame.sp + 4);
                v313 = i32(frame.sp + 0x14);
                i32(v207 + 0x2C) = 0x412;
                v319 = (((v312 | v287) & ~v313 & 0x7FF) << 0xF) | 0x30004000;
                i32(v207 + 0x28) = v319;
                i32(v207 + 0x30) = v319 + 0x10000000;
                v337 = v207 + 0x3C;
                v340 = v337 - v207;
                i32(v207 + 0x34) = (int32_t)0x140004BE;
                i32(v207 + 0x38) = (int32_t)0x1400049B;
                if (((v340 >> 2) & 3) != 0) {
                    v347 = v340;
                    for (;;) {
                        v347 += 4;
                        i32(v337) = 0;
                        v340 = v347;
                        v337 += 4;
                        if (((v340 >> 2) & 3) == 0) break;
                    }
                }
                v350 = v340 >> 2;
                v207 += ((-1 < v350 ? v350 : v350 + 3) >> 2) * 0x10;
            }
            v209 = i32(0x4D8BC8);
L362930:
            draw_state::changed() = 0;
            i32(0x4D8BCC) = v209;
            v15 = call(f_00366CD0, 0x362944, (v207 - v24) >> 4);
        }
    }
    return ret(v15);
}
DECOMP_PORT(003620A8, kDiffNoResult)

// ShadowCountDraw
static void decomp_00362968(void) {
    Frame frame(0xA0);
    Num r18;
    int32_t v53;
    int32_t v15 = i32(0x4D8BDC);
    int32_t v16 = (int32_t)((uint32_t)i32(0x4D8BD8) >> 5);
    if (v15 < 0) {
        Num r24 = to_float((v15 & 1) | (int32_t)((uint32_t)v15 >> 1));
        r18 = r24 + r24;
    } else {
        r18 = to_float(v15);
    }
    int32_t v26 = i32(0x4D8C08);
    int32_t v29 = v16 * 6;
    int32_t v38 = i32(0x4D8C04) * 0x10;
    int32_t v39 = i32(0x4D8C0C);
    int32_t v41 = to_int(r18 + 1823.9375f);
    int32_t v45 = i32(0x4D8C00) * 0x10;
    int32_t v48 = call(f_00366D30, 0x362A34, v29 + 0x12);
    if (v48 != 0) {
        i32(v48) = ((v29 + 0x11) & 0xFFFF) | 0x10000000;
        i32(v48 + 8) = 0x13000000;
        i32(v48 + 0xC) = (int32_t)(((v29 + 0x11) & 0xFFFF) | 0x50000000);
        i32(v48 + 4) = 0;
        i32(v48 + 0x10) = 1;
        i32(v48 + 0x14) = 0x40000000;
        i32(v48 + 0x18) = 0x1EEE;
        i32(v48 + 0x1C) = 0;
        int32_t v76 = i32(0x4D8BD8);
        uint64_t v78 = u32(0x4D8BF4);
        uint64_t v81 = u32(0x4D8BF0);
        u64(v48 + 0x28) = 0x4C;
        u64(v48 + 0x20) = (v81 & 0x1FF) | ((uint64_t)((int64_t)(v78 & 0x3F) << 0x18) | (uint64_t)((int64_t)((int32_t)((uint32_t)v76 >> 6) & 0x3F) << 0x10));
        int32_t v89 = v16 & 0x7FFF;
        uint64_t v92 = u32(0x4D8BF4);
        uint64_t v94 = u32(0x4D8BE8);
        int32_t v95 = 0;
        u64(v48 + 0x38) = 0x4E;
        u64(v48 + 0x30) = (v94 & 0x1FF) | (uint64_t)((int64_t)(v92 & 0xF) << 0x18) | (uint64_t)((int64_t)0x8000 << 0x11);
        u64(v48 + 0x40) = 0x30000;
        u64(v48 + 0x48) = 0x47;
        i32(v48 + 0x5C) = 0xFF;
        i32(v48 + 0x50) = 0xFF;
        i32(v48 + 0x54) = 0xFF;
        i32(v48 + 0x58) = 0xFF;
        i32(v48 + 0x64) = 0x20034000;
        i32(v48 + 0x68) = 0x55;
        i32(v48 + 0x60) = v89;
        i32(v48 + 0x6C) = 0;
        int32_t v104 = v48 + 0x70;
        if (v16 != 0) {
            for (;;) {
                int32_t v110 = v95 + 1;
                i32(v104) = v95 * 0x200 + 0x6BF0;
                i32(v104 + 4) = 0x71F0;
                u64(v104 + 8) = 0;
                v95 = v110;
                i32(v104 + 0x10) = v110 * 0x200 + 0x6BF0;
                i32(v104 + 0x14) = v41 * 0x10;
                u64(v104 + 0x18) = 0;
                v104 += 0x20;
                if (v95 >= v16) break;
            }
        }
        i32(v104 + 4) = 0x50000000;
        i32(v104) = 1;
        i32(v104 + 8) = 0xEEEEE;
        i32(v104 + 0xC) = 0;
        int32_t v127 = i32(0x4D8B98);
        uint64_t v129 = u32(0x4D8BF4);
        uint64_t v131 = u32(0x4D8BE8);
        uint64_t v134 = u32(0x4D8BD4);
        u64(v104 + 0x18) = 0x4E;
        u64(v104 + 0x10) = (v131 & 0x1FF) | (uint64_t)((int64_t)(v129 & 0xF) << 0x18);
        int32_t v139 = i32(0x4D8BD0);
        u64(v104 + 0x20) = (uint64_t)((int64_t)0x80 << 0x20) | 0xA1;
        u64(v104 + 0x28) = 0x42;
        u64(v104 + 0x38) = 0x3B;
        u64(v104 + 0x30) = 0x80;
        u64(v104 + 0x48) = 0x14;
        u64(v104 + 0x40) = 0;
        u64(v104 + 0x50) = ((v139 * 0x20) & 0x3FE0) | (uint64_t)((int64_t)0x8500 << 0x13) | ((uint64_t)((int64_t)((int32_t)((uint32_t)v127 >> 6) & 0x3F) << 0xE) | (uint64_t)((int64_t)(v134 & 0x3F) << 0x14) | (uint64_t)((int64_t)0xA400 << 0x14)) | (uint64_t)((int64_t)0x8000 << 0x2E);
        u64(v104 + 0x58) = 6;
        i32(v104 + 0x60) = v89;
        i32(v104 + 0x64) = 0x40AB4000;
        int32_t v167 = 0;
        i32(v104 + 0x68) = 0x5E5E;
        i32(v104 + 0x6C) = 0;
        int32_t v168 = v104 + 0x70;
        if (v16 != 0) {
            for (;;) {
                int32_t v175 = v167 + 1;
                u64(v168 + 8) = 3;
                u64(v168) = ((v167 * quotient(v26 * 0x10, v16) + v45) & 0x3FFF) | ((v38 & 0x3FFF) << 0x10);
                i32(v168 + 0x10) = v167 * 0x200 + 0x6BF0;
                i32(v168 + 0x14) = 0x71F0;
                u64(v168 + 0x18) = 0;
                u64(v168 + 0x20) = ((v175 * quotient(v26 * 0x10, v16) + v45) & 0x3FFF) | (((v38 + v39 * 0x10) & 0x3FFF) << 0x10);
                v167 = v175;
                u64(v168 + 0x28) = 3;
                i32(v168 + 0x30) = v175 * 0x200 + 0x6BF0;
                i32(v168 + 0x34) = v41 * 0x10;
                u64(v168 + 0x38) = 0;
                v168 += 0x40;
                if (v167 >= v16) break;
            }
        }
        i32(v168) = 0x8001;
        i32(v168 + 4) = 0x30000000;
        i32(v168 + 8) = 0xEEEE;
        i32(v168 + 0xC) = 0;
        int32_t v206 = i32(0x4D8BD8);
        uint64_t v208 = u32(0x4D8BEC);
        uint64_t v211 = u32(0x4D8BE8);
        u64(v168 + 0x18) = 0x4C;
        u64(v168 + 0x10) = (v211 & 0x1FF) | ((uint64_t)((int64_t)(v208 & 0x3F) << 0x18) | (uint64_t)((int64_t)((int32_t)((uint32_t)v206 >> 6) & 0x3F) << 0x10));
        uint64_t v220 = u32(0x4D8BF4);
        uint64_t v221 = u32(0x4D8BF0);
        u64(v168 + 0x28) = 0x4E;
        u64(v168 + 0x20) = (v221 & 0x1FF) | (uint64_t)((int64_t)(v220 & 0xF) << 0x18) | (uint64_t)((int64_t)0x8000 << 0x11);
        u64(v168 + 0x30) = 0x50000;
        u64(v168 + 0x38) = 0x47;
        call(f_00366CD0, 0x362E3C, (v168 + 0x40 - v48) >> 4);
        v53 = 1;
    } else {
        v53 = 0;
    }
    return ret(v53);
}
DECOMP_PORT(00362968, 0)

// ShadowDarkenDraw
static void decomp_00362E70(void) {
    Frame frame(0xA0);
    int32_t v164;
    int32_t v18 = i32(0x4D8C08);
    Num r29 = to_float(i32(0x4D8C04)) + 1823.9375f;
    int32_t v30 = i32(0x4D8BD8);
    int32_t v31 = (-1 < v18 ? v18 : v18 + 0x1F) >> 5;
    Num r32 = f32(0x4D8C0C);
    int32_t v34 = v31 * 4;
    int32_t v41 = i32(0x4D8BDC);
    int32_t v44 = to_int(to_float(i32(0x4D8C00)) + 1727.9375f);
    int32_t v50 = call(f_00366D30, 0x362F34, v34 + 0xA);
    if (v50 == 0) return ret(v50);
    uint64_t v66 = u32(0x4D8BD4);
    i32(v50) = ((v34 + 9) & 0xFFFF) | 0x10000000;
    i32(v50 + 8) = 0x11000000;
    i32(v50 + 0xC) = (int32_t)(((v34 + 9) & 0xFFFF) | 0x50000000);
    i32(v50 + 4) = 0;
    uint64_t v72 = u32(0x4D8BD0);
    i32(v50 + 0x10) = 1;
    i32(v50 + 0x14) = 0x70000000;
    i32(v50 + 0x18) = 0x1EEEEEE;
    i32(v50 + 0x1C) = 0;
    u64(v50 + 0x20) = 0x30000;
    u64(v50 + 0x28) = 0x47;
    u64(v50 + 0x30) = (v72 & 0x1FF) | (uint64_t)((int64_t)(v66 & 0xF) << 0x18) | (uint64_t)((int64_t)0x8000 << 0x11);
    u64(v50 + 0x38) = 0x4E;
    u64(v50 + 0x40) = 0x44;
    u64(v50 + 0x48) = 0x42;
    int32_t v94 = u8(0x4D8BF8);
    u64(v50 + 0x58) = 0x3B;
    u64(v50 + 0x50) = v94 | 0x8000 | (uint64_t)((int64_t)0x8000 << 0x18);
    u64(v50 + 0x60) = 0x60;
    u64(v50 + 0x68) = 0x14;
    int32_t v110 = i32(0x4D8BD8);
    uint64_t v112 = u32(0x4D8BE0);
    uint64_t v114 = u32(0x4D8BEC);
    uint64_t v116 = u32(0x4D8BE4);
    int32_t v118 = i32(0x4D8BE8);
    u64(v50 + 0x78) = 6;
    int32_t v134 = 0;
    u64(v50 + 0x70) = ((v118 * 0x20) & 0x3FE0) | ((uint64_t)((int64_t)(v112 & 0xF) << 0x1A) | (uint64_t)((int64_t)0x8000 << 0x13)) | ((uint64_t)((int64_t)((int32_t)((uint32_t)v110 >> 6) & 0x3F) << 0xE) | (uint64_t)((int64_t)(v114 & 0x3F) << 0x14) | (uint64_t)((int64_t)(v116 & 0xF) << 0x1E)) | (uint64_t)((int64_t)0x8000 << 0x2E);
    i32(v50 + 0x80) = 0;
    i32(v50 + 0x8C) = 0x80;
    i32(v50 + 0x84) = 0;
    i32(v50 + 0x88) = 0;
    i32(v50 + 0x90) = (v31 & 0x7FFF) | 0x8000;
    i32(v50 + 0x94) = 0x40AB4000;
    i32(v50 + 0x98) = 0x5E5E;
    i32(v50 + 0x9C) = 0;
    int32_t v137 = v50 + 0xA0;
    if (v31 <= 0) {
        v164 = v137 - v50;
    } else {
        for (;;) {
            int32_t v145 = v134 + 1;
            u64(v137 + 8) = 3;
            u64(v137) = (v134 * (int32_t)((uint32_t)(v30 * 0x10) / (uint32_t)v31)) & 0x3FFF;
            i32(v137 + 0x10) = (v44 + v134 * 0x20) * 0x10;
            i32(v137 + 0x14) = to_int(r29) * 0x10;
            u64(v137 + 0x18) = 0;
            v134 = v145;
            u64(v137 + 0x20) = ((v145 * (int32_t)((uint32_t)(v30 * 0x10) / (uint32_t)v31)) & 0x3FFF) | (((v41 * 0x10) & 0x3FFF) << 0x10);
            u64(v137 + 0x28) = 3;
            i32(v137 + 0x30) = (v44 + v145 * 0x20) * 0x10;
            i32(v137 + 0x34) = to_int(r29 + to_float(bits_of(r32))) * 0x10;
            u64(v137 + 0x38) = 0;
            v137 += 0x40;
            if (v134 >= v31) {
                v164 = v137 - v50;
                break;
            }
        }
    }
    call(f_00366CD0, 0x3631A4, v164 >> 4);
    draw_state::changed() = draw_state::changed() | 0x3000C0;
    return tail(frame, f_003620A8);
}
DECOMP_PORT(00362E70, kDiffNoResult)

// ShadowMemoryPick
static void decomp_00363218(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r138;
    int32_t v38;
    int32_t v39;
    int32_t v42;
    int32_t v45;
    int32_t v52;
    int32_t v183;
    int32_t v186;
    int32_t v81;
    int32_t v85;
    int32_t v216;
    int32_t v114;
    int32_t v118;
    call(f_00360A38, 0x363284, frame.sp, frame.sp + 4);
    call(f_003609F0, 0x363298, frame.sp + 8, frame.sp + 0xC);
    v38 = i32(frame.sp);
    v39 = i32(frame.sp + 8);
    v42 = v38 & 0x1FFF;
    v45 = v39 & 0x1FFF;
    i32(frame.sp) = v38 + 0x2000 - v42;
    i32(frame.sp + 4) = i32(frame.sp + 4) - v42;
    i32(frame.sp + 8) = v39 + 0x2000 - v45;
    i32(frame.sp + 0xC) = i32(frame.sp + 0xC) - v45;
    i32(0x4D8BDC) = b;
    v52 = 0;
    i32(0x4D8BD8) = self;
    if ((uint32_t)1 < (uint32_t)self) {
        v52 = 1;
        if ((uint32_t)2 < (uint32_t)self) {
            v52 = 2;
            if ((uint32_t)4 < (uint32_t)self) {
                v52 = 3;
                if ((uint32_t)8 < (uint32_t)self) {
                    v52 = 4;
                    if ((uint32_t)0x10 < (uint32_t)self) {
                        v52 = 5;
                        if ((uint32_t)0x20 < (uint32_t)self) {
                            v52 = 6;
                            if ((uint32_t)0x40 < (uint32_t)self) {
                                v52 = 7;
                                if ((uint32_t)0x80 < (uint32_t)self) {
                                    v52 = 8;
                                    if ((uint32_t)0x100 < (uint32_t)self) {
                                        v52 = 9;
                                        if ((uint32_t)0x200 < (uint32_t)self) {
                                            v52 = 0xA;
                                            if ((uint32_t)0x400 < (uint32_t)self) {
                                                call(f_00331DF0, 0x3633A4, 0x42A1B0 /* "geom: ceiling_log_2 failed (%d)" */, self, v45);
                                                v81 = -1;
                                                goto L3633B0;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    v81 = v52;
L3633B0:
    i32(0x4D8BE0) = v81;
    v85 = 0;
    if ((uint32_t)1 < (uint32_t)b) {
        v85 = 1;
        if ((uint32_t)2 < (uint32_t)b) {
            v85 = 2;
            if ((uint32_t)4 < (uint32_t)b) {
                v85 = 3;
                if ((uint32_t)8 < (uint32_t)b) {
                    v85 = 4;
                    if ((uint32_t)0x10 < (uint32_t)b) {
                        v85 = 5;
                        if ((uint32_t)0x20 < (uint32_t)b) {
                            v85 = 6;
                            if ((uint32_t)0x40 < (uint32_t)b) {
                                v85 = 7;
                                if ((uint32_t)0x80 < (uint32_t)b) {
                                    v85 = 8;
                                    if ((uint32_t)0x100 < (uint32_t)b) {
                                        v85 = 9;
                                        if ((uint32_t)0x200 < (uint32_t)b) {
                                            v85 = 0xA;
                                            if ((uint32_t)0x400 < (uint32_t)b) {
                                                call(f_00331DF0, 0x363478, 0x42A1B0 /* "geom: ceiling_log_2 failed (%d)" */, b);
                                                v85 = -1;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    v114 = i32(frame.sp + 8);
    v118 = i32(frame.sp);
    i32(0x4D8BE4) = v85;
    i32(0x4D8BF0) = (int32_t)((uint32_t)v114 >> 0xD);
    i32(0x4D8BE8) = (int32_t)((uint32_t)v118 >> 0xD);
    i32(0x4D8BEC) = 2;
    i32(0x4D8BF4) = 0x32;
    i32(0x4D8BF8) = ((c - (c >> 0x1F)) >> 1) + ((-1 < c ? c : c + 0x7F) >> 7);
    call(f_0035E300, 0x3634EC, 0x4D8C00, 0x4D8C04, 0x4D8C08, 0x4D8C0C);
    r138 = call_f(f_0034F498, 0x3634F4);
    f32(0x4D8C10) = r138;
    i32(0x4D8C14) = draw_state::writes_depth();
    call(f_0034F488, 0x363524, Num(r138 * (to_float(self) / to_float(b)) / (to_float(i32(0x4D8C08)) / to_float(i32(0x4D8C0C)))));
    call(f_0035E200, 0x363540, 0, 0, self, quotient(b * 0x1E0, 0x1C0));
    if (draw_state::writes_depth() != 0) {
        draw_state::writes_depth() = 0;
        draw_state::changed() = draw_state::changed() | 0x4000;
    }
    call(f_0035CA98, 0x363564);
    if (call(f_00362968, 0x36356C) != 0) {
        v216 = 1;
        i32(0x4D8BFC) = 1;
    } else {
        draw_state::changed() = draw_state::changed() | 0x3A00C0;
        call(f_0034F488, 0x363594, Num(f32(0x4D8C10)));
        v183 = i32(0x4D8C14);
        v186 = draw_state::changed();
        if (v183 != draw_state::writes_depth()) {
            draw_state::writes_depth() = v183;
            draw_state::changed() = v186 | 0x4000;
        }
        call(f_0035E200, 0x3635DC, i32(0x4D8C00), quotient(i32(0x4D8C04) * 0x1E0, 0x1C0), i32(0x4D8C08), quotient(i32(0x4D8C0C) * 0x1E0, 0x1C0));
        call(f_0035CA98, 0x3635E4);
        call(f_003609E0, 0x3635EC);
        call(f_00360A28, 0x3635F4);
        v216 = 0;
    }
    return ret(v216);
}
DECOMP_PORT(00363218, 0)

// DrawStatesRestore
static void decomp_00363640(void) {
    Frame frame(0x30);
    draw_state::changed() = draw_state::changed() | 0x3A00C0;
    call(f_0034F488, 0x363678, Num(f32(0x4D8C10)));
    int32_t v17 = i32(0x4D8C14);
    int32_t v20 = draw_state::changed();
    if (v17 != draw_state::writes_depth()) {
        draw_state::writes_depth() = v17;
        draw_state::changed() = v20 | 0x4000;
    }
    call(f_0035E200, 0x3636CC, i32(0x4D8C00), quotient(i32(0x4D8C04) * 0x1E0, 0x1C0), i32(0x4D8C08), quotient(i32(0x4D8C0C) * 0x1E0, 0x1C0));
    call(f_0035CA98, 0x3636D4);
    call(f_00362E70, 0x3636DC);
    call(f_003609E0, 0x3636E4);
    int32_t v52 = call(f_00360A28, 0x3636EC);
    i32(0x4D8BFC) = 0;
    return ret(v52);
}
DECOMP_PORT(00363640, kDiffNoResult)

// BlendSend
static void decomp_00363708(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Shown blend(16, self);  // gs::record_shadow_blend
    int32_t v7 = call(f_00366D30, 0x363720, 4);
    if (v7 == 0) return ret(v7);
    i32(v7) = 0x10000003;
    i32(v7 + 8) = 0x11000000;
    i32(v7 + 0xC) = 0x50000003;
    i32(v7 + 4) = 0;
    i32(v7 + 0x10) = 0x8001;
    i32(v7 + 0x14) = 0x20000000;
    i32(v7 + 0x18) = 0x1E;
    i32(v7 + 0x1C) = 0;
    u64(v7 + 0x20) = self != 0 ? (uint64_t)((int64_t)0x80 << 0x20) | 0x29 : (uint64_t)((int64_t)0x80 << 0x20) | 0xA1;
    int32_t v32 = self == 0 ? 7 : 0xF;
    u64(v7 + 0x28) = 0x42;
    i32(v7 + 0x38) = v32;
    i32(v7 + 0x30) = v32;
    i32(v7 + 0x34) = v32;
    i32(v7 + 0x3C) = 0;
    return tail(frame, f_00366CD0, (v7 + 0x40 - v7) >> 4);
}
DECOMP_PORT(00363708, kDiffNoResult)

// GeometryStaticInit
static void decomp_003637E8(void) {
    Frame frame(0x80);
    Num r101;
    int32_t v102;
    int32_t v13 = 3;
    call(f_00119290, 0x363820, 0x4D8B68);
    i32(0x4D8760) = 0;
    i32(0x4D8794) = 0;
    i32(0x4D8770) = 0;
    int32_t v26 = 0x4D87D8;
    i32(0x4D87B0) = 0;
    int32_t v27 = 0x4D87E0;
    i32(0x4D8790) = 0;
    int32_t v28 = 0x4D87DC;
    i32(0x4D8774) = 0;
    i32(0x4D8778) = 0;
    i32(0x4D8798) = 0;
    i32(0x4D87AC) = 0;
    f32(0x4D87B4) = call_f(f_0039BD68, 0x363878, Num(0.0f));
    f32(0x4D87B8) = call_f(f_0039BB28, 0x363890, Num(0.0f));
    f32(0x4D87BC) = 0.0f;
    f32(0x4D87C0) = call_f(f_0039BD68, 0x3638A0, Num(0.08055366f));
    f32(0x4D87C4) = call_f(f_0039BB28, 0x3638AC, Num(0.08055366f));
    f32(0x4D87C8) = 0.0f;
    f32(0x4D87CC) = call_f(f_0039BD68, 0x3638BC, Num(0.16110732f));
    f32(0x4D87D0) = call_f(f_0039BB28, 0x3638C8, Num(0.16110732f));
    f32(0x4D87D4) = 0.0f;
    for (;;) {
        Num r57 = to_float(v13) * 0.08055366f;
        f32(v26) = call_f(f_0039BD68, 0x3638E8, r57);
        f32(v28) = call_f(f_0039BB28, 0x3638F4, r57);
        i32(v27) = 0;
        Num r69 = to_float(v13 + 1) * 0.08055366f;
        f32(v26 + 0xC) = call_f(f_0039BD68, 0x363918, r69);
        f32(v28 + 0xC) = call_f(f_0039BB28, 0x363924, r69);
        i32(v27 + 0xC) = 0;
        Num r81 = to_float(v13 + 2) * 0.08055366f;
        f32(v26 + 0x18) = call_f(f_0039BD68, 0x363948, r81);
        int32_t v90 = v13 + 3;
        f32(v28 + 0x18) = call_f(f_0039BB28, 0x363954, r81);
        i32(v27 + 0x18) = 0;
        v13 += 4;
        Num r93 = to_float(v90) * 0.08055366f;
        f32(v26 + 0x24) = call_f(f_0039BD68, 0x36397C, r93);
        r101 = call_f(f_0039BB28, 0x363988, r93);
        v26 += 0x30;
        f32(v28 + 0x24) = r101;
        v102 = v13 < 0x4F;
        i32(v27 + 0x24) = 0;
        v28 += 0x30;
        v27 += 0x30;
        if (v102 == 0) return ret_f(r101, v102);
    }
}
DECOMP_PORT(003637E8, kDiffFloatRet)

// GeometryOverlayGet
static void decomp_00363FA0(void) {
    return ret(i32(0x4D8C18));
}
DECOMP_PORT(00363FA0, 0)

// GeometryOverlayUse
static void decomp_00363FB0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v5 = i32(0x4D8C18);
    if (self != v5) {
        call(f_0035A528, 0x363FD8, self);
        v5 = call(f_0035E000, 0x363FE0);
        i32(0x4D8C18) = self;
    }
    return ret(v5);
}
DECOMP_PORT(00363FB0, 0)

// SpritesSendTurned
static void decomp_00364068(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v6 = i32(self + 4);
    if (v6 > 0) {
        int32_t v11 = i32(self + 0x14);
        Num r12 = f32(0x3E57B4);
        Num r14 = f32(0x3E57A8);
        i32(v11) = ((v6 + 6) & 0xFFFF) | 0x10000000;
        i32(v11 + 0xC) = 0x5000000;
        i32(v11 + 8) = 0x1000101;
        i32(v11 + 4) = 0;
        i32(frame.sp) = 0;
        f32(frame.sp + 4) = 1.0f;
        i32(frame.sp + 8) = 0;
        f32(v11 + 0x30) = r12 - r14;
        i32(v11 + 0x10) = 0;
        Num r33 = f32(0x3E57AC);
        Num r35 = f32(0x3E57B8);
        i32(v11 + 0x14) = 0;
        i32(v11 + 0x18) = 0;
        f32(v11 + 0x34) = r35 - r33;
        int32_t v45 = i32(self + 4);
        f32(v11 + 0x38) = f32(0x3E57BC) - f32(0x3E57B0);
        i32(v11 + 0x1C) = (int32_t)((uint64_t)((int64_t)((v45 + 4) & 0xFF) << 0x10) | 0x60000000 | 0xC00C000);
        Num r62 = f32(0x3E57B4);
        Num r64 = f32(0x3E57A8);
        i32(v11 + 0x20) = i32(self + 4) | 0x8000;
        f32(v11 + 0x40) = r64 + r62;
        i32(v11 + 0x24) = (int32_t)0xC02E4000u;
        Num r75 = f32(0x3E57B8);
        Num r77 = f32(0x3E57AC);
        i32(v11 + 0x2C) = 0x4124;
        v8 = v6 + 7;
        i32(v11 + 0x28) = 0x12412412;
        f32(v11 + 0x44) = r77 + r75;
        f32(v11 + 0x48) = f32(0x3E57B0) + f32(0x3E57BC);
        int32_t v91 = i32(0x4D8BB8);
        f32(v11 + 0x50) = f32(0x3E57A8) * f32(frame.sp) + f32(0x3E57AC) * f32(frame.sp + 4) + f32(0x3E57B0) * f32(frame.sp + 8);
        f32(v11 + 0x54) = f32(0x3E57B4) * f32(frame.sp) + f32(0x3E57B8) * f32(frame.sp + 4) + f32(0x3E57BC) * f32(frame.sp + 8);
        Num r104 = f32(self + 0x10);
        i32(v11 + 0x5C) = v91;
        f32(v11 + 0x58) = r104 * 0.5f;
        int32_t v109 = v11 + i32(self + 4) * 0x10 + 0x60;
        i32(v109) = (int32_t)0x1400011C;
        i32(v109 + 0xC) = 0;
        i32(v109 + 4) = 0;
        i32(v109 + 8) = 0;
    } else {
        v8 = 0;
    }
    int32_t v110 = call(f_00366CD0, 0x3642A0, v8);
    i32(self + 0x18) = 0;
    i32(self + 0x14) = 0;
    return ret(v110);
}
DECOMP_PORT(00364068, kDiffNoResult)

// SpritesSendPlain
static void decomp_00364328(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v6 = i32(self + 4);
    if (v6 > 0) {
        int32_t v11 = i32(self + 0x18);
        i32(v11 + 0xC) = 0x5000000;
        i32(v11) = ((v6 + 4) & 0xFFFF) | 0x10000000;
        i32(v11 + 8) = 0x1000101;
        i32(v11 + 4) = 0;
        i32(v11 + 0x10) = 0;
        i32(v11 + 0x14) = 0;
        i32(v11 + 0x18) = 0;
        Num r32 = f32(0x3E57B4);
        Num r35 = f32(0x3E57A8);
        i32(v11 + 0x1C) = (int32_t)((uint64_t)((int64_t)((i32(self + 4) + 2) & 0xFF) << 0x10) | 0x60000000 | 0xC00C000);
        i32(v11 + 0x20) = i32(self + 4) | 0x8000;
        i32(v11 + 0x24) = 0x60AF4000;
        i32(v11 + 0x28) = 0x434132;
        v8 = v6 + 5;
        int32_t v65 = i32(0x4D8BB8);
        f32(v11 + 0x30) = r32 - r35;
        i32(v11 + 0x2C) = v65;
        int32_t v67 = i32(0x4D8BAC);
        int32_t v68 = i32(self + 0x10);
        f32(v11 + 0x34) = f32(0x3E57B8) - f32(0x3E57AC);
        Num r79 = f32(0x3E57BC);
        Num r80 = f32(0x3E57B0);
        f32(v11 + 0x3C) = to_float(1 << ((int32_t)((uint32_t)v67 >> 4) & 0x1F)) / to_float(1 << (v68 & 0x1F));
        int32_t v82 = i32(self + 4);
        f32(v11 + 0x38) = r79 - r80;
        int32_t v85 = v11 + v82 * 0x10 + 0x40;
        i32(v85) = (int32_t)0x140000BC;
        i32(v85 + 0xC) = 0;
        i32(v85 + 4) = 0;
        i32(v85 + 8) = 0;
    } else {
        v8 = 0;
    }
    int32_t v86 = call(f_00366CD0, 0x3644E4, v8);
    i32(self + 0x1C) = 0;
    i32(self + 0x18) = 0;
    return ret(v86);
}
DECOMP_PORT(00364328, kDiffNoResult)

// SpriteFrameShift
static void decomp_00364500(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = 1;
    if (b != 4) {
        v1 = 2;
        if (b != 0x10) {
            v1 = 3;
            if (b != 0x40) return tail(f_00331DF0, 0x42A1F0 /* "sprite: invalid animated frame division (%d)" */, b);
        }
    }
    i32(self + 0x10) = v1;
    int32_t v12 = 1 << (v1 & 0x1F);
    i32(self + 0x14) = v12 - 1;
    return ret(v12 - 1);
}
DECOMP_PORT(00364500, kDiffNoResult)

// SpritesSendAnimated
static void decomp_003645B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v6 = i32(self + 4);
    if (v6 > 0) {
        int32_t v11 = i32(self + 0x10);
        i32(v11 + 0xC) = 0x5000000;
        i32(v11) = ((v6 + 5) & 0xFFFF) | 0x10000000;
        i32(v11 + 8) = 0x1000101;
        i32(v11 + 4) = 0;
        i32(v11 + 0x10) = 0;
        i32(v11 + 0x14) = 0;
        i32(v11 + 0x18) = 0;
        Num r29 = f32(0x3E57A8);
        Num r32 = f32(0x3E57B4);
        i32(v11 + 0x1C) = (int32_t)((uint64_t)((int64_t)((i32(self + 4) + 3) & 0xFF) << 0x10) | 0x60000000 | 0xC00C000);
        i32(v11 + 0x20) = i32(self + 4) | 0x8000;
        i32(v11 + 0x24) = 0x60AF4000;
        i32(v11 + 0x28) = 0x434312;
        v8 = v6 + 6;
        int32_t v65 = i32(0x4D8BB8);
        f32(v11 + 0x30) = r32 - r29;
        i32(v11 + 0x2C) = v65;
        int32_t v71 = 0x10 << ((int32_t)((uint32_t)i32(0x4D8BAC) >> 4) & 0x1F);
        f32(v11 + 0x34) = f32(0x3E57B8) - f32(0x3E57AC);
        Num r72 = f32(0x3E57B0);
        Num r73 = f32(0x3E57BC);
        i32(v11 + 0x3C) = v71;
        f32(v11 + 0x38) = r73 - r72;
        f32(v11 + 0x40) = f32(0x3E57B4) + f32(0x3E57A8);
        f32(v11 + 0x44) = f32(0x3E57B8) + f32(0x3E57AC);
        f32(v11 + 0x48) = f32(0x3E57BC) + f32(0x3E57B0);
        i32(v11 + 0x4C) = v71;
        int32_t v88 = v11 + i32(self + 4) * 0x10 + 0x50;
        i32(v88) = (int32_t)0x14000037;
        i32(v88 + 0xC) = 0;
        i32(v88 + 4) = 0;
        i32(v88 + 8) = 0;
    } else {
        v8 = 0;
    }
    int32_t v89 = call(f_00366CD0, 0x364788, v8);
    i32(self + 0x14) = 0;
    i32(self + 0x10) = 0;
    return ret(v89);
}
DECOMP_PORT(003645B8, kDiffNoResult)

// DrawFlagsGet
static void decomp_003647A0(void) {
    return ret(i32(0x4D8BC8));
}
DECOMP_PORT(003647A0, 0)
