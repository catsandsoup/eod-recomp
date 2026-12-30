// Parts of a car in the Career: what each one does to it.
// Files: part.res.
// Names it looks up (settings, widgets, parts): info.
// State: 0x3D90E8, 0x4AAF4C, 0x4AAF48.
// Called by: career_pages, career_data, car_setup, town_pages, town, eves, career_results.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_001120D8(void), f_00119290(void), f_00124F60(void), f_00124F78(void), f_00124F90(void), f_00125008(void), f_001253A0(void);
void f_00125558(void), f_00125590(void), f_00132798(void), f_00132890(void), f_002DC658(void), f_002DCFB0(void), f_002DD080(void);
void f_002DD088(void), f_003A5FD0(void), f_003A72D8(void);
}

using namespace decomp_lang;

// CarPartsStaticInit
static void decomp_002DCDA0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2DCDB4, 0x4AAF20));
}
DECOMP_PORT(002DCDA0, 0)

// CarLayoutHoldForTrack
static void decomp_002DCDC0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(0x3D90E8);
    for (;;) {
        int32_t v12 = v8 + 0x2458;
        if (v8 == 0) {
            v8 = call(f_002DC658, 0x2DCE1C, self, b);
            break;
        }
        if (call(f_003A72D8, 0x2DCDF8, v12, self) == 0) {
            i32(v8 + 0x2478) = i32(v8 + 0x2478) + 1;
            break;
        }
        v8 = i32(v8 + 0x247C);
    }
    return ret(v8);
}
DECOMP_PORT(002DCDC0, 0)

// CarLayoutHoldFor
static void decomp_002DCEB0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(0x3D90E8);
    for (;;) {
        int32_t v12 = v8 + 0x2458;
        if (v8 == 0) {
            v8 = call(f_002DC658, 0x2DCF0C, self, b);
            break;
        }
        if (call(f_003A72D8, 0x2DCEE8, v12, self) == 0) {
            i32(v8 + 0x2478) = i32(v8 + 0x2478) + 1;
            break;
        }
        v8 = i32(v8 + 0x247C);
    }
    return ret(v8);
}
DECOMP_PORT(002DCEB0, 0)

// TableValueIfThere
static void decomp_002DCF30(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v20;
    if (call_at(i32(i32(self) + 0x10), 0x2DCF54, self, b) == 0) {
        v20 = 0;
    } else {
        v20 = call_at(i32(i32(self) + 8), 0x2DCF6C, self, b);
    }
    return ret(v20);
}
DECOMP_PORT(002DCF30, 0)

// CarPartsStaticInit2
static void decomp_002DCF90(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2DCFA4, 0x4AAF28));
}
DECOMP_PORT(002DCF90, 0)

// HeatPartsNothing
static void decomp_002DD080(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002DD080, kDiffNoResult)

// HeatPartsResetAll
static void decomp_002DD088(void) {
    Frame frame(0x10);
    call(f_002DCFB0, 0x2DD098, 0);
    call(f_002DCFB0, 0x2DD0A0, 1);
    call(f_002DCFB0, 0x2DD0A8, 2);
    return ret(call(f_002DCFB0, 0x2DD0B0, 3));
}
DECOMP_PORT(002DD088, kDiffNoResult)

// PartArchiveOpen
static void decomp_002DD0C0(void) {
    Frame frame(0x10);
    call(f_00132890, 0x2DD0D4, 0x41E5E0 /* "part.res" */);
    return tail(frame, f_002DD088);
}
DECOMP_PORT(002DD0C0, kDiffNoResult)

// PartArchiveClose
static void decomp_002DD0E0(void) {
    Frame frame(0x10);
    call(f_002DD080, 0x2DD0F0);
    return tail(frame, f_00132798, 0x41E5E0 /* "part.res" */);
}
DECOMP_PORT(002DD0E0, kDiffNoResult)

// CarPartsStaticInit3
static void decomp_002DD108(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2DD11C, 0x4AAF30));
}
DECOMP_PORT(002DD108, 0)

// CarPartsStaticInit4
static void decomp_002DD1A8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2DD1BC, 0x4AAF38));
}
DECOMP_PORT(002DD1A8, 0)

// CarStateRepair
static void decomp_002DD250(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v80;
    int32_t v9 = self + 4;
    Num r14 = f32(self + 0x294);
    int32_t v23 = 0xA3;
    i32(self + 0x29C) = 0;
    Num r24 = max(r14 - x0, f32(self + 0x298));
    f32(self + 0x294) = r24;
    Num r30 = 1.0f - r24 / max(0.001f, r14);
    for (;;) {
        Num r37 = to_float(u8(v9));
        Num r40 = to_float(u8(v9 + 2));
        Num r42 = to_float(u8(v9 + 1));
        Num r45 = to_float(u8(v9 + 3));
        --v23;
        int32_t v64 = to_int(r37 + r30 * (128.0f - r37) + 0.5f);
        int32_t v66 = to_int(r42 + r30 * (128.0f - r42) + 0.5f);
        int32_t v68 = to_int(r40 + r30 * (128.0f - r40) + 0.5f);
        int32_t v70 = to_int(r45 + r30 * -r45 + 0.5f);
        int32_t v73 = 0 >= v64 ? 0 : v64;
        int32_t v76 = 0 >= v66 ? 0 : v66;
        int32_t v77 = 0 >= v70 ? 0 : v70;
        int32_t v78 = 0 >= v68 ? 0 : v68;
        v80 = 0xFE < v76;
        i8(v9) = 0xFE >= v73 ? v73 : 0xFF;
        i8(v9 + 1) = v80 == 0 ? v76 : 0xFF;
        i8(v9 + 2) = 0xFE >= v78 ? v78 : 0xFF;
        i8(v9 + 3) = 0xFE >= v77 ? v77 : 0xFF;
        v9 += 4;
        if (v23 < 0) {
            i8(self + 0x2A0) = 0;
            i8(self + 0x2A7) = 0;
            i8(self + 0x2A6) = 0;
            i8(self + 0x2A5) = 0;
            i8(self + 0x2A4) = 0;
            i8(self + 0x2A3) = 0;
            i8(self + 0x2A2) = 0;
            i8(self + 0x2A1) = 0;
            i8(self + 0x2AF) = 0;
            i8(self + 0x2A8) = 0;
            i8(self + 0x2AE) = 0;
            i8(self + 0x2AD) = 0;
            i8(self + 0x2AC) = 0;
            i8(self + 0x2AB) = 0;
            i8(self + 0x2AA) = 0;
            i8(self + 0x2A9) = 0;
            return ret(v80);
        }
    }
}
DECOMP_PORT(002DD250, kDiffNoResult)

// CarPartsStaticInit5
static void decomp_002DD428(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2DD43C, 0x4AAF40));
}
DECOMP_PORT(002DD428, 0)

// CarStateHealth
static void decomp_002DD4D8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x290));
}
DECOMP_PORT(002DD4D8, kDiffFloatRet)

// CarStateHealthAgain
static void decomp_002DD4E0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x290));
}
DECOMP_PORT(002DD4E0, kDiffFloatRet | kDiffNoResult)

// CarStateDefaultParts
static void decomp_002DD4E8(void) {
    return ret(0x41E678);
}
DECOMP_PORT(002DD4E8, 0)

// CarStateCopyIn
static void decomp_002DD4F8(void) {
    const int32_t self = arg(0);
    int32_t b = arg(1);
    int32_t v1 = self + 4;
    int32_t v6 = b + 0x2A0;
    if (((b | v1) & 7) == 0) {
        for (;;) {
            uint64_t v12 = u64(b + 8);
            uint64_t v13 = u64(b + 0x10);
            uint64_t v14 = u64(b + 0x18);
            u64(v1) = u64(b);
            u64(v1 + 8) = v12;
            u64(v1 + 0x10) = v13;
            u64(v1 + 0x18) = v14;
            b += 0x20;
            v1 += 0x20;
            if (b == v6) break;
        }
    } else {
        for (;;) {
            uint64_t v8 = u64(b + 8);
            uint64_t v9 = u64(b + 0x10);
            uint64_t v10 = u64(b + 0x18);
            u64(v1) = u64(b);
            u64(v1 + 8) = v8;
            u64(v1 + 0x10) = v9;
            u64(v1 + 0x18) = v10;
            b += 0x20;
            v1 += 0x20;
            if (b == v6) break;
        }
    }
    uint64_t v15 = u64(b);
    int32_t v16 = i32(b + 8);
    u64(v1) = v15;
    i32(v1 + 8) = v16;
    return ret(v15);
}
DECOMP_PORT(002DD4F8, kDiffNoResult)

// CarStateCopyOut
static void decomp_002DD5B8(void) {
    const int32_t self = arg(0);
    int32_t b = arg(1);
    int32_t v1 = self + 4;
    if (((v1 | b) & 7) == 0) {
        for (;;) {
            uint64_t v11 = u64(v1 + 8);
            uint64_t v12 = u64(v1 + 0x10);
            uint64_t v13 = u64(v1 + 0x18);
            u64(b) = u64(v1);
            u64(b + 8) = v11;
            u64(b + 0x10) = v12;
            u64(b + 0x18) = v13;
            v1 += 0x20;
            b += 0x20;
            if (v1 == self + 0x2A4) break;
        }
    } else {
        for (;;) {
            uint64_t v7 = u64(v1 + 8);
            uint64_t v8 = u64(v1 + 0x10);
            uint64_t v9 = u64(v1 + 0x18);
            u64(b) = u64(v1);
            u64(b + 8) = v7;
            u64(b + 0x10) = v8;
            u64(b + 0x18) = v9;
            v1 += 0x20;
            b += 0x20;
            if (v1 == self + 0x2A4) break;
        }
    }
    uint64_t v14 = u64(v1);
    int32_t v15 = i32(v1 + 8);
    u64(b) = v14;
    i32(b + 8) = v15;
    return ret(v14);
}
DECOMP_PORT(002DD5B8, 0)

// CarStateClear
static void decomp_002DD678(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v15;
    call(f_003A5FD0, 0x2DD698, self + 4, 0, 0x2AC);
    i32(self + 0x294) = 0;
    i32(self + 0x298) = 0;
    int32_t v13 = self + 4;
    i32(self + 0x29C) = 0;
    int32_t v14 = 0xA3;
    for (;;) {
        i8(v13) = 0x80;
        v15 = v13 + 4;
        i8(v13 + 1) = 0x80;
        i8(v13 + 2) = 0x80;
        int32_t v17 = v13 + 0xC;
        i8(v13 + 4) = 0x80;
        v14 -= 4;
        i8(v15 + 2) = 0x80;
        i8(v15 + 1) = 0x80;
        i8(v13 + 8) = 0x80;
        i8(v13 + 0xA) = 0x80;
        i8(v13 + 9) = 0x80;
        i8(v13 + 0xC) = 0x80;
        i8(v17 + 2) = 0x80;
        v13 += 0x10;
        i8(v17 + 1) = 0x80;
        if (v14 < 0) return ret(v15);
    }
}
DECOMP_PORT(002DD678, 0)

// CarStateLostForGood
static void decomp_002DD708(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x298));
}
DECOMP_PORT(002DD708, kDiffFloatRet | kDiffNoResult)

// CarStateDamage
static void decomp_002DD710(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x294));
}
DECOMP_PORT(002DD710, kDiffFloatRet)

// CarStatesClear
static void decomp_002DD780(void) {
    Frame frame(0x50);
    int32_t v5 = i32(0x4AAF4C);
    int32_t v6 = 0;
    if (v5 > 0) {
        v5 = 0x2B0;
        for (;;) {
            int32_t v11 = i32(0x4AAF48);
            int32_t v14 = v6 * v5;
            call(f_003A5FD0, 0x2DD7D0, v11 + v14 + 4, 0, 0x2AC);
            i32(v11 + v14 + 0x294) = 0;
            int32_t v23 = v6 + 1;
            i32(v11 + v14 + 0x298) = 0;
            i32(v11 + v14 + 0x29C) = 0;
            int32_t v25 = v11 + v14 + 4;
            int32_t v26 = 0xA3;
            for (;;) {
                i8(v25) = 0x80;
                i8(v25 + 1) = 0x80;
                i8(v25 + 2) = 0x80;
                int32_t v29 = v25 + 0xC;
                i8(v25 + 4) = 0x80;
                v26 -= 4;
                i8(v25 + 6) = 0x80;
                i8(v25 + 5) = 0x80;
                i8(v25 + 8) = 0x80;
                i8(v25 + 0xA) = 0x80;
                i8(v25 + 9) = 0x80;
                i8(v25 + 0xC) = 0x80;
                i8(v29 + 2) = 0x80;
                v25 += 0x10;
                i8(v29 + 1) = 0x80;
                if (v26 < 0) {
                    v6 = v23;
                    v5 = 0x2B0;
                    if (v6 < i32(0x4AAF4C)) break;
                    return ret(v5);
                }
            }
        }
    }
    return ret(v5);
}
DECOMP_PORT(002DD780, kDiffNoResult)

// EveReadInfo
static void decomp_002DDA10(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t v10 = call(f_00125558, 0x2DDA28, self);
    int32_t v12 = frame.sp;
    if ((v10 & 7) == 0) {
        int32_t v20 = v10 + 0x80;
        v14 = frame.sp + 0x90;
        for (;;) {
            uint64_t v22 = u64(v10 + 8);
            uint64_t v23 = u64(v10 + 0x10);
            uint64_t v24 = u64(v10 + 0x18);
            u64(v12) = u64(v10);
            u64(v12 + 8) = v22;
            u64(v12 + 0x10) = v23;
            u64(v12 + 0x18) = v24;
            v10 += 0x20;
            v12 += 0x20;
            if (v10 == v20) break;
        }
    } else {
        int32_t v13 = v10 + 0x80;
        v14 = frame.sp + 0x90;
        for (;;) {
            uint64_t v17 = u64(v10 + 8);
            uint64_t v18 = u64(v10 + 0x10);
            uint64_t v19 = u64(v10 + 0x18);
            u64(v12) = u64(v10);
            u64(v12 + 8) = v17;
            u64(v12 + 0x10) = v18;
            u64(v12 + 0x18) = v19;
            v10 += 0x20;
            v12 += 0x20;
            if (v10 == v13) break;
        }
    }
    i32(v12) = i32(v10);
    int32_t v27 = call(f_00125590, 0x2DDAF0);
    i32(frame.sp + 0x70) = 1;
    i32(frame.sp) = v27;
    call(f_00125008, 0x2DDB00, frame.sp);
    call(f_003A5FD0, 0x2DDB10, v14, 0, 0x28);
    i32(frame.sp + 0x94) = i32(frame.sp);
    int32_t v41 = call(f_001253A0, 0x2DDB1C);
    i32(frame.sp + 0xB4) = 1;
    i32(frame.sp + 0x9C) = 1;
    i32(frame.sp + 0xA0) = 1;
    i32(frame.sp + 0xA8) = 1;
    i32(frame.sp + 0x90) = v41;
    i32(frame.sp + 0x98) = 0x127;
    i32(frame.sp + 0xAC) = 0;
    i32(frame.sp + 0xA4) = 0;
    i32(frame.sp + 0xB0) = call(f_001120D8, 0x2DDB4C, 0x41E688 /* "info" */, 0);
    call(f_00124F90, 0x2DDB58, v14);
    return ret(i32(frame.sp + 0x90));
}
DECOMP_PORT(002DDA10, 0)

// EveReload
static void decomp_002DDB78(void) {
    Frame frame(0x10);
    call(f_00124F78, 0x2DDB88);
    return tail(frame, f_00124F60);
}
DECOMP_PORT(002DDB78, 0)
