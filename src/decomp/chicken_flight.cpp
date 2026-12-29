// The chicken: its flight, its rain and what is left after it bursts.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0012E870(void), f_0012F3C8(void), f_00176768(void), f_00178DB0(void), f_00179A08(void), f_0017AF58(void), f_0017AF80(void);
void f_0017B050(void), f_0017B470(void), f_0017B530(void), f_0017DA48(void), f_0017DDB0(void), f_0017DE30(void), f_0017E4D8(void);
void f_001A1668(void), f_001BBEE8(void), f_00212600(void), f_00212778(void), f_002277D8(void), f_00238440(void);
}

using namespace decomp_lang;

static void decomp_0017E968(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v25;
    int32_t v33;
    int32_t v41;
    i32(self + 0x1DC) = 0x3F9528;
    i32(self + 0x98) = 0x3F9538;
    call(f_0017DDB0, 0x17E9A0, self + 0x1DC);
    int32_t v17 = i32(self + 0x218);
    if (v17 == 0) {
        v25 = i32(self + 0x214);
    } else {
        call_at(i32(i32(v17 + 0x80) + 8), 0x17E9BC, v17, 3);
        v25 = i32(self + 0x214);
    }
    if (v25 == 0) {
        v33 = i32(self + 0x210);
    } else {
        call_at(i32(i32(v25 + 0x80) + 8), 0x17E9D8, v25, 3);
        v33 = i32(self + 0x210);
    }
    if (v33 == 0) {
        v41 = self;
    } else {
        call_at(i32(i32(v33 + 0x80) + 8), 0x17E9F4, v33, 3);
        v41 = self;
    }
    return tail(frame, f_0017DA48, v41, b);
}
DECOMP_PORT(0017E968, 0)

// ChickenWeaponInit
static void decomp_0017EA10(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0017B470, 0x17EA5C, self, b);
    Num r24 = f32(b + 0x24);
    Num r25 = f32(b + 0x28);
    int32_t v29 = i32(b + 0x18);
    Num r32 = f32(b + 0x20);
    Num r36 = f32(b + 0x2C);
    i32(self + 0x1E8) = v29;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    int32_t v39 = call(f_00178DB0, 0x17EAAC);
    int32_t v48 = i32(i32(v39 + 0x2C) + 0x20);
    Num r50 = f32(v48);
    i32(frame.sp + 0x24) = 0;
    f32(frame.sp + 0x20) = r50;
    Num r52 = f32(v48 + 4);
    f32(frame.sp + 0x24) = to_float(v29 * 2) + -1000.0f;
    f32(frame.sp + 0x28) = r52;
    u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
    i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
    call(f_0017AF58, 0x17EB0C, self, frame.sp + 0x10);
    i32(self + 0x1F0) = i32(b + 0x30);
    int32_t v63 = i32(b + 0x3C);
    u64(self + 0x21C) = u64(b + 0x34);
    i32(self + 0x224) = v63;
    int32_t v65 = call(f_0012E870, 0x17EB3C, 0x50, 0x3F94B8 /* "ball-volume" */);
    int32_t v75 = call(f_001A1668, 0x17EB5C, v65, self + 0x64, frame.sp, self, Num(r25 * r25 * (r24 * 175.19684f)), r36, Num(r32 * 0.0254f));
    call_at(i32(i32(v75 + 0x1C) + 0x2C), 0x17EB74, v75, 0x6E);
    call(f_0017B050, 0x17EB80, self, v75);
    i32(self + 0x1EC) = 1;
    i32(self + 0x1D4) = 1;
    i32(self + 0x1D8) = 0;
    i32(self + 0x1F4) = 0;
    call(f_0017DE30, 0x17EBA0, self + 0x1DC, i32(self + 0x1E8), 0);
    u64(self + 0x1F8) = u64(self + 0x88);
    i32(self + 0x200) = i32(self + 0x90);
    u64(self + 0x204) = u64(self + 0x88);
    i32(self + 0x20C) = i32(self + 0x90);
    i32(self + 0x210) = call(f_00238440, 0x17EBE8, 0x3F94C8 /* "chkstart.sfx" */, 5, self + 0x104, self + 0x1F8);
    i32(self + 0x214) = call(f_00238440, 0x17EC04, 0x3F94D8 /* "chkroll.sfx" */, 8, self + 0x104, self + 0x88);
    int32_t v123 = call(f_00238440, 0x17EC20, 0x3F94E8 /* "explode.sfx" */, 5, self + 0x104, self + 0x204);
    i32(self + 0x218) = v123;
    return ret(v123);
}
DECOMP_PORT(0017EA10, 0)

static void decomp_0017EC58(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    Num r257;
    Num r258;
    Num r259;
    int32_t driver;
    Num r278;
    int32_t v23;
    int32_t v29;
    int32_t v35;
    int32_t v37;
    int32_t v38;
    int32_t car;
    Num r42;
    Num r53;
    Num r57;
    Num chance;
    int32_t v321;
    int32_t v322;
    Num chance2;
    Num r76;
    Num r77;
    int32_t v81;
    int32_t v82;
    int32_t v83;
    Num r332;
    int32_t driver2;
    Num r333;
    Num r334;
    Num r335;
    Num r336;
    Num r337;
    int32_t v92;
    Num r355;
    Num chance3;
    int32_t v105;
    Num r106;
    int32_t v107;
    Num r363;
    Num r365;
    int32_t v110;
    Num r111;
    int32_t v112;
    int32_t v113;
    Num r367;
    int32_t v115;
    Num r372;
    int32_t v117;
    Num r118;
    int32_t v119;
    int32_t v120;
    int32_t v122;
    int32_t v383;
    Num r129;
    int32_t v388;
    Num chance4;
    Num r136;
    int32_t v137;
    int32_t v138;
    Num r139;
    Num r144;
    int32_t v146;
    Num r150;
    int32_t v151;
    Num r152;
    Num r156;
    Num r157;
    Num r164;
    Num r167;
    Num r170;
    Num r171;
    Num r176;
    int32_t v190;
    Num r193;
    int32_t v194;
    int32_t v195;
    Num r196;
    Num r201;
    int32_t v204;
    Num r208;
    int32_t v209;
    Num r210;
    Num r215;
    Num r220;
    Num r221;
    Num r224;
    Num r227;
    int32_t v239;
    int32_t car2;
    Num r245;
    int32_t v249;
    driver = call(f_001BBEE8, 0x17EC94, i32(self + 0x1E8));
    v23 = call_at(i32(i32(driver) + 0x10), 0x17ECA8, driver);
    if (i32(v23 + 0x50) == 0) {
        v29 = call(f_00176768, 0x17ECBC);
        v35 = self + 0x110;
        if ((i32(v29 + 0x14) & 0x8000000) == 0) {
            driver2 = call(f_001BBEE8, 0x17EDA4, i32(self + 0x1E8));
            v92 = call_at(i32(i32(driver2) + 0x18), 0x17EDB8, driver2);
            chance3 = call_f(f_0012F3C8, 0x17EDD4, 4, Num(50.0f), Num(80.0f));
            v105 = i32(v92 + 8);
            u64(frame.sp + 0x20) = u64(v92);
            i32(frame.sp + 0x28) = v105;
            r106 = chance3;
            v107 = i32(frame.sp + 0x20);
            v110 = v107;
            if (!(f32(v107 + 0x18) < r106)) {
                r111 = f32(frame.sp + 0x24);
                v81 = frame.sp + 0x20;
                v112 = i32(frame.sp + 0x28);
                v113 = frame.sp + 0x40;
                v35 = self + 0x110;
                v82 = frame.sp + 0x90;
                v37 = self + 0x21C;
                v83 = frame.sp + 0x60;
                v38 = self + 0x104;
            } else {
                r111 = f32(frame.sp + 0x24);
                v81 = frame.sp + 0x20;
                v112 = i32(frame.sp + 0x28);
                v113 = frame.sp + 0x40;
                v35 = self + 0x110;
                v82 = frame.sp + 0x90;
                v37 = self + 0x21C;
                v83 = frame.sp + 0x60;
                v38 = self + 0x104;
                for (;;) {
                    v115 = i32(v110 + 0x14);
                    r106 -= f32(v110 + 0x18);
                    v110 = v115;
                    v117 = f32(v115 + 0x18) < r106;
                    i32(frame.sp + 0x20) = v115;
                    if (!v117) {
                        v107 = v115;
                        break;
                    }
                }
            }
            r118 = f32(v107 + 0x28);
            if (v112 != 0) {
                v119 = i32(v107 + 0x38);
                if (v119 != 0) {
                    v120 = i32(v119);
                    for (;;) {
                        if (v120 != 0) {
                            v119 = i32(v119 + 4);
                        } else {
                            if (i32(v119 + 8) == v112) {
                                v122 = i32(v119 + 0xC);
                                goto L17EEC4;
                            }
                            v119 = i32(v119 + 4);
                        }
                        if (v119 == 0) {
                            v122 = i32(v107 + 0x14);
                            goto L17EEC4;
                        }
                        v120 = i32(v119);
                    }
                }
            }
            v122 = i32(v107 + 0x14);
L17EEC4:
            r129 = r118 + (f32(v122 + 0x28) - r118) * r111;
            chance4 = call_f(f_0012F3C8, 0x17EEF4, 4, Num(-r129 * 0.5f), Num(r129 * 0.5f));
            r136 = f32(frame.sp + 0x24);
            v137 = i32(frame.sp + 0x20);
            v138 = i32(v137 + 0x14);
            r139 = f32(v137);
            f32(frame.sp) = r139 + (f32(v138) - r139) * r136;
            r144 = f32(v137 + 4);
            v146 = i32(v81);
            f32(frame.sp + 4) = r144 + (f32(v138 + 4) - r144) * r136;
            r150 = f32(v81 + 4);
            v151 = i32(v146 + 0x14);
            r152 = f32(v146 + 8);
            r156 = r152 + (f32(v151 + 8) - r152) * r150;
            f32(v113) = r156;
            r157 = f32(v146 + 0xC);
            r164 = r157 + (f32(v151 + 0xC) - r157) * r150;
            r167 = rsqrt(1.0f, r156 * r156 + r164 * r164);
            f32(v113 + 4) = r164 * r167;
            f32(v113) = r156 * r167;
            r170 = f32(frame.sp + 0x40);
            r171 = f32(frame.sp + 0x44);
            f32(frame.sp + 0x40) = r171;
            f32(frame.sp + 0x44) = -r170;
            r176 = f32(frame.sp) + r171 * chance4;
            f32(frame.sp) = r176;
            f32(frame.sp + 4) = f32(frame.sp + 4) + f32(frame.sp + 0x44) * chance4;
            f32(frame.sp + 0x40) = r176;
            i32(frame.sp + 0x44) = 0;
            f32(frame.sp + 0x48) = f32(frame.sp + 4);
            call(f_00212778, 0x17EFDC, frame.sp + 0x10);
            call(f_002277D8, 0x17EFE4, 1);
            v190 = call(f_00212600, 0x17EFF0, frame.sp + 0x10, frame.sp + 0x40);
            r193 = f32(frame.sp + 0x24);
            if (v190 == 0) {
                v194 = i32(frame.sp + 0x20);
                v195 = i32(v194 + 0x14);
                r196 = f32(v194);
                f32(frame.sp) = r196 + (f32(v195) - r196) * r193;
                r201 = f32(v194 + 4);
                v204 = i32(v81);
                f32(frame.sp + 4) = r201 + (f32(v195 + 4) - r201) * r193;
                r208 = f32(v81 + 4);
                v209 = i32(v204 + 0x14);
                r210 = f32(v204 + 8);
                f32(frame.sp + 0x50) = r210 + (f32(v209 + 8) - r210) * r208;
                r215 = f32(v204 + 0xC);
                r220 = r215 + (f32(v209 + 0xC) - r215) * r208;
                f32(frame.sp + 0x54) = r220;
                r221 = f32(frame.sp + 0x50);
                r224 = rsqrt(1.0f, r221 * r221 + r220 * r220);
                f32(frame.sp + 0x50) = r221 * r224;
                f32(frame.sp + 0x54) = r220 * r224;
                r227 = f32(frame.sp + 0x50);
                f32(frame.sp + 0x50) = f32(frame.sp + 0x54);
                f32(frame.sp + 0x54) = -r227;
                call(f_00212778, 0x17F0AC, frame.sp + 0x10);
            }
            call(f_002277D8, 0x17F0B8, 0);
        } else {
            v37 = self + 0x21C;
            v38 = self + 0x104;
            car = call(f_00179A08, 0x17ECE0, i32(self + 0x1E8));
            r42 = f32(car + 0x104);
            f32(frame.sp + 0x20) = f32(car + 0x88) + (r42 + r42);
            r53 = f32(car + 0x108);
            f32(frame.sp + 0x24) = f32(car + 0x8C) + (r53 + r53);
            r57 = f32(car + 0x10C);
            f32(frame.sp + 0x28) = f32(car + 0x90) + (r57 + r57);
            chance = call_f(f_0012F3C8, 0x17ED3C, 4, Num(-10.0f), Num(10.0f));
            chance2 = call_f(f_0012F3C8, 0x17ED58, 4, Num(-10.0f), Num(10.0f));
            r76 = f32(frame.sp + 0x20) + chance;
            f32(frame.sp + 0x30) = chance;
            r77 = f32(frame.sp + 0x28) + chance2;
            i32(frame.sp + 0x34) = 0;
            f32(frame.sp + 0x38) = chance2;
            f32(frame.sp) = r76;
            f32(frame.sp + 4) = r77;
            f32(frame.sp + 0x20) = r76;
            f32(frame.sp + 0x28) = r77;
            call(f_00212778, 0x17ED8C, frame.sp + 0x10);
            v81 = frame.sp + 0x20;
            v82 = frame.sp + 0x90;
            v83 = frame.sp + 0x60;
        }
        i32(frame.sp + 0x24) = 0;
        f32(frame.sp + 0x20) = 1.0f;
        i32(frame.sp + 0x28) = 0;
        i32(frame.sp + 0x2C) = 0;
        f32(v81 + 0x10) = 1.0f;
        i32(frame.sp + 0x34) = 0;
        i32(frame.sp + 0x38) = 0;
        i32(frame.sp + 0x3C) = 0;
        f32(v81 + 0x20) = 1.0f;
        v239 = i32(self + 0x1E8);
        f32(frame.sp + 0x44) = f32(frame.sp);
        f32(frame.sp + 0x4C) = f32(frame.sp + 4);
        i32(frame.sp + 0x48) = 0;
        car2 = call(f_00179A08, 0x17F100, v239);
        r245 = f32(car2 + 0x8C);
        v249 = i16(frame.sp + 0x10);
        i32(frame.sp + 0x50) = 0;
        i32(frame.sp + 0x54) = 0;
        i32(frame.sp + 0x58) = 0;
        f32(frame.sp + 0x48) = r245 + 60.0f;
        i32(self + 0x110) = 0;
        i32(v35 + 8) = 0;
        i32(v35 + 4) = 0;
        i16(self + 0x94) = v249;
        i32(self + 0x1D8) = 1;
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        u64(frame.sp + 0x78) = u64(frame.sp + 0x38);
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        if (v82 != v37) {
            r278 = f32(self + 0x21C);
            f32(frame.sp + 0x90) = r278 * f32(frame.sp + 0x60) + f32(v37 + 4) * f32(v83 + 0xC) + f32(v37 + 8) * f32(v83 + 0x18);
            f32(frame.sp + 0x94) = r278 * f32(v83 + 4) + f32(v37 + 4) * f32(v83 + 0x10) + f32(v37 + 8) * f32(v83 + 0x1C);
            f32(frame.sp + 0x98) = r278 * f32(v83 + 8) + f32(v37 + 4) * f32(v83 + 0x14) + f32(v37 + 8) * f32(v83 + 0x20);
        } else {
            r257 = f32(v37 + 8);
            r258 = f32(v37 + 4);
            r259 = f32(self + 0x21C);
            f32(frame.sp + 0x90) = r259 * f32(frame.sp + 0x60) + r258 * f32(frame.sp + 0x6C) + r257 * f32(frame.sp + 0x78);
            f32(frame.sp + 0x94) = r259 * f32(frame.sp + 0x64) + r258 * f32(frame.sp + 0x70) + r257 * f32(frame.sp + 0x7C);
            f32(frame.sp + 0x98) = r259 * f32(frame.sp + 0x68) + r258 * f32(frame.sp + 0x74) + r257 * f32(frame.sp + 0x80);
        }
        f32(frame.sp + 0x90) = f32(frame.sp + 0x90) + f32(v83 + 0x24);
        f32(frame.sp + 0x94) = f32(frame.sp + 0x94) + f32(v83 + 0x28);
        f32(frame.sp + 0x98) = f32(frame.sp + 0x98) + f32(v83 + 0x2C);
        u64(frame.sp + 0x84) = u64(frame.sp + 0x90);
        i32(frame.sp + 0x8C) = i32(frame.sp + 0x98);
        call(f_0017AF80, 0x17F2CC, self, frame.sp + 0x60);
        v321 = i32(0x3C4190);
        v322 = v321 & 1;
        if (v322 != 0 && (v321 & 0x80) != 0) {
            i32(self + 0x104) = 0;
            f32(v38 + 4) = -19.62f;
            i32(v38 + 8) = 0;
        } else {
            if (v322 != 0) {
                r332 = f32(frame.sp + 0x78);
                if ((v321 & 0x10) != 0) {
                    r333 = f32(frame.sp + 0x7C);
                    r334 = f32(frame.sp + 0x80);
                    r335 = f32(frame.sp + 0x6C);
                    r336 = f32(frame.sp + 0x70);
                    r337 = f32(frame.sp + 0x74);
                    i32(self + 0x104) = 0;
                    f32(frame.sp + 0xA8) = r334 * 0.707f + r337 * 0.49490002f;
                    f32(frame.sp + 0xA0) = r332 * 0.707f + r335 * 0.49490002f;
                    f32(frame.sp + 0xA4) = r333 * 0.707f + r336 * 0.49490002f;
                    i32(v38 + 4) = 0;
                    i32(v38 + 8) = 0;
                    r355 = f32(frame.sp + 0x54);
                    f32(self + 0x104) = f32(self + 0x104) + f32(frame.sp + 0x50);
                    f32(v38 + 4) = f32(v38 + 4) + r355;
                    f32(v38 + 8) = f32(v38 + 8) + f32(frame.sp + 0x58);
                    goto L17F410;
                }
            }
            r363 = f32(frame.sp + 0x58);
            r365 = f32(frame.sp + 0x50);
            r367 = f32(frame.sp + 0x54);
            r372 = sqrt(r365 * r365 + r367 * r367 + r363 * r363);
            f32(self + 0x104) = f32(self + 0x7C) * r372;
            f32(v38 + 4) = f32(self + 0x80) * r372;
            f32(v38 + 8) = f32(self + 0x84) * r372;
            call(f_0017E4D8, 0x17F410, self);
        }
L17F410:
        v23 = i32(self + 0x210);
        i32(self + 0x1F4) = 1;
        if (v23 != 0) {
            v383 = i32(frame.sp + 0x98);
            u64(self + 0x1F8) = u64(frame.sp + 0x90);
            i32(self + 0x200) = v383;
            v23 = i32(self + 0x210);
            if (f32(v23 + 4) == 1.0f) {
                i32(v23 + 0x54) = 1;
            } else {
                f32(v23 + 4) = 1.0f;
                i32(v23 + 0x64) = 1;
                i32(v23 + 0x54) = 1;
            }
            i32(v23 + 0x58) = 0;
            i32(v23 + 0x5C) = 0;
        }
        v388 = i32(self + 0x214);
        if (v388 != 0) {
            v23 = 1;
            if (!(f32(v388 + 4) == 1.0f)) {
                f32(v388 + 4) = 1.0f;
                i32(v388 + 0x64) = v23;
                v23 = 1;
            }
            i32(v388 + 0x58) = 0;
            i32(v388 + 0x54) = v23;
            i32(v388 + 0x5C) = v23;
        }
    }
    return ret(v23);
}
DECOMP_PORT(0017EC58, kDiffNoResult)

static void decomp_0017F4E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x90);
    u64(frame.sp) = u64(self + 0x88);
    i32(frame.sp + 8) = v8;
    int32_t v10 = call(f_00212600, 0x17F514, self + 0x94, frame.sp);
    if (v10 == 0) {
        v10 = 1;
        i32(self + 0x1EC) = 1;
    }
    return ret(v10);
}
DECOMP_PORT(0017F4E0, kDiffNoResult)

static void decomp_0017F530(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    call(f_0017B530, 0x17F548, self);
    int32_t v10 = i32(self + 0x1E8);
    int32_t v11 = call(f_00178DB0, 0x17F550);
    int32_t v20 = i32(i32(v11 + 0x2C) + 0x20);
    Num r22 = f32(v20);
    i32(frame.sp + 0x14) = 0;
    f32(frame.sp + 0x10) = r22;
    Num r24 = f32(v20 + 4);
    f32(frame.sp + 0x14) = to_float(v10 * 2) + -1000.0f;
    f32(frame.sp + 0x18) = r24;
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    int32_t v28 = call(f_0017AF58, 0x17F5B0, self, frame.sp);
    i32(self + 0x1EC) = 0;
    i32(self + 0x1D8) = 0;
    return ret(v28);
}
DECOMP_PORT(0017F530, kDiffNoResult)
