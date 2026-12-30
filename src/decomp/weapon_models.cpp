// The chicken a car carries and throws.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0012E870(void), f_002110D8(void), f_00213578(void), f_0021C658(void), f_00227F38(void), f_00331DF0(void), f_0034CB98(void), f_0034CE78(void);
void f_00119290(void), f_00132548(void), f_00213E88(void), f_00213F28(void), f_00213FE0(void), f_00227CA0(void), f_00227E30(void);
void f_002EE9E8(void), f_0034B968(void), f_0034BF78(void), f_0034FC68(void);
}

using namespace decomp_lang;

static void decomp_00227A90(void) {
    Frame frame(0x20);
    int32_t v0 = 0x3C0000;
    i32(0x3D209C) = 0;
    if (i32(0x3C39D4) != 0) {
        i32(0x3D2098) = 0;
    } else {
        v0 = call(f_00132548, 0x227ABC, i32(0x3D2098));
        i32(0x3D2098) = 0;
    }
    return ret(v0);
}
DECOMP_PORT(00227A90, kDiffNoResult)

static void decomp_00227AE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v14
    return ret_f(-((f32(b) * f32(self) + f32(b + 8) * f32(self + 4) + f32(b + 0xC)) / f32(b + 4)));
}
DECOMP_PORT(00227AE0, kDiffFloatRet)

static void decomp_00227B18(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v14 = visual_car(self * 4 + 0x3D1C90);
    i32(frame.sp) = 0x42414C4C;
    i32(frame.sp + 4) = 0x40;
    f32(frame.sp + 8) = 3000.0f;
    f32(frame.sp + 0x14) = 5000.0f;
    f32(frame.sp + 0x20) = 18.0f;
    f32(frame.sp + 0x24) = 2500.0f;
    f32(frame.sp + 0x28) = 0.9f;
    f32(frame.sp + 0x2C) = 0.8f;
    f32(frame.sp + 0xC) = 5000.0f;
    f32(frame.sp + 0x10) = 5000.0f;
    i32(frame.sp + 0x18) = self;
    i32(frame.sp + 0x30) = 0;
    if (v14 != 0) {
        int32_t v39 = call(f_0021C658, 0x227BD0, v14);
        call(f_0034CB98, 0x227BDC, v39, frame.sp + 0x40);
        i32(frame.sp + 0x34) = 0;
        f32(frame.sp + 0x38) = f32(frame.sp + 0x4C) * 0.6f;
        f32(frame.sp + 0x3C) = f32(frame.sp + 0x54) + 0.65f;
    } else {
        call(f_00331DF0, 0x227C2C, 0x4089F8 /* "weapon: could not get ball offset" */, v14);
    }
    int32_t v60 = call(f_0012E870, 0x227C3C, 0x54, 0x408A20 /* "ball" */);
    call(f_00227F38, 0x227C54, v60, frame.sp);
    i32(v60) = 0x408A48;
    i32(v60 + 0x3C) = call(f_0034CE78, 0x227C68, 0x408A28 /* "sphere.mod" */);
    i32(v60 + 0x40) = 0;
    i32(v60 + 0x44) = 0;
    call(f_00213578, 0x227C80, v60, frame.sp);
    return ret(call(f_002110D8, 0x227C88, v60));
}
DECOMP_PORT(00227B18, 0)

static void decomp_00227CA0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v17 = visual_car(self * 4 + 0x3D1C90);
    i32(frame.sp) = 0x42414C4C;
    i32(frame.sp + 4) = 0x40;
    f32(frame.sp + 8) = 25.0f;
    f32(frame.sp + 0xC) = 22.0f;
    f32(frame.sp + 0x10) = 14.25f;
    f32(frame.sp + 0x14) = 11.25f;
    f32(frame.sp + 0x20) = 23.5f;
    f32(frame.sp + 0x24) = 20.0f;
    f32(frame.sp + 0x28) = 0.9f;
    i32(frame.sp + 0x30) = 1;
    i32(frame.sp + 0x18) = self;
    f32(frame.sp + 0x2C) = 0.65f;
    if (v17 != 0) {
        int32_t v43 = call(f_0021C658, 0x227D68, v17);
        call(f_0034CB98, 0x227D74, v43, frame.sp + 0x40);
        i32(frame.sp + 0x34) = 0;
        f32(frame.sp + 0x38) = f32(frame.sp + 0x4C) * 0.6f;
        f32(frame.sp + 0x3C) = f32(frame.sp + 0x54) + 0.65f;
    } else {
        call(f_00331DF0, 0x227DB4, 0x4089F8 /* "weapon: could not get ball offset" */, 0x42414C4C, v17);
    }
    int32_t v62 = call(f_0012E870, 0x227DC8, 0x54, 0x408A20 /* "ball" */);
    call(f_00227F38, 0x227DE0, v62, frame.sp);
    i32(v62) = 0x408A48;
    int32_t v76 = call(f_0034CE78, 0x227DF4, 0x408A38 /* "boomchik.mod" */);
    i32(v62 + 0x40) = 1;
    i32(v62 + 0x3C) = v76;
    i32(v62 + 0x44) = 0;
    call(f_00213578, 0x227E0C, v62, frame.sp);
    return ret(call(f_002110D8, 0x227E14, v62));
}
DECOMP_PORT(00227CA0, kDiffNoResult)

static void decomp_00227E30(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = 0xA8C40;
    i32(self) = 0x408A80;
    int32_t v5 = 0;
    for (;;) {
        if (i32(v3) == self) i32(v3) = 0;
        if (i32(v3 + 4) == self) i32(v3 + 4) = 0;
        if (i32(v3 + 8) == self) i32(v3 + 8) = 0;
        if (i32(v3 + 0xC) == self) i32(v3 + 0xC) = 0;
        if (i32(v3 + 0x10) == self) i32(v3 + 0x10) = 0;
        if (i32(v3 + 0x14) == self) i32(v3 + 0x14) = 0;
        if (i32(v3 + 0x18) == self) i32(v3 + 0x18) = 0;
        if (i32(v3 + 0x1C) == self) i32(v3 + 0x1C) = 0;
        if (i32(v3 + 0x20) == self) i32(v3 + 0x20) = 0;
        if (i32(v3 + 0x24) == self) i32(v3 + 0x24) = 0;
        v5 += 0xA;
        v3 += 0x28;
        if ((uint32_t)v5 >= (uint32_t)0x82) {
            i32(0x3D20F8) = i32(0x3D20F8) - 1;
            return tail(f_00213FE0, self, b);
        }
    }
}
DECOMP_PORT(00227E30, 0)

// ChickenWeaponCreateForCar
static void decomp_00227EE8(void) {
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    return tail(f_00227CA0, self, kKeep, c);
}
DECOMP_PORT(00227EE8, kDiffNoResult)

static void decomp_00227EF0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x227F04, 0x4964F0);
    Num r10 = f32(0x3F0FF4);
    i32(0x4964E8) = (int32_t)0xFFFF0000u;
    f32(0x4964E0) = r10;
    f32(0x4964E4) = r10;
    return ret_f(r10, 0x490000);
}
DECOMP_PORT(00227EF0, kDiffFloatRet)

static void decomp_00227F38(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00213F28, 0x227F54, self);
    int32_t v12 = i32(b + 0x18);
    int32_t v18 = i32(0x3D20F8);
    i32(self) = 0x408A80;
    i32(v12 * 4 + 0xA8C40) = self;
    i32(0x3D20F8) = v18 + 1;
    return ret(self);
}
DECOMP_PORT(00227F38, kDiffNoResult)

static void decomp_00227FA0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = visual_car(b * 4 + 0x3D1C90);
    int32_t v12 = 0;
    if (v11 != 0) {
        int32_t v13 = call(f_0021C658, 0x227FD4, v11);
        call(f_0034CB98, 0x227FE0, v13, frame.sp);
        Num r21 = f32(frame.sp + 0xC);
        v12 = 1;
        Num r22 = f32(frame.sp + 0x14);
        i32(self) = 0;
        f32(self + 4) = r21 * 0.6f;
        f32(self + 8) = r22 + 0.65f;
    }
    return ret(v12);
}
DECOMP_PORT(00227FA0, 0)

static void decomp_00228030(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00213E88, 0x22804C, self, b);
    int32_t v13 = i32(b + 0x34);
    if (i32(self + 0x44) != v13) {
        u64(self + 0x48) = u64(self + 0x28);
        i32(self + 0x50) = i32(self + 0x30);
        v13 = i32(b + 0x34);
        i32(self + 0x44) = v13;
    }
    return ret(v13);
}
DECOMP_PORT(00228030, 0)

static void decomp_00228090(void) {
    const int32_t self = arg(0);
    return tail(f_0034BF78, i32(self + 0x3C), self + 4);
}
DECOMP_PORT(00228090, 0)

static void decomp_002280A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    uint64_t v6 = i32(self + 0x44);
    if (v6 != 0) {
        v6 = self + 0x28;
        if (i32(self + 0x40) != 0) {
            Num r13 = f32(v6 + 4);
            Num r16 = f32(v6 + 8);
            f32(frame.sp) = f32(self + 0x28) - f32(self + 0x48);
            f32(frame.sp + 4) = r13 - f32(self + 0x4C);
            f32(frame.sp + 8) = r16 - f32(self + 0x50);
            call(f_002EE9E8, 0x228108, v6, frame.sp);
            v6 = u64(self + 0x28);
            u64(self + 0x48) = v6;
            i32(self + 0x50) = i32(self + 0x30);
        }
    }
    return ret(v6);
}
DECOMP_PORT(002280A0, 0)

static void decomp_00228130(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x408A48;
    call(f_0034B968, 0x22815C, i32(self + 0x3C));
    return tail(frame, f_00227E30, self, b);
}
DECOMP_PORT(00228130, 0)

static void decomp_00228178(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + 0xA8C40));
}
DECOMP_PORT(00228178, 0)

static void decomp_00228190(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00228190, 0)

static void decomp_00228198(void) {
    return ret(0);
}
DECOMP_PORT(00228198, 0)

static void decomp_002281A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0034FC68, 0x2281B4);
    Num r15 = f32(self + 0x28) - f32(v6 + 0x24);
    f32(frame.sp) = r15;
    Num r18 = f32(self + 0x2C) - f32(v6 + 0x28);
    f32(frame.sp + 4) = r18;
    Num r22 = f32(self + 0x30) - f32(v6 + 0x2C);
    f32(frame.sp + 8) = r22;
    return ret_f(r15 * f32(v6 + 0x18) + r18 * f32(v6 + 0x1C) + r22 * f32(v6 + 0x20), v6);
}
DECOMP_PORT(002281A0, kDiffFloatRet)

static void decomp_00228218(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00228218, 0)

static void decomp_00228220(void) {
    return ret(0);
}
DECOMP_PORT(00228220, 0)

static void decomp_00228228(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00228228, 0)

static void decomp_00228230(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00228230, 0)
