// The world of a race: its moving things, the physics steps and the participants.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_00132F68(void), f_00133118(void), f_001333B8(void), f_001333C0(void);
void f_00135EA0(void), f_00135F90(void), f_00176698(void), f_001766C8(void), f_001773B0(void), f_00177718(void), f_00178548(void);
void f_00178670(void), f_00178F58(void), f_00178FC8(void), f_00179028(void), f_00179060(void), f_00179A08(void), f_00179C30(void);
void f_0017A498(void), f_0017AAA8(void), f_0017AD08(void), f_0017AEC0(void), f_001A0228(void), f_001A2EB0(void), f_001A3040(void);
void f_001A6EE0(void), f_001ADF40(void), f_001AE140(void), f_001AE4D0(void), f_001B0490(void), f_001B3028(void), f_001B3988(void);
void f_001B54B0(void), f_001BC358(void), f_001BF8D0(void), f_001BF920(void), f_001BFA30(void), f_001D3F98(void), f_001D4190(void);
void f_001D4FC0(void), f_00212778(void), f_00213160(void), f_002CE180(void), f_00331DF0(void), f_00331E48(void), f_00333398(void);
void f_00335988(void), f_00335D00(void), f_00335D08(void), f_00336D20(void), f_003377A8(void), f_0039BB28(void), f_0039BD68(void);
void f_003A0C58(void), f_003A3CC8(void), f_003A5E1C(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_00178378(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v3 = i32(0x447408);
    int32_t v9 = i32(0x447404);
    int32_t v11 = i32(self + 0x98);
    i32(v3 * 4 + v9) = self;
    int32_t v14 = i32(v11 + 0x3C);
    i32(0x447408) = v3 + 1;
    int32_t v16 = call_at(v14, 0x1783B8, self, v9, v11, 0x440000);
    if (v16 == 0) return ret(v16);
    return tail(frame, f_001BF920);
}
DECOMP_PORT(00178378, kDiffNoResult)

static void decomp_001783E0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    int32_t v21;
    int32_t v24;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v48;
    int32_t v51;
    int32_t v69;
    int32_t v71;
    int32_t v73;
    int32_t v84;
    i32(frame.sp + 4) = 0;
    call(f_00133118, 0x178414, self, frame.sp);
    if (i32(frame.sp) >= 0) {
        v21 = call(f_001333B8, 0x178430, self);
        v24 = 0;
        call(f_00132F68, 0x17844C, self, frame.sp + 4, 8);
        call(f_001333C0, 0x178458, self, v21);
        call(f_00132F68, 0x17846C, self, frame.sp + 4, i32(i32(frame.sp + 4) + 4));
        v45 = i32(frame.sp + 4);
        v46 = i32(frame.sp);
        v47 = i32(v45);
        i32(0x447444) = v45;
        v48 = call(f_00179060, 0x178480, v47);
        if (v48 == 0) {
            v84 = call(f_00179028, 0x17850C, i32(v45));
            call(f_00331DF0, 0x178518, 0x3F90B0 /* "Can't find phobtype %s" */, v84);
            i32(b) = v24;
        } else {
            v51 = i32(v48 + 8);
            if (v51 == 0) {
                v69 = i32(v45);
                v71 = 0x3F9088 /* "Creating phobtype %s is forbidden" */;
            } else {
                v24 = call_at(v51, 0x17849C);
                if (v24 != 0) {
                    call(f_0017AEC0, 0x1784B0, v24, v46);
                    call_at(i32(i32(v24 + 0x98) + 8), 0x1784C4, v24, v45);
                    i32(b) = v24;
                    goto L17851C;
                }
                v69 = i32(v45);
                v71 = 0x3F9068 /* "Can't create phobtype %s" */;
            }
            v73 = call(f_00179028, 0x1784EC, v69);
            call(f_00331DF0, 0x1784F8, v71, v73);
            i32(b) = v24;
        }
L17851C:
        v19 = 1;
        i32(0x447444) = 0;
    } else {
        v19 = 0;
    }
    return ret(v19);
}
DECOMP_PORT(001783E0, 0)

static void decomp_00178548(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t i = 0;
    i32(frame.sp + 0x40) = i32(kRaceTick);
    call(f_003A5FD0, 0x178588, frame.sp + 0x20, 0, 0xC);
    i32(frame.sp + 0x24) = 4;
    i32(frame.sp + 0x20) = frame.sp + 0x40;
    i32(frame.sp + 0x28) = 0x3F90C8 /* "ptick" */;
    call(f_003A5FD0, 0x1785B4, frame.sp + 0x2C, 0, 0xC);
    int32_t v29 = i32(self);
    uint64_t v33 = u64(frame.sp + 0x30);
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = v33;
    call_at(i32(v29 + 8), 0x1785F8, self, frame.sp, v33);
    call(f_00176698, 0x178600, i32(kRaceTick));
    if (i32(0x447408) > 0) {
        int32_t v46 = i32(0x447404);
        for (;;) {
            int32_t v50 = i32(i * 4 + v46);
            int32_t v51 = i32(v50 + 0x98);
            ++i;
            call_at(i32(v51 + 0x18), 0x178630, v50, self, v51);
            v46 = i32(0x447404);
            if (i >= i32(0x447408)) break;
        }
    }
    call(f_001BC358, 0x178648);
    return ret(call(f_001B0490, 0x178650));
}
DECOMP_PORT(00178548, kDiffNoResult)

// WorldStepCount
static void decomp_00178670(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v129;
    int32_t v4;
    int32_t v19;
    int32_t v20;
    int32_t v17;
    int32_t v24;
    int32_t v28;
    int32_t v43;
    int32_t v46;
    int32_t v54;
    int32_t v67;
    int32_t v70;
    int32_t v73;
    int32_t v75;
    int32_t v76;
    int32_t v82;
    int32_t v85;
    int32_t v99;
    int32_t v113;
    v4 = i32(0x3C4190);
    if ((v4 & 1) != 0 && (v4 & 0x600) != 0) {
        v17 = 3;
        i32(self + 0x14) = 1;
    } else {
        v19 = 1;
        v20 = call(f_001766C8, 0x1786C8);
        v24 = 0;
        if (i32(0x3CDAC4) != 0) {
            v24 = 1;
        } else if (v20 != v19) v24 = 1;
        if (v20 == 0) {
            v19 = 0xA;
            if (i8(kRaceTick) >= 0 && (uint32_t)((u8(kRaceTick) - 0xA) & 0xFF) >= (uint32_t)0x81) call(f_00335988, 0x178748, 0x14);
        } else if (v20 == 2) {
            v28 = i32(self + 0x10);
            v19 = v28 == 0;
            i32(self + 0x10) = v28 + 1;
            if (v28 + 1 >= 8) i32(self + 0x10) = 0;
        }
        if (v24 != 0) {
            i32(self + 0x14) = 1;
        } else {
            v43 = i32(self + 0x14);
            if (v43 == 0) {
                v54 = call(f_00178FC8, 0x17878C, self);
                if (call(f_001BFA30, 0x1787A8) == 0) {
                    if (call(f_002CE180, 0x1787F4) != 0) {
                        v82 = quotient((int32_t)v54 + 0x2095, 0x412B) >= 0xD ? 0xC : quotient((int32_t)v54 + 0x2095, 0x412B);
                        goto L1788D4;
                    }
                    v85 = quotient((int32_t)v54 + 0x2095, 0x412B) < -8;
                    if (quotient((int32_t)v54 + 0x2095, 0x412B) >= 9) {
                        i32(self + 0x14) = 1;
                        v85 = quotient((int32_t)v54 + 0x2095, 0x412B) < -8;
                    }
                    if (v85 != 0) {
                        if (quotient((int32_t)v54 + 0x2095, 0x412B) < -16) {
                            call(f_00331E48, 0x17883C, 0x3F9140 /* "phystask: hey, I needed to do %d ticks. " */, quotient((int32_t)v54 + 0x2095, 0x412B));
                            v99 = call(f_00178FC8, 0x17884C, self);
                            call(f_00331E48, 0x178858, 0x3F9170 /* "phystask: deviation is %I64d usec" */, v99);
                            v113 = i32(kRaceTick) - i32(self);
                            call(f_00331E48, 0x178898, 0x3F9198 /* "phystask: tick->usec is %I64d usec" */, u64(self + 8) + ((uint64_t)((int64_t)mulh(v113, 0x412B) << 0x20) | ((uint64_t)(int64_t)(uint64_t)((int64_t)(v113 * 0x412B) << 0x20) >> 0x20)));
                            v129 = call(f_003377A8, 0x1788A4);
                            call(f_00331E48, 0x1788B0, 0x3F91C0 /* "phystask: hires time is %I64d usec" */, v129);
                        }
                        i32(self + 0x14) = 1;
                    }
                    v73 = 0 < quotient((int32_t)v54 + 0x2095, 0x412B) ? quotient((int32_t)v54 + 0x2095, 0x412B) : 0;
                    v76 = 8;
                    v75 = 7 < v73;
                } else {
                    v67 = quotient((int32_t)v54 + 0x2095, 0x412B);
                    if (quotient((int32_t)v54 + 0x2095, 0x412B) < 0) v67 = 0 - v67;
                    v70 = v43 < quotient((int32_t)v54 + 0x2095, 0x412B);
                    if (v67 >= 0xB) {
                        i32(self + 0x14) = 1;
                        v70 = v43 < quotient((int32_t)v54 + 0x2095, 0x412B);
                    }
                    v73 = v70 != 0 ? quotient((int32_t)v54 + 0x2095, 0x412B) : 0;
                    v75 = 3 < v73;
                    v76 = 4;
                }
                v82 = v75 == 0 ? v73 : v76;
L1788D4:
                if (v82 < -1) {
                    call(f_00331E48, 0x1788EC, 0x3F91E8 /* "phystask: detaching at %d ticks!" */, v82);
                    i32(self + 0x14) = 1;
                }
                v19 = 0 >= v82 ? 1 : v82;
            } else {
                i32(self) = i32(kRaceTick);
                v46 = call(f_003377A8, 0x178768);
                i32(self + 0x14) = 0;
                u64(self + 8) = (v46 + 0x2000) & -16384;
            }
        }
        v17 = v19;
    }
    return ret(v17);
}
DECOMP_PORT(00178670, 0)

static void decomp_00178930(void) {
    Frame frame(0x40);
    int32_t i = 0;
    if (i32(0x447408) > 0) {
        int32_t v10 = i32(0x447404);
        for (;;) {
            int32_t v11 = i * 4;
            ++i;
            call(f_00212778, 0x178978, i32(v11 + v10) + 0x94);
            v10 = i32(0x447404);
            if (i >= i32(0x447408)) break;
        }
    }
    return tail(frame, f_001D4FC0);
}
DECOMP_PORT(00178930, kDiffNoResult)

static void decomp_001789A0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v26;
    int32_t v37;
    int32_t v48;
    int32_t v19 = i32(0x4473C8);
    if (v19 != self) {
        if (v19 != b) {
            v26 = i32(0x4473CC);
        } else {
            i32(0x4473C8) = self;
            call(f_001D4190, 0x178A20, self, 0);
            v26 = i32(0x4473CC);
        }
    } else {
        i32(0x4473C8) = b;
        call(f_001D4190, 0x1789FC, b, 0);
        v26 = i32(0x4473CC);
    }
    if (v26 != self) {
        if (v26 != b) {
            v37 = i32(0x4473D0);
        } else {
            i32(0x4473CC) = self;
            call(f_001D4190, 0x178A58, self, 1);
            v37 = i32(0x4473D0);
        }
    } else {
        i32(0x4473CC) = b;
        call(f_001D4190, 0x178A38, b, 1);
        v37 = i32(0x4473D0);
    }
    if (v37 != self) {
        if (v37 != b) {
            v48 = i32(0x4473D4);
        } else {
            i32(0x4473D0) = self;
            call(f_001D4190, 0x178A90, self, 2);
            v48 = i32(0x4473D4);
        }
    } else {
        i32(0x4473D0) = b;
        call(f_001D4190, 0x178A70, b, 2);
        v48 = i32(0x4473D4);
    }
    if (v48 != self) {
        if (v48 == b) {
            i32(0x4473D4) = self;
            call(f_001D4190, 0x178AC8, self, 3);
        }
    } else {
        i32(0x4473D4) = b;
        call(f_001D4190, 0x178AA8, b, 3);
    }
    int32_t v72 = i32(b * 4 + kParticipantTable);
    int32_t v73 = i32(self * 4 + kParticipantTable);
    int32_t v74 = i32(v72 + 0x1E0);
    int32_t v77 = i32(v73 + 0x1E0);
    i32(frame.sp) = i32(v73 + 0xC);
    int32_t v78 = i32(v72 + 0xC);
    int32_t v79 = i32(v73 + 0x1C1C);
    int32_t v80 = i32(v72 + 0x1C1C);
    call(f_001A2EB0, 0x178B08, v73, 0);
    call(f_001A2EB0, 0x178B14, v72, 0);
    call(f_001A2EB0, 0x178B20, v73, v80);
    call(f_001A2EB0, 0x178B2C, v72, v79);
    i32(v73 + 0xC) = v78;
    i32(v73 + 0x1E0) = v74;
    int32_t v101 = i32(frame.sp);
    i32(v72 + 0x1E0) = v77;
    i32(v72 + 0xC) = v101;
    call(f_00213160, 0x178B4C, self, v74);
    return tail(frame, f_00213160, b, v77);
}
DECOMP_PORT(001789A0, kDiffNoResult)

static void decomp_00178B88(void) {
    Frame frame(0x10);
    call(f_00119290, 0x178B9C, 0x4473A8);
    Num r10 = f32(0x3F0FF4);
    f32(0x44739C) = r10;
    i32(0x447398) = (int32_t)0xFFFF0000u;
    i32(0x4473A4) = (int32_t)0xFFFF0000u;
    f32(0x4473A0) = r10;
    return ret(call(f_00179C30, 0x178BD4, 0x447380));
}
DECOMP_PORT(00178B88, 0)

static void decomp_00178BE0(void) {
    Frame frame(0xB0);
    int32_t v2 = 0x440000;
    int32_t v7 = kParticipantTable;
    int32_t v9 = 0;
    int32_t v14 = i32(kParticipantTable);
    for (;;) {
        int32_t v15 = v9 + 1;
        if (v14 == 0) break;
        uint64_t v17 = u64(v14 + 0x6C);
        uint64_t v18 = u64(v14 + 0x74);
        uint64_t v19 = u64(v14 + 0x7C);
        u64(frame.sp) = u64(v14 + 0x64);
        u64(frame.sp + 8) = v17;
        u64(frame.sp + 0x10) = v18;
        u64(frame.sp + 0x18) = v19;
        uint64_t v21 = u64(v14 + 0x8C);
        u64(frame.sp + 0x20) = u64(v14 + 0x84);
        u64(frame.sp + 0x28) = v21;
        uint64_t v23 = call_wide(f_003A3CC8, 0x178C88, Num(f32(frame.sp + 0x24)));
        uint64_t v28 = call_wide(f_003A3CC8, 0x178C94, Num(f32(frame.sp + 0x28)));
        uint64_t v33 = call_wide(f_003A3CC8, 0x178CA0, Num(f32(frame.sp + 0x2C)));
        v2 = call(f_00331E48, 0x178CBC, 0x3F9210 /* "PhysTaskDumpCars: %2d - (%3.2f, %3.2f, %3.2f) tri %d" */, v9, v23, v28, v33, i16(v14 + 0x94));
        int32_t v44 = i32(v7 + 4);
        v9 += 2;
        if (v44 == 0) break;
        uint64_t v46 = u64(v44 + 0x6C);
        uint64_t v47 = u64(v44 + 0x74);
        uint64_t v48 = u64(v44 + 0x7C);
        u64(frame.sp) = u64(v44 + 0x64);
        u64(frame.sp + 8) = v46;
        u64(frame.sp + 0x10) = v47;
        u64(frame.sp + 0x18) = v48;
        uint64_t v50 = u64(v44 + 0x8C);
        u64(frame.sp + 0x20) = u64(v44 + 0x84);
        u64(frame.sp + 0x28) = v50;
        v7 += 8;
        uint64_t v52 = call_wide(f_003A3CC8, 0x178D34, Num(f32(frame.sp + 0x24)));
        uint64_t v57 = call_wide(f_003A3CC8, 0x178D40, Num(f32(frame.sp + 0x28)));
        uint64_t v62 = call_wide(f_003A3CC8, 0x178D4C, Num(f32(frame.sp + 0x2C)));
        call(f_00331E48, 0x178D68, 0x3F9210 /* "PhysTaskDumpCars: %2d - (%3.2f, %3.2f, %3.2f) tri %d" */, v15, v52, v57, v62, i16(v44 + 0x94));
        v2 = v9 < 0x82;
        if (v2 == 0) break;
        v14 = i32(v7);
    }
    return ret(v2);
}
DECOMP_PORT(00178BE0, 0)

static void decomp_00178DA0(void) {
    return ret(i32(0x447430));
}
DECOMP_PORT(00178DA0, 0)

static void decomp_00178DB0(void) {
    return ret(i32(0x3CDAD8));
}
DECOMP_PORT(00178DB0, 0)

static void decomp_00178DC0(void) {
    Frame frame(0x20);
    call(f_00335D08, 0x178DE0);
    call(f_00335D00, 0x178DF0);
    return ret(0x447410);
}
DECOMP_PORT(00178DC0, 0)

static void decomp_00178E08(void) {
    Frame frame(0x80);
    int32_t v34;
    int32_t v35;
    int32_t v5;
    int32_t v7;
    int32_t v15;
    int32_t v17;
    int32_t v18;
    int32_t i;
    int32_t v21;
    int32_t v22;
    int32_t v25;
    v5 = i32(0x447400);
    v7 = 0;
    i32(frame.sp + 0x10) = i32(0x4473FC);
    i32(frame.sp + 0x14) = v5;
    u64(frame.sp) = u64(frame.sp + 0x10);
    v15 = 0;
    for (;;) {
        v17 = i32(frame.sp + v15);
        v18 = v7 + 1;
        if (v17 != 0) {
            i = 0;
            if (i32(v17) > 0) {
                v21 = v7 + 1;
                v22 = frame.sp + v15;
                for (;;) {
                    v25 = i * 0x108;
                    ++i;
                    call(f_001A0228, 0x178E98, i32(i32(v22) + 8) + v25);
                    v34 = i < i32(i32(v22));
                    v22 = frame.sp + v15;
                    if (v34 == 0) {
                        v7 = v21;
                        goto L178EB8;
                    }
                }
            }
        }
        v7 = v18;
L178EB8:
        v35 = (uint32_t)v7 < (uint32_t)2;
        v15 = v7 * 4;
        if (v35 == 0) return ret(v35);
    }
}
DECOMP_PORT(00178E08, 0)

static void decomp_00178EE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const uint64_t b = arg_pair(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    Num r16 = call_f(f_001773B0, 0x178F00, kKeep, b, c, d, e, f, g, h);
    return ret_f(r16, u16(self) + 4);
}
DECOMP_PORT(00178EE8, kDiffFloatRet)

static void decomp_00178F18(void) {
    Frame frame(0x10);
    const int32_t d = arg(3);
    return ret((int32_t)call(f_003A0C58, 0x178F44, i32(0x447388) + i32(kRaceTick) * 0x412B, 0x3E8, 0x412B, d));
}
DECOMP_PORT(00178F18, 0)

static void decomp_00178F58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    uint64_t v9 = u64(self + 8);
    int32_t v10 = i32(kRaceTick) - i32(self);
    int32_t v21 = call(f_003377A8, 0x178FA0, kKeep, kKeep, kKeep, d);
    return ret((int32_t)call(f_003A0C58, 0x178FAC, v21 - (v9 + ((uint64_t)((int64_t)mulh(v10, 0x412B) << 0x20) | ((uint64_t)(int64_t)(uint64_t)((int64_t)(v10 * 0x412B) << 0x20) >> 0x20))), 0x412B));
}
DECOMP_PORT(00178F58, 0)

static void decomp_00178FC8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    int32_t v8 = i32(kRaceTick) - i32(self);
    uint64_t v12 = u64(self + 8);
    return ret(call(f_003377A8, 0x179010, kKeep, kKeep, kKeep, d) - (v12 + ((uint64_t)((int64_t)mulh(v8, 0x412B) << 0x20) | ((uint64_t)(int64_t)(uint64_t)((int64_t)(v8 * 0x412B) << 0x20) >> 0x20))));
}
DECOMP_PORT(00178FC8, 0)

static void decomp_00179028(void) {
    const int32_t self = arg(0);
    i32(0x3CDBE0) = self;
    int32_t v5 = i8(0x3CDBE0);
    int32_t v6 = i8(0x3CDBE1);
    i8(0x3CDBE0) = u8(0x3CDBE3);
    i8(0x3CDBE3) = v5;
    i8(0x3CDBE1) = u8(0x3CDBE2);
    i8(0x3CDBE2) = v6;
    return ret(0x3CDBE0);
}
DECOMP_PORT(00179028, 0)

static void decomp_00179060(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(0x3CDAF0);
    int32_t v2 = 0x3CDAF0;
    if (v1 != 0) {
        for (;;) {
            if (v1 == self) return ret(v2);
            v2 += 0xC;
            int32_t v5 = i32(v2);
            v1 = v5;
            if (v5 == 0) break;
        }
    }
    return ret(0);
}
DECOMP_PORT(00179060, 0)

static void decomp_00179098(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x1790B0, 0x208, 0x3F9130 /* "ObstaclePowerUp" */);
    return ret(call(f_001ADF40, 0x1790B8, v6));
}
DECOMP_PORT(00179098, 0)

static void decomp_001790C8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x1790E0, 0xB4, 0x3F9120 /* "CheckPoint" */);
    return ret(call(f_001A6EE0, 0x1790E8, v6));
}
DECOMP_PORT(001790C8, 0)

static void decomp_001790F8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x179110, 0x218, 0x3F9118 /* "Wobble" */);
    return ret(call(f_001AE4D0, 0x179118, v6));
}
DECOMP_PORT(001790F8, 0)

static void decomp_00179128(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x179140, 0x1E8, 0x3F9108 /* "ObstacleChunk" */);
    return ret(call(f_001AE140, 0x179148, v6));
}
DECOMP_PORT(00179128, 0)

static void decomp_00179158(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x179170, 0x1EC, 0x3F90F8 /* "WheelPhob" */);
    return ret(call(f_001B3028, 0x179178, v6));
}
DECOMP_PORT(00179158, 0)

static void decomp_00179188(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x1791A0, 0x9C, 0x3F90E8 /* "PhobStatic" */);
    return ret(call(f_0017AD08, 0x1791A8, v6));
}
DECOMP_PORT(00179188, 0)

static void decomp_001791B8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x1791D0, 0x20CC, 0x3F90E0 /* "NetCar" */);
    return ret(call(f_001A3040, 0x1791D8, v6));
}
DECOMP_PORT(001791B8, 0)

static void decomp_001791E8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x179200, 0x1C7C, 0x3F90D0 /* "GhostCar" */);
    return ret(call(f_001B3988, 0x179208, v6));
}
DECOMP_PORT(001791E8, 0)

static void decomp_00179218(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v9 = i32(self);
    int32_t v12 = (uint32_t)(d + v9 + 1) < (uint32_t)0x1000;
    if (v12 != 0) {
        i8(self + v9 + 4) = b & 0xFF;
        v12 = call(f_003A5E1C, 0x179268, self + i32(self) + 5, c, d);
        i32(self) = i32(self) + d + 1;
    }
    return ret(v12);
}
DECOMP_PORT(00179218, 0)

static void decomp_00179290(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = i32(0x447404);
    i32(self) = v2;
    i32(b) = i32(0x447408);
    return ret(v2);
}
DECOMP_PORT(00179290, kDiffNoResult)

static void decomp_001792B0(void) {
    const int32_t self = arg(0);
    if ((uint32_t)(self - 0x11) < (uint32_t)0xD && (self == 0x11 || self == 0x13 || self == 0x16 || self == 0x18 || self == 0x1D)) return ret(1);
    return ret(0);
}
DECOMP_PORT(001792B0, 0)

static void decomp_001794D8(void) {
    Frame frame(0x10);
    call(f_00333398, 0x1794E8, 0);
    call(f_00333398, 0x1794F0, 1);
    call(f_00333398, 0x1794F8, 2);
    call(f_00333398, 0x179500, 3);
    return ret(call(f_00333398, 0x179508, 4));
}
DECOMP_PORT(001794D8, kDiffNoResult)

static void decomp_00179518(void) {
    Frame frame(0x60);
    int32_t v7 = i32(0x447408);
    int32_t i = 0;
    i32(0x3CDAE4) = 0;
    if (v7 > 0) {
        int32_t v13 = i32(0x447404);
        for (;;) {
            int32_t v16 = i32(i * 4 + v13);
            int32_t v21 = call_at(i32(i32(v16 + 0x98) + 0x40), 0x179574, v16);
            int32_t v25 = i32(0x447408);
            if (v21 != 0) {
                int32_t v30 = call_at(i32(i32(v16 + 0x98) + 0x3C), 0x17958C, v16);
                int32_t v34 = i32(0x3CDAE4);
                if (v30 != 0) {
                    i32(v34 * 4 + 0x3CDBE8) = v16;
                    i32(0x3CDAE4) = v34 + 1;
                }
                v25 = i32(0x447408);
            }
            ++i;
            v7 = i < v25;
            v13 = i32(0x447404);
            if (v7 == 0) break;
        }
    }
    return ret(v7);
}
DECOMP_PORT(00179518, 0)

static void decomp_001795E8(void) {
    return ret(i32(0x447440) + 0x8D80);
}
DECOMP_PORT(001795E8, 0)

static void decomp_001795F8(void) {
    return ret(i32(0x447424));
}
DECOMP_PORT(001795F8, 0)

static void decomp_00179608(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v2 = self * 8;
    i32(v2 + 0x4473D8) = (b << 0x10) | (c & 0xFFFF);
    int32_t v12 = i32(v2 + 0x4473DC);
    i32(v2 + 0x4473DC) = v12 + 1;
    return ret(v12 + 1);
}
DECOMP_PORT(00179608, 0)

static void decomp_00179640(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    if (i32(0x44737C) == 0) {
        i32(0x44737C) = 1;
        call(f_00331E48, 0x17967C, 0x3F8FC8, 0x3F9030 /* "ConvertPTimeToPhysicsTick: bad approximation" */);
    }
    int32_t v33 = call(f_003A0C58, 0x1796B8, ((uint64_t)((int64_t)mulh(self, 0x3E8) << 0x20) | ((uint64_t)(int64_t)(uint64_t)((int64_t)(self * 0x3E8) << 0x20) >> 0x20)) - u64(0x447388), 0x412B);
    return ret(i32(0x447380) + (int32_t)v33);
}
DECOMP_PORT(00179640, 0)

static void decomp_001796E0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    if (i32(0x447378) == 0) {
        i32(0x447378) = 1;
        call(f_00331E48, 0x179718, 0x3F8FC8, 0x3F9000 /* "ConvertPhysicsTickToPTime: bad approximation" */);
    }
    int32_t v21 = self - i32(0x447380);
    return ret((int32_t)call(f_003A0C58, 0x179758, u64(0x447388) + ((uint64_t)((int64_t)mulh(v21, 0x412B) << 0x20) | ((uint64_t)(int64_t)(uint64_t)((int64_t)(v21 * 0x412B) << 0x20) >> 0x20)), 0x3E8, 0x412B));
}
DECOMP_PORT(001796E0, 0)

static void decomp_00179770(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    if (i32(0x447374) == 0) {
        i32(0x447374) = 1;
        call(f_00331E48, 0x1797AC, 0x3F8FC8, 0x3F8FD0 /* "ConvertPTimeToPhysicsTime: bad approximation" */);
    }
    int32_t v38 = (int32_t)call(f_003A0C58, 0x1797E8, ((uint64_t)((int64_t)mulh(self, 0x3E8) << 0x20) | ((uint64_t)(int64_t)(uint64_t)((int64_t)(self * 0x3E8) << 0x20) >> 0x20)) - u64(0x447388), 0x412B);
    return ret_f(to_float(i32(0x447380) + v38) * 0.016683351f, v38);
}
DECOMP_PORT(00179770, kDiffFloatRet)

static void decomp_00179828(void) {
    Frame frame(0x10);
    const int32_t d = arg(3);
    int32_t v6 = call(f_00178F58, 0x17983C, 0x447380, kKeep, kKeep, d);
    return ret_f(to_float(v6) * 0.016683351f, v6);
}
DECOMP_PORT(00179828, kDiffFloatRet)

static void decomp_00179868(void) {
    return ret(i32(0x447454));
}
DECOMP_PORT(00179868, 0)

static void decomp_00179878(void) {
    const int32_t self = arg(0);
    i32(0x447450) = self;
    return ret(0x440000);
}
DECOMP_PORT(00179878, kDiffNoResult)

static void decomp_00179888(void) {
    return ret(i32(0x44744C));
}
DECOMP_PORT(00179888, 0)

static void decomp_00179898(void) {
    const int32_t self = arg(0);
    i32(0x447448) = self;
    return ret(0x440000);
}
DECOMP_PORT(00179898, kDiffNoResult)

static void decomp_001798A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v11;
    int32_t v7 = call(f_00179060, 0x1798C0, self);
    if (v7 == 0) {
        int32_t v14 = call(f_00179028, 0x1798DC, self);
        call(f_00331DF0, 0x1798E8, 0x3F8FA0 /* "Can't find message size for type %s" */, v14);
        v11 = -1;
    } else {
        v11 = i32(v7 + 4);
    }
    return ret(v11);
}
DECOMP_PORT(001798A8, 0)

static void decomp_00179900(void) {
    i32(0x44743C) = 1;
    return ret(1);
}
DECOMP_PORT(00179900, 0)

static void decomp_00179910(void) {
    i32(0x44743C) = 1;
    return ret(1);
}
DECOMP_PORT(00179910, kDiffNoResult)

static void decomp_00179920(void) {
    const int32_t self = arg(0);
    return ret(i32((-1 >= self ? 0 : self) * 4 + 0x4473C8));
}
DECOMP_PORT(00179920, 0)

static void decomp_00179948(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v31;
    int32_t v12 = 0;
    call(f_00335D08, 0x179978);
    int32_t v17 = i32(0x4473FC);
    int32_t i = 0;
    if (i32(v17) > 0) {
        int32_t v20 = i32(v17 + 8);
        if (i32(v20 + 0x30) != self) {
            int32_t v22 = i32(0x4473FC);
            for (;;) {
                ++i;
                if (i >= i32(v22)) break;
                v31 = i * 0x108 + i32(v22 + 8);
                v22 = i32(0x4473FC);
                if (i32(v31 + 0x30) == self) {
                    v12 = v31;
                    break;
                }
            }
        } else {
            v12 = v20;
        }
    }
    call(f_00335D00, 0x1799E8);
    return ret(v12);
}
DECOMP_PORT(00179948, 0)

static void decomp_00179A20(void) {
    Frame frame(0x20);
    call(f_00336D20, 0x179A34);
    int32_t v10 = call(f_00178670, 0x179A40, 0x447380);
    int32_t v13 = v10;
    if (v10 > 0) {
        int32_t v15 = (0 - v13) & 3;
        if (v15 != 0) {
            if (v15 < 3) {
                if (v15 < 2) {
                    --v13;
                    call(f_00177718, 0x179A70);
                }
                --v13;
                call(f_00177718, 0x179A78);
            }
            --v13;
            v10 = call(f_00177718, 0x179A80);
            if (v13 == 0) return ret(v10);
        }
        for (;;) {
            v13 -= 4;
            call(f_00177718, 0x179A90);
            call(f_00177718, 0x179A98);
            call(f_00177718, 0x179AA0);
            v10 = call(f_00177718, 0x179AA8);
            if (v13 == 0) break;
        }
    }
    return ret(v10);
}
DECOMP_PORT(00179A20, kDiffNoResult)

static void decomp_00179AC0(void) {
    return ret(i32(0x447434));
}
DECOMP_PORT(00179AC0, 0)

static void decomp_00179AD0(void) {
    int32_t v1 = i32(0x447434);
    i32(0x447434) = v1 + 1;
    return ret(v1 + 1);
}
DECOMP_PORT(00179AD0, kDiffNoResult)

static void decomp_00179AE8(void) {
    return ret(i32(0x447444));
}
DECOMP_PORT(00179AE8, 0)

static void decomp_00179AF8(void) {
    const int32_t self = arg(0);
    i32(0x447400) = self;
    return ret(0x440000);
}
DECOMP_PORT(00179AF8, kDiffNoResult)

static void decomp_00179B08(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00135EA0, 0x179B1C, frame.sp, self);
    return ret(call(f_00178548, 0x179B24, frame.sp));
}
DECOMP_PORT(00179B08, kDiffNoResult)

static void decomp_00179B30(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00135F90, 0x179B44, frame.sp, self);
    return ret(call(f_00178548, 0x179B4C, frame.sp));
}
DECOMP_PORT(00179B30, kDiffNoResult)

static void decomp_00179B58(void) {
    Frame frame(0x40);
    int32_t v5 = i32(0x447408);
    int32_t i = 0;
    if (v5 > 0) {
        int32_t v10 = i32(0x447404);
        for (;;) {
            int32_t v13 = i32(i * 4 + v10);
            int32_t v14 = i32(v13 + 0x98);
            ++i;
            call_at(i32(v14 + 0x14), 0x179BA4, v13, v14);
            v5 = i < i32(0x447408);
            v10 = i32(0x447404);
            if (v5 == 0) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(00179B58, kDiffNoResult)

static void decomp_00179BD0(void) {
    Frame frame(0x10);
    call(f_001B54B0, 0x179BE0);
    call(f_001BF8D0, 0x179BE8);
    int32_t v10 = call(f_001D3F98, 0x179BF0, 0);
    int32_t car = call(f_00179A08, 0x179BF8, v10);
    if (i32(car + 0x1E0) == 0x54) call(f_001D4190, 0x179C14, 0, 0);
    int32_t v27 = i32(0x447434);
    i32(0x447434) = v27 + 1;
    return ret(v27 + 1);
}
DECOMP_PORT(00179BD0, kDiffNoResult)

static void decomp_00179C30(void) {
    const int32_t self = arg(0);
    i32(self + 0x10) = 0;
    i32(self + 0x14) = 1;
    return ret(1);
}
DECOMP_PORT(00179C30, 0)

static void decomp_00179C40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x28) = 0;
    i32(self + 0x30) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    f32(self + 0x64) = 1.0f;
    f32(self + 0x84) = 1.0f;
    i32(self + 0x68) = 0;
    i32(self + 0x6C) = 0;
    i32(self + 0x70) = 0;
    f32(self + 0x74) = 1.0f;
    i32(self + 0x78) = 0;
    i32(self + 0x7C) = 0;
    i32(self + 0x80) = 0;
    int32_t v9 = i32(b);
    i32(self + 0x88) = 0;
    i32(self + 0xC) = v9;
    i32(self + 0x90) = 0;
    i32(self + 8) = b;
    i32(self) = 0;
    i32(self + 0x8C) = 0;
    return tail(f_00212778, self + 0x94);
}
DECOMP_PORT(00179C40, 0)

static void decomp_00179CB8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self) = 0;
    call(f_0017A498, 0x179CD0, self);
    return tail(frame, f_00212778, self + 0x94);
}
DECOMP_PORT(00179CB8, 0)

static void decomp_00179CE8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v4 = 0x3F9360;
    i32(self + 0x98) = 0x3F9360;
    int32_t v11 = i32(self + 0x24);
    int32_t v12 = 0;
    if (v11 <= 0) {
        v14 = b & 1;
    } else {
        v14 = b & 1;
        v4 = v12 * 4;
        for (;;) {
            int32_t v17 = i32(self + v4 + 0x10);
            if (v17 == 0) {
                ++v12;
            } else {
                call_at(i32(i32(v17 + 0x1C) + 8), 0x179D48, v17, 3);
                v11 = i32(self + 0x24);
                ++v12;
            }
            v4 = v12 * 4;
            if (v12 >= v11) break;
        }
    }
    if (v14 == 0) return ret(v4);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00179CE8, 0)

static void decomp_00179DA8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x179DD8, frame.sp, 0, 0xC);
    i32(frame.sp) = self;
    i32(frame.sp + 4) = 4;
    i32(frame.sp + 8) = 0x3F92A0 /* "status" */;
    call(f_003A5FD0, 0x179E00, frame.sp + 0xC, 0, 0xC);
    int32_t i = 0;
    i32(frame.sp + 0xC) = self + 4;
    i32(frame.sp + 0x14) = 0x3F92A8 /* "offset" */;
    i32(frame.sp + 0x10) = 4;
    call(f_003A5FD0, 0x179E2C, frame.sp + 0x18, 0, 0xC);
    i32(frame.sp + 0x18) = self + 0xC;
    i32(frame.sp + 0x20) = 0x3F92B0 /* "type" */;
    i32(frame.sp + 0x1C) = 4;
    call(f_003A5FD0, 0x179E54, frame.sp + 0x24, 0, 0xC);
    i32(frame.sp + 0x24) = self + 0x20;
    i32(frame.sp + 0x28) = 4;
    i32(frame.sp + 0x2C) = 0x3F92B8 /* "num_volumes" */;
    call(f_003A5FD0, 0x179E7C, frame.sp + 0x30, 0, 0xC);
    i32(frame.sp + 0x34) = 0xC;
    i32(frame.sp + 0x30) = self + 0x28;
    i32(frame.sp + 0x38) = 0x3F92C8 /* "model_offset" */;
    call(f_003A5FD0, 0x179EA8, frame.sp + 0x3C, 0, 0xC);
    i32(frame.sp + 0x40) = 0x30;
    i32(frame.sp + 0x3C) = self + 0x64;
    i32(frame.sp + 0x44) = 0x3F92D8 /* "frame" */;
    call(f_003A5FD0, 0x179ED4, frame.sp + 0x48, 0, 0xC);
    int32_t v79 = call_at(i32(i32(b) + 8), 0x179EE8, b, frame.sp);
    if (i32(self + 0x24) > 0) {
        v79 = i * 4;
        for (;;) {
            int32_t v86 = i32(self + v79 + 0x10);
            int32_t v87 = i32(v86 + 0x1C);
            ++i;
            call_at(i32(v87 + 0x10), 0x179F14, v86, b, v87);
            v79 = i * 4;
            if (i >= i32(self + 0x24)) break;
        }
    }
    return ret(v79);
}
DECOMP_PORT(00179DA8, 0)

static void decomp_00179F40(void) {
    Frame frame(0x190);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    i32(frame.sp + 0x80) = self;
    int32_t v25 = u8(b);
    int32_t v26 = u8(b + 1);
    i32(frame.sp + 0xA0) = self + 0x64;
    int32_t v27 = u8(b + 2);
    i32(frame.sp + 0x84) = d;
    int32_t v29 = u8(b + 3);
    i32(frame.sp + 0x88) = e;
    int32_t v33 = u8(b + 4);
    int32_t v34 = u8(b + 5);
    u64(frame.sp + 0x98) = u8(c);
    int32_t v36 = u8(c + 1);
    u64(frame.sp + 0x90) = u8(c + 2);
    int32_t v37 = u8(c + 3);
    int32_t v38 = u8(c + 4);
    int32_t v39 = u8(c + 5);
    int32_t v41 = u8(b + 0x11);
    int32_t v42 = u8(b + 7);
    int32_t v43 = u8(b + 8);
    int32_t v44 = u8(b + 9);
    int32_t v45 = u8(b + 0xA);
    int32_t v46 = u8(b + 0xB);
    int32_t v47 = u8(b + 0xC);
    int32_t v48 = u8(b + 0xD);
    int32_t v49 = u8(b + 0xE);
    int32_t v50 = u8(b + 0xF);
    int32_t v51 = u8(b + 0x10);
    i8(frame.sp + 0x24) = u8(b + 6);
    i8(frame.sp + 0x25) = v42;
    i8(frame.sp + 0x26) = v43;
    i8(frame.sp + 0x27) = v44;
    i8(frame.sp + 0x28) = v45;
    i8(frame.sp + 0x29) = v46;
    i8(frame.sp + 0x2A) = v47;
    i8(frame.sp + 0x2B) = v48;
    i8(frame.sp + 0x2C) = v49;
    i8(frame.sp + 0x2D) = v50;
    i8(frame.sp + 0x2E) = v51;
    i8(frame.sp + 0x2F) = v41;
    int32_t v53 = u8(c + 0x11);
    int32_t v54 = u8(c + 7);
    int32_t v55 = u8(c + 8);
    int32_t v56 = u8(c + 9);
    int32_t v57 = u8(c + 0xA);
    int32_t v58 = u8(c + 0xB);
    int32_t v59 = u8(c + 0xC);
    int32_t v60 = u8(c + 0xD);
    int32_t v61 = u8(c + 0xE);
    int32_t v62 = u8(c + 0xF);
    int32_t v63 = u8(c + 0x10);
    i8(frame.sp + 0x54) = u8(c + 6);
    i8(frame.sp + 0x55) = v54;
    i8(frame.sp + 0x56) = v55;
    i8(frame.sp + 0x57) = v56;
    i8(frame.sp + 0x58) = v57;
    i8(frame.sp + 0x59) = v58;
    i8(frame.sp + 0x5A) = v59;
    i8(frame.sp + 0x5B) = v60;
    i8(frame.sp + 0x5C) = v61;
    i8(frame.sp + 0x5D) = v62;
    i8(frame.sp + 0x5E) = v63;
    i8(frame.sp + 0x5F) = v53;
    Num r126 = max(0.0f, min(to_float(((uint64_t)((int64_t)v26 << 8) | v25) & 0xFFFF) / 65535.0f, 1.0f)) * 12.566371f + -6.2831855f;
    Num r128 = max(0.0f, min(to_float(((uint64_t)((int64_t)v29 << 8) | v27) & 0xFFFF) / 65535.0f, 1.0f)) * 12.566371f + -6.2831855f;
    Num r130 = max(0.0f, min(to_float(((uint64_t)((int64_t)v34 << 8) | v33) & 0xFFFF) / 65535.0f, 1.0f)) * 12.566371f + -6.2831855f;
    Num r136 = sqrt(r126 * r126 + r128 * r128 + r130 * r130);
    f32(frame.sp + 0x60) = r126;
    f32(frame.sp + 0x64) = r128;
    f32(frame.sp + 0x68) = r130;
    f32(frame.sp + 0x70) = max(0.0f, min(to_float(((uint64_t)((int64_t)v36 << 8) | u64(frame.sp + 0x98)) & 0xFFFF) / 65535.0f, 1.0f)) * 12.566371f + -6.2831855f;
    f32(frame.sp + 0x78) = max(0.0f, min(to_float(((uint64_t)((int64_t)v39 << 8) | v38) & 0xFFFF) / 65535.0f, 1.0f)) * 12.566371f + -6.2831855f;
    f32(frame.sp + 0x74) = max(0.0f, min(to_float(((uint64_t)((int64_t)v37 << 8) | u64(frame.sp + 0x90)) & 0xFFFF) / 65535.0f, 1.0f)) * 12.566371f + -6.2831855f;
    if (!(0.0001f < r136)) {
        f32(frame.sp + 0x1C) = 0.0f;
        f32(frame.sp + 0x20) = 1.0f;
        f32(frame.sp) = 1.0f;
        f32(frame.sp + 4) = 0.0f;
        f32(frame.sp + 8) = 0.0f;
        f32(frame.sp + 0xC) = 0.0f;
        f32(frame.sp + 0x10) = 1.0f;
        f32(frame.sp + 0x14) = 0.0f;
        f32(frame.sp + 0x18) = 0.0f;
    } else {
        Num r146 = 1.0f / r136;
        Num r148 = r146 * r130;
        Num r149 = r146 * r128;
        Num r150 = r146 * r126;
        Num r153 = call_f(f_0039BD68, 0x17A234, r136);
        Num r158 = call_f(f_0039BB28, 0x17A240, r136);
        Num r159 = 1.0f - r158;
        Num r161 = r153 * r148;
        Num r164 = r159 * r150;
        Num r167 = r164 * r148;
        Num r168 = r164 * r149;
        Num r169 = r153 * r149;
        Num r173 = r153 * r150;
        Num r174 = r159 * r149 * r148;
        f32(frame.sp + 0xC) = r168 - r161;
        f32(frame.sp + 4) = r168 + r161;
        f32(frame.sp + 8) = r167 - r169;
        f32(frame.sp) = r159 * (r150 * r150) + r158;
        f32(frame.sp + 0x14) = r174 + r173;
        f32(frame.sp + 0x10) = r159 * (r149 * r149) + r158;
        f32(frame.sp + 0x18) = r167 + r169;
        f32(frame.sp + 0x1C) = r174 - r173;
        f32(frame.sp + 0x20) = r159 * (r148 * r148) + r158;
    }
    Num r185 = f32(frame.sp + 0x70);
    Num r186 = f32(frame.sp + 0x74);
    Num r187 = f32(frame.sp + 0x78);
    Num r194 = sqrt(r185 * r185 + r186 * r186 + r187 * r187);
    if (!(0.0001f < r194)) {
        i32(frame.sp + 0x34) = 0;
        f32(frame.sp + 0x30) = 1.0f;
        i32(frame.sp + 0x38) = 0;
        i32(frame.sp + 0x3C) = 0;
        f32(frame.sp + 0x40) = 1.0f;
        i32(frame.sp + 0x44) = 0;
        i32(frame.sp + 0x48) = 0;
        i32(frame.sp + 0x4C) = 0;
        f32(frame.sp + 0x50) = 1.0f;
    } else {
        Num r199 = 1.0f / r194;
        Num r200 = r199 * r187;
        Num r201 = r199 * r186;
        Num r202 = r199 * r185;
        Num r205 = call_f(f_0039BD68, 0x17A350, r194);
        Num r210 = call_f(f_0039BB28, 0x17A35C, r194);
        Num r211 = 1.0f - r210;
        Num r214 = r211 * r202;
        Num r217 = r214 * r200;
        Num r218 = r211 * r201 * r200;
        Num r219 = r205 * r202;
        Num r220 = r205 * r200;
        Num r223 = r214 * r201;
        Num r224 = r205 * r201;
        f32(frame.sp + 0x4C) = r218 - r219;
        f32(frame.sp + 0x3C) = r223 - r220;
        f32(frame.sp + 0x48) = r217 + r224;
        f32(frame.sp + 0x50) = r211 * (r200 * r200) + r210;
        f32(frame.sp + 0x30) = r211 * (r202 * r202) + r210;
        f32(frame.sp + 0x40) = r211 * (r201 * r201) + r210;
        f32(frame.sp + 0x34) = r223 + r220;
        f32(frame.sp + 0x38) = r217 - r224;
        f32(frame.sp + 0x44) = r218 + r219;
    }
    call(f_0017AAA8, 0x17A424, i32(frame.sp + 0xA0), frame.sp, frame.sp + 0x30, x0);
    call(f_0017A498, 0x17A42C, i32(frame.sp + 0x80));
    i32(i32(frame.sp + 0x88)) = 0x12;
    i32(i32(frame.sp + 0x84)) = 0x12;
    return ret(0x12);
}
DECOMP_PORT(00179F40, 0)
