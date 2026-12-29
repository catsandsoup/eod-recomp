// Race AI: passing, moving out of the way, pedals and steering wheel.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012F3C8(void), f_001389B0(void), f_00138C60(void), f_00138D10(void), f_00138D58(void);
void f_00138E08(void), f_00138E90(void), f_00139260(void), f_001392F0(void), f_0013A080(void), f_0013C2B0(void), f_0013CBC8(void);
void f_0013CC70(void), f_0013CD00(void), f_0013CE60(void), f_0013CEC8(void), f_0013D480(void), f_0013E2C8(void), f_0013E328(void);
void f_0013E7B8(void), f_0013E828(void), f_0013E890(void), f_0013EA08(void), f_0015DD38(void), f_0015E168(void), f_0015F310(void);
void f_0015F5A0(void), f_0015F7A8(void), f_00173CE0(void), f_001740F8(void), f_001741C0(void), f_00176768(void), f_00176798(void);
void f_001767A8(void), f_00179888(void), f_00179A08(void), f_0017B708(void), f_0017B818(void), f_00189F50(void), f_0018AA28(void);
void f_0018AA30(void), f_0018AA50(void), f_0018AA58(void), f_0018AA60(void), f_0018AA68(void), f_0018AA70(void), f_0018AA78(void);
void f_00191A08(void), f_001922A0(void), f_001926E8(void), f_00192AF0(void), f_00192B18(void), f_00192B40(void), f_00192C60(void);
void f_00192DE0(void), f_001931E8(void), f_00193718(void), f_00193C48(void), f_00194078(void), f_001941B8(void), f_001942A8(void);
void f_00194470(void), f_00194600(void), f_00194908(void), f_00194C48(void), f_00194D30(void), f_00194D90(void), f_00194E18(void);
void f_001951F8(void), f_00195458(void), f_00195568(void), f_001957D0(void), f_00195998(void), f_001962D8(void), f_001963F8(void);
void f_00196870(void), f_001969D8(void), f_00196B70(void), f_00196F70(void), f_00197008(void), f_00197838(void), f_001978D8(void);
void f_00197918(void), f_00197988(void), f_00197AC0(void), f_00197CF8(void), f_001980A0(void), f_001982D0(void), f_001982D8(void);
void f_001982E0(void), f_001984B8(void), f_001984C0(void), f_00198860(void), f_001988E8(void), f_001988F0(void), f_00198918(void);
void f_00198930(void), f_00198938(void), f_00198A78(void), f_00198AA8(void), f_00198B00(void), f_001A3028(void), f_001B63E8(void);
void f_001BBED0(void), f_001BBEE8(void), f_001BC010(void), f_001BC070(void), f_001BC2B0(void), f_001BC348(void), f_001D3F98(void);
void f_00257BB8(void), f_00331DF0(void), f_00331E48(void), f_0039BC30(void), f_0039BD40(void), f_0039C750(void), f_003A5ECC(void);
void f_003A5FD0(void), f_003A72D8(void), f_003A79D8(void);
}

using namespace decomp_lang;

static void decomp_001919E8(void) {
    return tail(f_00331DF0, 0x3FA220 /* "idriver: SetCar not overridden" */);
}
DECOMP_PORT(001919E8, 0)

static void decomp_001919F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001919F8, 0)

static void decomp_00191A00(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00191A00, 0)

static void decomp_00191A08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11;
    int32_t v7 = i32(b * 4 + 0xA8200);
    int32_t v8 = 0;
    if (v7 != 0) {
        v11 = v8;
        if (i32(v7 + 0x238) == 0) return ret(v11);
        i8(v7 + 0x2B8) = u8(self + 0x220);
        i32(self + 0x2BC) = c;
        v8 = 1;
    }
    v11 = v8;
    return ret(v11);
}
DECOMP_PORT(00191A08, 0)

static void decomp_00191A58(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r1 = f32(b + 4);
    Num r4 = f32(b);
    int32_t v6 = i32(self + 0x224);
    i32(frame.sp + 4) = 0;
    f32(frame.sp) = r4;
    f32(frame.sp + 8) = r1;
    Num r8 = f32(frame.sp + 4);
    Num r14 = r4 * f32(v6 + 0x34) + r8 * f32(v6 + 0x38) + r1 * f32(v6 + 0x3C);
    Num r23 = f32(v6 + 0x50);
    Num r26 = r4 * f32(v6 + 0x4C) + r8 * r23 + r1 * f32(v6 + 0x54);
    f32(frame.sp + 4) = r4 * f32(v6 + 0x40) + r8 * f32(v6 + 0x44) + r1 * f32(v6 + 0x48);
    f32(b + 4) = r26;
    f32(b) = r14;
    f32(frame.sp) = r14;
    f32(frame.sp + 8) = r26;
    return ret_f(r23, v6 + 0x34);
}
DECOMP_PORT(00191A58, kDiffFloatRet)

static void decomp_00191AE0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v7;
    int32_t v11;
    Num r17;
    int32_t v145;
    Num r19;
    Num r20;
    Num r149;
    Num r150;
    Num r23;
    Num r151;
    Num r25;
    Num r154;
    int32_t v156;
    Num r159;
    Num r160;
    Num r161;
    Num r162;
    Num r35;
    Num r36;
    Num r38;
    Num r173;
    Num r46;
    int32_t v183;
    Num r184;
    int32_t v61;
    int32_t v74;
    int32_t v75;
    Num r77;
    Num r97;
    Num r100;
    Num r103;
    int32_t v125;
    int32_t v126;
    if (e != 0) {
        v7 = i32(e + 0xC);
        if (v7 == 0x50434152) {
            v11 = i32(self + 0x224);
            r17 = f32(e + 0x8C);
            r19 = f32(e + 0x88) - f32(v11 + 0x88);
            r20 = f32(e + 0x90);
            f32(frame.sp) = r19;
            r23 = r17 - f32(v11 + 0x8C);
            f32(frame.sp + 4) = r23;
            r25 = r20 - f32(v11 + 0x90);
            f32(frame.sp + 8) = r25;
            if (0.0f < r19 * f32(v11 + 0x7C) + r23 * f32(v11 + 0x80) + r25 * f32(v11 + 0x84)) {
                r35 = f32(e + 0x10C);
                r36 = f32(e + 0x108);
                r38 = f32(e + 0x104);
                r46 = r38 * f32(e + 0x7C) + r36 * f32(e + 0x80) + r35 * f32(e + 0x84);
                if (4.4444447f < r46) {
                    v61 = i32(0x482700);
                    if (!(0.176f < abs((r38 * f32(e + 0x64) + r36 * f32(e + 0x68) + r35 * f32(e + 0x6C)) / r46))) goto L191C18;
                    f32(self + 0x254) = f32(self + 0x254) + 0.1f;
                }
            }
        }
        v61 = i32(0x482700);
L191C18:
        if (v61 != 0) {
            if (v7 != 0x41434152) {
                v74 = d < 0x3E8;
                if (v7 != 0x50434152) goto L191D28;
            }
            v75 = i32(self + 0x224);
            r77 = f32(e + 0x7C);
            if (!(abs(f32(v75 + 0x7C) * r77 + f32(v75 + 0x80) * f32(e + 0x80) + f32(v75 + 0x84) * f32(e + 0x84)) < 0.5f)) {
                v74 = d < 0x3E8;
                goto L191D28;
            }
            r97 = f32(e + 0x88) - f32(v75 + 0x88);
            f32(frame.sp + 0x10) = r97;
            r100 = f32(e + 0x8C) - f32(v75 + 0x8C);
            f32(frame.sp + 0x14) = r100;
            r103 = f32(e + 0x90) - f32(v75 + 0x90);
            f32(frame.sp + 0x18) = r103;
            if (!(-(r97 * r77 + r100 * f32(e + 0x80) + r103 * f32(e + 0x84)) < r97 * f32(v75 + 0x7C) + r100 * f32(v75 + 0x80) + r103 * f32(v75 + 0x84))) {
                v74 = d < 0x3E8;
                goto L191D28;
            }
            f32(self + 0x254) = f32(self + 0x254) + 0.1f;
        }
    }
    v74 = d < 0x3E8;
L191D28:
    v125 = 0x6D;
    if (v74 != 0) {
        v126 = i32(self + 0x224);
        if (!(f32(b) * f32(v126 + 0x4C) + f32(b + 4) * f32(v126 + 0x50) + f32(b + 8) * f32(v126 + 0x54) < 0.0f)) {
            v125 = 0x6D;
            if (i32(i32(self + 0x218) + 0x7C) == 0) goto L191ED4;
        } else {
            v125 = 0x6D;
            if (i32(i32(self + 0x218) + 0x7C) == 1) goto L191ED4;
        }
        v145 = i32(b + 8);
        u64(frame.sp) = u64(b);
        i32(frame.sp + 8) = v145;
        r149 = f32(frame.sp);
        r150 = f32(frame.sp + 4);
        r151 = f32(frame.sp + 8);
        r154 = r149 * r149 + r150 * r150 + r151 * r151;
        v156 = v126 + 0x4C;
        if (0.01f < r154) {
            r159 = rsqrt(1.0f, r154);
            r160 = r151 * r159;
            r161 = r149 * r159;
            r162 = r150 * r159;
            f32(frame.sp + 8) = r160;
            r151 = r160;
            f32(frame.sp) = r161;
            r149 = r161;
            f32(frame.sp + 4) = r162;
            r150 = r162;
            v156 = v126 + 0x4C;
        }
        if (!(0.5f < abs(r149 * f32(v126 + 0x4C) + r150 * f32(v156 + 4) + r151 * f32(v156 + 8)))) {
            v125 = 0x6D;
        } else {
            r173 = f32(self + 0x1F4);
            if (r173 < 22.222223f) {
                if (d != 0x6D) {
                    v183 = i32(self + 0x1E8);
                } else {
                    v125 = 0x6D;
                    if (!(r173 < 2.2222223f)) goto L191ED4;
                    v183 = i32(self + 0x1E8);
                }
                v125 = 1;
                if (v183 != 1) {
                    r184 = f32(self + 0x234);
                } else {
                    if (d == 0x6D) {
                        i32(self + 0x2C0) = 0;
                        return ret(v125);
                    }
                    r184 = f32(self + 0x234);
                }
                f32(self + 0x234) = r184 + 2.0f;
            }
            v125 = 0x6D;
        }
    }
L191ED4:
    if (d == v125) i32(self + 0x2C0) = 0;
    return ret(v125);
}
DECOMP_PORT(00191AE0, 0)

static void decomp_00191EE8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v18 = call_at(i32(i32(self) + 0x20), 0x191F1C, self);
    int32_t v21 = i32(self);
    i32(d) = v18;
    int32_t v26 = call_at(i32(v21 + 0x20), 0x191F34, self, c);
    i32(e) = v26;
    return ret(v26);
}
DECOMP_PORT(00191EE8, 0)

static void decomp_00191F58(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v130;
    int32_t v131;
    int32_t v6;
    int32_t v72;
    int32_t v80;
    int32_t v81;
    int32_t v84;
    int32_t v86;
    int32_t v26;
    int32_t v93;
    int32_t v38;
    int32_t v103;
    int32_t v104;
    int32_t v111;
    int32_t v53;
    int32_t v56;
    int32_t v59;
    int32_t v60;
    int32_t v63;
    v6 = self;
    i32(frame.sp) = 0;
    if (call(f_003A79D8, 0x191F9C, self, 0x3FA678 /* "all" */, 3) == 0) {
        v6 += 3;
        i32(frame.sp) = 1;
        if (i8(v6) == 0x20) {
            for (;;) {
                ++v6;
                if (i8(v6) != 0x20) break;
            }
        }
    }
    v26 = 0;
    i32(frame.sp + 4) = call(f_001D3F98, 0x191FE8, 0) * 4 + 0xA8200;
    for (;;) {
        v38 = v26 * 0xC;
        if (call(f_003A72D8, 0x19201C, i32(v38 + 0x3CE6A8), v6) != 0) {
            v130 = v26 + 1;
        } else {
            if (i32(frame.sp) == 0) {
                v103 = i32(i32(frame.sp + 4));
                if (v103 != 0) {
                    v104 = i16(v38 + 0x3CE6AE);
                    if (v104 <= 0) {
                        v111 = i32(v38 + 0x3CE6B0);
                    } else {
                        v111 = i32(v104 * 4 + i32(v103 + i16(v38 + 0x3CE6B0)) - 4);
                    }
                    call_at(v111, 0x192180, i32(i32(frame.sp + 4)) + i16(v26 * 0xC + 0x3CE6AC), v111);
                    ++v26;
                    goto L19218C;
                }
                v130 = v26 + 1;
            } else {
                v53 = v26 * 0xC + 0x3CE6A8;
                v56 = 0xA8200;
                v59 = v26 + 1;
                v60 = i32(0xA8200);
                for (;;) {
                    v63 = v26 * 0xC;
                    if (v60 != 0) {
                        v65 = i16(v63 + 0x3CE6AE);
                        if (v65 <= 0) {
                            v72 = i32(v63 + 0x3CE6B0);
                        } else {
                            v72 = i32(v65 * 4 + i32(v60 + i16(v63 + 0x3CE6B0)) - 4);
                        }
                        call_at(v72, 0x1920A8, i32(v56) + i16(v53 + 4), v60);
                    }
                    v80 = i32(v56 + 4);
                    v81 = v56 + 4;
                    if (v80 != 0) {
                        v84 = v26 * 0xC;
                        v86 = i16(v84 + 0x3CE6AE);
                        if (v86 <= 0) {
                            v93 = i32(v84 + 0x3CE6B0);
                        } else {
                            v93 = i32(v86 * 4 + i32(v80 + i16(v84 + 0x3CE6B0)) - 4);
                        }
                        call_at(v93, 0x1920F8, i32(v81) + i16(v53 + 4), v80, v81);
                    }
                    v56 += 8;
                    if ((uint32_t)v56 >= (uint32_t)0xA8400) {
                        v26 = v59;
                        goto L19218C;
                    }
                    v60 = i32(v56);
                }
            }
        }
        v26 = v130;
L19218C:
        v131 = (uint32_t)v26 < (uint32_t)5;
        if (v131 == 0) return ret(v131);
    }
}
DECOMP_PORT(00191F58, 0)

static void decomp_001921C8(void) {
    const int32_t self = arg(0);
    i32(self + 0x10) = 0x2710;
    i32(self + 0x6C) = 0x2710;
    i32(self + 0xC) = 0;
    i32(self + 0x8C) = -1;
    i32(self + 0xB4) = -1;
    i32(self + 0x68) = 0;
    i32(self + 0x88) = 0;
    i32(self + 0x214) = 0x2710;
    i32(self) = 0x3FA928;
    i32(self + 0xB0) = 0;
    i32(self + 0x210) = 0;
    i32(self + 0x220) = -1000;
    i32(self + 8) = 0;
    i32(self + 0x64) = 0;
    i32(self + 0x74) = 0;
    i32(self + 0x9C) = 0;
    i32(self + 0x20C) = 0;
    i32(self + 0x224) = 0;
    return ret(self);
}
DECOMP_PORT(001921C8, 0)

static void decomp_00192240(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10 = self;
    if (call(f_00176798, 0x192254) == 2) {
        v10 = self;
        if (i32(i32(self + 0x218) + 0x50) == 3) return tail(frame, f_001922A0, v10, 1);
    }
    return tail(frame, f_001922A0, v10, 0);
}
DECOMP_PORT(00192240, 0)

static void decomp_001922A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    if (i32(self + 0x238) != 0) return tail(frame, f_00331E48, 0x3FA6A8 /* "AIDriver::Connect(): Car %d: already connected!" */, i32(self + 0x220));
    i32(self + 0x238) = 1;
    f32(self + 0x1C4) = f32(i32(self + 0x224) + 0x484);
    call(f_001982E0, 0x192300, self, 1);
    call(f_001982D8, 0x19230C);
    call(f_001982D0, 0x192318);
    return tail(frame, f_001926E8, self);
}
DECOMP_PORT(001922A0, 0)

static void decomp_00192338(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = i32(self + 0x220);
    i32(self) = 0x3FA928;
    if (v2 != -1000) i32(v2 * 4 + 0xA8200) = 0;
    i32(0x3CE7A4) = i32(0x3CE7A4) - 1;
    return tail(f_00139260, self, b);
}
DECOMP_PORT(00192338, 0)

static void decomp_00192378(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v10 = 0;
    i32(self + 0x190) = 2;
    int32_t v14 = i32(b + 0x1E0);
    i32(self + 0x238) = 0;
    if (v14 != 0x54 && v14 != 0x55) {
        v17 = i32(b + 0x1DC);
    } else {
        v10 = 1;
        v17 = i32(b + 0x1DC);
    }
    i32(self + 0x248) = v10;
    i32(self + 0x224) = b;
    i32(self + 0x220) = v17;
    call(f_001389B0, 0x1923E4, v17, self + 0x25C);
    int32_t v23 = i32(self + 0x224);
    int32_t v27 = i32(v23 + 0x260);
    int32_t v31 = i32(v27);
    i32(i32(self + 0x220) * 4 + 0xA8200) = self;
    int32_t v33 = i32(v31 + 0x18);
    i32(self + 0x228) = v23 + 0x1A00;
    i32(self + 0x21C) = v27;
    i32(self + 0x164) = call_at(v33, 0x192420, v27, v27, v31);
    int32_t v39 = i32(0x3CE7A4);
    i32(0x3CE7A4) = v39 + 1;
    if (v39 == 0) {
        int32_t v44 = call(f_0013D480, 0x192448, -1);
        f32(0x3CE6A0) = f32(v44 + 8);
        int32_t v50 = call(f_0013D480, 0x19245C, -1);
        f32(0x3CE6A4) = f32(v50 + 0xC);
        int32_t v54 = call(f_00176768, 0x192468);
        int32_t v59 = i32(v54 + 0x14);
        int32_t v63 = 0;
        if ((v59 & 0x40000) == 0 && v59 != 0x402112) v63 = v59 == 0x2210C ? 0 : v39 + 1;
        i32(0x4826F4) = v63;
        i32(0x4826F8) = v59 == 0x4214;
        i32(0x4826FC) = (v59 >> 0x12) & 1;
        i32(0x482700) = (v59 >> 0x11) & 1;
        i32(0x482704) = v59 == 0x42119;
        i32(0x482708) = (v59 >> 0x10) & 1;
        if (v59 != 0x9002223) {
            i32(0x3CE76C) = 1;
        } else {
            i32(0x3CE76C) = 0;
        }
        int32_t v100 = i32(v54 + 0x18);
        Num r102 = f32(i32(i32(self + 0x164) + 0x2C) + 0xC);
        f32(0x482710) = 20.0f;
        i32(0x4826F0) = (v59 & 0x50000) != 0;
        i32(0x3CE7A0) = v100;
        f32(0x3CE794) = r102;
        i32(0x3CE79C) = 0;
        f32(0x3CE798) = 1.0f;
        i32(0x3CE778) = 0;
        f32(0x3CE774) = call_f(f_00138D58, 0x19259C, 0x3FA6D8 /* "moveout_timer_f" */, kKeep, 0x480000, 0x3D0000, 0x3D0000, 0x3D0000, 0x3D0000, v100, Num(1.0f));
        f32(0x3CE77C) = call_f(f_00138D58, 0x1925B4, 0x3FA6E8 /* "yellow_moveout_f" */, Num(1.0f));
        f32(0x3CE780) = call_f(f_00138D58, 0x1925CC, 0x3FA700 /* "pushout_factor" */, Num(1.0f));
        f32(0x3CE768) = call_f(f_00138D58, 0x1925E8, 0x3FA710 /* "min_temperance" */, Num(0.5f));
        call(f_00138D58, 0x192600, 0x3FA720 /* "moveout_factor" */, Num(1.0f));
        f32(0x3CE7AC) = 1.0f;
        f32(0x3CE790) = call_f(f_00138D58, 0x19261C, 0x3FA730 /* "pass_hys_min" */, Num(5.0f));
        f32(0x3CE78C) = call_f(f_00138D58, 0x192638, 0x3FA740 /* "pass_hys_max" */, Num(13.0f));
        f32(0x3CE788) = call_f(f_00138D58, 0x192658, 0x3FA750 /* "min_hangout" */, Num(0.993f));
        f32(0x3CE784) = call_f(f_00138D58, 0x192678, 0x3FA760 /* "max_hangout" */, Num(0.999f));
        f32(0x3CE7A8) = call_f(f_00138D58, 0x192698, 0x3FA770 /* "push_lat_sens" */, Num(1.1f));
        i32(0x48270C) = call(f_00138D10, 0x1926B0, 0x3FA780 /* "force_ytc_on" */, 0);
        i32(0x4826EC) = 0;
    }
    return tail(frame, f_001926E8, self);
}
DECOMP_PORT(00192378, 0)

static void decomp_001926E8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    Num r26 = f32(kRaceClock);
    i32(0x3CE770) = call(f_00176798, 0x192750) == 2;
    call(f_003A5FD0, 0x192778, self + 8, 0, 0xC);
    call(f_003A5FD0, 0x192788, self + 0x18, 0, 0x58);
    call(f_003A5FD0, 0x192798, self + 0x70, 0, 0x78);
    call(f_003A5FD0, 0x1927A8, self + 0xE8, 0, 0x30);
    call(f_003A5FD0, 0x1927B8, self + 0x118, 0, 0x48);
    call(f_003A5FD0, 0x1927C8, self + 0x168, 0, 0x24);
    call(f_003A5FD0, 0x1927D8, self + 0x198, 0, 4);
    call(f_003A5FD0, 0x1927E8, self + 0x19C, 0, 0x18);
    call(f_003A5FD0, 0x1927F8, self + 0x1B4, 0, 0xC);
    call(f_003A5FD0, 0x192808, self + 0x28C, 0, 0x2C);
    i32(self + 0x27C) = -1;
    i32(self + 0x26C) = 0;
    i32(self + 0x230) = 1;
    i32(self + 0x274) = 0;
    i32(self + 0x278) = 0;
    i32(self + 0x1E0) = 0;
    i32(self + 0x1E4) = 0;
    i32(self + 0x288) = 0;
    i32(self + 0x264) = 4;
    f32(self + 0x1C8) = -1.0f;
    call(f_003A5FD0, 0x19284C, self + 0x194, 0, 4);
    i32(self + 0x18C) = 0;
    int32_t v105 = i32(kRaceTick);
    f32(self + 0x168) = -1000.0f;
    f32(self + 0x188) = -1000.0f;
    f32(self + 0x17C) = -1000.0f;
    f32(self + 0x174) = -1000.0f;
    f32(self + 0x178) = -1000.0f;
    i32(self + 0x268) = v105;
    Num r106 = f32(0x3F0FF4);
    i32(self + 0x170) = 0;
    f32(self + 0x180) = r106;
    i32(self + 0x16C) = 0;
    f32(self + 0x184) = f32(0x3F0FF4);
    if ((call(f_001767A8, 0x19288C) & 0x800) == 0) {
        i32(self + 0x23C) = 0;
    } else {
        i32(self + 0x23C) = i32(i32(self + 0x224) + 0x1E0) != 0x50;
    }
    call(f_003A5FD0, 0x1928BC, self + 0x1F0, 0, 0x2C);
    int32_t v122 = i32(self + 0x21C);
    int32_t v126 = call_at(i32(i32(v122) + 0x10), 0x1928D0, v122);
    int32_t v137 = i32(0x482700);
    i32(self + 0x218) = v126;
    f32(self + 0x14) = 4.4444447f;
    f32(self + 0x270) = 6.0f;
    i32(self + 0x1D8) = 0;
    i32(self + 0x140) = 0;
    i32(self + 0x144) = 0;
    f32(self + 0x148) = 1.0f;
    i32(self + 0x14C) = 0;
    i32(self + 0x13C) = 0;
    if (v137 != 0) f32(self + 0x270) = 14.0f;
    int32_t v141 = i32(i32(self + 0x224) + 0x2B0);
    if (v141 != 0) {
        Num r149 = call_f_at(i32(i32(v141) + 0x28), 0x19294C, v141, 0x3FA7B0 /* "speed_factor" */, Num(1.0f));
        call(f_0015F5A0, 0x192958, i32(self + 0x220), r149);
    }
    int32_t v156 = call(f_0015F7A8, 0x192960, i32(self + 0x220));
    i32(self + 0x250) = 0;
    i32(self + 0x1D0) = 0;
    i32(self + 0x254) = 0;
    i32(self + 0x234) = 0;
    i32(self + 0x22C) = v156;
    f32(self + 0x1D4) = 0.5f;
    call(f_00198860, 0x192988, self + 0x2B8);
    i32(self + 0xE4) = 0;
    f32(self + 0x1B0) = -1000.0f;
    Num r167 = f32(self + 0xE4);
    f32(self + 0x1A8) = -1000.0f;
    f32(self + 0x1A0) = r167;
    f32(self + 0x1A4) = r167;
    f32(self + 0x19C) = r167;
    i32(self + 0xDC) = 0;
    i32(self + 0xEC) = 0;
    i32(self + 0xF0) = 0;
    i32(self + 0x1C0) = 0;
    f32(self + 0x1B8) = r167;
    f32(self + 0x1BC) = r167;
    f32(self + 0x1B4) = r167;
    i32(self + 0x138) = -1;
    f32(self + 0x11C) = r167;
    i32(self + 0x114) = -1;
    i32(self + 0x110) = -1;
    i32(self + 0x118) = 0;
    call(f_00198AA8, 0x1929E0, self + 0x70, Num(-1000.0f));
    call(f_00198AA8, 0x1929F0, self + 0x98, Num(1000.0f));
    i32(self + 0x98) = 0;
    i32(self + 0x70) = 0;
    f32(self + 0xD0) = r167;
    i32(self + 0xFC) = 0;
    f32(self + 0xC0) = r167;
    f32(self + 0xCC) = r167;
    f32(self + 0xC4) = r167;
    i32(self + 0xF8) = 0;
    i32(i32(self + 0x164) + 8) = 0;
    call(f_00197CF8, 0x192A20, self);
    Num r182 = f32(0x3F0FF4);
    int32_t v186 = i32(self + 0x280);
    i32(self + 0x24C) = 1;
    i32(self + 0x1E8) = 6;
    f32(self + 0x1EC) = r182;
    i32(self + 0x1DC) = 0;
    i32(self + 0x244) = 0;
    i32(self + 0x240) = 0;
    i32(i32(self + 0x160) + 8) = 0;
    uint64_t v189 = u64(v186 + 0x10);
    uint64_t v190 = u64(v186 + 0x18);
    uint64_t v191 = u64(v186 + 0x20);
    u64(self + 0x298) = u64(v186 + 8);
    u64(self + 0x2A0) = v189;
    u64(self + 0x2A8) = v190;
    u64(self + 0x2B0) = v191;
    f32(self + 0x294) = r26;
    i32(self + 0x290) = self + 0x298;
    i32(self + 0x28C) = self + 0x298;
    call(f_001984B8, 0x192AA4);
    int32_t v197 = i32(self + 0x220) * 4;
    i32(self + 4) = v197;
    return ret(v197);
}
DECOMP_PORT(001926E8, 0)

static void decomp_00192AF0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r7 = max(0.0f, min(x0, 1.0f));
    f32(self + 0x1B8) = r7;
    return tail(f_00198918, self, r7);
}
DECOMP_PORT(00192AF0, kDiffNoResult)

static void decomp_00192B18(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r7 = max(0.0f, min(x0, 1.0f));
    f32(self + 0x1BC) = r7;
    return tail(f_00198938, self, r7);
}
DECOMP_PORT(00192B18, kDiffNoResult)

static void decomp_00192B40(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v9;
    Num r10;
    int32_t v17;
    int32_t v24;
    int32_t v26;
    int32_t v30;
    i32(self + 0x240) = 0;
    v9 = i32(i32(self + 0x218) + 0x8C);
    i32(self + 0x240) = v9;
    if (v9 == 0) {
        f32(self + 0x180) = f32(0x3F0FF4);
    } else {
        r10 = f32(self + 0x180);
        if (call(f_0039BD40, 0x192B7C, r10) != 0) {
            v9 = i32(self + 0x240);
        } else {
            v17 = call(f_0039BC30, 0x192B8C, r10);
            v9 = i32(self + 0x240);
            if (v17 != 0) goto L192BB0;
        }
        f32(self + 0x180) = f32(self + 0x1F0);
    }
L192BB0:
    v24 = 0x3D0000;
    if (v9 != 0) {
        v26 = i32(v24 - 0x1894);
        if (v26 == 1) {
            i32(self + 0x1DC) = 1;
            if ((i32(self + 0x288) & 0x200) == 0) {
                call(f_001980A0, 0x192C1C, self, kKeep, 0);
                v30 = i32(self + 0x21C);
                goto L192C38;
            }
        } else {
            if (v26 >= 2) {
                if (v26 != 2) {
                    v30 = i32(self + 0x21C);
                    goto L192C38;
                }
                call(f_00189F50, 0x192BF0, i32(self + 0x224));
                v30 = i32(self + 0x21C);
                goto L192C38;
            }
            if (v26 != 0) {
                v30 = i32(self + 0x21C);
                goto L192C38;
            }
            i32(self + 0x23C) = 1;
            f32(self + 0x1C8) = -1.0f;
        }
        v30 = i32(self + 0x21C);
L192C38:
        v24 = call_at(i32(i32(v30) + 0x34), 0x192C48, v30, -1);
    }
    return ret(v24);
}
DECOMP_PORT(00192B40, kDiffNoResult)

static void decomp_00192C60(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0015E168, 0x192C80, i32(self + 0x280) + 4, Num(f32(self + 0x204)));
    int32_t v12 = i32(self + 0x290);
    Num r13 = f32(self + 0x1F0);
    if (v9 != v12) {
        i32(self + 0x28C) = v12;
        v12 = v9;
        i32(self + 0x290) = v9;
        f32(self + 0x294) = r13;
    }
    Num r16 = r13 - f32(self + 0x294);
    int32_t v17 = i32(self + 0x28C);
    Num r19 = f32(v17 + 8);
    f32(self + 0x2A0) = r19 + (f32(v12 + 8) - r19) * max(0.0f, min(r16 / f32(v12), 1.0f));
    Num r31 = f32(v17 + 4);
    f32(self + 0x29C) = r31 + (f32(v12 + 4) - r31) * max(0.0f, min(r16 / f32(v12), 1.0f));
    Num r40 = f32(v17 + 0x14);
    f32(self + 0x2AC) = r40 + (f32(v12 + 0x14) - r40) * max(0.0f, min(r16 / f32(v12), 1.0f));
    Num r49 = f32(v17 + 0xC);
    f32(self + 0x2A4) = r49 + (f32(v12 + 0xC) - r49) * max(0.0f, min(r16 / f32(v12), 1.0f));
    Num r58 = f32(v17 + 0x10);
    f32(self + 0x2A8) = r58 + (f32(v12 + 0x10) - r58) * max(0.0f, min(r16 / f32(v12), 1.0f));
    Num r67 = f32(v17 + 0x18);
    f32(self + 0x2B0) = r67 + (f32(v12 + 0x18) - r67) * max(0.0f, min(r16 / f32(v12), 1.0f));
    Num r76 = f32(v17 + 0x1C);
    f32(self + 0x2B4) = r76 + (f32(v12 + 0x1C) - r76) * max(0.0f, min(r16 / f32(v12), 1.0f));
    return ret(v17);
}
DECOMP_PORT(00192C60, 0)

static void decomp_00192DE0(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v128;
    int32_t v129;
    int32_t v130;
    Num r131;
    Num r132;
    int32_t v133;
    Num r135;
    Num r139;
    Num r141;
    Num r142;
    Num r15;
    Num r143;
    Num r149;
    Num r150;
    Num r23;
    Num r28;
    Num r30;
    Num r36;
    int32_t v38;
    Num r48;
    Num r51;
    int32_t v53;
    Num r54;
    int32_t v56;
    int32_t v58;
    int32_t v59;
    Num r60;
    Num r61;
    Num r62;
    int32_t v63;
    int32_t v65;
    Num r66;
    Num r71;
    Num r73;
    int32_t v90;
    Num r96;
    Num r97;
    int32_t v105;
    int32_t v107;
    int32_t v109;
    int32_t v110;
    Num r111;
    Num r112;
    Num r113;
    int32_t v114;
    Num r116;
    Num r123;
    int32_t v127;
    r15 = f32(0x3CE6A0);
    r23 = f32(self + 0x1A4);
    r28 = f32(self + 0x29C);
    r30 = f32(0x3CE77C);
    r36 = f32(0x3CE7AC);
    v38 = i32(self + 0x1E8);
    r48 = max(f32(0x3CE768), min(1.0f - x0 / f32(self + 0x284), 1.0f));
    f32(self + 0x19C) = r23 + (f32(self + 0x1A0) - r23) * max(0.0f, min((f32(self + 0x1F0) - f32(self + 0x1A8)) / f32(self + 0x1AC), 1.0f));
    if (v38 != 0 && v38 != 3) {
        r51 = r48 * (r15 * (r30 * 1.5f));
    } else {
        r51 = r48 * ((r15 + r15) * r28 * r36);
    }
    v53 = i32(self + 8);
    r54 = 0.0f;
    if (v53 == 0) {
        r62 = f32(self + 0x19C);
    } else {
        v56 = i32(self + 0x10);
        if (v56 == 0) {
            v59 = v53 + 0x2C;
            r60 = f32(self + 0xC);
        } else {
            v58 = i32(v53 + 0x38);
            v59 = v53 + 0x2C;
            if (v58 == 0) {
                r60 = f32(self + 0xC);
            } else {
                r60 = f32(self + 0xC);
                r61 = f32(self + 0x1F8);
                r62 = f32(self + 0x19C);
                v63 = i32(v58);
                for (;;) {
                    if (v63 != 0) {
                        v58 = i32(v58 + 4);
                    } else {
                        if (i32(v58 + 8) == v56) {
                            v65 = i32(v58 + 0xC);
                            goto L192F3C;
                        }
                        v58 = i32(v58 + 4);
                    }
                    if (v58 == 0) {
                        v65 = i32(v53 + 0x14);
                        goto L192F3C;
                    }
                    v63 = i32(v58);
                }
            }
        }
        r61 = f32(self + 0x1F8);
        r62 = f32(self + 0x19C);
        v65 = i32(v53 + 0x14);
L192F3C:
        r66 = f32(v59);
        r71 = -1.0f;
        r73 = r66 + (f32(v65 + 0x2C) - r66) * r60;
        if (0.0f < r73) r71 = 1.0f;
        r54 = -r71 * max(0.0f, abs(r73) + r51 * 0.5f - r61);
    }
    v90 = call(f_003A5FD0, 0x192FC4, frame.sp, 0, 8);
    r96 = 0.0f + (r62 * r51 + r54) + f32(self + 0x140) * f32(self + 0x2A0);
    if (b != 0) {
        r97 = f32(self + 0x1FC);
        if (!(abs(r97) < f32(self + 0x208) + 2.0f)) {
            r96 = 0.0f;
        } else {
            v105 = i32(self + 8);
            if (v105 == 0) {
                v127 = i32(self + 0x214);
                v128 = i32(self + 0x20C);
                if (v127 != 0) {
                    v129 = i32(v128 + 0x38);
                    v130 = v128 + 0x2C;
                    if (v129 != 0) {
                        r131 = f32(self + 0x1F8);
                        r132 = f32(self + 0x210);
                        v133 = i32(v129);
                        for (;;) {
                            if (v133 != 0) {
                                v129 = i32(v129 + 4);
                            } else {
                                if (i32(v129 + 8) == v127) {
                                    v90 = i32(v129 + 0xC);
                                    goto L193118;
                                }
                                v129 = i32(v129 + 4);
                            }
                            if (v129 == 0) {
                                v90 = i32(v128 + 0x14);
                                goto L193118;
                            }
                            v133 = i32(v129);
                        }
                    }
                }
                r131 = f32(self + 0x1F8);
                v130 = v128 + 0x2C;
                r132 = f32(self + 0x210);
                v90 = i32(v128 + 0x14);
L193118:
                r135 = f32(v130);
                r139 = r135 + (f32(v90 + 0x2C) - r135) * r132;
                r141 = -r131;
                if (!(r97 < r139)) {
                    r149 = r131 - r97;
                    r150 = r141 - r139;
                    f32(frame.sp + 4) = r149;
                    f32(frame.sp) = r150;
                    if (r149 <= r150) f32(frame.sp) = r149 - 0.01f;
                } else {
                    r142 = r131 - r139;
                    r143 = r141 - r97;
                    f32(frame.sp + 4) = r142;
                    f32(frame.sp) = r143;
                    if (r142 <= r143) f32(frame.sp + 4) = r143 + 0.01f;
                }
            } else {
                v107 = i32(self + 0x10);
                if (v107 == 0) {
                    v110 = v105 + 0x2C;
                    r111 = f32(self + 0xC);
                } else {
                    v109 = i32(v105 + 0x38);
                    v110 = v105 + 0x2C;
                    if (v109 == 0) {
                        r111 = f32(self + 0xC);
                    } else {
                        r111 = f32(self + 0xC);
                        r112 = f32(self + 0x2AC);
                        r113 = f32(self + 0x1F8);
                        v114 = i32(v109);
                        for (;;) {
                            if (v114 != 0) {
                                v109 = i32(v109 + 4);
                            } else {
                                if (i32(v109 + 8) == v107) {
                                    v90 = i32(v109 + 0xC);
                                    goto L19307C;
                                }
                                v109 = i32(v109 + 4);
                            }
                            if (v109 == 0) {
                                v90 = i32(v105 + 0x14);
                                goto L19307C;
                            }
                            v114 = i32(v109);
                        }
                    }
                }
                r112 = f32(self + 0x2AC);
                r113 = f32(self + 0x1F8);
                v90 = i32(v105 + 0x14);
L19307C:
                r116 = f32(v110);
                r123 = r116 + (f32(v90 + 0x2C) - r116) * r111;
                f32(frame.sp) = -r113 - r123;
                f32(frame.sp + 4) = r113 - r123 - max(0.0f, r112);
            }
            r96 = max(f32(frame.sp), min(r96, f32(frame.sp + 4)));
        }
    }
    return ret_f(r96, v90);
}
DECOMP_PORT(00192DE0, kDiffFloatRet | kDiffNoResult)

static void decomp_001931E8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v28;
    Num r87;
    int32_t v91;
    int32_t v93;
    int32_t driver;
    if (call(f_001741C0, 0x193220) == 0) {
        uint64_t v52 = u64(self + 0x48);
        u64(b) = u64(self + 0x40);
        u64(b + 8) = v52;
        int32_t v53 = i32(self + 0x218);
        Num r57 = f32(v53 + 0x98);
        f32(b) = f32(b) + f32(self + 0x50) * r57;
        f32(b + 4) = f32(b + 4) + f32(self + 0x54) * r57;
        Num r66 = call_f(f_00138C60, 0x193330);
        if ((call(f_001767A8, 0x193338) & 0x400) == 0) {
            r87 = r66;
        } else {
            Num r74 = f32(kRaceClock);
            r87 = r66 * max(0.0f, min((r74 - call_f(f_001BC070, 0x19334C)) / 7.0f, 1.0f));
        }
        if (i32(v53 + 0x94) != 0) {
            Num r132 = call_f(f_0013EA08, 0x193400);
            int32_t v133 = i32(v53 + 0x94);
            int32_t v134 = i32(self + 0x224);
            Num r142 = f32(v133 + 0x88) - f32(v134 + 0x88);
            f32(frame.sp) = r142;
            Num r147 = r132 + 5.334f + 0.61f;
            Num r150 = f32(v133 + 0x8C) - f32(v134 + 0x8C);
            f32(frame.sp + 4) = r150;
            Num r153 = f32(v133 + 0x90) - f32(v134 + 0x90);
            Num r157 = sqrt(r142 * r142 + r150 * r150 + r153 * r153);
            f32(frame.sp + 8) = r153;
            if (!(r147 < r157)) {
                v91 = b + 8;
                v93 = self + 0x288;
                Num r188 = max(r87 - 4.4444447f, 0.0f);
                f32(b + 8) = r188 + (r87 - r188) * max(0.0f, min((r157 - 5.9440002f) / (r147 - 5.9440002f), 1.0f));
            } else {
                v91 = b + 8;
                v93 = self + 0x288;
                f32(b + 8) = r87 + (r87 + 4.4444447f - r87) * max(0.0f, min((r157 - r147) / (r147 + r147 - r147), 1.0f));
            }
        } else {
            f32(b + 8) = r87;
            v91 = b + 8;
            if (i32(0x482708) != 0) {
                v93 = self + 0x288;
            } else {
                int32_t v92 = 0;
                v93 = self + 0x288;
                for (;;) {
                    if (v92 >= call(f_001BC348, 0x1933E4)) break;
                    driver = call(f_001BBEE8, 0x1933B0, v92);
                    if (v92 == i32(self + 0x220)) {
                        ++v92;
                    } else {
                        int32_t v108 = call_at(i32(i32(driver) + 0x10), 0x1933D0, driver);
                        ++v92;
                        if (i32(v108 + 0x94) == 0) {
                            int32_t v114 = i32(self + 0x224);
                            int32_t v118 = call_at(i32(i32(driver) + 0x1C), 0x193548, driver);
                            Num r127 = call_f(f_00197838, 0x19355C, v114 + 0x7C, v118 + 0x88, i32(self + 0x224) + 0x88);
                            f32(b + 8) = f32(b + 8) + r127;
                            break;
                        }
                    }
                }
            }
        }
        Num r207 = call_f(f_0039C750, 0x1935A4, Num(f32(self + 0x1F0) + to_float(i32(self + 0x220)) * 1.72f), Num(5.0f));
        if (2.5f < r207) r207 = 5.0f - r207;
        Num r211 = r207 / 2.5f;
        Num r215 = -1.0f;
        if (!(r211 < -1.0f)) {
            r215 = 1.0f;
            if (!(1.0f < r211)) {
                Num r221 = r211 * r211;
                if (!(0.0f < r211)) {
                    r215 = r221 * (r211 * -2.0f) - r211 * (r211 * 3.0f);
                } else {
                    r215 = r221 * (r211 * -2.0f) + r211 * (r211 * 3.0f);
                }
            }
        }
        int32_t v251 = i32(i32(self + 0x224) + 0x1BA8);
        f32(b + 0xC) = 0.7f;
        f32(b + 8) = f32(b + 8) + (-0.8888889f + r215 * 1.7777778f);
        if (v251 == 0) {
            int32_t v253 = i32(self + 0x288);
            i32(b + 8) = 0;
            i32(self + 0x288) = v253 | 0x10;
        }
        int32_t v255 = i32(self + 0x21C);
        call_at(i32(i32(v255) + 0x30), 0x1936DC, v255, b, v91, v93);
        v28 = i32(self + 0x288) | 0x26;
        i32(self + 0x288) = v28;
    } else {
        uint64_t v21 = u64(self + 0x48);
        u64(b) = u64(self + 0x40);
        u64(b + 8) = v21;
        int32_t v24 = call(f_00173CE0, 0x193254, i32(self + 0x220), b + 8);
        v28 = 1;
        if (v24 == 0) {
            Num r42 = f32(i32(self + 0x218) + 0x98);
            Num r43 = f32(b);
            Num r45 = f32(b + 4);
            v28 = i32(self + 0x288) | 0x10;
            i32(self + 0x288) = v28;
            f32(b) = r43 + f32(self + 0x50) * r42;
            f32(b + 4) = r45 + f32(self + 0x54) * r42;
        } else if (v24 == v28) {
            v28 = i32(self + 0x160);
            if (i32(i32(v28 + 0x2C) + 0x24) != 0) v28 = call(f_00193718, 0x1932D0, self, b, x0);
        }
    }
    return ret(v28);
}
DECOMP_PORT(001931E8, kDiffNoResult)

static void decomp_00193718(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v131;
    Num r263;
    int32_t v136;
    int32_t v269;
    Num r142;
    Num r143;
    int32_t v151;
    Num r152;
    int32_t v25;
    Num r26;
    Num r153;
    int32_t v28;
    Num r29;
    Num r30;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    Num r40;
    Num r41;
    int32_t v42;
    int32_t v43;
    int32_t v44;
    Num r45;
    int32_t v46;
    int32_t v47;
    Num r161;
    Num r49;
    Num r176;
    int32_t v51;
    int32_t v52;
    int32_t v54;
    Num r55;
    int32_t v198;
    int32_t v199;
    Num r72;
    Num r167;
    int32_t v203;
    int32_t v168;
    Num r80;
    Num r209;
    int32_t v215;
    int32_t v226;
    Num r100;
    int32_t v102;
    Num r103;
    Num r104;
    int32_t v231;
    int32_t v239;
    int32_t car;
    Num r125;
    i32(frame.sp + 4) = 0;
    v25 = i32(self + 0x280);
    r26 = f32(self + 0x1F4);
    v28 = i32(self + 0x164);
    r29 = f32(v25 + 0x34);
    r30 = f32(v25 + 0x38);
    i32(frame.sp + 8) = 0x2710;
    i32(frame.sp) = 0;
    call(f_0013A080, 0x19379C, v28, 0, 0, 0, frame.sp, Num(r29 * r26 + r30));
    v36 = i32(frame.sp + 8);
    v37 = i32(frame.sp);
    if (v36 != 0) {
        v38 = i32(v37 + 0x38);
        v39 = v37 + 0x24;
        if (v38 != 0) {
            r40 = f32(v25 + 0x28);
            r41 = f32(v25 + 0x2C);
            v42 = b + 8;
            v43 = i32(self + 0x280);
            v44 = self + 8;
            r45 = f32(frame.sp + 4);
            v46 = self + 0x50;
            v47 = i32(self + 0x164);
            r49 = f32(self + 0x2B0);
            v51 = self + 0x288;
            v52 = i32(v38);
            for (;;) {
                if (v52 != 0) {
                    v38 = i32(v38 + 4);
                } else {
                    if (i32(v38 + 8) == v36) {
                        v54 = i32(v38 + 0xC);
                        goto L193848;
                    }
                    v38 = i32(v38 + 4);
                }
                if (v38 == 0) {
                    v54 = i32(v37 + 0x14);
                    goto L193848;
                }
                v52 = i32(v38);
            }
        }
    }
    r40 = f32(v25 + 0x28);
    v39 = v37 + 0x24;
    r41 = f32(v25 + 0x2C);
    v42 = b + 8;
    v43 = i32(self + 0x280);
    v44 = self + 8;
    r45 = f32(frame.sp + 4);
    v46 = self + 0x50;
    v47 = i32(self + 0x164);
    r49 = f32(self + 0x2B0);
    v51 = self + 0x288;
    v54 = i32(v37 + 0x14);
L193848:
    r55 = f32(v39);
    r72 = r49 * (r40 + (r41 - r40) * max(0.0f, min(1.0f - (r55 + (f32(v54 + 0x24) - r55) * r45) / f32(i32(v47 + 0x2C) + 0x18), 1.0f)));
    f32(b + 0xC) = r72;
    r80 = max(r72 * f32(self + 0x1F4), f32(v43 + 0x30));
    call(f_0013A080, 0x1938BC, i32(self + 0x160), b, 0, v42, v44, r80);
    call(f_0013A080, 0x1938E4, i32(self + 0x160), 0, 0, v42, 0, Num(r80 * 0.65f));
    r100 = call_f(f_0015F310, 0x1938EC, i32(self + 0x220));
    v102 = i32(self + 0x240);
    r103 = f32(b + 8) * r100;
    f32(b + 8) = r103;
    if (v102 != 0) {
        r104 = f32(self + 0x180);
        f32(b + 8) = r103 * (max(0.0f, min((f32(self + 0x1F0) - r104) / (r104 + 10.0f - r104), 1.0f)) * -0.19999999f + 1.0f);
    }
    r125 = call_f(f_00192DE0, 0x193958, self, 1, x0);
    v131 = i32(self + 8);
    f32(b) = f32(b) + f32(self + 0x50) * r125;
    f32(b + 4) = f32(b + 4) + f32(v46 + 4) * r125;
    v136 = call(f_0013E2C8, 0x19398C, v131);
    r142 = -0.01f;
    r143 = f32(self + 0x1D4);
    if (v136 == 1) r142 = 0.01f;
    v151 = i32(self + 0x160);
    r152 = max(0.0f, min(r143 + r142, 1.0f));
    f32(self + 0x1D4) = r152;
    r153 = r152;
    r161 = r125 - (f32(v151 + 0x10) * f32(v151 + 0x14) + -f32(v151 + 0xC) * f32(v151 + 0x18));
    if (0.0f < r161) r153 = 1.0f - r153;
    r167 = r161 * min(r153, f32(self + 0x1D0));
    v168 = i32(self + 0x1E8);
    f32(b) = f32(b) + f32(self + 0x50) * r167;
    f32(b + 4) = f32(b + 4) + f32(v46 + 4) * r167;
    if (v168 == 3) {
        r176 = f32(self + 0x170);
        f32(b + 8) = f32(b + 8) * (max(0.0f, min((f32(self + 0x1F0) - r176) / (r176 + 12.0f - r176), 1.0f)) * -0.3f + 1.0f);
    }
    if (i32(0x4826FC) != 0) {
        v198 = i32(0x3C4190);
        if (i32(0x482704) != 0) goto L193B14;
        v199 = call(f_001BC2B0, 0x193AB0);
        v203 = i32(i32(self + 0x218));
        if (v199 - v203 <= 0) {
            v198 = i32(0x3C4190);
            goto L193B14;
        }
        if (v203 > 0) {
            r209 = abs(f32(self + 0x1F4));
            v215 = call(f_0013E7B8, 0x193AF4, Num(f32(0x3CE794) - f32(self + 0x204)), r209, r209, Num(9.81f));
            v198 = i32(0x3C4190);
            if (v215 == 0) goto L193B14;
            f32(b + 8) = 4.4444447f;
        }
    }
    v198 = i32(0x3C4190);
L193B14:
    if ((v198 & 1) != 0) {
        if ((v198 & 0x20) != 0) {
            v226 = i32(self + 0x27C);
            if (v226 != -1) {
                v231 = call(f_0013CEC8, 0x193B48, i32(0x3CD170), i32(self + 0x220));
                v239 = i32(v231 + v226 * 4 + 0x20);
                if (!(f32(v239 + 0x18) < 2500.0f)) {
                    v269 = i32(self + 0x21C);
                    return ret(call_at(i32(i32(v269) + 0x2C), 0x193C10, v269, b, v42, v51));
                }
                car = call(f_00179A08, 0x193B7C, i32(self + 0x27C));
                call(f_0013CD00, 0x193B90, v239, i32(self + 0x220), frame.sp);
                if (!(0.0f < f32(frame.sp + 4))) {
                    r263 = max(4.4444447f, f32(car + 0x1B5C) - 4.4444447f);
                } else {
                    f32(b) = f32(car + 0x88);
                    f32(b + 4) = f32(car + 0x90);
                    r263 = f32(car + 0x1B5C) + 22.222223f;
                }
                f32(b + 8) = r263;
            }
        }
    }
    v269 = i32(self + 0x21C);
    return ret(call_at(i32(i32(v269) + 0x2C), 0x193C10, v269, b, v42, v51));
}
DECOMP_PORT(00193718, kDiffNoResult)

static void decomp_00193C48(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v11;
    int32_t v12;
    int32_t v13;
    Num r14;
    int32_t v15;
    int32_t v16;
    int32_t v18;
    Num r19;
    Num r24;
    Num r36;
    Num r37;
    Num r40;
    Num r42;
    Num r43;
    Num r45;
    uint64_t v47;
    Num r51;
    uint64_t v56;
    Num r64;
    Num r69;
    Num r71;
    Num r73;
    Num r74;
    Num r75;
    Num r77;
    Num r78;
    Num r80;
    Num r81;
    Num r85;
    Num r86;
    Num r91;
    Num r92;
    Num r94;
    Num r106;
    Num r107;
    Num r109;
    Num r110;
    uint64_t v115;
    Num r121;
    Num r122;
    Num r129;
    Num r130;
    Num r131;
    Num r132;
    Num r133;
    Num r134;
    Num r146;
    Num r158;
    int32_t v169;
    i32(self + 0x288) = 0;
    v10 = i32(self + 0x214);
    v11 = i32(self + 0x20C);
    if (v10 != 0) {
        v12 = i32(v11 + 0x38);
        v13 = v11 + 0x24;
        if (v12 != 0) {
            r14 = f32(self + 0x210);
            v15 = i32(self + 0x1E8);
            v16 = i32(v12);
            for (;;) {
                if (v16 != 0) {
                    v12 = i32(v12 + 4);
                } else {
                    if (i32(v12 + 8) == v10) {
                        v18 = i32(v12 + 0xC);
                        goto L193CC8;
                    }
                    v12 = i32(v12 + 4);
                }
                if (v12 == 0) {
                    v18 = i32(v11 + 0x14);
                    goto L193CC8;
                }
                v16 = i32(v12);
            }
        }
    }
    r14 = f32(self + 0x210);
    v13 = v11 + 0x24;
    v15 = i32(self + 0x1E8);
    v18 = i32(v11 + 0x14);
L193CC8:
    r19 = f32(v13);
    r24 = r19 + (f32(v18 + 0x24) - r19) * r14;
    if (v15 != 1 && u8(i32(self + 0x64) + 0x34) != 3) {
        call(f_00193718, 0x193D14, self, b, r24);
        r36 = f32(self + 0x1F0);
        if (i32(0x4826F8) == 0) {
            r37 = f32(self + 0x174);
            r40 = r36 - r37;
            r42 = r36;
            if (r40 < 12.0f) {
                r43 = f32(self + 0x274);
                r45 = f32(self + 0x1FC);
                v47 = u64(b + 8);
                u64(frame.sp) = u64(b);
                u64(frame.sp + 8) = v47;
                r51 = f32(frame.sp + 8);
                v56 = u64(self + 0x48);
                u64(frame.sp) = u64(self + 0x40);
                u64(frame.sp + 8) = v56;
                if ((bits_of(r43) & (int32_t)0x80000000u) != (bits_of(r45) & (int32_t)0x80000000u) && r40 < 0.5f) {
                    r64 = -1.0f;
                    if (!(0.0f < r45)) {
                        f32(self + 0x274) = r64;
                    } else {
                        r64 = 1.0f;
                        f32(self + 0x274) = 1.0f;
                    }
                    r43 = r64;
                }
                r69 = f32(0x3CE6A0);
                r71 = f32(self + 0x208);
                r73 = f32(self + 0x278);
                r74 = f32(self + 0x50);
                r75 = f32(self + 0x54);
                r77 = f32(self + 0x40);
                r78 = f32(self + 0x44);
                f32(frame.sp + 8) = r51;
                r80 = f32(b + 4);
                r81 = f32(b);
                r85 = r73 + r43 * (r71 - r69 * 0.5f);
                r86 = (r42 - r37) * 0.083333336f;
                f32(frame.sp + 4) = r78 + r75 * r85;
                f32(frame.sp) = r77 + r74 * r85;
                r91 = f32(frame.sp);
                r92 = f32(frame.sp + 4);
                r94 = f32(frame.sp + 8);
                f32(frame.sp + 0x10) = r91 + (r81 - r91) * r86;
                f32(frame.sp + 0x14) = r92 + (r80 - r92) * r86;
                u64(b) = u64(frame.sp + 0x10);
                f32(b + 8) = r94 + (f32(b + 8) - r94) * r86;
                r36 = f32(self + 0x1F0);
            }
        }
        r106 = f32(self + 0x270);
        r107 = r36 - f32(self + 0x178);
        if (!(r107 < r106)) {
            r146 = f32(self + 0x168);
        } else {
            r109 = f32(self + 0x26C);
            r110 = f32(self + 0x1F8);
            v115 = u64(b + 8);
            u64(frame.sp) = u64(b);
            u64(frame.sp + 8) = v115;
            if (r110 - 1.0f < abs(r109)) {
                r121 = r109 * 0.9f;
                f32(self + 0x26C) = r121;
                r109 = r121;
            }
            r122 = r107 / r106;
            r129 = f32(b);
            r130 = f32(self + 0x40) + f32(self + 0x50) * r109;
            r131 = f32(b + 4);
            r132 = f32(self + 0x44) + f32(self + 0x54) * r109;
            r133 = f32(frame.sp + 8);
            r134 = r122 * r122;
            f32(frame.sp) = r130;
            f32(frame.sp + 4) = r132;
            f32(frame.sp + 0x10) = r130 + (r129 - r130) * r134;
            f32(frame.sp + 0x14) = r132 + (r131 - r132) * r134;
            u64(b) = u64(frame.sp + 0x10);
            f32(b + 8) = r133 + (f32(b + 8) - r133) * r134;
            r36 = f32(self + 0x1F0);
            r146 = f32(self + 0x168);
        }
        r158 = f32(b + 8);
        f32(b + 8) = min(max(r158 * (max(0.0f, min((r36 - r146) * 0.2f, 1.0f)) * 0.8f + 0.2f), 4.4444447f), r158);
        v169 = self;
    } else {
        call(f_001931E8, 0x193D04, self, b, r24);
        v169 = self;
    }
    call(f_00197AC0, 0x194038, v169, b);
    f32(self + 0x14) = f32(b + 8);
    call(f_00196B70, 0x19404C, self, b);
    call(f_00195998, 0x194058, self, b);
    return ret(call(f_001963F8, 0x194064, self, b));
}
DECOMP_PORT(00193C48, kDiffNoResult)

static void decomp_00194078(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_00193C48, 0x194098, self, self + 0x18);
    Num r12 = f32(self + 0x18);
    Num r14 = f32(self + 0x1C);
    int32_t v15 = i32(self + 0x224);
    i32(frame.sp + 4) = 0;
    f32(frame.sp) = r12;
    f32(frame.sp + 8) = r14;
    Num r21 = f32(v15 + 0x5C);
    f32(frame.sp + 4) = r21;
    Num r23 = r12 - f32(v15 + 0x58);
    f32(frame.sp) = r23;
    Num r25 = r21 - f32(v15 + 0x5C);
    f32(frame.sp + 4) = r25;
    Num r27 = r14 - f32(v15 + 0x60);
    f32(frame.sp + 8) = r27;
    Num r33 = r23 * f32(v15 + 0x34) + r25 * f32(v15 + 0x38) + r27 * f32(v15 + 0x3C);
    Num r34 = f32(v15 + 0x40);
    Num r35 = f32(v15 + 0x48);
    Num r36 = f32(v15 + 0x44);
    Num r37 = f32(v15 + 0x50);
    Num r41 = f32(v15 + 0x54);
    Num r42 = f32(v15 + 0x4C);
    f32(self + 0x18) = r33;
    Num r45 = r23 * r42 + r25 * r37 + r27 * r41;
    f32(self + 0x1C) = r45;
    uint64_t v46 = u64(self + 0x18);
    u64(self + 0x38) = v46;
    f32(frame.sp + 4) = r23 * r34 + r25 * r36 + r27 * r35;
    Num r47 = f32(self + 0x38);
    Num r48 = f32(self + 0x3C);
    Num r50 = r47 * r47 + r48 * r48;
    f32(frame.sp) = r33;
    f32(frame.sp + 8) = r45;
    if (0.01f < r50) {
        Num r54 = rsqrt(1.0f, r50);
        f32(self + 0x38) = r47 * r54;
        f32(self + 0x3C) = f32(self + 0x3C) * r54;
    }
    return ret(v46);
}
DECOMP_PORT(00194078, 0)

static void decomp_001941B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r32;
    int32_t v20;
    int32_t v9;
    int32_t v10;
    int32_t v15;
    v9 = i32(i32(self + 0x218) + 0x50);
    v10 = 1;
    if (i32(self + 0x1E8) != v9) {
        if (v9 == v10) {
            v10 = 0x3F0000 /* "driver: Everything is okay.  Verify completed in %2.1f secon" */;
            f32(self + 0x17C) = -1000.0f;
            f32(self + 0x1EC) = f32(0x3F0FF4);
        } else {
            v10 = 3;
            if (v9 >= 2) {
                if (v9 == v10) {
                    r32 = -1.0f;
                    f32(self + 0x170) = f32(self + 0x1F0);
                    if (0.0f < f32(self + 0x1FC)) r32 = 1.0f;
                    f32(self + 0x274) = r32;
                    goto L19428C;
                }
                v15 = i32(self + 0x1E8);
            } else {
                if (v9 == 0) {
                    v20 = i32(i32(self) + 0x60);
                    f32(self + 0x178) = f32(self + 0x1F0);
                    f32(self + 0x26C) = f32(self + 0x1FC);
                    v10 = call_at(v20, 0x194230, self);
                    i32(self + 0x1E8) = v9;
                    return ret(v10);
                }
                v15 = i32(self + 0x1E8);
            }
            v10 = call(f_00331DF0, 0x19428C, 0x3FA810 /* "AIDriver: Unrecognized flag %d" */, v15);
        }
L19428C:
        i32(self + 0x1E8) = v9;
    }
    return ret(v10);
}
DECOMP_PORT(001941B8, kDiffNoResult)

static void decomp_001942A8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    Num r68;
    int32_t v25;
    Num r26;
    if (i32(self + 0x24C) != 0) {
        i32(self + 0x24C) = 0;
        f32(self + 0x198) = 1.0f;
    }
    call(f_001941B8, 0x1942E8, self);
    call(f_00194470, 0x1942F8, self, Num(0.0f));
    int32_t v23 = i32(self + 0x1E0);
    Num r24 = f32(self + 0x1F4);
    i32(i32(self + 0x224) + 0x1BE4) = 1;
    if (v23 == 1) {
        r26 = f32(self + 0x1FC);
        v25 = 2;
        if (abs(r26 - f32(self + 0x1E4)) < 0.61f) i32(self + 0x1E0) = v25;
    } else {
        v25 = 2;
        if (v23 == 2) {
            if (r24 < 0.44444445f) {
                i32(self + 0x244) = 1;
                v25 = call(f_00257BB8, 0x19438C, 0xC, i32(self + 0x220), 0, Num(0.0f));
                i32(self + 0x23C) = 1;
                f32(self + 0x1C8) = -1.0f;
            }
            r26 = f32(self + 0x1FC);
        } else {
            r26 = f32(self + 0x1FC);
        }
    }
    if (f32(self + 0x208) + 1.0f < abs(r26)) {
        v25 = i32(self + 0x288) & 8;
        if (v25 == 0) {
            Num r55 = f32(self + 0x1F0);
            Num r56 = f32(self + 0x174);
            if (!(12.0f < r55 - r56)) {
                r68 = min(r56 + 0.2f, r55);
            } else {
                Num r64 = -1.0f;
                f32(self + 0x174) = r55;
                if (0.0f < r26) r64 = 1.0f;
                f32(self + 0x274) = r64;
                r68 = r55 - 11.8f;
                f32(self + 0x278) = 0.0f;
            }
            f32(self + 0x174) = r68;
        }
    }
    return ret(v25);
}
DECOMP_PORT(001942A8, kDiffNoResult)

static void decomp_00194470(void) {
    Frame frame(0x50);
    int32_t v17 = result();
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r44;
    Num r46;
    Num r51;
    int32_t v25;
    Num r9 = f32(self + 0x1F0);
    if (f32(self + 0x1B0) < r9 || !(x0 == 0.0f)) {
        v17 = i32(self + 0x248);
        if (v17 != 0) {
            f32(self + 0x1AC) = r9;
            f32(self + 0x1A0) = 0.0f;
            f32(self + 0x1A4) = 0.0f;
            f32(self + 0x1B0) = r9;
            f32(self + 0x1A8) = r9;
        } else {
            call(f_001BC010, 0x1944D0);
            int32_t v23 = i32(self + 0x1E8) == 1;
            if (v23 == 0) {
                v25 = 0x3CE6F0;
            } else {
                v25 = 0x3CE6FC;
            }
            f32(self + 0x1A8) = f32(self + 0x1F0);
            Num chance = call_f(f_0012F3C8, 0x19450C, 3, Num(f32(v25)), Num(f32(v25 + 4)));
            f32(self + 0x1B0) = chance;
            if (v23 == 0) f32(self + 0x1B0) = chance * f32(0x3CE774);
            f32(self + 0x1A4) = f32(self + 0x19C);
            f32(self + 0x1B0) = f32(self + 0x1B0) + f32(self + 0x1F0);
            f32(self + 0x1AC) = f32(v25 + 8);
            if (v23 == 0) {
                r44 = -1.0f;
                r46 = 1.0f;
            } else {
                r44 = -0.5f;
                r46 = 0.5f;
            }
            call(f_0012F3C8, 0x194580, 3, r44, r46);
            v17 = result();
            r51 = result_f();
            f32(self + 0x1A0) = r51;
            if (!(x0 == 0.0f)) {
                Num r57 = -1.0f;
                Num r58 = f32(self + 0x1A0);
                if (0.0f < x0) r57 = 1.0f;
                f32(self + 0x1A0) = r57 * abs(r58);
            }
        }
    }
    return ret(v17);
}
DECOMP_PORT(00194470, kDiffNoResult)

static void decomp_00194600(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v66;
    int32_t v11;
    int32_t v14;
    int32_t v17;
    int32_t v82;
    Num r83;
    Num r24;
    Num r88;
    Num r93;
    Num r102;
    int32_t v109;
    int32_t v124;
    v11 = i32(i32(self + 0x218));
    if (v11 != i32(self + 0x250)) i32(self + 0x250) = v11;
    v14 = self + 0x1F0;
    if ((i32(self + 4) & 0x7F) == 0) {
        v17 = 1;
        if ((i32(self + 0x288) & 0x10) == 0) {
            if (!(6.6666665f < f32(i32(self + 0x164) + 0x50))) {
                v17 = 0;
                r24 = f32(self + 0x16C);
            } else {
                r24 = f32(self + 0x16C);
                if (v17 != 0) goto L1946CC;
            }
            if (!(f32(0x482710) <= r24)) goto L1946A8;
            call(f_001B63E8, 0x1946A0, i32(self + 0x220), i32(self + 0x224));
            i32(self + 0x16C) = 0;
        }
        r24 = f32(self + 0x16C);
L1946A8:
        if (v17 == 0) {
            f32(self + 0x16C) = r24 + 4.2375712f;
            goto L1946EC;
        }
L1946CC:
        f32(self + 0x16C) = max(0.0f, r24 - 4.2375712f);
L1946EC:
        call(f_00192B40, 0x1946F4, self);
        v14 = self + 0x1F0;
        if (i32(self + 0x250) != 0) {
            if (i32(i32(self + 0x224) + 0x1E0) != 0x50 && i32(0x4826F8) == 0) {
                if (i32(i32(v14 + 0x28) + 0x50) == 3 && 5.0f < f32(self + 0x1F0) - f32(i32(self + 0x218) + 0x18)) {
                    v66 = call(f_00176768, 0x194770);
                    if (i32(v66 + 0x14) == 0x82118) {
                        i32(self + 0x1DC) = 1;
                        if (i32(i32(self + 0x224) + 0x1E0) != 0x50) {
                            if (i32(self + 0x248) != 0) {
                                r83 = f32(self + 0x1F4);
                                goto L194824;
                            }
                            v82 = i32(self + 0x1E0);
                        } else {
                            if (i32(i32(v14 + 0x28) + 0x50) != 3) {
                                r83 = f32(self + 0x1F4);
                                goto L194824;
                            }
                            v82 = i32(self + 0x1E0);
                        }
                        if (v82 != 0) {
                            r83 = f32(self + 0x1F4);
                            goto L194824;
                        }
                        r88 = f32(0x3CE6A0);
                        i32(self + 0x1E0) = 1;
                        r93 = f32(self + 0x208) + r88 * 0.5f;
                        if (call(f_0013E2C8, 0x194810, i32(self + 0x20C)) == 1) r93 = -r93;
                        f32(self + 0x1E4) = r93;
                        goto L194820;
                    }
                }
            } else {
                v14 = self + 0x1F0;
            }
            r83 = f32(self + 0x1F4);
            goto L194824;
        }
    }
L194820:
    r83 = f32(self + 0x1F4);
L194824:
    r102 = f32(self + 0x234);
    if (r83 < 6.6666665f && 100.0f < r102) {
        f32(self + 0x234) = -200.0f;
        if (i32(self + 0x1E0) != 0) {
            i32(self + 0x1E0) = 2;
        } else {
            v109 = i32(self + 0x18C);
            if (v109 != 1) {
                if (i32(self + 0x190) == 2) i32(self + 0x190) = v109;
                i32(self + 0x18C) = 1;
                f32(self + 0x194) = f32(self + 0x1F0);
            }
        }
    } else {
        f32(self + 0x234) = r102 * 0.984064f;
    }
    if (i32(i32(v14 + 0x28) + 0x50) != 0) {
        v124 = i32(self + 4);
    } else {
        call(f_0015DD38, 0x1948DC);
        v124 = i32(self + 4);
    }
    i32(self + 4) = v124 + 1;
    return ret(v124 + 1);
}
DECOMP_PORT(00194600, kDiffNoResult)

static void decomp_00194908(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    Num r130;
    Num r133;
    int32_t v6;
    Num r134;
    int32_t v8;
    Num r135;
    int32_t v10;
    int32_t v12;
    int32_t v15;
    int32_t v18;
    int32_t v21;
    int32_t v22;
    Num r30;
    int32_t v31;
    Num r47;
    int32_t v48;
    Num r57;
    int32_t v59;
    Num r66;
    Num r68;
    int32_t v74;
    int32_t v86;
    int32_t v87;
    int32_t v89;
    int32_t v96;
    int32_t v98;
    int32_t v99;
    int32_t v101;
    Num r107;
    int32_t v108;
    Num r109;
    Num r114;
    Num r119;
    Num r123;
    Num r124;
    v6 = i32(self + 0x23C);
    if (v6 == 0) {
        v8 = i32(self + 0x164);
        v10 = i32(v8 + 8);
        u64(frame.sp) = u64(v8);
        i32(frame.sp + 8) = v10;
        v12 = i32(i32(self + 0x224) + 0x1C08);
        v15 = i32(i32(self + 0x218) + 0x74);
        f32(self + 0x284) = f32(i32(v12 + 0x2C) + 0x18);
        i32(self + 0x160) = v12;
        v18 = call(f_00138E90, 0x194968, i32(self + 0x220), v15);
        v21 = i32(self + 0x164);
        v22 = i32(self + 0x160);
        i32(v21 + 8) = 0;
        i32(v22 + 8) = 0;
        i32(self + 0x280) = v18;
        r30 = f32(i32(v21) + 0x28) * f32(self + 0x2A4);
        if (((u8(i32(frame.sp) + 0x35) ^ 1) & 1) == 0) {
            v31 = i32(self + 0x218);
        } else {
            v31 = i32(self + 0x218);
            if (((i32(v31 + 0x78) ^ 1) & 1) != 0) r30 *= 100.0f;
        }
        r47 = r30 - f32(0x3CE6A0);
        v48 = i32(self + 0x1E8);
        f32(self + 0x208) = r30 * 0.5f;
        f32(self + 0x1F8) = r47 * 0.5f - 0.305f;
        if (v48 != 0 && v48 != 3) {
            f32(self + 0x1F8) = f32(self + 0x1F8) - 0.61f;
            r57 = f32(v21 + 0x44);
        } else {
            r57 = f32(v21 + 0x44);
        }
        i32(self + 0x2C0) = 0;
        f32(self + 0x1FC) = r57;
        v59 = i32(v31 + 0x7C);
        f32(self + 0x204) = f32(v21 + 0x4C);
        f32(self + 0x200) = f32(v21 + 0x48);
        if (v59 == 0) {
            r66 = f32(0x3CE6A4);
        } else {
            r66 = f32(0x3CE6A4) * 4.0f;
        }
        r68 = f32(self + 0x1F4);
        v74 = i32(self + 0x164);
        i32(frame.sp + 0x18) = 0x2710;
        i32(frame.sp + 0x10) = 0;
        i32(frame.sp + 0x14) = 0;
        call(f_0013A080, 0x194ACC, v74, 0, 0, self + 0x48, frame.sp + 0x10, Num(max(r68 * 0.3f, r66)));
        v86 = i32(self + 0x64);
        f32(self + 0x4C) = 0.5f;
        if (v86 != 0) {
            v87 = u8(v86 + 0x34);
            v89 = i32(frame.sp + 0x10);
            if (v87 != 3 || u8(v89 + 0x34) == v87) goto L194B08;
            call(f_001A3028, 0x194B04, i32(self + 0x224));
        }
        v89 = i32(frame.sp + 0x10);
L194B08:
        v96 = i32(frame.sp + 0x18);
        u64(self + 0x64) = u64(frame.sp + 0x10);
        i32(self + 0x6C) = v96;
        v98 = i32(self + 0x160);
        v99 = i32(frame.sp);
        v101 = i32(v98 + 8);
        u64(self + 0x20C) = u64(v98);
        i32(self + 0x214) = v101;
        v6 = u8(v99 + 0x35) & 1;
        i32(self + 0x230) = v6;
        if (u8(i32(self + 0x64) + 0x34) == 3) f32(self + 0x48) = 40.0f;
        r107 = f32(frame.sp + 0x14);
        if (v89 != 0) {
            v108 = i32(v89 + 0x14);
            r109 = f32(v89);
            f32(frame.sp + 0x20) = r109 + (f32(v108) - r109) * r107;
            r114 = f32(v89 + 4);
            f32(frame.sp + 0x24) = r114 + (f32(v108 + 4) - r114) * r107;
            r119 = f32(v89 + 8);
            r123 = r119 + (f32(v108 + 8) - r119) * r107;
            f32(frame.sp + 0x30) = r123;
            r124 = f32(v89 + 0xC);
            r130 = r124 + (f32(v108 + 0xC) - r124) * r107;
            r133 = rsqrt(1.0f, r123 * r123 + r130 * r130);
            r134 = r130 * r133;
            r135 = r123 * r133;
            f32(frame.sp + 0x34) = r134;
            f32(frame.sp + 0x30) = r135;
            v6 = u8(v99 + 0x34);
            i32(self + 0x60) = v6;
            u64(self + 0x40) = u64(frame.sp + 0x20);
            f32(self + 0x50) = r134;
            f32(self + 0x54) = -r135;
            u64(self + 0x58) = u64(frame.sp + 0x30);
        }
    }
    return ret(v6);
}
DECOMP_PORT(00194908, kDiffNoResult)

static void decomp_00194C40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00194C40, 0)

static void decomp_00194C48(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v28;
    call(f_00198938, 0x194C70, self, Num(1.0f));
    call(f_00198918, 0x194C7C, self, Num(0.0f));
    Num r19 = f32(self + 0x1C8);
    if (!(0.0f < r19)) {
        v28 = i32(self + 0x224);
    } else {
        if (r19 < f32(self + 0x1F0)) {
            call(f_001926E8, 0x194CAC, self);
            i32(self + 0x23C) = 0;
        }
        v28 = i32(self + 0x224);
    }
    int32_t v29 = i32(v28 + 0x1BA8);
    if ((call(f_001767A8, 0x194CBC) & 0x800) != 0 && v29 == 2 && i32(self + 0x264) == 0) i32(self + 0x23C) = 0;
    if (call(f_001740F8, 0x194CE4, i32(self + 0x220)) != 0) i32(self + 0x23C) = 0;
    i32(self + 0x264) = v29;
    call(f_00198930, 0x194D00, self, Num(0.0f));
    call(f_0013C2B0, 0x194D0C, i32(0x3CD170), i32(self + 0x220));
    return tail(frame, f_0013CE60, i32(0x3CD170), i32(self + 0x220), 0);
}
DECOMP_PORT(00194C48, kDiffNoResult)

static void decomp_00194D30(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0013CE60, 0x194D54, i32(0x3CD170), i32(self + 0x220), 1);
    f32(self + 0x1C0) = f32(self + 0x1C0) * 0.9409f;
    call(f_001942A8, 0x194D78, self);
    return tail(frame, f_00194600, self);
}
DECOMP_PORT(00194D30, kDiffNoResult)

static void decomp_00194D90(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x18C);
    int32_t v5 = 1;
    if (v4 == 0) {
        v5 = call(f_00197008, 0x194DBC, self);
    } else if (v4 == v5) return tail(frame, f_001951F8, self);
    return ret(v5);
}
DECOMP_PORT(00194D90, kDiffNoResult)

static void decomp_00194DD8(void) {
    return tail(f_00331DF0, 0x3FA8D0 /* "unused" */);
}
DECOMP_PORT(00194DD8, 0)

static void decomp_00194DE8(void) {
    const int32_t self = arg(0);
    i32(self) = 0;
    return ret(self);
}
DECOMP_PORT(00194DE8, 0)

static void decomp_00194DF8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v3 = self + v1 * 4;
    i32(v3 + 4) = b;
    i32(self) = v1 + 1;
    return ret(v3);
}
DECOMP_PORT(00194DF8, 0)

static void decomp_00194E18(void) {
    Frame frame(0x490);
    int32_t v8;
    int32_t v10;
    int32_t v17;
    int32_t v18;
    int32_t v24;
    int32_t v26;
    int32_t v33;
    int32_t v39;
    int32_t v41;
    int32_t v49;
    int32_t i;
    int32_t v53;
    int32_t v55;
    Num r59;
    int32_t v69;
    int32_t j;
    int32_t v73;
    int32_t v75;
    Num r79;
    int32_t k;
    int32_t v91;
    int32_t m;
    int32_t v102;
    int32_t n;
    int32_t v112;
    int32_t v120;
    int32_t v122;
    int32_t v124;
    int32_t v131;
    int32_t v133;
    int32_t v141;
    int32_t v143;
    int32_t v145;
    Num r151;
    int32_t v164;
    int32_t v165;
    int32_t v167;
    int32_t v168;
    v8 = 0;
    i32(frame.sp) = 0;
    i32(frame.sp + 0x210) = 0;
    v10 = call(f_00179888, 0x194E48);
    v17 = 0xA8200;
    for (;;) {
        v18 = i32(v17);
        if (v18 == 0) {
            v33 = i32(v17 + 4);
        } else {
            if (call(f_00138E08, 0x194E74) == 0) {
                v33 = i32(v17 + 4);
            } else {
                if (i32(v18 + 0x238) == 0) {
                    v33 = i32(v17 + 4);
                } else {
                    v24 = i32(frame.sp + 0x210);
                    if (v10 == 0 && i32(v18 + 0x23C) == 0) {
                        v26 = i32(frame.sp);
                        i32(frame.sp + v26 * 4 + 4) = v18;
                        i32(frame.sp) = v26 + 1;
                    } else {
                        i32(frame.sp + v24 * 4 + 0x214) = v18;
                        i32(frame.sp + 0x210) = v24 + 1;
                    }
                    v33 = i32(v17 + 4);
                }
            }
        }
        if (v33 != 0) {
            if (call(f_00138E08, 0x194EDC) == 0) {
                v8 += 2;
                goto L194F34;
            }
            if (i32(v33 + 0x238) == 0) {
                v8 += 2;
                goto L194F34;
            }
            v39 = i32(frame.sp + 0x210);
            if (v10 == 0 && i32(v33 + 0x23C) == 0) {
                v41 = i32(frame.sp);
                i32(frame.sp + v41 * 4 + 4) = v33;
                i32(frame.sp) = v41 + 1;
            } else {
                i32(frame.sp + v39 * 4 + 0x214) = v33;
                i32(frame.sp + 0x210) = v39 + 1;
            }
        }
        v8 += 2;
L194F34:
        v17 += 8;
        if (v8 >= 0x80) {
            v49 = i32(frame.sp + 0x210);
            i = 0;
            if (v49 > 0) {
                v53 = i * 4;
                for (;;) {
                    v55 = i32(frame.sp + v53 + 0x214);
                    i32(v55 + 0x1CC) = 0;
                    r59 = f32(i32(v55 + 0x224) + 0x1B64);
                    f32(v55 + 0x1F0) = f32(kRaceClock);
                    f32(v55 + 0x1F4) = r59;
                    call(f_00194908, 0x194F80, v55);
                    call(f_00192C60, 0x194F88, v55);
                    i32(v55 + 8) = 0;
                    ++i;
                    v49 = i32(frame.sp + 0x210);
                    v53 = i * 4;
                    if (i >= v49) break;
                }
            }
            v69 = i32(frame.sp);
            j = 0;
            if (v69 > 0) {
                v73 = j * 4;
                for (;;) {
                    v75 = i32(frame.sp + v73 + 4);
                    i32(v75 + 0x1CC) = 0;
                    r79 = f32(i32(v75 + 0x224) + 0x1B64);
                    f32(v75 + 0x1F0) = f32(kRaceClock);
                    f32(v75 + 0x1F4) = r79;
                    call(f_00194908, 0x194FE0, v75);
                    call(f_00192C60, 0x194FE8, v75);
                    i32(v75 + 8) = 0;
                    ++j;
                    v69 = i32(frame.sp);
                    v73 = j * 4;
                    if (j >= v69) {
                        v49 = i32(frame.sp + 0x210);
                        break;
                    }
                }
            }
            k = 0;
            if (v49 > 0) {
                v91 = k * 4;
                for (;;) {
                    ++k;
                    call(f_00194C48, 0x195028, i32(frame.sp + v91 + 0x214));
                    v91 = k * 4;
                    if (k >= i32(frame.sp + 0x210)) {
                        v69 = i32(frame.sp);
                        break;
                    }
                }
            }
            m = 0;
            if (v69 > 0) {
                v102 = m * 4;
                for (;;) {
                    ++m;
                    call(f_00194D30, 0x195060, i32(frame.sp + v102 + 4));
                    v69 = i32(frame.sp);
                    v102 = m * 4;
                    if (m >= v69) break;
                }
            }
            n = 0;
            if (v69 > 0) {
                v112 = n * 4;
                for (;;) {
                    call(f_00195568, 0x19508C, i32(frame.sp + v112 + 4));
                    ++n;
                    v69 = i32(frame.sp);
                    v112 = n * 4;
                    if (n >= v69) break;
                }
            }
            v120 = 0;
            if (v69 > 0) {
                v122 = v120 * 4;
                for (;;) {
                    v124 = i32(frame.sp + v122 + 4);
                    ++v120;
                    if (i32(v124 + 0x18C) == 0) {
                        call(f_00194078, 0x1950CC, v124);
                        v69 = i32(frame.sp);
                    }
                    v122 = v120 * 4;
                    if (v120 >= v69) break;
                }
            }
            v131 = 0;
            if (v69 > 0) {
                v133 = v131 * 4;
                for (;;) {
                    ++v131;
                    call(f_00194D90, 0x195100, i32(frame.sp + v133 + 4));
                    v69 = i32(frame.sp);
                    v133 = v131 * 4;
                    if (v131 >= v69) break;
                }
            }
            v141 = 0;
            if (v69 > 0) {
                v143 = v141 * 4;
                for (;;) {
                    v145 = i32(frame.sp + v143 + 4);
                    i32(v145 + 0x2C4) = 0;
                    if (i32(v145 + 0x1CC) == 0) {
                        r151 = min(f32(v145 + 0x1D0) + 0.01f, 1.0f);
                    } else {
                        r151 = f32(v145 + 0x1D0) * 0.96040004f;
                    }
                    f32(v145 + 0x1D0) = r151;
                    ++v141;
                    v143 = v141 * 4;
                    if (v141 >= i32(frame.sp)) break;
                }
            }
            v164 = i32(0xC6200);
            v165 = 0;
            if (v164 > 0) {
                v167 = 0xC6000;
                v168 = i32(0xC6000);
                for (;;) {
                    ++v165;
                    v167 += 4;
                    call_at(i32(i32(v168) + 0x58), 0x1951BC, v168);
                    v164 = v165 < i32(0xC6200);
                    if (v164 == 0) break;
                    v168 = i32(v167);
                }
            }
            return ret(v164);
        }
    }
}
DECOMP_PORT(00194E18, kDiffNoResult)

static void decomp_001951F0(void) {
    return tail(f_00194E18);
}
DECOMP_PORT(001951F0, kDiffNoResult)

static void decomp_001951F8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    Num r13;
    int32_t v15;
    int32_t v16;
    Num r87;
    int32_t v24;
    int32_t v28;
    int32_t v102;
    int32_t v45;
    int32_t v47;
    Num r52;
    Num r53;
    Num r54;
    r13 = f32(self + 0x1F0) - f32(self + 0x194);
    v15 = 0;
    if (r13 < f32(0x3FA8D8)) {
        v16 = i32(self + 0x228);
    } else {
        v16 = i32(self + 0x228);
        ++v15;
        for (;;) {
            if ((uint32_t)v15 >= (uint32_t)2) break;
            if (r13 < f32(v15 * 4 + 0x3FA8D8)) {
                v24 = i32(v16 + 0x118);
                goto L195278;
            }
            ++v15;
        }
    }
    v24 = i32(v16 + 0x118);
L195278:
    if (v24 == 0) {
        v15 = -1;
    } else if (i32(v16 + 0xC4) == 0) {
        v15 = -1;
    } else if (v15 == 0) {
        if (i32(i32(self + 0x218) + 0x7C) != 0) {
            i32(frame.sp) = 0;
            goto L195314;
        }
        v28 = i32(self + 0x224);
        f32(frame.sp) = f32(v28 + 0x4C) * -44500.0f;
        f32(frame.sp + 4) = f32(v28 + 0x50) * -44500.0f;
        f32(frame.sp + 8) = f32(v28 + 0x54) * -44500.0f;
        call(f_0017B708, 0x195310, v28, frame.sp, v28 + 0x58);
        i32(frame.sp) = 0;
        goto L195314;
    }
    if (v15 > 0) {
        if (v15 == 1) {
            i32(frame.sp) = 0;
            goto L195314;
        }
        v47 = i32(self + 0x190);
    } else {
        v45 = -1;
        if (v15 == -1) return ret(v45);
        v47 = i32(self + 0x190);
    }
    v45 = 2;
    i32(self + 0x190) = 2;
    i32(self + 0x18C) = v47;
    return ret(v45);
L195314:
    r52 = f32(frame.sp);
    r53 = f32(self + 0x38);
    r54 = f32(self + 0x3C);
    f32(frame.sp + 4) = 1.0f;
    call(f_00198930, 0x195360, self, Num(max(-1.0f, min(-(1.0f * r53 + -r52 * r54), 1.0f))));
    call(f_0018AA50, 0x19537C, i32(self + 0x224), i32(i32(self + 0x218) + 0x7C) == 0 ? -1 : 1);
    call(f_0018AA68, 0x195388, i32(self + 0x224), r52);
    v45 = call(f_001988E8, 0x195394, self, Num(1.0f));
    r87 = f32(self + 0x1F4);
    if (abs(r87) < 4.4444447f) {
        v45 = call(f_00198918, 0x1953B4, self, Num(1.0f));
        r87 = f32(self + 0x1F4);
    }
    if (r87 < 4.4444447f) {
        v45 = i32(self + 0x218);
        if (i32(v45 + 0x7C) == 0) {
            call(f_001988E8, 0x1953E4, self, r52);
            v102 = i32(self + 0x224);
            f32(frame.sp) = f32(v102 + 0x4C) * -31149.998f;
            f32(frame.sp + 4) = f32(v102 + 0x50) * -31149.998f;
            f32(frame.sp + 8) = f32(v102 + 0x54) * -31149.998f;
            v45 = call(f_0017B708, 0x195428, v102, frame.sp, v102 + 0x58);
        }
    }
    return ret(v45);
}
DECOMP_PORT(001951F8, kDiffNoResult)

static void decomp_00195458(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    Num r43;
    int32_t v13;
    Num r14;
    Num r24;
    Num r25;
    int32_t v29;
    Num r30;
    f32(self + 0x140) = f32(self + 0x140) * f32(self + 0x148);
    if (i32(self + 0x98) == 0) {
        v13 = i32(self + 0x70);
        if (v13 == 0) {
            r14 = f32(self + 0x140);
            goto L1954E0;
        }
    }
    r14 = f32(self + 0x140);
    v13 = bits_of(r14) & (int32_t)0x80000000u;
    if ((i32(self + 0xC8) & (int32_t)0x80000000u) != v13) {
        r25 = f32(self + 0x144);
        goto L1954E4;
    }
    r24 = r14 * 0.80999994f;
    r14 = r24;
    f32(self + 0x140) = r24;
L1954E0:
    r25 = f32(self + 0x144);
L1954E4:
    v29 = 0;
    if (abs(r14) < abs(r25)) {
        r30 = f32(self + 0x14C);
        v13 = call(f_0039BD40, 0x195508, r30);
        if (v13 == 0) {
            v13 = call(f_0039BC30, 0x195518, r30);
            v29 = v13 != 0;
        }
        if (v29 != 0) {
            r14 = f32(self + 0x140);
        } else {
            call(f_0012F3C8, 0x19553C, 3, Num(f32(0x3CE790)), Num(f32(0x3CE78C)));
            v13 = result();
            r43 = result_f();
            r14 = f32(self + 0x140);
            f32(self + 0x14C) = f32(self + 0x1F0) + r43;
        }
    }
    f32(self + 0x144) = r14;
    return ret(v13);
}
DECOMP_PORT(00195458, kDiffNoResult)

static void decomp_00195568(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    int32_t v53;
    int32_t v81;
    int32_t i = 0;
    call(f_00195458, 0x1955A8, self);
    Num r21 = f32(self + 0x1F8);
    Num r23 = f32(self + 0x2AC);
    i32(self + 0xFC) = 0;
    Num r30 = r21 - max(r23, 0.0f);
    Num r31 = -r21 - min(r23, 0.0f);
    i32(self + 0xF8) = 0;
    call(f_00198AA8, 0x1955E4, self + 0x70, Num(-1000.0f));
    call(f_00198AA8, 0x1955F4, self + 0x98, Num(1000.0f));
    i32(self + 0x98) = 0;
    f32(self + 0xD0) = r30;
    f32(self + 0xCC) = r31;
    f32(self + 0xC0) = r31;
    f32(self + 0xC4) = r30;
    f32(self + 0x11C) = 0.0f;
    i32(self + 0x70) = 0;
    i32(self + 0x118) = 0;
    call(f_0013C2B0, 0x195620, i32(0x3CD170), i32(self + 0x220));
    int32_t v47 = i32(0x3CD170);
    int32_t v50 = i32(0x3FA8E8);
    u64(frame.sp) = u64(0x3FA8E0);
    i32(frame.sp + 8) = v50;
    int32_t v51 = i32(v47);
    for (;;) {
        v53 = i < v51 - 1;
        int32_t v54 = i32(0x3CD170);
        if (v53 == 0) break;
        int32_t v57 = call(f_0013CEC8, 0x19577C, v54, i32(self + 0x220));
        v53 = v57 + (i32(v54) * 2 + i) * 4;
        int32_t v64 = i32(v53 + 0x20);
        if (v64 == 0) break;
        int32_t v65 = i32(self + 0x220);
        if (v65 != i32(v64 + 0xC)) {
            v53 = i32(v64 + 0x10);
        } else {
            v53 = i32(v64 + 8);
        }
        if (v53 == 0) break;
        i32(frame.sp + 0x10) = v64;
        if (v64 == 0) {
            i32(frame.sp + 0x14) = 0;
            i32(frame.sp + 0x18) = 0;
            u64(frame.sp + 0x1C) = u64(frame.sp + 0x14);
            i32(frame.sp + 0x24) = 0;
            i32(frame.sp + 0x28) = 0;
        } else {
            call(f_0013CD00, 0x195680, v64, v65, frame.sp + 0x14);
            call(f_0013CC70, 0x195690, v64, v65, frame.sp + 0x1C);
            int32_t v80 = i32(v64 + 0xC);
            if (v65 != v80) {
                v81 = i32(v64 + 0x10);
            } else {
                v81 = i32(v64 + 8);
            }
            i32(frame.sp + 0x24) = v81;
            int32_t v82 = v80;
            if (v65 == v82) v82 = i32(v64 + 0x14);
            i32(frame.sp + 0x28) = v82;
        }
        int32_t v86 = i32(frame.sp);
        if (i32(i32(frame.sp + 0x10)) == 0) {
            if (i32(frame.sp + 8) > 0) {
                int32_t v98 = call(f_00196870, 0x195724, self, frame.sp + 0x10);
                int32_t v102 = i32(frame.sp + 8);
                if (v98 != 0) i32(frame.sp + 8) = v102 - 1;
            }
            if (i32(frame.sp + 4) > 0) {
                int32_t v107 = call(f_001962D8, 0x19574C, self, frame.sp + 0x10);
                int32_t v111 = i32(frame.sp + 4);
                if (v107 != 0) i32(frame.sp + 4) = v111 - 1;
            }
        } else if (v86 > 0) {
            int32_t v89 = call(f_001957D0, 0x1956F8, self, frame.sp + 0x10);
            int32_t v93 = i32(frame.sp);
            if (v89 != 0) i32(frame.sp) = v93 - 1;
        }
        ++i;
    }
    return ret(v53);
}
DECOMP_PORT(00195568, 0)

static void decomp_001957D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6;
    Num r8;
    Num r10;
    Num r15;
    Num r16;
    int32_t v20;
    Num r30;
    Num r32;
    uint64_t v36;
    uint64_t v37;
    int32_t v38;
    Num r41;
    uint64_t v45;
    uint64_t v46;
    int32_t v47;
    int32_t v49;
    v6 = 1;
    r8 = f32(b + 8);
    r10 = f32(b + 4);
    if (!(2.2222223f < f32(self + 0x1F4))) v6 = 0;
    r15 = f32(0x3CE6A0);
    r16 = abs(r10);
    v20 = 0;
    if (r16 < r15 + r15 * 1.1f && r15 * 0.5f < r16) v20 = 1;
    if (((i32(self + 0x288) ^ 1) & 1) != 0 && v6 != 0 && v20 != 0) {
        r30 = f32(self + 0x1FC);
        if (!(0.0f < r10)) {
            r41 = r30 + r10;
            if (!(f32(self + 0x90) < r41)) goto L195960;
            f32(self + 0x90) = r41;
            v45 = u64(b + 8);
            v46 = u64(b + 0x10);
            v47 = i32(b + 0x18);
            u64(self + 0x74) = u64(b);
            u64(self + 0x7C) = v45;
            u64(self + 0x84) = v46;
            i32(self + 0x8C) = v47;
            i32(self + 0x70) = 1;
        } else {
            r32 = r30 + r10;
            if (!(r32 < f32(self + 0xB8))) goto L195960;
            f32(self + 0xB8) = r32;
            v36 = u64(b + 8);
            v37 = u64(b + 0x10);
            v38 = i32(b + 0x18);
            u64(self + 0x9C) = u64(b);
            u64(self + 0xA4) = v36;
            u64(self + 0xAC) = v37;
            i32(self + 0xB4) = v38;
            i32(self + 0x98) = 1;
        }
        v49 = i32(b + 0x18);
        f32(self + 0xD4) = r8;
        i32(self + 0xD8) = v49;
        f32(self + 0xC8) = r10;
    }
L195960:
    if (!(0.0f < r10)) {
        i32(self + 0x94) = i32(self + 0x94) + 1;
    } else {
        i32(self + 0xBC) = i32(self + 0xBC) + 1;
    }
    return ret(0);
}
DECOMP_PORT(001957D0, 0)

static void decomp_00195998(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4;
    Num r266;
    Num r273;
    Num r19;
    int32_t v22;
    int32_t v29;
    Num r282;
    Num r286;
    uint64_t v291;
    Num r293;
    Num r300;
    Num r301;
    Num r302;
    Num r303;
    int32_t v49;
    Num r311;
    Num r317;
    int32_t v320;
    Num r68;
    int32_t v328;
    int32_t v329;
    int32_t v330;
    int32_t v331;
    Num r332;
    Num r333;
    Num r334;
    Num r335;
    Num r80;
    int32_t v81;
    Num r82;
    Num r336;
    Num r84;
    Num r337;
    int32_t v86;
    int32_t v87;
    Num r338;
    int32_t v89;
    Num r339;
    int32_t v91;
    Num r340;
    Num r341;
    int32_t v342;
    Num r344;
    int32_t v96;
    Num r346;
    Num r347;
    int32_t v99;
    Num r350;
    Num r354;
    Num r357;
    int32_t v103;
    Num r358;
    int32_t v107;
    int32_t v108;
    int32_t v110;
    int32_t v117;
    int32_t v118;
    int32_t v129;
    int32_t v130;
    Num r139;
    Num r162;
    Num r167;
    Num r169;
    int32_t v171;
    int32_t v172;
    Num r173;
    Num r175;
    int32_t v180;
    Num r182;
    int32_t v183;
    Num r190;
    int32_t v203;
    int32_t v209;
    int32_t v210;
    Num r211;
    int32_t v214;
    int32_t v218;
    int32_t v219;
    int32_t v228;
    int32_t v229;
    int32_t v230;
    int32_t v231;
    Num r232;
    Num r233;
    Num r234;
    int32_t v235;
    int32_t v237;
    Num r238;
    Num r243;
    Num r246;
    v4 = 1;
    r19 = 0.0f;
    v22 = i32(self + 8) == 0;
    if (i32(self + 0x98) == 0 && i32(self + 0x70) == 0) {
        i32(self + 0xE4) = 0;
    } else {
        call(f_00196F70, 0x195A0C, self);
        v29 = i32(self + 0x70);
        if (v29 != 0) f32(self + 0xC0) = max(f32(self + 0x1FC) + (f32(self + 0x78) + f32(self + 0x80) * 0.5f) + (f32(0x3CE6A0) + 0.61f), f32(self + 0xC0));
        v49 = i32(self + 0x98);
        if (v49 != 0) f32(self + 0xC4) = min(f32(self + 0x1FC) + (f32(self + 0xA0) + f32(self + 0xA8) * 0.5f) - (f32(0x3CE6A0) + 0.61f), f32(self + 0xC4));
        r68 = f32(self + 0xE4);
        if (!(0.0f < r68)) {
            if (!(r68 < 0.0f)) {
                r80 = f32(self + 0xC4);
                goto L195B14;
            }
            f32(self + 0xC4) = min(f32(self + 0x1FC) + r68, f32(self + 0xC4));
        } else {
            f32(self + 0xC0) = max(f32(self + 0x1FC) + r68, f32(self + 0xC0));
        }
        r80 = f32(self + 0xC4);
L195B14:
        v81 = 0;
        r82 = f32(self + 0xC0);
        r84 = 2.0f;
        v86 = 0;
        if (!(r80 < r82)) {
            if (v29 != 0 && u8(self + 0x2B8) == u8(self + 0x8C)) {
                i8(self + 0x2B8) = 0xFF;
                r84 += r84;
            }
            if (v49 != 0 && u8(self + 0x2B8) == u8(self + 0xB4)) {
                i8(self + 0x2B8) = 0xFF;
                r84 += r84;
            }
        } else {
            v87 = v29 ^ 1;
            if (v29 != 0 && v49 != 0) {
                v89 = u8(self + 0x2B8);
                v91 = 0;
                if (v89 == u8(self + 0x8C)) {
                    v91 = 1;
                    i8(self + 0x2B8) = 0xFF;
                    v89 = 0xFF;
                }
                v96 = 0;
                if (v89 == u8(self + 0xB4)) {
                    v96 = 1;
                    i8(self + 0x2B8) = 0xFF;
                }
                v99 = v96 | (v91 * 2);
                if (v99 != 0) {
                    if (v99 != 3) {
                        v87 = (int32_t)((uint32_t)v99 >> 1);
                        v86 = v87 == 0 ? self + 0x74 : self + 0x9C;
                        v103 = i32(v86 + 0x18);
                        v107 = i32(v103 * 4 + 0xA8200);
                        v108 = 0;
                        if (v107 != 0 && i32(v107 + 0x238) != 0) v108 = i32(v107 + 0x2BC);
                        v110 = self;
                        goto L195C9C;
                    }
                    if ((v99 & 2) != 0) {
                        v117 = i32(i32(self + 0x8C) * 4 + 0xA8200);
                        v118 = 0;
                        if (v117 != 0) {
                            if (i32(v117 + 0x238) != 0) v118 = i32(v117 + 0x2BC);
                            v87 = 1;
                            if (v118 != 0) {
                                v108 = 1;
                                goto L195C68;
                            }
                        }
                    }
                }
                if ((v99 & 1) != 0) {
                    v129 = i32(i32(self + 0xB4) * 4 + 0xA8200);
                    v130 = 0;
                    if (v129 != 0) {
                        if (i32(v129 + 0x238) != 0) v130 = i32(v129 + 0x2BC);
                        v87 = 0;
                        if (v130 != 0) {
                            v108 = 1;
                            goto L195C68;
                        }
                    }
                }
                v87 = 1;
                v108 = 0;
L195C68:
                v110 = self;
                v86 = v87 == 0 ? self + 0x74 : self + 0x9C;
                v103 = i32(v86 + 0x18);
            } else {
                if (v87 != 0) {
                    f32(self + 0xC4) = r82;
                    goto L195D28;
                }
                v86 = v29 != 0 ? self + 0x74 : self + 0x9C;
                v110 = self;
                v103 = i32(v86 + 0x18);
                v108 = 1;
            }
L195C9C:
            v81 = call(f_00191A08, 0x195CA4, v110, v103, v108) ^ 1;
            if (v87 == 0) {
                r139 = f32(self + 0xC4);
                r82 = r139;
                f32(self + 0xC0) = r139;
            } else {
                r82 = f32(self + 0xC0);
                f32(self + 0xC4) = r82;
            }
        }
L195D28:
        if (v81 == 0) {
            r162 = f32(self + 0x200);
        } else if (i32(self + 0x2BC) == 0 && !(f32(v86 + 8) < 0.61f)) {
            r162 = f32(self + 0x200);
        } else {
            i32(self + 0x288) = i32(self + 0x288) | 0x40;
            r162 = f32(self + 0x200);
        }
        r167 = f32(self + 0x1FC);
        r169 = r167 + r162 * 0.5f;
        v171 = 0;
        if (!(r169 < r82)) {
            r173 = f32(self + 0xC4);
            if (!(r173 < r169)) {
                r175 = abs(r19);
                goto L195DC0;
            }
            v172 = i32(self + 0x98);
            r19 = r173 - r169;
        } else {
            v172 = i32(self + 0x70);
            r19 = r82 - r169;
        }
        v171 = v172 != 0;
        r175 = abs(r19);
L195DC0:
        if (!(0.01f < r175)) {
            i32(self + 0xE4) = 0;
        } else {
            v180 = 0;
            if (v22 == 0) {
                v183 = i32(self + 0x160);
                r190 = f32(v183 + 0x10) * f32(v183 + 0x14) + -f32(v183 + 0xC) * f32(v183 + 0x18);
                f32(self + 0xE0) = r190 + r19;
                if (v171 != 0 && (bits_of(r190) & (int32_t)0x80000000u) != (bits_of(r19) & (int32_t)0x80000000u)) {
                    if (i32(0x3CE778) == 0) {
                        v209 = i32(self + 0x98);
                    } else {
                        v203 = i32(self + 0x98);
                        v209 = (call(f_0013E2C8, 0x195E64, i32(self + 0x20C)) != 0 ? v203 : v203 ^ 1) != 0;
                    }
                    v210 = self + 8;
                    if (v209 == 0) goto L195EC8;
                    r211 = f32(self + 0x1A0);
                    v214 = bits_of(r211);
                    v218 = v214 & (int32_t)0x80000000u;
                    v180 = 1;
                    if (v218 != (bits_of(r19) & (int32_t)0x80000000u)) {
                        v219 = bits_of(r190);
                        v210 = self + 8;
                        if (v218 != (v219 & (int32_t)0x80000000u)) goto L195EC8;
                        call(f_00194470, 0x195EC4, self, v214, v219, Num(-r211));
                    }
                }
                v210 = self + 8;
L195EC8:
                v228 = i32(v210 + 8);
                v229 = i32(self + 8);
                if (v228 != 0) {
                    v230 = i32(v229 + 0x38);
                    v231 = v229 + 0x2C;
                    if (v230 != 0) {
                        r232 = f32(v210 + 4);
                        r233 = f32(self + 0xE0);
                        r234 = f32(self + 0xD0);
                        r182 = f32(self + 0xDC);
                        v235 = i32(v230);
                        for (;;) {
                            if (v235 != 0) {
                                v230 = i32(v230 + 4);
                            } else {
                                if (i32(v230 + 8) == v228) {
                                    v237 = i32(v230 + 0xC);
                                    goto L195F38;
                                }
                                v230 = i32(v230 + 4);
                            }
                            if (v230 == 0) {
                                v237 = i32(v229 + 0x14);
                                goto L195F38;
                            }
                            v235 = i32(v230);
                        }
                    }
                }
                r232 = f32(v210 + 4);
                v231 = v229 + 0x2C;
                r233 = f32(self + 0xE0);
                r234 = f32(self + 0xD0);
                r182 = f32(self + 0xDC);
                v237 = i32(v229 + 0x14);
L195F38:
                r238 = f32(v231);
                r243 = r238 + (f32(v237 + 0x2C) - r238) * r232 + r233;
                if (!(r234 < r243)) {
                    r246 = f32(self + 0xCC);
                    if (!(r243 < r246)) {
                        i32(self + 0xE4) = 0;
                    } else {
                        f32(self + 0xE4) = r246 - r243;
                    }
                } else {
                    f32(self + 0xE4) = r234 - r243;
                }
                f32(self + 0xE4) = max(-0.1524f, min(f32(self + 0xE4), 0.1524f));
            } else {
                i32(self + 0xE4) = 0;
                r182 = f32(self + 0xDC);
                f32(self + 0xE0) = r167 + r19;
            }
            r266 = max(0.0f, min(r175 * 1.6393442f, 1.0f));
            if (v180 != 0) {
                r282 = r182 * 0.9025f;
            } else {
                if (r182 < r266) {
                    r273 = 1.0f - r84 * 0.01f;
                    f32(self + 0xDC) = r266 + (r182 - r266) * (r273 * r273);
                    goto L19604C;
                }
                r282 = r266 + (r182 - r266) * 0.99400896f;
            }
            f32(self + 0xDC) = r282;
L19604C:
            v4 = 0;
        }
    }
    r286 = f32(self + 0xDC);
    v291 = 1;
    if (0.05f < r286) {
        u64(frame.sp) = u64(b);
        i32(self + 0x1CC) = v291;
        if (v22 == 0) {
            r311 = f32(self + 0x1F4);
            r317 = f32(self + 0x2B0);
            v320 = i32(self + 0x160);
            i32(frame.sp + 0x68) = 0x2710;
            i32(frame.sp + 0x60) = 0;
            i32(frame.sp + 0x64) = 0;
            call(f_0013A080, 0x196150, v320, frame.sp + 0x40, frame.sp + 0x50, 0, frame.sp + 0x60, Num(r317 * (r311 * 0.3f)));
            v328 = i32(frame.sp + 0x68);
            v329 = i32(frame.sp + 0x60);
            if (v328 != 0) {
                v330 = i32(v329 + 0x38);
                v331 = v329 + 0x2C;
                if (v330 != 0) {
                    r332 = f32(self + 0xE0);
                    r333 = f32(self + 0xDC);
                    r334 = f32(b);
                    r335 = f32(b + 4);
                    r336 = f32(frame.sp + 0x64);
                    r337 = f32(self + 0x1F8);
                    r338 = f32(frame.sp + 0x50);
                    r339 = f32(frame.sp + 0x54);
                    r340 = f32(frame.sp + 0x40);
                    r341 = f32(frame.sp + 0x44);
                    v342 = i32(v330);
                    for (;;) {
                        if (v342 != 0) {
                            v330 = i32(v330 + 4);
                        } else {
                            if (i32(v330 + 8) == v328) {
                                v291 = i32(v330 + 0xC);
                                goto L1961F0;
                            }
                            v330 = i32(v330 + 4);
                        }
                        if (v330 == 0) {
                            v291 = i32(v329 + 0x14);
                            goto L1961F0;
                        }
                        v342 = i32(v330);
                    }
                }
            }
            r332 = f32(self + 0xE0);
            v331 = v329 + 0x2C;
            r333 = f32(self + 0xDC);
            r334 = f32(b);
            r335 = f32(b + 4);
            r336 = f32(frame.sp + 0x64);
            r337 = f32(self + 0x1F8);
            r338 = f32(frame.sp + 0x50);
            r339 = f32(frame.sp + 0x54);
            r340 = f32(frame.sp + 0x40);
            r341 = f32(frame.sp + 0x44);
            v291 = i32(v329 + 0x14);
L1961F0:
            r344 = f32(v331);
            r346 = f32(v291 + 0x2C);
            r347 = -r338;
            f32(frame.sp + 0x50) = r339;
            f32(frame.sp + 0x54) = r347;
            r350 = r344 + (r346 - r344) * r336;
            r354 = max(-r337 - r350, min(r332, r337 - r350));
            r357 = r341 + r347 * r354;
            r358 = r340 + r339 * r354;
            f32(frame.sp + 0x24) = r357;
            f32(frame.sp + 0x20) = r358;
            f32(frame.sp + 0x40) = r334 + (r358 - r334) * r333;
            f32(frame.sp + 0x44) = r335 + (r357 - r335) * r333;
            u64(b) = u64(frame.sp + 0x40);
            u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
        } else {
            r293 = f32(self + 0xE0);
            r300 = f32(b);
            r301 = f32(self + 0x40) + f32(self + 0x50) * r293;
            r302 = f32(b + 4);
            r303 = f32(self + 0x44) + f32(self + 0x54) * r293;
            f32(frame.sp + 0x20) = r301;
            f32(frame.sp + 0x24) = r303;
            f32(frame.sp + 0x30) = r300 + (r301 - r300) * r286;
            f32(frame.sp + 0x34) = r302 + (r303 - r302) * r286;
            v291 = u64(frame.sp + 0x30);
            u64(b) = v291;
            u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
        }
    }
    if (v4 != 0) f32(self + 0xDC) = f32(self + 0xDC) * 0.98010004f;
    return ret(v291);
}
DECOMP_PORT(00195998, kDiffNoResult)

static void decomp_001962D8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v4 = 0;
    if ((i32(self + 0x288) & 2) == 0) {
        Num r20 = -f32(b + 0x10);
        int32_t v22 = i32(b + 0x18);
        if (!(4.4444447f < r20) && (v22 != i32(self + 0x110) || !(2.2222223f < r20))) {
            v14 = v4;
        } else {
            v14 = v4;
            if (v22 != i32(self + 0x27C)) {
                Num r35 = call_f(f_0013CBC8, 0x196388, b);
                if (min(f32(self + 0x1FC) + f32(b + 4), abs(r35)) < f32(self + 0x1F8) + 5.0f) {
                    v4 = 1;
                    call(f_00197988, 0x1963D8, self, v22, Num(f32(i32(b) + 4)), r35, Num(f32(b + 0x10)));
                }
                v14 = v4;
            }
        }
    } else {
        v14 = 0;
    }
    return ret(v14);
}
DECOMP_PORT(001962D8, 0)

static void decomp_001963F8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r131;
    int32_t v4;
    Num r133;
    Num r71;
    int32_t v9;
    Num r16;
    Num r145;
    Num r22;
    Num r23;
    Num r183;
    Num r30;
    Num r184;
    Num r160;
    Num r161;
    Num r34;
    Num r98;
    int32_t v36;
    Num r37;
    int32_t v38;
    Num r102;
    int32_t v43;
    Num r46;
    Num r174;
    int32_t v49;
    int32_t v52;
    Num r116;
    Num r54;
    Num r181;
    Num r182;
    Num r63;
    v4 = 1;
    v9 = i32(0x4826F0);
    r16 = 0.915f;
    if (v9 != 0) r16 = 1.83f;
    r22 = f32(0x3CE6A4);
    r23 = f32(0x3CE6A0);
    if (i32(self + 0xF8) == 0) {
        v36 = -1;
        i32(self + 0x114) = -1;
        i32(self + 0x110) = -1;
    } else {
        r30 = f32(self + 0xE8);
        r34 = r30;
        if (!(r30 < 4.0f)) {
            v36 = i32(self + 0xFC) < 2;
            if (v36 != 0) {
                r37 = f32(self + 0xEC);
                goto L196798;
            }
        }
        v38 = i32(self + 0x110);
        v43 = i32(v38 * 4 + 0xA8200);
        if (v43 == 0) {
            r46 = f32(self + 0x100);
        } else {
            i32(v43 + 0x2C4) = i32(v43 + 0x2C4) + 1;
            v38 = i32(self + 0x110);
            r46 = f32(self + 0x100);
        }
        v49 = 0;
        v52 = i32(v38 * 4 + 0xA8200);
        r54 = r23 + (r22 * 1.1f - r23) * abs(r46);
        if (v52 != 0) v49 = i32(v52 + 0x110) != i32(self + 0x220) ? 0 : v4;
        r63 = f32(self + 0xF4);
        r71 = r63 - f32(self + 0x104);
        if (f32(self + 0x1F8) - (r23 + r54) * 0.6f < abs(r63)) {
            if ((bits_of(r71) & (int32_t)0x80000000u) == (bits_of(r63) & (int32_t)0x80000000u)) {
                v36 = i32(self + 0x114);
            } else {
                if (v49 != 0) {
                    v36 = i32(self + 0x114);
                } else {
                    r71 = -1.0f;
                    if (0.0f < r63) r71 = 1.0f;
                    v36 = i32(self + 0x114);
                }
            }
        } else {
            v36 = i32(self + 0x114);
        }
        if (v38 != v36 || 1.1f < r34) f32(self + 0x108) = r71;
        r98 = r16 + (r54 + f32(0x3CE6A0)) * 0.5f;
        if (!(abs(r71) < r98)) {
            r37 = f32(self + 0xEC);
            goto L196798;
        }
        if (i32(self + 0x98) == 0) {
            v36 = i32(self + 0x70);
            if (v36 == 0) {
                r102 = f32(self + 0x108);
                goto L196670;
            }
        }
        v36 = i32(self + 0xC8) & (int32_t)0x80000000u;
        if ((bits_of(r71) & (int32_t)0x80000000u) != v36) {
            v36 = call(f_00191A08, 0x196664, self, i32(self + 0xD8), 0);
            r30 = f32(self + 0xE8);
            r63 = f32(self + 0xF4);
        }
        r102 = f32(self + 0x108);
L196670:
        r116 = -1.0f;
        if (0.0f < r102) r116 = 1.0f;
        r131 = f32(self + 0xEC);
        r133 = f32(self + 0x1FC);
        f32(self + 0xF0) = r133 + (r63 - r116 * r98 - r133) * max(0.0f, min(f32(self + 0x4C) / r30, 1.0f));
        r145 = r131 + (max(0.0f, min((r30 - 4.0f) / -3.3f, 1.0f)) - r131) * 0.5f;
        f32(self + 0xEC) = r145;
        if (v9 == 0) {
            v36 = i32(i32(self + 0x110) * 4 + 0xA8200);
            if (v36 != 0) {
                v4 = 0;
                if (i32(v36 + 0x2C0) != 0) goto L196794;
            }
            r160 = f32(self + 0x1F4) + f32(self + 0x10C);
            r161 = f32(b + 8);
            f32(b + 8) = r161 + (r160 + (r161 - r160) * (0.9f / to_float(i32(self + 0xFC))) - r161) * r145;
        }
        v4 = 0;
    }
L196794:
    r37 = f32(self + 0xEC);
L196798:
    u64(frame.sp) = u64(b);
    if (0.05f < r37) {
        r174 = f32(self + 0xF0);
        v36 = 1;
        r181 = f32(b);
        r182 = f32(self + 0x40) + f32(self + 0x50) * r174;
        r183 = f32(b + 4);
        r184 = f32(self + 0x44) + f32(self + 0x54) * r174;
        i32(self + 0x1CC) = 1;
        f32(frame.sp + 0x10) = r182;
        f32(frame.sp + 0x14) = r184;
        f32(frame.sp + 0x20) = r181 + (r182 - r181) * r37;
        f32(frame.sp + 0x24) = r183 + (r184 - r183) * r37;
        u64(b) = u64(frame.sp + 0x20);
    }
    if (v4 != 0) f32(self + 0xEC) = f32(self + 0xEC) * 0.972196f;
    return ret(v36);
}
DECOMP_PORT(001963F8, kDiffNoResult)

static void decomp_00196870(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r23;
    Num r24;
    int32_t v63;
    int32_t v6 = 0;
    if ((i32(self + 0x288) & 4) == 0) {
        Num r10 = f32(0x3CE6A4);
        Num r12 = f32(0x3CE6A0);
        int32_t v18 = i32(self + 0x1E8);
        if (v18 != 0 && v18 != 3) {
            r23 = 1.0f;
            r24 = f32(0x3CE6A4);
        } else {
            r24 = f32(0x3CE6A4);
            r23 = 0.5f;
        }
        int32_t v29 = 1;
        f32(self + 0x130) = r23;
        Num r36 = f32(b + 8);
        Num r37 = f32(b + 0xC) * r23;
        Num r39 = f32(b + 4);
        Num r42 = r36 + f32(b + 0x10) * r23;
        if (!(r24 * 0.5f < r36)) v29 = 0;
        int32_t v44 = 0;
        if (r42 < r10 + r10 * 5.0f && r24 * -5.0f < r42) v44 = v29;
        int32_t v51 = 1;
        if (!(abs(r39 + r37) < r12 * 1.2f)) v51 = 0;
        int32_t v57 = i32(i32(b + 0x18) * 4 + 0xA8200);
        if (v57 == 0 || i32(v57 + 0x23C) == 0) {
            v63 = v6;
            if (v44 == 0 || v51 == 0) return ret(v63);
            call(f_00197918, 0x1969C4, self, b, r36, r42);
            v6 = 1;
        }
    }
    v63 = v6;
    return ret(v63);
}
DECOMP_PORT(00196870, 0)

static void decomp_001969D8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r78;
    Num r84;
    Num r94;
    int32_t v16 = call(f_0013CEC8, 0x196A0C, i32(0x3CD170), self);
    int32_t v21 = i32(0x3CD170);
    f32(frame.sp) = f32(v16 + 4);
    int32_t v22 = call(f_0013CEC8, 0x196A20, v21, self);
    int32_t v27 = i32(0x3CD170);
    f32(frame.sp + 4) = f32(v22 + 0xC);
    int32_t v28 = call(f_0013CEC8, 0x196A34, v27, self);
    int32_t v33 = i32(0x3CD170);
    f32(frame.sp + 8) = f32(v28 + 0x10);
    int32_t v34 = call(f_0013CEC8, 0x196A48, v33, b);
    int32_t v46 = i32(0x3CD170);
    f32(frame.sp + 0xC) = f32(v34 + 4) - 5.334f - 0.61f;
    int32_t v48 = call(f_0013CEC8, 0x196A7C, v46, b);
    int32_t v53 = i32(0x3CD170);
    f32(frame.sp + 0x10) = f32(v48 + 0xC);
    int32_t v54 = call(f_0013CEC8, 0x196A90, v53, b);
    Num r58 = f32(frame.sp);
    Num r59 = f32(frame.sp + 0xC);
    f32(frame.sp + 0x14) = f32(v54 + 0x10);
    if (r59 - r58 < -x0 * 0.5f) {
        Num r66 = r59 + x0;
        f32(frame.sp + 0xC) = r66;
        r59 = r66;
    }
    Num r70 = f32(frame.sp + 4);
    if (!(r59 - r58 < 0.0f)) {
        Num r88 = call_f(f_0013E890, 0x196B38, frame.sp);
        call(f_0013E828, 0x196B4C, r88, Num(-1.9620001f));
        v54 = result();
        r94 = result_f();
        r78 = min(0.0f, r94);
    } else {
        r78 = -4.905f;
        if (f32(frame.sp + 0x10) - r70 < 0.44444445f) {
            r84 = -19.62f;
            return ret_f(r84, v54);
        }
    }
    r84 = r78;
    return ret_f(r84, v54);
}
DECOMP_PORT(001969D8, kDiffFloatRet | kDiffNoResult)

static void decomp_00196B70(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r73;
    int32_t v75;
    Num r76;
    int32_t v13;
    Num r141;
    Num r142;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v151;
    Num r90;
    Num r92;
    Num chance;
    Num r93;
    Num r34;
    Num r36;
    int32_t v37;
    Num r103;
    int32_t v40;
    Num r105;
    Num r168;
    Num r51;
    Num r181;
    Num r119;
    Num r58;
    v13 = i32(self + 0x13C);
    if (v13 > 0) i32(self + 0x13C) = v13 - 1;
    v17 = i32(self + 0x118);
    v18 = 0;
    if (v17 != 0) {
        v19 = i32(self + 0x134);
        if (v19 != i32(self + 0x138)) {
            chance = call_f(f_0012F3C8, 0x196BE0, 3, Num(f32(0x3CE788)), Num(f32(0x3CE784)));
            v19 = i32(self + 0x134);
            f32(self + 0x148) = chance;
            i32(self + 0x138) = v19;
        }
        r34 = f32(0x3CE6A4);
        r36 = f32(self + 0x2A8);
        v37 = 0;
        v40 = i32(0x3CE778);
        if (i32(self + 0xF8) != 0 && i32(self + 0x110) == v19) {
            v17 = i32(self + 0x27C);
        } else {
            v37 = 1;
            v17 = i32(self + 0x27C);
        }
        if (v19 != v17) {
            v17 = 0x3D0000;
            if ((v40 != 0 || v37 != 0) && abs(f32(self + 0x128)) < f32(0x3CE7A8) * f32(0x3CE6A0)) {
                r51 = f32(b + 8);
                if (v40 == 0) {
                    r92 = r34 + r36 * (r34 * 0.8f) - r34;
                    r93 = f32(self + 0x12C);
                    v75 = i32(self + 0x98);
                    r103 = r93 + (r51 - r93) * max(0.0f, min((f32(self + 0x124) - r34) / r92, 1.0f));
                    f32(b + 8) = r103;
                    f32(self + 0x11C) = r103;
                    r105 = f32(self + 0x130);
                    f32(b + 0xC) = r105 + (f32(b + 0xC) - r105) * max(0.0f, min((f32(self + 0x124) - r34) / r92, 1.0f));
                } else {
                    r58 = call_f(f_001969D8, 0x196C94, i32(self + 0x220), v19, Num(f32(0x3CE794)));
                    call(f_001978D8, 0x196CA0, self + 0x150, r58);
                    r73 = (f32(self + 0x154) + f32(self + 0x158) + f32(self + 0x15C)) * 0.33333334f;
                    v75 = i32(self + 0x98);
                    if (r73 < 0.0f) {
                        r76 = f32(self + 0x1F4);
                        v18 = 1;
                        if (!(5.3333335f < r76)) goto L196DB0;
                        r90 = r76 + f32(b + 0xC) * r73 - 0.8888889f;
                        f32(b + 8) = r90;
                        f32(self + 0x11C) = r90;
                        f32(b + 0xC) = 0.3f;
                    }
                    v18 = 1;
                }
L196DB0:
                if (v75 != 0) i32(self + 0x13C) = 0x1E;
                v17 = i32(self + 0x13C);
                if (v17 == 0) {
                    v17 = 0x3D0000;
                    if (i32(self + 0x1E8) != 3) {
                        r119 = f32(self + 0x12C);
                        r141 = f32(self + 0x14C);
                        r142 = f32(0x3CE6A0) * (f32(v17 - 0x1880) * 4.0f);
                        if (call(f_0039BD40, 0x196E50, r141) == 0) {
                            v151 = call(f_0039BC30, 0x196E60, r141);
                            if (v151 != 0 && f32(self + 0x1F0) <= f32(self + 0x14C)) {
                                v17 = 0x3F0000 /* "driver: Everything is okay.  Verify completed in %2.1f secon" */;
                                goto L196F38;
                            }
                        }
                        f32(self + 0x14C) = f32(0x3F0FF4);
                        v17 = call(f_0013E2C8, 0x196E9C, i32(self + 0x20C));
                        if (v17 != 1) {
                            r168 = 1.0f + 1.0f;
                        } else {
                            r168 = -1.0f + -1.0f;
                        }
                        if (!(0.0f < f32(self + 0x128) - r168 * 0.305f)) {
                            r181 = 1.0f;
                        } else {
                            r181 = -1.0f;
                        }
                        f32(self + 0x140) = max(-r142, min(f32(self + 0x140) + (max(0.0f, min((r51 - r119 - 13.333333f) * 0.3375f, 9.0f)) + 1.0f) * (r181 * 0.08f), r142));
                    }
                }
            }
        }
L196F38:
        if (v18 != 0) return ret(v17);
    }
    i32(self + 0x150) = 0;
    return ret(v17);
}
DECOMP_PORT(00196B70, kDiffNoResult)

static void decomp_00196F70(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v12 = i32(self + 0x70) + i32(self + 0x98) + 1;
    if (to_int(f32(self + 0x2B4)) < v12) {
        if (call(f_0013E2C8, 0x196FB0, i32(self + 0x20C)) != 0) {
            v12 = i32(self + 0x98);
            if (v12 == 0) return ret(v12);
            v20 = i32(self + 0xB4);
        } else {
            v12 = i32(self + 0x70);
            if (v12 == 0) return ret(v12);
            v20 = i32(self + 0x8C);
        }
        int32_t v26 = i32(v20 * 4 + 0xA8200);
        v12 = 0x14;
        if (v26 != 0) i8(v26 + 0x2C8) = v12;
    }
    return ret(v12);
}
DECOMP_PORT(00196F70, kDiffNoResult)

static void decomp_00197008(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v4;
    int32_t v268;
    int32_t v270;
    Num r21;
    int32_t v22;
    Num r24;
    int32_t v27;
    Num r286;
    Num r33;
    Num r38;
    int32_t v39;
    Num r51;
    Num r60;
    Num r65;
    int32_t v325;
    int32_t v75;
    int32_t v83;
    Num r84;
    Num r97;
    Num r105;
    Num r108;
    Num r109;
    Num r111;
    Num r121;
    int32_t v130;
    int32_t v135;
    int32_t v137;
    Num race_time;
    int32_t v154;
    Num r163;
    Num r165;
    int32_t v171;
    int32_t v174;
    Num r175;
    int32_t v176;
    Num r180;
    Num r200;
    Num r206;
    Num r215;
    Num r228;
    int32_t v248;
    v4 = 0;
    if (i32(i32(self + 0x218) + 0x7C) != 0) f32(self + 0x20) = -abs(f32(self + 0x20));
    r21 = f32(self + 0x20);
    v22 = 1;
    r24 = r21;
    if (r21 < 0.0f) {
        v27 = f32(self + 0x1C) < -1.0f;
    } else {
        v22 = 0;
        v27 = 1.0f < f32(self + 0x1C);
    }
    if (!v27) {
        v75 = i32(0x3CE778);
        r51 = max(-1.0f, min(f32(self + 0x18), 1.0f));
        f32(self + 0x168) = f32(self + 0x1F0);
        if (v75 == 0) {
            v39 = i32(self + 0x224);
            if (!(0.0f < f32(self + 0x1FC))) goto L1971D4;
            f32(self + 0x174) = -1000.0f;
            goto L1971D4;
        }
    } else {
        i32(frame.sp) = 0;
        r33 = f32(frame.sp);
        r38 = 1.0f * f32(self + 0x38) + -r33 * f32(self + 0x3C);
        f32(frame.sp + 4) = 1.0f;
        if (v22 != 0) {
            v39 = i32(self + 0x224);
            r51 = max(-1.0f, min((r38 + f32(v39 + 0x114) * 0.9f) / f32(self + 0x1C4), 1.0f));
            goto L1971D4;
        }
        r51 = r38 / f32(self + 0x1C4);
        if (i32(0x4826F8) != 0) {
            v39 = i32(self + 0x224);
            r60 = f32(v39 + 0x114);
            if (!(0.6f < abs(r51))) goto L1971D4;
            if (r33 < (r51 - r60 * 0.6f) * r51) {
                v4 = 1;
                goto L1971D4;
            }
            r65 = f32(self + 0x11C);
            goto L1971D8;
        }
    }
    v39 = i32(self + 0x224);
L1971D4:
    r65 = f32(self + 0x11C);
L1971D8:
    v83 = v39 + 0x104;
    if (!(r65 == 0.0f)) {
        r84 = min(r65, r24);
        f32(self + 0x20) = r84;
        r21 = r84;
    }
    r97 = f32(v39 + 0x7C) * f32(v39 + 0x104) + f32(v39 + 0x80) * f32(v83 + 4) + f32(v39 + 0x84) * f32(v83 + 8);
    r105 = f32(self + 0x24);
    i32(frame.sp + 0x20) = 1;
    r108 = (r21 - r97 + 0.44444445f) / r105;
    if (!(abs(r21) < 0.1f)) {
        if (abs(r97) < 0.44444445f) {
            r121 = abs(r108);
        } else {
            r121 = abs(r108);
            if ((bits_of(r108) & (int32_t)0x80000000u) != (bits_of(r97) & (int32_t)0x80000000u)) {
                r109 = 0.0f;
                r111 = r121 * 0.084947325f;
                goto L1972E0;
            }
        }
        r111 = 0.0f;
        r109 = r121 * 1.0193679f;
L1972E0:
        v130 = -1;
        if (0.0f < r21) v130 = 1;
        i32(frame.sp + 0x20) = v130;
    } else {
        r109 = 0.0f;
        r111 = 1.0f;
        i32(frame.sp + 0x20) = 0;
    }
    v135 = i32(self + 0x1E8);
    if (0.01f < r111) r109 = 0.0f;
    if (v135 != 1) {
        v154 = u8(self + 0x2C8);
    } else {
        v137 = call(f_001BC2B0, 0x197338);
        if (v137 == i32(i32(self + 0x218))) {
            v135 = i32(self + 0x1E8);
        } else if (i32(self + 0x248) != 0) {
            v135 = i32(self + 0x1E8);
        } else if (!(call_f(f_001BC010, 0x19735C) < 0.5f)) {
            v135 = i32(self + 0x1E8);
        } else {
            race_time = call_f(f_001BC070, 0x197380);
            v135 = i32(self + 0x1E8);
            if (race_time < f32(self + 0x1F0)) r111 = 0.0f;
        }
        v154 = u8(self + 0x2C8);
    }
    if (v154 == 0) {
        v171 = i32(self + 0x288);
    } else {
        i8(self + 0x2C8) = v154 - 1;
        if ((uint32_t)((v154 - 1) & 0xFF) >= (uint32_t)0xB) {
            r163 = 4.4444447f;
            r165 = f32(self + 0x20);
            if (f32(self + 0x2B4) < 2.0f) r163 = 13.333333f;
            if (!(r165 - f32(self + 0x1F4) < r163)) {
                v171 = i32(self + 0x288);
                goto L19740C;
            }
            r109 = 0.0f;
        }
        v171 = i32(self + 0x288);
    }
L19740C:
    v174 = v135 ^ 3;
    if ((v171 & 0x40) != 0) r109 = 0.0f;
    r175 = f32(self + 0x254);
    if (v174 != 0) r111 = max(r175, r111);
    v176 = i32(self + 0x1E0);
    if (v176 == 1) {
        r180 = f32(self + 0x1B4);
        if (8.888889f < f32(self + 0x1F4)) r109 = min(0.2f, r109);
    } else {
        r180 = f32(self + 0x1B4);
        if (v176 == 2) {
            r111 = 0.5f;
            r109 = 0.0f;
        }
    }
    r200 = f32(self + 0x1C0);
    r206 = r180 + max(-0.1f, min(r51 - r180, 0.1f));
    f32(self + 0x254) = r175 * 0.9025f;
    f32(self + 0x1B4) = r206;
    if (r200 < 2.0f && (i32(i32(self + 0x224) + 0x1B80) & (int32_t)0x80000000u) != (bits_of(r206) & (int32_t)0x80000000u)) {
        r215 = r200 + 0.1f;
        f32(self + 0x1C0) = r215;
        r200 = r215;
    }
    r228 = max(-1.0f, min(f32(self + 0x1B4) * (1.0f - max(0.0f, min(r200, 1.0f))), 1.0f));
    f32(self + 0x1B4) = r228;
    call(f_00198930, 0x197550, self, r228);
    call(f_001988F0, 0x19755C, self, Num(0.0f));
    call(f_00192AF0, 0x197568, self, r109);
    call(f_00192B18, 0x197574, self, r111);
    v248 = i32(frame.sp + 0x20);
    if (v248 != 1) {
        call(f_0018AA50, 0x19759C, i32(self + 0x224), v248);
    } else {
        call(f_0018AA30, 0x19758C, i32(self + 0x224));
    }
    call(f_001988E8, 0x1975B0, self, Num(1.0f));
    v268 = i32(frame.sp + 0x20);
    if (i32(0x4826FC) == 0 && v268 == -1) {
        v270 = i32(self + 0x224);
        if (i32(v270 + 0x1BB8) >= 3 && f32(v270 + 0x1B64) < 17.777779f) {
            r286 = max(0.0f, min(r109, 1.0f)) * -17800.0f;
            f32(frame.sp + 0x10) = f32(v270 + 0x7C) * r286;
            f32(frame.sp + 0x14) = f32(v270 + 0x80) * r286;
            f32(frame.sp + 0x18) = f32(v270 + 0x84) * r286;
            call(f_0017B708, 0x197654, v270, frame.sp + 0x10, v270 + 0x88);
            v268 = i32(frame.sp + 0x20);
        }
    }
    if (v268 == 0) {
        v325 = i32(self + 0x288);
    } else {
        if (v4 != 0) {
            if ((i32(self + 0x288) & 0x20) == 0 && i32(0x48270C) == 0) {
                i32(i32(self + 0x224) + 0x1BE4) = 0;
            } else {
                i32(i32(self + 0x224) + 0x1BE4) = 1;
            }
            call(f_00192AF0, 0x1976A8, self, Num(1.0f));
            call(f_00192B18, 0x1976B4, self, Num(0.0f));
            if (4.0f < f32(self + 0x1F4)) call(f_001988F0, 0x1976DC, self, Num(1.0f));
        }
        v325 = i32(self + 0x288);
    }
    if ((v325 & 0x140) != 0) {
        if ((v325 & 0x20) == 0 && i32(0x48270C) == 0) {
            i32(i32(self + 0x224) + 0x1BE4) = 0;
        } else {
            i32(i32(self + 0x224) + 0x1BE4) = 1;
        }
        call(f_001988F0, 0x197724, self, Num(1.0f));
    }
    return ret(call(f_0018AA28, 0x197730));
}
DECOMP_PORT(00197008, kDiffNoResult)

static void decomp_00197758(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v4 = i32(0xC6200);
    i32(self) = 0x3FA990;
    if (v4 > 0) {
        int32_t i = 1;
        if (i32(0xC6000) != self) {
            for (;;) {
                v16 = i * 4;
                if (i >= v4) break;
                ++i;
                if (i32(v16 + 0xC6000) == self) {
                    i32(0xC6200) = v4 - 1;
                    i32(v16 + 0xC6000) = i32(v4 * 4 + 0xC5FFC);
                    break;
                }
            }
        } else {
            i32(0xC6200) = v4 - 1;
            i32(0xC6000) = i32(v4 * 4 + 0xC5FFC);
        }
    }
    return tail(f_001392F0, self, b);
}
DECOMP_PORT(00197758, 0)

static void decomp_001977E8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1977FC, 0x482690);
    Num r10 = f32(0x3F0FF4);
    f32(0x482684) = r10;
    i32(0x48267C) = (int32_t)0xFFFF0000u;
    f32(0x482688) = r10;
    i32(0x482680) = (int32_t)0xFFFF0000u;
    return ret_f(r10, 0x480000);
}
DECOMP_PORT(001977E8, kDiffFloatRet)

static void decomp_00197838(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    // reads register 2 on entry: v21
    Num r7 = f32(b + 8) - f32(c + 8);
    Num r11 = f32(b + 4) - f32(c + 4);
    Num r13 = f32(self + 8);
    Num r14 = f32(b) - f32(c);
    Num r15 = f32(self + 4);
    Num r16 = f32(self);
    f32(frame.sp + 4) = r11;
    f32(frame.sp) = r14;
    f32(frame.sp + 8) = r7;
    return ret_f(r16 * r14 + r15 * r11 + r13 * r7);
}
DECOMP_PORT(00197838, kDiffFloatRet | kDiffNoResult)

static void decomp_00197890(void) {
    const int32_t self = arg(0);
    i32(self) = 0x3FA990;
    int32_t v6 = i32(0xC6200);
    i32(v6 * 4 + 0xC6000) = self;
    i32(0xC6200) = v6 + 1;
    return ret(self);
}
DECOMP_PORT(00197890, kDiffNoResult)

static void decomp_001978C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001978C8, 0)

static void decomp_001978D0(void) {
    return ret(0);
}
DECOMP_PORT(001978D0, 0)

static void decomp_001978D8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v3;
    if (i32(self) != 0) {
        v3 = self + 8;
    } else {
        v3 = self + 8;
        i32(self + 0xC) = 0;
        i32(self + 8) = 0;
        i32(self + 4) = 0;
        i32(self) = 1;
    }
    f32(self + 4) = x0;
    return tail(f_003A5ECC, v3, self + 4, 8);
}
DECOMP_PORT(001978D8, kDiffNoResult)

static void decomp_00197918(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v1 = i32(self + 0x118);
    if (v1 == 0 || !(f32(self + 0x120) < x0)) {
        f32(self + 0x124) = x1;
        f32(self + 0x120) = x0;
        f32(self + 0x128) = f32(b + 4);
        v1 = i32(b + 0x18);
        Num r19 = f32(b + 0x10);
        i32(self + 0x134) = v1;
        i32(self + 0x118) = 1;
        f32(self + 0x12C) = f32(self + 0x1F4) + r19 - 0.8888889f;
    }
    return ret(v1);
}
DECOMP_PORT(00197918, kDiffNoResult)

static void decomp_00197988(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    Num r14 = x1;
    i32(self + 0xFC) = i32(self + 0xFC) + 1;
    int32_t v22 = 1;
    if (i32(self + 0xF8) != 0) {
        if (!(x0 < f32(self + 0xE8))) {
            v22 = 0;
            return ret(v22);
        }
        if (v22 == 0) return ret(v22);
    }
    f32(self + 0xE8) = x0;
    int32_t car = call(f_00179A08, 0x1979FC, b);
    f32(frame.sp) = f32(car + 0x4C);
    f32(frame.sp + 4) = f32(car + 0x54);
    int32_t contest_car = call(f_001BBED0, 0x197A14, b);
    v22 = call_at(i32(i32(contest_car) + 0x18), 0x197A28, contest_car);
    int32_t v44 = v22;
    if (v44 != 0) {
        if (call(f_0013E328, 0x197A3C, i32(self + 0x164)) != 0) r14 = -r14;
        v22 = 1;
        Num r51 = f32(frame.sp);
        Num r53 = f32(frame.sp + 4);
        Num r54 = f32(v44 + 0x40);
        Num r55 = f32(v44 + 0x3C);
        f32(self + 0x10C) = x2;
        i32(self + 0xF8) = 1;
        f32(self + 0xF4) = r14;
        f32(self + 0x100) = (r55 * r51 + r54 * r53) * 1.1f;
        i32(self + 0x110) = b;
        f32(self + 0x104) = f32(self + 0x1FC) + f32(self + 0x200) * x0;
    }
    return ret(v22);
}
DECOMP_PORT(00197988, kDiffNoResult)

static void decomp_00197AC0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v1 = i32(self + 0x1E0);
    if (v1 != 0) {
        v1 = 1;
        if (i32(self + 0x1E8) != 1) {
            Num r9 = f32(self + 0x1E4);
            Num r11 = f32(self + 0x1D8) + 0.008341676f;
            f32(self + 0x1D8) = r11;
            Num r17 = f32(self + 0x40) + f32(self + 0x50) * r9;
            Num r18 = f32(self + 0x44) + f32(self + 0x54) * r9;
            Num r20 = f32(b + 4);
            Num r21 = f32(b);
            f32(frame.sp) = r17;
            f32(frame.sp + 4) = r18;
            f32(frame.sp + 0x10) = r21 + (r17 - r21) * r11;
            f32(frame.sp + 0x14) = r20 + (r18 - r20) * r11;
            v1 = u64(frame.sp + 0x10);
            u64(b) = v1;
        }
    }
    return ret(v1);
}
DECOMP_PORT(00197AC0, kDiffNoResult)

static void decomp_00197B60(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x1CC);
    i32(self + 0x2C4) = 0;
    if (v1 == 0) {
        Num r14 = min(f32(self + 0x1D0) + 0.01f, 1.0f);
        f32(self + 0x1D0) = r14;
        return ret_f(r14, v1);
    }
    Num r6 = f32(self + 0x1D0) * 0.96040004f;
    f32(self + 0x1D0) = r6;
    return ret_f(r6, v1);
}
DECOMP_PORT(00197B60, kDiffFloatRet)

static void decomp_00197BB8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x18C);
    if (v4 == 0) v4 = call(f_00194078, 0x197BD4, self);
    return ret(v4);
}
DECOMP_PORT(00197BB8, 0)

static void decomp_00197BE0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_00195568, 0x197BF0, self));
}
DECOMP_PORT(00197BE0, 0)

static void decomp_00197C00(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x1CC) = 0;
    Num r9 = f32(i32(self + 0x224) + 0x1B64);
    f32(self + 0x1F0) = f32(kRaceClock);
    f32(self + 0x1F4) = r9;
    call(f_00194908, 0x197C30, self);
    int32_t v14 = call(f_00192C60, 0x197C38, self);
    i32(self + 8) = 0;
    return ret(v14);
}
DECOMP_PORT(00197C00, 0)

static void decomp_00197C50(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v16;
    Num r8 = f32(self + 0x1C8);
    if (!(0.0f < r8)) {
        v16 = i32(self + 0x224);
    } else if (!(r8 < f32(self + 0x1F0))) {
        v16 = i32(self + 0x224);
    } else {
        call(f_001926E8, 0x197C98, self);
        i32(self + 0x23C) = 0;
        v16 = i32(self + 0x224);
    }
    int32_t v17 = i32(v16 + 0x1BA8);
    if ((call(f_001767A8, 0x197CA8) & 0x800) != 0 && v17 == 2 && i32(self + 0x264) == 0) i32(self + 0x23C) = 0;
    int32_t v26 = call(f_001740F8, 0x197CD0, i32(self + 0x220));
    if (v26 != 0) i32(self + 0x23C) = 0;
    i32(self + 0x264) = v17;
    return ret(v26);
}
DECOMP_PORT(00197C50, 0)

static void decomp_00197CF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00197CF0, 0)

static void decomp_00197CF8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = i32(i32(self + 0x224) + 0x1C08);
    int32_t v11 = i32(i32(self + 0x218) + 0x74);
    Num r12 = f32(i32(v8 + 0x2C) + 0x18);
    i32(self + 0x160) = v8;
    f32(self + 0x284) = r12;
    int32_t v13 = call(f_00138E90, 0x197D30, i32(self + 0x220), v11);
    i32(self + 0x280) = v13;
    return ret(v13);
}
DECOMP_PORT(00197CF8, kDiffNoResult)

static void decomp_00197D48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00197D48, 0)

static void decomp_00197D50(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(i32(self + 0x218));
    if (v3 != i32(self + 0x250)) i32(self + 0x250) = v3;
    return ret(v3);
}
DECOMP_PORT(00197D50, 0)

static void decomp_00197D70(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v6
    Num r5 = f32(self + 0x1C0) * 0.9409f;
    f32(self + 0x1C0) = r5;
    return ret_f(r5);
}
DECOMP_PORT(00197D70, kDiffFloatRet)

static void decomp_00197D90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00197D90, 0)

static void decomp_00197D98(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v22;
    if (i32(i32(self + 0x224) + 0x1E0) != 0x50 && i32(0x4826F8) == 0) {
        int32_t v13 = i32(self + 0x218);
        if (i32(v13 + 0x50) != 3) {
            v22 = 0;
        } else {
            v22 = 0;
            if (5.0f < f32(self + 0x1F0) - f32(v13 + 0x18)) {
                int32_t v23 = call(f_00176768, 0x197E14);
                v22 = 0;
                if (i32(v23 + 0x14) == 0x82118) {
                    i32(self + 0x1DC) = 1;
                    v22 = 1;
                }
            }
        }
    } else {
        v22 = 0;
    }
    return ret(v22);
}
DECOMP_PORT(00197D98, 0)

static void decomp_00197E50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v21
    Num r12;
    Num r3 = f32(self + 0x26C);
    if (!(f32(self + 0x1F8) - 1.0f < abs(r3))) {
        r12 = f32(self + 0x50);
    } else {
        Num r11 = r3 * 0.9f;
        f32(self + 0x26C) = r11;
        r3 = r11;
        r12 = f32(self + 0x50);
    }
    f32(b) = f32(self + 0x40) + r12 * r3;
    Num r19 = f32(self + 0x54) * r3;
    f32(b + 4) = f32(self + 0x44) + r19;
    return ret_f(r19);
}
DECOMP_PORT(00197E50, kDiffFloatRet)

static void decomp_00197EC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3;
    uint64_t v5;
    Num r37;
    Num r7;
    Num r8;
    Num r41;
    Num r42;
    Num r23;
    Num r26;
    r3 = f32(b + 8);
    v5 = u64(self + 0x48);
    u64(b) = u64(self + 0x40);
    u64(b + 8) = v5;
    r7 = f32(self + 0x1FC);
    r8 = f32(self + 0x274);
    if ((bits_of(r8) & (int32_t)0x80000000u) != (bits_of(r7) & (int32_t)0x80000000u)) {
        r23 = f32(0x3CE6A0);
        if (!(f32(self + 0x1F0) - f32(self + 0x174) < 0.5f)) goto L197F7C;
        r26 = -1.0f;
        if (!(0.0f < r7)) {
            f32(self + 0x274) = r26;
        } else {
            r26 = 1.0f;
            f32(self + 0x274) = 1.0f;
        }
        r8 = r26;
    }
    r23 = f32(0x3CE6A0);
L197F7C:
    r37 = f32(self + 0x278) + r8 * (f32(self + 0x208) - r23 * 0.5f);
    f32(b) = f32(self + 0x40) + f32(self + 0x50) * r37;
    r41 = f32(self + 0x44);
    r42 = f32(self + 0x54) * r37;
    f32(b + 8) = r3;
    f32(b + 4) = r41 + r42;
    return ret_f(r42, 0x3D0000);
}
DECOMP_PORT(00197EC0, kDiffFloatRet)

static void decomp_00197FC8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v5;
    Num r7;
    call(f_0015F310, 0x197FD8, i32(self + 0x220));
    v5 = result();
    r7 = result_f();
    return ret_f(r7, v5);
}
DECOMP_PORT(00197FC8, kDiffFloatRet)

static void decomp_00197FE8(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    Num r1 = f32(c + 4);
    Num r6 = f32(c);
    Num r7 = f32(d);
    f32(frame.sp + 4) = r1 + (f32(d + 4) - r1) * x0;
    f32(frame.sp) = r6 + (r7 - r6) * x0;
    uint64_t v15 = u64(frame.sp);
    u64(b) = v15;
    Num r17 = f32(c + 8);
    Num r20 = (f32(d + 8) - r17) * x0;
    f32(b + 8) = r17 + r20;
    return ret_f(r20, v15);
}
DECOMP_PORT(00197FE8, kDiffFloatRet)

static void decomp_00198050(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r7 = f32(kRaceClock);
    i32(self + 0x1CC) = 0;
    Num r9 = f32(i32(self + 0x224) + 0x1B64);
    f32(self + 0x1F0) = r7;
    f32(self + 0x1F4) = r9;
    call(f_00194908, 0x198080, self);
    int32_t v14 = call(f_00192C60, 0x198088, self);
    i32(self + 8) = 0;
    return ret(v14);
}
DECOMP_PORT(00198050, 0)

static void decomp_001980A0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    Num r24;
    Num r32;
    int32_t v12;
    int32_t v15;
    v12 = c;
    if (i32(i32(self + 0x224) + 0x1E0) != 0x50) {
        v15 = 1;
        if (i32(self + 0x248) != 0) {
            if (v12 != v15) return ret(v15);
            v15 = i32(self + 0x1E0);
            if (v15 != 0) return ret(v15);
            r24 = f32(0x3CE6A0);
            goto L198144;
        }
    } else if (v12 != 2) {
        v15 = i32(self + 0x218);
        if (i32(v15 + 0x50) != 3) return ret(v15);
        v15 = i32(self + 0x1E0);
        goto L198128;
    }
    v15 = i32(self + 0x1E0);
L198128:
    if (v15 != 0) return ret(v15);
    r24 = f32(0x3CE6A0);
    v12 = 1;
L198144:
    i32(self + 0x1E0) = v12;
    r32 = f32(self + 0x208) + r24 * 0.5f;
    v15 = call(f_0013E2C8, 0x19815C, i32(self + 0x20C));
    if (v15 == v12) r32 = -r32;
    f32(self + 0x1E4) = r32;
    return ret(v15);
}
DECOMP_PORT(001980A0, 0)

static void decomp_00198180(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x1E0);
    if (v8 == 0) {
        Num r13 = f32(0x3CE6A0);
        i32(self + 0x1E0) = 1;
        Num r18 = f32(self + 0x208) + r13 * 0.5f;
        v8 = call(f_0013E2C8, 0x1981D0, i32(self + 0x20C));
        if (v8 == 1) r18 = -r18;
        f32(self + 0x1E4) = r18;
    }
    return ret(v8);
}
DECOMP_PORT(00198180, 0)

static void decomp_001981F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v9;
    Num r25;
    Num r15;
    v8 = i32(self + 0x288) & 0x10;
    v9 = 1;
    if (v8 == 0) {
        v8 = i32(self + 0x164);
        if (!(6.6666665f < f32(v8 + 0x50))) {
            v9 = 0;
            r15 = f32(self + 0x16C);
        } else {
            r15 = f32(self + 0x16C);
            if (v9 != 0) goto L198298;
        }
        v8 = 0x480000;
        if (!(f32(0x482710) <= r15)) goto L198274;
        v8 = call(f_001B63E8, 0x19826C, i32(self + 0x220), i32(self + 0x224));
        i32(self + 0x16C) = 0;
    }
    r15 = f32(self + 0x16C);
L198274:
    if (v9 == 0) {
        r25 = r15 + 4.2375712f;
        f32(self + 0x16C) = r25;
        return ret_f(r25, v8);
    }
L198298:
    r25 = r15 - 4.2375712f;
    f32(self + 0x16C) = max(0.0f, r25);
    return ret_f(r25, v8);
}
DECOMP_PORT(001981F8, kDiffFloatRet)

static void decomp_001982D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001982D0, kDiffNoResult)

static void decomp_001982D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001982D8, kDiffNoResult)

static void decomp_001982E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6;
    if ((i32(self + 0x288) & 0x20) != 0) {
        v6 = i32(self + 0x224);
    } else if (b != 0) {
        v6 = i32(self + 0x224);
    } else {
        if (i32(0x48270C) == 0) {
            int32_t v7 = i32(self + 0x224);
            i32(v7 + 0x1BE4) = 0;
            return ret(v7);
        }
        v6 = i32(self + 0x224);
    }
    i32(v6 + 0x1BE4) = 1;
    return ret(1);
}
DECOMP_PORT(001982E0, kDiffNoResult)

static void decomp_00198320(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r8 = f32(self + 0x1B4);
    Num r14 = f32(self + 0x1C0);
    Num r20 = r8 + max(-0.1f, min(x0 - r8, 0.1f));
    f32(self + 0x1B4) = r20;
    if (r14 < 2.0f && (i32(i32(self + 0x224) + 0x1B80) & (int32_t)0x80000000u) != (bits_of(r20) & (int32_t)0x80000000u)) {
        Num r28 = r14 + 0.1f;
        f32(self + 0x1C0) = r28;
        r14 = r28;
    }
    Num r41 = max(-1.0f, min(f32(self + 0x1B4) * (1.0f - max(0.0f, min(r14, 1.0f))), 1.0f));
    f32(self + 0x1B4) = r41;
    return ret(call(f_00198930, 0x1983E0, self, r41));
}
DECOMP_PORT(00198320, 0)

static void decomp_001983F0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v17
    Num r1 = f32(self + 0x1F0);
    Num r2 = f32(self + 0x174);
    if (!(12.0f < r1 - r2)) {
        Num r22 = min(r2 + 0.2f, r1);
        f32(self + 0x174) = r22;
        return ret_f(r22);
    }
    Num r11 = -1.0f;
    f32(self + 0x174) = r1;
    if (0.0f < f32(self + 0x1FC)) r11 = 1.0f;
    f32(self + 0x274) = r11;
    Num r16 = r1 - 11.8f;
    f32(self + 0x278) = 0.0f;
    f32(self + 0x174) = r16;
    return ret_f(r16);
}
DECOMP_PORT(001983F0, kDiffFloatRet)

static void decomp_00198480(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v8
    Num r6 = -1.0f;
    f32(self + 0x174) = f32(self + 0x1F0);
    if (0.0f < f32(self + 0x1FC)) r6 = 1.0f;
    f32(self + 0x278) = 0.0f;
    f32(self + 0x274) = r6;
    return ret_f(r6);
}
DECOMP_PORT(00198480, kDiffFloatRet)

static void decomp_001984B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001984B8, kDiffNoResult)

static void decomp_001984C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_001926E8, 0x1984D4, self);
    i32(self + 0x23C) = 0;
    return ret(v6);
}
DECOMP_PORT(001984C0, 0)

static void decomp_001984E8(void) {
    const int32_t self = arg(0);
    i32(self + 0x23C) = 1;
    f32(self + 0x1C8) = -1.0f;
    return ret(1);
}
DECOMP_PORT(001984E8, 0)

static void decomp_00198500(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x238) = 0;
    return;
}
DECOMP_PORT(00198500, 0)

static void decomp_00198508(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    int32_t v9;
    int32_t v4 = u8(b);
    if (v4 == 0) {
        v9 = 1;
    } else if (v4 == 1) {
        v9 = 0x18;
    } else {
        v9 = 0;
        if (i32(0x482568) == 0) {
            i32(0x482568) = 1;
            call(f_00331E48, 0x198548, 0x3FA630, 0x3FA638 /* "AIDriver: Unrecognized ReplayPacket...trying compatibility." */, 1);
            v9 = 0;
        }
    }
    return ret(v9);
}
DECOMP_PORT(00198508, 0)

static void decomp_00198570(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i8(b) = 0;
    return ret(call_at(i32(i32(self) + 0x20), 0x198590, self, b));
}
DECOMP_PORT(00198570, 0)

static void decomp_001985A0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t e = arg(4);
    int32_t v4 = i32(0x3C4190);
    int32_t v12 = v4 & 1;
    if (v12 != 0) {
        v12 = v4 & 0x20;
        if (v12 != 0 && e != 0) {
            v12 = 0x50434152;
            if (i32(e + 0xC) == 0x50434152) {
                Num r24 = f32(b + 8);
                Num r25 = f32(b);
                Num r26 = f32(b + 4);
                Num r32 = r25 * r25 + r26 * r26 + r24 * r24;
                if (562500.0f < r32) {
                    int32_t v34 = i32(e + 0x1DC);
                    v12 = i32(self + 0x27C);
                    if (v12 != v34) {
                        i32(self + 0x27C) = v34;
                    } else {
                        int32_t car = call(f_00179A08, 0x198650, v34);
                        f32(frame.sp + 8) = 500.0f;
                        f32(frame.sp) = 500.0f;
                        f32(frame.sp + 4) = max(5000.0f, r32 * 0.0002f + 2000.0f);
                        call(f_0017B818, 0x1986A8, car, frame.sp, c, Num(1.0f));
                        v12 = -1;
                        i32(self + 0x27C) = -1;
                    }
                }
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(001985A0, 0)

static void decomp_001986C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r1 = f32(b + 4);
    Num r4 = f32(b);
    int32_t v6 = i32(self + 0x224);
    i32(frame.sp + 4) = 0;
    f32(frame.sp) = r4;
    f32(frame.sp + 8) = r1;
    Num r9 = f32(v6 + 0x5C);
    f32(frame.sp + 4) = r9;
    Num r11 = r4 - f32(v6 + 0x58);
    f32(frame.sp) = r11;
    Num r13 = r9 - f32(v6 + 0x5C);
    f32(frame.sp + 4) = r13;
    Num r15 = r1 - f32(v6 + 0x60);
    f32(frame.sp + 8) = r15;
    Num r21 = r11 * f32(v6 + 0x34) + r13 * f32(v6 + 0x38) + r15 * f32(v6 + 0x3C);
    Num r30 = f32(v6 + 0x50);
    Num r33 = r11 * f32(v6 + 0x4C) + r13 * r30 + r15 * f32(v6 + 0x54);
    f32(frame.sp + 4) = r11 * f32(v6 + 0x40) + r13 * f32(v6 + 0x44) + r15 * f32(v6 + 0x48);
    f32(b + 4) = r33;
    f32(b) = r21;
    f32(frame.sp) = r21;
    f32(frame.sp + 8) = r33;
    return ret_f(r30, v6 + 0x34);
}
DECOMP_PORT(001986C8, kDiffFloatRet)

static void decomp_00198780(void) {
    const int32_t b = arg(1);
    int32_t v5 = i32(b * 4 + 0xA8200);
    int32_t v6 = 0;
    if (v5 != 0) v6 = i32(v5 + 0x2C0);
    return ret(v6);
}
DECOMP_PORT(00198780, 0)

static void decomp_001987A8(void) {
    const int32_t b = arg(1);
    int32_t v3 = 0xA8200;
    int32_t v5 = i32(b * 4 + 0xA8200);
    if (v5 != 0) {
        v3 = i32(v5 + 0x2C4) + 1;
        i32(v5 + 0x2C4) = v3;
    }
    return ret(v3);
}
DECOMP_PORT(001987A8, 0)

static void decomp_001987D8(void) {
    const int32_t b = arg(1);
    int32_t v5 = i32(b * 4 + 0xA8200);
    if (v5 != 0) i8(v5 + 0x2C8) = 0x14;
    return ret(0x14);
}
DECOMP_PORT(001987D8, 0)

static void decomp_00198800(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (u8(self + 0x2B8) != (b & 0xFF)) return ret(0);
    i8(self + 0x2B8) = 0xFF;
    return ret(1);
}
DECOMP_PORT(00198800, 0)

static void decomp_00198828(void) {
    const int32_t b = arg(1);
    int32_t v5 = i32(b * 4 + 0xA8200);
    if (v5 != 0 && i32(v5 + 0x238) != 0) return ret(i32(v5 + 0x2BC));
    return ret(0);
}
DECOMP_PORT(00198828, 0)

static void decomp_00198860(void) {
    const int32_t self = arg(0);
    return tail(f_003A5FD0, self, 0, 0x14);
}
DECOMP_PORT(00198860, kDiffNoResult)

static void decomp_00198870(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x1E4));
}
DECOMP_PORT(00198870, kDiffFloatRet)

static void decomp_00198878(void) {
    const int32_t self = arg(0);
    return tail(f_001980A0, self, kKeep, 0);
}
DECOMP_PORT(00198878, 0)

static void decomp_00198888(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = -0.01f;
    Num r5 = f32(self + 0x1D4);
    if (b == 1) r3 = 0.01f;
    Num r13 = min(r5 + r3, 1.0f);
    f32(self + 0x1D4) = max(0.0f, r13);
    return ret_f(r13, 1);
}
DECOMP_PORT(00198888, kDiffFloatRet)

static void decomp_001988D8(void) {
    const int32_t self = arg(0);
    i32(self + 0x1CC) = 1;
    return ret(1);
}
DECOMP_PORT(001988D8, 0)

static void decomp_001988E8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    return tail(f_0018AA60, i32(self + 0x224), x0);
}
DECOMP_PORT(001988E8, kDiffNoResult)

static void decomp_001988F0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    return tail(f_0018AA58, i32(self + 0x224), x0);
}
DECOMP_PORT(001988F0, kDiffNoResult)

static void decomp_001988F8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x224);
    return ret_f(f32(v1 + 0x1B84), v1);
}
DECOMP_PORT(001988F8, kDiffFloatRet)

static void decomp_00198908(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x224);
    return ret_f(f32(v1 + 0x1B74), v1);
}
DECOMP_PORT(00198908, kDiffFloatRet)

static void decomp_00198918(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    return tail(f_0018AA70, i32(self + 0x224), x0);
}
DECOMP_PORT(00198918, kDiffNoResult)

static void decomp_00198920(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x224);
    return ret_f(f32(v1 + 0x1B80), v1);
}
DECOMP_PORT(00198920, kDiffFloatRet)

static void decomp_00198930(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    return tail(f_0018AA78, i32(self + 0x224), x0);
}
DECOMP_PORT(00198930, 0)

static void decomp_00198938(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    return tail(f_0018AA68, i32(self + 0x224), x0);
}
DECOMP_PORT(00198938, kDiffNoResult)

static void decomp_00198940(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x18C);
    if (v1 != 1) {
        if (i32(self + 0x190) == 2) i32(self + 0x190) = v1;
        i32(self + 0x18C) = 1;
        f32(self + 0x194) = f32(self + 0x1F0);
    }
    return ret(2);
}
DECOMP_PORT(00198940, 0)

static void decomp_00198970(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x190);
    i32(self + 0x190) = 2;
    i32(self + 0x18C) = v1;
    return ret(2);
}
DECOMP_PORT(00198970, 0)

static void decomp_00198988(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x18C);
    i32(self + 0x18C) = b;
    i32(self + 0x190) = v1;
    return ret(v1);
}
DECOMP_PORT(00198988, 0)

static void decomp_00198998(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 0x224) + 0x1E0) == 0x50);
}
DECOMP_PORT(00198998, 0)

static void decomp_001989B0(void) {
    const int32_t self = arg(0);
    Num r3 = f32(i32(self + 0x224) + 0x44);
    int32_t v5 = 1;
    if (!(r3 < 0.0f)) v5 = 0;
    return ret_f(r3, v5);
}
DECOMP_PORT(001989B0, kDiffFloatRet)

static void decomp_001989D8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x1E8);
    int32_t v2 = 0;
    if (v1 == 0 || v1 == 3) v2 = 1;
    return ret(v2);
}
DECOMP_PORT(001989D8, 0)

static void decomp_00198A00(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1E8) == 3);
}
DECOMP_PORT(00198A00, 0)

static void decomp_00198A10(void) {
    Frame frame(0x10);
    return ret(call(f_00176798, 0x198A20) == 0);
}
DECOMP_PORT(00198A10, 0)

static void decomp_00198A30(void) {
    const int32_t self = arg(0);
    return ret((int32_t)((uint32_t)~i32(i32(self + 0x224) + 0x248) >> 0x1F));
}
DECOMP_PORT(00198A30, 0)

static void decomp_00198A48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_001BC2B0, 0x198A5C);
    return ret(v6 - i32(i32(self + 0x218)));
}
DECOMP_PORT(00198A48, 0)

static void decomp_00198A78(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00198A78, 0)

static void decomp_00198A80(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00198A80, 0)

static void decomp_00198A88(void) {
    const int32_t self = arg(0);
    return ret((i32(i32(self + 0x164) + 0x28) >> 9) & 1);
}
DECOMP_PORT(00198A88, 0)

static void decomp_00198AA0(void) {
    const int32_t self = arg(0);
    return ret(self + 0x20C);
}
DECOMP_PORT(00198AA0, 0)

static void decomp_00198AA8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    f32(self + 0x20) = x0;
    i32(self + 0x24) = 0;
    i32(self) = 0;
    return;
}
DECOMP_PORT(00198AA8, kDiffNoResult)

static void decomp_00198AB8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x224);
    return ret_f(f32(v1 + 0x7C) * f32(v1 + 0x104) + f32(v1 + 0x80) * f32(v1 + 0x108) + f32(v1 + 0x84) * f32(v1 + 0x10C), v1);
}
DECOMP_PORT(00198AB8, kDiffFloatRet)

static void decomp_00198AF0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x224) + 0x104);
}
DECOMP_PORT(00198AF0, 0)

static void decomp_00198B00(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x224) + 0x34);
}
DECOMP_PORT(00198B00, 0)

static void decomp_00198B10(void) {
    const int32_t self = arg(0);
    return tail(f_001984C0, self);
}
DECOMP_PORT(00198B10, 0)

static void decomp_00198B18(void) {
    const int32_t self = arg(0);
    return ret(~i32(self + 0x27C) != 0);
}
DECOMP_PORT(00198B18, 0)

static void decomp_00198B28(void) {
    const int32_t self = arg(0);
    return ret(self + 0x25C);
}
DECOMP_PORT(00198B28, 0)

static void decomp_00198B30(void) {
    return tail(f_00198A78);
}
DECOMP_PORT(00198B30, 0)

static void decomp_00198B38(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x244));
}
DECOMP_PORT(00198B38, 0)

static void decomp_00198B40(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1E8) == 1);
}
DECOMP_PORT(00198B40, 0)

static void decomp_00198B50(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x238));
}
DECOMP_PORT(00198B50, 0)

static void decomp_00198B58(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x23C));
}
DECOMP_PORT(00198B58, 0)

static void decomp_00198B60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00198B60, 0)

static void decomp_00198B68(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x1E0) = 0;
    return;
}
DECOMP_PORT(00198B68, 0)

static void decomp_00198B70(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1E0) != 0);
}
DECOMP_PORT(00198B70, 0)

static void decomp_00198B80(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x280));
}
DECOMP_PORT(00198B80, 0)

static void decomp_00198B88(void) {
    const int32_t self = arg(0);
    return tail(f_001980A0, self, kKeep, 2);
}
DECOMP_PORT(00198B88, 0)

static void decomp_00198B98(void) {
    const int32_t self = arg(0);
    return tail(f_001926E8, self);
}
DECOMP_PORT(00198B98, 0)

static void decomp_00198BA0(void) {
    const int32_t self = arg(0);
    i32(self + 0x244) = 1;
    return ret(1);
}
DECOMP_PORT(00198BA0, 0)

static void decomp_00198BB0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    i32(frame.sp) = 0;
    f32(frame.sp + 8) = 13349.999f;
    i32(frame.sp + 4) = 0;
    int32_t v9 = call(f_00198B00, 0x198BDC, self);
    i32(frame.sp + 0x24) = 0;
    f32(frame.sp + 0x20) = 10.0f;
    i32(frame.sp + 0x28) = 0;
    int32_t v20 = i32(self + 0x224);
    f32(frame.sp + 0x10) = f32(v9 + 0x24) + 10.0f;
    f32(frame.sp + 0x14) = f32(v9 + 0x28);
    f32(frame.sp + 0x18) = f32(v9 + 0x2C);
    return ret(call(f_0017B818, 0x198C28, v20, frame.sp, frame.sp + 0x10, Num(1.0f)));
}
DECOMP_PORT(00198BB0, 0)

static void decomp_00198C38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001392F0, self, b);
}
DECOMP_PORT(00198C38, 0)

static void decomp_00198C40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 0x10) + b * i32(self + 0xC));
}
DECOMP_PORT(00198C40, 0)

static void decomp_00198C58(void) {
    return ret(0);
}
DECOMP_PORT(00198C58, 0)

static void decomp_00198C60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00198C60, 0)

static void decomp_00198C68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00198C68, 0)

static void decomp_00198C70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00198C70, 0)

static void decomp_00198C78(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00198C78, 0)

static void decomp_00198C80(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00198C80, 0)

static void decomp_00198C88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00198C88, 0)

static void decomp_00198C90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00198C90, 0)

static void decomp_00198C98(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00198C98, 0)

static void decomp_00198CA0(void) {
    return ret(0);
}
DECOMP_PORT(00198CA0, 0)

static void decomp_00198CA8(void) {
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    // reads register 2 on entry: v2
    i32(e) = 0;
    i32(d) = 0;
    return;
}
DECOMP_PORT(00198CA8, 0)

static void decomp_00198CB8(void) {
    return ret(0);
}
DECOMP_PORT(00198CB8, 0)

static void decomp_00198CC0(void) {
    return ret(0);
}
DECOMP_PORT(00198CC0, 0)

static void decomp_00198CC8(void) {
    return ret(0);
}
DECOMP_PORT(00198CC8, 0)

static void decomp_00198CD0(void) {
    return tail(f_00331DF0, 0x3FA5E0 /* "idriver: SetCar not overridden" */);
}
DECOMP_PORT(00198CD0, 0)

static void decomp_00198CE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F3018;
    if ((b & 1) == 0) return ret(0x3F3018);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00198CE0, 0)

static void decomp_00198D08(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(00198D08, 0)
