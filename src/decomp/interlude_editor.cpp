// The developers' editor for the scenes before a race.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0011B520(void), f_0011B6D0(void), f_0012E6D0(void), f_0012E6E0(void), f_00132798(void), f_00132890(void), f_00134D88(void);
void f_001E6FA0(void), f_001E7670(void), f_001E7780(void), f_001EAF10(void), f_001EB330(void), f_001EBA30(void), f_001ED2E0(void);
void f_001F0E08(void), f_00331DF0(void), f_0039BD68(void), f_0039C428(void), f_0039C628(void), f_003A30D0(void), f_003A3CC8(void);
void f_003A4D58(void), f_003A4D78(void), f_003A7068(void), f_003A778C(void), f_003A78A0(void), f_003A7C70(void);
}

using namespace decomp_lang;

static void decomp_001EA5E8(void) {
    Frame frame(0x30);
    Num r8 = f32(0x494F48);
    int32_t v10 = 0x3D0000;
    if (0.0f <= r8) {
        Num r11 = f32(v10 - 0x2534);
        if (!(r11 < r8) && !(10.0f < r11 - r8)) {
            if (call(f_003A78A0, 0x1EA670, i32(0x494F44)) != 0) call(f_0011B520, 0x1EA680, i32(0x494F44));
            v10 = call(f_003A78A0, 0x1EA688, i32(0x494F40));
            if (v10 != 0) return tail(frame, f_0011B6D0, i32(0x494F40));
        } else {
            i32(0x494F40) = 0;
            f32(0x494F48) = -999.0f;
            i32(0x494F44) = 0;
        }
    }
    return ret(v10);
}
DECOMP_PORT(001EA5E8, 0)

static void decomp_001EA6B8(void) {
    return tail(f_001ED2E0, 1);
}
DECOMP_PORT(001EA6B8, 0)

static void decomp_001EA6C0(void) {
    u64(0x3CF278) = u64(0x3CE988);
    u64(0x3CF280) = u64(0x3CE990);
    u64(0x3CF288) = u64(0x3CE998);
    u64(0x3CF290) = u64(0x3CE9A0);
    u64(0x3CF298) = u64(0x3CE9A8);
    u64(0x3CF2A0) = u64(0x3CE9B0);
    return tail(f_001ED2E0, 1);
}
DECOMP_PORT(001EA6C0, 0)

static void decomp_001EA738(void) {
    Frame frame(0xB0);
    uint64_t v10 = call_wide(f_003A4D58, 0x1EA760, 0x3CF4B0);
    f32(0x3CF5B0) = call_f(f_003A30D0, 0x1EA768, v10);
    int32_t v17 = call(f_001E7670, 0x1EA770);
    Num r26 = f32(0x3CF5B4);
    i32(v17 + 8) = 1;
    f32(v17 + 0x54) = r26;
    int32_t v31 = i32(0x3CF274);
    u64(v17 + 0xC) = u64(0x3CF26C);
    i32(v17 + 0x14) = v31;
    uint64_t v34 = u64(0x3CF250);
    uint64_t v35 = u64(0x3CF258);
    uint64_t v36 = u64(0x3CF260);
    u64(v17 + 0x18) = u64(0x3CF248);
    u64(v17 + 0x20) = v34;
    u64(v17 + 0x28) = v35;
    u64(v17 + 0x30) = v36;
    i32(v17 + 0x38) = i32(0x3CF268);
    Num r38 = f32(0x3CF5B0);
    i32(v17 + 0x5C) = 1;
    f32(v17 + 0x58) = f32(v17) + r38;
    if (!(0.01f < r38)) {
        i32(v17 + 0x48) = 0;
        i32(v17 + 0x50) = 0;
        i32(v17 + 0x4C) = 0;
        i32(v17 + 0x3C) = 0;
        i32(v17 + 0x44) = 0;
        i32(v17 + 0x40) = 0;
    } else {
        uint64_t v43 = u64(0x3CF250);
        uint64_t v44 = u64(0x3CF258);
        uint64_t v45 = u64(0x3CF260);
        u64(frame.sp + 0x30) = u64(0x3CF248);
        u64(frame.sp + 0x38) = v43;
        u64(frame.sp + 0x40) = v44;
        u64(frame.sp + 0x48) = v45;
        i32(frame.sp + 0x50) = i32(0x3CF268);
        Num r52 = f32(frame.sp + 0x3C);
        f32(frame.sp + 0x3C) = f32(frame.sp + 0x34);
        Num r54 = f32(frame.sp + 0x48);
        f32(frame.sp + 0x48) = f32(frame.sp + 0x38);
        Num r55 = f32(frame.sp + 0x44);
        f32(frame.sp + 0x34) = r52;
        f32(frame.sp + 0x38) = r54;
        f32(frame.sp + 0x44) = f32(frame.sp + 0x4C);
        f32(frame.sp + 0x4C) = r55;
        if (frame.sp != 0x3CF278 && frame.sp != frame.sp + 0x30) {
            Num r57 = f32(0x3CF27C);
            Num r58 = f32(0x3CF280);
            Num r61 = f32(0x3CF278);
            Num r62 = f32(frame.sp + 0x30);
            Num r63 = f32(0x3CF284);
            f32(frame.sp) = r62 * r61 + f32(frame.sp + 0x3C) * r57 + f32(frame.sp + 0x48) * r58;
            Num r67 = f32(0x3CF288);
            Num r68 = f32(0x3CF28C);
            Num r71 = f32(0x3CF290);
            f32(frame.sp + 0xC) = r62 * r63 + f32(frame.sp + 0x3C) * r67 + f32(frame.sp + 0x48) * r68;
            Num r75 = f32(0x3CF294);
            Num r76 = f32(0x3CF298);
            f32(frame.sp + 0x18) = r62 * r71 + f32(frame.sp + 0x3C) * r75 + f32(frame.sp + 0x48) * r76;
            f32(frame.sp + 4) = f32(frame.sp + 0x34) * r61 + f32(frame.sp + 0x40) * r57 + f32(frame.sp + 0x4C) * r58;
            f32(frame.sp + 0x10) = f32(frame.sp + 0x34) * r63 + f32(frame.sp + 0x40) * r67 + f32(frame.sp + 0x4C) * r68;
            f32(frame.sp + 0x1C) = f32(frame.sp + 0x34) * r71 + f32(frame.sp + 0x40) * r75 + f32(frame.sp + 0x4C) * r76;
            f32(frame.sp + 8) = f32(frame.sp + 0x38) * r61 + f32(frame.sp + 0x44) * r57 + f32(frame.sp + 0x50) * r58;
            f32(frame.sp + 0x14) = f32(frame.sp + 0x38) * r63 + f32(frame.sp + 0x44) * r67 + f32(frame.sp + 0x50) * r68;
            f32(frame.sp + 0x20) = f32(frame.sp + 0x38) * r71 + f32(frame.sp + 0x44) * r75 + f32(frame.sp + 0x50) * r76;
        } else {
            Num r118 = f32(0x3CF27C);
            Num r119 = f32(0x3CF280);
            Num r120 = f32(frame.sp + 0x3C);
            Num r121 = f32(frame.sp + 0x48);
            Num r122 = f32(frame.sp + 0x38);
            Num r123 = f32(frame.sp + 0x44);
            Num r124 = f32(frame.sp + 0x50);
            Num r125 = f32(0x3CF278);
            Num r126 = f32(frame.sp + 0x30);
            Num r130 = f32(frame.sp + 0x34);
            Num r134 = f32(frame.sp + 0x40);
            Num r135 = f32(frame.sp + 0x4C);
            Num r136 = f32(0x3CF284);
            Num r140 = f32(0x3CF288);
            Num r141 = f32(0x3CF28C);
            Num r148 = f32(0x3CF290);
            Num r152 = f32(0x3CF294);
            Num r153 = f32(0x3CF298);
            f32(frame.sp) = r126 * r125 + r120 * r118 + r121 * r119;
            f32(frame.sp + 0xC) = r126 * r136 + r120 * r140 + r121 * r141;
            f32(frame.sp + 0x18) = r126 * r148 + r120 * r152 + r121 * r153;
            f32(frame.sp + 4) = r130 * r125 + r134 * r118 + r135 * r119;
            f32(frame.sp + 0x10) = r130 * r136 + r134 * r140 + r135 * r141;
            f32(frame.sp + 0x1C) = r130 * r148 + r134 * r152 + r135 * r153;
            f32(frame.sp + 8) = r122 * r125 + r123 * r118 + r124 * r119;
            f32(frame.sp + 0x14) = r122 * r136 + r123 * r140 + r124 * r141;
            f32(frame.sp + 0x20) = r122 * r148 + r123 * r152 + r124 * r153;
        }
        Num r171 = f32(0x3CF270);
        Num r173 = f32(0x3CF2A0);
        Num r174 = f32(0x3CF2A4) - f32(0x3CF274);
        f32(frame.sp + 0x24) = f32(0x3CF29C) - f32(0x3CF26C);
        Num r175 = r173 - r171;
        Num r176 = f32(0x3CF248);
        f32(frame.sp + 0x2C) = r174;
        Num r177 = f32(0x3CF24C);
        f32(frame.sp + 0x28) = r175;
        Num r178 = f32(frame.sp + 0x24);
        Num r183 = f32(0x3CF258);
        Num r184 = f32(0x3CF25C);
        Num r185 = f32(0x3CF254);
        Num r189 = f32(0x3CF264);
        Num r190 = f32(0x3CF268);
        Num r191 = f32(0x3CF260);
        f32(frame.sp + 0x24) = r178 * r176 + r175 * r177 + r174 * f32(0x3CF250);
        f32(frame.sp + 0x2C) = r178 * r191 + r175 * r189 + r174 * r190;
        f32(frame.sp + 0x28) = r178 * r185 + r175 * r183 + r174 * r184;
        Num r196 = f32(frame.sp);
        Num r197 = f32(frame.sp + 0x10);
        Num r198 = f32(frame.sp + 0x20);
        Num r200 = r196 + r197 + r198;
        Num r202 = f32(frame.sp + 8);
        if (!(0.0f < r200)) {
            int32_t v223 = 0;
            if (r196 < r197) v223 = 1;
            int32_t v224 = v223 * 0x10;
            if (f32(v224 + frame.sp) < r198) {
                v223 = 2;
                v224 = 0x20;
            }
            int32_t v235 = v223 * 4;
            int32_t v248 = v223 * 0xC + frame.sp;
            int32_t v258 = modulo(v223 + 1, 3) * 4;
            int32_t v264 = modulo(modulo(v223 + 1, 3) + 1, 3) * 4;
            int32_t v266 = modulo(v223 + 1, 3) * 0xC + frame.sp;
            int32_t v269 = modulo(modulo(v223 + 1, 3) + 1, 3) * 0xC + frame.sp;
            Num r277 = sqrt(f32(v224 + frame.sp) - (f32(modulo(v223 + 1, 3) * 0x10 + frame.sp) + f32(modulo(modulo(v223 + 1, 3) + 1, 3) * 0x10 + frame.sp)) + 1.0f);
            Num r279 = 0.5f / r277;
            f32(v235 + frame.sp + 0x30) = r277 * 0.5f;
            f32(frame.sp + 0x3C) = (f32(v264 + v266) - f32(v258 + v269)) * r279;
            f32(v258 + frame.sp + 0x30) = (f32(v258 + v248) + f32(v235 + v266)) * r279;
            f32(v264 + frame.sp + 0x30) = (f32(v264 + v248) + f32(v235 + v269)) * r279;
        } else {
            Num r211 = sqrt(r200 + 1.0f);
            Num r217 = 0.5f / r211;
            f32(frame.sp + 0x3C) = r211 * 0.5f;
            f32(frame.sp + 0x38) = (f32(frame.sp + 4) - f32(frame.sp + 0xC)) * r217;
            f32(frame.sp + 0x30) = (f32(frame.sp + 0x14) - f32(frame.sp + 0x1C)) * r217;
            f32(frame.sp + 0x34) = (f32(frame.sp + 0x18) - r202) * r217;
        }
        Num r295 = call_f(f_0039C428, 0x1EACF4, Num(f32(frame.sp + 0x3C)));
        Num r300 = call_f(f_0039BD68, 0x1EAD00, r295);
        Num r306 = f32(frame.sp + 0x30);
        if (!(1.1920929e-07f < abs(r300))) {
            i32(v17 + 0x48) = 0;
            i32(v17 + 0x4C) = 0;
            i32(v17 + 0x50) = 0;
        } else {
            Num r308 = (r295 + r295) / r300;
            f32(v17 + 0x48) = r306 * r308;
            f32(v17 + 0x4C) = f32(frame.sp + 0x34) * r308;
            f32(v17 + 0x50) = f32(frame.sp + 0x38) * r308;
        }
        Num r319 = 1.0f / f32(0x3CF5B0);
        f32(v17 + 0x48) = f32(v17 + 0x48) * r319;
        f32(v17 + 0x4C) = f32(v17 + 0x4C) * r319;
        f32(v17 + 0x50) = f32(v17 + 0x50) * r319;
        f32(v17 + 0x3C) = f32(frame.sp + 0x24) * r319;
        f32(v17 + 0x40) = f32(frame.sp + 0x28) * r319;
        f32(v17 + 0x44) = f32(frame.sp + 0x2C) * r319;
    }
    uint64_t v338 = call_wide(f_003A3CC8, 0x1EADF0, Num(f32(v17)));
    call(f_003A7068, 0x1EAE00, 0x3CF380, 0x4017E8 /* "Camera added at %.2f seconds" */, v338);
    call(f_001F0E08, 0x1EAE08);
    return ret(call(f_001ED2E0, 0x1EAE10, 0));
}
DECOMP_PORT(001EA738, 0)

static void decomp_001EAE30(void) {
    return tail(f_001ED2E0, 0);
}
DECOMP_PORT(001EAE30, 0)

static void decomp_001EAE38(void) {
    Frame frame(0x30);
    int32_t v6 = call(f_001E7670, 0x1EAE50);
    i32(v6 + 8) = 2;
    uint64_t v14 = call_wide(f_003A3CC8, 0x1EAE6C, Num(f32(v6)));
    call(f_003A7068, 0x1EAE7C, 0x3CF380, 0x401808 /* "Fadeout added at %.2f seconds" */, v14);
    return tail(frame, f_001F0E08);
}
DECOMP_PORT(001EAE38, 0)

static void decomp_001EAE90(void) {
    Frame frame(0x30);
    int32_t v6 = call(f_001E7670, 0x1EAEA8);
    i32(v6 + 8) = 7;
    call(f_003A7C70, 0x1EAEC8, v6 + 0x10C, 0x3CF4B0, 0x1FF);
    uint64_t v22 = call_wide(f_003A3CC8, 0x1EAEDC, Num(f32(v6)));
    call(f_003A7068, 0x1EAEEC, 0x3CF380, 0x401828 /* "Text message added at %.2f seconds" */, v22);
    call(f_001F0E08, 0x1EAEF4);
    return tail(frame, f_001ED2E0, 0);
}
DECOMP_PORT(001EAE90, 0)

static void decomp_001EAF10(void) {
    return tail(f_001ED2E0, 0);
}
DECOMP_PORT(001EAF10, 0)

static void decomp_001EAF18(void) {
    Frame frame(0x30);
    call(f_001ED2E0, 0x1EAF30, 1);
    uint64_t v23 = call_wide(f_003A3CC8, 0x1EAF64, Num(f32(i32(0x3CF23C) * 0x30C + i32(0x494F38))));
    return tail(frame, f_003A7068, 0x3CF4B0, 0x401850 /* "%.2f" */, v23);
}
DECOMP_PORT(001EAF18, 0)

static void decomp_001EAF88(void) {
    Frame frame(0x20);
    int32_t v37;
    int32_t v40;
    if (i32(0x494F30) > 0) {
        uint64_t v8 = call_wide(f_003A4D58, 0x1EAFAC, 0x3CF4B0);
        Num r14 = call_f(f_003A30D0, 0x1EAFB4, v8);
        int32_t i = 0;
        int32_t v18 = 0;
        if (i32(0x494F30) <= 0) {
            v40 = i32(0x3CF23C);
        } else {
            for (;;) {
                int32_t v28 = i * 0x30C + i32(0x494F38);
                if (!(abs(f32(v28) - r14) <= 1.1920929e-07f)) {
                    v37 = i32(0x494F30);
                } else {
                    int32_t v35 = i32(v28 + 4);
                    v18 = v18 < v35 ? v35 : v18;
                    v37 = i32(0x494F30);
                }
                ++i;
                if (i >= v37) {
                    v40 = i32(0x3CF23C);
                    break;
                }
            }
        }
        int32_t v47 = v40 * 0x30C + i32(0x494F38);
        int32_t v49 = v18 + 1;
        if (i32(v47 + 8) == 1) f32(v47 + 0x58) = r14 + (f32(v47 + 0x58) - f32(v47));
        int32_t v67 = i32(0x3CF23C) * 0x30C + i32(0x494F38);
        i32(v67 + 4) = v49;
        f32(v67) = to_float(to_int(r14 * 100.0f)) / 100.0f;
        call(f_001F0E08, 0x1EB0C8);
    }
    return tail(frame, f_001ED2E0, 0);
}
DECOMP_PORT(001EAF88, 0)

static void decomp_001EB0E0(void) {
    Frame frame(0x20);
    if (i32(0x494F30) > 0) {
        uint64_t v8 = call_wide(f_003A4D58, 0x1EB104, 0x3CF4B0);
        Num r14 = call_f(f_003A30D0, 0x1EB10C, v8);
        int32_t v17 = i32(0x3CF23C);
        int32_t v24 = i32(0x494F38);
        int32_t v29 = i32(0x494F30);
        if (!(f32(v17 * 0x30C + v24) + r14 < 0.0f)) {
            if (v17 < v29) {
                for (;;) {
                    int32_t v48 = v17 * 0x30C + v24;
                    ++v17;
                    f32(v48) = to_float(to_int((f32(v48) + r14) * (10.0f * 10.0f))) / (10.0f * 10.0f);
                    if (v17 >= v29) break;
                }
            }
            call(f_001F0E08, 0x1EB1D8);
        } else {
            call(f_003A7068, 0x1EB15C, 0x3CF380, 0x401858 /* "Invalid time change!!!" */);
        }
    }
    return tail(frame, f_001ED2E0, 0);
}
DECOMP_PORT(001EB0E0, 0)

static void decomp_001EB1F0(void) {
    Frame frame(0x20);
    i32(0x3CF30C) = call(f_003A4D78, 0x1EB20C, 0x3CF4B0);
    i32(0x3CF308) = 0;
    return tail(frame, f_001ED2E0, 0);
}
DECOMP_PORT(001EB1F0, 0)

static void decomp_001EB230(void) {
    Frame frame(0x40);
    int32_t v5 = call(f_001E7670, 0x1EB244);
    int32_t v11 = i32(0x3CF300);
    int32_t v12 = i32(0x3CF304);
    int32_t v14 = i32(0x3CF2FC);
    int32_t v16 = i32(0x3CF308);
    i32(v5 + 8) = 3;
    i32(v5 + 0x18) = v11;
    i32(v5 + 0x14) = v14;
    i32(v5 + 0x10) = v12 != 0;
    if (v16 == 0) {
        i32(v5 + 0xC) = i32(0x3CF30C);
    } else {
        i32(v5 + 0xC) = -1;
    }
    if (i32(0x3CF308) == 0) {
        call(f_003A7068, 0x1EB2E4, frame.sp, 0x401878, i32(0x3CF30C), 0x3D0000);
    } else {
        int32_t v28 = u8(0x401876);
        int32_t v29 = u16(0x401874);
        i32(frame.sp) = i32(0x401870 /* "RANDOM" */);
        i16(frame.sp + 4) = v29;
        i8(frame.sp + 6) = v28;
    }
    uint64_t v43 = call_wide(f_003A3CC8, 0x1EB2FC, Num(f32(v5)));
    call(f_003A7068, 0x1EB310, 0x3CF380, 0x401880 /* "Sound sample %s added at %.2f seconds" */, frame.sp, v43);
    return ret(call(f_001F0E08, 0x1EB318));
}
DECOMP_PORT(001EB230, 0)

static void decomp_001EB330(void) {
    int32_t v2 = u8(0x401658);
    i32(0x3CF9DC) = 0x1F0C88;
    i8(0x3CF6B8) = v2;
    i32(0x3CF2F8) = 0;
    i32(0x3CF2F4) = 0;
    i32(0x3CF2F0) = 0;
    i32(0x3CF2EC) = 0;
    i8(0x3CF5B8) = v2;
    return tail(f_001ED2E0, 0);
}
DECOMP_PORT(001EB330, 0)

static void decomp_001EB380(void) {
    Frame frame(0x1A0);
    int32_t v15;
    uint64_t v16;
    int32_t v32;
    int32_t v39;
    int32_t v58;
    int32_t v59;
    int32_t v61;
    int32_t v63;
    int32_t v66;
    int32_t v73;
    int32_t v78;
    int32_t v79;
    int32_t v81;
    int32_t v82;
    int32_t v84;
    Num r92;
    int32_t v94;
    Num r100;
    Num r102;
    Num r109;
    Num r119;
    int32_t v120;
    int32_t v121;
    Num r130;
    Num r131;
    Num r132;
    Num r133;
    Num r136;
    Num r137;
    Num r145;
    Num r146;
    Num r149;
    Num r152;
    Num r155;
    Num r162;
    Num r163;
    Num r166;
    Num r169;
    Num r171;
    Num r172;
    Num r174;
    uint64_t v186;
    uint64_t v192;
    uint64_t v197;
    v15 = 0;
    v16 = call_wide(f_003A4D58, 0x1EB3C0, 0x3CF4B0);
    f32(0x3CF7BC) = call_f(f_003A30D0, 0x1EB3C8, v16) * 0.44444445f;
    call(f_001ED2E0, 0x1EB3E4, 0);
    v32 = call(f_001E7670, 0x1EB3EC);
    v39 = i32(0x3CF7B8);
    i32(v32 + 8) = 4;
    i32(v32 + 0x210) = v39;
    call(f_003A778C, 0x1EB41C, v32 + 0x10, 0x3CF5B8);
    call(f_003A778C, 0x1EB42C, v32 + 0x110, 0x3CF6B8);
    call(f_003A778C, 0x1EB438, frame.sp, v32 + 0x10);
    v58 = frame.sp;
    v59 = frame.sp;
    for (;;) {
        v61 = i8(v59);
        v63 = u8(v59);
        if (v61 != 0x20 && v61 != 0) {
            ++v59;
            for (;;) {
                v66 = i8(v59);
                v63 = u8(v59);
                if (v66 == 0x20 || v66 == 0) break;
                ++v59;
            }
        }
        i8(v59) = 0;
        v15 |= call(f_001E6FA0, 0x1EB490, v58);
        if (v63 != 0) {
            v58 = v59 + 1;
            v59 = v58;
        } else {
            i32(v32 + 0xC) = v15;
            v73 = 0;
            call(f_003A778C, 0x1EB4AC, frame.sp, v32 + 0x110);
            v78 = frame.sp;
            v79 = frame.sp;
            for (;;) {
                v81 = i8(v79);
                v82 = u8(v79);
                if (v81 != 0x20 && v81 != 0) {
                    ++v79;
                    for (;;) {
                        v84 = i8(v79);
                        v82 = u8(v79);
                        if (v84 == 0x20 || v84 == 0) break;
                        ++v79;
                    }
                }
                i8(v79) = 0;
                v73 |= call(f_001E6FA0, 0x1EB504, v78);
                if (v82 == 0) {
                    r92 = f32(0x3CF7BC);
                    v94 = i32(v32 + 0x210);
                    i32(v32 + 0xC) = i32(v32 + 0xC) & ~v73;
                    f32(v32 + 0x214) = r92;
                    if (v94 == 0) {
                        r109 = f32(0x3CF318);
                        f32(frame.sp) = f32(0x3CF310);
                        f32(frame.sp + 4) = r109;
                        u64(v32 + 0x218) = u64(frame.sp);
                        r119 = f32(0x3CF330);
                        v120 = frame.sp + 0x10;
                        f32(frame.sp + 4) = f32(0x3CF338);
                        v121 = frame.sp;
                        f32(frame.sp) = r119;
                        f32(v32 + 0x224) = r119 - f32(v32 + 0x218);
                        f32(v32 + 0x228) = f32(frame.sp + 4) - f32(v32 + 0x21C);
                        i32(frame.sp + 0x10) = 0;
                        r130 = f32(0x3CF310);
                        r131 = f32(0x3CF328);
                        r132 = f32(0x3CF318);
                        r133 = f32(0x3CF320);
                        f32(frame.sp + 0x20) = r130;
                        f32(frame.sp + 0x14) = r131;
                        f32(frame.sp + 0x24) = r132;
                        f32(frame.sp + 4) = r131 - r132;
                        f32(frame.sp) = r133 - r130;
                        f32(frame.sp + 0x14) = 1.0f;
                        r136 = f32(frame.sp);
                        r137 = f32(frame.sp + 4);
                        if (abs(r136 * r136 + r137 * r137 - 1.0f) <= 1.1920929e-07f) {
                            r152 = f32(frame.sp + 0x10);
                        } else {
                            u64(frame.sp + 0x20) = u64(frame.sp);
                            v121 = frame.sp + 0x20;
                            r145 = f32(frame.sp + 0x20);
                            r146 = f32(frame.sp + 0x24);
                            r149 = rsqrt(1.0f, r145 * r145 + r146 * r146);
                            f32(frame.sp + 0x24) = r146 * r149;
                            f32(frame.sp + 0x20) = r145 * r149;
                            r152 = f32(frame.sp + 0x10);
                        }
                        r155 = f32(frame.sp + 0x14);
                        if (abs(r152 * r152 + r155 * r155 - 1.0f) <= 1.1920929e-07f) {
                            r169 = f32(v120);
                        } else {
                            u64(frame.sp + 0x30) = u64(frame.sp + 0x10);
                            v120 = frame.sp + 0x30;
                            r162 = f32(frame.sp + 0x30);
                            r163 = f32(frame.sp + 0x34);
                            r166 = rsqrt(1.0f, r162 * r162 + r163 * r163);
                            f32(frame.sp + 0x34) = r163 * r166;
                            f32(frame.sp + 0x30) = r162 * r166;
                            r169 = f32(v120);
                        }
                        r171 = f32(v121 + 4);
                        r172 = f32(v121);
                        r174 = f32(v120 + 4);
                        f32(v32 + 0x220) = call_f(f_0039C628, 0x1EB720, Num(r172 * r174 - r169 * r171), Num(r172 * r169 + r171 * r174));
                    } else {
                        if (v94 == 2) {
                            i32(v32 + 0x220) = 0;
                            r100 = f32(0x3CF330);
                            f32(frame.sp + 4) = f32(0x3CF338);
                            f32(frame.sp) = r100;
                            u64(v32 + 0x218) = u64(frame.sp);
                            r102 = f32(0x3CF310);
                            goto L1EB734;
                        }
                        call(f_00331DF0, 0x1EB730, 0x4018A8 /* "Interlude Editor: I'm not set up to handle where type %d" */, v94);
                    }
                    r102 = f32(0x3CF310);
L1EB734:
                    v186 = call_wide(f_003A3CC8, 0x1EB744, r102);
                    v192 = call_wide(f_003A3CC8, 0x1EB754, Num(f32(0x3CF318)));
                    v197 = call_wide(f_003A3CC8, 0x1EB760, Num(f32(v32)));
                    call(f_003A7068, 0x1EB778, 0x3CF380, 0x4018E8 /* "Added teleport to (%.2f, %.2f) at %.2f" */, v186, v192, v197);
                    call(f_001EB330, 0x1EB780);
                    return ret(call(f_001F0E08, 0x1EB788));
                }
                v78 = v79 + 1;
                v79 = v78;
            }
        }
    }
}
DECOMP_PORT(001EB380, 0)

static void decomp_001EB7B8(void) {
    Frame frame(0x1A0);
    i32(0x3CF2EC) = 0;
    int32_t v13 = 0;
    int32_t v14 = call(f_001E7670, 0x1EB7F4);
    int32_t v21 = i32(0x3CF7C0);
    i32(v14 + 8) = 6;
    i32(v14 + 0xC) = v21;
    call(f_003A778C, 0x1EB824, v14 + 0x14, 0x3CF5B8);
    call(f_003A778C, 0x1EB834, v14 + 0x114, 0x3CF6B8);
    call(f_003A778C, 0x1EB840, frame.sp, v14 + 0x14);
    int32_t v40 = frame.sp;
    int32_t v41 = frame.sp;
    for (;;) {
        int32_t v45 = i8(v41);
        int32_t v47 = u8(v41);
        if (v45 != 0x20 && v45 != 0) {
            ++v41;
            for (;;) {
                int32_t v50 = i8(v41);
                v47 = u8(v41);
                if (v50 == 0x20 || v50 == 0) break;
                ++v41;
            }
        }
        i8(v41) = 0;
        v13 |= call(f_001E6FA0, 0x1EB8A0, v40);
        if (v47 != 0) {
            v40 = v41 + 1;
            v41 = v40;
        } else {
            i32(v14 + 0x10) = v13;
            int32_t v57 = 0;
            call(f_003A778C, 0x1EB8BC, frame.sp, v14 + 0x114);
            int32_t v62 = frame.sp;
            int32_t v63 = frame.sp;
            for (;;) {
                int32_t v65 = i8(v63);
                int32_t v66 = u8(v63);
                if (v65 != 0x20 && v65 != 0) {
                    ++v63;
                    for (;;) {
                        int32_t v68 = i8(v63);
                        v66 = u8(v63);
                        if (v68 == 0x20 || v68 == 0) break;
                        ++v63;
                    }
                }
                i8(v63) = 0;
                v57 |= call(f_001E6FA0, 0x1EB914, v62);
                if (v66 == 0) {
                    i32(v14 + 0x10) = i32(v14 + 0x10) & ~v57;
                    int32_t v81 = i32(0x3CF2D0);
                    u64(v14 + 0x214) = u64(0x3CF2C8);
                    i32(v14 + 0x21C) = v81;
                    uint64_t v83 = call_wide(f_003A3CC8, 0x1EB958, Num(f32(v14)));
                    call(f_003A7068, 0x1EB968, 0x3CF380, 0x401910 /* "Added wait at %.2f" */, v83);
                    return ret(call(f_001F0E08, 0x1EB970));
                }
                v62 = v63 + 1;
                v63 = v62;
            }
        }
    }
}
DECOMP_PORT(001EB7B8, 0)

static void decomp_001EB9A0(void) {
    i32(0x3CF7C4) = 3;
    f32(0x3CF9D4) = 5.0f;
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0B80;
    i32(0x3CF9D0) = 0;
    return tail(f_001ED2E0, 1);
}
DECOMP_PORT(001EB9A0, 0)

static void decomp_001EB9E8(void) {
    i32(0x3CF7C4) = 4;
    f32(0x3CF9D4) = 5.0f;
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0B80;
    i32(0x3CF9D0) = 0;
    return tail(f_001ED2E0, 1);
}
DECOMP_PORT(001EB9E8, 0)

static void decomp_001EBA30(void) {
    int32_t v2 = u8(0x401658);
    i8(0x3CF8D0) = v2;
    i8(0x3CF7D0) = v2;
    i32(0x3CF9D8) = 0;
    return tail(f_001EB330);
}
DECOMP_PORT(001EBA30, 0)

static void decomp_001EBA58(void) {
    Frame frame(0x1A0);
    int32_t v14 = 0;
    uint64_t v15 = call_wide(f_003A4D58, 0x1EBA94, 0x3CF4B0);
    f32(0x3CF7C8) = call_f(f_003A30D0, 0x1EBA9C, v15) * 0.44444445f;
    int32_t v27 = call(f_001E7670, 0x1EBAB8);
    int32_t v34 = i32(0x3CF7C4);
    i32(v27 + 8) = 5;
    i32(v27 + 0x210) = v34;
    call(f_003A778C, 0x1EBAE8, v27 + 0x10, 0x3CF7D0);
    call(f_003A778C, 0x1EBAF8, v27 + 0x110, 0x3CF8D0);
    call(f_003A778C, 0x1EBB04, frame.sp, v27 + 0x10);
    int32_t v53 = frame.sp;
    int32_t v54 = frame.sp;
    for (;;) {
        int32_t v58 = i8(v54);
        int32_t v60 = u8(v54);
        if (v58 != 0x20 && v58 != 0) {
            ++v54;
            for (;;) {
                int32_t v63 = i8(v54);
                v60 = u8(v54);
                if (v63 == 0x20 || v63 == 0) break;
                ++v54;
            }
        }
        i8(v54) = 0;
        v14 |= call(f_001E6FA0, 0x1EBB68, v53);
        if (v60 != 0) {
            v53 = v54 + 1;
            v54 = v53;
        } else {
            i32(v27 + 0xC) = v14;
            int32_t v70 = 0;
            call(f_003A778C, 0x1EBB84, frame.sp, v27 + 0x110);
            int32_t v75 = frame.sp;
            int32_t v76 = frame.sp;
            for (;;) {
                int32_t v78 = i8(v76);
                int32_t v79 = u8(v76);
                if (v78 != 0x20 && v78 != 0) {
                    ++v76;
                    for (;;) {
                        int32_t v81 = i8(v76);
                        v79 = u8(v76);
                        if (v81 == 0x20 || v81 == 0) break;
                        ++v76;
                    }
                }
                i8(v76) = 0;
                v70 |= call(f_001E6FA0, 0x1EBBDC, v75);
                if (v79 == 0) {
                    Num r90 = f32(0x3CF9D0);
                    Num r92 = f32(0x3CF9D4);
                    Num r95 = f32(0x3CF7C8);
                    int32_t v97 = i32(0x3CF9D8);
                    i32(v27 + 0xC) = i32(v27 + 0xC) & ~v70;
                    f32(v27 + 0x21C) = r90;
                    f32(v27 + 0x220) = r92;
                    f32(v27 + 0x218) = r95;
                    i32(v27 + 0x214) = v97;
                    uint64_t v100 = call_wide(f_003A3CC8, 0x1EBC30, Num(f32(v27)));
                    call(f_003A7068, 0x1EBC40, 0x3CF380, 0x401928 /* "Added AI Think at %.2f" */, v100);
                    call(f_001F0E08, 0x1EBC48);
                    return ret(call(f_001EBA30, 0x1EBC50));
                }
                v75 = v76 + 1;
                v76 = v75;
            }
        }
    }
}
DECOMP_PORT(001EBA58, 0)

static void decomp_001EBC80(void) {
    Frame frame(0x40);
    uint64_t v9 = call_wide(f_003A4D58, 0x1EBCA4, 0x3CF4B0);
    Num r15 = call_f(f_003A30D0, 0x1EBCAC, v9);
    f32(0x3CF218) = r15;
    uint64_t v21 = call_wide(f_003A3CC8, 0x1EBCC8, r15);
    call(f_003A7068, 0x1EBCD8, 0x3CF380, 0x401940 /* "Set interlude duration to %.2f" */, v21);
    return tail(frame, f_001ED2E0, 0);
}
DECOMP_PORT(001EBC80, 0)

static void decomp_001EBCF8(void) {
    Frame frame(0x130);
    int32_t v46;
    if (call(f_00134D88, 0x1EBD2C) == 0) {
        v46 = call(f_003A7068, 0x1EBDA0, 0x3CF380, 0x4019B0 /* "Error trying to reload!!!" */);
    } else {
        call(f_003A7068, 0x1EBD48, frame.sp, 0x401990 /* "%s/%s" */, 0x401960 /* "qintrlud.qrs" */, 0x401970 /* "qintrlud.val" */);
        call(f_0012E6D0, 0x1EBD50);
        call(f_00132890, 0x1EBD58, 0x401960 /* "qintrlud.qrs" */);
        call(f_001E7780, 0x1EBD60, frame.sp);
        call(f_00132798, 0x1EBD68, 0x401960 /* "qintrlud.qrs" */);
        call(f_0012E6E0, 0x1EBD70);
        v46 = call(f_003A7068, 0x1EBD84, 0x3CF380, 0x401998 /* "Interlude Reloaded!!" */);
    }
    return ret(v46);
}
DECOMP_PORT(001EBCF8, 0)

static void decomp_001EBDB8(void) {
    i32(0x3CF21C) = 0;
    return tail(f_003A7068, 0x3CF380, 0x4019D0 /* "Global event time disabled" */);
}
DECOMP_PORT(001EBDB8, 0)

static void decomp_001EBDD8(void) {
    Frame frame(0x30);
    uint64_t v7 = call_wide(f_003A4D58, 0x1EBDF4, 0x3CF4B0);
    Num r13 = call_f(f_003A30D0, 0x1EBDFC, v7);
    i32(0x3CF21C) = 1;
    Num r28 = to_float(to_int(r13 * 100.0f)) / 100.0f;
    f32(0x3CF220) = r28;
    uint64_t v30 = call_wide(f_003A3CC8, 0x1EBE50, r28);
    call(f_003A7068, 0x1EBE60, 0x3CF380, 0x4019F0 /* "All new events will be set at %.2f" */, v30);
    return tail(frame, f_001EAF10);
}
DECOMP_PORT(001EBDD8, 0)
