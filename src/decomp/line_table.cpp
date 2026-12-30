// Numbers read off a racing line.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0011DC30(void), f_0011DC50(void), f_0011DC70(void), f_0011DC90(void), f_0011E668(void), f_0013D460(void), f_0013EDA0(void);
void f_00179A08(void), f_001DA058(void), f_001DA528(void);
}

using namespace decomp_lang;

static void decomp_0013EEF0(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r18 = call_f(f_0011DC30, 0x13EF28, self);
    Num r25 = call_f(f_0011DC50, 0x13EF3C, self);
    Num r30 = call_f(f_0011DC90, 0x13EF48, self);
    Num r42 = min((r30 - call_f(f_0011DC70, 0x13EF54, self)) * 0.5f, (r18 - r25) * 0.25f);
    Num r46 = call_f(f_0011DC30, 0x13EF74, self) - r42;
    Num r51 = call_f(f_0011DC90, 0x13EF80, self) - r42;
    f32(frame.sp) = r46;
    f32(frame.sp + 4) = r51;
    f32(frame.sp + 0x10) = r46 + r42;
    f32(frame.sp + 0x14) = r51 + r42;
    int32_t v54 = call(f_0013D460, 0x13EFA0);
    Num r58 = f32(frame.sp);
    if (v54 < 3) {
        Num r60 = f32(frame.sp + 4);
        call(f_0011E668, 0x13EFD8, 0x66000000, r58, r60, Num(f32(frame.sp + 0x10) - r58), Num(r60 - f32(frame.sp + 0x14)));
        Num r72 = f32(frame.sp);
        call(f_0011E668, 0x13F004, (int32_t)0xFF4B3E35u, Num(r72 - 2.0f), Num(f32(frame.sp + 4) + 2.0f), Num(f32(frame.sp + 0x10) - r72 + 4.0f), Num(2.0f));
        Num r85 = f32(frame.sp);
        call(f_0011E668, 0x13F02C, (int32_t)0xFF4B3E35u, Num(r85 - 2.0f), Num(f32(frame.sp + 0x14)), Num(f32(frame.sp + 0x10) - r85 + 4.0f), Num(2.0f));
        Num r97 = f32(frame.sp + 4);
        call(f_0011E668, 0x13F050, (int32_t)0xFF4B3E35u, Num(f32(frame.sp) - 2.0f), r97, Num(2.0f), Num(r97 - f32(frame.sp + 0x14)));
        Num r108 = f32(frame.sp + 4);
        call(f_0011E668, 0x13F070, (int32_t)0xFF4B3E35u, Num(f32(frame.sp + 0x10)), r108, Num(2.0f), Num(r108 - f32(frame.sp + 0x14)));
    }
    int32_t v119 = call(f_00179A08, 0x13F078, b);
    int32_t v122 = v119 + 0x64;
    int32_t i = 0;
    if (0.5f < f32(v122 + 0x10)) {
        f32(frame.sp + 0x20) = f32(v119 + 0x88);
        f32(frame.sp + 0x24) = f32(v119 + 0x90);
        Num r130 = f32(v119 + 0x64);
        f32(frame.sp + 0x30) = r130;
        Num r131 = f32(v122 + 8);
        Num r134 = rsqrt(1.0f, r130 * r130 + r131 * r131);
        f32(frame.sp + 0x34) = r131 * r134;
        f32(frame.sp + 0x30) = r130 * r134;
        Num r137 = f32(v119 + 0x7C);
        f32(frame.sp + 0x40) = r137;
        Num r138 = f32(v119 + 0x84);
        Num r141 = rsqrt(1.0f, r137 * r137 + r138 * r138);
        f32(frame.sp + 0x44) = r138 * r141;
        f32(frame.sp + 0x40) = r137 * r141;
        for (;;) {
            int32_t car = call(f_00179A08, 0x13F15C, i);
            if (car != 0) {
                int32_t v174 = i ^ b;
                if (call(f_001DA528, 0x13F110, i) != 0) call(f_0013EDA0, 0x13F150, frame.sp + 0x20, frame.sp + 0x30, frame.sp + 0x40, car + 0x88, frame.sp, frame.sp + 0x10, v174 != 0 ? -1 : (int32_t)0xFF00FF00u, Num(120.0f));
                ++i;
            } else {
                int32_t j = 0;
                for (;;) {
                    v119 = call(f_001DA058, 0x13F1AC, j, frame.sp + 0x50, frame.sp + 0x60, self);
                    if (v119 == 0) return ret(v119);
                    call(f_0013EDA0, 0x13F194, frame.sp + 0x20, frame.sp + 0x30, frame.sp + 0x40, frame.sp + 0x50, frame.sp, frame.sp + 0x10, i32(frame.sp + 0x60), Num(120.0f));
                    ++j;
                }
            }
        }
    }
    return ret(v119);
}
DECOMP_PORT(0013EEF0, 0)
