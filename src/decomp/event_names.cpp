// Names and records: which event type and which track a name stands for.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0010A258(void), f_00125388(void), f_00331DF0(void), f_003A72D8(void), f_003A7648(void);
}

using namespace decomp_lang;

static void decomp_001095A0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7;
    int32_t v3 = i32(self + 0x18);
    i32(frame.sp) = 0;
    int32_t i = 0;
    int32_t v5 = frame.sp;
    for (;;) {
        if (v3 == i32(v5)) {
            v7 = 0;
            break;
        }
        ++i;
        v5 += 4;
        if (i != 0) {
            v7 = 1;
            break;
        }
    }
    return ret(v7);
}
DECOMP_PORT(001095A0, 0)

static void decomp_00109D58(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v25;
    int32_t i = 0;
    if (i32(0x4347F4) > 0) {
        for (;;) {
            int32_t v16 = 0x3EBDC0 /* "invalid" */;
            if (i >= 0) {
                int32_t v19 = i32(0x4347F0);
                if (i < i32(0x4347F4)) v16 = v19 + i * 0x40;
            }
            if (call(f_003A72D8, 0x109DC0, self, v16) == 0) {
                v25 = i;
                return ret(v25);
            }
            ++i;
            if (i >= i32(0x4347F4)) break;
        }
    }
    v25 = -1;
    return ret(v25);
}
DECOMP_PORT(00109D58, 0)

static void decomp_00109E08(void) {
    const int32_t self = arg(0);
    if (self >= 0 && self < i32(0x4347F4)) return ret(i32(0x4347F0) + self * 0x40);
    return ret(0x3EBDC0 /* "invalid" */);
}
DECOMP_PORT(00109E08, 0)

static void decomp_0010A258(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v6 = 0x1E < self ? self : 0x21;
    if ((uint32_t)(v6 - 0x1F) >= (uint32_t)8) {
        call(f_00331DF0, 0x10A2E4, 0x3EC508 /* "Race: Unset Race type %d" */, v6);
        v16 = 0;
    } else if (v6 == 0x20) {
        v16 = 6;
    } else if (v6 == 0x21) {
        v16 = 0xA;
    } else if (v6 == 0x22) {
        v16 = 0xF;
    } else if (v6 == 0x23) {
        v16 = 0x14;
    } else if (v6 == 0x24) {
        v16 = 0x19;
    } else if (v6 == 0x25) {
        v16 = 0x32;
    } else if (v6 == 0x26) {
        v16 = 0x64;
    } else {
        v16 = 4;
    }
    return ret(v16);
}
DECOMP_PORT(0010A258, 0)

static void decomp_0010A2F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_0010A258, 0x10A314, self);
    int32_t v14 = call(f_00125388, 0x10A320, b);
    int32_t v17 = i32(v14 + 0xC);
    return ret(0 >= quotient(v17 * v9 + 0x32, 0x64) ? 1 : quotient(v17 * v9 + 0x32, 0x64));
}
DECOMP_PORT(0010A2F8, 0)

static void decomp_0010AF28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v8 = 0x3C3A70;
    if (i32(0x3C3A70) != 0) {
        int32_t v10 = i32(v8 + 4);
        for (;;) {
            if (call(f_003A7648, 0x10AF58, v10, self) == 0) {
                v15 = i32(v8);
                return ret(v15);
            }
            v8 += 0xC;
            if (i32(v8) == 0) break;
            v10 = i32(v8 + 4);
        }
    }
    call(f_00331DF0, 0x10AF84, 0x3EC3F0 /* "race: can't get event type from %s" */, self);
    v15 = 0;
    return ret(v15);
}
DECOMP_PORT(0010AF28, 0)

static void decomp_0010B000(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v5 = i32(0x3C3A70);
    int32_t v7 = 0x3C3A70;
    if (v5 != 0) {
        for (;;) {
            if (v5 == self) {
                v8 = i32(v7 + 4);
                return ret(v8);
            }
            v7 += 0xC;
            int32_t v9 = i32(v7);
            v5 = v9;
            if (v9 == 0) break;
        }
    }
    call(f_00331DF0, 0x10B048, 0x3EC3B8 /* "race: can't find event type for 0x%x" */, self);
    v8 = 0x3EC3E0;
    return ret(v8);
}
DECOMP_PORT(0010B000, 0)
