// What a player's own car may weigh and do.
// Memory it takes, bytes: "custom_car_info" 16.
// State: 0x3D81F4, 0x4A8BF8, 0x4A8BFC, 0x4A8ED0, 0x4A8F0C, 0x4A8C00, 0x4A8F10, 0x4A8F14.
// Called by: menu_cars, paint_shop, menu_players, cheats, car_viewer, credits, menu_extras, career_run.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012A550(void), f_0012A608(void), f_0012DC30(void), f_0012E870(void), f_0023CE80(void), f_0023CF70(void);
void f_0023CF80(void), f_002934F0(void), f_002979A8(void), f_002DA480(void), f_00331DF0(void), f_003492A8(void), f_0034A098(void);
void f_003670C8(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// CustomCarFirstOfLeague
static void decomp_002DA480(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    if (self == 1) {
        v10 = 0x12C;
    } else {
        if (self >= 2) {
            if (self == 2) {
                v10 = 0xC8;
                return ret(v10 + 0x37);
            }
            if (self == 3) {
                v10 = 0x64;
                return ret(v10 + 0x37);
            }
        } else if (self == 0) {
            v10 = 0x190;
            return ret(v10 + 0x37);
        }
        call(f_00331DF0, 0x2DA4E8, 0x41C8B8 /* "CustomCar: min: unrecognized league %d" */, self);
        v10 = -1;
    }
    return ret(v10 + 0x37);
}
DECOMP_PORT(002DA480, 0)

// CustomCarLastOfLeague
static void decomp_002DA500(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    if (self == 1) {
        v10 = 0x18F;
    } else {
        if (self >= 2) {
            if (self == 2) {
                v10 = 0x12B;
                return ret(v10);
            }
            if (self == 3) {
                v10 = 0xC7;
                return ret(v10);
            }
        } else if (self == 0) {
            v10 = 0x1F3;
            return ret(v10);
        }
        call(f_00331DF0, 0x2DA568, 0x41C8E0 /* "CustomCar: max: unrecognized league %d" */, self);
        v10 = -1;
    }
    return ret(v10);
}
DECOMP_PORT(002DA500, 0)

// CustomCarFirstOfLeagueAgain
static void decomp_002DA578(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    if (self == 1) {
        v10 = 0x12C;
    } else {
        if (self >= 2) {
            if (self == 2) {
                v10 = 0xC8;
                return ret(v10);
            }
            if (self == 3) {
                v10 = 0x64;
                return ret(v10);
            }
        } else if (self == 0) {
            v10 = 0x190;
            return ret(v10);
        }
        call(f_00331DF0, 0x2DA5E0, 0x41C8B8 /* "CustomCar: min: unrecognized league %d" */, self);
        v10 = -1;
    }
    return ret(v10);
}
DECOMP_PORT(002DA578, 0)

// CustomCarIsAvailable
static void decomp_002DA5F0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v20;
    int32_t v21;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    v12 = call(f_002DA480, 0x2DA61C, i32(0x4A8BFC));
    v16 = i32(0x4A8BF8);
    if (self != v12) {
        v18 = 0;
        if (v16 > 0) {
            v20 = 0x4A8C00;
            v21 = v16 & 3;
            if (v16 > 0) {
                if (v21 == 0) {
                    v27 = i32(v20);
                    goto L2DA6AC;
                }
                if (v21 < 2) {
                    v26 = i32(v20);
                    goto L2DA690;
                }
                if (v21 < 3) {
                    v25 = i32(v20);
                } else {
                    v20 = 0x4A8C04;
                    if (self == i32(0x4A8C00)) goto L2DA62C;
                    v18 = 1;
                    v25 = i32(v20);
                }
                v20 += 4;
                if (self == v25) goto L2DA62C;
                ++v18;
            }
            v26 = i32(v20);
L2DA690:
            ++v18;
            if (self == v26) goto L2DA62C;
            v20 += 4;
            if (v18 >= v16) goto L2DA6E4;
L2DA6A8:
            for (;;) {
                v27 = i32(v20);
                break;
            }
L2DA6AC:
            v17 = 0;
            if (self == v27) return ret(v17);
            v17 = 0;
            if (self == i32(v20 + 4)) return ret(v17);
            v17 = 0;
            if (self == i32(v20 + 8)) return ret(v17);
            v18 += 4;
            if (self != i32(v20 + 0xC)) {
                v20 += 0x10;
                if (v18 < v16) goto L2DA6A8;
                goto L2DA6E4;
            }
L2DA62C:
            v17 = 0;
            return ret(v17);
        }
L2DA6E4:
        v17 = 1;
    } else {
        v17 = 1;
    }
    return ret(v17);
}
DECOMP_PORT(002DA5F0, 0)

// CustomCarListClear
static void decomp_002DA700(void) {
    i32(0x4A8BFC) = -1;
    i32(0x4A8ED0) = 0;
    i32(0x4A8BF8) = 0;
    return ret(-1);
}
DECOMP_PORT(002DA700, kDiffNoResult)

// CustomCarListFill
static void decomp_002DA720(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t i = 0;
    i32(0x4A8BF8) = 0;
    i32(0x4A8BFC) = self;
    for (;;) {
        if (i >= call(f_0012A550, 0x2DA784)) {
            i32(0x4A8ED0) = 1;
            return ret(1);
        }
        int32_t v23 = call(f_0012A608, 0x2DA758, i);
        int32_t v28 = i * 4;
        ++i;
        i32(v28 + 0x4A8C00) = i32(v23 + 4);
        i32(0x4A8BF8) = i32(0x4A8BF8) + 1;
    }
}
DECOMP_PORT(002DA720, kDiffNoResult)

// CustomCarSet
static void decomp_002DA7B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(i32(0x3D81F4) + self * 4) = b;
    return ret(0x3E0000);
}
DECOMP_PORT(002DA7B0, kDiffNoResult)

// CustomCarGet
static void decomp_002DA7C8(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(0x3D81F4) + self * 4));
}
DECOMP_PORT(002DA7C8, 0)

// CustomCarsEnd
static void decomp_002DA7E0(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_0012DC30, 0x2DA7F8, i32(0x3D81F4));
    i32(0x3D81F4) = 0;
    return ret(v6);
}
DECOMP_PORT(002DA7E0, kDiffNoResult)

// CustomCarsBegin
static void decomp_002DA810(void) {
    Frame frame(0x30);
    int32_t v9 = call(f_0012E870, 0x2DA834, 0x10, 0x41C8A8 /* "custom_car_info" */);
    i32(0x3D81F4) = v9;
    call(f_003A5FD0, 0x2DA84C, v9, 0, 0x10);
    int32_t v20 = call(f_002DA480, 0x2DA854, 0);
    i32(i32(0x3D81F4)) = v20;
    int32_t v25 = call(f_002DA480, 0x2DA864, 1);
    i32(i32(0x3D81F4) + 4) = v25;
    int32_t v30 = call(f_002DA480, 0x2DA874, 2);
    i32(i32(0x3D81F4) + 8) = v30;
    int32_t v35 = call(f_002DA480, 0x2DA884, 3);
    i32(i32(0x3D81F4) + 0xC) = v35;
    i32(0x4A8ED0) = 0;
    return ret(v35);
}
DECOMP_PORT(002DA810, kDiffNoResult)

// CustomCarsStaticInit
static void decomp_002DA8A8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2DA8BC, 0x4A8ED8));
}
DECOMP_PORT(002DA8A8, 0)

// CustomCarNothing
static void decomp_002DA8C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DA8C8, 0)

// MoviePlayFromMenu
static void decomp_002DA8D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = call(f_0023CF70, 0x2DA8E8);
    if (v7 != 0) call(f_0023CF80, 0x2DA8FC);
    int32_t v15 = call(f_003670C8, 0x2DA904, self);
    if (v7 != 0) call(f_0023CE80, 0x2DA914);
    return ret(v15);
}
DECOMP_PORT(002DA8D0, 0)

// MoviePlayByKind
static void decomp_002DA930(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v22;
    int32_t v24;
    int32_t v12 = i32(c);
    int32_t v13 = (uint32_t)v12 < (uint32_t)8;
    if (v13 != 0) {
        v13 = 0x41E010;
        if (v12 == 0) {
            int32_t v78 = i32(c + 4);
            int32_t v80 = i32(0x4A8F0C);
            i32(frame.sp) = 1;
            v13 = call(f_002934F0, 0x2DA9B8, v80, self, b, 0, 0, 0, v78, 2);
        } else {
            if (v12 == 3) {
                v22 = i32(c + 4);
                v24 = i32(0x4A8F0C);
            } else {
                if (v12 == 4) {
                    int32_t v39 = i32(c + 4);
                    if (v39 == 0) return ret(v13);
                    f32(frame.sp + 0x10) = 0.0f;
                    f32(frame.sp + 0x14) = 0.0f;
                    int32_t v44 = call(f_0034A098, 0x2DAA38, v39);
                    call(f_002979A8, 0x2DAA58, frame.sp + 0x10, frame.sp + 0x14, self - (((int32_t)((uint32_t)v44 >> 0x1F) + v44) >> 1), b);
                    v13 = call(f_003492A8, 0x2DAA70, v39, 0, Num(f32(frame.sp + 0x10)), Num(f32(frame.sp + 0x14)), Num(0.0f));
                    return ret(v13);
                }
                if (v12 == 5) {
                    int32_t v26 = i32(c + 4);
                    int32_t v28 = i32(0x4A8F10);
                    i32(frame.sp) = 1;
                    v13 = call(f_002934F0, 0x2DAAB0, v28, self, b, 0, 0, 0, v26, 0);
                    return ret(v13);
                }
                if (v12 != 6) return ret(v13);
                v22 = i32(c + 4);
                v24 = i32(0x4A8F14);
            }
            i32(frame.sp) = 1;
            v13 = call(f_002934F0, 0x2DAA0C, v24, self, b, 0, 0, 0, v22, 0);
        }
    }
    return ret(v13);
}
DECOMP_PORT(002DA930, kDiffNoResult)
