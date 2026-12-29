// Tyre grip, tyre wear and wheels that came off.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00109D58(void), f_00118DF8(void), f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void);
void f_0013B850(void), f_0013D4B0(void), f_00179A08(void), f_0017AEB8(void), f_0017AF58(void), f_0017AF80(void), f_0017B020(void);
void f_0017B050(void), f_0017B470(void), f_0017B530(void), f_0017BBC0(void), f_0017D470(void), f_0017D4C0(void), f_0017D860(void);
void f_0017D898(void), f_0017DA48(void), f_00185390(void), f_00185470(void), f_00187168(void), f_00187210(void), f_00188FB0(void);
void f_00189380(void), f_0018A068(void), f_0018A608(void), f_0018A938(void), f_001A1668(void), f_001B0AC8(void), f_001B0AE0(void);
void f_001B14E8(void), f_001B1900(void), f_001B1A28(void), f_001B1B48(void), f_001B1BA8(void), f_001B3670(void), f_001B3690(void);
void f_001B37C0(void), f_001B39C8(void), f_001B3B40(void), f_001B3E18(void), f_001B3E70(void), f_001BBEE8(void), f_001BC2C0(void);
void f_001BC310(void), f_001BC328(void), f_001BC348(void), f_001BF810(void), f_001D8F58(void), f_001E0730(void), f_00212600(void);
void f_00212778(void), f_00237798(void), f_002DE250(void), f_00331DF0(void), f_00337160(void), f_0039B7A8(void), f_0039BB28(void);
void f_0039BD68(void), f_003A5E1C(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_001B11C8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1B11DC, 0x483E80);
    Num r10 = f32(0x3F0FF4);
    f32(0x483E74) = r10;
    f32(0x483E78) = r10;
    return ret_f(r10, 0x480000);
}
DECOMP_PORT(001B11C8, kDiffFloatRet)

static void decomp_001B1200(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r4 = f32(i32(self) + 0x318);
    if (abs(r4) <= 1.1920929e-07f) return ret(0);
    f32(b) = r4;
    return ret(1);
}
DECOMP_PORT(001B1200, kDiffNoResult)

static void decomp_001B1240(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v1 = i32(self);
    f32(v1 + 0x318) = x0;
    return ret(v1);
}
DECOMP_PORT(001B1240, kDiffNoResult)

static void decomp_001B1250(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001B1250, 0)

static void decomp_001B1258(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(i32(self) + b * 4 + 0x304));
}
DECOMP_PORT(001B1258, 0)

static void decomp_001B1270(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(i32(self) + b * 4 + 0x2F0));
}
DECOMP_PORT(001B1270, 0)

static void decomp_001B1288(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(i32(self) + b * 4 + 0x2DC));
}
DECOMP_PORT(001B1288, 0)

static void decomp_001B12A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v6 = i32(v1 + 0x2D8) - 1 - b;
    int32_t v12 = v1 + (-1 >= v6 ? v6 + 5 : v6) * 0x20 + 0x238;
    return ret(u16(v12 + 0x12) == 0 ? 0 : v12);
}
DECOMP_PORT(001B12A0, 0)

static void decomp_001B12D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = 9 - b;
    int32_t v6 = 0;
    if ((uint32_t)v4 < (uint32_t)0xA) {
        int32_t v13 = i32(self) + v4 * 0x1C + 8;
        v6 = u16(v13 + 0x12) == 0 ? 0 : v13;
    }
    return ret(v6);
}
DECOMP_PORT(001B12D8, 0)

static void decomp_001B1318(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = 9 - b;
    int32_t v6 = 0;
    if ((uint32_t)v4 < (uint32_t)0xA) {
        int32_t v13 = i32(self) + v4 * 0x1C + 0x120;
        v6 = u16(v13 + 0x12) == 0 ? 0 : v13;
    }
    return ret(v6);
}
DECOMP_PORT(001B1318, 0)

static void decomp_001B1358(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v11 = call(f_0012E870, 0x1B1380, 4, 0x3FCBF8 /* "RecordMgr" */);
    int32_t v16 = call(f_00109D58, 0x1B138C, self);
    int32_t v20 = call(f_0013D4B0, 0x1B1394);
    int32_t v24 = call(f_002DE250, 0x1B139C);
    int32_t v33 = i32(0x484994);
    int32_t v34 = 0;
    int32_t v35 = v20 + v16 * 0xA;
    int32_t v37 = v24 != 0 ? v35 + 0x3E8 : v35;
    if (v33 > 0) {
        int32_t v39 = v34 * 4;
        for (;;) {
            if (i32(v39 + 0x484998) == v37) return ret(call(f_001B0AE0, 0x1B1410, v11, v34));
            ++v34;
            v39 = v34 * 4;
            if (v34 >= v33) {
                v33 = i32(0x484994);
                break;
            }
        }
    }
    call(f_00331DF0, 0x1B1404, 0x3FC918 /* "RecordFID: id %d not found (searched %d)" */, v37, v33);
    v34 = 0;
    return ret(call(f_001B0AE0, 0x1B1410, v11, v34));
}
DECOMP_PORT_INSIDE(001B1358, 0)

static void decomp_001B1428(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    if (!(0.1f < x0)) return ret_f(0.1f, 0);
    Num r8 = f32(0x484934) / x0;
    f32(self) = r8;
    return ret_f(r8, 1);
}
DECOMP_PORT(001B1428, kDiffFloatRet)

static void decomp_001B1468(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v3 = self;
    if (v3 == 0) {
        call(f_00337160, 0x1B1480, frame.sp);
        v3 = frame.sp;
    }
    return ret(((((int32_t)((uint32_t)u16(v3) % (uint32_t)0x64) * 0x20) | (u16(v3 + 4) & 0x1F)) * 0x10) | (u16(v3 + 2) & 0xF));
}
DECOMP_PORT(001B1468, 0)

static void decomp_001B14C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v1 = self & 0xFFFF;
    int32_t v2 = (int32_t)((uint32_t)v1 >> 4);
    int32_t v4 = v2 & 0x1F;
    i32(c) = v1 & 0xF;
    i32(b) = v4;
    i32(d) = (int32_t)((uint32_t)v2 >> 5);
    return ret(v4);
}
DECOMP_PORT(001B14C0, 0)

static void decomp_001B14E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3;
    if (b == 0) {
        v3 = self * 8;
    } else {
        v3 = self * 8;
        f32(b) = f32(v3 + 0xA7804);
    }
    return ret_f(f32(v3 + 0xA7800), v3 + 0xA7800);
}
DECOMP_PORT(001B14E8, kDiffFloatRet | kDiffNoResult)

static void decomp_001B1520(void) {
    const int32_t self = arg(0);
    int32_t v7 = i32(i32(0x483E8C));
    return ret_f(f32(self * 0x1C + v7 + 8), v7);
}
DECOMP_PORT(001B1520, kDiffFloatRet | kDiffNoResult)

static void decomp_001B1540(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(0x483E88);
    int32_t v5 = 0;
    if (self < i32(v1 + 0x208)) {
        int32_t v8 = i32(v1 + self * 4);
        if (v8 != 0) {
            int32_t v12 = i32(v8) + b * 8;
            v5 = (u16(v12 + 6) & 1) == 0 ? 0 : v12;
        }
    }
    return ret(v5);
}
DECOMP_PORT(001B1540, 0)

static void decomp_001B1590(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(0x483E8C);
    int32_t v6 = 0;
    if (self < i32(v3 + 4)) {
        int32_t v12 = i32(v3) + self * 0x1C;
        v6 = (u16(v12 + 0xE) & 1) == 0 ? 0 : v12;
    }
    return ret(v6);
}
DECOMP_PORT(001B1590, 0)

static void decomp_001B15D0(void) {
    return ret(i32(0x4848D8));
}
DECOMP_PORT(001B15D0, 0)

static void decomp_001B15E0(void) {
    return ret(0xA3000);
}
DECOMP_PORT(001B15E0, 0)

static void decomp_001B15F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = b * 0x10 + 0x484950;
    uint64_t v6 = u64(self);
    uint64_t v7 = u64(self + 8);
    u64(v4) = v6;
    u64(v4 + 8) = v7;
    return ret(v6);
}
DECOMP_PORT(001B15F0, 0)

static void decomp_001B1628(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = b * 0x10 + 0x484950;
    uint64_t v5 = u64(v4);
    uint64_t v6 = u64(v4 + 8);
    u64(self) = v5;
    u64(self + 8) = v6;
    return ret(v5);
}
DECOMP_PORT(001B1628, 0)

static void decomp_001B1660(void) {
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v4;
    int32_t v6;
    v4 = -1;
    v6 = 0;
    if (i32(0xA6C44) > 0) {
        if (i32(0xA3044) != 0x50) {
L1B16A8:
            for (;;) {
                ++v6;
                break;
            }
        } else {
            ++v6;
            if ((u8(0xA30B4) & 3) == self) {
                v4 = 0;
                return ret(v4);
            }
        }
        if (v6 < i32(0xA6C44)) {
            v18 = v6 * 0x78;
            if (i32(v18 + 0xA3044) != 0x50 || (u8(v18 + 0xA30B4) & 3) != self) goto L1B16A8;
            v4 = v6;
        }
    }
    return ret(v4);
}
DECOMP_PORT(001B1660, 0)

static void decomp_001B16F8(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + 0xA7400));
}
DECOMP_PORT(001B16F8, 0)

static void decomp_001B1710(void) {
    const int32_t self = arg(0);
    return ret(self * 0x78 + 0xA3044);
}
DECOMP_PORT(001B1710, 0)

static void decomp_001B1728(void) {
    return ret(i32(0xA6C44));
}
DECOMP_PORT(001B1728, 0)

static void decomp_001B1738(void) {
    Frame frame(0x30);
    i32(0x484948) = 0;
    int32_t v9 = call(f_001B0AC8, 0x1B1760, i32(0x4848D8));
    int32_t v12 = i32(0x483E88);
    i32(0x4848D8) = 0;
    if (v12 != 0) v9 = call(f_001B1900, 0x1B1774, v12, 3);
    i32(0x483E88) = 0;
    int32_t v17 = i32(0x483E8C);
    if (v17 == 0) {
        i32(0x483E8C) = 0;
    } else {
        v9 = call(f_001B1B48, 0x1B1790, v17, 3);
        i32(0x483E8C) = 0;
    }
    return ret(v9);
}
DECOMP_PORT(001B1738, kDiffNoResult)

static void decomp_001B17A8(void) {
    Frame frame(0x20);
    int32_t v5 = i32(0x484940);
    if (v5 == 0) {
        i32(0x484940) = 0;
    } else {
        call(f_0012DC38, 0x1B17CC, v5);
        i32(0x484940) = 0;
    }
    i32(0x484944) = 0;
    return ret(0x480000);
}
DECOMP_PORT(001B17A8, kDiffNoResult)

static void decomp_001B17E8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v36;
    Num r28;
    int32_t v6 = i32(b);
    Num r13 = call_f(f_001B14E8, 0x1B1808, i32(self), 0);
    Num r22 = call_f(f_001B14E8, 0x1B1818, v6, 0);
    if (r13 < 1.0f) r13 = 10000.0f;
    if (!(r22 < 1.0f)) {
        r28 = r13 - r22;
    } else {
        r22 = 10000.0f;
        r28 = r13 - 10000.0f;
    }
    Num r31 = abs(r28);
    if (!(r31 <= 1.1920929e-07f)) {
        v36 = -1;
        if (r22 < r13) v36 = 1;
    } else {
        v36 = 0;
    }
    return ret_f(r31, v36);
}
DECOMP_PORT(001B17E8, kDiffFloatRet)

static void decomp_001B18B8(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(001B18B8, kDiffNoResult)

static void decomp_001B18C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x1B18DC, self, 0, 0x31C);
    i32(self + 4) = 9;
    i32(self) = 0x31C;
    return ret(9);
}
DECOMP_PORT(001B18C0, kDiffNoResult)

static void decomp_001B1900(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v23;
    int32_t v28;
    int32_t v33;
    int32_t v38;
    int32_t v10 = 0;
    int32_t v12 = self;
    for (;;) {
        int32_t v13 = i32(v12);
        if (v13 == 0) {
            v18 = i32(v12 + 4);
        } else {
            call(f_001B1A28, 0x1B193C, v13, 3);
            i32(v12) = 0;
            v18 = i32(v12 + 4);
        }
        if (v18 == 0) {
            v23 = i32(v12 + 8);
        } else {
            call(f_001B1A28, 0x1B1954, v18, 3);
            i32(v12 + 4) = 0;
            v23 = i32(v12 + 8);
        }
        if (v23 == 0) {
            v28 = i32(v12 + 0xC);
        } else {
            call(f_001B1A28, 0x1B196C, v23, 3);
            i32(v12 + 8) = 0;
            v28 = i32(v12 + 0xC);
        }
        if (v28 == 0) {
            v33 = i32(v12 + 0x10);
        } else {
            call(f_001B1A28, 0x1B1984, v28, 3);
            i32(v12 + 0xC) = 0;
            v33 = i32(v12 + 0x10);
        }
        if (v33 == 0) {
            v10 += 5;
        } else {
            call(f_001B1A28, 0x1B199C, v33, 3);
            i32(v12 + 0x10) = 0;
            v10 += 5;
        }
        v38 = (uint32_t)v10 < (uint32_t)0x82;
        v12 += 0x14;
        if (v38 == 0) {
            if ((b & 1) == 0) return ret(v38);
            return tail(frame, f_0012DC30, self);
        }
    }
}
DECOMP_PORT(001B1900, kDiffNoResult)

static void decomp_001B19F0(void) {
    int32_t v5 = result();
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 4);
    int32_t i = 0;
    if (v1 > 0) {
        int32_t v3 = i32(self);
        for (;;) {
            v5 = i * 8 + v3;
            ++i;
            i16(v5 + 6) = 0;
            if (i >= v1) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(001B19F0, kDiffNoResult)

static void decomp_001B1A28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call(f_0012DC38, 0x1B1A50, v7);
    int32_t v13 = b & 1;
    i32(self) = 0;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001B1A28, kDiffNoResult)

static void decomp_001B1A88(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 4);
    int32_t i = 0;
    if (v11 > 0) {
        int32_t v17 = 0;
        for (;;) {
            int32_t v21 = i32(self) + v17;
            call(f_003A5FD0, 0x1B1AE8, v21, 0, 0x1C);
            f32(v21 + 8) = 86400.0f;
            i16(v21 + 0xC) = -100;
            int32_t v30 = -1;
            if (i < call(f_001BC348, 0x1B1AF4)) v30 = call(f_001BC310, 0x1B1B08, i);
            int32_t v35 = i32(self + 4);
            ++i;
            i16(v21 + 0x1A) = v30;
            v11 = i < v35;
            v17 += 0x1C;
            if (v11 == 0) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(001B1A88, kDiffNoResult)

static void decomp_001B1B48(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call(f_0012DC38, 0x1B1B70, v7);
    int32_t v13 = b & 1;
    i32(self) = 0;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001B1B48, kDiffNoResult)

static void decomp_001B1BA8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r24 = call_f_at(i32(i32(b) + 0x24), 0x1B1BF0, b, 0x3FCCC0 /* "magic_b" */, x0);
    Num r34 = call_f_at(i32(i32(b) + 0x24), 0x1B1C0C, b, 0x3FCCC8 /* "magic_c" */);
    Num r44 = call_f_at(i32(i32(b) + 0x24), 0x1B1C28, b, 0x3FCCD0 /* "magic_d" */);
    Num r54 = call_f_at(i32(i32(b) + 0x24), 0x1B1C44, b, 0x3FCCD8 /* "magic_e" */);
    f32(self + 0x24) = r24;
    int32_t v56 = i32(b);
    f32(self + 0x28) = r34;
    f32(self + 0x2C) = r44;
    f32(self + 0x30) = r54;
    f32(self + 0x44) = x0;
    i32(self + 0x48) = 0;
    i32(self + 0x4C) = 0;
    Num r71 = x0 * 4.45f;
    Num r75 = call_f_at(i32(v56 + 0x24), 0x1B1C7C, b, 0x3FCCE0 /* "frict_load1" */, v56) * r71;
    Num r78 = call_f_at(i32(i32(b) + 0x24), 0x1B1CA8, b, 0x3FCCF0 /* "frict_k1" */);
    Num r88 = call_f_at(i32(i32(b) + 0x24), 0x1B1CC4, b, 0x3FCD00 /* "frict_load2" */);
    Num r98 = call_f_at(i32(i32(b) + 0x24), 0x1B1CE0, b, 0x3FCD10 /* "frict_k2" */);
    int32_t v103 = i32(i32(b) + 0x24);
    Num r106 = (r98 - r78) / (r88 * r71 - r75);
    f32(self + 8) = r106;
    f32(self + 0xC) = r78 - r106 * r75;
    Num r115 = call_f_at(v103, 0x1B1D14, b, 0x3FCD20 /* "stiff_load1" */, v103) * r71;
    Num r122 = call_f_at(i32(i32(b) + 0x24), 0x1B1D30, b, 0x3FCD30 /* "stiff_c1" */);
    Num r129 = x0 * 255.74712f;
    Num r139 = call_f_at(i32(i32(b) + 0x24), 0x1B1D5C, b, 0x3FCD40 /* "stiff_load2" */) * r71;
    Num r146 = call_f_at(i32(i32(b) + 0x24), 0x1B1D78, b, 0x3FCD50 /* "stiff_c2" */);
    Num r149 = r122 * r129 / r115;
    int32_t v152 = i32(i32(b) + 0x24);
    Num r157 = (r146 * r129 / r139 - r149) / (r139 - r115);
    f32(self) = r157;
    f32(self + 4) = r149 - r157 * r115;
    Num r163 = call_f_at(v152, 0x1B1DB8, b, 0x3FCD60 /* "camber_stiff" */, v152);
    int32_t v164 = i32(b);
    f32(self + 0x10) = r163;
    Num r172 = call_f_at(i32(v164 + 0x24), 0x1B1DD4, b, 0x3FCD70 /* "camber_peak" */);
    Num r179 = call_f(f_0039BD68, 0x1B1DE8, Num(r172 * 0.017453294f));
    int32_t v180 = i32(b);
    f32(self + 0x48) = r179;
    Num r188 = call_f_at(i32(v180 + 0x24), 0x1B1E04, b, 0x3FCD80 /* "camber_grip" */);
    int32_t v189 = i32(b);
    f32(self + 0x4C) = r188;
    Num r197 = call_f_at(i32(v189 + 0x24), 0x1B1E20, b, 0x3FCD90 /* "long_stiff" */);
    int32_t v198 = i32(b);
    f32(self + 0x14) = r197;
    f32(self + 0x18) = call_f_at(i32(v198 + 0x24), 0x1B1E3C, b, 0x3FCDA0 /* "long_frict" */);
    f32(self + 0x34) = 0.852f;
    f32(self + 0x40) = -2.75f;
    f32(self + 0x38) = 2.3f;
    f32(self + 0x3C) = 0.51f;
    f32(self + 0x20) = 0.000026685395f;
    f32(self + 0x1C) = -1.1046586e-09f;
    return ret(self + 0x34);
}
DECOMP_PORT(001B1BA8, kDiffNoResult)

static void decomp_001B1ED0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    Num r144;
    Num r44 = f32(self + 0x10);
    Num r45 = f32(self) * (x0 * x0) + f32(self + 4) * x0;
    Num r46 = max(0.0f, f32(self + 8) * x0 + f32(self + 0xC));
    Num r51 = r46 * f32(self + 0x18) * x4;
    Num r52 = r45 * f32(self + 0x14) * x4;
    Num r54 = x2;
    if (x1 < 0.0f) r54 = -x2;
    Num r57 = f32(self + 0x48);
    Num r58 = -r57;
    if (r54 < r58) r54 = r58;
    if (r57 < r54) r54 = r57;
    Num r72 = r46 * x4 * (f32(self + 0x4C) * r54 / r57 + 1.0f);
    Num r73 = r72 * x0;
    Num r74 = r45 * r44 * x4 * x2 / r73;
    if (0.9f < r74) r74 = 0.9f;
    if (r74 < -0.9f) r74 = -0.9f;
    Num r83 = -1.0f;
    if (0.0f < x1) r83 = 1.0f;
    Num r84 = r74 * r83;
    Num r90 = r52 * x3 / (r51 * x0);
    Num r91 = r45 * x1 / r73 / (1.0f - r84);
    Num r95 = sqrt(r90 * r90 + r91 * r91);
    Num r99 = call_f(f_0039B7A8, 0x1B2078, Num(f32(self + 0x24) * r95));
    Num r100 = f32(self + 0x24);
    Num r101 = f32(self + 0x30);
    Num r110 = call_f(f_0039B7A8, 0x1B209C, Num(r100 * ((1.0f - r101) * r95 + r101 / r100 * r99)));
    Num r115 = call_f(f_0039BD68, 0x1B20A8, Num(f32(self + 0x28) * r110));
    Num r124 = f32(self + 0x2C) * r115;
    Num r125 = r45 * r51 / (r52 * r72);
    if (abs(r95) <= 6.2831855f && !(abs(r125 - 1.0f) <= 1.1920929e-07f)) {
        r144 = (r125 + 1.0f) * 0.5f - (1.0f - r125) * (call_f(f_0039BB28, 0x1B2114, Num(r95 * 0.5f)) * 0.5f);
    } else {
        r144 = 1.0f;
    }
    Num r151 = 1.0f;
    Num r155 = sqrt(x3 * x3 + r144 * r144 * (x1 * x1));
    int32_t v158 = 0;
    if (!(abs(r155) <= 1.1920929e-07f)) {
        r151 /= r155;
    } else {
        v158 = 1;
    }
    Num r188 = max(r95 * 0.6666667f - 1.0f, 0.0f);
    f32(c) = r188;
    f32(b + 4) = x0;
    f32(b + 8) = r124 * x3 * r151 * x0 * r51;
    f32(b) = (r144 * r151 * (x1 * r124) * (1.0f - r84) + r74) * x0 * r72;
    return ret_f(r188, v158);
}
DECOMP_PORT(001B1ED0, kDiffFloatRet)

static void decomp_001B2238(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v4;
    int32_t v9;
    int32_t v79;
    int32_t v19;
    int32_t v20;
    int32_t v83;
    int32_t v22;
    Num r88;
    int32_t v46;
    int32_t v48;
    v4 = 0;
    v9 = 0;
    v19 = i32(0x484E50);
    for (;;) {
        v20 = i32(v19 + 0x50);
        if (v20 <= 0) {
            v9 = v9 == 0 ? v19 : v9;
        } else {
            v22 = v19 + 0x64;
            if (i32(v19 + 0x60) != self) goto L1B2324;
            if (!(abs(f32(v19 + 0x54) - x0) <= 1.1920929e-07f)) {
                v22 = v19 + 0x64;
                goto L1B2324;
            }
            if (!(abs(f32(v19 + 0x58) - x1) <= 1.1920929e-07f)) {
                v22 = v19 + 0x64;
                goto L1B2324;
            }
            if (abs(f32(v19 + 0x5C) - x2) <= 1.1920929e-07f) {
                v46 = v19;
                i32(v19 + 0x50) = v20 + 1;
                break;
            }
        }
        v22 = v19 + 0x64;
L1B2324:
        v48 = i32(v22 + 0x50);
        if (v48 <= 0) {
            v9 = v9 == 0 ? v22 : v9;
        } else {
            if (i32(v22 + 0x60) != self) {
                v4 += 2;
                goto L1B23D0;
            }
            if (!(abs(f32(v22 + 0x54) - x0) <= 1.1920929e-07f)) {
                v4 += 2;
                goto L1B23D0;
            }
            if (!(abs(f32(v22 + 0x58) - x1) <= 1.1920929e-07f)) {
                v4 += 2;
                goto L1B23D0;
            }
            if (abs(f32(v22 + 0x5C) - x2) <= 1.1920929e-07f) {
                v46 = v22;
                i32(v22 + 0x50) = v48 + 1;
                break;
            }
        }
        v4 += 2;
L1B23D0:
        v19 += 0xC8;
        if (v4 >= 0x80) {
            if (v9 != 0) {
                v79 = i32(self);
            } else {
                call(f_00331DF0, 0x1B23F4, 0x3FCDC0 /* "tire: out of tires! increase MAX_TIRES (%d)" */, 0x20, v4, x0, x1, x2);
                v79 = i32(self);
            }
            f32(v9 + 0x58) = x1;
            f32(v9 + 0x5C) = x2;
            v83 = i32(v79 + 0x24);
            f32(v9 + 0x54) = x0;
            i32(v9 + 0x60) = self;
            i32(v9 + 0x50) = 1;
            r88 = call_f_at(v83, 0x1B2424, self, 0x3FCDF0 /* "ref_width" */, 1);
            call(f_001B1BA8, 0x1B2434, v9, self, Num(x0 / r88));
            v46 = v9;
            break;
        }
    }
    return ret(v46);
}
DECOMP_PORT(001B2238, 0)

static void decomp_001B2458(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x1B246C, 0x484E48));
}
DECOMP_PORT(001B2458, 0)

static void decomp_001B2478(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x50);
    i32(self + 0x50) = v1 - 1;
    return ret(v1 - 1);
}
DECOMP_PORT(001B2478, 0)

static void decomp_001B2488(void) {
    Frame frame(0x20);
    int32_t v6 = result();
    int32_t v5 = i32(0x484E50);
    if (v5 == 0) {
        i32(0x484E50) = 0;
    } else {
        v6 = call(f_0012DC38, 0x1B24AC, v5);
        i32(0x484E50) = 0;
    }
    return ret(v6);
}
DECOMP_PORT(001B2488, kDiffNoResult)

static void decomp_001B24C0(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E7D0, 0x1B24DC, 0x3200, 0x3FCDB0 /* "tire_list" */);
    i32(0x484E50) = v7;
    int32_t v11 = 0x7F;
    int32_t v12 = v7 + 0x31EC;
    for (;;) {
        i32(v12) = 0;
        v11 -= 0x10;
        i32(v12 - 0x64) = 0;
        i32(v12 - 0xC8) = 0;
        i32(v12 - 0x12C) = 0;
        i32(v12 - 0x190) = 0;
        i32(v12 - 0x1F4) = 0;
        i32(v12 - 0x258) = 0;
        i32(v12 - 0x2BC) = 0;
        i32(v12 - 0x320) = 0;
        i32(v12 - 0x384) = 0;
        i32(v12 - 0x3E8) = 0;
        i32(v12 - 0x44C) = 0;
        i32(v12 - 0x4B0) = 0;
        i32(v12 - 0x514) = 0;
        i32(v12 - 0x578) = 0;
        i32(v12 - 0x5DC) = 0;
        v12 -= 0x640;
        if (v11 < 0) return ret(v12);
    }
}
DECOMP_PORT(001B24C0, kDiffNoResult)

static void decomp_001B2550(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r33;
    int32_t v31;
    Num r15 = call_f(f_0039B7A8, 0x1B257C, Num(f32(self + 0x34) * x0));
    Num r16 = f32(self + 0x34);
    Num r17 = f32(self + 0x40);
    Num r28 = call_f(f_0039B7A8, 0x1B25A8, Num(r16 * ((1.0f - r17) * x0 + r17 / r16 * r15)));
    call(f_0039BD68, 0x1B25B4, Num(f32(self + 0x38) * r28));
    v31 = result();
    r33 = result_f();
    return ret_f(f32(self + 0x3C) * r33, v31);
}
DECOMP_PORT(001B2550, kDiffFloatRet)

static void decomp_001B25D8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r33;
    int32_t v31;
    Num r15 = call_f(f_0039B7A8, 0x1B2604, Num(f32(self + 0x24) * x0));
    Num r16 = f32(self + 0x24);
    Num r17 = f32(self + 0x30);
    Num r28 = call_f(f_0039B7A8, 0x1B2630, Num(r16 * ((1.0f - r17) * x0 + r17 / r16 * r15)));
    call(f_0039BD68, 0x1B263C, Num(f32(self + 0x28) * r28));
    v31 = result();
    r33 = result_f();
    return ret_f(f32(self + 0x2C) * r33, v31);
}
DECOMP_PORT(001B25D8, kDiffFloatRet)

static void decomp_001B2660(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v10
    return ret_f(max(0.0f, f32(self + 8) * x0 + f32(self + 0xC)) * f32(self + 0x18));
}
DECOMP_PORT(001B2660, kDiffFloatRet)

static void decomp_001B2688(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v8
    return ret_f(max(0.0f, f32(self + 0x1C) * x0 + f32(self + 0x20)));
}
DECOMP_PORT(001B2688, kDiffFloatRet)

static void decomp_001B26A8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v8
    return ret_f(max(0.0f, f32(self + 8) * x0 + f32(self + 0xC)));
}
DECOMP_PORT(001B26A8, kDiffFloatRet)

static void decomp_001B26C8(void) {
    const int32_t self = arg(0);
    const Num x1 = arg_f(1);
    Num x2 = arg_f(2);
    // reads register 2 on entry: v15
    if (x1 < 0.0f) x2 = -x2;
    Num r5 = f32(self + 0x48);
    Num r6 = -r5;
    if (x2 < r6) x2 = r6;
    if (r5 < x2) x2 = r5;
    return ret_f(f32(self + 0x4C) * x2 / r5 + 1.0f);
}
DECOMP_PORT(001B26C8, kDiffFloatRet)

static void decomp_001B2728(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v10
    return ret_f((f32(self) * (x0 * x0) + f32(self + 4) * x0) * f32(self + 0x10));
}
DECOMP_PORT(001B2728, kDiffFloatRet)

static void decomp_001B2750(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v10
    return ret_f((f32(self) * (x0 * x0) + f32(self + 4) * x0) * f32(self + 0x14));
}
DECOMP_PORT(001B2750, kDiffFloatRet)

static void decomp_001B2778(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v8
    return ret_f(f32(self) * (x0 * x0) + f32(self + 4) * x0);
}
DECOMP_PORT(001B2778, kDiffFloatRet)

static void decomp_001B2798(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    // reads register 2 on entry: v12
    Num r2 = x1 / x0;
    Num r8 = (x3 / x2 - r2) / (x2 - x0);
    f32(self + 0x1C) = r8;
    f32(self + 0x20) = r2 - r8 * x0;
    return;
}
DECOMP_PORT(001B2798, 0)

static void decomp_001B27C0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    // reads register 2 on entry: v12
    Num r2 = x1 / x0;
    Num r8 = (x3 / x2 - r2) / (x2 - x0);
    f32(self) = r8;
    f32(self + 4) = r2 - r8 * x0;
    return;
}
DECOMP_PORT(001B27C0, 0)

static void decomp_001B27E8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    // reads register 2 on entry: v10
    Num r6 = (x3 - x1) / (x2 - x0);
    f32(self + 8) = r6;
    f32(self + 0xC) = x1 - r6 * x0;
    return;
}
DECOMP_PORT(001B27E8, 0)

static void decomp_001B2808(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    // reads register 2 on entry: v6
    f32(self + 0x34) = x0;
    f32(self + 0x40) = x3;
    f32(self + 0x38) = x1;
    f32(self + 0x3C) = x2;
    return;
}
DECOMP_PORT(001B2808, 0)

static void decomp_001B2820(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    f32(self + 0x24) = x0;
    f32(self + 0x30) = x3;
    f32(self + 0x28) = x1;
    f32(self + 0x2C) = x2;
    f32(self + 0x4C) = 0.0f;
    f32(self + 0x44) = 1.0f;
    f32(self + 0x48) = 0.0f;
    return ret_f(1.0f, self + 0x24);
}
DECOMP_PORT(001B2820, kDiffFloatRet)

static void decomp_001B2850(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x98) = 0x3FCE48;
    return tail(f_0017DA48, self, b);
}
DECOMP_PORT(001B2850, 0)

// DetachedWheelPoolReset
static void decomp_001B2868(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0017B470, 0x1B2898, self, b);
    Num r17 = f32(b + 0x1C);
    Num r19 = f32(b + 0x20);
    Num r26 = f32(b + 0x18);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x10) = 0;
    f32(frame.sp + 0x14) = -200.0f;
    Num r34 = f32(b + 0x24);
    i32(frame.sp + 0x18) = 0;
    call(f_0017AF58, 0x1B2900, self, frame.sp + 0x10);
    int32_t v42 = call(f_0012E870, 0x1B2910, 0x50, 0x3FCE38 /* "wheel-volume" */);
    int32_t v52 = call(f_001A1668, 0x1B2930, v42, self + 0x64, frame.sp, self, Num(r19 * r19 * (r17 * 175.19684f)), r34, Num(r26 * 0.0254f));
    call(f_0017B050, 0x1B293C, self, v52);
    int32_t v62 = i32(0x484EA8);
    i32(self + 0x1D4) = 1;
    i32(self + 0x1DC) = 0;
    int32_t v65 = v62 * 4 + 0x484E68;
    i32(v65) = self;
    i32(0x484EA8) = v62 + 1;
    return ret(v65);
}
DECOMP_PORT_INSIDE(001B2868, 0)

static void decomp_001B2990(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x1E8);
    if (v11 != 0) {
        call(f_0017BBC0, 0x1B29C8, self);
        if (f32(self + 0x8C) < -500.0f) f32(self + 0x8C) = -500.0f;
        v11 = self + 0x110;
        f32(self + 0x110) = f32(self + 0x110) * 0.9999666f;
        f32(v11 + 4) = f32(v11 + 4) * 0.9999666f;
        f32(v11 + 8) = f32(v11 + 8) * 0.9999666f;
        f32(self + 0x104) = f32(self + 0x104) * 0.99966633f;
        f32(self + 0x108) = f32(self + 0x108) * 0.99966633f;
        f32(self + 0x10C) = f32(self + 0x10C) * 0.99966633f;
        Num r44 = f32(v11 + 8);
        Num r45 = f32(self + 0x110);
        Num r46 = f32(v11 + 4);
        Num r50 = sqrt(r45 * r45 + r46 * r46 + r44 * r44);
        if (0.01f < r50) {
            i32(frame.sp + 0x10) = 0;
            f32(frame.sp + 0x14) = 1.0f;
            Num r55 = f32(self + 0x68);
            i32(frame.sp + 0x18) = 0;
            Num r56 = f32(self + 0x6C);
            Num r57 = f32(frame.sp + 0x18);
            Num r58 = f32(frame.sp + 0x14);
            Num r59 = f32(self + 0x64);
            Num r62 = f32(frame.sp + 0x10);
            f32(frame.sp) = r55 * r57 - r56 * r58;
            f32(frame.sp + 4) = r56 * r62 - r59 * r57;
            f32(frame.sp + 8) = r59 * r58 - r55 * r62;
            Num r67 = f32(frame.sp);
            Num r69 = f32(frame.sp + 4);
            Num r71 = f32(frame.sp + 8);
            Num r83 = r55 * 13.5725f / max(sqrt(r67 * r67 + r69 * r69 + r71 * r71), 1.0f);
            f32(frame.sp + 8) = r71 * r83;
            f32(frame.sp) = r67 * r83;
            f32(frame.sp + 4) = r69 * r83;
            call(f_0017D860, 0x1B2B3C, self, frame.sp);
            Num r90 = f32(self + 0x10C);
            Num r92 = f32(self + 0x108);
            Num r94 = f32(self + 0x64);
            Num r95 = f32(self + 0x104);
            Num r96 = f32(self + 0x68);
            Num r97 = f32(self + 0x6C);
            i32(frame.sp + 0x10) = 0;
            i32(frame.sp + 0x18) = 0;
            f32(frame.sp + 0x14) = (r94 * r95 + r96 * r92 + r97 * r90) / r50 * 100.0f;
            call(f_0017D860, 0x1B2B88, self, frame.sp + 0x10);
            int32_t v110 = i32(self + 0x90);
            u64(frame.sp + 0x10) = u64(self + 0x88);
            i32(frame.sp + 0x18) = v110;
            v11 = call(f_00212600, 0x1B2BAC, self + 0x94, frame.sp + 0x10);
            if (v11 != 0) return ret(v11);
        }
        f32(self + 0x8C) = -500.0f;
    }
    return ret(v11);
}
DECOMP_PORT(001B2990, 0)

static void decomp_001B2BE8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1B2BFC, 0x484E60);
    Num r10 = f32(0x3F0FF4);
    f32(0x484E58) = r10;
    f32(0x484E5C) = r10;
    return ret_f(r10, 0x480000);
}
DECOMP_PORT(001B2BE8, kDiffFloatRet)

static void decomp_001B2C20(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    int32_t v45;
    int32_t v24 = call_at(i32(i32(self + 0x98) + 0x28), 0x1B2C64, self, b, c, d, e, x0);
    int32_t v27 = i32(self + 0x98);
    i32(d) = v24;
    i32(e) = call_at(i32(v27 + 0x28), 0x1B2C7C, self, c);
    if (u8(b) != 0 && u8(c) != 0) {
        i32(self + 0x1E8) = 1;
        v45 = call(f_0017D4C0, 0x1B2CB8, self, b + 1, c + 1, frame.sp, frame.sp + 4, x0);
    } else {
        v45 = self + 0x104;
        i32(self + 0x104) = 0;
        f32(self + 0x8C) = -500.5f;
        i32(v45 + 8) = 0;
        i32(self + 0x1E8) = 0;
        i32(v45 + 4) = 0;
    }
    return ret(v45);
}
DECOMP_PORT(001B2C20, 0)

static void decomp_001B2D08(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    i8(b) = u8(self + 0x1E8);
    if (i32(self + 0x1E8) == 0) {
        v11 = 1;
    } else {
        v11 = call(f_0017D470, 0x1B2D2C, self, b + 1) + 1;
    }
    return ret(v11);
}
DECOMP_PORT(001B2D08, 0)

static void decomp_001B2D40(void) {
    const int32_t b = arg(1);
    return ret(u8(b) == 0 ? 1 : 0x1F);
}
DECOMP_PORT(001B2D40, 0)

static void decomp_001B2D58(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_0017AF80, 0x1B2D84, self, b);
    int32_t v20 = i32(c + 8);
    u64(self + 0x104) = u64(c);
    i32(self + 0x10C) = v20;
    int32_t v22 = i32(d + 8);
    u64(self + 0x110) = u64(d);
    i32(self + 0x118) = v22;
    int32_t v24 = u16(e);
    i16(self + 0x94) = v24;
    return ret(v24);
}
DECOMP_PORT(001B2D58, kDiffNoResult)

// DetachedWheelPoolFreeAll
static void decomp_001B2DD8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_0017B530, 0x1B2DF0, self);
    i32(self + 0x1DC) = 0;
    i32(self + 0x1E8) = 0;
    f32(frame.sp + 4) = -500.0f;
    i32(frame.sp) = 0;
    i32(frame.sp + 8) = 0;
    call(f_0017AF58, 0x1B2E1C, self, frame.sp);
    int32_t v18 = i32(self + 0x24);
    i32(self + 0x20) = v18;
    if (v18 > 0) {
        int32_t v19 = i32(self + 0x10);
        if (v19 != 0) {
            call_at(i32(i32(v19 + 0x1C) + 0x24), 0x1B2E44, v19);
            f32(v19 + 0x20) = 1.0f;
        }
    }
    i32(0x484EAC) = 0;
    i32(self + 0x20) = 0;
    return ret(0x480000);
}
DECOMP_PORT(001B2DD8, 0)

// DetachedWheelPhobUpdate
static void decomp_001B2E78(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v29;
    call(f_0017AEB8, 0x1B2E8C);
    Num r10 = f32(self + 0x1DC);
    Num r11 = f32(kRaceClock);
    int32_t v13 = 0;
    if (r10 < r11 && r11 < r10 + 40.0f) v13 = 1;
    Num r21 = -499.5f;
    i32(self + 0x1E8) = v13;
    if (f32(self + 0x8C) <= -499.5f) i32(self + 0x1E8) = 0;
    if (i32(self + 0x1E8) == 0) {
        v29 = 0;
    } else {
        r21 = r10 + 0.3f;
        if (r21 <= r11) {
            v29 = i32(self + 0x24);
        } else {
            v29 = 0;
        }
    }
    i32(self + 0x20) = v29;
    return ret_f(r21, v29);
}
DECOMP_PORT(001B2E78, kDiffFloatRet)

static void decomp_001B2F40(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_0017B020, 0x1B2F5C, self, b);
    uint64_t v13 = u64(self + 0x3C);
    uint64_t v14 = u64(self + 0x44);
    uint64_t v15 = u64(self + 0x4C);
    u64(v9) = u64(self + 0x34);
    u64(v9 + 8) = v13;
    u64(v9 + 0x10) = v14;
    u64(v9 + 0x18) = v15;
    uint64_t v17 = u64(self + 0x5C);
    u64(v9 + 0x20) = u64(self + 0x54);
    u64(v9 + 0x28) = v17;
    int32_t v23 = b + i32(self + 4);
    Num r24 = f32(self + 0x110);
    i32(v23 + 0x34) = i32(self + 0x1E0);
    Num r25 = f32(self + 0x64);
    Num r26 = f32(self + 0x118);
    Num r27 = f32(self + 0x6C);
    Num r29 = f32(self + 0x114);
    Num r30 = f32(self + 0x68);
    int32_t v31 = i32(self + 0x1E4);
    int32_t v35 = u16(self + 0x94);
    i32(v23 + 0x40) = i32(self + 0x1E8);
    i32(v23 + 0x38) = v31;
    f32(v23 + 0x3C) = r24 * r25 + r29 * r30 + r26 * r27;
    i16(v9 + 0x30) = v35;
    return ret_f(r30, v9);
}
DECOMP_PORT(001B2F40, kDiffFloatRet)

static void decomp_001B3028(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0017D898, 0x1B303C, self);
    i32(self + 0x1E4) = 0;
    i32(self + 0x98) = 0x3FCE48;
    i32(self + 0x1E0) = 0;
    i32(self + 0x1DC) = 0;
    return ret(self);
}
DECOMP_PORT(001B3028, 0)

static void decomp_001B31A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v4
    f32(self + 0x1DC) = x0;
    i32(self + 0x1E0) = b;
    i32(self + 0x1E4) = c;
    return;
}
DECOMP_PORT(001B31A8, 0)

static void decomp_001B31B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v3 = i32(0x3CE90C);
    if (v3 == 0) return ret(v3);
    return tail(f_001B3670, v3, self, b, c, x0);
}
DECOMP_PORT(001B31B8, 0)

static void decomp_001B31E8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00185470, 0x1B3204, self, b);
    int32_t v12 = i32(b + 0xE8);
    int32_t v14 = i32(self + 0x1DC);
    i32(0x3CE90C) = self;
    i32(self + 0x1C38) = v12;
    i32(self + 0x1C3C) = v14;
    int32_t v19 = call(f_0012E7D0, 0x1B3230, 0x25800, 0x3FCED0 /* "GCar::frame.tab[]" */);
    int32_t v25 = 0x946;
    for (;;) {
        v25 -= 0x19;
        if (v25 == -1) {
            i32(self + 0x1C68) = v19;
            i8(self + 0x1C70) = 2;
            call(f_001B37C0, 0x1B3270, self);
            int32_t driver = call(f_001BBEE8, 0x1B3278, 0);
            int32_t v39 = call_at(i32(i32(driver) + 0x18), 0x1B328C, driver);
            int32_t v42 = i32(v39 + 0x2C);
            i16(frame.sp + 0x40) = -1;
            int32_t v45 = i32(v42 + 0x20);
            call(f_001D8F58, 0x1B32A8, frame.sp, v45, v45 + 8);
            uint64_t v51 = u64(frame.sp + 8);
            uint64_t v52 = u64(frame.sp + 0x10);
            uint64_t v53 = u64(frame.sp + 0x18);
            u64(self + 0x1C08) = u64(frame.sp);
            u64(self + 0x1C10) = v51;
            u64(self + 0x1C18) = v52;
            u64(self + 0x1C20) = v53;
            uint64_t v54 = u64(frame.sp + 0x20);
            uint64_t v55 = u64(frame.sp + 0x28);
            u64(self + 0x1C28) = v54;
            u64(self + 0x1C30) = v55;
            i32(self + 0x20) = 0;
            return ret(v54);
        }
    }
}
DECOMP_PORT(001B31E8, 0)

static void decomp_001B3320(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00187210, 0x1B3334, self);
    return tail(frame, f_001B37C0, self);
}
DECOMP_PORT(001B3320, 0)

static void decomp_001B3348(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x98) = 0x3FCEE8;
    int32_t v12 = i32(self + 0x1C68);
    i32(0x3CE90C) = 0;
    if (v12 != 0) {
        call(f_0012DC38, 0x1B3384, v12);
        i32(self + 0x1C68) = 0;
    }
    return tail(frame, f_00187168, self, b);
}
DECOMP_PORT(001B3348, 0)

static void decomp_001B33A8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v134;
    int32_t v8;
    int32_t v15;
    int32_t v16;
    int32_t v21;
    Num r24;
    int32_t v26;
    int32_t v36;
    int32_t v40;
    int32_t car;
    Num r77;
    Num r79;
    Num r80;
    Num r81;
    Num r85;
    Num r87;
    int32_t v96;
    int32_t v104;
    int32_t v122;
    int32_t v123;
    v8 = call(f_001BC2C0, 0x1B33C4, i32(self + 0x1C38));
    if (v8 != i32(self + 0x1C44)) {
        v15 = i32(self + 0x1C64);
        v16 = i32(kRaceTick);
        i32(self + 0x1C44) = v8;
        i32(self + 0x1C4C) = 0 >= v16 - 1 ? 0 : v16 - 1;
        if (v15 != 0) {
            v21 = i32(self + 0x1C60);
            i32(self + 0x1C3C) = i32(self + 0x1C5C);
            r24 = f32(self + 0x1C54);
            i32(self + 0x1C50) = i32(v21 + 4);
            i32(self + 0x1C48) = i32(v21);
            v26 = i32(v21 + 8);
            i32(self + 0x1C6C) = v26;
            call(f_003A5E1C, 0x1B3428, i32(self + 0x1C68), v15, v26 * 0x40);
            f32(self + 0x1C54) = r24;
            i32(self + 0x1C58) = i32(self + 0x1C48);
            i32(self + 0x1C64) = 0;
        }
        if (i32(self + 0x1C44) < 0) {
            v36 = i32(self + 0x260);
        } else if (i32(self + 0x1C6C) == 0) {
            v36 = i32(self + 0x260);
        } else {
            i8(self + 0x1C71) = u8(self + 0x1C71) | 1;
            v36 = i32(self + 0x260);
        }
        v40 = call_at(i32(i32(v36) + 0x18), 0x1B3470, v36);
        if (v40 != 0) call(f_0013B850, 0x1B3480, v40);
        call(f_00212778, 0x1B3488, self + 0x94);
    }
    if (((u8(self + 0x1C71) ^ 1) & 1) != 0) {
        i32(self + 0x104) = 0;
        i32(self + 0x10C) = 0;
        i32(self + 0x108) = 0;
        i32(self + 0x110) = 0;
        i32(self + 0x118) = 0;
        i32(self + 0x114) = 0;
        call(f_0017AF80, 0x1B34C4, self, self + 0x1C08);
    }
    if (call(f_001BC328, 0x1B34CC, i32(self + 0x1C38)) == 0) {
        if (i32(self + 0x1C74) == 0) {
            v96 = u8(self + 0x1C71);
            goto L1B3574;
        }
        car = call(f_00179A08, 0x1B34F4, i32(self + 0x1C38));
        r77 = f32(self + 0x8C);
        r79 = f32(car + 0x88) - f32(self + 0x88);
        r80 = f32(self + 0x90);
        r81 = f32(self + 0x7C);
        f32(frame.sp) = r79;
        r85 = f32(car + 0x8C) - r77;
        f32(frame.sp + 4) = r85;
        r87 = f32(car + 0x90) - r80;
        f32(frame.sp + 8) = r87;
        if (!(r79 * r81 + r85 * f32(self + 0x80) + r87 * f32(self + 0x84) < -10.0f)) {
            v96 = u8(self + 0x1C71);
            goto L1B3574;
        }
        i32(self + 0x1C4C) = i32(self + 0x1C4C) + 1;
    } else {
        i8(self + 0x1C71) = u8(self + 0x1C71) & 0xFC;
    }
    v96 = u8(self + 0x1C71);
L1B3574:
    if ((v96 & 1) != 0) {
        v104 = i32(kRaceTick) - i32(self + 0x1C4C) - i32(self + 0x1C50);
        i8(self + 0x1C71) = v96 & 0xFD;
        if (v104 < 0) {
            v123 = i32(self + 0x1C68);
        } else {
            if (i32(self + 0x1C44) > 0) {
                if (v104 >= i32(self + 0x1C48)) {
                    call(f_001BF810, 0x1B35E8, self, i32(self + 0x1C68), 0, i32(self + 0x1C6C));
                    v122 = i32(self + 0x1DC);
                    goto L1B3608;
                }
                call(f_001BF810, 0x1B35C8, self, i32(self + 0x1C68), v104, i32(self + 0x1C6C));
                i8(self + 0x1C71) = u8(self + 0x1C71) | 2;
                goto L1B3604;
            }
            v123 = i32(self + 0x1C68);
        }
        call(f_001BF810, 0x1B3604, self, v123, 0, i32(self + 0x1C6C));
    }
L1B3604:
    v122 = i32(self + 0x1DC);
L1B3608:
    call(f_001E0730, 0x1B3610, v122, self + 0x64);
    v134 = i32(self + 0x260);
    return ret(call_at(i32(i32(v134) + 0xC), 0x1B3624, v134));
}
DECOMP_PORT(001B33A8, 0)

static void decomp_001B3638(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1B364C, 0x484EB8);
    Num r10 = f32(0x3F0FF4);
    f32(0x484EB0) = r10;
    f32(0x484EB4) = r10;
    return ret_f(r10, 0x480000);
}
DECOMP_PORT(001B3638, kDiffFloatRet)

static void decomp_001B3670(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    int32_t v1 = i32(b);
    f32(self + 0x1C54) = x0;
    i32(self + 0x1C58) = v1;
    i32(self + 0x1C60) = b;
    i32(self + 0x1C64) = c;
    i32(self + 0x1C5C) = d;
    return ret(v1);
}
DECOMP_PORT(001B3670, 0)

static void decomp_001B3690(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    i32(self + 0x1C3C) = d;
    i32(self + 0x1C50) = i32(b + 4);
    i32(self + 0x1C48) = i32(b);
    int32_t v17 = i32(b + 8);
    i32(self + 0x1C6C) = v17;
    int32_t v19 = call(f_003A5E1C, 0x1B36D8, i32(self + 0x1C68), c, v17 * 0x40);
    f32(self + 0x1C54) = x0;
    i32(self + 0x1C58) = i32(self + 0x1C48);
    return ret(v19);
}
DECOMP_PORT(001B3690, kDiffNoResult)

static void decomp_001B36F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v11;
    if ((u8(self + 0x1C70) & 2) == 0) {
        call(f_0017AEB8, 0x1B3730);
        v11 = u8(self + 0x1C70);
    } else {
        call(f_00188FB0, 0x1B3720, self);
        v11 = u8(self + 0x1C70);
    }
    int32_t v16 = u8(self + 0x1C71);
    int32_t v19 = v11 & (v16 ^ v11) & 2;
    if (v19 == 0) {
        i8(self + 0x1C70) = v16;
    } else {
        v19 = call(f_00237798, 0x1B3754, i32(self + 0x1DC));
        i8(self + 0x1C70) = u8(self + 0x1C71);
    }
    return ret(v19);
}
DECOMP_PORT(001B36F8, 0)

static void decomp_001B3770(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v8 = u8(self + 0x1C71);
    call(f_0018A068, 0x1B3794, self, b, c, frame.sp, frame.sp, x0);
    i8(self + 0x1C71) = v8;
    i32(self + 0x110) = 0;
    i32(self + 0x118) = 0;
    i32(self + 0x114) = 0;
    return ret(self + 0x110);
}
DECOMP_PORT(001B3770, kDiffNoResult)

static void decomp_001B37C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    Num r21;
    i8(self + 0x1C71) = 0;
    int32_t v10 = call(f_00118DF8, 0x1B37E8, frame.sp + 0x10, frame.sp, frame.sp + 0x14, frame.sp + 0x18);
    Num r13 = f32(frame.sp + 0x10);
    if (v10 == 0) {
        i32(self + 0x1C6C) = 0;
        i32(self + 0x1C48) = 0x12D687;
        f32(frame.sp + 0x10) = 99999.9f;
        i32(self + 0x1C50) = 0;
        r21 = f32(frame.sp + 0x10);
    } else {
        call(f_001B3690, 0x1B3804, self, frame.sp, i32(frame.sp + 0x14), i32(frame.sp + 0x18), r13);
        r21 = f32(frame.sp + 0x10);
    }
    int32_t v28 = i32(self + 0x1C48);
    i32(self + 0x1C44) = -1;
    f32(self + 0x1C54) = r21;
    i32(self + 0x1C58) = v28;
    i32(self + 0x1C60) = 0;
    i32(self + 0x1C64) = 0;
    return ret(v28);
}
DECOMP_PORT(001B37C0, 0)

static void decomp_001B3860(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0018A608, 0x1B387C, self, b);
    i8(b + 0x40) = u8(self + 0x1C3C);
    i8(b + 0x41) = u8(self + 0x1C71);
    return ret(0x42);
}
DECOMP_PORT(001B3860, 0)

static void decomp_001B38A8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    call(f_0018A068, 0x1B38D4, self, b, c, d, e, x0);
    i32(self + 0x1C3C) = i8(b + 0x40);
    int32_t v23 = u8(b + 0x41);
    i8(self + 0x1C71) = v23;
    i32(e) = 0x42;
    i32(d) = 0x42;
    return ret(v23);
}
DECOMP_PORT(001B38A8, 0)

static void decomp_001B3910(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = b + i32(self + 4);
    call(f_00189380, 0x1B3934, self, b);
    call(f_0018A938, 0x1B393C, v10 + 0x25C);
    i32(v10 + 0xBCC) = i32(self + 0x1C3C);
    int32_t v21 = (u8(self + 0x1C71) ^ 1) & 1;
    if (v21 == 0) {
        i32(v10 + 0xD0) = 0;
    } else {
        i32(v10 + 0x34) = 0;
        i32(v10 + 0x38) = 0;
        i32(v10 + 0xD0) = 0;
    }
    i32(v10 + 0x1E4) = 0;
    i32(v10 + 0x188) = 0;
    i32(v10 + 0x12C) = 0;
    return ret(v21);
}
DECOMP_PORT(001B3910, 0)

static void decomp_001B3988(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00185390, 0x1B399C, self);
    i32(self + 0x1C74) = 0;
    i32(self + 0x98) = 0x3FCEE8;
    return ret(self);
}
DECOMP_PORT(001B3988, 0)

static void decomp_001B39C0(void) {
    return ret(0x42);
}
DECOMP_PORT(001B39C0, 0)

static void decomp_001B39C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r4 = f32(b + 8);
    Num r5 = f32(b + 4);
    Num r6 = -r4;
    Num r7 = f32(b + 0x10);
    Num r8 = f32(b + 0x14);
    Num r10 = f32(b + 0x18);
    Num r12 = r5 * r8;
    Num r13 = f32(b + 0xC);
    Num r14 = r6 * r7;
    Num r15 = f32(b + 0x1C);
    Num r16 = r4 * r13;
    Num r17 = f32(b);
    Num r19 = f32(b + 0x20);
    Num r21 = r17 * r8;
    Num r27 = r17 * r7;
    Num r46 = r14 * r10 + r12 * r10 + r16 * r15 - r21 * r15 - r5 * r13 * r19 + r27 * r19;
    f32(frame.sp) = (-r8 * r15 + r7 * r19) / r46;
    f32(frame.sp + 4) = (r4 * r15 - r5 * r19) / r46;
    f32(frame.sp + 0x20) = (-r5 * r13 + r27) / r46;
    f32(frame.sp + 8) = (r14 + r12) / r46;
    f32(frame.sp + 0xC) = (r8 * r10 - r13 * r19) / r46;
    f32(frame.sp + 0x10) = (r6 * r10 + r17 * r19) / r46;
    f32(frame.sp + 0x14) = (r16 - r21) / r46;
    f32(frame.sp + 0x18) = (-r7 * r10 + r13 * r15) / r46;
    f32(frame.sp + 0x1C) = (r5 * r10 - r17 * r15) / r46;
    uint64_t v67 = u64(frame.sp + 8);
    uint64_t v68 = u64(frame.sp + 0x10);
    uint64_t v69 = u64(frame.sp + 0x18);
    u64(self) = u64(frame.sp);
    u64(self + 8) = v67;
    u64(self + 0x10) = v68;
    u64(self + 0x18) = v69;
    int32_t v71 = i32(frame.sp + 0x20);
    i32(self + 0x20) = v71;
    return ret(v71);
}
DECOMP_PORT(001B39C8, 0)

static void decomp_001B3B40(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    Num r22 = f32(d + 8);
    Num r23 = f32(d);
    Num r24 = f32(d + 4);
    f32(frame.sp + 0x64) = r23;
    f32(frame.sp + 0x74) = r24;
    f32(frame.sp + 0x80) = r22 * r22;
    f32(frame.sp + 0x84) = r22;
    f32(frame.sp + 0x60) = r23 * r23;
    f32(frame.sp + 0x70) = r24 * r24;
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x68) = 1.0f;
    f32(frame.sp + 0x78) = 1.0f;
    u64(frame.sp) = u64(frame.sp + 0x60);
    i32(frame.sp + 8) = i32(frame.sp + 0x68);
    u64(frame.sp + 0xC) = u64(frame.sp + 0x70);
    i32(frame.sp + 0x14) = i32(frame.sp + 0x78);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    Num r35 = f32(frame.sp + 0xC);
    f32(frame.sp + 0xC) = f32(frame.sp + 4);
    Num r37 = f32(frame.sp + 0x18);
    f32(frame.sp + 0x18) = f32(frame.sp + 8);
    Num r38 = f32(frame.sp + 0x14);
    f32(frame.sp + 4) = r35;
    f32(frame.sp + 8) = r37;
    f32(frame.sp + 0x14) = f32(frame.sp + 0x1C);
    f32(frame.sp + 0x1C) = r38;
    int32_t v40 = call(f_001B39C8, 0x1B3C38, frame.sp + 0x30, frame.sp);
    Num r43 = f32(e + 8);
    Num r44 = f32(e);
    Num r45 = f32(e + 4);
    f32(frame.sp + 0x60) = r44;
    f32(frame.sp + 0x64) = r45;
    f32(frame.sp + 0x68) = r43;
    Num r51 = r44 * f32(frame.sp + 0x30) + r45 * f32(frame.sp + 0x3C) + r43 * f32(frame.sp + 0x48);
    f32(frame.sp + 0x70) = r51;
    f32(self) = r51;
    Num r58 = r44 * f32(frame.sp + 0x34) + r45 * f32(frame.sp + 0x40) + r43 * f32(frame.sp + 0x4C);
    f32(frame.sp + 0x74) = r58;
    f32(b) = r58;
    Num r65 = r44 * f32(frame.sp + 0x38) + r45 * f32(frame.sp + 0x44) + r43 * f32(frame.sp + 0x50);
    f32(c) = r65;
    f32(frame.sp + 0x78) = r65;
    return ret(v40);
}
DECOMP_PORT(001B3B40, 0)

static void decomp_001B3CD0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r22 = f32(b + 4);
    i32(self) = i32(b);
    f32(self + 4) = r22 * 0.017453294f;
    f32(self + 8) = f32(b + 8) * 0.017453294f;
    Num r28 = f32(b + 0x2C);
    Num r30 = f32(b + 0x18);
    Num r31 = f32(b + 0x24);
    Num r33 = f32(b + 0x10);
    Num r35 = f32(b + 0x1C);
    Num r37 = f32(b + 0x28);
    Num r39 = f32(b + 0x14);
    Num r41 = f32(b + 0x20);
    f32(frame.sp + 0xC) = f32(b + 0xC) * 0.017453294f;
    f32(frame.sp + 0x18) = r30 * 0.0022528123f;
    f32(frame.sp + 0x24) = r31 * 0.0022528123f;
    f32(frame.sp + 0x10) = r33 * 0.017453294f;
    f32(frame.sp + 0x1C) = r35 * 0.0022528123f;
    f32(frame.sp + 0x28) = r37 * 0.0022528123f;
    f32(frame.sp + 0x14) = r39 * 0.017453294f;
    f32(frame.sp + 0x20) = r41 * 0.0022528123f;
    f32(frame.sp + 0x2C) = r28 * 0.0022528123f;
    call(f_001B3B40, 0x1B3DC0, self + 0xC, self + 0x10, self + 0x14, frame.sp + 0xC, frame.sp + 0x18);
    return ret(call(f_001B3B40, 0x1B3DD8, self + 0x18, self + 0x1C, self + 0x20, frame.sp + 0xC, frame.sp + 0x24));
}
DECOMP_PORT(001B3CD0, 0)

static void decomp_001B3DF8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x1B3E0C, 0x484EC0));
}
DECOMP_PORT(001B3DF8, 0)

static void decomp_001B3E18(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num x1 = arg_f(1);
    // reads register 2 on entry: v17
    Num r1 = f32(self + 4);
    if (x1 < r1) x1 = r1;
    Num r4 = f32(self + 8);
    if (r4 < x1) x1 = r4;
    return ret_f(x0 * x0 * (f32(self + 0x18) * (x1 * x1) + f32(self + 0x1C) * x1 + f32(self + 0x20)));
}
DECOMP_PORT(001B3E18, kDiffFloatRet)

static void decomp_001B3E70(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num x1 = arg_f(1);
    // reads register 2 on entry: v17
    Num r1 = f32(self + 4);
    if (x1 < r1) x1 = r1;
    Num r4 = f32(self + 8);
    if (r4 < x1) x1 = r4;
    return ret_f(x0 * x0 * (f32(self + 0xC) * (x1 * x1) + f32(self + 0x10) * x1 + f32(self + 0x14)));
}
DECOMP_PORT(001B3E70, kDiffFloatRet | kDiffNoResult)

static void decomp_001B3EC8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    int32_t v71;
    Num r73;
    int32_t v22 = i32(c + 8);
    u64(frame.sp) = u64(c);
    i32(frame.sp + 8) = v22;
    Num r25 = -1.0f;
    Num r26 = f32(frame.sp);
    Num r27 = f32(frame.sp + 4);
    Num r28 = f32(frame.sp + 8);
    Num r46 = max(sqrt(r26 * r26 + r27 * r27 + r28 * r28), 0.1f);
    Num r47 = -(r26 * f32(d + 0x18) + r27 * f32(d + 0x1C) + r28 * f32(d + 0x20));
    Num r52 = x0 + -(r26 * f32(d + 0xC) + r27 * f32(d + 0x10) + r28 * f32(d + 0x14)) / r46;
    if (0.0f < r47) r25 = 1.0f;
    f32(b) = 0.0f;
    Num r65 = -call_f(f_001B3E70, 0x1B3FBC, self, Num(abs(r47)), r52) * r25;
    f32(b) = f32(d + 0xC) * r65;
    f32(b + 4) = f32(d + 0x10) * r65;
    f32(b + 8) = f32(d + 0x14) * r65;
    call(f_001B3E18, 0x1B3FF8, self, r46, r52);
    v71 = result();
    r73 = result_f();
    Num r74 = r73 / r46;
    Num r75 = f32(frame.sp);
    Num r76 = f32(frame.sp + 4);
    f32(b + 8) = f32(b + 8) + f32(frame.sp + 8) * r74;
    f32(b) = f32(b) + r75 * r74;
    f32(b + 4) = f32(b + 4) + r76 * r74;
    return ret_f(r74, v71);
}
DECOMP_PORT(001B3EC8, kDiffFloatRet)
