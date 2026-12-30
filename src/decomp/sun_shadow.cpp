// The direction of the sun, and the shadow it throws on the ground.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0012DC38(void), f_00224E20(void), f_00331E48(void), f_0034DB70(void), f_0034F888(void), f_0034F8D0(void), f_0034FC68(void);
void f_0039B7A8(void), f_0039BB28(void), f_0039BD68(void), f_0039C628(void), f_003A3CC8(void);
}

using namespace decomp_lang;

static void decomp_00224728(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x408498;
    int32_t v9 = i32(self + 4);
    if (v9 != 0) call(f_0012DC38, 0x22475C, v9);
    return tail(frame, f_00224E20, self, b);
}
DECOMP_PORT(00224728, 0)

static void decomp_00224778(void) {
    Frame frame(0x60);
    const int32_t b = arg(1);
    Num r63;
    Num r11 = f32(b);
    Num r12 = f32(b + 8);
    Num r18 = sqrt(r11 * r11 + r12 * r12);
    Num r22 = call_f(f_0039B7A8, 0x2247C4, Num(-f32(b + 4) / r18));
    int32_t v23 = 0x490000;
    Num r24 = f32(0x496480);
    if (r22 < r24) {
        uint64_t v29 = call_wide(f_003A3CC8, 0x2247E8, Num(f32(b)));
        uint64_t v34 = call_wide(f_003A3CC8, 0x2247F4, Num(f32(b + 4)));
        uint64_t v39 = call_wide(f_003A3CC8, 0x224800, Num(f32(b + 8)));
        call(f_00331E48, 0x224814, 0x407BC8 /* "trackmod: bad sun direction (%0.2f,%0.2f,%0.2f); adjusting" */, v29, v34, v39);
        Num r52 = call_f(f_0039BB28, 0x22481C, r24);
        f32(b) = f32(b) * (r52 / r18);
        f32(b + 4) = -call_f(f_0039BD68, 0x224834, r24);
        call(f_0039BB28, 0x224844, r24);
        v23 = result();
        r63 = result_f();
        f32(b + 8) = f32(b + 8) * (r63 / r18);
    }
    return ret(v23);
}
DECOMP_PORT(00224778, kDiffNoResult)

static void decomp_00224878(void) {
    Frame frame(0x150);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12 = call(f_0034FC68, 0x2248A0);
    Num r22 = f32(b + 0x20) - f32(v12 + 0x24);
    f32(frame.sp) = r22;
    Num r25 = f32(b + 0x24) - f32(v12 + 0x28);
    f32(frame.sp + 4) = r25;
    Num r28 = f32(b + 0x28) - f32(v12 + 0x2C);
    Num r32 = rsqrt(1.0f, r22 * r22 + r25 * r25 + r28 * r28);
    Num r33 = r28 * r32;
    Num r34 = r22 * r32;
    f32(frame.sp + 8) = r33;
    f32(frame.sp) = r34;
    f32(frame.sp + 4) = r25 * r32;
    Num r40 = call_f(f_0039C628, 0x224914, r34, r33);
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    u64(frame.sp + 0x10) = u64(frame.sp);
    i32(frame.sp + 0x18) = i32(frame.sp + 8);
    i32(frame.sp + 0x20) = -1;
    int32_t v53 = to_int(-r40 * 5.092958f);
    i32(frame.sp + 0x24) = (int32_t)0xFF000000u;
    int32_t v62 = -1 >= v53 ? v53 + 0x20 : v53;
    int32_t v69 = (-1 < v62 ? v62 : v62 + 7) >> 3;
    Num r81 = to_float(v69) * 0.25f;
    Num r82 = to_float(v62 - v69 * 8) * 0.125f;
    f32(frame.sp + 0x2C) = r81;
    Num r83 = r81 + 0.25f;
    f32(frame.sp + 0x28) = r82;
    u64(frame.sp + 0x30) = u64(frame.sp + 0x10);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x18);
    u64(frame.sp + 0x40) = u64(frame.sp + 0x20);
    u64(frame.sp + 0x48) = u64(frame.sp + 0x28);
    Num r88 = r82 + 0.125f;
    u64(frame.sp + 0x50) = u64(frame.sp + 0x10);
    u64(frame.sp + 0x58) = u64(frame.sp + 0x18);
    u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
    u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x70) = u64(frame.sp + 0x10);
    u64(frame.sp + 0x78) = u64(frame.sp + 0x18);
    u64(frame.sp + 0x80) = u64(frame.sp + 0x20);
    u64(frame.sp + 0x88) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x90) = u64(frame.sp + 0x10);
    u64(frame.sp + 0x98) = u64(frame.sp + 0x18);
    u64(frame.sp + 0xA0) = u64(frame.sp + 0x20);
    u64(frame.sp + 0xA8) = u64(frame.sp + 0x28);
    int32_t v103 = i32(0x407BC0);
    u64(frame.sp) = u64(0x407BB8);
    i32(frame.sp + 8) = v103;
    f32(frame.sp + 0x68) = r88;
    f32(frame.sp + 0x8C) = r83;
    f32(frame.sp + 0xA8) = r88;
    f32(frame.sp + 0xAC) = r83;
    uint64_t v105 = u64(v12 + 8);
    uint64_t v106 = u64(v12 + 0x10);
    uint64_t v107 = u64(v12 + 0x18);
    u64(frame.sp + 0xB0) = u64(v12);
    u64(frame.sp + 0xB8) = v105;
    u64(frame.sp + 0xC0) = v106;
    u64(frame.sp + 0xC8) = v107;
    uint64_t v109 = u64(v12 + 0x28);
    u64(frame.sp + 0xD0) = u64(v12 + 0x20);
    u64(frame.sp + 0xD8) = v109;
    int32_t v111 = i32(b + 0x28);
    u64(frame.sp + 0xD4) = u64(b + 0x20);
    i32(frame.sp + 0xDC) = v111;
    f32(frame.sp + 0xE0) = -0.5f;
    f32(frame.sp + 0xE4) = 1.0f;
    i32(frame.sp + 0xE8) = 0;
    Num r112 = f32(frame.sp + 0xE4);
    Num r113 = f32(frame.sp + 0xE8);
    Num r114 = f32(frame.sp + 0xE0);
    Num r120 = r114 * f32(frame.sp + 0xB0) + r112 * f32(frame.sp + 0xBC) + r113 * f32(frame.sp + 0xC8);
    f32(frame.sp + 0x30) = r120;
    Num r126 = r114 * f32(frame.sp + 0xB4) + r112 * f32(frame.sp + 0xC0) + r113 * f32(frame.sp + 0xCC);
    f32(frame.sp + 0x34) = r126;
    f32(frame.sp + 0x30) = r120 + f32(frame.sp + 0xD4);
    f32(frame.sp + 0x34) = r126 + f32(frame.sp + 0xD8);
    f32(frame.sp + 0xE0) = 0.5f;
    f32(frame.sp + 0x38) = r114 * f32(frame.sp + 0xB8) + r112 * f32(frame.sp + 0xC4) + r113 * f32(frame.sp + 0xD0) + f32(frame.sp + 0xDC);
    f32(frame.sp + 0xE4) = 1.0f;
    f32(frame.sp + 0xE8) = r113;
    Num r139 = f32(frame.sp + 0xE4);
    Num r142 = f32(frame.sp + 0xE0);
    Num r146 = r142 * f32(frame.sp + 0xB0) + r139 * f32(frame.sp + 0xBC) + r113 * f32(frame.sp + 0xC8);
    f32(frame.sp + 0x50) = r146;
    Num r155 = r142 * f32(frame.sp + 0xB4) + r139 * f32(frame.sp + 0xC0) + r113 * f32(frame.sp + 0xCC);
    f32(frame.sp + 0x54) = r155;
    f32(frame.sp + 0x50) = r146 + f32(frame.sp + 0xD4);
    f32(frame.sp + 0x54) = r155 + f32(frame.sp + 0xD8);
    f32(frame.sp + 0x58) = r142 * f32(frame.sp + 0xB8) + r139 * f32(frame.sp + 0xC4) + r113 * f32(frame.sp + 0xD0) + f32(frame.sp + 0xDC);
    f32(frame.sp + 0xE0) = -0.5f;
    f32(frame.sp + 0xE4) = -1.0f;
    f32(frame.sp + 0xE8) = r113;
    Num r165 = f32(frame.sp + 0xE0);
    Num r168 = f32(frame.sp + 0xE4);
    Num r172 = r165 * f32(frame.sp + 0xB0) + r168 * f32(frame.sp + 0xBC) + r113 * f32(frame.sp + 0xC8);
    f32(frame.sp + 0x70) = r172;
    Num r181 = r165 * f32(frame.sp + 0xB4) + r168 * f32(frame.sp + 0xC0) + r113 * f32(frame.sp + 0xCC);
    f32(frame.sp + 0x74) = r181;
    f32(frame.sp + 0xE0) = 0.5f;
    f32(frame.sp + 0x70) = r172 + f32(frame.sp + 0xD4);
    f32(frame.sp + 0x74) = r181 + f32(frame.sp + 0xD8);
    f32(frame.sp + 0x78) = r165 * f32(frame.sp + 0xB8) + r168 * f32(frame.sp + 0xC4) + r113 * f32(frame.sp + 0xD0) + f32(frame.sp + 0xDC);
    f32(frame.sp + 0xE4) = -1.0f;
    f32(frame.sp + 0xE8) = r113;
    Num r191 = f32(frame.sp + 0xE0);
    Num r194 = f32(frame.sp + 0xE4);
    Num r198 = r191 * f32(frame.sp + 0xB0) + r194 * f32(frame.sp + 0xBC) + r113 * f32(frame.sp + 0xC8);
    f32(frame.sp + 0x90) = r198;
    Num r204 = r191 * f32(frame.sp + 0xB4) + r194 * f32(frame.sp + 0xC0) + r113 * f32(frame.sp + 0xCC);
    f32(frame.sp + 0x94) = r204;
    int32_t v216 = i32(self + 4);
    f32(frame.sp + 0x90) = r198 + f32(frame.sp + 0xD4);
    f32(frame.sp + 0x94) = r204 + f32(frame.sp + 0xD8);
    f32(frame.sp + 0x98) = r191 * f32(frame.sp + 0xB8) + r194 * f32(frame.sp + 0xC4) + r113 * f32(frame.sp + 0xD0) + f32(frame.sp + 0xDC);
    call(f_0034F8D0, 0x224DD0, v216);
    call(f_0034DB70, 0x224DE4, frame.sp + 0x30, kKeep, frame.sp, 6);
    return ret(call(f_0034F888, 0x224DEC));
}
DECOMP_PORT(00224878, 0)
