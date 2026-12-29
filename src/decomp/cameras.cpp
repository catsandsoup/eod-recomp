// Cameras: chase, trackside, replay and the ones a race opens with.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0010AEF0(void), f_0010AF28(void), f_0010B000(void), f_001120D8(void), f_0012DC30(void), f_0012DC38(void), f_0012F3C8(void);
void f_0012F470(void), f_001326F8(void), f_00133568(void), f_00134D60(void), f_00134DD0(void), f_00139968(void), f_0013A2B0(void);
void f_0013A950(void), f_0013B130(void), f_0013B198(void), f_0013B210(void), f_0013BBD8(void), f_0013E328(void), f_0014B1E8(void);
void f_001766E8(void), f_00176768(void), f_001767A8(void), f_00179888(void), f_00179A08(void), f_0018A9F0(void), f_0018AA00(void);
void f_0018AA10(void), f_0019E368(void), f_001A03A0(void), f_001A0518(void), f_001A06D0(void), f_001A15F0(void), f_001BBEE8(void);
void f_001BFA30(void), f_001C2110(void), f_001C22C8(void), f_001C24A0(void), f_001C2D10(void), f_001C33C8(void), f_001C39B0(void);
void f_001C3F68(void), f_001C4318(void), f_001C5158(void), f_001C5160(void), f_001C5338(void), f_001C57F0(void), f_001C5800(void);
void f_001C5FE0(void), f_001C6A50(void), f_001C71F8(void), f_001C75C8(void), f_001C75D8(void), f_001C75E8(void), f_001C7618(void);
void f_001C81F0(void), f_001C8610(void), f_001C8798(void), f_001C8DD0(void), f_001C9290(void), f_001C92A8(void), f_001C9490(void);
void f_001C99F8(void), f_001C9FC0(void), f_001CA588(void), f_001CAB50(void), f_001CB640(void), f_001CBC88(void), f_001CC380(void);
void f_001CD428(void), f_001CD738(void), f_001CE0C0(void), f_001CE6B0(void), f_001CF400(void), f_001CF620(void), f_001CF9C0(void);
void f_001CFCD0(void), f_001D0858(void), f_001D0EE0(void), f_001D10C0(void), f_001D3A98(void), f_001D3D80(void), f_001D3E50(void);
void f_001D3E68(void), f_001D4140(void), f_001D41E8(void), f_001D43F0(void), f_001D4448(void), f_001D44D0(void), f_001D46E0(void);
void f_001D48B0(void), f_001D4908(void), f_001D4A70(void), f_001D5298(void), f_00211150(void), f_00211378(void), f_00211CB8(void);
void f_00211E58(void), f_00212060(void), f_00212500(void), f_00212600(void), f_002126C0(void), f_00212778(void), f_00238630(void);
void f_0023BD58(void), f_0023BDE0(void), f_0023BF38(void), f_0032FAB0(void), f_00331DF0(void), f_00331E48(void), f_00337718(void);
void f_0039B7A8(void), f_0039BB28(void), f_0039BD68(void), f_0039BE58(void), f_0039C750(void), f_003A3CC8(void), f_003A5ECC(void);
void f_003A5FD0(void), f_003A6130(void), f_003A7068(void), f_003A72D8(void), f_003A7648(void), f_003A7AB8(void), f_003A7C70(void);
}

using namespace decomp_lang;

static void decomp_001C2110(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v8 = i32(self + 0x324);
    int32_t v9 = 0x328;
    if (v8 == 0) {
        v16 = b & 1;
    } else {
        int32_t v14 = i32(v8 - 0x10) * v9 + v8;
        v16 = b & 1;
        if (v8 != v14) {
            int32_t v17 = v14 - 0x328;
            for (;;) {
                call(f_001C2110, 0x1C215C, v17, 0);
                v8 = i32(self + 0x324);
                int32_t v23 = v8 != v17;
                v17 -= 0x328;
                if (v23 == 0) break;
            }
        }
        v9 = call(f_0012DC38, 0x1C2170, v8 - 0x10);
    }
    if (v16 == 0) return ret(v9);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001C2110, kDiffNoResult)

static void decomp_001C21B0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v22;
    i32(self + 0x30) = c;
    i32(self + 0x34) = d;
    i32(self + 0x3C) = self + 0x40;
    i32(self + 0x38) = b;
    if (b == 0x52494E47) {
        call(f_001A0518, 0x1C2284, self + 0x40, self);
        v22 = i32(self + 0x3C);
    } else if (0x52494E47 < b) {
        if (b == 0x53504852) {
            call(f_001A15F0, 0x1C2250, self + 0x40, self);
            v22 = i32(self + 0x3C);
        } else if (b == 0x54554245) {
            call(f_0019E368, 0x1C2260, self + 0x40, self);
            v22 = i32(self + 0x3C);
        } else {
            v22 = i32(self + 0x3C);
        }
    } else if (b == 0x424F5820) {
        call(f_001A06D0, 0x1C223C, self + 0x40, self);
        v22 = i32(self + 0x3C);
    } else if (b == 0x504F4C59) {
        call(f_001A03A0, 0x1C2270, self + 0x40, self);
        v22 = i32(self + 0x3C);
    } else {
        v22 = i32(self + 0x3C);
    }
    call_at(i32(i32(v22 + 0x1C) + 0x2C), 0x1C2298, v22, i32(self + 0x34));
    int32_t v58 = i32(self + 0x3C);
    return ret(call_at(i32(i32(v58 + 0x1C) + 0xC), 0x1C22AC, v58));
}
DECOMP_PORT(001C21B0, 0)

static void decomp_001C22C0(void) {
    return tail(f_001D5298);
}
DECOMP_PORT(001C22C0, 0)

static void decomp_001C22C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    // reads register 2 on entry: v5
    Num r59;
    int32_t v28;
    if (c != 0) {
        i32(self + 8) = b;
        return;
    }
    int32_t v6 = i32(self);
    int32_t v16 = i32(self + 4) + (b - i32(self + 8));
    i32(self + 8) = b;
    i32(self + 4) = v16;
    int32_t v21 = v6;
    if (i32(v6 * 0xC + 0x3CEC20) < v16) {
        for (;;) {
            v28 = v21 + 1;
            int32_t v34 = i32(self + 4) - i32(v21 * 0xC + 0x3CEC20);
            i32(self + 4) = v34;
            i32(self) = modulo(v28, 0x64);
            v21 = modulo(v28, 0x64);
            if (i32(modulo(v28, 0x64) * 0xC + 0x3CEC20) >= v34) {
                v6 = modulo(v28, 0x64);
                break;
            }
        }
    }
    Num r54 = to_float(i32(self + 4)) / to_float(i32(v6 * 0xC + 0x3CEC20));
    if (r54 < -1.0f) {
        r59 = -1.0f;
    } else if (!(1.0f < r54)) {
        Num r62 = r54 * r54;
        if (!(0.0f < r54)) {
            r59 = r62 * (r54 * -2.0f) - r54 * (r54 * 3.0f);
        } else {
            r59 = r62 * (r54 * -2.0f) + r54 * (r54 * 3.0f);
        }
    } else {
        r59 = 1.0f;
    }
    f32(self + 0xC) = r59;
    int32_t v88 = v6 * 0xC;
    Num r93 = f32(v88 + 0x3CEC18);
    int32_t v94 = modulo(v6 + 1, 0x64) * 0xC + 0x3CEC18;
    f32(self + 0x10) = r93 + (f32(v94) - r93) * r59;
    Num r99 = f32(v88 + 0x3CEC1C);
    f32(self + 0x14) = r99 + (f32(v94 + 4) - r99) * r59;
    return ret(v88 + 0x3CEC18);
}
DECOMP_PORT(001C22C8, kDiffNoResult)

static void decomp_001C24A0(void) {
    Frame frame(0x120);
    int32_t v114 = result();
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    Num r96;
    Num r191;
    if (b == 0) {
        int32_t v25 = i32(e + 0x260);
        int32_t v27 = 0;
        int32_t v31 = 0;
        int32_t v32 = call_at(i32(i32(v25) + 0x18), 0x1C2510, v25, b, c, d, e);
        Num r37 = f32(c + 0x24);
        f32(frame.sp + 0x14) = f32(c + 0x2C);
        f32(frame.sp + 0x10) = r37;
        call(f_0013B130, 0x1C2534, frame.sp, v32, frame.sp + 0x10);
        int32_t v44 = i32(frame.sp);
        Num r46 = f32(frame.sp + 4);
        Num r47 = f32(v44 + 0x18);
        Num r48 = f32(v44 + 0x1C);
        Num r50 = f32(0x3CEBC4);
        int32_t v53 = call(f_001D4140, 0x1C255C);
        Num r58 = f32(0x4856C8);
        if (v53 <= 0) {
            v114 = 0x3D0000;
        } else {
            for (;;) {
                int32_t driver = call(f_001BBEE8, 0x1C2578, v27);
                int32_t v68 = call_at(i32(i32(driver) + 0x1C), 0x1C258C, driver);
                Num r75 = f32(v68 + 0x90);
                f32(frame.sp + 0x20) = f32(v68 + 0x88);
                f32(frame.sp + 0x24) = r75;
                call(f_0013B130, 0x1C25B4, frame.sp, v32, frame.sp + 0x20);
                int32_t v81 = i32(frame.sp);
                Num r87 = f32(v81 + 0x1C) + f32(v81 + 0x18) * f32(frame.sp + 4) - (r50 + (r48 + r47 * r46));
                if (!(r87 < 0.0f)) {
                    r96 = r87 * r87;
                } else {
                    int32_t v89 = i32(v32);
                    int32_t v90 = 3;
                    if (v89 != 0) v90 = u8(v89 + 0x34);
                    Num r95 = r87 + f32(i32(v32 + 0x2C) + v90 * 4 + 0xC);
                    r96 = r95 * r95;
                }
                if (!(r96 < f32(0x4856C8))) {
                    ++v27;
                } else {
                    Num r102 = f32(d + 4);
                    Num r103 = f32(d) - f32(v68 + 0x88);
                    Num r104 = f32(d + 8);
                    f32(frame.sp) = r103;
                    Num r106 = r102 - f32(v68 + 0x8C);
                    f32(frame.sp + 4) = r106;
                    Num r108 = r104 - f32(v68 + 0x90);
                    Num r111 = r103 * r103 + r106 * r106 + r108 * r108;
                    f32(frame.sp + 8) = r108;
                    if (r111 < r58) {
                        r58 = r111;
                        v31 = v68;
                    }
                    ++v27;
                }
                if (v27 >= v53) {
                    v114 = 0x3D0000;
                    if (v31 == 0) break;
                    Num r116 = f32(v114 - 0x1438);
                    Num r120 = f32(0x4856C8);
                    Num r140 = max(0.0f, min((f32(v31 + 0x1B5C) - r116) / (f32(0x3CEBCC) - r116), 1.0f)) * max(0.0f, min((r58 - r120) / -r120, 1.0f));
                    Num r141 = r140 * f32(0x3CEBD4);
                    Num r142 = r140 * f32(0x3CEBD0);
                    if (i32(0x3CEBBC) != 0) {
                        Num r143 = -r142;
                        Num chance = call_f(f_0012F3C8, 0x1C2710, 6, r143, r142);
                        Num chance2 = call_f(f_0012F3C8, 0x1C2724, 6, r143, r142);
                        Num chance3 = call_f(f_0012F3C8, 0x1C2738, 6, r143, r142);
                        Num r164 = f32(c + 0x24);
                        f32(frame.sp + 8) = chance3;
                        f32(frame.sp) = chance;
                        f32(frame.sp + 4) = chance2;
                        f32(c + 0x24) = r164 + chance;
                        f32(c + 0x28) = f32(c + 0x28) + chance2;
                        f32(c + 0x2C) = f32(c + 0x2C) + f32(frame.sp + 8);
                    }
                    v114 = 0x3D0000;
                    if (i32(0x3CEBC0) == 0) break;
                    Num r173 = -r141;
                    Num chance4 = call_f(f_0012F3C8, 0x1C278C, 6, r173, r141);
                    Num chance5 = call_f(f_0012F3C8, 0x1C27A0, 6, r173, r141);
                    call(f_0012F3C8, 0x1C27B4, 6, r173, r141);
                    v114 = result();
                    r191 = result_f();
                    f32(frame.sp + 0x30) = chance4;
                    Num r199 = sqrt(chance4 * chance4 + chance5 * chance5 + r191 * r191);
                    f32(frame.sp + 0x34) = chance5;
                    f32(frame.sp + 0x38) = r191;
                    if (!(0.0001f < r199)) {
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
                        Num r201 = 1.0f / r199;
                        Num r203 = r201 * r191;
                        Num r204 = r201 * chance5;
                        Num r205 = r201 * chance4;
                        Num r208 = call_f(f_0039BD68, 0x1C2804, r199);
                        Num r213 = call_f(f_0039BB28, 0x1C2810, r199);
                        Num r214 = 1.0f - r213;
                        v114 = frame.sp + 0xC;
                        Num r215 = r208 * r203;
                        Num r218 = r214 * r205;
                        Num r221 = r218 * r203;
                        Num r222 = r218 * r204;
                        Num r223 = r208 * r204;
                        Num r227 = r208 * r205;
                        Num r228 = r214 * r204 * r203;
                        f32(frame.sp + 0xC) = r222 - r215;
                        f32(frame.sp + 4) = r222 + r215;
                        f32(frame.sp + 8) = r221 - r223;
                        f32(frame.sp) = r214 * (r205 * r205) + r213;
                        f32(v114 + 8) = r228 + r227;
                        f32(v114 + 4) = r214 * (r204 * r204) + r213;
                        f32(frame.sp + 0x18) = r221 + r223;
                        f32(frame.sp + 0x1C) = r228 - r227;
                        f32(frame.sp + 0x20) = r214 * (r203 * r203) + r213;
                    }
                    Num r239 = f32(frame.sp + 0xC);
                    Num r240 = f32(frame.sp + 0x18);
                    Num r241 = f32(frame.sp);
                    Num r242 = f32(c);
                    Num r243 = f32(c + 4);
                    Num r244 = f32(c + 8);
                    Num r245 = f32(c + 0x18);
                    Num r249 = f32(c + 0x1C);
                    Num r250 = f32(c + 0x20);
                    Num r254 = f32(c + 0xC);
                    Num r255 = f32(c + 0x10);
                    Num r256 = f32(c + 0x14);
                    Num r257 = f32(frame.sp + 4);
                    Num r261 = f32(frame.sp + 0x10);
                    Num r262 = f32(frame.sp + 0x1C);
                    Num r263 = f32(frame.sp + 8);
                    Num r267 = f32(frame.sp + 0x14);
                    Num r271 = f32(frame.sp + 0x20);
                    f32(c + 0x20) = r263 * r245 + r267 * r249 + r271 * r250;
                    f32(c) = r241 * r242 + r239 * r243 + r240 * r244;
                    f32(c + 0xC) = r241 * r254 + r239 * r255 + r240 * r256;
                    f32(c + 0x18) = r241 * r245 + r239 * r249 + r240 * r250;
                    f32(c + 4) = r257 * r242 + r261 * r243 + r262 * r244;
                    f32(c + 0x10) = r257 * r254 + r261 * r255 + r262 * r256;
                    f32(c + 0x1C) = r257 * r245 + r261 * r249 + r262 * r250;
                    f32(c + 8) = r263 * r242 + r267 * r243 + r271 * r244;
                    f32(c + 0x14) = r263 * r254 + r267 * r255 + r271 * r256;
                    break;
                }
            }
        }
    }
    return ret(v114);
}
DECOMP_PORT(001C24A0, kDiffNoResult)

static void decomp_001C29E8(void) {
    Frame frame(0xA0);
    int32_t i = 0;
    int32_t v16 = call(f_00176768, 0x1C2A28);
    i32(0x3CE9BC) = (i32(v16 + 0x14) >> 0x1C) & 1;
    for (;;) {
        int32_t v35 = i * 0x1B8;
        call(f_003A5FD0, 0x1C2A7C, v35 + 0x48CB80, 0, 0x1B8);
        i32(v35 + 0x48CB84) = 0;
        i32(v35 + 0x48CB88) = 0;
        i32(v35 + 0x48CBAC) = 0;
        i32(v35 + 0x48CBA4) = 0;
        f32(v35 + 0x48CBA8) = 1.0f;
        i32(v35 + 0x48CBB8) = 0;
        i32(v35 + 0x48CBB0) = 0;
        i32(v35 + 0x48CBB4) = 0;
        i32(v35 + 0x48CBF8) = 0;
        f32(v35 + 0x48CBD4) = 1.0f;
        i32(v35 + 0x48CBD8) = 0;
        i32(v35 + 0x48CBDC) = 0;
        i32(v35 + 0x48CBE0) = 0;
        f32(v35 + 0x48CBE4) = 1.0f;
        i32(v35 + 0x48CBE8) = 0;
        i32(v35 + 0x48CBEC) = 0;
        i32(v35 + 0x48CBF0) = 0;
        f32(v35 + 0x48CBF4) = 1.0f;
        i32(v35 + 0x48CBA0) = 0;
        i32(v35 + 0x48CC00) = 0;
        i32(v35 + 0x48CBFC) = 0;
        i32(v35 + 0x48CB9C) = 0;
        i32(v35 + 0x48CC7C) = 0;
        i32(v35 + 0x48CC74) = 0;
        i32(v35 + 0x48CC78) = 0;
        i32(v35 + 0x48CB90) = 8;
        i32(v35 + 0x48CC88) = 0;
        i32(v35 + 0x48CC80) = 0;
        i32(v35 + 0x48CC84) = 0;
        i32(v35 + 0x48CB8C) = 8;
        i32(v35 + 0x48CC8C) = 1;
        int32_t v77 = i * 0x50;
        i32(v35 + 0x48CC68) = 0;
        i32(v35 + 0x48CB98) = 8;
        i32(v35 + 0x48CC6C) = 0;
        i32(v35 + 0x48CC70) = 0;
        i32(v35 + 0x48CC5C) = 0;
        f32(v35 + 0x48CC38) = 1.0f;
        i32(v35 + 0x48CC3C) = 0;
        ++i;
        i32(v35 + 0x48CC40) = 0;
        i32(v35 + 0x48CC44) = 0;
        f32(v35 + 0x48CC48) = 1.0f;
        i32(v35 + 0x48CC4C) = 0;
        i32(v35 + 0x48CC50) = 0;
        i32(v35 + 0x48CC54) = 0;
        f32(v35 + 0x48CC58) = 1.0f;
        i32(v35 + 0x48CC64) = 0;
        i32(v35 + 0x48CC60) = 0;
        i32(v35 + 0x48CC2C) = 0;
        f32(v35 + 0x48CC08) = 1.0f;
        i32(v35 + 0x48CC0C) = 0;
        i32(v35 + 0x48CC10) = 0;
        i32(v35 + 0x48CC14) = 0;
        f32(v35 + 0x48CC18) = 1.0f;
        i32(v35 + 0x48CC1C) = 0;
        i32(v35 + 0x48CC20) = 0;
        i32(v35 + 0x48CC24) = 0;
        f32(v35 + 0x48CC28) = 1.0f;
        i32(v35 + 0x48CC34) = 0;
        i32(v35 + 0x48CC30) = 0;
        i32(v35 + 0x48CC94) = 0;
        i32(v35 + 0x48CB80) = 8;
        i32(v35 + 0x48CC98) = 0;
        i32(v35 + 0x48CB98) = 8;
        f32(v35 + 0x48CCEC) = 1.0f;
        i32(v35 + 0x48CCF0) = 0;
        i32(v35 + 0x48CCF4) = 0;
        i32(v35 + 0x48CCF8) = 0;
        f32(v35 + 0x48CCFC) = 1.0f;
        i32(v35 + 0x48CD10) = 0;
        i32(v35 + 0x48CD00) = 0;
        i32(v35 + 0x48CD04) = 0;
        i32(v35 + 0x48CD08) = 0;
        f32(v35 + 0x48CD0C) = 1.0f;
        i32(v35 + 0x48CD18) = 0;
        i32(v35 + 0x48CD14) = 0;
        f32(v35 + 0x48CD1C) = 1.1780974f;
        call(f_003A5FD0, 0x1C2C50, v77 + 0x48BC18, 0, 0x50);
        if (i >= 4) {
            call(f_001D44D0, 0x1C2C64);
            call(f_001D4448, 0x1C2C6C);
            call(f_003A5FD0, 0x1C2C7C, 0x3CF0D0, 0, 0x64);
            i32(0x3CF100) = 1;
            i32(0x3CF0EC) = 1;
            i32(0x3CF0FC) = 1;
            i32(0x3CF128) = 3;
            i32(0x3CF110) = 2;
            i32(0x3CF114) = 5;
            i32(0x3CF124) = 7;
            i32(0x3CF0E8) = 0;
            call(f_001D0858, 0x1C2CB0);
            i32(0x48D284) = call(f_0023BF38, 0x1C2CBC, 0x3FE8F8 /* "crash_vol" */);
            i32(0x3CE9D8) = call(f_00238630, 0x1C2CD4, 0x3FE908 /* "cheer3.sfx" */, 0);
            return tail(frame, f_001C2D10);
        }
    }
}
DECOMP_PORT(001C29E8, kDiffNoResult)

static void decomp_001C2D10(void) {
    Frame frame(0x100);
    int32_t i = 0;
    i32(0x48D288) = 0;
    call(f_001D46E0, 0x1C2D68);
    for (;;) {
        int32_t v36 = i * 0x1B8;
        Num r40 = f32(0x3CEBB4);
        i32(v36 + 0x48CB84) = 0;
        i32(v36 + 0x48CB88) = 0;
        i32(v36 + 0x48CBC4) = 0;
        i32(v36 + 0x48CBBC) = 0;
        i32(v36 + 0x48CBC0) = 0;
        i32(v36 + 0x48CBAC) = 0;
        i32(v36 + 0x48CBA4) = 0;
        f32(v36 + 0x48CBA8) = 1.0f;
        f32(v36 + 0x48CCE8) = 1.1780974f;
        i32(v36 + 0x48CC9C) = 0;
        i32(v36 + 0x48CC70) = 0;
        i32(v36 + 0x48CC68) = 0;
        i32(v36 + 0x48CC6C) = 0;
        i32(v36 + 0x48CCBC) = 0;
        i32(v36 + 0x48CCB4) = 0;
        i32(v36 + 0x48CCC8) = 0;
        i32(v36 + 0x48CCC4) = 0;
        i32(v36 + 0x48CCC0) = 0;
        i32(v36 + 0x48CCB8) = 0;
        f32(v36 + 0x48CCD4) = r40;
        f32(v36 + 0x48CCD8) = 1.0f;
        i32(v36 + 0x48CCD0) = 0;
        i32(v36 + 0x48CCCC) = 0;
        f32(v36 + 0x48CCAC) = -100.0f;
        i32(v36 + 0x48CC8C) = 1;
        i32(v36 + 0x48CCA0) = -1;
        f32(v36 + 0x48CCB0) = to_float(i);
        i32(v36 + 0x48CC98) = 0;
        i32(v36 + 0x48CC90) = 1;
        i32(v36 + 0x48CCA4) = -1;
        if (call(f_00179888, 0x1C2E6C) == 0) {
            f32(frame.sp) = 1.0f;
            i32(frame.sp + 4) = 0;
            i32(frame.sp + 8) = 0;
            i32(frame.sp + 0xC) = 0;
            f32(frame.sp + 0x10) = 1.0f;
            i32(frame.sp + 0x14) = 0;
            i32(frame.sp + 0x18) = 0;
            i32(frame.sp + 0x1C) = 0;
            f32(frame.sp + 0x20) = 1.0f;
            i32(frame.sp + 0x24) = 0;
            i32(frame.sp + 0x28) = 0;
            i32(frame.sp + 0x2C) = 0;
            call(f_001D3D80, 0x1C2EB8, v36 + 0x48CCEC, v36 + 0x48CD1C);
        }
        ++i;
        call(f_00212778, 0x1C2ECC, v36 + 0x48CD34);
        i32(0x48D290) = 0x11;
        f32(0x48D280) = -999.0f;
        if (i >= 4) {
            call(f_0023BD58, 0x1C2F18, i32(0x48D284), Num(1.0f));
            int32_t v95 = 0x3CEC18;
            i32(0x3CE9C4) = 0;
            Num r97 = f32(0x3CEBD8);
            for (;;) {
                int32_t v99 = v95 + 0xC;
                Num chance = call_f(f_0012F3C8, 0x1C2F40, 6, Num(-r97), r97);
                Num r104 = f32(0x3CEBDC);
                f32(v95) = chance * 0.017453294f;
                Num chance2 = call_f(f_0012F3C8, 0x1C2F58, 6, Num(-r104), r104);
                int32_t v112 = i32(0x3CEBE0);
                int32_t v113 = i32(0x3CEBE4);
                f32(v95 + 4) = chance2 * 0.017453294f;
                int32_t v115 = call(f_0012F470, 0x1C2F70, 6, v112, v113);
                int32_t v121 = call(f_0012F470, 0x1C2F80, 6, v115, i32(0x3CEBE4));
                Num r124 = f32(0x3CEBD8);
                i32(v95 + 8) = v121;
                Num chance3 = call_f(f_0012F3C8, 0x1C2F94, 6, Num(-r124), r124);
                Num r130 = f32(0x3CEBDC);
                f32(v95 + 0xC) = chance3 * 0.017453294f;
                v95 += 0x18;
                Num chance4 = call_f(f_0012F3C8, 0x1C2FB0, 6, Num(-r130), r130);
                int32_t v138 = i32(0x3CEBE0);
                int32_t v139 = i32(0x3CEBE4);
                f32(v99 + 4) = chance4 * 0.017453294f;
                int32_t v141 = call(f_0012F470, 0x1C2FC8, 6, v138, v139);
                i32(v99 + 8) = call(f_0012F470, 0x1C2FD8, 6, v141, i32(0x3CEBE4));
                r97 = f32(0x3CEBD8);
                if (v95 >= 0x3CF0C8) return ret(call(f_001C75E8, 0x1C2FF0, 0));
            }
        }
    }
}
DECOMP_PORT(001C2D10, kDiffNoResult)

static void decomp_001C3028(void) {
    Frame frame(0x20);
    int32_t v5 = i32(0x3CE9D8);
    if (v5 != 0) {
        call_at(i32(i32(v5 + 0x80) + 8), 0x1C3054, v5, 3);
        i32(0x3CE9D8) = 0;
    }
    return tail(frame, f_0023BDE0, 0x48D284);
}
DECOMP_PORT(001C3028, kDiffNoResult)

static void decomp_001C3070(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v49;
    int32_t v58;
    int32_t v60;
    if (self >= 0) {
        int32_t v11 = i32(0x48D28C);
        if (self < v11) {
            int32_t v17 = self * 0x64;
            i32(0x48D28C) = v11 - 1;
            call(f_003A5ECC, 0x1C30D8, v17 + 0x486658, v17 + 0x4866BC, (v11 - 1 - self) * 0x64);
            int32_t v32 = 0;
            if (i32(0x3CEBA0) > 0) {
                for (;;) {
                    int32_t v38 = v32 * 0x60;
                    call(f_001D4908, 0x1C3108, v38 + 0x485A58, self);
                    int32_t v47 = i32(v38 + 0x485AB0) - 1;
                    if (v47 == -1) {
                        v49 = v32 + 1;
                        v58 = i32(0x3CEBA0);
                    } else {
                        v49 = v32 + 1;
                        int32_t v50 = v47 * 4;
                        for (;;) {
                            int32_t v51 = v50 + v38 + 0x485A70;
                            int32_t v52 = i32(v51);
                            if (self < v52) i32(v51) = v52 - 1;
                            --v47;
                            v50 = v47 * 4;
                            if (v47 == -1) {
                                v58 = i32(0x3CEBA0);
                                break;
                            }
                        }
                    }
                    v32 = v49;
                    if (v32 >= v58) break;
                }
            }
            v60 = 1;
            return ret(v60);
        }
    }
    v60 = 0;
    return ret(v60);
}
DECOMP_PORT(001C3070, 0)

static void decomp_001C33C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v132;
    int32_t v133;
    int32_t v266;
    int32_t v144;
    int32_t v276;
    int32_t v24;
    Num r26;
    int32_t v282;
    int32_t v284;
    Num r29;
    int32_t v157;
    int32_t v287;
    Num r32;
    int32_t v39;
    int32_t v167;
    Num r295;
    Num r297;
    Num r43;
    Num r45;
    Num r46;
    Num r47;
    Num r48;
    int32_t v173;
    int32_t v175;
    int32_t v178;
    int32_t v55;
    Num r186;
    Num r59;
    Num r188;
    int32_t v314;
    Num r62;
    Num r65;
    int32_t v321;
    int32_t v75;
    Num r76;
    int32_t v205;
    Num r79;
    Num r82;
    int32_t v211;
    Num r213;
    Num r214;
    Num r215;
    Num r217;
    int32_t v95;
    Num r97;
    Num r225;
    Num r227;
    Num r104;
    Num r105;
    Num r106;
    Num r108;
    int32_t v241;
    int32_t v242;
    Num r116;
    Num r118;
    int32_t v253;
    if (abs(x0 - x1) <= 1.1920929e-07f) {
        v24 = 0;
        r26 = f32(self + 0x24) - f32(b + 0x24);
        f32(frame.sp) = r26;
        r29 = f32(self + 0x28) - f32(b + 0x28);
        f32(frame.sp + 4) = r29;
        r32 = f32(self + 0x2C) - f32(b + 0x2C);
        f32(frame.sp + 8) = r32;
        if (!(abs(r26 * r26 + r29 * r29 + r32 * r32) <= 1.1920929e-07f)) {
            v39 = 0;
        } else {
            v39 = 0;
            r43 = f32(self) - f32(b);
            r45 = f32(self + 8);
            r46 = f32(b + 8);
            r47 = f32(self + 4) - f32(b + 4);
            f32(frame.sp) = r43;
            r48 = r45 - r46;
            f32(frame.sp + 4) = r47;
            f32(frame.sp + 8) = r48;
            if (!(abs(r43 * r43 + r47 * r47 + r48 * r48) <= 1.1920929e-07f)) {
                v55 = self + 0xC;
                if (v39 == 0) goto L1C3584;
            } else {
                v55 = self + 0xC;
            }
            v39 = b + 0xC;
            r59 = f32(self + 0xC) - f32(b + 0xC);
            f32(frame.sp) = r59;
            r62 = f32(v55 + 4) - f32(v39 + 4);
            f32(frame.sp + 4) = r62;
            r65 = f32(v55 + 8) - f32(v39 + 8);
            f32(frame.sp + 8) = r65;
            if (abs(r59 * r59 + r62 * r62 + r65 * r65) <= 1.1920929e-07f) {
                v39 = b + 0x18;
                v75 = 0;
                r76 = f32(self + 0x18) - f32(b + 0x18);
                f32(frame.sp) = r76;
                r79 = f32(self + 0x1C) - f32(v39 + 4);
                f32(frame.sp + 4) = r79;
                r82 = f32(self + 0x20) - f32(v39 + 8);
                f32(frame.sp + 8) = r82;
                if (abs(r76 * r76 + r79 * r79 + r82 * r82) <= 1.1920929e-07f) v75 = 1;
                v24 = v75;
            }
        }
L1C3584:
        if (v24 != 0) return ret(v39);
    }
    v95 = c * 0x50;
    r97 = f32(kRaceClock);
    f32(v95 + 0x48BC5C) = x2;
    f32(v95 + 0x48BC60) = r97;
    r104 = f32(self);
    r105 = f32(self + 0x10);
    r106 = f32(self + 0x20);
    r108 = r104 + r105 + r106;
    if (!(0.0f < r108)) {
        v132 = 0;
        if (r104 < r105) v132 = 1;
        v133 = v132 * 0x10;
        if (f32(v133 + self) < r106) {
            v132 = 2;
            v133 = 0x20;
        }
        v144 = v132 * 4;
        v157 = v132 * 0xC + self;
        v167 = modulo(v132 + 1, 3) * 4;
        v173 = modulo(modulo(v132 + 1, 3) + 1, 3) * 4;
        v175 = modulo(v132 + 1, 3) * 0xC + self;
        v178 = modulo(modulo(v132 + 1, 3) + 1, 3) * 0xC + self;
        r186 = sqrt(f32(v133 + self) - (f32(modulo(v132 + 1, 3) * 0x10 + self) + f32(modulo(modulo(v132 + 1, 3) + 1, 3) * 0x10 + self)) + 1.0f);
        r188 = 0.5f / r186;
        f32(v144 + v95 + 0x48BC1C) = r186 * 0.5f;
        f32(v95 + 0x48BC28) = (f32(v173 + v175) - f32(v167 + v178)) * r188;
        f32(v167 + v95 + 0x48BC1C) = (f32(v167 + v157) + f32(v144 + v175)) * r188;
        f32(v173 + v95 + 0x48BC1C) = (f32(v173 + v157) + f32(v144 + v178)) * r188;
    } else {
        r116 = sqrt(r108 + 1.0f);
        r118 = 0.5f / r116;
        f32(v95 + 0x48BC28) = r116 * 0.5f;
        f32(v95 + 0x48BC1C) = (f32(self + 0x14) - f32(self + 0x1C)) * r118;
        f32(v95 + 0x48BC20) = (f32(self + 0x18) - f32(self + 8)) * r118;
        f32(v95 + 0x48BC24) = (f32(self + 4) - f32(self + 0xC)) * r118;
    }
    v205 = c * 0x50;
    v211 = i32(self + 0x2C);
    u64(v205 + 0x48BC3C) = u64(self + 0x24);
    i32(v205 + 0x48BC44) = v211;
    f32(v205 + 0x48BC54) = x0;
    r213 = f32(b);
    r214 = f32(b + 0x10);
    r215 = f32(b + 0x20);
    r217 = r213 + r214 + r215;
    if (!(0.0f < r217)) {
        v241 = 0;
        if (r213 < r214) v241 = 1;
        v242 = v241 * 0x10;
        if (f32(v242 + b) < r215) {
            v241 = 2;
            v242 = 0x20;
        }
        v253 = v241 * 4;
        v266 = v241 * 0xC + b;
        v276 = modulo(v241 + 1, 3) * 4;
        v282 = modulo(modulo(v241 + 1, 3) + 1, 3) * 4;
        v284 = modulo(v241 + 1, 3) * 0xC + b;
        v287 = modulo(modulo(v241 + 1, 3) + 1, 3) * 0xC + b;
        r295 = sqrt(f32(v242 + b) - (f32(modulo(v241 + 1, 3) * 0x10 + b) + f32(modulo(modulo(v241 + 1, 3) + 1, 3) * 0x10 + b)) + 1.0f);
        r297 = 0.5f / r295;
        f32(v253 + v205 + 0x48BC2C) = r295 * 0.5f;
        f32(v205 + 0x48BC38) = (f32(v282 + v284) - f32(v276 + v287)) * r297;
        f32(v276 + v205 + 0x48BC2C) = (f32(v276 + v266) + f32(v253 + v284)) * r297;
        f32(v282 + v205 + 0x48BC2C) = (f32(v282 + v266) + f32(v253 + v287)) * r297;
    } else {
        r225 = sqrt(r217 + 1.0f);
        r227 = 0.5f / r225;
        f32(v205 + 0x48BC38) = r225 * 0.5f;
        f32(v205 + 0x48BC2C) = (f32(b + 0x14) - f32(b + 0x1C)) * r227;
        f32(v205 + 0x48BC30) = (f32(b + 0x18) - f32(b + 8)) * r227;
        f32(v205 + 0x48BC34) = (f32(b + 4) - f32(b + 0xC)) * r227;
    }
    v314 = c * 0x50;
    v321 = i32(b + 0x2C);
    u64(v314 + 0x48BC48) = u64(b + 0x24);
    i32(v314 + 0x48BC50) = v321;
    v39 = v314 + 0x48BC48;
    f32(v314 + 0x48BC58) = x1;
    i32(v39 + 0x1C) = d;
    i32(v314 + 0x48BC18) = 1;
    return ret(v39);
}
DECOMP_PORT(001C33C8, 0)

static void decomp_001C39B0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r154;
    int32_t v200;
    Num r19 = call_f(f_001D3A98, 0x1C39E8, c);
    int32_t v24 = c * 0x50;
    int32_t v28 = i32(v24 + 0x48BC64);
    if (v28 != 0x20) {
        call(f_001D41E8, 0x1C3A1C, c, v28, frame.sp, frame.sp + 0x30);
        Num r36 = f32(frame.sp);
        Num r38 = f32(frame.sp + 0x10);
        Num r39 = f32(frame.sp + 0x20);
        Num r42 = r36 + r38 + r39;
        if (!(0.0f < r42)) {
            int32_t v66 = 0;
            if (r36 < r38) v66 = 1;
            int32_t v67 = v66 * 0x10;
            if (f32(v67 + frame.sp) < r39) {
                v66 = 2;
                v67 = 0x20;
            }
            int32_t v87 = v66 * 4;
            int32_t v91 = v66 * 0xC + frame.sp;
            int32_t v99 = modulo(v66 + 1, 3) * 4;
            int32_t v104 = modulo(v66 + 1, 3) * 0xC + frame.sp;
            Num r106 = f32(v99 + v91);
            int32_t v107 = modulo(modulo(v66 + 1, 3) + 1, 3) * 0xC + frame.sp;
            Num r110 = f32(v87 + v104);
            Num r113 = f32(v99 + v107);
            int32_t v117 = modulo(modulo(v66 + 1, 3) + 1, 3) * 4;
            Num r121 = f32(v117 + v91);
            Num r122 = f32(v87 + v107);
            Num r124 = f32(v117 + v104);
            Num r129 = sqrt(f32(v67 + frame.sp) - (f32(modulo(v66 + 1, 3) * 0x10 + frame.sp) + f32(modulo(modulo(v66 + 1, 3) + 1, 3) * 0x10 + frame.sp)) + 1.0f);
            Num r130 = 0.5f / r129;
            f32(v87 + v24 + 0x48BC2C) = r129 * 0.5f;
            f32(v24 + 0x48BC38) = (r124 - r113) * r130;
            f32(v99 + v24 + 0x48BC2C) = (r106 + r110) * r130;
            f32(v117 + v24 + 0x48BC2C) = (r121 + r122) * r130;
        } else {
            Num r47 = f32(frame.sp + 8);
            Num r49 = f32(frame.sp + 0x18);
            Num r53 = f32(frame.sp + 0x14);
            Num r54 = sqrt(r42 + 1.0f);
            Num r55 = f32(frame.sp + 0x1C);
            Num r56 = f32(frame.sp + 4);
            Num r57 = f32(frame.sp + 0xC);
            Num r60 = 0.5f / r54;
            f32(v24 + 0x48BC38) = r54 * 0.5f;
            f32(v24 + 0x48BC34) = (r56 - r57) * r60;
            f32(v24 + 0x48BC2C) = (r53 - r55) * r60;
            f32(v24 + 0x48BC30) = (r49 - r47) * r60;
        }
        int32_t v139 = c * 0x50;
        Num r141 = f32(frame.sp + 0x30);
        int32_t v145 = i32(frame.sp + 0x2C);
        u64(v139 + 0x48BC48) = u64(frame.sp + 0x24);
        i32(v139 + 0x48BC50) = v145;
        f32(v139 + 0x48BC58) = r141;
    }
    if (!(1.0f <= r19) && !(r19 < 0.0f)) {
        if (!(r19 < -1.0f)) {
            if (!(1.0f < r19)) {
                Num r157 = r19 * r19;
                if (!(0.0f < r19)) {
                    r154 = r157 * (r19 * -2.0f) - r19 * (r19 * 3.0f);
                } else {
                    r154 = r157 * (r19 * -2.0f) + r19 * (r19 * 3.0f);
                }
            } else {
                r154 = 1.0f;
            }
        } else {
            r154 = -1.0f;
        }
        int32_t v178 = c * 0x50;
        call(f_00133568, 0x1C3E0C, frame.sp, v178 + 0x48BC1C, v178 + 0x48BC2C, r154);
        Num r188 = f32(frame.sp);
        Num r190 = f32(frame.sp + 4);
        Num r192 = f32(frame.sp + 8);
        Num r193 = r188 + r188;
        Num r194 = r190 + r190;
        Num r195 = f32(frame.sp + 0xC);
        Num r196 = r192 + r192;
        Num r199 = r188 * r193;
        v200 = v178 + 0x48BC3C;
        Num r201 = r190 * r194;
        Num r203 = r192 * r196;
        Num r205 = r195 * r196;
        Num r208 = r188 * r196;
        Num r209 = r195 * r193;
        Num r210 = r195 * r194;
        Num r211 = r190 * r196;
        Num r212 = r188 * r194;
        f32(self + 8) = r208 - r210;
        f32(self + 4) = r212 + r205;
        f32(self) = 1.0f - (r201 + r203);
        f32(self + 0x14) = r211 + r209;
        f32(self + 0x20) = 1.0f - (r199 + r201);
        f32(self + 0xC) = r212 - r205;
        f32(self + 0x18) = r208 + r210;
        f32(self + 0x1C) = r211 - r209;
        f32(self + 0x10) = 1.0f - (r199 + r203);
        Num r224 = f32(v200 + 8);
        Num r225 = f32(v200);
        Num r226 = f32(v200 + 4);
        Num r234 = (f32(v178 + 0x48BC48) - r225) * r154;
        Num r235 = (f32(v178 + 0x48BC4C) - r226) * r154;
        f32(frame.sp + 0x18) = r224 + (f32(v178 + 0x48BC50) - r224) * r154;
        f32(frame.sp + 0x10) = r225 + r234;
        f32(frame.sp + 0x14) = r226 + r235;
        int32_t v240 = i32(frame.sp + 0x18);
        u64(self + 0x24) = u64(frame.sp + 0x10);
        i32(self + 0x2C) = v240;
        Num r241 = f32(v178 + 0x48BC54);
        f32(b) = r241 + (f32(v178 + 0x48BC58) - r241) * r154;
    } else {
        if (r19 < 0.0f) call(f_00331E48, 0x1C3C60, 0x3FE918 /* "physcam: Clock looped during camera transition!!!" */);
        int32_t v257 = c * 0x50;
        v200 = v257;
        Num r262 = f32(v257 + 0x48BC2C);
        Num r264 = f32(v257 + 0x48BC30);
        Num r266 = f32(v257 + 0x48BC34);
        Num r267 = r262 + r262;
        Num r268 = r264 + r264;
        Num r269 = f32(v257 + 0x48BC38);
        Num r270 = r266 + r266;
        Num r271 = r262 * r267;
        Num r272 = r264 * r268;
        Num r273 = r266 * r270;
        Num r274 = r269 * r270;
        Num r275 = r262 * r270;
        Num r276 = r269 * r267;
        Num r278 = r264 * r270;
        Num r279 = r269 * r268;
        Num r280 = r262 * r268;
        f32(self + 8) = r275 - r279;
        f32(self + 4) = r280 + r274;
        f32(self + 0x14) = r278 + r276;
        f32(self + 0x20) = 1.0f - (r271 + r272);
        f32(self) = 1.0f - (r272 + r273);
        f32(self + 0x10) = 1.0f - (r271 + r273);
        f32(self + 0xC) = r280 - r274;
        f32(self + 0x18) = r275 + r279;
        f32(self + 0x1C) = r278 - r276;
        int32_t v293 = i32(v200 + 0x48BC50);
        u64(self + 0x24) = u64(v200 + 0x48BC48);
        i32(self + 0x2C) = v293;
        i32(v200 + 0x48BC18) = 0;
        f32(b) = f32(v200 + 0x48BC58);
    }
    return ret(v200);
}
DECOMP_PORT(001C39B0, kDiffNoResult)

static void decomp_001C3F68(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    Num r95;
    int32_t v13 = i32(self + 0x114);
    if (v13 != 0) {
        Num r17 = 0.0f;
        if (i32(v13 + 0x1BA0) != 0) r17 = -0.0f;
        i32(frame.sp) = 0;
        f32(frame.sp + 4) = r17;
        Num r20 = f32(frame.sp);
        i32(frame.sp + 8) = 0;
        Num r25 = call_f(f_0039BB28, 0x1C3FD8, r17);
        Num r32 = call_f(f_0039BD68, 0x1C3FEC, r17);
        f32(frame.sp + 0x10) = r25;
        f32(frame.sp + 0x14) = r20;
        f32(frame.sp + 0x1C) = r20;
        f32(frame.sp + 0x18) = -r32;
        f32(frame.sp + 0x20) = 1.0f;
        f32(frame.sp + 0x30) = r25;
        f32(frame.sp + 0x28) = r32;
        f32(frame.sp + 0x24) = r20;
        f32(frame.sp + 0x2C) = r20;
        Num r37 = call_f(f_0039BB28, 0x1C401C, r20);
        Num r42 = call_f(f_0039BD68, 0x1C4028, r20);
        f32(frame.sp + 0x60) = r37;
        f32(frame.sp + 0x50) = r37;
        f32(frame.sp + 0x40) = 1.0f;
        f32(frame.sp + 0x44) = r20;
        f32(frame.sp + 0x48) = r20;
        f32(frame.sp + 0x5C) = -r42;
        f32(frame.sp + 0x4C) = r20;
        f32(frame.sp + 0x54) = r42;
        f32(frame.sp + 0x58) = r20;
        Num r45 = f32(frame.sp + 0x10);
        Num r46 = f32(frame.sp + 0x48);
        Num r47 = f32(frame.sp + 0x50);
        Num r48 = f32(frame.sp + 0x54);
        Num r49 = f32(frame.sp + 0x44);
        Num r50 = f32(frame.sp + 0x4C);
        Num r51 = f32(frame.sp + 0x1C);
        Num r52 = f32(frame.sp + 0x28);
        Num r53 = f32(frame.sp + 0x58);
        Num r57 = f32(frame.sp + 0x5C);
        Num r61 = f32(frame.sp + 0x60);
        Num r65 = f32(frame.sp + 0x20);
        Num r66 = f32(frame.sp + 0x2C);
        Num r67 = f32(frame.sp + 0x14);
        Num r68 = f32(frame.sp + 0x18);
        Num r72 = f32(frame.sp + 0x24);
        Num r76 = f32(frame.sp + 0x30);
        f32(frame.sp + 0x10) = r45 * 1.0f + r51 * r49 + r52 * r46;
        f32(frame.sp + 0x1C) = r45 * r50 + r51 * r47 + r52 * r48;
        f32(frame.sp + 0x28) = r45 * r53 + r51 * r57 + r52 * r61;
        f32(frame.sp + 0x14) = r67 * 1.0f + r65 * r49 + r66 * r46;
        f32(frame.sp + 0x20) = r67 * r50 + r65 * r47 + r66 * r48;
        f32(frame.sp + 0x2C) = r67 * r53 + r65 * r57 + r66 * r61;
        f32(frame.sp + 0x18) = r68 * 1.0f + r72 * r49 + r76 * r46;
        f32(frame.sp + 0x24) = r68 * r50 + r72 * r47 + r76 * r48;
        f32(frame.sp + 0x30) = r68 * r53 + r72 * r57 + r76 * r61;
        Num r91 = call_f(f_0039BB28, 0x1C412C, r20);
        call(f_0039BD68, 0x1C4138, r20);
        v13 = result();
        r95 = result_f();
        f32(frame.sp + 0x40) = r91;
        f32(frame.sp + 0x50) = r91;
        f32(frame.sp + 0x5C) = r20;
        f32(frame.sp + 0x44) = r95;
        f32(frame.sp + 0x4C) = -r95;
        f32(frame.sp + 0x48) = r20;
        f32(frame.sp + 0x54) = r20;
        f32(frame.sp + 0x58) = r20;
        f32(frame.sp + 0x60) = 1.0f;
        Num r97 = f32(frame.sp + 0x44);
        Num r98 = f32(frame.sp + 0x48);
        Num r99 = f32(frame.sp + 0x50);
        Num r100 = f32(frame.sp + 0x54);
        Num r101 = f32(frame.sp + 0x10);
        Num r102 = f32(frame.sp + 0x4C);
        Num r103 = f32(frame.sp + 0x40);
        Num r104 = f32(frame.sp + 0x1C);
        Num r105 = f32(frame.sp + 0x28);
        Num r106 = f32(frame.sp + 0x5C);
        Num r109 = r101 * r102 + r104 * r99 + r105 * r100;
        Num r110 = f32(frame.sp + 0x58);
        Num r116 = r101 * r110 + r104 * r106 + r105 * 1.0f;
        Num r117 = f32(frame.sp + 0x20);
        Num r118 = f32(frame.sp + 0x2C);
        Num r119 = f32(frame.sp + 0x14);
        Num r122 = r119 * r110 + r117 * r106 + r118 * 1.0f;
        Num r125 = r119 * r103 + r117 * r97 + r118 * r98;
        Num r126 = f32(frame.sp + 0x18);
        Num r129 = r119 * r102 + r117 * r99 + r118 * r100;
        Num r130 = f32(frame.sp + 0x24);
        Num r131 = f32(frame.sp + 0x30);
        Num r134 = r126 * r103 + r130 * r97 + r131 * r98;
        f32(frame.sp + 0x10) = r101 * r103 + r104 * r97 + r105 * r98;
        Num r137 = r126 * r102 + r130 * r99 + r131 * r100;
        f32(frame.sp + 0x28) = r116;
        f32(frame.sp + 0x1C) = r109;
        Num r140 = r126 * r110 + r130 * r106 + r131 * 1.0f;
        f32(frame.sp + 0x14) = r125;
        f32(frame.sp + 0x20) = r129;
        f32(frame.sp + 0x2C) = r122;
        f32(frame.sp + 0x18) = r134;
        f32(frame.sp + 0x24) = r137;
        f32(frame.sp + 0x30) = r140;
        Num r141 = f32(self + 0x54);
        Num r142 = f32(frame.sp + 0x10);
        Num r143 = f32(self + 0x60);
        Num r144 = f32(self + 0x6C);
        Num r151 = f32(self + 0x58);
        Num r155 = f32(self + 0x64);
        Num r156 = f32(self + 0x70);
        Num r157 = f32(self + 0x5C);
        Num r161 = f32(self + 0x68);
        Num r165 = f32(self + 0x74);
        f32(self + 0x54) = r141 * r142 + r143 * r125 + r144 * r134;
        f32(self + 0x74) = r157 * r116 + r161 * r122 + r165 * r140;
        f32(self + 0x60) = r141 * r109 + r143 * r129 + r144 * r137;
        f32(self + 0x6C) = r141 * r116 + r143 * r122 + r144 * r140;
        f32(self + 0x58) = r151 * r142 + r155 * r125 + r156 * r134;
        f32(self + 0x64) = r151 * r109 + r155 * r129 + r156 * r137;
        f32(self + 0x70) = r151 * r116 + r155 * r122 + r156 * r140;
        f32(self + 0x5C) = r157 * r142 + r161 * r125 + r165 * r134;
        f32(self + 0x68) = r157 * r109 + r161 * r129 + r165 * r137;
    }
    return ret(v13);
}
DECOMP_PORT(001C3F68, kDiffNoResult)

static void decomp_001C4318(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    Num r514;
    Num r515;
    Num r516;
    Num r520;
    Num r524;
    int32_t v537;
    int32_t v28;
    int32_t v32;
    Num r36;
    Num r37;
    Num r38;
    Num r548;
    Num r553;
    Num r43;
    Num r44;
    Num r45;
    Num r46;
    Num r558;
    Num r50;
    Num r51;
    Num r563;
    Num r566;
    Num r567;
    Num r568;
    Num r569;
    Num r570;
    Num r571;
    Num r572;
    Num r573;
    Num r574;
    Num r578;
    Num r582;
    Num r586;
    Num r587;
    Num r588;
    Num r589;
    Num r593;
    Num r82;
    Num r597;
    int32_t v87;
    Num r612;
    Num r616;
    Num r618;
    Num r619;
    Num r620;
    Num r621;
    Num r622;
    Num r623;
    Num r624;
    int32_t v113;
    int32_t v114;
    Num r625;
    Num r626;
    Num r117;
    Num r627;
    Num r119;
    Num r120;
    Num r121;
    Num r122;
    Num r630;
    Num r631;
    Num r637;
    Num r638;
    Num r639;
    Num r640;
    Num r643;
    Num r132;
    Num r133;
    Num r646;
    Num r135;
    Num r647;
    Num r137;
    Num r650;
    Num r651;
    Num r652;
    Num r655;
    Num r658;
    Num r147;
    Num r148;
    Num r661;
    Num r662;
    Num r663;
    Num r664;
    Num r665;
    Num r156;
    Num r672;
    Num r676;
    Num r165;
    Num r677;
    Num r678;
    Num r682;
    Num r686;
    Num r188;
    Num r191;
    Num r208;
    Num r209;
    Num r210;
    Num r213;
    Num r218;
    Num r237;
    Num r238;
    Num r239;
    Num r240;
    Num r243;
    Num r248;
    Num r249;
    Num r250;
    Num r256;
    Num r257;
    Num r258;
    Num r259;
    Num r260;
    Num r262;
    Num r264;
    Num r266;
    Num r270;
    Num r271;
    Num r272;
    Num r273;
    Num r274;
    Num r275;
    Num r306;
    Num r311;
    Num r316;
    Num r320;
    Num r334;
    Num r351;
    Num r360;
    Num r361;
    Num r379;
    Num r380;
    Num r384;
    Num r389;
    Num r394;
    Num r399;
    Num r402;
    Num r403;
    Num r404;
    Num r405;
    Num r406;
    Num r407;
    Num r408;
    Num r409;
    Num r410;
    Num r414;
    Num r418;
    Num r422;
    Num r423;
    Num r424;
    Num r425;
    Num r429;
    Num r433;
    Num r448;
    Num r453;
    Num r455;
    Num r456;
    Num r457;
    Num r458;
    Num r459;
    Num r460;
    Num r461;
    Num r462;
    Num r463;
    Num r464;
    Num r467;
    Num r468;
    Num r474;
    Num r475;
    Num r476;
    Num r477;
    Num r480;
    Num r483;
    Num r484;
    Num r487;
    Num r488;
    Num r489;
    Num r492;
    Num r495;
    Num r498;
    Num r500;
    Num r501;
    Num r502;
    Num r503;
    Num r510;
    if (i32(self + 0x10C) != 0) {
        i32(self + 0x24) = 0;
        f32(self + 0x28) = 1.0f;
        i32(self + 0x2C) = 0;
        i32(self + 0x30) = 0;
        i32(self + 0x38) = 0;
        i32(self + 0x34) = 0;
    }
    u64(self + 0x54) = u64(self + 0x88);
    u64(self + 0x5C) = u64(self + 0x90);
    u64(self + 0x64) = u64(self + 0x98);
    u64(self + 0x6C) = u64(self + 0xA0);
    u64(self + 0x74) = u64(self + 0xA8);
    u64(self + 0x7C) = u64(self + 0xB0);
    v28 = i32(self + 0x114);
    v32 = i32(v28 + 0x1BA0) != 0 ? v28 + 0x4A4 : v28 + 0x498;
    if (frame.sp != v32) {
        f32(frame.sp) = f32(v32) * f32(self + 0x54) + f32(v32 + 4) * f32(self + 0x60) + f32(v32 + 8) * f32(self + 0x6C);
        f32(frame.sp + 4) = f32(v32) * f32(self + 0x58) + f32(v32 + 4) * f32(self + 0x64) + f32(v32 + 8) * f32(self + 0x70);
        f32(frame.sp + 8) = f32(v32) * f32(self + 0x5C) + f32(v32 + 4) * f32(self + 0x68) + f32(v32 + 8) * f32(self + 0x74);
    } else {
        r36 = f32(frame.sp);
        r37 = f32(frame.sp + 4);
        r38 = f32(frame.sp + 8);
        r43 = f32(self + 0x5C);
        r44 = f32(self + 0x68);
        r45 = f32(self + 0x74);
        r46 = f32(self + 0x60);
        r50 = f32(self + 0x6C);
        r51 = f32(self + 0x54);
        f32(frame.sp + 4) = r36 * f32(self + 0x58) + r37 * f32(self + 0x64) + r38 * f32(self + 0x70);
        f32(frame.sp) = r36 * r51 + r37 * r46 + r38 * r50;
        f32(frame.sp + 8) = r36 * r43 + r37 * r44 + r38 * r45;
    }
    r82 = f32(self + 0x78);
    i32(frame.sp + 0xB0) = 0;
    v87 = i32(0x3CEBE8);
    f32(self + 0x78) = r82 + f32(frame.sp);
    f32(self + 0x7C) = f32(self + 0x7C) + f32(frame.sp + 4);
    f32(self + 0x80) = f32(self + 0x80) + f32(frame.sp + 8);
    if (v87 == 0) {
        f32(0x485640) = call_f(f_0039BB28, 0x1C4534, Num(0.52359885f));
        i32(0x3CEBE8) = 1;
        v28 = i32(self + 0x114);
    }
    if (call(f_00211E58, 0x1C4560, v28 + 0x94, frame.sp + 0x10, frame.sp, frame.sp + 0xB0, Num(f32(self + 0xAC)), Num(f32(self + 0xB4))) != 0) {
        r117 = f32(self + 0x94);
        r119 = f32(frame.sp + 4);
        r120 = f32(frame.sp + 8);
        r121 = f32(frame.sp);
        r122 = f32(0x485640);
        r132 = max((r121 * r117 + r119 * f32(self + 0x98) + r120 * f32(self + 0x9C) - r122) / (1.0f - r122), 0.0f);
        r133 = 1.0f - r132;
        r135 = r119 * r132;
        r137 = r120 * r132;
        f32(frame.sp + 4) = r135;
        f32(frame.sp + 8) = r137;
        f32(frame.sp) = r121 * r132 + r117 * r133;
        f32(frame.sp + 4) = r135 + f32(self + 0x98) * r133;
        f32(frame.sp + 8) = r137 + f32(self + 0x9C) * r133;
        v114 = i32(self + 0x10C);
    } else {
        v113 = i32(self + 0x9C);
        u64(frame.sp) = u64(self + 0x94);
        i32(frame.sp + 8) = v113;
        v114 = i32(self + 0x10C);
    }
    r147 = 0.95f;
    r148 = f32(self + 0x24);
    if (v114 != 0) r147 = 0.0f;
    r156 = 1.0f - r147;
    f32(self + 0x24) = r148 * r147;
    f32(self + 0x28) = f32(self + 0x28) * r147;
    f32(self + 0x2C) = f32(self + 0x2C) * r147;
    r165 = f32(frame.sp + 4);
    f32(self + 0x24) = f32(self + 0x24) + f32(frame.sp) * r156;
    f32(self + 0x28) = f32(self + 0x28) + r165 * r156;
    f32(self + 0x2C) = f32(self + 0x2C) + f32(frame.sp + 8) * r156;
    f32(self + 0x60) = f32(self + 0x24) * 0.5f;
    f32(self + 0x64) = f32(self + 0x28) * 0.5f;
    f32(self + 0x68) = f32(self + 0x2C) * 0.5f;
    f32(self + 0x60) = f32(self + 0x60) + f32(self + 0x94) * 0.5f;
    r188 = f32(self + 0x64) + f32(self + 0x98) * 0.5f;
    f32(self + 0x64) = r188;
    r191 = f32(self + 0x68) + f32(self + 0x9C) * 0.5f;
    f32(self + 0x68) = r191;
    if (self + 0x54 != self + 0x60 && self + 0x54 != self + 0x6C) {
        f32(self + 0x54) = r188 * f32(self + 0x74) - r191 * f32(self + 0x70);
        f32(self + 0x58) = f32(self + 0x68) * f32(self + 0x6C) - f32(self + 0x60) * f32(self + 0x74);
        f32(self + 0x5C) = f32(self + 0x60) * f32(self + 0x70) - f32(self + 0x64) * f32(self + 0x6C);
    } else {
        r208 = f32(self + 0x74);
        r209 = f32(self + 0x70);
        r210 = f32(self + 0x6C);
        r213 = f32(self + 0x60);
        f32(self + 0x54) = r188 * r208 - r191 * r209;
        f32(self + 0x5C) = r213 * r209 - r188 * r210;
        f32(self + 0x58) = r191 * r210 - r213 * r208;
    }
    if (self + 0x6C == self + 0x54) {
        r218 = f32(self + 0x64);
    } else {
        if (self + 0x6C != self + 0x60) {
            f32(self + 0x6C) = f32(self + 0x58) * f32(self + 0x68) - f32(self + 0x5C) * f32(self + 0x64);
            f32(self + 0x70) = f32(self + 0x5C) * f32(self + 0x60) - f32(self + 0x54) * f32(self + 0x68);
            f32(self + 0x74) = f32(self + 0x54) * f32(self + 0x64) - f32(self + 0x58) * f32(self + 0x60);
            goto L1C4840;
        }
        r218 = f32(self + 0x64);
    }
    r237 = f32(self + 0x58);
    r238 = f32(self + 0x68);
    r239 = f32(self + 0x5C);
    r240 = f32(self + 0x60);
    r243 = f32(self + 0x54);
    f32(self + 0x6C) = r237 * r238 - r239 * r218;
    f32(self + 0x74) = r243 * r218 - r237 * r240;
    f32(self + 0x70) = r239 * r240 - r243 * r238;
L1C4840:
    r248 = f32(self + 0x54);
    r249 = f32(self + 0x5C);
    r250 = f32(self + 0x58);
    f32(frame.sp + 0x28) = r249;
    f32(frame.sp + 0x20) = r248;
    f32(frame.sp + 0x24) = r250;
    r256 = f32(self + 0x6C);
    r257 = rsqrt(1.0f, r248 * r248 + r250 * r250 + r249 * r249);
    r258 = f32(self + 0x70);
    r259 = r249 * r257;
    r260 = f32(self + 0x74);
    r262 = r256 * r250 - r258 * r248;
    r264 = r260 * r248 - r256 * r249;
    r266 = r258 * r249 - r260 * r250;
    r270 = r248 * r257;
    r271 = rsqrt(1.0f, r266 * r266 + r264 * r264 + r262 * r262);
    r272 = r250 * r257;
    r273 = r262 * r271;
    f32(frame.sp + 0x28) = r259;
    r274 = r266 * r271;
    f32(self + 0x54) = r270;
    r275 = r264 * r271;
    f32(frame.sp + 0x48) = r270 * r275 - r272 * r274;
    f32(frame.sp + 0x30) = r274;
    f32(frame.sp + 0x40) = r272 * r273 - r259 * r275;
    f32(frame.sp + 0x44) = r259 * r274 - r270 * r273;
    f32(frame.sp + 0x34) = r275;
    f32(frame.sp + 0x38) = r273;
    f32(frame.sp + 0x20) = r270;
    f32(frame.sp + 0x24) = r272;
    f32(self + 0x58) = r272;
    f32(self + 0x5C) = f32(frame.sp + 0x28);
    f32(self + 0x60) = f32(frame.sp + 0x30);
    f32(self + 0x64) = f32(frame.sp + 0x34);
    f32(self + 0x68) = f32(frame.sp + 0x38);
    f32(self + 0x6C) = f32(frame.sp + 0x40);
    f32(self + 0x70) = f32(frame.sp + 0x44);
    f32(self + 0x74) = f32(frame.sp + 0x48);
    if (v114 == 0) {
        f32(self + 0x30) = f32(self + 0x30) * 0.96f;
        f32(self + 0x34) = f32(self + 0x34) * 0.96f;
        f32(self + 0x38) = f32(self + 0x38) * 0.96f;
        r306 = call_f(f_0018AA10, 0x1C4988);
        r311 = call_f(f_0018AA00, 0x1C4994);
        r316 = call_f(f_0018A9F0, 0x1C49A0);
        r320 = f32(self + 0x30);
        f32(frame.sp + 0x28) = r316;
        f32(frame.sp + 0x20) = r306;
        f32(frame.sp + 0x24) = r311;
        f32(self + 0x30) = r320 + r306 * 0.04000002f;
        f32(self + 0x34) = f32(self + 0x34) + r311 * 0.04000002f;
        f32(self + 0x38) = f32(self + 0x38) + f32(frame.sp + 0x28) * 0.04000002f;
        r334 = call_f(f_0018A9F0, 0x1C49F4) * -0.024999999f;
        f32(self + 0x78) = f32(self + 0x78) + f32(self + 0xA0) * r334;
        f32(self + 0x7C) = f32(self + 0x7C) + f32(self + 0xA4) * r334;
        f32(self + 0x80) = f32(self + 0x80) + f32(self + 0xA8) * r334;
        r351 = call_f(f_0018AA00, 0x1C4A40);
        r360 = (r351 - f32(self + 0x34) * 0.9f) * -0.024999999f;
        r361 = r360 + r360;
        f32(self + 0x78) = f32(self + 0x78) + f32(self + 0x94) * r361;
        f32(self + 0x7C) = f32(self + 0x7C) + f32(self + 0x98) * r361;
        f32(self + 0x80) = f32(self + 0x80) + f32(self + 0x9C) * r361;
    }
    call(f_001C3F68, 0x1C4AA4, self);
    r379 = f32(i32(self + 0x114) + 0x494);
    i32(frame.sp + 0x24) = 0;
    f32(frame.sp + 0x20) = r379;
    r380 = f32(frame.sp + 0x24);
    i32(frame.sp + 0x28) = 0;
    r384 = call_f(f_0039BB28, 0x1C4ACC, r380);
    r389 = call_f(f_0039BD68, 0x1C4AD8, r380);
    f32(frame.sp + 0x50) = r384;
    f32(frame.sp + 0x54) = r380;
    f32(frame.sp + 0x5C) = r380;
    f32(frame.sp + 0x58) = -r389;
    f32(frame.sp + 0x60) = 1.0f;
    f32(frame.sp + 0x70) = r384;
    f32(frame.sp + 0x68) = r389;
    f32(frame.sp + 0x64) = r380;
    f32(frame.sp + 0x6C) = r380;
    r394 = call_f(f_0039BB28, 0x1C4B08, r379);
    r399 = call_f(f_0039BD68, 0x1C4B14, r379);
    f32(frame.sp + 0xA0) = r394;
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x84) = r380;
    f32(frame.sp + 0x88) = r380;
    f32(frame.sp + 0x9C) = -r399;
    f32(frame.sp + 0x8C) = r380;
    f32(frame.sp + 0x90) = r394;
    f32(frame.sp + 0x94) = r399;
    f32(frame.sp + 0x98) = r380;
    r402 = f32(frame.sp + 0x50);
    r403 = f32(frame.sp + 0x88);
    r404 = f32(frame.sp + 0x90);
    r405 = f32(frame.sp + 0x94);
    r406 = f32(frame.sp + 0x84);
    r407 = f32(frame.sp + 0x8C);
    r408 = f32(frame.sp + 0x5C);
    r409 = f32(frame.sp + 0x68);
    r410 = f32(frame.sp + 0x98);
    r414 = f32(frame.sp + 0x9C);
    r418 = f32(frame.sp + 0xA0);
    r422 = f32(frame.sp + 0x60);
    r423 = f32(frame.sp + 0x6C);
    r424 = f32(frame.sp + 0x54);
    r425 = f32(frame.sp + 0x58);
    r429 = f32(frame.sp + 0x64);
    r433 = f32(frame.sp + 0x70);
    f32(frame.sp + 0x50) = r402 * 1.0f + r408 * r406 + r409 * r403;
    f32(frame.sp + 0x5C) = r402 * r407 + r408 * r404 + r409 * r405;
    f32(frame.sp + 0x68) = r402 * r410 + r408 * r414 + r409 * r418;
    f32(frame.sp + 0x54) = r424 * 1.0f + r422 * r406 + r423 * r403;
    f32(frame.sp + 0x60) = r424 * r407 + r422 * r404 + r423 * r405;
    f32(frame.sp + 0x6C) = r424 * r410 + r422 * r414 + r423 * r418;
    f32(frame.sp + 0x58) = r425 * 1.0f + r429 * r406 + r433 * r403;
    f32(frame.sp + 0x64) = r425 * r407 + r429 * r404 + r433 * r405;
    f32(frame.sp + 0x70) = r425 * r410 + r429 * r414 + r433 * r418;
    r448 = call_f(f_0039BB28, 0x1C4C18, r380);
    r453 = call_f(f_0039BD68, 0x1C4C24, r380);
    f32(frame.sp + 0x80) = r448;
    f32(frame.sp + 0x90) = r448;
    f32(frame.sp + 0x84) = r453;
    f32(frame.sp + 0x88) = r380;
    f32(frame.sp + 0x8C) = -r453;
    f32(frame.sp + 0x94) = r380;
    f32(frame.sp + 0x98) = r380;
    f32(frame.sp + 0x9C) = r380;
    f32(frame.sp + 0xA0) = 1.0f;
    r455 = f32(frame.sp + 0x84);
    r456 = f32(frame.sp + 0x88);
    r457 = f32(frame.sp + 0x90);
    r458 = f32(frame.sp + 0x94);
    r459 = f32(frame.sp + 0x50);
    r460 = f32(frame.sp + 0x8C);
    r461 = f32(frame.sp + 0x80);
    r462 = f32(frame.sp + 0x5C);
    r463 = f32(frame.sp + 0x68);
    r464 = f32(frame.sp + 0x9C);
    r467 = r459 * r460 + r462 * r457 + r463 * r458;
    r468 = f32(frame.sp + 0x98);
    r474 = r459 * r468 + r462 * r464 + r463 * 1.0f;
    r475 = f32(frame.sp + 0x60);
    r476 = f32(frame.sp + 0x6C);
    r477 = f32(frame.sp + 0x54);
    r480 = r477 * r468 + r475 * r464 + r476 * 1.0f;
    r483 = r477 * r461 + r475 * r455 + r476 * r456;
    r484 = f32(frame.sp + 0x58);
    r487 = r477 * r460 + r475 * r457 + r476 * r458;
    r488 = f32(frame.sp + 0x64);
    r489 = f32(frame.sp + 0x70);
    r492 = r484 * r461 + r488 * r455 + r489 * r456;
    f32(frame.sp + 0x50) = r459 * r461 + r462 * r455 + r463 * r456;
    r495 = r484 * r460 + r488 * r457 + r489 * r458;
    f32(frame.sp + 0x68) = r474;
    f32(frame.sp + 0x5C) = r467;
    r498 = r484 * r468 + r488 * r464 + r489 * 1.0f;
    f32(frame.sp + 0x54) = r483;
    f32(frame.sp + 0x60) = r487;
    f32(frame.sp + 0x6C) = r480;
    f32(frame.sp + 0x58) = r492;
    f32(frame.sp + 0x64) = r495;
    f32(frame.sp + 0x70) = r498;
    r500 = f32(frame.sp + 0x50);
    r501 = f32(self + 0x60);
    r502 = f32(self + 0x6C);
    r503 = f32(self + 0x54);
    r510 = f32(self + 0x58);
    r514 = f32(self + 0x64);
    r515 = f32(self + 0x70);
    r516 = f32(self + 0x5C);
    r520 = f32(self + 0x68);
    r524 = f32(self + 0x74);
    v537 = i32(i32(self + 0x114) + 0x1BA0);
    f32(self + 0x74) = r516 * r474 + r520 * r480 + r524 * r498;
    f32(self + 0x54) = r503 * r500 + r501 * r483 + r502 * r492;
    f32(self + 0x60) = r503 * r467 + r501 * r487 + r502 * r495;
    f32(self + 0x6C) = r503 * r474 + r501 * r480 + r502 * r498;
    f32(self + 0x58) = r510 * r500 + r514 * r483 + r515 * r492;
    f32(self + 0x64) = r510 * r467 + r514 * r487 + r515 * r495;
    f32(self + 0x70) = r510 * r474 + r514 * r480 + r515 * r498;
    f32(self + 0x5C) = r516 * r500 + r520 * r483 + r524 * r492;
    f32(self + 0x68) = r516 * r467 + r520 * r487 + r524 * r495;
    if (v537 != 0) {
        f32(frame.sp + 0x20) = r380;
        f32(frame.sp + 0x24) = 3.1415927f;
        f32(frame.sp + 0x28) = r380;
        r548 = call_f(f_0039BB28, 0x1C4E14, Num(3.1415927f));
        r553 = call_f(f_0039BD68, 0x1C4E20, Num(3.1415927f));
        f32(frame.sp + 0x30) = r548;
        f32(frame.sp + 0x34) = r380;
        f32(frame.sp + 0x3C) = r380;
        f32(frame.sp + 0x38) = -r553;
        f32(frame.sp + 0x40) = 1.0f;
        f32(frame.sp + 0x48) = r553;
        f32(frame.sp + 0x50) = r548;
        f32(frame.sp + 0x44) = r380;
        f32(frame.sp + 0x4C) = r380;
        r558 = call_f(f_0039BB28, 0x1C4E50, r380);
        r563 = call_f(f_0039BD68, 0x1C4E5C, r380);
        f32(frame.sp + 0x80) = r558;
        f32(frame.sp + 0x70) = r558;
        f32(frame.sp + 0x60) = 1.0f;
        f32(frame.sp + 0x64) = r380;
        f32(frame.sp + 0x68) = r380;
        f32(frame.sp + 0x7C) = -r563;
        f32(frame.sp + 0x6C) = r380;
        f32(frame.sp + 0x74) = r563;
        f32(frame.sp + 0x78) = r380;
        r566 = f32(frame.sp + 0x30);
        r567 = f32(frame.sp + 0x68);
        r568 = f32(frame.sp + 0x70);
        r569 = f32(frame.sp + 0x74);
        r570 = f32(frame.sp + 0x64);
        r571 = f32(frame.sp + 0x6C);
        r572 = f32(frame.sp + 0x3C);
        r573 = f32(frame.sp + 0x48);
        r574 = f32(frame.sp + 0x78);
        r578 = f32(frame.sp + 0x7C);
        r582 = f32(frame.sp + 0x80);
        r586 = f32(frame.sp + 0x40);
        r587 = f32(frame.sp + 0x4C);
        r588 = f32(frame.sp + 0x34);
        r589 = f32(frame.sp + 0x38);
        r593 = f32(frame.sp + 0x44);
        r597 = f32(frame.sp + 0x50);
        f32(frame.sp + 0x30) = r566 * 1.0f + r572 * r570 + r573 * r567;
        f32(frame.sp + 0x3C) = r566 * r571 + r572 * r568 + r573 * r569;
        f32(frame.sp + 0x48) = r566 * r574 + r572 * r578 + r573 * r582;
        f32(frame.sp + 0x34) = r588 * 1.0f + r586 * r570 + r587 * r567;
        f32(frame.sp + 0x40) = r588 * r571 + r586 * r568 + r587 * r569;
        f32(frame.sp + 0x4C) = r588 * r574 + r586 * r578 + r587 * r582;
        f32(frame.sp + 0x38) = r589 * 1.0f + r593 * r570 + r597 * r567;
        f32(frame.sp + 0x44) = r589 * r571 + r593 * r568 + r597 * r569;
        f32(frame.sp + 0x50) = r589 * r574 + r593 * r578 + r597 * r582;
        r612 = call_f(f_0039BB28, 0x1C4F60, r380);
        call(f_0039BD68, 0x1C4F6C, r380);
        v537 = result();
        r616 = result_f();
        f32(frame.sp + 0x60) = r612;
        f32(frame.sp + 0x70) = r612;
        f32(frame.sp + 0x7C) = r380;
        f32(frame.sp + 0x64) = r616;
        f32(frame.sp + 0x6C) = -r616;
        f32(frame.sp + 0x68) = r380;
        f32(frame.sp + 0x74) = r380;
        f32(frame.sp + 0x78) = r380;
        f32(frame.sp + 0x80) = 1.0f;
        r618 = f32(frame.sp + 0x64);
        r619 = f32(frame.sp + 0x68);
        r620 = f32(frame.sp + 0x70);
        r621 = f32(frame.sp + 0x74);
        r622 = f32(frame.sp + 0x30);
        r623 = f32(frame.sp + 0x6C);
        r624 = f32(frame.sp + 0x60);
        r625 = f32(frame.sp + 0x3C);
        r626 = f32(frame.sp + 0x48);
        r627 = f32(frame.sp + 0x7C);
        r630 = r622 * r623 + r625 * r620 + r626 * r621;
        r631 = f32(frame.sp + 0x78);
        r637 = r622 * r631 + r625 * r627 + r626 * 1.0f;
        r638 = f32(frame.sp + 0x40);
        r639 = f32(frame.sp + 0x4C);
        r640 = f32(frame.sp + 0x34);
        r643 = r640 * r631 + r638 * r627 + r639 * 1.0f;
        r646 = r640 * r624 + r638 * r618 + r639 * r619;
        r647 = f32(frame.sp + 0x38);
        r650 = r640 * r623 + r638 * r620 + r639 * r621;
        r651 = f32(frame.sp + 0x44);
        r652 = f32(frame.sp + 0x50);
        r655 = r647 * r624 + r651 * r618 + r652 * r619;
        f32(frame.sp + 0x30) = r622 * r624 + r625 * r618 + r626 * r619;
        r658 = r647 * r623 + r651 * r620 + r652 * r621;
        f32(frame.sp + 0x48) = r637;
        f32(frame.sp + 0x3C) = r630;
        r661 = r647 * r631 + r651 * r627 + r652 * 1.0f;
        f32(frame.sp + 0x34) = r646;
        f32(frame.sp + 0x40) = r650;
        f32(frame.sp + 0x4C) = r643;
        f32(frame.sp + 0x38) = r655;
        f32(frame.sp + 0x44) = r658;
        f32(frame.sp + 0x50) = r661;
        r662 = f32(frame.sp + 0x30);
        r663 = f32(self + 0x60);
        r664 = f32(self + 0x6C);
        r665 = f32(self + 0x54);
        r672 = f32(self + 0x58);
        r676 = f32(self + 0x64);
        r677 = f32(self + 0x70);
        r678 = f32(self + 0x5C);
        r682 = f32(self + 0x68);
        r686 = f32(self + 0x74);
        f32(self + 0x74) = r678 * r637 + r682 * r643 + r686 * r661;
        f32(self + 0x54) = r665 * r662 + r663 * r646 + r664 * r655;
        f32(self + 0x60) = r665 * r630 + r663 * r650 + r664 * r658;
        f32(self + 0x6C) = r665 * r637 + r663 * r643 + r664 * r661;
        f32(self + 0x58) = r672 * r662 + r676 * r646 + r677 * r655;
        f32(self + 0x64) = r672 * r630 + r676 * r650 + r677 * r658;
        f32(self + 0x70) = r672 * r637 + r676 * r643 + r677 * r661;
        f32(self + 0x5C) = r678 * r662 + r682 * r646 + r686 * r655;
        f32(self + 0x68) = r678 * r630 + r682 * r650 + r686 * r658;
    }
    return ret(v537);
}
DECOMP_PORT(001C4318, kDiffNoResult)

static void decomp_001C5158(void) {
    const int32_t self = arg(0);
    return tail(f_001C5160, self);
}
DECOMP_PORT(001C5158, kDiffNoResult)

static void decomp_001C5160(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6;
    if (i32(i32(self + 0x114) + 0x1BA0) == 0) {
        u64(self + 0x54) = u64(self + 0x88);
        u64(self + 0x5C) = u64(self + 0x90);
        u64(self + 0x64) = u64(self + 0x98);
        u64(self + 0x6C) = u64(self + 0xA0);
        u64(self + 0x74) = u64(self + 0xA8);
        u64(self + 0x7C) = u64(self + 0xB0);
        Num r25 = f32(i32(self + 0x114) + 0x1A88);
        i32(frame.sp) = 0;
        f32(frame.sp + 4) = 0.8f;
        Num r30 = r25 - 1.397f + -0.1f;
        f32(frame.sp + 8) = r30;
        if (frame.sp + 0x10 != frame.sp) {
            Num r52 = f32(frame.sp);
            f32(frame.sp + 0x10) = r52 * f32(self + 0x54) + 0.8f * f32(self + 0x60) + r30 * f32(self + 0x6C);
            f32(frame.sp + 0x14) = r52 * f32(self + 0x58) + 0.8f * f32(self + 0x64) + r30 * f32(self + 0x70);
            f32(frame.sp + 0x18) = f32(frame.sp) * f32(self + 0x5C) + f32(frame.sp + 4) * f32(self + 0x68) + f32(frame.sp + 8) * f32(self + 0x74);
        } else {
            Num r33 = f32(self + 0x5C);
            Num r34 = f32(self + 0x68);
            Num r35 = f32(self + 0x74);
            Num r37 = f32(frame.sp);
            Num r38 = f32(self + 0x58);
            Num r42 = f32(self + 0x64);
            Num r46 = f32(self + 0x70);
            f32(frame.sp + 0x10) = r37 * f32(self + 0x54) + 0.8f * f32(self + 0x60) + r30 * f32(self + 0x6C);
            f32(frame.sp + 0x14) = r37 * r38 + 0.8f * r42 + r30 * r46;
            f32(frame.sp + 0x18) = r37 * r33 + 0.8f * r34 + r30 * r35;
        }
        f32(self + 0x78) = f32(self + 0x78) + f32(frame.sp + 0x10);
        f32(self + 0x7C) = f32(self + 0x7C) + f32(frame.sp + 0x14);
        f32(self + 0x80) = f32(self + 0x80) + f32(frame.sp + 0x18);
        v6 = call(f_001C3F68, 0x1C532C, self);
    } else {
        v6 = call(f_001C5338, 0x1C5180, self);
    }
    return ret(v6);
}
DECOMP_PORT(001C5160, kDiffNoResult)

static void decomp_001C5338(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    i32(frame.sp) = 0;
    u64(self + 0x54) = u64(self + 0x88);
    u64(self + 0x5C) = u64(self + 0x90);
    u64(self + 0x64) = u64(self + 0x98);
    u64(self + 0x6C) = u64(self + 0xA0);
    u64(self + 0x74) = u64(self + 0xA8);
    u64(self + 0x7C) = u64(self + 0xB0);
    Num r25 = f32(frame.sp);
    f32(frame.sp + 4) = 3.141593f;
    i32(frame.sp + 8) = 0;
    Num r29 = call_f(f_0039BB28, 0x1C53F4, Num(3.141593f));
    Num r36 = call_f(f_0039BD68, 0x1C5408, Num(3.141593f));
    f32(frame.sp + 0x10) = r29;
    f32(frame.sp + 0x14) = r25;
    f32(frame.sp + 0x1C) = r25;
    f32(frame.sp + 0x18) = -r36;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp + 0x30) = r29;
    f32(frame.sp + 0x24) = r25;
    f32(frame.sp + 0x2C) = r25;
    f32(frame.sp + 0x28) = r36;
    Num r41 = call_f(f_0039BB28, 0x1C5438, r25);
    Num r46 = call_f(f_0039BD68, 0x1C5444, r25);
    f32(frame.sp + 0x60) = r41;
    f32(frame.sp + 0x40) = 1.0f;
    f32(frame.sp + 0x44) = r25;
    f32(frame.sp + 0x48) = r25;
    f32(frame.sp + 0x4C) = r25;
    f32(frame.sp + 0x50) = r41;
    f32(frame.sp + 0x58) = r25;
    f32(frame.sp + 0x5C) = -r46;
    f32(frame.sp + 0x54) = r46;
    Num r49 = f32(frame.sp + 0x10);
    Num r50 = f32(frame.sp + 0x48);
    Num r51 = f32(frame.sp + 0x50);
    Num r52 = f32(frame.sp + 0x54);
    Num r53 = f32(frame.sp + 0x44);
    Num r54 = f32(frame.sp + 0x4C);
    Num r55 = f32(frame.sp + 0x1C);
    Num r56 = f32(frame.sp + 0x28);
    Num r57 = f32(frame.sp + 0x58);
    Num r61 = f32(frame.sp + 0x5C);
    Num r65 = f32(frame.sp + 0x60);
    Num r69 = f32(frame.sp + 0x20);
    Num r70 = f32(frame.sp + 0x2C);
    Num r71 = f32(frame.sp + 0x14);
    Num r72 = f32(frame.sp + 0x18);
    Num r76 = f32(frame.sp + 0x24);
    Num r80 = f32(frame.sp + 0x30);
    f32(frame.sp + 0x10) = r49 * 1.0f + r55 * r53 + r56 * r50;
    f32(frame.sp + 0x1C) = r49 * r54 + r55 * r51 + r56 * r52;
    f32(frame.sp + 0x28) = r49 * r57 + r55 * r61 + r56 * r65;
    f32(frame.sp + 0x14) = r71 * 1.0f + r69 * r53 + r70 * r50;
    f32(frame.sp + 0x20) = r71 * r54 + r69 * r51 + r70 * r52;
    f32(frame.sp + 0x2C) = r71 * r57 + r69 * r61 + r70 * r65;
    f32(frame.sp + 0x18) = r72 * 1.0f + r76 * r53 + r80 * r50;
    f32(frame.sp + 0x24) = r72 * r54 + r76 * r51 + r80 * r52;
    f32(frame.sp + 0x30) = r72 * r57 + r76 * r61 + r80 * r65;
    Num r95 = call_f(f_0039BB28, 0x1C5548, r25);
    Num r100 = call_f(f_0039BD68, 0x1C5554, r25);
    f32(frame.sp + 0x40) = r95;
    f32(frame.sp + 0x50) = r95;
    f32(frame.sp + 0x48) = r25;
    f32(frame.sp + 0x54) = r25;
    f32(frame.sp + 0x58) = r25;
    f32(frame.sp + 0x5C) = r25;
    f32(frame.sp + 0x44) = r100;
    f32(frame.sp + 0x4C) = -r100;
    f32(frame.sp + 0x60) = 1.0f;
    Num r104 = f32(frame.sp + 0x44);
    Num r105 = f32(frame.sp + 0x48);
    Num r106 = f32(frame.sp + 0x50);
    Num r107 = f32(frame.sp + 0x54);
    Num r108 = f32(frame.sp + 0x10);
    Num r109 = f32(frame.sp + 0x4C);
    Num r110 = f32(frame.sp + 0x40);
    Num r111 = f32(frame.sp + 0x1C);
    Num r112 = f32(frame.sp + 0x28);
    Num r113 = f32(frame.sp + 0x5C);
    Num r116 = r108 * r109 + r111 * r106 + r112 * r107;
    Num r117 = f32(frame.sp + 0x58);
    Num r123 = r108 * r117 + r111 * r113 + r112 * 1.0f;
    Num r124 = f32(frame.sp + 0x20);
    Num r125 = f32(frame.sp + 0x2C);
    Num r126 = f32(frame.sp + 0x14);
    Num r129 = r126 * r117 + r124 * r113 + r125 * 1.0f;
    Num r132 = r126 * r110 + r124 * r104 + r125 * r105;
    Num r133 = f32(frame.sp + 0x18);
    Num r136 = r126 * r109 + r124 * r106 + r125 * r107;
    Num r137 = f32(frame.sp + 0x24);
    Num r138 = f32(frame.sp + 0x30);
    Num r141 = r133 * r110 + r137 * r104 + r138 * r105;
    f32(frame.sp + 0x10) = r108 * r110 + r111 * r104 + r112 * r105;
    Num r144 = r133 * r109 + r137 * r106 + r138 * r107;
    f32(frame.sp + 0x1C) = r116;
    f32(frame.sp + 0x28) = r123;
    Num r147 = r133 * r117 + r137 * r113 + r138 * 1.0f;
    f32(frame.sp + 0x14) = r132;
    f32(frame.sp + 0x20) = r136;
    f32(frame.sp + 0x2C) = r129;
    f32(frame.sp + 0x18) = r141;
    f32(frame.sp + 0x24) = r144;
    f32(frame.sp + 0x30) = r147;
    Num r148 = f32(self + 0x54);
    Num r149 = f32(frame.sp + 0x10);
    Num r150 = f32(self + 0x60);
    Num r151 = f32(self + 0x6C);
    Num r158 = f32(self + 0x64);
    Num r162 = f32(self + 0x70);
    Num r163 = f32(self + 0x58);
    Num r164 = f32(self + 0x68);
    Num r168 = f32(self + 0x74);
    Num r172 = f32(self + 0x5C);
    f32(self + 0x54) = r148 * r149 + r150 * r132 + r151 * r141;
    f32(self + 0x60) = r148 * r116 + r150 * r136 + r151 * r144;
    f32(self + 0x6C) = r148 * r123 + r150 * r129 + r151 * r147;
    f32(self + 0x58) = r163 * r149 + r158 * r132 + r162 * r141;
    f32(self + 0x64) = r163 * r116 + r158 * r136 + r162 * r144;
    f32(self + 0x70) = r163 * r123 + r158 * r129 + r162 * r147;
    f32(self + 0x5C) = r172 * r149 + r164 * r132 + r168 * r141;
    f32(self + 0x68) = r172 * r116 + r164 * r136 + r168 * r144;
    f32(self + 0x74) = r172 * r123 + r164 * r129 + r168 * r147;
    f32(frame.sp + 0x10) = r25;
    f32(frame.sp + 0x14) = 0.8f;
    f32(frame.sp + 0x18) = r25;
    Num r188 = f32(frame.sp + 0x14);
    Num r191 = f32(frame.sp + 0x10);
    f32(frame.sp + 0x20) = r191 * f32(self + 0x54) + r188 * f32(self + 0x60) + r25 * f32(self + 0x6C);
    f32(frame.sp + 0x24) = r191 * f32(self + 0x58) + r188 * f32(self + 0x64) + r25 * f32(self + 0x70);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x10) * f32(self + 0x5C) + f32(frame.sp + 0x14) * f32(self + 0x68) + f32(frame.sp + 0x18) * f32(self + 0x74);
    Num r213 = f32(frame.sp + 0x24);
    f32(self + 0x78) = f32(self + 0x78) + f32(frame.sp + 0x20);
    f32(self + 0x7C) = f32(self + 0x7C) + r213;
    f32(self + 0x80) = f32(self + 0x80) + f32(frame.sp + 0x28);
    return ret(self + 0x78);
}
DECOMP_PORT(001C5338, kDiffNoResult)

static void decomp_001C57F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001C5800, self, i32(b), b);
}
DECOMP_PORT(001C57F0, kDiffNoResult)

static void decomp_001C5800(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r257;
    Num r258;
    Num r259;
    Num r260;
    Num r261;
    Num r262;
    Num r275;
    int32_t v23;
    int32_t v27;
    int32_t v283;
    Num r284;
    int32_t v31;
    Num r290;
    Num r291;
    Num r36;
    Num r37;
    Num r301;
    Num r302;
    Num r303;
    Num r49;
    Num r305;
    int32_t v54;
    Num r321;
    int32_t v72;
    Num r330;
    int32_t v75;
    int32_t v340;
    Num r344;
    int32_t v356;
    int32_t v102;
    int32_t v358;
    Num r361;
    Num r108;
    Num r110;
    int32_t v368;
    int32_t v118;
    Num r120;
    Num r123;
    Num r124;
    Num r126;
    int32_t v127;
    Num r151;
    Num r152;
    Num r153;
    Num r154;
    Num r155;
    Num r157;
    Num r159;
    Num r164;
    Num r165;
    Num r167;
    Num r172;
    Num r174;
    Num r175;
    Num r177;
    Num r179;
    Num r180;
    Num r181;
    Num r206;
    Num r211;
    Num r212;
    Num r213;
    Num r222;
    Num r226;
    Num r229;
    int32_t v231;
    Num r232;
    Num r242;
    Num r243;
    Num r244;
    Num r252;
    if (call(f_00211378, 0x1C5834) < 5) {
        v23 = self;
        if (i32(0x3CE9BC) == 0) goto L1C5858;
    }
    v23 = self;
    if (self == 4) {
        v31 = i32(c + 0x114);
        r36 = f32(v31 + 0x48C);
        r37 = f32(v31 + 0x488);
        if (call(f_00211378, 0x1C58A4) >= 3) {
            r49 = f32(0x4856CC);
        } else {
            r49 = f32(0x4856D0);
        }
        f32(c + 0x84) = r49;
        v54 = i32(c + 0xB4);
        u64(frame.sp) = u64(c + 0xAC);
        i32(frame.sp + 8) = v54;
        f32(frame.sp + 4) = f32(frame.sp + 4) + 1.5f;
        if (b != self && b < 0xA) {
            call(f_00331E48, 0x1C5914, 0x3FE950 /* "physcam: %d != %d (tv = %d)" */, b, self, 9);
            u64(c + 0xB8) = u64(c + 0x88);
            u64(c + 0xC0) = u64(c + 0x90);
            u64(c + 0xC8) = u64(c + 0x98);
            u64(c + 0xD0) = u64(c + 0xA0);
            u64(c + 0xD8) = u64(c + 0xA8);
            u64(c + 0xE0) = u64(c + 0xB0);
            v72 = c + 0xA0;
            v75 = c + 0xDC;
            f32(c + 0xDC) = f32(c + 0xDC) + f32(c + 0xA0) * -10.0f;
            f32(v75 + 4) = f32(v75 + 4) + f32(v72 + 4) * -10.0f;
            f32(v75 + 8) = f32(v75 + 8) + f32(v72 + 8) * -10.0f;
        } else {
            v75 = c + 0xDC;
            v72 = c + 0xA0;
        }
        v102 = i32(c + 0x114);
        r108 = 1.0f;
        r110 = f32(c + 0xE8);
        if (i32(v102 + 0x1B9C) < 0) r108 = -1.0f;
        if (i32(v102 + 0x1BA0) != 0) r108 = -r108;
        v118 = 1;
        r120 = r110 + (r108 - r110) * 0.1f;
        f32(c + 0xE8) = r120;
        if (!(r120 < 0.0f)) v118 = 0;
        r123 = f32(c + 0xD0);
        r124 = f32(c + 0xD4);
        r126 = f32(c + 0xD8);
        v127 = 1;
        if (!(r123 * f32(c + 0x100) + r124 * f32(c + 0x104) + r126 * f32(c + 0x108) < 0.0f)) v127 = 0;
        if (r123 * f32(c + 0xA0) + r124 * f32(v72 + 4) + r126 * f32(v72 + 8) < 0.0f) v127 ^= 1;
        if (v127 != 0) {
            r151 = f32(c + 0xDC);
            r152 = f32(frame.sp);
            r153 = f32(frame.sp + 4);
            r154 = r152 - r151;
            r155 = f32(frame.sp + 8);
            f32(frame.sp + 0x10) = r154;
            r157 = r153 - f32(v75 + 4);
            f32(frame.sp + 0x14) = r157;
            r159 = r155 - f32(v75 + 8);
            f32(frame.sp + 0x18) = r159;
            r164 = r154 * r123 + r157 * f32(c + 0xD4) + r159 * f32(c + 0xD8);
            r165 = r164 + r164;
            r167 = r151 + r123 * r165;
            f32(frame.sp + 0x20) = r167;
            r172 = f32(v75 + 4) + f32(c + 0xD4) * r165;
            f32(frame.sp + 0x24) = r172;
            r174 = f32(c + 0xD8);
            r175 = f32(v75 + 8);
            f32(frame.sp + 0x10) = r167 - r152;
            f32(frame.sp + 0x14) = r172 - r153;
            r177 = r175 + r174 * r165;
            f32(frame.sp + 0x28) = r177;
            f32(frame.sp + 0x18) = r177 - r155;
        } else {
            f32(frame.sp + 0x10) = f32(frame.sp) - f32(c + 0xDC);
            f32(frame.sp + 0x14) = f32(frame.sp + 4) - f32(v75 + 4);
            f32(frame.sp + 0x18) = f32(frame.sp + 8) - f32(v75 + 8);
        }
        r179 = f32(frame.sp + 0x10);
        r180 = f32(frame.sp + 0x14);
        r181 = f32(frame.sp + 0x18);
        r206 = 1.0f / max(0.1f, sqrt(r179 * r179 + r180 * r180 + r181 * r181));
        f32(c + 0xD0) = r179 * r206;
        f32(c + 0xD4) = r180 * r206;
        f32(c + 0xD8) = f32(frame.sp + 0x18) * r206;
        r211 = f32(c + 0x104);
        r212 = f32(c + 0x108);
        r213 = f32(c + 0x100);
        r222 = max(0.0f, min((sqrt(r213 * r213 + r211 * r211 + r212 * r212) - 1.3333334f) * 0.0375f, 1.0f));
        r226 = r222 * r222 * -0.5f + r222 * 1.5f;
        r229 = r226 + (f32(c + 0xEC) - r226) * 0.9f;
        f32(c + 0xEC) = r229;
        v231 = i32(c + 0xA8);
        u64(frame.sp + 0x20) = u64(c + 0xA0);
        i32(frame.sp + 0x28) = v231;
        r232 = f32(frame.sp + 0x20);
        if (v118 != 0) {
            f32(frame.sp + 0x20) = -r232;
            f32(frame.sp + 0x24) = -f32(frame.sp + 0x24);
            f32(frame.sp + 0x28) = -f32(frame.sp + 0x28);
        }
        r242 = f32(frame.sp + 0x20);
        r243 = f32(frame.sp + 0x28);
        r244 = f32(frame.sp + 0x24) * 0.2f;
        r252 = f32(c + 0xD0);
        r257 = 1.0f / max(sqrt(r242 * r242 + r244 * r244 + r243 * r243), 0.05f);
        r258 = r243 * r257;
        r259 = r242 * r257;
        r260 = r244 * r257;
        f32(frame.sp + 0x28) = r258;
        f32(frame.sp + 0x20) = r259;
        f32(frame.sp + 0x24) = r260;
        r261 = f32(c + 0xD4);
        r262 = f32(c + 0xD8);
        if (!(-0.95f < r259 * r252 + r260 * r261 + r258 * r262)) {
            r284 = -r252;
            f32(frame.sp + 0x30) = r262;
            f32(frame.sp + 0x34) = r261;
            r290 = -1.0f;
            f32(frame.sp + 0x38) = r284;
            if (0.0f < r262 * r259 + r261 * r260 + r284 * r258) r290 = 1.0f;
            r291 = r290 * 0.1f;
            f32(c + 0xD0) = r252 + r262 * r291;
            f32(c + 0xD4) = f32(c + 0xD4) + r261 * r291;
            f32(c + 0xD8) = f32(c + 0xD8) + f32(frame.sp + 0x38) * r291;
        } else {
            r275 = r229 + (1.0f - r229) * 0.7f;
            f32(frame.sp + 0x38) = r258 + (r262 - r258) * r275;
            f32(frame.sp + 0x30) = r259 + (r252 - r259) * r275;
            f32(frame.sp + 0x34) = r260 + (r261 - r260) * r275;
            v283 = i32(frame.sp + 0x38);
            u64(c + 0xD0) = u64(frame.sp + 0x30);
            i32(c + 0xD8) = v283;
            v102 = i32(c + 0x114);
        }
        r301 = f32(c + 0xD8);
        r302 = -(r37 + 7.0f);
        r303 = f32(c + 0xD4);
        r305 = f32(c + 0xD0);
        r321 = 1.0f / max(sqrt(r305 * r305 + r303 * r303 + r301 * r301), 0.05f);
        f32(c + 0xD0) = r305 * r321;
        f32(c + 0xD4) = f32(c + 0xD4) * r321;
        f32(c + 0xD8) = f32(c + 0xD8) * r321;
        r330 = f32(frame.sp + 4);
        f32(c + 0xDC) = f32(frame.sp) + f32(c + 0xD0) * -13.0f;
        f32(v75 + 4) = r330 + f32(c + 0xD4) * -13.0f;
        f32(v75 + 8) = f32(frame.sp + 8) + f32(c + 0xD8) * -13.0f;
        v340 = i32(c + 0xD8);
        u64(frame.sp + 0x10) = u64(c + 0xD0);
        i32(frame.sp + 0x18) = v340;
        r344 = f32(frame.sp + 0x14);
        f32(c + 0x78) = f32(c + 0xAC) + f32(frame.sp + 0x10) * r302;
        f32(c + 0x7C) = f32(c + 0xB0) + r344 * r302;
        f32(c + 0x80) = f32(c + 0xB4) + f32(frame.sp + 0x18) * r302;
        f32(c + 0x7C) = f32(c + 0x7C) + (r36 + 2.7f);
        v356 = i32(c + 0x80);
        u64(frame.sp + 0x20) = u64(c + 0x78);
        i32(frame.sp + 0x28) = v356;
        v358 = call(f_00212060, 0x1C5F54, v102 + 0x94, frame.sp + 0x20);
        r361 = f32(frame.sp + 0x24);
        if (v358 == 0) {
            v368 = i32(c + 0x80);
            u64(frame.sp + 0x20) = u64(c + 0x78);
            i32(frame.sp + 0x28) = v368;
        } else {
            f32(frame.sp + 0x24) = max(r361 + 0.5f, f32(c + 0x7C));
        }
        i32(frame.sp + 0x40) = 0;
        f32(frame.sp + 0x44) = 1.0f;
        i32(frame.sp + 0x48) = 0;
        v27 = call(f_001CD428, 0x1C5FB8, frame.sp + 0x20, frame.sp, c, frame.sp + 0x40);
        return ret(v27);
    }
L1C5858:
    v27 = call(f_001C5FE0, 0x1C5864, v23, b, c);
    return ret(v27);
}
DECOMP_PORT(001C5800, kDiffNoResult)

static void decomp_001C5FE0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v263;
    Num r264;
    int32_t v13;
    int32_t v23;
    Num r25;
    Num r26;
    Num r282;
    int32_t v283;
    int32_t v290;
    int32_t v36;
    Num r304;
    Num r313;
    Num r315;
    Num r320;
    Num r67;
    int32_t v337;
    Num r82;
    Num r339;
    Num r84;
    Num r87;
    Num r343;
    Num r346;
    Num r348;
    Num r360;
    Num r361;
    int32_t v115;
    Num r377;
    Num r122;
    int32_t v124;
    Num r384;
    Num r131;
    Num r399;
    Num r144;
    Num r151;
    Num r414;
    Num r416;
    int32_t v424;
    Num r174;
    int32_t v176;
    Num r177;
    Num r178;
    Num r181;
    int32_t v184;
    Num r185;
    int32_t v193;
    Num r194;
    Num r195;
    Num r196;
    Num r197;
    Num r199;
    Num r201;
    int32_t v208;
    Num r209;
    Num r210;
    Num r219;
    Num r222;
    Num r242;
    v13 = self == 7;
    v23 = i32(c + 0x114);
    r25 = f32(v23 + 0x48C);
    r26 = f32(v23 + 0x488);
    if (i32(c + 0x10C) != 0) {
        i32(c + 8) = 0;
        if (call(f_001D4A70, 0x1C604C, b) != 0) {
            i32(c + 0x14) = b;
        } else if (self == 0x15) {
            i32(c + 0x14) = b;
        } else {
            i32(c + 4) = 0;
            i32(c + 0x14) = 4;
        }
        if (i32(c + 0x14) == 0x15) {
            v36 = i32(c + 0x110);
        } else {
            if (self != 0x15) {
                i32(c + 4) = 0;
                goto L1C6094;
            }
            v36 = i32(c + 0x110);
        }
        if (v36 != 0) i32(c + 4) = 0;
L1C6094:
        if (call(f_001D4A70, 0x1C609C, b) == 0 || i32(c + 0x110) != 0) {
            u64(c + 0xB8) = u64(c + 0x88);
            u64(c + 0xC0) = u64(c + 0x90);
            u64(c + 0xC8) = u64(c + 0x98);
            u64(c + 0xD0) = u64(c + 0xA0);
            u64(c + 0xD8) = u64(c + 0xA8);
            u64(c + 0xE0) = u64(c + 0xB0);
            f32(c + 0xDC) = f32(c + 0xDC) + f32(c + 0xA0) * -40.0f;
            f32(c + 0xE0) = f32(c + 0xE0) + f32(c + 0xA4) * -40.0f;
            f32(c + 0xE4) = f32(c + 0xE4) + f32(c + 0xA8) * -40.0f;
            if (v13 != 0) {
                r67 = f32(c + 0xE0) - 10.0f;
            } else {
                r67 = f32(c + 0xE0) + 10.0f;
            }
            f32(c + 0xE0) = r67;
            i32(c + 4) = 0;
        }
    }
    r82 = max(0.0f, min(f32(c + 8) * 1.6f, 1.0f));
    r84 = -1.0f;
    if (!(r82 < -1.0f)) {
        r84 = 1.0f;
        if (!(1.0f < r82)) {
            r87 = r82 * r82;
            if (!(0.0f < r82)) {
                r84 = r87 * (r82 * -2.0f) - r82 * (r82 * 3.0f);
            } else {
                r84 = r87 * (r82 * -2.0f) + r82 * (r82 * 3.0f);
            }
        }
    }
    if (self == 0x15) {
        if (call(f_001766E8, 0x1C625C) == 0) f32(c + 4) = f32(c + 4) + 0.016683351f;
        r84 = 1.0f;
    }
    v115 = i32(c + 0xB4);
    u64(frame.sp) = u64(c + 0xAC);
    i32(frame.sp + 8) = v115;
    if (call(f_00211378, 0x1C62A8) >= 3) {
        r122 = f32(0x4856CC);
    } else {
        r122 = f32(0x4856D0);
    }
    v124 = i32(c + 0x14);
    f32(c + 0x84) = r122;
    if (v124 == 6) {
        r131 = 3.7f;
    } else if (v124 >= 7 && v124 == 7) {
        r131 = 1.0f;
    } else {
        r131 = 1.9f;
    }
    if (self == 6) {
        r144 = 3.7f - r131;
    } else if (self >= 7 && self == 7) {
        r144 = 1.0f - r131;
    } else {
        r144 = 1.9f - r131;
    }
    r151 = f32(frame.sp + 4);
    i32(frame.sp + 0x10) = 0;
    u64(c + 0x54) = u64(c + 0xB8);
    u64(c + 0x5C) = u64(c + 0xC0);
    u64(c + 0x64) = u64(c + 0xC8);
    u64(c + 0x6C) = u64(c + 0xD0);
    u64(c + 0x74) = u64(c + 0xD8);
    u64(c + 0x7C) = u64(c + 0xE0);
    f32(frame.sp + 4) = r151 + (r131 + r144 * r84 + r25);
    f32(frame.sp + 0x14) = 1.0f;
    i32(frame.sp + 0x18) = 0;
    call(f_001CD428, 0x1C6430, c + 0x78, frame.sp, c, frame.sp + 0x10);
    r174 = f32(c + 0xF4);
    i32(frame.sp + 0x10) = 0;
    v176 = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    r177 = f32(c + 0xF8);
    r178 = f32(c + 0xFC);
    r181 = r174 * r174 + r177 * r177 + r178 * r178;
    if (!(r181 < 1.0f)) {
        r185 = rsqrt(1.0f, r181);
        f32(frame.sp + 0x10) = r174 * r185;
        f32(frame.sp + 0x14) = f32(c + 0xF8) * r185;
        f32(frame.sp + 0x18) = f32(c + 0xFC) * r185;
    } else {
        v184 = i32(c + 0xFC);
        u64(frame.sp + 0x10) = u64(c + 0xF4);
        i32(frame.sp + 0x18) = v184;
        v176 = 1;
    }
    v193 = c + 0x6C;
    if (i32(0x3CDAC4) == 0) {
        r194 = f32(frame.sp + 0x10);
        if (v176 != 0) {
            r199 = f32(frame.sp + 0x14);
            r201 = f32(frame.sp + 0x18);
            v208 = c + 0x54;
            r209 = f32(c + 0x54);
        } else {
            v193 = c + 0x6C;
            r195 = f32(frame.sp + 0x10);
            r196 = f32(frame.sp + 0x14);
            r197 = f32(frame.sp + 0x18);
            r194 = r195;
            r199 = r196;
            r201 = r197;
            v208 = c + 0x54;
            if (!(0.0f <= r195 * f32(c + 0x6C) + r196 * f32(v193 + 4) + r197 * f32(v193 + 8))) {
                r210 = f32(c + 0x54);
                r219 = 0.15015016f;
                if (!(0.0f < r195 * r210 + r196 * f32(v208 + 4) + r197 * f32(v208 + 8))) {
                    r222 = r210 * r219;
                } else {
                    r219 = -0.15015016f;
                    r222 = r210 * -0.15015016f;
                }
                f32(c + 0x78) = f32(c + 0x78) + r222;
                f32(c + 0x7C) = f32(c + 0x7C) + f32(v208 + 4) * r219;
                f32(c + 0x80) = f32(c + 0x80) + f32(v208 + 8) * r219;
                goto L1C65FC;
            }
            r209 = f32(c + 0x54);
        }
        r242 = (r194 * r209 + r199 * f32(v208 + 4) + r201 * f32(v208 + 8)) * -0.15015016f;
        f32(c + 0x78) = f32(c + 0x78) + r209 * r242;
        f32(c + 0x7C) = f32(c + 0x7C) + f32(v208 + 4) * r242;
        f32(c + 0x80) = f32(c + 0x80) + f32(v208 + 8) * r242;
    }
L1C65FC:
    i32(frame.sp + 0x20) = 0;
    f32(frame.sp + 0x24) = 1.0f;
    i32(frame.sp + 0x28) = 0;
    call(f_001CD428, 0x1C6628, c + 0x78, frame.sp, c, frame.sp + 0x20);
    v263 = i32(c + 0x14);
    r264 = f32(c + 4);
    if ((uint32_t)(v263 - 4) < (uint32_t)0x12) {
        if (v263 == 5 || v263 == 7) {
            r282 = -10.0f;
            v283 = self - 4;
            goto L1C66B8;
        }
        if (v263 == 6) {
            r282 = -18.0f;
            v283 = self - 4;
            goto L1C66B8;
        }
        if (v263 == 0x15) {
            r282 = min(-5.5f, r264 * 5.0f + -18.0f);
            v283 = self - 4;
            goto L1C66B8;
        }
    }
    r282 = -5.5f;
    v283 = self - 4;
L1C66B8:
    if ((uint32_t)v283 < (uint32_t)0x12) {
        v290 = v283;
        if (v290 == 1 || v290 == 3) {
            r304 = -10.0f - r282;
            goto L1C673C;
        }
        if (v290 == 2) {
            r304 = -18.0f - r282;
            goto L1C673C;
        }
        if (v290 == 0x11) {
            r304 = min(-5.5f, r264 * 5.0f + -18.0f) - r282;
            goto L1C673C;
        }
    }
    r304 = -5.5f - r282;
L1C673C:
    r313 = f32(frame.sp + 4);
    r315 = f32(frame.sp + 8);
    r320 = r282 + r304 * r84 - r26;
    f32(c + 0x78) = f32(frame.sp) + f32(c + 0x6C) * r320;
    f32(c + 0x7C) = r313 + f32(v193 + 4) * r320;
    f32(c + 0x80) = r315 + f32(v193 + 8) * r320;
    u64(c + 0xB8) = u64(c + 0x54);
    u64(c + 0xC0) = u64(c + 0x5C);
    u64(c + 0xC8) = u64(c + 0x64);
    u64(c + 0xD0) = u64(c + 0x6C);
    u64(c + 0xD8) = u64(c + 0x74);
    u64(c + 0xE0) = u64(c + 0x7C);
    f32(c + 0x7C) = f32(c + 0x7C) - 0.1f;
    if (v13 == 0) {
        v337 = i32(c + 0x114);
        if (i32(v337 + 0x1BA0) == 0) goto L1C68E8;
    }
    r339 = f32(c + 0xAC);
    r343 = 5.0f;
    f32(c + 0x78) = r339 + r339;
    r346 = f32(c + 0xB0);
    f32(c + 0x7C) = r346 + r346;
    r348 = f32(c + 0xB4);
    f32(c + 0x80) = r348 + r348;
    f32(c + 0x78) = f32(c + 0x78) - f32(c + 0xDC);
    f32(c + 0x7C) = f32(c + 0x7C) - f32(c + 0xE0);
    f32(c + 0x80) = f32(c + 0x80) - f32(c + 0xE4);
    if (self == 4) {
        r343 = 4.3f;
        r360 = r25 + r25;
    } else {
        r360 = r25 + r25;
        if (self != 6) {
            r361 = f32(c + 0x7C);
            goto L1C68B0;
        }
        r343 = 8.0f;
    }
    r361 = f32(c + 0x7C);
L1C68B0:
    i32(frame.sp + 0x20) = 0;
    f32(frame.sp + 0x24) = 1.0f;
    i32(frame.sp + 0x28) = 0;
    f32(c + 0x7C) = r361 + (r343 + r360);
    call(f_001CD428, 0x1C68E4, c + 0x78, frame.sp, c, frame.sp + 0x20);
    v337 = i32(c + 0x114);
L1C68E8:
    r377 = 0.5f;
    if (v13 != 0) r377 = 2.2f;
    r384 = f32(c + 0x7C);
    f32(c + 0x164) = f32(kRaceClock);
    if (call(f_00212060, 0x1C691C, v337 + 0x94, c + 0x78) != 0) {
        r399 = f32(c + 0x7C) + r377;
        f32(c + 0x7C) = r399;
        if (r399 < r384) f32(c + 0x7C) = r384;
        f32(c + 0x160) = f32(c + 0x160) * 0.97f;
    } else {
        f32(c + 0x7C) = r384;
        f32(c + 0x160) = 9.150001f - (9.150001f - f32(c + 0x160)) * 0.97f;
    }
    r414 = f32(c + 0x7C);
    r416 = max(0.0f, min(f32(c + 0x160), 9.150001f));
    f32(frame.sp + 0x20) = 0.0f;
    f32(frame.sp + 0x24) = 1.0f;
    f32(frame.sp + 0x28) = 0.0f;
    f32(c + 0x7C) = r414 + r416;
    f32(c + 0x160) = r416;
    call(f_001CD428, 0x1C69E0, c + 0x78, frame.sp, c, frame.sp + 0x20);
    v424 = i32(0x3CDAC4);
    if (v424 == 0) f32(c + 8) = min(100.0f, f32(c + 8) + 0.016683351f);
    return ret(v424);
}
DECOMP_PORT(001C5FE0, kDiffNoResult)

static void decomp_001C71F8(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x10C) != 0) {
        f32(0x3CE9A8) = 1.0f;
        i32(0x3CE9AC) = 0;
        i32(0x3CE9B4) = 0;
        f32(0x3CE988) = 1.0f;
        i32(0x3CE98C) = 0;
        i32(0x3CE990) = 0;
        i32(0x3CE994) = 0;
        f32(0x3CE998) = 1.0f;
        i32(0x3CE99C) = 0;
        i32(0x3CE9A0) = 0;
        i32(0x3CE9A4) = 0;
        i32(0x3CE9B0) = 0;
    }
    if (self != 0x3CE934) {
        f32(self + 0x78) = f32(0x3CE9AC) * f32(self + 0x88) + f32(0x3CE9B0) * f32(self + 0x94) + f32(0x3CE9B4) * f32(self + 0xA0);
        f32(self + 0x7C) = f32(0x3CE9AC) * f32(self + 0x8C) + f32(0x3CE9B0) * f32(self + 0x98) + f32(0x3CE9B4) * f32(self + 0xA4);
        f32(self + 0x80) = f32(0x3CE9AC) * f32(self + 0x90) + f32(0x3CE9B0) * f32(self + 0x9C) + f32(0x3CE9B4) * f32(self + 0xA8);
    } else {
        Num r12 = f32(0x3CE9AC);
        Num r13 = f32(self + 0x7C);
        Num r14 = f32(self + 0x80);
        Num r21 = f32(self + 0x8C);
        Num r22 = f32(self + 0xA4);
        Num r23 = f32(self + 0x98);
        Num r27 = f32(self + 0x90);
        Num r28 = f32(self + 0x9C);
        Num r29 = f32(self + 0xA8);
        f32(0x3CE9AC) = r12 * f32(self + 0x88) + r13 * f32(self + 0x94) + r14 * f32(self + 0xA0);
        f32(self + 0x7C) = r12 * r21 + r13 * r23 + r14 * r22;
        f32(self + 0x80) = r12 * r27 + r13 * r28 + r14 * r29;
    }
    f32(self + 0x78) = f32(self + 0x78) + f32(self + 0xAC);
    f32(self + 0x7C) = f32(self + 0x7C) + f32(self + 0xB0);
    f32(self + 0x80) = f32(self + 0x80) + f32(self + 0xB4);
    if (self != 0x3CE934 && self + 0x54 != self + 0x88) {
        f32(self + 0x54) = f32(self + 0x88) * f32(0x3CE988) + f32(self + 0x94) * f32(0x3CE98C) + f32(self + 0xA0) * f32(0x3CE990);
        f32(self + 0x60) = f32(self + 0x88) * f32(0x3CE994) + f32(self + 0x94) * f32(0x3CE998) + f32(self + 0xA0) * f32(0x3CE99C);
        f32(self + 0x6C) = f32(self + 0x88) * f32(0x3CE9A0) + f32(self + 0x94) * f32(0x3CE9A4) + f32(self + 0xA0) * f32(0x3CE9A8);
        f32(self + 0x58) = f32(self + 0x8C) * f32(0x3CE988) + f32(self + 0x98) * f32(0x3CE98C) + f32(self + 0xA4) * f32(0x3CE990);
        f32(self + 0x64) = f32(self + 0x8C) * f32(0x3CE994) + f32(self + 0x98) * f32(0x3CE998) + f32(self + 0xA4) * f32(0x3CE99C);
        f32(self + 0x70) = f32(self + 0x8C) * f32(0x3CE9A0) + f32(self + 0x98) * f32(0x3CE9A4) + f32(self + 0xA4) * f32(0x3CE9A8);
        f32(self + 0x5C) = f32(self + 0x90) * f32(0x3CE988) + f32(self + 0x9C) * f32(0x3CE98C) + f32(self + 0xA8) * f32(0x3CE990);
        f32(self + 0x68) = f32(self + 0x90) * f32(0x3CE994) + f32(self + 0x9C) * f32(0x3CE998) + f32(self + 0xA8) * f32(0x3CE99C);
        f32(self + 0x74) = f32(self + 0x90) * f32(0x3CE9A0) + f32(self + 0x9C) * f32(0x3CE9A4) + f32(self + 0xA8) * f32(0x3CE9A8);
    } else {
        Num r151 = f32(self + 0x94);
        Num r152 = f32(self + 0xA0);
        Num r153 = f32(self + 0x88);
        Num r154 = f32(0x3CE988);
        Num r155 = f32(0x3CE98C);
        Num r156 = f32(0x3CE990);
        Num r157 = f32(0x3CE994);
        Num r161 = f32(0x3CE998);
        Num r162 = f32(0x3CE99C);
        Num r163 = f32(0x3CE9A8);
        Num r167 = f32(0x3CE9A0);
        Num r168 = f32(0x3CE9A4);
        Num r172 = f32(self + 0x8C);
        Num r173 = f32(self + 0x98);
        Num r174 = f32(self + 0xA4);
        Num r175 = f32(self + 0xA8);
        Num r179 = f32(self + 0x90);
        Num r183 = f32(self + 0x9C);
        f32(self + 0x74) = r179 * r167 + r183 * r168 + r175 * r163;
        f32(self + 0x54) = r153 * r154 + r151 * r155 + r152 * r156;
        f32(self + 0x60) = r153 * r157 + r151 * r161 + r152 * r162;
        f32(self + 0x6C) = r153 * r167 + r151 * r168 + r152 * r163;
        f32(self + 0x58) = r172 * r154 + r173 * r155 + r174 * r156;
        f32(self + 0x64) = r172 * r157 + r173 * r161 + r174 * r162;
        f32(self + 0x70) = r172 * r167 + r173 * r168 + r174 * r163;
        f32(self + 0x5C) = r179 * r154 + r183 * r155 + r175 * r156;
        f32(self + 0x68) = r179 * r157 + r183 * r161 + r175 * r162;
    }
    f32(self + 0x84) = f32(0x3CE9B8);
    return ret(0x3D0000);
}
DECOMP_PORT(001C71F8, kDiffNoResult)

static void decomp_001C75C8(void) {
    const int32_t self = arg(0);
    return tail(f_001D3D80, self + 0x54, self + 0x84);
}
DECOMP_PORT(001C75C8, kDiffNoResult)

static void decomp_001C75D8(void) {
    const int32_t self = arg(0);
    return tail(f_001C57F0, 4, self);
}
DECOMP_PORT(001C75D8, kDiffNoResult)

static void decomp_001C75E8(void) {
    const int32_t self = arg(0);
    i32(0x3CEBF0) = self;
    i32(0x3CEBEC) = self;
    return tail(f_00212778, 0x3CF0C8);
}
DECOMP_PORT(001C75E8, kDiffNoResult)

static void decomp_001C7608(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(001C7608, 0)

static void decomp_001C7610(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(001C7610, 0)

static void decomp_001C7618(void) {
    Frame frame(0x260);
    const int32_t self = arg(0);
    int32_t v260;
    Num r261;
    Num r262;
    Num r263;
    int32_t v307;
    Num r521;
    Num r523;
    Num r524;
    Num r269;
    Num r525;
    Num r526;
    Num r527;
    Num r529;
    int32_t v562;
    Num r275;
    Num r531;
    Num r277;
    Num r535;
    Num r565;
    Num r284;
    int32_t v31;
    int32_t v34;
    Num r546;
    Num r554;
    int32_t v556;
    int32_t v302;
    int32_t v558;
    int32_t v560;
    Num r49;
    Num r50;
    Num r51;
    Num r52;
    Num r53;
    Num r54;
    Num r55;
    Num r56;
    Num r57;
    Num r58;
    Num r59;
    int32_t v60;
    Num r311;
    Num r312;
    int32_t v63;
    Num r313;
    Num r318;
    Num r322;
    int32_t v70;
    Num r327;
    int32_t v76;
    int32_t i;
    int32_t v82;
    int32_t v85;
    int32_t v86;
    int32_t v87;
    Num r94;
    int32_t v95;
    int32_t v96;
    Num r97;
    int32_t v348;
    Num r349;
    Num r350;
    Num r101;
    Num r102;
    Num r351;
    Num r104;
    Num r357;
    Num r363;
    Num r366;
    Num r111;
    Num r115;
    Num r116;
    Num r117;
    Num r374;
    Num r121;
    Num r122;
    Num r123;
    Num r124;
    int32_t v390;
    Num r136;
    Num r137;
    Num r138;
    Num r145;
    Num r146;
    Num r147;
    Num r151;
    Num r152;
    Num r153;
    Num r154;
    Num r170;
    Num r171;
    Num r172;
    Num r173;
    Num r431;
    Num r179;
    Num r436;
    Num r181;
    Num r183;
    Num r441;
    Num r187;
    Num r444;
    int32_t v192;
    int32_t v209;
    int32_t v216;
    Num r474;
    int32_t v219;
    Num r476;
    Num r222;
    Num r223;
    Num r224;
    Num r482;
    Num r229;
    Num r230;
    Num r237;
    Num r243;
    Num r501;
    Num r503;
    Num r505;
    i32(frame.sp + 0x184) = self;
    i32(frame.sp + 0x188) = self + 0x1A0;
    i32(frame.sp + 0x190) = frame.sp + 0x160;
    i32(frame.sp + 0x194) = frame.sp + 0x170;
    i32(frame.sp + 0x198) = frame.sp + 0x180;
    i32(frame.sp + 0x19C) = frame.sp + 0x80;
    i32(frame.sp + 0x1A0) = frame.sp + 0x90;
    i32(frame.sp + 0x1A4) = frame.sp + 0xA0;
    v31 = i32(0x3CEBF0) * 0x20;
    v34 = i32(0x3CEBEC) * 0x20;
    r49 = f32(v34 + 0x48566C);
    r50 = f32(v34 + 0x485670);
    r51 = f32(v34 + 0x485674);
    r52 = f32(v34 + 0x485678);
    r53 = f32(v34 + 0x48567C);
    r54 = f32(v31 + 0x485668);
    r55 = f32(v31 + 0x48566C);
    r56 = f32(v31 + 0x485670);
    r57 = f32(v31 + 0x485674);
    r58 = f32(v31 + 0x485678);
    r59 = f32(v31 + 0x48567C);
    f32(frame.sp) = f32(v34 + 0x485668);
    f32(frame.sp + 4) = r49;
    f32(frame.sp + 8) = r50;
    f32(frame.sp + 0xC) = r51;
    f32(frame.sp + 0x10) = r52;
    f32(frame.sp + 0x14) = r53;
    f32(frame.sp + 0x18) = r54;
    f32(frame.sp + 0x1C) = r55;
    f32(frame.sp + 0x20) = r56;
    f32(frame.sp + 0x24) = r57;
    f32(frame.sp + 0x28) = r58;
    f32(frame.sp + 0x2C) = r59;
    v60 = 0;
    for (;;) {
        --v60;
        if (v60 == -1) {
            v63 = 0;
L1C7778:
            for (;;) {
                i32(frame.sp + 0x18C) = v63 + 1;
                v70 = v63 * 0x24 + frame.sp;
                i32(v70 + 0x38) = 0;
                i32(v70 + 0x30) = 0;
                i32(v70 + 0x34) = 0;
                i32(v70 + 0x44) = 0;
                i32(v70 + 0x3C) = 0;
                i32(v70 + 0x40) = 0;
                i32(v70 + 0x50) = 0;
                i32(v70 + 0x48) = 0;
                i32(v70 + 0x4C) = 0;
                v76 = 0;
                for (;;) {
                    --v76;
                    if (v76 == -1) {
                        i = 0;
                        v82 = i32(frame.sp + 0x194);
                        v85 = frame.sp + 0x8C;
                        v86 = frame.sp + 0x80;
                        v87 = frame.sp + 0x98;
                        for (;;) {
                            call(f_0013A2B0, 0x1C7818, frame.sp + 0xF0, 0, 4);
                            r94 = f32(frame.sp + 0xF4);
                            v95 = i32(frame.sp + 0xF0);
                            v96 = i32(v95 + 0x14);
                            r97 = f32(v95);
                            r101 = r97 + (f32(v96) - r97) * r94;
                            f32(frame.sp + 0xE0) = r101;
                            r102 = f32(v95 + 4);
                            r104 = f32(v96 + 4);
                            f32(frame.sp + 0x160) = r101;
                            i32(frame.sp + 0x164) = 0;
                            i32(frame.sp + 0x180) = 0;
                            r111 = r102 + (r104 - r102) * r94;
                            f32(frame.sp + 0x168) = r111;
                            f32(frame.sp + 0xE4) = r111;
                            call(f_00212500, 0x1C787C, 0x3CF0C8, i32(frame.sp + 0x190), v82, i32(frame.sp + 0x198));
                            r115 = f32(frame.sp + 0xFC);
                            r116 = f32(frame.sp + 0x100);
                            i32(v87 + 4) = 0;
                            r117 = f32(v87 + 4);
                            r121 = rsqrt(1.0f, r115 * r115 + r117 * r117 + r116 * r116);
                            r122 = r116 * r121;
                            r123 = r115 * r121;
                            f32(v87 + 8) = r122;
                            f32(v87) = r123;
                            if (v86 != v82) {
                                r124 = f32(frame.sp + 0x178);
                                if (v86 != v87) {
                                    f32(v87 - 0x18) = f32(frame.sp + 0x174) * r122 - r124 * r117;
                                    f32(v87 - 0x14) = f32(frame.sp + 0x178) * r123 - f32(frame.sp + 0x170) * r122;
                                    f32(v87 - 0x10) = f32(frame.sp + 0x170) * r117 - f32(frame.sp + 0x174) * r123;
                                    goto L1C7924;
                                }
                            }
                            r136 = f32(frame.sp + 0x174);
                            r137 = f32(frame.sp + 0x178);
                            r138 = f32(frame.sp + 0x170);
                            f32(v87 - 0x18) = r136 * r122 - r137 * r117;
                            f32(v87 - 0x14) = r137 * r123 - r138 * r122;
                            f32(v87 - 0x10) = r138 * r117 - r136 * r123;
L1C7924:
                            r145 = f32(v86);
                            r146 = f32(v86 + 4);
                            r147 = f32(v86 + 8);
                            r151 = rsqrt(1.0f, r145 * r145 + r146 * r146 + r147 * r147);
                            r152 = r147 * r151;
                            r153 = r145 * r151;
                            r154 = r146 * r151;
                            f32(v86 + 8) = r152;
                            f32(v86) = r153;
                            f32(v86 + 4) = r154;
                            if (v85 != v87 && v85 != v86) {
                                f32(v85) = f32(v87 + 4) * r152 - f32(v87 + 8) * r154;
                                f32(v85 + 4) = f32(v87 + 8) * f32(v86) - f32(v87) * f32(v86 + 8);
                                r170 = f32(v87) * f32(v86 + 4) - f32(v87 + 4) * f32(v86);
                            } else {
                                r171 = f32(v87 + 4);
                                r172 = f32(v87 + 8);
                                r173 = f32(v87);
                                r170 = r173 * r154 - r171 * r153;
                                f32(v85) = r171 * r152 - r172 * r154;
                                f32(v85 + 4) = r172 * r153 - r173 * r152;
                            }
                            f32(v85 + 8) = r170;
                            r179 = f32(v85);
                            r181 = f32(v85 + 4);
                            r183 = f32(v85 + 8);
                            ++i;
                            v86 += 0x30;
                            r187 = rsqrt(1.0f, r179 * r179 + r181 * r181 + r183 * r183);
                            f32(v85 + 8) = r183 * r187;
                            f32(v85) = r179 * r187;
                            f32(v85 + 4) = r181 * r187;
                            v192 = i32(frame.sp + 0x168);
                            u64(v85 + 0x18) = u64(frame.sp + 0x160);
                            i32(v85 + 0x20) = v192;
                            v87 += 0x30;
                            call(f_0013BBD8, 0x1C7A40, frame.sp + 0xF0, 2);
                            v85 += 0x30;
                            if (i >= 2) {
                                v209 = v63 * 0x24 + frame.sp;
                                v216 = v63 * 0x18 + frame.sp;
                                v219 = i32(v216 + 8);
                                u64(frame.sp + 0xE0) = u64(v216);
                                i32(frame.sp + 0xE8) = v219;
                                r222 = f32(frame.sp + 0xE4);
                                r223 = f32(frame.sp + 0xE8);
                                r224 = f32(frame.sp + 0xE0);
                                r229 = r224 * f32(frame.sp + 0x80) + r222 * f32(frame.sp + 0x8C) + r223 * f32(frame.sp + 0x98);
                                f32(frame.sp + 0xF0) = r229;
                                r230 = r229 + f32(frame.sp + 0xA4);
                                r237 = r224 * f32(frame.sp + 0x84) + r222 * f32(frame.sp + 0x90) + r223 * f32(frame.sp + 0x9C);
                                f32(frame.sp + 0xF4) = r237;
                                r243 = r224 * f32(frame.sp + 0x88) + r222 * f32(frame.sp + 0x94) + r223 * f32(frame.sp + 0xA0);
                                f32(frame.sp + 0xF0) = r230;
                                f32(frame.sp + 0xF8) = r243;
                                f32(frame.sp + 0xF4) = r237 + f32(frame.sp + 0xA8);
                                f32(frame.sp + 0xF8) = r243 + f32(frame.sp + 0xAC);
                                f32(v209 + 0x30) = f32(v209 + 0x30) + r230 * 0.5f;
                                f32(v209 + 0x34) = f32(v209 + 0x34) + f32(frame.sp + 0xF4) * 0.5f;
                                f32(v209 + 0x38) = f32(v209 + 0x38) + f32(frame.sp + 0xF8) * 0.5f;
                                v260 = i32(v216 + 8);
                                u64(frame.sp + 0xE0) = u64(v216);
                                i32(frame.sp + 0xE8) = v260;
                                r261 = f32(frame.sp + 0xE0);
                                r262 = f32(frame.sp + 0xE4);
                                r263 = f32(frame.sp + 0xE8);
                                r269 = r261 * f32(frame.sp + 0xB0) + r262 * f32(frame.sp + 0xBC) + r263 * f32(frame.sp + 0xC8);
                                f32(frame.sp + 0xF0) = r269;
                                r275 = r261 * f32(frame.sp + 0xB4) + r262 * f32(frame.sp + 0xC0) + r263 * f32(frame.sp + 0xCC);
                                f32(frame.sp + 0xF4) = r275;
                                r277 = r269 + f32(frame.sp + 0xD4);
                                r284 = r261 * f32(frame.sp + 0xB8) + r262 * f32(frame.sp + 0xC4) + r263 * f32(frame.sp + 0xD0);
                                f32(frame.sp + 0xF0) = r277;
                                f32(frame.sp + 0xF8) = r284;
                                f32(frame.sp + 0xF4) = r275 + f32(frame.sp + 0xD8);
                                f32(frame.sp + 0xF8) = r284 + f32(frame.sp + 0xDC);
                                f32(v209 + 0x30) = f32(v209 + 0x30) + r277 * 0.5f;
                                f32(v209 + 0x34) = f32(v209 + 0x34) + f32(frame.sp + 0xF4) * 0.5f;
                                f32(v209 + 0x38) = f32(v209 + 0x38) + f32(frame.sp + 0xF8) * 0.5f;
                                v302 = v63 * 0x24 + frame.sp;
                                v307 = i32(v216 + 0x14);
                                u64(frame.sp + 0xE0) = u64(v216 + 0xC);
                                i32(frame.sp + 0xE8) = v307;
                                r311 = f32(frame.sp + 0xE4);
                                r312 = f32(frame.sp + 0xE8);
                                r313 = f32(frame.sp + 0xE0);
                                r318 = r313 * f32(frame.sp + 0x80) + r311 * f32(frame.sp + 0x8C) + r312 * f32(frame.sp + 0x98);
                                f32(frame.sp + 0xF0) = r318;
                                r322 = r318 + f32(frame.sp + 0xA4);
                                r327 = r313 * f32(frame.sp + 0x84) + r311 * f32(frame.sp + 0x90) + r312 * f32(frame.sp + 0x9C);
                                f32(frame.sp + 0xF4) = r327;
                                f32(frame.sp + 0xF4) = r327 + f32(frame.sp + 0xA8);
                                f32(frame.sp + 0xF0) = r322;
                                f32(frame.sp + 0xF8) = r313 * f32(frame.sp + 0x88) + r311 * f32(frame.sp + 0x94) + r312 * f32(frame.sp + 0xA0) + f32(frame.sp + 0xAC);
                                f32(v302 + 0x3C) = f32(v302 + 0x3C) + r322 * 0.5f;
                                f32(v302 + 0x40) = f32(v302 + 0x40) + f32(frame.sp + 0xF4) * 0.5f;
                                f32(v302 + 0x44) = f32(v302 + 0x44) + f32(frame.sp + 0xF8) * 0.5f;
                                v348 = i32(v216 + 0x14);
                                u64(frame.sp + 0xE0) = u64(v216 + 0xC);
                                i32(frame.sp + 0xE8) = v348;
                                r349 = f32(frame.sp + 0xE0);
                                r350 = f32(frame.sp + 0xE4);
                                r351 = f32(frame.sp + 0xE8);
                                r357 = r349 * f32(frame.sp + 0xB0) + r350 * f32(frame.sp + 0xBC) + r351 * f32(frame.sp + 0xC8);
                                f32(frame.sp + 0xF0) = r357;
                                r363 = r349 * f32(frame.sp + 0xB4) + r350 * f32(frame.sp + 0xC0) + r351 * f32(frame.sp + 0xCC);
                                f32(frame.sp + 0xF4) = r363;
                                r366 = r357 + f32(frame.sp + 0xD4);
                                r374 = r349 * f32(frame.sp + 0xB8) + r350 * f32(frame.sp + 0xC4) + r351 * f32(frame.sp + 0xD0);
                                f32(frame.sp + 0xF0) = r366;
                                f32(frame.sp + 0xF8) = r374;
                                f32(frame.sp + 0xF4) = r363 + f32(frame.sp + 0xD8);
                                f32(frame.sp + 0xF8) = r374 + f32(frame.sp + 0xDC);
                                f32(v302 + 0x3C) = f32(v302 + 0x3C) + r366 * 0.5f;
                                f32(v302 + 0x40) = f32(v302 + 0x40) + f32(frame.sp + 0xF4) * 0.5f;
                                f32(v302 + 0x44) = f32(v302 + 0x44) + f32(frame.sp + 0xF8) * 0.5f;
                                v390 = v63 * 0x24 + frame.sp;
                                f32(v390 + 0x48) = f32(v390 + 0x48) + f32(frame.sp + 0x8C) * 0.5f;
                                f32(v390 + 0x4C) = f32(v390 + 0x4C) + f32(frame.sp + 0x90) * 0.5f;
                                f32(v390 + 0x50) = f32(v390 + 0x50) + f32(frame.sp + 0x94) * 0.5f;
                                f32(v390 + 0x48) = f32(v390 + 0x48) + f32(frame.sp + 0xBC) * 0.5f;
                                f32(v390 + 0x4C) = f32(v390 + 0x4C) + f32(frame.sp + 0xC0) * 0.5f;
                                f32(v390 + 0x50) = f32(v390 + 0x50) + f32(frame.sp + 0xC4) * 0.5f;
                                v63 = i32(frame.sp + 0x18C);
                                if (v63 < 2) goto L1C7778;
                                r431 = f32(kRaceClock) - f32(i32(frame.sp + 0x188) + 0x10);
                                if (i32(i32(0x3CEBEC) * 0x20 + 0x485684) == 0) {
                                    r441 = r431 / f32(0x3CEBF4);
                                } else {
                                    r436 = r431 / f32(0x3CEBF4);
                                    if (r436 < -1.0f) {
                                        r441 = -1.0f;
                                    } else {
                                        r441 = 1.0f;
                                        if (!(1.0f < r436)) {
                                            r444 = r436 * r436;
                                            if (!(0.0f < r436)) {
                                                r441 = r444 * (r436 * -2.0f) - r436 * (r436 * 3.0f);
                                            } else {
                                                r441 = r444 * (r436 * -2.0f) + r436 * (r436 * 3.0f);
                                            }
                                        }
                                    }
                                }
                                if (i32(i32(0x3CEBEC) * 0x20 + 0x485684) == 0) {
                                    r476 = r431 / f32(0x3CEBF8);
                                } else {
                                    r474 = r431 / f32(0x3CEBF8);
                                    r476 = -1.0f;
                                    if (!(r474 < -1.0f)) {
                                        r476 = 1.0f;
                                        if (!(1.0f < r474)) {
                                            r482 = r474 * r474;
                                            if (!(0.0f < r474)) {
                                                r476 = r482 * (r474 * -2.0f) - r474 * (r474 * 3.0f);
                                            } else {
                                                r476 = r482 * (r474 * -2.0f) + r474 * (r474 * 3.0f);
                                            }
                                        }
                                    }
                                }
                                r501 = f32(frame.sp + 0x48);
                                r503 = f32(frame.sp + 0x4C);
                                r505 = f32(frame.sp + 0x50);
                                r521 = r501 + (f32(frame.sp + 0x6C) - r501) * r441;
                                r523 = r503 + (f32(frame.sp + 0x70) - r503) * r441;
                                r524 = f32(frame.sp + 0x3C);
                                r525 = r505 + (f32(frame.sp + 0x74) - r505) * r441;
                                r526 = f32(frame.sp + 0x40);
                                r527 = f32(frame.sp + 0x44);
                                r529 = f32(frame.sp + 0x30);
                                r531 = f32(frame.sp + 0x34);
                                r535 = f32(frame.sp + 0x38);
                                r546 = f32(i32(0x3CEBEC) * 0x20 + 0x485680);
                                r554 = rsqrt(1.0f, r521 * r521 + r523 * r523 + r525 * r525);
                                v556 = i32(frame.sp + 0x184);
                                v558 = i32(frame.sp + 0x19C);
                                v560 = i32(frame.sp + 0x1A0);
                                v562 = i32(frame.sp + 0x1A4);
                                r565 = (f32(i32(0x3CEBF0) * 0x20 + 0x485680) - r546) * r441;
                                f32(frame.sp + 0x80) = r524 + (f32(frame.sp + 0x60) - r524) * r441;
                                f32(frame.sp + 0x84) = r526 + (f32(frame.sp + 0x64) - r526) * r441;
                                f32(frame.sp + 0x88) = r527 + (f32(frame.sp + 0x68) - r527) * r441;
                                f32(frame.sp + 0x90) = r529 + (f32(frame.sp + 0x54) - r529) * r476;
                                f32(frame.sp + 0x94) = r531 + (f32(frame.sp + 0x58) - r531) * r476;
                                f32(frame.sp + 0x98) = r535 + (f32(frame.sp + 0x5C) - r535) * r476;
                                f32(frame.sp + 0xA8) = r525 * r554;
                                f32(v556 + 0x84) = r546 + r565;
                                f32(frame.sp + 0xA0) = r521 * r554;
                                f32(frame.sp + 0xA4) = r523 * r554;
                                return ret(call(f_001CD428, 0x1C81BC, v558, v560, v556, v562));
                            }
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(001C7618, kDiffNoResult)

static void decomp_001C81F0(void) {
    Frame frame(0xE0);
    const int32_t b = arg(1);
    f32(b + 0x54) = 1.0f;
    i32(b + 0x58) = 0;
    i32(b + 0x5C) = 0;
    i32(b + 0x60) = 0;
    f32(b + 0x64) = 1.0f;
    i32(b + 0x68) = 0;
    i32(b + 0x6C) = 0;
    i32(b + 0x70) = 0;
    f32(b + 0x74) = 1.0f;
    i32(b + 0x78) = 0;
    i32(b + 0x80) = 0;
    i32(b + 0x7C) = 0;
    i32(frame.sp + 4) = 0;
    Num r22 = f32(frame.sp + 4);
    f32(frame.sp) = 1.5707964f;
    i32(frame.sp + 8) = 0;
    Num r26 = call_f(f_0039BB28, 0x1C8288, r22);
    Num r31 = call_f(f_0039BD68, 0x1C8294, r22);
    f32(frame.sp + 0x10) = r26;
    f32(frame.sp + 0x14) = r22;
    f32(frame.sp + 0x1C) = r22;
    f32(frame.sp + 0x18) = -r31;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp + 0x30) = r26;
    f32(frame.sp + 0x28) = r31;
    f32(frame.sp + 0x24) = r22;
    f32(frame.sp + 0x2C) = r22;
    Num r36 = call_f(f_0039BB28, 0x1C82C4, Num(1.5707964f));
    Num r41 = call_f(f_0039BD68, 0x1C82D0, Num(1.5707964f));
    f32(frame.sp + 0x60) = r36;
    f32(frame.sp + 0x40) = 1.0f;
    f32(frame.sp + 0x44) = r22;
    f32(frame.sp + 0x48) = r22;
    f32(frame.sp + 0x5C) = -r41;
    f32(frame.sp + 0x4C) = r22;
    f32(frame.sp + 0x50) = r36;
    f32(frame.sp + 0x54) = r41;
    f32(frame.sp + 0x58) = r22;
    Num r44 = f32(frame.sp + 0x10);
    Num r45 = f32(frame.sp + 0x48);
    Num r46 = f32(frame.sp + 0x50);
    Num r47 = f32(frame.sp + 0x54);
    Num r48 = f32(frame.sp + 0x44);
    Num r49 = f32(frame.sp + 0x4C);
    Num r50 = f32(frame.sp + 0x1C);
    Num r51 = f32(frame.sp + 0x28);
    Num r52 = f32(frame.sp + 0x58);
    Num r56 = f32(frame.sp + 0x5C);
    Num r60 = f32(frame.sp + 0x60);
    Num r64 = f32(frame.sp + 0x20);
    Num r65 = f32(frame.sp + 0x2C);
    Num r66 = f32(frame.sp + 0x14);
    Num r67 = f32(frame.sp + 0x18);
    Num r71 = f32(frame.sp + 0x24);
    Num r75 = f32(frame.sp + 0x30);
    f32(frame.sp + 0x10) = r44 * 1.0f + r50 * r48 + r51 * r45;
    f32(frame.sp + 0x1C) = r44 * r49 + r50 * r46 + r51 * r47;
    f32(frame.sp + 0x28) = r44 * r52 + r50 * r56 + r51 * r60;
    f32(frame.sp + 0x14) = r66 * 1.0f + r64 * r48 + r65 * r45;
    f32(frame.sp + 0x20) = r66 * r49 + r64 * r46 + r65 * r47;
    f32(frame.sp + 0x2C) = r66 * r52 + r64 * r56 + r65 * r60;
    f32(frame.sp + 0x18) = r67 * 1.0f + r71 * r48 + r75 * r45;
    f32(frame.sp + 0x24) = r67 * r49 + r71 * r46 + r75 * r47;
    f32(frame.sp + 0x30) = r67 * r52 + r71 * r56 + r75 * r60;
    Num r90 = call_f(f_0039BB28, 0x1C83D4, r22);
    Num r95 = call_f(f_0039BD68, 0x1C83E0, r22);
    f32(frame.sp + 0x40) = r90;
    f32(frame.sp + 0x50) = r90;
    f32(frame.sp + 0x5C) = r22;
    f32(frame.sp + 0x44) = r95;
    f32(frame.sp + 0x4C) = -r95;
    f32(frame.sp + 0x48) = r22;
    f32(frame.sp + 0x54) = r22;
    f32(frame.sp + 0x58) = r22;
    f32(frame.sp + 0x60) = 1.0f;
    Num r98 = f32(frame.sp + 0x44);
    Num r99 = f32(frame.sp + 0x48);
    Num r100 = f32(frame.sp + 0x50);
    Num r101 = f32(frame.sp + 0x54);
    Num r102 = f32(frame.sp + 0x10);
    Num r103 = f32(frame.sp + 0x4C);
    Num r104 = f32(frame.sp + 0x40);
    Num r105 = f32(frame.sp + 0x1C);
    Num r106 = f32(frame.sp + 0x28);
    Num r107 = f32(frame.sp + 0x5C);
    Num r110 = r102 * r103 + r105 * r100 + r106 * r101;
    Num r111 = f32(frame.sp + 0x58);
    Num r117 = r102 * r111 + r105 * r107 + r106 * 1.0f;
    Num r118 = f32(frame.sp + 0x20);
    Num r119 = f32(frame.sp + 0x2C);
    Num r120 = f32(frame.sp + 0x14);
    Num r123 = r120 * r111 + r118 * r107 + r119 * 1.0f;
    Num r126 = r120 * r104 + r118 * r98 + r119 * r99;
    Num r127 = f32(frame.sp + 0x18);
    Num r130 = r120 * r103 + r118 * r100 + r119 * r101;
    Num r131 = f32(frame.sp + 0x24);
    Num r132 = f32(frame.sp + 0x30);
    Num r135 = r127 * r104 + r131 * r98 + r132 * r99;
    f32(frame.sp + 0x10) = r102 * r104 + r105 * r98 + r106 * r99;
    Num r138 = r127 * r103 + r131 * r100 + r132 * r101;
    f32(frame.sp + 0x28) = r117;
    f32(frame.sp + 0x1C) = r110;
    Num r141 = r127 * r111 + r131 * r107 + r132 * 1.0f;
    f32(frame.sp + 0x14) = r126;
    f32(frame.sp + 0x20) = r130;
    f32(frame.sp + 0x2C) = r123;
    f32(frame.sp + 0x18) = r135;
    f32(frame.sp + 0x24) = r138;
    f32(frame.sp + 0x30) = r141;
    Num r142 = f32(b + 0x54);
    Num r143 = f32(frame.sp + 0x10);
    Num r144 = f32(b + 0x60);
    Num r145 = f32(b + 0x6C);
    Num r152 = f32(b + 0x58);
    Num r156 = f32(b + 0x64);
    Num r157 = f32(b + 0x70);
    Num r158 = f32(b + 0x68);
    Num r162 = f32(b + 0x5C);
    Num r166 = f32(b + 0x74);
    f32(b + 0x54) = r142 * r143 + r144 * r126 + r145 * r135;
    f32(b + 0x74) = r162 * r117 + r158 * r123 + r166 * r141;
    f32(b + 0x60) = r142 * r110 + r144 * r130 + r145 * r138;
    f32(b + 0x6C) = r142 * r117 + r144 * r123 + r145 * r141;
    f32(b + 0x58) = r152 * r143 + r156 * r126 + r157 * r135;
    f32(b + 0x64) = r152 * r110 + r156 * r130 + r157 * r138;
    f32(b + 0x70) = r152 * r117 + r156 * r123 + r157 * r141;
    f32(b + 0x5C) = r162 * r143 + r158 * r126 + r166 * r135;
    f32(b + 0x68) = r162 * r110 + r158 * r130 + r166 * r138;
    u64(b + 0x78) = u64(b + 0xAC);
    i32(b + 0x80) = i32(b + 0xB4);
    int32_t v181 = i32(b + 0xC);
    Num r183 = 50.0f;
    Num r184 = f32(b + 0x7C);
    if (v181 == 8) r183 = 10.1f;
    f32(b + 0x7C) = r184 + r183;
    i32(b + 0xF8) = 0;
    return ret(v181);
}
DECOMP_PORT(001C81F0, kDiffNoResult)

static void decomp_001C8610(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    Num r68;
    Num r24 = call_f(f_0039C750, 0x1C8658, Num(f32(kRaceClock) * x2), Num(6.2831855f));
    f32(self + 0x130) = r24;
    Num r30 = call_f(f_0039BB28, 0x1C8664, r24) * x0;
    Num r33 = call_f(f_0039BD68, 0x1C8670, Num(f32(self + 0x130)));
    Num r34 = f32(self + 0xAC);
    Num r35 = r33 * x0;
    f32(frame.sp + 0x10) = r30;
    i32(frame.sp + 0x14) = 0;
    f32(frame.sp + 0x18) = r35;
    f32(frame.sp) = r34 + r30;
    f32(frame.sp + 4) = f32(self + 0xB0);
    f32(frame.sp + 8) = f32(self + 0xB4) + r35;
    if (call(f_00212600, 0x1C86AC, self + 0x1B4, frame.sp) != 0) {
        r68 = f32(frame.sp + 4);
        f32(0x3CEC00) = r68;
    } else {
        Num r49 = f32(frame.sp);
        Num r50 = f32(0x3CEC00) + 2.0f;
        Num r51 = f32(frame.sp + 8);
        Num r52 = f32(self + 0xAC);
        f32(frame.sp + 4) = r50;
        Num r56 = f32(self + 0xB0);
        Num r57 = f32(self + 0xB4);
        f32(frame.sp + 0x10) = r49 + (r52 - r49) * 0.5f;
        f32(frame.sp + 0x14) = r50 + (r56 - r50) * 0.5f;
        f32(frame.sp + 0x18) = r51 + (r57 - r51) * 0.5f;
        u64(frame.sp) = u64(frame.sp + 0x10);
        i32(frame.sp + 8) = i32(frame.sp + 0x18);
        r68 = f32(frame.sp + 4);
    }
    i32(frame.sp + 0x10) = 0;
    f32(frame.sp + 4) = r68 + x1;
    f32(frame.sp + 0x14) = 1.0f;
    i32(frame.sp + 0x18) = 0;
    return ret(call(f_001CD428, 0x1C8774, frame.sp, self + 0xAC, self, frame.sp + 0x10));
}
DECOMP_PORT(001C8610, kDiffNoResult)

static void decomp_001C8798(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r128;
    Num r257;
    Num r130;
    Num r259;
    Num r263;
    Num r264;
    Num r265;
    Num r266;
    Num r267;
    Num r140;
    Num r141;
    int32_t v14;
    Num r268;
    Num r149;
    Num r158;
    Num r31;
    Num r32;
    Num r33;
    Num r35;
    Num r36;
    Num r37;
    Num r38;
    Num r42;
    Num r46;
    Num r50;
    Num r52;
    Num r181;
    Num r54;
    Num r184;
    Num r201;
    Num r74;
    Num r202;
    Num r203;
    Num r206;
    int32_t v79;
    Num r211;
    Num r253;
    Num r230;
    Num r231;
    Num r232;
    Num r233;
    int32_t v106;
    int32_t v107;
    Num r236;
    Num r110;
    Num r112;
    Num r113;
    Num r114;
    Num r115;
    Num r241;
    Num r242;
    Num r243;
    Num r249;
    Num r250;
    Num r251;
    Num r252;
    Num r125;
    Num r126;
    Num r255;
    v14 = i32(b + 8);
    u64(frame.sp) = u64(b);
    i32(frame.sp + 8) = v14;
    if (i32(self + 0x10C) != 0) {
        i32(self + 0x24) = 0;
        f32(self + 0x28) = 1.0f;
        i32(self + 0x2C) = 0;
        i32(self + 0x30) = 0;
        i32(self + 0x38) = 0;
        i32(self + 0x34) = 0;
    }
    u64(self + 0x54) = u64(self + 0x88);
    u64(self + 0x5C) = u64(self + 0x90);
    u64(self + 0x64) = u64(self + 0x98);
    u64(self + 0x6C) = u64(self + 0xA0);
    u64(self + 0x74) = u64(self + 0xA8);
    u64(self + 0x7C) = u64(self + 0xB0);
    if (frame.sp + 0x10 != frame.sp) {
        r50 = f32(frame.sp + 4);
        r52 = f32(frame.sp + 8);
        r54 = f32(frame.sp);
        f32(frame.sp + 0x10) = r54 * f32(self + 0x54) + r50 * f32(self + 0x60) + r52 * f32(self + 0x6C);
        f32(frame.sp + 0x14) = r54 * f32(self + 0x58) + r50 * f32(self + 0x64) + r52 * f32(self + 0x70);
        f32(frame.sp + 0x18) = f32(frame.sp) * f32(self + 0x5C) + f32(frame.sp + 4) * f32(self + 0x68) + f32(frame.sp + 8) * f32(self + 0x74);
    } else {
        r31 = f32(self + 0x5C);
        r32 = f32(self + 0x68);
        r33 = f32(self + 0x74);
        r35 = f32(frame.sp);
        r36 = f32(frame.sp + 4);
        r37 = f32(frame.sp + 8);
        r38 = f32(self + 0x58);
        r42 = f32(self + 0x64);
        r46 = f32(self + 0x70);
        f32(frame.sp + 0x10) = r35 * f32(self + 0x54) + r36 * f32(self + 0x60) + r37 * f32(self + 0x6C);
        f32(frame.sp + 0x14) = r35 * r38 + r36 * r42 + r37 * r46;
        f32(frame.sp + 0x18) = r35 * r31 + r36 * r32 + r37 * r33;
    }
    r74 = f32(self + 0x78);
    i32(frame.sp + 0x60) = 0;
    v79 = i32(0x3CEC04);
    f32(self + 0x78) = r74 + f32(frame.sp + 0x10);
    f32(self + 0x7C) = f32(self + 0x7C) + f32(frame.sp + 0x14);
    f32(self + 0x80) = f32(self + 0x80) + f32(frame.sp + 0x18);
    if (v79 == 0) {
        f32(0x485644) = call_f(f_0039BB28, 0x1C89A0, Num(0.52359885f));
        i32(0x3CEC04) = 1;
    }
    if (call(f_00211E58, 0x1C89CC, i32(self + 0x114) + 0x94, frame.sp + 0x20, frame.sp + 0x10, frame.sp + 0x60, Num(f32(self + 0xAC)), Num(f32(self + 0xB4))) != 0) {
        r110 = f32(self + 0x94);
        r112 = f32(frame.sp + 0x14);
        r113 = f32(frame.sp + 0x18);
        r114 = f32(frame.sp + 0x10);
        r115 = f32(0x485644);
        r125 = max((r114 * r110 + r112 * f32(self + 0x98) + r113 * f32(self + 0x9C) - r115) / (1.0f - r115), 0.0f);
        r126 = 1.0f - r125;
        r128 = r112 * r125;
        r130 = r113 * r125;
        f32(frame.sp + 0x14) = r128;
        f32(frame.sp + 0x18) = r130;
        f32(frame.sp + 0x10) = r114 * r125 + r110 * r126;
        f32(frame.sp + 0x14) = r128 + f32(self + 0x98) * r126;
        f32(frame.sp + 0x18) = r130 + f32(self + 0x9C) * r126;
        v107 = i32(self + 0x10C);
    } else {
        v106 = i32(self + 0x9C);
        u64(frame.sp + 0x10) = u64(self + 0x94);
        i32(frame.sp + 0x18) = v106;
        v107 = i32(self + 0x10C);
    }
    r140 = 0.9f;
    r141 = f32(self + 0x24);
    if (v107 != 0) r140 = 0.0f;
    r149 = 1.0f - r140;
    f32(self + 0x24) = r141 * r140;
    f32(self + 0x28) = f32(self + 0x28) * r140;
    f32(self + 0x2C) = f32(self + 0x2C) * r140;
    r158 = f32(frame.sp + 0x14);
    f32(self + 0x24) = f32(self + 0x24) + f32(frame.sp + 0x10) * r149;
    f32(self + 0x28) = f32(self + 0x28) + r158 * r149;
    f32(self + 0x2C) = f32(self + 0x2C) + f32(frame.sp + 0x18) * r149;
    f32(self + 0x60) = f32(self + 0x24) * 0.5f;
    f32(self + 0x64) = f32(self + 0x28) * 0.5f;
    f32(self + 0x68) = f32(self + 0x2C) * 0.5f;
    f32(self + 0x60) = f32(self + 0x60) + f32(self + 0x94) * 0.5f;
    r181 = f32(self + 0x64) + f32(self + 0x98) * 0.5f;
    f32(self + 0x64) = r181;
    r184 = f32(self + 0x68) + f32(self + 0x9C) * 0.5f;
    f32(self + 0x68) = r184;
    if (self + 0x54 != self + 0x60 && self + 0x54 != self + 0x6C) {
        f32(self + 0x54) = r181 * f32(self + 0x74) - r184 * f32(self + 0x70);
        f32(self + 0x58) = f32(self + 0x68) * f32(self + 0x6C) - f32(self + 0x60) * f32(self + 0x74);
        f32(self + 0x5C) = f32(self + 0x60) * f32(self + 0x70) - f32(self + 0x64) * f32(self + 0x6C);
    } else {
        r201 = f32(self + 0x74);
        r202 = f32(self + 0x70);
        r203 = f32(self + 0x6C);
        r206 = f32(self + 0x60);
        f32(self + 0x54) = r181 * r201 - r184 * r202;
        f32(self + 0x5C) = r206 * r202 - r181 * r203;
        f32(self + 0x58) = r184 * r203 - r206 * r201;
    }
    if (self + 0x6C == self + 0x54) {
        r211 = f32(self + 0x5C);
    } else {
        if (self + 0x6C != self + 0x60) {
            f32(self + 0x6C) = f32(self + 0x58) * f32(self + 0x68) - f32(self + 0x5C) * f32(self + 0x64);
            f32(self + 0x70) = f32(self + 0x5C) * f32(self + 0x60) - f32(self + 0x54) * f32(self + 0x68);
            f32(self + 0x74) = f32(self + 0x54) * f32(self + 0x64) - f32(self + 0x58) * f32(self + 0x60);
            goto L1C8CAC;
        }
        r211 = f32(self + 0x5C);
    }
    r230 = f32(self + 0x64);
    r231 = f32(self + 0x58);
    r232 = f32(self + 0x68);
    r233 = f32(self + 0x60);
    r236 = f32(self + 0x54);
    f32(self + 0x6C) = r231 * r232 - r211 * r230;
    f32(self + 0x74) = r236 * r230 - r231 * r233;
    f32(self + 0x70) = r211 * r233 - r236 * r232;
L1C8CAC:
    r241 = f32(self + 0x54);
    r242 = f32(self + 0x5C);
    r243 = f32(self + 0x58);
    f32(frame.sp + 0x38) = r242;
    f32(frame.sp + 0x30) = r241;
    f32(frame.sp + 0x34) = r243;
    r249 = f32(self + 0x6C);
    r250 = rsqrt(1.0f, r241 * r241 + r243 * r243 + r242 * r242);
    r251 = f32(self + 0x70);
    r252 = r242 * r250;
    r253 = f32(self + 0x74);
    r255 = r249 * r243 - r251 * r241;
    r257 = r253 * r241 - r249 * r242;
    r259 = r251 * r242 - r253 * r243;
    r263 = r241 * r250;
    r264 = rsqrt(1.0f, r259 * r259 + r257 * r257 + r255 * r255);
    r265 = r243 * r250;
    r266 = r259 * r264;
    f32(frame.sp + 0x38) = r252;
    r267 = r257 * r264;
    f32(self + 0x54) = r263;
    r268 = r255 * r264;
    f32(frame.sp + 0x40) = r266;
    f32(frame.sp + 0x44) = r267;
    f32(frame.sp + 0x50) = r265 * r268 - r252 * r267;
    f32(frame.sp + 0x54) = r252 * r266 - r263 * r268;
    f32(frame.sp + 0x58) = r263 * r267 - r265 * r266;
    f32(frame.sp + 0x48) = r268;
    f32(frame.sp + 0x30) = r263;
    f32(frame.sp + 0x34) = r265;
    f32(self + 0x58) = r265;
    f32(self + 0x5C) = f32(frame.sp + 0x38);
    f32(self + 0x60) = f32(frame.sp + 0x40);
    f32(self + 0x64) = f32(frame.sp + 0x44);
    f32(self + 0x68) = f32(frame.sp + 0x48);
    f32(self + 0x6C) = f32(frame.sp + 0x50);
    f32(self + 0x70) = f32(frame.sp + 0x54);
    f32(self + 0x74) = f32(frame.sp + 0x58);
    return ret(self + 0x60);
}
DECOMP_PORT(001C8798, kDiffNoResult)

static void decomp_001C8DD0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r144;
    Num r145;
    Num r146;
    Num r149;
    Num r152;
    Num r29;
    Num r161;
    Num r40;
    Num r172;
    Num r46;
    Num r177;
    Num r181;
    Num r60;
    Num r61;
    Num r62;
    Num r197;
    Num r70;
    Num r207;
    Num r212;
    Num r89;
    Num r90;
    Num r91;
    Num r92;
    Num r218;
    Num r220;
    Num r95;
    Num r100;
    Num r101;
    Num r102;
    Num r108;
    Num r109;
    Num r110;
    Num r111;
    Num r112;
    Num r114;
    Num r116;
    Num r118;
    Num r122;
    Num r123;
    Num r124;
    Num r125;
    Num r126;
    Num r127;
    f32(self + 0x6C) = f32(self + 0x48) - f32(self + 0x78);
    f32(self + 0x70) = f32(self + 0x4C) - f32(self + 0x7C);
    f32(self + 0x74) = f32(self + 0x50) - f32(self + 0x80);
    r29 = f32(self + 0x6C);
    if (abs(r29) <= 1.1920929e-07f && abs(f32(self + 0x74)) <= 1.1920929e-07f) {
        r40 = f32(self + 0xA0);
        f32(self + 0x6C) = r40;
        r29 = r40;
        f32(self + 0x74) = f32(self + 0xA8);
    }
    i32(frame.sp) = 0;
    f32(frame.sp + 4) = 1.0f;
    i32(frame.sp + 8) = 0;
    if (self + 0x54 != frame.sp) {
        r46 = f32(frame.sp);
        if (self + 0x54 != self + 0x6C) {
            f32(self + 0x54) = 1.0f * f32(self + 0x74) - r46 * f32(self + 0x70);
            f32(self + 0x58) = r46 * r29 - r46 * f32(self + 0x74);
            f32(self + 0x5C) = f32(frame.sp) * f32(self + 0x70) - f32(frame.sp + 4) * f32(self + 0x6C);
            goto L1C8F40;
        }
    }
    r60 = f32(frame.sp);
    r61 = f32(self + 0x74);
    r62 = f32(self + 0x70);
    f32(self + 0x54) = 1.0f * r61 - r60 * r62;
    f32(self + 0x58) = r60 * r29 - r60 * r61;
    f32(self + 0x5C) = r60 * r62 - 1.0f * r29;
L1C8F40:
    if (self + 0x60 == self + 0x6C) {
        r70 = f32(self + 0x74);
    } else {
        if (self + 0x60 != self + 0x54) {
            f32(self + 0x60) = f32(self + 0x70) * f32(self + 0x5C) - f32(self + 0x74) * f32(self + 0x58);
            f32(self + 0x64) = f32(self + 0x74) * f32(self + 0x54) - f32(self + 0x6C) * f32(self + 0x5C);
            f32(self + 0x68) = f32(self + 0x6C) * f32(self + 0x58) - f32(self + 0x70) * f32(self + 0x54);
            goto L1C8FE4;
        }
        r70 = f32(self + 0x74);
    }
    r89 = f32(self + 0x58);
    r90 = f32(self + 0x70);
    r91 = f32(self + 0x5C);
    r92 = f32(self + 0x54);
    r95 = f32(self + 0x6C);
    f32(self + 0x60) = r90 * r91 - r70 * r89;
    f32(self + 0x68) = r95 * r89 - r90 * r92;
    f32(self + 0x64) = r70 * r92 - r95 * r91;
L1C8FE4:
    r100 = f32(self + 0x54);
    r101 = f32(self + 0x5C);
    r102 = f32(self + 0x58);
    f32(frame.sp + 0x18) = r101;
    f32(frame.sp + 0x10) = r100;
    f32(frame.sp + 0x14) = r102;
    r108 = f32(self + 0x6C);
    r109 = rsqrt(1.0f, r100 * r100 + r102 * r102 + r101 * r101);
    r110 = f32(self + 0x70);
    r111 = r101 * r109;
    r112 = f32(self + 0x74);
    r114 = r108 * r102 - r110 * r100;
    r116 = r112 * r100 - r108 * r101;
    r118 = r110 * r101 - r112 * r102;
    r122 = r100 * r109;
    r123 = rsqrt(1.0f, r118 * r118 + r116 * r116 + r114 * r114);
    r124 = r102 * r109;
    r125 = r114 * r123;
    f32(frame.sp + 0x18) = r111;
    r126 = r118 * r123;
    f32(self + 0x54) = r122;
    r127 = r116 * r123;
    f32(frame.sp + 0x38) = r122 * r127 - r124 * r126;
    f32(frame.sp + 0x20) = r126;
    f32(frame.sp + 0x24) = r127;
    f32(frame.sp + 0x28) = r125;
    f32(frame.sp + 0x30) = r124 * r125 - r111 * r127;
    f32(frame.sp + 0x34) = r111 * r126 - r122 * r125;
    f32(frame.sp + 0x10) = r122;
    f32(frame.sp + 0x14) = r124;
    f32(self + 0x58) = r124;
    f32(self + 0x5C) = f32(frame.sp + 0x18);
    f32(self + 0x60) = f32(frame.sp + 0x20);
    f32(self + 0x64) = f32(frame.sp + 0x24);
    f32(self + 0x68) = f32(frame.sp + 0x28);
    f32(self + 0x6C) = f32(frame.sp + 0x30);
    f32(self + 0x70) = f32(frame.sp + 0x34);
    f32(self + 0x74) = f32(frame.sp + 0x38);
    r144 = f32(self + 0x78);
    r145 = f32(self + 0x48);
    r146 = r144 - r145;
    f32(frame.sp + 0x10) = r146;
    r149 = f32(self + 0x7C) - f32(self + 0x4C);
    f32(frame.sp + 0x14) = r149;
    r152 = f32(self + 0x80) - f32(self + 0x50);
    f32(frame.sp + 0x18) = r152;
    if (0.0f < x1) {
        r161 = (sqrt(r146 * r146 + r149 * r149 + r152 * r152) - x1) * (1.0f - x3);
        f32(self + 0x78) = r144 + f32(self + 0x6C) * r161;
        f32(self + 0x7C) = f32(self + 0x7C) + f32(self + 0x70) * r161;
        f32(self + 0x80) = f32(self + 0x80) + f32(self + 0x74) * r161;
        r145 = f32(self + 0x48);
        r144 = f32(self + 0x78);
    }
    r172 = r144 - r145;
    r177 = f32(self + 0x80) - f32(self + 0x50);
    r181 = f32(self + 0x7C) - f32(self + 0x4C);
    f32(frame.sp + 0x10) = r172;
    f32(frame.sp + 0x18) = r177;
    f32(frame.sp + 0x14) = r181;
    if (!(0.1f < x2)) {
        r197 = 30.5f;
    } else {
        r197 = 1.0f / x2 * 30.5f;
    }
    r207 = call_f(f_0039BE58, 0x1C9214, Num(1.1780974f * 0.5f));
    r212 = call_f(f_0039B7A8, 0x1C9220, Num(r197 / sqrt(r172 * r172 + r181 * r181 + r177 * r177) * r207));
    if (!(0.0f < x0)) {
        r218 = f32(self + 0x168);
        r220 = r218 + (max(0.32724926f, min(r212 + r212, 1.9634956f)) - r218);
        f32(self + 0x168) = r220;
        f32(self + 0x84) = r220;
    } else {
        f32(self + 0x168) = x0;
        f32(self + 0x84) = x0;
    }
    i32(self + 0xF4) = 0;
    i32(self + 0xFC) = 0;
    i32(self + 0xF8) = 0;
    return ret(self + 0xF4);
}
DECOMP_PORT(001C8DD0, kDiffNoResult)

static void decomp_001C9290(void) {
    const int32_t self = arg(0);
    return tail(f_001C8DD0, self, Num(-1.0f), Num(-1.0f), Num(-1.0f), Num(0.0f));
}
DECOMP_PORT(001C9290, kDiffNoResult)

static void decomp_001C92A8(void) {
    Frame frame(0x80);
    int32_t v50 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r26 = f32(self + 0xC) * 0.017453294f;
    Num r27 = f32(self + 0x10) * 0.017453294f;
    Num r28 = f32(self + 0x14) * 0.017453294f;
    f32(frame.sp) = r26;
    Num r32 = sqrt(r26 * r26 + r27 * r27 + r28 * r28);
    f32(frame.sp + 4) = r27;
    f32(frame.sp + 8) = r28;
    if (!(0.0001f < r32)) {
        f32(b + 0x54) = 1.0f;
        f32(b + 0x74) = 1.0f;
        i32(b + 0x58) = 0;
        i32(b + 0x5C) = 0;
        i32(b + 0x60) = 0;
        f32(b + 0x64) = 1.0f;
        i32(b + 0x68) = 0;
        i32(b + 0x6C) = 0;
        i32(b + 0x70) = 0;
    } else {
        Num r37 = 1.0f / r32;
        Num r38 = r37 * r28;
        Num r39 = r37 * r27;
        Num r40 = r37 * r26;
        Num r43 = call_f(f_0039BD68, 0x1C9358, r32);
        Num r48 = call_f(f_0039BB28, 0x1C9364, r32);
        Num r49 = 1.0f - r48;
        v50 = b + 0x60;
        Num r54 = r49 * r40;
        Num r57 = r54 * r38;
        Num r58 = r54 * r39;
        Num r59 = r43 * r38;
        Num r60 = r43 * r39;
        Num r63 = r43 * r40;
        Num r64 = r49 * r39 * r38;
        f32(b + 0x54) = r49 * (r40 * r40) + r48;
        f32(b + 0x58) = r58 + r59;
        f32(b + 0x5C) = r57 - r60;
        f32(b + 0x60) = r58 - r59;
        f32(v50 + 8) = r64 + r63;
        f32(v50 + 4) = r49 * (r39 * r39) + r48;
        f32(b + 0x6C) = r57 + r60;
        f32(b + 0x70) = r64 - r63;
        f32(b + 0x74) = r49 * (r38 * r38) + r48;
    }
    f32(b + 0x84) = max(0.32724926f, min(f32(self + 0x18) * 0.017453294f, 1.9634956f));
    return ret(v50);
}
DECOMP_PORT(001C92A8, kDiffNoResult)

static void decomp_001C9490(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r102;
    call(f_001C92A8, 0x1C94E4, self, b);
    int32_t v26 = call(f_001766E8, 0x1C94EC);
    if (v26 == 0) {
        int32_t v32 = 0;
        int32_t v33 = i32(i32(b + 0x114) + 0x260);
        int32_t v37 = 0;
        int32_t v38 = call_at(i32(i32(v33) + 0x18), 0x1C9514, v33);
        Num r43 = f32(b + 0x78);
        f32(frame.sp + 0x14) = f32(b + 0x80);
        f32(frame.sp + 0x10) = r43;
        call(f_0013B130, 0x1C9538, frame.sp, v38, frame.sp + 0x10);
        int32_t v50 = i32(frame.sp);
        Num r52 = f32(frame.sp + 4);
        Num r53 = f32(v50 + 0x18);
        Num r54 = f32(v50 + 0x1C);
        Num r56 = f32(0x3CEBC4);
        int32_t v59 = call(f_001D4140, 0x1C9560);
        Num r64 = f32(0x4856C8);
        if (v59 <= 0) {
            v26 = 0x3D0000;
        } else {
            for (;;) {
                int32_t driver = call(f_001BBEE8, 0x1C9580, v32);
                int32_t v74 = call_at(i32(i32(driver) + 0x1C), 0x1C9594, driver);
                Num r81 = f32(v74 + 0x90);
                f32(frame.sp + 0x20) = f32(v74 + 0x88);
                f32(frame.sp + 0x24) = r81;
                call(f_0013B130, 0x1C95BC, frame.sp, v38, frame.sp + 0x20);
                int32_t v87 = i32(frame.sp);
                Num r93 = f32(v87 + 0x1C) + f32(v87 + 0x18) * f32(frame.sp + 4) - (r56 + (r54 + r53 * r52));
                if (!(r93 < 0.0f)) {
                    r102 = r93 * r93;
                } else {
                    int32_t v95 = i32(v38);
                    int32_t v96 = 3;
                    if (v95 != 0) v96 = u8(v95 + 0x34);
                    Num r101 = r93 + f32(i32(v38 + 0x2C) + v96 * 4 + 0xC);
                    r102 = r101 * r101;
                }
                if (!(r102 < f32(0x4856C8))) {
                    ++v32;
                } else {
                    Num r108 = f32(self + 4);
                    Num r109 = f32(self) - f32(v74 + 0x88);
                    Num r110 = f32(self + 8);
                    f32(frame.sp) = r109;
                    Num r112 = r108 - f32(v74 + 0x8C);
                    f32(frame.sp + 4) = r112;
                    Num r114 = r110 - f32(v74 + 0x90);
                    Num r117 = r109 * r109 + r112 * r112 + r114 * r114;
                    f32(frame.sp + 8) = r114;
                    if (r117 < r64) {
                        r64 = r117;
                        v37 = v74;
                    }
                    ++v32;
                }
                if (v32 >= v59) {
                    v26 = 0x3D0000;
                    if (v37 == 0) break;
                    Num r121 = f32(v26 - 0x1438);
                    Num r125 = f32(0x4856C8);
                    Num r145 = max(0.0f, min((f32(v37 + 0x1B5C) - r121) / (f32(0x3CEBCC) - r121), 1.0f)) * max(0.0f, min((r64 - r125) / -r125, 1.0f));
                    Num r146 = r145 * f32(0x3CEBD4);
                    Num r147 = r145 * f32(0x3CEBD0);
                    if (i32(0x3CEBBC) != 0) {
                        Num r148 = -r147;
                        Num chance = call_f(f_0012F3C8, 0x1C9718, 6, r148, r147);
                        Num chance2 = call_f(f_0012F3C8, 0x1C972C, 6, r148, r147);
                        Num chance3 = call_f(f_0012F3C8, 0x1C9740, 6, r148, r147);
                        Num r169 = f32(b + 0x78);
                        f32(frame.sp + 8) = chance3;
                        f32(frame.sp) = chance;
                        f32(frame.sp + 4) = chance2;
                        f32(b + 0x78) = r169 + chance;
                        f32(b + 0x7C) = f32(b + 0x7C) + chance2;
                        f32(b + 0x80) = f32(b + 0x80) + f32(frame.sp + 8);
                    }
                    v26 = 0x3D0000;
                    if (i32(0x3CEBC0) == 0) break;
                    Num r178 = -r146;
                    Num chance4 = call_f(f_0012F3C8, 0x1C9794, 6, r178, r146);
                    Num chance5 = call_f(f_0012F3C8, 0x1C97A8, 6, r178, r146);
                    Num chance6 = call_f(f_0012F3C8, 0x1C97BC, 6, r178, r146);
                    f32(frame.sp + 0x30) = chance4;
                    Num r205 = sqrt(chance4 * chance4 + chance5 * chance5 + chance6 * chance6);
                    f32(frame.sp + 0x34) = chance5;
                    f32(frame.sp + 0x38) = chance6;
                    if (!(0.0001f < r205)) {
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
                        Num r207 = 1.0f / r205;
                        Num r209 = r207 * chance6;
                        Num r210 = r207 * chance5;
                        Num r211 = r207 * chance4;
                        Num r214 = call_f(f_0039BD68, 0x1C980C, r205);
                        Num r219 = call_f(f_0039BB28, 0x1C9818, r205);
                        Num r220 = 1.0f - r219;
                        Num r222 = r214 * r209;
                        Num r225 = r220 * r211;
                        Num r228 = r225 * r209;
                        Num r229 = r225 * r210;
                        Num r230 = r214 * r210;
                        Num r234 = r214 * r211;
                        Num r235 = r220 * r210 * r209;
                        f32(frame.sp + 0xC) = r229 - r222;
                        f32(frame.sp + 4) = r229 + r222;
                        f32(frame.sp + 8) = r228 - r230;
                        f32(frame.sp) = r220 * (r211 * r211) + r219;
                        f32(frame.sp + 0x14) = r235 + r234;
                        f32(frame.sp + 0x10) = r220 * (r210 * r210) + r219;
                        f32(frame.sp + 0x18) = r228 + r230;
                        f32(frame.sp + 0x1C) = r235 - r234;
                        f32(frame.sp + 0x20) = r220 * (r209 * r209) + r219;
                    }
                    v26 = b + 0x54;
                    Num r246 = f32(b + 0x54);
                    Num r247 = f32(frame.sp);
                    Num r248 = f32(frame.sp + 0xC);
                    Num r249 = f32(frame.sp + 0x18);
                    Num r250 = f32(frame.sp + 4);
                    Num r251 = f32(frame.sp + 0x10);
                    Num r252 = f32(frame.sp + 0x1C);
                    Num r253 = f32(v26 + 4);
                    Num r254 = f32(v26 + 8);
                    Num r255 = f32(frame.sp + 8);
                    Num r259 = f32(frame.sp + 0x14);
                    Num r263 = f32(frame.sp + 0x20);
                    Num r267 = f32(v26 + 0xC);
                    Num r268 = f32(v26 + 0x10);
                    Num r269 = f32(v26 + 0x14);
                    Num r276 = f32(v26 + 0x18);
                    Num r280 = f32(v26 + 0x1C);
                    Num r281 = f32(v26 + 0x20);
                    f32(b + 0x54) = r247 * r246 + r248 * r253 + r249 * r254;
                    f32(v26 + 0x20) = r255 * r276 + r259 * r280 + r263 * r281;
                    f32(v26 + 0xC) = r247 * r267 + r248 * r268 + r249 * r269;
                    f32(v26 + 0x18) = r247 * r276 + r248 * r280 + r249 * r281;
                    f32(v26 + 4) = r250 * r246 + r251 * r253 + r252 * r254;
                    f32(v26 + 0x10) = r250 * r267 + r251 * r268 + r252 * r269;
                    f32(v26 + 0x1C) = r250 * r276 + r251 * r280 + r252 * r281;
                    f32(v26 + 8) = r255 * r246 + r259 * r253 + r263 * r254;
                    f32(v26 + 0x14) = r255 * r267 + r259 * r268 + r263 * r269;
                    break;
                }
            }
        }
    }
    return ret(v26);
}
DECOMP_PORT(001C9490, kDiffNoResult)

static void decomp_001C99F8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v60;
    uint64_t v15 = u64(0x3FEA10 /* "fff?" */);
    uint64_t v16 = u64(0x3FEA18);
    u64(frame.sp) = u64(0x3FEA08);
    u64(frame.sp + 8) = v15;
    u64(frame.sp + 0x10) = v16;
    i32(frame.sp + 0x18) = i32(0x3FEA20);
    Num r24 = f32(frame.sp + 0xC) * 0.017453294f;
    Num r25 = f32(frame.sp + 0x10) * 0.017453294f;
    Num r29 = f32(frame.sp + 0x14) * 0.017453294f;
    Num r35 = sqrt(r24 * r24 + r25 * r25 + r29 * r29);
    f32(frame.sp + 0x44) = f32(frame.sp);
    f32(frame.sp + 0x48) = f32(frame.sp + 4);
    f32(frame.sp + 0x4C) = f32(frame.sp + 8);
    f32(frame.sp + 0x50) = r24;
    f32(frame.sp + 0x54) = r25;
    f32(frame.sp + 0x58) = r29;
    u64(self + 0x54) = u64(self + 0x88);
    u64(self + 0x5C) = u64(self + 0x90);
    u64(self + 0x64) = u64(self + 0x98);
    u64(self + 0x6C) = u64(self + 0xA0);
    u64(self + 0x74) = u64(self + 0xA8);
    u64(self + 0x7C) = u64(self + 0xB0);
    if (!(0.0001f < r35)) {
        v60 = frame.sp + 0x20;
        i32(frame.sp + 0x24) = 0;
        f32(frame.sp + 0x20) = 1.0f;
        i32(frame.sp + 0x28) = 0;
        i32(frame.sp + 0x2C) = 0;
        f32(v60 + 0x10) = 1.0f;
        i32(frame.sp + 0x34) = 0;
        i32(frame.sp + 0x38) = 0;
        i32(frame.sp + 0x3C) = 0;
        f32(v60 + 0x20) = 1.0f;
    } else {
        Num r47 = 1.0f / r35;
        Num r48 = r47 * r29;
        Num r49 = r47 * r25;
        Num r50 = r47 * r24;
        Num r53 = call_f(f_0039BD68, 0x1C9B50, r35);
        Num r58 = call_f(f_0039BB28, 0x1C9B5C, r35);
        Num r59 = 1.0f - r58;
        v60 = frame.sp + 0x20;
        Num r63 = r59 * r50;
        Num r66 = r63 * r48;
        Num r67 = r59 * r49 * r48;
        Num r68 = r53 * r50;
        Num r69 = r53 * r48;
        Num r72 = r63 * r49;
        Num r73 = r53 * r49;
        f32(frame.sp + 0x3C) = r67 - r68;
        f32(frame.sp + 0x2C) = r72 - r69;
        f32(frame.sp + 0x38) = r66 + r73;
        f32(frame.sp + 0x40) = r59 * (r48 * r48) + r58;
        f32(frame.sp + 0x20) = r59 * (r50 * r50) + r58;
        f32(frame.sp + 0x30) = r59 * (r49 * r49) + r58;
        f32(frame.sp + 0x24) = r72 + r69;
        f32(frame.sp + 0x28) = r66 - r73;
        f32(frame.sp + 0x34) = r67 + r68;
    }
    if (self + 0x78 != frame.sp + 0x44) {
        Num r111 = f32(frame.sp + 0x48);
        Num r112 = f32(frame.sp + 0x4C);
        Num r113 = f32(frame.sp + 0x44);
        f32(self + 0x78) = r113 * f32(self + 0x88) + r111 * f32(self + 0x94) + r112 * f32(self + 0xA0);
        f32(self + 0x7C) = r113 * f32(self + 0x8C) + r111 * f32(self + 0x98) + r112 * f32(self + 0xA4);
        f32(self + 0x80) = f32(frame.sp + 0x44) * f32(self + 0x90) + f32(frame.sp + 0x48) * f32(self + 0x9C) + f32(frame.sp + 0x4C) * f32(self + 0xA8);
    } else {
        Num r90 = f32(frame.sp + 0x44);
        Num r91 = f32(frame.sp + 0x48);
        Num r92 = f32(frame.sp + 0x4C);
        f32(self + 0x78) = r90 * f32(self + 0x88) + r91 * f32(self + 0x94) + r92 * f32(self + 0xA0);
        f32(self + 0x7C) = r90 * f32(self + 0x8C) + r91 * f32(self + 0x98) + r92 * f32(self + 0xA4);
        f32(self + 0x80) = r90 * f32(self + 0x90) + r91 * f32(self + 0x9C) + r92 * f32(self + 0xA8);
    }
    f32(self + 0x78) = f32(self + 0x78) + f32(self + 0xAC);
    f32(self + 0x7C) = f32(self + 0x7C) + f32(self + 0xB0);
    f32(self + 0x80) = f32(self + 0x80) + f32(self + 0xB4);
    if (self + 0x54 != v60 && self + 0x54 != self + 0x88) {
        f32(self + 0x54) = f32(self + 0x88) * f32(frame.sp + 0x20) + f32(self + 0x94) * f32(v60 + 4) + f32(self + 0xA0) * f32(v60 + 8);
        f32(self + 0x60) = f32(self + 0x88) * f32(v60 + 0xC) + f32(self + 0x94) * f32(v60 + 0x10) + f32(self + 0xA0) * f32(v60 + 0x14);
        f32(self + 0x6C) = f32(self + 0x88) * f32(v60 + 0x18) + f32(self + 0x94) * f32(v60 + 0x1C) + f32(self + 0xA0) * f32(v60 + 0x20);
        f32(self + 0x58) = f32(self + 0x8C) * f32(frame.sp + 0x20) + f32(self + 0x98) * f32(v60 + 4) + f32(self + 0xA4) * f32(v60 + 8);
        f32(self + 0x64) = f32(self + 0x8C) * f32(v60 + 0xC) + f32(self + 0x98) * f32(v60 + 0x10) + f32(self + 0xA4) * f32(v60 + 0x14);
        f32(self + 0x70) = f32(self + 0x8C) * f32(v60 + 0x18) + f32(self + 0x98) * f32(v60 + 0x1C) + f32(self + 0xA4) * f32(v60 + 0x20);
        f32(self + 0x5C) = f32(self + 0x90) * f32(frame.sp + 0x20) + f32(self + 0x9C) * f32(v60 + 4) + f32(self + 0xA8) * f32(v60 + 8);
        f32(self + 0x68) = f32(self + 0x90) * f32(v60 + 0xC) + f32(self + 0x9C) * f32(v60 + 0x10) + f32(self + 0xA8) * f32(v60 + 0x14);
        f32(self + 0x74) = f32(self + 0x90) * f32(v60 + 0x18) + f32(self + 0x9C) * f32(v60 + 0x1C) + f32(self + 0xA8) * f32(v60 + 0x20);
    } else {
        Num r226 = f32(v60 + 0x20);
        Num r227 = f32(self + 0x88);
        Num r228 = f32(self + 0x94);
        Num r229 = f32(self + 0xA0);
        Num r230 = f32(v60 + 0x18);
        Num r231 = f32(v60 + 0x1C);
        Num r232 = f32(self + 0x8C);
        Num r236 = f32(self + 0x98);
        Num r237 = f32(self + 0xA4);
        Num r238 = f32(self + 0xA8);
        Num r242 = f32(v60 + 4);
        Num r243 = f32(v60 + 8);
        Num r244 = f32(v60 + 0xC);
        Num r245 = f32(v60 + 0x10);
        Num r246 = f32(v60 + 0x14);
        Num r247 = f32(self + 0x90);
        Num r251 = f32(self + 0x9C);
        Num r255 = f32(frame.sp + 0x20);
        f32(self + 0x74) = r247 * r230 + r251 * r231 + r238 * r226;
        f32(self + 0x54) = r227 * r255 + r228 * r242 + r229 * r243;
        f32(self + 0x60) = r227 * r244 + r228 * r245 + r229 * r246;
        f32(self + 0x6C) = r227 * r230 + r228 * r231 + r229 * r226;
        f32(self + 0x58) = r232 * r255 + r236 * r242 + r237 * r243;
        f32(self + 0x64) = r232 * r244 + r236 * r245 + r237 * r246;
        f32(self + 0x70) = r232 * r230 + r236 * r231 + r237 * r226;
        f32(self + 0x5C) = r247 * r255 + r251 * r242 + r238 * r243;
        f32(self + 0x68) = r247 * r244 + r251 * r245 + r238 * r246;
    }
    f32(self + 0x84) = f32(frame.sp + 0x18) * 0.017453294f;
    return ret(self + 0xAC);
}
DECOMP_PORT(001C99F8, kDiffNoResult)

static void decomp_001C9FC0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v60;
    uint64_t v15 = u64(0x3FEA30);
    uint64_t v16 = u64(0x3FEA38);
    u64(frame.sp) = u64(0x3FEA28);
    u64(frame.sp + 8) = v15;
    u64(frame.sp + 0x10) = v16;
    i32(frame.sp + 0x18) = i32(0x3FEA40);
    Num r24 = f32(frame.sp + 0xC) * 0.017453294f;
    Num r25 = f32(frame.sp + 0x10) * 0.017453294f;
    Num r29 = f32(frame.sp + 0x14) * 0.017453294f;
    Num r35 = sqrt(r24 * r24 + r25 * r25 + r29 * r29);
    f32(frame.sp + 0x44) = f32(frame.sp);
    f32(frame.sp + 0x48) = f32(frame.sp + 4);
    f32(frame.sp + 0x4C) = f32(frame.sp + 8);
    f32(frame.sp + 0x50) = r24;
    f32(frame.sp + 0x54) = r25;
    f32(frame.sp + 0x58) = r29;
    u64(self + 0x54) = u64(self + 0x88);
    u64(self + 0x5C) = u64(self + 0x90);
    u64(self + 0x64) = u64(self + 0x98);
    u64(self + 0x6C) = u64(self + 0xA0);
    u64(self + 0x74) = u64(self + 0xA8);
    u64(self + 0x7C) = u64(self + 0xB0);
    if (!(0.0001f < r35)) {
        v60 = frame.sp + 0x20;
        i32(frame.sp + 0x24) = 0;
        f32(frame.sp + 0x20) = 1.0f;
        i32(frame.sp + 0x28) = 0;
        i32(frame.sp + 0x2C) = 0;
        f32(v60 + 0x10) = 1.0f;
        i32(frame.sp + 0x34) = 0;
        i32(frame.sp + 0x38) = 0;
        i32(frame.sp + 0x3C) = 0;
        f32(v60 + 0x20) = 1.0f;
    } else {
        Num r47 = 1.0f / r35;
        Num r48 = r47 * r29;
        Num r49 = r47 * r25;
        Num r50 = r47 * r24;
        Num r53 = call_f(f_0039BD68, 0x1CA118, r35);
        Num r58 = call_f(f_0039BB28, 0x1CA124, r35);
        Num r59 = 1.0f - r58;
        v60 = frame.sp + 0x20;
        Num r63 = r59 * r50;
        Num r66 = r63 * r48;
        Num r67 = r59 * r49 * r48;
        Num r68 = r53 * r50;
        Num r69 = r53 * r48;
        Num r72 = r63 * r49;
        Num r73 = r53 * r49;
        f32(frame.sp + 0x3C) = r67 - r68;
        f32(frame.sp + 0x2C) = r72 - r69;
        f32(frame.sp + 0x38) = r66 + r73;
        f32(frame.sp + 0x40) = r59 * (r48 * r48) + r58;
        f32(frame.sp + 0x20) = r59 * (r50 * r50) + r58;
        f32(frame.sp + 0x30) = r59 * (r49 * r49) + r58;
        f32(frame.sp + 0x24) = r72 + r69;
        f32(frame.sp + 0x28) = r66 - r73;
        f32(frame.sp + 0x34) = r67 + r68;
    }
    if (self + 0x78 != frame.sp + 0x44) {
        Num r111 = f32(frame.sp + 0x48);
        Num r112 = f32(frame.sp + 0x4C);
        Num r113 = f32(frame.sp + 0x44);
        f32(self + 0x78) = r113 * f32(self + 0x88) + r111 * f32(self + 0x94) + r112 * f32(self + 0xA0);
        f32(self + 0x7C) = r113 * f32(self + 0x8C) + r111 * f32(self + 0x98) + r112 * f32(self + 0xA4);
        f32(self + 0x80) = f32(frame.sp + 0x44) * f32(self + 0x90) + f32(frame.sp + 0x48) * f32(self + 0x9C) + f32(frame.sp + 0x4C) * f32(self + 0xA8);
    } else {
        Num r90 = f32(frame.sp + 0x44);
        Num r91 = f32(frame.sp + 0x48);
        Num r92 = f32(frame.sp + 0x4C);
        f32(self + 0x78) = r90 * f32(self + 0x88) + r91 * f32(self + 0x94) + r92 * f32(self + 0xA0);
        f32(self + 0x7C) = r90 * f32(self + 0x8C) + r91 * f32(self + 0x98) + r92 * f32(self + 0xA4);
        f32(self + 0x80) = r90 * f32(self + 0x90) + r91 * f32(self + 0x9C) + r92 * f32(self + 0xA8);
    }
    f32(self + 0x78) = f32(self + 0x78) + f32(self + 0xAC);
    f32(self + 0x7C) = f32(self + 0x7C) + f32(self + 0xB0);
    f32(self + 0x80) = f32(self + 0x80) + f32(self + 0xB4);
    if (self + 0x54 != v60 && self + 0x54 != self + 0x88) {
        f32(self + 0x54) = f32(self + 0x88) * f32(frame.sp + 0x20) + f32(self + 0x94) * f32(v60 + 4) + f32(self + 0xA0) * f32(v60 + 8);
        f32(self + 0x60) = f32(self + 0x88) * f32(v60 + 0xC) + f32(self + 0x94) * f32(v60 + 0x10) + f32(self + 0xA0) * f32(v60 + 0x14);
        f32(self + 0x6C) = f32(self + 0x88) * f32(v60 + 0x18) + f32(self + 0x94) * f32(v60 + 0x1C) + f32(self + 0xA0) * f32(v60 + 0x20);
        f32(self + 0x58) = f32(self + 0x8C) * f32(frame.sp + 0x20) + f32(self + 0x98) * f32(v60 + 4) + f32(self + 0xA4) * f32(v60 + 8);
        f32(self + 0x64) = f32(self + 0x8C) * f32(v60 + 0xC) + f32(self + 0x98) * f32(v60 + 0x10) + f32(self + 0xA4) * f32(v60 + 0x14);
        f32(self + 0x70) = f32(self + 0x8C) * f32(v60 + 0x18) + f32(self + 0x98) * f32(v60 + 0x1C) + f32(self + 0xA4) * f32(v60 + 0x20);
        f32(self + 0x5C) = f32(self + 0x90) * f32(frame.sp + 0x20) + f32(self + 0x9C) * f32(v60 + 4) + f32(self + 0xA8) * f32(v60 + 8);
        f32(self + 0x68) = f32(self + 0x90) * f32(v60 + 0xC) + f32(self + 0x9C) * f32(v60 + 0x10) + f32(self + 0xA8) * f32(v60 + 0x14);
        f32(self + 0x74) = f32(self + 0x90) * f32(v60 + 0x18) + f32(self + 0x9C) * f32(v60 + 0x1C) + f32(self + 0xA8) * f32(v60 + 0x20);
    } else {
        Num r226 = f32(v60 + 0x20);
        Num r227 = f32(self + 0x88);
        Num r228 = f32(self + 0x94);
        Num r229 = f32(self + 0xA0);
        Num r230 = f32(v60 + 0x18);
        Num r231 = f32(v60 + 0x1C);
        Num r232 = f32(self + 0x8C);
        Num r236 = f32(self + 0x98);
        Num r237 = f32(self + 0xA4);
        Num r238 = f32(self + 0xA8);
        Num r242 = f32(v60 + 4);
        Num r243 = f32(v60 + 8);
        Num r244 = f32(v60 + 0xC);
        Num r245 = f32(v60 + 0x10);
        Num r246 = f32(v60 + 0x14);
        Num r247 = f32(self + 0x90);
        Num r251 = f32(self + 0x9C);
        Num r255 = f32(frame.sp + 0x20);
        f32(self + 0x74) = r247 * r230 + r251 * r231 + r238 * r226;
        f32(self + 0x54) = r227 * r255 + r228 * r242 + r229 * r243;
        f32(self + 0x60) = r227 * r244 + r228 * r245 + r229 * r246;
        f32(self + 0x6C) = r227 * r230 + r228 * r231 + r229 * r226;
        f32(self + 0x58) = r232 * r255 + r236 * r242 + r237 * r243;
        f32(self + 0x64) = r232 * r244 + r236 * r245 + r237 * r246;
        f32(self + 0x70) = r232 * r230 + r236 * r231 + r237 * r226;
        f32(self + 0x5C) = r247 * r255 + r251 * r242 + r238 * r243;
        f32(self + 0x68) = r247 * r244 + r251 * r245 + r238 * r246;
    }
    f32(self + 0x84) = f32(frame.sp + 0x18) * 0.017453294f;
    return ret(self + 0xAC);
}
DECOMP_PORT(001C9FC0, kDiffNoResult)

static void decomp_001CA588(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v60;
    uint64_t v15 = u64(0x3FEA50);
    uint64_t v16 = u64(0x3FEA58);
    u64(frame.sp) = u64(0x3FEA48);
    u64(frame.sp + 8) = v15;
    u64(frame.sp + 0x10) = v16;
    i32(frame.sp + 0x18) = i32(0x3FEA60);
    Num r24 = f32(frame.sp + 0xC) * 0.017453294f;
    Num r25 = f32(frame.sp + 0x10) * 0.017453294f;
    Num r29 = f32(frame.sp + 0x14) * 0.017453294f;
    Num r35 = sqrt(r24 * r24 + r25 * r25 + r29 * r29);
    f32(frame.sp + 0x44) = f32(frame.sp);
    f32(frame.sp + 0x48) = f32(frame.sp + 4);
    f32(frame.sp + 0x4C) = f32(frame.sp + 8);
    f32(frame.sp + 0x50) = r24;
    f32(frame.sp + 0x54) = r25;
    f32(frame.sp + 0x58) = r29;
    u64(self + 0x54) = u64(self + 0x88);
    u64(self + 0x5C) = u64(self + 0x90);
    u64(self + 0x64) = u64(self + 0x98);
    u64(self + 0x6C) = u64(self + 0xA0);
    u64(self + 0x74) = u64(self + 0xA8);
    u64(self + 0x7C) = u64(self + 0xB0);
    if (!(0.0001f < r35)) {
        v60 = frame.sp + 0x20;
        i32(frame.sp + 0x24) = 0;
        f32(frame.sp + 0x20) = 1.0f;
        i32(frame.sp + 0x28) = 0;
        i32(frame.sp + 0x2C) = 0;
        f32(v60 + 0x10) = 1.0f;
        i32(frame.sp + 0x34) = 0;
        i32(frame.sp + 0x38) = 0;
        i32(frame.sp + 0x3C) = 0;
        f32(v60 + 0x20) = 1.0f;
    } else {
        Num r47 = 1.0f / r35;
        Num r48 = r47 * r29;
        Num r49 = r47 * r25;
        Num r50 = r47 * r24;
        Num r53 = call_f(f_0039BD68, 0x1CA6E0, r35);
        Num r58 = call_f(f_0039BB28, 0x1CA6EC, r35);
        Num r59 = 1.0f - r58;
        v60 = frame.sp + 0x20;
        Num r63 = r59 * r50;
        Num r66 = r63 * r48;
        Num r67 = r59 * r49 * r48;
        Num r68 = r53 * r50;
        Num r69 = r53 * r48;
        Num r72 = r63 * r49;
        Num r73 = r53 * r49;
        f32(frame.sp + 0x3C) = r67 - r68;
        f32(frame.sp + 0x2C) = r72 - r69;
        f32(frame.sp + 0x38) = r66 + r73;
        f32(frame.sp + 0x40) = r59 * (r48 * r48) + r58;
        f32(frame.sp + 0x20) = r59 * (r50 * r50) + r58;
        f32(frame.sp + 0x30) = r59 * (r49 * r49) + r58;
        f32(frame.sp + 0x24) = r72 + r69;
        f32(frame.sp + 0x28) = r66 - r73;
        f32(frame.sp + 0x34) = r67 + r68;
    }
    if (self + 0x78 != frame.sp + 0x44) {
        Num r111 = f32(frame.sp + 0x48);
        Num r112 = f32(frame.sp + 0x4C);
        Num r113 = f32(frame.sp + 0x44);
        f32(self + 0x78) = r113 * f32(self + 0x88) + r111 * f32(self + 0x94) + r112 * f32(self + 0xA0);
        f32(self + 0x7C) = r113 * f32(self + 0x8C) + r111 * f32(self + 0x98) + r112 * f32(self + 0xA4);
        f32(self + 0x80) = f32(frame.sp + 0x44) * f32(self + 0x90) + f32(frame.sp + 0x48) * f32(self + 0x9C) + f32(frame.sp + 0x4C) * f32(self + 0xA8);
    } else {
        Num r90 = f32(frame.sp + 0x44);
        Num r91 = f32(frame.sp + 0x48);
        Num r92 = f32(frame.sp + 0x4C);
        f32(self + 0x78) = r90 * f32(self + 0x88) + r91 * f32(self + 0x94) + r92 * f32(self + 0xA0);
        f32(self + 0x7C) = r90 * f32(self + 0x8C) + r91 * f32(self + 0x98) + r92 * f32(self + 0xA4);
        f32(self + 0x80) = r90 * f32(self + 0x90) + r91 * f32(self + 0x9C) + r92 * f32(self + 0xA8);
    }
    f32(self + 0x78) = f32(self + 0x78) + f32(self + 0xAC);
    f32(self + 0x7C) = f32(self + 0x7C) + f32(self + 0xB0);
    f32(self + 0x80) = f32(self + 0x80) + f32(self + 0xB4);
    if (self + 0x54 != v60 && self + 0x54 != self + 0x88) {
        f32(self + 0x54) = f32(self + 0x88) * f32(frame.sp + 0x20) + f32(self + 0x94) * f32(v60 + 4) + f32(self + 0xA0) * f32(v60 + 8);
        f32(self + 0x60) = f32(self + 0x88) * f32(v60 + 0xC) + f32(self + 0x94) * f32(v60 + 0x10) + f32(self + 0xA0) * f32(v60 + 0x14);
        f32(self + 0x6C) = f32(self + 0x88) * f32(v60 + 0x18) + f32(self + 0x94) * f32(v60 + 0x1C) + f32(self + 0xA0) * f32(v60 + 0x20);
        f32(self + 0x58) = f32(self + 0x8C) * f32(frame.sp + 0x20) + f32(self + 0x98) * f32(v60 + 4) + f32(self + 0xA4) * f32(v60 + 8);
        f32(self + 0x64) = f32(self + 0x8C) * f32(v60 + 0xC) + f32(self + 0x98) * f32(v60 + 0x10) + f32(self + 0xA4) * f32(v60 + 0x14);
        f32(self + 0x70) = f32(self + 0x8C) * f32(v60 + 0x18) + f32(self + 0x98) * f32(v60 + 0x1C) + f32(self + 0xA4) * f32(v60 + 0x20);
        f32(self + 0x5C) = f32(self + 0x90) * f32(frame.sp + 0x20) + f32(self + 0x9C) * f32(v60 + 4) + f32(self + 0xA8) * f32(v60 + 8);
        f32(self + 0x68) = f32(self + 0x90) * f32(v60 + 0xC) + f32(self + 0x9C) * f32(v60 + 0x10) + f32(self + 0xA8) * f32(v60 + 0x14);
        f32(self + 0x74) = f32(self + 0x90) * f32(v60 + 0x18) + f32(self + 0x9C) * f32(v60 + 0x1C) + f32(self + 0xA8) * f32(v60 + 0x20);
    } else {
        Num r226 = f32(v60 + 0x20);
        Num r227 = f32(self + 0x88);
        Num r228 = f32(self + 0x94);
        Num r229 = f32(self + 0xA0);
        Num r230 = f32(v60 + 0x18);
        Num r231 = f32(v60 + 0x1C);
        Num r232 = f32(self + 0x8C);
        Num r236 = f32(self + 0x98);
        Num r237 = f32(self + 0xA4);
        Num r238 = f32(self + 0xA8);
        Num r242 = f32(v60 + 4);
        Num r243 = f32(v60 + 8);
        Num r244 = f32(v60 + 0xC);
        Num r245 = f32(v60 + 0x10);
        Num r246 = f32(v60 + 0x14);
        Num r247 = f32(self + 0x90);
        Num r251 = f32(self + 0x9C);
        Num r255 = f32(frame.sp + 0x20);
        f32(self + 0x74) = r247 * r230 + r251 * r231 + r238 * r226;
        f32(self + 0x54) = r227 * r255 + r228 * r242 + r229 * r243;
        f32(self + 0x60) = r227 * r244 + r228 * r245 + r229 * r246;
        f32(self + 0x6C) = r227 * r230 + r228 * r231 + r229 * r226;
        f32(self + 0x58) = r232 * r255 + r236 * r242 + r237 * r243;
        f32(self + 0x64) = r232 * r244 + r236 * r245 + r237 * r246;
        f32(self + 0x70) = r232 * r230 + r236 * r231 + r237 * r226;
        f32(self + 0x5C) = r247 * r255 + r251 * r242 + r238 * r243;
        f32(self + 0x68) = r247 * r244 + r251 * r245 + r238 * r246;
    }
    f32(self + 0x84) = f32(frame.sp + 0x18) * 0.017453294f;
    return ret(self + 0xAC);
}
DECOMP_PORT(001CA588, kDiffNoResult)

static void decomp_001CAB50(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v522;
    Num r528;
    int32_t v10 = b * 0x1B8;
    i32(v10 + 0x48B554) = i32(v10 + 0x48B558);
    i32(v10 + 0x48B544) = i32(v10 + 0x48B548);
    int32_t car = call(f_00179A08, 0x1CABB4, i32(v10 + 0x48B554));
    i32(frame.sp + 0x50) = 0;
    i32(v10 + 0x48B64C) = car;
    call(f_001D10C0, 0x1CABD0, v10 + 0x48B538, frame.sp + 0x50, b);
    int32_t v42 = b * 0x50;
    Num r43 = f32(v10 + 0x48B58C);
    Num r45 = f32(v10 + 0x48B59C);
    Num r47 = f32(v10 + 0x48B5AC);
    Num r55 = r43 + r45 + r47;
    int32_t v57 = i32(v10 + 0x48B5B8);
    u64(v42 + 0x48BC3C) = u64(v10 + 0x48B5B0);
    i32(v42 + 0x48BC44) = v57;
    if (!(0.0f < r55)) {
        int32_t v80 = 0;
        if (r43 < r45) v80 = 1;
        int32_t v81 = v80 * 0x10;
        if (f32(v81 + v10 + 0x48B58C) < r47) {
            v80 = 2;
            v81 = 0x20;
        }
        int32_t v101 = v80 * 4;
        int32_t v105 = v80 * 0xC + v10 + 0x48B58C;
        int32_t v113 = modulo(v80 + 1, 3) * 4;
        int32_t v118 = modulo(v80 + 1, 3) * 0xC + v10 + 0x48B58C;
        Num r120 = f32(v113 + v105);
        int32_t v121 = modulo(modulo(v80 + 1, 3) + 1, 3) * 0xC + v10 + 0x48B58C;
        Num r124 = f32(v101 + v118);
        Num r127 = f32(v113 + v121);
        int32_t v131 = modulo(modulo(v80 + 1, 3) + 1, 3) * 4;
        Num r135 = f32(v131 + v105);
        Num r136 = f32(v101 + v121);
        Num r138 = f32(v131 + v118);
        Num r143 = sqrt(f32(v81 + v10 + 0x48B58C) - (f32(modulo(v80 + 1, 3) * 0x10 + v10 + 0x48B58C) + f32(modulo(modulo(v80 + 1, 3) + 1, 3) * 0x10 + v10 + 0x48B58C)) + 1.0f);
        Num r144 = 0.5f / r143;
        f32(v101 + v42 + 0x48BC1C) = r143 * 0.5f;
        f32(v42 + 0x48BC28) = (r138 - r127) * r144;
        f32(v113 + v42 + 0x48BC1C) = (r120 + r124) * r144;
        f32(v131 + v42 + 0x48BC1C) = (r135 + r136) * r144;
    } else {
        Num r61 = f32(v10 + 0x48B594);
        Num r63 = f32(v10 + 0x48B5A4);
        Num r67 = f32(v10 + 0x48B598);
        Num r68 = sqrt(r55 + 1.0f);
        Num r69 = f32(v10 + 0x48B5A0);
        Num r70 = f32(v10 + 0x48B5A8);
        Num r71 = f32(v10 + 0x48B590);
        Num r74 = 0.5f / r68;
        f32(v42 + 0x48BC28) = r68 * 0.5f;
        f32(v42 + 0x48BC24) = (r71 - r67) * r74;
        f32(v42 + 0x48BC1C) = (r69 - r70) * r74;
        f32(v42 + 0x48BC20) = (r63 - r61) * r74;
    }
    int32_t v162 = b * 0x30 + 0x48B478;
    int32_t v163 = b * 0x1B8 + 0x48B58C;
    uint64_t v166 = u64(self + 0x90);
    uint64_t v167 = u64(self + 0x98);
    uint64_t v168 = u64(self + 0xA0);
    u64(frame.sp) = u64(self + 0x88);
    u64(frame.sp + 8) = v166;
    u64(frame.sp + 0x10) = v167;
    u64(frame.sp + 0x18) = v168;
    uint64_t v170 = u64(self + 0xB0);
    u64(frame.sp + 0x20) = u64(self + 0xA8);
    u64(frame.sp + 0x28) = v170;
    if (frame.sp + 0x24 != v162 + 0x24) {
        f32(frame.sp + 0x24) = f32(v162 + 0x24) * f32(v163) + f32(v162 + 0x28) * f32(v163 + 0xC) + f32(v162 + 0x2C) * f32(v163 + 0x18);
        f32(frame.sp + 0x28) = f32(v162 + 0x24) * f32(v163 + 4) + f32(v162 + 0x28) * f32(v163 + 0x10) + f32(v162 + 0x2C) * f32(v163 + 0x1C);
        f32(frame.sp + 0x2C) = f32(v162 + 0x24) * f32(v163 + 8) + f32(v162 + 0x28) * f32(v163 + 0x14) + f32(v162 + 0x2C) * f32(v163 + 0x20);
    } else {
        Num r172 = f32(v162 + 0x24);
        Num r173 = f32(frame.sp + 0x28);
        Num r174 = f32(frame.sp + 0x2C);
        Num r181 = f32(v163 + 4);
        Num r182 = f32(v163 + 0x1C);
        Num r183 = f32(v163 + 0x10);
        Num r187 = f32(v163 + 8);
        Num r188 = f32(v163 + 0x14);
        Num r189 = f32(v163 + 0x20);
        f32(v162 + 0x24) = r172 * f32(v163) + r173 * f32(v163 + 0xC) + r174 * f32(v163 + 0x18);
        f32(frame.sp + 0x28) = r172 * r181 + r173 * r183 + r174 * r182;
        f32(frame.sp + 0x2C) = r172 * r187 + r173 * r188 + r174 * r189;
    }
    f32(frame.sp + 0x24) = f32(frame.sp + 0x24) + f32(v163 + 0x24);
    f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + f32(v163 + 0x28);
    f32(frame.sp + 0x2C) = f32(frame.sp + 0x2C) + f32(v163 + 0x2C);
    if (frame.sp != v162 && frame.sp != v163) {
        f32(frame.sp) = f32(v163) * f32(v162) + f32(v163 + 0xC) * f32(v162 + 4) + f32(v163 + 0x18) * f32(v162 + 8);
        f32(frame.sp + 0xC) = f32(v163) * f32(v162 + 0xC) + f32(v163 + 0xC) * f32(v162 + 0x10) + f32(v163 + 0x18) * f32(v162 + 0x14);
        f32(frame.sp + 0x18) = f32(v163) * f32(v162 + 0x18) + f32(v163 + 0xC) * f32(v162 + 0x1C) + f32(v163 + 0x18) * f32(v162 + 0x20);
        f32(frame.sp + 4) = f32(v163 + 4) * f32(v162) + f32(v163 + 0x10) * f32(v162 + 4) + f32(v163 + 0x1C) * f32(v162 + 8);
        f32(frame.sp + 0x10) = f32(v163 + 4) * f32(v162 + 0xC) + f32(v163 + 0x10) * f32(v162 + 0x10) + f32(v163 + 0x1C) * f32(v162 + 0x14);
        f32(frame.sp + 0x1C) = f32(v163 + 4) * f32(v162 + 0x18) + f32(v163 + 0x10) * f32(v162 + 0x1C) + f32(v163 + 0x1C) * f32(v162 + 0x20);
        f32(frame.sp + 8) = f32(v163 + 8) * f32(v162) + f32(v163 + 0x14) * f32(v162 + 4) + f32(v163 + 0x20) * f32(v162 + 8);
        f32(frame.sp + 0x14) = f32(v163 + 8) * f32(v162 + 0xC) + f32(v163 + 0x14) * f32(v162 + 0x10) + f32(v163 + 0x20) * f32(v162 + 0x14);
        f32(frame.sp + 0x20) = f32(v163 + 8) * f32(v162 + 0x18) + f32(v163 + 0x14) * f32(v162 + 0x1C) + f32(v163 + 0x20) * f32(v162 + 0x20);
    } else {
        Num r311 = f32(v163 + 0xC);
        Num r312 = f32(v163 + 0x18);
        Num r313 = f32(v163);
        Num r314 = f32(v162);
        Num r315 = f32(v162 + 4);
        Num r316 = f32(v162 + 8);
        Num r317 = f32(v162 + 0xC);
        Num r321 = f32(v162 + 0x10);
        Num r322 = f32(v162 + 0x14);
        Num r323 = f32(v162 + 0x20);
        Num r327 = f32(v162 + 0x18);
        Num r328 = f32(v162 + 0x1C);
        Num r332 = f32(v163 + 4);
        Num r333 = f32(v163 + 0x10);
        Num r334 = f32(v163 + 0x1C);
        Num r335 = f32(v163 + 0x20);
        Num r339 = f32(v163 + 8);
        Num r343 = f32(v163 + 0x14);
        f32(frame.sp + 0x20) = r339 * r327 + r343 * r328 + r335 * r323;
        f32(frame.sp) = r313 * r314 + r311 * r315 + r312 * r316;
        f32(frame.sp + 0xC) = r313 * r317 + r311 * r321 + r312 * r322;
        f32(frame.sp + 0x18) = r313 * r327 + r311 * r328 + r312 * r323;
        f32(frame.sp + 4) = r332 * r314 + r333 * r315 + r334 * r316;
        f32(frame.sp + 0x10) = r332 * r317 + r333 * r321 + r334 * r322;
        f32(frame.sp + 0x1C) = r332 * r327 + r333 * r328 + r334 * r323;
        f32(frame.sp + 8) = r339 * r314 + r343 * r315 + r335 * r316;
        f32(frame.sp + 0x14) = r339 * r317 + r343 * r321 + r335 * r322;
    }
    Num r356 = f32(frame.sp);
    Num r358 = f32(frame.sp + 0x10);
    int32_t v361 = b * 0x50;
    Num r362 = f32(frame.sp + 0x20);
    Num r369 = r356 + r358 + r362;
    int32_t v372 = i32(frame.sp + 0x2C);
    u64(v361 + 0x48BC48) = u64(frame.sp + 0x24);
    i32(v361 + 0x48BC50) = v372;
    Num r374 = f32(frame.sp + 8);
    if (!(0.0f < r369)) {
        int32_t v395 = 0;
        if (r356 < r358) v395 = 1;
        int32_t v396 = v395 * 0x10;
        if (f32(v396 + frame.sp) < r362) {
            v395 = 2;
            v396 = 0x20;
        }
        int32_t v416 = v395 * 4;
        int32_t v420 = v395 * 0xC + frame.sp;
        int32_t v428 = modulo(v395 + 1, 3) * 4;
        int32_t v433 = modulo(v395 + 1, 3) * 0xC + frame.sp;
        Num r435 = f32(v428 + v420);
        int32_t v436 = modulo(modulo(v395 + 1, 3) + 1, 3) * 0xC + frame.sp;
        Num r439 = f32(v416 + v433);
        Num r442 = f32(v428 + v436);
        int32_t v446 = modulo(modulo(v395 + 1, 3) + 1, 3) * 4;
        Num r450 = f32(v446 + v420);
        Num r451 = f32(v416 + v436);
        Num r453 = f32(v446 + v433);
        Num r458 = sqrt(f32(v396 + frame.sp) - (f32(modulo(v395 + 1, 3) * 0x10 + frame.sp) + f32(modulo(modulo(v395 + 1, 3) + 1, 3) * 0x10 + frame.sp)) + 1.0f);
        Num r459 = 0.5f / r458;
        f32(v416 + v361 + 0x48BC2C) = r458 * 0.5f;
        f32(v361 + 0x48BC38) = (r453 - r442) * r459;
        f32(v428 + v361 + 0x48BC2C) = (r435 + r439) * r459;
        f32(v446 + v361 + 0x48BC2C) = (r450 + r451) * r459;
    } else {
        Num r378 = f32(frame.sp + 0x18);
        Num r382 = f32(frame.sp + 0x14);
        Num r383 = sqrt(r369 + 1.0f);
        Num r384 = f32(frame.sp + 0x1C);
        Num r385 = f32(frame.sp + 4);
        Num r386 = f32(frame.sp + 0xC);
        Num r389 = 0.5f / r383;
        f32(v361 + 0x48BC38) = r383 * 0.5f;
        f32(v361 + 0x48BC34) = (r385 - r386) * r389;
        f32(v361 + 0x48BC2C) = (r382 - r384) * r389;
        f32(v361 + 0x48BC30) = (r378 - r374) * r389;
    }
    Num r473 = f32(b * 0x50 + 0x48BC58);
    if (!(0.0f <= call_f(f_001D3A98, 0x1CB3BC, b))) {
        uint64_t v556 = u64(frame.sp + 8);
        uint64_t v557 = u64(frame.sp + 0x10);
        uint64_t v558 = u64(frame.sp + 0x18);
        u64(self + 0x54) = u64(frame.sp);
        u64(self + 0x5C) = v556;
        u64(self + 0x64) = v557;
        u64(self + 0x6C) = v558;
        uint64_t v560 = u64(frame.sp + 0x28);
        u64(self + 0x74) = u64(frame.sp + 0x20);
        u64(self + 0x7C) = v560;
        f32(self + 0x84) = r473;
    } else {
        call(f_001C39B0, 0x1CB3D8, self + 0x54, self + 0x84, b);
        Num r487 = call_f(f_001D3A98, 0x1CB3E0, b);
        Num r490 = -1.0f;
        if (!(r487 < -1.0f)) {
            r490 = 1.0f;
            if (!(1.0f < r487)) {
                Num r495 = r487 * r487;
                if (!(0.0f < r487)) {
                    r490 = r495 * (r487 * -2.0f) - r487 * (r487 * 3.0f);
                } else {
                    r490 = r495 * (r487 * -2.0f) + r487 * (r487 * 3.0f);
                }
            }
        }
        if (!(r490 < 0.5f)) {
            v522 = self + 0x78;
            r528 = (max(0.0f, min((r490 - 0.5f) / 0.5f, 1.0f)) + -1.0f) * 3.0f;
            f32(self + 0x78) = f32(self + 0x78) + f32(self + 0x6C) * r528;
        } else {
            v522 = self + 0x78;
            r528 = -max(0.0f, min(r490 / 0.5f, 1.0f)) * 3.0f;
            f32(self + 0x78) = f32(self + 0x78) + f32(self + 0x6C) * r528;
        }
        f32(v522 + 4) = f32(v522 + 4) + f32(self + 0x70) * r528;
        f32(v522 + 8) = f32(v522 + 8) + f32(self + 0x74) * r528;
    }
    int32_t v565 = i32(self + 0x80);
    u64(frame.sp + 0x40) = u64(self + 0x78);
    i32(frame.sp + 0x48) = v565;
    int32_t v567 = call(f_00212500, 0x1CB5E8, self + 0x1B4, frame.sp + 0x40, frame.sp + 0x30, frame.sp + 0x54);
    if (v567 != 0) {
        Num r576 = f32(frame.sp + 0x44) + 0.55f;
        if (f32(self + 0x7C) < r576) f32(self + 0x7C) = r576;
    }
    return ret(v567);
}
DECOMP_PORT(001CAB50, kDiffNoResult)

static void decomp_001CB640(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    int32_t v82;
    u64(self + 0x54) = u64(self + 0x88);
    u64(self + 0x5C) = u64(self + 0x90);
    u64(self + 0x64) = u64(self + 0x98);
    u64(self + 0x6C) = u64(self + 0xA0);
    u64(self + 0x74) = u64(self + 0xA8);
    u64(self + 0x7C) = u64(self + 0xB0);
    uint64_t v21 = u64(0x3FEA70);
    uint64_t v22 = u64(0x3FEA78);
    u64(frame.sp) = u64(0x3FEA68);
    u64(frame.sp + 8) = v21;
    u64(frame.sp + 0x10) = v22;
    i32(frame.sp + 0x18) = i32(0x3FEA80);
    int32_t v25 = i32(self + 0xB4);
    u64(frame.sp + 0x74) = u64(self + 0xAC);
    i32(frame.sp + 0x7C) = v25;
    int32_t v27 = i32(self + 0xA8);
    u64(frame.sp + 0x68) = u64(self + 0xA0);
    i32(frame.sp + 0x70) = v27;
    Num r34 = f32(frame.sp + 0xC) * 0.017453294f;
    Num r37 = f32(frame.sp + 0x10) * 0.017453294f;
    Num r38 = f32(frame.sp + 0x14) * 0.017453294f;
    i32(frame.sp + 0x64) = 0;
    f32(frame.sp + 0x60) = 1.0f;
    i32(frame.sp + 0x5C) = 0;
    Num r42 = sqrt(r34 * r34 + r37 * r37 + r38 * r38);
    Num r43 = f32(frame.sp + 0x70);
    Num r45 = f32(frame.sp + 0x6C);
    Num r46 = f32(frame.sp + 0x64);
    Num r47 = f32(frame.sp + 0x68);
    Num r49 = 1.0f * r43 - r46 * r45;
    Num r50 = f32(frame.sp + 0x5C);
    Num r52 = r50 * r45 - 1.0f * r47;
    Num r55 = r46 * r47 - r50 * r43;
    f32(frame.sp + 0x5C) = r45 * r52 - r43 * r55;
    f32(frame.sp + 0x60) = r43 * r49 - r47 * r52;
    f32(frame.sp + 0x64) = r47 * r55 - r45 * r49;
    f32(frame.sp + 0x44) = f32(frame.sp);
    f32(frame.sp + 0x48) = f32(frame.sp + 4);
    f32(frame.sp + 0x4C) = f32(frame.sp + 8);
    f32(frame.sp + 0x50) = r49;
    f32(frame.sp + 0x54) = r55;
    f32(frame.sp + 0x58) = r52;
    f32(frame.sp + 0x80) = r34;
    f32(frame.sp + 0x84) = r37;
    f32(frame.sp + 0x88) = r38;
    if (!(0.0001f < r42)) {
        v82 = frame.sp + 0x20;
        f32(frame.sp + 0x20) = 1.0f;
        f32(frame.sp + 0x24) = r46;
        f32(frame.sp + 0x28) = r46;
        f32(frame.sp + 0x2C) = r46;
        f32(v82 + 0x10) = 1.0f;
        f32(frame.sp + 0x3C) = r46;
        f32(frame.sp + 0x34) = r46;
        f32(frame.sp + 0x38) = r46;
        f32(v82 + 0x20) = 1.0f;
    } else {
        Num r68 = 1.0f / r42;
        Num r70 = r68 * r38;
        Num r71 = r68 * r37;
        Num r72 = r68 * r34;
        Num r75 = call_f(f_0039BD68, 0x1CB830, r42);
        Num r80 = call_f(f_0039BB28, 0x1CB83C, r42);
        Num r81 = 1.0f - r80;
        v82 = frame.sp + 0x20;
        Num r85 = r81 * r72;
        Num r88 = r85 * r70;
        Num r89 = r81 * r71 * r70;
        Num r90 = r75 * r72;
        Num r91 = r75 * r70;
        Num r94 = r85 * r71;
        Num r95 = r75 * r71;
        f32(frame.sp + 0x3C) = r89 - r90;
        f32(frame.sp + 0x2C) = r94 - r91;
        f32(frame.sp + 0x38) = r88 + r95;
        f32(frame.sp + 0x40) = r81 * (r70 * r70) + r80;
        f32(frame.sp + 0x20) = r81 * (r72 * r72) + r80;
        f32(frame.sp + 0x30) = r81 * (r71 * r71) + r80;
        f32(frame.sp + 0x24) = r94 + r91;
        f32(frame.sp + 0x28) = r88 - r95;
        f32(frame.sp + 0x34) = r89 + r90;
    }
    if (self + 0x78 != frame.sp + 0x44) {
        Num r131 = f32(frame.sp + 0x4C);
        Num r132 = f32(frame.sp + 0x44);
        Num r133 = f32(frame.sp + 0x48);
        Num r140 = f32(frame.sp + 0x54);
        Num r141 = f32(frame.sp + 0x60);
        Num r142 = f32(frame.sp + 0x6C);
        f32(self + 0x78) = r132 * f32(frame.sp + 0x50) + r133 * f32(frame.sp + 0x5C) + r131 * f32(frame.sp + 0x68);
        f32(self + 0x7C) = r132 * r140 + r133 * r141 + r131 * r142;
        f32(self + 0x80) = f32(frame.sp + 0x44) * f32(frame.sp + 0x58) + f32(frame.sp + 0x48) * f32(frame.sp + 0x64) + f32(frame.sp + 0x4C) * f32(frame.sp + 0x70);
    } else {
        Num r110 = f32(frame.sp + 0x44);
        Num r111 = f32(frame.sp + 0x48);
        Num r112 = f32(frame.sp + 0x4C);
        Num r119 = f32(frame.sp + 0x54);
        Num r120 = f32(frame.sp + 0x6C);
        Num r121 = f32(frame.sp + 0x60);
        Num r125 = f32(frame.sp + 0x58);
        Num r126 = f32(frame.sp + 0x64);
        Num r127 = f32(frame.sp + 0x70);
        f32(self + 0x78) = r110 * f32(frame.sp + 0x50) + r111 * f32(frame.sp + 0x5C) + r112 * f32(frame.sp + 0x68);
        f32(self + 0x7C) = r110 * r119 + r111 * r121 + r112 * r120;
        f32(self + 0x80) = r110 * r125 + r111 * r126 + r112 * r127;
    }
    Num r157 = f32(frame.sp + 0x74);
    f32(self + 0x7C) = f32(self + 0x7C) + f32(frame.sp + 0x78);
    Num r162 = f32(frame.sp + 0x7C);
    f32(self + 0x78) = f32(self + 0x78) + r157;
    f32(self + 0x80) = f32(self + 0x80) + r162;
    if (self + 0x54 != v82 && self + 0x54 != frame.sp + 0x50) {
        Num r164 = f32(frame.sp + 0x5C);
        Num r165 = f32(frame.sp + 0x68);
        Num r166 = f32(frame.sp + 0x50);
        f32(self + 0x54) = r166 * f32(frame.sp + 0x20) + r164 * f32(v82 + 4) + r165 * f32(v82 + 8);
        f32(self + 0x60) = r166 * f32(v82 + 0xC) + r164 * f32(v82 + 0x10) + r165 * f32(v82 + 0x14);
        f32(self + 0x6C) = f32(frame.sp + 0x50) * f32(v82 + 0x18) + f32(frame.sp + 0x5C) * f32(v82 + 0x1C) + f32(frame.sp + 0x68) * f32(v82 + 0x20);
        f32(self + 0x58) = f32(frame.sp + 0x54) * f32(frame.sp + 0x20) + f32(frame.sp + 0x60) * f32(v82 + 4) + f32(frame.sp + 0x6C) * f32(v82 + 8);
        f32(self + 0x64) = f32(frame.sp + 0x54) * f32(v82 + 0xC) + f32(frame.sp + 0x60) * f32(v82 + 0x10) + f32(frame.sp + 0x6C) * f32(v82 + 0x14);
        f32(self + 0x70) = f32(frame.sp + 0x54) * f32(v82 + 0x18) + f32(frame.sp + 0x60) * f32(v82 + 0x1C) + f32(frame.sp + 0x6C) * f32(v82 + 0x20);
        f32(self + 0x5C) = f32(frame.sp + 0x58) * f32(frame.sp + 0x20) + f32(frame.sp + 0x64) * f32(v82 + 4) + f32(frame.sp + 0x70) * f32(v82 + 8);
        f32(self + 0x68) = f32(frame.sp + 0x58) * f32(v82 + 0xC) + f32(frame.sp + 0x64) * f32(v82 + 0x10) + f32(frame.sp + 0x70) * f32(v82 + 0x14);
        f32(self + 0x74) = f32(frame.sp + 0x58) * f32(v82 + 0x18) + f32(frame.sp + 0x64) * f32(v82 + 0x1C) + f32(frame.sp + 0x70) * f32(v82 + 0x20);
    } else {
        Num r242 = f32(frame.sp + 0x5C);
        Num r243 = f32(frame.sp + 0x68);
        Num r244 = f32(v82 + 0x20);
        Num r245 = f32(v82 + 4);
        Num r246 = f32(v82 + 8);
        Num r247 = f32(v82 + 0x18);
        Num r248 = f32(v82 + 0x1C);
        Num r249 = f32(frame.sp + 0x50);
        Num r250 = f32(frame.sp + 0x20);
        Num r254 = f32(v82 + 0xC);
        Num r258 = f32(v82 + 0x10);
        Num r259 = f32(v82 + 0x14);
        Num r260 = f32(frame.sp + 0x54);
        Num r264 = f32(frame.sp + 0x60);
        Num r265 = f32(frame.sp + 0x6C);
        Num r266 = f32(frame.sp + 0x70);
        Num r270 = f32(frame.sp + 0x58);
        Num r274 = f32(frame.sp + 0x64);
        f32(self + 0x74) = r270 * r247 + r274 * r248 + r266 * r244;
        f32(self + 0x54) = r249 * r250 + r242 * r245 + r243 * r246;
        f32(self + 0x60) = r249 * r254 + r242 * r258 + r243 * r259;
        f32(self + 0x6C) = r249 * r247 + r242 * r248 + r243 * r244;
        f32(self + 0x58) = r260 * r250 + r264 * r245 + r265 * r246;
        f32(self + 0x64) = r260 * r254 + r264 * r258 + r265 * r259;
        f32(self + 0x70) = r260 * r247 + r264 * r248 + r265 * r244;
        f32(self + 0x5C) = r270 * r250 + r274 * r245 + r266 * r246;
        f32(self + 0x68) = r270 * r254 + r274 * r258 + r266 * r259;
    }
    f32(self + 0x84) = f32(frame.sp + 0x18) * 0.017453294f;
    return ret(frame.sp + 0x50);
}
DECOMP_PORT(001CB640, kDiffNoResult)

static void decomp_001CBC88(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r256;
    Num r257;
    Num r258;
    Num r259;
    Num r260;
    Num r261;
    Num r262;
    Num r263;
    Num r139;
    Num r140;
    Num r141;
    Num r267;
    Num r271;
    Num r272;
    Num r276;
    int32_t v21;
    Num r277;
    Num r278;
    Num r282;
    Num r286;
    int32_t v35;
    int32_t v36;
    int32_t v164;
    int32_t v305;
    Num r182;
    Num r57;
    Num r58;
    int32_t v317;
    int32_t v318;
    int32_t v319;
    Num r62;
    int32_t v64;
    Num r68;
    int32_t v325;
    int32_t v326;
    Num r73;
    Num r74;
    Num r75;
    Num r76;
    Num r79;
    Num r84;
    Num r85;
    Num r87;
    Num r90;
    Num r93;
    Num r94;
    Num r95;
    Num r99;
    Num r100;
    Num r118;
    Num r119;
    Num r120;
    Num r254;
    Num r255;
    v21 = b * 0x14 + 0x3CF0D0;
    v35 = (i32(v21 + 4) + i32(v21 + 0xC)) * 0x2C + 0x3CE9E0;
    v36 = i32(v35);
    if ((uint32_t)v36 < (uint32_t)0x21) {
        if (v36 == 0) {
            v164 = call(f_001C4318, 0x1CC270, self);
            return ret(v164);
        }
        if (v36 == 2) {
            v164 = call(f_001C5160, 0x1CC280, self);
            return ret(v164);
        }
        if (v36 == 4 || v36 == 5 || v36 == 7) {
            v305 = call(f_001D43F0, 0x1CC290, i32(self));
            if (v305 == 6) {
                v326 = i32(v21 + 8);
            } else if (v305 == 0) {
                v326 = i32(v21 + 8);
            } else {
                if (v305 != b) {
                    v317 = i32(v35);
                    v318 = self;
                    v319 = v305 * 0x14 + 0x3CF0D0;
                    v325 = (i32(v319 + 4) + i32(v319 + 0xC)) * 0x2C;
                    goto L1CC314;
                }
                v326 = i32(v21 + 8);
            }
            v318 = self;
            v317 = i32(v35);
            v325 = (i32(v21 + 4) + modulo(i32(v21 + 0xC) + v326 - 1, v326)) * 0x2C;
L1CC314:
            v164 = call(f_001C5800, 0x1CC320, v317, i32(v325 + 0x3CE9E0), v318);
            return ret(v164);
        }
        if (v36 == 0x20) {
            u64(self + 0x54) = u64(self + 0x88);
            u64(self + 0x5C) = u64(self + 0x90);
            u64(self + 0x64) = u64(self + 0x98);
            u64(self + 0x6C) = u64(self + 0xA0);
            u64(self + 0x74) = u64(self + 0xA8);
            u64(self + 0x7C) = u64(self + 0xB0);
            r57 = f32(v35 + 0x14) * 0.017453294f;
            r58 = f32(v35 + 0x18) * 0.017453294f;
            r62 = f32(v35 + 0x1C) * 0.017453294f;
            v64 = i32(v35 + 0x10);
            u64(frame.sp + 0x24) = u64(v35 + 8);
            i32(frame.sp + 0x2C) = v64;
            f32(frame.sp + 0x30) = r57;
            r68 = sqrt(r57 * r57 + r58 * r58 + r62 * r62);
            f32(frame.sp + 0x34) = r58;
            f32(frame.sp + 0x38) = r62;
            if (!(0.0001f < r68)) {
                i32(frame.sp + 4) = 0;
                f32(frame.sp + 0x20) = 1.0f;
                f32(frame.sp) = 1.0f;
                i32(frame.sp + 8) = 0;
                i32(frame.sp + 0xC) = 0;
                f32(frame.sp + 0x10) = 1.0f;
                i32(frame.sp + 0x14) = 0;
                i32(frame.sp + 0x18) = 0;
                i32(frame.sp + 0x1C) = 0;
            } else {
                r73 = 1.0f / r68;
                r74 = r73 * r62;
                r75 = r73 * r58;
                r76 = r73 * r57;
                r79 = call_f(f_0039BD68, 0x1CBE18, r68);
                r84 = call_f(f_0039BB28, 0x1CBE24, r68);
                r85 = 1.0f - r84;
                r87 = r79 * r74;
                r90 = r85 * r76;
                r93 = r90 * r74;
                r94 = r90 * r75;
                r95 = r79 * r75;
                r99 = r79 * r76;
                r100 = r85 * r75 * r74;
                f32(frame.sp + 0xC) = r94 - r87;
                f32(frame.sp + 4) = r94 + r87;
                f32(frame.sp + 8) = r93 - r95;
                f32(frame.sp) = r85 * (r76 * r76) + r84;
                f32(frame.sp + 0x14) = r100 + r99;
                f32(frame.sp + 0x10) = r85 * (r75 * r75) + r84;
                f32(frame.sp + 0x18) = r93 + r95;
                f32(frame.sp + 0x1C) = r100 - r99;
                f32(frame.sp + 0x20) = r85 * (r74 * r74) + r84;
            }
            if (self + 0x78 != frame.sp + 0x24) {
                r139 = f32(frame.sp + 0x28);
                r140 = f32(frame.sp + 0x2C);
                r141 = f32(frame.sp + 0x24);
                f32(self + 0x78) = r141 * f32(self + 0x88) + r139 * f32(self + 0x94) + r140 * f32(self + 0xA0);
                f32(self + 0x7C) = r141 * f32(self + 0x8C) + r139 * f32(self + 0x98) + r140 * f32(self + 0xA4);
                f32(self + 0x80) = f32(frame.sp + 0x24) * f32(self + 0x90) + f32(frame.sp + 0x28) * f32(self + 0x9C) + f32(frame.sp + 0x2C) * f32(self + 0xA8);
            } else {
                r118 = f32(self + 0x78);
                r119 = f32(self + 0x7C);
                r120 = f32(self + 0x80);
                f32(self + 0x78) = r118 * f32(self + 0x88) + r119 * f32(self + 0x94) + r120 * f32(self + 0xA0);
                f32(self + 0x7C) = r118 * f32(self + 0x8C) + r119 * f32(self + 0x98) + r120 * f32(self + 0xA4);
                f32(self + 0x80) = r118 * f32(self + 0x90) + r119 * f32(self + 0x9C) + r120 * f32(self + 0xA8);
            }
            v164 = self + 0xAC;
            f32(self + 0x78) = f32(self + 0x78) + f32(self + 0xAC);
            f32(self + 0x7C) = f32(self + 0x7C) + f32(v164 + 4);
            f32(self + 0x80) = f32(self + 0x80) + f32(v164 + 8);
            if (self + 0x54 != frame.sp && self + 0x54 != self + 0x88) {
                r182 = f32(frame.sp + 0xC);
                f32(self + 0x54) = f32(self + 0x88) * f32(frame.sp) + f32(self + 0x94) * f32(frame.sp + 4) + f32(self + 0xA0) * f32(frame.sp + 8);
                f32(self + 0x60) = f32(self + 0x88) * r182 + f32(self + 0x94) * f32(frame.sp + 0x10) + f32(self + 0xA0) * f32(frame.sp + 0x14);
                f32(self + 0x6C) = f32(self + 0x88) * f32(frame.sp + 0x18) + f32(self + 0x94) * f32(frame.sp + 0x1C) + f32(self + 0xA0) * f32(frame.sp + 0x20);
                f32(self + 0x58) = f32(self + 0x8C) * f32(frame.sp) + f32(self + 0x98) * f32(frame.sp + 4) + f32(self + 0xA4) * f32(frame.sp + 8);
                f32(self + 0x64) = f32(self + 0x8C) * f32(frame.sp + 0xC) + f32(self + 0x98) * f32(frame.sp + 0x10) + f32(self + 0xA4) * f32(frame.sp + 0x14);
                f32(self + 0x70) = f32(self + 0x8C) * f32(frame.sp + 0x18) + f32(self + 0x98) * f32(frame.sp + 0x1C) + f32(self + 0xA4) * f32(frame.sp + 0x20);
                f32(self + 0x5C) = f32(self + 0x90) * f32(frame.sp) + f32(self + 0x9C) * f32(frame.sp + 4) + f32(self + 0xA8) * f32(frame.sp + 8);
                f32(self + 0x68) = f32(self + 0x90) * f32(frame.sp + 0xC) + f32(self + 0x9C) * f32(frame.sp + 0x10) + f32(self + 0xA8) * f32(frame.sp + 0x14);
                f32(self + 0x74) = f32(self + 0x90) * f32(frame.sp + 0x18) + f32(self + 0x9C) * f32(frame.sp + 0x1C) + f32(self + 0xA8) * f32(frame.sp + 0x20);
            } else {
                r254 = f32(frame.sp + 4);
                r255 = f32(frame.sp + 8);
                r256 = f32(self + 0xA8);
                r257 = f32(self + 0x88);
                r258 = f32(self + 0x94);
                r259 = f32(self + 0xA0);
                r260 = f32(self + 0x90);
                r261 = f32(self + 0x9C);
                r262 = f32(frame.sp);
                r263 = f32(self + 0x8C);
                r267 = f32(self + 0x98);
                r271 = f32(self + 0xA4);
                r272 = f32(frame.sp + 0xC);
                r276 = f32(frame.sp + 0x10);
                r277 = f32(frame.sp + 0x14);
                r278 = f32(frame.sp + 0x20);
                r282 = f32(frame.sp + 0x18);
                r286 = f32(frame.sp + 0x1C);
                f32(self + 0x74) = r260 * r282 + r261 * r286 + r256 * r278;
                f32(self + 0x54) = r257 * r262 + r258 * r254 + r259 * r255;
                f32(self + 0x60) = r257 * r272 + r258 * r276 + r259 * r277;
                f32(self + 0x6C) = r257 * r282 + r258 * r286 + r259 * r278;
                f32(self + 0x58) = r263 * r262 + r267 * r254 + r271 * r255;
                f32(self + 0x64) = r263 * r272 + r267 * r276 + r271 * r277;
                f32(self + 0x70) = r263 * r282 + r267 * r286 + r271 * r278;
                f32(self + 0x5C) = r260 * r262 + r261 * r254 + r256 * r255;
                f32(self + 0x68) = r260 * r272 + r261 * r276 + r256 * r277;
            }
            f32(self + 0x84) = f32(v35 + 0x20) * 0.017453294f;
            return ret(v164);
        }
    }
    call(f_00331E48, 0x1CC338, 0x3FEA88 /* "camera_car: unexpected camera type %d" */, i32(v35), 0x2C);
    v164 = call(f_001C57F0, 0x1CC344, 4, self);
    return ret(v164);
}
DECOMP_PORT(001CBC88, kDiffNoResult)

static void decomp_001CC380(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r513;
    Num r515;
    Num r516;
    Num r517;
    Num r521;
    Num r524;
    int32_t v16;
    Num r530;
    int32_t v20;
    int32_t v24;
    int32_t v25;
    int32_t v28;
    int32_t v29;
    int32_t v542;
    int32_t v544;
    int32_t v36;
    Num r566;
    Num r567;
    int32_t v56;
    Num r568;
    int32_t v62;
    int32_t v69;
    int32_t v75;
    Num r587;
    Num r588;
    Num r589;
    int32_t v88;
    int32_t v95;
    Num r100;
    Num r102;
    Num r104;
    Num r105;
    int32_t v107;
    int32_t v108;
    int32_t v113;
    Num r631;
    Num r120;
    Num r121;
    int32_t v124;
    int32_t v125;
    int32_t v130;
    Num r144;
    Num r147;
    Num r166;
    Num r168;
    Num r171;
    Num r178;
    Num r179;
    int32_t v184;
    Num r185;
    Num r186;
    Num r188;
    Num r703;
    Num r704;
    Num r705;
    Num r706;
    Num r195;
    Num r196;
    Num r707;
    Num r708;
    Num r709;
    Num r710;
    int32_t v201;
    Num r202;
    Num r711;
    Num r712;
    Num r716;
    int32_t v208;
    Num r720;
    Num r721;
    int32_t v213;
    Num r725;
    Num r726;
    int32_t v216;
    int32_t v217;
    Num r727;
    Num r731;
    Num r735;
    int32_t v226;
    int32_t v230;
    Num r239;
    uint64_t v750;
    Num r241;
    uint64_t v751;
    Num r243;
    uint64_t v753;
    Num r245;
    Num r246;
    uint64_t v754;
    Num r249;
    Num r252;
    Num r253;
    Num r259;
    int32_t v266;
    int32_t v269;
    int32_t v273;
    Num r278;
    Num r281;
    Num r282;
    Num r802;
    Num r291;
    Num r292;
    uint64_t v812;
    uint64_t v813;
    uint64_t v815;
    uint64_t v816;
    Num r306;
    Num r308;
    Num r311;
    Num r328;
    Num r333;
    int32_t v334;
    int32_t v338;
    Num r350;
    Num r352;
    Num r356;
    Num r363;
    Num r364;
    Num r365;
    Num r366;
    Num r373;
    int32_t v388;
    Num r439;
    Num r443;
    Num r446;
    Num r449;
    Num r453;
    Num r456;
    Num r509;
    v16 = i32(i32(b + 0x114) + 0x260);
    v20 = call_at(i32(i32(v16) + 0x18), 0x1CC3C8, v16, b);
    v24 = i32(v20);
    v25 = 3;
    if (v24 == 0) {
        v28 = v25 < 2;
    } else {
        v25 = u8(v24 + 0x34);
        v28 = v25 < 2;
        if (v25 == 1) {
            v29 = 0;
            goto L1CC44C;
        }
    }
    if (v28 == 0) {
        if (v25 == 2) {
            v29 = 1;
            goto L1CC44C;
        }
        v36 = i32(0x48564C);
    } else {
        if (v25 == 0) goto L1CC440;
        v36 = i32(0x48564C);
    }
    if (v36 == 0) {
        i32(0x48564C) = 1;
        call(f_00331E48, 0x1CC440, 0x3FEB38, 0x3FEB40 /* "PhysCam warning: car pit mode is invalid" */);
    }
L1CC440:
    v29 = i32(0x3CF0DC) + 2;
L1CC44C:
    call(f_00211150, 0x1CC454);
    if (i32(0x48D28C) < 2) {
        f32(b + 0x78) = (to_float(to_int(f32(b + 0xAC) * 0.009995902f + 50.0f + 0.5f)) - 50.0f) * 100.041f;
        f32(b + 0x80) = (to_float(to_int(f32(b + 0xB4) * 0.009995902f + 50.0f + 0.5f)) - 50.0f) * 100.041f;
        call(f_00212778, 0x1CD34C, b + 0x1B4);
        if (call(f_00212600, 0x1CD358, b + 0x1B4, b + 0x78) != 0) {
            r802 = f32(b + 0x7C);
        } else {
            f32(b + 0x7C) = call_f(f_002126C0, 0x1CD370, b + 0x1B4, Num(f32(b + 0xAC)), Num(f32(b + 0xB4)));
            r802 = f32(b + 0x7C);
        }
        f32(b + 0x7C) = r802 + 1.5f;
        call(f_001C9290, 0x1CD394, b);
        v542 = 0x3D0000;
        v812 = u64(b + 0x5C);
        v813 = u64(b + 0x64);
        u64(0x3CE988) = u64(b + 0x54);
        u64(0x3CE990) = v812;
        u64(0x3CE998) = v813;
        v815 = u64(b + 0x74);
        v816 = u64(b + 0x7C);
        u64(0x3CE9A0) = u64(b + 0x6C);
        u64(0x3CE9A8) = v815;
        u64(0x3CE9B0) = v816;
    } else {
        v56 = 0;
        if (self != 9) {
            v62 = -1;
        } else {
            v62 = call(f_001CF9C0, 0x1CC480, i32(b + 0x114), v29);
            if (v62 >= 0) {
                i32(b + 0x120) = v62;
                if (v62 != i32(b + 0x124)) {
                    v69 = v62 * 0x60;
                    i32(b + 0x124) = v62;
                    v56 = 1;
                    v75 = call(f_0012F470, 0x1CC4C4, 6, 0, i32(v69 + 0x485AB0));
                    i32(b + 0x11C) = i32(v69 + v75 * 4 + 0x485A70);
                }
                if (v62 >= 0) {
                    v88 = i32(b + 0x11C) * 0x64 + 0x486658;
                    if (i32(v88 + 0x1C) != 0) {
                        v95 = v62 * 0x1C;
                        if (i32(0x3CEC10) == 0) {
                            v208 = i32(v88 + 0x2C);
                            u64(v88) = u64(v88 + 0x24);
                            i32(v88 + 8) = v208;
                            u64(v88 + 0xC) = u64(v88 + 0x3C);
                            i32(v88 + 0x14) = i32(v88 + 0x44);
                            f32(v88 + 0x18) = f32(v88 + 0x54);
                        } else {
                            r100 = f32(v95 + 0x4856DC);
                            r102 = f32(v95 + 0x4856E0);
                            r104 = 0.0f;
                            r105 = f32(0x3CEC14);
                            if (r102 <= r100) {
                                v107 = i32(v20);
                                if (!(r100 <= r105)) {
                                    v113 = 3;
                                    if (v107 != 0) v113 = u8(v107 + 0x34);
                                    r100 -= f32(i32(v20 + 0x2C) + v113 * 4 + 0xC);
                                } else {
                                    v108 = 3;
                                    if (v107 != 0) v108 = u8(v107 + 0x34);
                                    r102 += f32(i32(v20 + 0x2C) + v108 * 4 + 0xC);
                                }
                            }
                            if (!(r100 <= r105)) {
                                r120 = f32(v95 + 0x4856E8);
                            } else {
                                if (r105 <= r102) {
                                    r121 = r102 - r100;
                                    goto L1CC640;
                                }
                                r120 = f32(v95 + 0x4856E8);
                            }
                            r100 = f32(v95 + 0x4856E4);
                            if (r120 <= r100) {
                                v124 = i32(v20);
                                if (!(r100 <= r105)) {
                                    v130 = 3;
                                    if (v124 != 0) v130 = u8(v124 + 0x34);
                                    r100 -= f32(i32(v20 + 0x2C) + v130 * 4 + 0xC);
                                } else {
                                    v125 = 3;
                                    if (v124 != 0) v125 = u8(v124 + 0x34);
                                    r120 += f32(i32(v20 + 0x2C) + v125 * 4 + 0xC);
                                }
                            }
                            if (!(r100 <= r105) || !(r105 <= r120)) goto L1CC648;
                            r121 = r120 - r100;
L1CC640:
                            r104 = (r105 - r100) / r121;
L1CC648:
                            if (r104 < -1.0f) {
                                r144 = -1.0f;
                            } else if (!(1.0f < r104)) {
                                r147 = r104 * r104;
                                if (!(0.0f < r104)) {
                                    r144 = r147 * (r104 * -2.0f) - r104 * (r104 * 3.0f);
                                } else {
                                    r144 = r147 * (r104 * -2.0f) + r104 * (r104 * 3.0f);
                                }
                            } else {
                                r144 = 1.0f;
                            }
                            r166 = f32(v88 + 0x2C);
                            r168 = f32(v88 + 0x28);
                            r171 = f32(v88 + 0x24);
                            r178 = (f32(v88 + 0x34) - r168) * r144;
                            r179 = (f32(v88 + 0x30) - r171) * r144;
                            f32(frame.sp + 8) = r166 + (f32(v88 + 0x38) - r166) * r144;
                            f32(frame.sp + 4) = r168 + r178;
                            f32(frame.sp) = r171 + r179;
                            v184 = i32(frame.sp + 8);
                            u64(v88) = u64(frame.sp);
                            i32(v88 + 8) = v184;
                            r185 = f32(v88 + 0x44);
                            r186 = f32(v88 + 0x40);
                            r188 = f32(v88 + 0x3C);
                            r195 = (f32(v88 + 0x4C) - r186) * r144;
                            r196 = (f32(v88 + 0x48) - r188) * r144;
                            f32(frame.sp + 8) = r185 + (f32(v88 + 0x50) - r185) * r144;
                            f32(frame.sp + 4) = r186 + r195;
                            f32(frame.sp) = r188 + r196;
                            v201 = i32(frame.sp + 8);
                            u64(v88 + 0xC) = u64(frame.sp);
                            i32(v88 + 0x14) = v201;
                            r202 = f32(v88 + 0x54);
                            f32(v88 + 0x18) = r202 + (f32(v88 + 0x58) - r202) * r144;
                        }
                    }
                    v213 = i32(v88 + 8);
                    u64(b + 0x78) = u64(v88);
                    i32(b + 0x80) = v213;
                    i32(b + 0xF4) = 0;
                    v216 = i32(0x48D290);
                    v217 = i32(v88 + 0x5C);
                    i32(b + 0xFC) = 0;
                    i32(b + 0xF8) = 0;
                    if (v217 != v216) call(f_00212778, 0x1CC858, b + 0x1B4);
                    if (((int32_t)((uint32_t)u8(v88 + 0x20) >> 1) & 1) == 0) {
                        v266 = i32(b + 0xB4);
                        u64(b + 0x48) = u64(b + 0xAC);
                        i32(b + 0x50) = v266;
                    } else {
                        v226 = call(f_00337718, 0x1CC874, kKeep, kKeep, kKeep, v208);
                        v230 = call(f_001766E8, 0x1CC87C);
                        call(f_001C22C8, 0x1CC88C, b + 0x134, v226, v230);
                        r239 = f32(b + 0x144);
                        r241 = f32(b + 0x100);
                        r243 = f32(b + 0x148);
                        r245 = r241 * r239;
                        r246 = f32(b + 0xAC);
                        f32(frame.sp + 0x10) = r245;
                        r249 = f32(b + 0x104) * r239;
                        f32(frame.sp + 0x14) = r249;
                        f32(frame.sp + 0x18) = f32(b + 0x108) * r239;
                        r252 = f32(b + 0x104);
                        r253 = f32(b + 0x108);
                        f32(b + 0x48) = r246 + r245;
                        r259 = r249 + r243 * sqrt(r241 * r241 + r252 * r252 + r253 * r253);
                        f32(frame.sp + 0x14) = r259;
                        f32(b + 0x4C) = f32(b + 0xB0) + r259;
                        f32(b + 0x50) = f32(b + 0xB4) + f32(frame.sp + 0x18);
                    }
                    if ((u8(v88 + 0x20) & 1) == 0) {
                        v334 = i32(v88 + 0x5C);
                    } else {
                        v269 = call(f_00337718, 0x1CC944, kKeep, kKeep, kKeep, v266);
                        v273 = call(f_001766E8, 0x1CC94C);
                        r278 = f32(b + 0x84);
                        if (v56 != 0) {
                            r281 = f32(0x3CEBB0);
                            r282 = f32(0x3CEBB4);
                            i32(b + 0x14C) = v269;
                            i32(b + 0x150) = 0;
                            f32(b + 0x154) = min(r282, r281 * r278);
                        }
                        if (v273 == 0) {
                            r291 = to_float(i32(0x3CEBA8));
                            r292 = f32(0x3CEBAC);
                            i32(b + 0x150) = i32(b + 0x150) + (v269 - i32(b + 0x14C));
                            i32(b + 0x14C) = v269;
                            r306 = max(0.0f, min((to_float(i32(b + 0x150)) - r291) / (to_float(bits_of(r292)) - r291), 1.0f));
                            r308 = -1.0f;
                            if (!(r306 < -1.0f)) {
                                r308 = 1.0f;
                                if (!(1.0f < r306)) {
                                    r311 = r306 * r306;
                                    if (!(0.0f < r306)) {
                                        r308 = r311 * (r306 * -2.0f) - r306 * (r306 * 3.0f);
                                    } else {
                                        r308 = r311 * (r306 * -2.0f) + r306 * (r306 * 3.0f);
                                    }
                                }
                            }
                            f32(b + 0x158) = r308;
                        } else {
                            i32(b + 0x14C) = v269;
                        }
                        r328 = f32(b + 0x154);
                        r333 = r328 + (f32(b + 0x84) - r328) * f32(b + 0x158);
                        f32(b + 0x84) = r333;
                        f32(b + 0x168) = r333;
                        v334 = i32(v88 + 0x5C);
                    }
                    if ((uint32_t)v334 < (uint32_t)0x11) {
                        v338 = v334;
                        if (v338 == 0) {
                            call(f_001C92A8, 0x1CCC58, v88, b);
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 1) {
                            call(f_001C8DD0, 0x1CCAEC, b, Num(f32(v88 + 0x18) * 0.017453294f), Num(-1.0f), Num(-1.0f), Num(0.0f));
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 2) {
                            call(f_001C9290, 0x1CCB68, b);
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 3) {
                            r439 = f32(b + 0x78);
                            r443 = r439 - f32(b + 0xAC);
                            f32(frame.sp) = r443;
                            r446 = f32(b + 0x7C) - f32(b + 0xB0);
                            f32(frame.sp + 4) = r446;
                            r449 = f32(b + 0x80) - f32(b + 0xB4);
                            r453 = sqrt(r443 * r443 + r446 * r446 + r449 * r449);
                            f32(frame.sp + 8) = r449;
                            if (183.0f < r453) {
                                r456 = (183.0f - r453) / r453;
                                f32(b + 0x78) = r439 + r443 * r456;
                                f32(b + 0x7C) = f32(b + 0x7C) + r446 * r456;
                                f32(b + 0x80) = f32(b + 0x80) + f32(frame.sp + 8) * r456;
                            }
                            call(f_001C8DD0, 0x1CCC30, b, Num(-1.0f), Num(25.0f), Num(6.0f), Num(0.15f));
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 4) {
                            call(f_001C57F0, 0x1CCB58, 4, b);
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 5) {
                            f32(frame.sp) = 0.4f;
                            f32(frame.sp + 4) = 1.0f;
                            i32(frame.sp + 8) = 0;
                            i32(0x3CE980) = 1;
                            u64(frame.sp + 0x20) = u64(frame.sp);
                            i32(frame.sp + 0x28) = i32(frame.sp + 8);
                            call(f_001C8798, 0x1CCB44, b, frame.sp + 0x20);
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 6) {
                            call(f_001C8610, 0x1CCD7C, b, Num(4.0f), Num(1.6f), Num(1.4f));
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 7) {
                            call(f_001C9FC0, 0x1CCD3C, b);
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 8) {
                            call(f_001CA588, 0x1CCD4C, b);
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 9) {
                            call(f_001CB640, 0x1CCD8C, b);
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 0xB) {
                            call(f_001C9490, 0x1CCC44, v88, b);
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 0xF) {
                            call(f_001C99F8, 0x1CCD2C, b);
                            v388 = u8(v88 + 0x20);
                            goto L1CCDA8;
                        }
                        if (v338 == 0x10) {
                            i32(frame.sp + 0x10) = 0;
                            f32(frame.sp + 0x14) = 1.0f;
                            r350 = f32(v88 + 0xC);
                            r352 = f32(v88 + 0x10);
                            i32(frame.sp + 0x18) = 0;
                            call(f_001CD428, 0x1CCC98, b + 0x78, b + 0xAC, b, frame.sp + 0x10);
                            r356 = f32(b + 0x78);
                            r363 = f32(b + 0xB0) - f32(b + 0x7C);
                            r364 = f32(b + 0xB4) - f32(b + 0x80);
                            r365 = f32(b + 0x6C);
                            r366 = f32(b + 0xAC) - r356;
                            f32(frame.sp + 4) = r363;
                            f32(frame.sp + 8) = r364;
                            f32(frame.sp) = r366;
                            r373 = (r365 * r366 + f32(b + 0x70) * r363 + f32(b + 0x74) * r364 - r352) * r350;
                            f32(b + 0x78) = r356 + r365 * r373;
                            f32(b + 0x7C) = f32(b + 0x7C) + f32(b + 0x70) * r373;
                            f32(b + 0x80) = f32(b + 0x80) + f32(b + 0x74) * r373;
                            goto L1CCDA4;
                        }
                    }
                    call(f_00331DF0, 0x1CCDA4, 0x3FEB70 /* "Unknown camera %d" */, i32(v88 + 0x5C));
L1CCDA4:
                    v388 = u8(v88 + 0x20);
L1CCDA8:
                    i32(0x48D290) = i32(v88 + 0x5C);
                    if ((v388 & 1) != 0) {
                        r509 = f32(b + 0x78);
                        r513 = f32(b + 0x158);
                        r515 = r509 - f32(b + 0x48);
                        r516 = f32(b + 0x6C);
                        r517 = f32(0x3CEBB8);
                        f32(frame.sp) = r515;
                        r521 = f32(b + 0x7C) - f32(b + 0x4C);
                        f32(frame.sp + 4) = r521;
                        r524 = f32(b + 0x80) - f32(b + 0x50);
                        f32(frame.sp + 8) = r524;
                        r530 = (sqrt(r515 * r515 + r521 * r521 + r524 * r524) - r517) * r513;
                        f32(b + 0x78) = r509 + r516 * r530;
                        f32(b + 0x7C) = f32(b + 0x7C) + f32(b + 0x70) * r530;
                        f32(b + 0x80) = f32(b + 0x80) + f32(b + 0x74) * r530;
                        v388 = u8(v88 + 0x20);
                    }
                    v542 = (int32_t)((uint32_t)v388 >> 2) & 1;
                    if (v542 == 0) return ret(v542);
                    v544 = call(f_001766E8, 0x1CCE6C);
                    v542 = call(f_001C24A0, 0x1CCE84, kKeep, v544, b + 0x54, v88, i32(b + 0x114));
                    return ret(v542);
                }
            }
        }
        v542 = frame.sp + 0x54;
        if (v62 != -10) {
            i32(frame.sp + 0x54) = 0;
            f32(v542 + 4) = 1000.0f;
            f32(frame.sp + 0x44) = 1.0f;
            f32(frame.sp + 0x4C) = -1.0f;
            i32(frame.sp + 0x5C) = 0;
            f32(frame.sp + 0x30) = 1.0f;
            i32(frame.sp + 0x34) = 0;
            i32(frame.sp + 0x38) = 0;
            i32(frame.sp + 0x3C) = 0;
            i32(frame.sp + 0x40) = 0;
            i32(frame.sp + 0x48) = 0;
            i32(frame.sp + 0x50) = 0;
            if (b + 0x78 != v542) {
                r587 = f32(v542 + 4);
                r588 = f32(v542 + 8);
                r589 = f32(frame.sp + 0x54);
                f32(b + 0x78) = r589 * f32(b + 0x88) + r587 * f32(b + 0x94) + r588 * f32(b + 0xA0);
                f32(b + 0x7C) = r589 * f32(b + 0x8C) + r587 * f32(b + 0x98) + r588 * f32(b + 0xA4);
                f32(b + 0x80) = f32(frame.sp + 0x54) * f32(b + 0x90) + f32(v542 + 4) * f32(b + 0x9C) + f32(v542 + 8) * f32(b + 0xA8);
            } else {
                r566 = f32(frame.sp + 0x54);
                r567 = f32(frame.sp + 0x58);
                r568 = f32(frame.sp + 0x5C);
                f32(b + 0x78) = r566 * f32(b + 0x88) + r567 * f32(b + 0x94) + r568 * f32(b + 0xA0);
                f32(b + 0x7C) = r566 * f32(b + 0x8C) + r567 * f32(b + 0x98) + r568 * f32(b + 0xA4);
                f32(b + 0x80) = r566 * f32(b + 0x90) + r567 * f32(b + 0x9C) + r568 * f32(b + 0xA8);
            }
            f32(b + 0x78) = f32(b + 0x78) + f32(b + 0xAC);
            f32(b + 0x7C) = f32(b + 0x7C) + f32(b + 0xB0);
            f32(b + 0x80) = f32(b + 0x80) + f32(b + 0xB4);
            if (b + 0x54 != frame.sp + 0x30 && b + 0x54 != b + 0x88) {
                r631 = f32(frame.sp + 0x3C);
                f32(b + 0x54) = f32(b + 0x88) * f32(frame.sp + 0x30) + f32(b + 0x94) * f32(frame.sp + 0x34) + f32(b + 0xA0) * f32(frame.sp + 0x38);
                f32(b + 0x60) = f32(b + 0x88) * r631 + f32(b + 0x94) * f32(frame.sp + 0x40) + f32(b + 0xA0) * f32(frame.sp + 0x44);
                f32(b + 0x6C) = f32(b + 0x88) * f32(frame.sp + 0x48) + f32(b + 0x94) * f32(frame.sp + 0x4C) + f32(b + 0xA0) * f32(frame.sp + 0x50);
                f32(b + 0x58) = f32(b + 0x8C) * f32(frame.sp + 0x30) + f32(b + 0x98) * f32(frame.sp + 0x34) + f32(b + 0xA4) * f32(frame.sp + 0x38);
                f32(b + 0x64) = f32(b + 0x8C) * f32(frame.sp + 0x3C) + f32(b + 0x98) * f32(frame.sp + 0x40) + f32(b + 0xA4) * f32(frame.sp + 0x44);
                f32(b + 0x70) = f32(b + 0x8C) * f32(frame.sp + 0x48) + f32(b + 0x98) * f32(frame.sp + 0x4C) + f32(b + 0xA4) * f32(frame.sp + 0x50);
                f32(b + 0x5C) = f32(b + 0x90) * f32(frame.sp + 0x30) + f32(b + 0x9C) * f32(frame.sp + 0x34) + f32(b + 0xA8) * f32(frame.sp + 0x38);
                f32(b + 0x68) = f32(b + 0x90) * f32(frame.sp + 0x3C) + f32(b + 0x9C) * f32(frame.sp + 0x40) + f32(b + 0xA8) * f32(frame.sp + 0x44);
                f32(b + 0x74) = f32(b + 0x90) * f32(frame.sp + 0x48) + f32(b + 0x9C) * f32(frame.sp + 0x4C) + f32(b + 0xA8) * f32(frame.sp + 0x50);
            } else {
                r703 = f32(frame.sp + 0x34);
                r704 = f32(frame.sp + 0x38);
                r705 = f32(b + 0xA8);
                r706 = f32(b + 0x88);
                r707 = f32(b + 0x94);
                r708 = f32(b + 0xA0);
                r709 = f32(b + 0x90);
                r710 = f32(b + 0x9C);
                r711 = f32(frame.sp + 0x30);
                r712 = f32(b + 0x8C);
                r716 = f32(b + 0x98);
                r720 = f32(b + 0xA4);
                r721 = f32(frame.sp + 0x3C);
                r725 = f32(frame.sp + 0x40);
                r726 = f32(frame.sp + 0x44);
                r727 = f32(frame.sp + 0x50);
                r731 = f32(frame.sp + 0x48);
                r735 = f32(frame.sp + 0x4C);
                f32(b + 0x74) = r709 * r731 + r710 * r735 + r705 * r727;
                f32(b + 0x54) = r706 * r711 + r707 * r703 + r708 * r704;
                f32(b + 0x60) = r706 * r721 + r707 * r725 + r708 * r726;
                f32(b + 0x6C) = r706 * r731 + r707 * r735 + r708 * r727;
                f32(b + 0x58) = r712 * r711 + r716 * r703 + r720 * r704;
                f32(b + 0x64) = r712 * r721 + r716 * r725 + r720 * r726;
                f32(b + 0x70) = r712 * r731 + r716 * r735 + r720 * r727;
                f32(b + 0x5C) = r709 * r711 + r710 * r703 + r705 * r704;
                f32(b + 0x68) = r709 * r721 + r710 * r725 + r705 * r726;
            }
            v542 = 0x3D0000;
            v750 = u64(b + 0x5C);
            v751 = u64(b + 0x64);
            u64(0x3CE988) = u64(b + 0x54);
            u64(0x3CE990) = v750;
            u64(0x3CE998) = v751;
            v753 = u64(b + 0x74);
            v754 = u64(b + 0x7C);
            u64(0x3CE9A0) = u64(b + 0x6C);
            u64(0x3CE9A8) = v753;
            u64(0x3CE9B0) = v754;
        }
    }
    return ret(v542);
}
DECOMP_PORT(001CC380, kDiffNoResult)

static void decomp_001CD428(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v2;
    int32_t v6;
    Num r12;
    Num r13;
    Num r14;
    Num r16;
    Num r18;
    int32_t v31;
    int32_t v33;
    Num r54;
    Num r55;
    Num r56;
    Num r57;
    Num r58;
    Num r61;
    Num r67;
    Num r86;
    Num r87;
    Num r88;
    Num r89;
    Num r92;
    Num r97;
    Num r98;
    Num r99;
    Num r105;
    Num r106;
    Num r107;
    Num r108;
    Num r109;
    Num r111;
    Num r113;
    Num r115;
    Num r119;
    Num r120;
    Num r121;
    Num r122;
    Num r123;
    Num r124;
    v2 = i32(self + 8);
    u64(c + 0x78) = u64(self);
    i32(c + 0x80) = v2;
    v6 = c + 0x78;
    r12 = f32(b + 4);
    r13 = f32(b) - f32(c + 0x78);
    r14 = f32(b + 8);
    f32(frame.sp) = r13;
    r16 = r12 - f32(v6 + 4);
    f32(frame.sp + 4) = r16;
    r18 = r14 - f32(v6 + 8);
    f32(frame.sp + 8) = r18;
    if (!(r13 * r13 + r16 * r16 + r18 * r18 < 1.0f)) {
        v6 = c + 0x6C;
        if (!(abs(r13) < 0.01f) || !(abs(r18) < 0.01f)) {
            v31 = v6;
            v33 = i32(frame.sp + 8);
            u64(c + 0x6C) = u64(frame.sp);
            i32(c + 0x74) = v33;
            if (c + 0x54 != d && c + 0x54 != v6) {
                f32(c + 0x54) = f32(d + 4) * f32(v6 + 8) - f32(d + 8) * f32(v6 + 4);
                f32(c + 0x58) = f32(d + 8) * f32(c + 0x6C) - f32(d) * f32(v6 + 8);
                f32(c + 0x5C) = f32(d) * f32(v6 + 4) - f32(d + 4) * f32(c + 0x6C);
            } else {
                r54 = f32(d + 4);
                r55 = f32(v6 + 8);
                r56 = f32(d + 8);
                r57 = f32(v6 + 4);
                r58 = f32(d);
                r61 = f32(c + 0x6C);
                f32(c + 0x54) = r54 * r55 - r56 * r57;
                f32(c + 0x5C) = r58 * r57 - r54 * r61;
                f32(c + 0x58) = r56 * r61 - r58 * r55;
            }
            if (c + 0x60 == v31) {
                r67 = f32(v6 + 8);
            } else {
                if (c + 0x60 != c + 0x54) {
                    f32(c + 0x60) = f32(v6 + 4) * f32(c + 0x5C) - f32(v6 + 8) * f32(c + 0x58);
                    f32(c + 0x64) = f32(v6 + 8) * f32(c + 0x54) - f32(c + 0x6C) * f32(c + 0x5C);
                    f32(c + 0x68) = f32(c + 0x6C) * f32(c + 0x58) - f32(v6 + 4) * f32(c + 0x54);
                    goto L1CD634;
                }
                r67 = f32(v6 + 8);
            }
            r86 = f32(c + 0x58);
            r87 = f32(v6 + 4);
            r88 = f32(c + 0x5C);
            r89 = f32(c + 0x54);
            r92 = f32(c + 0x6C);
            f32(c + 0x60) = r87 * r88 - r67 * r86;
            f32(c + 0x68) = r92 * r86 - r87 * r89;
            f32(c + 0x64) = r67 * r89 - r92 * r88;
L1CD634:
            r97 = f32(c + 0x54);
            r98 = f32(c + 0x5C);
            r99 = f32(c + 0x58);
            f32(frame.sp + 0x18) = r98;
            f32(frame.sp + 0x10) = r97;
            f32(frame.sp + 0x14) = r99;
            r105 = f32(c + 0x6C);
            r106 = rsqrt(1.0f, r97 * r97 + r99 * r99 + r98 * r98);
            r107 = f32(c + 0x70);
            r108 = r98 * r106;
            r109 = f32(c + 0x74);
            r111 = r105 * r99 - r107 * r97;
            r113 = r109 * r97 - r105 * r98;
            r115 = r107 * r98 - r109 * r99;
            r119 = r97 * r106;
            r120 = rsqrt(1.0f, r115 * r115 + r113 * r113 + r111 * r111);
            r121 = r99 * r106;
            r122 = r115 * r120;
            f32(frame.sp + 0x18) = r108;
            r123 = r113 * r120;
            f32(c + 0x54) = r119;
            r124 = r111 * r120;
            f32(frame.sp + 0x20) = r122;
            f32(frame.sp + 0x24) = r123;
            f32(frame.sp + 0x30) = r121 * r124 - r108 * r123;
            f32(frame.sp + 0x34) = r108 * r122 - r119 * r124;
            f32(frame.sp + 0x38) = r119 * r123 - r121 * r122;
            f32(frame.sp + 0x28) = r124;
            f32(frame.sp + 0x10) = r119;
            f32(frame.sp + 0x14) = r121;
            f32(c + 0x58) = r121;
            f32(c + 0x5C) = f32(frame.sp + 0x18);
            f32(c + 0x60) = f32(frame.sp + 0x20);
            f32(c + 0x64) = f32(frame.sp + 0x24);
            f32(c + 0x68) = f32(frame.sp + 0x28);
            f32(c + 0x6C) = f32(frame.sp + 0x30);
            f32(c + 0x70) = f32(frame.sp + 0x34);
            f32(c + 0x74) = f32(frame.sp + 0x38);
        }
    }
    return ret(v6);
}
DECOMP_PORT(001CD428, kDiffNoResult)

static void decomp_001CD738(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v136;
    int32_t v140;
    int32_t v268;
    int32_t v143;
    Num r273;
    int32_t v279;
    Num r152;
    int32_t v153;
    Num r285;
    Num r162;
    int32_t v290;
    Num r294;
    int32_t v168;
    int32_t v296;
    Num r173;
    int32_t v174;
    int32_t v181;
    int32_t v55;
    int32_t v58;
    int32_t v192;
    int32_t v68;
    int32_t v203;
    Num r333;
    int32_t v207;
    int32_t v210;
    Num r84;
    int32_t v85;
    int32_t v212;
    int32_t v214;
    Num r343;
    Num r92;
    int32_t v93;
    int32_t v220;
    int32_t v221;
    int32_t v348;
    Num r353;
    int32_t v226;
    int32_t v227;
    Num r100;
    int32_t v102;
    int32_t v358;
    if (call_at(i32(i32(b) + 0xC), 0x1CD784, b, 0x3FEBD8) != 0 && call_at(i32(i32(b) + 0xC), 0x1CD7A4, b, 0x3FEBE0) != 0 && call_at(i32(i32(b) + 0xC), 0x1CD7C4, b, 0x3FEBE8) != 0) {
        v55 = call_at(i32(i32(b) + 0xC), 0x1CD7E4, b, 0x3FEBF0 /* "fov" */);
        v58 = i32(b);
        if (v55 == 0) {
            v68 = 0;
            if (call_at(i32(v58 + 0xC), 0x1CD800, b, 0x3FEBF8 /* "new_fov" */) == 0) return ret(v68);
            v58 = i32(b);
        }
        if (call_at(i32(v58 + 0xC), 0x1CD820, b, 0x3FEC00 /* "type" */) != 0) {
            r84 = call_f_at(i32(i32(b) + 0x24), 0x1CD838, b, 0x3FEBD8);
            v85 = i32(b);
            f32(self) = r84;
            r92 = call_f_at(i32(v85 + 0x24), 0x1CD850, b, 0x3FEBE0);
            v93 = i32(b);
            f32(self + 4) = r92;
            r100 = call_f_at(i32(v93 + 0x24), 0x1CD868, b, 0x3FEBE8);
            v102 = i32(b);
            f32(self + 8) = r100;
            if (call_at(i32(v102 + 0xC), 0x1CD888, b, 0x3FEBF8 /* "new_fov" */) == 0) {
                f32(self + 0x18) = call_f_at(i32(i32(b) + 0x24), 0x1CD8BC, b, 0x3FEBF0 /* "fov" */) * 0.75f;
            } else {
                f32(self + 0x18) = call_f_at(i32(i32(b) + 0x24), 0x1CD8A0, b, 0x3FEBF8 /* "new_fov" */);
            }
            v136 = call_at(i32(i32(b) + 0x14), 0x1CD8E8, b, 0x3FEC00 /* "type" */);
            v140 = call(f_001D3E68, 0x1CD8F0, v136);
            v143 = i32(b);
            i32(self + 0x5C) = v140;
            r152 = call_f_at(i32(v143 + 0x28), 0x1CD910, b, 0x3FEC08 /* "ex_1" */, Num(0.0f));
            v153 = i32(b);
            f32(self + 0xC) = r152;
            r162 = call_f_at(i32(v153 + 0x28), 0x1CD930, b, 0x3FEC10 /* "ex_2" */, Num(0.0f));
            v168 = i32(i32(b) + 0x28);
            f32(self + 0x10) = r162;
            r173 = call_f_at(v168, 0x1CD954, b, 0x3FEC18 /* "ex_3" */, Num(1.0f));
            v174 = i32(b);
            f32(self + 0x14) = r173;
            v181 = call_at(i32(v174 + 0x30), 0x1CD974, b, 0x3FEC20 /* "funky_fov" */, 0);
            v192 = call_at(i32(i32(b) + 0x30), 0x1CD994, b, 0x3FEC30 /* "shakey" */, 0);
            v203 = call_at(i32(i32(b) + 0x30), 0x1CD9B4, b, 0x3FEC38 /* "rumble" */, 0);
            v207 = i32(self + 0x5C);
            v210 = v181 != 0;
            v212 = v192 == 0 ? v210 : v210 | 2;
            v214 = v203 != 0 ? v212 | 4 : v212;
            i8(self + 0x20) = v214;
            if (v207 == 0xC) {
                v221 = v214 | 2;
                i32(self + 0x5C) = 1;
            } else {
                if (v207 >= 0xD) {
                    if (v207 == 0xD) {
                        v226 = v214 | 2;
                        v227 = 2;
                    } else {
                        if (v207 != 0xE) {
                            v220 = i32(b);
                            goto L1CDA58;
                        }
                        v226 = v214 | 2;
                        v227 = 3;
                    }
                    i32(self + 0x5C) = v227;
                    i8(self + 0x20) = v226;
                    goto L1CDA50;
                }
                if (v207 != 0xB) {
                    v220 = i32(b);
                    goto L1CDA58;
                }
                v221 = v214 | 4;
                i32(self + 0x5C) = 0;
            }
            i8(self + 0x20) = v221;
L1CDA50:
            v220 = i32(b);
L1CDA58:
            if (call_at(i32(v220 + 0xC), 0x1CDA6C, b, 0x3FEC40, v214, v207, 1) != 0 && call_at(i32(i32(b) + 0xC), 0x1CDA8C, b, 0x3FEC48) != 0 && call_at(i32(i32(b) + 0xC), 0x1CDAAC, b, 0x3FEC50) != 0) {
                i32(self + 0x1C) = 1;
                u64(self + 0x24) = u64(self);
                i32(self + 0x2C) = i32(self + 8);
                u64(self + 0x3C) = u64(self + 0xC);
                i32(self + 0x44) = i32(self + 0x14);
                v268 = i32(i32(b) + 0x28);
                f32(self + 0x54) = f32(self + 0x18);
                r273 = call_f_at(v268, 0x1CDB08, b, 0x3FEC40, Num(f32(self)));
                v279 = i32(b);
                f32(self + 0x30) = r273;
                r285 = call_f_at(i32(v279 + 0x28), 0x1CDB30, b, 0x3FEC48, Num(f32(self + 4) + 20.0f));
                v290 = i32(i32(b) + 0x28);
                f32(self + 0x34) = r285;
                r294 = call_f_at(v290, 0x1CDB4C, b, 0x3FEC50, Num(f32(self + 8)));
                v296 = i32(b);
                f32(self + 0x38) = r294;
                if (call_at(i32(v296 + 0xC), 0x1CDB6C, b, 0x3FEC58 /* "new_fov_a" */) == 0) {
                    if (call_at(i32(i32(b) + 0xC), 0x1CDBA8, b, 0x3FEC68 /* "fov_a" */) == 0) {
                        r333 = f32(self + 0x54);
                    } else {
                        r333 = call_f_at(i32(i32(b) + 0x24), 0x1CDBC0, b, 0x3FEC68 /* "fov_a" */) * 0.75f;
                    }
                    f32(self + 0x58) = r333;
                } else {
                    f32(self + 0x58) = call_f_at(i32(i32(b) + 0x24), 0x1CDB84, b, 0x3FEC58 /* "new_fov_a" */);
                }
                r343 = call_f_at(i32(i32(b) + 0x28), 0x1CDBF4, b, 0x3FEC70 /* "ex_1_a" */, Num(f32(self + 0x3C)));
                v348 = i32(i32(b) + 0x28);
                f32(self + 0x48) = r343;
                r353 = call_f_at(v348, 0x1CDC14, b, 0x3FEC78 /* "ex_2_a" */, Num(f32(self + 0x40)));
                v358 = i32(i32(b) + 0x28);
                f32(self + 0x4C) = r353;
                f32(self + 0x50) = call_f_at(v358, 0x1CDC34, b, 0x3FEC80 /* "ex_3_a" */, Num(f32(self + 0x44)));
            }
            v68 = 1;
            return ret(v68);
        }
    }
    v68 = 0;
    return ret(v68);
}
DECOMP_PORT(001CD738, 0)

static void decomp_001CDC70(void) {
    Frame frame(0x150);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v44;
    int32_t v60;
    int32_t v76;
    call(f_0032FAB0, 0x1CDCA0, b, frame.sp, 0x3FEC88, d, e, f, g, h);
    int32_t v25 = call(f_001D3E50, 0x1CDCB0, i32(self + 0x5C));
    call(f_0032FAB0, 0x1CDCC4, b, frame.sp, 0x3FEC98, v25);
    if ((u8(self + 0x20) & 1) == 0) {
        v44 = 0x3FECC8;
    } else {
        v44 = 0x3FECC0 /* "yes" */;
    }
    call(f_0032FAB0, 0x1CDCF8, b, frame.sp, 0x3FECA8, v44);
    if ((u8(self + 0x20) & 2) == 0) {
        v60 = 0x3FECC8;
    } else {
        v60 = 0x3FECC0 /* "yes" */;
    }
    call(f_0032FAB0, 0x1CDD2C, b, frame.sp, 0x3FECD0, v60);
    if ((u8(self + 0x20) & 4) == 0) {
        v76 = 0x3FECC8;
    } else {
        v76 = 0x3FECC0 /* "yes" */;
    }
    call(f_0032FAB0, 0x1CDD60, b, frame.sp, 0x3FECE0, v76);
    if (i32(self + 0x1C) == 0) {
        uint64_t v330 = call_wide(f_003A3CC8, 0x1CDF78, Num(f32(self)));
        call(f_0032FAB0, 0x1CDF8C, b, frame.sp, 0x3FECF0, v330);
        uint64_t v347 = call_wide(f_003A3CC8, 0x1CDF9C, Num(f32(self + 4)));
        call(f_0032FAB0, 0x1CDFB0, b, frame.sp, 0x3FED00, v347);
        uint64_t v364 = call_wide(f_003A3CC8, 0x1CDFC0, Num(f32(self + 8)));
        call(f_0032FAB0, 0x1CDFD4, b, frame.sp, 0x3FED10, v364);
        uint64_t v381 = call_wide(f_003A3CC8, 0x1CDFE4, Num(f32(self + 0xC)));
        call(f_0032FAB0, 0x1CDFF8, b, frame.sp, 0x3FED20, v381);
        uint64_t v398 = call_wide(f_003A3CC8, 0x1CE008, Num(f32(self + 0x10)));
        call(f_0032FAB0, 0x1CE01C, b, frame.sp, 0x3FED30, v398);
        uint64_t v415 = call_wide(f_003A3CC8, 0x1CE02C, Num(f32(self + 0x14)));
        call(f_0032FAB0, 0x1CE040, b, frame.sp, 0x3FED40, v415);
        uint64_t v432 = call_wide(f_003A3CC8, 0x1CE050, Num(f32(self + 0x18)));
        call(f_0032FAB0, 0x1CE064, b, frame.sp, 0x3FED50, v432);
    } else {
        uint64_t v91 = call_wide(f_003A3CC8, 0x1CDD7C, Num(f32(self + 0x24)));
        call(f_0032FAB0, 0x1CDD90, b, frame.sp, 0x3FECF0, v91);
        uint64_t v108 = call_wide(f_003A3CC8, 0x1CDDA0, Num(f32(self + 0x28)));
        call(f_0032FAB0, 0x1CDDB4, b, frame.sp, 0x3FED00, v108);
        uint64_t v125 = call_wide(f_003A3CC8, 0x1CDDC4, Num(f32(self + 0x2C)));
        call(f_0032FAB0, 0x1CDDD8, b, frame.sp, 0x3FED10, v125);
        uint64_t v142 = call_wide(f_003A3CC8, 0x1CDDE8, Num(f32(self + 0x3C)));
        call(f_0032FAB0, 0x1CDDFC, b, frame.sp, 0x3FED20, v142);
        uint64_t v159 = call_wide(f_003A3CC8, 0x1CDE0C, Num(f32(self + 0x40)));
        call(f_0032FAB0, 0x1CDE20, b, frame.sp, 0x3FED30, v159);
        uint64_t v176 = call_wide(f_003A3CC8, 0x1CDE30, Num(f32(self + 0x44)));
        call(f_0032FAB0, 0x1CDE44, b, frame.sp, 0x3FED40, v176);
        uint64_t v193 = call_wide(f_003A3CC8, 0x1CDE54, Num(f32(self + 0x54)));
        call(f_0032FAB0, 0x1CDE68, b, frame.sp, 0x3FED50, v193);
        uint64_t v210 = call_wide(f_003A3CC8, 0x1CDE78, Num(f32(self + 0x30)));
        call(f_0032FAB0, 0x1CDE8C, b, frame.sp, 0x3FED68, v210);
        uint64_t v227 = call_wide(f_003A3CC8, 0x1CDE9C, Num(f32(self + 0x34)));
        call(f_0032FAB0, 0x1CDEB0, b, frame.sp, 0x3FED78, v227);
        uint64_t v244 = call_wide(f_003A3CC8, 0x1CDEC0, Num(f32(self + 0x38)));
        call(f_0032FAB0, 0x1CDED4, b, frame.sp, 0x3FED88, v244);
        uint64_t v261 = call_wide(f_003A3CC8, 0x1CDEE4, Num(f32(self + 0x48)));
        call(f_0032FAB0, 0x1CDEF8, b, frame.sp, 0x3FED98, v261);
        uint64_t v278 = call_wide(f_003A3CC8, 0x1CDF08, Num(f32(self + 0x4C)));
        call(f_0032FAB0, 0x1CDF1C, b, frame.sp, 0x3FEDB0, v278);
        uint64_t v295 = call_wide(f_003A3CC8, 0x1CDF2C, Num(f32(self + 0x50)));
        call(f_0032FAB0, 0x1CDF40, b, frame.sp, 0x3FEDC8, v295);
        uint64_t v312 = call_wide(f_003A3CC8, 0x1CDF50, Num(f32(self + 0x58)));
        call(f_0032FAB0, 0x1CDF64, b, frame.sp, 0x3FEDE0, v312);
    }
    call(f_0032FAB0, 0x1CE078, b, frame.sp, 0x3FEDF8);
    return ret(1);
}
DECOMP_PORT(001CDC70, 0)

static void decomp_001CE098(void) {
    Frame frame(0x80);
    const uint64_t b = arg_pair(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    // reads register 2 on entry: v10
    u64(frame.sp + 0x48) = b;
    u64(frame.sp + 0x50) = c;
    u64(frame.sp + 0x58) = d;
    u64(frame.sp + 0x60) = e;
    u64(frame.sp + 0x68) = f;
    u64(frame.sp + 0x70) = g;
    u64(frame.sp + 0x78) = h;
    return;
}
DECOMP_PORT(001CE098, 0)

static void decomp_001CE0C0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v135;
    int32_t v27;
    int32_t v161;
    int32_t v179;
    int32_t i;
    int32_t v212;
    int32_t v214;
    int32_t v93;
    int32_t v230;
    call(f_001D48B0, 0x1CE0F0, self);
    v27 = 0x3FEE00 /* "location_x" */;
    if (call_at(i32(i32(b) + 0xC), 0x1CE10C, b, 0x3FEE00 /* "location_x" */) == 0) {
        v212 = i32(0x3CEC0C);
    } else {
        f32(self) = call_f_at(i32(i32(b) + 0x24), 0x1CE124, b, v27);
        v27 = 0x3FEE48 /* "location_y" */;
        if (call_at(i32(i32(b) + 0xC), 0x1CE144, b, 0x3FEE48 /* "location_y" */) == 0) {
            v212 = i32(0x3CEC0C);
        } else {
            f32(self + 4) = call_f_at(i32(i32(b) + 0x24), 0x1CE15C, b, v27);
            v27 = 0x3FEE58 /* "location_z" */;
            if (call_at(i32(i32(b) + 0xC), 0x1CE17C, b, 0x3FEE58 /* "location_z" */) == 0) {
                v212 = i32(0x3CEC0C);
            } else {
                f32(self + 8) = call_f_at(i32(i32(b) + 0x24), 0x1CE194, b, v27);
                v27 = 0x3FEE68 /* "radius" */;
                if (call_at(i32(i32(b) + 0xC), 0x1CE1B4, b, 0x3FEE68 /* "radius" */) == 0) {
                    v212 = i32(0x3CEC0C);
                } else {
                    f32(self + 0xC) = call_f_at(i32(i32(b) + 0x24), 0x1CE1CC, b, v27);
                    v93 = 0;
                    i32(self + 0x5C) = call_at(i32(i32(b) + 0x20), 0x1CE1F0, b, 0x3FEE70 /* "group" */, 2);
                    for (;;) {
                        if (call_at(i32(i32(b) + 0x10), 0x1CE290, b, v93, frame.sp + 0x30, frame.sp + 0x34) == 0) {
                            if (call_at(i32(i32(b) + 0xC), 0x1CE2B0, b, 0x3FEE80 /* "event_type_sanity" */) == 0) {
                                call(f_00331E48, 0x1CE3C0, 0x3FEF18 /* "PhysCam: region sphere can't check event type sanity!" */);
                            } else {
                                call(f_003A7068, 0x1CE2D0, frame.sp + 0x10, 0x3FEE98 /* "%08x%08x" */, i32(self + 0x14), i32(self + 0x10));
                                v135 = call_at(i32(i32(b) + 0x14), 0x1CE2E4, b, 0x3FEE80 /* "event_type_sanity" */);
                                if (call(f_003A7648, 0x1CE2F4, v135, frame.sp + 0x10) != 0) {
                                    call(f_00331E48, 0x1CE304, 0x3FEEA8 /* "=== RegionSphere::load - event type strings do not match! ==" */);
                                    call(f_00331E48, 0x1CE314, 0x3FEEE8 /* "       from file: %s" */, v135);
                                    call(f_00331E48, 0x1CE324, 0x3FEF00 /* "    my composite: %s" */, frame.sp + 0x10);
                                    v161 = i32(b);
                                    goto L1CE3C8;
                                }
                            }
                            v161 = i32(b);
L1CE3C8:
                            v27 = 0x3FEF50 /* "camera_count" */;
                            if (call_at(i32(v161 + 0xC), 0x1CE3DC, b, 0x3FEF50 /* "camera_count" */) == 0) {
                                v212 = i32(0x3CEC0C);
                                break;
                            }
                            v179 = call_at(i32(i32(b) + 0x1C), 0x1CE3F4, b, v27);
                            i32(self + 0x58) = v179;
                            i = 0;
                            if (v179 > 0) {
                                for (;;) {
                                    call(f_003A7068, 0x1CE414, frame.sp, 0x3FEF60 /* "camera%d" */, i);
                                    if (call_at(i32(i32(b) + 0xC), 0x1CE428, b, frame.sp) == 0) {
                                        v212 = i32(0x3CEC0C);
                                        v27 = frame.sp;
                                        goto L1CE3A4;
                                    }
                                    i32(self + i * 4 + 0x18) = call_at(i32(i32(b) + 0x1C), 0x1CE440, b, frame.sp);
                                    ++i;
                                    if (i >= i32(self + 0x58)) break;
                                }
                            }
                            v214 = 1;
                            return ret(v214);
                        }
                        if (call(f_003A7AB8, 0x1CE218, i32(frame.sp + 0x30), 0x3FEE78 /* "event" */, 5) != 0) {
                            ++v93;
                        } else {
                            if (i8(i32(frame.sp + 0x30) + 5) == 0x5F) {
                                ++v93;
                            } else {
                                v230 = call(f_0010AF28, 0x1CE23C, i32(frame.sp + 0x34)) & 0xFF;
                                if (v230 >= 0x20) {
                                    i32(self + 0x14) = i32(self + 0x14) | (1 << (v230 & 0x1F));
                                } else {
                                    i32(self + 0x10) = i32(self + 0x10) | (1 << (v230 & 0x1F));
                                }
                                ++v93;
                            }
                        }
                    }
                }
            }
        }
    }
L1CE3A4:
    call_at(v212, 0x1CE3AC, 0x3FEE10 /* "can't load region sphere - value '%s' is missing!" */, v27);
    v214 = 0;
    return ret(v214);
}
DECOMP_PORT(001CE0C0, 0)

static void decomp_001CE490(void) {
    Frame frame(0x190);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v116;
    int32_t i = 0;
    call(f_0032FAB0, 0x1CE4D8, b, frame.sp, 0x3FEF70, d, e, f, g, h);
    uint64_t v31 = call_wide(f_003A3CC8, 0x1CE4E8, Num(f32(self)));
    call(f_0032FAB0, 0x1CE4FC, b, frame.sp, 0x3FEF88, v31);
    uint64_t v48 = call_wide(f_003A3CC8, 0x1CE50C, Num(f32(self + 4)));
    call(f_0032FAB0, 0x1CE520, b, frame.sp, 0x3FEFA0, v48);
    uint64_t v65 = call_wide(f_003A3CC8, 0x1CE530, Num(f32(self + 8)));
    call(f_0032FAB0, 0x1CE544, b, frame.sp, 0x3FEFB8, v65);
    uint64_t v82 = call_wide(f_003A3CC8, 0x1CE554, Num(f32(self + 0xC)));
    call(f_0032FAB0, 0x1CE568, b, frame.sp, 0x3FEFD0, v82);
    call(f_0032FAB0, 0x1CE580, b, frame.sp, 0x3FEFE0, i32(self + 0x5C));
    int32_t v109 = call(f_0010AEF0, 0x1CE588, 0);
    int32_t v113 = v109;
    int32_t v114 = v113 & 0xFF;
    for (;;) {
        if (v114 >= 0x20) {
            v116 = i32(self + 0x14);
        } else {
            v116 = i32(self + 0x10);
        }
        int32_t v119 = v113;
        if (((v116 >> (v114 & 0x1F)) & 1) != 0) {
            int32_t v120 = i;
            int32_t v121 = call(f_0010B000, 0x1CE5C0, v119);
            ++i;
            call(f_0032FAB0, 0x1CE5DC, b, frame.sp, 0x3FEFF0, v120, v121);
        }
        v113 = call(f_0010AEF0, 0x1CE5E4, v113);
        v114 = v113 & 0xFF;
        if (v113 == v109) {
            call(f_0032FAB0, 0x1CE60C, b, frame.sp, 0x3FF000, i32(self + 0x14), i32(self + 0x10));
            int32_t j = 0;
            call(f_0032FAB0, 0x1CE628, b, frame.sp, 0x3FF020, i32(self + 0x58));
            if (i32(self + 0x58) > 0) {
                int32_t v167 = j * 4;
                for (;;) {
                    int32_t v168 = j;
                    ++j;
                    call(f_0032FAB0, 0x1CE660, b, frame.sp, 0x3FF038, v168, i32(self + v167 + 0x18));
                    v167 = j * 4;
                    if (j >= i32(self + 0x58)) break;
                }
            }
            return ret(call(f_0032FAB0, 0x1CE684, b, frame.sp, 0x3FEDF8));
        }
    }
}
DECOMP_PORT(001CE490, 0)

static void decomp_001CE6B0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    Num r28;
    Num r29;
    Num r95;
    int32_t v102;
    int32_t v24 = i32(self + 0x2C);
    Num r25 = f32(v24 + 0xC);
    if (!(x1 < x0)) {
        r29 = x1 - x0;
        r28 = f32(0x485660);
    } else {
        r28 = f32(0x485660);
        r29 = x1 - (x0 - r25);
    }
    Num r32 = x0;
    if (!(r29 * r29 < r28)) {
        call(f_0013A950, 0x1CE74C, frame.sp + 0x10, self, x0);
        Num r40 = f32(frame.sp + 0x14);
        v24 = i32(frame.sp + 0x10);
        int32_t v41 = i32(v24 + 0x14);
        Num r42 = f32(v24);
        Num r46 = r42 + (f32(v41) - r42) * r40;
        f32(frame.sp) = r46;
        Num r47 = f32(v24 + 4);
        Num r48 = f32(v41 + 4);
        Num r51 = f32(b + 4);
        Num r52 = r46 - f32(b);
        Num r53 = f32(0x485660);
        f32(frame.sp + 0x20) = r52;
        Num r55 = r47 + (r48 - r47) * r40;
        Num r56 = r55 - r51;
        f32(frame.sp + 4) = r55;
        Num r60 = abs(x2 - (r52 * r52 + r56 * r56));
        f32(frame.sp + 0x24) = r56;
        if (!(r60 < r53)) {
            call(f_0013A950, 0x1CE7D8, frame.sp + 0x10, self, x1);
            Num r68 = f32(frame.sp + 0x14);
            v24 = i32(frame.sp + 0x10);
            int32_t v69 = i32(v24 + 0x14);
            Num r70 = f32(v24);
            Num r74 = r70 + (f32(v69) - r70) * r68;
            f32(frame.sp) = r74;
            Num r75 = f32(v24 + 4);
            Num r76 = f32(v69 + 4);
            Num r79 = f32(b + 4);
            Num r80 = r74 - f32(b);
            f32(frame.sp + 0x30) = r80;
            Num r82 = r75 + (r76 - r75) * r68;
            Num r83 = r82 - r79;
            f32(frame.sp + 4) = r82;
            Num r87 = abs(x2 - (r80 * r80 + r83 * r83));
            f32(frame.sp + 0x34) = r83;
            if (!(r87 < r53)) {
                if (!(x1 < x0)) {
                    r95 = (x0 + x1) * 0.5f;
                } else {
                    r95 = (x0 - r25 + x1) * 0.5f;
                    if (r95 < 0.0f) r95 += r25;
                }
                Num r101 = x0;
                if (!(r60 < r87)) {
                    r101 = r95;
                    v102 = self;
                    r95 = x1;
                } else {
                    v102 = self;
                }
                call(f_001CE6B0, 0x1CE8D0, v102, b, r101, r95, x2);
                v24 = result();
                r32 = result_f();
            } else {
                r32 = x1;
            }
        } else {
            r32 = x0;
        }
    }
    return ret_f(r32, v24);
}
DECOMP_PORT(001CE6B0, kDiffFloatRet | kDiffNoResult)

static void decomp_001CE908(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v21;
    int32_t v22;
    Num r24;
    int32_t v25;
    Num r26;
    Num r27;
    Num r28;
    int32_t v30;
    int32_t v31;
    int32_t i;
    Num r35;
    Num r36;
    int32_t v37;
    Num r38;
    Num r41;
    Num r42;
    int32_t v45;
    Num r46;
    Num r47;
    Num r52;
    Num r53;
    Num r56;
    Num r59;
    Num r65;
    Num r67;
    Num r68;
    Num r74;
    Num r78;
    Num r79;
    Num r80;
    int32_t v85;
    int32_t v87;
    Num r92;
    int32_t v100;
    Num r108;
    int32_t v109;
    uint64_t v118;
    uint64_t v131;
    int32_t v143;
    int32_t v144;
    int32_t v145;
    int32_t v150;
    int32_t v155;
    int32_t v182;
    Num r187;
    Num r189;
    Num r192;
    int32_t v200;
    int32_t v213;
    Num r235;
    int32_t v236;
    int32_t v237;
    Num r238;
    Num r242;
    Num r243;
    Num r244;
    Num r248;
    Num r250;
    Num r251;
    Num r265;
    int32_t v266;
    int32_t v267;
    Num r268;
    Num r272;
    Num r273;
    Num r274;
    Num r278;
    Num r280;
    Num r281;
    Num r285;
    Num r293;
    Num r295;
    uint64_t v299;
    uint64_t v305;
    Num r317;
    Num r324;
    int32_t v325;
    int32_t v326;
    Num r327;
    int32_t v329;
    Num r333;
    uint64_t v343;
    uint64_t v348;
    uint64_t v353;
    Num r367;
    Num r374;
    int32_t v375;
    int32_t v376;
    Num r377;
    int32_t v379;
    Num r383;
    uint64_t v389;
    uint64_t v394;
    uint64_t v399;
    int32_t v413;
    Num r415;
    Num r423;
    int32_t v424;
    int32_t v425;
    Num r426;
    int32_t v428;
    Num r432;
    uint64_t v438;
    uint64_t v443;
    uint64_t v448;
    Num r462;
    Num r472;
    int32_t v473;
    int32_t v474;
    Num r475;
    Num r480;
    uint64_t v486;
    uint64_t v491;
    uint64_t v496;
    v21 = i32(self);
    v22 = i32(b + 0x2C);
    r24 = f32(v21 + 8);
    v25 = i32(v21 + 0x5C);
    f32(frame.sp) = f32(v21);
    f32(frame.sp + 4) = r24;
    r26 = f32(v21 + 0xC);
    r27 = f32(v22 + 0xC);
    r28 = r26 * r26;
    if (v25 == 0) {
        v30 = 1;
    } else {
        v30 = 0;
        if (v25 != 1) {
            v31 = i32(v22 + 0x20);
            goto L1CE9A0;
        }
        v30 = 2;
    }
    v31 = i32(v22 + 0x20);
L1CE9A0:
    i32(b + 8) = v30;
    i32(frame.sp + 0x84) = 0;
    i = 0;
    i32(frame.sp + 0x80) = v31;
    i32(frame.sp + 0x8C) = frame.sp + 0x60;
    i32(frame.sp + 0x88) = frame.sp + 0x20;
    r35 = f32(v31);
    for (;;) {
        f32(frame.sp + 0x10) = r35;
        r36 = f32(v31 + 4);
        f32(frame.sp + 0x14) = r36;
        v37 = i32(v31 + 0x14);
        r38 = f32(v31);
        r41 = r38 + (f32(v37) - r38);
        f32(frame.sp + 0x20) = r41;
        r42 = f32(v31 + 4);
        v45 = 0;
        r46 = f32(v37 + 4);
        r47 = r41 - r35;
        r52 = r35 - f32(frame.sp);
        f32(frame.sp + 0x30) = r47;
        r53 = r36 - f32(frame.sp + 4);
        r56 = r42 + (r46 - r42);
        f32(frame.sp + 0x40) = r52;
        f32(frame.sp + 0x44) = r53;
        r59 = r56 - r36;
        f32(frame.sp + 0x24) = r56;
        f32(frame.sp + 0x34) = r59;
        r65 = r52 * r47 + r53 * r59;
        r67 = r47 * r47 + r59 * r59;
        r68 = r65 + r65;
        r74 = r68 * r68 - r67 * ((r52 * r52 + r53 * r53 - r28) * 4.0f);
        if (!(abs(r67) <= 1.1920929e-07f) && 0.0f < r74) {
            r78 = sqrt(r74);
            v45 = 2;
            r79 = -r68;
            r80 = r67 + r67;
            f32(frame.sp + 0x54) = (r79 + r78) / r80;
            f32(frame.sp + 0x50) = (r79 - r78) / r80;
            v85 = 0;
        } else {
            v85 = 0;
            if (v45 == 0) goto L1CEBF0;
        }
        v87 = v85 * 4;
        for (;;) {
            r92 = f32(frame.sp + v87 + 0x50);
            if (!(r92 == 0.0f)) {
                if (r92 == 1.0f) {
                    v100 = frame.sp + v87 + 0x50;
                    goto L1CEB58;
                }
                if (!(0.0f < r92) || !(r92 < 1.0f)) goto L1CEBE0;
            }
            v100 = frame.sp + v87 + 0x50;
L1CEB58:
            r108 = f32(v31 + 0x1C) + f32(v100) * f32(v31 + 0x18);
            if (i < 4) {
                v109 = i * 4;
                ++i;
                f32(self + v109 + 4) = r108;
                v118 = call_wide(f_003A3CC8, 0x1CEBA4, Num(f32(self + i * 4)));
                call_at(i32(0x3CEC0C), 0x1CEBB8, 0x3FF068 /* "  solution: %.3f" */, v118);
                ++v85;
                goto L1CEBE4;
            }
            v131 = call_wide(f_003A3CC8, 0x1CEBCC, r108);
            call_at(i32(0x3CEC0C), 0x1CEBE0, 0x3FF080 /* "    too many solutions, discarding %.3f" */, v131);
L1CEBE0:
            ++v85;
L1CEBE4:
            v87 = v85 * 4;
            if (v85 >= v45) break;
        }
L1CEBF0:
        v143 = i32(v31 + 0x10);
        if (v30 != 0) {
            v144 = i32(v31 + 0x38);
            if (v144 == 0) {
                v31 = i32(v31 + 0x14);
                goto L1CEC2C;
            }
            v145 = i32(v144);
            for (;;) {
                if (v145 != 0) {
                    v144 = i32(v144 + 4);
                } else {
                    if (i32(v144 + 8) == v30) {
                        v31 = i32(v144 + 0xC);
                        goto L1CEC2C;
                    }
                    v144 = i32(v144 + 4);
                }
                if (v144 == 0) break;
                v145 = i32(v144);
            }
        }
        v31 = i32(v31 + 0x14);
L1CEC2C:
        if (v31 != i32(frame.sp + 0x80) && i < 4) {
            v150 = i32(v31 + 0x10);
            if (v150 != 0) {
                if ((uint32_t)v150 >= (uint32_t)v143) goto L1CEC78;
                v155 = i32(0x3CEC0C);
                i32(frame.sp + 0x84) = 1;
                call_at(v155, 0x1CEC78, 0x3FF0A8 /* "** PhysCam: lon_idx < old_lon_idx, but lon_idx != 0" */);
                goto L1CEC78;
            }
        }
        i32(frame.sp + 0x84) = 1;
L1CEC78:
        if (i32(frame.sp + 0x84) != 0) {
            if (i != 0) {
                if (i != 1) {
                    v213 = i < 3;
                    if (i != 3) goto L1CED78;
                    v200 = 4;
                    f32(self + 0x10) = f32(self + 0xC);
                } else {
                    v200 = 2;
                    f32(self + 8) = f32(self + 4);
                }
            } else {
                call_at(i32(0x3CEC0C), 0x1CECA0, 0x3FF0E0 /* "failed to find intersection, using lame method" */);
                i32(frame.sp + 0x18) = 0x2710;
                i32(frame.sp + 0x10) = 0;
                i32(frame.sp + 0x14) = 0;
                call(f_00139968, 0x1CECC8, b, frame.sp, 0, frame.sp + 0x10);
                v182 = i32(frame.sp + 0x10);
                r187 = f32(v182 + 0x1C) + f32(v182 + 0x18) * f32(frame.sp + 0x14);
                r189 = r187 - r26;
                if (r187 < r26) r189 += r27;
                r192 = r187 + r26;
                if (r27 - r187 < r26) r192 -= r27;
                v200 = 2;
                f32(self + 4) = call_f(f_001CE6B0, 0x1CED20, b, frame.sp, r189, r187, r28);
                f32(self + 8) = call_f(f_001CE6B0, 0x1CED40, b, frame.sp, r187, r192, r28);
            }
            v213 = v200 < 3;
L1CED78:
            if (v213 != 0) {
                i32(self + 0x14) = 0;
            } else {
                call_at(i32(0x3CEC0C), 0x1CED94, 0x3FF110 /* "  region is in the x!" */);
                i32(self + 0x14) = 1;
            }
            call(f_0013A950, 0x1CEDC0, frame.sp + 0x20, b, Num((f32(self + 4) + f32(self + 8)) * 0.5f));
            r235 = f32(frame.sp + 0x24);
            v236 = i32(frame.sp + 0x20);
            v237 = i32(v236 + 0x14);
            r238 = f32(v236);
            r242 = r238 + (f32(v237) - r238) * r235;
            f32(frame.sp + 0x10) = r242;
            r243 = f32(v236 + 4);
            r244 = f32(v237 + 4);
            r248 = r242 - f32(frame.sp);
            f32(frame.sp + 0x20) = r248;
            r250 = r243 + (r244 - r243) * r235;
            r251 = r250 - f32(frame.sp + 4);
            f32(frame.sp + 0x14) = r250;
            f32(frame.sp + 0x24) = r251;
            if (r28 < r248 * r248 + r251 * r251) {
                if (i32(self + 0x14) != 0) {
                    call(f_0013A950, 0x1CEE4C, frame.sp + 0x20, b, Num((f32(self + 8) + f32(self + 0xC)) * 0.5f));
                    r265 = f32(frame.sp + 0x24);
                    v266 = i32(frame.sp + 0x20);
                    v267 = i32(v266 + 0x14);
                    r268 = f32(v266);
                    r272 = r268 + (f32(v267) - r268) * r265;
                    f32(frame.sp + 0x10) = r272;
                    r273 = f32(v266 + 4);
                    r274 = f32(v267 + 4);
                    r278 = r272 - f32(frame.sp);
                    f32(frame.sp + 0x20) = r278;
                    r280 = r273 + (r274 - r273) * r265;
                    r281 = r280 - f32(frame.sp + 4);
                    f32(frame.sp + 0x14) = r280;
                    f32(frame.sp + 0x24) = r281;
                    if (!(r28 < r278 * r278 + r281 * r281)) {
                        r285 = f32(self + 4);
                        call(f_003A5ECC, 0x1CEED4, self + 4, self + 8, 0xC);
                        f32(self + 0x10) = r285;
                    } else {
                        i32(self + 0x14) = 0;
                    }
                    if (i32(self + 0x14) != 0) {
                        r293 = f32(frame.sp);
                        goto L1CEEF8;
                    }
                }
                r295 = f32(self + 8);
                f32(self + 8) = f32(self + 4);
                f32(self + 4) = r295;
            }
            r293 = f32(frame.sp);
L1CEEF8:
            v299 = call_wide(f_003A3CC8, 0x1CEF08, r293);
            v305 = call_wide(f_003A3CC8, 0x1CEF18, Num(f32(frame.sp + 4)));
            call_at(i32(0x3CEC0C), 0x1CEF30, 0x3FF128 /* "  finding line points for (%.3f, %.3f)" */, v299, v305);
            r317 = f32(self + 4);
            call(f_0013A950, 0x1CEF44, frame.sp + 0x70, b, r317);
            r324 = f32(frame.sp + 0x74);
            v325 = i32(frame.sp + 0x70);
            v326 = i32(v325 + 0x14);
            r327 = f32(v325);
            v329 = i32(frame.sp + 0x8C);
            f32(v329) = r327 + (f32(v326) - r327) * r324;
            r333 = f32(v325 + 4);
            f32(v329 + 4) = r333 + (f32(v326 + 4) - r333) * r324;
            v343 = call_wide(f_003A3CC8, 0x1CEF9C, r317);
            v348 = call_wide(f_003A3CC8, 0x1CEFA8, Num(f32(frame.sp + 0x60)));
            v353 = call_wide(f_003A3CC8, 0x1CEFB4, Num(f32(frame.sp + 0x64)));
            call_at(i32(0x3CEC0C), 0x1CEFD4, 0x3FF048 /* "  %s: %.3f  (%.3f, %.3f)" */, 0x3FF150 /* "start_long" */, v343, v348, v353);
            r367 = f32(self + 8);
            call(f_0013A950, 0x1CEFE8, frame.sp + 0x30, b, r367);
            r374 = f32(frame.sp + 0x34);
            v375 = i32(frame.sp + 0x30);
            v376 = i32(v375 + 0x14);
            r377 = f32(v375);
            v379 = i32(frame.sp + 0x88);
            f32(v379) = r377 + (f32(v376) - r377) * r374;
            r383 = f32(v375 + 4);
            f32(v379 + 4) = r383 + (f32(v376 + 4) - r383) * r374;
            v389 = call_wide(f_003A3CC8, 0x1CF030, r367);
            v394 = call_wide(f_003A3CC8, 0x1CF03C, Num(f32(frame.sp + 0x20)));
            v399 = call_wide(f_003A3CC8, 0x1CF048, Num(f32(frame.sp + 0x24)));
            call_at(i32(0x3CEC0C), 0x1CF068, 0x3FF048 /* "  %s: %.3f  (%.3f, %.3f)" */, 0x3FF160 /* "end_long" */, v389, v394, v399);
            v413 = i32(self + 0x14);
            if (v413 != 0) {
                r415 = f32(self + 0xC);
                call(f_0013A950, 0x1CF08C, frame.sp + 0x30, b, r415);
                r423 = f32(frame.sp + 0x34);
                v424 = i32(frame.sp + 0x30);
                v425 = i32(v424 + 0x14);
                r426 = f32(v424);
                v428 = i32(frame.sp + 0x88);
                f32(v428) = r426 + (f32(v425) - r426) * r423;
                r432 = f32(v424 + 4);
                f32(v428 + 4) = r432 + (f32(v425 + 4) - r432) * r423;
                v438 = call_wide(f_003A3CC8, 0x1CF0D4, r415);
                v443 = call_wide(f_003A3CC8, 0x1CF0E0, Num(f32(frame.sp + 0x20)));
                v448 = call_wide(f_003A3CC8, 0x1CF0EC, Num(f32(frame.sp + 0x24)));
                call_at(i32(0x3CEC0C), 0x1CF10C, 0x3FF048 /* "  %s: %.3f  (%.3f, %.3f)" */, 0x3FF170 /* "start_long_2" */, v438, v443, v448);
                r462 = f32(self + 0x10);
                call(f_0013A950, 0x1CF12C, frame.sp + 0x30, b, r462);
                r472 = f32(frame.sp + 0x34);
                v473 = i32(frame.sp + 0x30);
                v474 = i32(v473 + 0x14);
                r475 = f32(v473);
                f32(frame.sp + 0x20) = r475 + (f32(v474) - r475) * r472;
                r480 = f32(v473 + 4);
                f32(frame.sp + 0x24) = r480 + (f32(v474 + 4) - r480) * r472;
                v486 = call_wide(f_003A3CC8, 0x1CF170, r462);
                v491 = call_wide(f_003A3CC8, 0x1CF17C, Num(f32(frame.sp + 0x20)));
                v496 = call_wide(f_003A3CC8, 0x1CF188, Num(f32(frame.sp + 0x24)));
                v413 = call_at(i32(0x3CEC0C), 0x1CF1A8, 0x3FF048 /* "  %s: %.3f  (%.3f, %.3f)" */, 0x3FF180 /* "end_long_2" */, v486, v491, v496);
            }
            return ret(v413);
        }
        r35 = f32(v31);
    }
}
DECOMP_PORT(001CE908, 0)

static void decomp_001CF1F0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r65;
    Num r71;
    int32_t v10;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v25;
    Num r28;
    Num r30;
    Num r33;
    Num r34;
    Num r41;
    Num r42;
    Num r44;
    int32_t v54;
    Num r58;
    Num r59;
    Num r60;
    Num r63;
    i32(c) = 0;
    v10 = i32(self);
    if (i32(v10 + 0x58) != 0) {
        if (d == -1) {
            v19 = i32(0x3CEC10);
        } else {
            v19 = i32(0x3CEC10);
            if (i32(v10 + 0x5C) != d) goto L1CF238;
        }
        v20 = 1;
        if (v19 != 0) {
            v21 = i32(b + 0x260);
            v25 = call_at(i32(i32(v21) + 0x18), 0x1CF260, v21, v20, c, d);
            r28 = f32(self + 4);
            r30 = f32(self + 8);
            r33 = f32(0x3CEC14);
            r34 = f32(i32(v25 + 0x2C) + 0xC);
            if (!(r28 == r30)) {
                if (r30 < r28) {
                    if (!(r33 < r28)) {
                        r30 += r34;
                    } else {
                        r28 -= r34;
                    }
                }
                if (!(r28 <= r33) || !(r33 <= r30)) {
                    if (i32(self + 0x14) == 0) {
                        v10 = i32(self);
                    } else {
                        r41 = f32(self + 0xC);
                        r42 = f32(self + 0x10);
                        r44 = f32(0x3CEC14);
                        if (r41 == r42) goto L1CF344;
                        if (r42 < r41) {
                            if (!(r44 < r41)) {
                                r42 += r34;
                            } else {
                                r41 -= r34;
                            }
                        }
                        if (r41 <= r44 && r44 <= r42) goto L1CF344;
                        v10 = i32(self);
                    }
                    v20 = 0;
                    goto L1CF35C;
                }
            }
L1CF344:
            v54 = 1;
            f32(c) = 1.0f;
            return ret(v54);
        }
L1CF35C:
        r58 = f32(b + 0x8C);
        r59 = f32(b + 0x88) - f32(v10);
        r60 = f32(b + 0x90);
        f32(frame.sp) = r59;
        r63 = r58 - f32(v10 + 4);
        f32(frame.sp + 4) = r63;
        r65 = r60 - f32(v10 + 8);
        f32(frame.sp + 8) = r65;
        r71 = sqrt(r59 * r59 + r63 * r63 + r65 * r65) - f32(v10 + 0xC);
        if (!(r71 <= 0.0f)) {
            f32(c) = 1.0f / (r71 + 1.0f);
        } else {
            f32(c) = 1.0f;
        }
        v54 = v20;
        return ret(v54);
    }
L1CF238:
    v54 = 0;
    return ret(v54);
}
DECOMP_PORT(001CF1F0, 0)

static void decomp_001CF400(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v55;
    int32_t v10 = 0x4856D8;
    i32(0x4856D8) = 0;
    for (;;) {
        i32(v10 + 0x1C) = 0;
        i32(v10 + 0x38) = 0;
        i32(v10 + 0x54) = 0;
        i32(v10 + 0x70) = 0;
        i32(v10 + 0x8C) = 0;
        i32(v10 + 0xA8) = 0;
        i32(v10 + 0xC4) = 0;
        i32(v10 + 0xE0) = 0;
        i32(v10 + 0xFC) = 0;
        i32(v10 + 0x118) = 0;
        i32(v10 + 0x134) = 0;
        i32(v10 + 0x150) = 0;
        i32(v10 + 0x16C) = 0;
        i32(v10 + 0x188) = 0;
        i32(v10 + 0x1A4) = 0;
        v10 += 0x1C0;
        if (v10 >= 0x485A58) {
            int32_t v22 = 0x3D0000;
            i32(0x3CEBA4) = 0;
            int32_t v23 = i32(0x3CEBA0);
            if (v23 != 0) {
                int32_t v27 = (b >> 8) & 1;
                i32(0x3CEC10) = v27;
                call_at(i32(0x3CEC0C), 0x1CF4D0, 0x3FF190 /* "Preparing regions (%d)" */, v23);
                int32_t i = 0;
                if (i32(0x3CEBA0) > 0) {
                    int32_t v38 = b & 0xFF;
                    int32_t v41 = i32(0x3CEC0C);
                    for (;;) {
                        call_at(v41, 0x1CF4FC, 0x3FF1A8 /* "  Region %d:" */, i);
                        int32_t v52 = i * 0x60;
                        if (v38 >= 0x20) {
                            v55 = i32(v52 + 0x485A6C);
                        } else {
                            v55 = i32(v52 + 0x485A68);
                        }
                        if (((v55 >> (v38 & 0x1F)) & 1) != 0) {
                            call_at(i32(0x3CEC0C), 0x1CF53C, 0x3FF1B8 /* "  ...is ok for event type" */);
                            int32_t v65 = i32(0x3CEBA4);
                            i32(v65 * 0x1C + 0x4856D8) = i * 0x60 + 0x485A58;
                            if (v27 != 0) {
                                int32_t v81 = v65 * 0x1C + 0x4856D8;
                                call_at(i32(i32(v81 + 0x18) + 0x10), 0x1CF580, v81, self, 0x4856D8, 0x1C);
                            }
                            i32(0x3CEBA4) = i32(0x3CEBA4) + 1;
                        }
                        ++i;
                        v41 = i32(0x3CEC0C);
                        if (i >= i32(0x3CEBA0)) break;
                    }
                }
                v22 = i32(0x3CEBA4);
                if (v22 == 0) {
                    call_at(i32(0x3CEC0C), 0x1CF5C0, 0x3FF1D8 /* "Found no regions!  Using only region 0" */);
                    i32(0x4856D8) = 0x485A58;
                    if (v27 != 0) call_at(i32(i32(0x4856F0) + 0x10), 0x1CF5E4, 0x4856D8, self);
                    v22 = 1;
                    i32(0x3CEBA4) = 1;
                }
            }
            return ret(v22);
        }
        i32(v10) = 0;
    }
}
DECOMP_PORT(001CF400, 0)

static void decomp_001CF620(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v3;
    int32_t v7;
    int32_t v8;
    int32_t v25;
    int32_t v26;
    int32_t v1 = i32(self + 4);
    int32_t v2 = i32(self);
    if (v1 == 0) {
        v3 = v2 + 8;
    } else {
        v3 = v2 + 0x10;
    }
    int32_t v5 = i32(b + 4);
    Num r6 = f32(v3);
    if (v5 == 0) {
        v7 = i32(b);
        v8 = v7 + 4;
    } else {
        v7 = i32(b);
        v8 = v7 + 0xC;
    }
    Num r9 = f32(v8);
    int32_t v10 = v2 + 4;
    if (v1 != 0) v10 = v2 + 0xC;
    if (r6 < f32(v10)) r6 += x0;
    int32_t v14 = v2 + 4;
    if (v1 != 0) v14 = v2 + 0xC;
    if (r9 < f32(v14)) r9 += x0;
    int32_t v17 = v2 + 4;
    if (v1 != 0) v17 = v2 + 0xC;
    Num r23 = max((r6 + r9) * 0.5f, f32(v17));
    if (x0 <= r23) r23 -= x0;
    if (v1 == 0) {
        v25 = v2 + 8;
    } else {
        v25 = v2 + 0x10;
    }
    f32(v25) = r23;
    if (v5 == 0) {
        v26 = v7 + 4;
    } else {
        v26 = v7 + 0xC;
    }
    f32(v26) = r23;
    return ret(v17);
}
DECOMP_PORT(001CF620, kDiffNoResult)

static void decomp_001CF6F8(void) {
    Frame frame(0x2B0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v28;
    int32_t v37;
    int32_t v82;
    int32_t v17 = call(f_001CF400, 0x1CF734, self, b);
    int32_t v21 = 0;
    if ((b & 0x100) != 0) {
        int32_t v25 = i32(0x3CEBA4);
        for (;;) {
            int32_t i = 0;
            int32_t v27 = 0;
            if (v25 <= 0) {
                v28 = v21 + 1;
            } else {
                v28 = v21 + 1;
                for (;;) {
                    int32_t v35 = i32(i32(i * 0x1C + 0x4856D8) + 0x5C);
                    if (v35 == 0) {
                        v37 = 1;
                    } else {
                        v37 = 0;
                        if (v35 == 1) v37 = 2;
                    }
                    int32_t v39 = i32(0x3CEBA4);
                    if (v37 == v21) {
                        int32_t v44 = v27 * 8;
                        int32_t v45 = i * 0x1C + 0x4856D8;
                        i32(frame.sp + v44 + 4) = 0;
                        i32(frame.sp + v44) = v45;
                        ++v27;
                        if (i32(v45 + 0x14) != 0) {
                            int32_t v51 = v27 * 8;
                            int32_t v56 = i32(frame.sp + v27 * 8 - 8);
                            i32(frame.sp + v51 + 4) = 1;
                            i32(frame.sp + v51) = v56;
                            ++v27;
                        }
                        v39 = i32(0x3CEBA4);
                    }
                    ++i;
                    if (i >= v39) break;
                }
            }
            if (v27 > 0) {
                int32_t v63 = v27 - 1;
                call(f_003A6130, 0x1CF834, frame.sp, v27, 8, 0x1D47C0);
                int32_t j = 0;
                Num r71 = f32(i32(self + 0x2C) + v21 * 4 + 0xC);
                if (v63 <= 0) {
                    v82 = v27 * 8 - 8;
                } else {
                    int32_t v72 = v27 * 8;
                    int32_t v73 = j * 8;
                    for (;;) {
                        ++j;
                        call(f_001CF620, 0x1CF870, frame.sp + v73, frame.sp + v73 + 8, r71);
                        v73 = j * 8;
                        if (j >= v63) {
                            v82 = v72 - 8;
                            break;
                        }
                    }
                }
                call(f_001CF620, 0x1CF89C, frame.sp + v82, frame.sp, r71);
            }
            v21 = v28;
            v25 = i32(0x3CEBA4);
            if (v21 >= 3) {
                int32_t k = 0;
                v17 = call_at(i32(0x3CEC0C), 0x1CF8C8, 0x3FF200 /* "Region longitudes: (%d)" */, i32(0x3CEBA4));
                if (i32(0x3CEBA4) <= 0) break;
                for (;;) {
                    uint64_t v112 = call_wide(f_003A3CC8, 0x1CF8F8, Num(f32(k * 0x1C + 0x4856DC)));
                    uint64_t v121 = call_wide(f_003A3CC8, 0x1CF90C, Num(f32(k * 0x1C + 0x4856E0)));
                    call_at(i32(0x3CEC0C), 0x1CF928, 0x3FF218 /* "  %2d: %.3f  %.3f" */, k, v112, v121);
                    int32_t v136 = k * 0x1C;
                    if (i32(v136 + 0x4856EC) != 0) {
                        uint64_t v142 = call_wide(f_003A3CC8, 0x1CF948, Num(f32(v136 + 0x4856E4)));
                        uint64_t v151 = call_wide(f_003A3CC8, 0x1CF95C, Num(f32(k * 0x1C + 0x4856E8)));
                        call_at(i32(0x3CEC0C), 0x1CF978, 0x3FF230 /* " +%2d: %.3f  %.3f" */, k, v142, v151);
                    }
                    ++k;
                    v17 = k < i32(0x3CEBA4);
                    if (v17 == 0) return ret(v17);
                }
            }
        }
    }
    return ret(v17);
}
DECOMP_PORT(001CF6F8, 0)

static void decomp_001CF9C0(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v64;
    int32_t v129;
    Num r5;
    int32_t v6;
    int32_t v10;
    int32_t v75;
    int32_t v76;
    int32_t v18;
    Num r20;
    int32_t v84;
    int32_t v26;
    int32_t v91;
    int32_t v32;
    Num r103;
    int32_t v105;
    int32_t v45;
    int32_t v112;
    int32_t v53;
    r5 = -1.0f;
    v6 = i32(0x3CEC10);
    v10 = 0;
    v18 = 0;
    r20 = -1.0f;
    i32(frame.sp + 0x14) = -1;
    i32(frame.sp + 0x18) = -1;
    if (v6 != 0) {
        v26 = i32(self + 0x260);
        v32 = call_at(i32(i32(v26) + 0x18), 0x1CFA40, v26, b);
        if (call(f_001BFA30, 0x1CFA48) == 0) {
            v53 = 0;
            if (i32(v32 + 0x6C) == 0) v53 = call(f_0013B210, 0x1CFA94, v32, v32);
            call(f_0013B198, 0x1CFAA4, frame.sp, v32, v53);
            v64 = i32(frame.sp);
            f32(0x3CEC14) = f32(v64 + 0x1C) + f32(v64 + 0x18) * f32(frame.sp + 4);
        } else {
            call(f_0013B198, 0x1CFA5C, frame.sp, v32, i32(self + 0x1BE0));
            v45 = i32(frame.sp);
            f32(0x3CEC14) = f32(v45 + 0x1C) + f32(v45 + 0x18) * f32(frame.sp + 4);
        }
        if (call(f_0013E328, 0x1CFAC8, v32) != 0) {
            v75 = i32(v32);
            v76 = 3;
            if (v75 != 0) v76 = u8(v75 + 0x34);
            f32(0x3CEC14) = f32(i32(v32 + 0x2C) + v76 * 4 + 0xC) - f32(0x3CEC14);
        }
    }
    v84 = 0;
    if (i32(0x3CEBA4) > 0) {
        for (;;) {
            v91 = v84 * 0x1C;
            i32(frame.sp + 0x10) = 0;
            if (call_at(i32(i32(v91 + 0x4856F0) + 0xC), 0x1CFB44, v91 + 0x4856D8, self, frame.sp + 0x10, b) == 0) {
                v105 = i32(0x3CEBA4);
                if (v18 != 0) goto L1CFBBC;
                if (v10 != 0 && !(r5 < f32(frame.sp + 0x10))) {
                    ++v84;
                    goto L1CFBC0;
                }
                v105 = i32(0x3CEBA4);
                if (i32(i32(v91 + 0x4856D8) + 0x58) == 0) goto L1CFBBC;
                r5 = f32(frame.sp + 0x10);
                v10 = 1;
                i32(frame.sp + 0x18) = v84;
            } else {
                r103 = f32(frame.sp + 0x10);
                if (v18 == 0) {
                    r20 = r103;
                } else {
                    v105 = i32(0x3CEBA4);
                    if (!(r20 < r103)) goto L1CFBBC;
                    r20 = r103;
                }
                v18 = 1;
                i32(frame.sp + 0x14) = v84;
            }
            v105 = i32(0x3CEBA4);
L1CFBBC:
            ++v84;
L1CFBC0:
            if (v84 >= v105) break;
        }
    }
    v112 = i32(frame.sp + 0x14);
    if (v18 == 0) {
        i32(frame.sp + 0x14) = i32(frame.sp + 0x18);
        if (v10 == 0) {
            if (b == -1) {
                if (i32(0x485654) == 0) {
                    i32(0x485654) = 1;
                    call(f_00331E48, 0x1CFC54, 0x3FEB38, 0x3FF280 /* "find_best_region: didn't find any with CG_ANY?!?" */);
                }
                v129 = -1;
                return ret(v129);
            }
            if (i32(0x485650) == 0) {
                i32(0x485650) = 1;
                call(f_00331E48, 0x1CFC14, 0x3FEB38, 0x3FF248 /* "find_best_region: didn't find any, trying all groups..." */);
            }
            v129 = call(f_001CF9C0, 0x1CFC24, self, -1);
            return ret(v129);
        }
        v112 = i32(frame.sp + 0x14);
    }
    v129 = (int32_t)((uint32_t)(i32(v112 * 0x1C + 0x4856D8) + (int32_t)0xFFB7A5A8u) / (uint32_t)0x60);
    return ret(v129);
}
DECOMP_PORT(001CF9C0, 0)

static void decomp_001CFCD0(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    Num r514;
    Num r519;
    Num r522;
    Num r523;
    Num r524;
    Num r525;
    Num r526;
    Num r527;
    Num r528;
    Num r529;
    Num r530;
    Num r534;
    Num r538;
    int32_t v28;
    int32_t v29;
    Num r542;
    Num r543;
    Num r544;
    Num r545;
    Num r549;
    int32_t v38;
    Num r553;
    int32_t v51;
    Num r568;
    Num r573;
    Num r575;
    Num r576;
    Num r577;
    Num r578;
    Num r579;
    Num r580;
    Num r581;
    int32_t v70;
    Num r582;
    Num r583;
    Num r584;
    int32_t v74;
    Num r587;
    Num r588;
    int32_t v80;
    Num r594;
    Num r595;
    Num r596;
    Num r597;
    Num r600;
    Num r603;
    Num r604;
    Num r607;
    Num r608;
    Num r609;
    Num r612;
    Num r615;
    Num r618;
    Num r619;
    Num r620;
    int32_t v109;
    Num r621;
    Num r622;
    int32_t v115;
    Num r629;
    int32_t v118;
    Num r633;
    Num r634;
    Num r635;
    int32_t v126;
    Num r639;
    int32_t v131;
    Num r643;
    int32_t v139;
    int32_t v658;
    int32_t v662;
    int32_t v663;
    int32_t v153;
    int32_t v156;
    int32_t v158;
    int32_t v164;
    int32_t v169;
    int32_t v172;
    int32_t v182;
    int32_t v184;
    int32_t v213;
    int32_t v219;
    int32_t v222;
    int32_t v234;
    int32_t v267;
    int32_t v282;
    int32_t v283;
    int32_t v292;
    int32_t v304;
    int32_t v314;
    int32_t v325;
    int32_t v329;
    int32_t v349;
    int32_t v361;
    int32_t v370;
    int32_t v371;
    int32_t v380;
    int32_t v382;
    int32_t v390;
    int32_t v399;
    int32_t v415;
    uint64_t v423;
    uint64_t v424;
    uint64_t v425;
    uint64_t v427;
    int32_t v434;
    Num r439;
    Num r440;
    Num r441;
    Num r442;
    Num r443;
    Num r447;
    Num r451;
    Num r458;
    int32_t v481;
    Num r501;
    Num r504;
    Num r509;
    i32(0x3CEBA0) = 0;
    i32(0x48D28C) = 0;
    i32(0x3CE9D4) = 0;
    i32(0x48D278) = 0;
    i32(0x48D27C) = 0;
    if (call(f_001326F8, 0x1CFD40, self) == 0) {
        if (call(f_001326F8, 0x1D0084, 0x3FF330 /* "camera2.val" */) != 0) {
            v282 = 0;
            v283 = call(f_00134DD0, 0x1D0094, 0x3FF330 /* "camera2.val" */);
            for (;;) {
                v292 = call_at(i32(i32(v283) + 0xC), 0x1D0160, v283, v282);
                if (v292 == 0) {
                    call(f_00134D60, 0x1D0174, v283);
                    break;
                }
                v304 = call_at(i32(i32(v292) + 8), 0x1D00AC, v292);
                if (call(f_003A72D8, 0x1D00BC, v304, 0x3FF2C8 /* "cam" */) != 0) {
                    ++v282;
                } else {
                    v314 = i32(0x48D28C);
                    if ((uint32_t)v314 >= (uint32_t)0xC8) {
                        if (i32(0x485658) == 0) {
                            i32(0x485658) = 1;
                            call(f_00331E48, 0x1D0144, 0x3FEB38, 0x3FF370 /* "physcam: too many TV cameras!" */);
                        }
                    } else {
                        v325 = call(f_001CD738, 0x1D00F0, v314 * 0x64 + 0x486658, v292);
                        v329 = i32(0x48D28C);
                        if (v325 == 0) {
                            call(f_00331E48, 0x1D0114, 0x3FF340 /* "physcam: failed to load tv camera (index %d)" */, v282);
                            ++v282;
                            continue;
                        }
                        i32(0x48D28C) = v329 + 1;
                    }
                    ++v282;
                }
            }
        }
    } else {
        v28 = 0;
        v29 = call(f_00134DD0, 0x1CFD50, self);
        for (;;) {
            v38 = call_at(i32(i32(v29) + 0xC), 0x1D0058, v29, v28);
            if (v38 == 0) {
                call(f_00134D60, 0x1D006C, v29);
                break;
            }
            v51 = call_at(i32(i32(v38) + 8), 0x1CFD64, v38);
            if (call(f_003A72D8, 0x1CFD74, v51, 0x3FF2C8 /* "cam" */) != 0) {
                v80 = call_at(i32(i32(v38) + 8), 0x1CFDC0, v38);
                if (call(f_003A72D8, 0x1CFDD0, v80, 0x3FF2D0 /* "region_sphere" */) != 0) {
                    v109 = call_at(i32(i32(v38) + 8), 0x1CFE20, v38);
                    v115 = call(f_003A72D8, 0x1CFE30, v109, 0x3FF2E0 /* "raceday" */);
                    v118 = i32(v38);
                    if (v115 != 0) {
                        v164 = call_at(i32(v118 + 8), 0x1CFED4, v38, 0x400000 /* "rdtrdmg.sfx" */);
                        v169 = call(f_003A72D8, 0x1CFEE0, v164, 0x3FF2C0 /* "house" */);
                        v172 = i32(v38);
                        if (v169 != 0) {
                            v213 = call_at(i32(v172 + 8), 0x1CFF6C, v38);
                            v219 = call(f_003A72D8, 0x1CFF7C, v213, 0x3FF2E8 /* "namedcam" */);
                            v222 = i32(v38);
                            if (v219 != 0) {
                                v267 = call_at(i32(v222 + 8), 0x1D0034, v38);
                                call(f_00331E48, 0x1D0040, 0x3FF308 /* "unrecognized table '%s' in camera file" */, v267);
                                goto L1D0040;
                            }
                            v182 = call_at(i32(v222 + 0x18), 0x1CFFA0, v38, 0x3FF2B8 /* "name" */, 0x3FF2F8 /* "def_name" */);
                            v234 = i32(0x3CE9D4);
                            i32(0x3CE9D4) = v234 + 1;
                            v139 = v234 * 0x48 + 0x48BD58;
                            call(f_001D0EE0, 0x1CFFD0, v139, v38);
                            call(f_003A7C70, 0x1CFFE0, v139 + 0x38, v182, 0x10);
                            if (call(f_003A72D8, 0x1CFFEC, v182, 0x3FF2C0 /* "house" */) == 0) {
                                i32(0x48D27C) = v139;
                                goto L1D0040;
                            }
                        } else {
                            v182 = call_at(i32(v172 + 0x18), 0x1CFF00, v38, 0x3FF2B8 /* "name" */, 0x3FF2C0 /* "house" */);
                            v184 = i32(0x3CE9D4);
                            i32(0x3CE9D4) = v184 + 1;
                            v139 = v184 * 0x48 + 0x48BD58;
                            call(f_001D0EE0, 0x1CFF30, v139, v38);
                            call(f_003A7C70, 0x1CFF40, v139 + 0x38, v182, 0x10);
                            if (call(f_003A72D8, 0x1CFF4C, v182, 0x3FF2C0 /* "house" */) == 0) {
                                i32(0x48D27C) = v139;
                                goto L1D0040;
                            }
                        }
                        v158 = v182;
                        v156 = i32(0x3CE984);
                    } else {
                        v126 = call_at(i32(v118 + 0x18), 0x1CFE54, v38, 0x3FF2B8 /* "name" */, i32(0x3CE984));
                        v131 = i32(0x3CE9D4);
                        i32(0x3CE9D4) = v131 + 1;
                        v139 = v131 * 0x48 + 0x48BD58;
                        call(f_001D0EE0, 0x1CFE84, v139, v38);
                        call(f_003A7C70, 0x1CFE94, v139 + 0x38, v126, 0x10);
                        v153 = call(f_003A72D8, 0x1CFEA4, v126, 0x3FF2C0 /* "house" */);
                        v156 = i32(0x3CE984);
                        if (v153 == 0) {
                            i32(0x48D27C) = v139;
                            goto L1D0040;
                        }
                        v158 = v126;
                    }
                    if (call(f_003A72D8, 0x1D0010, v158, v156) != 0) {
                        ++v28;
                        continue;
                    }
                    i32(0x48D278) = v139;
                } else if (call(f_001CE0C0, 0x1CFDFC, i32(0x3CEBA0) * 0x60 + 0x485A58, v38) != 0) i32(0x3CEBA0) = i32(0x3CEBA0) + 1;
            } else {
                v70 = call(f_001CD738, 0x1CFDA0, i32(0x48D28C) * 0x64 + 0x486658, v38);
                v74 = i32(0x48D28C);
                if (v70 != 0) i32(0x48D28C) = v74 + 1;
            }
L1D0040:
            ++v28;
        }
    }
    v349 = u8(0x3FE8F0);
    f32(0x48CAFC) = 1.0f;
    i32(0x48CB08) = 0;
    i8(0x48CB10) = v349;
    f32(0x48CADC) = 1.0f;
    i32(0x48CAE0) = 0;
    i32(0x48CAE4) = 0;
    i32(0x48CAE8) = 0;
    f32(0x48CAEC) = 1.0f;
    i32(0x48CAF0) = 0;
    i32(0x48CAF4) = 0;
    i32(0x48CAF8) = 0;
    i32(0x48CB00) = 0;
    i32(0x48CB04) = 0;
    i32(0x48CAD8) = 1;
    f32(0x48CB0C) = 1.5707964f;
    if (i32(0x48D278) == 0) {
        v361 = i32(0x3CE9D4);
        v370 = i32(0x3CE984);
        i32(0x3CE9D4) = v361 + 1;
        v371 = v361 * 0x48 + 0x48BD58;
        f32(v371 + 4) = 1.0f;
        f32(v371 + 0x24) = 1.0f;
        i32(v371 + 8) = 0;
        i32(v371 + 0xC) = 0;
        i32(v371 + 0x10) = 0;
        f32(v371 + 0x14) = 1.0f;
        i32(v371 + 0x18) = 0;
        i32(v371 + 0x1C) = 0;
        i32(v371 + 0x20) = 0;
        i32(v371 + 0x28) = 0;
        i32(v371 + 0x30) = 0;
        i32(v371 + 0x2C) = 0;
        i32(0x48D278) = v371;
        f32(v371 + 0x34) = 1.5707964f;
        i8(v371 + 0x38) = v349;
        i32(v371) = 1;
        call(f_003A7068, 0x1D0268, v371 + 0x38, v370, v371 + 0x28, v349);
    }
    v380 = i32(0x48D27C);
    if (v380 == 0) {
        v382 = i32(0x3CE9D4);
        i32(0x3CE9D4) = v382 + 1;
        v390 = v382 * 0x48 + 0x48BD58;
        i32(v390) = 1;
        v380 = v390;
        i32(0x48D27C) = v390;
    }
    f32(v380 + 0x34) = 1.48353f;
    v399 = call(f_001120D8, 0x1D02CC, 0x3FF390 /* "info" */, 0, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
    if (call_at(i32(i32(v399) + 0xC), 0x1D02E4, v399, 0x3FF398 /* "house_car_frame64" */) != 0) {
        v415 = i32(0x48D27C);
        call_at(i32(i32(v399) + 0x44), 0x1D0308, frame.sp, v399, 0x3FF398 /* "house_car_frame64" */);
        v423 = u64(frame.sp + 8);
        v424 = u64(frame.sp + 0x10);
        v425 = u64(frame.sp + 0x18);
        u64(v415 + 4) = u64(frame.sp);
        u64(v415 + 0xC) = v423;
        u64(v415 + 0x14) = v424;
        u64(v415 + 0x1C) = v425;
        v427 = u64(frame.sp + 0x28);
        u64(v415 + 0x24) = u64(frame.sp + 0x20);
        u64(v415 + 0x2C) = v427;
        v434 = i32(0x48D27C);
        i32(frame.sp) = 0;
        f32(frame.sp + 4) = 4.0f;
        f32(frame.sp + 8) = -15.0f;
        if (frame.sp + 0x10 != frame.sp) {
            r458 = f32(frame.sp);
            f32(frame.sp + 0x10) = r458 * f32(v434 + 4) + 4.0f * f32(v434 + 0x10) + -15.0f * f32(v434 + 0x1C);
            f32(frame.sp + 0x14) = r458 * f32(v434 + 8) + 4.0f * f32(v434 + 0x14) + -15.0f * f32(v434 + 0x20);
            f32(frame.sp + 0x18) = f32(frame.sp) * f32(v434 + 0xC) + f32(frame.sp + 4) * f32(v434 + 0x18) + f32(frame.sp + 8) * f32(v434 + 0x24);
        } else {
            r439 = f32(v434 + 0xC);
            r440 = f32(v434 + 0x18);
            r441 = f32(v434 + 0x24);
            r442 = f32(frame.sp);
            r443 = f32(v434 + 8);
            r447 = f32(v434 + 0x14);
            r451 = f32(v434 + 0x20);
            f32(frame.sp + 0x10) = r442 * f32(v434 + 4) + 4.0f * f32(v434 + 0x10) + -15.0f * f32(v434 + 0x1C);
            f32(frame.sp + 0x14) = r442 * r443 + 4.0f * r447 + -15.0f * r451;
            f32(frame.sp + 0x18) = r442 * r439 + 4.0f * r440 + -15.0f * r441;
        }
        v481 = i32(0x48D27C);
        f32(v434 + 0x28) = f32(v434 + 0x28) + f32(frame.sp + 0x10);
        f32(v434 + 0x2C) = f32(v434 + 0x2C) + f32(frame.sp + 0x14);
        f32(v434 + 0x30) = f32(v434 + 0x30) + f32(frame.sp + 0x18);
        i32(frame.sp + 8) = 0;
        f32(frame.sp + 4) = -0.26179942f;
        r501 = f32(frame.sp + 8);
        f32(frame.sp) = -0.17453295f;
        r504 = call_f(f_0039BB28, 0x1D04D8, Num(-0.26179942f));
        r509 = call_f(f_0039BD68, 0x1D04E4, Num(-0.26179942f));
        f32(frame.sp + 0x30) = r504;
        f32(frame.sp + 0x34) = r501;
        f32(frame.sp + 0x3C) = r501;
        f32(frame.sp + 0x38) = -r509;
        f32(frame.sp + 0x40) = 1.0f;
        f32(frame.sp + 0x48) = r509;
        f32(frame.sp + 0x50) = r504;
        f32(frame.sp + 0x44) = r501;
        f32(frame.sp + 0x4C) = r501;
        r514 = call_f(f_0039BB28, 0x1D0514, Num(-0.17453295f));
        r519 = call_f(f_0039BD68, 0x1D0520, Num(-0.17453295f));
        f32(frame.sp + 0x80) = r514;
        f32(frame.sp + 0x70) = r514;
        f32(frame.sp + 0x60) = 1.0f;
        f32(frame.sp + 0x64) = r501;
        f32(frame.sp + 0x68) = r501;
        f32(frame.sp + 0x7C) = -r519;
        f32(frame.sp + 0x6C) = r501;
        f32(frame.sp + 0x74) = r519;
        f32(frame.sp + 0x78) = r501;
        r522 = f32(frame.sp + 0x30);
        r523 = f32(frame.sp + 0x68);
        r524 = f32(frame.sp + 0x70);
        r525 = f32(frame.sp + 0x74);
        r526 = f32(frame.sp + 0x64);
        r527 = f32(frame.sp + 0x6C);
        r528 = f32(frame.sp + 0x3C);
        r529 = f32(frame.sp + 0x48);
        r530 = f32(frame.sp + 0x78);
        r534 = f32(frame.sp + 0x7C);
        r538 = f32(frame.sp + 0x80);
        r542 = f32(frame.sp + 0x40);
        r543 = f32(frame.sp + 0x4C);
        r544 = f32(frame.sp + 0x34);
        r545 = f32(frame.sp + 0x38);
        r549 = f32(frame.sp + 0x44);
        r553 = f32(frame.sp + 0x50);
        f32(frame.sp + 0x30) = r522 * 1.0f + r528 * r526 + r529 * r523;
        f32(frame.sp + 0x3C) = r522 * r527 + r528 * r524 + r529 * r525;
        f32(frame.sp + 0x48) = r522 * r530 + r528 * r534 + r529 * r538;
        f32(frame.sp + 0x34) = r544 * 1.0f + r542 * r526 + r543 * r523;
        f32(frame.sp + 0x40) = r544 * r527 + r542 * r524 + r543 * r525;
        f32(frame.sp + 0x4C) = r544 * r530 + r542 * r534 + r543 * r538;
        f32(frame.sp + 0x38) = r545 * 1.0f + r549 * r526 + r553 * r523;
        f32(frame.sp + 0x44) = r545 * r527 + r549 * r524 + r553 * r525;
        f32(frame.sp + 0x50) = r545 * r530 + r549 * r534 + r553 * r538;
        r568 = call_f(f_0039BB28, 0x1D0624, r501);
        r573 = call_f(f_0039BD68, 0x1D0630, r501);
        f32(frame.sp + 0x60) = r568;
        f32(frame.sp + 0x70) = r568;
        f32(frame.sp + 0x7C) = r501;
        f32(frame.sp + 0x64) = r573;
        f32(frame.sp + 0x6C) = -r573;
        f32(frame.sp + 0x68) = r501;
        f32(frame.sp + 0x74) = r501;
        f32(frame.sp + 0x78) = r501;
        f32(frame.sp + 0x80) = 1.0f;
        r575 = f32(frame.sp + 0x64);
        r576 = f32(frame.sp + 0x68);
        r577 = f32(frame.sp + 0x70);
        r578 = f32(frame.sp + 0x74);
        r579 = f32(frame.sp + 0x30);
        r580 = f32(frame.sp + 0x6C);
        r581 = f32(frame.sp + 0x60);
        r582 = f32(frame.sp + 0x3C);
        r583 = f32(frame.sp + 0x48);
        r584 = f32(frame.sp + 0x7C);
        r587 = r579 * r580 + r582 * r577 + r583 * r578;
        r588 = f32(frame.sp + 0x78);
        r594 = r579 * r588 + r582 * r584 + r583 * 1.0f;
        r595 = f32(frame.sp + 0x40);
        r596 = f32(frame.sp + 0x4C);
        r597 = f32(frame.sp + 0x34);
        r600 = r597 * r588 + r595 * r584 + r596 * 1.0f;
        r603 = r597 * r581 + r595 * r575 + r596 * r576;
        r604 = f32(frame.sp + 0x38);
        r607 = r597 * r580 + r595 * r577 + r596 * r578;
        r608 = f32(frame.sp + 0x44);
        r609 = f32(frame.sp + 0x50);
        r612 = r604 * r581 + r608 * r575 + r609 * r576;
        f32(frame.sp + 0x30) = r579 * r581 + r582 * r575 + r583 * r576;
        r615 = r604 * r580 + r608 * r577 + r609 * r578;
        f32(frame.sp + 0x48) = r594;
        f32(frame.sp + 0x3C) = r587;
        r618 = r604 * r588 + r608 * r584 + r609 * 1.0f;
        f32(frame.sp + 0x34) = r603;
        f32(frame.sp + 0x40) = r607;
        f32(frame.sp + 0x4C) = r600;
        f32(frame.sp + 0x38) = r612;
        f32(frame.sp + 0x44) = r615;
        f32(frame.sp + 0x50) = r618;
        r619 = f32(v481 + 4);
        r620 = f32(frame.sp + 0x30);
        r621 = f32(v481 + 0x10);
        r622 = f32(v481 + 0x1C);
        r629 = f32(v481 + 8);
        r633 = f32(v481 + 0x14);
        r634 = f32(v481 + 0x20);
        r635 = f32(v481 + 0xC);
        r639 = f32(v481 + 0x18);
        r643 = f32(v481 + 0x24);
        f32(v481 + 4) = r619 * r620 + r621 * r603 + r622 * r612;
        f32(v481 + 0x24) = r635 * r594 + r639 * r600 + r643 * r618;
        f32(v481 + 0x10) = r619 * r587 + r621 * r607 + r622 * r615;
        f32(v481 + 0x1C) = r619 * r594 + r621 * r600 + r622 * r618;
        f32(v481 + 8) = r629 * r620 + r633 * r603 + r634 * r612;
        f32(v481 + 0x14) = r629 * r587 + r633 * r607 + r634 * r615;
        f32(v481 + 0x20) = r629 * r594 + r633 * r600 + r634 * r618;
        f32(v481 + 0xC) = r635 * r620 + r639 * r603 + r643 * r612;
        f32(v481 + 0x18) = r635 * r587 + r639 * r607 + r643 * r615;
    }
    v658 = i32(0x48D27C);
    v662 = i8(0x3FF2C4);
    v663 = i8(0x3FF2C5);
    i32(v658 + 0x38) = i32(0x3FF2C0 /* "house" */);
    i8(v658 + 0x3C) = v662;
    i8(v658 + 0x3D) = v663;
    return ret(v658);
}
DECOMP_PORT(001CFCD0, kDiffNoResult)

static void decomp_001D0858(void) {
    return tail(f_001CFCD0, 0x3FF3E8 /* "camera3.val" */);
}
DECOMP_PORT(001D0858, kDiffNoResult)

static void decomp_001D0868(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v13 = i32(b + 0x14);
    Num r14 = f32(b);
    Num r19 = r14 + (f32(v13) - r14) * x0;
    f32(frame.sp) = r19;
    Num r20 = f32(b + 4);
    Num r24 = r20 + (f32(v13 + 4) - r20) * x0;
    f32(frame.sp + 4) = r24;
    Num r25 = f32(b + 8);
    Num r29 = r25 + (f32(v13 + 8) - r25) * x0;
    f32(frame.sp + 0x10) = r29;
    Num r30 = f32(b + 0xC);
    Num r46 = f32(b + 0x28) * 0.3f - 0.305f;
    Num r47 = r30 + (f32(v13 + 0xC) - r30) * x0;
    Num r50 = rsqrt(1.0f, r29 * r29 + r47 * r47);
    Num r52 = r47 * r50;
    Num r53 = -(r29 * r50);
    f32(frame.sp + 0x10) = r52;
    f32(frame.sp + 0x14) = r53;
    Num r56 = r19 + r52 * r46;
    f32(self + 0x24) = r56;
    f32(frame.sp + 0x20) = r56;
    f32(frame.sp + 0x24) = r24 + r53 * r46;
    i32(self + 0x28) = 0;
    f32(self + 0x2C) = f32(frame.sp + 0x24);
    call(f_00211CB8, 0x1D0970, self + 0x24);
    Num r66 = f32(frame.sp + 0x10);
    f32(self + 0x28) = f32(self + 0x28) + 2.0f;
    Num r70 = call_f(f_0039BB28, 0x1D0990, x1);
    Num r75 = call_f(f_0039BD68, 0x1D099C, x1);
    Num r76 = f32(frame.sp + 0x14);
    Num r78 = f32(frame.sp + 0x10);
    i32(self + 0xC) = 0;
    f32(frame.sp + 0x14) = r66 * r75 + r76 * r70;
    f32(frame.sp + 0x10) = r78 * r70 - r76 * r75;
    f32(self + 0x10) = 1.0f;
    i32(self + 0x14) = 0;
    f32(self + 0x18) = f32(frame.sp + 0x10);
    i32(self + 0x1C) = 0;
    Num r87 = f32(frame.sp + 0x14);
    f32(self + 0x20) = r87;
    if (self != self + 0xC && self != self + 0x18) {
        Num r93 = f32(self + 0x18);
        f32(self) = f32(self + 0x10) * r87 - f32(self + 0x14) * f32(self + 0x1C);
        Num r94 = f32(self + 0xC);
        f32(self + 4) = f32(self + 0x14) * r93 - r94 * f32(self + 0x20);
        f32(self + 8) = r94 * f32(self + 0x1C) - f32(self + 0x10) * r93;
    } else {
        Num r103 = f32(self + 0x14);
        Num r104 = f32(self + 0x1C);
        Num r105 = f32(self + 0x10);
        Num r108 = f32(self + 0x18);
        Num r109 = f32(self + 0xC);
        f32(self + 8) = r109 * r104 - r105 * r108;
        f32(self) = r105 * r87 - r103 * r104;
        f32(self + 4) = r103 * r108 - r109 * r87;
    }
    return ret(self + 0xC);
}
DECOMP_PORT(001D0868, kDiffNoResult)

static void decomp_001D0A98(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v14 = call(f_001766E8, 0x1D0ACC);
    if (v14 == 0) {
        int32_t v18 = i32(self + 0xC);
        if ((uint32_t)v18 >= (uint32_t)8 && v18 != 0xA && v18 != 0xB && v18 != 0xC && v18 != 0xD) {
            v14 = 0x3D0000;
        } else {
            v14 = 0x3D0000;
            Num r33 = f32(kRaceClock) - f32(self + 0x12C);
            if (r33 < 1.5f) {
                Num r42 = (1.5f - r33) * 0.6666667f;
                Num r44 = -1.0f;
                if (!(r42 < -1.0f)) {
                    r44 = 1.0f;
                    if (!(1.0f < r42)) {
                        Num r50 = r42 * r42;
                        if (!(0.0f < r42)) {
                            r44 = r50 * (r42 * -2.0f) - r42 * (r42 * 3.0f);
                        } else {
                            r44 = r50 * (r42 * -2.0f) + r42 * (r42 * 3.0f);
                        }
                    }
                }
                Num r79 = r44 * f32(self + 0x128);
                Num r82 = call_f(f_0039BD68, 0x1D0C24, Num(r33 * 56.548668f));
                Num r96 = r79 * (r82 * 0.122173056f + call_f(f_0012F3C8, 0x1D0C38, 0, Num(-0.052359883f), Num(0.052359883f)));
                Num r99 = call_f(f_0039BD68, 0x1D0C5C, Num(r33 * 45.238937f));
                Num r113 = r79 * (r99 * 0.122173056f + call_f(f_0012F3C8, 0x1D0C70, 0, Num(-0.052359883f), Num(0.052359883f)));
                Num r116 = call_f(f_0039BD68, 0x1D0C94, Num(r33 * 67.858406f));
                Num chance = call_f(f_0012F3C8, 0x1D0CA8, 0, Num(-0.052359883f), Num(0.052359883f));
                f32(frame.sp + 0x30) = r96;
                f32(frame.sp + 0x34) = r113;
                Num r129 = r79 * (r116 * 0.122173056f + chance);
                Num r133 = sqrt(r96 * r96 + r113 * r113 + r129 * r129);
                f32(frame.sp + 0x38) = r129;
                if (!(0.0001f < r133)) {
                    i32(frame.sp + 4) = 0;
                    f32(frame.sp + 0x20) = 1.0f;
                    f32(frame.sp) = 1.0f;
                    i32(frame.sp + 8) = 0;
                    i32(frame.sp + 0xC) = 0;
                    f32(frame.sp + 0x10) = 1.0f;
                    i32(frame.sp + 0x14) = 0;
                    i32(frame.sp + 0x18) = 0;
                    i32(frame.sp + 0x1C) = 0;
                } else {
                    Num r138 = 1.0f / r133;
                    Num r139 = r138 * r129;
                    Num r140 = r138 * r113;
                    Num r141 = r138 * r96;
                    Num r144 = call_f(f_0039BD68, 0x1D0D08, r133);
                    Num r149 = call_f(f_0039BB28, 0x1D0D14, r133);
                    Num r150 = 1.0f - r149;
                    Num r152 = r144 * r139;
                    Num r155 = r150 * r141;
                    Num r158 = r155 * r139;
                    Num r159 = r155 * r140;
                    Num r160 = r144 * r140;
                    Num r164 = r144 * r141;
                    Num r165 = r150 * r140 * r139;
                    f32(frame.sp + 0xC) = r159 - r152;
                    f32(frame.sp + 4) = r159 + r152;
                    f32(frame.sp + 8) = r158 - r160;
                    f32(frame.sp) = r150 * (r141 * r141) + r149;
                    f32(frame.sp + 0x14) = r165 + r164;
                    f32(frame.sp + 0x10) = r150 * (r140 * r140) + r149;
                    f32(frame.sp + 0x18) = r158 + r160;
                    f32(frame.sp + 0x1C) = r165 - r164;
                    f32(frame.sp + 0x20) = r150 * (r139 * r139) + r149;
                }
                v14 = self + 0x54;
                Num r178 = f32(self + 0x54);
                Num r179 = f32(frame.sp);
                Num r180 = f32(frame.sp + 0xC);
                Num r181 = f32(frame.sp + 0x18);
                Num r182 = f32(frame.sp + 4);
                Num r183 = f32(frame.sp + 0x10);
                Num r184 = f32(frame.sp + 0x1C);
                Num r185 = f32(v14 + 4);
                Num r186 = f32(v14 + 8);
                Num r187 = f32(frame.sp + 8);
                Num r191 = f32(frame.sp + 0x14);
                Num r195 = f32(frame.sp + 0x20);
                Num r199 = f32(v14 + 0xC);
                Num r200 = f32(v14 + 0x10);
                Num r201 = f32(v14 + 0x14);
                Num r208 = f32(v14 + 0x18);
                Num r212 = f32(v14 + 0x1C);
                Num r213 = f32(v14 + 0x20);
                f32(self + 0x54) = r179 * r178 + r180 * r185 + r181 * r186;
                f32(v14 + 0x20) = r187 * r208 + r191 * r212 + r195 * r213;
                f32(v14 + 0xC) = r179 * r199 + r180 * r200 + r181 * r201;
                f32(v14 + 0x18) = r179 * r208 + r180 * r212 + r181 * r213;
                f32(v14 + 4) = r182 * r178 + r183 * r185 + r184 * r186;
                f32(v14 + 0x10) = r182 * r199 + r183 * r200 + r184 * r201;
                f32(v14 + 0x1C) = r182 * r208 + r183 * r212 + r184 * r213;
                f32(v14 + 8) = r187 * r178 + r191 * r185 + r195 * r186;
                f32(v14 + 0x14) = r187 * r199 + r191 * r200 + r195 * r201;
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT(001D0A98, kDiffNoResult)

static void decomp_001D0EE0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r19 = call_f_at(i32(i32(b) + 0x24), 0x1D0F18, b, 0x3FEE00 /* "location_x" */);
    int32_t v20 = i32(b);
    f32(self + 0x28) = r19;
    Num r28 = call_f_at(i32(v20 + 0x24), 0x1D0F34, b, 0x3FEE48 /* "location_y" */);
    int32_t v29 = i32(b);
    f32(self + 0x2C) = r28;
    Num r37 = call_f_at(i32(v29 + 0x24), 0x1D0F50, b, 0x3FEE58 /* "location_z" */);
    int32_t v38 = i32(b);
    f32(self + 0x30) = r37;
    Num r46 = call_f_at(i32(v38 + 0x24), 0x1D0F6C, b, 0x3FF3F8 /* "basis_x_x" */);
    int32_t v47 = i32(b);
    f32(self + 4) = r46;
    Num r55 = call_f_at(i32(v47 + 0x24), 0x1D0F88, b, 0x3FF408 /* "basis_x_y" */);
    int32_t v56 = i32(b);
    f32(self + 8) = r55;
    Num r64 = call_f_at(i32(v56 + 0x24), 0x1D0FA4, b, 0x3FF418 /* "basis_x_z" */);
    int32_t v65 = i32(b);
    f32(self + 0xC) = r64;
    Num r73 = call_f_at(i32(v65 + 0x24), 0x1D0FC0, b, 0x3FF428 /* "basis_y_x" */);
    int32_t v74 = i32(b);
    f32(self + 0x10) = r73;
    Num r82 = call_f_at(i32(v74 + 0x24), 0x1D0FDC, b, 0x3FF438 /* "basis_y_y" */);
    int32_t v83 = i32(b);
    f32(self + 0x14) = r82;
    Num r91 = call_f_at(i32(v83 + 0x24), 0x1D0FF8, b, 0x3FF448 /* "basis_y_z" */);
    int32_t v92 = i32(b);
    f32(self + 0x18) = r91;
    Num r100 = call_f_at(i32(v92 + 0x24), 0x1D1014, b, 0x3FF458 /* "basis_z_x" */);
    int32_t v101 = i32(b);
    f32(self + 0x1C) = r100;
    Num r109 = call_f_at(i32(v101 + 0x24), 0x1D1030, b, 0x3FF468 /* "basis_z_y" */);
    int32_t v110 = i32(b);
    f32(self + 0x20) = r109;
    Num r118 = call_f_at(i32(v110 + 0x24), 0x1D104C, b, 0x3FF478 /* "basis_z_z" */);
    int32_t v119 = i32(b);
    f32(self + 0x24) = r118;
    Num r127 = call_f_at(i32(v119 + 0x24), 0x1D1068, b, 0x3FEBF0 /* "fov" */);
    int32_t v128 = i32(b);
    f32(self + 0x34) = r127;
    int32_t v136 = call_at(i32(v128 + 0x18), 0x1D108C, b, 0x3FF2B8 /* "name" */, 0x3FE8F0);
    int32_t v142 = call(f_003A7C70, 0x1D109C, self + 0x38, v136, 0x10);
    i32(self) = 1;
    return ret(v142);
}
DECOMP_PORT(001D0EE0, kDiffNoResult)

static void decomp_001D10C0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v14;
    uint64_t v16;
    uint64_t v17;
    uint64_t v18;
    uint64_t v20;
    int32_t v21;
    int32_t v23;
    int32_t v26;
    int32_t v27;
    Num r31;
    Num r32;
    Num r33;
    Num r38;
    Num r39;
    Num r40;
    Num r41;
    Num r45;
    Num r46;
    int32_t v85;
    Num r94;
    Num r97;
    Num r100;
    Num r106;
    Num r107;
    Num r108;
    int32_t v121;
    int32_t v122;
    int32_t v125;
    int32_t v131;
    int32_t v140;
    int32_t v150;
    int32_t v153;
    int32_t v154;
    uint64_t v172;
    int32_t v174;
    int32_t v206;
    Num r207;
    int32_t v208;
    int32_t v209;
    int32_t v210;
    Num r211;
    Num r212;
    Num r213;
    Num r215;
    Num r216;
    Num r217;
    Num r219;
    Num r221;
    Num r225;
    Num r229;
    Num r233;
    Num r237;
    uint64_t v251;
    uint64_t v252;
    uint64_t v253;
    uint64_t v255;
    Num r260;
    Num r263;
    Num r267;
    Num r268;
    Num r272;
    Num r273;
    Num r274;
    Num r275;
    Num r276;
    Num r277;
    Num r278;
    Num r280;
    Num r282;
    Num r284;
    Num r288;
    Num r289;
    Num r290;
    Num r291;
    Num r293;
    Num r295;
    Num r297;
    int32_t v306;
    uint64_t v323;
    uint64_t v324;
    uint64_t v325;
    Num r329;
    Num r331;
    Num r332;
    Num r334;
    Num r344;
    int32_t v352;
    Num r353;
    int32_t v359;
    Num r371;
    int32_t v372;
    Num r375;
    int32_t v376;
    uint64_t v414;
    uint64_t v415;
    uint64_t v417;
    uint64_t v418;
    uint64_t v422;
    uint64_t v423;
    uint64_t v425;
    uint64_t v426;
    uint64_t v437;
    uint64_t v438;
    uint64_t v440;
    uint64_t v441;
    uint64_t v445;
    uint64_t v446;
    uint64_t v448;
    uint64_t v449;
    Num r452;
    v14 = i32(self + 0x114);
    v16 = u64(v14 + 0x6C);
    v17 = u64(v14 + 0x74);
    v18 = u64(v14 + 0x7C);
    u64(self + 0x88) = u64(v14 + 0x64);
    u64(self + 0x90) = v16;
    u64(self + 0x98) = v17;
    u64(self + 0xA0) = v18;
    v20 = u64(v14 + 0x8C);
    u64(self + 0xA8) = u64(v14 + 0x84);
    u64(self + 0xB0) = v20;
    v21 = i32(self + 0x114);
    v23 = i32(v21 + 0x10C);
    u64(self + 0x100) = u64(v21 + 0x104);
    i32(self + 0x108) = v23;
    u64(self + 0xF4) = u64(self + 0x100);
    i32(self + 0xFC) = i32(self + 0x108);
    v26 = i32(self + 0x114);
    v27 = v26 + 0x28;
    if (frame.sp != v27) {
        f32(frame.sp) = f32(v26 + 0x28) * f32(self + 0x88) + f32(v27 + 4) * f32(self + 0x94) + f32(v27 + 8) * f32(self + 0xA0);
        f32(frame.sp + 4) = f32(v26 + 0x28) * f32(self + 0x8C) + f32(v27 + 4) * f32(self + 0x98) + f32(v27 + 8) * f32(self + 0xA4);
        f32(frame.sp + 8) = f32(v26 + 0x28) * f32(self + 0x90) + f32(v27 + 4) * f32(self + 0x9C) + f32(v27 + 8) * f32(self + 0xA8);
    } else {
        r31 = f32(frame.sp);
        r32 = f32(frame.sp + 4);
        r33 = f32(frame.sp + 8);
        r38 = f32(self + 0x90);
        r39 = f32(self + 0x9C);
        r40 = f32(self + 0xA8);
        r41 = f32(self + 0x94);
        r45 = f32(self + 0xA0);
        r46 = f32(self + 0x88);
        f32(frame.sp + 4) = r31 * f32(self + 0x8C) + r32 * f32(self + 0x98) + r33 * f32(self + 0xA4);
        f32(frame.sp) = r31 * r46 + r32 * r41 + r33 * r45;
        f32(frame.sp + 8) = r31 * r38 + r32 * r39 + r33 * r40;
    }
    v85 = 0;
    f32(self + 0xAC) = f32(self + 0xAC) + f32(frame.sp);
    f32(self + 0xB0) = f32(self + 0xB0) + f32(frame.sp + 4);
    f32(self + 0xB4) = f32(self + 0xB4) + f32(frame.sp + 8);
    r94 = f32(self + 0xAC) - f32(self + 0x3C);
    f32(frame.sp) = r94;
    r97 = f32(self + 0xB0) - f32(self + 0x40);
    f32(frame.sp + 4) = r97;
    r100 = f32(self + 0xB4) - f32(self + 0x44);
    f32(frame.sp + 8) = r100;
    if (4.0f < r94 * r94 + r97 * r97 + r100 * r100) {
        r106 = f32(self + 0xF4);
        r107 = f32(self + 0xFC);
        r108 = f32(self + 0xF8);
        if (r106 * r106 + r108 * r108 + r107 * r107 < 400.0f) v85 = 1;
    }
    if (i32(0x3CE9C4) == 0) {
        v121 = i32(self + 0xC);
    } else {
        if ((call(f_001767A8, 0x1D1348) & 0x400) == 0) i32(0x3CE9C4) = 0;
        v26 = i32(self + 0x114);
        v121 = i32(self + 0xC);
    }
    v122 = i32(self);
    if (v121 != v122) {
        if (v121 == 4 && v122 == 0x17) {
            v125 = i32(self + 0x10C);
            goto L1D1394;
        }
        if (v122 != 4 || v121 != 0x17) i32(self + 0x10C) = 1;
    }
    v125 = i32(self + 0x10C);
L1D1394:
    if (v125 == 0) {
        v131 = v121 - 9;
        if (i32(0x3CE9C0) != 0 && (uint32_t)v131 < (uint32_t)5) {
            if (v131 == 1) {
                v140 = 1;
            } else if (v131 == 2) {
                v140 = 2;
            } else if (v131 == 3) {
                v140 = 3;
            } else if (v131 == 4) {
                v140 = 4;
            } else {
                v140 = 0;
            }
            v150 = v140 * 0x14;
            v153 = i32(v150 + 0x3CF0DC);
            v154 = i32(v150 + 0x3CF0D8);
            i32(v150 + 0x3CF0DC) = v153 + 1;
            if (v153 + 1 >= v154) i32(v150 + 0x3CF0DC) = 0;
            if (v154 >= 2) i32(self + 0x10C) = 1;
        }
    }
    i32(0x3CE9C0) = 0;
    if (v85 != 0) {
        i32(self + 0x10C) = 1;
        i32(self + 0x110) = 1;
    }
    if (i32(self + 0x118) != v26) {
        i32(self + 0x118) = v26;
        i32(self + 0x10C) = 1;
        i32(self + 0x110) = 1;
    }
    if (i32(self + 0x10C) != 0) call(f_00212778, 0x1D1480, self + 0x1B4);
    v172 = u64(self + 0xAC);
    u64(self + 0x3C) = v172;
    i32(self + 0x44) = i32(self + 0xB4);
    v174 = i32(self + 0xC);
    if ((uint32_t)v174 < (uint32_t)0x20) {
        if (v174 == 0) {
            call(f_001C4318, 0x1D14C8, self);
            v306 = i32(self + 0xC);
            goto L1D1D28;
        }
        if (v174 != 1) {
            if (v174 == 2) {
                call(f_001C5160, 0x1D14D8, self);
                v306 = i32(self + 0xC);
                goto L1D1D28;
            }
            if (v174 == 3) {
                call(f_001C5338, 0x1D14E8, self);
                v306 = i32(self + 0xC);
                goto L1D1D28;
            }
            if (v174 == 8 || v174 == 0xE) {
                call(f_001C81F0, 0x1D1820, kKeep, self);
                v306 = i32(self + 0xC);
                goto L1D1D28;
            }
            if (v174 == 9) {
                call(f_001CC380, 0x1D1A1C, i32(self + 0xC), self, kKeep, v172);
            } else {
                if (v174 == 0xA) {
                    call(f_001CBC88, 0x1D1A34, self, 1);
                    v306 = i32(self + 0xC);
                    goto L1D1D28;
                }
                if (v174 == 0xB) {
                    call(f_001CBC88, 0x1D1A48, self, 2);
                    v306 = i32(self + 0xC);
                    goto L1D1D28;
                }
                if (v174 == 0xC) {
                    call(f_001CBC88, 0x1D1A5C, self, 3);
                    v306 = i32(self + 0xC);
                    goto L1D1D28;
                }
                if (v174 == 0xD) {
                    call(f_001CBC88, 0x1D1A70, self, 4);
                    v306 = i32(self + 0xC);
                    goto L1D1D28;
                }
                if (v174 == 0xF) {
                    if (i32(self + 0x10C) != 0) {
                        v437 = u64(self + 0x5C);
                        v438 = u64(self + 0x64);
                        u64(0x3CE988) = u64(self + 0x54);
                        u64(0x3CE990) = v437;
                        u64(0x3CE998) = v438;
                        v440 = u64(self + 0x74);
                        v441 = u64(self + 0x7C);
                        u64(0x3CE9A0) = u64(self + 0x6C);
                        u64(0x3CE9A8) = v440;
                        u64(0x3CE9B0) = v441;
                        f32(0x3CE9B8) = f32(self + 0x168);
                    }
                    v445 = u64(0x3CE990);
                    v446 = u64(0x3CE998);
                    u64(self + 0x54) = u64(0x3CE988);
                    u64(self + 0x5C) = v445;
                    u64(self + 0x64) = v446;
                    v448 = u64(0x3CE9A8);
                    v449 = u64(0x3CE9B0);
                    u64(self + 0x6C) = u64(0x3CE9A0);
                    u64(self + 0x74) = v448;
                    u64(self + 0x7C) = v449;
                    r452 = f32(0x3CE9B8);
                    i32(self + 0xF4) = 0;
                    f32(self + 0x84) = r452;
                    i32(b) = 1;
                    i32(self + 0xFC) = 0;
                    i32(self + 0xF8) = 0;
                    goto L1D1D24;
                }
                if (v174 != 0x10) {
                    if (v174 == 0x11) {
                        v422 = u64(0x48CB58);
                        v423 = u64(0x48CB60);
                        u64(self + 0x54) = u64(0x48CB50);
                        u64(self + 0x5C) = v422;
                        u64(self + 0x64) = v423;
                        v425 = u64(0x48CB70);
                        v426 = u64(0x48CB78);
                        u64(self + 0x6C) = u64(0x48CB68);
                        u64(self + 0x74) = v425;
                        u64(self + 0x7C) = v426;
                        v306 = i32(self + 0xC);
                        goto L1D1D28;
                    }
                    if (v174 == 0x12) {
                        v414 = u64(0x48CB28);
                        v415 = u64(0x48CB30);
                        u64(self + 0x54) = u64(0x48CB20);
                        u64(self + 0x5C) = v414;
                        u64(self + 0x64) = v415;
                        v417 = u64(0x48CB40);
                        v418 = u64(0x48CB48);
                        u64(self + 0x6C) = u64(0x48CB38);
                        u64(self + 0x74) = v417;
                        u64(self + 0x7C) = v418;
                        v306 = i32(self + 0xC);
                        goto L1D1D28;
                    }
                    if (v174 == 0x13) {
                        u64(self + 0x54) = u64(self + 0x16C);
                        u64(self + 0x5C) = u64(self + 0x174);
                        u64(self + 0x64) = u64(self + 0x17C);
                        u64(self + 0x6C) = u64(self + 0x184);
                        u64(self + 0x74) = u64(self + 0x18C);
                        u64(self + 0x7C) = u64(self + 0x194);
                        i32(b) = 1;
                        f32(self + 0x84) = f32(self + 0x19C);
                        goto L1D1D24;
                    }
                    if (v174 == 0x14) {
                        call(f_001C75D8, 0x1D19D0, self);
                        v306 = i32(self + 0xC);
                        goto L1D1D28;
                    }
                    if (v174 == 0x16) {
                        if (((call(f_001767A8, 0x1D19E0) >> 8) & 1) == 0) goto L1D1A00;
                        call(f_001C7618, 0x1D19F8, self);
                        v306 = i32(self + 0xC);
                        goto L1D1D28;
                    }
                    if (v174 != 0x17) {
                        if (v174 == 0x18) {
                            r371 = 8.0f;
                            r375 = 1.6f;
                            v372 = self;
                        } else {
                            if (v174 == 0x19 || v174 == 0x1B) {
                                v376 = 7;
                                goto L1D1BD4;
                            }
                            if (v174 == 0x1A) {
                                r371 = 9.0f;
                                v372 = self;
                                r375 = 2.6f;
                            } else {
                                if (v174 == 0x1C) {
                                    call(f_001C8610, 0x1D1B94, self, Num(20.0f), Num(300.0f), Num(4.0f));
                                    v306 = i32(self + 0xC);
                                    goto L1D1D28;
                                }
                                if (v174 == 0x1D) {
                                    call(f_0014B1E8, 0x1D1BF0, frame.sp, frame.sp + 0x70);
                                    v323 = u64(frame.sp + 8);
                                    v324 = u64(frame.sp + 0x10);
                                    v325 = u64(frame.sp + 0x18);
                                    u64(self + 0x54) = u64(frame.sp);
                                    u64(self + 0x5C) = v323;
                                    u64(self + 0x64) = v324;
                                    u64(self + 0x6C) = v325;
                                    i32(self + 0x74) = i32(frame.sp + 0x20);
                                    r329 = f32(frame.sp + 0x70);
                                    if (i32(self) != 0x1D) {
                                        v359 = i32(frame.sp + 0x2C);
                                        u64(self + 0x78) = u64(frame.sp + 0x24);
                                        i32(self + 0x80) = v359;
                                        f32(self + 0x84) = r329;
                                        f32(0x485648) = r329;
                                        goto L1D1D24;
                                    }
                                    r331 = f32(self + 0x78);
                                    r332 = f32(self + 0x80);
                                    r334 = f32(self + 0x7C);
                                    r344 = f32(frame.sp + 0x70);
                                    f32(frame.sp + 0x30) = r331 + (f32(frame.sp + 0x24) - r331) * 0.1f;
                                    f32(frame.sp + 0x34) = r334 + (f32(frame.sp + 0x28) - r334) * 0.1f;
                                    f32(frame.sp + 0x38) = r332 + (f32(frame.sp + 0x2C) - r332) * 0.1f;
                                    v352 = i32(frame.sp + 0x38);
                                    u64(self + 0x78) = u64(frame.sp + 0x30);
                                    i32(self + 0x80) = v352;
                                    r353 = f32(0x485648);
                                    f32(self + 0x84) = r353 + (r344 - r353) * 0.1f;
                                    goto L1D1D24;
                                }
                                if (v174 == 0x1E) {
                                    call(f_001CAB50, 0x1D1D0C, self, c);
                                    v306 = i32(self + 0xC);
                                    goto L1D1D28;
                                }
                                if (v174 == 0x1F) {
                                    call(f_001C75C8, 0x1D19C0, self);
                                    goto L1D1A20;
                                }
                                call(f_001C57F0, 0x1D1504, i32(self + 0xC), self);
                                if (i32(0x3CE9C4) == 0) {
                                    if (!(0.0f <= f32(0x48D280))) {
                                        v306 = i32(self + 0xC);
                                        goto L1D1D28;
                                    }
                                    call(f_001C6A50, 0x1D180C, self);
                                    v306 = i32(self + 0xC);
                                    goto L1D1D28;
                                }
                                if (!(f32(self + 8) < 2.5f)) {
                                    i32(0x3CE9C4) = 0;
                                    goto L1D1D24;
                                }
                                if ((call(f_001767A8, 0x1D1538) & 0x400) == 0) {
                                    i32(0x3CE9C4) = 0;
                                    goto L1D1D24;
                                }
                                v206 = frame.sp + 0x40;
                                r207 = f32(self + 8) * 0.4f;
                                v208 = self + 0x54;
                                v209 = i32(0x48D27C) + 4;
                                v210 = 0xB;
                                for (;;) {
                                    r211 = f32(v209);
                                    v210 -= 6;
                                    r212 = f32(v208);
                                    r213 = f32(v208 + 4);
                                    r215 = f32(v208 + 8);
                                    r216 = f32(v208 + 0xC);
                                    r217 = f32(v208 + 0x10);
                                    r219 = f32(v208 + 0x14);
                                    v208 += 0x18;
                                    f32(v206) = r211 + (r212 - r211) * r207;
                                    r221 = f32(v209 + 4);
                                    f32(v206 + 4) = r221 + (r213 - r221) * r207;
                                    r225 = f32(v209 + 8);
                                    f32(v206 + 8) = r225 + (r215 - r225) * r207;
                                    r229 = f32(v209 + 0xC);
                                    f32(v206 + 0xC) = r229 + (r216 - r229) * r207;
                                    r233 = f32(v209 + 0x10);
                                    f32(v206 + 0x10) = r233 + (r217 - r233) * r207;
                                    r237 = f32(v209 + 0x14);
                                    v209 += 0x18;
                                    f32(v206 + 0x14) = r237 + (r219 - r237) * r207;
                                    v206 += 0x18;
                                    if (v210 < 0) {
                                        u64(frame.sp + 0x10) = u64(frame.sp + 0x40);
                                        u64(frame.sp + 0x18) = u64(frame.sp + 0x48);
                                        u64(frame.sp + 0x20) = u64(frame.sp + 0x50);
                                        u64(frame.sp + 0x28) = u64(frame.sp + 0x58);
                                        u64(frame.sp + 0x30) = u64(frame.sp + 0x60);
                                        u64(frame.sp + 0x38) = u64(frame.sp + 0x68);
                                        v251 = u64(frame.sp + 0x18);
                                        v252 = u64(frame.sp + 0x20);
                                        v253 = u64(frame.sp + 0x28);
                                        u64(self + 0x54) = u64(frame.sp + 0x10);
                                        u64(self + 0x5C) = v251;
                                        u64(self + 0x64) = v252;
                                        u64(self + 0x6C) = v253;
                                        v255 = u64(frame.sp + 0x38);
                                        u64(self + 0x74) = u64(frame.sp + 0x30);
                                        u64(self + 0x7C) = v255;
                                        r260 = f32(i32(0x48D27C) + 0x34);
                                        r263 = f32(self + 0x54);
                                        f32(self + 0x84) = r260 + (f32(self + 0x84) - r260) * (f32(self + 8) * 0.4f);
                                        r267 = f32(self + 0x5C);
                                        r268 = f32(self + 0x58);
                                        f32(frame.sp) = r263;
                                        f32(frame.sp + 8) = r267;
                                        r272 = rsqrt(1.0f, r263 * r263 + r268 * r268 + r267 * r267);
                                        f32(frame.sp + 4) = r268;
                                        r273 = r263 * r272;
                                        r274 = r267 * r272;
                                        r275 = f32(self + 0x6C);
                                        r276 = r268 * r272;
                                        r277 = f32(self + 0x70);
                                        r278 = f32(self + 0x74);
                                        r280 = r275 * r268 - r277 * r263;
                                        r282 = r278 * r263 - r275 * r267;
                                        r284 = r277 * r267 - r278 * r268;
                                        f32(self + 0x54) = r273;
                                        r288 = rsqrt(1.0f, r284 * r284 + r282 * r282 + r280 * r280);
                                        f32(frame.sp) = r273;
                                        r289 = r280 * r288;
                                        f32(frame.sp + 4) = r276;
                                        r290 = r284 * r288;
                                        f32(frame.sp + 8) = r274;
                                        r291 = r282 * r288;
                                        r293 = r274 * r290 - r273 * r289;
                                        r295 = r276 * r289 - r274 * r291;
                                        r297 = r273 * r291 - r276 * r290;
                                        f32(frame.sp + 0x10) = r290;
                                        f32(frame.sp + 0x14) = r291;
                                        f32(frame.sp + 0x18) = r289;
                                        f32(frame.sp + 0x20) = r295;
                                        f32(frame.sp + 0x24) = r293;
                                        f32(frame.sp + 0x28) = r297;
                                        f32(self + 0x58) = r276;
                                        f32(self + 0x5C) = r274;
                                        f32(self + 0x60) = r290;
                                        f32(self + 0x64) = r291;
                                        f32(self + 0x68) = r289;
                                        f32(self + 0x6C) = r295;
                                        f32(self + 0x74) = r297;
                                        f32(self + 0x70) = r293;
                                        goto L1D1D24;
                                    }
                                }
                            }
                        }
                        call(f_001C8610, 0x1D1BC8, v372, r371, r375, Num(0.9f));
                        v306 = i32(self + 0xC);
                        goto L1D1D28;
                    }
                    v376 = 4;
L1D1BD4:
                    call(f_001C57F0, 0x1D1BDC, v376, self);
                    v306 = i32(self + 0xC);
                    goto L1D1D28;
                }
                call(f_001C71F8, 0x1D193C, self);
            }
L1D1A20:
            i32(b) = 1;
            goto L1D1D24;
        }
L1D1A00:
        call(f_001C5158, 0x1D1A08, self);
        v306 = i32(self + 0xC);
        goto L1D1D28;
    }
    call(f_00331DF0, 0x1D1D24, 0x3FF488 /* "Unrecognized camera type (%d) (id=%d)" */, v174, c, v172);
L1D1D24:
    v306 = i32(self + 0xC);
L1D1D28:
    i32(self) = v306;
    f32(self + 0x168) = f32(self + 0x84);
    return ret(v306);
}
DECOMP_PORT(001D10C0, kDiffNoResult)

static void decomp_001D1D58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10 = 0x3FF5D0 /* "NICE_CAMERA_NAME" */;
    int32_t v14 = i32(c * 0x1B8 + 0x48CB8C);
    if ((uint32_t)(v14 - 9) < (uint32_t)5) {
        if (v14 == 0xA) {
            v10 = 0x3FF5E8 /* "Left Car Camera" */;
        } else if (v14 == 0xB) {
            v10 = 0x3FF5F8 /* "Right Car Camera" */;
        } else if (v14 == 0xC) {
            v10 = 0x3FF610 /* "Front Car Camera" */;
        } else if (v14 == 0xD) {
            v10 = 0x3FF628 /* "Back Car Camera" */;
        } else {
            int32_t v24 = i32(0x3CF0DC);
            if ((uint32_t)v24 < (uint32_t)3) v10 = i32(v24 * 4 + 0x3CE9C8);
        }
    }
    return tail(f_003A7C70, self, v10, b);
}
DECOMP_PORT(001D1D58, 0)

static void decomp_001D1E08(void) {
    Frame frame(0x1B0);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v16;
    int32_t v18;
    int32_t v31;
    int32_t v34;
    int32_t v36;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    uint64_t v42;
    uint64_t v43;
    uint64_t v44;
    Num r557;
    int32_t v46;
    Num r558;
    uint64_t v48;
    uint64_t v49;
    uint64_t v50;
    Num r559;
    uint64_t v52;
    uint64_t v53;
    Num r560;
    Num r561;
    int32_t v56;
    Num r562;
    Num r563;
    Num r567;
    Num r568;
    Num r569;
    int32_t v62;
    Num r573;
    uint64_t v64;
    uint64_t v65;
    uint64_t v66;
    Num r574;
    uint64_t v68;
    Num r578;
    Num r579;
    Num r580;
    Num r581;
    Num r585;
    Num r589;
    int32_t v78;
    Num r92;
    Num r93;
    Num r96;
    Num r99;
    int32_t v611;
    int32_t v104;
    Num r105;
    Num r106;
    Num r107;
    Num r108;
    Num r111;
    Num r112;
    Num r626;
    Num r117;
    Num r118;
    Num r119;
    Num r629;
    Num r630;
    Num r125;
    Num r126;
    Num r127;
    Num r128;
    Num r637;
    Num r638;
    Num r639;
    Num r640;
    Num r644;
    Num r645;
    Num r135;
    Num r136;
    Num r137;
    Num r143;
    int32_t v151;
    uint64_t v159;
    uint64_t v160;
    uint64_t v161;
    uint64_t v163;
    Num r164;
    Num r165;
    Num r168;
    Num r170;
    Num r173;
    Num r174;
    Num r175;
    Num r177;
    Num r179;
    Num r183;
    Num r184;
    Num r185;
    Num r186;
    Num r188;
    Num r190;
    Num r192;
    Num r196;
    uint64_t v205;
    uint64_t v206;
    Num r214;
    Num r215;
    Num r219;
    Num r225;
    Num r228;
    Num r230;
    Num r231;
    Num r232;
    Num r235;
    Num r240;
    Num r241;
    Num r244;
    Num r247;
    Num r248;
    Num r249;
    Num r250;
    Num r253;
    Num r254;
    int32_t v270;
    Num r272;
    Num r273;
    Num r274;
    Num r275;
    Num r281;
    Num r282;
    Num r283;
    Num r287;
    Num r288;
    Num r289;
    Num r328;
    Num r409;
    Num r410;
    Num r411;
    Num r412;
    Num r413;
    Num r414;
    Num r415;
    Num r419;
    Num r420;
    Num r421;
    Num r425;
    Num r426;
    Num r430;
    Num r431;
    Num r432;
    Num r433;
    Num r437;
    Num r441;
    Num r468;
    int32_t v471;
    Num r472;
    int32_t v473;
    Num r474;
    v10 = self * 0x1B8;
    v16 = v10 + 0x48CB80;
    v18 = v10 + 0x48B538;
    if (((v16 | v18) & 7) == 0) {
        v46 = v16 + 0x1A0;
        v34 = frame.sp + 0x3C;
        v36 = frame.sp + 0x80;
        v38 = frame.sp + 0xA4;
        v39 = frame.sp + 0x30;
        v40 = frame.sp + 0xC0;
        for (;;) {
            v48 = u64(v16 + 8);
            v49 = u64(v16 + 0x10);
            v50 = u64(v16 + 0x18);
            u64(v18) = u64(v16);
            u64(v18 + 8) = v48;
            u64(v18 + 0x10) = v49;
            u64(v18 + 0x18) = v50;
            v16 += 0x20;
            v18 += 0x20;
            if (v16 == v46) break;
        }
    } else {
        v31 = v16 + 0x1A0;
        v34 = frame.sp + 0x3C;
        v36 = frame.sp + 0x80;
        v38 = frame.sp + 0xA4;
        v39 = frame.sp + 0x30;
        v40 = frame.sp + 0xC0;
        for (;;) {
            v42 = u64(v16 + 8);
            v43 = u64(v16 + 0x10);
            v44 = u64(v16 + 0x18);
            u64(v18) = u64(v16);
            u64(v18 + 8) = v42;
            u64(v18 + 0x10) = v43;
            u64(v18 + 0x18) = v44;
            v16 += 0x20;
            v18 += 0x20;
            if (v16 == v31) break;
        }
    }
    v52 = u64(v16 + 8);
    v53 = u64(v16 + 0x10);
    u64(v18) = u64(v16);
    u64(v18 + 8) = v52;
    u64(v18 + 0x10) = v53;
    v56 = self * 0x1B8;
    v62 = i32(v56 + 0x48B548);
    v64 = u64(v56 + 0x48B594);
    v65 = u64(v56 + 0x48B59C);
    v66 = u64(v56 + 0x48B5A4);
    u64(frame.sp) = u64(v56 + 0x48B58C);
    u64(frame.sp + 8) = v64;
    u64(frame.sp + 0x10) = v65;
    u64(frame.sp + 0x18) = v66;
    v68 = u64(v56 + 0x48B5B4);
    u64(frame.sp + 0x20) = u64(v56 + 0x48B5AC);
    u64(frame.sp + 0x28) = v68;
    if (v62 != 4 && v62 != 6 && v62 != 5 && v62 != 0x15) {
        v78 = self * 0x1B8;
        r92 = f32(v78 + 0x48B5DC);
        r93 = f32(v78 + 0x48B5E0);
        r96 = f32(v78 + 0x48B5EC);
        r99 = f32(v78 + 0x48B5E8);
        i32(v78 + 0x48B548) = 4;
        f32(frame.sp + 0x24) = f32(v78 + 0x48B5E4) + f32(v78 + 0x48B5D8) * -5.5f;
        f32(frame.sp + 0x28) = r99 + r92 * -5.5f;
        f32(frame.sp + 0x2C) = r96 + r93 * -5.5f;
        v104 = i32(v78 + 0x48B5E0);
        u64(frame.sp + 0x18) = u64(v78 + 0x48B5D8);
        i32(frame.sp + 0x20) = v104;
        i32(frame.sp + 0xC) = 0;
        f32(frame.sp + 0x10) = 1.0f;
        i32(frame.sp + 0x14) = 0;
        r105 = f32(frame.sp + 0x10);
        r106 = f32(frame.sp + 0x20);
        r107 = f32(frame.sp + 0x14);
        r108 = f32(frame.sp + 0x1C);
        r111 = f32(frame.sp + 0x18);
        r112 = f32(frame.sp + 0xC);
        f32(frame.sp) = r105 * r106 - r107 * r108;
        f32(frame.sp + 4) = r107 * r111 - r112 * r106;
        f32(frame.sp + 8) = r112 * r108 - r105 * r111;
        r117 = f32(frame.sp);
        r118 = f32(frame.sp + 4);
        r119 = f32(frame.sp + 8);
        r125 = rsqrt(1.0f, r117 * r117 + r118 * r118 + r119 * r119);
        r126 = r119 * r125;
        r127 = r117 * r125;
        r128 = r118 * r125;
        f32(frame.sp + 8) = r126;
        f32(frame.sp) = r127;
        f32(frame.sp + 4) = r128;
        f32(frame.sp + 0x10) = r106 * r127 - r111 * r126;
        f32(frame.sp + 0xC) = r108 * r126 - r106 * r128;
        f32(frame.sp + 0x14) = r111 * r128 - r108 * r127;
        r135 = f32(frame.sp + 0xC);
        r136 = f32(frame.sp + 0x10);
        r137 = f32(frame.sp + 0x14);
        r143 = rsqrt(1.0f, r135 * r135 + r136 * r136 + r137 * r137);
        f32(frame.sp + 0x14) = r137 * r143;
        f32(frame.sp + 0xC) = r135 * r143;
        f32(frame.sp + 0x10) = r136 * r143;
    }
    v151 = self * 0x1B8;
    v159 = u64(v151 + 0x48B5C8);
    v160 = u64(v151 + 0x48B5D0);
    v161 = u64(v151 + 0x48B5D8);
    u64(frame.sp + 0x30) = u64(v151 + 0x48B5C0);
    u64(frame.sp + 0x38) = v159;
    u64(frame.sp + 0x40) = v160;
    u64(frame.sp + 0x48) = v161;
    v163 = u64(v151 + 0x48B5E8);
    u64(frame.sp + 0x50) = u64(v151 + 0x48B5E0);
    u64(frame.sp + 0x58) = v163;
    i32(frame.sp + 0x3C) = 0;
    f32(v34 + 4) = 1.0f;
    i32(frame.sp + 0x44) = 0;
    r164 = f32(frame.sp + 0x40);
    r165 = f32(frame.sp + 0x4C);
    r168 = f32(frame.sp + 0x44);
    if (r164 - r165 < 0.15f) {
        i32(frame.sp + 0x4C) = 0;
        i32(frame.sp + 0x48) = 0;
        f32(frame.sp + 0x50) = 1.0f;
        r165 = f32(frame.sp + 0x4C);
        r168 = f32(frame.sp + 0x44);
    }
    r170 = f32(frame.sp + 0x50);
    r173 = r164 * r170 - r168 * r165;
    r174 = f32(frame.sp + 0x3C);
    r175 = f32(frame.sp + 0x48);
    r177 = r174 * r165 - r164 * r175;
    r179 = r168 * r175 - r174 * r170;
    r183 = rsqrt(1.0f, r173 * r173 + r179 * r179 + r177 * r177);
    r184 = r177 * r183;
    r185 = r173 * r183;
    r186 = r179 * r183;
    r188 = r184 * r174 - r185 * r168;
    r190 = r185 * r164 - r186 * r174;
    r192 = r186 * r168 - r184 * r164;
    f32(frame.sp + 0x30) = r185;
    r196 = rsqrt(1.0f, r192 * r192 + r188 * r188 + r190 * r190);
    f32(frame.sp + 0x34) = r186;
    f32(frame.sp + 0x38) = r184;
    f32(frame.sp + 0x50) = r190 * r196;
    f32(frame.sp + 0x48) = r192 * r196;
    f32(frame.sp + 0x4C) = r188 * r196;
    call(f_00212778, 0x1D2308, v151 + 0x48B6EC);
    v205 = u64(0x3FF660);
    v206 = u64(0x3FF668);
    u64(frame.sp + 0x60) = u64(0x3FF658);
    u64(frame.sp + 0x68) = v205;
    u64(frame.sp + 0x70) = v206;
    i32(frame.sp + 0x78) = i32(0x3FF670);
    r214 = f32(frame.sp + 0x6C) * 0.017453294f;
    r215 = f32(frame.sp + 0x70) * 0.017453294f;
    r219 = f32(frame.sp + 0x74) * 0.017453294f;
    r225 = sqrt(r214 * r214 + r215 * r215 + r219 * r219);
    f32(frame.sp + 0xA4) = f32(frame.sp + 0x60);
    f32(frame.sp + 0xA8) = f32(frame.sp + 0x64);
    f32(frame.sp + 0xAC) = f32(frame.sp + 0x68);
    f32(frame.sp + 0xB0) = r214;
    f32(frame.sp + 0xB4) = r215;
    f32(frame.sp + 0xB8) = r219;
    if (!(0.0001f < r225)) {
        f32(frame.sp + 0x80) = 1.0f;
        i32(frame.sp + 0x84) = 0;
        i32(frame.sp + 0x88) = 0;
        i32(frame.sp + 0x8C) = 0;
        f32(v36 + 0x10) = 1.0f;
        i32(frame.sp + 0x94) = 0;
        i32(frame.sp + 0x98) = 0;
        i32(frame.sp + 0x9C) = 0;
        f32(v36 + 0x20) = 1.0f;
    } else {
        r228 = 1.0f / r225;
        r230 = r228 * r219;
        r231 = r228 * r215;
        r232 = r228 * r214;
        r235 = call_f(f_0039BD68, 0x1D23CC, r225);
        r240 = call_f(f_0039BB28, 0x1D23D8, r225);
        r241 = 1.0f - r240;
        r244 = r241 * r232;
        r247 = r244 * r230;
        r248 = r241 * r231 * r230;
        r249 = r235 * r232;
        r250 = r235 * r230;
        r253 = r244 * r231;
        r254 = r235 * r231;
        f32(frame.sp + 0x9C) = r248 - r249;
        f32(frame.sp + 0x8C) = r253 - r250;
        f32(frame.sp + 0x98) = r247 + r254;
        f32(frame.sp + 0xA0) = r241 * (r230 * r230) + r240;
        f32(frame.sp + 0x80) = r241 * (r232 * r232) + r240;
        f32(frame.sp + 0x90) = r241 * (r231 * r231) + r240;
        f32(frame.sp + 0x84) = r253 + r250;
        f32(frame.sp + 0x88) = r247 - r254;
        f32(frame.sp + 0x94) = r248 + r249;
    }
    v270 = self * 0x30 + 0x48B478;
    r272 = f32(frame.sp + 0x30);
    if (v270 + 0x24 != v38) {
        f32(v270 + 0x24) = f32(frame.sp + 0xA4) * r272 + f32(v38 + 4) * f32(v39 + 0xC) + f32(v38 + 8) * f32(v39 + 0x18);
        f32(v270 + 0x28) = f32(frame.sp + 0xA4) * f32(v39 + 4) + f32(v38 + 4) * f32(v39 + 0x10) + f32(v38 + 8) * f32(v39 + 0x1C);
        f32(v270 + 0x2C) = f32(frame.sp + 0xA4) * f32(v39 + 8) + f32(v38 + 4) * f32(v39 + 0x14) + f32(v38 + 8) * f32(v39 + 0x20);
    } else {
        r273 = f32(frame.sp + 0xA4);
        r274 = f32(frame.sp + 0xA8);
        r275 = f32(frame.sp + 0xAC);
        r281 = f32(frame.sp + 0x34);
        r282 = f32(frame.sp + 0x4C);
        r283 = f32(frame.sp + 0x40);
        r287 = f32(frame.sp + 0x38);
        r288 = f32(frame.sp + 0x44);
        r289 = f32(frame.sp + 0x50);
        f32(v270 + 0x24) = r273 * r272 + r274 * f32(frame.sp + 0x3C) + r275 * f32(frame.sp + 0x48);
        f32(v270 + 0x28) = r273 * r281 + r274 * r283 + r275 * r282;
        f32(v270 + 0x2C) = r273 * r287 + r274 * r288 + r275 * r289;
    }
    f32(v270 + 0x24) = f32(v270 + 0x24) + f32(frame.sp + 0x54);
    f32(v270 + 0x28) = f32(v270 + 0x28) + f32(frame.sp + 0x58);
    f32(v270 + 0x2C) = f32(v270 + 0x2C) + f32(frame.sp + 0x5C);
    if (v270 != v36) {
        r328 = f32(frame.sp + 0x80);
        if (v270 != v39) {
            f32(v270) = f32(frame.sp + 0x30) * r328 + f32(v39 + 0xC) * f32(v36 + 4) + f32(v39 + 0x18) * f32(v36 + 8);
            f32(v270 + 0xC) = f32(frame.sp + 0x30) * f32(v36 + 0xC) + f32(v39 + 0xC) * f32(v36 + 0x10) + f32(v39 + 0x18) * f32(v36 + 0x14);
            f32(v270 + 0x18) = f32(frame.sp + 0x30) * f32(v36 + 0x18) + f32(v39 + 0xC) * f32(v36 + 0x1C) + f32(v39 + 0x18) * f32(v36 + 0x20);
            f32(v270 + 4) = f32(v39 + 4) * f32(frame.sp + 0x80) + f32(v39 + 0x10) * f32(v36 + 4) + f32(v39 + 0x1C) * f32(v36 + 8);
            f32(v270 + 0x10) = f32(v39 + 4) * f32(v36 + 0xC) + f32(v39 + 0x10) * f32(v36 + 0x10) + f32(v39 + 0x1C) * f32(v36 + 0x14);
            f32(v270 + 0x1C) = f32(v39 + 4) * f32(v36 + 0x18) + f32(v39 + 0x10) * f32(v36 + 0x1C) + f32(v39 + 0x1C) * f32(v36 + 0x20);
            f32(v270 + 8) = f32(v39 + 8) * f32(frame.sp + 0x80) + f32(v39 + 0x14) * f32(v36 + 4) + f32(v39 + 0x20) * f32(v36 + 8);
            f32(v270 + 0x14) = f32(v39 + 8) * f32(v36 + 0xC) + f32(v39 + 0x14) * f32(v36 + 0x10) + f32(v39 + 0x20) * f32(v36 + 0x14);
            f32(v270 + 0x20) = f32(v39 + 8) * f32(v36 + 0x18) + f32(v39 + 0x14) * f32(v36 + 0x1C) + f32(v39 + 0x20) * f32(v36 + 0x20);
            goto L1D27F0;
        }
    }
    r409 = f32(v39 + 0xC);
    r410 = f32(v39 + 0x18);
    r411 = f32(frame.sp + 0x30);
    r412 = f32(frame.sp + 0x80);
    r413 = f32(v36 + 4);
    r414 = f32(v36 + 8);
    r415 = f32(v36 + 0xC);
    r419 = f32(v36 + 0x10);
    r420 = f32(v36 + 0x14);
    r421 = f32(v36 + 0x18);
    r425 = f32(v36 + 0x1C);
    r426 = f32(v36 + 0x20);
    r430 = f32(v39 + 4);
    r431 = f32(v39 + 0x10);
    r432 = f32(v39 + 0x1C);
    r433 = f32(v39 + 0x20);
    r437 = f32(v39 + 8);
    r441 = f32(v39 + 0x14);
    f32(v270 + 0x20) = r437 * r421 + r441 * r425 + r433 * r426;
    f32(v270) = r411 * r412 + r409 * r413 + r410 * r414;
    f32(v270 + 0xC) = r411 * r415 + r409 * r419 + r410 * r420;
    f32(v270 + 0x18) = r411 * r421 + r409 * r425 + r410 * r426;
    f32(v270 + 4) = r430 * r412 + r431 * r413 + r432 * r414;
    f32(v270 + 0x10) = r430 * r415 + r431 * r419 + r432 * r420;
    f32(v270 + 0x1C) = r430 * r421 + r431 * r425 + r432 * r426;
    f32(v270 + 8) = r437 * r412 + r441 * r413 + r433 * r414;
    f32(v270 + 0x14) = r437 * r415 + r441 * r419 + r433 * r420;
L1D27F0:
    u64(frame.sp + 0xC0) = u64(frame.sp);
    u64(frame.sp + 0xC8) = u64(frame.sp + 8);
    u64(frame.sp + 0xD0) = u64(frame.sp + 0x10);
    u64(frame.sp + 0xD8) = u64(frame.sp + 0x18);
    i32(frame.sp + 0xE0) = i32(frame.sp + 0x20);
    r468 = f32(frame.sp + 0xCC);
    f32(frame.sp + 0xCC) = f32(frame.sp + 0xC4);
    v471 = self * 0x30 + 0x48B478;
    r472 = f32(frame.sp + 0xD8);
    v473 = self * 0x30 + 0x48B478;
    f32(frame.sp + 0xD8) = f32(frame.sp + 0xC8);
    r474 = f32(frame.sp + 0xD4);
    f32(frame.sp + 0xC4) = r468;
    f32(frame.sp + 0xC8) = r472;
    f32(frame.sp + 0xD4) = f32(frame.sp + 0xDC);
    f32(frame.sp + 0xDC) = r474;
    if (v473 != v471 && v473 != v40) {
        f32(v473) = f32(frame.sp + 0xC0) * f32(v471) + f32(v40 + 0xC) * f32(v471 + 4) + f32(v40 + 0x18) * f32(v471 + 8);
        f32(v473 + 0xC) = f32(frame.sp + 0xC0) * f32(v471 + 0xC) + f32(v40 + 0xC) * f32(v471 + 0x10) + f32(v40 + 0x18) * f32(v471 + 0x14);
        f32(v473 + 0x18) = f32(frame.sp + 0xC0) * f32(v471 + 0x18) + f32(v40 + 0xC) * f32(v471 + 0x1C) + f32(v40 + 0x18) * f32(v471 + 0x20);
        f32(v473 + 4) = f32(v40 + 4) * f32(v471) + f32(v40 + 0x10) * f32(v471 + 4) + f32(v40 + 0x1C) * f32(v471 + 8);
        f32(v473 + 0x10) = f32(v40 + 4) * f32(v471 + 0xC) + f32(v40 + 0x10) * f32(v471 + 0x10) + f32(v40 + 0x1C) * f32(v471 + 0x14);
        f32(v473 + 0x1C) = f32(v40 + 4) * f32(v471 + 0x18) + f32(v40 + 0x10) * f32(v471 + 0x1C) + f32(v40 + 0x1C) * f32(v471 + 0x20);
        f32(v473 + 8) = f32(v40 + 8) * f32(v471) + f32(v40 + 0x14) * f32(v471 + 4) + f32(v40 + 0x20) * f32(v471 + 8);
        f32(v473 + 0x14) = f32(v40 + 8) * f32(v471 + 0xC) + f32(v40 + 0x14) * f32(v471 + 0x10) + f32(v40 + 0x20) * f32(v471 + 0x14);
        f32(v473 + 0x20) = f32(v40 + 8) * f32(v471 + 0x18) + f32(v40 + 0x14) * f32(v471 + 0x1C) + f32(v40 + 0x20) * f32(v471 + 0x20);
    } else {
        r557 = f32(v40 + 0xC);
        r558 = f32(v40 + 0x18);
        r559 = f32(frame.sp + 0xC0);
        r560 = f32(v471);
        r561 = f32(v471 + 4);
        r562 = f32(v471 + 8);
        r563 = f32(v471 + 0xC);
        r567 = f32(v471 + 0x10);
        r568 = f32(v471 + 0x14);
        r569 = f32(v471 + 0x18);
        r573 = f32(v471 + 0x1C);
        r574 = f32(v471 + 0x20);
        r578 = f32(v40 + 4);
        r579 = f32(v40 + 0x10);
        r580 = f32(v40 + 0x1C);
        r581 = f32(v40 + 0x20);
        r585 = f32(v40 + 8);
        r589 = f32(v40 + 0x14);
        f32(v473) = r559 * r560 + r557 * r561 + r558 * r562;
        f32(v473 + 0xC) = r559 * r563 + r557 * r567 + r558 * r568;
        f32(v473 + 0x18) = r559 * r569 + r557 * r573 + r558 * r574;
        f32(v473 + 4) = r578 * r560 + r579 * r561 + r580 * r562;
        f32(v473 + 0x10) = r578 * r563 + r579 * r567 + r580 * r568;
        f32(v473 + 0x1C) = r578 * r569 + r579 * r573 + r580 * r574;
        f32(v473 + 8) = r585 * r560 + r589 * r561 + r581 * r562;
        f32(v473 + 0x14) = r585 * r563 + r589 * r567 + r581 * r568;
        f32(v473 + 0x20) = r585 * r569 + r589 * r573 + r581 * r574;
    }
    v611 = self * 0x1B8;
    f32(v473 + 0x24) = f32(v471 + 0x24) - f32(frame.sp + 0x24);
    r626 = f32(v471 + 0x28) - f32(frame.sp + 0x28);
    f32(v473 + 0x28) = r626;
    r629 = f32(v471 + 0x2C) - f32(frame.sp + 0x2C);
    f32(v473 + 0x2C) = r629;
    r630 = f32(v473 + 0x24);
    r637 = f32(frame.sp + 0xC);
    r638 = f32(frame.sp + 0x10);
    r639 = f32(frame.sp + 0x14);
    r640 = f32(frame.sp + 0x20);
    r644 = f32(frame.sp + 0x18);
    r645 = f32(frame.sp + 0x1C);
    f32(v473 + 0x24) = r630 * f32(frame.sp) + r626 * f32(frame.sp + 4) + r629 * f32(frame.sp + 8);
    f32(v473 + 0x2C) = r630 * r644 + r626 * r645 + r629 * r640;
    f32(v473 + 0x28) = r630 * r637 + r626 * r638 + r629 * r639;
    return ret(call(f_001C33C8, 0x1D2BAC, v611 + 0x48CBD4, v36, self, 0x20, Num(f32(v611 + 0x48CC04)), Num(f32(frame.sp + 0x78) * 0.017453294f), Num(2.0f)));
}
DECOMP_PORT(001D1E08, 0)
