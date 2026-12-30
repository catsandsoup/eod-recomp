// Random numbers of the game and the pools small objects come from.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DB78(void), f_0012DC30(void), f_0012E9B0(void), f_0012EF30(void), f_0012EF68(void), f_0012F5C0(void);
void f_0012F690(void), f_0012FC60(void), f_0012FD48(void), f_00331DF0(void), f_0039C750(void);
}

using namespace decomp_lang;

static void decomp_0012EF50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_0012EF68, self * 0x19C + 0x3CC470, b, c);
}
DECOMP_PORT(0012EF50, kDiffNoResult)

static void decomp_0012EF68(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r8 = to_float(b);
    Num r17 = to_float(c);
    int32_t v49 = to_int(call_f(f_0039C750, 0x12EFE8, Num(r8 * 0.0056497175f), Num(177.0f))) + 2;
    int32_t v61 = to_int(call_f(f_0039C750, 0x12F024, r8, Num(177.0f))) + 2;
    int32_t v70 = to_int(call_f(f_0039C750, 0x12F050, Num(r17 * 0.00591716f), Num(178.0f))) + 1;
    int32_t v75 = to_int(call_f(f_0039C750, 0x12F06C, r17, Num(169.0f)));
    int32_t v76 = 0;
    for (;;) {
        Num r77 = 0.0f;
        int32_t v78 = v76 + 1;
        Num r80 = 0.5f;
        int32_t v81 = v76 * 4;
        int32_t v82 = 0x17;
        for (;;) {
            int32_t v88 = v61;
            int32_t v91 = v70;
            Num r94 = call_f(f_0039C750, 0x12F0B4, Num(to_float(v49 * v61)), Num(179.0f));
            int32_t v108 = to_int(call_f(f_0039C750, 0x12F0D0, Num(r94 * to_float(v70)), Num(179.0f)));
            int32_t v115 = to_int(call_f(f_0039C750, 0x12F0F8, Num(to_float(v75) * 53.0f + 1.0f), Num(169.0f)));
            if (32.0f <= call_f(f_0039C750, 0x12F120, Num(to_float(v115 * v108)), Num(64.0f))) r77 += r80;
            v49 = v91;
            Num r132 = r80 * 0.5f;
            v61 = v108;
            Num r137 = call_f(f_0039C750, 0x12F158, Num(to_float(v88 * v91)), Num(179.0f));
            v70 = to_int(call_f(f_0039C750, 0x12F174, Num(r137 * to_float(v108)), Num(179.0f)));
            v75 = to_int(call_f(f_0039C750, 0x12F1A0, Num(to_float(v115) * 53.0f + 1.0f), Num(169.0f)));
            if (32.0f <= call_f(f_0039C750, 0x12F1C8, Num(to_float(v75 * v70)), Num(64.0f))) r77 += r132;
            v82 -= 2;
            r80 = r132 * 0.5f;
            if (v82 < 0) {
                v76 = v78;
                f32(self + v81 + 4) = r77;
                if (v76 < 0x61) break;
                i32(self) = 1;
                f32(self + 0x188) = 0.021602869f;
                f32(self + 0x18C) = 0.45623308f;
                f32(self + 0x190) = 0.9999998f;
                i32(self + 0x194) = 0x60;
                i32(self + 0x198) = 0x20;
                return ret_f(0.9999998f, 1);
            }
        }
    }
}
DECOMP_PORT(0012EF68, kDiffFloatRet | kDiffNoResult)

static void decomp_0012F288(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x12F29C, 0x439FC0));
}
DECOMP_PORT(0012F288, 0)

static void decomp_0012F2A8(void) {
    Frame frame(0x80);
    int32_t v50 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r55;
    int32_t i = 0;
    Num r18 = 0.0f;
    if (b <= 0) {
        r55 = r18 / to_float(b);
    } else {
        for (;;) {
            ++i;
            int32_t v48 = to_int(call_f(f_0012F5C0, 0x12F320, self * 0x19C + 0x3CC470) * 100000.0f);
            v50 = v48 == 0x186A0 ? 0x1869F : v48;
            r18 += x0 + (x1 - x0) * 0.0000100001f * to_float(v50);
            if (i >= b) {
                r55 = r18 / to_float(b);
                break;
            }
        }
    }
    return ret_f(r55, v50);
}
DECOMP_PORT(0012F2A8, kDiffFloatRet | kDiffNoResult)

// RngNextFloat01
static void decomp_0012F3C8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v36 = to_int(call_f(f_0012F5C0, 0x12F404, self * 0x19C + 0x3CC470) * 100000.0f);
    int32_t v38 = v36 == 0x186A0 ? 0x1869F : v36;
    return ret_f(x0 + (x1 - x0) * 0.0000100001f * to_float(v38), v38);
}
DECOMP_PORT_INSIDE(0012F3C8, kDiffFloatRet)

// RngNextRange
static void decomp_0012F470(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v17;
    int32_t v8 = c - b;
    if (v8 != 0) {
        int32_t v26 = to_int(call_f(f_0012F5C0, 0x12F4B0, self * 0x19C + 0x3CC470) * to_float(v8));
        v17 = v26 != v8 ? v26 : v8 - 1;
    } else {
        v17 = 0;
    }
    return ret(v17 + b);
}
DECOMP_PORT_INSIDE(0012F470, 0)

// RngNextSignedFloat
static void decomp_0012F4F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    if (b != 0) {
        int32_t v23 = to_int(call_f(f_0012F5C0, 0x12F528, self * 0x19C + 0x3CC470) * to_float(b));
        v14 = v23 == b ? b - 1 : v23;
    } else {
        v14 = 0;
    }
    return ret(v14);
}
DECOMP_PORT_INSIDE(0012F4F0, 0)

static void decomp_0012F560(void) {
    return ret(0);
}
DECOMP_PORT(0012F560, 0)

static void decomp_0012F568(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0012F568, kDiffNoResult)

static void decomp_0012F570(void) {
    Frame frame(0x10);
    call(f_0012EF30, 0x12F580, 0);
    call(f_0012EF30, 0x12F588, 1);
    call(f_0012EF30, 0x12F590, 2);
    call(f_0012EF30, 0x12F598, 3);
    call(f_0012EF30, 0x12F5A0, 4);
    call(f_0012EF30, 0x12F5A8, 5);
    return ret(call(f_0012EF30, 0x12F5B0, 6));
}
DECOMP_PORT(0012F570, kDiffNoResult)

static void decomp_0012F5C0(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(self + 0x194);
    int32_t v5 = i32(self + 0x198);
    int32_t v7 = self + v3 * 4 + 4;
    Num r12 = f32(v7) - f32(self + v5 * 4 + 4);
    if (r12 < 0.0f) r12 += 1.0f;
    f32(v7) = r12;
    i32(self + 0x194) = v3 - 1;
    if (v3 - 1 < 0) i32(self + 0x194) = 0x60;
    int32_t v18 = v5 - 1;
    i32(self + 0x198) = v18;
    if (v18 < 0) {
        v18 = 0x60;
        i32(self + 0x198) = 0x60;
    }
    Num r21 = f32(self + 0x188) - f32(self + 0x18C);
    f32(self + 0x188) = r21;
    if (r21 < 0.0f) f32(self + 0x188) = r21 + f32(self + 0x190);
    Num r26 = r12 - f32(self + 0x188);
    if (r26 < 0.0f) r26 += 1.0f;
    return ret_f(r26, v18);
}
DECOMP_PORT(0012F5C0, kDiffFloatRet | kDiffNoResult)

// PoolInit
static void decomp_0012F690(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    i32(self + 4) = e != 0;
    i32(self) = 1;
    i32(self + 0x14) = d;
    i32(self + 0x18) = c;
    i32(self + 8) = b;
    if (e != 0) {
        i32(self + 0xC) = e;
    } else {
        i32(self + 0xC) = call(f_0012E9B0, 0x12F6D4, b, c * d);
    }
    int32_t v19 = i32(self + 0xC);
    if (v19 == 0) return tail(frame, f_00331DF0, 0x3F0FF8 /* "Unable to allocate memory for pool" */);
    i32(self + 0x10) = v19;
    return tail(frame, f_0012FC60, self);
}
DECOMP_PORT_INSIDE(0012F690, kDiffNoResult)

// PoolDestroy
static void decomp_0012F718(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x20) = 0x3F10A8;
    if (i32(self + 4) == 0) call(f_0012DB78, 0x12F74C, i32(self + 0xC));
    int32_t v16 = b & 1;
    i32(self + 0xC) = 0;
    if (v16 == 0) return ret(v16);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT_INSIDE(0012F718, 0)

static void decomp_0012F788(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = 0;
    i32(self + 8) = 0;
    i32(self + 0x10) = 0;
    i32(self + 0x3C) = 0x3F1098;
    int32_t v13 = call(f_0012FD48, 0x12F7C4, self + 0x18, 2);
    if ((b & 1) == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0012F788, 0)

static void decomp_0012F7F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x14);
    int32_t v8 = v7;
    if (v7 != 0) {
        int32_t v9 = 0;
        int32_t v10 = i32(v8);
        for (;;) {
            if (v10 == b) {
                int32_t v12 = i32(v8 + 4);
                if (v9 != 0) {
                    i32(v9 + 4) = v12;
                } else {
                    i32(self + 0x14) = v12;
                }
                call(f_0012DB78, 0x12F870, i32(v8));
                i32(self + 0x34) = i32(self + 0x34) - 1;
                i32(v8) = i32(self + 0x28);
                int32_t v22 = i32(self + 0xC);
                i32(self + 0x28) = v8;
                i32(self + 0xC) = v22 - 1;
                return ret(v22 - 1);
            }
            v9 = v8;
            v8 = i32(v8 + 4);
            if (v8 == 0) break;
            v10 = i32(v8);
        }
    }
    return tail(frame, f_00331DF0, 0x3F1060 /* "Pool "%s" : trying to free unrecognized pointer!" */, i32(self + 4));
}
DECOMP_PORT(0012F7F8, 0)

static void decomp_0012F8B0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x12F8C4, 0x439FC8));
}
DECOMP_PORT(0012F8B0, 0)

static void decomp_0012F8D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x14);
    if (v1 != 0) {
        int32_t v2 = i32(v1);
        for (;;) {
            if (v2 == b) return ret(1);
            v1 = i32(v1 + 4);
            if (v1 == 0) break;
            v2 = i32(v1);
        }
    }
    return ret(0);
}
DECOMP_PORT(0012F8D0, 0)

static void decomp_0012F900(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v8 = i32(self + 0x14);
    if (v8 == 0) {
        v14 = i32(self + 0x34);
    } else {
        int32_t v10 = i32(v8);
        for (;;) {
            v8 = i32(v8 + 4);
            call(f_0012DB78, 0x12F930, v10);
            if (v8 == 0) {
                v14 = i32(self + 0x34);
                break;
            }
            v10 = i32(v8);
        }
    }
    if (v14 <= 0) {
        i32(self + 0xC) = 0;
    } else {
        int32_t v16 = i32(self + 0x2C);
        int32_t v18 = i32(self + 0x24);
        int32_t v22 = v18;
        int32_t v23 = (i32(self + 0x30) - 1) * v16 + v18;
        v14 = (uint32_t)v22 < (uint32_t)v23;
        i32(self + 0x28) = v18;
        if (v14 != 0) {
            for (;;) {
                int32_t v24 = v22 + v16;
                i32(v22) = v24;
                v22 = v24;
                v14 = (uint32_t)v22 < (uint32_t)v23;
                if (v14 == 0) break;
            }
        }
        i32(v23) = 0;
        i32(self + 0x34) = 0;
        i32(self + 0xC) = 0;
    }
    i32(self + 0x14) = 0;
    return ret(v14);
}
DECOMP_PORT(0012F900, 0)

static void decomp_0012F9C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v12;
    int32_t v13;
    int32_t v15;
    int32_t v16;
    int32_t v25;
    int32_t v28;
    int32_t v30;
    v9 = i32(self + 0xC);
    if (i32(self) != 0) {
        v12 = self + 0x18;
    } else {
        v12 = self + 0x18;
        if (v9 >= i32(self + 8)) {
            v13 = 0;
            return ret(v13);
        }
    }
    v15 = i32(v12 + 0x10);
    i32(self + 0xC) = v9 + 1;
    v16 = v15;
    if (v15 == 0) {
        if (i32(self + 0x18) == 0) {
            v15 = 0;
            goto L12FA54;
        }
        call(f_00331DF0, 0x12FA34, 0x3F1020 /* "Panic: out of memory in pool(%s)" */, i32(v12 + 8));
        v16 = i32(v12 + 0x10);
    }
    if (v16 == 0) {
        v25 = i32(v12 + 0x1C);
    } else {
        i32(v12 + 0x10) = i32(v16);
        v25 = i32(v12 + 0x1C);
    }
    i32(v12 + 0x1C) = v25 + 1;
L12FA54:
    v28 = i32(self + 4);
    i32(v15 + 4) = i32(self + 0x14);
    i32(self + 0x14) = v15;
    v30 = call(f_0012E9B0, 0x12FA6C, v28, i32(self + 0x10));
    i32(v15) = v30;
    if (v30 == 0) call(f_00331DF0, 0x12FA84, 0x3F1020 /* "Panic: out of memory in pool(%s)" */, i32(self + 4));
    v13 = i32(v15);
    return ret(v13);
}
DECOMP_PORT(0012F9C0, 0)

static void decomp_0012FAA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self) = b;
    return;
}
DECOMP_PORT(0012FAA0, 0)

static void decomp_0012FAA8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(self + 0x3C) = 0x3F1098;
    i32(self + 0x38) = 0x3F10A8;
    call(f_0012F690, 0x12FB08, self + 0x18, 0x3F1048 /* "debugpool's pool" */, c, 8, 0);
    i32(self + 4) = b;
    i32(self + 0x38) = 0x3F10B8;
    i32(self + 8) = c;
    i32(self + 0x10) = d;
    i32(self) = 1;
    i32(self + 0x14) = 0;
    i32(self + 0xC) = 0;
    return ret(self);
}
DECOMP_PORT(0012FAA8, 0)

// PoolReset
static void decomp_0012FB58(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(self + 0x1C);
    if (v2 > 0) {
        int32_t v4 = i32(self + 0x14);
        int32_t v6 = i32(self + 0xC);
        int32_t v10 = v6;
        int32_t v11 = (i32(self + 0x18) - 1) * v4 + v6;
        v2 = (uint32_t)v10 < (uint32_t)v11;
        i32(self + 0x10) = v6;
        if (v2 != 0) {
            for (;;) {
                int32_t v12 = v10 + v4;
                i32(v10) = v12;
                v10 = v12;
                v2 = (uint32_t)v10 < (uint32_t)v11;
                if (v2 == 0) break;
            }
        }
        i32(v11) = 0;
        i32(self + 0x1C) = 0;
    }
    return ret(v2);
}
DECOMP_PORT_INSIDE(0012FB58, 0)

static void decomp_0012FBC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = i32(self + 0x1C);
    i32(b) = i32(self + 0x10);
    i32(self + 0x10) = b;
    i32(self + 0x1C) = v2 - 1;
    return ret(v2 - 1);
}
DECOMP_PORT(0012FBC0, 0)

// PoolAlloc
static void decomp_0012FBE0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v11;
    int32_t v7 = i32(self + 0x10);
    int32_t v8 = v7;
    if (v7 == 0) {
        if (i32(self) == 0) {
            v11 = 0;
            return ret(v11);
        }
        call(f_00331DF0, 0x12FC20, 0x3F1020 /* "Panic: out of memory in pool(%s)" */, i32(self + 8));
        v8 = i32(self + 0x10);
    }
    if (v8 == 0) {
        v18 = i32(self + 0x1C);
    } else {
        i32(self + 0x10) = i32(v8);
        v18 = i32(self + 0x1C);
    }
    v11 = v7;
    i32(self + 0x1C) = v18 + 1;
    return ret(v11);
}
DECOMP_PORT_INSIDE(0012FBE0, 0)

static void decomp_0012FC58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self) = b;
    return;
}
DECOMP_PORT(0012FC58, kDiffNoResult)

static void decomp_0012FC60(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(self + 0x14);
    int32_t v5 = i32(self + 0x10);
    int32_t v8 = (i32(self + 0x18) - 1) * v3;
    int32_t v9 = v5;
    int32_t v10 = v5 + v8;
    if ((uint32_t)v9 >= (uint32_t)v10) {
        i32(v10) = 0;
    } else {
        for (;;) {
            int32_t v12 = v9 + v3;
            i32(v9) = v12;
            v9 = v12;
            v8 = (uint32_t)v9 < (uint32_t)v10;
            if (v8 == 0) {
                i32(v10) = 0;
                break;
            }
        }
    }
    i32(self + 0x1C) = 0;
    return ret(v8);
}
DECOMP_PORT(0012FC60, kDiffNoResult)

static void decomp_0012FCB8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    i32(self + 0x20) = 0x3F10A8;
    call(f_0012F690, 0x12FCD8, self, b, c, d, e);
    return ret(self);
}
DECOMP_PORT(0012FCB8, 0)

static void decomp_0012FCF0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(self + 0x20) = 0x3F10A8;
    call(f_0012F690, 0x12FD14, self, b, c, d, 0);
    return ret(self);
}
DECOMP_PORT(0012FCF0, 0)

static void decomp_0012FD28(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(0012FD28, 0)
