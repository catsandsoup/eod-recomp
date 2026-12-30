// Water: a tree of square cells around the cameras, waves that spread between them, and the surface they draw.
// Unused: nothing in the shipped game calls 0x326188, which would make it, and the effects only reset its pointer (0x3DC134) at the start and free
// it at the end. The code is a tree of square cells: each has a parent (+0x108), four children (+0x10C), a depth (+0x19C) and neighbours, and named
// sources disturb it.
// Limits: one body of water per track; a second stops the game. Cells come from a pool that grows.
// Memory it takes, bytes: "WaterCell::pool" 36, "water root" 88.
// State: 0x3DC13C, 0x3DC138, 0x3DC134, 0x406408, 0x4232A0, 0x423298, 0x4232B0, 0x4232A8, 0x423290, 0x423288.
// Called by: effects.
// Native code around it: native_world.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/water.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_0012F3C8(void), f_0012FBC0(void), f_0012FBE0(void), f_0012FCF0(void);
void f_0013D460(void), f_002114B0(void), f_002117E8(void), f_002117F0(void), f_00212118(void), f_0031BD88(void), f_0031C460(void);
void f_0031C5A8(void), f_0031C6F0(void), f_0031C7E0(void), f_0031C7E8(void), f_0031CA30(void), f_0031CC40(void), f_0031CE58(void);
void f_0031CFE0(void), f_0031D078(void), f_0031D288(void), f_0031D380(void), f_0031D458(void), f_0031D688(void), f_0031D810(void);
void f_0031D9D0(void), f_0031D9E8(void), f_0031DB68(void), f_0031DE40(void), f_0031E5B8(void), f_0031E7E0(void), f_0031E908(void);
void f_0031F4A0(void), f_0031FFD8(void), f_003205D8(void), f_00320BC8(void), f_00321328(void), f_00321A90(void), f_00322828(void);
void f_00323550(void), f_00323E20(void), f_003246E8(void), f_00324808(void), f_00324928(void), f_00324B20(void), f_00325110(void);
void f_003256A0(void), f_00325A50(void), f_00325AD0(void), f_003264B8(void), f_003267F8(void), f_00326888(void), f_00326918(void);
void f_003269A8(void), f_00326B80(void), f_00326E38(void), f_00326EC8(void), f_00326F90(void), f_003271F0(void), f_00331DF0(void);
void f_00331E48(void), f_0034FC68(void), f_00351320(void), f_00355290(void), f_00361708(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// WaterCellNew
static void decomp_0031C3D0(void) {
    Frame frame(0x40);
    if (water::cells_in_use() == 0) {
        int32_t v13 = call(f_0012E870, 0x31C408, 0x24, 0x4231B0 /* "WaterCell::pool" */);
        water::cell_pool() = call(f_0012FCF0, 0x31C41C, v13, 0x4231B0 /* "WaterCell::pool" */, 0x20, 0x1BC);
    }
    int32_t v24 = call(f_0012FBE0, 0x31C430, water::cell_pool());
    int32_t v28 = water::cells_in_use();
    if (v24 != 0) water::cells_in_use() = v28 + 1;
    return tail(frame, f_0012FBC0, water::cell_pool(), v24);
}
DECOMP_PORT(0031C3D0, 0)

// WaterCellInit
static void decomp_0031C460(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    call(f_003A5FD0, 0x31C49C, self, 0, 0x100);
    i32(self + 0x100) = self;
    i32(self + 0x108) = 0;
    i32(self + 0x104) = self + 0x80;
    call(f_003A5FD0, 0x31C4BC, self + 0x10C, 0, 0x10);
    call(f_003A5FD0, 0x31C4CC, self + 0x11C, 0, 0x20);
    call(f_003A5FD0, 0x31C4DC, self + 0x13C, 0, 0x20);
    i32(self + 0x15C) = 0;
    uint64_t v44 = u64(c + 8);
    uint64_t v45 = u64(c + 0x10);
    uint64_t v46 = u64(c + 0x18);
    u64(self + 0x160) = u64(c);
    u64(self + 0x168) = v44;
    u64(self + 0x170) = v45;
    u64(self + 0x178) = v46;
    uint64_t v48 = u64(c + 0x28);
    u64(self + 0x180) = u64(c + 0x20);
    u64(self + 0x188) = v48;
    f32(self + 0x190) = x0;
    f32(self + 0x194) = x1;
    i32(self + 0x19C) = 0;
    i32(self + 0x198) = -1;
    i32(self + 0x1A0) = 1;
    call(f_003A5FD0, 0x31C56C, self + 0x1A4, 0, 0x10);
    i32(self + 0x1B4) = b;
    i32(self + 0x1B8) = 0;
    call(f_003264B8, 0x31C580, b, self);
    return ret(self);
}
DECOMP_PORT(0031C460, 0)

// WaterCellInitIn
static void decomp_0031C5A8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_003A5FD0, 0x31C5D4, self, 0, 0x100);
    i32(self + 0x108) = b;
    i32(self + 0x100) = self;
    i32(self + 0x104) = self + 0x80;
    call(f_003A5FD0, 0x31C5F4, self + 0x10C, 0, 0x10);
    call(f_003A5FD0, 0x31C604, self + 0x11C, 0, 0x20);
    call(f_003A5FD0, 0x31C614, self + 0x13C, 0, 0x20);
    i32(self + 0x15C) = 0;
    call(f_00326F90, 0x31C628, b, self + 0x184, c);
    uint64_t v43 = u64(b + 0x168);
    uint64_t v44 = u64(b + 0x170);
    uint64_t v45 = u64(b + 0x178);
    u64(self + 0x160) = u64(b + 0x160);
    u64(self + 0x168) = v43;
    u64(self + 0x170) = v44;
    u64(self + 0x178) = v45;
    i32(self + 0x180) = i32(b + 0x180);
    Num r51 = f32(b + 0x190);
    i32(self + 0x198) = c;
    int32_t v53 = i32(b + 0x1B4);
    int32_t v54 = i32(b + 0x19C);
    i32(self + 0x1B8) = 0;
    f32(self + 0x190) = r51 * 0.5f;
    i32(self + 0x19C) = v54 + 1;
    Num r57 = f32(b + 0x194);
    i32(self + 0x1A0) = 3;
    i32(self + 0x1B4) = v53;
    f32(self + 0x194) = r57 * 0.5f;
    call(f_003264B8, 0x31C6C0, v53, self);
    call(f_0031CC40, 0x31C6C8, self);
    call(f_0031D688, 0x31C6D0, self);
    return ret(self);
}
DECOMP_PORT(0031C5A8, 0)

// WaterCellDestroy
static void decomp_0031C6F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    int32_t v24;
    i32(self + 0x1A0) = 0;
    int32_t v7 = i32(self + 0x10C);
    if (v7 != 0) {
        call(f_0031C6F0, 0x31C71C, v7, 3);
        i32(self + 0x10C) = 0;
    }
    int32_t v14 = i32(self + 0x110);
    if (v14 == 0) {
        v19 = i32(self + 0x114);
    } else {
        call(f_0031C6F0, 0x31C734, v14, 3);
        i32(self + 0x110) = 0;
        v19 = i32(self + 0x114);
    }
    if (v19 == 0) {
        v24 = i32(self + 0x118);
    } else {
        call(f_0031C6F0, 0x31C74C, v19, 3);
        i32(self + 0x114) = 0;
        v24 = i32(self + 0x118);
    }
    if (v24 != 0) {
        call(f_0031C6F0, 0x31C764, v24, 3);
        i32(self + 0x118) = 0;
    }
    call(f_0031D380, 0x31C770, self);
    int32_t v35 = call(f_00325A50, 0x31C77C, i32(self + 0x1B4), self);
    i32(self + 0x1B4) = 0;
    if ((b & 1) != 0) {
        call(f_0012FBC0, 0x31C794, water::cell_pool(), self);
        v35 = water::cells_in_use() - 1;
        water::cells_in_use() = v35;
        if (v35 == 0) {
            int32_t v46 = water::cell_pool();
            if (v46 == 0) {
                water::cell_pool() = 0;
            } else {
                v35 = call_at(i32(i32(v46 + 0x20) + 8), 0x31C7C4, v46, 3);
                water::cell_pool() = 0;
            }
        }
    }
    return ret(v35);
}
DECOMP_PORT(0031C6F0, 0)

// WaterCellStep
static void decomp_0031C7E0(void) {
    const int32_t self = arg(0);
    return tail(f_0031DE40, self);
}
DECOMP_PORT(0031C7E0, kDiffNoResult)

// WaterCellPush
static void decomp_0031C7E8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v52;
    int32_t v5 = (int16_t)c;
    Num r25 = f32(b + 4);
    Num r26 = f32(b) - f32(self + 0x184);
    Num r27 = f32(b + 8);
    Num r28 = f32(self + 0x160);
    Num r29 = f32(self + 0x190);
    f32(frame.sp) = r26;
    Num r31 = f32(self + 0x178);
    Num r32 = r25 - f32(self + 0x188);
    Num r33 = f32(self + 0x194);
    i16(frame.sp + 0x10) = v5;
    f32(frame.sp + 4) = r32;
    Num r35 = r27 - f32(self + 0x18C);
    f32(frame.sp + 8) = r35;
    Num r42 = (r26 * r28 + r32 * f32(self + 0x164) + r35 * f32(self + 0x168)) / r29;
    Num r48 = (r26 * r31 + r32 * f32(self + 0x17C) + r35 * f32(self + 0x180)) / r33;
    if (!(r42 < -1.0f)) {
        v52 = 0;
        if (1.0f < r42 || r48 < -1.0f) return ret(v52);
        if (!(1.0f < r48)) {
            if (v5 == i16(0x406408)) {
                v52 = 1;
                return ret(v52);
            }
            call(f_002117E8, 0x31C91C, i32(0x3DC128), i32(0x3DC12C));
            Num r72 = call_f(f_00212118, 0x31C92C, frame.sp + 0x10, Num(f32(b)), Num(f32(b + 8)));
            call(f_002117F0, 0x31C934);
            int32_t v91 = to_int((1.0f - r48) * 4.0f + 0.5f);
            int32_t v93 = to_int((r42 + 1.0f) * 4.0f + 0.5f);
            int32_t v96 = 0 >= v91 ? 0 : v91;
            int32_t v97 = 0 >= v93 ? 0 : v93;
            int32_t v100 = 6 >= v96 ? v96 : 7;
            int32_t v101 = 6 >= v97 ? v97 : 7;
            call(f_00326B80, 0x31C9A4, self, frame.sp + 0x20, v101, v100);
            int32_t v116 = 1;
            Num r121 = f32(frame.sp + 0x24) + to_float(i16(v101 * 2 + (v100 * 0x10 + i32(self + 0x100)))) * 6.103702e-06f;
            f32(frame.sp + 0x24) = r121;
            if (!(r72 < r121)) v116 = 0;
            v52 = v116;
            return ret(v52);
        }
    }
    v52 = 0;
    return ret(v52);
}
DECOMP_PORT(0031C7E8, 0)

// WaterCellPushDeep
static void decomp_0031CA30(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r65;
    Num r66;
    Num r67;
    int32_t v9;
    int32_t v77;
    Num r78;
    int32_t v16;
    int32_t v23;
    int32_t v24;
    int32_t v30;
    int32_t v36;
    int32_t v100;
    int32_t v102;
    int32_t v104;
    int32_t v106;
    int32_t v45;
    Num r54;
    Num r56;
    Num r57;
    Num r58;
    Num r60;
    v9 = u16(0x406408) << 0x10;
    v16 = i32(self + 0x10C);
    if (v16 == 0) {
        v24 = i32(self + 0x110);
    } else {
        if (call(f_0031C7E8, 0x31CA78, v16, b, v9 >> 0x10) != 0) {
            v23 = i32(self + 0x10C);
            goto L31CAF0;
        }
        v24 = i32(self + 0x110);
    }
    if (v24 == 0) {
        v30 = i32(self + 0x114);
    } else {
        if (call(f_0031C7E8, 0x31CA9C, v24, b, v9 >> 0x10) != 0) {
            v23 = i32(self + 0x110);
            goto L31CAF0;
        }
        v30 = i32(self + 0x114);
    }
    if (v30 == 0) {
        v36 = i32(self + 0x118);
    } else {
        if (call(f_0031C7E8, 0x31CAC0, v30, b, v9 >> 0x10) != 0) {
            v23 = i32(self + 0x114);
            goto L31CAF0;
        }
        v36 = i32(self + 0x118);
    }
    if (v36 == 0 || call(f_0031C7E8, 0x31CAE4, v36, b, v9 >> 0x10) == 0) {
        r54 = f32(b + 4);
        r56 = f32(b) - f32(self + 0x184);
        r57 = f32(b + 8);
        r58 = f32(self + 0x178);
        r60 = f32(self + 0x194);
        f32(frame.sp) = r56;
        r65 = f32(self + 0x160);
        r66 = r54 - f32(self + 0x188);
        r67 = f32(self + 0x190);
        f32(frame.sp + 4) = r66;
        v77 = i32(self + 0x100);
        r78 = r57 - f32(self + 0x18C);
        f32(frame.sp + 8) = r78;
        v100 = to_int((1.0f - (r56 * r58 + r66 * f32(self + 0x17C) + r78 * f32(self + 0x180)) / r60) * 4.0f + 0.5f);
        v102 = to_int(((r56 * r65 + r66 * f32(self + 0x164) + r78 * f32(self + 0x168)) / r67 + 1.0f) * 4.0f + 0.5f);
        v104 = 0 >= v100 ? 0 : v100;
        v45 = 6 < v104;
        v106 = 0 >= v102 ? 0 : v102;
        i16((6 >= v106 ? v106 : 7) * 2 + ((v45 == 0 ? v104 : 7) * 0x10 + v77)) = to_int(x0 * 32767.0f);
        return ret(v45);
    }
    v23 = i32(self + 0x118);
L31CAF0:
    v45 = call(f_0031CA30, 0x31CAFC, v23, b, x0);
    return ret(v45);
}
DECOMP_PORT(0031CA30, 0)

// WaterCellFillFromParent
static void decomp_0031CC40(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v101;
    int32_t v6 = 0;
    i32(frame.sp + 0x20) = i32(self + 0x104);
    int32_t v18 = i32(self + 0x198);
    int32_t v19 = i32(self + 0x100);
    uint64_t v22 = u64(0x4232A0);
    u64(frame.sp) = u64(0x423298);
    u64(frame.sp + 8) = v22;
    int32_t v24 = i32(self + 0x108);
    uint64_t v27 = u64(0x4232B0);
    u64(frame.sp + 0x10) = u64(0x4232A8);
    u64(frame.sp + 0x18) = v27;
    int32_t v28 = frame.sp + v18 * 4;
    int32_t v30 = i32(v24 + 0x104);
    int32_t v31 = i32(v24 + 0x100);
    int32_t v32 = i32(v28 + 0x10);
    int32_t v33 = i32(v28);
    int32_t v34 = 1;
    for (;;) {
        int32_t v40 = (v34 + (int32_t)((uint32_t)v34 >> 0x1F)) >> 1;
        int32_t v47 = v6 * 0x10;
        int32_t v48 = (v32 + ((v6 + (int32_t)((uint32_t)v6 >> 0x1F)) >> 1)) * 0x10;
        int32_t v49 = (v32 + (3 >= v40 ? v40 : 3)) * 0x10;
        int32_t v50 = v48 + v30;
        int32_t v51 = v49 + v30;
        int32_t v52 = v48 + v31;
        int32_t v53 = v49 + v31;
        int32_t v54 = v47 + v19;
        int32_t i = 0;
        int32_t v56 = v47 + i32(frame.sp + 0x20);
        for (;;) {
            int32_t v63 = (i + (int32_t)((uint32_t)(i + 1) >> 0x1F) + 1) >> 1;
            int32_t v68 = (v33 + ((i + (int32_t)((uint32_t)i >> 0x1F)) >> 1)) * 2;
            int32_t v69 = (3 >= v63 ? v63 : 3) * 2;
            int32_t v83 = i16(v68 + v52) + i16(v69 + v53) + (i16(v68 + v53) + i16(v69 + v52));
            ++i;
            i16(v54) = (-1 < v83 ? v83 : v83 + 3) >> 2;
            v54 += 2;
            int32_t v96 = i16(v68 + v50) + i16(v69 + v51) + (i16(v68 + v51) + i16(v69 + v50));
            i16(v56) = (-1 < v96 ? v96 : v96 + 3) >> 2;
            v56 += 2;
            if (i >= 8) {
                v6 = v34;
                v101 = v6 < 8;
                v34 = v6 + 1;
                if (v101 != 0) break;
                return ret(v101);
            }
        }
    }
}
DECOMP_PORT(0031CC40, kDiffNoResult)

// WaterCellSetNeighbour
static void decomp_0031CE58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2;
    int32_t v41;
    int32_t v10;
    int32_t v43;
    int32_t v12;
    int32_t v13;
    int32_t v44;
    int32_t v15;
    int32_t v16;
    int32_t v54;
    int32_t v25;
    int32_t v27;
    int32_t v28;
    int32_t v30;
    int32_t v31;
    v2 = i32(self + 0x198);
    if ((uint32_t)v2 >= (uint32_t)2) {
        v25 = (uint32_t)(v2 - 1) < (uint32_t)2;
        if (b != 1) {
            if (b != 3) goto L31CF30;
            v30 = i32(self + 0x108);
            v31 = i32(v30 + 0x134);
            if (v31 == 0) goto L31CF30;
            v27 = v25 * 4;
            if (i32(v31 + 0x19C) != i32(v30 + 0x19C)) goto L31CF30;
            v28 = v31 + 0x10C;
        } else {
            v27 = v25 * 4;
            v28 = i32(self + 0x108) + 0x10C;
        }
        return ret(i32(v28 + v27));
    }
    v10 = (uint32_t)(v2 - 1) < (uint32_t)2 ? 2 : 3;
    if (b == 3) {
        v12 = i32(self + 0x108);
        v13 = v10 * 4;
        return ret(i32(v12 + v13 + 0x10C));
    }
    if (b == 1) {
        v15 = i32(self + 0x108);
        v16 = i32(v15 + 0x124);
        if (v16 != 0 && i32(v16 + 0x19C) == i32(v15 + 0x19C)) return ret(i32(v16 + v10 * 4 + 0x10C));
    }
L31CF30:
    if (v2 != 0 && v2 != 3) {
        v41 = (uint32_t)v2 < (uint32_t)2 ? 0 : 3;
        if (b == 0) {
            v12 = i32(self + 0x108);
            v13 = v41 * 4;
            return ret(i32(v12 + v13 + 0x10C));
        }
        if (b != 2) return ret(0);
        v43 = i32(self + 0x108);
        v44 = i32(v43 + 0x12C);
    } else {
        v41 = (uint32_t)v2 < (uint32_t)2 ? 1 : 2;
        if (b == 2) {
            v12 = i32(self + 0x108);
            v13 = v41 * 4;
            return ret(i32(v12 + v13 + 0x10C));
        }
        if (b != 0) return ret(0);
        v43 = i32(self + 0x108);
        v44 = i32(v43 + 0x11C);
    }
    if (v44 != 0) {
        v54 = v41 * 4;
        if (i32(v44 + 0x19C) == i32(v43 + 0x19C)) return ret(i32(v44 + v54 + 0x10C));
    }
    return ret(0);
    return ret(i32(v12 + v13 + 0x10C));
}
DECOMP_PORT(0031CE58, 0)

// WaterCellForgetDependent
static void decomp_0031CFE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(self + 0x15C);
    int32_t v5 = v4;
    int32_t i = 0;
    if (v5 > 0) {
        int32_t v8 = i * 4;
        for (;;) {
            if (i32(self + v8 + 0x13C) == b) {
                int32_t v11 = v5 - 1;
                int32_t v12 = i;
                int32_t v13 = v12 < v11;
                i32(self + 0x15C) = v11;
                if (v13 != 0) {
                    for (;;) {
                        int32_t v16 = v12 * 4;
                        v13 = self + v12 * 4 + 0x140;
                        ++v12;
                        i32(self + v16 + 0x13C) = i32(v13);
                        if (v12 >= v11) break;
                    }
                }
                return ret(v13);
            }
            ++i;
            v5 = v4;
            v8 = i * 4;
            if (i >= v5) break;
        }
    }
    return tail(f_00331DF0, 0x423330 /* "water: couldn't find %x's dependent %x" */, self, b);
}
DECOMP_PORT(0031CFE0, kDiffNoResult)

// WaterCellJoin
static void decomp_0031D078(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v23;
    int32_t v12 = c * 8;
    int32_t v14 = self + v12 + 0x11C;
    int32_t v17 = i32(v14);
    if (v17 != b) {
        if (v17 == 0) {
            v23 = i32(self + 0x19C);
        } else {
            call(f_0031D288, 0x31D0C8, self, c);
            v23 = i32(self + 0x19C);
        }
        int32_t v24 = i32(b + 0x19C);
        i32(v14) = b;
        if (v23 != v24) {
            int32_t v45 = i32(self + 0x198);
            if ((uint32_t)(v45 - 1) >= (uint32_t)2) {
                if (c != 0) {
                    if (c != 2) {
                        i16(self + v12 + 0x120) = 4;
                    } else {
                        i16(self + 0x130) = 3;
                    }
                } else {
                    i16(self + 0x120) = 0;
                }
            } else if (c != 0) {
                if (c != 2) {
                    i16(self + v12 + 0x120) = 0;
                } else {
                    i16(self + 0x130) = 7;
                }
            } else {
                i16(self + 0x120) = 4;
            }
            if ((uint32_t)(v45 - 2) >= (uint32_t)2) {
                if (c != 1) {
                    if (c != 3) {
                        i16(self + v12 + 0x122) = 0;
                    } else {
                        i16(self + 0x13A) = 4;
                    }
                } else {
                    i16(self + 0x12A) = 7;
                }
            } else if (c != 1) {
                if (c != 3) {
                    i16(self + v12 + 0x122) = 4;
                } else {
                    i16(self + 0x13A) = 0;
                }
            } else {
                i16(self + 0x12A) = 3;
            }
            v17 = i32(self + 0x108);
            if (b != v17) {
                int32_t v73 = i32(b + 0x15C);
                v17 = v73 + 1;
                i32(b + 0x15C) = v17;
                i32(b + v73 * 4 + 0x13C) = self;
            }
        } else {
            if (c != 0 && c != 3) {
                int32_t v28 = self + v12;
                if (c != 1) {
                    i16(v28 + 0x120) = 7;
                    i16(v28 + 0x122) = 0;
                } else {
                    i16(self + 0x12A) = 7;
                    i16(self + 0x128) = 0;
                }
            } else {
                int32_t v32 = self + v12;
                i16(v32 + 0x122) = 0;
                i16(v32 + 0x120) = 0;
            }
            uint64_t v37 = u64(0x423290);
            u64(frame.sp) = u64(0x423288);
            u64(frame.sp + 8) = v37;
            v17 = call(f_0031D078, 0x31D160, b, self, i32(frame.sp + c * 4));
        }
    }
    return ret(v17);
}
DECOMP_PORT(0031D078, kDiffNoResult)

// WaterCellPart
static void decomp_0031D288(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v15;
    int32_t v7 = b * 8;
    int32_t v10 = self + v7 + 0x11C;
    int32_t v11 = i32(v10);
    int32_t v12 = self + v7;
    int32_t v13 = i32(self + 0x19C);
    int32_t v14 = i32(v11 + 0x19C);
    i32(v10) = 0;
    i16(v12 + 0x122) = 0;
    i16(v12 + 0x120) = 0;
    if (v14 == v13) {
        int32_t v23 = frame.sp + b * 4;
        uint64_t v26 = u64(0x423290);
        u64(frame.sp) = u64(0x423288);
        u64(frame.sp + 8) = v26;
        v15 = v11 + i32(v23) * 8;
        if (i32(v15 + 0x11C) == self) {
            uint64_t v33 = u64(0x423290);
            u64(frame.sp) = u64(0x423288);
            u64(frame.sp + 8) = v33;
            call(f_0031D288, 0x31D35C, v11, i32(v23));
            v15 = call(f_00326EC8, 0x31D36C, v11, 2, 0);
        }
    } else {
        v15 = i32(self + 0x108);
        if (v11 != v15) v15 = call(f_0031CFE0, 0x31D2DC, v11, self);
    }
    return ret(v15);
}
DECOMP_PORT(0031D288, kDiffNoResult)

// WaterCellPartAll
static void decomp_0031D380(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v24;
    int32_t v29;
    int32_t v34;
    int32_t i;
    int32_t v36;
    int32_t v38;
    if (i32(self + 0x11C) == 0) {
        v12 = i32(self + 0x124);
    } else {
        call(f_0031D288, 0x31D3A8, self, 0);
        v12 = i32(self + 0x124);
    }
    if (v12 != 0) call(f_0031D288, 0x31D3C0, self, 1);
    if (i32(self + 0x12C) != 0) call(f_0031D288, 0x31D3D4, self, 2);
    v24 = i32(self + 0x134);
    if (v24 == 0) {
L31D434:
        for (;;) {
            v29 = i32(self + 0x15C);
            break;
        }
    } else {
        v24 = call(f_0031D288, 0x31D3E8, self, 3);
        v29 = i32(self + 0x15C);
    }
    for (;;) {
        if (v29 <= 0) return ret(v24);
        v34 = i32(self + 0x13C);
        i = 0;
        v36 = v34 + 0x11C;
        for (;;) {
            v38 = i32(v36);
            v36 += 8;
            if (v38 == self) {
                call(f_0031D288, 0x31D424, v34, i);
                v24 = call(f_00326EC8, 0x31D434, v34, 2, 0);
                goto L31D434;
            }
            ++i;
            v24 = (uint32_t)i < (uint32_t)4;
            if (v24 == 0) break;
        }
    }
}
DECOMP_PORT(0031D380, kDiffNoResult)

// WaterCellPlaceChildren
static void decomp_0031D458(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    int32_t v78;
    Num r34;
    Num r37;
    int32_t v15 = frame.sp + 0x50;
    int32_t v17 = frame.sp + 0x40;
    int32_t v19 = self + 0x10C;
    int32_t v21 = self + 0x1A4;
    uint64_t v26 = u64(self + 0x168);
    uint64_t v27 = u64(self + 0x170);
    uint64_t v28 = u64(self + 0x178);
    u64(frame.sp) = u64(self + 0x160);
    u64(frame.sp + 8) = v26;
    u64(frame.sp + 0x10) = v27;
    u64(frame.sp + 0x18) = v28;
    uint64_t v30 = u64(self + 0x188);
    u64(frame.sp + 0x20) = u64(self + 0x180);
    u64(frame.sp + 0x28) = v30;
    int32_t v31 = i32(v19);
    for (;;) {
        if (v31 == 0) {
            uint64_t v40 = u64(0x4232C0);
            u64(frame.sp + 0x40) = u64(0x4232B8);
            u64(frame.sp + 0x48) = v40;
            uint64_t v44 = u64(0x4232D0);
            u64(frame.sp + 0x50) = u64(0x4232C8);
            u64(frame.sp + 0x58) = v44;
            Num r45 = f32(self + 0x190);
            r34 = f32(self + 0x194);
            Num r50 = f32(self + 0x178);
            Num r51 = f32(v17) * r45 * 0.5f;
            Num r53 = f32(self + 0x184) + f32(self + 0x160) * r51;
            f32(frame.sp + 0x24) = r53;
            Num r57 = f32(self + 0x188) + f32(self + 0x164) * r51;
            f32(frame.sp + 0x28) = r57;
            Num r61 = f32(self + 0x18C) + f32(self + 0x168) * r51;
            f32(frame.sp + 0x2C) = r61;
            Num r64 = f32(v15) * r34 * 0.5f;
            f32(frame.sp + 0x24) = r53 + r50 * r64;
            f32(frame.sp + 0x28) = r57 + f32(self + 0x17C) * r64;
            f32(frame.sp + 0x2C) = r61 + f32(self + 0x180) * r64;
            r37 = r45 * 0.5f;
        } else {
            Num r33 = f32(self + 0x190);
            r34 = f32(self + 0x194);
            int32_t v36 = i32(v31 + 0x18C);
            u64(frame.sp + 0x24) = u64(v31 + 0x184);
            i32(frame.sp + 0x2C) = v36;
            r37 = r33 * 0.5f;
        }
        v15 += 4;
        v17 += 4;
        v19 += 4;
        f32(v21) = call_f(f_0031BD88, 0x31D63C, frame.sp, r37, Num(r34 * 0.5f));
        v21 += 4;
        v78 = (uint32_t)v21 < (uint32_t)(self + 0x1B4);
        if (v78 == 0) return ret(v78);
        v31 = i32(v19);
    }
}
DECOMP_PORT(0031D458, kDiffNoResult)

// WaterCellFindNeighbour
static void decomp_0031D688(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v14;
    int32_t v19;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v49;
    int32_t v50;
    int32_t v52;
    int32_t v53;
    int32_t v58;
    v13 = i32(self + 0x1A0) & 2;
    v14 = 0;
    if (v13 != 0) {
        v19 = self;
        for (;;) {
            if (call(f_0031CE58, 0x31D6E0, v19, v14) == 0) {
                v31 = i32(self + 0x198);
                if (v31 == 0 && (uint32_t)(v14 - 2) < (uint32_t)2) {
                    v30 = self;
                } else {
                    if (v31 == 1) {
                        if (v14 == 0) {
                            v30 = self;
                            goto L31D75C;
                        }
                        if (v14 == 3) {
                            v30 = self;
                            goto L31D75C;
                        }
                    }
                    if (v31 == 2 && (uint32_t)v14 < (uint32_t)2) {
                        v30 = self;
                    } else {
                        if (v31 != 3 || (uint32_t)(v14 - 1) >= (uint32_t)2) {
                            v49 = i32(self + 0x108);
                            v50 = v14 * 8;
                            v52 = i32(v49 + v50 + 0x11C);
                            v53 = self + v50;
                            if (v52 == 0) {
                                i32(self + v50 + 0x11C) = 0;
                                i16(v53 + 0x122) = 0;
                                i16(v53 + 0x120) = 0;
                                ++v14;
                                goto L31D7CC;
                            }
                            v58 = v49 + v50;
                            if (i32(v52 + 0x19C) == i32(v49 + 0x19C) - 1) {
                                call(f_0031DB68, 0x31D798, v52, v49, v14);
                                v58 = i32(self + 0x108) + v50;
                            }
                            v30 = self;
                            v29 = i32(v58 + 0x11C);
                            goto L31D7A8;
                        }
                        v30 = self;
                    }
                }
L31D75C:
                v29 = i32(self + 0x108);
            } else {
                v29 = call(f_0031CE58, 0x31D6F0, self, v14);
                v30 = self;
            }
L31D7A8:
            call(f_0031D078, 0x31D7B0, v30, v29, v14);
            ++v14;
L31D7CC:
            v19 = self;
            if ((uint32_t)v14 >= (uint32_t)4) {
                v13 = i32(self + 0x1A0) ^ 2;
                i32(self + 0x1A0) = v13;
                break;
            }
        }
    }
    return ret(v13);
}
DECOMP_PORT(0031D688, kDiffNoResult)

// WaterCellSplit
static void decomp_0031D810(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v93;
    int32_t v58;
    int32_t v12 = 0;
    int32_t v20 = self + 0x1A4;
    int32_t v22 = self + 0x10C;
    int32_t v23 = i32(self + 0x19C);
    for (;;) {
        if (i32(v22) != 0) {
            v58 = i32(v22 + 4);
        } else {
            int32_t v25 = v23 + 1;
            if (v25 < 4) {
                int32_t v33 = water::cells_in_use();
                if (f32(v20) < f32(v25 * 4 + 0x423788)) {
                    if (v33 == 0) {
                        int32_t v36 = call(f_0012E870, 0x31D8B0, 0x24, 0x4231B0 /* "WaterCell::pool" */);
                        water::cell_pool() = call(f_0012FCF0, 0x31D8C4, v36, 0x4231B0 /* "WaterCell::pool" */, 0x20, 0x1BC);
                    }
                    int32_t v47 = call(f_0012FBE0, 0x31D8D0, water::cell_pool());
                    int32_t v51 = water::cells_in_use();
                    if (v47 != 0) water::cells_in_use() = v51 + 1;
                    i32(v22) = call(f_0031C5A8, 0x31D8F0, v47, self, v12);
                    v23 = i32(self + 0x19C);
                }
            }
            v58 = i32(v22 + 4);
        }
        int32_t v59 = v12 + 1;
        if (v58 == 0) {
            int32_t v60 = v23 + 1;
            if (v60 < 4) {
                int32_t v68 = water::cells_in_use();
                if (f32(v20 + 4) < f32(v60 * 4 + 0x423788)) {
                    if (v68 == 0) {
                        int32_t v71 = call(f_0012E870, 0x31D940, 0x24, 0x4231B0 /* "WaterCell::pool" */);
                        water::cell_pool() = call(f_0012FCF0, 0x31D954, v71, 0x4231B0 /* "WaterCell::pool" */, 0x20, 0x1BC);
                    }
                    int32_t v82 = call(f_0012FBE0, 0x31D960, water::cell_pool());
                    int32_t v86 = water::cells_in_use();
                    if (v82 != 0) water::cells_in_use() = v86 + 1;
                    i32(v22 + 4) = call(f_0031C5A8, 0x31D980, v82, self, v59);
                    v23 = i32(self + 0x19C);
                }
            }
        }
        v12 += 2;
        v20 += 8;
        v93 = (uint32_t)v12 < (uint32_t)4;
        v22 += 8;
        if (v93 == 0) return ret(v93);
    }
}
DECOMP_PORT(0031D810, kDiffNoResult)

// WaterCellFlipSwap
static void decomp_0031D9D0(void) {
    const int32_t self = arg(0);
    i32(self + 0x1A0) = i32(self + 0x1A0) ^ 8;
    return tail(f_0031D9E8, self);
}
DECOMP_PORT(0031D9D0, kDiffNoResult)

// WaterCellSwap
static void decomp_0031D9E8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v16;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v31;
    int32_t v43;
    int32_t v45;
    v12 = i32(self + 0x108);
    if (v12 != 0) {
        v12 = i32(self + 0x1A0) & 8;
        if (v12 == 0) {
            v16 = 0;
            v20 = self + 0x11C;
            v21 = 0;
            for (;;) {
                v22 = i32(v20);
                if (v22 == 0) {
                    ++v16;
                } else {
                    if ((i32(v22 + 0x1A0) & 8) == 0) {
                        ++v16;
                    } else {
                        if (i32(v22 + 0x19C) < i32(self + 0x19C)) {
                            ++v16;
                            call(f_0031D9D0, 0x31DA80, v22);
                            v20 += 8;
                            goto L31DB34;
                        }
                        v31 = i32(self + 0x198);
                        if ((v31 != 0 || (uint32_t)(v16 - 2) >= (uint32_t)2) && (v31 != 1 || (v16 != 0 && v16 != 3))) {
                            if (v31 != 2 || (uint32_t)v16 >= (uint32_t)2) {
                                if (v31 != 3 || (uint32_t)(v16 - 1) >= (uint32_t)2) {
                                    v43 = i32(self + 0x108);
                                    v45 = i32(v43 + v21 + 0x11C);
                                    if (v45 == 0) {
                                        ++v16;
                                        goto L31DB30;
                                    }
                                    if (i32(v45 + 0x19C) < i32(v43 + 0x19C)) {
                                        call(f_0031D9D0, 0x31DB14, i32(v20));
                                        ++v16;
                                        goto L31DB30;
                                    }
                                    ++v16;
                                    if ((i32(v45 + 0x1A0) & 8) == 0) goto L31DB30;
                                    call(f_0031D9D0, 0x31DB30, v45);
                                    goto L31DB30;
                                }
                            }
                        }
                        ++v16;
                    }
                }
L31DB30:
                v20 += 8;
L31DB34:
                v12 = (uint32_t)v16 < (uint32_t)4;
                v21 += 8;
                if (v12 == 0) break;
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(0031D9E8, kDiffNoResult)

// WaterCellLinkChild
static void decomp_0031DB68(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v16;
    int32_t v48;
    int32_t v38;
    int32_t v25;
    int32_t v59;
    int32_t v13;
    int32_t v63;
    v13 = i32(b + 0x198);
    if (i32(b + 0x108) != self) {
        if (v13 == 0) {
            v16 = 1;
            if (c == 0) goto L31DC80;
        }
        if (v13 == 2) {
            v16 = 1;
            if (c == 3) goto L31DC80;
        }
        if ((v13 != 0 || c != 1) && (v13 != 2 || c != v13)) {
            if (v13 == 1) {
                v16 = 2;
                if (c == v13) goto L31DC80;
            }
            v16 = 0;
            if (v13 == 3) {
                v25 = v16 * 4;
                if (c != 0) goto L31DC84;
                v16 = 2;
            }
        } else {
            v16 = 3;
        }
    } else {
        if (v13 == 1) {
            v16 = 0;
            if (c == 0) goto L31DC80;
        }
        if (v13 == 3) {
            v16 = 0;
            if (c == 1) goto L31DC80;
        }
        if (v13 == 0) {
            v16 = 1;
            if (c == 2) goto L31DC80;
        }
        if (v13 == 2) {
            v16 = 1;
            if (c == 1) goto L31DC80;
        }
        if (v13 == 1) {
            v16 = 2;
            if (c == 3) goto L31DC80;
        }
        v16 = 3;
        if (v13 == 3) {
            if (c != 2) {
                v25 = v16 * 4;
                goto L31DC84;
            }
            v16 = 2;
        }
    }
L31DC80:
    v25 = v16 * 4;
L31DC84:
    v38 = self + v25 + 0x10C;
    if (i32(v38) == 0) {
        if (water::cells_in_use() == 0) {
            v48 = call(f_0012E870, 0x31DCBC, 0x24, 0x4231B0 /* "WaterCell::pool" */);
            water::cell_pool() = call(f_0012FCF0, 0x31DCD0, v48, 0x4231B0 /* "WaterCell::pool" */, 0x20, 0x1BC);
        }
        v59 = call(f_0012FBE0, 0x31DCDC, water::cell_pool());
        v63 = water::cells_in_use();
        if (v59 != 0) water::cells_in_use() = v63 + 1;
        v25 = call(f_0031C5A8, 0x31DCFC, v59, self, v16);
        i32(v38) = v25;
    }
    return ret(v25);
}
DECOMP_PORT(0031DB68, kDiffNoResult)

// WaterCellCopyEdge
static void decomp_0031DD28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v46;
    int32_t v5 = b * 4;
    int32_t v7 = i32(self + 0x104);
    int32_t v9 = i32(self + 0x100);
    int32_t i = 0;
    uint64_t v13 = u64(0x4232A0);
    u64(frame.sp) = u64(0x423298);
    u64(frame.sp + 8) = v13;
    uint64_t v17 = u64(0x4232B0);
    u64(frame.sp + 0x10) = u64(0x4232A8);
    u64(frame.sp + 0x18) = v17;
    int32_t v18 = i32(self + v5 + 0x10C);
    int32_t v19 = frame.sp + v5;
    int32_t v21 = i32(v19);
    int32_t v22 = i32(v18 + 0x104);
    int32_t v23 = i32(v18 + 0x100);
    int32_t v25 = i32(v19 + 0x10);
    for (;;) {
        int32_t v27 = i * 0x20;
        int32_t v29 = v27 + v23;
        int32_t v30 = v21 * 2 + (v25 + i) * 0x10;
        int32_t v31 = v27 + v22;
        int32_t v32 = v30 + v9;
        int32_t v34 = v30 + v7;
        i16(v32) = u16(v29);
        i16(v34) = u16(v31);
        i16(v32 + 2) = u16(v29 + 4);
        i16(v34 + 2) = u16(v31 + 4);
        i16(v32 + 4) = u16(v29 + 8);
        i16(v34 + 4) = u16(v31 + 8);
        i16(v32 + 6) = u16(v29 + 0xC);
        ++i;
        v46 = i < 4;
        i16(v34 + 6) = u16(v31 + 0xC);
        if (v46 == 0) return ret(v46);
    }
}
DECOMP_PORT(0031DD28, 0)

// WaterCellSimulate
static void decomp_0031DE40(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v320;
    int32_t v322;
    Num r416;
    int32_t v423;
    int32_t i = 1;
    Num r37 = call_f(f_002114B0, 0x31DEA0) * 4.5f;
    Num r41 = r37 * r37;
    Num r43 = 2.0f - r41 * 4.0f;
    int32_t v44 = call(f_003269A8, 0x31DEE4, self, 0);
    int32_t v50 = call(f_00326888, 0x31DEF4, self, 0);
    int32_t v53 = i32(self + 0x100);
    int32_t v55 = i32(self + 0x104);
    int32_t v78 = to_int((r41 * to_float(v44 + i16(v53 + 0x10) + (i16(v53 + 2) + v50)) + r43 * to_float(i16(v53)) - to_float(i16(v55))) * 0.997f);
    int32_t v80 = -32768 < v78 ? v78 : -32768;
    i16(v55) = 0x7FFE >= v80 ? v80 : 0x7FFF;
    int32_t v83 = call(f_00326918, 0x31DF84, self, 0);
    int32_t v89 = call(f_00326888, 0x31DF94, self, 7);
    int32_t v92 = i32(self + 0x100);
    int32_t v94 = i32(self + 0x104);
    int32_t v117 = to_int((r41 * to_float(v83 + i16(v92 + 0x1E) + (i16(v92 + 0xC) + v89)) + r43 * to_float(i16(v92 + 0xE)) - to_float(i16(v94 + 0xE))) * 0.997f);
    int32_t v119 = -32768 < v117 ? v117 : -32768;
    i16(v94 + 0xE) = 0x7FFE >= v119 ? v119 : 0x7FFF;
    int32_t v122 = call(f_003269A8, 0x31E024, self, 7);
    int32_t v128 = call(f_003267F8, 0x31E034, self, 0);
    int32_t v131 = i32(self + 0x100);
    int32_t v133 = i32(self + 0x104);
    int32_t v156 = to_int((r41 * to_float(v122 + i16(v131 + 0x72) + (i16(v131 + 0x60) + v128)) + r43 * to_float(i16(v131 + 0x70)) - to_float(i16(v133 + 0x70))) * 0.997f);
    int32_t v158 = -32768 < v156 ? v156 : -32768;
    i16(v133 + 0x70) = 0x7FFE >= v158 ? v158 : 0x7FFF;
    int32_t v161 = call(f_00326918, 0x31E0C4, self, 7);
    int32_t v167 = call(f_003267F8, 0x31E0D4, self, 7);
    int32_t v170 = i32(self + 0x100);
    int32_t v172 = i32(self + 0x104);
    int32_t v192 = to_int((r41 * to_float(v161 + i16(v170 + 0x7C) + (i16(v170 + 0x6E) + v167)) + r43 * to_float(i16(v170 + 0x7E)) - to_float(i16(v172 + 0x7E))) * 0.997f);
    int32_t v194 = -32768 < v192 ? v192 : -32768;
    i16(v172 + 0x7E) = 0x7FFE >= v194 ? v194 : 0x7FFF;
    for (;;) {
        int32_t v199 = call(f_00326888, 0x31E164, self, i);
        int32_t v202 = i * 2;
        int32_t v207 = v202 + i32(self + 0x100);
        int32_t v208 = i;
        int32_t v210 = v202 + i32(self + 0x104);
        ++i;
        int32_t v231 = to_int((r41 * to_float(v199 + i16(v207 + 0x10) + (i16(v207 + 2) + i16(v207 - 2))) + r43 * to_float(i16(v207)) - to_float(i16(v210))) * 0.997f);
        int32_t v233 = -32768 < v231 ? v231 : -32768;
        i16(v210) = 0x7FFE >= v233 ? v233 : 0x7FFF;
        int32_t v236 = call(f_003267F8, 0x31E208, self, v208);
        int32_t v243 = v202 + i32(self + 0x100);
        int32_t v245 = v202 + i32(self + 0x104);
        int32_t v266 = to_int((r41 * to_float(v236 + i16(v243 + 0x72) + (i16(v243 + 0x6E) + i16(v243 + 0x60))) + r43 * to_float(i16(v243 + 0x70)) - to_float(i16(v245 + 0x70))) * 0.997f);
        int32_t v268 = -32768 < v266 ? v266 : -32768;
        i16(v245 + 0x70) = 0x7FFE >= v268 ? v268 : 0x7FFF;
        if (i >= 7) {
            int32_t j = 1;
            for (;;) {
                int32_t v280 = call(f_003269A8, 0x31E2CC, self, j);
                int32_t v283 = j * 0x10;
                int32_t v288 = v283 + i32(self + 0x100);
                int32_t v289 = j;
                int32_t v291 = v283 + i32(self + 0x104);
                ++j;
                int32_t v312 = to_int((r41 * to_float(v280 + i16(v288 + 0x10) + (i16(v288 + 2) + i16(v288 - 0x10))) + r43 * to_float(i16(v288)) - to_float(i16(v291))) * 0.997f);
                int32_t v314 = -32768 < v312 ? v312 : -32768;
                i16(v291) = 0x7FFE >= v314 ? v314 : 0x7FFF;
                int32_t v317 = call(f_00326918, 0x31E370, self, v289);
                v320 = i32(self + 0x100);
                v322 = i32(self + 0x104);
                int32_t v324 = v283 + v320;
                int32_t v327 = v283 + v322;
                int32_t v347 = to_int((r41 * to_float(v317 + i16(v324 + 0x1E) + (i16(v324 + 0xC) + i16(v324 - 2))) + r43 * to_float(i16(v324 + 0xE)) - to_float(i16(v327 + 0xE))) * 0.997f);
                int32_t v349 = -32768 < v347 ? v347 : -32768;
                i16(v327 + 0xE) = 0x7FFE >= v349 ? v349 : 0x7FFF;
                if (j >= 7) {
                    int32_t v355 = 1;
                    int32_t v359 = 0x10;
                    for (;;) {
                        int32_t v360 = v355 + 1;
                        int32_t v362 = 5;
                        int32_t v364 = v359 + v320 + 2;
                        int32_t v365 = v359 + v322 + 2;
                        for (;;) {
                            v362 -= 2;
                            int32_t v395 = to_int((r41 * to_float(i16(v364 - 0x10) + i16(v364 + 0x10) + (i16(v364 + 2) + i16(v364 - 2))) + r43 * to_float(i16(v364)) - to_float(i16(v365))) * 0.997f);
                            int32_t v397 = -32768 < v395 ? v395 : -32768;
                            i16(v365) = 0x7FFE >= v397 ? v397 : 0x7FFF;
                            int32_t v400 = i16(v364 + 0x12);
                            int32_t v401 = i16(v364);
                            int32_t v402 = i16(v364 - 0xE);
                            int32_t v403 = i16(v364 + 4);
                            int32_t v404 = i16(v364 + 2);
                            v364 += 4;
                            r416 = (r41 * to_float(v402 + v400 + (v403 + v401)) + r43 * to_float(v404) - to_float(i16(v365 + 2))) * 0.997f;
                            int32_t v418 = to_int(r416);
                            int32_t v420 = -32768 < v418 ? v418 : -32768;
                            i16(v365 + 2) = 0x7FFE >= v420 ? v420 : 0x7FFF;
                            v365 += 4;
                            if (v362 < 0) {
                                v355 = v360;
                                v423 = v355 < 7;
                                if (v423 != 0) {
                                    v359 = v355 * 0x10;
                                    break;
                                }
                                i32(self + 0x104) = v320;
                                i32(self + 0x100) = v322;
                                return ret_f(r416, v423);
                            }
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(0031DE40, kDiffFloatRet | kDiffNoResult)

// WaterCellNormal
static void decomp_0031E5B8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v25;
    int32_t v36;
    int32_t v45;
    int32_t v55;
    int32_t v12 = d * 0x10;
    int32_t v20 = c * 2;
    int32_t v22 = i32(self + 0x100);
    if (c <= 0) {
        v25 = call(f_003269A8, 0x31E620, self, d);
    } else {
        v25 = i16(v20 + (v12 + v22) - 2);
    }
    if (c >= 7) {
        v36 = call(f_00326918, 0x31E64C, self, d);
    } else {
        v36 = i16(v20 + (v12 + i32(self + 0x100)) + 2);
    }
    if (d <= 0) {
        v45 = call(f_00326888, 0x31E674, self, c);
    } else {
        v45 = i16(v20 + (v12 + i32(self + 0x100)) - 0x10);
    }
    if (d >= 7) {
        v55 = call(f_003267F8, 0x31E6A0, self, c);
    } else {
        v55 = i16(v20 + (v12 + i32(self + 0x100)) + 0x10);
    }
    Num r65 = f32(self + 0x16C);
    Num r67 = f32(self + 0x170);
    Num r70 = f32(self + 0x174);
    Num r81 = f32(self + 0x178);
    Num r82 = to_float(v25 - v36) * 0.000015259022f;
    Num r85 = to_float(v55 - v45) * 0.000015259022f;
    Num r95 = r70 + (f32(self + 0x168) - r70) * r82;
    Num r97 = r67 + (f32(self + 0x164) - r67) * r82;
    Num r99 = r65 + (f32(self + 0x160) - r65) * r82;
    f32(frame.sp + 8) = r95;
    f32(frame.sp + 4) = r97;
    f32(frame.sp) = r99;
    Num r102 = r65 + (r81 - r65) * r85;
    Num r104 = f32(self + 0x174);
    Num r105 = f32(self + 0x170);
    Num r106 = f32(self + 0x180);
    Num r107 = r99 + r102;
    Num r108 = f32(self + 0x17C);
    f32(frame.sp + 0x10) = r102;
    Num r113 = r104 + (r106 - r104) * r85;
    Num r114 = r105 + (r108 - r105) * r85;
    Num r115 = r95 + r113;
    f32(frame.sp + 0x18) = r113;
    Num r116 = r97 + r114;
    f32(frame.sp + 0x14) = r114;
    Num r120 = rsqrt(1.0f, r107 * r107 + r116 * r116 + r115 * r115);
    f32(b + 8) = r115 * r120;
    f32(b) = r107 * r120;
    f32(b + 4) = r116 * r120;
    return ret(self + 0x178);
}
DECOMP_PORT(0031E5B8, kDiffNoResult)

// WaterCellShine
static void decomp_0031E7E0(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9 = call(f_0034FC68, 0x31E7FC);
    Num r16 = f32(c + 8);
    Num r18 = f32(b) - f32(v9 + 0x24);
    Num r19 = f32(c);
    Num r20 = f32(b + 4);
    Num r21 = f32(b + 8);
    f32(frame.sp) = r18;
    Num r25 = f32(c + 4);
    Num r26 = r20 - f32(v9 + 0x28);
    f32(frame.sp + 4) = r26;
    Num r36 = r21 - f32(v9 + 0x2C);
    Num r40 = (r19 * r18 + r25 * r26 + r16 * r36) * -2.0f;
    f32(frame.sp + 8) = r36;
    Num r44 = r36 + r16 * r40;
    Num r45 = r18 + r19 * r40;
    Num r46 = r26 + r25 * r40;
    Num r50 = rsqrt(1.0f, r45 * r45 + r46 * r46 + r44 * r44);
    Num r51 = r46 * r50;
    Num r52 = r45 * r50;
    f32(frame.sp + 0x14) = r51;
    f32(frame.sp + 0x10) = r52;
    f32(frame.sp + 0x18) = r44 * r50;
    f32(b + 0x1C) = 0.5f - r51 * 0.5f;
    f32(b + 0x18) = r52 * 0.5f + 0.5f;
    int32_t v65 = ((to_int(min(1.0f, 1.0f - r51) * 128.0f) + 0x40) << 0x18) | 0xFFFFFF;
    i32(b + 0x10) = v65;
    return ret(v65);
}
DECOMP_PORT(0031E7E0, 0)

// WaterCellTakeEdges
static void decomp_0031E908(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t b = arg(1);
    int32_t v9;
    int32_t v11;
    Num r524;
    int32_t v13;
    int32_t v16;
    Num r528;
    int32_t v19;
    Num r532;
    Num r21;
    Num r22;
    Num r536;
    Num r26;
    int32_t v27;
    int32_t v29;
    int32_t v31;
    int32_t v547;
    int32_t v548;
    Num r47;
    int32_t v48;
    Num r564;
    int32_t v565;
    Num r55;
    Num r59;
    Num r572;
    Num r63;
    Num r576;
    Num r67;
    Num r580;
    Num r72;
    Num r584;
    Num r589;
    int32_t v604;
    Num r611;
    Num r100;
    int32_t v101;
    Num r108;
    Num r112;
    Num r116;
    Num r120;
    Num r125;
    int32_t v138;
    int32_t v150;
    int32_t v153;
    Num r159;
    Num r168;
    Num r172;
    Num r176;
    Num r180;
    Num r185;
    Num r198;
    int32_t v199;
    int32_t v207;
    Num r223;
    int32_t v224;
    Num r231;
    Num r235;
    Num r239;
    Num r243;
    Num r248;
    int32_t v273;
    Num r275;
    Num r285;
    int32_t v302;
    Num r304;
    int32_t v306;
    int32_t v308;
    Num r324;
    int32_t v325;
    Num r332;
    Num r336;
    Num r340;
    Num r344;
    Num r349;
    int32_t v362;
    int32_t v374;
    int32_t v377;
    Num r383;
    Num r392;
    Num r396;
    Num r400;
    Num r404;
    Num r409;
    int32_t v423;
    int32_t v424;
    Num r440;
    int32_t v441;
    Num r448;
    Num r452;
    Num r456;
    Num r460;
    Num r465;
    Num r478;
    Num r487;
    int32_t v489;
    Num r494;
    Num r498;
    Num r503;
    v9 = i32(self + 0x11C);
    v11 = b;
    if (v9 != 0) {
        v27 = i32(v9 + 0x19C);
        if (v27 != i32(self + 0x19C)) {
            v199 = i32(self + 0x198);
            if (v199 == 1) {
                v547 = i32(self + 0x108);
                v548 = i32(v547 + 0x118);
                if (v548 == 0) {
                    v604 = i32(v547 + 0x100);
                    f32(v11) = f32(v547 + 0x184);
                    r611 = f32(v547 + 0x188);
                    f32(v11 + 4) = r611;
                    f32(v11 + 8) = f32(v547 + 0x18C);
                    f32(v11 + 4) = r611 + to_float(i16(v604 + 0x48)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x31EFC4, v547, frame.sp, 4, 4);
                    goto L31F3A4;
                }
                r564 = f32(v548 + 0x190) * -4.0f * 0.25f;
                v565 = i32(v548 + 0x100);
                r572 = f32(v548 + 0x184) + f32(v548 + 0x160) * r564;
                f32(v11) = r572;
                r576 = f32(v548 + 0x188) + f32(v548 + 0x164) * r564;
                f32(v11 + 4) = r576;
                r580 = f32(v548 + 0x18C) + f32(v548 + 0x168) * r564;
                f32(v11 + 8) = r580;
                r584 = f32(v548 + 0x194) * 4.0f * 0.25f;
                f32(v11) = r572 + f32(v548 + 0x178) * r584;
                r589 = r576 + f32(v548 + 0x17C) * r584;
                f32(v11 + 4) = r589;
                f32(v11 + 8) = r580 + f32(v548 + 0x180) * r584;
                f32(v11 + 4) = r589 + to_float(i16(v565)) * 6.103702e-06f;
                call(f_0031E5B8, 0x31EF60, v548, frame.sp, 0, 0);
                goto L31F3A4;
            }
            if (v199 >= 2) {
                if (v199 == 2) {
                    v423 = i32(i32(self + 0x108) + 0x134);
                    if (v423 == 0) {
                        r198 = f32(self + 0x190);
                        goto L31F3B8;
                    }
                    v424 = i32(v423 + 0x10C);
                    if (v424 == 0) {
                        r478 = f32(v423 + 0x184);
                        f32(v11) = r478;
                        r487 = f32(v423 + 0x188);
                        v489 = i32(v423 + 0x100);
                        f32(v11 + 4) = r487;
                        r494 = f32(v423 + 0x18C);
                        f32(v11 + 8) = r494;
                        r498 = f32(v423 + 0x194) * 4.0f * 0.25f;
                        f32(v11) = r478 + f32(v423 + 0x178) * r498;
                        r503 = r487 + f32(v423 + 0x17C) * r498;
                        f32(v11 + 4) = r503;
                        f32(v11 + 8) = r494 + f32(v423 + 0x180) * r498;
                        f32(v11 + 4) = r503 + to_float(i16(v489 + 8)) * 6.103702e-06f;
                        call(f_0031E5B8, 0x31F180, v423, frame.sp, 4, 0);
                        goto L31F3A4;
                    }
                    r440 = f32(v424 + 0x190) * -4.0f * 0.25f;
                    v441 = i32(v424 + 0x100);
                    r448 = f32(v424 + 0x184) + f32(v424 + 0x160) * r440;
                    f32(v11) = r448;
                    r452 = f32(v424 + 0x188) + f32(v424 + 0x164) * r440;
                    f32(v11 + 4) = r452;
                    r456 = f32(v424 + 0x18C) + f32(v424 + 0x168) * r440;
                    f32(v11 + 8) = r456;
                    r460 = f32(v424 + 0x194) * 4.0f * 0.25f;
                    f32(v11) = r448 + f32(v424 + 0x178) * r460;
                    r465 = r452 + f32(v424 + 0x17C) * r460;
                    f32(v11 + 4) = r465;
                    f32(v11 + 8) = r456 + f32(v424 + 0x180) * r460;
                    f32(v11 + 4) = r465 + to_float(i16(v441)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x31F0CC, v424, frame.sp, 0, 0);
                    goto L31F3A4;
                }
                if (v199 == 3) {
                    v306 = i32(v9 + 0x134);
                    if (v306 == 0) {
                        r198 = f32(self + 0x190);
                        goto L31F3B8;
                    }
                    if (i32(v306 + 0x19C) != v27) {
                        v362 = u16(v9 + 0x138);
                    } else {
                        v308 = i32(v306 + 0x110);
                        if (v308 != 0) {
                            r324 = f32(v308 + 0x190) * -4.0f * 0.25f;
                            v325 = i32(v308 + 0x100);
                            r332 = f32(v308 + 0x184) + f32(v308 + 0x160) * r324;
                            f32(v11) = r332;
                            r336 = f32(v308 + 0x188) + f32(v308 + 0x164) * r324;
                            f32(v11 + 4) = r336;
                            r340 = f32(v308 + 0x18C) + f32(v308 + 0x168) * r324;
                            f32(v11 + 8) = r340;
                            r344 = f32(v308 + 0x194) * 4.0f * 0.25f;
                            f32(v11) = r332 + f32(v308 + 0x178) * r344;
                            r349 = r336 + f32(v308 + 0x17C) * r344;
                            f32(v11 + 4) = r349;
                            f32(v11 + 8) = r340 + f32(v308 + 0x180) * r344;
                            f32(v11 + 4) = r349 + to_float(i16(v325)) * 6.103702e-06f;
                            call(f_0031E5B8, 0x31F28C, v308, frame.sp, 0, 0);
                            goto L31F3A4;
                        }
                        v362 = u16(v9 + 0x138);
                    }
                    v374 = u16(v9 + 0x13A);
                    v377 = i32(v306 + 0x100);
                    r383 = to_float(v362 - 4) * f32(v306 + 0x190) * 0.25f;
                    r392 = f32(v306 + 0x184) + f32(v306 + 0x160) * r383;
                    f32(v11) = r392;
                    r396 = f32(v306 + 0x188) + f32(v306 + 0x164) * r383;
                    f32(v11 + 4) = r396;
                    r400 = f32(v306 + 0x18C) + f32(v306 + 0x168) * r383;
                    f32(v11 + 8) = r400;
                    r404 = to_float(4 - v374) * f32(v306 + 0x194) * 0.25f;
                    f32(v11) = r392 + f32(v306 + 0x178) * r404;
                    r409 = r396 + f32(v306 + 0x17C) * r404;
                    f32(v11 + 4) = r409;
                    f32(v11 + 8) = r400 + f32(v306 + 0x180) * r404;
                    f32(v11 + 4) = r409 + to_float(i16(v362 * 2 + (v374 * 0x10 + v377))) * 6.103702e-06f;
                    call(f_0031E5B8, 0x31F3A0, v306, frame.sp, v362, v374);
                    goto L31F3A4;
                }
            } else if (v199 == 0) {
                v207 = i32(v9 + 0x114);
                if (v207 == 0) {
                    v273 = i32(v9 + 0x100);
                    r275 = f32(v9 + 0x190) * -4.0f * 0.25f;
                    f32(v11) = f32(v9 + 0x184) + f32(v9 + 0x160) * r275;
                    r285 = f32(v9 + 0x188) + f32(v9 + 0x164) * r275;
                    f32(v11 + 4) = r285;
                    f32(v11 + 8) = f32(v9 + 0x18C) + f32(v9 + 0x168) * r275;
                    f32(v11 + 4) = r285 + to_float(i16(v273 + 0x40)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x31EE64, v9, frame.sp, 0, 4);
                    goto L31F3A4;
                }
                r223 = f32(v207 + 0x190) * -4.0f * 0.25f;
                v224 = i32(v207 + 0x100);
                r231 = f32(v207 + 0x184) + f32(v207 + 0x160) * r223;
                f32(v11) = r231;
                r235 = f32(v207 + 0x188) + f32(v207 + 0x164) * r223;
                f32(v11 + 4) = r235;
                r239 = f32(v207 + 0x18C) + f32(v207 + 0x168) * r223;
                f32(v11 + 8) = r239;
                r243 = f32(v207 + 0x194) * 4.0f * 0.25f;
                f32(v11) = r231 + f32(v207 + 0x178) * r243;
                r248 = r235 + f32(v207 + 0x17C) * r243;
                f32(v11 + 4) = r248;
                f32(v11 + 8) = r239 + f32(v207 + 0x180) * r243;
                f32(v11 + 4) = r248 + to_float(i16(v224)) * 6.103702e-06f;
                call(f_0031E5B8, 0x31EDBC, v207, frame.sp, 0, 0);
                goto L31F3A4;
            }
            call(f_00331DF0, 0x31F484, 0x423528 /* "water(%d): invalid quadrant" */, 0x597);
            v302 = result();
            r304 = result_f();
            return ret_f(r304, v302);
        }
        v29 = i32(v9 + 0x134);
        if (v29 != 0) {
            if (i32(v29 + 0x19C) != v27) {
                v138 = u16(v9 + 0x138);
                v150 = u16(v9 + 0x13A);
                v153 = i32(v29 + 0x100);
                r159 = to_float(v138 - 4) * f32(v29 + 0x190) * 0.25f;
                r168 = f32(v29 + 0x184) + f32(v29 + 0x160) * r159;
                f32(v11) = r168;
                r172 = f32(v29 + 0x188) + f32(v29 + 0x164) * r159;
                f32(v11 + 4) = r172;
                r176 = f32(v29 + 0x18C) + f32(v29 + 0x168) * r159;
                f32(v11 + 8) = r176;
                r180 = to_float(4 - v150) * f32(v29 + 0x194) * 0.25f;
                f32(v11) = r168 + f32(v29 + 0x178) * r180;
                r185 = r172 + f32(v29 + 0x17C) * r180;
                f32(v11 + 4) = r185;
                f32(v11 + 8) = r176 + f32(v29 + 0x180) * r180;
                f32(v11 + 4) = r185 + to_float(i16(v138 * 2 + (v150 * 0x10 + v153))) * 6.103702e-06f;
                call(f_0031E5B8, 0x31EC88, v29, frame.sp, v138, v150);
                goto L31F3A4;
            }
            v31 = i32(v29 + 0x110);
            if (v31 == 0) {
                r100 = f32(v29 + 0x190) * -4.0f * 0.25f;
                v101 = i32(v29 + 0x100);
                r108 = f32(v29 + 0x184) + f32(v29 + 0x160) * r100;
                f32(v11) = r108;
                r112 = f32(v29 + 0x188) + f32(v29 + 0x164) * r100;
                f32(v11 + 4) = r112;
                r116 = f32(v29 + 0x18C) + f32(v29 + 0x168) * r100;
                f32(v11 + 8) = r116;
                r120 = f32(v29 + 0x194) * 4.0f * 0.25f;
                f32(v11) = r108 + f32(v29 + 0x178) * r120;
                r125 = r112 + f32(v29 + 0x17C) * r120;
                f32(v11 + 4) = r125;
                f32(v11 + 8) = r116 + f32(v29 + 0x180) * r120;
                f32(v11 + 4) = r125 + to_float(i16(v101)) * 6.103702e-06f;
                call(f_0031E5B8, 0x31EB78, v29, frame.sp, 0, 0);
                goto L31F3A4;
            }
            r47 = f32(v31 + 0x190) * -4.0f * 0.25f;
            v48 = i32(v31 + 0x100);
            r55 = f32(v31 + 0x184) + f32(v31 + 0x160) * r47;
            f32(v11) = r55;
            r59 = f32(v31 + 0x188) + f32(v31 + 0x164) * r47;
            f32(v11 + 4) = r59;
            r63 = f32(v31 + 0x18C) + f32(v31 + 0x168) * r47;
            f32(v11 + 8) = r63;
            r67 = f32(v31 + 0x194) * 4.0f * 0.25f;
            f32(v11) = r55 + f32(v31 + 0x178) * r67;
            r72 = r59 + f32(v31 + 0x17C) * r67;
            f32(v11 + 4) = r72;
            f32(v11 + 8) = r63 + f32(v31 + 0x180) * r67;
            f32(v11 + 4) = r72 + to_float(i16(v48)) * 6.103702e-06f;
            call(f_0031E5B8, 0x31EA88, v31, frame.sp, 0, 0);
            goto L31F3A4;
        }
        r198 = f32(self + 0x190);
L31F3B8:
        v13 = self + 0x160;
        v16 = self + 0x184;
        v19 = self + 0x178;
        r21 = f32(self + 0x160);
        r22 = f32(self + 0x184);
        r26 = r198 * 4.0f * 0.25f;
        b = v11;
        goto L31F3F8;
L31F3A4:
        call(f_0031E7E0, 0x31F3B0, kKeep, v11, frame.sp);
        v302 = result();
        r304 = result_f();
        return ret_f(r304, v302);
    }
    v13 = self + 0x160;
    v16 = self + 0x184;
    v19 = self + 0x178;
    r21 = f32(self + 0x160);
    r22 = f32(self + 0x184);
    r26 = f32(self + 0x190) * 4.0f * 0.25f;
L31F3F8:
    r524 = r22 + r21 * r26;
    f32(v11) = r524;
    r528 = f32(v16 + 4) + f32(v13 + 4) * r26;
    f32(v11 + 4) = r528;
    r532 = f32(v16 + 8) + f32(v13 + 8) * r26;
    f32(v11 + 8) = r532;
    r536 = f32(self + 0x194) * -4.0f * 0.25f;
    f32(v11) = r524 + f32(self + 0x178) * r536;
    f32(v11 + 4) = r528 + f32(v19 + 4) * r536;
    f32(v11 + 8) = r532 + f32(v19 + 8) * r536;
    call(f_0031E7E0, 0x31F470, kKeep, b, 0x4AEFA8);
    v302 = result();
    r304 = result_f();
    return ret_f(r304, v302);
}
DECOMP_PORT(0031E908, kDiffFloatRet | kDiffNoResult)

// WaterCellDrawInside
static void decomp_0031F4A0(void) {
    Frame frame(0x3A0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    i32(frame.sp + 0x270) = b;
    i32(frame.sp + 0x298) = b * 2;
    i32(frame.sp + 0x288) = b - 4;
    Num r24 = to_float(b - 4);
    i32(frame.sp + 0x28C) = self + 0x184;
    i32(frame.sp + 0x290) = self + 0x160;
    i32(frame.sp + 0x294) = self + 0x178;
    Num r31 = f32(self + 0x190);
    i32(frame.sp + 0x274) = c;
    i32(frame.sp + 0x284) = i32(frame.sp + 0x270) + c;
    Num r41 = r24 * r31 * 0.25f;
    Num r43 = f32(self + 0x160);
    i32(frame.sp + 0x254) = frame.sp + 0x120;
    int32_t v45 = 1 - (i32(frame.sp + 0x284) & 1);
    i32(frame.sp + 0x250) = frame.sp;
    i32(frame.sp + 0x280) = v45;
    int32_t v46 = v45 * 4;
    Num r48 = f32(self + 0x184);
    i32(frame.sp + 0x2D0) = frame.sp + 0x240;
    u64(frame.sp + 0x240) = u64(frame.sp + 0x250);
    Num r50 = r48 + r43 * r41;
    int32_t v54 = i32(frame.sp + 0x2D0) + v46;
    int32_t v55 = i32(v54);
    int32_t v56 = i32(frame.sp + 0x274) + i32(frame.sp + 0x280);
    int32_t v57 = i32(self + 0x100);
    f32(v55) = r50;
    int32_t v64 = i32(frame.sp + 0x298);
    Num r65 = f32(i32(frame.sp + 0x290) + 4);
    Num r71 = f32(i32(frame.sp + 0x28C) + 4);
    i32(frame.sp + 0x278) = d;
    Num r75 = r71 + r65 * r41;
    i32(frame.sp + 0x2D4) = i32(frame.sp + 0x280) - 1;
    i32(frame.sp + 0x27C) = e;
    int32_t v78 = i32(frame.sp + 0x270);
    f32(v55 + 4) = r75;
    Num r84 = f32(i32(frame.sp + 0x28C) + 8) + f32(i32(frame.sp + 0x290) + 8) * r41;
    f32(v55 + 8) = r84;
    Num r88 = to_float(4 - v56) * f32(self + 0x194) * 0.25f;
    f32(v55) = r50 + f32(self + 0x178) * r88;
    int32_t v91 = i32(frame.sp + 0x294);
    Num r94 = r75 + f32(v91 + 4) * r88;
    f32(v55 + 4) = r94;
    f32(v55 + 8) = r84 + f32(v91 + 8) * r88;
    f32(v55 + 4) = r94 + to_float(i16(v64 + (v56 * 0x10 + v57))) * 6.103702e-06f;
    call(f_0031E5B8, 0x31F698, self, frame.sp + 0x260, v78, v56);
    call(f_0031E7E0, 0x31F6A8, kKeep, v55, frame.sp + 0x260);
    Num r119 = r24 * f32(self + 0x190) * 0.25f;
    int32_t v123 = i32(frame.sp + 0x2D0) + (1 - i32(frame.sp + 0x280)) * 4;
    int32_t v124 = i32(frame.sp + 0x298);
    int32_t v126 = i32(v123);
    int32_t v127 = i32(frame.sp + 0x274) - i32(frame.sp + 0x2D4);
    int32_t v128 = i32(frame.sp + 0x270);
    int32_t v129 = i32(self + 0x100);
    Num r131 = f32(self + 0x184) + f32(self + 0x160) * r119;
    f32(v126) = r131;
    Num r144 = f32(i32(frame.sp + 0x28C) + 4) + f32(i32(frame.sp + 0x290) + 4) * r119;
    f32(v126 + 4) = r144;
    Num r150 = f32(i32(frame.sp + 0x28C) + 8) + f32(i32(frame.sp + 0x290) + 8) * r119;
    f32(v126 + 8) = r150;
    Num r154 = to_float(4 - v127) * f32(self + 0x194) * 0.25f;
    f32(v126) = r131 + f32(self + 0x178) * r154;
    int32_t v157 = i32(frame.sp + 0x294);
    Num r160 = r144 + f32(v157 + 4) * r154;
    f32(v126 + 4) = r160;
    f32(v126 + 8) = r150 + f32(v157 + 8) * r154;
    f32(v126 + 4) = r160 + to_float(i16(v124 + (v127 * 0x10 + v129))) * 6.103702e-06f;
    call(f_0031E5B8, 0x31F7B4, self, frame.sp + 0x250, v128, v127);
    call(f_0031E7E0, 0x31F7C4, kKeep, v126, frame.sp + 0x250);
    int32_t v178 = i32(v54);
    int32_t v186 = call(f_00361708, 0x31F7E8, i32(v178 + 0x10), 0, Num(f32(v178)), Num(f32(v178 + 4)), Num(f32(v178 + 8)), Num(f32(v178 + 0x18)), Num(f32(v178 + 0x1C)));
    if (v186 == 0) {
        int32_t v190 = i32(v123);
        v186 = call(f_00361708, 0x31F814, i32(v190 + 0x10), 0, Num(f32(v190)), Num(f32(v190 + 4)), Num(f32(v190 + 8)), Num(f32(v190 + 0x18)), Num(f32(v190 + 0x1C)));
        if (v186 == 0) {
            i32(frame.sp + 0x29C) = 1;
            if (1 < i32(frame.sp + 0x278)) {
                i32(frame.sp + 0x2A0) = i32(frame.sp + 0x28C);
                i32(frame.sp + 0x2A4) = i32(frame.sp + 0x290);
                i32(frame.sp + 0x2A8) = i32(frame.sp + 0x294);
                int32_t v210 = i32(frame.sp + 0x298) + 2;
                i32(frame.sp + 0x2D8) = i32(frame.sp + 0x270) - 3;
                for (;;) {
                    Num r212 = to_float(i32(frame.sp + 0x2D8));
                    int32_t v215 = v46 + frame.sp;
                    int32_t v219 = i32(frame.sp + 0x29C);
                    int32_t v223 = v219 * 0x20;
                    Num r224 = r212 * f32(self + 0x190) * 0.25f;
                    int32_t v225 = v223 + i32(v215 + 0x240);
                    int32_t v233 = i32(frame.sp + 0x270) + v219;
                    int32_t v234 = v210 + (v56 * 0x10 + i32(self + 0x100));
                    Num r237 = f32(self + 0x184) + f32(self + 0x160) * r224;
                    f32(v225) = r237;
                    int32_t v240 = i32(frame.sp + 0x2A4);
                    int32_t v241 = i32(frame.sp + 0x2A0);
                    Num r245 = f32(v241 + 4) + f32(v240 + 4) * r224;
                    f32(v225 + 4) = r245;
                    Num r249 = f32(v241 + 8) + f32(v240 + 8) * r224;
                    f32(v225 + 8) = r249;
                    Num r253 = to_float(4 - v56) * f32(self + 0x194) * 0.25f;
                    f32(v225) = r237 + f32(self + 0x178) * r253;
                    int32_t v256 = i32(frame.sp + 0x2A8);
                    Num r259 = r245 + f32(v256 + 4) * r253;
                    f32(v225 + 4) = r259;
                    f32(v225 + 8) = r249 + f32(v256 + 8) * r253;
                    f32(v225 + 4) = r259 + to_float(i16(v234)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x31F980, self, frame.sp + 0x250, v233, v56);
                    call(f_0031E7E0, 0x31F990, kKeep, v225, frame.sp + 0x250);
                    int32_t v283 = 1 - i32(frame.sp + 0x280);
                    int32_t v285 = v283 * 4;
                    Num r287 = r212 * f32(self + 0x190) * 0.25f;
                    int32_t v294 = i32(frame.sp + 0x274) - i32(frame.sp + 0x2D4);
                    int32_t v295 = v223 + i32(frame.sp + v285 + 0x240);
                    Num r300 = f32(self + 0x184) + f32(self + 0x160) * r287;
                    int32_t v304 = v210 + (v294 * 0x10 + i32(self + 0x100));
                    f32(v295) = r300;
                    int32_t v306 = i32(frame.sp + 0x2A4);
                    int32_t v307 = i32(frame.sp + 0x2A0);
                    Num r311 = f32(v307 + 4) + f32(v306 + 4) * r287;
                    f32(v295 + 4) = r311;
                    Num r315 = f32(v307 + 8) + f32(v306 + 8) * r287;
                    f32(v295 + 8) = r315;
                    Num r319 = to_float(4 - v294) * f32(self + 0x194) * 0.25f;
                    f32(v295) = r300 + f32(self + 0x178) * r319;
                    int32_t v322 = i32(frame.sp + 0x2A8);
                    Num r325 = r311 + f32(v322 + 4) * r319;
                    f32(v295 + 4) = r325;
                    f32(v295 + 8) = r315 + f32(v322 + 8) * r319;
                    f32(v295 + 4) = r325 + to_float(i16(v304)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x31FA9C, self, frame.sp + 0x250, v233, v294);
                    call(f_0031E7E0, 0x31FAAC, kKeep, v295, frame.sp + 0x250);
                    int32_t v345 = v223 + i32(v215 + 0x240);
                    v186 = call(f_00361708, 0x31FAD4, i32(v345 + 0x10), 1, Num(f32(v345)), Num(f32(v345 + 4)), Num(f32(v345 + 8)), Num(f32(v345 + 0x18)), Num(f32(v345 + 0x1C)));
                    if (v186 != 0) return ret(v186);
                    int32_t v356 = v223 + i32(frame.sp + v285 + 0x240);
                    v186 = call(f_00361708, 0x31FB00, i32(v356 + 0x10), 1, Num(f32(v356)), Num(f32(v356 + 4)), Num(f32(v356 + 8)), Num(f32(v356 + 0x18)), Num(f32(v356 + 0x1C)));
                    if (v186 != 0) return ret(v186);
                    int32_t v367 = v223 + i32(v215 + 0x240);
                    v186 = call(f_00361708, 0x31FB2C, i32(v367 + 0x10), 0, Num(f32(v367)), Num(f32(v367 + 4)), Num(f32(v367 + 8)), Num(f32(v367 + 0x18)), Num(f32(v367 + 0x1C)));
                    int32_t v376 = i32(frame.sp + 0x29C);
                    if (v186 != 0) return ret(v186);
                    v210 += 2;
                    i32(frame.sp + 0x29C) = v376 + 1;
                    i32(frame.sp + 0x280) = v283;
                    i32(frame.sp + 0x2D8) = i32(frame.sp + 0x2D8) + 1;
                    if (v376 + 1 >= i32(frame.sp + 0x278)) break;
                    v46 = v285;
                    i32(frame.sp + 0x2D4) = v283 - 1;
                    v56 = i32(frame.sp + 0x274) + v283;
                }
            }
            int32_t v384 = i32(frame.sp + 0x27C);
            i32(frame.sp + 0x2AC) = 1;
            i32(frame.sp + 0x2CC) = v384 - 1;
            v186 = 1 < v384 - 1;
            int32_t v387 = i32(frame.sp + 0x290);
            if (v186 != 0) {
                i32(frame.sp + 0x2B4) = i32(frame.sp + 0x28C);
                i32(frame.sp + 0x2B8) = v387;
                i32(frame.sp + 0x2BC) = i32(frame.sp + 0x294);
                for (;;) {
                    Num r402 = f32(self + 0x160);
                    int32_t v403 = i32(frame.sp + 0x274) + i32(frame.sp + 0x2AC);
                    Num r404 = f32(self + 0x184);
                    int32_t v408 = i32(self + 0x100);
                    Num r409 = to_float(i32(frame.sp + 0x288)) * f32(self + 0x190) * 0.25f;
                    int32_t v411 = i32(frame.sp + 0x240);
                    i32(frame.sp + 0x240) = i32(frame.sp + 0x244);
                    int32_t v415 = i32(frame.sp + 0x298);
                    i32(frame.sp + 0x244) = v411;
                    Num r423 = r404 + r402 * r409;
                    int32_t v425 = i32(frame.sp + 0x270);
                    int32_t v426 = 1 - ((i32(frame.sp + 0x284) + i32(frame.sp + 0x2AC)) & 1);
                    i32(frame.sp + 0x2B0) = v426;
                    int32_t v428 = v426 * 4;
                    f32(v411) = r423;
                    int32_t v430 = i32(frame.sp + 0x2B8);
                    int32_t v431 = i32(frame.sp + 0x2B4);
                    Num r435 = f32(v431 + 4) + f32(v430 + 4) * r409;
                    f32(v411 + 4) = r435;
                    Num r439 = f32(v431 + 8) + f32(v430 + 8) * r409;
                    f32(v411 + 8) = r439;
                    Num r443 = to_float(4 - (v403 + 1)) * f32(self + 0x194) * 0.25f;
                    f32(v411) = r423 + f32(self + 0x178) * r443;
                    int32_t v446 = i32(frame.sp + 0x2BC);
                    Num r449 = r435 + f32(v446 + 4) * r443;
                    f32(v411 + 4) = r449;
                    f32(v411 + 8) = r439 + f32(v446 + 8) * r443;
                    f32(v411 + 4) = r449 + to_float(i16(v415 + (v403 * 0x10 + v408) + 0x10)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x31FCD8, self, frame.sp + 0x250, v425, v403 + 1);
                    call(f_0031E7E0, 0x31FCE8, kKeep, v411, frame.sp + 0x250);
                    int32_t v470 = i32(frame.sp + v428 + 0x240);
                    v186 = call(f_00361708, 0x31FD14, i32(v470 + 0x10), 0, Num(f32(v470)), Num(f32(v470 + 4)), Num(f32(v470 + 8)), Num(f32(v470 + 0x18)), Num(f32(v470 + 0x1C)));
                    int32_t v479 = i32(frame.sp + 0x2B0);
                    if (v186 != 0) break;
                    int32_t v486 = i32(i32(frame.sp + 0x2D0) + (1 - v479) * 4);
                    v186 = call(f_00361708, 0x31FD54, i32(v486 + 0x10), 0, Num(f32(v486)), Num(f32(v486 + 4)), Num(f32(v486 + 8)), Num(f32(v486 + 0x18)), Num(f32(v486 + 0x1C)));
                    int32_t v495 = i32(frame.sp + 0x278);
                    if (v186 != 0) break;
                    int32_t i = 1;
                    int32_t v499 = i32(frame.sp + 0x270);
                    if (1 < v495) {
                        int32_t v507 = v499 * 2 + 2;
                        i32(frame.sp + 0x2C0) = i32(frame.sp + 0x28C);
                        i32(frame.sp + 0x2C4) = i32(frame.sp + 0x290);
                        int32_t v513 = i32(frame.sp + 0x270) - 3;
                        i32(frame.sp + 0x2C8) = i32(frame.sp + 0x294);
                        for (;;) {
                            int32_t v520 = i * 0x20;
                            int32_t v524 = v428 + frame.sp;
                            Num r527 = to_float(v513) * f32(self + 0x190) * 0.25f;
                            int32_t v529 = v520 + i32(frame.sp + 0x244);
                            int32_t v530 = v507 + (v403 * 0x10 + i32(self + 0x100)) + 0x10;
                            int32_t v531 = i32(frame.sp + 0x270) + i;
                            Num r536 = f32(self + 0x184) + f32(self + 0x160) * r527;
                            f32(v529) = r536;
                            Num r542 = f32(i32(frame.sp + 0x2C0) + 4) + f32(i32(frame.sp + 0x2C4) + 4) * r527;
                            f32(v529 + 4) = r542;
                            Num r548 = f32(i32(frame.sp + 0x2C0) + 8) + f32(i32(frame.sp + 0x2C4) + 8) * r527;
                            f32(v529 + 8) = r548;
                            Num r552 = to_float(4 - (v403 + 1)) * f32(self + 0x194) * 0.25f;
                            f32(v529) = r536 + f32(self + 0x178) * r552;
                            int32_t v555 = i32(frame.sp + 0x2C8);
                            Num r558 = r542 + f32(v555 + 4) * r552;
                            f32(v529 + 4) = r558;
                            f32(v529 + 8) = r548 + f32(v555 + 8) * r552;
                            f32(v529 + 4) = r558 + to_float(i16(v530)) * 6.103702e-06f;
                            call(f_0031E5B8, 0x31FEB4, self, frame.sp + 0x250, v531, v403 + 1);
                            call(f_0031E7E0, 0x31FEC4, kKeep, v529, frame.sp + 0x250);
                            int32_t v578 = v520 + i32(v524 + 0x240);
                            v186 = call(f_00361708, 0x31FEEC, i32(v578 + 0x10), 1, Num(f32(v578)), Num(f32(v578 + 4)), Num(f32(v578 + 8)), Num(f32(v578 + 0x18)), Num(f32(v578 + 0x1C)));
                            if (v186 != 0) return ret(v186);
                            int32_t v591 = 1 - i32(frame.sp + 0x2B0);
                            v428 = v591 * 4;
                            int32_t v594 = v520 + i32(i32(frame.sp + 0x2D0) + v428);
                            v186 = call(f_00361708, 0x31FF30, i32(v594 + 0x10), 1, Num(f32(v594)), Num(f32(v594 + 4)), Num(f32(v594 + 8)), Num(f32(v594 + 0x18)), Num(f32(v594 + 0x1C)));
                            if (v186 != 0) return ret(v186);
                            int32_t v605 = v520 + i32(v524 + 0x240);
                            v186 = call(f_00361708, 0x31FF5C, i32(v605 + 0x10), 0, Num(f32(v605)), Num(f32(v605 + 4)), Num(f32(v605 + 8)), Num(f32(v605 + 0x18)), Num(f32(v605 + 0x1C)));
                            int32_t v614 = i32(frame.sp + 0x278);
                            if (v186 != 0) return ret(v186);
                            ++i;
                            i32(frame.sp + 0x2B0) = v591;
                            v507 += 2;
                            ++v513;
                            if (i >= v614) break;
                        }
                    }
                    int32_t v616 = i32(frame.sp + 0x2AC);
                    v186 = v616 + 1 < i32(frame.sp + 0x2CC);
                    i32(frame.sp + 0x2AC) = v616 + 1;
                    if (v186 == 0) break;
                }
            }
        }
    }
    return ret(v186);
}
DECOMP_PORT(0031F4A0, kDiffNoResult)

// WaterCellDrawLeft
static void decomp_0031FFD8(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v208;
    Num r209;
    Num r210;
    Num r211;
    Num r212;
    int32_t v213;
    Num r28 = to_float(4 - b);
    i32(frame.sp + 0x58) = self + 0x184;
    i32(frame.sp + 0x5C) = self + 0x160;
    i32(frame.sp + 0x60) = self + 0x178;
    int32_t v41 = i32(self + 0x100);
    Num r42 = f32(self + 0x190) * 3.0f * 0.25f;
    Num r44 = f32(self + 0x178);
    Num r53 = r28 * f32(self + 0x194) * 0.25f;
    Num r54 = f32(self + 0x184) + f32(self + 0x160) * r42;
    f32(frame.sp) = r54;
    Num r60 = f32(self + 0x188) + f32(self + 0x164) * r42;
    f32(frame.sp + 4) = r60;
    Num r61 = f32(self + 0x168);
    Num r62 = f32(self + 0x18C);
    f32(frame.sp) = r54 + r44 * r53;
    Num r64 = r62 + r61 * r42;
    f32(frame.sp + 8) = r64;
    Num r67 = r60 + f32(self + 0x17C) * r53;
    f32(frame.sp + 4) = r67;
    f32(frame.sp + 8) = r64 + f32(self + 0x180) * r53;
    f32(frame.sp + 4) = r67 + to_float(i16(b * 0x10 + v41 + 0xE)) * 6.103702e-06f;
    call(f_0031E5B8, 0x32012C, self, frame.sp + 0x40, 7, b);
    call(f_0031E7E0, 0x32013C, kKeep, frame.sp, frame.sp + 0x40);
    Num r93 = f32(self + 0x178);
    Num r95 = f32(self + 0x190) * 4.0f * 0.25f;
    Num r99 = r28 * f32(self + 0x194) * 0.25f;
    f32(frame.sp + 0x20) = f32(self + 0x184) + f32(self + 0x160) * r95;
    f32(frame.sp + 0x24) = f32(self + 0x188) + f32(self + 0x164) * r95;
    f32(frame.sp + 0x28) = f32(self + 0x18C) + f32(self + 0x168) * r95;
    f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + r93 * r99;
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(self + 0x17C) * r99;
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(self + 0x180) * r99;
    call(f_0031E7E0, 0x3201E4, kKeep, frame.sp + 0x20, 0x4AEFA8);
    int32_t v130 = call(f_00361708, 0x320204, i32(frame.sp + 0x10), 0, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
    if (v130 == 0) {
        v130 = call(f_00361708, 0x32022C, i32(frame.sp + 0x30), 0, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        if (v130 == 0) {
            int32_t v144 = b + c;
            int32_t v145 = b + 1;
            i32(frame.sp + 0x54) = v144;
            if (v145 < v144) {
                i32(frame.sp + 0x50) = self + 0x184;
                Num r150 = f32(self + 0x190);
                for (;;) {
                    Num r157 = to_float(4 - v145);
                    int32_t v159 = i32(self + 0x100);
                    Num r161 = r150 * 3.0f * 0.25f;
                    Num r162 = f32(self + 0x178);
                    int32_t v165 = i32(frame.sp + 0x50);
                    Num r171 = r157 * f32(self + 0x194) * 0.25f;
                    Num r175 = f32(self + 0x184) + f32(self + 0x160) * r161;
                    f32(frame.sp) = r175;
                    Num r181 = f32(v165 + 4) + f32(self + 0x164) * r161;
                    f32(frame.sp + 4) = r181;
                    Num r182 = f32(self + 0x168);
                    Num r183 = f32(v165 + 8);
                    f32(frame.sp) = r175 + r162 * r171;
                    Num r185 = r183 + r182 * r161;
                    f32(frame.sp + 8) = r185;
                    Num r188 = r181 + f32(self + 0x17C) * r171;
                    f32(frame.sp + 4) = r188;
                    f32(frame.sp + 8) = r185 + f32(self + 0x180) * r171;
                    f32(frame.sp + 4) = r188 + to_float(i16(v145 * 0x10 + v159 + 0xE)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x320340, self, frame.sp + 0x40, 7, v145);
                    call(f_0031E7E0, 0x320350, kKeep, frame.sp, frame.sp + 0x40);
                    Num r207 = f32(frame.sp);
                    if ((v145 & 1) == 0) {
                        Num r222 = f32(self + 0x178);
                        Num r224 = f32(self + 0x190) * 4.0f * 0.25f;
                        int32_t v225 = i32(frame.sp + 0x5C);
                        int32_t v226 = i32(frame.sp + 0x58);
                        Num r229 = r157 * f32(self + 0x194) * 0.25f;
                        f32(frame.sp + 0x20) = f32(self + 0x184) + f32(self + 0x160) * r224;
                        f32(frame.sp + 0x24) = f32(v226 + 4) + f32(v225 + 4) * r224;
                        Num r238 = f32(v225 + 8);
                        Num r239 = f32(v226 + 8);
                        f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + r222 * r229;
                        Num r242 = r239 + r238 * r224;
                        f32(frame.sp + 0x28) = r242;
                        int32_t v243 = i32(frame.sp + 0x60);
                        f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(v243 + 4) * r229;
                        f32(frame.sp + 0x28) = r242 + f32(v243 + 8) * r229;
                        call(f_0031E7E0, 0x320424, kKeep, frame.sp + 0x20, 0x4AEFA8);
                        v130 = call(f_00361708, 0x320444, i32(frame.sp + 0x30), 1, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                        Num r262 = f32(frame.sp);
                        if (v130 != 0) return ret(v130);
                        v130 = call(f_00361708, 0x320468, i32(frame.sp + 0x10), 1, r262, Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                        r207 = f32(frame.sp + 0x20);
                        if (v130 != 0) return ret(v130);
                        v208 = 0;
                        r209 = f32(frame.sp + 0x24);
                        r210 = f32(frame.sp + 0x28);
                        r211 = f32(frame.sp + 0x38);
                        r212 = f32(frame.sp + 0x3C);
                        v213 = i32(frame.sp + 0x30);
                    } else {
                        v208 = 1;
                        r209 = f32(frame.sp + 4);
                        r210 = f32(frame.sp + 8);
                        r211 = f32(frame.sp + 0x18);
                        r212 = f32(frame.sp + 0x1C);
                        v213 = i32(frame.sp + 0x10);
                    }
                    v130 = call(f_00361708, 0x320490, v213, v208, r207, r209, r210, r211, r212);
                    int32_t v273 = i32(frame.sp + 0x54);
                    if (v130 != 0) return ret(v130);
                    ++v145;
                    if (v145 >= v273) break;
                    r150 = f32(self + 0x190);
                }
            }
            Num r286 = f32(self + 0x194);
            Num r287 = f32(self + 0x190) * 4.0f * 0.25f;
            Num r288 = f32(self + 0x178);
            f32(frame.sp + 0x20) = f32(self + 0x184) + f32(self + 0x160) * r287;
            Num r298 = to_float(4 - i32(frame.sp + 0x54)) * r286 * 0.25f;
            f32(frame.sp + 0x24) = f32(self + 0x188) + f32(self + 0x164) * r287;
            f32(frame.sp + 0x28) = f32(self + 0x18C) + f32(self + 0x168) * r287;
            f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + r288 * r298;
            f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(self + 0x17C) * r298;
            f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(self + 0x180) * r298;
            call(f_0031E7E0, 0x320574, kKeep, frame.sp + 0x20, 0x4AEFA8);
            v130 = call(f_00361708, 0x320594, i32(frame.sp + 0x30), 1, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        }
    }
    return ret(v130);
}
DECOMP_PORT(0031FFD8, 0)

// WaterCellDrawTop
static void decomp_003205D8(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v206;
    Num r207;
    Num r208;
    Num r209;
    Num r210;
    int32_t v211;
    Num r31 = to_float(b - 4);
    i32(frame.sp + 0x58) = self + 0x184;
    i32(frame.sp + 0x5C) = self + 0x160;
    i32(frame.sp + 0x60) = self + 0x178;
    Num r42 = f32(self + 0x178);
    Num r43 = r31 * f32(self + 0x190) * 0.25f;
    int32_t v44 = i32(self + 0x100);
    Num r52 = f32(self + 0x184) + f32(self + 0x160) * r43;
    Num r53 = f32(self + 0x194) * -3.0f * 0.25f;
    f32(frame.sp) = r52;
    Num r59 = f32(self + 0x188) + f32(self + 0x164) * r43;
    f32(frame.sp + 4) = r59;
    Num r60 = f32(self + 0x168);
    Num r61 = f32(self + 0x18C);
    f32(frame.sp) = r52 + r42 * r53;
    Num r63 = r61 + r60 * r43;
    f32(frame.sp + 8) = r63;
    Num r66 = r59 + f32(self + 0x17C) * r53;
    f32(frame.sp + 4) = r66;
    f32(frame.sp + 8) = r63 + f32(self + 0x180) * r53;
    f32(frame.sp + 4) = r66 + to_float(i16(v44 + b * 2 + 0x70)) * 6.103702e-06f;
    call(f_0031E5B8, 0x320728, self, frame.sp + 0x40, b, 7);
    call(f_0031E7E0, 0x320738, kKeep, frame.sp, frame.sp + 0x40);
    Num r92 = f32(self + 0x178);
    Num r94 = r31 * f32(self + 0x190) * 0.25f;
    Num r98 = f32(self + 0x194) * -4.0f * 0.25f;
    f32(frame.sp + 0x20) = f32(self + 0x184) + f32(self + 0x160) * r94;
    f32(frame.sp + 0x24) = f32(self + 0x188) + f32(self + 0x164) * r94;
    f32(frame.sp + 0x28) = f32(self + 0x18C) + f32(self + 0x168) * r94;
    f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + r92 * r98;
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(self + 0x17C) * r98;
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(self + 0x180) * r98;
    call(f_0031E7E0, 0x3207E0, kKeep, frame.sp + 0x20, 0x4AEFA8);
    int32_t v129 = call(f_00361708, 0x320800, i32(frame.sp + 0x10), 0, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
    if (v129 == 0) {
        v129 = call(f_00361708, 0x320828, i32(frame.sp + 0x30), 0, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        if (v129 == 0) {
            int32_t v143 = b + c;
            int32_t v144 = b + 1;
            i32(frame.sp + 0x54) = v143;
            if (v144 < v143) {
                i32(frame.sp + 0x50) = self + 0x184;
                int32_t v149 = v144 - 4;
                for (;;) {
                    Num r152 = to_float(v149);
                    Num r159 = f32(self + 0x178);
                    int32_t v161 = i32(self + 0x100);
                    Num r166 = r152 * f32(self + 0x190) * 0.25f;
                    Num r168 = f32(self + 0x194) * -3.0f * 0.25f;
                    int32_t v169 = i32(frame.sp + 0x50);
                    Num r174 = f32(self + 0x184) + f32(self + 0x160) * r166;
                    f32(frame.sp) = r174;
                    Num r179 = f32(v169 + 4) + f32(self + 0x164) * r166;
                    f32(frame.sp + 4) = r179;
                    Num r180 = f32(self + 0x168);
                    Num r181 = f32(v169 + 8);
                    f32(frame.sp) = r174 + r159 * r168;
                    Num r183 = r181 + r180 * r166;
                    f32(frame.sp + 8) = r183;
                    Num r186 = r179 + f32(self + 0x17C) * r168;
                    f32(frame.sp + 4) = r186;
                    f32(frame.sp + 8) = r183 + f32(self + 0x180) * r168;
                    f32(frame.sp + 4) = r186 + to_float(i16(v161 + v144 * 2 + 0x70)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x320934, self, frame.sp + 0x40, v144, 7);
                    call(f_0031E7E0, 0x320944, kKeep, frame.sp, frame.sp + 0x40);
                    Num r205 = f32(frame.sp);
                    if ((v144 & 1) == 0) {
                        Num r220 = f32(self + 0x178);
                        Num r222 = r152 * f32(self + 0x190) * 0.25f;
                        int32_t v223 = i32(frame.sp + 0x5C);
                        int32_t v224 = i32(frame.sp + 0x58);
                        Num r227 = f32(self + 0x194) * -4.0f * 0.25f;
                        f32(frame.sp + 0x20) = f32(self + 0x184) + f32(self + 0x160) * r222;
                        f32(frame.sp + 0x24) = f32(v224 + 4) + f32(v223 + 4) * r222;
                        Num r236 = f32(v223 + 8);
                        Num r237 = f32(v224 + 8);
                        f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + r220 * r227;
                        Num r240 = r237 + r236 * r222;
                        f32(frame.sp + 0x28) = r240;
                        int32_t v241 = i32(frame.sp + 0x60);
                        f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(v241 + 4) * r227;
                        f32(frame.sp + 0x28) = r240 + f32(v241 + 8) * r227;
                        call(f_0031E7E0, 0x320A18, kKeep, frame.sp + 0x20, 0x4AEFA8);
                        v129 = call(f_00361708, 0x320A38, i32(frame.sp + 0x30), 1, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                        Num r260 = f32(frame.sp);
                        if (v129 != 0) return ret(v129);
                        v129 = call(f_00361708, 0x320A5C, i32(frame.sp + 0x10), 1, r260, Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                        r205 = f32(frame.sp + 0x20);
                        if (v129 != 0) return ret(v129);
                        v206 = 0;
                        r207 = f32(frame.sp + 0x24);
                        r208 = f32(frame.sp + 0x28);
                        r209 = f32(frame.sp + 0x38);
                        r210 = f32(frame.sp + 0x3C);
                        v211 = i32(frame.sp + 0x30);
                    } else {
                        v206 = 1;
                        r207 = f32(frame.sp + 4);
                        r208 = f32(frame.sp + 8);
                        r209 = f32(frame.sp + 0x18);
                        r210 = f32(frame.sp + 0x1C);
                        v211 = i32(frame.sp + 0x10);
                    }
                    v129 = call(f_00361708, 0x320A84, v211, v206, r205, r207, r208, r209, r210);
                    int32_t v271 = i32(frame.sp + 0x54);
                    if (v129 != 0) return ret(v129);
                    ++v144;
                    v149 = v144 - 4;
                    if (v144 >= v271) break;
                }
            }
            Num r289 = f32(self + 0x178);
            Num r292 = to_float(i32(frame.sp + 0x54) - 4) * f32(self + 0x190) * 0.25f;
            Num r295 = f32(self + 0x194) * -4.0f * 0.25f;
            f32(frame.sp + 0x20) = f32(self + 0x184) + f32(self + 0x160) * r292;
            f32(frame.sp + 0x24) = f32(self + 0x188) + f32(self + 0x164) * r292;
            f32(frame.sp + 0x28) = f32(self + 0x18C) + f32(self + 0x168) * r292;
            f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + r289 * r295;
            f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(self + 0x17C) * r295;
            f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(self + 0x180) * r295;
            call(f_0031E7E0, 0x320B68, kKeep, frame.sp + 0x20, 0x4AEFA8);
            v129 = call(f_00361708, 0x320B88, i32(frame.sp + 0x30), 1, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        }
    }
    return ret(v129);
}
DECOMP_PORT(003205D8, kDiffNoResult)

// WaterCellDrawLeftCoarse
static void decomp_00320BC8(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r337;
    int32_t v242;
    Num r243;
    Num r244;
    Num r245;
    Num r246;
    int32_t v247;
    int32_t v28 = i32(self + 0x11C);
    i32(frame.sp + 0x50) = u16(self + 0x120);
    int32_t v39 = u16(self + 0x122);
    i32(frame.sp + 0x5C) = v28 + 0x184;
    i32(frame.sp + 0x60) = v28 + 0x160;
    i32(frame.sp + 0x54) = v39;
    i32(frame.sp + 0x58) = i32(frame.sp + 0x50) - 4;
    i32(frame.sp + 0x68) = i32(frame.sp + 0x50) * 2;
    i32(frame.sp + 0x64) = v28 + 0x178;
    int32_t v47 = i32(self + 0x100);
    Num r56 = f32(self + 0x178);
    Num r57 = f32(self + 0x190) * 3.0f * 0.25f;
    Num r60 = to_float(4 - b) * f32(self + 0x194) * 0.25f;
    Num r61 = f32(self + 0x184) + f32(self + 0x160) * r57;
    f32(frame.sp) = r61;
    Num r67 = f32(self + 0x188) + f32(self + 0x164) * r57;
    f32(frame.sp + 4) = r67;
    Num r68 = f32(self + 0x168);
    Num r69 = f32(self + 0x18C);
    f32(frame.sp) = r61 + r56 * r60;
    Num r71 = r69 + r68 * r57;
    f32(frame.sp + 8) = r71;
    Num r74 = r67 + f32(self + 0x17C) * r60;
    f32(frame.sp + 4) = r74;
    f32(frame.sp + 8) = r71 + f32(self + 0x180) * r60;
    f32(frame.sp + 4) = r74 + to_float(i16(b * 0x10 + v47 + 0xE)) * 6.103702e-06f;
    call(f_0031E5B8, 0x320D48, self, frame.sp + 0x40, 7, b);
    call(f_0031E7E0, 0x320D58, kKeep, frame.sp, frame.sp + 0x40);
    int32_t v102 = i32(v28 + 0x100);
    int32_t v103 = i32(frame.sp + 0x54) + ((b + (int32_t)((uint32_t)b >> 0x1F)) >> 1);
    Num r105 = to_float(i32(frame.sp + 0x58)) * f32(v28 + 0x190) * 0.25f;
    Num r117 = f32(v28 + 0x184) + f32(v28 + 0x160) * r105;
    f32(frame.sp + 0x20) = r117;
    Num r123 = f32(i32(frame.sp + 0x5C) + 4) + f32(i32(frame.sp + 0x60) + 4) * r105;
    f32(frame.sp + 0x24) = r123;
    int32_t v128 = i32(frame.sp + 0x64);
    Num r129 = f32(i32(frame.sp + 0x5C) + 8) + f32(i32(frame.sp + 0x60) + 8) * r105;
    f32(frame.sp + 0x28) = r129;
    Num r133 = to_float(4 - v103) * f32(v28 + 0x194) * 0.25f;
    f32(frame.sp + 0x20) = r117 + f32(v28 + 0x178) * r133;
    Num r138 = r123 + f32(v128 + 4) * r133;
    f32(frame.sp + 0x24) = r138;
    f32(frame.sp + 0x28) = r129 + f32(v128 + 8) * r133;
    f32(frame.sp + 0x24) = r138 + to_float(i16(i32(frame.sp + 0x68) + (v103 * 0x10 + v102))) * 6.103702e-06f;
    call(f_0031E5B8, 0x320E5C, v28, frame.sp + 0x40, i32(frame.sp + 0x50), v103);
    call(f_0031E7E0, 0x320E6C, kKeep, frame.sp + 0x20, frame.sp + 0x40);
    int32_t v163 = call(f_00361708, 0x320E8C, i32(frame.sp + 0x10), 0, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
    if (v163 == 0) {
        v163 = call(f_00361708, 0x320EB4, i32(frame.sp + 0x30), 0, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        if (v163 == 0) {
            int32_t v177 = b + c;
            int32_t v178 = b + 1;
            i32(frame.sp + 0x70) = v177;
            i32(frame.sp + 0x6C) = v177;
            if (v178 < v177) {
                int32_t v183 = i32(frame.sp + 0x5C);
                int32_t v184 = i32(frame.sp + 0x60);
                int32_t v185 = i32(frame.sp + 0x64);
                Num r186 = f32(self + 0x190);
                for (;;) {
                    int32_t v198 = i32(self + 0x100);
                    Num r200 = r186 * 3.0f * 0.25f;
                    Num r201 = f32(self + 0x178);
                    Num r208 = to_float(4 - v178) * f32(self + 0x194) * 0.25f;
                    Num r209 = f32(self + 0x184) + f32(self + 0x160) * r200;
                    f32(frame.sp) = r209;
                    Num r215 = f32(self + 0x188) + f32(self + 0x164) * r200;
                    f32(frame.sp + 4) = r215;
                    Num r216 = f32(self + 0x168);
                    Num r217 = f32(self + 0x18C);
                    f32(frame.sp) = r209 + r201 * r208;
                    Num r219 = r217 + r216 * r200;
                    f32(frame.sp + 8) = r219;
                    Num r222 = r215 + f32(self + 0x17C) * r208;
                    f32(frame.sp + 4) = r222;
                    f32(frame.sp + 8) = r219 + f32(self + 0x180) * r208;
                    f32(frame.sp + 4) = r222 + to_float(i16(v178 * 0x10 + v198 + 0xE)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x320FC8, self, frame.sp + 0x40, 7, v178);
                    call(f_0031E7E0, 0x320FD8, kKeep, frame.sp, frame.sp + 0x40);
                    Num r241 = f32(frame.sp);
                    if ((v178 & 1) == 0) {
                        int32_t v256 = i32(v28 + 0x100);
                        Num r261 = to_float(i32(frame.sp + 0x58)) * f32(v28 + 0x190) * 0.25f;
                        int32_t v262 = i32(frame.sp + 0x54) + ((v178 + (int32_t)((uint32_t)v178 >> 0x1F)) >> 1);
                        Num r273 = f32(v28 + 0x184) + f32(v28 + 0x160) * r261;
                        f32(frame.sp + 0x20) = r273;
                        Num r277 = f32(v183 + 4) + f32(v184 + 4) * r261;
                        f32(frame.sp + 0x24) = r277;
                        Num r281 = f32(v183 + 8) + f32(v184 + 8) * r261;
                        f32(frame.sp + 0x28) = r281;
                        Num r285 = to_float(4 - v262) * f32(v28 + 0x194) * 0.25f;
                        f32(frame.sp + 0x20) = r273 + f32(v28 + 0x178) * r285;
                        Num r290 = r277 + f32(v185 + 4) * r285;
                        f32(frame.sp + 0x24) = r290;
                        f32(frame.sp + 0x28) = r281 + f32(v185 + 8) * r285;
                        f32(frame.sp + 0x24) = r290 + to_float(i16(i32(frame.sp + 0x68) + (v262 * 0x10 + v256))) * 6.103702e-06f;
                        call(f_0031E5B8, 0x3210F4, v28, frame.sp + 0x40, i32(frame.sp + 0x50), v262);
                        call(f_0031E7E0, 0x321104, kKeep, frame.sp + 0x20, frame.sp + 0x40);
                        v163 = call(f_00361708, 0x321124, i32(frame.sp + 0x30), 1, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                        Num r317 = f32(frame.sp);
                        if (v163 != 0) return ret(v163);
                        v163 = call(f_00361708, 0x321148, i32(frame.sp + 0x10), 1, r317, Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                        r241 = f32(frame.sp + 0x20);
                        if (v163 != 0) return ret(v163);
                        v242 = 0;
                        r243 = f32(frame.sp + 0x24);
                        r244 = f32(frame.sp + 0x28);
                        r245 = f32(frame.sp + 0x38);
                        r246 = f32(frame.sp + 0x3C);
                        v247 = i32(frame.sp + 0x30);
                    } else {
                        v242 = 1;
                        r243 = f32(frame.sp + 4);
                        r244 = f32(frame.sp + 8);
                        r245 = f32(frame.sp + 0x18);
                        r246 = f32(frame.sp + 0x1C);
                        v247 = i32(frame.sp + 0x10);
                    }
                    v163 = call(f_00361708, 0x321170, v247, v242, r241, r243, r244, r245, r246);
                    int32_t v328 = i32(frame.sp + 0x6C);
                    if (v163 != 0) return ret(v163);
                    ++v178;
                    if (v178 >= v328) break;
                    r186 = f32(self + 0x190);
                }
            }
            if (i32(frame.sp + 0x6C) != 8) {
                int32_t v346 = i32(frame.sp + 0x70);
                Num r350 = to_float(i32(frame.sp + 0x58)) * f32(v28 + 0x190) * 0.25f;
                int32_t v354 = i32(frame.sp + 0x54) + ((v346 + (int32_t)((uint32_t)v346 >> 0x1F)) >> 1);
                int32_t v358 = i32(v28 + 0x100);
                int32_t v361 = i32(frame.sp + 0x60);
                Num r363 = f32(v28 + 0x184) + f32(v28 + 0x160) * r350;
                int32_t v365 = i32(frame.sp + 0x5C);
                f32(frame.sp + 0x20) = r363;
                Num r375 = f32(v365 + 4) + f32(v361 + 4) * r350;
                f32(frame.sp + 0x24) = r375;
                int32_t v379 = i32(frame.sp + 0x64);
                Num r380 = f32(v365 + 8) + f32(v361 + 8) * r350;
                f32(frame.sp + 0x28) = r380;
                Num r384 = to_float(4 - v354) * f32(v28 + 0x194) * 0.25f;
                f32(frame.sp + 0x20) = r363 + f32(v28 + 0x178) * r384;
                Num r389 = r375 + f32(v379 + 4) * r384;
                f32(frame.sp + 0x24) = r389;
                f32(frame.sp + 0x28) = r380 + f32(v379 + 8) * r384;
                f32(frame.sp + 0x24) = r389 + to_float(i16(i32(frame.sp + 0x68) + (v354 * 0x10 + v358))) * 6.103702e-06f;
                call(f_0031E5B8, 0x3212C0, v28, frame.sp + 0x40, i32(frame.sp + 0x50), v354);
                call(f_0031E7E0, 0x3212D0, kKeep, frame.sp + 0x20, frame.sp + 0x40);
                r337 = f32(frame.sp + 0x20);
            } else {
                call(f_0031E908, 0x3211A4, self, frame.sp + 0x20);
                r337 = f32(frame.sp + 0x20);
            }
            v163 = call(f_00361708, 0x3212F0, i32(frame.sp + 0x30), 1, r337, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        }
    }
    return ret(v163);
}
DECOMP_PORT(00320BC8, 0)

// WaterCellDrawTopCoarse
static void decomp_00321328(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r337;
    int32_t v240;
    Num r241;
    Num r242;
    Num r243;
    Num r244;
    int32_t v245;
    int32_t v29 = i32(self + 0x134);
    int32_t v31 = u16(self + 0x13A);
    i32(frame.sp + 0x50) = u16(self + 0x138);
    i32(frame.sp + 0x54) = v29 + 0x184;
    i32(frame.sp + 0x58) = v29 + 0x160;
    i32(frame.sp + 0x60) = v29 + 0x178;
    i32(frame.sp + 0x64) = v31 * 0x10;
    Num r45 = f32(self + 0x178);
    Num r46 = to_float(b - 4) * f32(self + 0x190) * 0.25f;
    int32_t v47 = i32(self + 0x100);
    Num r56 = f32(self + 0x184) + f32(self + 0x160) * r46;
    Num r57 = f32(self + 0x194) * -3.0f * 0.25f;
    f32(frame.sp) = r56;
    Num r63 = f32(self + 0x188) + f32(self + 0x164) * r46;
    f32(frame.sp + 4) = r63;
    Num r64 = f32(self + 0x168);
    Num r65 = f32(self + 0x18C);
    f32(frame.sp) = r56 + r45 * r57;
    Num r67 = r65 + r64 * r46;
    f32(frame.sp + 8) = r67;
    Num r70 = r63 + f32(self + 0x17C) * r57;
    f32(frame.sp + 4) = r70;
    f32(frame.sp + 8) = r67 + f32(self + 0x180) * r57;
    f32(frame.sp + 4) = r70 + to_float(i16(v47 + b * 2 + 0x70)) * 6.103702e-06f;
    call(f_0031E5B8, 0x321490, self, frame.sp + 0x40, b, 7);
    call(f_0031E7E0, 0x3214A0, kKeep, frame.sp, frame.sp + 0x40);
    Num r91 = f32(v29 + 0x190);
    Num r93 = f32(v29 + 0x160);
    int32_t v94 = i32(frame.sp + 0x50) + ((b + (int32_t)((uint32_t)b >> 0x1F)) >> 1);
    Num r97 = f32(v29 + 0x184);
    i32(frame.sp + 0x5C) = 4 - v31;
    int32_t v102 = i32(v29 + 0x100);
    Num r110 = to_float(v94 - 4) * r91 * 0.25f;
    Num r115 = r97 + r93 * r110;
    f32(frame.sp + 0x20) = r115;
    Num r121 = f32(i32(frame.sp + 0x54) + 4) + f32(i32(frame.sp + 0x58) + 4) * r110;
    f32(frame.sp + 0x24) = r121;
    int32_t v126 = i32(frame.sp + 0x60);
    Num r127 = f32(i32(frame.sp + 0x54) + 8) + f32(i32(frame.sp + 0x58) + 8) * r110;
    f32(frame.sp + 0x28) = r127;
    Num r131 = to_float(i32(frame.sp + 0x5C)) * f32(v29 + 0x194) * 0.25f;
    f32(frame.sp + 0x20) = r115 + f32(v29 + 0x178) * r131;
    Num r136 = r121 + f32(v126 + 4) * r131;
    f32(frame.sp + 0x24) = r136;
    f32(frame.sp + 0x28) = r127 + f32(v126 + 8) * r131;
    f32(frame.sp + 0x24) = r136 + to_float(i16(v94 * 2 + (i32(frame.sp + 0x64) + v102))) * 6.103702e-06f;
    call(f_0031E5B8, 0x3215B0, v29, frame.sp + 0x40, v94, v31);
    call(f_0031E7E0, 0x3215C0, kKeep, frame.sp + 0x20, frame.sp + 0x40);
    int32_t v161 = call(f_00361708, 0x3215E0, i32(frame.sp + 0x10), 0, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
    if (v161 == 0) {
        v161 = call(f_00361708, 0x321608, i32(frame.sp + 0x30), 0, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        if (v161 == 0) {
            int32_t v175 = b + c;
            int32_t v176 = b + 1;
            i32(frame.sp + 0x74) = v175;
            i32(frame.sp + 0x70) = v175;
            if (v176 < v175) {
                i32(frame.sp + 0x68) = self + 0x184;
                i32(frame.sp + 0x6C) = i32(frame.sp + 0x5C);
                int32_t v181 = i32(frame.sp + 0x54);
                int32_t v182 = i32(frame.sp + 0x58);
                int32_t v183 = i32(frame.sp + 0x60);
                int32_t v184 = v176 - 4;
                for (;;) {
                    Num r197 = f32(self + 0x178);
                    int32_t v198 = i32(self + 0x100);
                    Num r200 = to_float(v184) * f32(self + 0x190) * 0.25f;
                    Num r202 = f32(self + 0x194) * -3.0f * 0.25f;
                    int32_t v204 = i32(frame.sp + 0x68);
                    Num r208 = f32(self + 0x184) + f32(self + 0x160) * r200;
                    f32(frame.sp) = r208;
                    Num r213 = f32(v204 + 4) + f32(self + 0x164) * r200;
                    f32(frame.sp + 4) = r213;
                    Num r214 = f32(self + 0x168);
                    Num r215 = f32(v204 + 8);
                    f32(frame.sp) = r208 + r197 * r202;
                    Num r217 = r215 + r214 * r200;
                    f32(frame.sp + 8) = r217;
                    Num r220 = r213 + f32(self + 0x17C) * r202;
                    f32(frame.sp + 4) = r220;
                    f32(frame.sp + 8) = r217 + f32(self + 0x180) * r202;
                    f32(frame.sp + 4) = r220 + to_float(i16(v198 + v176 * 2 + 0x70)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x321728, self, frame.sp + 0x40, v176, 7);
                    call(f_0031E7E0, 0x321738, kKeep, frame.sp, frame.sp + 0x40);
                    Num r239 = f32(frame.sp);
                    if ((v176 & 1) == 0) {
                        int32_t v252 = i32(frame.sp + 0x50) + ((v176 + (int32_t)((uint32_t)v176 >> 0x1F)) >> 1);
                        int32_t v255 = i32(v29 + 0x100);
                        Num r268 = to_float(v252 - 4) * f32(v29 + 0x190) * 0.25f;
                        Num r270 = f32(v29 + 0x184) + f32(v29 + 0x160) * r268;
                        f32(frame.sp + 0x20) = r270;
                        Num r274 = f32(v181 + 4) + f32(v182 + 4) * r268;
                        f32(frame.sp + 0x24) = r274;
                        Num r278 = f32(v181 + 8) + f32(v182 + 8) * r268;
                        f32(frame.sp + 0x28) = r278;
                        Num r282 = to_float(i32(frame.sp + 0x6C)) * f32(v29 + 0x194) * 0.25f;
                        f32(frame.sp + 0x20) = r270 + f32(v29 + 0x178) * r282;
                        Num r287 = r274 + f32(v183 + 4) * r282;
                        f32(frame.sp + 0x24) = r287;
                        f32(frame.sp + 0x28) = r278 + f32(v183 + 8) * r282;
                        f32(frame.sp + 0x24) = r287 + to_float(i16(v252 * 2 + (i32(frame.sp + 0x64) + v255))) * 6.103702e-06f;
                        call(f_0031E5B8, 0x321850, v29, frame.sp + 0x40, v252, v31);
                        call(f_0031E7E0, 0x321860, kKeep, frame.sp + 0x20, frame.sp + 0x40);
                        v161 = call(f_00361708, 0x321880, i32(frame.sp + 0x30), 1, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                        Num r314 = f32(frame.sp);
                        if (v161 != 0) return ret(v161);
                        v161 = call(f_00361708, 0x3218A4, i32(frame.sp + 0x10), 1, r314, Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                        r239 = f32(frame.sp + 0x20);
                        if (v161 != 0) return ret(v161);
                        v240 = 0;
                        r241 = f32(frame.sp + 0x24);
                        r242 = f32(frame.sp + 0x28);
                        r243 = f32(frame.sp + 0x38);
                        r244 = f32(frame.sp + 0x3C);
                        v245 = i32(frame.sp + 0x30);
                    } else {
                        v240 = 1;
                        r241 = f32(frame.sp + 4);
                        r242 = f32(frame.sp + 8);
                        r243 = f32(frame.sp + 0x18);
                        r244 = f32(frame.sp + 0x1C);
                        v245 = i32(frame.sp + 0x10);
                    }
                    v161 = call(f_00361708, 0x3218CC, v245, v240, r239, r241, r242, r243, r244);
                    int32_t v325 = i32(frame.sp + 0x70);
                    if (v161 != 0) return ret(v161);
                    ++v176;
                    v184 = v176 - 4;
                    if (v176 >= v325) break;
                }
            }
            int32_t v331 = i32(frame.sp + 0x74);
            if (i32(frame.sp + 0x70) != 8) {
                int32_t v348 = i32(frame.sp + 0x50) + ((v331 + (int32_t)((uint32_t)v331 >> 0x1F)) >> 1);
                int32_t v355 = i32(v29 + 0x100);
                int32_t v361 = i32(frame.sp + 0x58);
                Num r368 = to_float(v348 - 4) * f32(v29 + 0x190) * 0.25f;
                int32_t v369 = i32(frame.sp + 0x54);
                Num r371 = f32(v29 + 0x184) + f32(v29 + 0x160) * r368;
                f32(frame.sp + 0x20) = r371;
                Num r375 = f32(v369 + 4) + f32(v361 + 4) * r368;
                f32(frame.sp + 0x24) = r375;
                int32_t v379 = i32(frame.sp + 0x60);
                Num r380 = f32(v369 + 8) + f32(v361 + 8) * r368;
                f32(frame.sp + 0x28) = r380;
                Num r384 = to_float(4 - v31) * f32(v29 + 0x194) * 0.25f;
                f32(frame.sp + 0x20) = r371 + f32(v29 + 0x178) * r384;
                Num r389 = r375 + f32(v379 + 4) * r384;
                f32(frame.sp + 0x24) = r389;
                f32(frame.sp + 0x28) = r380 + f32(v379 + 8) * r384;
                f32(frame.sp + 0x24) = r389 + to_float(i16(v348 * 2 + (i32(frame.sp + 0x64) + v355))) * 6.103702e-06f;
                call(f_0031E5B8, 0x321A24, v29, frame.sp + 0x40, v348, v31);
                call(f_0031E7E0, 0x321A34, kKeep, frame.sp + 0x20, frame.sp + 0x40);
                r337 = f32(frame.sp + 0x20);
            } else {
                call(f_0031E908, 0x321900, self, frame.sp + 0x20);
                r337 = f32(frame.sp + 0x20);
            }
            v161 = call(f_00361708, 0x321A54, i32(frame.sp + 0x30), 1, r337, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        }
    }
    return ret(v161);
}
DECOMP_PORT(00321328, kDiffNoResult)

// WaterCellDrawStrip
static void decomp_00321A90(void) {
    Frame frame(0x150);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v512;
    int32_t v525;
    Num r527;
    Num r536;
    Num r540;
    int32_t v30;
    Num r544;
    Num r35;
    Num r548;
    Num r553;
    Num r45;
    Num r47;
    int32_t v48;
    Num r49;
    Num r50;
    Num r51;
    Num r60;
    Num r61;
    int32_t v576;
    Num r67;
    Num r580;
    Num r70;
    Num r73;
    Num r587;
    Num r76;
    Num r79;
    Num r80;
    int32_t v81;
    Num r591;
    Num r595;
    Num r84;
    Num r599;
    Num r604;
    int32_t v112;
    Num r113;
    int32_t v624;
    Num r115;
    Num r117;
    int32_t v118;
    Num r635;
    int32_t v124;
    Num r125;
    Num r130;
    Num r131;
    Num r132;
    Num r642;
    int32_t v134;
    Num r135;
    Num r646;
    Num r138;
    Num r650;
    Num r654;
    Num r659;
    int32_t v163;
    int32_t v177;
    int32_t v178;
    Num r691;
    Num r693;
    int32_t v183;
    int32_t v184;
    int32_t v185;
    Num r702;
    Num r196;
    int32_t v197;
    int32_t v199;
    Num r200;
    Num r203;
    int32_t v716;
    Num r208;
    Num r212;
    Num r220;
    Num r221;
    Num r224;
    Num r225;
    int32_t v226;
    Num r229;
    int32_t v257;
    Num r258;
    Num r260;
    Num r262;
    Num r268;
    Num r273;
    Num r274;
    Num r275;
    Num r277;
    Num r280;
    Num r299;
    Num r308;
    Num r317;
    Num r319;
    Num r320;
    Num r321;
    Num r322;
    int32_t v323;
    Num r333;
    int32_t v346;
    int32_t v347;
    int32_t v358;
    int32_t v359;
    int32_t v360;
    Num r361;
    int32_t v367;
    int32_t v368;
    Num r370;
    Num r374;
    Num r378;
    Num r382;
    Num r387;
    int32_t v396;
    int32_t v407;
    Num r408;
    Num r415;
    Num r419;
    Num r423;
    Num r427;
    Num r432;
    int32_t v454;
    Num r456;
    Num r457;
    Num r464;
    Num r470;
    Num r480;
    Num r481;
    Num r484;
    Num r485;
    int32_t v486;
    Num r489;
    Num r507;
    i32(frame.sp + 0x50) = d;
    i32(frame.sp + 0x54) = d - 4;
    i32(frame.sp + 0x64) = d * 2;
    i32(frame.sp + 0x58) = self + 0x184;
    i32(frame.sp + 0x5C) = self + 0x160;
    v30 = b * 0x10;
    r35 = to_float(4 - b);
    i32(frame.sp + 0x60) = self + 0x178;
    r45 = f32(self + 0x160);
    r47 = f32(self + 0x184);
    v48 = i32(self + 0x100);
    r49 = f32(self + 0x194);
    r50 = to_float(i32(frame.sp + 0x54)) * f32(self + 0x190) * 0.25f;
    r51 = f32(self + 0x178);
    i32(frame.sp + 0x6C) = e + 0x184;
    i32(frame.sp + 0x74) = e + 0x178;
    r60 = r47 + r45 * r50;
    i32(frame.sp + 0x70) = e + 0x160;
    r61 = r35 * r49 * 0.25f;
    f32(frame.sp) = r60;
    r67 = f32(i32(frame.sp + 0x5C) + 4);
    r70 = f32(i32(frame.sp + 0x58) + 4);
    i32(frame.sp + 0x68) = f - 4;
    r73 = r70 + r67 * r50;
    i32(frame.sp + 0x78) = f * 2;
    f32(frame.sp + 4) = r73;
    r76 = f32(i32(frame.sp + 0x5C) + 8);
    r79 = f32(i32(frame.sp + 0x58) + 8);
    f32(frame.sp) = r60 + r51 * r61;
    r80 = r79 + r76 * r50;
    v81 = i32(frame.sp + 0x60);
    f32(frame.sp + 8) = r80;
    r84 = r73 + f32(v81 + 4) * r61;
    f32(frame.sp + 4) = r84;
    f32(frame.sp + 8) = r80 + f32(v81 + 8) * r61;
    f32(frame.sp + 4) = r84 + to_float(i16(i32(frame.sp + 0x64) + (v30 + v48))) * 6.103702e-06f;
    call(f_0031E5B8, 0x321C3C, self, frame.sp + 0x40, d, b);
    call(f_0031E7E0, 0x321C4C, kKeep, frame.sp, frame.sp + 0x40);
    v112 = i32(e + 0x100);
    r113 = f32(e + 0x178);
    r115 = to_float(i32(frame.sp + 0x68)) * f32(e + 0x190) * 0.25f;
    r117 = r35 * f32(e + 0x194) * 0.25f;
    v118 = i32(frame.sp + 0x70);
    v124 = i32(frame.sp + 0x6C);
    r125 = f32(e + 0x184) + f32(e + 0x160) * r115;
    f32(frame.sp + 0x20) = r125;
    r130 = f32(v124 + 4) + f32(v118 + 4) * r115;
    f32(frame.sp + 0x24) = r130;
    r131 = f32(v118 + 8);
    r132 = f32(v124 + 8);
    f32(frame.sp + 0x20) = r125 + r113 * r117;
    v134 = i32(frame.sp + 0x74);
    r135 = r132 + r131 * r115;
    f32(frame.sp + 0x28) = r135;
    r138 = r130 + f32(v134 + 4) * r117;
    f32(frame.sp + 0x24) = r138;
    f32(frame.sp + 0x28) = r135 + f32(v134 + 8) * r117;
    f32(frame.sp + 0x24) = r138 + to_float(i16(i32(frame.sp + 0x78) + (v30 + v112))) * 6.103702e-06f;
    call(f_0031E5B8, 0x321D24, e, frame.sp + 0x40, f, b);
    call(f_0031E7E0, 0x321D34, kKeep, frame.sp + 0x20, frame.sp + 0x40);
    v163 = call(f_00361708, 0x321D54, i32(frame.sp + 0x10), 0, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
    if (v163 == 0) {
        v163 = call(f_00361708, 0x321D7C, i32(frame.sp + 0x30), 0, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        if (v163 == 0) {
            v177 = b + c;
            v178 = b + 1;
            i32(frame.sp + 0x88) = v177;
            if (v178 < v177) {
                i32(frame.sp + 0x7C) = i32(frame.sp + 0x58);
                i32(frame.sp + 0x80) = i32(frame.sp + 0x5C);
                i32(frame.sp + 0x84) = i32(frame.sp + 0x60);
                v183 = i32(frame.sp + 0x6C);
                v184 = i32(frame.sp + 0x70);
                v185 = i32(frame.sp + 0x74);
                for (;;) {
                    r196 = to_float(4 - v178);
                    v197 = i32(self + 0x100);
                    v199 = v178 * 0x10;
                    r200 = to_float(i32(frame.sp + 0x54)) * f32(self + 0x190) * 0.25f;
                    r203 = f32(self + 0x178);
                    r208 = r196 * f32(self + 0x194) * 0.25f;
                    r212 = f32(self + 0x184) + f32(self + 0x160) * r200;
                    f32(frame.sp) = r212;
                    r220 = f32(i32(frame.sp + 0x7C) + 4) + f32(i32(frame.sp + 0x80) + 4) * r200;
                    f32(frame.sp + 4) = r220;
                    r221 = f32(i32(frame.sp + 0x80) + 8);
                    r224 = f32(i32(frame.sp + 0x7C) + 8);
                    f32(frame.sp) = r212 + r203 * r208;
                    r225 = r224 + r221 * r200;
                    v226 = i32(frame.sp + 0x84);
                    f32(frame.sp + 8) = r225;
                    r229 = r220 + f32(v226 + 4) * r208;
                    f32(frame.sp + 4) = r229;
                    f32(frame.sp + 8) = r225 + f32(v226 + 8) * r208;
                    f32(frame.sp + 4) = r229 + to_float(i16(i32(frame.sp + 0x64) + (v199 + v197))) * 6.103702e-06f;
                    call(f_0031E5B8, 0x321EB8, self, frame.sp + 0x40, i32(frame.sp + 0x50), v178);
                    call(f_0031E7E0, 0x321EC8, kKeep, frame.sp, frame.sp + 0x40);
                    v257 = i32(e + 0x100);
                    r258 = f32(e + 0x178);
                    r260 = to_float(i32(frame.sp + 0x68)) * f32(e + 0x190) * 0.25f;
                    r262 = r196 * f32(e + 0x194) * 0.25f;
                    r268 = f32(e + 0x184) + f32(e + 0x160) * r260;
                    f32(frame.sp + 0x20) = r268;
                    r273 = f32(v183 + 4) + f32(v184 + 4) * r260;
                    f32(frame.sp + 0x24) = r273;
                    r274 = f32(v184 + 8);
                    r275 = f32(v183 + 8);
                    f32(frame.sp + 0x20) = r268 + r258 * r262;
                    r277 = r275 + r274 * r260;
                    f32(frame.sp + 0x28) = r277;
                    r280 = r273 + f32(v185 + 4) * r262;
                    f32(frame.sp + 0x24) = r280;
                    f32(frame.sp + 0x28) = r277 + f32(v185 + 8) * r262;
                    f32(frame.sp + 0x24) = r280 + to_float(i16(i32(frame.sp + 0x78) + (v199 + v257))) * 6.103702e-06f;
                    call(f_0031E5B8, 0x321F94, e, frame.sp + 0x40, f, v178);
                    call(f_0031E7E0, 0x321FA4, kKeep, frame.sp + 0x20, frame.sp + 0x40);
                    r299 = f32(frame.sp);
                    if ((v178 & 1) == 0) {
                        v163 = call(f_00361708, 0x322034, i32(frame.sp + 0x30), 1, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                        r333 = f32(frame.sp);
                        if (v163 != 0) return ret(v163);
                        v163 = call(f_00361708, 0x322058, i32(frame.sp + 0x10), 1, r333, Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                        r317 = f32(frame.sp + 0x20);
                        if (v163 != 0) return ret(v163);
                        r319 = f32(frame.sp + 0x24);
                        r320 = f32(frame.sp + 0x28);
                        r321 = f32(frame.sp + 0x38);
                        r322 = f32(frame.sp + 0x3C);
                        v323 = i32(frame.sp + 0x30);
                    } else {
                        v163 = call(f_00361708, 0x321FCC, i32(frame.sp + 0x10), 1, r299, Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                        r308 = f32(frame.sp + 0x20);
                        if (v163 != 0) return ret(v163);
                        v163 = call(f_00361708, 0x321FF0, i32(frame.sp + 0x30), 1, r308, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                        r317 = f32(frame.sp);
                        if (v163 != 0) return ret(v163);
                        r319 = f32(frame.sp + 4);
                        r320 = f32(frame.sp + 8);
                        r321 = f32(frame.sp + 0x18);
                        r322 = f32(frame.sp + 0x1C);
                        v323 = i32(frame.sp + 0x10);
                    }
                    v163 = call(f_00361708, 0x322080, v323, 0, r317, r319, r320, r321, r322);
                    ++v178;
                    if (v163 != 0) return ret(v163);
                    if (v178 >= v177) break;
                }
            }
            if (v177 < 8) {
                if (e != self) {
                    v346 = i32(e + 0x114);
                    v396 = v346 + 0x160;
                    if (v346 != 0) {
                        v358 = v346;
                        v407 = i32(v346 + 0x100);
                        v360 = frame.sp + 0x40;
                        r408 = f32(v346 + 0x190) * -4.0f * 0.25f;
                        v367 = 0;
                        v368 = 0;
                        r415 = f32(v346 + 0x184) + f32(v346 + 0x160) * r408;
                        f32(frame.sp + 0x20) = r415;
                        r419 = f32(v346 + 0x188) + f32(v396 + 4) * r408;
                        f32(frame.sp + 0x24) = r419;
                        r423 = f32(v346 + 0x18C) + f32(v396 + 8) * r408;
                        f32(frame.sp + 0x28) = r423;
                        r427 = f32(v346 + 0x194) * 4.0f * 0.25f;
                        f32(frame.sp + 0x20) = r415 + f32(v346 + 0x178) * r427;
                        r432 = r419 + f32(v346 + 0x17C) * r427;
                        f32(frame.sp + 0x24) = r432;
                        f32(frame.sp + 0x28) = r423 + f32(v346 + 0x180) * r427;
                        f32(frame.sp + 0x24) = r432 + to_float(i16(v407)) * 6.103702e-06f;
                        goto L3226C8;
                    }
                } else {
                    v346 = i32(self + 0x118);
                    v347 = v346 + 0x160;
                    if (v346 != 0) {
                        v358 = v346;
                        v359 = i32(v346 + 0x100);
                        v360 = frame.sp + 0x40;
                        r361 = f32(v346 + 0x190) * -4.0f * 0.25f;
                        v367 = 0;
                        v368 = 0;
                        r370 = f32(v346 + 0x184) + f32(v346 + 0x160) * r361;
                        f32(frame.sp + 0x20) = r370;
                        r374 = f32(v346 + 0x188) + f32(v347 + 4) * r361;
                        f32(frame.sp + 0x24) = r374;
                        r378 = f32(v346 + 0x18C) + f32(v347 + 8) * r361;
                        f32(frame.sp + 0x28) = r378;
                        r382 = f32(v346 + 0x194) * 4.0f * 0.25f;
                        f32(frame.sp + 0x20) = r370 + f32(v346 + 0x178) * r382;
                        r387 = r374 + f32(v346 + 0x17C) * r382;
                        f32(frame.sp + 0x24) = r387;
                        f32(frame.sp + 0x28) = r378 + f32(v346 + 0x180) * r382;
                        f32(frame.sp + 0x24) = r387 + to_float(i16(v359)) * 6.103702e-06f;
                        goto L3226C8;
                    }
                }
                v454 = i32(e + 0x100);
                r456 = to_float(i32(frame.sp + 0x68)) * f32(e + 0x190) * 0.25f;
                r457 = f32(e + 0x178);
                r464 = to_float(4 - v177) * f32(e + 0x194) * 0.25f;
                r470 = f32(e + 0x184) + f32(e + 0x160) * r456;
                f32(frame.sp + 0x20) = r470;
                r480 = f32(i32(frame.sp + 0x6C) + 4) + f32(i32(frame.sp + 0x70) + 4) * r456;
                f32(frame.sp + 0x24) = r480;
                r481 = f32(i32(frame.sp + 0x70) + 8);
                r484 = f32(i32(frame.sp + 0x6C) + 8);
                f32(frame.sp + 0x20) = r470 + r457 * r464;
                r485 = r484 + r481 * r456;
                v486 = i32(frame.sp + 0x74);
                f32(frame.sp + 0x28) = r485;
                r489 = r480 + f32(v486 + 4) * r464;
                f32(frame.sp + 0x24) = r489;
                f32(frame.sp + 0x28) = r485 + f32(v486 + 8) * r464;
                f32(frame.sp + 0x24) = r489 + to_float(i16(i32(frame.sp + 0x78) + (v177 * 0x10 + v454))) * 6.103702e-06f;
                call(f_0031E5B8, 0x322390, e, frame.sp + 0x40, f, v177);
                goto L3226D4;
            }
            if (e != self) {
                call(f_0031E908, 0x3223A8, self, frame.sp + 0x20);
                r507 = f32(frame.sp + 0x20);
                goto L3227CC;
            }
            v346 = i32(self + 0x134);
            if (v346 == 0) {
                r691 = to_float(i32(frame.sp + 0x68)) * f32(self + 0x190) * 0.25f;
                r693 = f32(self + 0x178);
                r702 = to_float(4 - i32(frame.sp + 0x88)) * f32(self + 0x194) * 0.25f;
                f32(frame.sp + 0x20) = f32(self + 0x184) + f32(self + 0x160) * r691;
                f32(frame.sp + 0x24) = f32(i32(frame.sp + 0x58) + 4) + f32(i32(frame.sp + 0x5C) + 4) * r691;
                f32(frame.sp + 0x28) = f32(i32(frame.sp + 0x58) + 8) + f32(i32(frame.sp + 0x5C) + 8) * r691;
                v716 = i32(frame.sp + 0x60);
                f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + r693 * r702;
                f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(v716 + 4) * r702;
                f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(v716 + 8) * r702;
                call(f_0031E7E0, 0x3227C8, kKeep, frame.sp + 0x20, 0x4AEFA8);
                r507 = f32(frame.sp + 0x20);
                goto L3227CC;
            }
            if (i32(v346 + 0x19C) != i32(self + 0x19C)) {
                v367 = u16(self + 0x138) + ((f + (int32_t)((uint32_t)f >> 0x1F)) >> 1);
                v368 = u16(self + 0x13A);
                v624 = i32(v346 + 0x100);
                r635 = to_float(v367 - 4) * f32(v346 + 0x190) * 0.25f;
                v358 = v346;
                v360 = frame.sp + 0x40;
                r642 = f32(v346 + 0x184) + f32(v346 + 0x160) * r635;
                f32(frame.sp + 0x20) = r642;
                r646 = f32(v346 + 0x188) + f32(v346 + 0x164) * r635;
                f32(frame.sp + 0x24) = r646;
                r650 = f32(v346 + 0x18C) + f32(v346 + 0x168) * r635;
                f32(frame.sp + 0x28) = r650;
                r654 = to_float(4 - v368) * f32(v346 + 0x194) * 0.25f;
                f32(frame.sp + 0x20) = r642 + f32(v346 + 0x178) * r654;
                r659 = r646 + f32(v346 + 0x17C) * r654;
                f32(frame.sp + 0x24) = r659;
                f32(frame.sp + 0x28) = r650 + f32(v346 + 0x180) * r654;
                f32(frame.sp + 0x24) = r659 + to_float(i16(v367 * 2 + (v368 * 0x10 + v624))) * 6.103702e-06f;
            } else {
                v512 = i32(v346 + 0x10C);
                if (v512 != 0) {
                    v525 = i32(v512 + 0x100);
                    r527 = f32(v512 + 0x190) * -4.0f * 0.25f;
                    r536 = f32(v512 + 0x184) + f32(v512 + 0x160) * r527;
                    f32(frame.sp + 0x20) = r536;
                    r540 = f32(v512 + 0x188) + f32(v512 + 0x164) * r527;
                    f32(frame.sp + 0x24) = r540;
                    r544 = f32(v512 + 0x18C) + f32(v512 + 0x168) * r527;
                    f32(frame.sp + 0x28) = r544;
                    r548 = f32(v512 + 0x194) * 4.0f * 0.25f;
                    f32(frame.sp + 0x20) = r536 + f32(v512 + 0x178) * r548;
                    r553 = r540 + f32(v512 + 0x17C) * r548;
                    f32(frame.sp + 0x24) = r553;
                    f32(frame.sp + 0x28) = r544 + f32(v512 + 0x180) * r548;
                    f32(frame.sp + 0x24) = r553 + to_float(i16(v525)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x3224BC, v512, frame.sp + 0x40, 0, 0);
                    goto L3226D4;
                }
                v576 = i32(v346 + 0x100);
                v367 = f;
                r580 = to_float(i32(frame.sp + 0x68)) * f32(v346 + 0x190) * 0.25f;
                v360 = frame.sp + 0x40;
                v368 = 0;
                v358 = v346;
                r587 = f32(v346 + 0x184) + f32(v346 + 0x160) * r580;
                f32(frame.sp + 0x20) = r587;
                r591 = f32(v346 + 0x188) + f32(v346 + 0x164) * r580;
                f32(frame.sp + 0x24) = r591;
                r595 = f32(v346 + 0x18C) + f32(v346 + 0x168) * r580;
                f32(frame.sp + 0x28) = r595;
                r599 = f32(v346 + 0x194) * 4.0f * 0.25f;
                f32(frame.sp + 0x20) = r587 + f32(v346 + 0x178) * r599;
                r604 = r591 + f32(v346 + 0x17C) * r599;
                f32(frame.sp + 0x24) = r604;
                f32(frame.sp + 0x28) = r595 + f32(v346 + 0x180) * r599;
                f32(frame.sp + 0x24) = r604 + to_float(i16(i32(frame.sp + 0x78) + v576)) * 6.103702e-06f;
            }
L3226C8:
            call(f_0031E5B8, 0x3226D0, v358, v360, v367, v368);
L3226D4:
            call(f_0031E7E0, 0x3226E0, kKeep, frame.sp + 0x20, frame.sp + 0x40);
            r507 = f32(frame.sp + 0x20);
L3227CC:
            v163 = call(f_00361708, 0x3227E8, i32(frame.sp + 0x30), 1, r507, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        }
    }
    return ret(v163);
}
DECOMP_PORT(00321A90, 0)

// WaterCellDrawCorner
static void decomp_00322828(void) {
    Frame frame(0x150);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    Num r11;
    int32_t v523;
    Num r525;
    Num r534;
    Num r538;
    int32_t v29;
    Num r542;
    int32_t v31;
    Num r546;
    Num r39;
    Num r551;
    Num r45;
    Num r47;
    Num r49;
    Num r51;
    int32_t v52;
    int32_t v565;
    Num r56;
    Num r57;
    int32_t v568;
    Num r60;
    Num r574;
    Num r578;
    Num r67;
    Num r579;
    int32_t v580;
    Num r73;
    Num r585;
    int32_t v586;
    Num r76;
    Num r79;
    Num r80;
    int32_t v81;
    Num r84;
    Num r607;
    Num r611;
    Num r615;
    Num r619;
    int32_t v111;
    Num r624;
    Num r113;
    Num r116;
    Num r121;
    int32_t v122;
    int32_t v123;
    Num r124;
    Num r130;
    Num r131;
    Num r132;
    int32_t v134;
    Num r135;
    Num r138;
    Num r654;
    Num r662;
    Num r666;
    int32_t v163;
    int32_t v681;
    int32_t v177;
    int32_t v178;
    int32_t v183;
    int32_t v184;
    int32_t v185;
    int32_t v186;
    Num r189;
    int32_t v192;
    int32_t v196;
    Num r199;
    Num r201;
    Num r203;
    Num r210;
    Num r217;
    Num r218;
    Num r221;
    Num r222;
    int32_t v223;
    Num r226;
    Num r253;
    Num r255;
    int32_t v256;
    Num r262;
    Num r264;
    Num r270;
    Num r271;
    Num r272;
    Num r274;
    Num r277;
    Num r296;
    Num r305;
    Num r314;
    Num r316;
    Num r317;
    Num r318;
    Num r319;
    int32_t v320;
    Num r330;
    int32_t v344;
    int32_t v345;
    int32_t v356;
    int32_t v357;
    int32_t v358;
    Num r359;
    int32_t v365;
    int32_t v366;
    Num r368;
    Num r372;
    Num r376;
    Num r380;
    Num r385;
    int32_t v394;
    int32_t v405;
    Num r406;
    Num r413;
    Num r417;
    Num r421;
    Num r425;
    Num r430;
    int32_t v454;
    Num r456;
    Num r457;
    Num r466;
    Num r470;
    Num r479;
    Num r480;
    Num r483;
    Num r484;
    int32_t v485;
    Num r488;
    Num r506;
    int32_t v507;
    int32_t v510;
    r11 = to_float(b - 4);
    i32(frame.sp + 0x54) = self + 0x184;
    i32(frame.sp + 0x58) = self + 0x160;
    v29 = 4 - f;
    v31 = b * 2;
    i32(frame.sp + 0x5C) = self + 0x178;
    r39 = f32(self + 0x190);
    i32(frame.sp + 0x50) = d;
    r45 = f32(self + 0x160);
    r47 = f32(self + 0x184);
    r49 = r11 * r39 * 0.25f;
    i32(frame.sp + 0x60) = d * 0x10;
    r51 = to_float(4 - d);
    v52 = i32(self + 0x100);
    r56 = f32(self + 0x194);
    r57 = f32(self + 0x178);
    i32(frame.sp + 0x64) = e + 0x184;
    r60 = r47 + r45 * r49;
    i32(frame.sp + 0x68) = e + 0x160;
    i32(frame.sp + 0x6C) = e + 0x178;
    f32(frame.sp) = r60;
    r67 = r51 * r56 * 0.25f;
    r73 = f32(i32(frame.sp + 0x54) + 4) + f32(i32(frame.sp + 0x58) + 4) * r49;
    i32(frame.sp + 0x70) = f * 0x10;
    f32(frame.sp + 4) = r73;
    r76 = f32(i32(frame.sp + 0x58) + 8);
    r79 = f32(i32(frame.sp + 0x54) + 8);
    f32(frame.sp) = r60 + r57 * r67;
    r80 = r79 + r76 * r49;
    v81 = i32(frame.sp + 0x5C);
    f32(frame.sp + 8) = r80;
    r84 = r73 + f32(v81 + 4) * r67;
    f32(frame.sp + 4) = r84;
    f32(frame.sp + 8) = r80 + f32(v81 + 8) * r67;
    f32(frame.sp + 4) = r84 + to_float(i16(v31 + (i32(frame.sp + 0x60) + v52))) * 6.103702e-06f;
    call(f_0031E5B8, 0x3229D0, self, frame.sp + 0x40, b, d);
    call(f_0031E7E0, 0x3229E0, kKeep, frame.sp, frame.sp + 0x40);
    v111 = i32(e + 0x100);
    r113 = r11 * f32(e + 0x190) * 0.25f;
    r116 = f32(e + 0x178);
    r121 = to_float(v29) * f32(e + 0x194) * 0.25f;
    v122 = i32(frame.sp + 0x68);
    v123 = i32(frame.sp + 0x64);
    r124 = f32(e + 0x184) + f32(e + 0x160) * r113;
    f32(frame.sp + 0x20) = r124;
    r130 = f32(v123 + 4) + f32(v122 + 4) * r113;
    f32(frame.sp + 0x24) = r130;
    r131 = f32(v122 + 8);
    r132 = f32(v123 + 8);
    f32(frame.sp + 0x20) = r124 + r116 * r121;
    v134 = i32(frame.sp + 0x6C);
    r135 = r132 + r131 * r113;
    f32(frame.sp + 0x28) = r135;
    r138 = r130 + f32(v134 + 4) * r121;
    f32(frame.sp + 0x24) = r138;
    f32(frame.sp + 0x28) = r135 + f32(v134 + 8) * r121;
    f32(frame.sp + 0x24) = r138 + to_float(i16(v31 + (i32(frame.sp + 0x70) + v111))) * 6.103702e-06f;
    call(f_0031E5B8, 0x322ABC, e, frame.sp + 0x40, b, f);
    call(f_0031E7E0, 0x322ACC, kKeep, frame.sp + 0x20, frame.sp + 0x40);
    v163 = call(f_00361708, 0x322AEC, i32(frame.sp + 0x10), 0, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
    if (v163 == 0) {
        v163 = call(f_00361708, 0x322B14, i32(frame.sp + 0x30), 0, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        if (v163 == 0) {
            v177 = b + c;
            v178 = b + 1;
            i32(frame.sp + 0x84) = v177;
            if (v178 < v177) {
                i32(frame.sp + 0x80) = v29;
                i32(frame.sp + 0x74) = i32(frame.sp + 0x54);
                i32(frame.sp + 0x78) = i32(frame.sp + 0x58);
                i32(frame.sp + 0x7C) = i32(frame.sp + 0x5C);
                v183 = i32(frame.sp + 0x64);
                v184 = i32(frame.sp + 0x68);
                v185 = i32(frame.sp + 0x6C);
                v186 = v178 - 4;
                for (;;) {
                    r189 = to_float(v186);
                    v192 = v178 * 2;
                    v196 = i32(self + 0x100);
                    r199 = f32(self + 0x178);
                    r201 = r189 * f32(self + 0x190) * 0.25f;
                    r203 = r51 * f32(self + 0x194) * 0.25f;
                    r210 = f32(self + 0x184) + f32(self + 0x160) * r201;
                    f32(frame.sp) = r210;
                    r217 = f32(i32(frame.sp + 0x74) + 4) + f32(i32(frame.sp + 0x78) + 4) * r201;
                    f32(frame.sp + 4) = r217;
                    r218 = f32(i32(frame.sp + 0x78) + 8);
                    r221 = f32(i32(frame.sp + 0x74) + 8);
                    f32(frame.sp) = r210 + r199 * r203;
                    r222 = r221 + r218 * r201;
                    v223 = i32(frame.sp + 0x7C);
                    f32(frame.sp + 8) = r222;
                    r226 = r217 + f32(v223 + 4) * r203;
                    f32(frame.sp + 4) = r226;
                    f32(frame.sp + 8) = r222 + f32(v223 + 8) * r203;
                    f32(frame.sp + 4) = r226 + to_float(i16(v192 + (i32(frame.sp + 0x60) + v196))) * 6.103702e-06f;
                    call(f_0031E5B8, 0x322C48, self, frame.sp + 0x40, v178, i32(frame.sp + 0x50));
                    call(f_0031E7E0, 0x322C58, kKeep, frame.sp, frame.sp + 0x40);
                    r253 = f32(e + 0x178);
                    r255 = r189 * f32(e + 0x190) * 0.25f;
                    v256 = i32(e + 0x100);
                    r262 = to_float(i32(frame.sp + 0x80)) * f32(e + 0x194) * 0.25f;
                    r264 = f32(e + 0x184) + f32(e + 0x160) * r255;
                    f32(frame.sp + 0x20) = r264;
                    r270 = f32(v183 + 4) + f32(v184 + 4) * r255;
                    f32(frame.sp + 0x24) = r270;
                    r271 = f32(v184 + 8);
                    r272 = f32(v183 + 8);
                    f32(frame.sp + 0x20) = r264 + r253 * r262;
                    r274 = r272 + r271 * r255;
                    f32(frame.sp + 0x28) = r274;
                    r277 = r270 + f32(v185 + 4) * r262;
                    f32(frame.sp + 0x24) = r277;
                    f32(frame.sp + 0x28) = r274 + f32(v185 + 8) * r262;
                    f32(frame.sp + 0x24) = r277 + to_float(i16(v192 + (i32(frame.sp + 0x70) + v256))) * 6.103702e-06f;
                    call(f_0031E5B8, 0x322D24, e, frame.sp + 0x40, v178, f);
                    call(f_0031E7E0, 0x322D34, kKeep, frame.sp + 0x20, frame.sp + 0x40);
                    r296 = f32(frame.sp);
                    if ((v178 & 1) == 0) {
                        v163 = call(f_00361708, 0x322DC4, i32(frame.sp + 0x30), 1, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                        r330 = f32(frame.sp);
                        if (v163 != 0) return ret(v163);
                        v163 = call(f_00361708, 0x322DE8, i32(frame.sp + 0x10), 1, r330, Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                        r314 = f32(frame.sp + 0x20);
                        if (v163 != 0) return ret(v163);
                        r316 = f32(frame.sp + 0x24);
                        r317 = f32(frame.sp + 0x28);
                        r318 = f32(frame.sp + 0x38);
                        r319 = f32(frame.sp + 0x3C);
                        v320 = i32(frame.sp + 0x30);
                    } else {
                        v163 = call(f_00361708, 0x322D5C, i32(frame.sp + 0x10), 1, r296, Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                        r305 = f32(frame.sp + 0x20);
                        if (v163 != 0) return ret(v163);
                        v163 = call(f_00361708, 0x322D80, i32(frame.sp + 0x30), 1, r305, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                        r314 = f32(frame.sp);
                        if (v163 != 0) return ret(v163);
                        r316 = f32(frame.sp + 4);
                        r317 = f32(frame.sp + 8);
                        r318 = f32(frame.sp + 0x18);
                        r319 = f32(frame.sp + 0x1C);
                        v320 = i32(frame.sp + 0x10);
                    }
                    v163 = call(f_00361708, 0x322E10, v320, 0, r314, r316, r317, r318, r319);
                    ++v178;
                    if (v163 != 0) return ret(v163);
                    v186 = v178 - 4;
                    if (v178 >= v177) break;
                }
            }
            if (v177 < 8) {
                if (e != self) {
                    v344 = i32(e + 0x10C);
                    v394 = v344 + 0x160;
                    if (v344 != 0) {
                        v356 = v344;
                        v405 = i32(v344 + 0x100);
                        v358 = frame.sp + 0x40;
                        r406 = f32(v344 + 0x190) * -4.0f * 0.25f;
                        v365 = 0;
                        v366 = 0;
                        r413 = f32(v344 + 0x184) + f32(v344 + 0x160) * r406;
                        f32(frame.sp + 0x20) = r413;
                        r417 = f32(v344 + 0x188) + f32(v394 + 4) * r406;
                        f32(frame.sp + 0x24) = r417;
                        r421 = f32(v344 + 0x18C) + f32(v394 + 8) * r406;
                        f32(frame.sp + 0x28) = r421;
                        r425 = f32(v344 + 0x194) * 4.0f * 0.25f;
                        f32(frame.sp + 0x20) = r413 + f32(v344 + 0x178) * r425;
                        r430 = r417 + f32(v344 + 0x17C) * r425;
                        f32(frame.sp + 0x24) = r430;
                        f32(frame.sp + 0x28) = r421 + f32(v344 + 0x180) * r425;
                        f32(frame.sp + 0x24) = r430 + to_float(i16(v405)) * 6.103702e-06f;
                        goto L3233E4;
                    }
                } else {
                    v344 = i32(self + 0x118);
                    v345 = v344 + 0x160;
                    if (v344 != 0) {
                        v356 = v344;
                        v357 = i32(v344 + 0x100);
                        v358 = frame.sp + 0x40;
                        r359 = f32(v344 + 0x190) * -4.0f * 0.25f;
                        v365 = 0;
                        v366 = 0;
                        r368 = f32(v344 + 0x184) + f32(v344 + 0x160) * r359;
                        f32(frame.sp + 0x20) = r368;
                        r372 = f32(v344 + 0x188) + f32(v345 + 4) * r359;
                        f32(frame.sp + 0x24) = r372;
                        r376 = f32(v344 + 0x18C) + f32(v345 + 8) * r359;
                        f32(frame.sp + 0x28) = r376;
                        r380 = f32(v344 + 0x194) * 4.0f * 0.25f;
                        f32(frame.sp + 0x20) = r368 + f32(v344 + 0x178) * r380;
                        r385 = r372 + f32(v344 + 0x17C) * r380;
                        f32(frame.sp + 0x24) = r385;
                        f32(frame.sp + 0x28) = r376 + f32(v344 + 0x180) * r380;
                        f32(frame.sp + 0x24) = r385 + to_float(i16(v357)) * 6.103702e-06f;
                        goto L3233E4;
                    }
                }
                v454 = i32(e + 0x100);
                r456 = to_float(v177 - 4) * f32(e + 0x190) * 0.25f;
                r457 = f32(e + 0x178);
                r466 = to_float(4 - f) * f32(e + 0x194) * 0.25f;
                r470 = f32(e + 0x184) + f32(e + 0x160) * r456;
                f32(frame.sp + 0x20) = r470;
                r479 = f32(i32(frame.sp + 0x64) + 4) + f32(i32(frame.sp + 0x68) + 4) * r456;
                f32(frame.sp + 0x24) = r479;
                r480 = f32(i32(frame.sp + 0x68) + 8);
                r483 = f32(i32(frame.sp + 0x64) + 8);
                f32(frame.sp + 0x20) = r470 + r457 * r466;
                r484 = r483 + r480 * r456;
                v485 = i32(frame.sp + 0x6C);
                f32(frame.sp + 0x28) = r484;
                r488 = r479 + f32(v485 + 4) * r466;
                f32(frame.sp + 0x24) = r488;
                f32(frame.sp + 0x28) = r484 + f32(v485 + 8) * r466;
                f32(frame.sp + 0x24) = r488 + to_float(i16(v177 * 2 + (i32(frame.sp + 0x70) + v454))) * 6.103702e-06f;
                call(f_0031E5B8, 0x323128, e, frame.sp + 0x40, v177, f);
                goto L3233F0;
            }
            if (e != self) {
                call(f_0031E908, 0x323140, self, frame.sp + 0x20);
                r506 = f32(frame.sp + 0x20);
                goto L3234F0;
            }
            v344 = i32(self + 0x11C);
            v507 = i32(frame.sp + 0x84);
            if (v344 == 0) {
                r654 = f32(self + 0x178);
                r662 = to_float(v507 - 4) * f32(self + 0x190) * 0.25f;
                r666 = to_float(4 - f) * f32(self + 0x194) * 0.25f;
                f32(frame.sp + 0x20) = f32(self + 0x184) + f32(self + 0x160) * r662;
                f32(frame.sp + 0x24) = f32(i32(frame.sp + 0x54) + 4) + f32(i32(frame.sp + 0x58) + 4) * r662;
                f32(frame.sp + 0x28) = f32(i32(frame.sp + 0x54) + 8) + f32(i32(frame.sp + 0x58) + 8) * r662;
                v681 = i32(frame.sp + 0x5C);
                f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + r654 * r666;
                f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(v681 + 4) * r666;
                f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(v681 + 8) * r666;
                call(f_0031E7E0, 0x3234EC, kKeep, frame.sp + 0x20, 0x4AEFA8);
                r506 = f32(frame.sp + 0x20);
                goto L3234F0;
            }
            if (i32(v344 + 0x19C) != i32(self + 0x19C)) {
                v365 = u16(self + 0x120);
                v565 = v344 + 0x160;
                v568 = v344 + 0x184;
                r574 = f32(v344 + 0x184);
                v366 = u16(self + 0x122) + ((f + (int32_t)((uint32_t)f >> 0x1F)) >> 1);
                v580 = v344 + 0x178;
                r579 = to_float(v365 - 4) * f32(v344 + 0x190) * 0.25f;
                r578 = to_float(4 - v366);
                r585 = f32(v344 + 0x160) * r579;
                v586 = v365 * 2 + (v366 * 0x10 + i32(v344 + 0x100));
                v356 = v344;
                v358 = frame.sp + 0x40;
            } else {
                v510 = i32(v344 + 0x114);
                if (v510 != 0) {
                    v523 = i32(v510 + 0x100);
                    r525 = f32(v510 + 0x190) * -4.0f * 0.25f;
                    r534 = f32(v510 + 0x184) + f32(v510 + 0x160) * r525;
                    f32(frame.sp + 0x20) = r534;
                    r538 = f32(v510 + 0x188) + f32(v510 + 0x164) * r525;
                    f32(frame.sp + 0x24) = r538;
                    r542 = f32(v510 + 0x18C) + f32(v510 + 0x168) * r525;
                    f32(frame.sp + 0x28) = r542;
                    r546 = f32(v510 + 0x194) * 4.0f * 0.25f;
                    f32(frame.sp + 0x20) = r534 + f32(v510 + 0x178) * r546;
                    r551 = r538 + f32(v510 + 0x17C) * r546;
                    f32(frame.sp + 0x24) = r551;
                    f32(frame.sp + 0x28) = r542 + f32(v510 + 0x180) * r546;
                    f32(frame.sp + 0x24) = r551 + to_float(i16(v523)) * 6.103702e-06f;
                    call(f_0031E5B8, 0x323254, v510, frame.sp + 0x40, 0, 0);
                    goto L3233F0;
                }
                v565 = v344 + 0x160;
                v568 = v344 + 0x184;
                r574 = f32(v344 + 0x184);
                r578 = to_float(4 - f);
                r579 = f32(v344 + 0x190) * -4.0f * 0.25f;
                v580 = v344 + 0x178;
                v366 = f;
                v358 = frame.sp + 0x40;
                r585 = f32(v344 + 0x160) * r579;
                v586 = i32(frame.sp + 0x70) + i32(v344 + 0x100);
                v356 = v344;
                v365 = 0;
            }
            r607 = r574 + r585;
            f32(frame.sp + 0x20) = r607;
            r611 = f32(v568 + 4) + f32(v565 + 4) * r579;
            f32(frame.sp + 0x24) = r611;
            r615 = f32(v568 + 8) + f32(v565 + 8) * r579;
            f32(frame.sp + 0x28) = r615;
            r619 = r578 * f32(v344 + 0x194) * 0.25f;
            f32(frame.sp + 0x20) = r607 + f32(v344 + 0x178) * r619;
            r624 = r611 + f32(v580 + 4) * r619;
            f32(frame.sp + 0x24) = r624;
            f32(frame.sp + 0x28) = r615 + f32(v580 + 8) * r619;
            f32(frame.sp + 0x24) = r624 + to_float(i16(v586)) * 6.103702e-06f;
L3233E4:
            call(f_0031E5B8, 0x3233EC, v356, v358, v365, v366);
L3233F0:
            call(f_0031E7E0, 0x3233FC, kKeep, frame.sp + 0x20, frame.sp + 0x40);
            r506 = f32(frame.sp + 0x20);
L3234F0:
            v163 = call(f_00361708, 0x32350C, i32(frame.sp + 0x30), 1, r506, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
        }
    }
    return ret(v163);
}
DECOMP_PORT(00322828, kDiffNoResult)

// WaterCellDrawRow
static void decomp_00323550(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r260;
    Num r262;
    Num r269;
    Num r270;
    Num r271;
    Num r273;
    Num r276;
    Num r30;
    Num r34;
    Num r38;
    Num r39;
    int32_t v40;
    Num r42;
    Num r44;
    Num r303;
    Num r50;
    Num r54;
    int32_t v315;
    int32_t v318;
    Num r63;
    Num r65;
    Num r66;
    Num r68;
    Num r71;
    int32_t v331;
    Num r333;
    Num r342;
    Num r346;
    Num r350;
    Num r354;
    Num r102;
    Num r103;
    Num r359;
    int32_t v105;
    Num r108;
    Num r109;
    int32_t v372;
    Num r117;
    Num r118;
    Num r121;
    Num r122;
    int32_t v123;
    Num r126;
    int32_t v384;
    int32_t v387;
    Num r393;
    Num r402;
    Num r406;
    int32_t v151;
    Num r410;
    Num r414;
    Num r419;
    int32_t v168;
    int32_t v169;
    int32_t i;
    int32_t v171;
    Num r172;
    Num r437;
    int32_t v184;
    Num r186;
    Num r187;
    Num r194;
    Num r195;
    Num r452;
    Num r453;
    Num r201;
    Num r202;
    Num r203;
    Num r457;
    Num r205;
    Num r208;
    int32_t v472;
    Num r227;
    int32_t v228;
    Num r229;
    Num r230;
    Num r231;
    Num r232;
    int32_t v233;
    int32_t v245;
    Num r247;
    int32_t v251;
    Num r252;
    i32(frame.sp + 0x50) = b;
    i32(frame.sp + 0x5C) = b * 2;
    i32(frame.sp + 0x58) = b - 4;
    r30 = f32(self + 0x190);
    i32(frame.sp + 0x54) = c;
    r34 = f32(self + 0x160);
    r38 = f32(self + 0x184);
    r39 = to_float(b - 4) * r30 * 0.25f;
    v40 = i32(self + 0x100);
    r42 = f32(self + 0x194);
    r44 = f32(self + 0x178);
    i32(frame.sp + 0x60) = d + 0x184;
    r50 = r38 + r34 * r39;
    i32(frame.sp + 0x64) = d + 0x160;
    i32(frame.sp + 0x68) = d + 0x178;
    f32(frame.sp) = r50;
    r54 = to_float(4 - c) * r42 * 0.25f;
    r63 = f32(self + 0x188) + f32(self + 0x164) * r39;
    f32(frame.sp + 4) = r63;
    r65 = f32(self + 0x168);
    r66 = f32(self + 0x18C);
    f32(frame.sp) = r50 + r44 * r54;
    r68 = r66 + r65 * r39;
    f32(frame.sp + 8) = r68;
    r71 = r63 + f32(self + 0x17C) * r54;
    f32(frame.sp + 4) = r71;
    f32(frame.sp + 8) = r68 + f32(self + 0x180) * r54;
    f32(frame.sp + 4) = r71 + to_float(i16(i32(frame.sp + 0x5C) + (c * 0x10 + v40))) * 6.103702e-06f;
    call(f_0031E5B8, 0x3236C4, self, frame.sp + 0x40, i32(frame.sp + 0x50), i32(frame.sp + 0x54));
    call(f_0031E7E0, 0x3236D4, kKeep, frame.sp, frame.sp + 0x40);
    r102 = f32(d + 0x190) * -4.0f * 0.25f;
    r103 = f32(d + 0x178);
    v105 = i32(d + 0x100);
    r108 = f32(d + 0x194) * 4.0f * 0.25f;
    r109 = f32(d + 0x184) + f32(d + 0x160) * r102;
    f32(frame.sp + 0x20) = r109;
    r117 = f32(i32(frame.sp + 0x60) + 4) + f32(i32(frame.sp + 0x64) + 4) * r102;
    f32(frame.sp + 0x24) = r117;
    r118 = f32(i32(frame.sp + 0x64) + 8);
    r121 = f32(i32(frame.sp + 0x60) + 8);
    f32(frame.sp + 0x20) = r109 + r103 * r108;
    r122 = r121 + r118 * r102;
    v123 = i32(frame.sp + 0x68);
    f32(frame.sp + 0x28) = r122;
    r126 = r117 + f32(v123 + 4) * r108;
    f32(frame.sp + 0x24) = r126;
    f32(frame.sp + 0x28) = r122 + f32(v123 + 8) * r108;
    f32(frame.sp + 0x24) = r126 + to_float(i16(v105)) * 6.103702e-06f;
    call(f_0031E5B8, 0x3237B0, d, frame.sp + 0x40, 0, 0);
    call(f_0031E7E0, 0x3237C0, kKeep, frame.sp + 0x20, frame.sp + 0x40);
    v151 = call(f_00361708, 0x3237E0, i32(frame.sp + 0x30), 0, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
    if (v151 == 0) {
        v151 = call(f_00361708, 0x323808, i32(frame.sp + 0x10), 0, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
        if (v151 == 0) {
            v168 = i32(frame.sp + 0x60);
            v169 = i32(frame.sp + 0x64);
            i = 1;
            v171 = i32(frame.sp + 0x68);
            r172 = f32(d + 0x190);
            for (;;) {
                v184 = i32(d + 0x100);
                r186 = r172 * -4.0f * 0.25f;
                r187 = f32(d + 0x178);
                r194 = to_float(4 - i) * f32(d + 0x194) * 0.25f;
                r195 = f32(d + 0x184) + f32(d + 0x160) * r186;
                f32(frame.sp + 0x20) = r195;
                r201 = f32(v168 + 4) + f32(v169 + 4) * r186;
                f32(frame.sp + 0x24) = r201;
                r202 = f32(v169 + 8);
                r203 = f32(v168 + 8);
                f32(frame.sp + 0x20) = r195 + r187 * r194;
                r205 = r203 + r202 * r186;
                f32(frame.sp + 0x28) = r205;
                r208 = r201 + f32(v171 + 4) * r194;
                f32(frame.sp + 0x24) = r208;
                f32(frame.sp + 0x28) = r205 + f32(v171 + 8) * r194;
                f32(frame.sp + 0x24) = r208 + to_float(i16(i * 0x10 + v184)) * 6.103702e-06f;
                call(f_0031E5B8, 0x323908, d, frame.sp + 0x40, 0, i);
                call(f_0031E7E0, 0x323918, kKeep, frame.sp + 0x20, frame.sp + 0x40);
                r227 = f32(frame.sp + 0x20);
                if ((i & 1) == 0) {
                    v245 = i32(frame.sp + 0x54) + ((i + (int32_t)((uint32_t)i >> 0x1F)) >> 1);
                    r247 = to_float(i32(frame.sp + 0x58)) * f32(self + 0x190) * 0.25f;
                    v251 = i32(self + 0x100);
                    r252 = f32(self + 0x178);
                    r260 = f32(self + 0x184) + f32(self + 0x160) * r247;
                    r262 = to_float(4 - v245) * f32(self + 0x194) * 0.25f;
                    f32(frame.sp) = r260;
                    r269 = f32(self + 0x188) + f32(self + 0x164) * r247;
                    f32(frame.sp + 4) = r269;
                    r270 = f32(self + 0x168);
                    r271 = f32(self + 0x18C);
                    f32(frame.sp) = r260 + r252 * r262;
                    r273 = r271 + r270 * r247;
                    f32(frame.sp + 8) = r273;
                    r276 = r269 + f32(self + 0x17C) * r262;
                    f32(frame.sp + 4) = r276;
                    f32(frame.sp + 8) = r273 + f32(self + 0x180) * r262;
                    f32(frame.sp + 4) = r276 + to_float(i16(i32(frame.sp + 0x5C) + (v245 * 0x10 + v251))) * 6.103702e-06f;
                    call(f_0031E5B8, 0x323A34, self, frame.sp + 0x40, i32(frame.sp + 0x50), v245);
                    call(f_0031E7E0, 0x323A44, kKeep, frame.sp, frame.sp + 0x40);
                    v151 = call(f_00361708, 0x323A64, i32(frame.sp + 0x10), 1, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                    r303 = f32(frame.sp + 0x20);
                    if (v151 != 0) break;
                    v151 = call(f_00361708, 0x323A88, i32(frame.sp + 0x30), 1, r303, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                    r227 = f32(frame.sp);
                    if (v151 != 0) break;
                    v228 = 0;
                    r229 = f32(frame.sp + 4);
                    r230 = f32(frame.sp + 8);
                    r231 = f32(frame.sp + 0x18);
                    r232 = f32(frame.sp + 0x1C);
                    v233 = i32(frame.sp + 0x10);
                } else {
                    v228 = 1;
                    r229 = f32(frame.sp + 0x24);
                    r230 = f32(frame.sp + 0x28);
                    r231 = f32(frame.sp + 0x38);
                    r232 = f32(frame.sp + 0x3C);
                    v233 = i32(frame.sp + 0x30);
                }
                v151 = call(f_00361708, 0x323AB0, v233, v228, r227, r229, r230, r231, r232);
                ++i;
                if (v151 != 0) break;
                if (i >= 8) {
                    v315 = i32(d + 0x134);
                    if (v315 == 0) {
                        r452 = f32(d + 0x190) * -4.0f * 0.25f;
                        r453 = f32(d + 0x178);
                        r457 = f32(d + 0x194) * -4.0f * 0.25f;
                        f32(frame.sp + 0x20) = f32(d + 0x184) + f32(d + 0x160) * r452;
                        f32(frame.sp + 0x24) = f32(i32(frame.sp + 0x60) + 4) + f32(i32(frame.sp + 0x64) + 4) * r452;
                        f32(frame.sp + 0x28) = f32(i32(frame.sp + 0x60) + 8) + f32(i32(frame.sp + 0x64) + 8) * r452;
                        v472 = i32(frame.sp + 0x68);
                        f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + r453 * r457;
                        f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(v472 + 4) * r457;
                        f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(v472 + 8) * r457;
                        call(f_0031E7E0, 0x323DC4, kKeep, frame.sp + 0x20, 0x4AEFA8);
                        r437 = f32(frame.sp + 0x20);
                    } else {
                        if (i32(v315 + 0x19C) != i32(d + 0x19C)) {
                            v372 = u16(d + 0x138);
                        } else {
                            v318 = i32(v315 + 0x110);
                            if (v318 != 0) {
                                v331 = i32(v318 + 0x100);
                                r333 = f32(v318 + 0x190) * -4.0f * 0.25f;
                                r342 = f32(v318 + 0x184) + f32(v318 + 0x160) * r333;
                                f32(frame.sp + 0x20) = r342;
                                r346 = f32(v318 + 0x188) + f32(v318 + 0x164) * r333;
                                f32(frame.sp + 0x24) = r346;
                                r350 = f32(v318 + 0x18C) + f32(v318 + 0x168) * r333;
                                f32(frame.sp + 0x28) = r350;
                                r354 = f32(v318 + 0x194) * 4.0f * 0.25f;
                                f32(frame.sp + 0x20) = r342 + f32(v318 + 0x178) * r354;
                                r359 = r346 + f32(v318 + 0x17C) * r354;
                                f32(frame.sp + 0x24) = r359;
                                f32(frame.sp + 0x28) = r350 + f32(v318 + 0x180) * r354;
                                f32(frame.sp + 0x24) = r359 + to_float(i16(v331)) * 6.103702e-06f;
                                call(f_0031E5B8, 0x323BD0, v318, frame.sp + 0x40, 0, 0);
                                goto L323CE8;
                            }
                            v372 = u16(d + 0x138);
                        }
                        v384 = u16(d + 0x13A);
                        v387 = i32(v315 + 0x100);
                        r393 = to_float(v372 - 4) * f32(v315 + 0x190) * 0.25f;
                        r402 = f32(v315 + 0x184) + f32(v315 + 0x160) * r393;
                        f32(frame.sp + 0x20) = r402;
                        r406 = f32(v315 + 0x188) + f32(v315 + 0x164) * r393;
                        f32(frame.sp + 0x24) = r406;
                        r410 = f32(v315 + 0x18C) + f32(v315 + 0x168) * r393;
                        f32(frame.sp + 0x28) = r410;
                        r414 = to_float(4 - v384) * f32(v315 + 0x194) * 0.25f;
                        f32(frame.sp + 0x20) = r402 + f32(v315 + 0x178) * r414;
                        r419 = r406 + f32(v315 + 0x17C) * r414;
                        f32(frame.sp + 0x24) = r419;
                        f32(frame.sp + 0x28) = r410 + f32(v315 + 0x180) * r414;
                        f32(frame.sp + 0x24) = r419 + to_float(i16(v372 * 2 + (v384 * 0x10 + v387))) * 6.103702e-06f;
                        call(f_0031E5B8, 0x323CE4, v315, frame.sp + 0x40, v372, v384);
L323CE8:
                        call(f_0031E7E0, 0x323CF4, kKeep, frame.sp + 0x20, frame.sp + 0x40);
                        r437 = f32(frame.sp + 0x20);
                    }
                    v151 = call(f_00361708, 0x323DE4, i32(frame.sp + 0x30), 1, r437, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                    break;
                }
                r172 = f32(d + 0x190);
            }
        }
    }
    return ret(v151);
}
DECOMP_PORT(00323550, 0)

// WaterCellDrawColumn
static void decomp_00323E20(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r257;
    Num r262;
    Num r267;
    Num r268;
    Num r269;
    Num r271;
    Num r274;
    Num r30;
    int32_t v36;
    Num r37;
    Num r38;
    Num r40;
    int32_t v41;
    Num r301;
    Num r46;
    Num r48;
    Num r51;
    Num r56;
    int32_t v314;
    int32_t v317;
    Num r64;
    Num r65;
    Num r66;
    Num r68;
    Num r71;
    int32_t v330;
    Num r332;
    Num r341;
    Num r345;
    Num r349;
    Num r353;
    Num r102;
    Num r103;
    Num r358;
    int32_t v105;
    Num r108;
    Num r109;
    int32_t v371;
    Num r117;
    Num r118;
    Num r121;
    Num r122;
    int32_t v123;
    Num r126;
    int32_t v383;
    int32_t v386;
    Num r392;
    Num r401;
    Num r405;
    int32_t v151;
    Num r409;
    Num r413;
    Num r418;
    int32_t v168;
    int32_t i;
    int32_t v170;
    int32_t v171;
    int32_t v172;
    Num r436;
    int32_t v185;
    Num r186;
    Num r188;
    Num r190;
    Num r195;
    Num r451;
    Num r452;
    Num r200;
    Num r201;
    Num r202;
    Num r456;
    Num r204;
    Num r207;
    int32_t v471;
    Num r226;
    int32_t v227;
    Num r228;
    Num r229;
    Num r230;
    Num r231;
    int32_t v232;
    int32_t v239;
    Num r248;
    int32_t v249;
    Num r253;
    i32(frame.sp + 0x50) = b;
    r30 = f32(self + 0x190);
    i32(frame.sp + 0x54) = c;
    v36 = 4 - c;
    r37 = f32(self + 0x160);
    r38 = f32(self + 0x184);
    i32(frame.sp + 0x58) = c * 0x10;
    r40 = to_float(b - 4) * r30 * 0.25f;
    v41 = i32(self + 0x100);
    r46 = f32(self + 0x194);
    r48 = f32(self + 0x178);
    r51 = r38 + r37 * r40;
    i32(frame.sp + 0x5C) = d + 0x184;
    i32(frame.sp + 0x60) = d + 0x160;
    f32(frame.sp) = r51;
    i32(frame.sp + 0x64) = d + 0x178;
    r56 = to_float(v36) * r46 * 0.25f;
    r64 = f32(self + 0x188) + f32(self + 0x164) * r40;
    f32(frame.sp + 4) = r64;
    r65 = f32(self + 0x168);
    r66 = f32(self + 0x18C);
    f32(frame.sp) = r51 + r48 * r56;
    r68 = r66 + r65 * r40;
    f32(frame.sp + 8) = r68;
    r71 = r64 + f32(self + 0x17C) * r56;
    f32(frame.sp + 4) = r71;
    f32(frame.sp + 8) = r68 + f32(self + 0x180) * r56;
    f32(frame.sp + 4) = r71 + to_float(i16(b * 2 + (i32(frame.sp + 0x58) + v41))) * 6.103702e-06f;
    call(f_0031E5B8, 0x323F90, self, frame.sp + 0x40, i32(frame.sp + 0x50), i32(frame.sp + 0x54));
    call(f_0031E7E0, 0x323FA0, kKeep, frame.sp, frame.sp + 0x40);
    r102 = f32(d + 0x190) * -4.0f * 0.25f;
    r103 = f32(d + 0x178);
    v105 = i32(d + 0x100);
    r108 = f32(d + 0x194) * 4.0f * 0.25f;
    r109 = f32(d + 0x184) + f32(d + 0x160) * r102;
    f32(frame.sp + 0x20) = r109;
    r117 = f32(i32(frame.sp + 0x5C) + 4) + f32(i32(frame.sp + 0x60) + 4) * r102;
    f32(frame.sp + 0x24) = r117;
    r118 = f32(i32(frame.sp + 0x60) + 8);
    r121 = f32(i32(frame.sp + 0x5C) + 8);
    f32(frame.sp + 0x20) = r109 + r103 * r108;
    r122 = r121 + r118 * r102;
    v123 = i32(frame.sp + 0x64);
    f32(frame.sp + 0x28) = r122;
    r126 = r117 + f32(v123 + 4) * r108;
    f32(frame.sp + 0x24) = r126;
    f32(frame.sp + 0x28) = r122 + f32(v123 + 8) * r108;
    f32(frame.sp + 0x24) = r126 + to_float(i16(v105)) * 6.103702e-06f;
    call(f_0031E5B8, 0x32407C, d, frame.sp + 0x40, 0, 0);
    call(f_0031E7E0, 0x32408C, kKeep, frame.sp + 0x20, frame.sp + 0x40);
    v151 = call(f_00361708, 0x3240AC, i32(frame.sp + 0x30), 0, Num(f32(frame.sp + 0x20)), Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
    if (v151 == 0) {
        v151 = call(f_00361708, 0x3240D4, i32(frame.sp + 0x10), 0, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
        if (v151 == 0) {
            i32(frame.sp + 0x68) = v36;
            v168 = i32(frame.sp + 0x5C);
            i = 1;
            v170 = i32(frame.sp + 0x60);
            v171 = i32(frame.sp + 0x64);
            v172 = -3;
            for (;;) {
                v185 = i32(d + 0x100);
                r186 = f32(d + 0x178);
                r188 = to_float(v172) * f32(d + 0x190) * 0.25f;
                r190 = f32(d + 0x194) * 4.0f * 0.25f;
                r195 = f32(d + 0x184) + f32(d + 0x160) * r188;
                f32(frame.sp + 0x20) = r195;
                r200 = f32(v168 + 4) + f32(v170 + 4) * r188;
                f32(frame.sp + 0x24) = r200;
                r201 = f32(v170 + 8);
                r202 = f32(v168 + 8);
                f32(frame.sp + 0x20) = r195 + r186 * r190;
                r204 = r202 + r201 * r188;
                f32(frame.sp + 0x28) = r204;
                r207 = r200 + f32(v171 + 4) * r190;
                f32(frame.sp + 0x24) = r207;
                f32(frame.sp + 0x28) = r204 + f32(v171 + 8) * r190;
                f32(frame.sp + 0x24) = r207 + to_float(i16(i * 2 + v185)) * 6.103702e-06f;
                call(f_0031E5B8, 0x3241D4, d, frame.sp + 0x40, i, 0);
                call(f_0031E7E0, 0x3241E4, kKeep, frame.sp + 0x20, frame.sp + 0x40);
                r226 = f32(frame.sp + 0x20);
                if ((i & 1) == 0) {
                    v239 = i32(frame.sp + 0x50) + ((i + (int32_t)((uint32_t)i >> 0x1F)) >> 1);
                    r248 = f32(self + 0x178);
                    v249 = i32(self + 0x100);
                    r253 = to_float(i32(frame.sp + 0x68)) * f32(self + 0x194) * 0.25f;
                    r257 = to_float(v239 - 4) * f32(self + 0x190) * 0.25f;
                    r262 = f32(self + 0x184) + f32(self + 0x160) * r257;
                    f32(frame.sp) = r262;
                    r267 = f32(self + 0x188) + f32(self + 0x164) * r257;
                    f32(frame.sp + 4) = r267;
                    r268 = f32(self + 0x168);
                    r269 = f32(self + 0x18C);
                    f32(frame.sp) = r262 + r248 * r253;
                    r271 = r269 + r268 * r257;
                    f32(frame.sp + 8) = r271;
                    r274 = r267 + f32(self + 0x17C) * r253;
                    f32(frame.sp + 4) = r274;
                    f32(frame.sp + 8) = r271 + f32(self + 0x180) * r253;
                    f32(frame.sp + 4) = r274 + to_float(i16(v239 * 2 + (i32(frame.sp + 0x58) + v249))) * 6.103702e-06f;
                    call(f_0031E5B8, 0x3242FC, self, frame.sp + 0x40, v239, i32(frame.sp + 0x54));
                    call(f_0031E7E0, 0x32430C, kKeep, frame.sp, frame.sp + 0x40);
                    v151 = call(f_00361708, 0x32432C, i32(frame.sp + 0x10), 1, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                    r301 = f32(frame.sp + 0x20);
                    if (v151 != 0) break;
                    v151 = call(f_00361708, 0x324350, i32(frame.sp + 0x30), 1, r301, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                    r226 = f32(frame.sp);
                    if (v151 != 0) break;
                    v227 = 0;
                    r228 = f32(frame.sp + 4);
                    r229 = f32(frame.sp + 8);
                    r230 = f32(frame.sp + 0x18);
                    r231 = f32(frame.sp + 0x1C);
                    v232 = i32(frame.sp + 0x10);
                } else {
                    v227 = 1;
                    r228 = f32(frame.sp + 0x24);
                    r229 = f32(frame.sp + 0x28);
                    r230 = f32(frame.sp + 0x38);
                    r231 = f32(frame.sp + 0x3C);
                    v232 = i32(frame.sp + 0x30);
                }
                v151 = call(f_00361708, 0x324378, v232, v227, r226, r228, r229, r230, r231);
                ++i;
                if (v151 != 0) break;
                v172 = i - 4;
                if (i >= 8) {
                    v314 = i32(d + 0x11C);
                    if (v314 == 0) {
                        r451 = f32(d + 0x190) * 4.0f * 0.25f;
                        r452 = f32(d + 0x178);
                        r456 = f32(d + 0x194) * 4.0f * 0.25f;
                        f32(frame.sp + 0x20) = f32(d + 0x184) + f32(d + 0x160) * r451;
                        f32(frame.sp + 0x24) = f32(i32(frame.sp + 0x5C) + 4) + f32(i32(frame.sp + 0x60) + 4) * r451;
                        f32(frame.sp + 0x28) = f32(i32(frame.sp + 0x5C) + 8) + f32(i32(frame.sp + 0x60) + 8) * r451;
                        v471 = i32(frame.sp + 0x64);
                        f32(frame.sp + 0x20) = f32(frame.sp + 0x20) + r452 * r456;
                        f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(v471 + 4) * r456;
                        f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(v471 + 8) * r456;
                        call(f_0031E7E0, 0x32468C, kKeep, frame.sp + 0x20, 0x4AEFA8);
                        r436 = f32(frame.sp + 0x20);
                    } else {
                        if (i32(v314 + 0x19C) != i32(d + 0x19C)) {
                            v371 = u16(d + 0x120);
                        } else {
                            v317 = i32(v314 + 0x110);
                            if (v317 != 0) {
                                v330 = i32(v317 + 0x100);
                                r332 = f32(v317 + 0x190) * -4.0f * 0.25f;
                                r341 = f32(v317 + 0x184) + f32(v317 + 0x160) * r332;
                                f32(frame.sp + 0x20) = r341;
                                r345 = f32(v317 + 0x188) + f32(v317 + 0x164) * r332;
                                f32(frame.sp + 0x24) = r345;
                                r349 = f32(v317 + 0x18C) + f32(v317 + 0x168) * r332;
                                f32(frame.sp + 0x28) = r349;
                                r353 = f32(v317 + 0x194) * 4.0f * 0.25f;
                                f32(frame.sp + 0x20) = r341 + f32(v317 + 0x178) * r353;
                                r358 = r345 + f32(v317 + 0x17C) * r353;
                                f32(frame.sp + 0x24) = r358;
                                f32(frame.sp + 0x28) = r349 + f32(v317 + 0x180) * r353;
                                f32(frame.sp + 0x24) = r358 + to_float(i16(v330)) * 6.103702e-06f;
                                call(f_0031E5B8, 0x324498, v317, frame.sp + 0x40, 0, 0);
                                goto L3245B0;
                            }
                            v371 = u16(d + 0x120);
                        }
                        v383 = u16(d + 0x122);
                        v386 = i32(v314 + 0x100);
                        r392 = to_float(v371 - 4) * f32(v314 + 0x190) * 0.25f;
                        r401 = f32(v314 + 0x184) + f32(v314 + 0x160) * r392;
                        f32(frame.sp + 0x20) = r401;
                        r405 = f32(v314 + 0x188) + f32(v314 + 0x164) * r392;
                        f32(frame.sp + 0x24) = r405;
                        r409 = f32(v314 + 0x18C) + f32(v314 + 0x168) * r392;
                        f32(frame.sp + 0x28) = r409;
                        r413 = to_float(4 - v383) * f32(v314 + 0x194) * 0.25f;
                        f32(frame.sp + 0x20) = r401 + f32(v314 + 0x178) * r413;
                        r418 = r405 + f32(v314 + 0x17C) * r413;
                        f32(frame.sp + 0x24) = r418;
                        f32(frame.sp + 0x28) = r409 + f32(v314 + 0x180) * r413;
                        f32(frame.sp + 0x24) = r418 + to_float(i16(v371 * 2 + (v383 * 0x10 + v386))) * 6.103702e-06f;
                        call(f_0031E5B8, 0x3245AC, v314, frame.sp + 0x40, v371, v383);
L3245B0:
                        call(f_0031E7E0, 0x3245BC, kKeep, frame.sp + 0x20, frame.sp + 0x40);
                        r436 = f32(frame.sp + 0x20);
                    }
                    v151 = call(f_00361708, 0x3246AC, i32(frame.sp + 0x30), 1, r436, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x38)), Num(f32(frame.sp + 0x3C)));
                    break;
                }
            }
        }
    }
    return ret(v151);
}
DECOMP_PORT(00323E20, kDiffNoResult)

// WaterCellDrawLeftAny
static void decomp_003246E8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11 = i32(self + 0x11C);
    if (v11 == 0) return tail(frame, f_0031FFD8, self, b, c);
    if (i32(v11 + 0x19C) != i32(self + 0x19C)) return tail(frame, f_00320BC8, self, b, c);
    int32_t v37 = b + c;
    if (b == 0) {
        int32_t v38 = i32(v11 + 0x110);
        if (v38 == 0) {
            call(f_00321A90, 0x3247A4, self, 0, 4, 7, v11, 0);
            v37 = b + c;
        } else {
            call(f_00323550, 0x324784, self, 7, 0, v38);
            v37 = b + c;
        }
    }
    int32_t v53 = v37 < 5;
    if (v53 == 0) {
        int32_t v55 = i32(v11 + 0x114);
        if (v55 == 0) {
            v53 = call(f_00321A90, 0x3247EC, self, 4, 4, 7, v11, 0);
        } else {
            v53 = call(f_00323550, 0x3247CC, self, 7, 4, v55);
        }
    }
    return ret(v53);
}
DECOMP_PORT(003246E8, 0)

// WaterCellDrawTopAny
static void decomp_00324808(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11 = i32(self + 0x134);
    if (v11 == 0) return tail(frame, f_003205D8, self, b, c);
    if (i32(v11 + 0x19C) != i32(self + 0x19C)) return tail(frame, f_00321328, self, b, c);
    int32_t v37 = b + c;
    if (b == 0) {
        int32_t v38 = i32(v11 + 0x110);
        if (v38 == 0) {
            call(f_00322828, 0x3248C4, self, 0, 4, 7, v11, 0);
            v37 = b + c;
        } else {
            call(f_00323E20, 0x3248A4, self, 0, 7, v38);
            v37 = b + c;
        }
    }
    int32_t v53 = v37 < 5;
    if (v53 == 0) {
        int32_t v55 = i32(v11 + 0x10C);
        if (v55 == 0) {
            v53 = call(f_00322828, 0x32490C, self, 4, 4, 7, v11, 0);
        } else {
            v53 = call(f_00323E20, 0x3248EC, self, 4, 7, v55);
        }
    }
    return ret(v53);
}
DECOMP_PORT(00324808, kDiffNoResult)

// WaterCellDrawAll
static void decomp_00324928(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v26;
    int32_t v52;
    int32_t v68;
    int32_t v85;
    int32_t v101;
    int32_t v115;
    int32_t v5 = self;
    for (;;) {
        int32_t v6 = i32(v5 + 0x110);
        if (v6 == 0) {
            call(f_0031F4A0, 0x324968, v5, 0, 0, 4, 4);
            int32_t v19 = i32(v5 + 0x10C);
            int32_t v20 = v5;
            if (v19 == 0) {
                call(f_00321A90, 0x3249A0, v20, 0, 4, 3, v5, 4);
                v26 = i32(v5 + 0x114);
            } else {
                call(f_00323550, 0x324980, v20, 3, 0, v19);
                v26 = i32(v5 + 0x114);
            }
            int32_t v35 = v5;
            if (v26 == 0) {
                call(f_00322828, 0x3249D8, v35, 0, 4, 3, v5, 4);
                v10 = i32(v5 + 0x10C);
            } else {
                call(f_00323E20, 0x3249B8, v35, 0, 3, v26);
                v10 = i32(v5 + 0x10C);
            }
        } else {
            call(f_00324928, 0x32494C, v6);
            v10 = i32(v5 + 0x10C);
        }
        if (v10 == 0) {
            call(f_0031F4A0, 0x324A08, v5, 4, 0, 4, 4);
            int32_t v61 = i32(v5 + 0x118);
            int32_t v62 = v5;
            if (v61 == 0) {
                call(f_00322828, 0x324A40, v62, 4, 4, 3, v5, 4);
                v68 = v5;
            } else {
                call(f_00323E20, 0x324A20, v62, 4, 3, v61);
                v68 = v5;
            }
            call(f_003246E8, 0x324A50, v68, 0, 4);
            v52 = i32(v5 + 0x114);
        } else {
            call(f_00324928, 0x3249EC, v10);
            v52 = i32(v5 + 0x114);
        }
        if (v52 == 0) {
            call(f_0031F4A0, 0x324A80, v5, 0, 4, 4, 4);
            int32_t v94 = i32(v5 + 0x118);
            int32_t v95 = v5;
            if (v94 == 0) {
                call(f_00321A90, 0x324AB8, v95, 4, 4, 3, v5, 4);
                v101 = v5;
            } else {
                call(f_00323550, 0x324A98, v95, 3, 4, v94);
                v101 = v5;
            }
            call(f_00324808, 0x324AC8, v101, 0, 4);
            v85 = i32(v5 + 0x118);
        } else {
            call(f_00324928, 0x324A64, v52);
            v85 = i32(v5 + 0x118);
        }
        v115 = v5;
        if (v85 == 0) {
            call(f_0031F4A0, 0x324AF0, v115, 4, 4, 4, 4);
            call(f_00324808, 0x324B00, v5, 4, 4);
            return tail(frame, f_003246E8, v5, 4, 4);
        }
        v5 = v85;
    }
}
DECOMP_PORT(00324928, 0)

// WaterCellDrawLines
static void decomp_00324B20(void) {
    Frame frame(0x1D0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r133;
    Num r135;
    Num r136;
    Num r137;
    Num r139;
    Num r140;
    Num r141;
    int32_t i;
    Num r144;
    Num r145;
    Num r147;
    Num r150;
    Num r151;
    int32_t v24;
    Num r157;
    Num r159;
    Num r160;
    uint64_t v33;
    uint64_t v34;
    uint64_t v35;
    Num r161;
    uint64_t v37;
    Num r162;
    Num r163;
    uint64_t v40;
    uint64_t v44;
    int32_t v45;
    int32_t v173;
    int32_t v48;
    Num r176;
    int32_t v53;
    int32_t v55;
    Num r185;
    int32_t v60;
    Num r62;
    int32_t j;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    Num r194;
    Num r77;
    Num r81;
    Num r87;
    int32_t v88;
    Num r92;
    Num r99;
    Num r100;
    Num r103;
    Num r104;
    int32_t v105;
    Num r108;
    i = 0;
    i32(frame.sp + 0xF8) = self + 0x184;
    i32(frame.sp + 0xFC) = self + 0x160;
    i32(frame.sp + 0x100) = self + 0x178;
    v24 = call(f_0034FC68, 0x324B84);
    i32(frame.sp + 0x104) = frame.sp + 0xD0;
    v33 = u64(v24 + 8);
    v34 = u64(v24 + 0x10);
    v35 = u64(v24 + 0x18);
    u64(frame.sp) = u64(v24);
    u64(frame.sp + 8) = v33;
    u64(frame.sp + 0x10) = v34;
    u64(frame.sp + 0x18) = v35;
    v37 = u64(v24 + 0x28);
    u64(frame.sp + 0x20) = u64(v24 + 0x20);
    u64(frame.sp + 0x28) = v37;
    v40 = u64(0x4232A0);
    u64(frame.sp + 0x30) = u64(0x423298);
    u64(frame.sp + 0x38) = v40;
    v44 = u64(0x4232B0);
    u64(frame.sp + 0x40) = u64(0x4232A8);
    u64(frame.sp + 0x48) = v44;
    v45 = frame.sp + b * 4;
    v48 = i32(v45 + 0x40);
    v53 = v48 * 0x10;
    i32(frame.sp + 0xF0) = i32(v45 + 0x30);
    i32(frame.sp + 0x60) = (int32_t)0xFFFF0000u;
    f32(frame.sp + 0x6C) = 1.0f;
    v55 = 0 - v48 + 4;
    f32(frame.sp + 0xAC) = 0.0f;
    i32(frame.sp + 0xC0) = (int32_t)0xFFFF0000u;
    i32(frame.sp + 0xA0) = (int32_t)0xFFFF0000u;
    i32(frame.sp + 0x80) = (int32_t)0xFFFF0000u;
    f32(frame.sp + 0xA8) = 0.0f;
    f32(frame.sp + 0x68) = 0.0f;
    f32(frame.sp + 0xC8) = 1.0f;
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x8C) = 1.0f;
    f32(frame.sp + 0xCC) = 0.0f;
L324CB8:
    for (;;) {
        v60 = i32(frame.sp + 0xF0);
        r62 = bits(v55);
        i32(frame.sp + 0xF4) = v48 + i;
        j = 0;
        v65 = v60 * 2;
        v66 = v60 - 4;
        v67 = v60;
        for (;;) {
            r77 = f32(self + 0x178);
            r81 = to_float(v66) * f32(self + 0x190) * 0.25f;
            r87 = to_float(bits_of(r62)) * f32(self + 0x194) * 0.25f;
            v88 = v65 + (v53 + i32(self + 0x100));
            r92 = f32(self + 0x184) + f32(self + 0x160) * r81;
            f32(frame.sp + 0x30) = r92;
            r99 = f32(i32(frame.sp + 0xF8) + 4) + f32(i32(frame.sp + 0xFC) + 4) * r81;
            f32(frame.sp + 0x34) = r99;
            r100 = f32(i32(frame.sp + 0xFC) + 8);
            r103 = f32(i32(frame.sp + 0xF8) + 8);
            f32(frame.sp + 0x30) = r92 + r77 * r87;
            r104 = r103 + r100 * r81;
            v105 = i32(frame.sp + 0x100);
            f32(frame.sp + 0x38) = r104;
            r108 = r99 + f32(v105 + 4) * r87;
            f32(frame.sp + 0x34) = r108;
            f32(frame.sp + 0x38) = r104 + f32(v105 + 8) * r87;
            f32(frame.sp + 0x34) = r108 + to_float(i16(v88)) * 6.103702e-06f;
            call(f_0031E5B8, 0x324DCC, self, frame.sp + 0xD0, v67, i32(frame.sp + 0xF4));
            call(f_0031E7E0, 0x324DDC, kKeep, frame.sp + 0x30, frame.sp + 0xD0);
            call(f_0031E5B8, 0x324DF0, self, i32(frame.sp + 0x104), v67, v48 + i);
            r133 = f32(frame.sp + 0xD4);
            r135 = f32(frame.sp + 0xD8);
            r136 = f32(frame.sp + 0x20);
            r137 = f32(frame.sp + 0x1C);
            r139 = r133 * r136 - r135 * r137;
            r140 = f32(frame.sp + 0xD0);
            r141 = f32(frame.sp + 0x18);
            r144 = r140 * r137 - r133 * r141;
            r145 = f32(frame.sp + 0x30);
            r147 = r135 * r141 - r140 * r136;
            r150 = f32(frame.sp + 0x34);
            r151 = f32(frame.sp + 0x38);
            r157 = r145 + r139 * 0.5f;
            r159 = r150 + r147 * 0.5f;
            f32(frame.sp + 0xE0) = r139;
            r160 = r151 + r144 * 0.5f;
            f32(frame.sp + 0xE4) = r147;
            r161 = r145 + r139 * -0.5f;
            f32(frame.sp + 0x70) = r157;
            r162 = r150 + r147 * -0.5f;
            f32(frame.sp + 0x74) = r159;
            r163 = r151 + r144 * -0.5f;
            f32(frame.sp + 0x78) = r160;
            f32(frame.sp + 0xE8) = r144;
            f32(frame.sp + 0xB0) = r157 + r140;
            f32(frame.sp + 0xB4) = r159 + r133;
            f32(frame.sp + 0xB8) = r160 + r135;
            f32(frame.sp + 0x90) = r161 + r140;
            f32(frame.sp + 0x94) = r162 + r133;
            f32(frame.sp + 0x98) = r163 + r135;
            f32(frame.sp + 0x50) = r161;
            f32(frame.sp + 0x54) = r162;
            f32(frame.sp + 0x58) = r163;
            v173 = call(f_00361708, 0x324ED0, i32(frame.sp + 0x60), 0, r161, r162, r163, Num(f32(frame.sp + 0x68)), Num(f32(frame.sp + 0x6C)));
            r176 = f32(frame.sp + 0x70);
            if (v173 != 0) break;
            v173 = call(f_00361708, 0x324EF4, i32(frame.sp + 0x80), 0, r176, Num(f32(frame.sp + 0x74)), Num(f32(frame.sp + 0x78)), Num(f32(frame.sp + 0x88)), Num(f32(frame.sp + 0x8C)));
            r185 = f32(frame.sp + 0x90);
            if (v173 != 0) break;
            v173 = call(f_00361708, 0x324F18, i32(frame.sp + 0xA0), 1, r185, Num(f32(frame.sp + 0x94)), Num(f32(frame.sp + 0x98)), Num(f32(frame.sp + 0xA8)), Num(f32(frame.sp + 0xAC)));
            r194 = f32(frame.sp + 0xB0);
            if (v173 != 0) break;
            v173 = call(f_00361708, 0x324F3C, i32(frame.sp + 0xC0), 1, r194, Num(f32(frame.sp + 0xB4)), Num(f32(frame.sp + 0xB8)), Num(f32(frame.sp + 0xC8)), Num(f32(frame.sp + 0xCC)));
            ++j;
            if (v173 != 0) break;
            v65 += 2;
            ++v66;
            ++v67;
            if (j >= 4) {
                ++i;
                v53 += 0x10;
                v173 = i < 4;
                --v55;
                if (v173 != 0) goto L324CB8;
                break;
            }
        }
        return ret(v173);
    }
}
DECOMP_PORT(00324B20, 0)

// WaterCellPrint
static void decomp_00324FB0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_00331E48, 0x324FEC, 0x4235A8 /* "%s: cell %x, parent %x, quadrant %d, depth %d..." */);
    call(f_00331E48, 0x324FF8, 0x4235E0 /* "CHILDREN:" */);
    int32_t v24 = i32(self + 0x10C);
    if (v24 != 0) call(f_00331E48, 0x32500C, 0x4235F0, 0, v24);
    int32_t v30 = i32(self + 0x110);
    if (v30 != 0) call(f_00331E48, 0x325024, 0x4235F0, 1, v30);
    int32_t v36 = i32(self + 0x114);
    if (v36 != 0) call(f_00331E48, 0x325038, 0x4235F0, 2, v36);
    int32_t v42 = i32(self + 0x118);
    if (v42 != 0) call(f_00331E48, 0x325050, 0x4235F0, 3, v42);
    call(f_00331E48, 0x32505C, 0x423600 /* "ADJACENT:" */);
    int32_t v53 = i32(self + 0x11C);
    if (v53 != 0) call(f_00331E48, 0x325080, 0x423610, 0, v53, i32(v53 + 0x198), i32(v53 + 0x19C), u16(self + 0x120), u16(self + 0x122));
    int32_t v63 = i32(self + 0x124);
    if (v63 != 0) call(f_00331E48, 0x3250A8, 0x423610, 1, v63, i32(v63 + 0x198), i32(v63 + 0x19C), u16(self + 0x128), u16(self + 0x12A));
    int32_t v74 = i32(self + 0x12C);
    if (v74 != 0) call(f_00331E48, 0x3250D0, 0x423610, 2, v74, i32(v74 + 0x198), i32(v74 + 0x19C), u16(self + 0x130), u16(self + 0x132));
    int32_t v85 = i32(self + 0x134);
    int32_t v86 = self + 0x18;
    if (v85 != 0) v86 = call(f_00331E48, 0x3250F8, 0x423610, 3, v85, i32(v85 + 0x198), i32(v85 + 0x19C), u16(v86 + 0x120), u16(v86 + 0x122));
    return ret(v86);
}
DECOMP_PORT(00324FB0, 0)

// WaterInit
static void decomp_00325110(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r43;
    Num r44;
    int32_t v45;
    int32_t v133;
    Num r138;
    int32_t v139;
    uint64_t v22 = u64(b + 8);
    uint64_t v23 = u64(b + 0x10);
    uint64_t v24 = u64(b + 0x18);
    u64(self) = u64(b);
    u64(self + 8) = v22;
    u64(self + 0x10) = v23;
    u64(self + 0x18) = v24;
    uint64_t v26 = u64(b + 0x28);
    u64(self + 0x20) = u64(b + 0x20);
    u64(self + 0x28) = v26;
    int32_t v29 = i32(0x3DC130);
    f32(self + 0x30) = x0;
    f32(self + 0x34) = x1;
    i32(self + 0x3C) = call(f_00355290, 0x3251C8, v29, 0);
    call(f_003A5FD0, 0x3251DC, self + 0x40, 0, 0x10);
    Num r39 = x1 + x1;
    i32(self + 0x54) = -1;
    int32_t v41 = r39 < x0;
    i32(self + 0x50) = 0;
    if (!v41) {
        Num r134 = x0 + x0;
        int32_t v135 = r134 < x1;
        if (!v135) {
            if (water::cells_in_use() == 0) {
                int32_t v234 = call(f_0012E870, 0x32561C, 0x24, 0x4231B0 /* "WaterCell::pool" */);
                water::cell_pool() = call(f_0012FCF0, 0x325630, v234, 0x4231B0 /* "WaterCell::pool" */, 0x20, 0x1BC);
            }
            int32_t v245 = call(f_0012FBE0, 0x32563C, water::cell_pool());
            int32_t v249 = water::cells_in_use();
            if (v245 != 0) water::cells_in_use() = v249 + 1;
            call(f_0031C460, 0x325664, v245, self, b, x0, x1);
        } else {
            int32_t k = 0;
            if (!v135) {
                r138 = f32(b + 0x24);
                v139 = b + 0x24;
            } else {
                r138 = f32(b + 0x24);
                v139 = b + 0x24;
                for (;;) {
                    ++k;
                    if (!(r134 * to_float(1 << (k & 0x1F)) < x1)) break;
                }
            }
            uint64_t v147 = u64(b + 8);
            uint64_t v148 = u64(b + 0x10);
            uint64_t v149 = u64(b + 0x18);
            u64(frame.sp) = u64(b);
            u64(frame.sp + 8) = v147;
            u64(frame.sp + 0x10) = v148;
            u64(frame.sp + 0x18) = v149;
            int32_t v151 = 0;
            i32(frame.sp + 0x20) = i32(b + 0x20);
            int32_t m = 0;
            Num r154 = f32(frame.sp + 0x18);
            int32_t v155 = 1 << (k & 0x1F);
            Num r158 = f32(frame.sp + 0x1C);
            Num r160 = f32(frame.sp + 0x20);
            Num r163 = r138 + r154 * x1;
            Num r164 = x1 / to_float(v155);
            f32(frame.sp + 0x24) = r163;
            Num r166 = f32(v139 + 4) + r158 * x1;
            Num r167 = -r164;
            f32(frame.sp + 0x28) = r166;
            Num r169 = f32(v139 + 8);
            f32(frame.sp + 0x24) = r163 + r154 * r167;
            f32(frame.sp + 0x28) = r166 + r158 * r167;
            f32(frame.sp + 0x2C) = r169 + r160 * x1 + r160 * r167;
            if (v155 > 0) {
                for (;;) {
                    if (water::cells_in_use() == 0) {
                        int32_t v183 = call(f_0012E870, 0x325544, 0x24, 0x4231B0 /* "WaterCell::pool" */);
                        water::cell_pool() = call(f_0012FCF0, 0x325558, v183, 0x4231B0 /* "WaterCell::pool" */, 0x20, 0x1BC);
                    }
                    int32_t v194 = call(f_0012FBE0, 0x325564, water::cell_pool());
                    int32_t v198 = water::cells_in_use();
                    if (v194 != 0) water::cells_in_use() = v198 + 1;
                    int32_t v204 = call(f_0031C460, 0x32558C, v194, self, frame.sp, x0, r164);
                    if (v151 != 0) call(f_0031D078, 0x3255A4, v204, v151, 1);
                    Num r214 = r167 + r167;
                    ++m;
                    v151 = v204;
                    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp + 0x18) * r214;
                    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 0x20) * r214;
                    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 0x1C) * r214;
                    if (m >= v155) {
                        v133 = self;
                        return ret(v133);
                    }
                }
            }
        }
    } else {
        int32_t i = 0;
        if (!v41) {
            r43 = -x0;
            r44 = f32(b + 0x24);
            v45 = b + 0x24;
        } else {
            r43 = -x0;
            r44 = f32(b + 0x24);
            v45 = b + 0x24;
            for (;;) {
                ++i;
                if (!(r39 * to_float(1 << (i & 0x1F)) < x0)) break;
            }
        }
        uint64_t v53 = u64(b + 8);
        uint64_t v54 = u64(b + 0x10);
        uint64_t v55 = u64(b + 0x18);
        u64(frame.sp) = u64(b);
        u64(frame.sp + 8) = v53;
        u64(frame.sp + 0x10) = v54;
        u64(frame.sp + 0x18) = v55;
        int32_t v57 = 0;
        i32(frame.sp + 0x20) = i32(b + 0x20);
        int32_t j = 0;
        Num r60 = f32(frame.sp);
        int32_t v61 = 1 << (i & 0x1F);
        Num r64 = f32(frame.sp + 4);
        Num r66 = f32(frame.sp + 8);
        Num r68 = x0 / to_float(v61);
        Num r69 = r44 + r60 * r43;
        f32(frame.sp + 0x24) = r69;
        Num r74 = f32(v45 + 4) + r64 * r43;
        f32(frame.sp + 0x28) = r74;
        Num r78 = f32(v45 + 8);
        f32(frame.sp + 0x24) = r69 + r60 * r68;
        f32(frame.sp + 0x28) = r74 + r64 * r68;
        f32(frame.sp + 0x2C) = r78 + r66 * r43 + r66 * r68;
        if (v61 > 0) {
            Num r81 = r68 + r68;
            for (;;) {
                if (water::cells_in_use() == 0) {
                    int32_t v89 = call(f_0012E870, 0x32533C, 0x24, 0x4231B0 /* "WaterCell::pool" */);
                    water::cell_pool() = call(f_0012FCF0, 0x325350, v89, 0x4231B0 /* "WaterCell::pool" */, 0x20, 0x1BC);
                }
                int32_t v100 = call(f_0012FBE0, 0x32535C, water::cell_pool());
                int32_t v104 = water::cells_in_use();
                if (v100 != 0) water::cells_in_use() = v104 + 1;
                int32_t v110 = call(f_0031C460, 0x325384, v100, self, frame.sp, r68, x1);
                if (v57 != 0) call(f_0031D078, 0x32539C, v110, v57, 2);
                ++j;
                v57 = v110;
                f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(frame.sp) * r81;
                f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(frame.sp + 4) * r81;
                f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(frame.sp + 8) * r81;
                if (j >= v61) {
                    v133 = self;
                    return ret(v133);
                }
            }
        }
    }
    v133 = self;
    return ret(v133);
}
DECOMP_PORT(00325110, 0)

// WaterFreeCells
static void decomp_003256A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self + 0x40) == 0) {
        i32(self + 0x50) = 0;
    } else {
        int32_t v10 = i32(self + 0x40);
        for (;;) {
            call(f_0031C6F0, 0x3256D0, v10, 3);
            if (i32(self + 0x40) == 0) {
                i32(self + 0x50) = 0;
                break;
            }
            v10 = i32(self + 0x40);
        }
    }
    call(f_00351320, 0x3256F0, i32(self + 0x3C));
    i32(self + 0x3C) = -1;
    if ((b & 1) == 0) return ret(-1);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(003256A0, kDiffNoResult)

// WaterMakeRipple
static void decomp_00325910(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    Num r54;
    int32_t v63;
    int32_t v8 = i32(self + 0x38);
    if (v8 != 0) {
        Num r10 = f32(self + 0x30);
        Num chance = call_f(f_0012F3C8, 0x325940, 0, Num(-r10), r10);
        Num r20 = f32(self + 0x34);
        Num r21 = f32(self + 4);
        Num r22 = f32(self + 8);
        f32(frame.sp) = f32(self + 0x24) + f32(self) * chance;
        f32(frame.sp + 4) = f32(self + 0x28) + r21 * chance;
        f32(frame.sp + 8) = f32(self + 0x2C) + r22 * chance;
        Num chance2 = call_f(f_0012F3C8, 0x325994, 0, Num(-r20), r20);
        f32(frame.sp) = f32(frame.sp) + f32(self + 0x18) * chance2;
        f32(frame.sp + 4) = f32(frame.sp + 4) + f32(self + 0x1C) * chance2;
        f32(frame.sp + 8) = f32(frame.sp + 8) + f32(self + 0x20) * chance2;
        call(f_0012F3C8, 0x3259EC, 0, Num(-1.0f), Num(1.0f));
        v8 = result();
        r54 = result_f();
        int32_t v55 = i32(self + 0x40);
        if (v55 != 0) {
            int32_t v58 = i16(0x406408);
            for (;;) {
                v8 = call(f_0031C7E8, 0x325A0C, v55, frame.sp, v58);
                v63 = v55;
                if (v8 != 0) {
                    v8 = call(f_0031CA30, 0x325A20, v63, frame.sp, r54);
                    break;
                }
                v55 = i32(v55 + 0x1B8);
                v58 = i16(0x406408);
                if (v55 == 0) break;
            }
        }
    }
    return ret(v8);
}
DECOMP_PORT(00325910, kDiffNoResult)

// WaterRemoveCell
static void decomp_00325A50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(b + 0x19C);
    int32_t v5 = self + v1 * 4 + 0x40;
    int32_t v6 = i32(v5);
    int32_t v7 = 0;
    if (v6 != 0) {
        for (;;) {
            if (v6 == b) {
                int32_t v9 = i32(b + 0x1B8);
                if (v7 == 0) {
                    i32(v5) = v9;
                } else {
                    i32(v7 + 0x1B8) = v9;
                }
                i32(v6 + 0x1B8) = 0;
                int32_t v10 = i32(v5);
                if (v10 != 0) return ret(v10);
                int32_t v11 = i32(self + 0x50);
                i32(self + 0x50) = v11 - 1;
                return ret(v11 - 1);
            }
            v7 = v6;
            v6 = i32(v6 + 0x1B8);
            if (v6 == 0) break;
        }
    }
    return tail(f_00331DF0, 0x4236D8 /* "water: couldn't find cell %x at depth %d" */, b, v1, v6, v7);
}
DECOMP_PORT(00325A50, 0)

// WaterStepDepths
static void decomp_00325AD0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v15;
    int32_t v17;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    int32_t v31;
    int32_t v33;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v39;
    int32_t v40;
    int32_t v48;
    int32_t v49;
    int32_t v55;
    int32_t v61;
    int32_t v67;
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v86;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v97;
    int32_t v100;
    int32_t v101;
    int32_t v102;
    int32_t v103;
    int32_t v104;
    int32_t v111;
    int32_t v118;
    int32_t v125;
    int32_t v133;
    int32_t v134;
    int32_t v135;
    i32(self + 0x54) = 0;
    v14 = i32(self + 0x50);
    v15 = v14 - 1;
    if (v14 > 0) {
        v17 = i32(self + 0x54);
        for (;;) {
            v20 = i32(self + v17 * 4 + 0x40);
            v21 = v17 * 4;
            if (v20 != 0) {
                v22 = v20;
                for (;;) {
                    v20 = i32(v20 + 0x1B8);
                    call(f_0031D458, 0x325B38, v22);
                    v22 = v20;
                    if (v20 == 0) {
                        v17 = i32(self + 0x54);
                        v21 = v17 * 4;
                        break;
                    }
                }
            }
            v27 = i32(self + v21 + 0x40);
            v28 = v17 * 4;
            if (v27 != 0) {
                v29 = i32(v27 + 0x1A0);
                for (;;) {
                    v31 = i32(v27 + 0x1B8);
                    if ((v29 & 8) == 0) {
                        v33 = 0;
                        v35 = v27 + 0x10C;
                        v36 = v27 + 0x1A4;
                        v37 = 0;
                        for (;;) {
                            v39 = i32(v35 + v37);
                            v40 = v36 + v37;
                            if (v39 != 0) {
                                v48 = v33 + 1;
                                if (f32(i32(v27 + 0x19C) * 4 + 0x42378C) < f32(v40)) {
                                    v49 = i32(v39 + 0x10C);
                                    if (v49 != 0) call(f_00326EC8, 0x325BD4, v49, 8, 1);
                                    v55 = i32(v39 + 0x110);
                                    if (v55 != 0) call(f_00326EC8, 0x325BEC, v55, 8, 1);
                                    v61 = i32(v39 + 0x114);
                                    if (v61 != 0) call(f_00326EC8, 0x325C00, v61, 8, 1);
                                    v67 = i32(v39 + 0x118);
                                    if (v67 != 0) call(f_00326EC8, 0x325C14, v67, 8, 1);
                                    i32(v39 + 0x1A0) = i32(v39 + 0x1A0) | 8;
                                    goto L325C28;
                                }
                            }
                            v48 = v33 + 1;
L325C28:
                            v33 = v48;
                            v37 = v33 * 4;
                            if ((uint32_t)v33 >= (uint32_t)4) break;
                        }
                    }
                    v27 = v31;
                    if (v27 == 0) {
                        v17 = i32(self + 0x54);
                        v28 = v17 * 4;
                        break;
                    }
                    v29 = i32(v27 + 0x1A0);
                }
            }
            v77 = i32(self + v28 + 0x40);
            v78 = v17 + 1;
            if (v77 != 0) {
                v79 = v77;
                for (;;) {
                    v77 = i32(v77 + 0x1B8);
                    call(f_0031D810, 0x325C68, v79);
                    v79 = v77;
                    if (v77 == 0) {
                        v78 = i32(self + 0x54) + 1;
                        break;
                    }
                }
            }
            v14 = i32(self + 0x50);
            i32(self + 0x54) = v78;
            if (v78 >= v14) {
                v15 = v14 - 1;
                break;
            }
            v17 = i32(self + 0x54);
        }
    }
    i32(self + 0x54) = v15;
    if (v15 > 0) {
        for (;;) {
            v86 = i32(self + 0x54);
            v89 = i32(self + v86 * 4 + 0x40);
            v90 = v86 - 1;
            if (v89 != 0) {
                v91 = v89;
                for (;;) {
                    v89 = i32(v89 + 0x1B8);
                    call(f_0031D9E8, 0x325CC8, v91);
                    v91 = v89;
                    if (v89 == 0) {
                        v90 = i32(self + 0x54) - 1;
                        break;
                    }
                }
            }
            i32(self + 0x54) = v90;
            if (v90 <= 0) {
                v14 = i32(self + 0x50);
                break;
            }
        }
    }
    i32(self + 0x54) = 0;
    if (v14 > 0) {
        v97 = i32(self + 0x54);
        for (;;) {
            v100 = i32(self + v97 * 4 + 0x40);
            v101 = v97 * 4;
            if (v100 != 0) {
                v102 = i32(v100 + 0x1B8);
                for (;;) {
                    v103 = i32(v100 + 0x10C);
                    v104 = v100 + 0x10C;
                    if (v103 != 0) {
                        if ((i32(v103 + 0x1A0) & 8) == 0) {
                            v111 = i32(v104 + 4);
                            goto L325D3C;
                        }
                        call(f_0031C6F0, 0x325D34, v103, 3);
                        i32(v100 + 0x10C) = 0;
                    }
                    v111 = i32(v104 + 4);
L325D3C:
                    if (v111 == 0) {
                        v118 = i32(v104 + 8);
                    } else if ((i32(v111 + 0x1A0) & 8) == 0) {
                        v118 = i32(v104 + 8);
                    } else {
                        call(f_0031C6F0, 0x325D5C, v111, 3);
                        i32(v104 + 4) = 0;
                        v118 = i32(v104 + 8);
                    }
                    if (v118 == 0) {
                        v125 = i32(v104 + 0xC);
                    } else if ((i32(v118 + 0x1A0) & 8) == 0) {
                        v125 = i32(v104 + 0xC);
                    } else {
                        call(f_0031C6F0, 0x325D84, v118, 3);
                        i32(v104 + 8) = 0;
                        v125 = i32(v104 + 0xC);
                    }
                    v100 = v102;
                    if (v125 != 0 && (i32(v125 + 0x1A0) & 8) != 0) {
                        call(f_0031C6F0, 0x325DAC, v125, 3);
                        i32(v104 + 0xC) = 0;
                        v100 = v102;
                    }
                    if (v100 == 0) {
                        v97 = i32(self + 0x54);
                        v101 = v97 * 4;
                        break;
                    }
                    v102 = i32(v100 + 0x1B8);
                }
            }
            v133 = i32(self + v101 + 0x40);
            v134 = v97 + 1;
            if (v133 != 0) {
                v135 = v133;
                for (;;) {
                    v133 = i32(v133 + 0x1B8);
                    call(f_0031D688, 0x325DE0, v135);
                    v135 = v133;
                    if (v133 == 0) {
                        v134 = i32(self + 0x54) + 1;
                        break;
                    }
                }
            }
            i32(self + 0x54) = v134;
            if (v134 >= i32(self + 0x50)) break;
            v97 = i32(self + 0x54);
        }
    }
    i32(self + 0x54) = -1;
    return ret(-1);
}
DECOMP_PORT(00325AD0, kDiffNoResult)

// WaterCreate
static void decomp_00326188(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v18 = call(f_0013D460, 0x3261B8) < 2;
    if (v18 != 0) {
        if (water::surface() != 0) call(f_00331DF0, 0x3261D8, 0x423708 /* "water: only one body of water is allowed per track" */);
        int32_t v27 = i32(self + 8);
        u64(frame.sp + 0x24) = u64(self);
        i32(frame.sp + 0x2C) = v27;
        int32_t v30 = i32(b + 8);
        u64(frame.sp) = u64(b);
        i32(frame.sp + 8) = v30;
        i32(frame.sp + 4) = 0;
        f32(frame.sp + 0x34) = 1.0f;
        i32(frame.sp + 0x30) = 0;
        i32(frame.sp + 0x38) = 0;
        u64(frame.sp + 0xC) = u64(frame.sp + 0x30);
        i32(frame.sp + 0x14) = i32(frame.sp + 0x38);
        int32_t v38 = i32(c + 8);
        u64(frame.sp + 0x18) = u64(c);
        i32(frame.sp + 0x20) = v38;
        i32(frame.sp + 0x1C) = 0;
        Num r39 = f32(frame.sp);
        Num r40 = f32(frame.sp + 4);
        Num r41 = f32(frame.sp + 8);
        Num r45 = f32(frame.sp + 0x18);
        Num r46 = f32(frame.sp + 0x20);
        Num r47 = rsqrt(1.0f, r39 * r39 + r40 * r40 + r41 * r41);
        Num r48 = f32(frame.sp + 0x1C);
        Num r53 = f32(b + 8);
        Num r54 = rsqrt(1.0f, r45 * r45 + r48 * r48 + r46 * r46);
        Num r55 = f32(c + 8);
        Num r56 = f32(b);
        Num r58 = f32(b + 4);
        Num r60 = f32(c);
        Num r64 = f32(c + 4);
        f32(frame.sp + 8) = r41 * r47;
        f32(frame.sp + 0x20) = r46 * r54;
        f32(frame.sp) = r39 * r47;
        f32(frame.sp + 4) = r40 * r47;
        f32(frame.sp + 0x18) = r45 * r54;
        int32_t v72 = call(f_0012E870, 0x3262FC, 0x58, 0x423740 /* "water root" */);
        v18 = call(f_00325110, 0x326310, v72, frame.sp, Num(sqrt(r56 * r56 + r58 * r58 + r53 * r53)), Num(sqrt(r60 * r60 + r64 * r64 + r55 * r55)));
        water::surface() = v18;
    }
    return ret(v18);
}
DECOMP_PORT_INSIDE(00326188, kDiffNoResult)

// WaterStaticInit
static void decomp_00326338(void) {
    Frame frame(0x10);
    call(f_00119290, 0x32634C, 0x4AEFB8);
    f32(0x4AEFB0) = 0.0f;
    f32(0x4AEFA8) = 0.0f;
    f32(0x4AEFAC) = 1.0f;
    return ret_f(0.0f, 0x4AEFA8);
}
DECOMP_PORT(00326338, kDiffFloatRet)

// WaterSourceUse
static void decomp_00326380(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = water::surface();
    if (v5 != 0) {
        int32_t v10 = 0;
        if (abs(f32(v5 + 0x24) - f32(self)) <= 1.1920929e-07f && abs(f32(v5 + 0x28) - f32(self + 4)) <= 1.1920929e-07f) {
            int32_t v32 = 0;
            if (abs(f32(v5 + 0x2C) - f32(self + 8)) <= 1.1920929e-07f) v32 = 1;
            v10 = v32;
        }
        v5 = water::surface();
        if (v10 == 0) {
            call(f_00331DF0, 0x326440, 0x423750 /* "water: someone tried to enable an invalid water source" */, v10);
            v5 = water::surface();
        }
        i32(v5 + 0x38) = b;
    }
    return ret(v5);
}
DECOMP_PORT(00326380, 0)

// WaterUnusedNothing1
static void decomp_00326460(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00326460, 0)

// WaterDestroy
static void decomp_00326468(void) {
    Frame frame(0x20);
    int32_t v8 = result();
    int32_t v5 = water::surface();
    if (v5 != 0) {
        v8 = call(f_003256A0, 0x32648C, v5, 3);
        water::surface() = 0;
    }
    return ret(v8);
}
DECOMP_PORT(00326468, kDiffNoResult)

// WaterNothing
static void decomp_003264A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(003264A0, kDiffNoResult)

// WaterForgetSource
static void decomp_003264A8(void) {
    water::surface() = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(003264A8, kDiffNoResult)

// WaterAddCell
static void decomp_003264B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(b + 0x19C);
    int32_t v5 = i32(self + 0x50);
    int32_t v6 = v1 * 4;
    int32_t v7 = self + v6 + 0x40;
    i32(b + 0x1B8) = i32(v7);
    i32(v7) = b;
    if (v1 == v5) {
        v6 = v1 + 1;
        i32(self + 0x50) = v6;
    }
    return ret(v6);
}
DECOMP_PORT(003264B8, kDiffNoResult)

// WaterPushAll
static void decomp_003264F0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v23;
    int32_t v13 = i32(self + 0x38);
    if (v13 != 0) {
        int32_t v16 = i32(self + 0x40);
        if (v16 != 0) {
            int32_t v18 = v16;
            for (;;) {
                v13 = call(f_0031C7E8, 0x32653C, v18, b, (int16_t)c);
                v23 = v16;
                if (v13 != 0) {
                    v13 = call(f_0031CA30, 0x326550, v23, b, x0);
                    break;
                }
                v16 = i32(v16 + 0x1B8);
                v18 = v16;
                if (v16 == 0) break;
            }
        }
    }
    return ret(v13);
}
DECOMP_PORT(003264F0, 0)

// WaterPushOne
static void decomp_00326580(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v20;
    int32_t v10 = i32(self + 0x40);
    if (v10 != 0) {
        int32_t v13 = v10;
        for (;;) {
            v20 = 1;
            if (call(f_0031C7E8, 0x3265BC, v13, b, (int16_t)c) != 0) return ret(v20);
            v10 = i32(v10 + 0x1B8);
            v13 = v10;
            if (v10 == 0) break;
        }
    }
    v20 = 0;
    return ret(v20);
}
DECOMP_PORT(00326580, 0)

// WaterSwapAll
static void decomp_003265F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v24;
    int32_t v33;
    int32_t v6 = i32(self + 0x38);
    if (v6 != 0) {
        int32_t v8 = i32(self + 0x40);
        if (v8 != 0) {
            int32_t v10 = i32(v8 + 0x10C);
            for (;;) {
                int32_t v11 = v8 + 0x10C;
                if (v10 == 0) {
                    call(f_00324B20, 0x326644, v8, 0);
                    v15 = i32(v11 + 4);
                } else {
                    call(f_003271F0, 0x326630, v10);
                    v15 = i32(v11 + 4);
                }
                if (v15 == 0) {
                    call(f_00324B20, 0x326668, v8, 1);
                    v24 = i32(v11 + 8);
                } else {
                    call(f_003271F0, 0x326658, v15);
                    v24 = i32(v11 + 8);
                }
                if (v24 == 0) {
                    call(f_00324B20, 0x32668C, v8, 2);
                    v33 = i32(v11 + 0xC);
                } else {
                    call(f_003271F0, 0x32667C, v24);
                    v33 = i32(v11 + 0xC);
                }
                if (v33 == 0) {
                    v6 = call(f_00324B20, 0x3266B0, v8, 3);
                    v8 = i32(v8 + 0x1B8);
                } else {
                    v6 = call(f_003271F0, 0x3266A0, v33);
                    v8 = i32(v8 + 0x1B8);
                }
                if (v8 == 0) break;
                v10 = i32(v8 + 0x10C);
            }
        }
    }
    return ret(v6);
}
DECOMP_PORT(003265F0, 0)

// WaterStep
static void decomp_003266D0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x38);
    if (v8 != 0) {
        call(f_00325AD0, 0x3266FC, self);
        v8 = i32(self + 0x50);
        int32_t v13 = v8 - 1;
        if (v13 >= 0) {
            v8 = v13 * 4;
            for (;;) {
                int32_t v16 = i32(self + v8 + 0x40);
                int32_t v17 = v13 - 1;
                if (v16 == 0) {
                    v13 = v17;
                } else {
                    for (;;) {
                        call(f_0031C7E0, 0x326728, v16);
                        v16 = i32(v16 + 0x1B8);
                        v13 = v17;
                        if (v16 == 0) break;
                    }
                }
                v8 = v13 * 4;
                if (v13 < 0) break;
            }
        }
    }
    return ret(v8);
}
DECOMP_PORT(003266D0, 0)

// WaterSwitch
static void decomp_00326760(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x38) = b;
    return;
}
DECOMP_PORT(00326760, 0)

// WaterSamePlace
static void decomp_00326768(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = 0;
    Num r8 = abs(f32(self + 0x24) - f32(b));
    if (r8 <= 1.1920929e-07f) {
        r8 = abs(f32(self + 0x28) - f32(b + 4));
        if (r8 <= 1.1920929e-07f) {
            r8 = abs(f32(self + 0x2C) - f32(b + 8));
            v2 = 0;
            if (r8 <= 1.1920929e-07f) v2 = 1;
        }
    }
    return ret_f(r8, v2);
}
DECOMP_PORT(00326768, kDiffFloatRet)

// WaterCellHeightBelow
static void decomp_003267F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x134);
    if (v1 == 0) return ret(i16(b * 2 + i32(self + 0x100) + 0x70));
    if (i32(v1 + 0x19C) != i32(self + 0x19C)) return ret(i16(i32(v1 + 0x100) + u16(self + 0x13A) * 0x10 + (u16(self + 0x138) + ((b + (int32_t)((uint32_t)b >> 0x1F)) >> 1)) * 2));
    return ret(i16(i32(v1 + 0x100) + u16(self + 0x13A) * 0x10 + (u16(self + 0x138) + b) * 2));
}
DECOMP_PORT(003267F8, 0)

// WaterCellHeightAbove
static void decomp_00326888(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x124);
    if (v1 == 0) return ret(i16(b * 2 + i32(self + 0x100)));
    if (i32(v1 + 0x19C) != i32(self + 0x19C)) return ret(i16(i32(v1 + 0x100) + u16(self + 0x12A) * 0x10 + (u16(self + 0x128) + ((b + (int32_t)((uint32_t)b >> 0x1F)) >> 1)) * 2));
    return ret(i16(i32(v1 + 0x100) + u16(self + 0x12A) * 0x10 + (u16(self + 0x128) + b) * 2));
}
DECOMP_PORT(00326888, 0)

// WaterCellHeightLeft
static void decomp_00326918(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x11C);
    if (v1 == 0) return ret(i16(b * 0x10 + i32(self + 0x100) + 0xE));
    if (i32(v1 + 0x19C) != i32(self + 0x19C)) return ret(i16(i32(v1 + 0x100) + (u16(self + 0x122) + ((b + (int32_t)((uint32_t)b >> 0x1F)) >> 1)) * 0x10 + u16(self + 0x120) * 2));
    return ret(i16(i32(v1 + 0x100) + (u16(self + 0x122) + b) * 0x10 + u16(self + 0x120) * 2));
}
DECOMP_PORT(00326918, 0)

// WaterCellHeightRight
static void decomp_003269A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x12C);
    if (v1 == 0) return ret(i16(b * 0x10 + i32(self + 0x100)));
    if (i32(v1 + 0x19C) != i32(self + 0x19C)) return ret(i16(i32(v1 + 0x100) + (u16(self + 0x132) + ((b + (int32_t)((uint32_t)b >> 0x1F)) >> 1)) * 0x10 + u16(self + 0x130) * 2));
    return ret(i16(i32(v1 + 0x100) + (u16(self + 0x132) + b) * 0x10 + u16(self + 0x130) * 2));
}
DECOMP_PORT(003269A8, 0)

// WaterCellPointAt
static void decomp_00326A38(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v26 = i32(self + 0x100);
    Num r27 = to_float(c - 4) * f32(self + 0x190) * 0.25f;
    Num r40 = f32(self + 0x184) + f32(self + 0x160) * r27;
    f32(b) = r40;
    Num r44 = f32(self + 0x188) + f32(self + 0x164) * r27;
    f32(b + 4) = r44;
    Num r48 = f32(self + 0x18C) + f32(self + 0x168) * r27;
    f32(b + 8) = r48;
    Num r52 = to_float(4 - d) * f32(self + 0x194) * 0.25f;
    f32(b) = r40 + f32(self + 0x178) * r52;
    Num r57 = r44 + f32(self + 0x17C) * r52;
    f32(b + 4) = r57;
    f32(b + 8) = r48 + f32(self + 0x180) * r52;
    f32(b + 4) = r57 + to_float(i16(c * 2 + (d * 0x10 + v26))) * 6.103702e-06f;
    call(f_0031E5B8, 0x326B58, self, frame.sp, c, d);
    return ret(call(f_0031E7E0, 0x326B68, kKeep, b, frame.sp));
}
DECOMP_PORT(00326A38, 0)

// WaterCellPointAtDepth
static void decomp_00326B80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v15 = 4 - d;
    Num r19 = to_float(c - 4) * f32(self + 0x190) * 0.25f;
    Num r21 = f32(self + 0x184) + f32(self + 0x160) * r19;
    f32(b) = r21;
    Num r26 = f32(self + 0x188) + f32(self + 0x164) * r19;
    f32(b + 4) = r26;
    Num r30 = f32(self + 0x18C) + f32(self + 0x168) * r19;
    f32(b + 8) = r30;
    Num r34 = to_float(v15) * f32(self + 0x194) * 0.25f;
    f32(b) = r21 + f32(self + 0x178) * r34;
    f32(b + 4) = r26 + f32(self + 0x17C) * r34;
    f32(b + 8) = r30 + f32(self + 0x180) * r34;
    return ret(v15);
}
DECOMP_PORT(00326B80, kDiffNoResult)

// WaterCellReadyToStep
static void decomp_00326C40(void) {
    Frame frame(0x30);
    int32_t v10 = result();
    const int32_t self = arg(0);
    int32_t v19;
    int32_t v7;
    int32_t v24;
    int32_t v14;
    v7 = i32(self + 0x10C);
    if (v7 != 0) {
        v10 = i32(v7 + 0x1A0) & 8;
        if (v10 == 0) {
            v14 = i32(self + 0x110);
            goto L326C84;
        }
        v10 = call(f_0031C6F0, 0x326C78, v7, 3);
        i32(self + 0x10C) = 0;
    }
    v14 = i32(self + 0x110);
L326C84:
    if (v14 == 0) {
        v19 = i32(self + 0x114);
    } else {
        v10 = i32(v14 + 0x1A0) & 8;
        if (v10 == 0) {
            v19 = i32(self + 0x114);
        } else {
            v10 = call(f_0031C6F0, 0x326CA4, v14, 3);
            i32(self + 0x110) = 0;
            v19 = i32(self + 0x114);
        }
    }
    if (v19 == 0) {
        v24 = i32(self + 0x118);
    } else {
        v10 = i32(v19 + 0x1A0) & 8;
        if (v10 == 0) {
            v24 = i32(self + 0x118);
        } else {
            v10 = call(f_0031C6F0, 0x326CCC, v19, 3);
            i32(self + 0x114) = 0;
            v24 = i32(self + 0x118);
        }
    }
    if (v24 != 0) {
        v10 = i32(v24 + 0x1A0) & 8;
        if (v10 != 0) {
            v10 = call(f_0031C6F0, 0x326CF4, v24, 3);
            i32(self + 0x118) = 0;
        }
    }
    return ret(v10);
}
DECOMP_PORT(00326C40, 0)

// WaterCellSwapChildren
static void decomp_00326D10(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v15;
    int32_t v19;
    int32_t v21;
    int32_t v22;
    int32_t v30;
    int32_t v31;
    int32_t v37;
    int32_t v43;
    int32_t v49;
    v12 = i32(self + 0x1A0) & 8;
    if (v12 == 0) {
        v15 = 0;
        v19 = 0;
        for (;;) {
            v21 = i32(self + v19 + 0x10C);
            v22 = self + v19 + 0x1A4;
            if (v21 != 0) {
                v30 = v15 + 1;
                if (f32(i32(self + 0x19C) * 4 + 0x42378C) < f32(v22)) {
                    v31 = i32(v21 + 0x10C);
                    if (v31 != 0) call(f_00326EC8, 0x326DAC, v31, 8, 1);
                    v37 = i32(v21 + 0x110);
                    if (v37 != 0) call(f_00326EC8, 0x326DC4, v37, 8, 1);
                    v43 = i32(v21 + 0x114);
                    if (v43 != 0) call(f_00326EC8, 0x326DD8, v43, 8, 1);
                    v49 = i32(v21 + 0x118);
                    if (v49 != 0) call(f_00326EC8, 0x326DEC, v49, 8, 1);
                    i32(v21 + 0x1A0) = i32(v21 + 0x1A0) | 8;
                    goto L326E00;
                }
            }
            v30 = v15 + 1;
L326E00:
            v15 = v30;
            v12 = (uint32_t)v15 < (uint32_t)4;
            v19 = v15 * 4;
            if (v12 == 0) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00326D10, 0)

// WaterCellSetFlags
static void decomp_00326E38(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15;
    if (c != 0) {
        int32_t v10 = i32(self + 0x10C);
        if (v10 == 0) {
            v15 = i32(self + 0x110);
        } else {
            call(f_00326E38, 0x326E68, v10, b, 1);
            v15 = i32(self + 0x110);
        }
        if (v15 != 0) call(f_00326E38, 0x326E80, v15, b, 1);
        int32_t v21 = i32(self + 0x114);
        if (v21 != 0) call(f_00326E38, 0x326E94, v21, b, 1);
        int32_t v27 = i32(self + 0x118);
        if (v27 != 0) call(f_00326E38, 0x326EA8, v27, b, 1);
    }
    int32_t v35 = i32(self + 0x1A0) ^ b;
    i32(self + 0x1A0) = v35;
    return ret(v35);
}
DECOMP_PORT(00326E38, kDiffNoResult)

// WaterCellClearFlags
static void decomp_00326EC8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15;
    if (c != 0) {
        int32_t v10 = i32(self + 0x10C);
        if (v10 == 0) {
            v15 = i32(self + 0x110);
        } else {
            call(f_00326EC8, 0x326EF8, v10, b, 1);
            v15 = i32(self + 0x110);
        }
        if (v15 != 0) call(f_00326EC8, 0x326F10, v15, b, 1);
        int32_t v21 = i32(self + 0x114);
        if (v21 != 0) call(f_00326EC8, 0x326F24, v21, b, 1);
        int32_t v27 = i32(self + 0x118);
        if (v27 != 0) call(f_00326EC8, 0x326F38, v27, b, 1);
    }
    int32_t v35 = i32(self + 0x1A0) | b;
    i32(self + 0x1A0) = v35;
    return ret(v35);
}
DECOMP_PORT(00326EC8, kDiffNoResult)

// WaterCellHasFlags
static void decomp_00326F58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret((~i32(self + 0x1A0) & b) == 0);
}
DECOMP_PORT(00326F58, 0)

// WaterCellAddDependent
static void decomp_00326F70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x15C);
    i32(self + 0x15C) = v1 + 1;
    i32(self + v1 * 4 + 0x13C) = b;
    return ret(v1 + 1);
}
DECOMP_PORT(00326F70, 0)

// WaterCellEdgeSigns
static void decomp_00326F90(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    uint64_t v5 = u64(0x4232C0);
    u64(frame.sp) = u64(0x4232B8);
    u64(frame.sp + 8) = v5;
    uint64_t v9 = u64(0x4232D0);
    u64(frame.sp + 0x10) = u64(0x4232C8);
    u64(frame.sp + 0x18) = v9;
    int32_t v12 = frame.sp + c * 4;
    Num r24 = f32(v12 + 0x10);
    Num r25 = f32(v12) * f32(self + 0x190) * 0.5f;
    Num r27 = f32(self + 0x184) + f32(self + 0x160) * r25;
    f32(b) = r27;
    Num r32 = f32(self + 0x188) + f32(self + 0x164) * r25;
    f32(b + 4) = r32;
    Num r36 = f32(self + 0x18C) + f32(self + 0x168) * r25;
    f32(b + 8) = r36;
    Num r40 = r24 * f32(self + 0x194) * 0.5f;
    f32(b) = r27 + f32(self + 0x178) * r40;
    f32(b + 4) = r32 + f32(self + 0x17C) * r40;
    f32(b + 8) = r36 + f32(self + 0x180) * r40;
    return ret(v12);
}
DECOMP_PORT(00326F90, kDiffNoResult)

// WaterQuadrantOf
static void decomp_00327098(void) {
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (b >= 4) return ret(c < 4 ? 0 : 3);
    return ret(3 < c ? 2 : 1);
}
DECOMP_PORT(00327098, 0)

// WaterCellSideAcross
static void decomp_003270C8(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    uint64_t v5 = u64(0x4232A0);
    u64(frame.sp) = u64(0x423298);
    u64(frame.sp + 8) = v5;
    uint64_t v9 = u64(0x4232B0);
    u64(frame.sp + 0x10) = u64(0x4232A8);
    u64(frame.sp + 0x18) = v9;
    int32_t v12 = frame.sp + b * 4;
    int32_t v15 = i32(v12 + 0x10);
    i32(c) = i32(v12);
    i32(d) = v15;
    return ret(v12);
}
DECOMP_PORT(003270C8, 0)

// WaterCellIsOnSide
static void decomp_00327140(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x198);
    int32_t v2 = 0;
    if (v1 == 0 && (uint32_t)(b - 2) < (uint32_t)2) {
        v2 = 1;
    } else {
        if (v1 != 1 || (b != 0 && b != 3)) {
            if (v1 == 2 && (uint32_t)b < (uint32_t)2) {
                v2 = 1;
                return ret(v2);
            }
            if (v1 != 3 || (uint32_t)(b - 1) >= (uint32_t)2) return ret(v2);
        }
        v2 = 1;
    }
    return ret(v2);
}
DECOMP_PORT(00327140, 0)

// WaterSideOpposite
static void decomp_003271B0(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    uint64_t v5 = u64(0x423290);
    u64(frame.sp) = u64(0x423288);
    u64(frame.sp + 8) = v5;
    return ret(i32(frame.sp + b * 4));
}
DECOMP_PORT(003271B0, 0)

// WaterCellDrawLinesAll
static void decomp_003271F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v21;
    int32_t v30;
    int32_t v36;
    int32_t v7 = i32(self + 0x10C);
    if (v7 == 0) {
        call(f_00324B20, 0x32722C, self, 0);
        v12 = i32(self + 0x110);
    } else {
        call(f_003271F0, 0x327218, v7);
        v12 = i32(self + 0x110);
    }
    if (v12 == 0) {
        call(f_00324B20, 0x327250, self, 1);
        v21 = i32(self + 0x114);
    } else {
        call(f_003271F0, 0x327240, v12);
        v21 = i32(self + 0x114);
    }
    if (v21 == 0) {
        call(f_00324B20, 0x327274, self, 2);
        v30 = i32(self + 0x118);
    } else {
        call(f_003271F0, 0x327264, v21);
        v30 = i32(self + 0x118);
    }
    if (v30 == 0) {
        v36 = call(f_00324B20, 0x327298, self, 3);
    } else {
        v36 = call(f_003271F0, 0x327288, v30);
    }
    return ret(v36);
}
DECOMP_PORT(003271F0, 0)

// WaterCellNeedsSplit
static void decomp_003272B0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v15;
    if (!(f32(self + 0x1A4) < f32(0x423788))) {
        if (!(f32(self + 0x1A8) < f32(0x42378C)) && !(f32(self + 0x1AC) < f32(0x423790)) && !(f32(self + 0x1B0) < f32(0x423794))) {
            int32_t v30 = 0;
            v15 = 0;
            for (;;) {
                call(f_00326B80, 0x327388, self, frame.sp, v15 != 0 ? 8 : 0, (v30 & 2) != 0 ? 8 : 0);
                call(f_0031E7E0, 0x327398, kKeep, frame.sp, 0x4AEFA8);
                v15 = call(f_00361708, 0x3273BC, i32(frame.sp + 0x10), v30 >= 2, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                int32_t v57 = v30 + 1;
                if (v15 != 0) break;
                call(f_00326B80, 0x3273E8, self, frame.sp, (v57 & 1) != 0 ? 8 : 0, (v57 & 2) != 0 ? 8 : 0);
                call(f_0031E7E0, 0x3273F8, kKeep, frame.sp, 0x4AEFA8);
                v15 = call(f_00361708, 0x32741C, i32(frame.sp + 0x10), v57 >= 2, Num(f32(frame.sp)), Num(f32(frame.sp + 4)), Num(f32(frame.sp + 8)), Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)));
                v30 += 2;
                if (v15 != 0) break;
                v15 = v30 & 1;
                if (v30 >= 4) break;
            }
        } else {
            v15 = call(f_00324928, 0x327350, self);
        }
    } else {
        v15 = call(f_00324928, 0x3272F4, self);
    }
    return ret(v15);
}
DECOMP_PORT(003272B0, 0)

// WaterCellPoolEnd
static void decomp_00327450(void) {
    Frame frame(0x20);
    int32_t v2 = 0x3E0000;
    int32_t v6 = water::cell_pool();
    water::cells_in_use() = 0;
    if (v6 != 0) v2 = call_at(i32(i32(v6 + 0x20) + 8), 0x327480, v6, 3);
    water::cell_pool() = 0;
    return ret(v2);
}
DECOMP_PORT(00327450, 0)

// WaterCellDelete
static void decomp_00327498(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0012FBC0, 0x3274B4, water::cell_pool(), self);
    int32_t v13 = water::cells_in_use() - 1;
    water::cells_in_use() = v13;
    if (v13 == 0) {
        int32_t v14 = water::cell_pool();
        if (v14 == 0) {
            water::cell_pool() = 0;
        } else {
            v13 = call_at(i32(i32(v14 + 0x20) + 8), 0x3274E4, v14, 3);
            water::cell_pool() = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00327498, 0)

// WaterCellNew2
static void decomp_003274F8(void) {
    Frame frame(0x40);
    if (water::cells_in_use() == 0) {
        int32_t v13 = call(f_0012E870, 0x327530, 0x24, 0x4231B0 /* "WaterCell::pool" */);
        water::cell_pool() = call(f_0012FCF0, 0x327544, v13, 0x4231B0 /* "WaterCell::pool" */, 0x20, 0x1BC);
    }
    int32_t v24 = call(f_0012FBE0, 0x327558, water::cell_pool());
    int32_t v28 = water::cells_in_use();
    if (v24 != 0) water::cells_in_use() = v28 + 1;
    return ret(v24);
}
DECOMP_PORT(003274F8, 0)
