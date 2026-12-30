// Old graphics chip: packet lists, draw settings, and the transfer to it.
// Builds packets for the old graphics chip, so it is not counted as done: it reserves room in the two packet buffers, writes the headers, sends
// models with their matrices and lights to the vector unit, and starts the transfer. It draws nothing by itself.
// Limits: two packet buffers of 32,000 bytes each, used in turn; one without room for its end stops the game with "no room".
// Files: rdtrdmg.sfx.
// Names it looks up (settings, widgets, parts): PAGE, FLUSHE, FLUSH, FLUSHA, MSCNT, dmaReport.
// Memory it takes, bytes: "dmaDrawList" 64, "vif-dma-pair" 44, "gif-dma-pair" 44, "dma-buf" 32000.
// State: 0x3E5998, 0x3E597C, 0x3E5978, 0x4D8B74, 0x4D8C3C, 0x3E599C, 0x3E59A0, 0x4D8C24, 0x4D8BC0, 0x4D8B7C.
// Called by: chip_video, chip_shapes, view, chip_textures.
// Native code around it: native_texstate.cpp, native_texture_upload.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/draw_state.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_00331DF0(void), f_00331E48(void);
void f_00335988(void), f_0035A520(void), f_00361318(void), f_00361C98(void), f_003649C0(void), f_00364A18(void), f_00364AF8(void);
void f_00364B38(void), f_00365270(void), f_00365308(void), f_00365618(void), f_00365680(void), f_00365C98(void), f_00365CC8(void);
void f_00365E00(void), f_003661F0(void), f_003664A8(void), f_003664F0(void), f_00366868(void), f_00366A70(void), f_00366CD0(void);
void f_00366EB0(void), f_00366ED0(void), f_00366F58(void), f_00366F68(void), f_00366FC0(void), f_00367070(void), f_003A3BC8(void);
void f_003A5D88(void), f_003A5ECC(void), f_003A7068(void), f_003A738C(void), f_003A778C(void), f_003A78A0(void), f_003AB680(void);
void f_003AFE60(void);
}

using namespace decomp_lang;

// VertexStride
static void decomp_003647B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(self + (b != 0 ? 2 : 3) * 0x10);
}
DECOMP_PORT(003647B0, 0)

// DrawListAddVertex
static void decomp_003647C8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    if (i32(self + 0x20) == i32(self + 0x24)) call(f_003649C0, 0x364824, self);
    int32_t v32 = i32(self + 0x20);
    i32(self + 0x20) = v32 + 1;
    call(f_00364A18, 0x364858, self, v32, c ^ 1, b, x0, x1, x2, x3, x4);
    i32(i32(self + 0xC)) = i32(self + 0x20) | 0x8000;
    if (i32(self + 0x20) != i32(self + 0x24)) {
        f32(self + 0x28) = x0;
    } else {
        if (i32(self + 0x1C) > 0) {
            call(f_00364B38, 0x3648A8, self, i32(self + 0x3C), i32(self + 0x38) & 1, Num(f32(self + 0x28)), Num(f32(self + 0x2C)), Num(f32(self + 0x30)), Num(f32(self + 0x34)), Num(f32(self + 0x38)));
            call(f_00364B38, 0x3648CC, self, b, c, x0, x1, x2, x3, x4);
        }
        f32(self + 0x28) = x0;
    }
    f32(self + 0x38) = x4;
    f32(self + 0x2C) = x1;
    f32(self + 0x30) = x2;
    f32(self + 0x34) = x3;
    i32(self + 0x3C) = b;
    i32(self + 0x38) = (i32(self + 0x38) & -2) | c;
    return ret(self + 0x28);
}
DECOMP_PORT(003647C8, kDiffNoResult)

// PacketDrawListNew
static void decomp_00364930(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v10 = call(f_0012E870, 0x364954, 0x40, 0x42A178 /* "dmaDrawList" */);
    int32_t v20 = self + quotient(self, 0x3C) * 2;
    int32_t v22 = call(f_00364AF8, 0x364978, kKeep, v20);
    i32(v10 + 0x14) = v22;
    i32(v10 + 0x10) = 0;
    int32_t v28 = call(f_0012E7D0, 0x364990, v22 * 0x10, 0x42A168 /* "DrawList data" */);
    i32(v10 + 0x1C) = v20;
    i32(v10 + 0x18) = v20;
    i32(v10) = v28;
    call(f_003649C0, 0x3649A4, v10);
    return ret(v10);
}
DECOMP_PORT(00364930, 0)

// DrawListNextBlock
static void decomp_003649C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x20) = 0;
    int32_t v8 = i32(self + 0x1C);
    int32_t v10 = 0x3C >= v8 ? v8 : 0x3C;
    i32(self + 0x24) = v10;
    call(f_00361C98, 0x3649F4, self, v10);
    int32_t v18 = i32(self + 0x1C) - i32(self + 0x24);
    i32(self + 0x1C) = v18;
    return ret(v18);
}
DECOMP_PORT(003649C0, kDiffNoResult)

// VertexWrite
static void decomp_00364A18(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t v18;
    int32_t v35;
    int32_t v20;
    int32_t v6;
    int32_t v41;
    int32_t v12;
    if (c == 0) {
        v6 = 0;
        if (b >= 2) goto L364A40;
    }
    v6 = (int32_t)0x80000000u;
L364A40:
    v12 = (int32_t)((uint32_t)d >> 1) & 0x7F7F7F7F;
    v18 = v12 + (int32_t)((uint32_t)(v12 & 0x40404040) >> 6);
    v20 = v18 & 0xFFFFFF;
    v35 = i32(self + 8);
    i32(b * 4 + i32(self + 4)) = (int32_t)((uint32_t)v20 >> 0x10) | ((v20 << 0x10) & 0xFF0000) | (v18 & 0xFF00) | v6;
    v41 = b * 0x18 + v35;
    i32(v41 + 0x14) = (int32_t)((uint32_t)v18 >> 0x18);
    i32(v41) = bits_of(x0);
    i32(v41 + 4) = bits_of(x1);
    i32(v41 + 8) = bits_of(x2);
    i32(v41 + 0xC) = bits_of(x3);
    i32(v41 + 0x10) = bits_of(x4);
    return ret(bits_of(x0));
}
DECOMP_PORT(00364A18, kDiffNoResult)

// DrawListSizeFor
static void decomp_00364AF8(void) {
    const int32_t b = arg(1);
    int32_t v11 = b * 7 + quotient(b + 0x3B, 0x3C) * 0xF;
    return ret((-1 < v11 + 0xA ? v11 + 0xA : v11 + 0xD) >> 2);
}
DECOMP_PORT(00364AF8, 0)

// DrawListAddLine
static void decomp_00364B38(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t v25 = i32(self + 0x20);
    if (v25 == i32(self + 0x24)) {
        call(f_003649C0, 0x364B94, self);
        v25 = i32(self + 0x20);
    }
    i32(self + 0x20) = v25 + 1;
    call(f_00364A18, 0x364BC8, self, v25, c ^ 1, b, x0, x1, x2, x3, x4);
    i32(i32(self + 0xC)) = i32(self + 0x20) | 0x8000;
    if (i32(self + 0x20) != i32(self + 0x24)) {
        f32(self + 0x28) = x0;
    } else {
        if (i32(self + 0x1C) > 0) {
            call(f_00364B38, 0x364C18, self, i32(self + 0x3C), i32(self + 0x38) & 1, Num(f32(self + 0x28)), Num(f32(self + 0x2C)), Num(f32(self + 0x30)), Num(f32(self + 0x34)), Num(f32(self + 0x38)));
            call(f_00364B38, 0x364C3C, self, b, c, x0, x1, x2, x3, x4);
        }
        f32(self + 0x28) = x0;
    }
    f32(self + 0x38) = x4;
    f32(self + 0x2C) = x1;
    f32(self + 0x30) = x2;
    f32(self + 0x34) = x3;
    i32(self + 0x3C) = b;
    i32(self + 0x38) = (i32(self + 0x38) & -2) | c;
    return ret(self + 0x28);
}
DECOMP_PORT(00364B38, kDiffNoResult)

// PacketDrawListInit
static void decomp_00364CA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14 = b + quotient(b, 0x3C) * 2;
    int32_t v16 = call(f_00364AF8, 0x364CD4, kKeep, v14);
    i32(self + 0x10) = 0;
    i32(self + 0x14) = v16;
    int32_t v22 = call(f_0012E7D0, 0x364CEC, v16 * 0x10, 0x42A168 /* "DrawList data" */);
    i32(self + 0x1C) = v14;
    i32(self + 0x18) = v14;
    i32(self) = v22;
    call(f_003649C0, 0x364D00, self);
    return ret(self);
}
DECOMP_PORT(00364CA0, 0)

// DrawListFinish
static void decomp_003651D8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x30);
    i32(self + 0x18) = 0;
    if (v1 == 0) return ret(v1);
    i32(i32(self + 0x34)) = i32(self + 0x24) | 0x8000;
    return tail(f_00366CD0, i32(self + 0x38));
}
DECOMP_PORT(003651D8, 0)

// ClearRectColour
static void decomp_00365208(void) {
    Frame frame(0x20);
    show_return(frame, 0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    i32(frame.sp) = h;
    return ret(call(f_00361318, 0x365228, self, b, c, d, e & 0xFF, f & 0xFF, g & 0xFF, 0xFF));
}
DECOMP_PORT(00365208, kDiffNoResult)

// ClearRectPacked
static void decomp_00365238(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    i32(frame.sp) = 1;
    return ret(call(f_00361318, 0x365264, self, b, c, d, e & 0xFF, (int32_t)((uint32_t)e >> 8) & 0xFF, (int32_t)((uint32_t)e >> 0x10) & 0xFF, 0xFF));
}
DECOMP_PORT(00365238, kDiffNoResult)

// DrawStatesAllDirty
static void decomp_00365270(void) {
    draw_state::changed() = 0x1FFFFF;
    return ret(0x1FFFFF);
}
DECOMP_PORT(00365270, 0)

// LightingSwitch
static void decomp_00365288(void) {
    const int32_t self = arg(0);
    if (self == 0) {
        i32(0x4D8BC0) = 0;
        return ret(0x4E0000);
    }
    i32(0x4D8BC0) = 0x200;
    return ret(0x200);
}
DECOMP_PORT(00365288, kDiffNoResult)

// LodBiasSet
static void decomp_00365308(void) {
    const Num x0 = arg_f(0);
    const Num before = f32(0x4D8BB4);  // the callers put it back when they are done
    f32(0x4D8BB4) = x0;
    int32_t v12 = to_int(x0 * 16.0f - 1000.0f) & 0xFFFF;
    int32_t v14 = v12 | (v12 << 0x10);
    i32(0x4D8BB8) = v14;
    return ret_f(before, v14);
}
DECOMP_PORT_INSIDE(00365308, kDiffFloatRet)

// AlphaTestSet
static void decomp_00365350(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v11;
    if (self == i32(0x4D8B9C) && c == i32(0x4D8BA0) && b == i32(0x4D8BA4)) {
        v11 = i32(0x4D8BA8);
        if (d == v11) return ret(v11);
    }
    i32(0x4D8B9C) = self;
    v11 = draw_state::changed() | 0x40000;
    i32(0x4D8BA0) = c;
    i32(0x4D8BA4) = b;
    i32(0x4D8BA8) = d;
    draw_state::changed() = v11;
    return ret(v11);
}
DECOMP_PORT(00365350, kDiffNoResult)

// TextureClampSet
static void decomp_003653C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v6 = draw_state::changed() | 0x20000;
    i32(0x4D8B90) = self;
    i32(0x4D8B94) = b;
    i32(0x4D8B98) = c;
    draw_state::changed() = v6;
    return ret(v6);
}
DECOMP_PORT(003653C8, kDiffNoResult)

// EnvironmentMapStrength
static void decomp_00365478(void) {
    Frame frame(0x10);
    int32_t v3 = i32(0x4D8750);
    if (v3 == 0) {
        i32(0x4D8750) = 1;
        v3 = call(f_00331E48, 0x3654A8, 0x42A118, 0x42A120 /* "geom: envmap intensity not hooked up" */);
    }
    return ret(v3);
}
DECOMP_PORT(00365478, 0)

// DepthWriteSet
static void decomp_003654B8(void) {
    const int32_t self = arg(0);
    int32_t v1 = draw_state::writes_depth();
    if (self != v1) {
        draw_state::writes_depth() = self;
        v1 = draw_state::changed() | 0x4000;
        draw_state::changed() = v1;
    }
    return ret(v1);
}
DECOMP_PORT(003654B8, 0)

// AlphaSet
static void decomp_00365510(void) {
    Frame frame(0x10);
    const Num x0 = arg_f(0);
    int32_t v10 = call(f_003A3BC8, 0x365528, Num(x0 * 128.0f)) & 0xFF;
    i32(0x4D8BC4) = v10;
    return ret(v10);
}
DECOMP_PORT(00365510, 0)

// GeometryStateReset
static void decomp_00365550(void) {
    Frame frame(0x10);
    call(f_00365270, 0x365560);
    i32(0x4D8B70) = 0;
    return ret(0x4E0000);
}
DECOMP_PORT(00365550, kDiffNoResult)

// GsStateReset
static void decomp_00365578(void) {
    Frame frame(0x20);
    call(f_00365270, 0x36558C);
    i32(0x4D8B78) = 1;
    draw_state::writes_depth() = 1;
    i32(0x4D8BC0) = 1;
    i32(0x4D8BC4) = 0x80;
    i32(0x4D8BB0) = 0;
    i32(0x4D8BAC) = 0;
    call(f_00365308, 0x3655CC, Num(1.0f));
    i32(0x4D8BBC) = 1;
    draw_state::changed() = 0x1FFFFF;
    i32(0x4D8BFC) = 0;
    i32(0x4D8C18) = 0;
    return ret(0x1FFFFF);
}
DECOMP_PORT_INSIDE(00365578, kDiffNoResult)

// PacketDebugMissing
static void decomp_00365608(void) {
    return tail(f_00331DF0, 0x42A220 /* "debug dma doesn't exist" */);
}
DECOMP_PORT(00365608, 0)

// DmaListEnd
static void decomp_00365618(void) {
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v5 = i32(self + 0x28) * 0x14;
    int32_t v6 = v5 + self;
    int32_t v7 = i32(v6 + 8);
    if (v7 >= i32(v6 + 0x10)) {
        v13 = 0;
    } else {
        i32(v6 + 8) = v7 + 1;
        v13 = i32(v6 + 4) + v7 * 0x10;
        if (v13 != 0) {
            u64(v13) = u64(0x3E5980);
            u64(v13 + 8) = u64(0x3E5988);
            return ret(0x3E5980);
        }
    }
    return tail(f_00331DF0, 0x42A2B8 /* "dma: no room for end tag" */, v13, v5);
}
DECOMP_PORT(00365618, kDiffNoResult)

// PacketBufferEndTag
static void decomp_00365680(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = i32(self + 0x28) * 0x14;
    int32_t v6 = v5 + self;
    int32_t v7 = i32(v6 + 8);
    if (v7 < i32(v6 + 0x10)) {
        i32(v6 + 8) = v7 + 1;
        int32_t v13 = i32(v6 + 4) + v7 * 0x10;
        if (v13 != 0) {
            uint64_t v15 = u64(b);
            u64(v13) = v15;
            u64(v13 + 8) = u64(b + 8);
            return ret(v15);
        }
    }
    return tail(f_00331DF0, 0x42A2D8 /* "dma: no room for custom end tag" */, b, v6, v5);
}
DECOMP_PORT(00365680, kDiffNoResult)

// PacketBuffersBegin
static void decomp_003656E0(void) {
    Frame frame(0xA0);
    int32_t v21 = call(f_0012E870, 0x365734, 0x2C, 0x42A2F8 /* "vif-dma-pair" */);
    call(f_00366FC0, 0x365748, v21, 0);
    call(f_00366FC0, 0x365754, v21 + 0x14, 0);
    int32_t v41 = call(f_0012E7D0, 0x36576C, 0x400000 /* "rdtrdmg.sfx" */, 0x42A258 /* "dma-buf" */);
    i32(v21 + 4) = v41;
    i32(v21) = v41;
    i32(v21 + 8) = 0;
    i32(v21 + 0xC) = 0x40000;
    i32(v21 + 0x10) = 0x40000;
    int32_t v47 = call(f_0012E7D0, 0x365790, 0x400000 /* "rdtrdmg.sfx" */, 0x42A258 /* "dma-buf" */);
    i32(v21 + 0x24) = 0x40000;
    i32(v21 + 0x14) = v47;
    i32(v21 + 0x1C) = 0;
    i32(v21 + 0x20) = 0x40000;
    draw_state::packets() = v21;
    i32(v21 + 0x18) = v47;
    i32(v21 + 0x28) = 0;
    int32_t v52 = call(f_0012E870, 0x3657B8, 0x2C, 0x42A308 /* "gif-dma-pair" */);
    call(f_00366FC0, 0x3657CC, v52, 0);
    call(f_00366FC0, 0x3657D8, v52 + 0x14, 0);
    int32_t v69 = call(f_0012E7D0, 0x3657E4, 0x7D00, 0x42A258 /* "dma-buf" */);
    i32(v52 + 0xC) = 0x7D0;
    i32(v52 + 0x10) = 0x7D0;
    i32(v52 + 4) = v69;
    i32(v52) = v69;
    i32(v52 + 8) = 0;
    int32_t v74 = call(f_0012E7D0, 0x365804, 0x7D00, 0x42A258 /* "dma-buf" */);
    i32(v52 + 0x24) = 0x7D0;
    i32(v52 + 0x20) = 0x7D0;
    i32(v52 + 0x14) = v74;
    i32(v52 + 0x1C) = 0;
    i32(0x3E5980) = 0x70000000;
    draw_state::picture_packets() = v52;
    i32(v52 + 0x18) = v74;
    i32(0x3E5984) = 0;
    i32(v52 + 0x28) = 0;
    i32(0x3E598C) = 0;
    i32(0x3E5988) = 0;
    return ret(v74);
}
DECOMP_PORT(003656E0, kDiffNoResult)

// PictureBuffersSwap
static void decomp_00365868(void) {
    return tail(f_00366EB0, draw_state::picture_packets());
}
DECOMP_PORT(00365868, kDiffNoResult)

// DmaBankCompletionFence
static void decomp_00365878(void) {
    int32_t v2 = draw_state::picture_packets();
    int32_t v7 = i32(v2 + 0x28) * 0x14 + v2;
    int32_t v8 = i32(v7 + 8);
    if (i32(v7 + 0x10) >= v8 + 3) {
        int32_t v14 = i32(v7 + 4) + v8 * 0x10;
        if (v14 != 0) {
            i32(v14 + 0x10) = 0x8000;
            i32(v14) = 0x10000001;
            i32(v14 + 4) = 0;
            i32(v14 + 8) = 0;
            i32(v14 + 0xC) = 0;
            i32(v14 + 0x14) = 0x10000000;
            i32(v14 + 0x18) = 0xE;
            i32(v14 + 0x1C) = 0;
            int32_t v22 = draw_state::picture_packets();
            int32_t v27 = i32(v22 + 0x28) * 0x14 + v22;
            int32_t v28 = i32(v27 + 8);
            if (i32(v27 + 0x10) >= v28 + 3) if (i32(v27 + 4) + v28 * 0x10 != 0) i32(v27 + 8) = i32(v27 + 8) + 2;
        }
    }
    return tail(f_00365618, draw_state::picture_packets());
}
DECOMP_PORT_INSIDE(00365878, kDiffNoResult)

// dmaTrace
static void decomp_00365948(void) {
    const int32_t self = arg(0);
    int32_t v2 = draw_state::packets();
    int32_t v11 = i32(v2 + 0x28) * 0x14 + v2;
    int32_t v12 = i32(v11 + 8);
    int32_t v16 = 0;
    if (i32(v11 + 0x10) >= v12 + 1) v16 = i32(v11 + 4) + v12 * 0x10;
    int32_t v21 = draw_state::picture_packets();
    int32_t v26 = i32(v21 + 0x28) * 0x14 + v21;
    int32_t v27 = i32(v26 + 8);
    int32_t v31 = 0;
    if (i32(v26 + 0x10) >= v27 + 1) v31 = i32(v26 + 4) + v27 * 0x10;
    return tail(f_00331E48, 0x42A348 /* "dmaTrace(%s): V 0x%x  G 0x%x" */, self, v16, v31, self, 0x42A348 /* "dmaTrace(%s): V 0x%x  G 0x%x" */);
}
DECOMP_PORT(00365948, 0)

// GeometryBuffersSwap
static void decomp_003659D8(void) {
    return tail(f_00366EB0, draw_state::packets());
}
DECOMP_PORT(003659D8, 0)

// GeometryBuffersEndTag
static void decomp_003659E8(void) {
    return tail(f_00365680, draw_state::packets(), 0x3E5900);
}
DECOMP_PORT(003659E8, kDiffNoResult)

// PacketsWaitDone
static void decomp_00365A00(void) {
    Frame frame(0x50);
    int32_t v59;
    if (i32(0x4D8C3C) != 0) {
        call(f_00331E48, 0x365A30, 0x42A368);
        int32_t v16 = 0x2FAF080;
        if (i32(0x4D8C3C) != 0) {
            int32_t v20 = i32(0x4D8C3C);
            for (;;) {
                --v16;
                if (v20 == 0 || v16 <= 0) break;
            }
        }
        if (v16 <= 0) {
            call(f_00331E48, 0x365A84, 0x42A398 /* "dma: timed out waiting for vif_kick_ptr to be null" */);
            call(f_00366868, 0x365A8C);
            call(f_00331DF0, 0x365A98, 0x42A3D0 /* "dma: timed out" */);
        }
    }
    call(f_003AFE60, 0x365AB4, 0);
    int32_t v38 = draw_state::packets();
    int32_t v40 = draw_state::picture_packets();
    int32_t v53 = i32(i32(v40 + 0x28) * 0x14 + v40 + 8);
    i32(0x4D8C3C) = i32(i32(v38 + 0x28) * 0x14 + v38);
    if (v53 <= 0) {
        v59 = 0;
    } else {
        v59 = i32(i32(v40 + 0x28) * 0x14 + v40);
    }
    int32_t v60 = draw_state::packets();
    int32_t v62 = draw_state::picture_packets();
    int32_t v64 = i32(v60 + 0x28);
    i32(0x4D8C40) = v59;
    i32(v60 + 0x28) = 1 - v64;
    i32(v62 + 0x28) = 1 - i32(v62 + 0x28);
    call(f_00366F58, 0x365B40, i32(v60 + 0x28) * 0x14 + v60);
    int32_t v76 = draw_state::picture_packets();
    return tail(frame, f_00366F58, i32(v76 + 0x28) * 0x14 + v76);
}
DECOMP_PORT(00365A00, kDiffNoResult)

// PacketsWaitShort
static void decomp_00365B70(void) {
    i32(0x4D8C24) = 0x1388;
    if (i32(0x4D8C24) > 0) {
        for (;;) {
            i32(0x4D8C24) = i32(0x4D8C24) - 1;
            if (i32(0x4D8C24) <= 0) break;
        }
    }
    i32(0x10003010) = i32(0x10003010) | 4;
    q128(0x10005000) = q128(0x3E5940);
    int32_t v18 = i32(0x4D8C40);
    if (v18 != 0) {
        i32(0x1000E010) = 4;
        i32(0x1000A020) = 0;
        i32(0x1000A030) = v18 & (int32_t)0xEFFFFFFFu;
        i32(0x1000A000) = 0x105;
        i32(0x4D8C40) = 0;
    }
    int32_t v32 = i32(0x4D8C3C);
    int32_t v33 = 0x10000000;
    if (v32 != 0) {
        i32(v33 | 0xE010) = 2;
        i32(0x10009020) = 0;
        i32(0x10009030) = v32 & (int32_t)0xEFFFFFFFu;
        v33 = 0x10009000;
        i32(0x10009000) = 0x1C5;
        i32(0x4D8C3C) = 0;
    }
    return ret(v33);
}
DECOMP_PORT(00365B70, kDiffNoResult)

// PacketPrintLine
static void decomp_00365C98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(0x3E5950) != 0) return ret(0x3E0000);
    return tail(f_00331E48, 0x42A3E0 /* "%08p : %08x %s" */, self, i32(self), b);
}
DECOMP_PORT(00365C98, kDiffNoResult)

// PacketPrintUnpack
static void decomp_00365CC8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t h = arg(7);
    int32_t v30;
    int32_t v54;
    int32_t v4 = (int32_t)((uint32_t)self >> 0x18);
    int32_t v11 = (v4 & 0x60) == 0x60;
    if (v11 != 0) {
        int32_t v14 = v4 & 3;
        int32_t v16 = (int32_t)((uint32_t)(v4 & 0xFF) >> 2) & 3;
        uint64_t v19 = u64(0x42A470);
        uint64_t v20 = u64(0x42A478);
        u64(frame.sp) = v19;
        u64(frame.sp + 8) = v20;
        if (v14 != 3) {
            v30 = (v16 + 1) * i32(frame.sp + v14 * 4);
        } else {
            if (v16 != v14) {
                call(f_00331E48, 0x365D4C, 0x42A480 /* "parse failure, unpack code %8.8x" */, self, v19, self, v20);
                i32(0x3E5998) = 2;
                return ret(v11);
            }
            v30 = 0x10;
        }
        int32_t v39 = (int32_t)((uint32_t)self >> 0x10) & 0xFF;
        int32_t v43 = v39 * v30;
        if ((self & 0x8000) == 0) {
            v54 = 0x42A4C8 /* " ABS" */;
        } else {
            v54 = 0x42A4C0 /* "PAGE" */;
        }
        call(f_00366A70, 0x365DD4, 0x3E5998, 0x42A4A8 /* "UNPACK[%s:%3.3dx%d]" */, v54, self & 0x3FF, v39, 0x3E5998, 0x42A4A8 /* "UNPACK[%s:%3.3dx%d]" */, h);
        i32(0x3E599C) = (-1 < v43 + 0x1F ? v43 + 0x1F : v43 + 0x3E) >> 5;
        i32(0x3E5998) = 1;
    }
    return ret(v11);
}
DECOMP_PORT(00365CC8, 0)

// PacketPrintCode
static void decomp_00365E00(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v8;
    int32_t v12;
    int32_t v16;
    int32_t v26;
    int32_t v28;
    int32_t v33;
    int32_t v48;
    v8 = i32(0x3E5998);
    if (v8 == 1) {
        v12 = i32(0x3E599C) - 1;
        i32(0x3E599C) = v12;
        if (v12 == 0) i32(0x3E5998) = 0;
    } else {
        v12 = v8 < 2;
        if (v12 == 0) {
            v12 = 2;
            if (v8 == 2) return tail(frame, f_00366A70, 0x3E5998, 0x42A4D0 /* "%8.8x" */, self, d, e, f, g, h);
        } else {
            if (v8 == 0) {
                v16 = (int32_t)((uint32_t)self >> 0x18) & 0x7F;
                if ((uint32_t)v16 < (uint32_t)0x52) {
                    if (v16 == 0) return tail(frame, f_00366A70, 0x3E5998, 0x42A4D8 /* "NOP(0x%x)" */, self & 0xFFFF, d, e, f, g, h);
                    if (v16 == 1) return tail(frame, f_00366A70, 0x3E5998, 0x42A4E8 /* "STCYCL(%d,%d)" */, (int32_t)((uint32_t)self >> 8) & 0xFF, self & 0xFF, e, f, g, h);
                    if (v16 == 2) return tail(frame, f_00366A70, 0x3E5998, 0x42A4F8 /* "OFFSET(%d)" */, self & 0x3FF, d, e, f, g, h);
                    if (v16 == 3) return tail(frame, f_00366A70, 0x3E5998, 0x42A508 /* "BASE(%d)" */, self & 0x3FF, d, e, f, g, h);
                    if (v16 == 4) return tail(frame, f_00366A70, 0x3E5998, 0x42A518 /* "ITOP(%d)" */, self & 0x3FF, d, e, f, g, h);
                    if (v16 == 5) return tail(frame, f_00366A70, 0x3E5998, 0x42A528 /* "STMOD(%d)" */, self & 3, d, e, f, g, h);
                    if (v16 == 6) return tail(frame, f_00366A70, 0x3E5998, 0x42A538 /* "MSKPATH3(%d)" */, (int32_t)((uint32_t)self >> 0xF) & 1, d, e, f, g, h);
                    if (v16 == 7) return tail(frame, f_00366A70, 0x3E5998, 0x42A548 /* "MARK(0x%x)" */, self & 0xFF, d, e, f, g, h);
                    if (v16 == 0x10) return tail(frame, f_00366A70, 0x3E5998, 0x42A558 /* "FLUSHE" */, c, d, e, f, g, h);
                    if (v16 == 0x11) return tail(frame, f_00366A70, 0x3E5998, 0x42A560 /* "FLUSH" */, c, d, e, f, g, h);
                    if (v16 == 0x13) return tail(frame, f_00366A70, 0x3E5998, 0x42A568 /* "FLUSHA" */, c, d, e, f, g, h);
                    if (v16 == 0x14) return tail(frame, f_00366A70, 0x3E5998, 0x42A570 /* "MSCAL(%d)" */, self & 0xFFFF, d, e, f, g, h);
                    if (v16 == 0x15) return tail(frame, f_00366A70, 0x3E5998, 0x42A580 /* "MSCALF(%d)" */, self & 0xFFFF, d, e, f, g, h);
                    if (v16 == 0x17) return tail(frame, f_00366A70, 0x3E5998, 0x42A590 /* "MSCNT" */, c, d, e, f, g, h);
                    if (v16 == 0x20) {
                        call(f_00366A70, 0x3660DC, 0x3E5998, 0x42A598 /* "MASK[1]" */, c, d, e, f, g, h);
                        v12 = 1;
                        i32(0x3E5998) = 1;
                        i32(0x3E599C) = 1;
                        return ret(v12);
                    }
                    if (v16 == 0x30) {
                        v48 = 0x42A5A0 /* "ROW[4]" */;
                    } else {
                        if (v16 != 0x31) {
                            if (v16 == 0x4A) {
                                v33 = (int32_t)((uint32_t)self >> 0x10) & 0xFF;
                                v26 = (v33 == 0 ? 0x100 : v33) * 2;
                                v28 = 0x42A5B0 /* "MPG[%d]" */;
                            } else if (v16 == 0x50) {
                                v26 = (self & 0xFF) * 4;
                                v28 = 0x42A5B8 /* "DIRECT[%d]" */;
                            } else {
                                if (v16 != 0x51) goto L366190;
                                v26 = (self & 0xFF) * 4;
                                v28 = 0x42A5C8 /* "DIRECTHL[%d]" */;
                            }
                            call(f_00366A70, 0x366180, 0x3E5998, v28, v26, d, e, f, g, h);
                            v12 = 1;
                            i32(0x3E599C) = v26;
                            i32(0x3E5998) = 1;
                            return ret(v12);
                        }
                        v48 = 0x42A5A8 /* "COL[4]" */;
                    }
                    call(f_00366A70, 0x366110, 0x3E5998, v48, c, d, e, f, g, h);
                    v12 = 4;
                    i32(0x3E599C) = 4;
                    i32(0x3E5998) = 1;
                    return ret(v12);
                }
L366190:
                v12 = call(f_00365CC8, 0x366198, self, kKeep, kKeep, kKeep, kKeep, kKeep, kKeep, h);
                if (v12 == 0) return tail(frame, f_00366A70, 0x3E5998, 0x42A5D8 /* "UNK:0x%8.8X" */, self);
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(00365E00, kDiffNoResult)

// PacketPrintChain
static void decomp_003661F0(void) {
    Frame frame(0x1A0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v22;
    int32_t v113;
    int32_t v142;
    int32_t v5 = b;
    int32_t v8 = self;
    for (;;) {
        int32_t v17 = i32(v8);
        if (v17 == (int32_t)0xE3E3E3E3u) {
            v22 = call(f_00331E48, 0x366390, 0x42A738 /* " --hey! got e3's" */);
            break;
        }
        int32_t v29 = (int32_t)((uint32_t)v17 >> 0x1C) & 7;
        if (i32(0x4D8C70) != 0) {
            call(f_003A5ECC, 0x3663BC, 0x4D8C4C, 0x4D8C48, 0x24);
            i32(0x4D8C48) = v8;
            v17 = i32(v8);
        }
        int32_t v39 = v17 & 0xFFFF;
        int32_t v45 = i32(v8 + 4);
        call(f_003A7068, 0x3663F8, frame.sp, 0x42A790 /* "%-8s (%d qw)" */, i32(v29 * 4 + 0x3E5958), v39);
        call(f_00365C98, 0x366408, v8, frame.sp);
        call(f_00365C98, 0x36641C, v8 + 4, 0x42A450);
        call(f_00365E00, 0x366424, i32(v8 + 8));
        call(f_00365E00, 0x36642C, i32(v8 + 0xC));
        int32_t v86 = i32(0x3E5998);
        if (i8(0x3E59A0) != 0) {
            call(f_00335988, 0x366440, 5);
            call(f_00331E48, 0x366450, 0x42A288, 0x3E59A0);
            i8(0x3E59A0) = 0;
            v86 = i32(0x3E5998);
        }
        if (v86 == 2) i32(0x3E5998) = 0;
        v22 = 5;
        if ((uint32_t)(v29 - 6) < (uint32_t)2) break;
        int32_t v103 = v29 - 3;
        if (v29 == v22) {
            call(f_003661F0, 0x366240, v45, 0x989680);
            v103 = v29 - 3;
        }
        int32_t v111 = v39 * 4;
        if ((uint32_t)v103 >= (uint32_t)2) {
            int32_t v143 = v8 + 0x10;
            int32_t j = 0;
            if (v111 == 0) {
                v113 = v5 - 1;
                v142 = v39 * 0x10;
            } else {
                v113 = v5 - 1;
                v142 = v39 * 0x10;
                int32_t v145 = j * 4;
                for (;;) {
                    ++j;
                    call(f_00365E00, 0x3662F8, i32(v145 + v143));
                    v145 = j * 4;
                    if (j >= v111) break;
                }
            }
            int32_t v156 = i32(0x3E5998);
            if (i8(0x3E59A0) != 0) {
                call(f_00335988, 0x36632C, 5);
                call(f_00331E48, 0x36633C, 0x42A288, 0x3E59A0);
                i8(0x3E59A0) = 0;
                v156 = i32(0x3E5998);
            }
            if (v156 == 2) i32(0x3E5998) = 0;
        } else {
            int32_t i = 0;
            if (v111 == 0) {
                v113 = v5 - 1;
            } else {
                v113 = v5 - 1;
                int32_t v114 = i * 4;
                for (;;) {
                    ++i;
                    call(f_00365E00, 0x366270, i32(v114 + v45));
                    v114 = i * 4;
                    if (i >= v111) break;
                }
            }
            int32_t v130 = i32(0x3E5998);
            if (i8(0x3E59A0) != 0) {
                call(f_00335988, 0x3662A0, 5);
                call(f_00331E48, 0x3662B0, 0x42A288, 0x3E59A0);
                i8(0x3E59A0) = 0;
                v130 = i32(0x3E5998);
            }
            if (v130 == 2) i32(0x3E5998) = 0;
            v39 = 0;
            v142 = 0;
        }
        v22 = v142 + 0x10;
        v5 = v113 - v39;
        v8 += v22;
        if (v5 <= 0) break;
        v22 = 0x4E0000;
        if (v8 == i32(0x4D8C74)) break;
    }
    return ret(v22);
}
DECOMP_PORT(003661F0, kDiffNoResult)

// PacketPrintNamedChain
static void decomp_003664A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00331E48, 0x3664D4, 0x42A7A0 /* "%s chain: 0x%p" */, self, b);
    return tail(frame, f_003661F0, b, c);
}
DECOMP_PORT(003664A8, kDiffNoResult)

// PacketPrintStates
static void decomp_003664F0(void) {
    Frame frame(0x320);
    int32_t v14;
    int32_t v16;
    int32_t v18;
    int32_t v20;
    int32_t v22;
    uint64_t v25;
    uint64_t v26;
    uint64_t v28;
    uint64_t v29;
    int32_t v31;
    int32_t v32;
    int32_t v33;
    int32_t v43;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t v60;
    int32_t v69;
    int32_t v70;
    int32_t v76;
    int32_t v79;
    int32_t v82;
    uint64_t v85;
    uint64_t v86;
    uint64_t v88;
    uint64_t v89;
    int32_t v91;
    int32_t v92;
    int32_t v93;
    int32_t v103;
    int32_t v108;
    int32_t v109;
    int32_t v110;
    int32_t v120;
    v14 = 1;
    v16 = frame.sp + 0x200;
    v18 = 0xB;
    v20 = frame.sp;
    v22 = i32(0x10003020);
    v25 = u64(0x42A810);
    v26 = u64(0x42A818);
    u64(frame.sp + 0x200) = u64(0x42A808);
    u64(frame.sp + 0x208) = v25;
    u64(frame.sp + 0x210) = v26;
    v28 = u64(0x42A828);
    v29 = u64(0x42A830);
    u64(frame.sp + 0x218) = u64(0x42A820);
    u64(frame.sp + 0x220) = v28;
    u64(frame.sp + 0x228) = v29;
    i8(frame.sp) = 0;
    i32(frame.sp + 0x270) = frame.sp + 0x230;
    v31 = v22;
    for (;;) {
        v32 = i32(v16);
        if (v32 == 0) {
            v48 = v14 + 1;
        } else {
            v33 = 2 << (v14 & 0x1F);
            if (v14 != 1) {
                i8(v20) = u8(v32 + (v31 & (v33 - 1)));
                v43 = v20 + 1;
            } else {
                if ((v31 & 1) == 0) {
                    v31 = (int32_t)((uint32_t)v31 >> (v14 & 0x1F));
                    goto L366620;
                }
                call(f_003A778C, 0x3665E8, v20, v32);
                v43 = v20 + call(f_003A78A0, 0x3665F0, i32(v16));
            }
            i8(v43) = 0x20;
            v20 = v43 + 1;
            i8(v20) = 0;
            v31 = (int32_t)((uint32_t)v31 >> (v14 & 0x1F));
L366620:
            v48 = 1;
        }
        v49 = i32(v16 + 4);
        if (v49 == 0) {
            v14 = v48 + 1;
        } else {
            v50 = 2 << (v48 & 0x1F);
            if (v48 != 1) {
                i8(v20) = u8(v49 + (v31 & (v50 - 1)));
                v60 = v20 + 1;
            } else {
                if ((v31 & 1) == 0) {
                    v31 = (int32_t)((uint32_t)v31 >> (v48 & 0x1F));
                    goto L366684;
                }
                call(f_003A778C, 0x36664C, v20, v49);
                v60 = v20 + call(f_003A78A0, 0x366654, i32(v16 + 4));
            }
            i8(v60) = 0x20;
            v20 = v60 + 1;
            i8(v20) = 0;
            v31 = (int32_t)((uint32_t)v31 >> (v48 & 0x1F));
L366684:
            v14 = 1;
        }
        v18 -= 2;
        v16 += 8;
        if (v18 < 0) {
            v69 = i32(frame.sp + 0x270);
            v70 = 1;
            call(f_00331E48, 0x3666B0, 0x42A838 /* "GIF_STAT: %08x %s" */, v22, frame.sp);
            v76 = frame.sp;
            v79 = i32(0x10003C00);
            v82 = 0xD;
            v85 = u64(0x42A8B0);
            v86 = u64(0x42A8B8);
            u64(frame.sp + 0x230) = u64(0x42A8A8);
            u64(frame.sp + 0x238) = v85;
            u64(frame.sp + 0x240) = v86;
            v88 = u64(0x42A8C8);
            v89 = u64(0x42A8D0);
            u64(frame.sp + 0x248) = u64(0x42A8C0);
            u64(frame.sp + 0x250) = v88;
            u64(frame.sp + 0x258) = v89;
            u64(frame.sp + 0x260) = u64(0x42A8D8);
            v91 = v79;
            i8(frame.sp) = 0;
            for (;;) {
                v92 = i32(v69);
                if (v92 == 0) {
                    v108 = v70 + 1;
                } else {
                    v93 = 2 << (v70 & 0x1F);
                    if (v70 != 1) {
                        i8(v76) = u8(v92 + (v91 & (v93 - 1)));
                        v103 = v76 + 1;
                    } else {
                        if ((v91 & 1) == 0) {
                            v91 = (int32_t)((uint32_t)v91 >> (v70 & 0x1F));
                            goto L3667B0;
                        }
                        call(f_003A778C, 0x366778, v76, v92);
                        v103 = v76 + call(f_003A78A0, 0x366780, i32(v69));
                    }
                    i8(v103) = 0x20;
                    v76 = v103 + 1;
                    i8(v76) = 0;
                    v91 = (int32_t)((uint32_t)v91 >> (v70 & 0x1F));
L3667B0:
                    v108 = 1;
                }
                v109 = i32(v69 + 4);
                if (v109 == 0) {
                    v70 = v108 + 1;
                } else {
                    v110 = 2 << (v108 & 0x1F);
                    if (v108 != 1) {
                        i8(v76) = u8(v109 + (v91 & (v110 - 1)));
                        v120 = v76 + 1;
                    } else {
                        if ((v91 & 1) == 0) {
                            v91 = (int32_t)((uint32_t)v91 >> (v108 & 0x1F));
                            goto L366814;
                        }
                        call(f_003A778C, 0x3667DC, v76, v109);
                        v120 = v76 + call(f_003A78A0, 0x3667E4, i32(v69 + 4));
                    }
                    i8(v120) = 0x20;
                    v76 = v120 + 1;
                    i8(v76) = 0;
                    v91 = (int32_t)((uint32_t)v91 >> (v108 & 0x1F));
L366814:
                    v70 = 1;
                }
                v82 -= 2;
                v69 += 8;
                if (v82 < 0) return ret(call(f_00331E48, 0x366838, 0x42A8E0 /* "VIF1_STAT: %08x %s" */, v79, frame.sp));
            }
        }
    }
}
DECOMP_PORT(003664F0, kDiffNoResult)

// PacketReport
static void decomp_00366868(void) {
    Frame frame(0x40);
    i32(0x10003000) = 8;
    call(f_003AFE60, 0x36689C, 0);
    call(f_0035A520, 0x3668A4);
    call(f_00331E48, 0x3668B0, 0x42A8F8);
    call(f_00331E48, 0x3668DC, 0x42A930 /* " D1_CHCR=%08x  D1_TADR=%08x  D1_MADR=%08x" */, i32(0x10009000), i32(0x10009030), i32(0x10009010));
    call(f_00331E48, 0x36690C, 0x42A960 /* " D2_CHCR=%08x  D2_TADR=%08x  D2_MADR=%08x" */, i32(0x1000A000), i32(0x1000A030), i32(0x1000A010));
    call(f_003664F0, 0x366914);
    call(f_00331E48, 0x366930, 0x42A990 /* " VIF1_CODE=%08x" */, i32(0x10003C80));
    call(f_00331E48, 0x36694C, 0x42A9A0 /* " VIF1_ERR=%08x" */, i32(0x10003C20));
    call(f_00331E48, 0x366968, 0x42A9B0 /* " GIFCNT:%08x" */, i32(0x10003080));
    call(f_00331E48, 0x366980, 0x42A9C0 /* " GIFTAG:%08x" */, i32(0x10003040));
    call(f_00331E48, 0x366998, 0x42A9C0 /* " GIFTAG:%08x" */, i32(0x10003050));
    call(f_00331E48, 0x3669B0, 0x42A9C0 /* " GIFTAG:%08x" */, i32(0x10003060));
    call(f_00331E48, 0x3669C8, 0x42A9C0 /* " GIFTAG:%08x" */, i32(0x10003070));
    call(f_00331E48, 0x3669E4, 0x42A9D0 /* " last_gif_dma = %p, last_gif_cur = 0x%x" */, i32(0x4D8C34), i32(0x4D8C38));
    call(f_00331E48, 0x3669EC, 0x42A8F8);
    return tail(frame, f_003664A8, 0x42A9F8 /* "whole chain" */, i32(0x4D8C30), 0x989680);
}
DECOMP_PORT(00366868, kDiffNoResult)

// PacketReportShort
static void decomp_00366A20(void) {
    return tail(f_00331E48, 0x42AA30 /* "dmaReport" */);
}
DECOMP_PORT(00366A20, 0)

// PacketDebugStop1
static void decomp_00366A30(void) {
    return tail(f_00331DF0, 0x42AA40 /* "did dmaDebugVIF" */);
}
DECOMP_PORT(00366A30, 0)

// PacketDebugStop2
static void decomp_00366A40(void) {
    return tail(f_00331DF0, 0x42AA50 /* "did dmaDebugGIF" */);
}
DECOMP_PORT(00366A40, 0)

// ChipPacketsStaticInit
static void decomp_00366A50(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x366A64, 0x4D8C28));
}
DECOMP_PORT(00366A50, 0)

// PacketPrintf
static void decomp_00366A70(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    int32_t v64;
    int32_t v39;
    u64(frame.sp + 0xE0) = c;
    u64(frame.sp + 0xE8) = d;
    u64(frame.sp + 0xF0) = e;
    u64(frame.sp + 0xF8) = f;
    u64(frame.sp + 0x100) = g;
    u64(frame.sp + 0x108) = h;
    call(f_003AB680, 0x366AB8, frame.sp, b, frame.sp + 0xE0);
    int32_t length = call(f_003A78A0, 0x366AC0, frame.sp);
    if ((uint32_t)(length + call(f_003A78A0, 0x366ACC, self + 8)) < (uint32_t)0x45) {
        v39 = i8(self + 8);
    } else {
        call(f_00367070, 0x366AE4, self);
        v39 = i8(self + 8);
    }
    if (v39 == 0) {
        int32_t v49 = i8(0x42A45C);
        int32_t v50 = i8(0x42A45D);
        i32(self + 8) = i32(0x42A458 /* "VIF: " */);
        i8(self + 0xC) = v49;
        i8(self + 0xD) = v50;
    } else {
        call(f_003A738C, 0x366AFC, self + 8, 0x42A450);
    }
    int32_t length2 = call(f_003A78A0, 0x366B34, frame.sp);
    if ((uint32_t)(length2 + call(f_003A78A0, 0x366B40, self + 8)) >= (uint32_t)0x46) {
        v64 = 0x430000;
        int32_t v70 = i8(0x42A468);
        int32_t v71 = i8(0x42A469);
        u64(self + 8) = u64(0x42A460 /* "OVERFLOW " */);
        i8(self + 0x10) = v70;
        i8(self + 0x11) = v71;
    } else {
        v64 = call(f_003A738C, 0x366B58, self + 8, frame.sp);
    }
    return ret(v64);
}
DECOMP_PORT(00366A70, kDiffNoResult)

// QuadwordsDiffer
static void decomp_00366BA8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t e = arg(4);
    const int32_t g = arg(6);
    return ret(call(f_003A5D88, 0x366BB8, self, b, 0x10, kKeep, e, kKeep, g) != 0);
}
DECOMP_PORT(00366BA8, 0)

// QuadwordsSame
static void decomp_00366BC8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t e = arg(4);
    const int32_t g = arg(6);
    return ret(call(f_003A5D88, 0x366BD8, self, b, 0x10, kKeep, e, kKeep, g) == 0);
}
DECOMP_PORT(00366BC8, 0)

// ChipPacketsUnusedNothing1
static void decomp_00366BE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00366BE8, 0)

// PacketBuffersFlip
static void decomp_00366BF0(void) {
    Frame frame(0x50);
    int32_t v5 = draw_state::packets();
    call(f_00366F58, 0x366C2C, i32(v5 + 0x28) * 0x14 + v5);
    int32_t v20 = draw_state::packets();
    int32_t v21 = draw_state::picture_packets();
    i32(v20 + 0x28) = 1 - i32(v20 + 0x28);
    call(f_00366F58, 0x366C50, i32(v21 + 0x28) * 0x14 + v21);
    int32_t v32 = draw_state::picture_packets();
    int32_t v34 = i32(v32 + 0x28);
    i32(v32 + 0x28) = 1 - v34;
    return ret(v34);
}
DECOMP_PORT(00366BF0, 0)

// PacketNothing
static void decomp_00366C80(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00366C80, kDiffNoResult)

// PacketAdvance
static void decomp_00366CD0(void) {
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v2 = draw_state::packets();
    int32_t v7 = i32(v2 + 0x28) * 0x14 + v2;
    int32_t v8 = i32(v7 + 8);
    if (i32(v7 + 0x10) < v8 + self + 1) {
        v16 = 0;
    } else {
        v16 = i32(v7 + 4) + v8 * 0x10;
        if (v16 != 0) {
            v16 = i32(v7 + 8) + self;
            i32(v7 + 8) = v16;
        }
    }
    return ret(v16);
}
DECOMP_PORT(00366CD0, 0)

// PacketBuffersFlipOnly
static void decomp_00366E20(void) {
    int32_t v2 = draw_state::packets();
    int32_t v4 = draw_state::picture_packets();
    int32_t v6 = 1 - i32(v2 + 0x28);
    i32(v2 + 0x28) = v6;
    i32(v4 + 0x28) = 1 - i32(v4 + 0x28);
    return ret(v6);
}
DECOMP_PORT(00366E20, 0)

// PacketBuffersEnd
static void decomp_00366E58(void) {
    Frame frame(0x30);
    int32_t v8 = result();
    int32_t v5 = draw_state::packets();
    if (v5 != 0) v8 = call(f_00366ED0, 0x366E7C, v5, 3);
    draw_state::packets() = 0;
    int32_t v12 = draw_state::picture_packets();
    if (v12 == 0) {
        draw_state::picture_packets() = 0;
    } else {
        v8 = call(f_00366ED0, 0x366E98, v12, 3);
        draw_state::picture_packets() = 0;
    }
    return ret(v8);
}
DECOMP_PORT(00366E58, kDiffNoResult)

// PacketBufferClearOther
static void decomp_00366EB0(void) {
    const int32_t self = arg(0);
    return tail(f_00366F58, (1 - i32(self + 0x28)) * 0x14 + self);
}
DECOMP_PORT(00366EB0, 0)

// PacketBufferPairDestroy
static void decomp_00366ED0(void) {
    Frame frame(0x40);
    int32_t v14 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v10;
    int32_t v11;
    if (self != 0) {
        v10 = b & 1;
        if (self != self + 0x28) {
            v11 = self + 0x14;
            for (;;) {
                v14 = call(f_00366F68, 0x366F0C, v11, 0);
                v17 = self != v11;
                v11 -= 0x14;
                if (v17 == 0) goto L366F20;
            }
        }
    }
    v10 = b & 1;
L366F20:
    if (v10 == 0) return ret(v14);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00366ED0, kDiffNoResult)

// PacketBufferClear
static void decomp_00366F58(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0xC);
    i32(self + 8) = 0;
    i32(self + 0x10) = v1;
    return ret(v1);
}
DECOMP_PORT(00366F58, 0)

// PacketBufferDelete
static void decomp_00366F68(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call(f_0012DC38, 0x366F90, v7);
    int32_t v13 = b & 1;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00366F68, kDiffNoResult)

// PacketBufferInit
static void decomp_00366FC0(void) {
    Frame frame(0x30);
    int32_t v12 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b == 0) {
        i32(self) = 0;
        i32(self + 4) = 0;
    } else {
        v12 = call(f_0012E7D0, 0x366FEC, b * 0x10, 0x42A258 /* "dma-buf" */);
        i32(self + 4) = v12;
        i32(self) = v12;
    }
    i32(self + 0x10) = b;
    i32(self + 0xC) = b;
    i32(self + 8) = 0;
    return ret(v12);
}
DECOMP_PORT(00366FC0, kDiffNoResult)
