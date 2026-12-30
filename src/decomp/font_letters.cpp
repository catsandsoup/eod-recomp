// Letters: fonts and lines of text.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_0020B368(void), f_00331E48(void), f_00347828(void), f_00347930(void);
void f_00347948(void), f_00348130(void), f_00348598(void), f_003485A0(void), f_00348630(void), f_00348660(void), f_00348688(void);
void f_003486A0(void), f_003A7C70(void), f_003AB680(void);
}

using namespace decomp_lang;

static void decomp_0020B198(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v35;
    int32_t v13 = call(f_0012E870, 0x20B1C8, 0x608, 0x405DD8 /* "font" */);
    int32_t v18 = call(f_00347828, 0x20B1D4, self);
    i32(v13) = v18;
    if (v18 == 0) {
        call(f_00331E48, 0x20B2F4, 0x405DE0 /* "Empty font: %s" */, self);
        call(f_0012DC30, 0x20B2FC, v13);
        v35 = 0;
    } else {
        i32(v13 + 0x604) = 0;
        int32_t v25 = v13 + 0x404;
        int32_t v26 = v13 + 0x204;
        int32_t v27 = v13 + 4;
        int32_t v28 = 0xFF;
        for (;;) {
            i16(v27) = -1;
            v28 -= 8;
            i16(v26) = 0;
            i16(v25) = 0;
            i16(v27 + 2) = -1;
            i16(v26 + 2) = 0;
            i16(v25 + 2) = 0;
            i16(v27 + 4) = -1;
            i16(v26 + 4) = 0;
            i16(v25 + 4) = 0;
            i16(v27 + 6) = -1;
            i16(v26 + 6) = 0;
            i16(v25 + 6) = 0;
            i16(v27 + 8) = -1;
            i16(v26 + 8) = 0;
            i16(v25 + 8) = 0;
            i16(v27 + 0xA) = -1;
            i16(v26 + 0xA) = 0;
            i16(v25 + 0xA) = 0;
            i16(v27 + 0xC) = -1;
            i16(v26 + 0xC) = 0;
            i16(v25 + 0xC) = 0;
            i16(v27 + 0xE) = -1;
            i16(v26 + 0xE) = 0;
            v27 += 0x10;
            i16(v25 + 0xE) = 0;
            v26 += 0x10;
            v25 += 0x10;
            if (v28 < 0) {
                int32_t i = 0;
                for (;;) {
                    if (i >= call(f_00348688, 0x20B2D0, i32(v13))) {
                        v35 = v13;
                        return ret(v35);
                    }
                    int32_t v38 = call(f_00348630, 0x20B288, i32(v13), i);
                    int32_t v44 = (v38 << 0x10) >> 0x18;
                    int32_t v46 = (v38 & 0xFF) * 2;
                    i16(v13 + v46 + 4) = i;
                    i16(v13 + v46 + 0x204) = (v38 >> 0x18) + (v44 + ((v38 * 0x100) >> 0x18));
                    i16(v13 + v46 + 0x404) = v44;
                    ++i;
                }
            }
        }
    }
    return ret(v35);
}
DECOMP_PORT(0020B198, 0)

static void decomp_0020B328(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    // reads register 2 on entry: v20
    if (self == 0) return;
    call(f_00347930, 0x20B344, i32(self));
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0020B328, kDiffNoResult)

static void decomp_0020B368(void) {
    Frame frame(0x10F0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    int32_t v14;
    int32_t v17;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v40;
    int32_t v47;
    int32_t v52;
    int32_t v57;
    int32_t v64;
    int32_t v69;
    int32_t v74;
    int32_t v80;
    int32_t v84;
    int32_t v85;
    int32_t v89;
    int32_t v95;
    int32_t v99;
    int32_t v100;
    int32_t v101;
    int32_t v104;
    int32_t v105;
    int32_t v107;
    v14 = e;
    v17 = d;
    u64(frame.sp + 0x10E0) = g;
    u64(frame.sp + 0x10E8) = h;
    call(f_003AB680, 0x20B3B8, frame.sp, f, frame.sp + 0x10E0);
    v29 = u8(frame.sp);
    if (self == 0) {
        v40 = call(f_003485A0, 0x20B418, frame.sp);
        v33 = c & 2;
        v34 = c & 8;
    } else {
        v30 = 0;
        v31 = frame.sp;
        if (v29 == 0) {
            v33 = c & 2;
            v34 = c & 8;
            v40 = v30;
        } else {
            v33 = c & 2;
            v34 = c & 8;
            for (;;) {
                v35 = u8(v31);
                ++v31;
                v30 += i16(self + v35 * 2 + 0x204);
                if (u8(v31) == 0) {
                    v40 = v30;
                    break;
                }
            }
        }
    }
    if (v33 == 0) {
        v47 = (int32_t)((uint32_t)v40 >> 0x1F);
        if ((c & 4) != 0) v17 -= (v40 + v47) >> 1;
    } else {
        v17 -= v40;
    }
    if (v34 == 0) {
        if ((c & 0x10) == 0) {
            if ((c & 0x40) == 0) goto L20B538;
            if (self == 0) {
                v99 = 0;
            } else {
                v89 = i32(self);
                i32(frame.sp + 0x101C) = 0;
                call(f_00348660, 0x20B51C, v89, frame.sp + 0x1018, frame.sp + 0x101C);
                v95 = call(f_003486A0, 0x20B524, i32(self));
                v99 = v95 - i32(frame.sp + 0x101C);
            }
            v14 -= v99;
            goto L20B538;
        }
        if (self == 0) {
            v69 = call(f_00348598, 0x20B4B0);
        } else {
            v64 = i32(self);
            i32(frame.sp + 0x100C) = 0;
            call(f_00348660, 0x20B4A0, v64, frame.sp + 0x1008, frame.sp + 0x100C);
            v69 = i32(frame.sp + 0x100C);
        }
        if (self == 0) {
            v84 = 0;
        } else {
            v74 = i32(self);
            i32(frame.sp + 0x1014) = 0;
            call(f_00348660, 0x20B4CC, v74, frame.sp + 0x1010, frame.sp + 0x1014);
            v80 = call(f_003486A0, 0x20B4D4, i32(self));
            v84 = v80 - i32(frame.sp + 0x1014);
        }
        v85 = v69 - v84;
        v57 = (v85 + (int32_t)((uint32_t)v85 >> 0x1F)) >> 1;
    } else {
        if (self == 0) {
            v14 += call(f_00348598, 0x20B478);
            goto L20B538;
        }
        v52 = i32(self);
        i32(frame.sp + 0x1004) = 0;
        call(f_00348660, 0x20B468, v52, frame.sp + 0x1000, frame.sp + 0x1004);
        v57 = i32(frame.sp + 0x1004);
    }
    v14 += v57;
L20B538:
    v100 = u8(frame.sp);
    if (self == 0) {
        call(f_00348130, 0x20B5C0, v17 + 1, v14 + 1, frame.sp, u64(0x3DD5B0));
        v100 = call(f_00348130, 0x20B5D8, v17, v14, frame.sp, u64(0x3DD628));
    } else {
        v101 = frame.sp;
        if (v100 != 0) {
            for (;;) {
                v104 = u8(v101);
                v105 = v104 * 2;
                v107 = i16(self + v105 + 4);
                if (v107 >= 0) {
                    call(f_00347948, 0x20B580, i32(self), v17 + i16(self + v105 + 0x404), v14, v107, b);
                    v104 = u8(v101);
                }
                ++v101;
                v100 = self + v104 * 2 + 0x204;
                v17 += i16(v100);
                if (u8(v101) == 0) break;
            }
        }
    }
    return ret(v100);
}
DECOMP_PORT(0020B368, 0)

static void decomp_0020B600(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x20B614, 0x4951A8));
}
DECOMP_PORT(0020B600, 0)

static void decomp_0020B620(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    call(f_003A7C70, 0x20B668, frame.sp, f, g);
    i8(frame.sp + g) = 0;
    return ret(call(f_0020B368, 0x20B694, self, b, c, d, e, 0x405DF8, frame.sp));
}
DECOMP_PORT(0020B620, kDiffNoResult)

static void decomp_0020B6B8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v28;
    if (self == 0) {
        v13 = call(f_00348598, 0x20B6F4);
    } else {
        int32_t v7 = i32(self);
        i32(frame.sp + 4) = 0;
        call(f_00348660, 0x20B6E4, v7, frame.sp, frame.sp + 4);
        v13 = i32(frame.sp + 4);
    }
    if (self == 0) {
        v28 = 0;
    } else {
        int32_t v18 = i32(self);
        i32(frame.sp + 0xC) = 0;
        call(f_00348660, 0x20B710, v18, frame.sp + 8, frame.sp + 0xC);
        int32_t v24 = call(f_003486A0, 0x20B718, i32(self));
        v28 = v24 - i32(frame.sp + 0xC);
    }
    return ret(v13 + v28);
}
DECOMP_PORT(0020B6B8, 0)

static void decomp_0020B740(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v17;
    if (self == 0) {
        v17 = 0;
    } else {
        int32_t v6 = i32(self);
        i32(frame.sp + 4) = 0;
        call(f_00348660, 0x20B768, v6, frame.sp, frame.sp + 4);
        int32_t v13 = call(f_003486A0, 0x20B770, i32(self));
        v17 = v13 - i32(frame.sp + 4);
    }
    return ret(v17);
}
DECOMP_PORT(0020B740, 0)

static void decomp_0020B790(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10;
    if (self == 0) {
        v10 = call(f_00348598, 0x20B7C0);
    } else {
        int32_t v4 = i32(self);
        i32(frame.sp + 4) = 0;
        call(f_00348660, 0x20B7B0, v4, frame.sp, frame.sp + 4);
        v10 = i32(frame.sp + 4);
    }
    return ret(v10);
}
DECOMP_PORT(0020B790, 0)

static void decomp_0020B7D0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4;
    if (self == 0) {
        v4 = call(f_003485A0, 0x20B7F0, 0x405DF0);
    } else {
        v4 = i32(self + 0x604);
    }
    return ret(v4);
}
DECOMP_PORT(0020B7D0, 0)

static void decomp_0020B800(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t b = arg(1);
    int32_t c = arg(2);
    int32_t v14;
    if (self == 0) {
        v14 = call(f_003485A0, 0x20B860, b);
    } else {
        int32_t v6 = 0;
        if (u8(b) != 0 && c > 0) {
            int32_t v9 = u8(b);
            for (;;) {
                --c;
                ++b;
                v6 += i16(self + v9 * 2 + 0x204);
                if (u8(b) == 0 || c <= 0) break;
                v9 = u8(b);
            }
        }
        v14 = v6;
    }
    return ret(v14);
}
DECOMP_PORT(0020B800, 0)

static void decomp_0020B870(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t b = arg(1);
    int32_t v13;
    if (self == 0) {
        v13 = call(f_003485A0, 0x20B8C0, b);
    } else {
        int32_t v6 = 0;
        if (u8(b) != 0) {
            for (;;) {
                int32_t v8 = u8(b);
                ++b;
                v6 += i16(self + v8 * 2 + 0x204);
                if (u8(b) == 0) break;
            }
        }
        v13 = v6;
    }
    return ret(v13);
}
DECOMP_PORT(0020B870, 0)
