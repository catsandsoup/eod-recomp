// What is shown before a race: the script of pictures, words and camera places.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0010B000(void), f_00120C50(void), f_00120C80(void), f_00120D10(void), f_00125388(void), f_0012E7D0(void), f_0012ED48(void);
void f_001326F8(void), f_00134D60(void), f_00134DD0(void), f_00139380(void), f_0013A080(void), f_0013E890(void), f_0013EA08(void);
void f_00175648(void), f_00175750(void), f_00175890(void), f_00176710(void), f_00176768(void), f_001767A8(void), f_001773B0(void);
void f_00178DB0(void), f_00179920(void), f_00179A08(void), f_00179AC0(void), f_0018AA40(void), f_0018AA58(void), f_0018AA60(void);
void f_0018AA68(void), f_0018AA70(void), f_0018AA78(void), f_001BBED0(void), f_001D8F58(void), f_001D9558(void), f_001D95D0(void);
void f_001DAE68(void), f_001E6FA0(void), f_001E7288(void), f_001E7780(void), f_001EFED0(void), f_00210FB8(void), f_00237780(void);
void f_002690E0(void), f_00269128(void), f_00269158(void), f_002DD128(void), f_00331DF0(void), f_00331E48(void), f_0039BB28(void);
void f_0039BD68(void), f_0039C628(void), f_003A3CC8(void), f_003A4D78(void), f_003A5FD0(void), f_003A7648(void), f_003A778C(void);
void f_003A7C70(void);
}

using namespace decomp_lang;

static void decomp_001E6E90(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v11 = c * 0x14;
    i32(self + 4) = b;
    i32(self + 8) = c;
    i32(self + 0xC) = d;
    int32_t v27 = call(f_0012E7D0, 0x1E6EE0, b * 0x28 + v11 + d * 0x14, 0x400F30 /* "psys_mem" */);
    int32_t v34 = b * 0xC;
    f32(self + 0x40) = 0.016666668f;
    i32(self + 0x2C) = 0;
    int32_t v44 = v27 + v34;
    f32(self + 0x30) = -9.81f;
    i32(self + 0x20) = v44;
    int32_t v46 = v44 + v34;
    i32(self + 0x34) = 0;
    i32(self + 0x24) = v46;
    int32_t v48 = v46 + v34;
    i32(self + 0x28) = v48;
    int32_t v51 = v48 + b * 4;
    i32(self + 0x50) = 0;
    i32(self + 0x38) = v51;
    f32(self + 0x54) = 1.0f;
    i32(self + 0x58) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x3C) = v51 + v11;
    i32(self) = v27;
    i32(self + 0x1C) = v27;
    i32(self + 0x10) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x4C) = 0;
    i32(self + 0x48) = 0;
    return ret_f(1.0f, self);
}
DECOMP_PORT(001E6E90, kDiffFloatRet)

static void decomp_001E6FA0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v69;
    int32_t v70;
    int32_t v71;
    int32_t v74;
    int32_t v77;
    int32_t v80;
    int32_t v82;
    int32_t v19;
    int32_t v98;
    int32_t v99;
    int32_t v101;
    int32_t v106;
    int32_t v109;
    int32_t v112;
    int32_t v114;
    int32_t v124;
    if (call(f_003A7648, 0x1E6FBC, self, 0x401328 /* "nobody" */) != 0) {
        if (call(f_003A7648, 0x1E6FD0, self, 0x401330 /* "all" */) == 0) {
            v19 = -1;
            return ret(v19);
        }
        if (call(f_003A7648, 0x1E6FF0, self, 0x401338 /* "last" */) == 0) {
            v19 = 1 << ((i32(0x4950E0) - 1) & 0x1F);
            return ret(v19);
        }
        if (call(f_003A7648, 0x1E701C, self, 0x401340) == 0 || call(f_003A7648, 0x1E7030, self, 0x401348 /* "first" */) == 0) {
            v19 = 1;
            return ret(v19);
        }
        if (call(f_003A7648, 0x1E704C, self, 0x401350 /* "player" */) == 0) {
            v19 = 1 << (call(f_00179920, 0x1E705C, 0) & 0x1F);
            return ret(v19);
        }
        if (call(f_003A7648, 0x1E7074, self, 0x401358 /* "eve_leader" */) == 0) {
            v19 = 1 << (i32(0x4950E4) & 0x1F);
            return ret(v19);
        }
        if (call(f_003A7648, 0x1E709C, self, 0x401368 /* "even" */) == 0) {
            v69 = 0;
            v70 = i32(0x4950E0);
            v71 = 0;
            if (v70 > 0) {
                v74 = v70 & 7;
                if (v70 > 0) {
                    if (v74 == 0) {
                        v82 = 1 << (v69 & 0x1F);
                        goto L1E7118;
                    }
                    v77 = 1 << (v69 & 0x1F);
                    if (v74 < 3) goto L1E710C;
                    v80 = 1 << (v69 & 0x1F);
                    if (v74 >= 5) {
                        v82 = 1 << (v69 & 0x1F);
                        if (v74 >= 7) goto L1E7118;
                        v71 = 1;
                        v69 = 2;
                        v80 = 4;
                    }
                    v71 |= v80;
                    v69 += 2;
                }
                v77 = 1 << (v69 & 0x1F);
L1E710C:
                v69 += 2;
L1E7140:
                for (;;) {
                    v71 |= v77;
                    v82 = 1 << (v69 & 0x1F);
                    if (v69 < v70) break;
                    goto L1E7150;
                }
L1E7118:
                v77 = 1 << ((v69 + 6) & 0x1F);
                v71 = v71 | v82 | (1 << ((v69 + 2) & 0x1F)) | (1 << ((v69 + 4) & 0x1F));
                v69 += 8;
                goto L1E7140;
            }
L1E7150:
            v19 = v71;
            return ret(v19);
        }
        if (call(f_003A7648, 0x1E7164, self, 0x401370 /* "odd" */) == 0) {
            v98 = 1;
            v99 = i32(0x4950E0);
            v101 = 0;
            if (1 < v99) {
                v106 = (v99 - 1) & 7;
                if (v99 >= 2) {
                    if (v106 == 0) {
                        v114 = 1 << (v98 & 0x1F);
                        goto L1E71E8;
                    }
                    v109 = 1 << (v98 & 0x1F);
                    if (v106 < 3) goto L1E71DC;
                    v112 = 1 << (v98 & 0x1F);
                    if (v106 >= 5) {
                        v114 = 1 << (v98 & 0x1F);
                        if (v106 >= 7) goto L1E71E8;
                        v101 = 2;
                        v98 = 3;
                        v112 = 8;
                    }
                    v101 |= v112;
                    v98 += 2;
                }
                v109 = 1 << (v98 & 0x1F);
L1E71DC:
                v98 += 2;
L1E7210:
                for (;;) {
                    v101 |= v109;
                    v114 = 1 << (v98 & 0x1F);
                    if (v98 < v99) break;
                    goto L1E7220;
                }
L1E71E8:
                v109 = 1 << ((v98 + 6) & 0x1F);
                v101 = v101 | v114 | (1 << ((v98 + 2) & 0x1F)) | (1 << ((v98 + 4) & 0x1F));
                v98 += 8;
                goto L1E7210;
            }
L1E7220:
            v19 = v101;
            return ret(v19);
        }
        v124 = call(f_003A4D78, 0x1E7230, self);
        if (v124 > 0) {
            v19 = 1 << (v124 & 0x1F);
            return ret(v19);
        }
        if (v124 < 0) {
            v19 = 1 << ((i32(0x4950E0) - v124) & 0x1F);
            return ret(v19);
        }
        call(f_00331E48, 0x1E7270, 0x401378 /* "interlude: bad who %s" */, self);
    }
    v19 = 0;
    return ret(v19);
}
DECOMP_PORT(001E6FA0, 0)

static void decomp_001E7288(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v16;
    int32_t v21;
    int32_t v24;
    Num r26;
    Num r39;
    Num r44;
    Num r49;
    Num r54;
    Num r57;
    Num r58;
    Num r59;
    Num r60;
    Num r61;
    Num r62;
    Num r63;
    Num r64;
    Num r65;
    Num r69;
    Num r73;
    Num r77;
    Num r78;
    Num r79;
    Num r80;
    Num r84;
    Num r88;
    Num r103;
    int32_t v106;
    Num r108;
    Num r110;
    Num r111;
    Num r112;
    Num r113;
    Num r114;
    Num r115;
    Num r116;
    Num r117;
    Num r118;
    Num r119;
    Num r122;
    Num r123;
    Num r129;
    Num r130;
    Num r131;
    Num r132;
    Num r135;
    Num r138;
    Num r139;
    Num r142;
    Num r143;
    Num r144;
    Num r147;
    Num r150;
    Num r153;
    Num r155;
    Num r156;
    Num r157;
    Num r158;
    Num r162;
    Num r166;
    Num r167;
    Num r171;
    Num r175;
    Num r179;
    v16 = call(f_00178DB0, 0x1E72BC);
    v21 = i32(i32(v16 + 0x2C) + 0x24);
    if (v21 != 0) {
        v24 = frame.sp + 0x10;
        if (u8(v21 + 0x34) != 0) {
            v21 = i32(v21 + 0x14);
            for (;;) {
                if (v21 == 0) {
                    r26 = 0.0f;
                    goto L1E730C;
                }
                if (u8(v21 + 0x34) == 0) goto L1E7300;
                v21 = i32(v21 + 0x14);
            }
        }
    }
    v24 = frame.sp + 0x10;
L1E7300:
    r26 = 0.0f;
    if (v21 != 0) r26 = f32(v21 + 0x1C);
L1E730C:
    call(f_001D9558, 0x1E7328, self, v16, Num(0.0f), Num(r26 + x0));
    f32(frame.sp) = 0.0f;
    f32(frame.sp + 4) = x1;
    f32(frame.sp + 8) = 0.0f;
    r39 = call_f(f_0039BB28, 0x1E733C, x1);
    r44 = call_f(f_0039BD68, 0x1E7348, x1);
    f32(frame.sp + 0x10) = r39;
    f32(frame.sp + 0x14) = 0.0f;
    f32(frame.sp + 0x1C) = 0.0f;
    f32(frame.sp + 0x18) = -r44;
    f32(v24 + 0x10) = 1.0f;
    f32(frame.sp + 0x30) = r39;
    f32(frame.sp + 0x24) = 0.0f;
    f32(frame.sp + 0x2C) = 0.0f;
    f32(frame.sp + 0x28) = r44;
    r49 = call_f(f_0039BB28, 0x1E7378, Num(0.0f));
    r54 = call_f(f_0039BD68, 0x1E7384, Num(0.0f));
    f32(frame.sp + 0x60) = r49;
    f32(frame.sp + 0x40) = 1.0f;
    f32(frame.sp + 0x44) = 0.0f;
    f32(frame.sp + 0x48) = 0.0f;
    f32(frame.sp + 0x4C) = 0.0f;
    f32(frame.sp + 0x50) = r49;
    f32(frame.sp + 0x58) = 0.0f;
    f32(frame.sp + 0x5C) = -r54;
    f32(frame.sp + 0x54) = r54;
    r57 = f32(frame.sp + 0x10);
    r58 = f32(frame.sp + 0x48);
    r59 = f32(frame.sp + 0x50);
    r60 = f32(frame.sp + 0x54);
    r61 = f32(frame.sp + 0x44);
    r62 = f32(frame.sp + 0x4C);
    r63 = f32(v24 + 0xC);
    r64 = f32(v24 + 0x18);
    r65 = f32(frame.sp + 0x58);
    r69 = f32(frame.sp + 0x5C);
    r73 = f32(frame.sp + 0x60);
    r77 = f32(v24 + 0x10);
    r78 = f32(v24 + 0x1C);
    r79 = f32(v24 + 4);
    r80 = f32(v24 + 8);
    r84 = f32(v24 + 0x14);
    r88 = f32(v24 + 0x20);
    f32(frame.sp + 0x10) = r57 * 1.0f + r63 * r61 + r64 * r58;
    f32(v24 + 0xC) = r57 * r62 + r63 * r59 + r64 * r60;
    f32(v24 + 0x18) = r57 * r65 + r63 * r69 + r64 * r73;
    f32(v24 + 4) = r79 * 1.0f + r77 * r61 + r78 * r58;
    f32(v24 + 0x10) = r79 * r62 + r77 * r59 + r78 * r60;
    f32(v24 + 0x1C) = r79 * r65 + r77 * r69 + r78 * r73;
    f32(v24 + 8) = r80 * 1.0f + r84 * r61 + r88 * r58;
    f32(v24 + 0x14) = r80 * r62 + r84 * r59 + r88 * r60;
    f32(v24 + 0x20) = r80 * r65 + r84 * r69 + r88 * r73;
    r103 = call_f(f_0039BB28, 0x1E7488, Num(0.0f));
    call(f_0039BD68, 0x1E7494, Num(0.0f));
    v106 = result();
    r108 = result_f();
    f32(frame.sp + 0x40) = r103;
    f32(frame.sp + 0x50) = r103;
    f32(frame.sp + 0x5C) = 0.0f;
    f32(frame.sp + 0x48) = 0.0f;
    f32(frame.sp + 0x54) = 0.0f;
    f32(frame.sp + 0x58) = 0.0f;
    f32(frame.sp + 0x44) = r108;
    f32(frame.sp + 0x4C) = -r108;
    f32(frame.sp + 0x60) = 1.0f;
    r110 = f32(frame.sp + 0x44);
    r111 = f32(frame.sp + 0x48);
    r112 = f32(frame.sp + 0x50);
    r113 = f32(frame.sp + 0x54);
    r114 = f32(frame.sp + 0x10);
    r115 = f32(frame.sp + 0x4C);
    r116 = f32(frame.sp + 0x40);
    r117 = f32(v24 + 0xC);
    r118 = f32(v24 + 0x18);
    r119 = f32(frame.sp + 0x5C);
    r122 = r114 * r115 + r117 * r112 + r118 * r113;
    r123 = f32(frame.sp + 0x58);
    r129 = r114 * r123 + r117 * r119 + r118 * 1.0f;
    r130 = f32(v24 + 0x10);
    r131 = f32(v24 + 0x1C);
    r132 = f32(v24 + 4);
    r135 = r132 * r116 + r130 * r110 + r131 * r111;
    r138 = r132 * r123 + r130 * r119 + r131 * 1.0f;
    r139 = f32(v24 + 8);
    r142 = r132 * r115 + r130 * r112 + r131 * r113;
    r143 = f32(v24 + 0x14);
    r144 = f32(v24 + 0x20);
    r147 = r139 * r116 + r143 * r110 + r144 * r111;
    f32(frame.sp + 0x10) = r114 * r116 + r117 * r110 + r118 * r111;
    r150 = r139 * r115 + r143 * r112 + r144 * r113;
    f32(v24 + 0xC) = r122;
    f32(v24 + 0x18) = r129;
    r153 = r139 * r123 + r143 * r119 + r144 * 1.0f;
    f32(v24 + 4) = r135;
    f32(v24 + 0x10) = r142;
    f32(v24 + 0x1C) = r138;
    f32(v24 + 8) = r147;
    f32(v24 + 0x14) = r150;
    f32(v24 + 0x20) = r153;
    r155 = f32(self);
    r156 = f32(self + 0xC);
    r157 = f32(self + 0x18);
    r158 = f32(self + 4);
    r162 = f32(self + 0x10);
    r166 = f32(self + 0x1C);
    r167 = f32(frame.sp + 0x10);
    r171 = f32(self + 8);
    r175 = f32(self + 0x14);
    r179 = f32(self + 0x20);
    f32(self + 0xC) = r155 * r122 + r156 * r142 + r157 * r150;
    f32(self + 0x18) = r155 * r129 + r156 * r138 + r157 * r153;
    f32(self + 0x1C) = r158 * r129 + r162 * r138 + r166 * r153;
    f32(self + 0x20) = r171 * r129 + r175 * r138 + r179 * r153;
    f32(self) = r155 * r167 + r156 * r135 + r157 * r147;
    f32(self + 4) = r158 * r167 + r162 * r135 + r166 * r147;
    f32(self + 0x10) = r158 * r122 + r162 * r142 + r166 * r150;
    f32(self + 8) = r171 * r167 + r175 * r135 + r179 * r147;
    f32(self + 0x14) = r171 * r122 + r175 * r142 + r179 * r150;
    return ret(v106);
}
DECOMP_PORT(001E7288, kDiffNoResult)

static void decomp_001E7670(void) {
    Num r13;
    int32_t v47;
    int32_t v2 = i32(0x494F30);
    i32(0x494F30) = v2 + 1;
    int32_t v11 = i32(0x494F38) + v2 * 0x30C;
    if (i32(0x3CF21C) == 0) {
        r13 = to_float(to_int((f32(kRaceClock) + f32(0x494F20)) * 100.0f)) / 100.0f;
    } else {
        r13 = f32(0x3CF220);
    }
    f32(v11) = r13;
    int32_t i = 0;
    int32_t v29 = 0;
    if (i32(0x494F30) - 1 > 0) {
        Num r30 = f32(v11);
        for (;;) {
            int32_t v38 = i * 0x30C + i32(0x494F38);
            if (!(abs(r30 - f32(v38)) <= 1.1920929e-07f)) {
                v47 = i32(0x494F30);
            } else {
                int32_t v45 = i32(v38 + 4);
                v29 = v29 < v45 ? v45 : v29;
                v47 = i32(0x494F30);
            }
            ++i;
            if (i >= v47 - 1) break;
        }
    }
    i32(v11 + 4) = v29 + 1;
    return ret(v11);
}
DECOMP_PORT(001E7670, 0)

static void decomp_001E7780(void) {
    Frame frame(0x2E0);
    const int32_t self = arg(0);
    int32_t v518;
    int32_t v519;
    int32_t v524;
    int32_t v526;
    int32_t v529;
    int32_t v538;
    int32_t v543;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v556;
    int32_t v48;
    int32_t v52;
    int32_t i;
    int32_t v557;
    int32_t v55;
    int32_t v559;
    int32_t v561;
    int32_t j;
    int32_t car;
    Num r73;
    int32_t v86;
    int32_t v95;
    int32_t v96;
    int32_t v97;
    int32_t v101;
    int32_t v104;
    int32_t v114;
    int32_t v118;
    int32_t v121;
    int32_t v129;
    int32_t v643;
    int32_t v136;
    int32_t v142;
    int32_t v655;
    int32_t v145;
    int32_t v668;
    int32_t v158;
    int32_t v669;
    int32_t v161;
    int32_t v674;
    int32_t v676;
    int32_t v679;
    int32_t v688;
    int32_t v180;
    int32_t v693;
    int32_t v183;
    int32_t v185;
    int32_t v706;
    int32_t v707;
    int32_t v708;
    int32_t v709;
    int32_t v198;
    int32_t v711;
    int32_t v204;
    int32_t v727;
    int32_t v736;
    int32_t v240;
    int32_t v558;
    int32_t v760;
    int32_t v250;
    int32_t v763;
    int32_t v264;
    int32_t v266;
    int32_t v271;
    int32_t v788;
    int32_t v277;
    int32_t v282;
    Num r291;
    int32_t v302;
    Num r309;
    int32_t v311;
    int32_t v318;
    Num r321;
    int32_t v840;
    int32_t v333;
    int32_t v349;
    int32_t v366;
    int32_t v383;
    int32_t v906;
    int32_t v404;
    Num r917;
    Num r918;
    Num r919;
    int32_t v413;
    Num r926;
    Num r931;
    Num r932;
    int32_t v426;
    int32_t v427;
    Num r933;
    Num r934;
    Num r937;
    int32_t v431;
    Num r942;
    int32_t v433;
    Num r943;
    int32_t v436;
    Num r948;
    Num r951;
    Num r952;
    Num r953;
    Num r954;
    int32_t v445;
    Num r957;
    Num r958;
    int32_t v450;
    int32_t v971;
    int32_t v463;
    int32_t v464;
    int32_t v465;
    int32_t v466;
    uint64_t v976;
    int32_t v468;
    int32_t v977;
    int32_t v986;
    int32_t v476;
    int32_t v991;
    uint64_t v992;
    int32_t v489;
    uint64_t v1000;
    int32_t v1001;
    Num r1013;
    int32_t v504;
    int32_t v507;
    call(f_003A5FD0, 0x1E77E4, i32(0x494F38), 0, 0xC300);
    v35 = 0x3F;
    v36 = i32(0x494F38) + 0xBFF4;
    for (;;) {
        f32(v36) = -999.0f;
        v35 -= 0x10;
        f32(v36 - 0x30C) = -999.0f;
        f32(v36 - 0x618) = -999.0f;
        f32(v36 - 0x924) = -999.0f;
        f32(v36 - 0xC30) = -999.0f;
        f32(v36 - 0xF3C) = -999.0f;
        f32(v36 - 0x1248) = -999.0f;
        f32(v36 - 0x1554) = -999.0f;
        f32(v36 - 0x1860) = -999.0f;
        f32(v36 - 0x1B6C) = -999.0f;
        f32(v36 - 0x1E78) = -999.0f;
        f32(v36 - 0x2184) = -999.0f;
        f32(v36 - 0x2490) = -999.0f;
        f32(v36 - 0x279C) = -999.0f;
        f32(v36 - 0x2AA8) = -999.0f;
        f32(v36 - 0x2DB4) = -999.0f;
        v36 -= 0x30C0;
        if (v35 < 0) {
            i32(0x4950E4) = 0;
            v37 = call(f_00120C80, 0x1E785C);
            call(f_00125388, 0x1E7864, v37);
            if (call(f_00120C50, 0x1E786C) > 0) {
                v48 = -1;
                call(f_00120D10, 0x1E787C, frame.sp);
                v52 = i32(frame.sp + 0x1E0);
                i = 0;
                if (v52 > 0) {
                    v55 = i * 0x10;
                    for (;;) {
                        ++i;
                        if (i32(frame.sp + v55 + 4) == 1) v48 = i32(frame.sp + v55);
                        v55 = i * 0x10;
                        if (i >= v52) {
                            j = 0;
                            if (v48 < 0) break;
                            for (;;) {
                                if (j >= i32(0x4950E0)) goto L1E78F4;
                                car = call(f_00179A08, 0x1E78E0, j);
                                if (i32(car + 0x248) == v48) {
                                    i32(0x4950E4) = j;
                                    goto L1E78F4;
                                }
                                ++j;
                            }
                        }
                    }
                }
            }
L1E78F4:
            r73 = 0.0f;
            i32(0x494F30) = 0;
            if (call(f_001326F8, 0x1E7904, self) != 0) {
                i32(frame.sp + 0x1F0) = call(f_00134DD0, 0x1E7938, self);
                v95 = i32(0x3CF224);
                v96 = v95;
                if (v95 == 0) {
                    v97 = call(f_00176768, 0x1E7954);
                    v101 = call(f_00125388, 0x1E795C, i32(v97 + 0x40));
                    v104 = i32(v101 + 0x20);
                    if (call_at(i32(i32(v104) + 0xC), 0x1E7978, v104, 0x401390 /* "interlude_name" */) == 0) {
                        v129 = call(f_00176768, 0x1E79B4);
                        v96 = call(f_0010B000, 0x1E79BC, i32(v129 + 0x14));
                    } else {
                        v114 = call(f_00176768, 0x1E7988);
                        v118 = call(f_00125388, 0x1E7990, i32(v114 + 0x40));
                        v121 = i32(v118 + 0x20);
                        v96 = call_at(i32(i32(v121) + 0x14), 0x1E79A4, v121, 0x401390 /* "interlude_name" */);
                    }
                }
                v136 = i32(frame.sp + 0x1F0);
                v142 = call_at(i32(i32(v136) + 0x10), 0x1E79D8, v136, v96, kKeep, v136);
                v145 = i32(frame.sp + 0x1F0);
                if (v142 == 0) {
                    call(f_00331E48, 0x1E79F0, 0x4013A0 /* "interlude: can't find %s" */, v96);
                    v96 = 0x4013F0 /* "default" */;
                    v145 = i32(frame.sp + 0x1F0);
                }
                v158 = call_at(i32(i32(v145) + 0x10), 0x1E7A10, v145, v96, kKeep, kKeep, v145);
                v161 = i32(frame.sp + 0x1F0);
                if (v158 != 0) {
                    v180 = 0;
                    v183 = i32(i32(v161) + 8);
                    i32(frame.sp + 0x1F8) = 0;
                    v185 = call_at(v183, 0x1E7A68, v161, v96, kKeep, kKeep, kKeep, v161);
                    i32(frame.sp + 0x1F4) = v185;
                    f32(0x3CF218) = call_f_at(i32(i32(v185) + 0x24), 0x1E7A84, v185, 0x401430 /* "duration" */, kKeep, kKeep, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
L1E87D4:
                    for (;;) {
                        v198 = i32(frame.sp + 0x1F4);
                        v204 = call_at(i32(i32(v198) + 0x58), 0x1E87EC, v198, v180);
                        if (v204 == 0) {
                            call(f_00331E48, 0x1E880C, 0x401688 /* "intrlude: %d events" */, i32(0x494F30));
                            v86 = call(f_00134D60, 0x1E8814, i32(frame.sp + 0x1F0));
                            break;
                        }
                        v240 = call_at(i32(i32(v204) + 8), 0x1E7A9C, v204);
                        if (call(f_003A7648, 0x1E7AAC, v240, 0x401440 /* "action" */) != 0) {
                            i32(frame.sp + 0x1FC) = v180 + 1;
                        } else {
                            v250 = i32(0x494F30);
                            if (v250 >= 0x40) {
                                call(f_00331DF0, 0x1E7AD4, 0x401448 /* "intrlude: too many events!" */);
                                v250 = i32(0x494F30);
                            }
                            v264 = i32(0x494F38);
                            v266 = i32(i32(v204) + 0x4C);
                            v271 = v264 + v250 * 0x30C;
                            i32(0x494F30) = v250 + 1;
                            i32(frame.sp + 0x1FC) = v180 + 1;
                            v277 = call_at(v266, 0x1E7B28, v204, 0x401468 /* "type" */, 0x401470 /* "debug" */, v250 + 1, v264, 0x490000);
                            v282 = i32(v204);
                            i32(v271 + 8) = v277;
                            r291 = call_f_at(i32(v282 + 0x28), 0x1E7B50, v204, 0x4014A8, r73);
                            v302 = i32(i32(v204) + 0x28);
                            f32(v271) = to_float(to_int(r291 * 100.0f)) / 100.0f;
                            r309 = call_f_at(v302, 0x1E7B98, v204, 0x4014B0, Num(0.0f));
                            v311 = i32(v204);
                            v318 = 0;
                            r321 = to_float(to_int((f32(v271) + r309) * 100.0f)) / 100.0f;
                            f32(v271) = r321;
                            if (abs(r321 - r73) <= 1.1920929e-07f) v318 = 1;
                            i32(frame.sp + 0x1F8) = v318 == 0 ? 0 : (int32_t)i32(frame.sp + 0x1F8);
                            v333 = call_at(i32(v311 + 0x20), 0x1E7C0C, v204, 0x4014B8 /* "order" */, i32(frame.sp + 0x1F8) + 1);
                            r73 = f32(v271);
                            i32(frame.sp + 0x1F8) = v333;
                            i32(v271 + 4) = v333;
                            if ((uint32_t)v277 >= (uint32_t)8) {
                                call(f_00331DF0, 0x1E87C4, 0x401660 /* "interlude: unhandled event type %d" */, v277);
                                v180 = i32(frame.sp + 0x1FC);
                                continue;
                            }
                            if (v277 == 1) {
                                f32(v271 + 0x54) = call_f_at(i32(i32(v204) + 0x28), 0x1E7C90, v204, 0x4014C8 /* "fov" */, Num(90.0f)) * 0.017453294f;
                                call_at(i32(i32(v204) + 0x34), 0x1E7CC0, frame.sp, v204, 0x4014D0 /* "origin" */);
                                v906 = i32(frame.sp + 8);
                                u64(v271 + 0xC) = u64(frame.sp);
                                i32(v271 + 0x14) = v906;
                                call_at(i32(i32(v204) + 0x34), 0x1E7CF4, frame.sp, v204, 0x4014D8 /* "dir" */);
                                r917 = f32(frame.sp);
                                r918 = f32(frame.sp + 4);
                                r919 = f32(frame.sp + 8);
                                r926 = sqrt(r917 * r917 + r918 * r918 + r919 * r919);
                                if (!(0.0001f < r926)) {
                                    f32(v271 + 0x18) = 1.0f;
                                    f32(v271 + 0x38) = 1.0f;
                                    i32(v271 + 0x1C) = 0;
                                    i32(v271 + 0x20) = 0;
                                    i32(v271 + 0x24) = 0;
                                    f32(v271 + 0x28) = 1.0f;
                                    i32(v271 + 0x2C) = 0;
                                    i32(v271 + 0x30) = 0;
                                    i32(v271 + 0x34) = 0;
                                } else {
                                    r931 = 1.0f / r926;
                                    r932 = r931 * r919;
                                    r933 = r931 * r918;
                                    r934 = r931 * r917;
                                    r937 = call_f(f_0039BD68, 0x1E7D50, r926);
                                    r942 = call_f(f_0039BB28, 0x1E7D5C, r926);
                                    r943 = 1.0f - r942;
                                    r948 = r943 * r934;
                                    r951 = r948 * r932;
                                    r952 = r948 * r933;
                                    r953 = r937 * r932;
                                    r954 = r937 * r933;
                                    r957 = r937 * r934;
                                    r958 = r943 * r933 * r932;
                                    f32(v271 + 0x18) = r943 * (r934 * r934) + r942;
                                    f32(v271 + 0x1C) = r952 + r953;
                                    f32(v271 + 0x20) = r951 - r954;
                                    f32(v271 + 0x24) = r952 - r953;
                                    f32(v271 + 0x2C) = r958 + r957;
                                    f32(v271 + 0x28) = r943 * (r933 * r933) + r942;
                                    f32(v271 + 0x30) = r951 + r954;
                                    f32(v271 + 0x34) = r958 - r957;
                                    f32(v271 + 0x38) = r943 * (r932 * r932) + r942;
                                }
                                v971 = i32(v204);
                                i32(frame.sp + 0x20) = 0;
                                i32(frame.sp + 0x24) = 0;
                                i32(frame.sp + 0x28) = 0;
                                v976 = u64(frame.sp + 0x20);
                                v977 = i32(frame.sp + 0x28);
                                u64(frame.sp + 0x10) = v976;
                                i32(frame.sp + 0x18) = v977;
                                call_at(i32(v971 + 0x38), 0x1E7E64, frame.sp, v204, 0x4014E0, frame.sp + 0x10, kKeep, v976, v977);
                                v986 = i32(frame.sp + 8);
                                u64(v271 + 0x3C) = u64(frame.sp);
                                i32(v271 + 0x44) = v986;
                                i32(frame.sp + 0x20) = 0;
                                v991 = i32(v204);
                                i32(frame.sp + 0x24) = 0;
                                i32(frame.sp + 0x28) = 0;
                                v992 = u64(frame.sp + 0x20);
                                u64(frame.sp + 0x10) = v992;
                                i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
                                call_at(i32(v991 + 0x38), 0x1E7EC0, frame.sp, v204, 0x4014E8, frame.sp + 0x10, kKeep, kKeep, v992);
                                v1000 = u64(frame.sp);
                                v1001 = i32(frame.sp + 8);
                                u64(v271 + 0x48) = v1000;
                                i32(v271 + 0x50) = v1001;
                                r1013 = call_f_at(i32(i32(v204) + 0x28), 0x1E7EFC, v204, 0x401430 /* "duration" */, kKeep, 0x400000 /* "rdtrdmg.sfx" */, kKeep, kKeep, v1000, Num(9999.0f));
                                f32(v271 + 0x58) = to_float(to_int((r1013 + f32(v271)) * 100.0f)) / 100.0f;
                                i32(v271 + 0x5C) = call_at(i32(i32(v204) + 0x30), 0x1E7F4C, v204, 0x4014F0 /* "accel" */, 1);
                            } else {
                                if (v277 != 2) {
                                    if (v277 == 3) {
                                        i32(v271 + 0xC) = call_at(i32(i32(v204) + 0x20), 0x1E7F74, v204, 0x4014F8 /* "sample" */, -1);
                                        v840 = i32(v204);
                                        if (call_at(i32(v840 + 0xC), 0x1E7F9C, v204, 0x401500 /* "sound_type" */, v840) == 0) {
                                            i32(v271 + 0x10) = 0;
                                        } else {
                                            i32(v271 + 0x10) = call_at(i32(i32(v204) + 0x4C), 0x1E7FB8, v204, 0x401500 /* "sound_type" */, 0x401510 /* "speech" */);
                                        }
                                        i32(v271 + 0x14) = call_at(i32(i32(v204) + 0x30), 0x1E7FE4, v204, 0x401520 /* "overlap" */, 1);
                                        i32(v271 + 0x18) = call_at(i32(i32(v204) + 0x30), 0x1E8004, v204, 0x401528 /* "immediate" */, 0);
                                    } else {
                                        if (v277 == 4) {
                                            v643 = 0;
                                            f32(v271 + 0x214) = call_f_at(i32(i32(v204) + 0x28), 0x1E8030, v204, 0x401538 /* "speed" */, Num(0.0f));
                                            v655 = call_at(i32(i32(v204) + 0x18), 0x1E8054, v204, 0x401540 /* "who" */, 0x401330 /* "all" */);
                                            call(f_003A778C, 0x1E8060, v271 + 0x10, v655);
                                            call(f_003A778C, 0x1E806C, frame.sp, v271 + 0x10);
                                            v668 = frame.sp;
                                            v669 = frame.sp;
                                            for (;;) {
                                                v674 = i8(v669);
                                                v676 = u8(v669);
                                                if (v674 != 0x20 && v674 != 0) {
                                                    ++v669;
                                                    for (;;) {
                                                        v679 = i8(v669);
                                                        v676 = u8(v669);
                                                        if (v679 == 0x20 || v679 == 0) break;
                                                        ++v669;
                                                    }
                                                }
                                                i8(v669) = 0;
                                                v643 |= call(f_001E6FA0, 0x1E80D0, v668);
                                                if (v676 != 0) {
                                                    v668 = v669 + 1;
                                                    v669 = v668;
                                                } else {
                                                    i32(v271 + 0xC) = v643;
                                                    v688 = 0;
                                                    v693 = call_at(i32(i32(v204) + 0x18), 0x1E8100, v204, 0x401548 /* "except" */, 0x401328 /* "nobody" */);
                                                    call(f_003A778C, 0x1E810C, v271 + 0x110, v693);
                                                    call(f_003A778C, 0x1E8118, frame.sp, v271 + 0x110);
                                                    v706 = frame.sp;
                                                    v707 = frame.sp;
                                                    for (;;) {
                                                        v708 = i8(v707);
                                                        v709 = u8(v707);
                                                        if (v708 != 0x20 && v708 != 0) {
                                                            ++v707;
                                                            for (;;) {
                                                                v711 = i8(v707);
                                                                v709 = u8(v707);
                                                                if (v711 == 0x20 || v711 == 0) break;
                                                                ++v707;
                                                            }
                                                        }
                                                        i8(v707) = 0;
                                                        v688 |= call(f_001E6FA0, 0x1E816C, v706);
                                                        if (v709 == 0) {
                                                            i32(v271 + 0xC) = i32(v271 + 0xC) & ~v688;
                                                            v727 = call_at(i32(i32(v204) + 0x4C), 0x1E81A0, v204, 0x401550 /* "where" */, 0x401558 /* "world_pt" */);
                                                            i32(v271 + 0x210) = v727;
                                                            if (v727 == 1) {
                                                                f32(v271 + 0x218) = call_f_at(i32(i32(v204) + 0x28), 0x1E81FC, v204, 0x401570 /* "offset" */, Num(0.0f));
                                                                f32(v271 + 0x21C) = call_f_at(i32(i32(v204) + 0x28), 0x1E821C, v204, 0x401578 /* "spacing" */, Num(0.0f));
                                                                f32(v271 + 0x220) = call_f_at(i32(i32(v204) + 0x28), 0x1E823C, v204, 0x401580 /* "yaw" */, Num(0.0f));
                                                                goto L1E87D0;
                                                            }
                                                            if (v727 >= 2) {
                                                                if (v727 == 2) {
                                                                    f32(v271 + 0x220) = call_f_at(i32(i32(v204) + 0x28), 0x1E82EC, v204, 0x401580 /* "yaw" */, Num(0.0f));
                                                                    f32(frame.sp + 0x14) = 0.0f;
                                                                    v788 = i32(v204);
                                                                    f32(frame.sp + 0x10) = 0.0f;
                                                                    call_at(i32(v788 + 0x40), 0x1E8318, frame.sp, v204, 0x401570 /* "offset" */, frame.sp + 0x10);
                                                                    u64(v271 + 0x218) = u64(frame.sp);
                                                                    v180 = i32(frame.sp + 0x1FC);
                                                                    goto L1E87D4;
                                                                }
                                                                v736 = i32(v271 + 0x210);
                                                            } else {
                                                                if (v727 == 0) {
                                                                    call_at(i32(i32(v204) + 0x3C), 0x1E8260, frame.sp, v204, 0x401588);
                                                                    u64(v271 + 0x218) = u64(frame.sp);
                                                                    f32(v271 + 0x220) = call_f_at(i32(i32(v204) + 0x24), 0x1E8288, v204, 0x401580 /* "yaw" */);
                                                                    v760 = i32(v204);
                                                                    i32(frame.sp + 0x10) = 0;
                                                                    v763 = i32(v760 + 0x40);
                                                                    i32(frame.sp + 0x14) = 0;
                                                                    call_at(v763, 0x1E82B4, frame.sp, v204, 0x401570 /* "offset" */, frame.sp + 0x10);
                                                                    u64(v271 + 0x224) = u64(frame.sp);
                                                                    v180 = i32(frame.sp + 0x1FC);
                                                                    goto L1E87D4;
                                                                }
                                                                v736 = i32(v271 + 0x210);
                                                            }
                                                            call(f_00331DF0, 0x1E8338, 0x401590 /* "interlude: unhandled teleport where type %d" */, v736);
                                                            v180 = i32(frame.sp + 0x1FC);
                                                            goto L1E87D4;
                                                        }
                                                        v706 = v707 + 1;
                                                        v707 = v706;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (v277 == 5) {
                                                v504 = call_at(i32(i32(v204) + 0x18), 0x1E8364, v204, 0x401540 /* "who" */, 0x401330 /* "all" */);
                                                v507 = 0;
                                                call(f_003A778C, 0x1E8374, v271 + 0x10, v504);
                                                call(f_003A778C, 0x1E8380, frame.sp, v271 + 0x10);
                                                v518 = frame.sp;
                                                v519 = frame.sp;
                                                for (;;) {
                                                    v524 = i8(v519);
                                                    v526 = u8(v519);
                                                    if (v524 != 0x20 && v524 != 0) {
                                                        ++v519;
                                                        for (;;) {
                                                            v529 = i8(v519);
                                                            v526 = u8(v519);
                                                            if (v529 == 0x20 || v529 == 0) break;
                                                            ++v519;
                                                        }
                                                    }
                                                    i8(v519) = 0;
                                                    v507 |= call(f_001E6FA0, 0x1E83E8, v518);
                                                    if (v526 != 0) {
                                                        v518 = v519 + 1;
                                                        v519 = v518;
                                                    } else {
                                                        i32(v271 + 0xC) = v507;
                                                        v538 = 0;
                                                        v543 = call_at(i32(i32(v204) + 0x18), 0x1E8418, v204, 0x401548 /* "except" */, 0x401328 /* "nobody" */);
                                                        call(f_003A778C, 0x1E8424, v271 + 0x110, v543);
                                                        call(f_003A778C, 0x1E8430, frame.sp, v271 + 0x110);
                                                        v556 = frame.sp;
                                                        v557 = frame.sp;
                                                        for (;;) {
                                                            v558 = i8(v557);
                                                            v559 = u8(v557);
                                                            if (v558 != 0x20 && v558 != 0) {
                                                                ++v557;
                                                                for (;;) {
                                                                    v561 = i8(v557);
                                                                    v559 = u8(v557);
                                                                    if (v561 == 0x20 || v561 == 0) break;
                                                                    ++v557;
                                                                }
                                                            }
                                                            i8(v557) = 0;
                                                            v538 |= call(f_001E6FA0, 0x1E8484, v556);
                                                            if (v559 == 0) {
                                                                i32(v271 + 0xC) = i32(v271 + 0xC) & ~v538;
                                                                i32(v271 + 0x210) = call_at(i32(i32(v204) + 0x4C), 0x1E84C0, v204, 0x4015C0 /* "how" */, 0x4015C8 /* "park" */, kKeep, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
                                                                f32(v271 + 0x218) = call_f_at(i32(i32(v204) + 0x28), 0x1E84DC, v204, 0x401538 /* "speed" */, Num(0.0f));
                                                                f32(v271 + 0x21C) = call_f_at(i32(i32(v204) + 0x28), 0x1E84FC, v204, 0x4015F8 /* "lat" */, kKeep, 0x400000 /* "rdtrdmg.sfx" */, Num(0.0f));
                                                                f32(v271 + 0x220) = call_f_at(i32(i32(v204) + 0x28), 0x1E851C, v204, 0x401600 /* "lon" */, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */, Num(0.0f));
                                                                i32(v271 + 0x214) = call_at(i32(i32(v204) + 0x20), 0x1E853C, v204, 0x401608 /* "param" */, 0, kKeep, kKeep, 0x400000 /* "rdtrdmg.sfx" */);
                                                                if (i32(v271 + 0x210) != 2) goto L1E87D0;
                                                                call_at(i32(i32(v204) + 0x3C), 0x1E8568, frame.sp, v204, 0x401588);
                                                                f32(v271 + 0x21C) = f32(frame.sp);
                                                                f32(v271 + 0x220) = f32(frame.sp + 4);
                                                                goto L1E87D0;
                                                            }
                                                            v556 = v557 + 1;
                                                            v557 = v556;
                                                        }
                                                    }
                                                }
                                            } else {
                                                if (v277 != 6) {
                                                    if (v277 != 7) {
                                                        v349 = call_at(i32(i32(v204) + 0x14), 0x1E7C54, v204, 0x4014C0 /* "msg" */);
                                                        call(f_003A7C70, 0x1E7C64, v271 + 0xC, v349, 0x17);
                                                        v180 = i32(frame.sp + 0x1FC);
                                                        continue;
                                                    }
                                                    v366 = call_at(i32(i32(v204) + 0x14), 0x1E876C, v204, 0x4014C0 /* "msg" */);
                                                    call(f_003A7C70, 0x1E877C, v271 + 0x10C, v366, 0x1FF);
                                                    v383 = call_at(i32(i32(v204) + 0x18), 0x1E879C, v204, 0x401650 /* "title" */, 0x401658);
                                                    call(f_003A7C70, 0x1E87AC, v271 + 0xC, v383, 0xFF);
                                                    v180 = i32(frame.sp + 0x1FC);
                                                    continue;
                                                }
                                                v404 = 0;
                                                i32(v271 + 0xC) = call_at(i32(i32(v204) + 0x4C), 0x1E85A0, v204, 0x401610 /* "what" */, 0x401618 /* "cross_pt" */);
                                                v413 = call_at(i32(i32(v204) + 0x18), 0x1E85C8, v204, 0x401540 /* "who" */, 0x401330 /* "all" */);
                                                call(f_003A778C, 0x1E85D4, v271 + 0x14, v413);
                                                call(f_003A778C, 0x1E85E0, frame.sp, v271 + 0x14);
                                                v426 = frame.sp;
                                                v427 = frame.sp;
                                                for (;;) {
                                                    v431 = i8(v427);
                                                    v433 = u8(v427);
                                                    if (v431 != 0x20 && v431 != 0) {
                                                        ++v427;
                                                        for (;;) {
                                                            v436 = i8(v427);
                                                            v433 = u8(v427);
                                                            if (v436 == 0x20 || v436 == 0) break;
                                                            ++v427;
                                                        }
                                                    }
                                                    i8(v427) = 0;
                                                    v404 |= call(f_001E6FA0, 0x1E8640, v426);
                                                    if (v433 != 0) {
                                                        v426 = v427 + 1;
                                                        v427 = v426;
                                                    } else {
                                                        i32(v271 + 0x10) = v404;
                                                        v445 = 0;
                                                        v450 = call_at(i32(i32(v204) + 0x18), 0x1E8670, v204, 0x401548 /* "except" */, 0x401328 /* "nobody" */);
                                                        call(f_003A778C, 0x1E867C, v271 + 0x114, v450);
                                                        call(f_003A778C, 0x1E8688, frame.sp, v271 + 0x114);
                                                        v463 = frame.sp;
                                                        v464 = frame.sp;
                                                        for (;;) {
                                                            v465 = i8(v464);
                                                            v466 = u8(v464);
                                                            if (v465 != 0x20 && v465 != 0) {
                                                                ++v464;
                                                                for (;;) {
                                                                    v468 = i8(v464);
                                                                    v466 = u8(v464);
                                                                    if (v468 == 0x20 || v468 == 0) break;
                                                                    ++v464;
                                                                }
                                                            }
                                                            i8(v464) = 0;
                                                            v445 |= call(f_001E6FA0, 0x1E86DC, v463);
                                                            if (v466 == 0) {
                                                                v476 = i32(v271 + 0xC);
                                                                i32(v271 + 0x10) = i32(v271 + 0x10) & ~v445;
                                                                if (v476 != 0) {
                                                                    call(f_00331DF0, 0x1E8744, 0x401628 /* "interlude: unhandled wait type %d" */, v476);
                                                                    v180 = i32(frame.sp + 0x1FC);
                                                                    goto L1E87D4;
                                                                }
                                                                call_at(i32(i32(v204) + 0x34), 0x1E8718, frame.sp, v204, 0x401588);
                                                                v489 = i32(frame.sp + 8);
                                                                u64(v271 + 0x214) = u64(frame.sp);
                                                                i32(v271 + 0x21C) = v489;
                                                                v180 = i32(frame.sp + 0x1FC);
                                                                goto L1E87D4;
                                                            }
                                                            v463 = v464 + 1;
                                                            v464 = v463;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
L1E87D0:
                        v180 = i32(frame.sp + 0x1FC);
                    }
                } else {
                    call(f_00331E48, 0x1E7A28, 0x4013A0 /* "interlude: can't find %s" */, v96);
                    call(f_00134D60, 0x1E7A30, i32(frame.sp + 0x1F0));
                    v86 = call(f_00331DF0, 0x1E7A44, 0x4013F8 /* "Interlude: Couldn't find interlude %s in val file %s!!!" */, v96, self);
                }
            } else {
                call(f_00331E48, 0x1E7918, 0x4013A0 /* "interlude: can't find %s" */, self);
                v86 = call(f_00331DF0, 0x1E7928, 0x4013C0 /* "Interlude: Couldn't find interlude file %s!!!" */, self);
            }
            return ret(v86);
        }
    }
}
DECOMP_PORT(001E7780, kDiffNoResult)

static void decomp_001E8860(void) {
    f32(0x494F48) = -999.0f;
    i32(0x494F28) = 0;
    i32(0x494F24) = 0;
    i32(0x494F18) = 0;
    i32(0x494F1C) = 0;
    i32(0x494F30) = 0;
    i32(0x4950E0) = 0;
    i32(0x4950E4) = 0;
    i32(0x494F20) = 0;
    i32(0x494F40) = 0;
    return tail(f_001EFED0);
}
DECOMP_PORT(001E8860, kDiffNoResult)

static void decomp_001E88C0(void) {
    Frame frame(0x60);
    i32(0x4950E0) = 0;
    for (;;) {
        int32_t car = call(f_00179A08, 0x1E8908, i32(0x4950E0));
        int32_t v18 = i32(0x4950E0);
        if (car == 0) {
            i32(0x494F38) = call(f_0012E7D0, 0x1E891C, 0xC300, 0x4016C0 /* "action_list" */);
            return tail(frame, f_001E7780, 0x4016D0 /* "intrlude.val" */);
        }
        i32(0x4950E0) = v18 + 1;
    }
}
DECOMP_PORT(001E88C0, kDiffNoResult)

static void decomp_001E8948(void) {
    Frame frame(0x50);
    int32_t v29;
    i32(0x494F1C) = 0;
    i32(0x494F24) = 0;
    i32(0x494F34) = 0;
    i32(0x494F20) = 0;
    call(f_003A5FD0, 0x1E898C, 0x494EA8, 0, 0x58);
    f32(0x494EDC) = 1.0f;
    f32(0x494EF8) = 1.5707965f;
    f32(0x494F48) = -999.0f;
    f32(0x494EBC) = 1.0f;
    i32(0x494F40) = 0;
    i32(0x494EC0) = 0;
    i32(0x494EC4) = 0;
    i32(0x494EC8) = 0;
    f32(0x494ECC) = 1.0f;
    i32(0x494ED0) = 0;
    i32(0x494ED4) = 0;
    i32(0x494ED8) = 0;
    if (i32(0x494F30) != 0) {
        if (i32(0x494F28) != 0) {
            call(f_002690E0, 0x1E8A18);
            call(f_00269128, 0x1E8A20);
            i32(0x494F28) = 0;
        }
        v29 = (call(f_001767A8, 0x1E8A2C) >> 0xE) & 1;
        i32(0x494F18) = v29;
        if (v29 != 0) {
            call(f_003A5FD0, 0x1E8A54, 0xB3000, 0, 0xA00);
            int32_t slot = call(f_00179920, 0x1E8A5C, 0);
            v29 = call(f_00179A08, 0x1E8A64, slot);
            uint64_t v58 = u64(v29 + 0x6C);
            uint64_t v59 = u64(v29 + 0x74);
            uint64_t v60 = u64(v29 + 0x7C);
            u64(frame.sp) = u64(v29 + 0x64);
            u64(frame.sp + 8) = v58;
            u64(frame.sp + 0x10) = v59;
            u64(frame.sp + 0x18) = v60;
            uint64_t v62 = u64(v29 + 0x8C);
            u64(frame.sp + 0x20) = u64(v29 + 0x84);
            u64(frame.sp + 0x28) = v62;
        }
    } else {
        v29 = 0x490000;
        i32(0x494F18) = 0;
    }
    return ret(v29);
}
DECOMP_PORT(001E8948, kDiffNoResult)

static void decomp_001E8AD8(void) {
    Frame frame(0x1D0);
    Num r524;
    Num r531;
    Num r535;
    int32_t v25;
    Num r538;
    Num r31;
    Num r549;
    uint64_t v39;
    int32_t v47;
    Num r556;
    Num r561;
    int32_t v55;
    int32_t v59;
    int32_t v63;
    int32_t v588;
    int32_t v598;
    int32_t v90;
    int32_t v91;
    int32_t v607;
    int32_t v98;
    Num r99;
    int32_t v101;
    int32_t v622;
    int32_t v627;
    int32_t v134;
    int32_t v650;
    int32_t i;
    int32_t v146;
    int32_t v660;
    int32_t v150;
    uint64_t v662;
    int32_t car;
    uint64_t v663;
    uint64_t v664;
    int32_t v667;
    int32_t v669;
    Num r160;
    Num r163;
    Num r166;
    Num r680;
    int32_t v181;
    int32_t v182;
    int32_t v185;
    int32_t v187;
    int32_t v191;
    int32_t v205;
    int32_t v206;
    int32_t v208;
    int32_t v218;
    int32_t v227;
    int32_t v237;
    int32_t v247;
    int32_t v254;
    int32_t v255;
    int32_t car2;
    int32_t car3;
    int32_t v281;
    int32_t v286;
    Num r288;
    Num r297;
    Num r301;
    Num r306;
    Num r313;
    int32_t v319;
    Num r327;
    int32_t contest_car;
    int32_t v344;
    uint64_t v360;
    uint64_t v361;
    uint64_t v362;
    uint64_t v364;
    Num r366;
    Num r368;
    Num r371;
    Num r376;
    Num r381;
    Num r386;
    Num r389;
    Num r390;
    Num r391;
    Num r392;
    Num r393;
    Num r394;
    Num r395;
    Num r396;
    Num r397;
    Num r401;
    Num r405;
    Num r409;
    Num r410;
    Num r411;
    Num r412;
    Num r416;
    Num r420;
    Num r435;
    Num r440;
    Num r443;
    Num r444;
    Num r445;
    Num r446;
    Num r447;
    Num r448;
    Num r449;
    Num r450;
    Num r451;
    Num r452;
    Num r455;
    Num r456;
    Num r462;
    Num r463;
    Num r464;
    Num r465;
    Num r468;
    Num r471;
    Num r472;
    Num r475;
    Num r476;
    Num r477;
    Num r480;
    Num r483;
    Num r486;
    Num r487;
    Num r488;
    Num r489;
    Num r490;
    Num r497;
    Num r501;
    Num r502;
    Num r503;
    Num r507;
    Num r511;
    if (i32(0x3CF214) != 0) {
        call(f_00176710, 0x1E8B2C);
        i32(0x3CF214) = 0;
    }
    if (i32(0x494F18) != 0) {
        r31 = f32(kRaceClock) + f32(0x494F20);
        if (!(f32(0x3CF218) < r31)) {
            i32(0x494F1C) = 0;
            if (i32(0x494F24) != 0) i32(0x494F24) = call(f_00210FB8, 0x1E8C4C) != 0;
            v25 = i32(0x494F34) < i32(0x494F30);
            v90 = 0;
            if (v25 != 0) {
                v91 = i32(0x494F34);
                for (;;) {
                    v98 = i32(0x494F38) + v91 * 0x30C;
                    r99 = f32(v98);
                    v25 = v91 + 1;
                    if (!(r99 <= r31)) break;
                    v101 = i32(v98 + 8);
                    i32(0x494F34) = v25;
                    if ((uint32_t)v101 >= (uint32_t)8) {
                        call(f_00331E48, 0x1E98D0, 0x401660 /* "interlude: unhandled event type %d" */, v101, 0x490000);
                    } else {
                        if (v101 == 1) {
                            f32(0x494EA8) = r99;
                            f32(0x494EAC) = f32(v98 + 0x58);
                            v660 = i32(v98 + 0x14);
                            u64(0x494EB0) = u64(v98 + 0xC);
                            i32(0x494EB8) = v660;
                            v662 = u64(v98 + 0x20);
                            v663 = u64(v98 + 0x28);
                            v664 = u64(v98 + 0x30);
                            u64(0x494EBC) = u64(v98 + 0x18);
                            u64(0x494EC4) = v662;
                            u64(0x494ECC) = v663;
                            u64(0x494ED4) = v664;
                            i32(0x494EDC) = i32(v98 + 0x38);
                            v667 = i32(v98 + 0x44);
                            u64(0x494EE0) = u64(v98 + 0x3C);
                            i32(0x494EE8) = v667;
                            v669 = i32(v98 + 0x50);
                            u64(0x494EEC) = u64(v98 + 0x48);
                            i32(0x494EF4) = v669;
                            f32(0x494EF8) = f32(v98 + 0x54);
                            i32(0x494EFC) = i32(v98 + 0x5C);
                        } else {
                            if (v101 == 2) {
                                v90 = 1;
                                if (i32(0x494F24) != 0) {
                                    v650 = call(f_00179AC0, 0x1E8ED4);
                                    v90 = v650 != i32(0x494F2C) ? 0 : v90;
                                } else {
                                    i32(0x494F24) = v90;
                                    i32(0x494F2C) = call(f_00179AC0, 0x1E8EB8);
                                    call(f_00175750, 0x1E8EC4);
                                }
                            } else {
                                if (v101 == 3) {
                                    v607 = i32(v98 + 0x10);
                                    if (v607 == 0) {
                                        call(f_0012ED48, 0x1E8F10, i32(v98 + 0xC), 0);
                                    } else {
                                        if (v607 == 1) {
                                            call(f_00331E48, 0x1E8F2C, 0x401778 /* "interlude: song %u (I:%d, O:%d)" */, i32(v98 + 0xC), i32(v98 + 0x18), i32(v98 + 0x14));
                                            if (i32(v98 + 0x18) != 0) call(f_002690E0, 0x1E8F40);
                                            v622 = i32(v98 + 0xC);
                                            if (v622 != -1) {
                                                call(f_00269158, 0x1E8F6C, v622);
                                                v627 = i32(v98 + 0x14);
                                            } else {
                                                call(f_00269128, 0x1E8F5C);
                                                v627 = i32(v98 + 0x14);
                                            }
                                            if (v627 != 0) {
                                                i32(0x494F28) = 0;
                                            } else {
                                                i32(0x494F28) = 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (v101 == 4) {
                                        v254 = 0;
                                        v255 = 0;
                                        for (;;) {
                                            if (v255 >= i32(0x4950E0)) break;
                                            if ((i32(v98 + 0xC) & (1 << (v255 & 0x1F))) == 0) {
                                                ++v255;
                                            } else {
                                                car2 = call(f_00179A08, 0x1E9644, v255);
                                                if (call(f_002DD128, 0x1E9650, i32(car2 + 0x1E0), 0) == 0) {
                                                    ++v255;
                                                } else {
                                                    car3 = call(f_00179A08, 0x1E9660, v255);
                                                    if (car3 == 0) break;
                                                    i32(frame.sp + 0x14) = 0;
                                                    f32(frame.sp + 0x10) = 1.0f;
                                                    i32(frame.sp + 0x18) = 0;
                                                    i32(frame.sp + 0x1C) = 0;
                                                    f32(frame.sp + 0x20) = 1.0f;
                                                    i32(frame.sp + 0x24) = 0;
                                                    i32(frame.sp + 0x28) = 0;
                                                    i32(frame.sp + 0x2C) = 0;
                                                    f32(frame.sp + 0x30) = 1.0f;
                                                    i16(frame.sp + 0x50) = -1;
                                                    i32(frame.sp + 0x34) = 0;
                                                    i32(frame.sp + 0x38) = 0;
                                                    i32(frame.sp + 0x3C) = 0;
                                                    v281 = i32(v98 + 0x210);
                                                    if (v281 == 1) {
                                                        call(f_001E7288, 0x1E903C, frame.sp + 0x10, Num(f32(v98 + 0x218) + to_float(v254) * f32(v98 + 0x21C)), Num(f32(v98 + 0x220)));
                                                        r313 = f32(v98 + 0x214);
                                                    } else {
                                                        if (v281 >= 2) {
                                                            if (v281 == 2) {
                                                                u64(frame.sp) = u64(v98 + 0x218);
                                                                v319 = call(f_00176768, 0x1E90C8);
                                                                if ((i32(v319 + 0x14) & 0x100) != 0) {
                                                                    r327 = call_f(f_0013EA08, 0x1E90E0);
                                                                    contest_car = call(f_001BBED0, 0x1E910C, v255);
                                                                    v344 = call_at(i32(i32(contest_car) + 0x18), 0x1E9120, contest_car);
                                                                    call(f_001D95D0, 0x1E914C, frame.sp + 0x10, v344, Num(0.0f), Num(-(r327 + 5.334f + 0.61f) * to_float(v254) + f32(frame.sp + 4)));
                                                                    r313 = f32(v98 + 0x214);
                                                                    goto L1E95A4;
                                                                }
                                                                v360 = u64(car3 + 0x26C);
                                                                v361 = u64(car3 + 0x274);
                                                                v362 = u64(car3 + 0x27C);
                                                                u64(frame.sp + 0x70) = u64(car3 + 0x264);
                                                                u64(frame.sp + 0x78) = v360;
                                                                u64(frame.sp + 0x80) = v361;
                                                                u64(frame.sp + 0x88) = v362;
                                                                v364 = u64(car3 + 0x28C);
                                                                u64(frame.sp + 0x90) = u64(car3 + 0x284);
                                                                u64(frame.sp + 0x98) = v364;
                                                                r366 = f32(v98 + 0x220);
                                                                i32(frame.sp + 0x60) = 0;
                                                                f32(frame.sp + 0x64) = r366;
                                                                r368 = f32(frame.sp + 0x60);
                                                                i32(frame.sp + 0x68) = 0;
                                                                r371 = call_f(f_0039BB28, 0x1E91D4, r366);
                                                                r376 = call_f(f_0039BD68, 0x1E91E0, r366);
                                                                f32(frame.sp + 0xA4) = r368;
                                                                f32(frame.sp + 0xAC) = r368;
                                                                f32(frame.sp + 0xA0) = r371;
                                                                f32(frame.sp + 0xA8) = -r376;
                                                                f32(frame.sp + 0xB0) = 1.0f;
                                                                f32(frame.sp + 0xB4) = r368;
                                                                f32(frame.sp + 0xBC) = r368;
                                                                f32(frame.sp + 0xB8) = r376;
                                                                f32(frame.sp + 0xC0) = r371;
                                                                r381 = call_f(f_0039BB28, 0x1E9210, r368);
                                                                r386 = call_f(f_0039BD68, 0x1E921C, r368);
                                                                f32(frame.sp + 0xF0) = r381;
                                                                f32(frame.sp + 0xD4) = r368;
                                                                f32(frame.sp + 0xD8) = r368;
                                                                f32(frame.sp + 0xDC) = r368;
                                                                f32(frame.sp + 0xE0) = r381;
                                                                f32(frame.sp + 0xE8) = r368;
                                                                f32(frame.sp + 0xD0) = 1.0f;
                                                                f32(frame.sp + 0xEC) = -r386;
                                                                f32(frame.sp + 0xE4) = r386;
                                                                r389 = f32(frame.sp + 0xA0);
                                                                r390 = f32(frame.sp + 0xD8);
                                                                r391 = f32(frame.sp + 0xE0);
                                                                r392 = f32(frame.sp + 0xE4);
                                                                r393 = f32(frame.sp + 0xD4);
                                                                r394 = f32(frame.sp + 0xDC);
                                                                r395 = f32(frame.sp + 0xAC);
                                                                r396 = f32(frame.sp + 0xB8);
                                                                r397 = f32(frame.sp + 0xE8);
                                                                r401 = f32(frame.sp + 0xEC);
                                                                r405 = f32(frame.sp + 0xF0);
                                                                r409 = f32(frame.sp + 0xB0);
                                                                r410 = f32(frame.sp + 0xBC);
                                                                r411 = f32(frame.sp + 0xA4);
                                                                r412 = f32(frame.sp + 0xA8);
                                                                r416 = f32(frame.sp + 0xB4);
                                                                r420 = f32(frame.sp + 0xC0);
                                                                f32(frame.sp + 0xA0) = r389 * 1.0f + r395 * r393 + r396 * r390;
                                                                f32(frame.sp + 0xAC) = r389 * r394 + r395 * r391 + r396 * r392;
                                                                f32(frame.sp + 0xB8) = r389 * r397 + r395 * r401 + r396 * r405;
                                                                f32(frame.sp + 0xA4) = r411 * 1.0f + r409 * r393 + r410 * r390;
                                                                f32(frame.sp + 0xB0) = r411 * r394 + r409 * r391 + r410 * r392;
                                                                f32(frame.sp + 0xBC) = r411 * r397 + r409 * r401 + r410 * r405;
                                                                f32(frame.sp + 0xA8) = r412 * 1.0f + r416 * r393 + r420 * r390;
                                                                f32(frame.sp + 0xB4) = r412 * r394 + r416 * r391 + r420 * r392;
                                                                f32(frame.sp + 0xC0) = r412 * r397 + r416 * r401 + r420 * r405;
                                                                r435 = call_f(f_0039BB28, 0x1E9320, r368);
                                                                r440 = call_f(f_0039BD68, 0x1E932C, r368);
                                                                f32(frame.sp + 0xD0) = r435;
                                                                f32(frame.sp + 0xE0) = r435;
                                                                f32(frame.sp + 0xEC) = r368;
                                                                f32(frame.sp + 0xD8) = r368;
                                                                f32(frame.sp + 0xE4) = r368;
                                                                f32(frame.sp + 0xE8) = r368;
                                                                f32(frame.sp + 0xD4) = r440;
                                                                f32(frame.sp + 0xDC) = -r440;
                                                                f32(frame.sp + 0xF0) = 1.0f;
                                                                r443 = f32(frame.sp + 0xD4);
                                                                r444 = f32(frame.sp + 0xA0);
                                                                r445 = f32(frame.sp + 0xD8);
                                                                r446 = f32(frame.sp + 0xE0);
                                                                r447 = f32(frame.sp + 0xE4);
                                                                r448 = f32(frame.sp + 0xD0);
                                                                r449 = f32(frame.sp + 0xDC);
                                                                r450 = f32(frame.sp + 0xAC);
                                                                r451 = f32(frame.sp + 0xB8);
                                                                r452 = f32(frame.sp + 0xEC);
                                                                r455 = r444 * r449 + r450 * r446 + r451 * r447;
                                                                r456 = f32(frame.sp + 0xE8);
                                                                r462 = r444 * r456 + r450 * r452 + r451 * 1.0f;
                                                                r463 = f32(frame.sp + 0xB0);
                                                                r464 = f32(frame.sp + 0xBC);
                                                                r465 = f32(frame.sp + 0xA4);
                                                                r468 = r465 * r456 + r463 * r452 + r464 * 1.0f;
                                                                r471 = r465 * r448 + r463 * r443 + r464 * r445;
                                                                r472 = f32(frame.sp + 0xA8);
                                                                r475 = r465 * r449 + r463 * r446 + r464 * r447;
                                                                r476 = f32(frame.sp + 0xB4);
                                                                r477 = f32(frame.sp + 0xC0);
                                                                r480 = r472 * r448 + r476 * r443 + r477 * r445;
                                                                f32(frame.sp + 0xA0) = r444 * r448 + r450 * r443 + r451 * r445;
                                                                r483 = r472 * r449 + r476 * r446 + r477 * r447;
                                                                f32(frame.sp + 0xB8) = r462;
                                                                f32(frame.sp + 0xA8) = r480;
                                                                r486 = r472 * r456 + r476 * r452 + r477 * 1.0f;
                                                                f32(frame.sp + 0xAC) = r455;
                                                                f32(frame.sp + 0xA4) = r471;
                                                                f32(frame.sp + 0xB0) = r475;
                                                                f32(frame.sp + 0xBC) = r468;
                                                                f32(frame.sp + 0xB4) = r483;
                                                                f32(frame.sp + 0xC0) = r486;
                                                                r487 = f32(frame.sp + 0x70);
                                                                r488 = f32(frame.sp + 0xA0);
                                                                r489 = f32(frame.sp + 0x7C);
                                                                r490 = f32(frame.sp + 0x88);
                                                                r497 = f32(frame.sp + 0x80);
                                                                r501 = f32(frame.sp + 0x8C);
                                                                r502 = f32(frame.sp + 0x74);
                                                                r503 = f32(frame.sp + 0x84);
                                                                r507 = f32(frame.sp + 0x90);
                                                                r511 = f32(frame.sp + 0x78);
                                                                f32(frame.sp + 0x70) = r487 * r488 + r489 * r471 + r490 * r480;
                                                                f32(frame.sp + 0x90) = r511 * r462 + r503 * r468 + r507 * r486;
                                                                f32(frame.sp + 0x7C) = r487 * r455 + r489 * r475 + r490 * r483;
                                                                f32(frame.sp + 0x88) = r487 * r462 + r489 * r468 + r490 * r486;
                                                                f32(frame.sp + 0x74) = r502 * r488 + r497 * r471 + r501 * r480;
                                                                f32(frame.sp + 0x80) = r502 * r455 + r497 * r475 + r501 * r483;
                                                                f32(frame.sp + 0x8C) = r502 * r462 + r497 * r468 + r501 * r486;
                                                                f32(frame.sp + 0x78) = r511 * r488 + r503 * r471 + r507 * r480;
                                                                f32(frame.sp + 0x84) = r511 * r455 + r503 * r475 + r507 * r483;
                                                                r524 = f32(frame.sp);
                                                                r531 = f32(frame.sp + 4);
                                                                r535 = f32(frame.sp + 0x88);
                                                                r538 = f32(frame.sp + 0x90);
                                                                f32(frame.sp + 0x94) = f32(frame.sp + 0x94) + f32(frame.sp + 0x70) * r524 + r535 * r531;
                                                                f32(frame.sp + 0x98) = f32(frame.sp + 0x98) + f32(frame.sp + 0x74) * r524 + f32(frame.sp + 0x8C) * r531;
                                                                f32(frame.sp + 0x9C) = f32(frame.sp + 0x9C) + f32(frame.sp + 0x78) * r524 + r538 * r531;
                                                                r549 = call_f(f_0039C628, 0x1E9550, r535, r538);
                                                                f32(frame.sp + 0x60) = f32(frame.sp + 0x94);
                                                                f32(frame.sp + 0x64) = f32(frame.sp + 0x9C);
                                                                r556 = call_f(f_0039BD68, 0x1E956C, r549);
                                                                r561 = call_f(f_0039BB28, 0x1E9578, r549);
                                                                f32(frame.sp + 0xA0) = r556;
                                                                f32(frame.sp + 0xA4) = r561;
                                                                call(f_001D8F58, 0x1E9590, frame.sp + 0x10, frame.sp + 0x60, frame.sp + 0xA0);
                                                                r313 = f32(v98 + 0x214);
                                                                goto L1E95A4;
                                                            }
                                                            v286 = i32(v98 + 0x210);
                                                        } else {
                                                            if (v281 == 0) {
                                                                r288 = to_float(v254);
                                                                f32(frame.sp) = f32(v98 + 0x218) + f32(v98 + 0x224) * r288;
                                                                f32(frame.sp + 4) = f32(v98 + 0x21C) + f32(v98 + 0x228) * r288;
                                                                r297 = f32(v98 + 0x220);
                                                                r301 = call_f(f_0039BD68, 0x1E9084, r297);
                                                                r306 = call_f(f_0039BB28, 0x1E9090, r297);
                                                                f32(frame.sp + 0x60) = r301;
                                                                f32(frame.sp + 0x64) = r306;
                                                                call(f_001D8F58, 0x1E90A8, frame.sp + 0x10, frame.sp, frame.sp + 0x60);
                                                                r313 = f32(v98 + 0x214);
                                                                goto L1E95A4;
                                                            }
                                                            v286 = i32(v98 + 0x210);
                                                        }
                                                        call(f_00331DF0, 0x1E95A0, 0x401798 /* "interlude: unhandled teleport where %d" */, v286);
                                                        r313 = f32(v98 + 0x214);
                                                    }
L1E95A4:
                                                    v588 = i32(i32(car3 + 0x98) + 0x50);
                                                    f32(frame.sp + 0x40) = f32(frame.sp + 0x28) * r313;
                                                    f32(frame.sp + 0x44) = f32(frame.sp + 0x2C) * r313;
                                                    f32(frame.sp + 0x48) = f32(frame.sp + 0x30) * r313;
                                                    call_at(v588, 0x1E95DC, car3, frame.sp + 0x10);
                                                    if (call(f_002DD128, 0x1E95E8, i32(car3 + 0x1E0), 0) == 0) {
                                                        ++v254;
                                                    } else {
                                                        v598 = call(f_00176768, 0x1E95F8);
                                                        if ((i32(v598 + 0x14) & 0x8800) == 0) {
                                                            ++v254;
                                                        } else {
                                                            call(f_001DAE68, 0x1E9610, v255);
                                                            ++v254;
                                                        }
                                                    }
                                                    ++v255;
                                                }
                                            }
                                        }
                                    } else {
                                        if (v101 == 5) {
                                            v181 = i32(0x4950E0);
                                            v182 = 0;
                                            if (v181 > 0) {
                                                v185 = v181 & 3;
                                                v187 = 0xB3000;
                                                if (v181 > 0) {
                                                    if (v185 == 0) {
                                                        v206 = i32(v98 + 0xC);
                                                        goto L1E978C;
                                                    }
                                                    if (v185 < 2) {
                                                        v205 = i32(v98 + 0xC);
                                                        goto L1E9740;
                                                    }
                                                    v191 = i32(v98 + 0xC);
                                                    if (v185 >= 3) {
                                                        if ((v191 & 1) == 0) {
                                                            v187 += 0x14;
                                                        } else {
                                                            i32(0xB3000) = i32(v98 + 0x210);
                                                            i32(v187 + 4) = i32(v98 + 0x214);
                                                            f32(v187 + 8) = f32(v98 + 0x218);
                                                            f32(v187 + 0xC) = f32(v98 + 0x21C);
                                                            f32(v187 + 0x10) = f32(v98 + 0x220);
                                                            v187 += 0x14;
                                                        }
                                                        v182 = 1;
                                                        v191 = i32(v98 + 0xC);
                                                    }
                                                    if ((v191 & (1 << (v182 & 0x1F))) == 0) {
                                                        v187 += 0x14;
                                                    } else {
                                                        i32(v187) = i32(v98 + 0x210);
                                                        i32(v187 + 4) = i32(v98 + 0x214);
                                                        f32(v187 + 8) = f32(v98 + 0x218);
                                                        f32(v187 + 0xC) = f32(v98 + 0x21C);
                                                        f32(v187 + 0x10) = f32(v98 + 0x220);
                                                        v187 += 0x14;
                                                    }
                                                    ++v182;
                                                }
                                                v205 = i32(v98 + 0xC);
L1E9740:
                                                v208 = v205 & (1 << (v182 & 0x1F));
                                                ++v182;
                                                if (v208 != 0) {
                                                    i32(v187) = i32(v98 + 0x210);
                                                    i32(v187 + 4) = i32(v98 + 0x214);
                                                    f32(v187 + 8) = f32(v98 + 0x218);
                                                    f32(v187 + 0xC) = f32(v98 + 0x21C);
                                                    f32(v187 + 0x10) = f32(v98 + 0x220);
                                                }
                                                v187 += 0x14;
                                                if (v182 >= v181) goto L1E98D0;
L1E9788:
                                                for (;;) {
                                                    v206 = i32(v98 + 0xC);
                                                    break;
                                                }
L1E978C:
                                                v218 = v182 + 1;
                                                if ((v206 & (1 << (v182 & 0x1F))) != 0) {
                                                    i32(v187) = i32(v98 + 0x210);
                                                    i32(v187 + 4) = i32(v98 + 0x214);
                                                    f32(v187 + 8) = f32(v98 + 0x218);
                                                    f32(v187 + 0xC) = f32(v98 + 0x21C);
                                                    f32(v187 + 0x10) = f32(v98 + 0x220);
                                                    v218 = v182 + 1;
                                                }
                                                v227 = v187 + 0x14;
                                                if ((i32(v98 + 0xC) & (1 << (v218 & 0x1F))) != 0) {
                                                    i32(v187 + 0x14) = i32(v98 + 0x210);
                                                    i32(v227 + 4) = i32(v98 + 0x214);
                                                    f32(v227 + 8) = f32(v98 + 0x218);
                                                    f32(v227 + 0xC) = f32(v98 + 0x21C);
                                                    f32(v227 + 0x10) = f32(v98 + 0x220);
                                                }
                                                v237 = v187 + 0x28;
                                                if ((i32(v98 + 0xC) & (1 << ((v182 + 2) & 0x1F))) != 0) {
                                                    i32(v187 + 0x28) = i32(v98 + 0x210);
                                                    i32(v237 + 4) = i32(v98 + 0x214);
                                                    f32(v237 + 8) = f32(v98 + 0x218);
                                                    f32(v237 + 0xC) = f32(v98 + 0x21C);
                                                    f32(v237 + 0x10) = f32(v98 + 0x220);
                                                }
                                                v247 = v187 + 0x3C;
                                                if ((i32(v98 + 0xC) & (1 << ((v182 + 3) & 0x1F))) != 0) {
                                                    i32(v187 + 0x3C) = i32(v98 + 0x210);
                                                    i32(v247 + 4) = i32(v98 + 0x214);
                                                    f32(v247 + 8) = f32(v98 + 0x218);
                                                    f32(v247 + 0xC) = f32(v98 + 0x21C);
                                                    f32(v247 + 0x10) = f32(v98 + 0x220);
                                                }
                                                v182 += 4;
                                                v187 += 0x50;
                                                if (v182 < v181) goto L1E9788;
                                            }
                                        } else {
                                            if (v101 == 6) {
                                                v134 = i32(v98 + 0xC);
                                                if (v134 != 0) {
                                                    call(f_00331DF0, 0x1E8DB4, 0x401738 /* "intrlude: unhandled wait type %d" */, v134, 0x490000);
                                                } else {
                                                    v90 = 1;
                                                    i = 0;
                                                    if (v134 >= i32(0x4950E0)) goto L1E8C08;
                                                    v146 = i32(v98 + 0x10);
                                                    for (;;) {
                                                        v150 = i32(0x4950E0);
                                                        if ((v146 & (1 << (i & 0x1F))) != 0) {
                                                            car = call(f_00179A08, 0x1E8D28, i);
                                                            if (car != 0) {
                                                                r160 = f32(car + 0x58) - f32(v98 + 0x214);
                                                                f32(frame.sp) = r160;
                                                                r163 = f32(car + 0x5C) - f32(v98 + 0x218);
                                                                f32(frame.sp + 4) = r163;
                                                                r166 = f32(car + 0x60) - f32(v98 + 0x21C);
                                                                f32(frame.sp + 8) = r166;
                                                                if (0.1f < r160 * f32(car + 0x104) + r163 * f32(car + 0x108) + r166 * f32(car + 0x10C)) v90 = 0;
                                                            }
                                                            v150 = i32(0x4950E0);
                                                        }
                                                        ++i;
                                                        if (i >= v150) break;
                                                        v146 = i32(v98 + 0x10);
                                                    }
                                                }
                                            } else if (v101 == 7) {
                                                i32(0x494F40) = v98 + 0x10C;
                                                f32(0x494F48) = f32(kRaceClock);
                                                i32(0x494F44) = v98 + 0xC;
                                            } else {
                                                call(f_00331E48, 0x1E8DD0, 0x401760 /* "debug_event: %s" */, v98 + 0xC, 0x490000);
                                                call(f_001773B0, 0x1E8DE0, kKeep, v98 + 0xC);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
L1E98D0:
                    if (v90 == 0) {
                        v25 = i32(0x494F34) < i32(0x494F30);
                        if (v25 == 0) break;
                        v91 = i32(0x494F34);
                        continue;
                    }
L1E8C08:
                    r680 = f32(v98);
                    v25 = i32(0x494F34) - 1;
                    i32(0x494F34) = v25;
                    f32(0x494F20) = f32(0x494F20) - (r31 - r680);
                    break;
                }
            }
        } else {
            v25 = i32(0x494F1C);
            if (v25 == 0) {
                i32(0x494F1C) = 1;
                v39 = call_wide(f_003A3CC8, 0x1E8B98, r31);
                call(f_00331E48, 0x1E8BA4, 0x4016F0 /* "====== INTERLUDE: DONE at %1.1f! =======" */, v39);
                v47 = call(f_00176768, 0x1E8BAC);
                if (i32(v47 + 0x14) != 0x127) {
                    v25 = call(f_00175648, 0x1E8C00, 0x8102, 0);
                } else {
                    v55 = call(f_00176768, 0x1E8BC8);
                    v59 = call(f_00176768, 0x1E8BD0);
                    v63 = call(f_0010B000, 0x1E8BD8, i32(v59 + 0x14));
                    call(f_00331E48, 0x1E8BE8, 0x401720 /* "event type is 0x%x - %s" */, i32(v55 + 0x14), v63);
                    v25 = call(f_00175890, 0x1E8BF0);
                }
            }
        }
    } else {
        v25 = 0x490000;
        i32(0x494F1C) = 0;
    }
    return ret(v25);
}
DECOMP_PORT(001E8AD8, kDiffNoResult)

static void decomp_001E9938(void) {
    Frame frame(0x170);
    int32_t v0;
    int32_t i;
    int32_t v41;
    int32_t v48;
    Num r52;
    int32_t contest_car;
    int32_t v79;
    int32_t v90;
    int32_t v91;
    int32_t v93;
    int32_t v94;
    int32_t car;
    int32_t v108;
    Num r111;
    Num r113;
    Num r114;
    Num r115;
    Num r116;
    Num r117;
    Num r132;
    Num r146;
    Num r147;
    Num r151;
    Num r180;
    Num r182;
    Num r183;
    Num r188;
    Num r191;
    Num r198;
    Num r199;
    Num r201;
    Num r204;
    Num r207;
    Num r226;
    Num r228;
    Num r233;
    Num r234;
    int32_t v235;
    Num r240;
    v0 = 0x490000;
    if (i32(0x494F18) != 0) {
        i = 0;
        for (;;) {
            v0 = call(f_00179A08, 0x1E9E10, i);
            v41 = v0;
            if (v41 == 0) break;
            v48 = i * 0x14 + 0xB3000;
            r52 = f32(v48 + 8);
            call(f_0018AA58, 0x1E99F8, v41, Num(0.0f));
            call(f_0018AA60, 0x1E9A08, v41, Num(1.0f));
            call(f_0018AA40, 0x1E9A10, v41);
            call(f_0018AA78, 0x1E9A1C, v41, Num(0.0f));
            contest_car = call(f_001BBED0, 0x1E9A24, i);
            v79 = call_at(i32(i32(contest_car) + 0x18), 0x1E9A38, contest_car);
            f32(frame.sp) = f32(v41 + 0x88);
            f32(frame.sp + 4) = f32(v41 + 0x90);
            call(f_00139380, 0x1E9A58, v79, frame.sp);
            v90 = i32(v48);
            v91 = v41;
            if (v90 != 5) {
                if (v90 != 0) {
                    v93 = i32(v48 + 4);
                    v94 = i32(0x4950E0);
                    f32(frame.sp + 0x10) = 0.0f;
                    f32(frame.sp + 0x14) = 0.0f;
                    car = call(f_00179A08, 0x1E9AA0, modulo(i + v94 - (1 < v93 ? v93 : 1), v94));
                    v108 = i32(v48);
                    if (v108 != 2) {
                        if (v108 != 1 && v108 != 4) {
                            r113 = f32(car + 0x88);
                            r114 = f32(v48 + 0xC);
                            f32(frame.sp + 0x10) = r113;
                            r115 = f32(car + 0x90);
                            f32(frame.sp + 0x14) = r115;
                            r116 = f32(v41 + 0x64);
                            r117 = f32(v41 + 0x6C);
                            f32(frame.sp + 0x20) = r116;
                            f32(frame.sp + 0x24) = r117;
                            f32(frame.sp + 0x10) = r113 + r116 * r114;
                            f32(frame.sp + 0x14) = r115 + r117 * r114;
                        } else {
                            call(f_0013A080, 0x1E9AF8, v79, frame.sp + 0x10, frame.sp + 0x20, 0, 0, Num(max(f32(v48 + 0x10), 5.0f)));
                            r132 = f32(v48 + 0xC);
                            f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + f32(frame.sp + 0x20) * r132;
                            f32(frame.sp + 0x14) = f32(frame.sp + 0x14) + f32(frame.sp + 0x24) * r132;
                        }
                    } else {
                        r111 = f32(v48 + 0x10);
                        f32(frame.sp + 0x10) = f32(v48 + 0xC);
                        f32(frame.sp + 0x14) = r111;
                    }
                    r146 = f32(frame.sp + 0x10) - f32(frame.sp);
                    i32(frame.sp + 0x34) = 0;
                    r147 = f32(frame.sp + 0x14) - f32(frame.sp + 4);
                    r151 = f32(frame.sp + 0x34);
                    f32(frame.sp + 0x10) = r146;
                    f32(frame.sp + 0x30) = r146;
                    f32(frame.sp + 0x14) = r147;
                    f32(frame.sp + 0x38) = r147;
                    call(f_0018AA78, 0x1E9BEC, v41, Num(max(-1.0f, min((r146 * f32(v41 + 0x64) + r151 * f32(v41 + 0x68) + r147 * f32(v41 + 0x6C)) * 0.1f + -f32(v41 + 0x114) * 0.9f, 1.0f))));
                    v90 = i32(v48);
                    if ((uint32_t)(v90 - 3) < (uint32_t)2) {
                        r180 = f32(v48 + 0x10);
                        r182 = f32(car + 0x88) - f32(v41 + 0x88);
                        r183 = f32(v48 + 8);
                        f32(frame.sp + 0x40) = r182;
                        r188 = f32(car + 0x8C) - f32(v41 + 0x8C);
                        f32(frame.sp + 0x44) = r188;
                        r191 = f32(car + 0x90) - f32(v41 + 0x90);
                        f32(frame.sp + 0x48) = r191;
                        r198 = f32(v41 + 0x1B64);
                        r199 = r182 * f32(v41 + 0x7C) + r188 * f32(v41 + 0x80) + r191 * f32(v41 + 0x84) - r180;
                        f32(frame.sp + 0x5C) = r151;
                        r201 = f32(car + 0x1B64);
                        f32(frame.sp + 0x64) = r151;
                        f32(frame.sp + 0x60) = r201;
                        f32(frame.sp + 0x50) = -r199;
                        r204 = f32(v41 + 0x1B64);
                        f32(frame.sp + 0x58) = r183 - r198 + 0.5f;
                        f32(frame.sp + 0x54) = r204;
                        r207 = call_f(f_0013E890, 0x1E9C98, frame.sp + 0x50);
                        call(f_0018AA70, 0x1E9CB8, v41, Num(max(r151, min(r207 * 10.0f, 1.0f))));
                        call(f_0018AA68, 0x1E9CD0, v41, Num(max(r151, min(-r207, 1.0f))));
                        r226 = f32(car + 0x1B64);
                        r228 = f32(v48 + 8);
                        if (!(r151 < r199)) {
                            r234 = r199 * r228;
                            v90 = i32(v48);
                            r233 = r234 + r234;
                        } else {
                            v90 = i32(v48);
                            r233 = r199 * r228 * 0.5f;
                        }
                        r52 = r226 + (r228 - r226) * 0.5f + r233;
                    }
                }
                v235 = v90 - 3;
                if (v90 != 5) {
                    if ((uint32_t)v235 < (uint32_t)2) goto L1E9DD4;
                    r240 = f32(v41 + 0x1B64);
                    if (!(abs(r52) <= 1.1920929e-07f)) {
                        call(f_0018AA70, 0x1E9D98, v41, Num(max(0.0f, min((r52 - r240) * 0.5f, 1.0f))));
                        call(f_0018AA68, 0x1E9DB0, v41, Num(max(0.0f, min((r240 - r52) * 0.5f, 1.0f))));
                        goto L1E9DD4;
                    }
                    call(f_0018AA70, 0x1E9DC4, v41, Num(0.0f));
                    call(f_0018AA68, 0x1E9DD4, v41, Num(1.0f));
                    goto L1E9DD4;
                }
                v91 = v41;
            }
            call(f_0018AA70, 0x1E9D20, v91, Num(1.0f));
            call(f_0018AA68, 0x1E9D2C, v41, Num(0.0f));
            call(f_0018AA78, 0x1E9D40, v41, Num(max(-1.0f, min(f32(v48 + 0xC), 1.0f))));
L1E9DD4:
            ++i;
            call(f_0018AA58, 0x1E9DE4, v41, Num(0.0f));
            call(f_0018AA60, 0x1E9DF4, v41, Num(1.0f));
            call(f_0018AA40, 0x1E9DFC, v41);
            v0 = i < 0x80;
            if (v0 == 0) break;
        }
    }
    return ret(v0);
}
DECOMP_PORT(001E9938, kDiffNoResult)

static void decomp_001E9E78(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v56;
    int32_t v315;
    Num r78;
    Num r94;
    if (i32(0x494F18) != 0) {
        int32_t v25 = i32(0x4950E8);
        if (v25 == 0) {
            u64(0x3CE9AC) = u64(0x494EB0);
            i32(0x3CE9B4) = i32(0x494EB8);
            f32(0x3CE9B8) = f32(0x494EF8);
            u64(0x3CE988) = u64(0x494EBC);
            u64(0x3CE990) = u64(0x494EC4);
            u64(0x3CE998) = u64(0x494ECC);
            u64(0x3CE9A0) = u64(0x494ED4);
            i32(0x3CE9A8) = i32(0x494EDC);
        }
        if (v25 == 0) {
            if (i32(0x3CF228) != 0) {
                i32(frame.sp + 0x64) = frame.sp + 0x50;
                v50 = frame.sp + 0x10;
                v51 = self + 0x24;
                v52 = frame.sp + 0x20;
            } else {
                v50 = frame.sp + 0x10;
                v51 = self + 0x24;
                v52 = frame.sp + 0x20;
                i32(frame.sp + 0x64) = frame.sp + 0x50;
                i32(0x3CF228) = 1;
            }
            if (i32(0x3CF22C) != 0) {
                v56 = self;
            } else {
                i32(0x3CF22C) = 1;
                v56 = self;
            }
            call(f_003A5FD0, 0x1E9FF4, v56, 0, 0xE4);
            int32_t slot = call(f_00179920, 0x1E9FFC, b);
            i32(frame.sp + 0x60) = call(f_00179A08, 0x1EA008, slot);
            Num r74 = f32(0x494EAC);
            Num r75 = f32(kRaceClock) + f32(0x494F20);
            Num r77 = f32(0x494EA8);
            if (!(r74 < r75)) {
                r78 = r75 - r77;
            } else {
                r78 = r74 - r77;
            }
            Num r84 = f32(0x494EAC) - f32(0x494EA8);
            if (0.1f < r84) {
                Num r87 = r78 / r84;
                if (r87 < -1.0f) {
                    r94 = -1.0f;
                } else if (!(1.0f < r87)) {
                    Num r97 = r87 * r87;
                    if (!(0.0f < r87)) {
                        r94 = r97 * (r87 * -2.0f) - r87 * (r87 * 3.0f);
                    } else {
                        r94 = r97 * (r87 * -2.0f) + r87 * (r87 * 3.0f);
                    }
                } else {
                    r94 = 1.0f;
                }
                if (i32(0x494EFC) != 0) r78 = r94 * r84;
            }
            int32_t v118 = i32(0x494EB8);
            u64(self + 0x24) = u64(0x494EB0);
            i32(self + 0x2C) = v118;
            uint64_t v121 = u64(0x494EC4);
            uint64_t v122 = u64(0x494ECC);
            uint64_t v123 = u64(0x494ED4);
            u64(self) = u64(0x494EBC);
            u64(self + 8) = v121;
            u64(self + 0x10) = v122;
            u64(self + 0x18) = v123;
            i32(self + 0x20) = i32(0x494EDC);
            Num r129 = f32(0x494EE0) * r78;
            Num r130 = f32(0x494EE8) * r78;
            Num r131 = f32(0x494EE4) * r78;
            f32(frame.sp) = r129;
            f32(frame.sp + 8) = r130;
            f32(frame.sp + 4) = r131;
            if (v50 != frame.sp) {
                Num r156 = f32(self + 4);
                Num r157 = f32(self + 0x10);
                Num r158 = f32(self + 0x1C);
                f32(frame.sp + 0x10) = r129 * f32(self) + r131 * f32(self + 0xC) + r130 * f32(self + 0x18);
                f32(v50 + 4) = r129 * r156 + r131 * r157 + r130 * r158;
                f32(v50 + 8) = f32(frame.sp) * f32(self + 8) + f32(frame.sp + 4) * f32(self + 0x14) + f32(frame.sp + 8) * f32(self + 0x20);
            } else {
                Num r138 = f32(self + 4);
                Num r139 = f32(self + 0x1C);
                Num r140 = f32(self + 0x10);
                Num r144 = f32(self + 8);
                Num r145 = f32(self + 0x14);
                Num r146 = f32(self + 0x20);
                f32(frame.sp + 0x10) = r129 * f32(self) + r131 * f32(self + 0xC) + r130 * f32(self + 0x18);
                f32(frame.sp + 0x14) = r129 * r138 + r131 * r140 + r130 * r139;
                f32(frame.sp + 0x18) = r129 * r144 + r131 * r145 + r130 * r146;
            }
            Num r175 = f32(frame.sp + 0x14);
            f32(self + 0x24) = f32(self + 0x24) + f32(frame.sp + 0x10);
            f32(v51 + 4) = f32(v51 + 4) + r175;
            f32(v51 + 8) = f32(v51 + 8) + f32(frame.sp + 0x18);
            Num r188 = f32(0x494EEC) * r78;
            Num r189 = f32(0x494EF4) * r78;
            Num r190 = f32(0x494EF0) * r78;
            f32(frame.sp + 0x10) = r188;
            Num r194 = sqrt(r188 * r188 + r190 * r190 + r189 * r189);
            f32(frame.sp + 0x18) = r189;
            f32(frame.sp + 0x14) = r190;
            if (!(0.0001f < r194)) {
                i32(frame.sp + 0x24) = 0;
                f32(frame.sp + 0x20) = 1.0f;
                i32(frame.sp + 0x28) = 0;
                i32(frame.sp + 0x2C) = 0;
                f32(v52 + 0x10) = 1.0f;
                i32(frame.sp + 0x34) = 0;
                i32(frame.sp + 0x38) = 0;
                i32(frame.sp + 0x3C) = 0;
                f32(v52 + 0x20) = 1.0f;
            } else {
                Num r199 = 1.0f / r194;
                Num r200 = r199 * r189;
                Num r201 = r199 * r190;
                Num r202 = r199 * r188;
                Num r205 = call_f(f_0039BD68, 0x1EA320, r194);
                Num r210 = call_f(f_0039BB28, 0x1EA32C, r194);
                Num r211 = 1.0f - r210;
                Num r214 = r211 * r202;
                Num r217 = r214 * r200;
                Num r218 = r211 * r201 * r200;
                Num r219 = r205 * r202;
                Num r220 = r205 * r200;
                Num r223 = r214 * r201;
                Num r224 = r205 * r201;
                f32(frame.sp + 0x3C) = r218 - r219;
                f32(frame.sp + 0x2C) = r223 - r220;
                f32(frame.sp + 0x38) = r217 + r224;
                f32(frame.sp + 0x40) = r211 * (r200 * r200) + r210;
                f32(frame.sp + 0x20) = r211 * (r202 * r202) + r210;
                f32(frame.sp + 0x30) = r211 * (r201 * r201) + r210;
                f32(frame.sp + 0x24) = r223 + r220;
                f32(frame.sp + 0x28) = r217 - r224;
                f32(frame.sp + 0x34) = r218 + r219;
            }
            Num r237 = f32(v52 + 0x20);
            Num r239 = f32(v52 + 0x1C);
            Num r241 = f32(v52 + 0x18);
            Num r243 = f32(self + 0xC);
            Num r247 = f32(self + 0x18);
            Num r249 = f32(self + 0x10);
            Num r251 = f32(self + 0x1C);
            Num r255 = f32(self);
            int32_t v256 = b * 0x30 + 0x494DB8;
            Num r257 = f32(self + 4);
            Num r261 = f32(v52 + 4);
            Num r265 = f32(v52 + 8);
            Num r267 = f32(v52 + 0xC);
            Num r269 = f32(v52 + 0x10);
            int32_t v270 = b * 0xC + 0x494E78;
            Num r271 = f32(v52 + 0x14);
            Num r273 = f32(frame.sp + 0x20);
            Num r277 = f32(self + 0x14);
            Num r281 = f32(self + 0x20);
            Num r285 = f32(self + 8);
            int32_t v295 = i32(frame.sp + 0x64);
            f32(self) = r255 * r273 + r243 * r261 + r247 * r265;
            f32(self + 0xC) = r255 * r267 + r243 * r269 + r247 * r271;
            f32(self + 0x18) = r255 * r241 + r243 * r239 + r247 * r237;
            f32(self + 4) = r257 * r273 + r249 * r261 + r251 * r265;
            f32(self + 0x10) = r257 * r267 + r249 * r269 + r251 * r271;
            f32(self + 0x1C) = r257 * r241 + r249 * r239 + r251 * r237;
            f32(self + 8) = r285 * r273 + r277 * r261 + r281 * r265;
            f32(self + 0x14) = r285 * r267 + r277 * r269 + r281 * r271;
            f32(self + 0x20) = r285 * r241 + r277 * r239 + r281 * r237;
            f32(self + 0x30) = f32(0x494EF8);
            uint64_t v302 = u64(self + 8);
            uint64_t v303 = u64(self + 0x10);
            uint64_t v304 = u64(self + 0x18);
            u64(v256) = u64(self);
            u64(v256 + 8) = v302;
            u64(v256 + 0x10) = v303;
            u64(v256 + 0x18) = v304;
            uint64_t v306 = u64(self + 0x28);
            u64(v256 + 0x20) = u64(self + 0x20);
            u64(v256 + 0x28) = v306;
            int32_t v307 = i32(frame.sp + 0x60);
            int32_t v309 = i32(v307 + 0x10C);
            u64(v270) = u64(v307 + 0x104);
            i32(v270 + 8) = v309;
            i32(self + 0x3C) = slot;
            int32_t v310 = i32(frame.sp + 0x60);
            i32(self + 0x34) = 9;
            i16(self + 0x40) = u16(v310 + 0x94);
            i32(frame.sp + 0x50) = slot;
            i32(frame.sp + 0x54) = v256;
            i32(frame.sp + 0x58) = v270;
            i32(self + 0x38) = 9;
            call(f_00237780, 0x1EA59C, v295, 0);
            v315 = 1;
            return ret(v315);
        }
    }
    v315 = 0;
    return ret(v315);
}
DECOMP_PORT(001E9E78, 0)
