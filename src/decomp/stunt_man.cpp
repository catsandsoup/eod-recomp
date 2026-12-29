// Stunt Man, cut from the menus and restored.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011B8C8(void), f_0011B960(void), f_0011C490(void), f_0011D6A0(void), f_0011DC30(void), f_0011DC50(void);
void f_0011DC70(void), f_0011DC90(void), f_0011E860(void), f_0011E880(void), f_0011E960(void), f_00125388(void), f_0012DC30(void);
void f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012F3C8(void), f_00151408(void), f_00151700(void), f_00151768(void);
void f_00151878(void), f_00151BA0(void), f_0015BCD0(void), f_0015BD78(void), f_0015BD88(void), f_0015BE98(void), f_0015C008(void);
void f_0015C6A8(void), f_0015C6D0(void), f_00176798(void), f_00179A08(void), f_001D8F58(void), f_001DA9C8(void), f_002112E8(void);
void f_00211D88(void), f_00331DF0(void), f_00331E48(void), f_003A3CC8(void), f_003A5FD0(void), f_003A6130(void), f_003A7068(void);
void f_003A70E0(void);
}

using namespace decomp_lang;

static void decomp_0015BBE8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x15BBFC, 0x446F48);
    Num r10 = f32(0x3F0FF4);
    i32(0x446F44) = (int32_t)0xFFFF0000u;
    f32(0x446F3C) = r10;
    i32(0x446F38) = 0x7F000000;
    f32(0x446F40) = r10;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(0015BBE8, kDiffFloatRet)

static void decomp_0015BC38(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v22 = call(f_0012E870, 0x15BC7C, 0xBC, 0x3F6028 /* "InstantArenaFaker" */);
    i32(v22 + 4) = self;
    f32(v22 + 8) = x0;
    f32(v22 + 0xC) = x1;
    f32(v22 + 0x10) = x2;
    i32(v22 + 0x14) = b;
    i32(v22) = 0x3F6040;
    call(f_0015BD78, 0x15BCA8, v22);
    return ret(v22);
}
DECOMP_PORT(0015BC38, 0)

static void decomp_0015BCD0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v22 = call(f_0012E870, 0x15BD14, 0xDC, 0x3F6018 /* "ArenaFaker" */);
    i32(v22 + 0xA4) = self;
    i32(v22 + 0xA8) = b;
    f32(v22 + 0xAC) = x0;
    f32(v22 + 0xB0) = x1;
    f32(v22 + 0xB4) = x2;
    i32(v22) = 0x3F6088;
    i32(v22 + 0xD0) = 0;
    i32(v22 + 0xCC) = 0;
    i32(v22 + 0xD4) = 0;
    call(f_0015BE98, 0x15BD4C, v22);
    return ret(v22);
}
DECOMP_PORT(0015BCD0, 0)

static void decomp_0015BD78(void) {
    const int32_t self = arg(0);
    i32(self + 0x18) = 0;
    return tail(f_0015BD88, self);
}
DECOMP_PORT(0015BD78, 0)

static void decomp_0015BD88(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v53;
    int32_t i = 0;
    call(f_00331E48, 0x15BDC8, 0x3F5FE0 /* "InstantArenaFaker: new times" */);
    if (i32(self + 4) <= 0) {
        v53 = i32(self + 4);
    } else {
        int32_t v24 = i * 8;
        for (;;) {
            Num r25 = f32(self + 8);
            int32_t v26 = self + v24 + 0x1C;
            Num r27 = f32(self + 0xC);
            i32(v26) = i;
            Num chance = call_f(f_0012F3C8, 0x15BE00, 4, r25, r27);
            ++i;
            int32_t v34 = i32(self + 0x14);
            int32_t v36 = i32(v26);
            f32(self + v24 + 0x20) = chance;
            uint64_t v41 = call_wide(f_003A3CC8, 0x15BE28, chance);
            call(f_00331E48, 0x15BE3C, 0x3F6000 /* "  car %d%c : %.3f" */, i32(v26), v36 == v34 ? 0x2A : 0x20, v41);
            v24 = i * 8;
            if (i >= i32(self + 4)) {
                v53 = i32(self + 4);
                break;
            }
        }
    }
    return tail(frame, f_003A6130, self + 0x1C, v53, 8, 0x15BEB8);
}
DECOMP_PORT(0015BD88, 0)

static void decomp_0015BE98(void) {
    const int32_t self = arg(0);
    i32(self + 0xB8) = 0;
    i32(self + 0xBC) = 0;
    i32(self + 0xC4) = 0;
    i32(self + 0xC0) = 0;
    i32(self + 0xC8) = 0;
    i32(self + 0xD8) = 0;
    return tail(f_0015C008, self);
}
DECOMP_PORT(0015BE98, 0)

static void decomp_0015BEB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r1 = f32(self + 4);
    Num r3 = f32(b + 4);
    int32_t v5 = -1;
    if (!(r1 < r3)) {
        v5 = 0;
        if (r3 < r1) v5 = 1;
    }
    return ret_f(r3, v5);
}
DECOMP_PORT(0015BEB8, kDiffFloatRet)

static void decomp_0015BEF0(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    i16(frame.sp) = b;
    return ret(0);
}
DECOMP_PORT(0015BEF0, 0)

static void decomp_0015BF08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 8 + 0x1C) == i32(self + 0x14));
}
DECOMP_PORT(0015BF08, 0)

static void decomp_0015BF28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v5
    return ret_f(f32(self + b * 8 + 0x20));
}
DECOMP_PORT(0015BF28, kDiffFloatRet)

static void decomp_0015BF38(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0xC));
}
DECOMP_PORT(0015BF38, kDiffFloatRet)

static void decomp_0015BF40(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 8));
}
DECOMP_PORT(0015BF40, kDiffFloatRet)

static void decomp_0015BF48(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(0015BF48, 0)

static void decomp_0015BF50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015BF50, 0)

static void decomp_0015BF58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015BF58, 0)

static void decomp_0015BF60(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v5;
    int32_t v13;
    int32_t v2 = i32(self + 4);
    i32(self + 0x18) = 1;
    int32_t i = 0;
    if (v2 <= 0) {
        v5 = self + 0x1C;
        v13 = i32(self + 4);
    } else {
        int32_t v4 = i32(self + 0x14);
        v5 = self + 0x1C;
        int32_t v7 = i * 8;
        for (;;) {
            ++i;
            if (i32(v5 + v7) == v4) f32(self + v7 + 0x20) = x0;
            v7 = i * 8;
            if (i >= v2) {
                v13 = i32(self + 4);
                break;
            }
        }
    }
    return tail(f_003A6130, v5, v13, 8, 0x15BEB8, v5, kKeep, v2);
}
DECOMP_PORT(0015BF60, 0)

static void decomp_0015BFD0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x18));
}
DECOMP_PORT(0015BFD0, 0)

static void decomp_0015BFD8(void) {
    return ret(1);
}
DECOMP_PORT(0015BFD8, 0)

static void decomp_0015BFE0(void) {
    return ret(1);
}
DECOMP_PORT(0015BFE0, 0)

static void decomp_0015BFE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015BFE8, 0)

static void decomp_0015BFF0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F6040;
    return tail(f_0015C6A8, self, b);
}
DECOMP_PORT(0015BFF0, 0)

static void decomp_0015C008(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v28;
    int32_t i = 0;
    if (i32(self + 0xA4) <= 0) {
        v13 = self + 4;
        v28 = i32(self + 0xA4);
    } else {
        v13 = self + 4;
        for (;;) {
            int32_t v16 = i * 8;
            i32(v13 + v16) = i;
            Num chance = call_f(f_0012F3C8, 0x15C068, 4, Num(0.0f), Num(100.0f));
            ++i;
            int32_t v27 = i < i32(self + 0xA4);
            f32(self + v16 + 8) = chance;
            if (v27 == 0) {
                v28 = i32(self + 0xA4);
                break;
            }
        }
    }
    call(f_003A6130, 0x15C0A4, v13, v28, 8, 0x15BEB8);
    int32_t v35 = i32(self + 0xA4);
    int32_t j = 0;
    if (v35 > 0) {
        for (;;) {
            Num chance2 = call_f(f_0012F3C8, 0x15C0C8, 4, Num(f32(self + 0xAC)), Num(f32(self + 0xB0)));
            v35 = self + j * 8 + 8;
            ++j;
            int32_t v46 = j < i32(self + 0xA4);
            f32(v35) = chance2;
            if (v46 == 0) break;
        }
    }
    return ret(v35);
}
DECOMP_PORT(0015C008, 0)

static void decomp_0015C108(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = b & 0xFFFF;
    int32_t v13 = 0;
    if (call(f_0015C6D0, 0x15C124, self) != 0) {
        call(f_0011D6A0, 0x15C134, v8);
        v13 = 0;
        if (v8 == 0x58) {
            v13 = 1;
            i32(self + 0xD4) = 1;
        }
    }
    return ret(v13);
}
DECOMP_PORT(0015C108, 0)

static void decomp_0015C160(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v5
    return ret_f(f32(self + b * 8 + 8));
}
DECOMP_PORT(0015C160, kDiffFloatRet)

static void decomp_0015C170(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(b == i32(self + 0xA8));
}
DECOMP_PORT(0015C170, 0)

static void decomp_0015C180(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0xB0));
}
DECOMP_PORT(0015C180, kDiffFloatRet)

static void decomp_0015C188(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0xAC));
}
DECOMP_PORT(0015C188, kDiffFloatRet)

static void decomp_0015C190(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xA4) - 1);
}
DECOMP_PORT(0015C190, 0)

static void decomp_0015C1A0(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    int32_t v9 = 0;
    Num r24 = call_f(f_0011DC90, 0x15C1F4, 0);
    Num r31 = call_f(f_0011DC50, 0x15C208, 0);
    Num r32 = r24;
    Num r41 = r31 + 30.0f;
    Num r47 = r41 + 200.0f;
    call(f_0011B8C8, 0x15C24C, -1, 9, 0x3F5FA0 /* "Pos." */, Num(1.0f), r31, r32);
    call(f_0011B8C8, 0x15C270, -1, 9, 0x3F5FA8 /* "Name" */, Num(1.0f), r41, r32);
    call(f_0011B8C8, 0x15C294, -1, 9, 0x3F5FB0 /* "Time" */, Num(1.0f), r47, r32);
    int32_t v88 = i32(self + 0xA4);
    if (v88 > 0) {
        int32_t v92 = v9 * 8;
        for (;;) {
            int32_t v95 = self + v92 + 4;
            r32 -= 20.0f;
            int32_t v105 = i32(v95) != i32(self + 0xA8) ? -1 : -12225;
            int32_t v106 = v9 + 1;
            call(f_0011B8C8, 0x15C30C, v105, 9, 0x3F5FB8, v106, Num(1.0f), r31, r32);
            call(f_0011B8C8, 0x15C32C, v105, 9, 0x3F5FC0 /* "Car %d" */, i32(v95), Num(1.0f), r41, r32);
            int32_t v138 = self + v92;
            if (v9 >= i32(self + 0xD0)) {
                int32_t v162 = u8(0x3F5FDC);
                i32(frame.sp) = i32(0x3F5FD8);
                i8(frame.sp + 4) = v162;
            } else {
                Num r140 = f32(v138 + 8);
                if (!(r140 <= f32(self + 0xB4))) {
                    call(f_003A7068, 0x15C384, frame.sp, 0x3F5FD0 /* "Failed" */, r140);
                } else {
                    uint64_t v144 = call_wide(f_003A3CC8, 0x15C35C, r140);
                    call(f_003A7068, 0x15C36C, frame.sp, 0x3F5FC8 /* "%2.2f" */, v144);
                }
            }
            call(f_0011B8C8, 0x15C3C4, v105, 9, frame.sp, Num(1.0f), r47, r32);
            v9 = v106;
            v88 = v9 < i32(self + 0xA4);
            v92 = v9 * 8;
            if (v88 == 0) break;
        }
    }
    return ret(v88);
}
DECOMP_PORT(0015C1A0, 0)

static void decomp_0015C420(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v33;
    int32_t v8;
    Num r10;
    int32_t v44;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v49;
    int32_t v22;
    int32_t v23;
    int32_t v51;
    int32_t v25;
    v8 = 0x3D0000;
    if (i32(self + 0xC0) != 0) {
        v16 = to_int(f32(v8 - 0x2534) - f32(self + 0xC8));
        if (i32(self + 0xC4) == 0) {
            v8 = i32(self + 0xB8);
            if (v8 != 0) {
                i32(self + 0xD4) = 0;
                return ret(v8);
            }
            v17 = i32(self + 0xA4);
            v18 = -1;
            v19 = 0;
            v20 = 0;
            if (v17 <= 0) {
                v23 = self + 4;
            } else {
                v22 = i32(self + 0xA8);
                v23 = self + 4;
                v25 = v19 * 8;
                for (;;) {
                    if (i32(v23 + v25) != v22) {
                        ++v19;
                    } else {
                        v18 = v19;
                        if (v18 < v16) {
                            v20 = 1;
                        } else {
                            if (i32(self + 0xD8) == 0) {
                                ++v19;
                                goto L15C4DC;
                            }
                            v20 = 1;
                        }
                        ++v19;
                    }
L15C4DC:
                    if (v19 >= v17) break;
                    v25 = v19 * 8;
                    if (v20 != 0) break;
                }
            }
            if (v20 == 0) {
                v33 = i32(self + 0xD8);
                if (v33 != 0) {
                    i32(self + 0xD0) = v18;
                } else {
                    if (i32(self + 0xD4) == 0) {
                        if (v33 == 0) {
                            v18 = v18 >= v16 ? v16 : v18;
                            i32(self + 0xD0) = v18;
                            goto L15C558;
                        }
                    } else {
                        i32(self + 0xD8) = 1;
                    }
                    i32(self + 0xD0) = v18;
                }
            } else {
                i32(self + 0xCC) = v18;
                i32(self + 0xD0) = v18;
                if (i32(self + 0xD4) != 0) {
                    i32(self + 0xD8) = 0;
                    i32(self + 0xB8) = 1;
                }
            }
L15C558:
            v8 = call(f_003A6130, 0x15C568, v23, i32(self + 0xD0), 8, 0x15BEB8, kKeep, v18, v16, v17);
            i32(self + 0xD4) = 0;
            return ret(v8);
        }
        v8 = i32(self + 0xBC);
        if (v8 != 0) {
            i32(self + 0xD4) = 0;
            return ret(v8);
        }
        v44 = i32(self + 0xD8);
        if (v44 != 0) {
            v49 = i32(self + 0xA4);
        } else {
            if (i32(self + 0xD4) == 0) {
                if (v44 == 0) {
                    v49 = i32(self + 0xA4);
                    v51 = i32(self + 0xCC) + v16;
                    goto L15C5B4;
                }
            } else {
                i32(self + 0xD8) = 1;
            }
            v49 = i32(self + 0xA4);
        }
        v51 = v49;
L15C5B4:
        i32(self + 0xD0) = v51;
        if (v51 >= v49) {
            i32(self + 0xD0) = v49;
            i32(self + 0xBC) = i32(self + 0xD4);
        }
        v8 = call(f_003A6130, 0x15C5E4, self + 4, i32(self + 0xD0), 8, 0x15BEB8, kKeep, kKeep, v16);
    } else {
        r10 = f32(v8 - 0x2534);
        i32(self + 0xC0) = 1;
        f32(self + 0xC8) = r10;
    }
    i32(self + 0xD4) = 0;
    return ret(v8);
}
DECOMP_PORT(0015C420, 0)

static void decomp_0015C5F8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v0 = 0x3D0000;
    Num r2 = f32(kRaceClock);
    int32_t i = 0;
    int32_t v5 = i32(self + 0xA4);
    i32(self + 0xC4) = 1;
    f32(self + 0xC8) = r2;
    if (v5 > 0) {
        int32_t v6 = i32(self + 0xA8);
        int32_t v8 = i * 8;
        for (;;) {
            ++i;
            if (i32(self + v8 + 4) == v6) f32(self + v8 + 8) = x0;
            v0 = i < v5;
            v8 = i * 8;
            if (v0 == 0) break;
        }
    }
    return ret_f(r2, v0);
}
DECOMP_PORT(0015C5F8, kDiffFloatRet)

static void decomp_0015C658(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC4));
}
DECOMP_PORT(0015C658, 0)

static void decomp_0015C660(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xBC));
}
DECOMP_PORT(0015C660, 0)

static void decomp_0015C668(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xB8));
}
DECOMP_PORT(0015C668, 0)

static void decomp_0015C670(void) {
    const int32_t self = arg(0);
    i32(self + 0xD8) = 0;
    i32(self + 0xC0) = 1;
    i32(self + 0xB8) = 1;
    i32(self + 0xBC) = 0;
    i32(self + 0xC4) = 0;
    return ret(1);
}
DECOMP_PORT(0015C670, 0)

static void decomp_0015C690(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F6088;
    return tail(f_0015C6A8, self, b);
}
DECOMP_PORT(0015C690, 0)

static void decomp_0015C6A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F60D0;
    if ((b & 1) == 0) return ret(0x3F60D0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0015C6A8, 0)

static void decomp_0015C6D0(void) {
    const int32_t self = arg(0);
    int32_t v2 = 0;
    if (i32(self + 0xC0) != 0 && i32(self + 0xB8) == 0) {
        v2 = 1;
    } else if (i32(self + 0xC4) != 0 && i32(self + 0xBC) == 0) v2 = 1;
    return ret(v2);
}
DECOMP_PORT(0015C6D0, 0)

static void decomp_0015C708(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    int32_t v230;
    i32(frame.sp + 0x40) = self;
    int32_t v19 = call(f_0012E870, 0x15C754, 0x910, 0x3F62B8 /* "Stuntman" */);
    i32(frame.sp + 0x44) = v19 + 0x30;
    i32(frame.sp + 0x48) = v19 + 0x34;
    i32(frame.sp + 0x50) = v19 + 0x3C;
    i32(frame.sp + 0x4C) = v19 + 0x38;
    i32(v19) = 0x3F62F0;
    int32_t v31 = 0x18;
    for (;;) {
        v31 -= 0x19;
        if (v31 == -1) {
            int32_t v37 = call(f_00125388, 0x15C7C4, i32(setup_fix(i32(frame.sp + 0x40) + 0x9D0)));
            int32_t v40 = i32(v37 + 0x20);
            Num r49 = call_f_at(i32(i32(v40) + 0x24), 0x15C7E0, v40, 0x3F6158 /* "time_limit" */);
            Num r59 = call_f_at(i32(i32(v40) + 0x24), 0x15C7FC, v40, 0x3F6168 /* "ai_awesome_time" */);
            Num r70 = call_f_at(i32(i32(v40) + 0x28), 0x15C81C, v40, 0x3F6178 /* "ai_terrible_time" */, r49);
            int32_t v76 = call(f_0015BCD0, 0x15C834, 0xC, 6, r59, r70, r49);
            int32_t v83 = i32(v40);
            i32(v19 + 0x908) = v76;
            int32_t v86 = i32(v83 + 0x30);
            f32(v19 + 0x40) = bits(to_int(r49 * 59.94f));
            int32_t v91 = call_at(v86, 0x15C86C, v40, 0x3F6190 /* "scored_game" */, 0);
            int32_t v94 = i32(v40);
            i32(v19 + 8) = v91;
            int32_t v101 = call_at(i32(v94 + 0x30), 0x15C88C, v40, 0x3F61A0 /* "skip_goals" */, 0);
            int32_t v104 = i32(v40);
            i32(v19 + 0xC) = v101;
            i32(v19 + 0x10) = call_at(i32(v104 + 0x30), 0x15C8AC, v40, 0x3F61B0 /* "draw_helper_arrow" */, 0);
            call(f_00151768, 0x15C8C8, frame.sp, 0x3F61C8 /* "stuntman" */, 0x3F61D8 /* "bound_list" */);
            int32_t v122 = i32(frame.sp);
            i32(v19 + 0x504) = 0;
            for (;;) {
                call(f_003A7068, 0x15C8E0, frame.sp + 0x10, 0x3F61E8 /* "bound%d" */, i32(v19 + 0x504));
                int32_t v135 = call_at(i32(i32(v122) + 0x18), 0x15C8F8, v122, frame.sp + 0x10, 0);
                if (v135 == 0) break;
                int32_t v145 = v19 + i32(v19 + 0x504) * 0x18 + 0x54;
                int32_t v146 = call(f_00151BA0, 0x15C918, v135);
                int32_t v149 = i32(v146 + 0x800);
                i32(v145) = v146;
                if (v149 == 0) call(f_00331DF0, 0x15C930, 0x3F61F0 /* "bound %s has no points!" */, frame.sp + 0x10);
                if (i32(v19 + 8) == 0) {
                    i32(v145 + 0x14) = 0;
                } else {
                    call(f_003A7068, 0x15C948, frame.sp + 0x10, 0x3F6208 /* "score%d" */, i32(v19 + 0x504));
                    i32(v145 + 0x14) = call_at(i32(i32(v122) + 0x20), 0x15C960, v122, frame.sp + 0x10, 0);
                }
                i32(v19 + 0x504) = i32(v19 + 0x504) + 1;
                if (v135 == 0) break;
            }
            int32_t v174 = 0;
            if (i32(v19 + 0x504) > 0) {
                for (;;) {
                    int32_t v180 = 0;
                    int32_t v182 = v19 + v174 * 0x18 + 0x54;
                    call(f_00151408, 0x15C9AC, frame.sp + 0x20, i32(v182));
                    u64(v182 + 0xC) = u64(frame.sp + 0x20);
                    int32_t v188 = i32(v182);
                    int32_t v190 = 0;
                    if (i32(v188 + 0x800) <= 0) {
                        i32(frame.sp + 0x54) = v174 + 1;
                    } else {
                        i32(frame.sp + 0x54) = v174 + 1;
                        for (;;) {
                            int32_t v192 = i32(v188 + 0x800);
                            int32_t v193 = v190 + 1;
                            int32_t v200 = v190 * 8 + v188;
                            v190 = v193;
                            int32_t v206 = modulo(v193, v192) * 8 + v188;
                            Num r209 = f32(v200 + 4) - f32(v206 + 4);
                            Num r210 = f32(v200) - f32(v206);
                            f32(frame.sp + 0x34) = r209;
                            f32(frame.sp + 0x30) = r210;
                            v180 = v180 + to_int(sqrt(r210 * r210 + r209 * r209) * 0.2f) + 1;
                            if (v190 >= v192) break;
                        }
                    }
                    int32_t v225 = call(f_0012E7D0, 0x15CA7C, v180 * 0xC, 0x3F6210 /* "draw_pts" */);
                    int32_t v229 = v180 - 1;
                    if (v180 == 0) {
                        v230 = i32(v182);
                        i32(v182 + 8) = 0;
                    } else {
                        v230 = i32(v182);
                        for (;;) {
                            --v229;
                            if (v229 == -1) {
                                i32(v182 + 8) = 0;
                                break;
                            }
                        }
                    }
                    int32_t v232 = v230;
                    i32(v182 + 4) = v225;
                    int32_t v234 = 0;
                    if (i32(v232 + 0x800) > 0) {
                        int32_t v238 = 0xC;
                        int32_t v239 = i32(v232 + 0x800);
                        for (;;) {
                            int32_t v240 = v234 + 1;
                            int32_t i = 0;
                            int32_t v245 = v232 + v234 * 8;
                            int32_t v250 = v232 + modulo(v240, v239) * 8;
                            Num r253 = f32(v245) - f32(v250);
                            Num r254 = f32(v245 + 4) - f32(v250 + 4);
                            f32(frame.sp + 0x20) = r253;
                            f32(frame.sp + 0x24) = r254;
                            if (to_int(sqrt(r253 * r253 + r254 * r254) * 0.2f) + 1 > 0) {
                                for (;;) {
                                    Num r264 = bits(i);
                                    Num r266 = f32(v245);
                                    Num r267 = f32(v245 + 4);
                                    ++i;
                                    Num r269 = to_float(bits_of(r264)) / to_float(to_int(sqrt(r253 * r253 + r254 * r254) * 0.2f) + 1);
                                    int32_t v280 = i32(v182 + 4) + i32(v182 + 8) * v238;
                                    Num r282 = r266 + (f32(v250) - r266) * r269;
                                    f32(frame.sp + 0x24) = r267 + (f32(v250 + 4) - r267) * r269;
                                    f32(frame.sp + 0x20) = r282;
                                    f32(v280) = r282;
                                    i32(v280 + 4) = 0;
                                    Num r284 = f32(frame.sp + 0x24);
                                    f32(v280 + 8) = r284;
                                    i32(frame.sp + 0x60) = v238;
                                    Num r288 = call_f(f_00211D88, 0x15CBCC, r282, r284);
                                    int32_t v289 = i32(v182 + 8);
                                    f32(v280 + 4) = r288;
                                    i32(v182 + 8) = v289 + 1;
                                    v238 = i32(frame.sp + 0x60);
                                    if (i >= to_int(sqrt(r253 * r253 + r254 * r254) * 0.2f) + 1) {
                                        v230 = i32(v182);
                                        break;
                                    }
                                }
                            }
                            v232 = v230;
                            v234 = v240;
                            if (v234 >= i32(v232 + 0x800)) break;
                            v239 = i32(v232 + 0x800);
                        }
                    }
                    v174 = i32(frame.sp + 0x54);
                    if (v174 >= i32(v19 + 0x504)) break;
                }
            }
            int32_t v306 = call_at(i32(i32(v40) + 0x14), 0x15CC3C, v40, 0x3F6220 /* "car_start_loc" */);
            if (call(f_003A70E0, 0x15CC54, v306, 0x3F6230 /* "%f,%f" */, i32(frame.sp + 0x44), i32(frame.sp + 0x48)) != 2) call(f_00331DF0, 0x15CC68, 0x3F6238 /* "Can't parse car_start_loc (%s)" */, v306);
            int32_t v333 = call_at(i32(i32(v40) + 0x14), 0x15CC80, v40, 0x3F6258 /* "car_start_dir" */);
            if (call(f_003A70E0, 0x15CC98, v333, 0x3F6230 /* "%f,%f" */, i32(frame.sp + 0x4C), i32(frame.sp + 0x50)) != 2) call(f_00331DF0, 0x15CCAC, 0x3F6268 /* "Can't parse car_start_dir (%s)" */, v333);
            int32_t v354 = i32(frame.sp + 0x40);
            i32(v19 + 0x90C) = 0;
            i32(v19 + 0x2C) = i32(setup_fix(v354 + 0x98C));
            call(f_00151700, 0x15CCC8, frame.sp, 2);
            return ret(v19);
        }
    }
}
DECOMP_PORT(0015C708, 0)

static void decomp_0015CD08(void) {
    Frame frame(0x10);
    call(f_00119290, 0x15CD1C, 0x446F78);
    Num r10 = f32(0x3F0FF4);
    i32(0x446F5C) = 0x7F000000;
    i32(0x446F58) = (int32_t)0xFFFF0000u;
    f32(0x446F50) = r10;
    i32(0x446F74) = (int32_t)0xFFFF0000u;
    i32(0x446F64) = 0x7B;
    i32(0x446F60) = 0;
    i32(0x446F70) = 0;
    f32(0x446F54) = r10;
    i32(0x446F68) = 0;
    i32(0x446F6C) = 0;
    return ret_f(r10, 0x440000);
}
DECOMP_PORT(0015CD08, kDiffFloatRet)

static void decomp_0015CD80(void) {
    Frame frame(0x10);
    call(f_00331DF0, 0x15CD94, 0x3F62C8 /* "Stuntman events shouldn't have AI!" */);
    return ret(0);
}
DECOMP_PORT(0015CD80, 0)

static void decomp_0015CDA8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015CDA8, 0)

static void decomp_0015CDB0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    int32_t v4 = i32(self + 0x908);
    return ret(call_at(i32(i32(v4) + 0x40), 0x15CDCC, v4, c & 0xFFFF, c));
}
DECOMP_PORT(0015CDB0, 0)

static void decomp_0015CDD8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x90C) = 0;
    return;
}
DECOMP_PORT(0015CDD8, 0)

static void decomp_0015CDE0(void) {
    const int32_t self = arg(0);
    i32(self + 0x90C) = 1;
    return ret(1);
}
DECOMP_PORT(0015CDE0, 0)

static void decomp_0015CDF0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x15CE18, b, 0, 0x620);
    i8(b + 8) = 0;
    i32(b) = 1;
    int32_t v17 = i32(self + 0x508);
    i32(b + 0x10) = v17 + 1;
    return ret(v17 + 1);
}
DECOMP_PORT(0015CDF0, 0)

static void decomp_0015CE48(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    int32_t v12 = i32(self + 0x50) - i32(self + 0x48);
    if (i32(self + 8) != 0) v12 -= i32(self + 0x20);
    uint64_t v22 = call_wide(f_003A3CC8, 0x15CEA4, Num(to_float(v12) * 0.016683351f));
    call(f_003A7068, 0x15CEB4, frame.sp, 0x3F6298 /* "You finished in %.2f seconds" */, v22);
    call(f_0011E960, 0x15CEC0, frame.sp);
    return ret(1);
}
DECOMP_PORT(0015CE48, 0)

static void decomp_0015CED8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v88;
    call(f_0011E880, 0x15CF18, 0x14);
    call(f_0011E860, 0x15CF30, 0x14);
    int32_t v30 = call(f_0011E880, 0x15CF38, 0x28);
    Num r38 = call_f(f_0011E860, 0x15CF4C, 0x28);
    call(f_0011E880, 0x15CF58, 0xF);
    call(f_0011E860, 0x15CF60, 0xF);
    call(f_0011E880, 0x15CF68, 0x14);
    call(f_0011E860, 0x15CF70, 0x14);
    Num r60 = call_f(f_0011DC90, 0x15CF78, b) - 10.0f;
    Num r64 = call_f(f_0011DC70, 0x15CF84, b);
    Num r72 = call_f(f_0011DC50, 0x15CF98, b) + 10.0f;
    Num r80 = (r72 + (call_f(f_0011DC30, 0x15CFA4, b) - 10.0f)) * 0.5f;
    call(f_002112E8, 0x15CFB8, b);
    int32_t v84 = i32(self + 4);
    if (v84 == 2) {
        int32_t v180 = i32(self + 0x44) - i32(self + 0x48);
        if (i32(self + 8) != 0) v180 -= i32(self + 0x24);
        uint64_t v190 = call_wide(f_003A3CC8, 0x15D0CC, Num(to_float(v180) * 0.016683351f));
        call(f_0011B960, 0x15D0F0, -256, 9, 0x3F6290 /* "%.2f" */, v190, r38, r72, r60);
        if (i32(self + 8) == 0) {
            v88 = i32(self + 0x10);
        } else {
            uint64_t v216 = call_wide(f_003A3CC8, 0x15D120, Num(to_float(i32(self + 0x20) - i32(self + 0x24)) * 0.016683351f));
            call(f_0011B960, 0x15D140, (int32_t)0xFFFF0000u, 9, 0x3F6290 /* "%.2f" */, v216, r38, r72, Num(r60 - to_float(v30)));
            v88 = i32(self + 0x10);
        }
        if (v88 != 0) return tail(frame, f_0011C490, i32(self + 0x18) * 0x18 + self + 0x60, b);
    } else {
        v88 = 1;
        if (v84 >= 3) {
            v88 = 3;
            if (v84 == 3) {
                int32_t v137 = i32(self + 0x50) - i32(self + 0x48);
                if (i32(self + 8) != 0) v137 -= i32(self + 0x20);
                uint64_t v147 = call_wide(f_003A3CC8, 0x15D1D8, Num(to_float(v137) * 0.016683351f));
                return tail(frame, f_0011B960, -256, 0xC, 0x3F6290 /* "%.2f" */, v147, r38, r80, r60);
            }
        } else if (v84 == v88) {
            int32_t v113 = to_int(to_float(i32(self + 0x48) - i32(self + 0x44)) * 0.016683351f);
            int32_t v119 = 0 >= v113 ? 0 : v113;
            int32_t v121 = v84 < v119;
            return tail(frame, f_0011B960, -256, 0x14, 0x3F6288, (v121 == 0 ? v119 : 2) + 1, v121, r38, r80, Num((r60 + (r64 + 10.0f)) * 0.5f));
        }
    }
    return ret(v88);
}
DECOMP_PORT(0015CED8, 0)

static void decomp_0015D260(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x908);
    call_at(i32(i32(v6) + 0x28), 0x15D284, v6);
    int32_t v13 = i32(self + 0x908);
    return ret(call_at(i32(i32(v13) + 0x18), 0x15D298, v13) ^ 1);
}
DECOMP_PORT(0015D260, 0)

static void decomp_0015D2B0(void) {
    return ret(1);
}
DECOMP_PORT(0015D2B0, 0)

static void decomp_0015D2B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x908);
    call_at(i32(i32(v6) + 0x28), 0x15D2DC, v6);
    int32_t v13 = i32(self + 0x908);
    return ret(call_at(i32(i32(v13) + 0x14), 0x15D2F0, v13) ^ 1);
}
DECOMP_PORT(0015D2B8, 0)

static void decomp_0015D308(void) {
    return ret(1);
}
DECOMP_PORT(0015D308, 0)

static void decomp_0015D310(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    call_at(i32(i32(self) + 0x40), 0x15D328, self);
    return ret(1);
}
DECOMP_PORT(0015D310, 0)

static void decomp_0015D338(void) {
    // reads register 2 on entry: v2
    return ret_f(3.0f);
}
DECOMP_PORT(0015D338, kDiffFloatRet)

static void decomp_0015D348(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9 = i32(self + 0x908);
    return ret(call_at(i32(i32(v9) + 0x20), 0x15D388, v9, Num(to_float(i32(self + 0x50) - i32(self + 0x48)) * 0.016683351f)));
}
DECOMP_PORT(0015D348, 0)

static void decomp_0015D398(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4) == 4);
}
DECOMP_PORT(0015D398, 0)

static void decomp_0015D3A8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4) == 2);
}
DECOMP_PORT(0015D3A8, 0)

static void decomp_0015D3B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t mode_state = call(f_00176798, 0x15D3CC);
    int32_t v11 = i32(kRaceTick);
    i32(self + 4) = 0;
    i32(self + 0x28) = v11;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    if (mode_state != 0) {
        int32_t v20 = i32(self + 0x908);
        v16 = call_at(i32(i32(v20) + 0x10), 0x15D424, v20, v11);
    } else {
        int32_t v12 = i32(self + 0x908);
        v16 = call_at(i32(i32(v12) + 0xC), 0x15D408, v12, v11);
    }
    return ret(v16);
}
DECOMP_PORT(0015D3B8, 0)

static void decomp_0015D438(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v130;
    int32_t v132;
    int32_t v133;
    int32_t v15;
    int32_t v146;
    int32_t v19;
    int32_t v147;
    int32_t v149;
    int32_t v22;
    int32_t v153;
    int32_t v26;
    int32_t v161;
    int32_t v36;
    int32_t v44;
    int32_t v45;
    int32_t v46;
    int32_t car;
    int32_t v53;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t v60;
    int32_t v65;
    int32_t v73;
    int32_t v81;
    int32_t v88;
    int32_t v91;
    int32_t v93;
    int32_t v98;
    int32_t v102;
    int32_t v103;
    int32_t i;
    int32_t v107;
    int32_t v113;
    int32_t v114;
    int32_t j;
    int32_t v118;
    int32_t v119;
    int32_t v120;
    int32_t v121;
    int32_t v125;
    int32_t v126;
    v15 = i32(self + 0x908);
    if (i32(self + 4) == 3) {
        call_at(i32(i32(v15) + 0x24), 0x15D838, v15);
        v161 = i32(self + 0x908);
        v26 = 4;
        if (call_at(i32(i32(v161) + 0x18), 0x15D84C, v161) != 0) i32(self + 4) = v26;
    } else {
        v19 = call_at(i32(i32(v15) + 0x14), 0x15D484, v15);
        v22 = i32(self + 0x908);
        if (v19 != 0) {
            v26 = call_at(i32(i32(v22) + 0x14), 0x15D4B4, v22);
            if (v26 != 0) {
                v36 = i32(self + 0x908);
                v26 = call_at(i32(i32(v36) + 0x18), 0x15D4D0, v36);
                if (v26 == 0) {
                    v44 = i32(self + 0x90C);
                    v45 = i32(kRaceTick);
                    if (v44 != 0) {
                        v46 = i32(self + 4);
                    } else {
                        v46 = i32(self + 4);
                        if (v46 == 2) {
                            car = call(f_00179A08, 0x15D500, 0);
                            v53 = i32(self + 0xC);
                            f32(frame.sp) = f32(car + 0x88);
                            f32(frame.sp + 4) = f32(car + 0x90);
                            if (v53 == 0) {
                                v56 = i32(self + 0x18);
                                v55 = v56 + 1;
                            } else {
                                v55 = i32(self + 0x504);
                                v56 = i32(self + 0x18);
                            }
                            v57 = v56;
                            if (v57 >= v55) {
                                v60 = self + 0x14;
                                v88 = i32(kRaceTick);
                            } else {
                                v60 = self + 0x14;
                                for (;;) {
                                    v65 = v57 * 0x18;
                                    v73 = v57 + 1;
                                    if (call(f_00151878, 0x15D560, i32(self + v65 + 0x54), Num(f32(frame.sp)), Num(f32(frame.sp + 4))) != 0) {
                                        if (i32(self + 8) != 0) {
                                            v81 = i32(v60 + 8) + i32(self + v65 + 0x68);
                                            i32(v60 + 8) = v81;
                                            f32(v60 + 0xC) = bits(to_int(to_float(v81) * 59.94f));
                                        }
                                        v73 = v57 + 1;
                                        i32(self + 0x18) = v73;
                                    }
                                    v57 = v73;
                                    if (v57 >= v55) {
                                        v88 = i32(kRaceTick);
                                        break;
                                    }
                                }
                            }
                            v91 = i32(v60 + 0x14);
                            i32(v60 + 0x14) = v88;
                            v93 = i32(v60 + 0xC);
                            v46 = i32(self + 4);
                            v44 = i32(self + 0x90C);
                            v98 = to_int(to_float(i32(v60 + 0x10)) + to_float(v88 - v91));
                            i32(v60 + 0x10) = v93 >= v98 ? v98 : v93;
                        }
                        v102 = i32(kRaceTick);
                        if (v44 != 0) goto L15D754;
                        v103 = i32(self + 0x2C);
                        i = 0;
                        if (v103 > 0) {
                            v107 = i * 4;
                            for (;;) {
                                ++i;
                                i32(self + v107 + 0x708) = -1;
                                i32(self + v107 + 0x508) = -1;
                                v103 = i32(self + 0x2C);
                                v107 = i * 4;
                                if (i >= v103) break;
                            }
                        }
                        v113 = v103;
                        v114 = 0;
                        if (v103 > 0) {
                            for (;;) {
                                j = 0;
                                v118 = 0;
                                if (v113 <= 0) {
                                    v120 = v114 + 1;
                                    v125 = v118 * 4;
                                    v126 = self + v114 * 4 + 0x508;
                                } else {
                                    v119 = v114 * 4;
                                    v120 = v114 + 1;
                                    for (;;) {
                                        v121 = v114 - j;
                                        if (v114 != j) v118 = (0 < v121) + v118;
                                        ++j;
                                        v125 = v118 * 4;
                                        if (j >= v103) {
                                            v126 = self + v119 + 0x508;
                                            break;
                                        }
                                    }
                                }
                                i32(self + v125 + 0x708) = v114;
                                i32(v126) = v118;
                                v114 = v120;
                                v103 = i32(self + 0x2C);
                                v113 = v103;
                                if (v114 >= v103) break;
                            }
                        }
                        v130 = v103;
                        if (v103 > 0) {
                            v132 = (0 - v130) & 3;
                            v133 = v130;
                            if (v132 != 0) {
                                if (v132 < 3) v133 = (1 < v132 ? v130 : v130 - 1) - 1;
                                --v133;
                                if (v133 == 0) {
                                    v102 = i32(kRaceTick);
                                    goto L15D754;
                                }
                            }
                            for (;;) {
                                v133 -= 4;
                                if (v133 == 0) {
                                    v102 = i32(kRaceTick);
                                    goto L15D754;
                                }
                            }
                        }
                    }
                    v102 = i32(kRaceTick);
L15D754:
                    v26 = v46 < 2;
                    if (v46 == 1) {
                        v26 = v102 < i32(self + 0x48);
                        if (v26 != 0) {
                            i32(self + 0x44) = v45;
                            return ret(v26);
                        }
                        v26 = 2;
                        i32(self + 4) = 2;
                    } else {
                        if (v26 == 0) {
                            v26 = 2;
                            if (v46 != 2) {
                                i32(self + 0x44) = v45;
                                return ret(v26);
                            }
                            v146 = i32(self + 0x20);
                            if (i32(self + 0x18) >= i32(self + 0x504)) {
                                v147 = i32(self + 0x4C);
                                v149 = v102 - v146;
                            } else {
                                v147 = i32(self + 0x4C);
                                v26 = v102 - v146 < v147;
                                if (v26 != 0) {
                                    i32(self + 0x44) = v45;
                                    return ret(v26);
                                }
                                v149 = v102 - v146;
                            }
                            if (v149 < v147) {
                                i32(self + 0x50) = v149;
                            } else {
                                i32(self + 0x50) = v102 + 0x64;
                            }
                            v26 = self + 0x14;
                            v153 = i32(v26 + 0x10);
                            i32(self + 4) = 3;
                            i32(v26 + 0xC) = v153;
                        } else {
                            if (v46 != 0) {
                                i32(self + 0x44) = v45;
                                return ret(v26);
                            }
                            i32(self + 4) = 1;
                            v26 = v102 + i32(self + 0x40) + 0xB3;
                            i32(self + 0x44) = v102;
                            i32(self + 0x4C) = v26;
                            i32(self + 0x48) = v102 + 0xB3;
                            i32(self + 0x18) = 0;
                        }
                    }
                    i32(self + 0x44) = v45;
                }
            }
        } else {
            v26 = call_at(i32(i32(v22) + 0x24), 0x15D49C, v22);
        }
    }
    return ret(v26);
}
DECOMP_PORT(0015D438, 0)

static void decomp_0015D888(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_001D8F58, 0x15D8AC, b, self + 0x30, self + 0x38);
    i32(b + 0x44) = 2;
    return ret(1);
}
DECOMP_PORT(0015D888, 0)

static void decomp_0015D8C8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v43;
    i32(self) = 0x3F62F0;
    int32_t i = 0;
    if (i32(self + 0x504) > 0) {
        for (;;) {
            int32_t v22 = i * 0x18;
            call(f_0012DC30, 0x15D928, i32(self + v22 + 0x54));
            int32_t v29 = i32(self + v22 + 0x58);
            if (v29 == 0) {
                v33 = i32(self + 0x504);
            } else {
                call(f_0012DC38, 0x15D940, v29);
                v33 = i32(self + 0x504);
            }
            ++i;
            if (i >= v33) break;
        }
    }
    int32_t v35 = i32(self + 0x908);
    if (v35 == 0) {
        v43 = self;
    } else {
        call_at(i32(i32(v35) + 8), 0x15D970, v35, 3);
        v43 = self;
    }
    return tail(frame, f_001DA9C8, v43, b);
}
DECOMP_PORT(0015D8C8, 0)
