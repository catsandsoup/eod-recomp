// The files of the game: archives, what is loaded from them, and the memory it is loaded into.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0010B830(void), f_00119290(void), f_0012D678(void), f_0012DC28(void), f_0012DC30(void), f_0012DC38(void), f_0012DC50(void);
void f_0012DCF0(void), f_0012DDB8(void), f_0012E500(void), f_0012E630(void), f_0012E7D0(void), f_0012E870(void), f_0012E910(void);
void f_0012EAB8(void), f_0012EBC0(void), f_0012EBE0(void), f_0012ED70(void), f_0012EF68(void), f_0012F568(void), f_0012F570(void);
void f_0012F718(void), f_0012FBC0(void), f_0012FBE0(void), f_0012FCF0(void), f_0012FD50(void), f_0012FDE8(void), f_0012FE78(void);
void f_0012FEA0(void), f_0012FFB8(void), f_0012FFF8(void), f_00130740(void), f_00130980(void), f_00130A50(void), f_00130AD0(void);
void f_00130C30(void), f_00130D90(void), f_00130F38(void), f_00131050(void), f_00131110(void), f_00131260(void), f_00131370(void);
void f_00131460(void), f_00131470(void), f_00131928(void), f_00131AA8(void), f_00131E88(void), f_001320C8(void), f_001324F0(void);
void f_00132548(void), f_00132638(void), f_00132720(void), f_001328D0(void), f_00132948(void), f_001329F0(void), f_00132AE0(void);
void f_00132B08(void), f_00132B58(void), f_00132FA8(void), f_00133188(void), f_001334E0(void), f_00133508(void), f_00134D60(void);
void f_00134DD0(void), f_00135FC8(void), f_0032EBD0(void), f_0032F118(void), f_0032FAA0(void), f_0032FDB0(void), f_00330268(void);
void f_00330310(void), f_00330390(void), f_003305A8(void), f_00330630(void), f_00330790(void), f_003319A0(void), f_003319E8(void);
void f_00331DF0(void), f_00331E48(void), f_00335988(void), f_00335CD8(void), f_00335CE0(void), f_00335CE8(void), f_0033D078(void);
void f_0033D200(void), f_0033D350(void), f_0033D498(void), f_0033D4C8(void), f_0033D4F8(void), f_0033D9D0(void), f_0033DA78(void);
void f_0033DAB0(void), f_0033DB50(void), f_0033DB80(void), f_0033DC10(void), f_0039BD68(void), f_0039BEE0(void), f_003A30D0(void);
void f_003A3CC8(void), f_003A50A0(void), f_003A5E1C(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void), f_003A738C(void);
void f_003A74B8(void), f_003A7648(void), f_003A778C(void), f_003A78A0(void), f_003A7E30(void), f_003A7E80(void);
}

using namespace decomp_lang;

static void decomp_0012E030(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v119
    int32_t v51;
    int32_t v63;
    int32_t v5 = (b ^ 1) & 1;
    if (v5 != 0) return;
    int32_t v18 = 0;
    int32_t v20 = 0;
    call(f_00331E48, 0x12E080, 0x3F0DB0 /* "==================== Alloc Dump =======================" */, v5);
    int32_t v24 = i32(self + 4);
    int32_t i = 0;
    if (v24 <= 0) {
        v63 = i32(self + 8);
    } else {
        for (;;) {
            int32_t v32 = i32(self + 0xC) + v18;
            if (i32(v32) != 0x53544B41) call(f_00331DF0, 0x12E0C0, 0x3F0DE8 /* "MemDump fails %x" */, v32);
            int32_t v43 = call(f_003A7648, 0x12E0D0, v32 + 4, 0x3F0AF0 /* "internal" */);
            if (i32(v32 + 0x24) != 0 && v43 != 0) {
                v51 = 0x3F0E20;
            } else {
                v51 = 0x3F0E28;
            }
            call(f_00331E48, 0x12E10C, 0x3F0E00 /* "%s%-16.16s  %10d bytes  %10x" */, v51, v32 + 4, i32(v32 + 0x28), v32);
            int32_t v59 = i32(v32 + 0x28);
            if (i32(v32 + 0x24) == 0) v20 = v20 + v59 + 0x40;
            v24 = i32(self + 4);
            v18 = v18 + v59 + 0x40;
            ++i;
            if (v18 >= v24) {
                v63 = i32(self + 8);
                break;
            }
        }
    }
    int32_t v65 = -1 < v20;
    int32_t v66 = -1 < v24;
    int32_t v67 = v63 - v24;
    int32_t v68 = -1 < v63;
    call(f_00331E48, 0x12E198, 0x3F0E30 /* "Stack Used: %dK/%dK   Free: %dK   Wasted: %dK" */, (v66 != 0 ? v24 : v24 + 0x3FF) >> 0xA, (v68 != 0 ? v63 : v63 + 0x3FF) >> 0xA, (-1 < v67 ? v67 : v67 + 0x3FF) >> 0xA, (v65 != 0 ? v20 : v20 + 0x3FF) >> 0xA, v68, v66, v65);
    call(f_00331E48, 0x12E1A8, 0x3F0E60 /* " %d allocations" */, i);
    return tail(frame, f_00331E48, 0x3F0E70);
}
DECOMP_PORT(0012E030, 0)

static void decomp_0012E210(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0xC);
    int32_t v3 = i32(self + 0x10);
    int32_t v5 = -1 < v1;
    return tail(f_00331E48, 0x3F0EC0 /* "LightStackAllocator: Max alloc %dK/%dK" */, (-1 < v3 ? v3 : v3 + 0x3FF) >> 0xA, (v5 != 0 ? v1 : v1 + 0x3FF) >> 0xA, v1, v5);
}
DECOMP_PORT(0012E210, 0)

static void decomp_0012E248(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0xC);
    int32_t v3 = i32(self + 8);
    int32_t v5 = -1 < v1;
    return tail(f_00331E48, 0x3F0F10 /* "Lite Allocator, using %dK/%dK" */, (-1 < v3 ? v3 : v3 + 0x3FF) >> 0xA, (v5 != 0 ? v1 : v1 + 0x3FF) >> 0xA, v1, v5);
}
DECOMP_PORT(0012E248, 0)

static void decomp_0012E280(void) {
    Frame frame(0x10);
    call(f_00119290, 0x12E294, 0x439F98);
    i32(0x3CC438) = 0x3F0F30;
    return ret(0x3F0F30);
}
DECOMP_PORT(0012E280, 0)

static void decomp_0012E2B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(self + 0xC);
    int32_t v5 = (b + 0x3F) & -64;
    if (i32(self + 8) >= v4 - v5) return ret(0);
    return ret(i32(self + 4) + v4 - v5);
}
DECOMP_PORT(0012E2B0, 0)

static void decomp_0012E2F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6;
    i32(b - 0x10) = 0x6630216;
    for (;;) {
        v6 = i32(self + 8);
        if (v6 <= 0) break;
        int32_t v7 = i32(self + 4);
        int32_t v8 = v7 + v6;
        v6 = v8 - (i32(v8 - 0xC) + 0x10);
        int32_t v12 = v6 - 0x10;
        if (i32(v6 - 0x10) == (int32_t)0xAAAA5555u) break;
        i32(self + 8) = v12 - v7;
    }
    return ret(v6);
}
DECOMP_PORT(0012E2F0, 0)

static void decomp_0012E348(void) {
    const int32_t self = arg(0);
    int32_t v3;
    for (;;) {
        v3 = i32(self + 8);
        if (v3 <= 0) break;
        int32_t v4 = i32(self + 4);
        int32_t v5 = v4 + v3;
        v3 = v5 - (i32(v5 - 0xC) + 0x10);
        int32_t v9 = v3 - 0x10;
        if (i32(v3 - 0x10) == (int32_t)0xAAAA5555u) break;
        i32(self + 8) = v9 - v4;
    }
    return ret(v3);
}
DECOMP_PORT(0012E348, 0)

static void decomp_0012E390(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10 = (b + 0xF) & -16;
    int32_t v12 = i32(self + 8);
    if ((uint32_t)i32(self + 0xC) < (uint32_t)(v10 + v12 + 0x20)) {
        call(f_00331DF0, 0x12E3F0, 0x3F0EE8 /* "LightStackAlloc: Out of room for %s:%dK" */, c, (-1 < v10 ? v10 : v10 + 0x3FF) >> 0xA);
        v12 = i32(self + 8);
    }
    int32_t v29 = i32(self + 4);
    int32_t v33 = v29 + v12;
    i32(v33) = (int32_t)0xAAAA5555u;
    int32_t v42 = v29 + i32(self + 8) + v10 + 0x10;
    i32(v42 + 4) = v10;
    i32(v42) = (int32_t)0xFEEDFACEu;
    i32(self + 8) = i32(self + 8) + v10 + 0x20;
    call(f_003A5FD0, 0x12E44C, v33 + 0x10, 0xE3, v10);
    int32_t v49 = i32(self + 0x10);
    int32_t v51 = i32(self + 8);
    i32(self + 0x10) = v49 < v51 ? v51 : v49;
    return ret(v33 + 0x10);
}
DECOMP_PORT(0012E390, 0)

static void decomp_0012E480(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self);
    int32_t v9 = i32(self + 8);
    int32_t v10 = i32(self + 4);
    int32_t v13 = b - (v9 & (b - 1));
    int32_t v22 = call_at(i32(v8 + 0x10), 0x12E4CC, self, ((uint32_t)0x2F >= (uint32_t)v13 ? v13 + b : v13) - 0x30, 0x3F0AF0 /* "internal" */, v8, v9);
    i32(v10 + v9) = 0x6630216;
    return ret(v22);
}
DECOMP_PORT(0012E480, 0)

static void decomp_0012E4E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    // reads register 2 on entry: v3
    i32(self + 4) = b;
    i32(self + 0xC) = c;
    i32(self + 0x10) = 0;
    i32(self + 8) = 0;
    return;
}
DECOMP_PORT(0012E4E8, 0)

static void decomp_0012E500(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(self + 8);
    int32_t v5 = (b + 0x3F) & -64;
    if (i32(self + 4) >= v4 - v5) return ret(0);
    return ret(i32(self + 0xC) + v4 - v5);
}
DECOMP_PORT(0012E500, 0)

static void decomp_0012E540(void) {
    Frame frame(0x60);
    int32_t v23 = result();
    const int32_t self = arg(0);
    int32_t v10 = i32(self + 4);
    int32_t v11 = 0;
    if (v10 > 0) {
        int32_t v15 = i32(self + 0xC);
        for (;;) {
            int32_t v16 = v15 + v11;
            if (i32(v16) != 0x53544B41) {
                call(f_00331DF0, 0x12E598, 0x3F0EA8 /* "MemVerifyAll fails %x" */, v16);
                v10 = i32(self + 4);
            }
            v23 = i32(v16 + 0x28);
            v11 = v11 + v23 + 0x40;
            if (v11 >= v10) break;
            v15 = i32(self + 0xC);
        }
    }
    return ret(v23);
}
DECOMP_PORT(0012E540, 0)

static void decomp_0012E5D8(void) {
    return ret(0);
}
DECOMP_PORT(0012E5D8, 0)

static void decomp_0012E5E0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_003A50A0, 0x12E5F0, self, b));
}
DECOMP_PORT(0012E5E0, 0)

static void decomp_0012E600(void) {
    Frame frame(0x10);
    call(f_00331DF0, 0x12E614, 0x3F0BA8 /* "Do not use malloc()" */);
    return ret(0);
}
DECOMP_PORT(0012E600, 0)

static void decomp_0012E628(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012E628, 0)

static void decomp_0012E630(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self - 0x18) = i32(self - 0x18) - b;
    i32(self - 0x14) = i32(self - 0x14) - b;
    i32(0x3CC43C) = i32(0x3CC43C) - b;
    int32_t v18 = call(f_0012EBC0, 0x12E67C, kKeep, self);
    i32(v18) = 0x53544B41;
    return ret(v18);
}
DECOMP_PORT(0012E630, kDiffNoResult)

static void decomp_0012E698(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3CC458) = self;
    if (self == 0) {
        i32(0x3CC45C) = 0;
        return ret(0x3D0000);
    }
    i32(0x3CC45C) = b;
    return ret(0x3D0000);
}
DECOMP_PORT(0012E698, 0)

static void decomp_0012E6C0(void) {
    return ret(i32(0x3CC460) == 0);
}
DECOMP_PORT(0012E6C0, 0)

static void decomp_0012E6D0(void) {
    i32(0x3CC460) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(0012E6D0, kDiffNoResult)

static void decomp_0012E6E0(void) {
    i32(0x3CC460) = 1;
    return ret(1);
}
DECOMP_PORT(0012E6E0, 0)

static void decomp_0012E6F0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v46;
    if (i32(0x3CC458) == 0) {
        call(f_00331DF0, 0x12E7B0, 0x3F0B60 /* "new called with no name! (size == %d" */, self);
        v46 = i32(0x3CC468);
    } else {
        int32_t v11 = i32(0x3CC45C);
        if (v11 == 0) v11 = 0x3F0B50 /* "<unknown>" */;
        call(f_0012D678, 0x12E730);
        if (i32(0x3CC458) == 0) {
            int32_t v20 = v11;
            if (i32(0x3CC460) != 0) call(f_00331DF0, 0x12E758, 0x3F0B28 /* "MemAlloc(%s): Subsystem is disabled." */, v20);
        }
        call(f_00335CE8, 0x12E770);
        int32_t v36 = call(f_0012DDB8, 0x12E784, 0x3CC438, self, v11);
        call(f_00335CE0, 0x12E798);
        v46 = v36;
    }
    return ret(v46);
}
DECOMP_PORT(0012E6F0, 0)

static void decomp_0012E7D0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0012D678, 0x12E7F0);
    if (i32(0x3CC458) == 0 && i32(0x3CC460) != 0) call(f_00331DF0, 0x12E818, 0x3F0B28 /* "MemAlloc(%s): Subsystem is disabled." */, b);
    call(f_00335CE8, 0x12E82C);
    int32_t v34 = call(f_0012DDB8, 0x12E840, 0x3CC438, self, b);
    call(f_00335CE0, 0x12E854);
    return ret(v34);
}
DECOMP_PORT(0012E7D0, 0)

static void decomp_0012E870(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0012D678, 0x12E890);
    if (i32(0x3CC458) == 0 && i32(0x3CC460) != 0) call(f_00331DF0, 0x12E8B8, 0x3F0B28 /* "MemAlloc(%s): Subsystem is disabled." */, b);
    call(f_00335CE8, 0x12E8CC);
    int32_t v34 = call(f_0012DDB8, 0x12E8E0, 0x3CC438, self, b);
    call(f_00335CE0, 0x12E8F4);
    return ret(v34);
}
DECOMP_PORT(0012E870, 0)

static void decomp_0012E910(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0012D678, 0x12E930);
    if (i32(0x3CC458) == 0 && i32(0x3CC460) != 0) call(f_00331DF0, 0x12E958, 0x3F0B28 /* "MemAlloc(%s): Subsystem is disabled." */, self);
    call(f_00335CE8, 0x12E96C);
    int32_t v34 = call(f_0012DDB8, 0x12E980, 0x3CC438, b, self);
    call(f_00335CE0, 0x12E994);
    return ret(v34);
}
DECOMP_PORT(0012E910, 0)

static void decomp_0012E9B0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0012D678, 0x12E9D0);
    if (i32(0x3CC458) == 0 && i32(0x3CC460) != 0) call(f_00331DF0, 0x12E9F8, 0x3F0B28 /* "MemAlloc(%s): Subsystem is disabled." */, self);
    call(f_00335CE8, 0x12EA0C);
    int32_t v34 = call(f_0012DDB8, 0x12EA20, 0x3CC438, b, self);
    call(f_00335CE0, 0x12EA34);
    return ret(v34);
}
DECOMP_PORT(0012E9B0, 0)

static void decomp_0012EA50(void) {
    return ret(i32(0x3CC440));
}
DECOMP_PORT(0012EA50, 0)

static void decomp_0012EA60(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012EBE0, 0x12EA7C, 0x3CC438);
    return ret(i32(0x3CC440) - v7);
}
DECOMP_PORT(0012EA60, 0)

static void decomp_0012EA98(void) {
    Frame frame(0x10);
    return ret(call(f_0012EBE0, 0x12EAAC, 0x3CC438));
}
DECOMP_PORT(0012EA98, 0)

static void decomp_0012EAB8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = self < 0x41;
    if (v6 == 0) {
        int32_t v11 = i32(0x3CC444) + i32(0x3CC43C);
        v6 = (v11 + 0x40) & (self - 1);
        if (v6 != 0) {
            v6 = call_at(i32(i32(0x3CC438) + 0x10), 0x12EB18, 0x3CC438, (self - ((v11 + 0x80) & (self - 1))) & (self - 1), 0x3F0AF0 /* "internal" */, self - 1, self, 0x3CC438);
            i32(v6 - 0x1C) = 0;
        }
    }
    return ret(v6);
}
DECOMP_PORT(0012EAB8, kDiffNoResult)

static void decomp_0012EB28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012EB28, 0)

static void decomp_0012EB30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012EB30, 0)

static void decomp_0012EB38(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_0012E500, 0x12EB50, 0x3CC438, self));
}
DECOMP_PORT(0012EB38, 0)

static void decomp_0012EB60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012EB60, kDiffNoResult)

static void decomp_0012EB68(void) {
    Frame frame(0x30);
    call(f_0012DCF0, 0x12EB8C, 0x3CC438);
    call(f_0012DC50, 0x12EB94, i32(0x3CC46C));
    i32(0x3CC46C) = 0;
    int32_t v19 = call(f_00335CD8, 0x12EBA8);
    i32(0x3CC464) = 0;
    return ret(v19);
}
DECOMP_PORT(0012EB68, kDiffNoResult)

static void decomp_0012EBC0(void) {
    const int32_t b = arg(1);
    return ret(b + ((i32(b - 0x14) + 3) & -4));
}
DECOMP_PORT(0012EBC0, 0)

static void decomp_0012EBD8(void) {
    const int32_t b = arg(1);
    return ret(b - 0x40);
}
DECOMP_PORT(0012EBD8, 0)

static void decomp_0012EBE0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(0012EBE0, 0)

static void decomp_0012EBE8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = b < 0x41;
    if (v5 == 0) {
        int32_t v11 = i32(self + 0xC) + i32(self + 4);
        v5 = (v11 + 0x40) & (b - 1);
        if (v5 != 0) {
            v5 = call_at(i32(i32(self) + 0x10), 0x12EC44, self, (b - ((v11 + 0x80) & (b - 1))) & (b - 1), 0x3F0AF0 /* "internal" */, b - 1, self, b);
            i32(v5 - 0x1C) = 0;
        }
    }
    return ret(v5);
}
DECOMP_PORT(0012EBE8, 0)

static void decomp_0012EC58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012EC58, 0)

static void decomp_0012EC60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012EC60, 0)

static void decomp_0012EC68(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 8));
}
DECOMP_PORT(0012EC68, 0)

static void decomp_0012EC70(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0012EBE0, 0x12EC84, self);
    return ret(i32(self + 8) - v6);
}
DECOMP_PORT(0012EC70, 0)

static void decomp_0012ECA0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_0012EBE0, 0x12ECB0, self));
}
DECOMP_PORT(0012ECA0, 0)

static void decomp_0012ECC0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(b - 0x18) = i32(b - 0x18) - c;
    i32(b - 0x14) = i32(b - 0x14) - c;
    i32(self + 4) = i32(self + 4) - c;
    int32_t v14 = call(f_0012EBC0, 0x12ECF8, kKeep, b);
    i32(v14) = 0x53544B41;
    return ret(v14);
}
DECOMP_PORT(0012ECC0, 0)

static void decomp_0012ED10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012ED10, 0)

static void decomp_0012ED18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012ED18, 0)

static void decomp_0012ED20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012ED20, 0)

static void decomp_0012ED28(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(0012ED28, 0)

static void decomp_0012ED30(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC) - i32(self + 8));
}
DECOMP_PORT(0012ED30, 0)

static void decomp_0012ED40(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 8));
}
DECOMP_PORT(0012ED40, 0)

static void decomp_0012ED48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0033D350, i32(0x439FB0), self, b);
}
DECOMP_PORT(0012ED48, kDiffNoResult)

static void decomp_0012ED60(void) {
    const int32_t self = arg(0);
    return tail(f_0033DB80, self);
}
DECOMP_PORT(0012ED60, 0)

static void decomp_0012ED68(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    return tail(f_0033D498, self, x0);
}
DECOMP_PORT(0012ED68, kDiffNoResult)

static void decomp_0012ED70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r2 = 0.5f;
    if (self == 1) r2 = 1.0f;
    Num r5 = 0.0f;
    if (b != 0) r5 = r2;
    return tail(f_0033D4C8, self, r5);
}
DECOMP_PORT(0012ED70, 0)

static void decomp_0012EDA0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x12EDB4, 0x439FA8));
}
DECOMP_PORT(0012EDA0, 0)

static void decomp_0012EDC0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = call(f_0033DC10, 0x12EDD0, self);
    return ret_f(to_float(v4) * 0.001f, v4);
}
DECOMP_PORT(0012EDC0, kDiffFloatRet)

static void decomp_0012EDF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012EDF8, kDiffNoResult)

static void decomp_0012EE00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012EE00, kDiffNoResult)

static void decomp_0012EE08(void) {
    Frame frame(0x20);
    call(f_00331E48, 0x12EE24, 0x3F0FE0 /* "SpuQueueUnloadBank!" */);
    int32_t v11 = call(f_0033D200, 0x12EE2C, i32(0x439FB0));
    i32(0x439FB0) = 0;
    return ret(v11);
}
DECOMP_PORT(0012EE08, kDiffNoResult)

static void decomp_0012EE40(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_00331E48, 0x12EE5C, 0x3F0FC0 /* "SpuQueueLoadBank!" */);
    call(f_003A7068, 0x12EE70, frame.sp, 0x3F0FD8 /* "%s.bnk" */, self);
    int32_t v19 = call(f_0033D078, 0x12EE78, frame.sp);
    i32(0x439FB0) = v19;
    return ret(v19);
}
DECOMP_PORT(0012EE40, 0)

static void decomp_0012EE90(void) {
    Frame frame(0x10);
    call(f_00331E48, 0x12EEA4, 0x3F0FB0 /* "+SpuQueueBegin" */);
    call(f_0012ED70, 0x12EEB0, 0, 1);
    return ret(call(f_0012ED70, 0x12EEBC, 1, 1));
}
DECOMP_PORT(0012EE90, kDiffNoResult)

static void decomp_0012EEC8(void) {
    Frame frame(0x10);
    call(f_0012F570, 0x12EED8);
    int32_t v6 = call(f_003319E8, 0x12EEE0);
    return tail(frame, f_001328D0, v6);
}
DECOMP_PORT(0012EEC8, kDiffNoResult)

static void decomp_0012EEF0(void) {
    Frame frame(0x10);
    call(f_00131470, 0x12EF00);
    return tail(frame, f_0012F568);
}
DECOMP_PORT(0012EEF0, kDiffNoResult)

static void decomp_0012EF10(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x12EF24, 0x439FB8));
}
DECOMP_PORT(0012EF10, 0)

static void decomp_0012EF30(void) {
    const int32_t self = arg(0);
    return tail(f_0012EF68, self * 0x19C + 0x3CC470, 0x5AC2, 0x43DB);
}
DECOMP_PORT(0012EF30, kDiffNoResult)

static void decomp_0012FD30(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v6
    return ret_f(to_float(i32(self + 0xC)) / to_float(i32(self + 8)));
}
DECOMP_PORT(0012FD30, kDiffFloatRet)

static void decomp_0012FD48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0012F718, self, b);
}
DECOMP_PORT(0012FD48, 0)

static void decomp_0012FD50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return ret(c * i32(self + 0x14) + b);
}
DECOMP_PORT(0012FD50, 0)

static void decomp_0012FD60(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b + i32(self + 0x14));
}
DECOMP_PORT(0012FD60, 0)

static void decomp_0012FD70(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1C) == i32(self + 0x18));
}
DECOMP_PORT(0012FD70, 0)

static void decomp_0012FD88(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1C));
}
DECOMP_PORT(0012FD88, 0)

static void decomp_0012FD90(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v6
    return ret_f(to_float(i32(self + 0x1C)) / to_float(i32(self + 0x18)));
}
DECOMP_PORT(0012FD90, kDiffFloatRet)

static void decomp_0012FDA8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0xC);
    int32_t v9 = 0;
    if ((uint32_t)b >= (uint32_t)v7) v9 = (uint32_t)b < (uint32_t)call(f_0012FD50, 0x12FDD0, self, v7, i32(self + 0x18));
    return ret(v9);
}
DECOMP_PORT(0012FDA8, 0)

static void decomp_0012FDE8(void) {
    Frame frame(0x40);
    if (i32(0x3CCFB8) == 0) {
        int32_t v13 = call(f_0012E870, 0x12FE20, 0x24, 0x3F1108 /* "ResourceStream::pool" */);
        i32(0x3CCFB4) = call(f_0012FCF0, 0x12FE34, v13, 0x3F1108 /* "ResourceStream::pool" */, 0x20, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x12FE48, i32(0x3CCFB4));
    int32_t v28 = i32(0x3CCFB8);
    if (v24 != 0) i32(0x3CCFB8) = v28 + 1;
    return tail(frame, f_0012FBC0, i32(0x3CCFB4), v24);
}
DECOMP_PORT(0012FDE8, kDiffNoResult)

static void decomp_0012FE78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = self & 0x7F;
    if (v2 == 0) return ret(v2);
    return tail(f_00331DF0, 0x3F1128 /* "res: bad alignment (0x%x) "%s"" */, self, b);
}
DECOMP_PORT(0012FE78, kDiffNoResult)

static void decomp_0012FEA0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v28;
    int32_t v55;
    int32_t v13 = call(f_00135FC8, 0x12FEC8, self, 0x24);
    int32_t v17 = i32(self);
    if (v17 == 0x52535430) {
        int32_t v29 = i32(self + 8);
        if (v29 == 6) {
            int32_t v38 = i32(self + 4);
            if (v38 == 0x28) {
                int32_t v47 = i32(self + 0xC);
                if (v47 == c) {
                    v55 = i32(self + 0x24);
                } else {
                    if (c != 0) {
                        call(f_00331E48, 0x12FF70, 0x3F11F0 /* "res: bad set header on %s: bad file size '%d' != '%d'" */, b, v47, c);
                        v28 = 0;
                        return ret(v28);
                    }
                    v55 = i32(self + 0x24);
                }
                if (v55 != v13) {
                    call(f_00331E48, 0x12FF98, 0x3F1228 /* "res: bad set header on %s: bad set header crc '0x%8.8x' != '" */, b, v55, v13);
                    v28 = 0;
                } else {
                    v28 = 1;
                }
            } else {
                call(f_00331E48, 0x12FF44, 0x3F11B8 /* "res: bad set header on %s: bad header size '%d' != '%d'" */, b, v38, 0x28);
                v28 = 0;
            }
        } else {
            call(f_00331E48, 0x12FF1C, 0x3F1180 /* "res: bad set header on %s: bad version '%d' != '%d'" */, b, v29, 6);
            v28 = 0;
        }
    } else {
        call(f_00331E48, 0x12FEF4, 0x3F1148 /* "res: bad set header on %s: bad cookie '0x%x' != '0x%x'" */, b, v17, 0x52535430);
        v28 = 0;
    }
    return ret(v28);
}
DECOMP_PORT(0012FEA0, 0)

static void decomp_0012FFB8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    if (self != -1) call(f_0032FAA0, 0x12FFD0);
    i32(0x43A0DC) = 1;
    return tail(frame, f_00335988, 0x32, kKeep, kKeep, d);
}
DECOMP_PORT(0012FFB8, kDiffNoResult)

static void decomp_0012FFF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012FFF0, 0)

static void decomp_0012FFF8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v66;
    int32_t v68;
    int32_t v17;
    int32_t v20;
    int32_t v22;
    int32_t v35;
    int32_t v44;
    int32_t i;
    int32_t v47;
    int32_t v57;
    int32_t v58;
    int32_t v59;
    int32_t v60;
    v17 = call(f_0032F118, 0x130038, self + 0x20);
    v20 = v17;
    i32(frame.sp) = v17;
    if (v20 != -1) {
        v22 = call(f_00330630, 0x13004C, v20);
        if (call(f_00330390, 0x130060, i32(frame.sp), self + 0x128, 0x28) != 0) {
            v35 = call(f_0012FEA0, 0x130074, self + 0x128, self + 0x20, v22);
            v20 = i32(frame.sp);
            if (v35 != 0) goto L130090;
        }
        call(f_00330790, 0x130088, frame.sp);
        i32(frame.sp) = -1;
        v20 = -1;
    }
L130090:
    v44 = -1;
    i32(frame.sp + 4) = v20;
    if (v20 != -1) {
        i = 0;
        v47 = i32(self + 0x150);
        call(f_00330310, 0x1300AC, v20, i32(self + 0x13C));
        call(f_003305A8, 0x1300BC, i32(frame.sp + 4), i32(self + 0x124), i32(self + 0x144));
        v57 = i32(self + 0x140);
        v58 = i32(self + 0x124);
        v59 = i32(self + 0x144);
        if (v57 <= 0) {
            v60 = frame.sp + 4;
            i32(self + 0x150) = v47;
        } else {
            v60 = frame.sp + 4;
            for (;;) {
                v65 = i * 0x44 + v58;
                i32(v65 + 0x38) = 0;
                i32(v65 + 0x34) = 0;
                if (v58 != 0) {
                    v66 = i32(v65 + 0x2C);
                    v68 = v58 + v66;
                    if (v66 < v59) {
                        i32(v65 + 0x3C) = v68 - 8;
                        call(f_0012FE78, 0x13010C, v68, 0x3F1340 /* "toc fixup" */);
                        i32(v65 + 0x34) = i32(v65 + 0x34) | 8;
                    }
                }
                ++i;
                i32(v65 + 0x24) = u16(v65 + 0x24);
                if (i >= v57) {
                    i32(self + 0x150) = v47;
                    break;
                }
            }
        }
        v44 = call(f_00330790, 0x130144, v60);
    }
    return ret(v44);
}
DECOMP_PORT(0012FFF8, kDiffNoResult)

static void decomp_00130170(void) {
    Frame frame(0x1F0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v18;
    int32_t v21;
    int32_t v23;
    int32_t v36;
    int32_t v49;
    uint64_t v67;
    uint64_t v68;
    uint64_t v69;
    int32_t v76;
    int32_t v85;
    int32_t i;
    int32_t v96;
    int32_t v107;
    int32_t v108;
    int32_t v109;
    int32_t v110;
    int32_t v115;
    int32_t v116;
    int32_t v118;
    int32_t v129;
    int32_t j;
    int32_t v133;
    int32_t v135;
    int32_t v147;
    v11 = 0;
    v18 = call(f_0032F118, 0x1301B0, self);
    v21 = v18;
    i32(frame.sp + 0x140) = v18;
    if (v21 != -1) {
        v23 = call(f_00330630, 0x1301C4, v21);
        if (call(f_00330390, 0x1301D8, i32(frame.sp + 0x140), frame.sp, 0x28) != 0) {
            v36 = call(f_0012FEA0, 0x1301EC, frame.sp, self, v23);
            v21 = i32(frame.sp + 0x140);
            if (v36 != 0) goto L130208;
        }
        call(f_00330790, 0x130200, frame.sp + 0x140);
        i32(frame.sp + 0x140) = -1;
        v21 = -1;
    }
L130208:
    i32(frame.sp + 0x14C) = v21;
    if (v21 != -1) {
        v49 = call(f_0012E870, 0x130224, 0x160, 0x3F1388 /* "res:ResourceSetNode" */);
        call(f_003A778C, 0x130238, v49, b);
        v11 = v49;
        call(f_003A778C, 0x130248, v49 + 0x20, self);
        i32(v49 + 0x120) = 0;
        i32(v49 + 0x124) = 0;
        v67 = u64(frame.sp + 8);
        v68 = u64(frame.sp + 0x10);
        v69 = u64(frame.sp + 0x18);
        u64(v49 + 0x128) = u64(frame.sp);
        u64(v49 + 0x130) = v67;
        u64(v49 + 0x138) = v68;
        u64(v49 + 0x140) = v69;
        u64(v49 + 0x148) = u64(frame.sp + 0x20);
        i32(v49 + 0x150) = 1;
        i32(v49 + 0x154) = 0;
        call(f_0012EAB8, 0x1302B4, 0x80);
        v76 = call(f_0012E910, 0x1302C0, b, i32(frame.sp + 0x1C));
        i32(v11 + 0x158) = 0;
        i32(v11 + 0x154) = v76;
        i32(v11 + 0x124) = v76;
        i32(frame.sp + 0x144) = -1;
        call(f_0032FDB0, 0x1302DC, frame.sp + 0x30, self);
        v85 = call(f_0033D4F8, 0x1302E4, frame.sp + 0x30);
        if (v85 != -1) call(f_0033DB50, 0x1302F8, v85, frame.sp + 0x144, frame.sp + 0x148);
        i = 0;
        v96 = i32(frame.sp + 0x14C);
        i32(v11 + 0x15C) = i32(frame.sp + 0x144);
        call(f_00330310, 0x130310, v96, i32(v11 + 0x13C));
        call(f_003305A8, 0x130320, i32(frame.sp + 0x14C), i32(v11 + 0x124), i32(frame.sp + 0x1C));
        v107 = i32(frame.sp + 0x18);
        v108 = i32(v11 + 0x124);
        v109 = i32(frame.sp + 0x1C);
        if (v107 <= 0) {
            v110 = frame.sp + 0x14C;
            v129 = i32(v49 + 0x140);
        } else {
            v110 = frame.sp + 0x14C;
            for (;;) {
                v115 = i * 0x44 + v108;
                i32(v115 + 0x38) = 0;
                i32(v115 + 0x34) = 0;
                if (v108 != 0) {
                    v116 = i32(v115 + 0x2C);
                    v118 = v108 + v116;
                    if (v116 < v109) {
                        i32(v115 + 0x3C) = v118 - 8;
                        call(f_0012FE78, 0x130374, v118, 0x3F1340 /* "toc fixup" */);
                        i32(v115 + 0x34) = i32(v115 + 0x34) | 8;
                    }
                }
                ++i;
                i32(v115 + 0x24) = u16(v115 + 0x24);
                if (i >= v107) {
                    v129 = i32(v49 + 0x140);
                    break;
                }
            }
        }
        j = 0;
        if (v129 > 0) {
            v133 = 0;
            for (;;) {
                v135 = i32(v49 + 0x124) + v133;
                if ((i32(v135 + 0x34) & 8) != 0) {
                    call(f_0012FE78, 0x1303F4, i32(v135 + 0x3C) + 8, 0x3F1350 /* "check_all_resident_crcs" */);
                    v147 = call(f_00135FC8, 0x130404, i32(v135 + 0x3C) + 8, i32(v135 + 0x28));
                    if (v147 != i32(v135 + 0x30)) {
                        call(f_00331E48, 0x1303AC, 0x3F1368 /* "res: crc failure on %s/%s" */, v49 + 0x20, v135);
                        call(f_0012FFB8, 0x130434, i32(frame.sp + 0x14C));
                        call(f_0012DC28, 0x13043C, i32(v49 + 0x124));
                        if (v49 != 0) call(f_00132B58, 0x13044C, v49, 3);
                        v11 = 0;
                        break;
                    }
                    v129 = i32(v49 + 0x140);
                }
                ++j;
                v133 += 0x44;
                if (j >= v129) break;
            }
        }
        call(f_00330790, 0x130458, v110);
    }
    return ret(v11);
}
DECOMP_PORT(00130170, 0)

static void decomp_00130490(void) {
    Frame frame(0x1C0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v15;
    int32_t v18;
    int32_t v20;
    int32_t v33;
    int32_t v47;
    int32_t v61;
    int32_t v66;
    uint64_t v68;
    uint64_t v69;
    uint64_t v70;
    int32_t v73;
    int32_t v82;
    int32_t v91;
    int32_t v92;
    int32_t v107;
    int32_t v108;
    int32_t v109;
    int32_t v110;
    int32_t v112;
    int32_t v116;
    int32_t v118;
    int32_t v119;
    int32_t v120;
    int32_t v121;
    v11 = 0;
    v15 = call(f_0032F118, 0x1304C4, self);
    v18 = v15;
    i32(frame.sp + 0x140) = v15;
    if (v18 != -1) {
        v20 = call(f_00330630, 0x1304D8, v18);
        if (call(f_00330390, 0x1304EC, i32(frame.sp + 0x140), frame.sp, 0x28) != 0) {
            v33 = call(f_0012FEA0, 0x130500, frame.sp, self, v20);
            v18 = i32(frame.sp + 0x140);
            if (v33 != 0) goto L13051C;
        }
        call(f_00330790, 0x130514, frame.sp + 0x140);
        i32(frame.sp + 0x140) = -1;
        v18 = -1;
    }
L13051C:
    i32(frame.sp + 0x14C) = v18;
    if (v18 != -1) {
        v47 = call(f_0012E870, 0x13053C, 0x160, 0x3F1388 /* "res:ResourceSetNode" */);
        v11 = v47;
        call(f_003A778C, 0x130550, v47, b);
        call(f_003A778C, 0x13055C, v47 + 0x20, self);
        v61 = i32(frame.sp + 0x18);
        i32(v47 + 0x120) = 0;
        v66 = v61 * 0x44;
        i32(v47 + 0x124) = 0;
        v68 = u64(frame.sp + 8);
        v69 = u64(frame.sp + 0x10);
        v70 = u64(frame.sp + 0x18);
        u64(v47 + 0x128) = u64(frame.sp);
        u64(v47 + 0x130) = v68;
        u64(v47 + 0x138) = v69;
        u64(v47 + 0x140) = v70;
        u64(v47 + 0x148) = u64(frame.sp + 0x20);
        i32(v47 + 0x150) = 1;
        i32(v47 + 0x154) = 0;
        v73 = call(f_0012E910, 0x1305D4, b, v66);
        i32(v11 + 0x158) = 1;
        i32(v11 + 0x154) = v73;
        i32(v11 + 0x124) = v73;
        i32(frame.sp + 0x144) = -1;
        call(f_0032FDB0, 0x1305F0, frame.sp + 0x30, self);
        v82 = call(f_0033D4F8, 0x1305F8, frame.sp + 0x30);
        if (v82 == -1) {
            v91 = i32(frame.sp + 0x144);
        } else {
            call(f_0033DB50, 0x130610, v82, frame.sp + 0x144, frame.sp + 0x148);
            v91 = i32(frame.sp + 0x144);
        }
        v92 = i32(frame.sp + 0x14C);
        i32(v11 + 0x15C) = v91;
        call(f_00330310, 0x130624, v92, i32(v11 + 0x13C));
        call(f_003305A8, 0x130634, i32(frame.sp + 0x14C), i32(v11 + 0x124), v66);
        call(f_00330790, 0x13063C, frame.sp + 0x14C);
        v107 = i32(frame.sp + 0x18);
        v108 = i32(v11 + 0x124);
        if (v107 > 0) {
            v109 = v107;
            v110 = v108;
            v112 = (0 - v109) & 3;
            if (v112 == 0) {
                v118 = u16(v110 + 0x24);
L1306C4:
                for (;;) {
                    v119 = v110 + 0x44;
                    i32(v110 + 0x38) = 0;
                    v120 = v110 + 0x88;
                    i32(v110 + 0x34) = 0;
                    v121 = v110 + 0xCC;
                    i32(v110 + 0x24) = v118;
                    v109 -= 4;
                    v110 += 0x110;
                    i32(v119 + 0x38) = 0;
                    i32(v119 + 0x34) = 0;
                    i32(v119 + 0x24) = u16(v119 + 0x24);
                    i32(v120 + 0x38) = 0;
                    i32(v120 + 0x34) = 0;
                    i32(v120 + 0x24) = u16(v120 + 0x24);
                    i32(v121 + 0x38) = 0;
                    i32(v121 + 0x24) = u16(v121 + 0x24);
                    i32(v121 + 0x34) = 0;
                    if (v109 != 0) break;
                    return ret(v11);
                }
            } else {
                if (v112 < 3) {
                    v116 = u16(v110 + 0x24);
                    if (v112 < 2) {
                        --v109;
                        i32(v110 + 0x38) = 0;
                        i32(v110 + 0x24) = v116;
                        i32(v110 + 0x34) = 0;
                        v110 += 0x44;
                        v116 = u16(v110 + 0x24);
                    }
                    --v109;
                    i32(v110 + 0x38) = 0;
                    i32(v110 + 0x24) = v116;
                    i32(v110 + 0x34) = 0;
                    v110 += 0x44;
                }
                --v109;
                i32(v110 + 0x38) = 0;
                i32(v110 + 0x24) = u16(v110 + 0x24);
                i32(v110 + 0x34) = 0;
                v110 += 0x44;
                if (v109 == 0) return ret(v11);
            }
            v118 = u16(v110 + 0x24);
            goto L1306C4;
        }
    }
    return ret(v11);
}
DECOMP_PORT(00130490, 0)

static void decomp_00130740(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v68;
    int32_t v75;
    int32_t v18;
    int32_t i;
    int32_t v84;
    uint64_t v23;
    uint64_t v24;
    int32_t v91;
    int32_t v28;
    int32_t v34;
    int32_t v35;
    int32_t v99;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v44;
    int32_t v50;
    int32_t v55;
    int32_t v61;
    v18 = 0;
    i = 0;
    v23 = u64(0x3F13F8);
    v24 = u64(0x3F1400);
    u64(frame.sp) = u64(0x3F13F0);
    u64(frame.sp + 8) = v23;
    u64(frame.sp + 0x10) = v24;
    v28 = frame.sp;
    for (;;) {
        ++i;
        if (call(f_003A7E80, 0x1307D4, self, i32(v28)) != 0) {
            v34 = i32(v28 + 4);
            v35 = 0;
            v37 = u8(v34);
            if (i8(v34) == 0) break;
            if (0 < c) {
                v38 = c & 3;
                if (c > 0) {
                    v39 = v34;
                    if (v38 == 0) goto L130868;
                    if (v38 < 2) goto L130854;
                    if (v38 >= 3) {
                        v44 = call(f_003A74B8, 0x130824, v39, 0x2C);
                        v35 = 1;
                        if (i8(v44 + 1) == 0) break;
                        v39 = v44 + 1;
                    }
                    v50 = call(f_003A74B8, 0x130840, v39, 0x2C);
                    ++v35;
                    v34 = v50 + 1;
                    if (i8(v50 + 1) == 0) break;
                }
                v39 = v34;
L130854:
                v55 = call(f_003A74B8, 0x13085C, v39, 0x2C);
                ++v35;
L1308BC:
                for (;;) {
                    v34 = v55 + 1;
                    if (i8(v55 + 1) == 0) goto L13091C;
                    v39 = v34;
                    if (v35 < c) break;
                    v37 = u8(v34);
                    goto L1308D8;
                }
L130868:
                v61 = call(f_003A74B8, 0x130870, v39, 0x2C);
                if (i8(v61 + 1) == 0) break;
                v68 = call(f_003A74B8, 0x130888, v61 + 1, 0x2C);
                if (i8(v68 + 1) == 0) break;
                v75 = call(f_003A74B8, 0x1308A0, v68 + 1, 0x2C);
                if (i8(v75 + 1) == 0) break;
                v55 = call(f_003A74B8, 0x1308B8, v75 + 1, 0x2C);
                v35 += 4;
                goto L1308BC;
            }
L1308D8:
            v84 = v34;
            if (v37 == 0) break;
            v18 = b;
            v91 = call(f_003A74B8, 0x1308E8, v84, 0x2C) - v34;
            call(f_003A7068, 0x130908, b, 0x3F1408 /* "%s%.*s\\%s" */, 0x439FD8, v91, v34, self);
            break;
        }
        v28 += 8;
        if ((uint32_t)i >= (uint32_t)3) break;
    }
L13091C:
    v99 = v18;
    if (v18 == 0 && c == 0) {
        call(f_003A7068, 0x130948, b, 0x3F1418 /* "%s%s" */, 0x439FD8, self);
        v99 = b;
    }
    return ret(v99);
}
DECOMP_PORT(00130740, 0)

static void decomp_00130980(void) {
    Frame frame(0x370);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = self * 4;
    int32_t i = 0;
    int32_t v10 = 0;
    u64(frame.sp) = u64(0x3F1488);
    call(f_00331E48, 0x1309D8, 0x3F1498 /* "+load_resource_set(%s) %s" */, b, i32(frame.sp + v5), 0x3F1488);
    for (;;) {
        int32_t v28 = call(f_00130740, 0x1309F0, b, frame.sp + 0x10, i);
        if (v28 == 0) break;
        uint64_t v35 = u64(0x3F1490);
        u64(frame.sp) = v35;
        v10 = call_at(i32(frame.sp + v5), 0x130A20, v28, b, kKeep, 0x3F1490, v35);
        ++i;
        if (v10 != 0) break;
    }
    return ret(v10);
}
DECOMP_PORT(00130980, 0)

static void decomp_00130A50(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_003A778C, 0x130A78, self, c);
    int32_t v18 = call(f_003A7E30, 0x130A84, self, 0x2F);
    if (v18 == 0) {
        i8(self) = 0;
        return tail(frame, f_003A778C, b, c);
    }
    i8(v18) = 0;
    return tail(frame, f_003A778C, b, v18 + 1);
}
DECOMP_PORT(00130A50, kDiffNoResult)

static void decomp_00130AD0(void) {
    Frame frame(0x290);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v40;
    int32_t v30;
    int32_t v22 = i8(self) ^ 0x2A;
    int32_t v23 = v22 == 0;
    call(f_00130A50, 0x130B28, frame.sp + 0x100, frame.sp, v22 != 0 ? self : self + 1);
    i32(b) = -1;
    if (v23 == 0) {
        v30 = i32(0x43A0E4);
    } else {
        v30 = i32(0x43A0E0);
    }
    int32_t v32 = v30;
    int32_t v33 = i8(frame.sp + 0x100);
    if (v32 != 0) {
        for (;;) {
            if (v33 != 0 && call(f_003A72D8, 0x130B68, v32, frame.sp + 0x100) != 0) {
                v40 = i32(b);
            } else {
                int32_t i = 0;
                int32_t v42 = 0;
                for (;;) {
                    if (i >= i32(v32 + 0x140)) break;
                    if (call(f_003A72D8, 0x130BA0, i32(v32 + 0x124) + v42, frame.sp) == 0) {
                        i32(b) = i;
                        break;
                    }
                    v42 += 0x44;
                    ++i;
                }
                v40 = i32(b);
            }
            if (v40 != -1) break;
            v32 = i32(v32 + 0x120);
            v33 = i8(frame.sp + 0x100);
            if (v32 == 0) break;
        }
    }
    int32_t v51 = v32;
    if (c == 0 && v32 != 0 && v23 == 0) v51 = (i32(i32(b) * 0x44 + i32(v32 + 0x124) + 0x34) & 8) == 0 ? 0 : v32;
    return ret(v51);
}
DECOMP_PORT(00130AD0, 0)

static void decomp_00130C30(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v92;
    int32_t v16 = i32(self + 0x124) + b * 0x44;
    int32_t v17 = i32(v16 + 0x34);
    int32_t v20 = v17 >> 3;
    if ((v17 & 8) == 0) {
        int32_t v21 = i32(v16 + 0x28);
        call(f_0012EAB8, 0x130C80, 0x80);
        int32_t v29 = call(f_0012E910, 0x130C8C, v16, v21 + 0x80);
        if (v29 == 0) {
            v92 = i32(v16 + 0x34);
        } else {
            int32_t v34 = call(f_0032F118, 0x130CA0, self + 0x20);
            i32(frame.sp) = v34;
            if (v34 != -1) {
                i32(v29 + 0x78) = v16;
                i32(v29 + 0x7C) = 0x4D474921;
                call(f_00330310, 0x130CD8, v34, i32(v16 + 0x2C) + i32(self + 0x13C));
                call(f_003305A8, 0x130CE8, i32(frame.sp), v29 + 0x80, i32(v16 + 0x28));
                int32_t v58 = call(f_00135FC8, 0x130CF4, v29 + 0x80, i32(v16 + 0x28));
                if (v58 != i32(v16 + 0x30)) {
                    call(f_00331E48, 0x130D38, 0x3F1540 /* "res: crc failure on extraction: %s" */, v16);
                    call(f_0012FFB8, 0x130D40, i32(frame.sp));
                } else {
                    i32(v16 + 0x3C) = v29 + 0x78;
                    i32(v16 + 0x40) = v29;
                    i32(v16 + 0x34) = i32(v16 + 0x34) | 0xC;
                    call(f_0012FE78, 0x130D24, v29 + 0x80, 0x3F1518 /* "extracted res" */);
                }
                call(f_00330790, 0x130D48, frame.sp);
            }
            int32_t v85 = i32(v16 + 0x34);
            v20 = v85 >> 3;
            if ((v85 & 8) != 0) return ret(v20 & 1);
            call(f_0012DC28, 0x130D60, v29);
            v92 = i32(v16 + 0x34);
        }
        v20 = v92 >> 3;
    }
    return ret(v20 & 1);
}
DECOMP_PORT(00130C30, 0)

static void decomp_00130D90(void) {
    Frame frame(0x2A0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v13;
    int32_t v25;
    int32_t v26;
    int32_t v41;
    int32_t v45;
    int32_t v47;
    int32_t v51;
    int32_t v57;
    int32_t v58;
    int32_t v59;
    int32_t v60;
    int32_t v65;
    int32_t v69;
    int32_t v78;
    v13 = 0;
    v25 = i8(self);
    i8(frame.sp) = 0;
    v26 = v25 ^ 0x2A;
    if (v26 == 0) {
        call(f_00130A50, 0x130DFC, frame.sp, frame.sp + 0x100, v26 != 0 ? self : self + 1);
        call(f_00131460, 0x130E04, frame.sp);
    }
    v41 = call(f_00130AD0, 0x130E14, self, frame.sp + 0x200, 0);
    v45 = i32(frame.sp + 0x200);
    if (v41 != 0) {
        v47 = call(f_00130C30, 0x130E28, v41, v45);
        v51 = i32(frame.sp + 0x200);
        if (v47 != 0) {
            v57 = i32(v41 + 0x124) + v51 * 0x44;
            v58 = i32(v57 + 0x20);
            if (b != v58) {
                call(f_00331E48, 0x130EE0, 0x3F1598 /* "res: ResourceGet("%s"): Expected type 0x%x, got type 0x%x" */, self, b, v58);
                v78 = frame.sp;
                goto L130EFC;
            }
            v59 = i32(v57 + 0x34);
            v60 = v59 | 2;
            i32(v57 + 0x34) = v60;
            if (f != 0) {
                i32(v57 + 0x34) = v59 | 3;
                i32(f) = (v60 & 1) ^ 1;
            }
            if (d != 0) i32(d) = i32(v57 + 0x28);
            v65 = i32(v57 + 0x38);
            if (e != 0) i32(e) = v65 == 0;
            v69 = i32(v57 + 0x3C);
            i32(v57 + 0x38) = v65 + 1;
            i32(c) = i32(v57 + 0x24);
            v13 = v69 + 8;
            i32(v69 + 4) = 0x4D474921;
            i32(v69) = v57;
            call(f_0012FE78, 0x130EC8, v13, 0x3F1588 /* "ResourceGet" */);
            v78 = frame.sp;
            goto L130EFC;
        }
        call(f_00331E48, 0x130EF8, 0x3F15D8 /* "res: Can't make %s resident." */, self);
    }
    v78 = frame.sp;
L130EFC:
    call(f_00132948, 0x130F04, v78, 2);
    return ret(v13);
}
DECOMP_PORT(00130D90, 0)

static void decomp_00130F38(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v10 = i32(self + 0x140);
    int32_t i = 0;
    if (v10 > 0) {
        for (;;) {
            int32_t v18 = i * 0x44 + i32(self + 0x124);
            int32_t v19 = i32(v18 + 0x38);
            if (v19 > 0) {
                call(f_00331E48, 0x130F94, 0x3F1618 /* "ResourceSetUnload("%s"): "%s" still used by %d" */, self, v18, v19);
                v10 = i32(self + 0x140);
            }
            ++i;
            if (i >= v10) break;
        }
    }
    int32_t v31 = call(f_003A7E80, 0x130FC0, self, 0x3F12A0 /* ".trk" */);
    if (v31 != 0) {
        v31 = call(f_003A72D8, 0x130FD8, self, 0x3F1648 /* "uitrack.trk" */);
        if (v31 != 0) {
            int32_t v41 = i32(self + 0x140);
            int32_t v42 = 0;
            if (v41 > 0) {
                int32_t v45 = 0;
                for (;;) {
                    int32_t v47 = v45 + i32(self + 0x124);
                    if ((i32(v47 + 0x34) & 0xA) != 8) {
                        ++v42;
                    } else {
                        call(f_00331E48, 0x13101C, 0x3F1658 /* "res: %s: never referenced %s" */, self, v47);
                        v41 = i32(self + 0x140);
                        ++v42;
                    }
                    v31 = v42 < v41;
                    v45 += 0x44;
                    if (v31 == 0) break;
                }
            }
        }
    }
    return ret(v31);
}
DECOMP_PORT(00130F38, kDiffNoResult)

static void decomp_00131050(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v26;
    if (i32(b + 0x158) == 1) {
        int32_t v12 = i32(b + 0x140);
        if (v12 > 0) {
            int32_t v14 = i32(b + 0x124);
            if (i32(v14 + 0x38) > 0) {
                v26 = 0;
                return ret(v26);
            }
            int32_t i = 1;
            for (;;) {
                if (i >= v12) break;
                if (i32(i * 0x44 + v14 + 0x38) > 0) {
                    v26 = 0;
                    return ret(v26);
                }
                ++i;
            }
        }
    }
    call(f_00130F38, 0x1310D0, b);
    v26 = call(f_001320C8, 0x1310DC, self, b);
    if (b != 0) return tail(frame, f_00132B58, b, 3);
    return ret(v26);
}
DECOMP_PORT(00131050, kDiffNoResult)

static void decomp_00131110(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v71;
    int32_t v13;
    int32_t v14;
    int32_t v15;
    int32_t v24;
    int32_t v35;
    int32_t v49;
    int32_t v52;
    v13 = i32(self - 8);
    v14 = 0;
    if (v13 != 0) {
        v15 = i32(v13 + 0x38);
        if (v15 == 0) {
            call(f_00331E48, 0x131164, 0x3F1678 /* "Someone tried to forget "%s" too many times!" */, v13, c);
        } else {
            i32(v13 + 0x38) = v15 - 1;
        }
        v24 = i32(v13 + 0x38);
        v14 = v24 == 0;
        if (v24 == 0) {
            if (b != 0) call_at(b, 0x131180, self, c);
            if ((i32(v13 + 0x34) & 4) == 0) {
                v71 = i32(v13 + 0x38);
            } else {
                v35 = 0;
                call(f_0012DC28, 0x13119C, i32(v13 + 0x40));
                v49 = i32(0x43A0E0);
                i32(v13 + 0x40) = 0;
                i32(v13 + 0x34) = i32(v13 + 0x34) & -14;
                i32(v13 + 0x3C) = 0;
                for (;;) {
                    if (v49 == 0) break;
                    v52 = i32(v49 + 0x124);
                    if ((uint32_t)v13 < (uint32_t)v52) {
                        v49 = i32(v49 + 0x120);
                    } else {
                        if ((uint32_t)v13 < (uint32_t)(i32(v49 + 0x140) * 0x44 + v52)) {
                            v35 = 1;
                            if (i32(v49 + 0x150) != 0) goto L4;
                            call(f_00131050, 0x131224, 0x43A0E0, v49);
                            break;
                        }
                        v49 = i32(v49 + 0x120);
                    }
                }
                if (v35 == 0) {
                    call(f_00331E48, 0x13123C, 0x3F16C8 /* "res: a toc with independent memory could not find its node (" */, v13);
                    v71 = i32(v13 + 0x38);
                    goto L131240;
                }
L4:
                v71 = i32(v13 + 0x38);
            }
L131240:
            v14 = v71 == 0;
        }
    }
    return ret(v14);
}
DECOMP_PORT(00131110, 0)

static void decomp_00131260(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v14;
    int32_t v26;
    int32_t v30;
    int32_t v43;
    v14 = i32(b);
    for (;;) {
        if (v14 == 0) break;
        if (call(f_003A72D8, 0x1312A0, self, v14) == 0) {
            if (v14 == 0) break;
            i32(v14 + 0x150) = i32(v14 + 0x150) + 1;
            goto L131348;
        }
        v14 = i32(v14 + 0x120);
    }
    if (c != 2) {
        i32(0x43A0DC) = 0;
        for (;;) {
            v26 = call(f_00130980, 0x1312CC, c, self);
            v30 = i32(0x43A0DC);
            if (v26 == 0) {
                if (v30 == 0) break;
                call(f_00331E48, 0x1312FC, 0x3F1720 /* "get_resource_set(%s): BAD READ, retrying" */, self);
                call(f_0032EBD0, 0x131304);
            } else {
                i32(v26 + 0x120) = i32(b);
                i32(b) = v26;
            }
            if (i32(0x43A0DC) == 0 || v26 != 0) break;
            i32(0x43A0DC) = 0;
        }
        v43 = v26;
        if (v26 != 0) return ret(v43);
        call(f_00331E48, 0x131330, 0x3F1750 /* "Can't load resource set "%s"" */, self);
        call(f_003319A0, 0x131338, 2);
        v43 = v26;
        return ret(v43);
    }
L131348:
    v43 = v14;
    return ret(v43);
}
DECOMP_PORT(00131260, 0)

static void decomp_00131370(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(00131370, kDiffNoResult)

static void decomp_00131380(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v28;
    int32_t v37;
    int32_t v11 = call(f_00131260, 0x1313A8, self, 0x43A0E4, 2);
    if (v11 == 0) {
        call(f_00331E48, 0x131444, 0x3F18E0 /* "ResourceSetReload: %s is not resident" */, self);
        v37 = 0;
    } else {
        int32_t i = 0;
        i32(v11 + 0x150) = i32(v11 + 0x150) - 1;
        int32_t v20 = i32(v11 + 0x140);
        for (;;) {
            if (i >= v20) {
                call(f_0012FFF8, 0x13141C, v11);
                call(f_00331E48, 0x13142C, 0x3F18B8 /* "ResourceSetReload: %s reloaded ok." */, self);
                v37 = 1;
                break;
            }
            v28 = i * 0x44 + i32(v11 + 0x124);
            if (i32(v28 + 0x38) > 0) {
                call(f_00331E48, 0x131404, 0x3F1888 /* "ResourceSetReload: %s: outstanding refs on %s" */, self, v28, v20, 0);
                v37 = 0;
                break;
            }
            ++i;
        }
    }
    return ret(v37);
}
DECOMP_PORT(00131380, kDiffNoResult)

static void decomp_00131460(void) {
    const int32_t self = arg(0);
    return tail(f_00131260, self, 0x43A0E0, 1);
}
DECOMP_PORT(00131460, kDiffNoResult)

static void decomp_00131470(void) {
    Frame frame(0x70);
    int32_t v35;
    int32_t v6 = i32(0x3CCFB4);
    i32(0x3CCFB8) = 0;
    if (v6 != 0) call_at(i32(i32(v6 + 0x20) + 8), 0x1314B4, v6, 3);
    int32_t v19 = 0x440000;
    int32_t v21 = i32(0x43A0E4);
    i32(0x3CCFB4) = 0;
    i32(0x43A0D8) = 0;
    if (v21 == 0) {
        v35 = i32(0x43A0E0);
    } else {
        int32_t v22 = v21;
        int32_t v26 = i32(v22 + 0x150);
        for (;;) {
            call(f_00331E48, 0x1314EC, 0x3F1930 /* "res: set never unloaded: %s with %d refs" */, v22, v26);
            v22 = i32(v22 + 0x120);
            if (v22 == 0) {
                v19 = call(f_00331DF0, 0x131500, 0x3F1960 /* "ResourceEnd: sets remain loaded." */);
                v35 = i32(0x43A0E0);
                break;
            }
            v26 = i32(v22 + 0x150);
        }
    }
    int32_t v37 = v35;
    if (v35 == 0) return ret(v19);
    for (;;) {
        call(f_00331E48, 0x131530, 0x3F1988 /* "res: extractable set remains loaded: %s" */, v37);
        int32_t v45 = i32(v37 + 0x140);
        int32_t v46 = 0;
        if (v45 > 0) {
            int32_t v48 = 0;
            for (;;) {
                int32_t v50 = v48 + i32(v37 + 0x124);
                if (i32(v50 + 0x38) == 0) {
                    ++v46;
                } else {
                    call(f_00331E48, 0x131564, 0x3F19B0, v50);
                    v45 = i32(v37 + 0x140);
                    ++v46;
                }
                v48 += 0x44;
                if (v46 >= v45) break;
            }
        }
        v37 = i32(v37 + 0x120);
        if (v37 == 0) return tail(frame, f_00331DF0, 0x3F1960 /* "ResourceEnd: sets remain loaded." */);
    }
}
DECOMP_PORT(00131470, kDiffNoResult)

static void decomp_001315D0(void) {
    return tail(f_001324F0);
}
DECOMP_PORT(001315D0, kDiffNoResult)

static void decomp_001315D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v2;
    int32_t v5;
    int32_t v9;
    int32_t v13;
    int32_t v15;
    int32_t i;
    int32_t v17;
    int32_t v24;
    int32_t v27;
    v2 = 0x440000;
    v5 = i32(0x43A0E4);
    for (;;) {
        v9 = v5;
        if (v5 == 0) break;
        v2 = call(f_003A72D8, 0x131608, v9, self);
        if (v2 == 0) {
            v13 = i32(v5 + 0x148);
            if (v13 == 0) break;
            v15 = i32(v5 + 0x140);
            i = 0;
            if (v15 > 0) {
                v17 = i32(v5 + 0x124);
                for (;;) {
                    v24 = i * 0x44 + v17;
                    ++i;
                    if (i32(v24 + 0x2C) >= i32(v5 + 0x144) - v13) {
                        v27 = i32(v24 + 0x34);
                        if ((v27 & 8) == 0) {
                            v32 = i32(v5 + 0x154);
                            goto L131688;
                        }
                        i32(v24 + 0x34) = v27 & -9;
                        v15 = i32(v5 + 0x140);
                    }
                    if (i >= v15) break;
                    v13 = i32(v5 + 0x148);
                }
            }
            v32 = i32(v5 + 0x154);
L131688:
            v2 = call(f_0012E630, 0x131690, v32, i32(v5 + 0x148));
            i32(v5 + 0x148) = 0;
            break;
        }
        v5 = i32(v5 + 0x120);
    }
    return ret(v2);
}
DECOMP_PORT(001315D8, kDiffNoResult)

static void decomp_001316A8(void) {
    Frame frame(0x190);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v40;
    int32_t v13;
    int32_t v47;
    uint64_t v18;
    uint64_t v19;
    int32_t v23;
    int32_t v54;
    int32_t v26;
    v13 = 0;
    v18 = u64(0x3F13F8);
    v19 = u64(0x3F1400);
    u64(frame.sp) = u64(0x3F13F0);
    u64(frame.sp + 8) = v18;
    u64(frame.sp + 0x10) = v19;
    v23 = call(f_003A7E80, 0x131720, b, i32(frame.sp));
    v26 = i32(frame.sp + 4);
    if (v23 == 0) {
        if (call(f_003A7E80, 0x131738, b, i32(frame.sp + 8)) != 0) {
            v26 = i32(frame.sp + 0xC);
        } else {
            if (call(f_003A7E80, 0x131750, b, i32(frame.sp + 0x10)) == 0) goto L131798;
            v26 = i32(frame.sp + 0x14);
        }
    }
    v40 = v26;
    if (i8(v26) != 0) {
        v13 = self;
        v47 = call(f_003A74B8, 0x131774, v40, 0x2C) - v26;
        call(f_003A7068, 0x131794, self, 0x3F1408 /* "%s%.*s\\%s" */, 0x439FD8, v47, v26, b);
    }
L131798:
    v54 = self;
    if (v13 == 0) {
        call(f_003A7068, 0x1317BC, self, 0x3F1418 /* "%s%s" */, 0x439FD8, b);
        v54 = self;
    }
    return ret(v54);
}
DECOMP_PORT(001316A8, 0)

static void decomp_001317E8(void) {
    Frame frame(0x190);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v40;
    int32_t v13;
    int32_t v47;
    uint64_t v18;
    uint64_t v19;
    int32_t v23;
    int32_t v54;
    int32_t v26;
    v13 = 0;
    v18 = u64(0x3F13F8);
    v19 = u64(0x3F1400);
    u64(frame.sp) = u64(0x3F13F0);
    u64(frame.sp + 8) = v18;
    u64(frame.sp + 0x10) = v19;
    v23 = call(f_003A7E80, 0x131860, b, i32(frame.sp));
    v26 = i32(frame.sp + 4);
    if (v23 == 0) {
        if (call(f_003A7E80, 0x131878, b, i32(frame.sp + 8)) != 0) {
            v26 = i32(frame.sp + 0xC);
        } else {
            if (call(f_003A7E80, 0x131890, b, i32(frame.sp + 0x10)) == 0) goto L1318D8;
            v26 = i32(frame.sp + 0x14);
        }
    }
    v40 = v26;
    if (i8(v26) != 0) {
        v13 = self;
        v47 = call(f_003A74B8, 0x1318B4, v40, 0x2C) - v26;
        call(f_003A7068, 0x1318D4, self, 0x3F1408 /* "%s%.*s\\%s" */, 0x439FD8, v47, v26, b);
    }
L1318D8:
    v54 = self;
    if (v13 == 0) {
        call(f_003A7068, 0x1318FC, self, 0x3F1418 /* "%s%s" */, 0x439FD8, b);
        v54 = self;
    }
    return ret(v54);
}
DECOMP_PORT(001317E8, 0)

static void decomp_00131928(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4;
    int32_t v69;
    int32_t v12;
    int32_t v22;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v28;
    int32_t v30;
    int32_t v40;
    int32_t v42;
    int32_t v46;
    int32_t v48;
    int32_t v49;
    int32_t v51;
    int32_t v59;
    v4 = 0;
    v12 = i32(self + 0xC);
    if (v12 != -1) {
        if (call(f_0033DA78, 0x131964, v12) == 0) {
            v22 = i32(self + 0xC);
        } else {
            call(f_0033D9D0, 0x131974, i32(self + 0xC));
            i32(self + 0xC) = -1;
            v22 = i32(self + 0xC);
        }
        v24 = v4;
        if (v22 != -1) return ret(v24);
    }
    v25 = i32(self + 0x10);
    v24 = v4;
    if (v25 != 0) {
        v26 = i32(self + 4);
        v28 = i32(v26 + 0x28);
        if (i32(self + 0x14) >= v28) {
            v30 = call(f_00135FC8, 0x1319B0, v25, v28);
            if (i32(v26 + 0x30) != v30) {
                call(f_00331E48, 0x1319E4, 0x3F1AD8 /* "ResourceStream: Bad crc on %s" */, i32(self + 4));
                v40 = i32(self + 4);
                v42 = i32(self + 8);
                v46 = i32(v40 + 0x2C) + i32(v42 + 0x13C);
                v48 = v46 & 0x7FF;
                v49 = i32(self + 0x14);
                v51 = i32(self + 0x10) - v48;
                if ((i32(v40 + 0x34) & 8) == 0) {
                    v59 = call(f_0033DAB0, 0x131A34, quotient(v46, 0x800) + i32(v42 + 0x15C), v51, v49);
                    i32(self + 0x14) = v49;
                    i32(self + 0xC) = v59;
                    i32(self + 0x10) = v51 + v48;
                    goto L131A80;
                }
                call(f_00331E48, 0x131A58, 0x3F1AA0 /* "ResourceStreamLoad(%s): resource already resident" */, v40, v40, v42, 0x800);
                v69 = i32(self + 4);
                call(f_003A5E1C, 0x131A70, v51, i32(v69 + 0x3C) + 8, i32(v69 + 0x28));
                i32(self + 0x14) = v49;
                i32(self + 0xC) = -1;
                i32(self + 0x10) = v51;
                goto L131A80;
            }
            v25 = i32(self + 0x10);
        }
        v4 = v25;
        if (b != 0) i32(b) = i32(i32(self + 4) + 0x28);
L131A80:
        v24 = v4;
    }
    return ret(v24);
}
DECOMP_PORT(00131928, 0)

static void decomp_00131AA8(void) {
    Frame frame(0x30);
    int32_t v9 = result();
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0xC);
    if (v8 != -1) {
        v9 = call(f_0033D9D0, 0x131AD4, v8);
        i32(self + 0xC) = -1;
        i32(self + 0x10) = 0;
    }
    if (self == 0) return ret(v9);
    return tail(frame, f_00132B08, self, 3);
}
DECOMP_PORT(00131AA8, kDiffNoResult)

static void decomp_00131B10(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v37;
    int32_t v11 = i32(self + 8);
    if (v11 != 0) {
        int32_t v13 = i32(v11 + 0xC);
        if (v13 != -1) {
            call(f_0033D9D0, 0x131B58, v13);
            i32(v11 + 0xC) = -1;
            i32(v11 + 0x10) = 0;
        }
        call(f_00131AA8, 0x131B68, i32(self + 8));
        i32(self + 8) = 0;
    }
    int32_t v23 = i32(self + 0x18);
    if (v23 != 0) {
        int32_t v25 = i32(v23 + 0xC);
        if (v25 != -1) {
            call(f_0033D9D0, 0x131B90, v25);
            i32(v23 + 0xC) = -1;
            i32(v23 + 0x10) = 0;
        }
        call(f_00131AA8, 0x131BA0, i32(self + 0x18));
        i32(self + 0x18) = 0;
    }
    int32_t v33 = i32(self + 4);
    if (v33 == 0) {
        v37 = self;
    } else {
        call(f_0012DC38, 0x131BB8, v33);
        v37 = self;
    }
    return tail(frame, f_0012DC30, v37);
}
DECOMP_PORT(00131B10, kDiffNoResult)

static void decomp_00131BE0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v95;
    i32(frame.sp + 4) = b;
    i32(frame.sp + 8) = d;
    int32_t v19 = i32(self + 8);
    if (v19 != 0) {
        int32_t v21 = i32(v19 + 0xC);
        if (v21 != -1) {
            call(f_0033D9D0, 0x131C44, v21);
            i32(v19 + 0xC) = -1;
            i32(v19 + 0x10) = 0;
        }
        call(f_00131AA8, 0x131C58, i32(self + 8));
        i32(self + 0x10) = 0;
        i32(self + 8) = 0;
    }
    int32_t v31 = i32(self + 0x18);
    if (v31 != 0) {
        int32_t v33 = i32(v31 + 0xC);
        if (v33 != -1) {
            call(f_0033D9D0, 0x131C84, v33);
            i32(v31 + 0xC) = -1;
            i32(v31 + 0x10) = 0;
        }
        call(f_00131AA8, 0x131C94, i32(self + 0x18));
        i32(self + 0x20) = 0;
        i32(self + 0x18) = 0;
    }
    i32(self + 0x28) = 0;
    int32_t i = 0;
    int32_t v43 = self + 8;
    for (;;) {
        int32_t v47 = 0;
        int32_t v48 = call(f_00130AD0, 0x131CC4, i32(frame.sp + 4), frame.sp, 1);
        int32_t v52 = i32(frame.sp);
        if (v48 != 0) {
            int32_t v58 = i32(v48 + 0x124) + v52 * 0x44;
            int32_t v59 = i32(v58 + 0x20);
            if (v59 != c) {
                call(f_00331E48, 0x131D74, 0x3F1A48 /* "ResourceGetStream: type mismatch (0x%x != 0x%x)" */, v59, c);
            } else {
                i32(i32(frame.sp + 8)) = i32(v58 + 0x24);
                if (i32(0x3CCFB8) == 0) {
                    int32_t v69 = call(f_0012E870, 0x131D18, 0x24, 0x3F1108 /* "ResourceStream::pool" */);
                    i32(0x3CCFB4) = call(f_0012FCF0, 0x131D34, v69, 0x3F1108 /* "ResourceStream::pool" */, 0x20, 0x18);
                }
                v47 = call(f_0012FBE0, 0x131D40, i32(0x3CCFB4));
                int32_t v84 = i32(0x3CCFB8);
                if (v47 != 0) i32(0x3CCFB8) = v84 + 1;
                call(f_00132AE0, 0x131D5C, v47);
                i32(v47 + 4) = v58;
                i32(v47 + 8) = v48;
            }
        }
        i32(v43) = v47;
        v95 = 0;
        if (v47 != 0) {
            ++i;
            int32_t v97 = i32(v47 + 4);
            v43 += 0x10;
            int32_t v102 = i32(v97 + 0x2C) + i32(i32(v47 + 8) + 0x13C);
            i32(self + 0x24) = ((v102 + i32(v97 + 0x28) + 0x7FF) & -2048) - (v102 & -2048);
            if (i < 2) continue;
            call(f_00131E88, 0x131DC8, self);
            v95 = 1;
        }
        return ret(v95);
    }
}
DECOMP_PORT(00131BE0, 0)

static void decomp_00131E00(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12;
    int32_t v15;
    int32_t v14;
    int32_t v7;
    i32(self + 0x28) = b;
    if (i32(self + 0x10) != 0) {
        v7 = i32(self + 0xC);
        if (b < v7) {
            i32(self + 0xC) = (int32_t)0xFFFE7960u;
        } else {
            if (b < v7 + i32(self)) {
                v12 = self + 0x14;
                goto L131E4C;
            }
            i32(self + 0xC) = (int32_t)0xFFFE7960u;
        }
    }
    v12 = self + 0x14;
L131E4C:
    if (i32(v12 + 0xC) != 0) {
        v14 = i32(self + 0x28);
        v15 = i32(v12 + 8);
        if (v14 < v15) {
            i32(v12 + 8) = (int32_t)0xFFFE7960u;
        } else if (v14 >= v15 + i32(self)) i32(v12 + 8) = (int32_t)0xFFFE7960u;
    }
    return tail(f_00131E88, self);
}
DECOMP_PORT(00131E00, 0)

static void decomp_00131E88(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v70;
    int32_t v75;
    int32_t v19;
    int32_t v20;
    int32_t v86;
    int32_t v26;
    int32_t v28;
    int32_t v31;
    int32_t v37;
    int32_t v39;
    int32_t v42;
    int32_t v43;
    int32_t v44;
    int32_t v45;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v57;
    int32_t v58;
    int32_t v59;
    int32_t v62;
    int32_t v63;
    v19 = i32(self + 0x10);
    v20 = i32(self + 0x28);
    if (v19 != 0) {
        if (v19 != 1) {
            v26 = i32(self + 0xC);
        } else {
            if (call(f_00131928, 0x131EEC, i32(self + 8), 0) != 0) i32(self + 0x10) = 2;
            v26 = i32(self + 0xC);
        }
        v28 = v26 + i32(self);
        v20 = v20 < v28 ? v28 : v20;
    }
    v31 = i32(self + 0x20);
    if (v31 != 0) {
        if (v31 != 1) {
            v37 = i32(self + 0x1C);
        } else {
            if (call(f_00131928, 0x131F30, i32(self + 0x18), 0) != 0) i32(self + 0x20) = 2;
            v37 = i32(self + 0x1C);
        }
        v39 = v37 + i32(self);
        v20 = v20 < v39 ? v39 : v20;
    }
    v42 = self + 4;
    v43 = 1;
    for (;;) {
        v44 = i32(v42 + 0xC);
        v45 = 2;
        if (v44 == 0) {
            if (i32(v42 + 4) != 0) {
                i32(v42 + 8) = v20;
                goto L131F9C;
            }
            v45 = 2;
        }
        if (v44 != v45) {
            --v43;
            goto L13206C;
        }
        v45 = i32(v42 + 8) + i32(self) < i32(self + 0x28);
        if (v45 == 0) {
            --v43;
            goto L13206C;
        }
        i32(v42 + 8) = v20;
L131F9C:
        v51 = i32(self);
        v52 = v20;
        v53 = i32(self + 0x24);
        v20 += v51;
        v45 = v53 < v52 + v51;
        v57 = v45 != 0 ? v53 - v52 : v51;
        if (v57 <= 0) {
            i32(v42 + 0xC) = 0;
        } else {
            v58 = i32(v42 + 4);
            v59 = i32(v58 + 4);
            v62 = i32(v42);
            if ((i32(v59 + 0x34) & 8) != 0) {
                call(f_00331E48, 0x132038, 0x3F1AA0 /* "ResourceStreamLoad(%s): resource already resident" */, v59);
                v86 = i32(v58 + 4);
                call(f_003A5E1C, 0x132050, v62, i32(v86 + 0x3C) + 8, i32(v86 + 0x28));
                i32(v58 + 0x14) = v57;
                i32(v58 + 0xC) = -1;
                i32(v58 + 0x10) = v62;
            } else {
                v63 = i32(v58 + 8);
                v70 = i32(v59 + 0x2C) + i32(v63 + 0x13C) + v52;
                v75 = call(f_0033DAB0, 0x132010, quotient(v70, 0x800) + i32(v63 + 0x15C), v62, v57);
                i32(v58 + 0x14) = v57;
                i32(v58 + 0xC) = v75;
                i32(v58 + 0x10) = v62 + (v70 & 0x7FF);
            }
            v45 = 1;
            i32(v42 + 0xC) = 1;
        }
        --v43;
L13206C:
        v42 += 0x10;
        if (v43 < 0) return ret(v45);
    }
}
DECOMP_PORT(00131E88, 0)

static void decomp_001320A8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x1320BC, 0x439FD0));
}
DECOMP_PORT(001320A8, 0)

static void decomp_001320C8(void) {
    int32_t v2 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    if (v1 != 0) {
        v2 = i32(v1 + 0x120);
        if (v1 == b) {
            i32(self) = v2;
            return ret(v2);
        }
        for (;;) {
            if (v2 == 0) break;
            if (v2 == b) {
                v2 = i32(b + 0x120);
                i32(v1 + 0x120) = v2;
                break;
            }
            v1 = v2;
            v2 = i32(v1 + 0x120);
        }
    }
    return ret(v2);
}
DECOMP_PORT(001320C8, kDiffNoResult)

static void decomp_00132110(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9;
    int32_t v15;
    int32_t v22;
    int32_t v27;
    int32_t v28;
    int32_t v30;
    v9 = i32(self + 0x28);
    if (v9 + c < i32(self + 0x24)) {
        if (i32(self + 0x10) == 2) {
            v22 = i32(self + 0xC);
            if (v9 < v22) {
                v28 = self + 0x14;
                goto L1321B4;
            }
            if (v9 < v22 + i32(self)) {
                v27 = i32(self + 4);
                goto L132148;
            }
        }
        v28 = self + 0x14;
L1321B4:
        v30 = v28;
        if (i32(v28 + 0xC) == 2) {
            v22 = i32(v28 + 8);
            v15 = 0;
            if (v9 < v22) return ret(v15);
            if (v9 < v22 + i32(self)) {
                v27 = i32(v30);
                goto L132148;
            }
        }
        v15 = 0;
        return ret(v15);
L132148:
        call(f_003A5E1C, 0x132158, b, v27 + (v9 - v22), c);
        v15 = 1;
        i32(self + 0x28) = i32(self + 0x28) + c;
    } else {
        v15 = 0;
    }
    return ret(v15);
}
DECOMP_PORT(00132110, 0)

static void decomp_00132200(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x28));
}
DECOMP_PORT(00132200, 0)

static void decomp_00132208(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v10 = call(f_0012E870, 0x13222C, 0x2C, 0x3F1AF8 /* "resbuf" */);
    call(f_003A5FD0, 0x132240, v10, 0, 0x2C);
    i32(v10) = self;
    int32_t v23 = call(f_0012E7D0, 0x132254, self * 2, 0x3F1B00 /* "resbufb" */);
    i32(v10 + 8) = 0;
    i32(v10 + 0x10) = 0;
    i32(v10 + 0x14) = v23 + self;
    i32(v10 + 0x20) = 0;
    i32(v10 + 4) = v23;
    i32(v10 + 0x18) = 0;
    i32(v10 + 0x28) = 0;
    i32(v10 + 0x24) = 0;
    return ret(v10);
}
DECOMP_PORT(00132208, 0)

static void decomp_00132298(void) {
    Frame frame(0x30);
    int32_t v10 = result();
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0xC);
    if (v8 != -1) {
        v10 = call(f_0033D9D0, 0x1322C4, v8);
        i32(self + 0xC) = -1;
        i32(self + 0x10) = 0;
    }
    return ret(v10);
}
DECOMP_PORT(00132298, kDiffNoResult)

static void decomp_001322E0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v30;
    int32_t v13 = i32(self + 4);
    if ((i32(v13 + 0x34) & 8) != 0) {
        call(f_00331E48, 0x13236C, 0x3F1AA0 /* "ResourceStreamLoad(%s): resource already resident" */, v13, c, d, d);
        int32_t v40 = i32(self + 4);
        v30 = call(f_003A5E1C, 0x132384, b, i32(v40 + 0x3C) + 8, i32(v40 + 0x28));
        i32(self + 0x14) = c;
        i32(self + 0xC) = -1;
        i32(self + 0x10) = b;
    } else {
        int32_t v18 = i32(self + 8);
        int32_t v25 = i32(v13 + 0x2C) + i32(v18 + 0x13C) + d;
        v30 = call(f_0033DAB0, 0x132348, quotient(v25, 0x800) + i32(v18 + 0x15C), b, c);
        i32(self + 0x14) = c;
        i32(self + 0xC) = v30;
        i32(self + 0x10) = b + (v25 & 0x7FF);
    }
    return ret(v30);
}
DECOMP_PORT(001322E0, kDiffNoResult)

static void decomp_001323B0(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 4);
    int32_t v7 = i32(v1 + 0x2C) + i32(i32(self + 8) + 0x13C);
    return ret(((v7 + i32(v1 + 0x28) + 0x7FF) & -2048) - (v7 & -2048));
}
DECOMP_PORT(001323B0, 0)

// ResLoadAsset
static void decomp_001323E8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v14 = 0;
    int32_t v17 = call(f_00130AD0, 0x132420, self, frame.sp, 1);
    int32_t v21 = i32(frame.sp);
    if (v17 != 0) {
        int32_t v27 = i32(v17 + 0x124) + v21 * 0x44;
        int32_t v28 = i32(v27 + 0x20);
        if (v28 != b) {
            call(f_00331E48, 0x1324C8, 0x3F1A48 /* "ResourceGetStream: type mismatch (0x%x != 0x%x)" */, v28, b);
        } else {
            i32(c) = i32(v27 + 0x24);
            if (i32(0x3CCFB8) == 0) {
                int32_t v37 = call(f_0012E870, 0x132474, 0x24, 0x3F1108 /* "ResourceStream::pool" */);
                i32(0x3CCFB4) = call(f_0012FCF0, 0x132488, v37, 0x3F1108 /* "ResourceStream::pool" */, 0x20, 0x18);
            }
            v14 = call(f_0012FBE0, 0x132494, i32(0x3CCFB4));
            int32_t v51 = i32(0x3CCFB8);
            if (v14 != 0) i32(0x3CCFB8) = v51 + 1;
            call(f_00132AE0, 0x1324B0, v14);
            i32(v14 + 4) = v27;
            i32(v14 + 8) = v17;
        }
    }
    return ret(v14);
}
DECOMP_PORT(001323E8, 0)

static void decomp_001324F0(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(001324F0, kDiffNoResult)

static void decomp_00132500(void) {
    const int32_t self = arg(0);
    int32_t v1 = 0x3F19E0 /* "res:unknown" */;
    if (self != 0 && i32(self - 4) == 0x4D474921) v1 = i32(self - 8);
    return ret(v1);
}
DECOMP_PORT(00132500, 0)

static void decomp_00132528(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return ret(call(f_00131110, 0x132538, self, b, c));
}
DECOMP_PORT(00132528, 0)

static void decomp_00132548(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_00131110, 0x13255C, self, 0, 0));
}
DECOMP_PORT(00132548, 0)

static void decomp_00132568(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v2;
    int32_t v11;
    int32_t v17;
    int32_t v21;
    int32_t i;
    int32_t v23;
    int32_t v25;
    int32_t v28;
    v2 = 0x440000;
    v11 = i32(0x43A0E4);
    if (v11 != 0) {
        for (;;) {
            v17 = v11;
            if (c != 0) {
                v2 = call(f_003A72D8, 0x1325B0, v17, c);
                if (v2 != 0) {
                    v11 = i32(v11 + 0x120);
                    goto L13260C;
                }
            }
            v21 = i32(v11 + 0x140);
            i = 0;
            if (v21 > 0) {
                v23 = 0;
                for (;;) {
                    v25 = v23 + i32(v11 + 0x124);
                    v28 = v11;
                    if ((i32(v25 + 0x34) & 8) != 0) {
                        v2 = call_at(self, 0x1325EC, v25, i32(v25 + 0x20), v28, b);
                        if (v2 == 0) return ret(v2);
                        v21 = i32(v11 + 0x140);
                    }
                    ++i;
                    v2 = i < v21;
                    v23 += 0x44;
                    if (v2 == 0) break;
                }
            }
            v11 = i32(v11 + 0x120);
L13260C:
            if (v11 == 0) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(00132568, kDiffNoResult)

static void decomp_00132638(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v29;
    for (;;) {
        i32(0x43A0DC) = 0;
        v29 = call(f_00130D90, 0x1326B4, self, b, c, d, e, f);
        if (i32(0x43A0DC) == 0 || v29 != 0) return ret(v29);
        call(f_00331E48, 0x13268C, 0x3F1908 /* "ResourceGet(%s): BAD READ, retrying" */, self);
        call(f_0032EBD0, 0x132694);
    }
}
DECOMP_PORT(00132638, 0)

static void decomp_001326F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    return ret(call(f_00130AD0, 0x13270C, self, frame.sp, 0) != 0);
}
DECOMP_PORT(001326F8, 0)

static void decomp_00132720(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v2 = 0x440000;
    int32_t v7 = i32(0x43A0E0);
    for (;;) {
        if (v7 == 0) break;
        v2 = call(f_003A72D8, 0x132758, self, v7);
        if (v2 == 0) {
            v2 = i32(v7 + 0x150) - 1;
            i32(v7 + 0x150) = v2;
            if (v2 != 0) break;
            v2 = call(f_00131050, 0x13277C, 0x43A0E0, v7);
            break;
        }
        v7 = i32(v7 + 0x120);
    }
    return ret(v2);
}
DECOMP_PORT(00132720, kDiffNoResult)

static void decomp_00132798(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v8 = 0;
    int32_t v9 = i32(0x43A0E4);
    for (;;) {
        if (v9 == 0) break;
        if (call(f_003A72D8, 0x1327D8, self, v9) == 0) {
            int32_t v18 = i32(v9 + 0x150);
            i32(v9 + 0x150) = v18 - 1;
            if (v18 != 1) break;
            v8 = 1;
            call(f_00131050, 0x132800, 0x43A0E4, v9);
            break;
        }
        v9 = i32(v9 + 0x120);
    }
    return ret(v8);
}
DECOMP_PORT(00132798, 0)

static void decomp_00132820(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v6 = -1;
    int32_t v7 = i32(0x43A0E4);
    for (;;) {
        if (v7 == 0) break;
        if (call(f_003A72D8, 0x132858, self, v7) == 0) {
            v16 = v6;
            if (v7 == 0) return ret(v16);
            v6 = i32(v7 + 0x144) - i32(v7 + 0x148);
            break;
        }
        v7 = i32(v7 + 0x120);
    }
    v16 = v6;
    return ret(v16);
}
DECOMP_PORT(00132820, 0)

static void decomp_00132890(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7 = call(f_00131260, 0x1328A8, self, 0x43A0E4, 0);
    int32_t v10 = 0;
    if (v7 != 0) v10 = i32(v7 + 0x150) == 1;
    return ret(v10);
}
DECOMP_PORT(00132890, 0)

static void decomp_001328D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A778C, 0x1328F0, 0x439FD8, self);
    int32_t length = call(f_003A78A0, 0x1328F8, 0x439FD8);
    if (i8(length + 0x439FD7) != 0x5C) call(f_003A738C, 0x132918, 0x439FD8, 0x3F1880);
    call(f_00131370, 0x132920);
    call(f_0012FDE8, 0x132928);
    i32(0x43A0D8) = 1;
    return ret(1);
}
DECOMP_PORT(001328D0, kDiffNoResult)

static void decomp_00132948(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i8(self) != 0) {
        call(f_00132720, 0x132970, self);
        i8(self) = 0;
    }
    int32_t v13 = b & 1;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00132948, kDiffNoResult)

static void decomp_001329A8(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3D0000;
    int32_t v6 = i32(0x3CCFB4);
    i32(0x3CCFB8) = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x1329D8, v6, 3);
    i32(0x3CCFB4) = 0;
    return ret(v2);
}
DECOMP_PORT(001329A8, 0)

static void decomp_001329F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x132A0C, i32(0x3CCFB4), self);
    int32_t v13 = i32(0x3CCFB8) - 1;
    i32(0x3CCFB8) = v13;
    if (v13 == 0) {
        int32_t v14 = i32(0x3CCFB4);
        if (v14 == 0) {
            i32(0x3CCFB4) = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x132A3C, v14, 3);
            i32(0x3CCFB4) = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(001329F0, kDiffNoResult)

static void decomp_00132A50(void) {
    Frame frame(0x40);
    if (i32(0x3CCFB8) == 0) {
        int32_t v13 = call(f_0012E870, 0x132A88, 0x24, 0x3F1108 /* "ResourceStream::pool" */);
        i32(0x3CCFB4) = call(f_0012FCF0, 0x132A9C, v13, 0x3F1108 /* "ResourceStream::pool" */, 0x20, 0x18);
    }
    int32_t v24 = call(f_0012FBE0, 0x132AB0, i32(0x3CCFB4));
    int32_t v28 = i32(0x3CCFB8);
    if (v24 != 0) i32(0x3CCFB8) = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(00132A50, 0)

static void decomp_00132AE0(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = -1;
    i32(self) = 0x19AFEE2A;
    i32(self + 0x10) = 0;
    i32(self + 4) = 0;
    i32(self + 8) = 0;
    i32(self + 0x14) = 0;
    return ret(0x19AFEE2A);
}
DECOMP_PORT(00132AE0, kDiffNoResult)

static void decomp_00132B08(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_00132AE0, 0x132B24, self);
    if ((b & 1) == 0) return ret(v9);
    return tail(frame, f_001329F0, self);
}
DECOMP_PORT(00132B08, kDiffNoResult)

static void decomp_00132B58(void) {
    Frame frame(0x40);
    int32_t v25 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v26;
    int32_t v8 = i32(self + 0x140);
    int32_t i = 0;
    if (v8 <= 0) {
        v11 = b & 1;
        v26 = i32(self + 0x154);
    } else {
        v11 = b & 1;
        for (;;) {
            int32_t v17 = i * 0x44 + i32(self + 0x124);
            if ((i32(v17 + 0x34) & 4) != 0) {
                call(f_00331DF0, 0x132BAC, 0x3F10C8 /* "res: extracted resource memory not freed until set unload. (" */, v17, v8);
                v8 = i32(self + 0x140);
            }
            ++i;
            v25 = i < v8;
            if (v25 == 0) {
                v26 = i32(self + 0x154);
                break;
            }
        }
    }
    if (v26 != 0) v25 = call(f_0012DC28, 0x132BE0, v26);
    if (v11 == 0) return ret(v25);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00132B58, kDiffNoResult)

static void decomp_00132C18(void) {
    const int32_t self = arg(0);
    return tail(f_00132548, self);
}
DECOMP_PORT(00132C18, kDiffNoResult)

static void decomp_00132C20(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x132C34, 0x43A0E8));
}
DECOMP_PORT(00132C20, 0)

static void decomp_00132C40(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v39;
    int32_t v13 = 0;
    int32_t v21 = i32(self);
    int32_t v23 = v21 - 1;
    int32_t v25 = (v21 + (int32_t)((uint32_t)v21 >> 0x1F)) >> 1;
    int32_t v26 = v25;
    for (;;) {
        if (v25 <= 0) {
            v39 = 0;
            break;
        }
        int32_t v36 = call(f_003A72D8, 0x132CE4, self + i32(self + b * 4 + 8) + i32(self + 0x48) * v26 + 0x4C, c);
        if (v36 == 0) {
            i32(d) = v26;
            v39 = 1;
            break;
        }
        if (v36 <= 0) {
            v23 = v26;
        } else {
            v13 = v26;
        }
        int32_t v40 = v23 - v13;
        v25 = (v40 + (int32_t)((uint32_t)v40 >> 0x1F)) >> 1;
        v26 = v13 + v25;
    }
    return ret(v39);
}
DECOMP_PORT(00132C40, 0)

static void decomp_00132D28(void) {
    Frame frame(0x480);
    int32_t v77 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14 = i32(self);
    int32_t v15 = v14;
    if (v15 > 0) {
        int32_t v17 = 0;
        for (;;) {
            int32_t v18 = v17 + 1;
            int32_t v20 = v18;
            if (v18 < v15) {
                int32_t v23 = v18;
                int32_t v24 = i32(self + 0x48);
                for (;;) {
                    int32_t v33 = self + i32(self + b * 4 + 8);
                    if (call(f_003A72D8, 0x132DB0, v33 + v24 * v17 + 0x4C, v33 + v24 * v23 + 0x4C) >= 0) {
                        v17 = v23;
                    } else {
                        int32_t v41 = i32(self + 0x48);
                        call(f_003A5E1C, 0x132DD0, frame.sp, v41 * v17 + self + 0x4C, v41);
                        int32_t v51 = i32(self + 0x48);
                        call(f_003A5E1C, 0x132DF0, v51 * v17 + self + 0x4C, v51 * v23 + self + 0x4C, v51);
                        int32_t v65 = i32(self + 0x48);
                        call(f_003A5E1C, 0x132E08, v65 * v17 + self + 0x4C, frame.sp, v65);
                        v17 = v23;
                    }
                    v14 = i32(self);
                    v23 = v17 + 1;
                    if (v23 >= v14) {
                        v20 = v18;
                        break;
                    }
                    v24 = i32(self + 0x48);
                }
            }
            v15 = v14;
            v77 = v20 < v15;
            v17 = v20;
            if (v77 == 0) break;
        }
    }
    return ret(v77);
}
DECOMP_PORT(00132D28, 0)

static void decomp_00132E60(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return ret(self + i32(self + c * 4 + 8) + i32(self + 0x48) * b + 0x4C);
}
DECOMP_PORT(00132E60, 0)

static void decomp_00132E88(void) {
    const int32_t self = arg(0);
    return ret(i32(self));
}
DECOMP_PORT(00132E88, 0)

static void decomp_00132E90(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(00132E90, 0)

static void decomp_00132E98(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v13 = call(f_00132638, 0x132EC8, self, 0x53544142, frame.sp, 0, 0, frame.sp + 4);
    int32_t v17 = i32(frame.sp);
    if (v13 == 0) {
        call(f_00331DF0, 0x132EE4, 0x3F1B08 /* "Can't find string table %s" */, self);
        v17 = i32(frame.sp);
    }
    if (v17 != 0) call(f_00331DF0, 0x132F00, 0x3F1B28 /* "Wrong string table version %x (expecting %x) in %s" */, v17, 0, self);
    return ret(v13);
}
DECOMP_PORT(00132E98, 0)

static void decomp_00132F18(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v5
    if (self == 0) return;
    return tail(f_00133508, self, 3);
}
DECOMP_PORT(00132F18, kDiffNoResult)

static void decomp_00132F30(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v5
    if (self == 0) return;
    return tail(f_001334E0, self, 3);
}
DECOMP_PORT(00132F30, kDiffNoResult)

static void decomp_00132F48(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x132F5C, 0x43A0F0));
}
DECOMP_PORT(00132F48, 0)

static void decomp_00132F68(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1 = i32(self + 4);
    int32_t v3 = v1 + c;
    if (v1 >= 0) {
        int32_t v4 = i32(self);
        if (i32(v4 + 4) >= v3) {
            int32_t v9 = i32(v4);
            i32(self + 4) = v3;
            int32_t v10 = v9 + v1;
            i32(b) = v10;
            return ret(v10);
        }
    }
    i32(self + 8) = 1;
    return ret(1);
}
DECOMP_PORT(00132F68, kDiffNoResult)

static void decomp_00132FA8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v17;
    int32_t v9 = i32(self + 4);
    if (v9 < 0) {
        v17 = 1;
    } else {
        int32_t v12 = i32(self);
        v17 = 1;
        if (i32(v12 + 4) >= v9 + c) {
            v17 = call(f_003A5E1C, 0x132FF0, b, i32(v12) + v9, c);
            i32(self + 4) = i32(self + 4) + c;
            return ret(v17);
        }
    }
    i32(self + 8) = v17;
    return ret(v17);
}
DECOMP_PORT(00132FA8, 0)

static void decomp_00133020(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 4);
    if (v7 >= 0) {
        int32_t v10 = i32(self);
        if (i32(v10 + 4) >= v7 + 4) {
            call(f_003A5E1C, 0x13306C, frame.sp, i32(v10) + v7, 4);
            i32(self + 4) = i32(self + 4) + 4;
            return ret(call(f_00132FA8, 0x133094, self, b, i32(frame.sp)));
        }
    }
    i32(self + 8) = 1;
    return ret(call(f_00132FA8, 0x133094, self, b, i32(frame.sp)));
}
DECOMP_PORT(00133020, 0)

static void decomp_001330A8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v6 = i32(self + 4);
    if (v6 < 0) {
        v14 = 1;
    } else {
        int32_t v9 = i32(self);
        v14 = 1;
        if (i32(v9 + 4) >= v6 + 4) {
            v14 = call(f_003A5E1C, 0x1330EC, b, i32(v9) + v6, 4);
            i32(self + 4) = i32(self + 4) + 4;
            return ret(v14);
        }
    }
    i32(self + 8) = v14;
    return ret(v14);
}
DECOMP_PORT(001330A8, 0)

static void decomp_00133118(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v6 = i32(self + 4);
    if (v6 < 0) {
        v14 = 1;
    } else {
        int32_t v9 = i32(self);
        v14 = 1;
        if (i32(v9 + 4) >= v6 + 4) {
            v14 = call(f_003A5E1C, 0x13315C, b, i32(v9) + v6, 4);
            i32(self + 4) = i32(self + 4) + 4;
            return ret(v14);
        }
    }
    i32(self + 8) = v14;
    return ret(v14);
}
DECOMP_PORT(00133118, kDiffNoResult)

static void decomp_00133188(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15;
    int32_t v7 = i32(self + 4);
    if (v7 < 0) {
        v15 = 1;
    } else {
        int32_t v10 = i32(self);
        v15 = 1;
        if (i32(v10 + 4) >= v7 + c) {
            v15 = call(f_003A5E1C, 0x1331CC, i32(v10) + v7, b, c);
            i32(self + 4) = i32(self + 4) + c;
            return ret(v15);
        }
    }
    i32(self + 8) = v15;
    return ret(v15);
}
DECOMP_PORT(00133188, 0)

static void decomp_001331F8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t length2;
    int32_t length;
    int32_t v13;
    int32_t v14;
    length = call(f_003A78A0, 0x133218, b);
    v13 = i32(self + 4);
    i32(frame.sp) = length;
    if (v13 >= 0) {
        v14 = i32(self);
        if (i32(v14 + 4) >= v13 + 4) {
            call(f_003A5E1C, 0x133250, i32(v14) + v13, frame.sp, 4);
            i32(self + 4) = i32(self + 4) + 4;
            goto L133268;
        }
    }
    i32(self + 8) = 1;
L133268:
    length2 = call(f_003A78A0, 0x133270, b);
    return ret(call(f_00133188, 0x133280, self, b, length2));
}
DECOMP_PORT(001331F8, 0)

static void decomp_00133298(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v13;
    f32(frame.sp) = x0;
    int32_t v7 = i32(self + 4);
    if (v7 < 0) {
        v13 = 1;
    } else {
        int32_t v9 = i32(self);
        v13 = 1;
        if (i32(v9 + 4) >= v7 + 4) {
            v13 = call(f_003A5E1C, 0x1332E0, i32(v9) + v7, frame.sp, 4);
            i32(self + 4) = i32(self + 4) + 4;
            return ret(v13);
        }
    }
    i32(self + 8) = v13;
    return ret(v13);
}
DECOMP_PORT(00133298, 0)

static void decomp_00133308(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13;
    i32(frame.sp) = b;
    int32_t v7 = i32(self + 4);
    if (v7 < 0) {
        v13 = 1;
    } else {
        int32_t v9 = i32(self);
        v13 = 1;
        if (i32(v9 + 4) >= v7 + 4) {
            v13 = call(f_003A5E1C, 0x133350, i32(v9) + v7, frame.sp, 4);
            i32(self + 4) = i32(self + 4) + 4;
            return ret(v13);
        }
    }
    i32(self + 8) = v13;
    return ret(v13);
}
DECOMP_PORT(00133308, kDiffNoResult)

static void decomp_00133378(void) {
    const int32_t self = arg(0);
    if (i32(self + 8) == 0) return ret(0);
    i32(self + 8) = 0;
    return ret(1);
}
DECOMP_PORT(00133378, 0)

static void decomp_00133398(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 4);
    int32_t v2 = 0;
    if (v1 >= 0) v2 = v1 < i32(i32(self) + 4);
    return ret(v2);
}
DECOMP_PORT(00133398, 0)

static void decomp_001333B8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(001333B8, 0)

static void decomp_001333C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 4) = b;
    return;
}
DECOMP_PORT(001333C0, kDiffNoResult)

static void decomp_001333C8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self);
    i32(self + 4) = i32(v1 + 4);
    return ret(v1);
}
DECOMP_PORT(001333C8, 0)

static void decomp_001333D8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 4) = 0;
    return;
}
DECOMP_PORT(001333D8, kDiffNoResult)

static void decomp_001333E0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003305A8, 0x1333FC, b, i32(self), i32(self + 4));
    return ret(1);
}
DECOMP_PORT(001333E0, 0)

static void decomp_00133410(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00330268, 0x13342C, b, i32(self), i32(self + 4));
    return ret(1);
}
DECOMP_PORT(00133410, 0)

static void decomp_00133440(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0012E870, 0x133460, 0xC, 0x3F1B70 /* "MemStreamPtr" */);
    i32(v9) = self;
    i32(v9 + 4) = 0;
    i32(v9 + 8) = 0;
    return ret(v9);
}
DECOMP_PORT(00133440, 0)

static void decomp_00133480(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v12 = call(f_0012E870, 0x1334AC, 8, 0x3F1B60 /* "MemStream" */);
    i32(v12 + 4) = self;
    i32(v12) = call(f_0012E7D0, 0x1334C0, self, 0x3F1B60 /* "MemStream" */);
    return ret(v12);
}
DECOMP_PORT(00133480, 0)

static void decomp_001334E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0;
    i32(self + 4) = 0x2BAD2BAD;
    if ((b & 1) == 0) return ret(0x2BAD2BAD);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001334E0, kDiffNoResult)

static void decomp_00133508(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call(f_0012DC38, 0x133530, v7);
    int32_t v13 = b & 1;
    i32(self + 4) = 0;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00133508, kDiffNoResult)

static void decomp_00133568(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    uint64_t v53;
    Num r20 = f32(b + 0xC);
    Num r21 = f32(b);
    Num r25 = f32(b + 4);
    Num r28 = f32(b + 8);
    Num r34 = r20 * f32(c + 0xC) + r21 * f32(c) + r25 * f32(c + 4) + r28 * f32(c + 8);
    if (r34 < 0.0f) {
        f32(b) = -r21;
        r34 = -r34;
        f32(b + 4) = -r25;
        f32(b + 8) = -r28;
        f32(b + 0xC) = -r20;
    }
    Num r49 = sqrt(abs(1.0f - r34 * r34));
    if (!(abs(r49) < 1.1920929e-07f)) {
        Num r55 = 1.0f / r49;
        uint64_t v56 = call_wide(f_003A3CC8, 0x133678, r49);
        uint64_t v61 = call_wide(f_003A3CC8, 0x133684, r34);
        int32_t v66 = call(f_0039BEE0, 0x133690, v56, v61);
        Num r72 = call_f(f_003A30D0, 0x133698, v66);
        Num r80 = call_f(f_0039BD68, 0x1336A8, Num((1.0f - x0) * r72)) * r55;
        Num r84 = call_f(f_0039BD68, 0x1336B4, Num(x0 * r72)) * r55;
        v53 = 0;
        Num r88 = f32(b + 0xC) * r80;
        Num r90 = f32(c + 0xC) * r84;
        Num r92 = f32(b + 8) * r80;
        Num r93 = f32(c + 8) * r84;
        Num r95 = f32(b);
        Num r96 = f32(b + 4) * r80;
        Num r97 = f32(c);
        Num r98 = f32(c + 4) * r84;
        Num r99 = r92 + r93;
        f32(frame.sp + 8) = r92;
        Num r100 = r88 + r90;
        f32(frame.sp + 4) = r96;
        Num r101 = r95 * r80;
        f32(frame.sp + 0x14) = r98;
        Num r102 = r97 * r84;
        f32(frame.sp + 0xC) = r88;
        Num r103 = r96 + r98;
        f32(frame.sp + 0x18) = r93;
        f32(frame.sp) = r101;
        f32(frame.sp + 0x10) = r102;
        Num r106 = r101 + r102;
        f32(frame.sp + 0x1C) = r90;
        f32(self + 4) = r103;
        f32(self + 8) = r99;
        f32(self) = r106;
        Num r111 = r100 * r100 + r99 * r99 + r103 * r103 + r106 * r106;
        f32(self + 0xC) = r100;
        if (!(abs(r111) <= 1.1920929e-07f)) {
            Num r116 = rsqrt(1.0f, r111);
            f32(self + 0xC) = r100 * r116;
            f32(self) = r106 * r116;
            f32(self + 4) = r103 * r116;
            f32(self + 8) = r99 * r116;
        } else {
            v53 = 1;
        }
    } else {
        v53 = u64(b);
        uint64_t v54 = u64(b + 8);
        u64(self) = v53;
        u64(self + 8) = v54;
    }
    return ret(v53);
}
DECOMP_PORT(00133568, kDiffNoResult)

static void decomp_001337D0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x1337E4, 0x43A0F8));
}
DECOMP_PORT(001337D0, 0)

static void decomp_001337F0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t length;
    int32_t v23;
    int32_t i;
    int32_t v25;
    int32_t v27;
    int32_t v29;
    int32_t v30;
    int32_t j;
    int32_t v33;
    int32_t v34;
    int32_t v36;
    int32_t v37;
    int32_t v47;
    int32_t v48;
    int32_t v51;
    int32_t v53;
    int32_t v56;
    int32_t v59;
    int32_t v62;
    int32_t v64;
    int32_t v66;
    int32_t v67;
    int32_t v69;
    int32_t v70;
    int32_t v74;
    int32_t v79;
    int32_t v80;
    int32_t v81;
    int32_t v82;
    int32_t v83;
    i32(frame.sp + 4) = c;
    i32(frame.sp) = self;
    length = call(f_003A78A0, 0x133830, c);
    i32(frame.sp + 8) = 1;
    if ((length & 3) == 0) {
        i = 0;
        v25 = 0;
        if (length > 0 && b > 0) {
            v27 = 0x440000;
            for (;;) {
                v29 = 0;
                v30 = 0x43A100;
                j = 0;
                v33 = -64;
                v34 = i32(frame.sp + 4) + v25;
                for (;;) {
                    v36 = v29 * 0x40;
                    v37 = i8(v34);
                    if (i32(0x3CD004) != 0) {
                        i32(0x3CD004) = 0;
                        i32(frame.sp + 0x10) = v33;
                        i32(frame.sp + 0x20) = v30;
                        i32(frame.sp + 0x30) = v27;
                        call(f_003A5FD0, 0x1338B0, v27 - 0x5F00, 0xFF, 0x100);
                        v27 = i32(frame.sp + 0x30);
                        v30 = i32(frame.sp + 0x20);
                        v47 = 0x3CCFC0;
                        v33 = i32(frame.sp + 0x10);
                        v48 = 0;
                        for (;;) {
                            v51 = i8(v47 + 1);
                            v53 = i8(v47 + 2);
                            i8(i8(v47) + 0x43A100) = v48;
                            v56 = i8(v47 + 3);
                            i8(v51 + 0x43A100) = v48 + 1;
                            v59 = i8(v47 + 4);
                            i8(v53 + 0x43A100) = v48 + 2;
                            v62 = i8(v47 + 5);
                            i8(v56 + 0x43A100) = v48 + 3;
                            v64 = v48 + 5;
                            v66 = v48 + 6;
                            v67 = i8(v47 + 6);
                            i8(v59 + 0x43A100) = v48 + 4;
                            v69 = v48 + 7;
                            v70 = i8(v47 + 7);
                            v48 += 8;
                            i8(v62 + 0x43A100) = v64;
                            i8(v67 + 0x43A100) = v66;
                            i8(v70 + 0x43A100) = v69;
                            v47 += 8;
                            if (v48 >= 0x40) break;
                        }
                    }
                    v74 = u8(v37 + v30);
                    v29 = v36 | v74;
                    ++j;
                    if ((v74 & v33) == 0) {
                        ++v34;
                        if (j < 4) continue;
                        if ((v29 & (int32_t)0xFF000000u) == 0) {
                            v79 = i < b;
                            v80 = 0x10;
                            if (v79 == 0) {
                                v81 = v25 + 4;
                            } else {
                                v81 = v25 + 4;
                                v82 = i32(frame.sp);
                                for (;;) {
                                    v83 = v82 + i;
                                    ++i;
                                    i8(v83) = (int32_t)((uint32_t)v29 >> (v80 & 0x1F));
                                    v79 = i < b;
                                    v80 -= 8;
                                    if (v79 == 0) break;
                                    v82 = i32(frame.sp);
                                    if (v80 < 0) {
                                        v25 = v81;
                                        goto L1339E8;
                                    }
                                }
                            }
                            v25 = v81;
L1339E8:
                            v23 = i32(frame.sp + 8);
                            if (v25 >= length) return ret(v23);
                            if (v79 != 0) break;
                            goto L1339FC;
                        }
                    }
                    i32(frame.sp + 8) = 0;
                    goto L1339FC;
                }
            }
        }
L1339FC:
        v23 = i32(frame.sp + 8);
    } else {
        v23 = 0;
    }
    return ret(v23);
}
DECOMP_PORT(001337F0, 0)

static void decomp_00133A30(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x133A44, 0x43A200));
}
DECOMP_PORT(00133A30, 0)

static void decomp_00133A50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t i;
    int32_t v9;
    int32_t v10;
    int32_t v11;
    int32_t v12;
    int32_t j;
    int32_t v14;
    i = 0;
    v9 = 0;
    if (d > 0) {
        v10 = 0 < d;
        if (b > 0) {
            v11 = v9 + 4;
            for (;;) {
                v12 = 0;
                j = 0;
                v14 = self + v9;
                for (;;) {
                    v12 *= 0x100;
                    if (v10 != 0) v12 |= u8(c + i);
                    ++j;
                    ++i;
                    if (j >= 3) {
                        v10 = i < d;
                        i8(v14 + 3) = u8((v12 & 0x3F) + 0x3CCFC0);
                        i8(v14 + 2) = u8(((int32_t)((uint32_t)v12 >> 6) & 0x3F) + 0x3CCFC0);
                        i8(v14 + 1) = u8(((int32_t)((uint32_t)v12 >> 0xC) & 0x3F) + 0x3CCFC0);
                        i8(v14) = u8(((int32_t)((uint32_t)v12 >> 0x12) & 0x3F) + 0x3CCFC0);
                        v9 = v11;
                        if (v10 == 0) goto L133B20;
                        v11 = v9 + 4;
                        if (v9 < b) break;
                        goto L133B20;
                    }
                    v10 = i < d;
                }
            }
        }
    }
L133B20:
    i8(self + v9) = 0;
    return ret(1);
}
DECOMP_PORT(00133A50, 0)

static void decomp_00133B30(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    call(f_0010B830, 0x133B70, 0x43A2B8);
    i32(0x3CD010) = i32(0x43A2BC);
    call(f_0010B830, 0x133B90, 0x43A2A8);
    i32(0x3CD018) = i32(0x43A2AC);
    call(f_0010B830, 0x133BA8, 0x43A298);
    i32(0x3CD020) = i32(0x43A29C);
    call(f_0010B830, 0x133BC0, 0x43A288);
    i32(0x3CD028) = i32(0x43A28C);
    call(f_0010B830, 0x133BD8, 0x43A278);
    i32(0x3CD030) = i32(0x43A27C);
    call(f_0010B830, 0x133BF0, 0x43A268);
    i32(0x3CD038) = i32(0x43A26C);
    call(f_0010B830, 0x133C08, 0x43A258);
    i32(0x3CD050) = i32(0x43A25C);
    call(f_0010B830, 0x133C28, 0x43A248);
    i32(0x3CD058) = i32(0x43A24C);
    call(f_0010B830, 0x133C40, 0x43A238);
    i32(0x3CD060) = i32(0x43A23C);
    call(f_0010B830, 0x133C58, 0x43A228);
    i32(0x3CD068) = i32(0x43A22C);
    call(f_0010B830, 0x133C70, 0x43A218);
    i32(0x3CD070) = i32(0x43A21C);
    call(f_0010B830, 0x133C88, 0x43A208);
    int32_t v101 = i32(0x43A20C);
    i32(0x3CD078) = v101;
    if (self != 0) {
        v101 = call(f_00134DD0, 0x133C9C, self);
        int32_t v105 = v101;
        if (v105 != 0) {
            int32_t i = 1;
            int32_t v115 = call_at(i32(i32(v105) + 0xC), 0x133CBC, v105, 0);
            if (v115 != 0) {
                int32_t v120 = i32(v115);
                for (;;) {
                    int32_t v126 = call_at(i32(v120 + 8), 0x133CEC, v115);
                    if (call(f_003A72D8, 0x133CF8, 0x3F1B80 /* "s_dist" */, v126) == 0) {
                        int32_t v143 = call_at(i32(i32(v115) + 0x18), 0x133D20, v115, 0x3F1B88 /* "name" */, i32(0x3CD090));
                        int32_t v150 = i32(i32(v115) + 0x28);
                        i32(0x3CD090) = v143;
                        f32(0x3CD094) = call_f_at(v150, 0x133D40, v115, 0x3F1B90 /* "conv" */, Num(f32(0x3CD094)));
                    }
                    int32_t v162 = call_at(i32(i32(v115) + 8), 0x133D5C, v115);
                    if (call(f_003A72D8, 0x133D68, 0x3F1B98 /* "l_dist" */, v162) == 0) {
                        int32_t v179 = call_at(i32(i32(v115) + 0x18), 0x133D90, v115, 0x3F1B88 /* "name" */, i32(0x3CD098));
                        int32_t v186 = i32(i32(v115) + 0x28);
                        i32(0x3CD098) = v179;
                        f32(0x3CD09C) = call_f_at(v186, 0x133DB0, v115, 0x3F1B90 /* "conv" */, Num(f32(0x3CD09C)));
                    }
                    int32_t v198 = call_at(i32(i32(v115) + 8), 0x133DD0, v115);
                    if (call(f_003A72D8, 0x133DDC, 0x3F1BA0 /* "speed" */, v198) == 0) {
                        int32_t v215 = call_at(i32(i32(v115) + 0x18), 0x133E04, v115, 0x3F1B88 /* "name" */, i32(0x3CD0A0));
                        int32_t v222 = i32(i32(v115) + 0x28);
                        i32(0x3CD0A0) = v215;
                        f32(0x3CD0A4) = call_f_at(v222, 0x133E24, v115, 0x3F1B90 /* "conv" */, Num(f32(0x3CD0A4)));
                    }
                    int32_t v233 = call_at(i32(i32(v115) + 8), 0x133E3C, v115);
                    if (call(f_003A72D8, 0x133E48, 0x3F1BA8 /* "liquid_volume" */, v233) == 0) {
                        int32_t v250 = call_at(i32(i32(v115) + 0x18), 0x133E70, v115, 0x3F1B88 /* "name" */, i32(0x3CD0A8));
                        int32_t v257 = i32(i32(v115) + 0x28);
                        i32(0x3CD0A8) = v250;
                        f32(0x3CD0AC) = call_f_at(v257, 0x133E90, v115, 0x3F1B90 /* "conv" */, Num(f32(0x3CD0AC)));
                    }
                    int32_t v268 = call_at(i32(i32(v115) + 8), 0x133EAC, v115);
                    if (call(f_003A72D8, 0x133EB8, 0x3F1BB8 /* "eng_disp" */, v268) == 0) {
                        int32_t v285 = call_at(i32(i32(v115) + 0x18), 0x133EE0, v115, 0x3F1B88 /* "name" */, i32(0x3CD0B0));
                        int32_t v292 = i32(i32(v115) + 0x28);
                        i32(0x3CD0B0) = v285;
                        f32(0x3CD0B4) = call_f_at(v292, 0x133F00, v115, 0x3F1B90 /* "conv" */, Num(f32(0x3CD0B4)));
                    }
                    int32_t v303 = call_at(i32(i32(v115) + 8), 0x133F1C, v115);
                    if (call(f_003A72D8, 0x133F28, 0x3F1BC8 /* "mass" */, v303) == 0) {
                        int32_t v320 = call_at(i32(i32(v115) + 0x18), 0x133F50, v115, 0x3F1B88 /* "name" */, i32(0x3CD0B8));
                        int32_t v327 = i32(i32(v115) + 0x28);
                        i32(0x3CD0B8) = v320;
                        f32(0x3CD0BC) = call_f_at(v327, 0x133F70, v115, 0x3F1B90 /* "conv" */, Num(f32(0x3CD0BC)));
                    }
                    int32_t v338 = call_at(i32(i32(v115) + 8), 0x133F8C, v115);
                    if (call(f_003A72D8, 0x133F98, 0x3F1BD0 /* "ui_width" */, v338) == 0) {
                        int32_t v355 = call_at(i32(i32(v115) + 0x18), 0x133FC0, v115, 0x3F1B88 /* "name" */, i32(0x3CD0C0));
                        int32_t v358 = i32(v115);
                        int32_t v362 = i32(v358 + 0x28);
                        i32(0x3CD0C0) = v355;
                        f32(0x3CD0C4) = call_f_at(v362, 0x133FE0, v115, 0x3F1B90 /* "conv" */, v358, Num(f32(0x3CD0C4)));
                    }
                    int32_t v369 = i;
                    ++i;
                    v115 = call_at(i32(i32(v105) + 0xC), 0x134000, v105, v369);
                    if (v115 == 0) break;
                    v120 = i32(v115);
                }
            }
            v101 = call(f_00134D60, 0x134014, v105);
        }
    }
    return ret(v101);
}
DECOMP_PORT(00133B30, kDiffNoResult)
