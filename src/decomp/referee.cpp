// The referee every event with rules of its own is built on, and the start positions.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0010B000(void), f_00119290(void), f_00125388(void), f_00125558(void), f_0012A270(void), f_0012DC30(void), f_0012DC38(void);
void f_0012E7D0(void), f_0012E870(void), f_00134D60(void), f_00134DB0(void), f_0013A950(void), f_0013B7C0(void), f_0013F3F0(void);
void f_0013F780(void), f_00145B78(void), f_00145EE8(void), f_00147920(void), f_0014B1F0(void), f_00150E70(void), f_00150FC8(void);
void f_00151700(void), f_00151768(void), f_00151878(void), f_001523B0(void), f_00157AA8(void), f_001597E8(void), f_0015BC38(void);
void f_0015C708(void), f_001608F8(void), f_001645B0(void), f_00165D20(void), f_00167F30(void), f_0016EF58(void), f_00174238(void);
void f_00174710(void), f_00178DB0(void), f_00179888(void), f_001BBED0(void), f_001D8558(void), f_001D86A8(void), f_001D8828(void);
void f_001D8AF8(void), f_001D8F58(void), f_001D9558(void), f_001D95D0(void), f_001D97B0(void), f_001DA418(void), f_001DA5D8(void);
void f_00201368(void), f_00331DF0(void), f_00331E48(void), f_0039BB28(void), f_0039BD68(void), f_003A3CC8(void), f_003A5FD0(void);
void f_003A7068(void), f_003A72D8(void), f_003A74B8(void), f_003A778C(void), f_003A7C70(void), f_003A7E30(void);
}

using namespace decomp_lang;

static void decomp_001511F0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v30;
    int32_t v9 = 0 >= d ? 1 : d;
    if (i32(0x3CD650) == 2 && self == 0) i32(0x3CD650) = 1;
    int32_t v25 = i32(0x3CD650);
    if (v25 == 1) {
        Num r90 = f32(0x3CD654);
        Num r93 = f32(0x3CD658);
        Num r94 = f32(0x3CD660);
        Num r96 = f32(0x3CD65C);
        Num r98 = to_float(c) / to_float(v9);
        i32(frame.sp + 0x10) = 0;
        f32(frame.sp + 4) = r93 + (r94 - r93) * r98;
        f32(frame.sp) = r90 + (r96 - r90) * r98;
        f32(frame.sp + 0x14) = 1.0f;
        call(f_001D8F58, 0x1512DC, b, frame.sp, frame.sp + 0x10);
    } else {
        v30 = 0;
        if (v25 != 2) return ret(v30);
        Num r34 = 2.0f;
        int32_t v36 = call(f_003A72D8, 0x1512F8, e, 0x3F5540 /* "bus" */);
        int32_t v39 = i32(self + 0x800);
        if (v36 == 0) r34 = 5.0f;
        int32_t v54 = quotient(c * v39, v9) * 8 + self;
        Num r55 = f32(v54);
        int32_t v58 = modulo(quotient(c * v39, v9) + 1, v39) * 8 + self;
        Num r60 = f32(v58) - r55;
        f32(frame.sp + 0x20) = r60;
        Num r61 = -r60;
        Num r62 = f32(v58 + 4);
        Num r63 = f32(v54 + 4);
        f32(frame.sp + 0x24) = r61;
        Num r64 = r62 - r63;
        Num r66 = r64 * r64 + r61 * r61;
        f32(frame.sp + 0x20) = r64;
        if (0.01f < r66) {
            Num r70 = rsqrt(1.0f, r66);
            f32(frame.sp + 0x24) = r61 * r70;
            f32(frame.sp + 0x20) = r64 * r70;
        }
        u64(frame.sp) = u64(frame.sp + 0x20);
        f32(frame.sp + 0x20) = r55 + f32(frame.sp) * r34;
        f32(frame.sp + 0x24) = f32(v54 + 4) + f32(frame.sp + 4) * r34;
        call(f_001D8F58, 0x1513DC, b, frame.sp + 0x20, frame.sp);
    }
    v30 = 1;
    i32(b + 0x44) = 2;
    return ret(v30);
}
DECOMP_PORT_INSIDE(001511F0, 0)

static void decomp_00151408(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5;
    Num r8;
    int32_t v9;
    int32_t v10;
    int32_t v12;
    Num r13;
    Num r14;
    Num r15;
    Num r19;
    Num r20;
    Num r22;
    Num r24;
    Num r25;
    Num r27;
    Num r28;
    Num r31;
    Num r35;
    Num r39;
    Num r42;
    Num r46;
    Num r49;
    Num r51;
    Num r54;
    Num r56;
    u64(frame.sp + 0x10) = u64(b);
    v5 = i32(b + 0x800);
    u64(frame.sp) = u64(frame.sp + 0x10);
    r8 = f32(frame.sp);
    if (1 < v5) {
        v9 = v5 - 1;
        v10 = b + 8;
        v12 = (0 - v9) & 3;
        r13 = f32(frame.sp + 4);
        r14 = f32(frame.sp + 0x10);
        r15 = f32(frame.sp + 0x14);
        if (v12 != 0) {
            if (v12 < 3) {
                r19 = f32(v10 + 4);
                if (v12 < 2) {
                    v9 = v5 - 2;
                    r20 = f32(b + 8);
                    v10 = b + 0x10;
                    r13 = min(r13, r19);
                    r14 = max(r14, r20);
                    r15 = max(r15, r19);
                    r8 = min(r8, r20);
                    r19 = f32(v10 + 4);
                }
                --v9;
                r22 = f32(v10);
                r13 = min(r13, r19);
                r14 = max(r14, r22);
                r15 = max(r15, r19);
                r8 = min(r8, r22);
                v10 += 8;
            }
            r24 = f32(v10 + 4);
            --v9;
            r25 = f32(v10);
            r13 = min(r13, r24);
            r14 = max(r14, r25);
            r15 = max(r15, r24);
            r8 = min(r8, r25);
            v10 += 8;
            if (v9 == 0) goto L15155C;
        }
        for (;;) {
            r27 = f32(v10 + 4);
            v9 -= 4;
            r28 = f32(v10);
            r31 = f32(v10 + 0xC);
            r35 = f32(v10 + 8);
            r39 = f32(v10 + 0x14);
            r42 = f32(v10 + 0x10);
            r46 = f32(v10 + 0x1C);
            r49 = f32(v10 + 0x18);
            r15 = max(max(max(max(r15, r27), r31), r39), r46);
            r13 = min(min(min(min(r13, r27), r31), r39), r46);
            r14 = max(max(max(max(r14, r28), r35), r42), r49);
            r8 = min(min(min(min(r8, r28), r35), r42), r49);
            v10 += 0x20;
            if (v9 == 0) break;
        }
L15155C:
        f32(frame.sp + 0x14) = r15;
        f32(frame.sp + 0x10) = r14;
        f32(frame.sp + 4) = r13;
        f32(frame.sp) = r8;
    }
    r51 = f32(frame.sp);
    r54 = f32(frame.sp + 4);
    r56 = f32(frame.sp + 0x14);
    f32(self) = r51 + (f32(frame.sp + 0x10) - r51) * 0.5f;
    f32(self + 4) = r54 + (r56 - r54) * 0.5f;
    return ret(self);
}
DECOMP_PORT(00151408, kDiffNoResult)

// TrackLookupBattleSection
static void decomp_001515B8(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    int32_t v46;
    int32_t v13 = call(f_0010B000, 0x1515E8, i32(self + 8));
    call(f_003A7068, 0x1515F8, frame.sp, 0x3F5548 /* "c_%s" */, v13);
    int32_t v22 = i32(self + 0x20);
    int32_t v29 = call_at(i32(i32(v22) + 0x18), 0x151614, v22, 0x3F5550 /* "external_table" */, frame.sp);
    int32_t v38 = call(f_003A74B8, 0x151624, v29, 0x2F) != 0;
    int32_t v39 = frame.sp + 0x40;
    if (v38 == 0) {
        v39 = frame.sp + 0x40;
        int32_t v50 = call(f_00125558, 0x15165C, i32(self + 4));
        call(f_003A7068, 0x151670, v39, 0x3F5560 /* "*%s.trk/%s.va0" */, v50 + 8, v29);
        v46 = v39;
    } else {
        call(f_003A7C70, 0x151640, v39, v29, 0x80);
        v46 = v39;
    }
    int32_t v61 = call(f_00134DB0, 0x15167C, v46);
    i32(0x3CD5C8) = v61;
    if (v61 == 0 && v38 == 0) {
        int32_t v66 = call(f_003A7E30, 0x151698, v39, 0x2E);
        int32_t v72 = i8(0x3F5574);
        i32(v66) = i32(0x3F5570 /* ".val" */);
        i8(v66 + 4) = v72;
        i32(0x3CD5C8) = call(f_00134DB0, 0x1516C0, v39);
    }
    call(f_003A778C, 0x1516D4, 0x3CD5D0, v39);
    i32(0x3CD5CC) = i32(self + 0x20);
    return ret(0x3D0000);
}
DECOMP_PORT_INSIDE(001515B8, kDiffNoResult)

static void decomp_00151700(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    i32(self) = 0;
    if ((b & 1) == 0) return;
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00151700, kDiffNoResult)

static void decomp_00151720(void) {
    Frame frame(0x10);
    call(f_00119290, 0x151734, 0x446EC8);
    Num r10 = f32(0x3F0FF4);
    f32(0x446EC0) = r10;
    f32(0x446EC4) = r10;
    return ret_f(r10, 0x440000);
}
DECOMP_PORT(00151720, kDiffFloatRet)

static void decomp_00151758(void) {
    return ret(i32(0x3CD5C8));
}
DECOMP_PORT(00151758, 0)

static void decomp_00151768(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v40;
    int32_t v42;
    int32_t v44;
    int32_t v14;
    int32_t v20;
    int32_t v23;
    v14 = i32(0x3CD5C8);
    i32(self) = 0;
    if (v14 != 0) {
        if (i8(c) == 0) {
            v40 = i32(self);
            goto L1517F8;
        }
        v20 = call_at(i32(i32(v14) + 0x10), 0x1517B8, v14, c, c);
        v23 = i32(0x3CD5C8);
        if (v20 == 0) {
            call(f_00331E48, 0x1517F4, 0x3F5578 /* "%s: no %s table in "%s"" */, b, c, 0x3CD5D0);
        } else {
            i32(self) = call_at(i32(i32(v23) + 8), 0x1517D0, v23, c);
        }
    }
    v40 = i32(self);
L1517F8:
    v42 = self;
    if (v40 == 0) {
        v44 = i32(0x3CD5CC);
        i32(self) = call_at(i32(i32(v44) + 0x54), 0x151818, v44, c);
        v42 = self;
    }
    return ret(v42);
}
DECOMP_PORT(00151768, kDiffNoResult)

static void decomp_00151840(void) {
    Frame frame(0x10);
    int32_t v3 = i32(0x3CD5C8);
    if (v3 != 0) call(f_00134D60, 0x15185C, v3);
    i32(0x3CD5CC) = 0;
    i8(0x3CD5D0) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(00151840, kDiffNoResult)

static void decomp_00151878(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v33;
    int32_t v4 = i32(self + 0x800);
    int32_t v5 = 0;
    if (v4 > 0) {
        int32_t v8 = v5 + 1;
        for (;;) {
            int32_t v9 = v5 * 8;
            int32_t v12 = v9 + self;
            Num r13 = f32(v12);
            Num r17 = x0 - r13;
            Num r19 = x1 - f32(self + v9 + 4);
            int32_t v23 = modulo(v8, v4) * 8 + self;
            Num r25 = f32(v23) - r13;
            f32(frame.sp) = r25;
            Num r26 = -r25;
            Num r27 = f32(v23 + 4);
            Num r28 = f32(v12 + 4);
            f32(frame.sp + 0x10) = r17;
            Num r29 = r27 - r28;
            f32(frame.sp + 4) = r26;
            f32(frame.sp + 0x14) = r19;
            f32(frame.sp) = r29;
            if (r29 * r17 + r26 * r19 < 0.0f) {
                v33 = 0;
                return ret(v33);
            }
            v5 = v8;
            v8 = v5 + 1;
            if (v5 >= v4) break;
        }
    }
    v33 = 1;
    return ret(v33);
}
DECOMP_PORT(00151878, 0)

static void decomp_00151930(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_00151878, 0x15194C, b, Num(f32(self + 0x88)), Num(f32(self + 0x90))));
}
DECOMP_PORT(00151930, 0)

static void decomp_00151958(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3CD650) = b;
    int32_t v9 = call(f_00125388, 0x151978, self);
    int32_t v12 = i32(v9 + 0x20);
    call_at(i32(i32(v12) + 0x3C), 0x151998, frame.sp, v12, 0x3F5520 /* "arena_place_a" */);
    u64(0x3CD654) = u64(frame.sp);
    call_at(i32(i32(v12) + 0x3C), 0x1519C4, frame.sp, v12, 0x3F5530 /* "arena_place_b" */);
    uint64_t v34 = u64(frame.sp);
    u64(0x3CD65C) = v34;
    return ret(v34);
}
DECOMP_PORT(00151958, kDiffNoResult)

static void decomp_001519E8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v22 = call(f_0012E870, 0x151A34, 0x804, 0x3F5510 /* "arena bound2" */);
    int32_t v28 = 0xDF;
    for (;;) {
        v28 -= 0x20;
        if (v28 == -1) {
            i32(v22 + 0x800) = b;
            int32_t i = 0;
            if (b > 0) {
                for (;;) {
                    Num r34 = bits(i);
                    int32_t v40 = (b - 1 - i) * 8;
                    ++i;
                    Num r42 = to_float(bits_of(r34)) * 6.2831855f / to_float(b);
                    Num r46 = call_f(f_0039BB28, 0x151AB4, r42);
                    f32(v22 + v40) = f32(self) + x0 * r46;
                    Num r54 = call_f(f_0039BD68, 0x151AD0, r42);
                    f32(v22 + v40 + 4) = f32(self + 4) + x0 * r54;
                    if (i >= b) break;
                }
            }
            return ret(v22);
        }
    }
}
DECOMP_PORT(001519E8, 0)

static void decomp_00151B28(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v11 = 0;
    call(f_00151768, 0x151B54, frame.sp, 0x3F54D0 /* "arenabnd" */, self);
    int32_t v15 = i32(frame.sp);
    if (v15 == 0) {
        call(f_00331E48, 0x151B7C, 0x3F54E0 /* "arenabnd: Table "%s" not found " */, self);
    } else {
        v11 = call(f_00150FC8, 0x151B68, v15);
    }
    call(f_00151700, 0x151B88, frame.sp, 2);
    return ret(v11);
}
DECOMP_PORT(00151B28, 0)

static void decomp_00151BA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v17;
    call(f_00151768, 0x151BC4, frame.sp, 0x3F54D0 /* "arenabnd" */, self);
    int32_t v13 = i32(frame.sp);
    if (v13 == 0) {
        call(f_00331E48, 0x151BEC, 0x3F54E0 /* "arenabnd: Table "%s" not found " */, self);
        int32_t v27 = call(f_0012E870, 0x151BFC, 0x804, 0x3F5500 /* "empty bound" */);
        int32_t v32 = 0xDF;
        for (;;) {
            v32 -= 0x20;
            if (v32 == -1) {
                i32(v27 + 0x800) = 0;
                v17 = v27;
                break;
            }
        }
    } else {
        v17 = call(f_00150FC8, 0x151BD8, v13);
    }
    call(f_00151700, 0x151C38, frame.sp, 2);
    return ret(v17);
}
DECOMP_PORT(00151BA0, 0)

static void decomp_00151C50(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x800);
    if (v6 > 0) {
        v6 = call(f_00150E70, 0x151C74, self);
        if (v6 == 0) {
            int32_t v11 = i32(self + 0x800);
            v6 = (v11 + (int32_t)((uint32_t)v11 >> 0x1F)) >> 1;
            int32_t i = 0;
            if (v6 > 0) {
                int32_t v15 = self;
                for (;;) {
                    int32_t v16 = v11 - i;
                    u64(frame.sp) = u64(v15);
                    ++i;
                    u64(v15) = u64(v16 * 8 + self - 8);
                    u64(v16 * 8 + self - 8) = u64(frame.sp);
                    v11 = i32(self + 0x800);
                    v6 = i < (v11 + (int32_t)((uint32_t)v11 >> 0x1F)) >> 1;
                    v15 += 8;
                    if (v6 == 0) break;
                }
            }
        }
    }
    return ret(v6);
}
DECOMP_PORT(00151C50, 0)

static void decomp_001D9290(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    return tail(f_001D86A8, self, b, x0, Num(0.0f));
}
DECOMP_PORT(001D9290, kDiffNoResult)

static void decomp_001D92A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001D8AF8, self, b, 0x51);
}
DECOMP_PORT(001D92A0, kDiffNoResult)

static void decomp_001D92A8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v24;
    call(f_003A5FD0, 0x1D92D8, self, 0, 0x50);
    if (call(f_00179888, 0x1D92E0) == 0) {
        v24 = call(f_001DA418, 0x1D92F4, self, b, c);
        if (v24 != 0) return ret(v24);
    }
    int32_t v29 = call(f_001D8558, 0x1D9304, c);
    i32(self + 0x44) = v29;
    if ((uint32_t)v29 >= (uint32_t)5) {
        v24 = call(f_00331DF0, 0x1D9498, 0x4005B0 /* "physics/PlaceCar: unknown start mode %d" */, v29);
    } else if (v29 == 0) {
        int32_t v68 = call(f_00178DB0, 0x1D9338);
        if (i32(i32(v68 + 0x2C) + 0x24) == 0) {
            int32_t v100 = call(f_00178DB0, 0x1D93B4);
            i32(frame.sp + 8) = 0x2710;
            i32(frame.sp) = 0;
            i32(frame.sp + 4) = 0;
            call(f_0013A950, 0x1D93E8, frame.sp + 0x10, v100, Num(to_float(b) * 20.0f));
            u64(frame.sp) = u64(frame.sp + 0x10);
            i32(frame.sp + 8) = i32(frame.sp + 0x18);
            v24 = call(f_001D86A8, 0x1D9414, self, frame.sp, Num(0.0f), Num(0.0f));
        } else {
            int32_t v73 = call(f_00178DB0, 0x1D9350);
            Num r80 = f32(i32(i32(v73 + 0x2C) + 0x24) + 0x1C);
            int32_t v82 = call(f_00178DB0, 0x1D936C);
            v24 = call(f_001D9558, 0x1D93A4, self, v82, Num(0.0f), Num(r80 + 200.0f + 10.0f + to_float(b) * 20.0f));
        }
    } else if (v29 == 3) {
        int32_t v54 = call(f_00178DB0, 0x1D9448);
        v24 = call(f_001D95D0, 0x1D9470, self, v54, Num(0.0f), Num(to_float(b) * 10.0f));
    } else if (v29 != 4 && b != call(f_00174238, 0x1D9424)) {
        v24 = call(f_001D8AF8, 0x1D9438, self, b, c);
    } else {
        v24 = call(f_001D8828, 0x1D9484, self, b);
    }
    return ret(v24);
}
DECOMP_PORT_INSIDE(001D92A8, kDiffNoResult)

static void decomp_001D94B8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x1D94CC, 0x48E330));
}
DECOMP_PORT(001D94B8, 0)

static void decomp_001D94D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r7 = f32(b + 0x20);
    Num r8 = f32(b + 0x18);
    Num r10 = r8 * r8 + r7 * r7;
    Num r12 = f32(b + 0x2C);
    f32(frame.sp) = f32(b + 0x24);
    f32(frame.sp + 4) = r12;
    f32(frame.sp + 0x10) = r8;
    f32(frame.sp + 0x14) = r7;
    if (0.01f < r10) {
        Num r16 = rsqrt(1.0f, r10);
        f32(frame.sp + 0x14) = r7 * r16;
        f32(frame.sp + 0x10) = r8 * r16;
    }
    return ret(call(f_001D8F58, 0x1D9548, self, frame.sp, frame.sp + 0x10));
}
DECOMP_PORT(001D94D8, kDiffNoResult)

static void decomp_001D9558(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    i32(frame.sp + 8) = 0x2710;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    call(f_0013B7C0, 0x1D958C, frame.sp + 0x10, b, x1);
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    return ret(call(f_001D86A8, 0x1D95B8, self, frame.sp, x0, Num(0.0f)));
}
DECOMP_PORT(001D9558, 0)

static void decomp_001D95D0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    i32(frame.sp + 8) = 0x2710;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    call(f_0013A950, 0x1D9604, frame.sp + 0x10, b, x1);
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    return ret(call(f_001D86A8, 0x1D9630, self, frame.sp, x0, Num(0.0f)));
}
DECOMP_PORT(001D95D0, kDiffNoResult)

static void decomp_001D9648(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v39;
    int32_t v10 = call(f_00178DB0, 0x1D9668);
    if (i32(i32(v10 + 0x2C) + 0x24) == 0) {
        int32_t v43 = call(f_00178DB0, 0x1D96E4);
        i32(frame.sp + 8) = 0x2710;
        i32(frame.sp) = 0;
        i32(frame.sp + 4) = 0;
        call(f_0013A950, 0x1D9718, frame.sp + 0x10, v43, Num(to_float(b) * 20.0f));
        u64(frame.sp) = u64(frame.sp + 0x10);
        i32(frame.sp + 8) = i32(frame.sp + 0x18);
        v39 = call(f_001D86A8, 0x1D9744, self, frame.sp, Num(0.0f), Num(0.0f));
    } else {
        int32_t v15 = call(f_00178DB0, 0x1D9680);
        Num r22 = f32(i32(i32(v15 + 0x2C) + 0x24) + 0x1C);
        int32_t v24 = call(f_00178DB0, 0x1D969C);
        v39 = call(f_001D9558, 0x1D96D4, self, v24, Num(0.0f), Num(r22 + 200.0f + 10.0f + to_float(b) * 20.0f));
    }
    return ret(v39);
}
DECOMP_PORT(001D9648, 0)

static void decomp_001D9760(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1D9774, 0x48E348);
    Num r10 = f32(0x3F0FF4);
    i32(0x48E344) = (int32_t)0xFFFF0000u;
    i32(0x48E340) = 0x7F000000;
    f32(0x48E338) = r10;
    f32(0x48E33C) = r10;
    return ret_f(r10, 0x490000);
}
DECOMP_PORT(001D9760, kDiffFloatRet)

static void decomp_001D97B0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v5 = i32(setup_fix(self + 0x9A4));
    if ((v5 & 0x80000) == 0) {
        if (v5 != 0x18000215) {
            if (v5 != 0x800041D) {
                if ((v5 & 0x400) == 0) {
                    if (v5 != 0x4214) {
                        if (v5 != 0x18800216) {
                            if (v5 != 0x8000217) {
                                if (v5 != 0x880421A) {
                                    if (v5 != 0xC00011B) {
                                        if (v5 != 0x1800421C) {
                                            if (v5 != 0x1880221E && v5 != 0x18802220 && v5 != 0x18802221) {
                                                if (v5 != 0x18006222) {
                                                    if (v5 != 0x9002223) {
                                                        if (v5 != 0x18000224) {
                                                            if (v5 != 0x8000226) {
                                                                if (v5 != 0x2B02) {
                                                                    call(f_00331DF0, 0x1D9994, 0x400670 /* "Can't create master for arena event 0x%x" */, v5);
                                                                    v9 = 0;
                                                                } else {
                                                                    v9 = call(f_00174710, 0x1D9984, self);
                                                                }
                                                            } else {
                                                                v9 = call(f_0016EF58, 0x1D996C, self);
                                                            }
                                                        } else {
                                                            v9 = call(f_00167F30, 0x1D9950, self);
                                                        }
                                                    } else {
                                                        v9 = call(f_00165D20, 0x1D9934, self);
                                                    }
                                                } else {
                                                    v9 = call(f_001645B0, 0x1D9918, self);
                                                }
                                            } else {
                                                v9 = call(f_0013F780, 0x1D98FC, self);
                                            }
                                        } else {
                                            v9 = call(f_001608F8, 0x1D98C8, self);
                                        }
                                    } else {
                                        v9 = call(f_0015C708, 0x1D98AC, self);
                                    }
                                } else {
                                    v9 = call(f_001597E8, 0x1D9890, self);
                                }
                            } else {
                                v9 = call(f_001523B0, 0x1D9874, self);
                            }
                        } else {
                            v9 = call(f_00157AA8, 0x1D9858, self);
                        }
                    } else {
                        v9 = call(f_00147920, 0x1D983C, self);
                    }
                } else {
                    v9 = call(f_00145B78, 0x1D9824, self);
                }
            } else {
                v9 = call(f_00145EE8, 0x1D980C, self);
            }
        } else {
            v9 = call(f_0014B1F0, 0x1D97F0, self);
        }
    } else {
        v9 = call(f_0013F3F0, 0x1D97D4, self);
    }
    return ret(v9);
}
DECOMP_PORT_INSIDE(001D97B0, 0)

static void decomp_001D99A8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v15 = i32(setup_fix(self + 0x9A4));
    i32(kEventType) = v15;
    if (v15 == 0xC00011B && call(f_0012A270, 0x1D99F0) == 1) {
        int32_t v23 = call(f_00125388, 0x1D9A04, i32(setup_fix(self + 0x9D0)));
        int32_t v26 = i32(v23 + 0x20);
        Num r37 = call_f_at(i32(i32(v26) + 0x28), 0x1D9A28, v26, 0x4006A0 /* "ai_awesome_time" */, Num(40.0f));
        Num r49 = call_f_at(i32(i32(v26) + 0x28), 0x1D9A4C, v26, 0x4006B0 /* "ai_terrible_time" */, Num(60.0f));
        int32_t v58 = call_at(i32(i32(v26) + 0x20), 0x1D9A6C, v26, 0x4006C8 /* "ai_count" */, 0xC);
        uint64_t v65 = call_wide(f_003A3CC8, 0x1D9A80, r37);
        uint64_t v70 = call_wide(f_003A3CC8, 0x1D9A8C, r49);
        call(f_00331E48, 0x1D9AA0, 0x4006D8 /* "Arena: faking stuntman times for %d cars (%.1f - %.1f)" */, v58, v65, v70);
        i32(0x3CF1A0) = call(f_0015BC38, 0x1D9AC0, v58, (v58 + (int32_t)((uint32_t)v58 >> 0x1F)) >> 1, r37, r49, r49);
    } else {
        i32(0x3CF1A0) = 0;
    }
    if ((i32(kEventType) & 0x600) == 0) {
        i32(kReferee) = 0;
    } else {
        i32(kReferee) = call(f_001D97B0, 0x1D9AEC, self);
    }
    int32_t v101 = call(f_00125388, 0x1D9B04, i32(setup_fix(self + 0x9D0)));
    int32_t v104 = i32(v101 + 0x20);
    f32(kDamageScale) = call_f_at(i32(i32(v104) + 0x28), 0x1D9B24, v104, 0x400710 /* "damage_factor" */, Num(1.0f));
    i32(kRefereeStarted) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(001D99A8, kDiffNoResult)

static void decomp_001D9B60(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v59;
    if (i32(0x3CF1A0) == 0) {
        int32_t v61 = i32(kReferee);
        if (v61 == 0) {
            v59 = 0;
        } else {
            call_at(i32(i32(v61) + 0x74), 0x1D9C58, v61, self);
            v59 = 1;
        }
    } else {
        call(f_003A5FD0, 0x1D9B94, self, 0, 0x620);
        i32(self + 0xC) = 1;
        i32(self) = 1;
        i32(self + 4) = 1;
        i8(self + 8) = 1;
        int32_t contest_car = call(f_001BBED0, 0x1D9BB0, 0);
        int32_t v25 = call_at(i32(i32(contest_car) + 0x10), 0x1D9BC4, contest_car);
        int32_t v28 = i32(0x3CF1A0);
        Num r29 = f32(v25 + 0x1C);
        Num r35 = call_f_at(i32(i32(v28) + 0x30), 0x1D9BDC, v28);
        int32_t v36 = i32(0x3CF1A0);
        f32(self + 0x14) = bits(to_int(max(0.0f, min((r29 - r35) / (call_f_at(i32(i32(v36) + 0x34), 0x1D9BF0, v36) - r35), 1.0f)) * -100.0f + 100.0f));
        v59 = 1;
    }
    return ret(v59);
}
DECOMP_PORT(001D9B60, 0)

static void decomp_001D9C78(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v96;
    if (i32(0x3CF1A0) == 0) {
        int32_t v98 = i32(kReferee);
        v96 = 0;
        if (v98 != 0) v96 = call_at(i32(i32(v98) + 0x78), 0x1D9DF8, v98, self, b);
    } else {
        call(f_003A5FD0, 0x1D9CD4, self, 0, 0x620);
        i8(self + 8) = 1;
        i32(self) = 0;
        int32_t v29 = i32(0x3CF1A0);
        i32(self + 0xC) = 1;
        int32_t v30 = i32(v29);
        i32(self + 4) = 0;
        int32_t v33 = call_at(i32(v30 + 0x2C), 0x1D9D00, v29);
        int32_t v37 = v33 - 1;
        if (v33 > 0) {
            for (;;) {
                int32_t v47 = i32(0x3CF1A0);
                int32_t v56 = v37;
                if (call_at(i32(i32(v47) + 0x3C), 0x1D9D44, v47, v37) == 0) {
                    int32_t v57 = i32(0x3CF1A0);
                    Num r64 = call_f_at(i32(i32(v57) + 0x38), 0x1D9D60, v57, v37);
                    int32_t v65 = i32(0x3CF1A0);
                    Num r72 = call_f_at(i32(i32(v65) + 0x30), 0x1D9D74, v65);
                    int32_t v73 = i32(0x3CF1A0);
                    Num r80 = call_f_at(i32(i32(v73) + 0x34), 0x1D9D88, v73);
                    int32_t v82 = i32(self);
                    f32(v82 * 0xC + self + 0x14) = bits(to_int(max(0.0f, min((r64 - r72) / (r80 - r72), 1.0f)) * -100.0f + 100.0f));
                    i32(self) = v82 + 1;
                    v56 = v37;
                }
                --v37;
                if (v56 <= 0) break;
            }
        }
        v96 = 0 < i32(self);
    }
    return ret(v96);
}
DECOMP_PORT(001D9C78, 0)

static void decomp_001D9E40(void) {
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_00201368, b, c, 2);
}
DECOMP_PORT(001D9E40, 0)

static void decomp_001D9E50(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1D9E64, 0x48E378);
    Num r10 = f32(0x3F0FF4);
    i32(0x48E374) = (int32_t)0xFFFF0000u;
    f32(0x48E36C) = r10;
    i32(0x48E350) = 0x7F000000;
    f32(0x48E370) = r10;
    i32(0x48E35C) = 0x7B;
    i32(0x48E358) = 0;
    i32(0x48E368) = 0;
    i32(0x48E360) = 0;
    i32(0x48E364) = 0;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(001D9E50, kDiffFloatRet)

static void decomp_001D9EC0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v16;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v16 = 0;
    } else {
        v16 = call_at(i32(i32(v5) + 0x6C), 0x1D9EF4, v5, self, b, c, self);
    }
    return ret(v16);
}
DECOMP_PORT(001D9EC0, 0)

static void decomp_001D9F10(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v13 = 0;
    } else {
        v13 = call_at(i32(i32(v5) + 0x98), 0x1D9F3C, v5, self, b, self);
    }
    return ret(v13);
}
DECOMP_PORT(001D9F10, 0)

static void decomp_001D9F58(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v10 = 0;
    } else {
        v10 = call_at(i32(i32(v5) + 0x94), 0x1D9F80, v5, self);
    }
    return ret(v10);
}
DECOMP_PORT(001D9F58, 0)

static void decomp_001D9F98(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v10 = 0;
    } else {
        v10 = call_at(i32(i32(v5) + 0x90), 0x1D9FC0, v5, self);
    }
    return ret(v10);
}
DECOMP_PORT(001D9F98, 0)

static void decomp_001D9FD8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v10 = 0;
    } else {
        v10 = call_at(i32(i32(v5) + 0x8C), 0x1DA000, v5, self);
    }
    return ret(v10);
}
DECOMP_PORT(001D9FD8, 0)

static void decomp_001DA058(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v19;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v19 = 0;
    } else {
        v19 = call_at(i32(i32(v5) + 0x84), 0x1DA094, v5, self, b, c, d, self, c);
    }
    return ret(v19);
}
DECOMP_PORT(001DA058, 0)

static void decomp_001DA0B0(void) {
    Frame frame(0x10);
    int32_t v8;
    int32_t v3 = i32(kReferee);
    if (v3 == 0) {
        v8 = 0;
    } else {
        v8 = call_at(i32(i32(v3) + 0x2C), 0x1DA0D4, v3);
    }
    return ret(v8);
}
DECOMP_PORT(001DA0B0, 0)

static void decomp_001DA0F0(void) {
    Frame frame(0x10);
    int32_t v8;
    int32_t v3 = i32(kReferee);
    if (v3 == 0) {
        v8 = 0;
    } else {
        v8 = call_at(i32(i32(v3) + 0x4C), 0x1DA114, v3);
    }
    return ret(v8);
}
DECOMP_PORT(001DA0F0, 0)

static void decomp_001DA130(void) {
    Frame frame(0x10);
    Num r9;
    int32_t v0 = 0x3D0000;
    int32_t v3 = i32(kReferee);
    if (v3 == 0) {
        r9 = 4.0f;
    } else {
        call_at(i32(i32(v3) + 0x34), 0x1DA154, v3);
        v0 = result();
        r9 = result_f();
    }
    return ret_f(r9, v0);
}
DECOMP_PORT(001DA130, kDiffFloatRet | kDiffNoResult)

static void decomp_001DA170(void) {
    Frame frame(0x10);
    int32_t v8;
    int32_t v3 = i32(kReferee);
    if (v3 == 0) {
        v8 = 0;
    } else {
        v8 = call_at(i32(i32(v3) + 0x54), 0x1DA194, v3);
    }
    return ret(v8);
}
DECOMP_PORT(001DA170, 0)

static void decomp_001DA1B0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v10 = 0;
    } else {
        v10 = call_at(i32(i32(v5) + 0x38), 0x1DA1D8, v5, self);
    }
    return ret(v10);
}
DECOMP_PORT(001DA1B0, 0)

static void decomp_001DA1F0(void) {
    Frame frame(0x10);
    int32_t v8;
    int32_t v3 = i32(kReferee);
    if (v3 == 0) {
        v8 = 0;
    } else {
        v8 = call_at(i32(i32(v3) + 0x30), 0x1DA214, v3);
    }
    return ret(v8);
}
DECOMP_PORT(001DA1F0, 0)

static void decomp_001DA230(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v10 = 0;
    } else {
        v10 = call_at(i32(i32(v5) + 0x48), 0x1DA258, v5, self);
    }
    return ret(v10);
}
DECOMP_PORT(001DA230, 0)

static void decomp_001DA270(void) {
    Frame frame(0x10);
    int32_t v0 = 0x3D0000;
    int32_t v3 = i32(kReferee);
    if (v3 != 0) v0 = call_at(i32(i32(v3) + 0x3C), 0x1DA294, v3);
    return ret(v0);
}
DECOMP_PORT(001DA270, kDiffNoResult)

static void decomp_001DA2A0(void) {
    Frame frame(0x10);
    int32_t v8;
    int32_t v3 = i32(kReferee);
    if (v3 == 0) {
        v8 = 0;
    } else {
        v8 = call_at(i32(i32(v3) + 0x50), 0x1DA2C4, v3);
    }
    return ret(v8);
}
DECOMP_PORT(001DA2A0, 0)

static void decomp_001DA2E0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v13 = 0;
    } else {
        v13 = call_at(i32(i32(v5) + 0x58), 0x1DA30C, v5, self, b & 0xFFFF, self);
    }
    return ret(v13);
}
DECOMP_PORT(001DA2E0, 0)

static void decomp_001DA328(void) {
    Frame frame(0x10);
    int32_t v0 = 0x3D0000;
    int32_t v3 = i32(kReferee);
    if (v3 != 0) v0 = call_at(i32(i32(v3) + 0x80), 0x1DA34C, v3);
    return ret(v0);
}
DECOMP_PORT(001DA328, kDiffNoResult)

static void decomp_001DA358(void) {
    Frame frame(0x10);
    int32_t v0 = 0x3D0000;
    int32_t v3 = i32(kReferee);
    if (v3 != 0) v0 = call_at(i32(i32(v3) + 0x7C), 0x1DA37C, v3);
    return ret(v0);
}
DECOMP_PORT(001DA358, kDiffNoResult)

static void decomp_001DA388(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = i32(kReferee);
    if (v6 != 0) call_at(i32(i32(v6) + 0x70), 0x1DA3BC, v6, self, b);
    f32(b + 0x38) = f32(b + 0x38) * f32(kDamageScale);
    return ret(0x3D0000);
}
DECOMP_PORT(001DA388, kDiffNoResult)

static void decomp_001DA3E0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v0 = 0x3D0000;
    int32_t v5 = i32(kReferee);
    if (v5 != 0) v0 = call_at(i32(i32(v5) + 0x68), 0x1DA408, v5, self);
    return ret(v0);
}
DECOMP_PORT(001DA3E0, kDiffNoResult)

static void decomp_001DA418(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v16;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v16 = 0;
    } else {
        v16 = call_at(i32(i32(v5) + 0x64), 0x1DA44C, v5, self, b, c, self);
    }
    return ret(v16);
}
DECOMP_PORT(001DA418, 0)

static void decomp_001DA4A0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v5 = i32(kReferee);
    int32_t v8 = b;
    if (v5 != 0) v8 = call_at(i32(i32(v5) + 0x5C), 0x1DA4DC, v5, self, v8, c, d, self, c);
    return ret(v8);
}
DECOMP_PORT(001DA4A0, kDiffNoResult)

static void decomp_001DA580(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v9 = 1;
    } else if (i32(kRefereeStarted) != 0) {
        v9 = call_at(i32(i32(v5) + 0x20), 0x1DA5BC, v5, self);
    } else {
        v9 = 0;
    }
    return ret(v9);
}
DECOMP_PORT(001DA580, 0)

static void decomp_001DA5D8(void) {
    return ret(i32(kRefereeStarted));
}
DECOMP_PORT(001DA5D8, 0)

static void decomp_001DA5E8(void) {
    Frame frame(0x10);
    int32_t v0 = 0x3D0000;
    int32_t v3 = i32(kReferee);
    if (v3 != 0) v0 = call_at(i32(i32(v3) + 0x1C), 0x1DA60C, v3);
    return ret(v0);
}
DECOMP_PORT(001DA5E8, 0)

static void decomp_001DA618(void) {
    Frame frame(0x10);
    int32_t v5 = i32(kReferee);
    i32(kRefereeStarted) = 1;
    if (v5 != 0) v5 = call_at(i32(i32(v5) + 0x18), 0x1DA64C, v5);
    return ret(v5);
}
DECOMP_PORT(001DA618, 0)

static void decomp_001DA658(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v5 = i32(kReferee);
    if (v5 == 0) {
        v10 = call(f_0012A270, 0x1DA690) < 2 ? 0x7FF : 0x7DF;
    } else {
        v10 = call_at(i32(i32(v5) + 0x44), 0x1DA680, v5, self);
    }
    return ret(v10);
}
DECOMP_PORT(001DA658, 0)

static void decomp_001DA6B0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v0 = 0x3D0000;
    int32_t v5 = i32(kReferee);
    if (v5 != 0) v0 = call_at(i32(i32(v5) + 0x40), 0x1DA6D8, v5, self);
    return ret(v0);
}
DECOMP_PORT(001DA6B0, kDiffNoResult)

static void decomp_001DA6E8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v0 = 0x3D0000;
    int32_t v5 = i32(kReferee);
    if (v5 != 0) v0 = call_at(i32(i32(v5) + 0x14), 0x1DA710, v5, self);
    return ret(v0);
}
DECOMP_PORT(001DA6E8, kDiffNoResult)

static void decomp_001DA720(void) {
    Frame frame(0x10);
    int32_t v0 = 0x3D0000;
    int32_t v3 = i32(kReferee);
    if (v3 != 0) v0 = call_at(i32(i32(v3) + 0xC), 0x1DA744, v3);
    return ret(v0);
}
DECOMP_PORT(001DA720, kDiffNoResult)

static void decomp_001DA750(void) {
    Frame frame(0x10);
    int32_t v3 = i32(kReferee);
    if (v3 != 0) call_at(i32(i32(v3) + 0x10), 0x1DA774, v3);
    i32(kRefereeStarted) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(001DA750, kDiffNoResult)

static void decomp_001DA788(void) {
    Frame frame(0x30);
    int32_t v11 = result();
    int32_t v5 = i32(kReferee);
    if (v5 != 0) v11 = call_at(i32(i32(v5) + 8), 0x1DA7B4, v5, 3);
    i32(kReferee) = 0;
    int32_t v15 = i32(0x3CF1A0);
    if (v15 == 0) {
        i32(0x3CF1A0) = 0;
    } else {
        v11 = call_at(i32(i32(v15) + 8), 0x1DA7D8, v15, 3);
        i32(0x3CF1A0) = 0;
    }
    return ret(v11);
}
DECOMP_PORT(001DA788, kDiffNoResult)

static void decomp_001DA7F0(void) {
    return ret(0);
}
DECOMP_PORT(001DA7F0, 0)

static void decomp_001DA7F8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = 0;
    if (call(f_001DA5D8, 0x1DA81C) != 0) v7 = call_at(i32(i32(self) + 0x24), 0x1DA834, self, b) == 0;
    return ret(v7);
}
DECOMP_PORT(001DA7F8, 0)

static void decomp_001DA858(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v23;
    if (call(f_001DA5D8, 0x1DA87C) != 0) {
        v23 = 0;
        if (call_at(i32(i32(self) + 0x24), 0x1DA894, self, b) == 0) return ret(v23);
    }
    v23 = 1;
    return ret(v23);
}
DECOMP_PORT(001DA858, 0)

static void decomp_001DA8C0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x88), 0x1DA8D8, self));
}
DECOMP_PORT(001DA8C0, 0)

static void decomp_001DA8E8(void) {
    return ret(0);
}
DECOMP_PORT(001DA8E8, 0)

static void decomp_001DA8F0(void) {
    return ret(0);
}
DECOMP_PORT(001DA8F0, 0)

static void decomp_001DA8F8(void) {
    return ret(0);
}
DECOMP_PORT(001DA8F8, 0)

static void decomp_001DA900(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001DA900, 0)

static void decomp_001DA908(void) {
    return ret(0);
}
DECOMP_PORT(001DA908, 0)

static void decomp_001DA910(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001DA910, 0)

static void decomp_001DA918(void) {
    return ret(0);
}
DECOMP_PORT(001DA918, 0)

static void decomp_001DA920(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001DA920, 0)

static void decomp_001DA928(void) {
    return ret(0);
}
DECOMP_PORT(001DA928, 0)

static void decomp_001DA930(void) {
    return ret(0);
}
DECOMP_PORT(001DA930, 0)

static void decomp_001DA938(void) {
    return ret(0);
}
DECOMP_PORT(001DA938, 0)

static void decomp_001DA940(void) {
    return ret(0);
}
DECOMP_PORT(001DA940, 0)

static void decomp_001DA948(void) {
    return ret(0);
}
DECOMP_PORT(001DA948, 0)

static void decomp_001DA950(void) {
    return ret(0x4B0);
}
DECOMP_PORT(001DA950, 0)

static void decomp_001DA958(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001DA958, 0)

static void decomp_001DA960(void) {
    return ret(0);
}
DECOMP_PORT(001DA960, 0)

static void decomp_001DA968(void) {
    // reads register 2 on entry: v2
    return ret_f(3.0f);
}
DECOMP_PORT(001DA968, kDiffFloatRet)

static void decomp_001DA978(void) {
    return ret(0);
}
DECOMP_PORT(001DA978, 0)

static void decomp_001DA980(void) {
    return ret(0);
}
DECOMP_PORT(001DA980, 0)

static void decomp_001DA988(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x24), 0x1DA9A0, self));
}
DECOMP_PORT(001DA988, 0)

static void decomp_001DA9B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001DA9B0, 0)

static void decomp_001DA9B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001DA9B8, 0)

static void decomp_001DA9C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001DA9C0, 0)

static void decomp_001DA9C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x400720;
    if ((b & 1) == 0) return ret(0x400720);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001DA9C8, 0)

static void decomp_001DA9F0(void) {
    Frame frame(0x50);
    int32_t v7 = i32(0x48E394);
    int32_t v11 = i32(kRaceTick);
    if (v7 > 0) {
        int32_t v13 = i32(0x48E390);
        for (;;) {
            v7 = v11 < i32(v13);
            if (v7 != 0) break;
            call_at(i32(v13 + 4), 0x1DAA4C, i32(v13 + 8), i32(v13 + 0xC), i32(v13 + 0x10));
            int32_t v24 = i32(0x48E394);
            int32_t i = 0;
            i32(0x48E394) = v24 - 1;
            if (v24 - 1 > 0) {
                int32_t v28 = 0;
                for (;;) {
                    ++i;
                    int32_t v30 = v28 + i32(0x48E390);
                    u64(v30) = u64(v30 + 0x14);
                    u64(v30 + 8) = u64(v30 + 0x1C);
                    i32(v30 + 0x10) = i32(v30 + 0x24);
                    v28 += 0x14;
                    if (i >= i32(0x48E394)) break;
                }
            }
            v7 = i32(0x48E394);
            if (v7 <= 0) break;
            v13 = i32(0x48E390);
        }
    }
    return ret(v7);
}
DECOMP_PORT(001DA9F0, kDiffNoResult)

static void decomp_001DAAD8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    int32_t v64;
    int32_t v3;
    int32_t v70;
    int32_t v78;
    int32_t v84;
    int32_t v89;
    int32_t v30;
    int32_t v94;
    int32_t v36;
    int32_t v38;
    int32_t v41;
    int32_t v107;
    int32_t v49;
    int32_t v52;
    int32_t v58;
    int32_t v59;
    v3 = i32(0x48E394);
    if (v3 >= 0x40) return tail(frame, f_00331E48, 0x400808 /* "alarm: too many events!" */, b, c, d, v3, x0);
    v30 = 0;
    v36 = i32(kRaceTick) + to_int(x0 * 59.94f + 0.5f);
    if (v3 > 0) {
        v38 = i32(0x48E390);
        v41 = i32(0x48E394);
        if (v36 < i32(v38)) goto L1DABA4;
        ++v30;
        for (;;) {
            v38 += 0x14;
            if (v30 >= v3) break;
            if (v36 < i32(v38)) {
                v41 = i32(0x48E394);
                goto L1DABA4;
            }
            ++v30;
        }
    }
    v41 = i32(0x48E394);
L1DABA4:
    if (v30 < v41) {
        v49 = (v30 - v41) & 3;
        v52 = v41 * 0x14;
        if (v49 != 0) {
            if (v49 < 3) {
                v58 = i32(0x48E390);
                if (v49 < 2) {
                    --v41;
                    v59 = v52 + v58;
                    u64(v59) = u64(v59 - 0x14);
                    u64(v59 + 8) = u64(v59 - 0xC);
                    i32(v59 + 0x10) = i32(v59 - 4);
                    v52 -= 0x14;
                }
                --v41;
                v64 = v52 + i32(0x48E390);
                u64(v64) = u64(v64 - 0x14);
                u64(v64 + 8) = u64(v64 - 0xC);
                i32(v64 + 0x10) = i32(v64 - 4);
                v52 -= 0x14;
            }
            --v41;
            v70 = v52 + i32(0x48E390);
            u64(v70) = u64(v70 - 0x14);
            u64(v70 + 8) = u64(v70 - 0xC);
            i32(v70 + 0x10) = i32(v70 - 4);
            v52 -= 0x14;
            if (v30 >= v41) goto L1DAD64;
        }
        for (;;) {
            v78 = v52 + i32(0x48E390);
            v41 -= 4;
            u64(v78) = u64(v78 - 0x14);
            u64(v78 + 8) = u64(v78 - 0xC);
            i32(v78 + 0x10) = i32(v78 - 4);
            v84 = v52 + i32(0x48E390) - 0x14;
            u64(v84) = u64(v84 - 0x14);
            u64(v84 + 8) = u64(v84 - 0xC);
            i32(v84 + 0x10) = i32(v84 - 4);
            v89 = v52 + i32(0x48E390) - 0x28;
            u64(v89) = u64(v89 - 0x14);
            u64(v89 + 8) = u64(v89 - 0xC);
            i32(v89 + 0x10) = i32(v89 - 4);
            v94 = v52 + i32(0x48E390) - 0x3C;
            u64(v94) = u64(v94 - 0x14);
            u64(v94 + 8) = u64(v94 - 0xC);
            i32(v94 + 0x10) = i32(v94 - 4);
            v52 -= 0x50;
            if (v30 >= v41) break;
        }
    }
L1DAD64:
    i32(0x48E394) = i32(0x48E394) + 1;
    v107 = i32(0x48E390) + v30 * 0x14;
    i32(v107 + 0x10) = d;
    i32(v107) = v36;
    i32(v107 + 4) = self;
    i32(v107 + 8) = b;
    i32(v107 + 0xC) = c;
    return ret(v107);
}
DECOMP_PORT(001DAAD8, 0)

static void decomp_001DADA8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1DADBC, 0x48E388);
    Num r10 = f32(0x3F0FF4);
    f32(0x48E380) = r10;
    f32(0x48E384) = r10;
    return ret_f(r10, 0x490000);
}
DECOMP_PORT(001DADA8, kDiffFloatRet)

static void decomp_001DADE0(void) {
    i32(0x48E394) = 0;
    return ret(0x490000);
}
DECOMP_PORT(001DADE0, kDiffNoResult)

static void decomp_001DADF0(void) {
    Frame frame(0x20);
    int32_t v6 = result();
    int32_t v5 = i32(0x48E390);
    if (v5 == 0) {
        i32(0x48E390) = 0;
    } else {
        v6 = call(f_0012DC38, 0x1DAE14, v5);
        i32(0x48E390) = 0;
    }
    return ret(v6);
}
DECOMP_PORT(001DADF0, kDiffNoResult)

static void decomp_001DAE28(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E7D0, 0x1DAE44, 0x500, 0x4007F8 /* "alarm_event" */);
    i32(0x48E390) = v7;
    i32(0x48E394) = 0;
    return ret(v7);
}
DECOMP_PORT(001DAE28, kDiffNoResult)
